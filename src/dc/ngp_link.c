/* The link to the Neo Geo Pocket's Card Fighters 2 by its cable: a syCom session that asks for it,
   started from the attract and run until it is answered. */
#include "types.h"
#include "sycom.h"

extern void *memset( void *s, int c, unsigned long n ) ;

/* what is asked of the pocket */
Uint8 ngp_req[12] = { 1, 0, 0, 8 } ;

static Uint8 unk_8C26595C ;		/* unused here */
static Uint8 ngp_busy ;			/* set while the session runs */
static char ngp_sio_buf[0x200] ;
static Uint8 ngp_tx_buf[0x200] ;
static Uint8 ngp_rx_buf[0x200] ;
static Uint8 ngp_data[0x200] ;
static SYCOM_PARAM unk_8C266160 ;	/* unused here */
static SYCOM_PARAM ngp_prm ;
static Sint32 unk_8C2661A8 ;		/* unused here */
static Sint32 ngp_ret ;			/* the session's end: 1 answered, -1 not */
static Uint16 ngp_step ;
static Sint32 unk_8C2661B4 ;
static Sint32 unk_8C2661B8 ;
static Sint32 unk_8C2661BC ;
static Sint32 unk_8C2661C0 ;
static Sint32 unk_8C2661C4 ;
static Sint32 unk_8C2661C8 ;	/* unused */

/* the session's settings: this side asks, and the pocket's codes are both checked */
static void ngp_prm_set( void )
{
	memset( &ngp_prm, 0, sizeof( ngp_prm ) ) ;
	ngp_prm.mode = 0 ;
	ngp_prm.sio_buf = ngp_sio_buf ;
	ngp_prm.tx_buf = ngp_tx_buf ;
	ngp_prm.rx_buf = ngp_rx_buf ;
	ngp_prm.data = ngp_data ;
	ngp_prm.size = 0x200 ;
	ngp_prm.id = 16 ;
	ngp_prm.id2 = 2 ;
	ngp_prm.code0 = 12 ;
	ngp_prm.code1 = 16 ;
	ngp_prm.check = 3 ;
}

void ngp_link_start( void )
{
	ngp_prm_set() ;
	unk_8C2661B4 = 0 ;
	unk_8C2661B8 = 0 ;
	unk_8C2661BC = 0 ;
	unk_8C2661C0 = 0 ;
	unk_8C2661C4 = 0 ;
	ngp_step = 0 ;
	ngp_busy = 0 ;
}

/* 1 once the pocket answered, 0 while the session runs, else syCom's error */
int ngp_link_ck( void )
{
	switch( ngp_step ){
	case 0:
		ngp_busy = 1 ;
		sycom_init( &ngp_prm ) ;
		sycom_req( ngp_req, 12 ) ;
		ngp_step ++ ;
		/* fall through */
	case 1:
		ngp_ret = sycom_main() ;
		if( ngp_ret != 0 ){
			ngp_step ++ ;
			sycom_exit() ;
			ngp_busy = 0 ;
		}
		break ;
	case 2:
		ngp_step = 0 ;
		if( ngp_ret == 1 ) return 1 ;
		else if( ngp_ret == -1 ) return ( Uint8 )sycom_result_get() ;
		break ;
	}
	return 0 ;
}
