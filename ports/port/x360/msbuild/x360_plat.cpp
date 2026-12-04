/*
 * x360_plat.cpp  The Xbox 360's native layer (port/x360/x360_plat.h): the start, the game's RAM, threads, locks,
 * fibers, XInput and XAudio2. The picture is gl_d3d9.cpp's, the C library's little-endian versions x360_libc.cpp's.
 *
 * This is ordinary (big-endian) code. The port itself is the little-endian world (tools/x360/cc_le.py): only values
 * pass between the two, and the sound's samples, which arrive little-endian and are swapped here for XAudio2.
 */

#include <xtl.h>
#include <xaudio2.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../x360_plat.h"

extern "C" {
int cvs2_main(void);                            /* main_x360.c */
void host_log(const char* fmt, ...);            /* naomi_board.c: cvs2.log (any thread) */
ULONG DbgPrint(const char* format, ...);        /* the kernel's debug output (Xenia's log) */
}

/* ---- the game's main RAM: 16 MB at CVS2_RAM_BASE, before anything else takes the place ---- */

#ifndef CVS2_RAM_BASE
#define CVS2_RAM_BASE 0x50000000
#endif
#ifndef CVS2_RAM_SIZE
#define CVS2_RAM_SIZE 0x01000000
#endif

static void* s_ram;

