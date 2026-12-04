// gl1_combos.h - made by tools/x360/gen_combos.py: each combination's pixel shader (gl_d3d9.cpp)
#include "combos/ps0.h"
#include "combos/ps1.h"
#include "combos/ps2.h"
#include "combos/ps3.h"
#include "combos/ps4.h"
#include "combos/ps5.h"
#include "combos/ps6.h"
#include "combos/ps7.h"
#include "combos/ps8.h"
#include "combos/ps9.h"
static const struct {
    const char* key;
    const DWORD* code;
} g_gl1_combos[] = {
    { "MOD:Tc,Pc/REP:Ta - -", (const DWORD*)g_combo0 },
    { "MOD:Tc,Pc/MOD:Ta,Pa - -", (const DWORD*)g_combo1 },
    { "- - -", (const DWORD*)g_combo2 },
    { "MOD:Tc,Pc/REP:Ka - -", (const DWORD*)g_combo3 },
    { "MOD:Tc,Pc/MOD:Ka,Pa - -", (const DWORD*)g_combo4 },
    { "MOD:Tc,Pc/REP:Ka - INT:Kc,Vc,Pa/REP:Ka", (const DWORD*)g_combo5 },
    { "MOD:Tc,Pc/REP:Ta - INT:Kc,Vc,Ka/REP:Va", (const DWORD*)g_combo6 },
    { "MOD:Tc,Pc/MOD:Ka,Pa - INT:Kc,Vc,Ka/REP:Va", (const DWORD*)g_combo7 },
    { "MOD:Tc,Pc/MOD:Ta,Pa - INT:Kc,Vc,Ka/REP:Va", (const DWORD*)g_combo8 },
    { "MOD:Tc,Pc/REP:Ka - INT:Kc,Vc,Ka/REP:Va", (const DWORD*)g_combo9 },
    { NULL, NULL },
};
