/* mdmModem_: mdmAPI's driver for the modem: opens it through the DTE's calls, moves bytes between the
   callers and the ring buffers the DTE fills and empties, and keeps the port's settings. */

#define get_imask()	_builtin_get_imask()
#define set_imask( m )	_builtin_set_imask( m )

/* a port's settings (mdmAPI.h) */
typedef struct {
	char Dtr;
	char Rts;
	char CharLen;
	char Parity;
	char StopBit;
	char SetBreak;
	char LineSpeed;
	char Cts;
	char Dsr;
	char Ri;
	char Dcd;
	char Brk;
} MDS_DCB;

/* a port's settings' values (mdmAPI.h's names) */
#define MDD_MCR_DTR_OFF		0x00
#define MDD_MCR_DTR_ON		0x01
#define MDD_MCR_RTS_ON		0x02
#define MDD_LCR_CHARLEN_7	0x02
#define MDD_LCR_CHARLEN_8	0x03
#define MDD_LCR_STOPBIT_1B	0x00
#define MDD_LCR_STOPBIT_2B	0x04
#define MDD_LCR_PARITY_NONE	0x00
#define MDD_LCR_PARITY_ODD	0x08
#define MDD_LCR_PARITY_EVEN	0x18
#define MDD_LINESPEED_115200	51

/* the control register's fields */
#define MCR_DTR		0x01
#define MCR_RTS		0x02
#define LCR_CHARLEN	0x03
#define LCR_STOPBIT	0x04
#define LCR_PARITY	0x38
#define LCR_SETBREAK	0x40

/* the modem's control register, as the DTE reads it */
typedef struct {
	unsigned char line;		/* MCR_DTR, MCR_RTS */
	unsigned char format;		/* LCR_CHARLEN, LCR_STOPBIT, LCR_PARITY, LCR_SETBREAK */
	short speed;
} MDM_CONTROL;

/* the status register's lines */
#define MSR_CTS		0x10
#define MSR_DSR		0x20
#define MSR_RI		0x40
#define MSR_DCD		0x80

/* the modem's status register, as the DTE sets it */
typedef struct {
	unsigned char line;		/* MSR_CTS ... */
	unsigned char brk;		/* bit 0 a break */
	unsigned char unk_02;
	unsigned char unk_03;
} MDM_STATUS;

/* the events passed to the DTE, and the ones it asks for */
typedef union {
	unsigned long all;
	struct {
		unsigned long tx : 1;		/* bytes to send */
		unsigned long rx : 1;		/* room for bytes */
		unsigned long comm : 1;		/* the settings changed */
		unsigned long unk_3 : 1;
		unsigned long unk_4 : 1;
		unsigned long purge_tx : 1;
		unsigned long purge_rx : 1;
		unsigned long open : 1;
	} b;
} MDM_EVENT;

/* the calls the DTE makes on the driver */
typedef struct {
	void *GetTxBuffer;
	void *SetRxBuffer;
	void *SetModemStatusRegister;
	void *GetModemControlRegister;
	void *SetEventMask;
} MDM_DDAL_API;

/* what the DTE is opened with */
typedef struct {
	long dev;
	long unk_04;
	long unk_08;
	long unk_0C;
	long unk_10;
	const MDM_DDAL_API *ddal;
	void *opt;			/* mdmOptInit's */
} MDM_DTE_OPEN;

/* what the DTE is closed with */
typedef struct {
	long unk_00;
} MDM_DTE_CLOSE;

/* the DTE's calls */
typedef struct {
	long (*Open)( MDM_DTE_OPEN *prm );
	void (*Close)( MDM_DTE_CLOSE *prm );
	void (*SetEvent)( MDM_EVENT *ev );
} MDM_DTE_API;

void GetTxBuffer( void );
void SetRxBuffer( void );
void SetModemStatusRegister( void );
void GetModemControlRegister( void );
void SetEventMask( void );
void *mdmOptInit( void );
void mdmOptFinish( void );
MDM_DTE_API *dteGetApi( void );

/* the ring buffers (mdmDDAL_) */
extern MDM_CONTROL mdmDTEModemControlRegister;
extern MDM_STATUS mdmDTEModemStatusRegister;
extern MDM_EVENT mdmDTEDEV_SETEVENT;
extern MDM_EVENT mdmDTEDEV_SETEVENT_MASK;
extern unsigned long mdmDdalTxBufferSize;
extern char *mdmDdalTxBuffer;
extern char *mdmDdalTxBufferReadPtr;
extern char *mdmDdalTxBufferWritePtr;
extern long mdmDdalTxLeastSize;		/* the room left */
extern unsigned long mdmDdalRxBufferSize;
extern char *mdmDdalRxBuffer;
extern char *mdmDdalRxBufferReadPtr;
extern char *mdmDdalRxBufferWritePtr;
extern long mdmDdalRxLeastSize;