static void reserve_ram(void) {
    s_ram = VirtualAlloc((void*)CVS2_RAM_BASE, CVS2_RAM_SIZE, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    if (s_ram != (void*)CVS2_RAM_BASE) {
        DbgPrint("cvs2: the game's RAM at %08x could not be reserved (got %p)\n", CVS2_RAM_BASE, s_ram);
    }
}

extern "C" int x360_ram_reserved(void) {
    return s_ram == (void*)CVS2_RAM_BASE;
}

/* ---- a crash: what and where, in cvs2.log (the addresses read against default.elf) ---- */

static LONG WINAPI crash_filter(EXCEPTION_POINTERS* ep) {
    static volatile LONG once;
    if (InterlockedExchange(&once, 1)) {
        return EXCEPTION_CONTINUE_SEARCH;
    }
    PCONTEXT c = ep->ContextRecord;
    PEXCEPTION_RECORD r = ep->ExceptionRecord;
    char line[512];
    int n = snprintf(line, sizeof line, "*** crash: exception %08x at %08x, lr %08x, sp %08x", (unsigned)r->ExceptionCode,
                      (unsigned)c->Iar, (unsigned)c->Lr, (unsigned)c->Gpr1);
    if (r->NumberParameters >= 2 && n > 0 && n < (int)sizeof line) {
        n += snprintf(line + n, sizeof line - n, " (%s %08x)", r->ExceptionInformation[0] ? "write" : "read",
                       (unsigned)r->ExceptionInformation[1]);
    }
    host_log("%s", line);
    DbgPrint("cvs2: %s\n", line);
    {
        /* return addresses left on the stack: values in the xex's code */
        const unsigned* sp = (const unsigned*)(unsigned)c->Gpr1;
        int k = 0;
        n = snprintf(line, sizeof line, "    code addresses on the stack:");
        for (int i = 0; i < 4096 && k < 24 && n > 0 && n < (int)sizeof line - 12; i++) {
            unsigned v = sp[i];
            if (v >= 0x82000000u && v < 0x88000000u) {
                n += snprintf(line + n, sizeof line - n, " %08x", v);
                k++;
            }
        }
        host_log("%s", line);
        host_log("    r3 %08x r4 %08x r5 %08x r31 %08x", (unsigned)c->Gpr3, (unsigned)c->Gpr4, (unsigned)c->Gpr5,
                 (unsigned)c->Gpr31);
    }
    return EXCEPTION_CONTINUE_SEARCH;
}

static void back_to_dashboard(void) {
    XLaunchNewImage(XLAUNCH_KEYWORD_DEFAULT_APP, 0);
}

extern "C" void plat_exit(void) {
    back_to_dashboard();
}

extern "C" void plat_log_flush(void) {
}

/* the front end on a thread with a stack of its own (the xex's main thread has 256 KB) on hardware thread 0; the
   game runs as a fiber of it (coro_x360.c) */
static DWORD WINAPI front_thread(LPVOID) {
    SetUnhandledExceptionFilter(crash_filter);
    cvs2_main();
    back_to_dashboard();
    return 0;
}

static LARGE_INTEGER s_freq, s_t0;

int main() {
    SetUnhandledExceptionFilter(crash_filter);
    reserve_ram();
    QueryPerformanceFrequency(&s_freq);
    QueryPerformanceCounter(&s_t0);
    atexit(back_to_dashboard);      /* returning from main would reboot the console */
    HANDLE h = CreateThread(NULL, 2 * 1024 * 1024, front_thread, NULL, CREATE_SUSPENDED, NULL);
    if (h == NULL) {
        return cvs2_main();
    }
    XSetThreadProcessor(h, 0);
    ResumeThread(h);
    WaitForSingleObject(h, INFINITE);
    back_to_dashboard();
    return 0;
}

/* ---- time ---- */

extern "C" uint64_t plat_time_us(void) {
    LARGE_INTEGER t;
    QueryPerformanceCounter(&t);
    return (uint64_t)((t.QuadPart - s_t0.QuadPart) * 1000000 / s_freq.QuadPart);
}

extern "C" void plat_sleep_ms(unsigned ms) {
    Sleep(ms);
}

extern "C" uint32_t plat_free_kb(void) {
    MEMORYSTATUS ms;
    GlobalMemoryStatus(&ms);
    return (uint32_t)(ms.dwAvailPhys / 1024);
}

/* ---- threads ---- */

struct Thread {
    HANDLE h;
    int (*fn)(void*);
    void* arg;
};

static DWORD WINAPI thread_entry(LPVOID p) {
    Thread* t = (Thread*)p;
    return (DWORD)t->fn(t->arg);
}

extern "C" void* plat_thread_start(int (*fn)(void*), void* arg, unsigned stack, int hw_thread, int priority) {
    Thread* t = new Thread;
    t->fn = fn;
    t->arg = arg;
    /* a new thread runs on its maker's hardware thread unless told otherwise */
    t->h = CreateThread(NULL, stack < 64 * 1024 ? 64 * 1024 : stack, thread_entry, t, CREATE_SUSPENDED, NULL);
    if (t->h == NULL) {
        delete t;
        return NULL;
    }
    XSetThreadProcessor(t->h, hw_thread < 0 || hw_thread > 5 ? 1 : hw_thread);
    SetThreadPriority(t->h, priority >= 2 ? THREAD_PRIORITY_HIGHEST : priority == 1 ? THREAD_PRIORITY_ABOVE_NORMAL
                                                                                     : THREAD_PRIORITY_NORMAL);
    ResumeThread(t->h);
    return t;
}

extern "C" void plat_thread_join(void* thread) {
    Thread* t = (Thread*)thread;
    if (t == NULL) {
        return;
    }
    WaitForSingleObject(t->h, INFINITE);
    CloseHandle(t->h);
    delete t;
}

extern "C" uint32_t plat_thread_id(void) {
    return (uint32_t)GetCurrentThreadId();
}

extern "C" void plat_thread_hw(int hw_thread) {
    XSetThreadProcessor(GetCurrentThread(), hw_thread);
}

extern "C" void* plat_lock_new(void) {
    CRITICAL_SECTION* cs = new CRITICAL_SECTION;
    InitializeCriticalSection(cs);
    return cs;
}

extern "C" void plat_lock(void* lock) {
    EnterCriticalSection((CRITICAL_SECTION*)lock);
}

extern "C" void plat_unlock(void* lock) {
    LeaveCriticalSection((CRITICAL_SECTION*)lock);
}

/* a condition over a lock: the waiters counted under the lock, and woken through a semaphore (the 360 has no
   condition variables). The port signals with the lock held, so no wake-up is lost */
struct Cond {
    HANDLE sema;
    LONG waiters;
};

extern "C" void* plat_cond_new(void) {
    Cond* c = new Cond;
    c->sema = CreateSemaphore(NULL, 0, 0x7FFFFFFF, NULL);
    c->waiters = 0;
    return c;
}

extern "C" void plat_cond_wait(void* cond, void* lock) {
    Cond* c = (Cond*)cond;
    c->waiters++;
    LeaveCriticalSection((CRITICAL_SECTION*)lock);
    WaitForSingleObject(c->sema, INFINITE);
    EnterCriticalSection((CRITICAL_SECTION*)lock);
}

extern "C" void plat_cond_wake_all(void* cond) {
    Cond* c = (Cond*)cond;
    LONG n = c->waiters;
    c->waiters = 0;
    if (n > 0) {
        ReleaseSemaphore(c->sema, n, NULL);
    }
}

extern "C" void* plat_sema_new(int count) {
    return CreateSemaphore(NULL, count, 0x7FFFFFFF, NULL);
}

extern "C" int plat_sema_wait(void* sema, uint32_t timeout_us) {
    DWORD ms = timeout_us == ~0u ? INFINITE : (DWORD)((timeout_us + 999) / 1000);
    return WaitForSingleObject((HANDLE)sema, ms) == WAIT_OBJECT_0;
}

extern "C" void plat_sema_post(void* sema) {
    ReleaseSemaphore((HANDLE)sema, 1, NULL);
}

/* ---- fibers ---- */

struct FiberStart {
    void (*fn)(void*);
    void* arg;
};

static void WINAPI fiber_entry(void* p) {
    FiberStart s = *(FiberStart*)p;
    delete (FiberStart*)p;
    s.fn(s.arg);
}

extern "C" void* plat_fiber_self(void) {
    return ConvertThreadToFiber(NULL);
}

extern "C" void* plat_fiber_new(unsigned stack, void (*fn)(void*), void* arg) {
    FiberStart* s = new FiberStart;
    s->fn = fn;
    s->arg = arg;
    void* f = CreateFiber(stack, fiber_entry, s);
    if (f == NULL) {
        delete s;
    }
    return f;
}

extern "C" void plat_fiber_delete(void* fiber) {
    DeleteFiber(fiber);
}

extern "C" void plat_fiber_switch(void* fiber) {
    SwitchToFiber(fiber);
}

/* ---- the pads ---- */

extern "C" uint32_t plat_pad_buttons(int pad) {
    XINPUT_STATE st;
    if (pad < 0 || pad > 3 || XInputGetState((DWORD)pad, &st) != ERROR_SUCCESS) {
        return 0;
    }
    uint32_t b = st.Gamepad.wButtons | PLAT_PAD_THERE;
    if (st.Gamepad.bLeftTrigger > 85) {
        b |= PLAT_PAD_LT;
    }
    if (st.Gamepad.bRightTrigger > 85) {
        b |= PLAT_PAD_RT;
    }
    return b;
}

extern "C" uint32_t plat_pad_stick(int pad) {
    XINPUT_STATE st;
    if (pad < 0 || pad > 3 || XInputGetState((DWORD)pad, &st) != ERROR_SUCCESS) {
        return 0x80008000u;
    }
    return (uint32_t)(st.Gamepad.sThumbLX + 32768) << 16 | (uint32_t)(st.Gamepad.sThumbLY + 32768);
}

extern "C" void plat_pad_rumble(int pad, unsigned low, unsigned high) {
    XINPUT_VIBRATION v;
    if (pad < 0 || pad > 3) {
        return;
    }
    v.wLeftMotorSpeed = (WORD)(low > 65535 ? 65535 : low);
    v.wRightMotorSpeed = (WORD)(high > 65535 ? 65535 : high);
    XInputSetState((DWORD)pad, &v);
}

/* ---- the sound: XAudio2, a source voice fed a grain at a time; a write waits while NBUF are queued ---- */

#define NBUF 4

class VoiceDone : public IXAudio2VoiceCallback {
public:
    HANDLE ev;
    VoiceDone() : ev(CreateEvent(NULL, FALSE, FALSE, NULL)) {}
    void WINAPI OnBufferEnd(void*) { SetEvent(ev); }
    void WINAPI OnVoiceProcessingPassStart(UINT32) {}
    void WINAPI OnVoiceProcessingPassEnd() {}
    void WINAPI OnStreamEnd() {}
    void WINAPI OnBufferStart(void*) {}
    void WINAPI OnLoopEnd(void*) {}
    void WINAPI OnVoiceError(void*, HRESULT) {}
};

static IXAudio2* s_xa;
static IXAudio2MasteringVoice* s_master;
static IXAudio2SourceVoice* s_voice;
static VoiceDone* s_done;
static short* s_buf[NBUF];
static unsigned s_grain, s_cur;

extern "C" int plat_audio_open(unsigned rate, unsigned grain) {
    WAVEFORMATEX wf;
    if (FAILED(XAudio2Create(&s_xa, 0, XAUDIO2_DEFAULT_PROCESSOR)) ||
        FAILED(s_xa->CreateMasteringVoice(&s_master, XAUDIO2_DEFAULT_CHANNELS, XAUDIO2_DEFAULT_SAMPLERATE, 0, 0, NULL))) {
        return 0;
    }
    memset(&wf, 0, sizeof wf);
    wf.wFormatTag = WAVE_FORMAT_PCM;
    wf.nChannels = 2;
    wf.nSamplesPerSec = rate;
    wf.wBitsPerSample = 16;
    wf.nBlockAlign = 4;
    wf.nAvgBytesPerSec = rate * 4;
    s_done = new VoiceDone;
    if (FAILED(s_xa->CreateSourceVoice(&s_voice, &wf, 0, XAUDIO2_DEFAULT_FREQ_RATIO, s_done, NULL, NULL))) {
        return 0;
    }
    s_grain = grain;
    for (int i = 0; i < NBUF; i++) {
        s_buf[i] = (short*)malloc(grain * 4);
        memset(s_buf[i], 0, grain * 4);
    }
    s_voice->Start(0, XAUDIO2_COMMIT_NOW);
    return 1;
}

extern "C" void plat_audio_write(const int16_t* samples) {
    XAUDIO2_VOICE_STATE vs;
    for (;;) {
        s_voice->GetState(&vs);
        if (vs.BuffersQueued < NBUF) {
            break;
        }
        WaitForSingleObject(s_done->ev, 20);
    }
    short* b = s_buf[s_cur];
    const unsigned char* in = (const unsigned char*)samples;
    for (unsigned i = 0; i < s_grain * 2; i++) {
        b[i] = (short)(in[2 * i] | in[2 * i + 1] << 8);     /* little-endian, as the world keeps them */
    }
    XAUDIO2_BUFFER xb;
    memset(&xb, 0, sizeof xb);
    xb.AudioBytes = s_grain * 4;
    xb.pAudioData = (const BYTE*)b;
    s_voice->SubmitSourceBuffer(&xb);
    s_cur = (s_cur + 1) % NBUF;
}

extern "C" void plat_audio_close(void) {
    if (s_voice != NULL) {
        s_voice->Stop(0);
        s_voice->DestroyVoice();
        s_voice = NULL;
    }
    if (s_master != NULL) {
        s_master->DestroyVoice();
        s_master = NULL;
    }
    if (s_xa != NULL) {
        s_xa->Release();
        s_xa = NULL;
    }
}
