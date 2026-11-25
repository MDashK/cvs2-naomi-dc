/* The vibration packs in the Dreamcast pads' expansion sockets: their requests, their start and
   their stop. */
#include "system.h"
#include "work.h"
#include "pl_work.h"

#define VIB_POW_MAX	10000	/* the power the pads and packs of a side may draw */

/* a kind of vibration and its frames */
typedef struct VIB_DATA {
	PDS_VIBPARAM	param ;
	Sint32	time ;
} VIB_DATA ;

/* the kinds of vibration: the pack's unit, flags, power, frequency and steps, and the frames */
static VIB_DATA vib_tbl[10] = {
	{ { 1, 0x81, 0, 15, 1 }, 0 },
	{ { 1, 0x81, -7, 15, 1 }, 30 },
	{ { 1, 0x81, -7, 15, 1 }, 4 },
	{ { 1, 0x81, -7, 15, 1 }, 8 },
	{ { 1, 0x81, -7, 15, 1 }, 12 },
	{ { 1, 0x81, -7, 15, 1 }, 16 },
	{ { 1, 0x81, -7, 15, 1 }, 8 },
	{ { 1, 0x09, 2, 18, 1 }, 30 },
	{ { 1, 0x01, 4, 20, 1 }, 80 },
	{ { 1, 0x01, 5, 15, 1 }, 80 }
} ;
/* each side's two expansion sockets */
#ifdef TARGET_DC
static Sint32 vib_port[2][2] = { { 1, 2 }, { 7, 8 } } ;
#else
static Sint32 vib_port[2][2] = { { 7, 8 }, { 13, 14 } } ;
#endif

static Uint8 vib_ok[2] ;	/* the side's packs may vibrate: no more than four of them */
static Uint8 vib_unit[2][2] ;	/* each socket's pack may vibrate: within the power */
static Sint32 vib_pow ;
static Sint32 vib_num ;
#ifdef TARGET_DC
extern Sint8 net_my_side ;	/* in a network game, the side that is this console's */
#endif

/****************************************************************/
/*			No vibration, and every pack free to vibrate		*/
/****************************************************************/
void vib_init( void )
{
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		vib_w[i].no = vib_w[i].cnt = 0 ;
		vib_unit[i][0] = 1 ;
		vib_unit[i][1] = 1 ;
		vib_ok[i] = 1 ;
	}
}

/****************************************************************/
/*			Ask for vibration no on side pl_no, unless a		*/
/*			lower one is running								*/
/****************************************************************/
#ifdef TARGET_DC
/* The home game's: none in mode 7, in the training only the sides it is set to, in the network
   game only this console's pad, and no side whose packs are switched off. */
void vib_req( int pl_no, int no )
{
	if( Sys->home_mode == HOME_REPLAY ) return ;
	if( !pause_work.pause_flag ){
		if( Sys->home_mode == HOME_TRAINING ){
			if( !( pause_work.side & ( 1 << pl_no ) ) ){
				if( training_work.dummy[2] != 4 ) return ;
			}
		}
	}
	if( Sys->home_mode == HOME_NETWORK ){
		if( net_my_side != pl_no ) return ;
		pl_no = 0 ;
	}
	if( ( !vib_w[pl_no].cnt || vib_w[pl_no].no >= no ) && ( option_w.vib_bit & ( 1 << pl_no ) ) ){
		vib_w[pl_no].cnt = -1 ;
		vib_w[pl_no].no = no ;
	}
}
#else
void vib_req( int pl_no, int no )
{
	if( !vib_w[pl_no].cnt || vib_w[pl_no].no >= no ){
		vib_w[pl_no].cnt = -1 ;
		vib_w[pl_no].no = no ;
	}
}
#endif

/****************************************************************/
/*			Stop every pack										*/
/****************************************************************/
void vib_stop( void )
{
	int i, j ;

	for( i = 0 ; i < 2 ; i ++ ){
		for( j = 0 ; j < 2 ; j ++ ){
			if( pdVibMxIsReady( vib_port[i][j] ) ) pdVibMxStop( vib_port[i][j] ) ;
		}
		vib_w[i].cnt = 0 ;
		vib_w[i].no = 0 ;
	}
}

/****************************************************************/
/*			Each frame: which packs may vibrate, then start		*/
/*			the vibrations asked for and stop the ones whose	*/
/*			time is up											*/
/****************************************************************/
void vib_move( void )
{
	PDS_PERIPHERALINFO *info ;
	int i, j ;
	int no ;

#ifndef TARGET_DC
	if( conf_vms_mode != 2 ) return ;
#endif
	vib_num = vib_pow = 0 ;
	for( i = 0 ; i < 2 ; i ++ ){
#ifdef TARGET_DC
		vib_pow += port_peri[i]->info->max_pow ;
#else
		vib_pow += pad_peri[i]->info->max_pow ;
#endif
		for( j = 0 ; j < 2 ; j ++ ){
			info = pdGetPeripheralInfo( vib_port[i][j] ) ;
			vib_pow += info->max_pow ;
			if( vib_pow < VIB_POW_MAX ) vib_unit[i][j] = 1 ;
			else vib_unit[i][j] = 0 ;
			if( info->type & PDD_DEVTYPE_VIBRATION ) vib_num ++ ;
		}
#ifdef TARGET_DC
		/* the fifth socket of the side's port */
		info = pdGetPeripheralInfo( i * 6 + 5 ) ;
		if( info->type & PDD_DEVTYPE_VIBRATION ) vib_num += 2 ;
#endif
		if( vib_num > 4 ) vib_ok[i] = 0 ;
		else vib_ok[i] = 1 ;
	}
	for( i = 0 ; i < 2 ; i ++ ){
		if( vib_w[i].cnt < 0 ){
#ifdef TARGET_DC
			if( ( Sys->task_no == 2 && !pl_work[i].cpu_flag ) || Sys->task_no == 3 || pause_work.pause_flag ){
#else
#ifndef TARGET_US
			/* no is still unset here */
			vib_w[i].cnt = vib_tbl[no].time ;
#endif
			if( ( Sys->task_no == 2 && !pl_work[i].cpu_flag ) || Sys->task_no == 3 ){
#endif
				for( j = 0 ; j < 2 ; j ++ ){
					if( pdVibMxIsReady( vib_port[i][j] ) && vib_unit[i][j] && vib_ok[i] ){
						no = vib_w[i].no ;
						vib_w[i].cnt = vib_tbl[no].time ;
						pdVibMxStart( vib_port[i][j], &vib_tbl[no].param ) ;
					}
				}
			}
#ifdef CVS2_REV2
			/* none started: forgotten */
			if( vib_w[i].cnt < 0 ){
				vib_w[i].cnt = 0 ;
				vib_w[i].no = 0 ;
			}
#endif
		}
		if( vib_w[i].cnt > 0 ){
			vib_w[i].cnt -- ;
			if( !vib_w[i].cnt ){
				for( j = 0 ; j < 2 ; j ++ ){
					if( pdVibMxIsReady( vib_port[i][j] ) ) pdVibMxStop( vib_port[i][j] ) ;
				}
			}
		}
	}
}