void modemSetCommState( MDS_DCB dcb );
void modemGetCommState( MDS_DCB *dcb );

const MDM_DDAL_API mdmDdalApi = {
	GetTxBuffer, SetRxBuffer, SetModemStatusRegister, GetModemControlRegister, SetEventMask
};

MDM_DTE_API *PmdmDteApi;
MDS_DCB mdmDcb;
MDM_DTE_OPEN dteOpen;
char mdmOpenStatus;		/* the modem is open */

void modemDropDtr( long h )
{
	modemGetCommState( &mdmDcb );
	mdmDcb.Dtr = MDD_MCR_DTR_OFF;
	modemSetCommState( mdmDcb );
}

void modemEnableDtr( long h )
{
	modemGetCommState( &mdmDcb );
	mdmDcb.Dtr = MDD_MCR_DTR_ON;
	modemSetCommState( mdmDcb );
}

long modemRxAvailSize( long h )
{
	return mdmDdalRxBufferSize - mdmDdalRxLeastSize;
}

long modemRxFreeSize( long h )
{
	return mdmDdalRxLeastSize;
}

long modemTxAvailSize( long h )
{
	return mdmDdalTxBufferSize - mdmDdalTxLeastSize;
}

long modemTxFreeSize( long h )
{
	return mdmDdalTxLeastSize;
}

void modemInit( char *tx, char *rx, unsigned long tx_size, unsigned long rx_size )
{
	short imask;

	imask = get_imask();
	set_imask( 15 );
	mdmDdalTxBuffer = tx;
	mdmDdalTxBufferSize = tx_size;
	mdmDdalRxBuffer = rx;
	mdmDdalRxBufferSize = rx_size;
	mdmOpenStatus = 0;
	set_imask( imask );
}

long modemOpen( long dev )
{
	short imask;
	unsigned long ret;

	if( mdmOpenStatus != 1 ){
		imask = get_imask();
		set_imask( 15 );
		mdmDdalRxBufferReadPtr = mdmDdalRxBufferWritePtr = mdmDdalRxBuffer;
		mdmDdalRxLeastSize = mdmDdalRxBufferSize;
		mdmDdalTxBufferReadPtr = mdmDdalTxBufferWritePtr = mdmDdalTxBuffer;
		mdmDdalTxLeastSize = mdmDdalTxBufferSize;
		mdmDTEDEV_SETEVENT.all = 0;
		mdmDTEDEV_SETEVENT_MASK.all = 0;
		mdmDTEModemControlRegister.line = 0;
		mdmDTEModemControlRegister.format = 0;
		mdmDTEModemControlRegister.speed = 0;
		mdmDTEModemStatusRegister.line = 0;
		mdmDTEModemStatusRegister.brk = 0;
		dteOpen.dev = 0;
		dteOpen.unk_04 = 0;
		dteOpen.unk_08 = 0;
		dteOpen.unk_0C = 0;
		dteOpen.unk_10 = 0;
		mdmDcb.Dtr = MDD_MCR_DTR_ON;
		mdmDcb.Rts = MDD_MCR_RTS_ON;
		mdmDcb.CharLen = MDD_LCR_CHARLEN_8;
		mdmDcb.Parity = MDD_LCR_PARITY_NONE;
		mdmDcb.LineSpeed = MDD_LINESPEED_115200;
		mdmDcb.Cts = 0;
		mdmDcb.Dsr = 0;
		mdmDcb.Ri = 0;
		mdmDcb.Dcd = 0;
		mdmDcb.Brk = 0;
		dteOpen.ddal = &mdmDdalApi;
		dteOpen.dev = dev;
		dteOpen.opt = mdmOptInit();
		PmdmDteApi = dteGetApi();
		if( (*PmdmDteApi->Open)( &dteOpen ) ){
			mdmOpenStatus = 0;
			ret = -1;
		}else{
			mdmDTEDEV_SETEVENT.b.open = 1;
			(*PmdmDteApi->SetEvent)( &mdmDTEDEV_SETEVENT );
			mdmDTEDEV_SETEVENT.all = 0;
			mdmOpenStatus = 1;
			modemSetCommState( mdmDcb );
			ret = 1;
		}
		set_imask( imask );
	}else
		ret = -1;
	return ret;
}

long modemRead( long h, char *buf, long size )
{
	short imask;
	long n;

	n = size;
	if( mdmOpenStatus ){
		imask = get_imask();
		set_imask( 15 );
		while( mdmDdalRxBufferSize - mdmDdalRxLeastSize > 0 && n > 0 ){
			*buf++ = *mdmDdalRxBufferReadPtr++;
			mdmDdalRxLeastSize++;
			n--;
			if( mdmDdalRxBufferReadPtr >= mdmDdalRxBuffer + mdmDdalRxBufferSize )
				mdmDdalRxBufferReadPtr = mdmDdalRxBuffer;
		}
		if( mdmDTEDEV_SETEVENT_MASK.b.rx == 1 ){
			mdmDTEDEV_SETEVENT.b.rx = 1;
			(*PmdmDteApi->SetEvent)( &mdmDTEDEV_SETEVENT );
			mdmDTEDEV_SETEVENT.all = 0;
		}
		set_imask( imask );
	}else
		return 0;
	return size - n;
}

long modemWrite( long h, char *buf, long size )
{
	short imask;
	long n;

	n = size;
	if( mdmOpenStatus ){
		imask = get_imask();
		set_imask( 15 );
		while( mdmDdalTxLeastSize > 0 && n > 0 ){
			*mdmDdalTxBufferWritePtr++ = *buf++;
			mdmDdalTxLeastSize--;
			n--;
			if( mdmDdalTxBufferWritePtr >= mdmDdalTxBuffer + mdmDdalTxBufferSize )
				mdmDdalTxBufferWritePtr = mdmDdalTxBuffer;
		}
		if( mdmDTEDEV_SETEVENT_MASK.b.tx == 1 ){
			mdmDTEDEV_SETEVENT.b.tx = 1;
			(*PmdmDteApi->SetEvent)( &mdmDTEDEV_SETEVENT );
			mdmDTEDEV_SETEVENT.all = 0;
		}
		set_imask( imask );
	}else
		return 0;
	return size - n;
}

void modemSetCommState( MDS_DCB dcb )
{
	short imask;

	if( mdmOpenStatus ){
		imask = get_imask();
		set_imask( 15 );
		mdmDTEModemControlRegister.line = mdmDTEModemControlRegister.line & ~MCR_DTR | dcb.Dtr;
		mdmDTEModemControlRegister.line = mdmDTEModemControlRegister.line & ~MCR_RTS | dcb.Rts;
		mdmDTEModemControlRegister.format = mdmDTEModemControlRegister.format & ~LCR_CHARLEN | dcb.CharLen;
		mdmDTEModemControlRegister.format = mdmDTEModemControlRegister.format & ~LCR_STOPBIT | dcb.StopBit;
		mdmDTEModemControlRegister.format = mdmDTEModemControlRegister.format & ~LCR_PARITY | dcb.Parity;
		mdmDTEModemControlRegister.format = mdmDTEModemControlRegister.format & ~LCR_SETBREAK | dcb.SetBreak;
		mdmDTEModemControlRegister.speed = dcb.LineSpeed;
		if( mdmDTEDEV_SETEVENT_MASK.b.comm == 1 ){
			mdmDTEDEV_SETEVENT.b.comm = 1;
			(*PmdmDteApi->SetEvent)( &mdmDTEDEV_SETEVENT );
			mdmDTEDEV_SETEVENT.all = 0;
			if( 0 )		/* a test this build leaves out */
				;
			set_imask( imask );
		}else
			for( ;; )
				;	/* the DTE must take the event */
	}
}

void modemSetCommState2( long h, MDS_DCB dcb )
{
	short imask;

	if( mdmOpenStatus ){
		imask = get_imask();
		set_imask( 15 );
		mdmDTEModemControlRegister.line = mdmDTEModemControlRegister.line & ~MCR_DTR | dcb.Dtr;
		mdmDTEModemControlRegister.line = mdmDTEModemControlRegister.line & ~MCR_RTS | dcb.Rts;
		mdmDTEModemControlRegister.format = mdmDTEModemControlRegister.format & ~LCR_CHARLEN | dcb.CharLen;
		mdmDTEModemControlRegister.format = mdmDTEModemControlRegister.format & ~LCR_STOPBIT | dcb.StopBit;
		mdmDTEModemControlRegister.format = mdmDTEModemControlRegister.format & ~LCR_PARITY | dcb.Parity;
		mdmDTEModemControlRegister.format = mdmDTEModemControlRegister.format & ~LCR_SETBREAK | dcb.SetBreak;
		mdmDTEModemControlRegister.speed = dcb.LineSpeed;
		if( mdmDTEDEV_SETEVENT_MASK.b.comm == 1 ){
			mdmDTEDEV_SETEVENT.b.comm = 1;
			(*PmdmDteApi->SetEvent)( &mdmDTEDEV_SETEVENT );
			mdmDTEDEV_SETEVENT.all = 0;
		}
		set_imask( imask );
	}
}

void modemGetCommState2( long h, MDS_DCB *dcb )
{
	dcb->Dtr = mdmDTEModemControlRegister.line & MCR_DTR;
	dcb->Rts = mdmDTEModemControlRegister.line & MCR_RTS;
	dcb->CharLen = mdmDTEModemControlRegister.format & LCR_CHARLEN;
	dcb->Parity = mdmDTEModemControlRegister.format & LCR_PARITY;
	dcb->StopBit = mdmDTEModemControlRegister.format & LCR_STOPBIT;
	dcb->SetBreak = mdmDTEModemControlRegister.format & LCR_SETBREAK;
	dcb->LineSpeed = mdmDTEModemControlRegister.speed;
	dcb->Dcd = (mdmDTEModemStatusRegister.line & MSR_DCD) >> 7;
	dcb->Ri = (mdmDTEModemStatusRegister.line & MSR_RI) >> 6;
	dcb->Dsr = (mdmDTEModemStatusRegister.line & MSR_DSR) >> 5;
	dcb->Cts = (mdmDTEModemStatusRegister.line & MSR_CTS) >> 4;
	dcb->Brk = mdmDTEModemStatusRegister.brk & 0x01;
}

void modemGetCommState( MDS_DCB *dcb )
{
	dcb->Dtr = mdmDTEModemControlRegister.line & MCR_DTR;
	dcb->Rts = mdmDTEModemControlRegister.line & MCR_RTS;
	dcb->CharLen = mdmDTEModemControlRegister.format & LCR_CHARLEN;
	dcb->Parity = mdmDTEModemControlRegister.format & LCR_PARITY;
	dcb->StopBit = mdmDTEModemControlRegister.format & LCR_STOPBIT;
	dcb->SetBreak = mdmDTEModemControlRegister.format & LCR_SETBREAK;
	dcb->LineSpeed = mdmDTEModemControlRegister.speed;
	dcb->Dcd = (mdmDTEModemStatusRegister.line & MSR_DCD) >> 7;
	dcb->Ri = (mdmDTEModemStatusRegister.line & MSR_RI) >> 6;
	dcb->Dsr = (mdmDTEModemStatusRegister.line & MSR_DSR) >> 5;
	dcb->Cts = (mdmDTEModemStatusRegister.line & MSR_CTS) >> 4;
	dcb->Brk = mdmDTEModemStatusRegister.brk & 0x01;
}

void modemPurgeTxBuffer( long h )
{
	short imask;

	if( mdmOpenStatus ){
		imask = get_imask();
		set_imask( 15 );
		mdmDdalTxBufferReadPtr = mdmDdalTxBufferWritePtr = mdmDdalTxBuffer;
		mdmDdalTxLeastSize = mdmDdalTxBufferSize;
		if( mdmDTEDEV_SETEVENT_MASK.b.purge_tx == 1 ){
			mdmDTEDEV_SETEVENT.b.purge_tx = 1;
			(*PmdmDteApi->SetEvent)( &mdmDTEDEV_SETEVENT );
			mdmDTEDEV_SETEVENT.all = 0;
			if( 0 )		/* a test this build leaves out */
				;
			set_imask( imask );
		}else
			for( ;; )
				;	/* the DTE must take the event */
	}
}

void modemPurgeRxBuffer( long h )
{
	short imask;

	if( mdmOpenStatus ){
		imask = get_imask();
		set_imask( 15 );
		mdmDdalRxBufferReadPtr = mdmDdalRxBufferWritePtr = mdmDdalRxBuffer;
		mdmDdalRxLeastSize = mdmDdalRxBufferSize;
		if( mdmDTEDEV_SETEVENT_MASK.b.purge_rx == 1 ){
			mdmDTEDEV_SETEVENT.b.purge_rx = 1;
			(*PmdmDteApi->SetEvent)( &mdmDTEDEV_SETEVENT );
			mdmDTEDEV_SETEVENT.all = 0;
		}
		set_imask( imask );
	}
}

void modemClose( long h )
{
	MDM_DTE_CLOSE prm;
	short imask;

	if( mdmOpenStatus ){
		imask = get_imask();
		set_imask( 15 );
		prm.unk_00 = 1;
		(*PmdmDteApi->Close)( &prm );
		mdmOptFinish();
		mdmOpenStatus = 0;
		set_imask( imask );
	}
}

void modemFinish( void )
{
}
