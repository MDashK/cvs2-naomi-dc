/* A fighter's debug screens, the counts it makes each frame, and its free moves (routine_1 0):
   standing, walking, crouching, the jumps and dashes, and the checks each step makes for what
   the stick and buttons start next. */
#include "player.h"
#include "pl05_def.h"
#include "pl08_def.h"

extern Sint8 dbg_flag_ck( Sint8 col, Sint8 row ) ;
extern Sint16 hit_damage[2], total_damage[2] ;	/* each side's last hit's damage, and its combo's */
extern Sint16 guard_adj, guard_org ;	/* the guard's damage, and before its changes */
extern Uint8 reversal_timer[2] ;	/* the frames each side's REVERSAL! is shown */
extern Sint8 gp_g_timer[2], gp_penalty[2], gp_hp_max[2], gp_hp_min[2] ;
extern int pl_char_move1( PLAYER_WORK *w ) ;
extern int pl_char_move2( PLAYER_WORK *w ) ;
extern const Sint16 hit_quake_tbl[] ;
extern void ( *pl_atck_tbl[] )( PLAYER_WORK *w ) ;
extern void ( *pl_sp_atck_tbl[] )( PLAYER_WORK *w ) ;
extern void ( *pl_cpu_sp_atck_tbl[] )( PLAYER_WORK *w ) ;

extern const Sint16 down_timer_add[] ;
extern const Uint8 dm_spd_no_tbl[] ;
extern const Sint32 dm_spd_tbl[][4] ;
extern const Sint8 dm_back_no_tbl[] ;
extern const Sint16 *const dm_back_tbl[] ;
extern struct HIT_DATA *hit_data_p[2] ;
extern Sint16 catch_rl, catch_x, catch_em_x ;	/* a throw's way, and the two places, kept for an escape */
extern void ( *pl_catch_tbl[] )( PLAYER_WORK *w ) ;
extern void ( *pl_t3_tbl[] )( PLAYER_WORK *w ) ;
extern void ( *pl_timeover_tbl[] )( PLAYER_WORK *w ) ;
extern void ( *pl_appear_tbl[] )( PLAYER_WORK *w ) ;
extern int abs( int x ) ;
extern Sint8 atck_start_flag[2] ;	/* set as each side attacks or throws */
extern void ( *pl_jatck_tbl[] )( PLAYER_WORK *w ) ;
	/* the attack that hit each side */

static void nml_00( PLAYER_WORK *w ) ;
static void nml_00_0( PLAYER_WORK *w ) ;
static void nml_00_1( PLAYER_WORK *w ) ;
static void nml_00_2( PLAYER_WORK *w ) ;
static void nml_00_3( PLAYER_WORK *w ) ;
static void nml_01( PLAYER_WORK *w ) ;
static void nml_01_0( PLAYER_WORK *w ) ;
static void nml_01_1( PLAYER_WORK *w ) ;
static void nml_01_2( PLAYER_WORK *w ) ;
static void nml_01_3( PLAYER_WORK *w ) ;
static void nml_02( PLAYER_WORK *w ) ;
static void nml_02_0( PLAYER_WORK *w ) ;
static void nml_02_walk( PLAYER_WORK *w ) ;
static void nml_02_1( PLAYER_WORK *w ) ;
static void nml_02_2( PLAYER_WORK *w ) ;
static void nml_02_cwalk( PLAYER_WORK *w ) ;
static void nml_02_3( PLAYER_WORK *w ) ;
static void nml_03( PLAYER_WORK *w ) ;
static void nml_03_0( PLAYER_WORK *w ) ;
static void nml_03_1( PLAYER_WORK *w ) ;
static void nml_03_2( PLAYER_WORK *w ) ;
static void nml_03_3( PLAYER_WORK *w ) ;
static void nml_03_4( PLAYER_WORK *w ) ;
static void nml_03_5( PLAYER_WORK *w ) ;
static void nml_03_6( PLAYER_WORK *w ) ;
static void nml_03_7( PLAYER_WORK *w ) ;
static void nml_03_8( PLAYER_WORK *w ) ;
static void nml_03_9( PLAYER_WORK *w ) ;
static void nml_03_10( PLAYER_WORK *w ) ;
static void nml_04( PLAYER_WORK *w ) ;
static void nml_04_0( PLAYER_WORK *w ) ;
static void nml_04_1( PLAYER_WORK *w ) ;
int nml_05_ck( PLAYER_WORK *w ) ;
static void nml_05_end( PLAYER_WORK *w ) ;
static void nml_06( PLAYER_WORK *w ) ;
static void nml_06_0( PLAYER_WORK *w ) ;
static void nml_06_1( PLAYER_WORK *w ) ;
static void nml_06_2( PLAYER_WORK *w ) ;
static void nml_06_3( PLAYER_WORK *w ) ;
static void nml_06_4( PLAYER_WORK *w ) ;
static void nml_07( PLAYER_WORK *w ) ;
static void nml_09( PLAYER_WORK *w ) ;
static void nml_10( PLAYER_WORK *w ) ;
static void nml_11( PLAYER_WORK *w ) ;
static void nml_11_0( PLAYER_WORK *w ) ;
static void nml_11_1( PLAYER_WORK *w ) ;
static void nml_11_2( PLAYER_WORK *w ) ;
static void nml_12( PLAYER_WORK *w ) ;
static void nml_12_0( PLAYER_WORK *w ) ;
static void nml_12_1( PLAYER_WORK *w ) ;
static void nml_12_2( PLAYER_WORK *w ) ;
static void nml_13( PLAYER_WORK *w ) ;
static void nml_13_0( PLAYER_WORK *w ) ;
static void nml_14( PLAYER_WORK *w ) ;
static void nml_14_0( PLAYER_WORK *w ) ;
static void nml_14_1( PLAYER_WORK *w ) ;
static void nml_14_2( PLAYER_WORK *w ) ;
static void nml_14_3( PLAYER_WORK *w ) ;
static void nml_14_3_set( PLAYER_WORK *w ) ;
static void nml_15( PLAYER_WORK *w ) ;
static void nml_15_0( PLAYER_WORK *w ) ;
static void nml_15_1( PLAYER_WORK *w ) ;
static void nml_15_2( PLAYER_WORK *w ) ;
static void nml_16( PLAYER_WORK *w ) ;
static void nml_17( PLAYER_WORK *w ) ;
static void nml_17_0( PLAYER_WORK *w ) ;
static void nml_17_1( PLAYER_WORK *w ) ;
static void nml_17_2( PLAYER_WORK *w ) ;
static void nml_18( PLAYER_WORK *w ) ;
static void nml_18_0( PLAYER_WORK *w ) ;
static void nml_19( PLAYER_WORK *w ) ;
static void nml_19_0( PLAYER_WORK *w ) ;
static void nml_19_1( PLAYER_WORK *w ) ;
static void dm_00( PLAYER_WORK *w ) ;
static void dm_01( PLAYER_WORK *w ) ;
static void dm_02( PLAYER_WORK *w ) ;

static void dm_00_0( PLAYER_WORK *w ) ;
static void dm_set_00( PLAYER_WORK *w ) ;
static void dm_set_49( PLAYER_WORK *w ) ;
static void dm_set_12( PLAYER_WORK *w ) ;
static void dm_air_set( PLAYER_WORK *w ) ;
static void dm_set_14( PLAYER_WORK *w ) ;
static void dm_set_13( PLAYER_WORK *w ) ;
static void dm_set_43( PLAYER_WORK *w ) ;
static void dm_set_44( PLAYER_WORK *w ) ;
static void dm_set_45( PLAYER_WORK *w ) ;
static void dm_set_46( PLAYER_WORK *w ) ;
static void dm_set_47( PLAYER_WORK *w ) ;
static void dm_set_48( PLAYER_WORK *w ) ;
static void dm_set_15( PLAYER_WORK *w ) ;
static void dm_quake_1( PLAYER_WORK *w ) ;
static void dm_quake_3( PLAYER_WORK *w ) ;
static void dm_quake_2( PLAYER_WORK *w ) ;
static void dm_quake_4( PLAYER_WORK *w ) ;
static void dm_set_19( PLAYER_WORK *w ) ;
static void dm_set_21( PLAYER_WORK *w ) ;
static void dm_set_22( PLAYER_WORK *w ) ;
static void dm_set_24( PLAYER_WORK *w ) ;
static void dm_set_27( PLAYER_WORK *w ) ;
static void dm_set_35( PLAYER_WORK *w ) ;
static void dm_set_42( PLAYER_WORK *w ) ;
static void dm_set_40( PLAYER_WORK *w ) ;
static void dm_set_37( PLAYER_WORK *w ) ;
static void dm_set_25( PLAYER_WORK *w ) ;
static void dm_set_26( PLAYER_WORK *w ) ;
static void dm_set_33( PLAYER_WORK *w ) ;
static void dm_set_30( PLAYER_WORK *w ) ;
static void dm_set_39( PLAYER_WORK *w ) ;
static void dm_guard_set( PLAYER_WORK *w ) ;
static void dm_guard_break( PLAYER_WORK *w ) ;
static void dm_00_1( PLAYER_WORK *w ) ;
static void dm_00_2( PLAYER_WORK *w ) ;
static void dm_stand( PLAYER_WORK *w ) ;
static void dm_stand_0( PLAYER_WORK *w ) ;
static void dm_stand_1( PLAYER_WORK *w ) ;
static void dm_stand_2( PLAYER_WORK *w ) ;
static void dm_stand_3( PLAYER_WORK *w ) ;
static void dm_guard( PLAYER_WORK *w ) ;
static void dm_guard_0( PLAYER_WORK *w ) ;
static void dm_guard_1( PLAYER_WORK *w ) ;
static void dm_guard_2( PLAYER_WORK *w ) ;
static void dm_guard_3( PLAYER_WORK *w ) ;
static void dm_guard_4( PLAYER_WORK *w ) ;
static void dm_air_guard( PLAYER_WORK *w ) ;
static void dm_air_guard_0( PLAYER_WORK *w ) ;
static void dm_air_guard_1( PLAYER_WORK *w ) ;
static void dm_air_guard_2( PLAYER_WORK *w ) ;
static void dm_air_guard_3( PLAYER_WORK *w ) ;
static void dm_air_guard_4( PLAYER_WORK *w ) ;
static void dm_air( PLAYER_WORK *w ) ;
static void dm_air_0( PLAYER_WORK *w ) ;
static void dm_air_1( PLAYER_WORK *w ) ;
static void dm_down( PLAYER_WORK *w ) ;
static void dm_down_0( PLAYER_WORK *w ) ;
static void dm_down_1( PLAYER_WORK *w ) ;
static void dm_down_2( PLAYER_WORK *w ) ;
static void dm_down_3( PLAYER_WORK *w ) ;
static void dm_down_4( PLAYER_WORK *w ) ;
static void dm_down_5( PLAYER_WORK *w ) ;
static void dm_slide( PLAYER_WORK *w ) ;
static void dm_slide_1( PLAYER_WORK *w ) ;
static void dm_slide_2( PLAYER_WORK *w ) ;
static void dm_piyo( PLAYER_WORK *w ) ;
static int piyo_sw_ck( PLAYER_WORK *w ) ;
static void dm_crumple( PLAYER_WORK *w ) ;
static void dm_crumple_0( PLAYER_WORK *w ) ;
static void dm_crumple_1( PLAYER_WORK *w ) ;
static void dm_anime( PLAYER_WORK *w ) ;
static void dm_catch( PLAYER_WORK *w ) ;
static void dm_catch_0( PLAYER_WORK *w ) ;
static void dm_catch_1( PLAYER_WORK *w ) ;
static void dm_end_set( PLAYER_WORK *w ) ;
static void dm_rl_set( PLAYER_WORK *w ) ;
static void dm_ko_down( PLAYER_WORK *w ) ;
static void dm_ko_set( PLAYER_WORK *w ) ;
static void catch_00( PLAYER_WORK *w ) ;
static void catch_01( PLAYER_WORK *w ) ;
static void catch_02( PLAYER_WORK *w ) ;
static void catch_03( PLAYER_WORK *w ) ;
static void catch_rl_set( PLAYER_WORK *w ) ;
static void caught_00( PLAYER_WORK *w ) ;
static void caught_01( PLAYER_WORK *w ) ;
static void caught_02( PLAYER_WORK *w ) ;
static void escape_set( PLAYER_WORK *w ) ;
static void win_00( PLAYER_WORK *w ) ;
static void win_01( PLAYER_WORK *w ) ;
static void win_02( PLAYER_WORK *w ) ;
static void win_03( PLAYER_WORK *w ) ;
static void timeover_00( PLAYER_WORK *w ) ;
static void timeover_01( PLAYER_WORK *w ) ;
static void timeover_02( PLAYER_WORK *w ) ;
static void timeover_03( PLAYER_WORK *w ) ;
static void ko_00( PLAYER_WORK *w ) ;
static void ko_01( PLAYER_WORK *w ) ;
static void start_00( PLAYER_WORK *w ) ;
static void start_01( PLAYER_WORK *w ) ;
static void start_02( PLAYER_WORK *w ) ;
static int turn_ck( PLAYER_WORK *w ) ;
static void turn_set( PLAYER_WORK *w ) ;
static void crouch_set( PLAYER_WORK *w ) ;
static void crouch_end_set( PLAYER_WORK *w ) ;
static int catch_req_buf_ck( PLAYER_WORK *w ) ;
static int atck_buf_ck( PLAYER_WORK *w ) ;
static void nml_14_set( PLAYER_WORK *w ) ;
static int dash_ck( PLAYER_WORK *w ) ;
static void dash_set( PLAYER_WORK *w ) ;
static int back_dash_ck( PLAYER_WORK *w ) ;
static void back_dash_set( PLAYER_WORK *w ) ;
static int dm_back_move( PLAYER_WORK *w, Sint8 no ) ;

/* each routine_2 */
static void ( *nml_tbl[] )( PLAYER_WORK *w ) = {
	nml_00, nml_01, nml_02, nml_03, nml_04, nml_05, nml_06, nml_07,
	nml_07, nml_09, nml_10, nml_11, nml_12, nml_13, nml_14, nml_15,
	nml_16, nml_17, nml_18, nml_19,
} ;

/* the animation of each reaction */
static const Uint8 dm_char_tbl[50] = {
	1, 2, 3, 1, 2, 3, 4, 5, 6, 7, 8, 9, 24, 19, 23, 19, 3, 6, 34, 3, 6, 19, 3, 6, 19,
	19, 33, 19, 29, 32, 46, 33, 27, 47, 48, 3, 6, 6, 19, 1, 3, 6, 19, 1, 1, 1, 1, 1, 6, 3,
} ;

/* the animation of a fall, by its kind */
static const Uint8 dm_fall_tbl[16] = {
	38, 39, 39, 38, 38, 38, 38, 38, 37, 37, 37, 36, 36, 36, 36, 36,
} ;

static const Uint8 unused_tbl[4] = { 48, 60, 64, 68 } ;	/* not used */

/****************************************************************/
/*			A fighter's debug screens: its groove and what it	*/
/*			may do, the last hit, and its work					*/
/****************************************************************/
void pl_debug_disp( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	HIT_DATA *hd ;
	HIT_DATA *ad ;
	int pow ;

	if( dbg_flag_ck( 0, 13 ) ){
		nlLocate( w->pl_index * 35 + 5, 15 ) ;
		nlPrintColor( 0xff00ff00 ) ;
		switch( w->groove_no ){
		case 0:
			nlPrintf( "C_GROOVE\n" ) ;
			break ;
		case 1:
			nlPrintf( "A_GROOVE\n" ) ;
			break ;
		case 2:
			nlPrintf( "P_GROOVE\n" ) ;
			break ;
		case 3:
			nlPrintf( "S_GROOVE\n" ) ;
			break ;
		case 4:
			nlPrintf( "N_GROOVE\n" ) ;
			break ;
		case 5:
			nlPrintf( "K_GROOVE\n" ) ;
			break ;
		case 6:
			nlPrintf( "o1_GROOVE\n" ) ;
			break ;
		case 7:
			nlPrintf( "o2_GROOVE\n" ) ;
			break ;
		default:
			nlPrintColor( 0xffff0000 ) ;
			nlPrintf( "UNKNOWN\n" ) ;
			break ;
		}
		nlPrintf( "\n" ) ;
		nlPrintColor( 0xff00ff00 ) ;
		switch( w->groove_type ){
		case 0:
			nlPrintf( "C_GAUGE\n" ) ;
			break ;
		case 1:
			nlPrintf( "A_GAUGE\n" ) ;
			break ;
		case 2:
			nlPrintf( "P_GAUGE\n" ) ;
			break ;
		case 3:
			nlPrintf( "S_GAUGE\n" ) ;
			break ;
		case 4:
			nlPrintf( "N_GAUGE\n" ) ;
			break ;
		case 5:
			nlPrintf( "K_GAUGE\n" ) ;
			break ;
		case -1:
			nlPrintf( "NO_GAUGE\n" ) ;
			break ;
		default:
			nlPrintColor( 0xffff0000 ) ;
			nlPrintf( "UNKNOWN\n" ) ;
			break ;
		}
		if( w->dash_type == 1 ){
			nlPrintColor( 0xff00ff00 ) ;
			nlPrintf( "DASH         OK\n" ) ;
		} else {
			nlPrintColor( 0xffcc0000 ) ;
			nlPrintf( "DASH         NG\n" ) ;
		}
		if( w->dash_type == -1 ){
			nlPrintColor( 0xff00ff00 ) ;
			nlPrintf( "RUN          OK\n" ) ;
		} else {
			nlPrintColor( 0xffcc0000 ) ;
			nlPrintf( "RUN          NG\n" ) ;
		}
		if( w->small_jump_ok == 1 ){
			nlPrintColor( 0xff00ff00 ) ;
			nlPrintf( "SMALL JUMP   OK\n" ) ;
		} else {
			nlPrintColor( 0xffcc0000 ) ;
			nlPrintf( "SMALL JUMP   NG\n" ) ;
		}
		if( w->air_guard_ok == 1 ){
			nlPrintColor( 0xff00ff00 ) ;
			nlPrintf( "AIR GUARD    OK\n" ) ;
		} else {
			nlPrintColor( 0xffcc0000 ) ;
			nlPrintf( "AIR GUARD    NG\n" ) ;
		}
		if( w->down_escape_ok == 1 ){
			nlPrintColor( 0xff00ff00 ) ;
			nlPrintf( "DOWN ESCAPE  OK\n" ) ;
		} else {
			nlPrintColor( 0xffcc0000 ) ;
			nlPrintf( "DOWN ESCAPE  NG\n" ) ;
		}
		if( w->down_delay_ok == 1 ){
			nlPrintColor( 0xff00ff00 ) ;
			nlPrintf( "DOWN DELAY   OK\n" ) ;
		} else {
			nlPrintColor( 0xffcc0000 ) ;
			nlPrintf( "DOWN DELAY   NG\n" ) ;
		}
		if( w->roll_type == 1 ){
			nlPrintColor( 0xff00ff00 ) ;
			nlPrintf( "ROLL         OK\n" ) ;
		} else {
			nlPrintColor( 0xffcc0000 ) ;
			nlPrintf( "ROLL         NG\n" ) ;
		}
		if( w->roll_type == -1 ){
			nlPrintColor( 0xff00ff00 ) ;
			nlPrintf( "SAKE         OK\n" ) ;
		} else {
			nlPrintColor( 0xffcc0000 ) ;
			nlPrintf( "SAKE         NG\n" ) ;
		}
		if( w->chain_combo_ok == 1 ){
			nlPrintColor( 0xff00ff00 ) ;
			nlPrintf( "CHAIN COMBO  OK\n" ) ;
		} else {
			nlPrintColor( 0xffcc0000 ) ;
			nlPrintf( "CHAIN COMBO  NG\n" ) ;
		}
		if( w->air_chain_ok == 1 ){
			nlPrintColor( 0xff00ff00 ) ;
			nlPrintf( "AIR CHAIN    OK\n" ) ;
		} else {
			nlPrintColor( 0xffcc0000 ) ;
			nlPrintf( "AIR CHAIN    NG\n" ) ;
		}
		if( w->blocking_ok == 1 ){
			nlPrintColor( 0xff00ff00 ) ;
			nlPrintf( "BLOCKING     OK\n" ) ;
		} else {
			nlPrintColor( 0xffcc0000 ) ;
			nlPrintf( "BLOCKING     NG\n" ) ;
		}
		if( w->just_defence_ok == 1 ){
			nlPrintColor( 0xff00ff00 ) ;
			nlPrintf( "JUST DEFENCE OK\n" ) ;
		} else {
			nlPrintColor( 0xffcc0000 ) ;
			nlPrintf( "JUST DEFENCE NG\n" ) ;
		}
		if( w->gc_attack_ok == 1 ){
			nlPrintColor( 0xff00ff00 ) ;
			nlPrintf( "GC ATTACK    OK\n" ) ;
		} else {
			nlPrintColor( 0xffcc0000 ) ;
			nlPrintf( "GC ATTACK    NG\n" ) ;
		}
		if( w->gc_roll_ok == 1 ){
			nlPrintColor( 0xff00ff00 ) ;
			nlPrintf( "GC ROLL      OK\n" ) ;
		} else {
			nlPrintColor( 0xffcc0000 ) ;
			nlPrintf( "GC ROLL      NG\n" ) ;
		}
		if( w->all_cancel_ok == 1 ){
			nlPrintColor( 0xff00ff00 ) ;
			nlPrintf( "ALL CANCEL   OK\n" ) ;
		} else {
			nlPrintColor( 0xffcc0000 ) ;
			nlPrintf( "ALL CANCEL   NG\n" ) ;
		}
		if( w->super_cancel_ok == 1 ){
			nlPrintColor( 0xff00ff00 ) ;
			nlPrintf( "SUPER CANCEL OK\n" ) ;
		} else {
			nlPrintColor( 0xffcc0000 ) ;
			nlPrintf( "SUPER CANCEL NG\n" ) ;
		}
	}
	if( dbg_flag_ck( 0, 9 ) ){
		nlLocate( 25, 10 ) ;
		if( hit_damage[w->pl_index] < 0 ){
			nlPrintf( "DAMAGE      = %6x(%6d) NoDeath\n", hit_damage[w->pl_index], hit_damage[w->pl_index] ) ;
		} else {
			nlPrintf( "DAMAGE      = %6x(%6d)\n", hit_damage[w->pl_index], hit_damage[w->pl_index] ) ;
		}
		nlPrintf( "GUARD(ADJ)  = %6x(%6d)\n", guard_adj, guard_adj ) ;
		nlPrintf( "GUARD(ORG)  = %6x(%6d)\n", guard_org, guard_org ) ;
		hd = hit_data_p[w->pl_index] ;
		switch( hd->kind_of_waza ){
		case WAZA_NORMAL:
			nlPrintColor( 0xffffffff ) ;
			break ;
		case WAZA_SPECIAL:
			nlPrintColor( 0xff00ff00 ) ;
			break ;
		case WAZA_SUPER:
			nlPrintColor( 0xffff0000 ) ;
			break ;
		case WAZA_NODEATH:
			nlPrintColor( 0xff888888 ) ;
			break ;
		}
		nlLocate( w->pl_index * 35 + 5, 15 ) ;
#ifdef CVS2_REV2
		nlPrintf( "GC_1st     = %2x\n", w->gc_1st ) ;
#endif
		nlPrintf( "DAMAGE MAX = %6x(%6d)\n", w->vital_max, w->vital_max ) ;
		nlPrintf( "DAMAGE NEW = %6x(%6d)\n", w->vitality, w->vitality ) ;
		nlPrintf( "KIZETU MAX = %6x(%6d)\n", w->stun_max, w->stun_max ) ;
		nlPrintf( "KIZETU NEW = %6x(%6d)\n", w->stun_point, w->stun_point ) ;
		if( w->routine_0 == 1 && w->routine_1 == 1 && w->routine_2 == 1 && w->dam_r_no == 6 ){
			nlPrintf( "KIZETU TIME= %6x(%6d)\n", w->timer, w->timer ) ;
		} else {
			nlPrintf( "KIZETU TIME=      0(     0)\n" ) ;
		}
		nlPrintf( "GUARD  MAX = %6x(%6d)\n", w->guard_max, w->guard_max ) ;
		nlPrintf( "GUARD  NEW = %6x(%6d)\n", w->guard_point, w->guard_point ) ;
		nlPrintf( "AUTO GUARD = %6x(%6d)\n", auto_guard[w->pl_index], auto_guard[w->pl_index] ) ;
		nlPrintf( "\n" ) ;
		nlPrintf( "TOTAL      = %6x(%6d)\n", total_damage[w->pl_index], total_damage[w->pl_index] ) ;
		nlPrintf( "\n" ) ;
		if( em->combo_dm_cnt > 1 ) nlPrintf( "%2d Hit Combo\n\n", em->combo_dm_cnt ) ;
		else nlPrintf( "\n\n" ) ;
		if( hd->atck_pow & 0x80 ){
			nlPrintf( "ATCK_POW   = %6x(%6d) NoDeath\n", hd->atck_pow & 0x7f, ( hd->atck_pow & 0x7f ) * 100 ) ;
		} else {
			nlPrintf( "ATCK_POW   = %6x(%6d)\n", hd->atck_pow, hd->atck_pow * 100 ) ;
		}
		ad = &w->hit_data_tbl[w->cg_adrs->atck_no] ;
		if( w->cg_adrs->atck_no ) nlPrintf( "ATCK_TYPE  = %6d\n\n", ad->atck_type ) ;
		else nlPrintf( "ATCK_TYPE  =      0\n\n" ) ;
		nlPrintf( "PIYO_PNT   = %x\n", hd->piyo_pnt ) ;
		if( hd->kezuri ) nlPrintf( "Kezuri     = ON\n" ) ;
		else nlPrintf( "Kezuri     = NG\n" ) ;
		if( ( hd->guard_ng & 1 ) == 0 ) nlPrintf( "Nml Guard  = OK" ) ;
		else nlPrintf( "Nml Guard  = NG" ) ;
		if( ( hd->block_ng & 1 ) == 0 ) nlPrintf( "   Nml Block  = OK\n" ) ;
		else nlPrintf( "   Nml Block  = NG\n" ) ;
		if( ( hd->guard_ng & 2 ) == 0 ) nlPrintf( "Sit Guard  = OK" ) ;
		else nlPrintf( "Sit Guard  = NG" ) ;
		if( ( hd->block_ng & 2 ) == 0 ) nlPrintf( "   Sit Block  = OK\n" ) ;
		else nlPrintf( "   Sit Block  = NG\n" ) ;
		if( ( hd->guard_ng & 4 ) == 0 ) nlPrintf( "Jmp Guard  = OK" ) ;
		else nlPrintf( "Jmp Guard  = NG" ) ;
		if( ( hd->block_ng & 4 ) == 0 ) nlPrintf( "   Jmp Block  = OK\n" ) ;
		else nlPrintf( "   Jmp Block  = NG\n" ) ;
		nlPrintf( "Max Combo  = %x\n", hd->max_combo ) ;
		nlPrintf( "Tobi Cnt   = %x\n", w->tobi_cnt ) ;
		nlPrintf( "\n" ) ;
		nlPrintf( "HIT  NO     = %4X\n", w->cg_adrs->hit_no ) ;
		nlPrintf( "ATCK NO     = %4X\n", w->cg_adrs->atck_no ) ;
		nlPrintf( "HS_CANCEL   = %2X\n", w->frame_act->hs_cancel ) ;
		nlPrintf( "YOKE NO     = %2X\n", w->frame_act->yoke_no ) ;
		nlPrintf( "PL_SP_KIND  = %4x\n", w->pl_sp_kind ) ;
		nlPrintf( "DAMAGE_VEC  = %4x\n", w->damage_vec ) ;
		if( w->cancel_flag ) nlPrintf( "CANCEL     = OK\n" ) ;
		else nlPrintf( "CANCEL     = NG\n" ) ;
		if( w->sp_cancel_flag ) nlPrintf( "SP_CANCEL  = OK\n" ) ;
		else nlPrintf( "SP_CANCEL  = NG\n" ) ;
		nlPrintf( "HS_TIMER  = %2X\n", w->hit_stop ) ;
		nlPrintf( "HS_TIMER2 = %2X\n", w->hit_stop2 ) ;
		nlPrintf( "ATCK LEVEL= %2X\n", w->atck_level ) ;
		nlPrintf( "CHAIN SW  = %2X\n", w->chain_sw ) ;
		if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 5 && w->pl_sw.on & ( KEY_LP | KEY_LK ) ){
			if( w->cg_type < 0 ) nlPrintf( "RAPID      = OK\n" ) ;
			else nlPrintf( "RAPID      = NG\n" ) ;
		} else {
			nlPrintf( "RAPID      = NG\n" ) ;
		}
		nlPrintf( "\n" ) ;
		nlPrintColor( 0xffffffff ) ;
		if( w->muteki_timer || w->muteki_flag || w->roll_muteki_timer || w->cc_muteki_timer ){
			nlPrintColor( 0xffff0000 ) ;
			nlPrintf( "Invincible\n" ) ;
			nlPrintColor( 0xffffffff ) ;
		} else {
			nlPrintf( "Invincible\n" ) ;
		}
		if( w->muteki_timer || w->muteki_flag || w->cc_muteki_timer || w->catch_ng_timer || w->frame_box->catch_box == 0 ){
			nlPrintColor( 0xffff0000 ) ;
			nlPrintf( "Catch Invincible\n" ) ;
			nlPrintColor( 0xffffffff ) ;
		} else {
			nlPrintf( "Catch Invincible\n" ) ;
		}
		if( w->jump_flag ) nlPrintf( "Jump\n\n" ) ;
		else nlPrintf( "Land\n\n" ) ;
		nlPrintf( "Super Gauge= %6d\n", w->gauge ) ;
		nlPrintf( "Groove PNT = %6d\n", w->gp_point ) ;
	}
	if( dbg_flag_ck( 0, 12 ) == 0 ) return ;
	nlLocate( w->pl_index * 40 + 1, 3 ) ;
	nlPrintColor( 0xff00ff00 ) ;
	switch( w->groove_no ){
	case 0:
		nlPrintf( "C_GROOVE\n" ) ;
		break ;
	case 1:
		nlPrintf( "A_GROOVE\n" ) ;
		break ;
	case 2:
		nlPrintf( "P_GROOVE\n" ) ;
		break ;
	case 3:
		nlPrintf( "S_GROOVE\n" ) ;
		break ;
	case 4:
		nlPrintf( "N_GROOVE\n" ) ;
		break ;
	case 5:
		nlPrintf( "K_GROOVE\n" ) ;
		break ;
	case 6:
		nlPrintf( "o1_GROOVE\n" ) ;
		break ;
	case 7:
		nlPrintf( "o2_GROOVE\n" ) ;
		break ;
	}
	if( w->dizzy_flag ) nlPrintColor( 0xffff0000 ) ;
	else nlPrintColor( 0xffffffff ) ;
	if( reversal_timer[w->pl_index] ){
		reversal_timer[w->pl_index] -- ;
		nlPrintColor( 0xffff0000 ) ;
		nlPrintf( "REVERSAL!\n" ) ;
		nlPrintColor( 0xffffffff ) ;
	} else {
		nlPrintf( "\n" ) ;
	}
	if( em->combo_dm_cnt > 1 ) nlPrintf( "%2d Hit Combo\n", em->combo_dm_cnt ) ;
	else nlPrintf( "\n" ) ;
	nlPrintColor( 0xff00ff00 ) ;
	switch( w->em_mode ){
	case 0:
		nlPrintf( "TAIKI\n" ) ;
		break ;
	case 1:
		nlPrintf( "ATCK\n" ) ;
		break ;
	case 2:
		nlPrintf( "YOKE\n" ) ;
		break ;
	case 3:
		nlPrintf( "EYE\n" ) ;
		break ;
	default:
		nlPrintf( "PL\n" ) ;
		break ;
	}
	nlPrintColor( 0xffffffff ) ;
	if( w->cpu_flag == 0 ){
		nlPrintf( "GUARD     = %X\n", w->cg_adrs->guard ) ;
		nlPrintf( "WIN FLAG  = %X\n", w->win_flag ) ;
		nlPrintf( "YOKE_No   = %X\n", w->frame_act->yoke_no ) ;
		nlPrintf( "GP_POINT  = %d\n", w->gp_point ) ;
		nlPrintf( "SCORE     = %d\n", w->score ) ;
		nlPrintf( "GP_PENALTY= %X\n", gp_penalty[w->pl_index] ) ;
		nlPrintf( "GP_HP_MAX = %X\n", gp_hp_max[w->pl_index] ) ;
		nlPrintf( "GP_HP_MIN = %X\n", gp_hp_min[w->pl_index] ) ;
		nlPrintf( "GP_G_TIMER= %X\n", gp_g_timer[w->pl_index] ) ;
	} else {
		nlPrintf( "EM_R_TOP  = %X\n", w->em_r_top ) ;
		nlPrintf( "EM_READ   = %X\n", w->em_read ) ;
		nlPrintf( "EM_TAIKI  = %X\n", w->em_taiki ) ;
		nlPrintf( "EM_ATCK   = %X\n", w->em_atck ) ;
		nlPrintf( "EM_YOKE   = %X\n", w->em_yoke ) ;
		nlPrintf( "EM_EYE    = %X\n", w->em_eye ) ;
		nlPrintf( "EM_R_NO   = %2X %2X %2X %2X\n", w->em_r_no_0, w->em_r_no_1, w->em_r_no_2, w->em_r_no_3 ) ;
		nlPrintf( "EM_R_BUFF0= %X\n", w->em_r_buff0 ) ;
		nlPrintf( "EM_R_BUFF2= %X\n", w->em_r_buff2 ) ;
		nlPrintf( "EM_R_BUFF4= %X\n", w->em_r_buff4 ) ;
		nlPrintf( "EM_R_BUFF6= %X\n", w->em_r_buff6 ) ;
		nlPrintf( "EM_TIMER  = %X\n", w->em_timer ) ;
	}
	nlPrintf( "SP_GAUGE_T= %4x\n", w->sp_gauge_timer ) ;
	nlPrintf( "KABE_FLAG = %4x\n", w->kabe_flag ) ;
	nlPrintf( "jump_flag = %4d\n", w->jump_flag ) ;
	nlPrintf( "down_flag = %4d\n", w->down_flag ) ;
	nlPrintf( "TIMER0    = %4d\n", w->timer0 ) ;
	nlPrintf( "TIMER1    = %4d\n", w->timer1 ) ;
	nlPrintf( "TIMER     = %4d\n", w->timer ) ;
	nlPrintf( "PL TYPE   = %3X\n", w->pl_type ) ;
	nlPrintf( "DIR       = %2X\n", w->dir ) ;
	nlPrintf( "CHR_DIR   = %2X\n", w->rl_flag ) ;
	nlPrintf( "PL_CHR_DIR= %2X\n", w->rl_waza ) ;
	nlPrintf( "STAND     = %2X\n", w->stand_flag ) ;
	nlPrintf( "POS_X     = %4x.%4x\n", w->xyz.x.w.h, w->xyz.x.w.l ) ;
	nlPrintf( "POS_X     = %4f\n", w->pos.x ) ;
	nlPrintf( "LAND_POS  = %4x\n", w->ground_y ) ;
	nlPrintf( "POS_Y     = %4x.%4x\n", w->xyz.y.w.h, w->xyz.y.w.l ) ;
	nlPrintf( "POS_Y     = %4f\n", w->pos.y ) ;
	nlPrintf( "RATE_X    = %4x\n", w->rate_x ) ;
	nlPrintf( "RATE_Y    = %4x\n", w->rate_y ) ;
	nlPrintf( "RATE_GX   = %4x\n", w->rate_gx ) ;
	nlPrintf( "RATE_GY   = %4x\n", w->rate_gy ) ;
	nlPrintf( "CHR00:01  = %2x %2x\n", w->cg_prm, w->cg_type ) ;
	nlPrintf( "PL_SP_KIND= %4x\n", w->pl_sp_kind ) ;
	nlPrintf( "ROUTINE  = %02X %02X %02X %02X\n\n", w->routine_0, w->routine_1, w->routine_2, w->routine_3 ) ;
	nlPrintf( "DAM_R_NO = %02X\n", w->dam_r_no ) ;
	nlPrintf( "DAM_TYPE = %02X\n", w->dam_type ) ;
	nlPrintf( "\n" ) ;
	nlPrintf( "BLOCK NML= %02X %02X\n", w->block_nml, w->block_nml_ng ) ;
	nlPrintf( "BLOCK SIT= %02X %02X\n", w->block_sit, w->block_sit_ng ) ;
	nlPrintf( "BLOCK JMP= %02X %02X\n", w->block_jmp, w->block_jmp_ng ) ;
	nlPrintf( "JD    NML= %02X %02X\n", w->jd_nml, w->jd_nml_ng ) ;
	nlPrintf( "JD    SIT= %02X %02X\n", w->jd_sit, w->jd_sit_ng ) ;
	nlPrintf( "JD    JMP= %02X %02X\n", w->jd_jmp, w->jd_jmp_ng ) ;
	nlPrintColor( 0xffffffff ) ;
}

/****************************************************************/
/*			A fighter's timers run down, by the frame			*/
/****************************************************************/
void pl_timer_dec( PLAYER_WORK *w )
{
	if( w->shot_out_cnt < 0 ) w->shot_out_cnt = 0 ;
	if( pl_sa_freeze_ck() == 0 && w->hit_stop == 0 && w->hit_stop2 == 0 ){
		if( w->auto_block_timer != 0 ) w->auto_block_timer -- ;
		if( w->auto_jd_timer != 0 ) w->auto_jd_timer -- ;
		if( w->block_nml != 0 ) w->block_nml -- ;
		if( w->block_nml_ng != 0 ) w->block_nml_ng -- ;
		if( w->block_sit != 0 ) w->block_sit -- ;
		if( w->block_sit_ng != 0 ) w->block_sit_ng -- ;
		if( w->block_jmp != 0 ) w->block_jmp -- ;
		if( w->block_jmp_ng != 0 ) w->block_jmp_ng -- ;
		if( w->jd_nml_ng != 0 ) w->jd_nml_ng -- ;
		if( w->jd_nml != 0 ) w->jd_nml -- ;
		if( w->jd_sit_ng != 0 ) w->jd_sit_ng -- ;
		if( w->jd_sit != 0 ) w->jd_sit -- ;
		if( w->jd_jmp_ng != 0 ) w->jd_jmp_ng -- ;
		if( w->jd_jmp != 0 ) w->jd_jmp -- ;
	}
	if( w->unk_1a7 != 0 ) w->unk_1a7 -- ;
	if( w->orig_combo_timer != 0 ){
		if( w->routine_1 == 0 && w->routine_2 == 8 ){
			w->gauge = 0 ;
		} else if( -- w->orig_combo_wait == 0 ){
			w->orig_combo_wait = 3 ;
			w->orig_combo_timer -- ;
			if( w->orig_combo_timer <= 0 ){
				w->chain_sw = 0 ;
				w->orig_combo_timer = 0 ;
			}
			w->gauge = w->orig_combo_timer ;
		}
	}
	if( w->muteki_timer != 0 ) w->muteki_timer -- ;
	if( w->cc_muteki_timer != 0 ) w->cc_muteki_timer -- ;
	if( w->roll_muteki_timer != 0 ) w->roll_muteki_timer -- ;
	if( w->reversal_ok != 0 ) w->reversal_ok -- ;
	if( w->hit_stop == 0 && w->hit_stop2 == 0 ){
		if( w->guard_break_timer != 0 && w->jump_flag == 0 ){
			w->guard_break_timer -- ;
			if( w->guard_break_timer <= 0 ){
				w->guard_break_timer = 0 ;
				w->guard_break_flag = 0 ;
			}
		}
		if( w->juggle_timer != 0 ) w->juggle_timer -- ;
		if( w->catch_ng_timer != 0 ) w->catch_ng_timer -- ;
	}
	if( w->stun_reset_timer != 0 && -- w->stun_reset_timer <= 0 ) w->stun_point = 0 ;
#ifdef TARGET_DC
	if( Sys->guard_gauge_mode[w->pl_index] == 0 )
#endif
	if( w->vitality >= 0 ){
		if( w->guard_rec_wait != 0 ){
			w->guard_rec_wait -- ;
		} else if( w->guard_rec_timer != 0 ){
			if( -- w->guard_rec_timer == 0 ){
				w->guard_point ++ ;
				if( w->guard_point < w->guard_max ) pl_guard_lv_set( w ) ;
			}
		}
	}
	w->quake_x = 0 ;
	if( w->dm_quake != 0 ){
		w->dm_quake -- ;
		if( w->dm_quake & 1 ) w->quake_x = 1 ;
		else w->quake_x = -1 ;
	}
}

/****************************************************************/
/*			How far it is from the opponent's push box			*/
/****************************************************************/
void pl_em_len_set( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	HIT_BOX box ;
	Sint16 x, ex ;

	if( !w->be_flag ) return ;
	if( em->frame_box->push_box != 0 ){
		box = em->push_box_tbl[em->frame_box->push_box] ;
		ex = box.x ;
		x = -box.w ;
		if( w->rl_waza != 1 ){
			ex = -ex ;
			x = -x ;
		}
		ex += x ;
		ex += em->xyz.x.w.h ;
		ex -= w->xyz.x.w.h ;
	} else {
		ex = em->xyz.x.w.h - w->xyz.x.w.h ;
	}
	if( ex < 0 ) ex = -ex ;
	w->em_dist = ex ;
}

/****************************************************************/
/*			The opponent's dm_atck_type cleared while no attack	*/
/*			is out												*/
/****************************************************************/
void pl_em_dm_atck_clear( PLAYER_WORK *w )
{
	PLAYER_WORK *em ;

	if( w->be_flag != 0 && w->cg_adrs->atck_no == 0 ){
		em = w->em_w ;
		em->dm_atck_type = 0 ;
	}
}

/****************************************************************/
/*			A fighter's free moves, by routine_2				*/
/****************************************************************/
void pl_nml( PLAYER_WORK *w )
{
	if( w->hit_stop != 0 || w->hit_stop2 ){
		if( w->hit_stop2 != 0 ){
			w->hit_stop2 -- ;
			if( w->hit_stop ) w->hit_stop -- ;
			pl_char_move2( w ) ;
		} else if( w->hit_stop != 0 ){
			w->hit_stop -- ;
			pl_char_move1( w ) ;
		}
		w->chain_sw = w->chain_sw | w->pl_sw.on ;
	} else {
		if( w->cpu_flag != 0 ){
			if( Sys->fight_stop == 0 || Sys->time_over == 0 || Sys->join_flag == 0 ){
				if( w->routine_2 != 9 && w->routine_2 != 10 && w->routine_2 != 14 && w->routine_2 != 12
				 && w->routine_2 != 19 && w->routine_2 != 13 && w->routine_2 != 15 && w->routine_2 != 17
				 && w->routine_2 != 18 ){
					cpu_move( w ) ;
					if( w->routine_0 == 1 && w->routine_1 == 2 ){
						pl_act_move( w ) ;
						return ;
					}
				}
			}
		}
		nml_tbl[w->routine_2]( w ) ;
	}
	pl_scr_end_set( w ) ;
}

/*==============================================================*/
/*	Nothing after a fighter's move (pl_act_move)				*/
/*==============================================================*/
void pl_act_after( PLAYER_WORK *w )
{
}

/*==============================================================*/
/*	routine_2 0: standing										*/
/*==============================================================*/
static void nml_00( PLAYER_WORK *w )
{
	static void ( *nml_00_tbl[] )( PLAYER_WORK *w ) = { nml_00_0, nml_00_1, nml_00_2, nml_00_3 } ;

	w->escape_ng = 0 ;
	nml_00_tbl[w->routine_3]( w ) ;
}

static void nml_00_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->entrance_flag = 0 ;
	if( w->cpu_flag != 0 && w->stand_flag ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 1 ) ;
		nml_00_2( w ) ;
	} else {
		pl_char_set( w, 0, 0 ) ;
		nml_00_1( w ) ;
	}
}

static void nml_00_1( PLAYER_WORK *w )
{
	w->stand_flag = 0 ;
	if( Sys->time_over ){
		pl_judge_set( w ) ;
		return ;
	} else if( pl_finish_ck( w ) == 1 ){
		pl_finish_set( w ) ;
		return ;
	} else if( pl_stop_ck( w ) == 1 || Sys->fight_stop ){
		pl_char_move( w ) ;
		return ;
	} else if( turn_ck( w ) == 1 ){
		turn_set( w ) ;
		return ;
	} else if( w->cpu_flag ){
		pl_char_move( w ) ;
		return ;
	} else if( pl_roll_ck( w ) == 1 ){
		pl_roll_set( w ) ;
		return ;
	} else if( pl_charge_ck( w ) == 1 ){
		pl_charge_set( w ) ;
		return ;
	} else if( pl_catch_req_ck( w ) == 1 ){
		pl_catch_start( w ) ;
		return ;
	} else if( pl_nml_atck_ck( w ) == 1 ){
		pl_nml_atck_set( w ) ;
		return ;
	} else if( pl_crouch_walk_ck( w ) == 1 ){
		pl_crouch_walk_set( w ) ;
		return ;
	} else if( pl_crouch_ck( w ) == 1 ){
		crouch_set( w ) ;
		return ;
	} else if( pl_jump_ck( w ) == 1 ){
		pl_hit_jump_set( w ) ;
		return ;
	} else if( pl_guard_ck( w ) == 1 ){
		pl_guard_set( w ) ;
		return ;
	} else if( pl_walk_ck( w ) == 1 ){
		pl_walk_set( w ) ;
		return ;
	} else if( dash_ck( w ) == 1 ){
		dash_set( w ) ;
		return ;
	} else if( back_dash_ck( w ) == 1 ){
		back_dash_set( w ) ;
		return ;
	} else pl_char_move( w ) ;
}

static void nml_00_2( PLAYER_WORK *w )
{
	w->stand_flag = 1 ;
	if( Sys->time_over ){
		pl_judge_set( w ) ;
		return ;
	} else if( pl_finish_ck( w ) == 1 ){
		pl_finish_set( w ) ;
		return ;
	} else if( pl_stop_ck( w ) == 1 ){
		pl_char_move( w ) ;
		return ;
	} else if( turn_ck( w ) == 1 ){
		turn_set( w ) ;
		return ;
	} else if( w->cpu_flag != 0 ){
		pl_char_move( w ) ;
		return ;
	} else if( pl_roll_ck( w ) == 1 ){
		pl_roll_set( w ) ;
		return ;
	} else if( pl_charge_ck( w ) == 1 ){
		pl_charge_set( w ) ;
		return ;
	} else if( pl_catch_req_ck( w ) == 1 ){
		pl_catch_start( w ) ;
		return ;
	} else if( pl_nml_atck_ck( w ) == 1 ){
		pl_nml_atck_set( w ) ;
		return ;
	} else if( pl_crouch_walk_ck( w ) == 1 ){
		pl_crouch_walk_set( w ) ;
		return ;
	} else if( pl_crouch_ck( w ) == 0 ){
		crouch_end_set( w ) ;
		return ;
	} else if( pl_guard_ck( w ) == 1 ){
		pl_guard_set( w ) ;
		return ;
	} else pl_char_move( w ) ;
}

static void nml_00_3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
}

/*==============================================================*/
/*	routine_2 1: crouching down and standing up					*/
/*==============================================================*/
static void nml_01( PLAYER_WORK *w )
{
	static void ( *nml_01_tbl[] )( PLAYER_WORK *w ) = { nml_01_0, nml_01_1, nml_01_2, nml_01_3 } ;

	w->escape_ng = 0 ;
	nml_01_tbl[w->routine_3]( w ) ;
}

static void nml_01_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->cpu_flag ) pl_char_set( w, 0, 7 ) ;
	nml_01_1( w ) ;
}

static void nml_01_1( PLAYER_WORK *w )
{
	if( Sys->time_over != 0 ){
		pl_judge_set( w ) ;
		return ;
	} else if( pl_finish_ck( w ) == 1 ){
		pl_finish_set( w ) ;
		return ;
	} else if( !w->cpu_flag ){
		/* the player's checks end with the CPU's, written in each arm */
		if( pl_roll_ck( w ) == 1 ){
			pl_roll_set( w ) ;
			return ;
		} else if( pl_charge_ck( w ) == 1 ){
			pl_charge_set( w ) ;
			return ;
		} else if( pl_catch_req_ck( w ) == 1 ){
			pl_catch_start( w ) ;
			return ;
		} else if( pl_nml_atck_ck( w ) == 1 ){
			pl_nml_atck_set( w ) ;
			return ;
		} else if( pl_jump_ck( w ) == 1 ){
			pl_hit_jump_set( w ) ;
			return ;
		} else if( pl_guard_ck( w ) == 1 ){
			pl_guard_set( w ) ;
			return ;
		} else if( pl_crouch_walk_ck( w ) == 1 ){
			pl_crouch_walk_set( w ) ;
			return ;
		} else if( pl_crouch_ck( w ) == 0 ){
			if( pl_walk_ck( w ) == 1 ){
				pl_walk_set( w ) ;
				return ;
			} else if( dash_ck( w ) == 1 ){
				dash_set( w ) ;
				return ;
			} else if( back_dash_ck( w ) == 1 ){
				back_dash_set( w ) ;
				return ;
			}
			w->routine_3 ++ ;
			pl_char_set( w, 0, ( Uint8 )w->cg_type + 4 ) ;
			return ;
		} else if( turn_ck( w ) == 1 ){
			turn_set( w ) ;
			return ;
		} else if( w->cg_end_flag < 0 ) pl_crouch_set( w ) ;
		else pl_char_move( w ) ;
		return ;
	} else if( turn_ck( w ) == 1 ){
		turn_set( w ) ;
		return ;
	} else if( w->cg_end_flag < 0 ) pl_crouch_set( w ) ;
	else pl_char_move( w ) ;
}
static void nml_01_2( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->cpu_flag ) pl_char_set( w, 0, 4 ) ;
	nml_01_3( w ) ;
}

static void nml_01_3( PLAYER_WORK *w )
{
	if( Sys->time_over != 0 ){
		pl_judge_set( w ) ;
		return ;
	} else if( pl_finish_ck( w ) == 1 ){
		pl_finish_set( w ) ;
		return ;
	} else if( !w->cpu_flag ){
		/* the player's checks end with the CPU's, written in each arm */
		if( pl_roll_ck( w ) == 1 ){
			pl_roll_set( w ) ;
			return ;
		} else if( pl_charge_ck( w ) == 1 ){
			pl_charge_set( w ) ;
			return ;
		} else if( pl_catch_req_ck( w ) == 1 ){
			pl_catch_start( w ) ;
			return ;
		} else if( pl_nml_atck_ck( w ) == 1 ){
			pl_nml_atck_set( w ) ;
			return ;
		} else if( pl_jump_ck( w ) == 1 ){
			pl_hit_jump_set( w ) ;
			return ;
		} else if( pl_guard_ck( w ) == 1 ){
			pl_guard_set( w ) ;
			return ;
		} else if( pl_crouch_ck( w ) == 1 ){
			w->routine_3 = 0 ;
			pl_char_set( w, 0, ( Uint8 )w->cg_type + 7 ) ;
			return ;
		} else if( dash_ck( w ) == 1 ){
			dash_set( w ) ;
			return ;
		} else if( back_dash_ck( w ) == 1 ){
			back_dash_set( w ) ;
			return ;
		} else if( turn_ck( w ) == 1 ){
			turn_set( w ) ;
			return ;
		} else if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
		else pl_char_move( w ) ;
		return ;
	} else if( turn_ck( w ) == 1 ){
		turn_set( w ) ;
		return ;
	} else if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else pl_char_move( w ) ;
}
/*==============================================================*/
/*	routine_2 2: walking, standing and crouching				*/
/*==============================================================*/
static void nml_02( PLAYER_WORK *w )
{
	static void ( *nml_02_tbl[] )( PLAYER_WORK *w ) = { nml_02_0, nml_02_1, nml_02_2, nml_02_3 } ;

	w->escape_ng = 0 ;
	nml_02_tbl[w->routine_3]( w ) ;
}

static void nml_02_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->stand_flag = 0 ;
	nml_02_walk( w ) ;
}

static void nml_02_walk( PLAYER_WORK *w )
{
	w->rl_flag = w->rl_waza ;
	if( w->dir == 0 ) pl_char_set( w, 0, 2 ) ;
	else pl_char_set( w, 0, 3 ) ;
	pl_walk_spd_set( w ) ;
	nml_02_1( w ) ;
}

static void nml_02_1( PLAYER_WORK *w )
{
	if( Sys->time_over != 0 ){
		pl_judge_set( w ) ;
		return ;
	} else if( pl_finish_ck( w ) == 1 ){
		pl_finish_set( w ) ;
		return ;
	} else if( pl_stop_ck( w ) == 1 ){
		pl_char_move( w ) ;
		return ;
	} else if( w->cpu_flag ){
		if( turn_ck( w ) == 1 ){
			nml_02_walk( w ) ;
			return ;
		} else if( w->em_dir != w->dir ){
			w->dir = w->em_dir ;
			nml_02_walk( w ) ;
			return ;
		}
		w->xyz.x.l += w->rate_x ;
		pl_char_move( w ) ;
		return ;
	} else {
		if( pl_roll_ck( w ) == 1 ){
			pl_roll_set( w ) ;
			return ;
		} else if( pl_charge_ck( w ) == 1 ){
			pl_charge_set( w ) ;
			return ;
		} else if( pl_catch_req_ck( w ) == 1 ){
			pl_catch_start( w ) ;
			return ;
		} else if( pl_nml_atck_ck( w ) == 1 ){
			pl_nml_atck_set( w ) ;
			return ;
		} else if( pl_jump_ck( w ) == 1 ){
			pl_hit_jump_set( w ) ;
			return ;
		} else if( pl_guard_ck( w ) == 1 ){
			pl_guard_set( w ) ;
			return ;
		} else if( pl_crouch_walk_ck( w ) == 1 ){
			pl_crouch_walk_set( w ) ;
			return ;
		} else if( pl_crouch_ck( w ) == 1 ){
			crouch_set( w ) ;
			return ;
		} else if( pl_walk_ck( w ) == 0 ){
			pl_nml_set( w ) ;
			return ;
		} else if( dash_ck( w ) == 1 ){
			dash_set( w ) ;
			return ;
		} else if( back_dash_ck( w ) == 1 ){
			back_dash_set( w ) ;
			return ;
		} else if( turn_ck( w ) == 1 ){
			turn_set( w ) ;
			return ;
		} else pl_walk_move( w ) ;
	}
	pl_char_move( w ) ;
}

static void nml_02_2( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->stand_flag = 1 ;
	nml_02_cwalk( w ) ;
}

static void nml_02_cwalk( PLAYER_WORK *w )
{
	w->rl_flag = w->rl_waza ;
	pl_walk_spd_set( w ) ;
	nml_02_3( w ) ;
}

static void nml_02_3( PLAYER_WORK *w )
{
	if( Sys->time_over != 0 ){
		pl_judge_set( w ) ;
		return ;
	} else if( pl_finish_ck( w ) == 1 ){
		pl_finish_set( w ) ;
		return ;
	} else if( pl_stop_ck( w ) == 1 ){
		pl_char_move( w ) ;
		return ;
	} else if( w->cpu_flag ){
		if( turn_ck( w ) == 1 ){
			nml_02_cwalk( w ) ;
			return ;
		} else if( w->em_dir != w->dir ){
			w->dir = w->em_dir ;
			nml_02_cwalk( w ) ;
			return ;
		}
		w->xyz.x.l += w->rate_x ;
		pl_char_move( w ) ;
		return ;
	} else {
		if( pl_roll_ck( w ) == 1 ){
			pl_roll_set( w ) ;
			return ;
		} else if( pl_charge_ck( w ) == 1 ){
			pl_charge_set( w ) ;
			return ;
		} else if( pl_catch_req_ck( w ) == 1 ){
			pl_catch_start( w ) ;
			return ;
		} else if( pl_nml_atck_ck( w ) == 1 ){
			pl_nml_atck_set( w ) ;
			return ;
		} else if( pl_jump_ck( w ) == 1 ){
			pl_hit_jump_set( w ) ;
			return ;
		} else if( pl_guard_ck( w ) == 1 ){
			pl_guard_set( w ) ;
			return ;
		} else if( pl_crouch_walk_ck( w ) == 0 ){
			pl_crouch_set( w ) ;
			return ;
		} else if( pl_crouch_ck( w ) == 0 ){
			crouch_end_set( w ) ;
			return ;
		} else if( pl_walk_ck( w ) == 1 ){
			pl_walk_set( w ) ;
			return ;
		} else if( dash_ck( w ) == 1 ){
			dash_set( w ) ;
			return ;
		} else if( back_dash_ck( w ) == 1 ){
			back_dash_set( w ) ;
			return ;
		} else if( turn_ck( w ) == 1 ){
			turn_set( w ) ;
			return ;
		} else pl_walk_move( w ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*	routine_2 3													*/
/*==============================================================*/
static void nml_03( PLAYER_WORK *w )
{
	static void ( *nml_03_tbl[] )( PLAYER_WORK *w ) = {
		nml_03_0, nml_03_1, nml_03_2, nml_03_3, nml_03_4, nml_03_5,
		nml_03_6, nml_03_7, nml_03_8, nml_03_9, nml_03_10,
	} ;

	w->escape_ng = 0 ;
	nml_03_tbl[w->routine_3]( w ) ;
}

static void nml_03_0( PLAYER_WORK *w )
{
	if( -- w->timer <= 0 ){
		w->routine_3 ++ ;
		w->stand_flag = 0 ;
		w->jump_flag = 1 ;
		w->catch_ng_timer = 0 ;
		w->unk_1a7 = 0 ;
		if( w->small_jump_ok == 1 && w->cpu_flag == 0 ){
			if( ( w->pl_sw.now & KEY_UP ) == 0 ){
				w->rate_y = w->rate_y * 75 / 100 ;
				w->timer = 0 ;
				w->sjump_flag = -1 ;
			}
		}
		if( w->dir == 1 ) pl_char_set( w, 0, 19 ) ;
		else if( w->dir == -1 ) pl_char_set( w, 0, 20 ) ;
		else pl_char_set( w, 0, 18 ) ;
		pl_jump_se_set( w ) ;
		ef_hop_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void nml_03_1( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( w->ground_y > w->xyz.y.w.h ){
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		w->atck_flag = 0 ;
		w->chain_sw = 0 ;
		w->chained_flag = 0 ;
		com_clear( &w->sys_com_w[2] ) ;
		pl_flag_clear( w ) ;
		if( w->cpu_flag == 0 ){
			if( w->sjump_flag == -1 ){
				w->routine_3 ++ ;
				w->sjump_flag = 0 ;
				w->timer = 5 ;
				pl_char_set( w, 0, 17 ) ;
			} else {
				w->sjump_flag = 0 ;
				if( pl_catch_req_ck( w ) == 1 ) pl_catch_start( w ) ;
				else if( pl_nml_atck_ck( w ) == 1 ) pl_nml_atck_set( w ) ;
				else if( pl_guard_ck( w ) == 1 ) pl_guard_set( w ) ;
				else if( turn_ck( w ) == 1 ) turn_set( w ) ;
				else {
					w->routine_3 ++ ;
					w->timer = 0 ;
					pl_char_set( w, 0, 17 ) ;
				}
			}
		} else {
			w->routine_3 ++ ;
			/* each arm sets the landing frame itself */
			if( w->sjump_flag == -1 ){
				w->sjump_flag = 0 ;
				w->timer = 5 ;
				pl_char_set( w, 0, 17 ) ;
			} else {
				w->sjump_flag = 0 ;
				w->timer = 0 ;
				pl_char_set( w, 0, 17 ) ;
			}
		}
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	} else {
		if( w->cpu_flag == 0 ){
			if( pl_catch_req_ck( w ) == 1 ) pl_catch_start( w ) ;
			else if( pl_nml_atck_ck( w ) == 1 ) pl_jump_atck_set( w ) ;
			else if( pl_guard_ck( w ) == 1 ) pl_guard_set( w ) ;
			else if( pl_wall_jump_ck( w ) == 1 ) pl_wall_jump_set( w ) ;
			else pl_char_move( w ) ;
		} else {
			if( cpu_jump_atck_ck( w ) == 1 ) return ;
			if( cpu_wall_jump_ck( w ) == 1 ) pl_wall_jump_set( w ) ;
			else pl_char_move( w ) ;
		}
	}
}

static void nml_03_2( PLAYER_WORK *w )
{
	if( -- w->timer >= 0 ) pl_char_move( w ) ;
	else if( w->cpu_flag != 0 ){
		if( w->cg_end_flag < 0 ){
			cpu_recover( w ) ;
			pl_nml_set( w ) ;
		}
		else pl_char_move( w ) ;
	} else {
		if( Sys->time_over != 0 ) pl_judge_set( w ) ;
		else if( pl_finish_ck( w ) == 1 ) pl_finish_set( w ) ;
		else if( pl_catch_req_ck( w ) == 1 ) pl_catch_start( w ) ;
		else if( pl_nml_atck_ck( w ) == 1 ) pl_nml_atck_set( w ) ;
		else if( pl_guard_ck( w ) == 1 ) pl_guard_set( w ) ;
		else if( turn_ck( w ) == 1 ) turn_set( w ) ;
		else if( w->cg_end_flag < 0 ){
			if( pl_crouch_ck( w ) == 1 ) pl_crouch_set( w ) ;
			else pl_nml_set( w ) ;
		}
		else pl_char_move( w ) ;
	}
}

static void nml_03_3( PLAYER_WORK *w )
{
	if( w->cancel_flag != 0 ) w->cancel_flag -- ;
	if( w->sp_cancel_flag != 0 ) w->sp_cancel_flag -- ;
	pl_jump_move( w ) ;
	if( w->ground_y > w->xyz.y.w.h && w->rate_y < 0 ){
		w->atck_flag = 0 ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		w->chain_sw = 0 ;
		w->chained_flag = 0 ;
		w->routine_3 = 2 ;
		if( w->sjump_flag == -1 ){
			w->timer = 7 ;
			pl_char_set( w, 0, 17 ) ;
		} else {
			w->timer = 1 ;
			pl_char_set( w, 0, 17 ) ;
		}
		w->sjump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	} else if( pl_chain_ck( w ) == 1 ){
		w->chain_flag = 1 ;
		w->chained_flag = 1 ;
		pl_jump_atck_set( w ) ;
		cpu_level_atck( w ) ;
		return ;
	}
	pl_char_move( w ) ;
	pl_jump_atck_cancel_ck( w ) ;
}

static void nml_03_4( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 && w->rate_y < 0 ){
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		w->atck_flag = 0 ;
		if( w->cpu_flag == 0 ){
			if( pl_catch_req_ck( w ) == 1 ) pl_catch_start( w ) ;
			else if( pl_nml_atck_ck( w ) == 1 ) pl_nml_atck_set( w ) ;
			else if( pl_guard_ck( w ) == 1 ) pl_guard_set( w ) ;
			else if( turn_ck( w ) == 1 ) turn_set( w ) ;
			else {
				w->routine_3 = 2 ;
				w->timer = 0 ;
				if( w->sjump_flag == +0 ) pl_char_set( w, 0, 17 ) ;	/* -1 a short hop, 0 a jump, +1 a super jump */
				else pl_char_set( w, 0, 17 ) ;
			}
		} else {
			w->routine_3 = 2 ;
			w->timer = 0 ;
			if( w->sjump_flag == +0 ) pl_char_set( w, 0, 17 ) ;
			else pl_char_set( w, 0, 17 ) ;
		}
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
	else if( w->cpu_flag == 0 ){
		if( pl_catch_req_ck( w ) == 1 ) pl_catch_start( w ) ;
		else if( pl_nml_atck_ck( w ) == 1 ) pl_jump_atck_set( w ) ;
		else if( pl_wall_jump_ck( w ) == 1 ) pl_wall_jump_set( w ) ;
		else pl_char_move( w ) ;
	}
	else pl_char_move( w ) ;
}

static void nml_03_5( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 = 1 ;
		w->sjump_flag = 0 ;
		w->rate_x = w->jump_spd_tbl->way[1].rate_x ;
		w->rate_y = w->jump_spd_tbl->way[1].rate_y ;
		w->rate_gx = w->jump_spd_tbl->way[1].rate_gx ;
		w->rate_gy = w->jump_spd_tbl->way[1].rate_gy ;
		w->rl_flag ^= 1 ;
		if( w->rl_flag != 0 ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		pl_char_set( w, 0, 19 ) ;
		pl_se49_set( w ) ;
	}
	else pl_char_move( w ) ;
}

static void nml_03_6( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 && w->rate_y < 0 ){
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		w->atck_flag = 0 ;
		if( w->cpu_flag == 0 ){
			if( pl_catch_req_ck( w ) == 1 ) pl_catch_start( w ) ;
			else if( pl_nml_atck_ck( w ) == 1 ) pl_nml_atck_set( w ) ;
			else if( pl_guard_ck( w ) == 1 ) pl_guard_set( w ) ;
			else if( turn_ck( w ) == 1 ) turn_set( w ) ;
			else {
				w->routine_3 = 2 ;
				w->timer = 0 ;
				if( w->sjump_flag == +0 ) pl_char_set( w, 0, 17 ) ;	/* -1 a short hop, 0 a jump, +1 a super jump */
				else pl_char_set( w, 0, 17 ) ;
			}
		} else {
			w->routine_3 = 2 ;
			w->timer = 0 ;
			if( w->sjump_flag == +0 ) pl_char_set( w, 0, 17 ) ;
			else pl_char_set( w, 0, 17 ) ;
		}
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		return ;
	}
	if( -- w->timer0 <= 0 ){
		w->routine_3 = 1 ;
		w->atck_flag = 0 ;
	}
	pl_char_move( w ) ;
}

static void nml_03_7( PLAYER_WORK *w )
{
	w->routine_3 = 0 ;
	w->rl_flag = w->rl_waza ;
	w->unk_4aa = 0 ;
	w->dir = w->em_dir ;
	w->catch_ng_timer = 8 ;
	w->stand_flag = 0 ;
	if( w->small_jump_ok == 1 ) w->timer = 6 ;
	else if( w->pl_type == PL_ZANGIEF || w->pl_type == PL_HONDA || w->pl_type == PL_RAIDEN ) w->timer = 5 ;
	else w->timer = 2 ;
	pl_char_set( w, 0, 16 ) ;
	pl_jump_spd_set( w ) ;
}

static void nml_03_8( PLAYER_WORK *w )
{
	pl_jump_fall_set( w ) ;
}

static void nml_03_9( PLAYER_WORK *w )
{
	if( -- w->timer <= 0 ){
		w->routine_3 = 1 ;
		w->stand_flag = 0 ;
		w->catch_ng_timer = 0 ;
		w->jump_flag = 1 ;
		w->unk_1a7 = 0 ;
		w->rate_x = w->rate_x * 15 / 10 ;
		w->rate_gx = w->rate_gx * 15 / 10 ;
		if( w->dir == 0 ) w->rate_y = w->rate_y * 115 / 100 ;
		if( w->dir == 1 ) pl_char_set( w, 0, 19 ) ;
		else if( w->dir == -1 ) pl_char_set( w, 0, 20 ) ;
		else pl_char_set( w, 0, 18 ) ;
		pl_groove_ef_set( w, 1 ) ;
		pl_jump_se_set( w ) ;
		ef_hop_set( w ) ;
	} else pl_char_move( w ) ;
}

static void nml_03_10( PLAYER_WORK *w )
{
	w->routine_3 = 9 ;
	w->rl_flag = w->rl_waza ;
	w->unk_4aa = 0 ;
	w->dir = w->em_dir ;
	w->catch_ng_timer = 8 ;
	w->stand_flag = 0 ;
	w->sjump_flag = 1 ;
	if( w->small_jump_ok == 1 ) w->timer = 6 ;
	else if( w->pl_type == PL_ZANGIEF || w->pl_type == PL_HONDA || w->pl_type == PL_RAIDEN ) w->timer = 5 ;
	else w->timer = 2 ;
	pl_char_set( w, 0, 16 ) ;
	pl_jump_spd_set( w ) ;
}

/*==============================================================*/
/*	routine_2 4: crouching										*/
/*==============================================================*/
static void nml_04( PLAYER_WORK *w )
{
	static void ( *nml_04_tbl[] )( PLAYER_WORK *w ) = { nml_04_0, nml_04_1 } ;

	w->escape_ng = 0 ;
	nml_04_tbl[w->routine_3]( w ) ;
}

static void nml_04_0( PLAYER_WORK *w )
{
	if( w->cpu_flag != 0 ){
		if( w->cg_end_flag < 0 ){
			if( w->stand_flag != 0 ) pl_crouch_set( w ) ;
			else pl_nml_set( w ) ;
			return ;
		}
		pl_char_move( w ) ;
		return ;
	}
	if( pl_roll_ck( w ) == 1 ){
		pl_roll_set( w ) ;
		return ;
	} else if( pl_charge_ck( w ) == 1 ){
		pl_charge_set( w ) ;
		return ;
	} else if( pl_catch_req_ck( w ) == 1 ){
		pl_catch_start( w ) ;
		return ;
	} else if( pl_nml_atck_ck( w ) == 1 ){
		pl_nml_atck_set( w ) ;
		return ;
	} else if( pl_jump_ck( w ) == 1 ){
		pl_hit_jump_set( w ) ;
		return ;
	} else if( pl_walk_ck( w ) == 1 ){
		pl_walk_set( w ) ;
		return ;
	} else if( dash_ck( w ) == 1 ){
		dash_set( w ) ;
		return ;
	} else if( back_dash_ck( w ) == 1 ){
		back_dash_set( w ) ;
		return ;
	} else if( pl_crouch_walk_ck( w ) == 1 ){
		pl_crouch_walk_set( w ) ;
		return ;
	} else if( pl_crouch_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, ( Uint8 )w->cg_type + 13 ) ;
		return ;
	} else if( pl_guard_ck( w ) == 1 ){
		pl_guard_set( w ) ;
		return ;
	} else if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else pl_char_move( w ) ;
}

static void nml_04_1( PLAYER_WORK *w )
{
	if( pl_roll_ck( w ) == 1 ){
		pl_roll_set( w ) ;
		return ;
	} else if( pl_charge_ck( w ) == 1 ){
		pl_charge_set( w ) ;
		return ;
	} else if( pl_catch_req_ck( w ) == 1 ){
		pl_catch_start( w ) ;
		return ;
	} else if( pl_nml_atck_ck( w ) == 1 ){
		pl_nml_atck_set( w ) ;
		return ;
	} else if( pl_jump_ck( w ) == 1 ){
		pl_hit_jump_set( w ) ;
		return ;
	} else if( pl_guard_ck( w ) == 1 ){
		pl_guard_set( w ) ;
		return ;
	} else if( pl_walk_ck( w ) == 1 ){
		pl_walk_set( w ) ;
		return ;
	} else if( dash_ck( w ) == 1 ){
		dash_set( w ) ;
		return ;
	} else if( back_dash_ck( w ) == 1 ){
		back_dash_set( w ) ;
		return ;
	} else if( pl_crouch_walk_ck( w ) == 1 ){
		pl_crouch_walk_set( w ) ;
		return ;
	} else if( pl_crouch_ck( w ) == 0 ){
		w->routine_3 = 0 ;
		pl_char_set( w, 0, ( Uint8 )w->cg_type + 10 ) ;
		return ;
	} else if( w->cg_end_flag < 0 ) pl_crouch_set( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*	routine_2 5: in the air, each fighter's own					*/
/*==============================================================*/
void nml_05( PLAYER_WORK *w )
{
	w->escape_ng = 0 ;
	if( w->cancel_timer != 0 ){
		w->cancel_timer -- ;
		if( pl_roll_ck( w ) == 1 ){
			pl_roll_set( w ) ;
			return ;
		}
		if( pl_charge_ck( w ) == 1 ){
			pl_charge_set( w ) ;
			return ;
		}
	}
	if( w->cancel_flag ) w->cancel_flag -- ;
	if( w->sp_cancel_flag != 0 ) w->sp_cancel_flag -- ;
#ifndef CVS2_REV2
	pl_atck_tbl[w->pl_type]( w ) ;
#endif
	if( w->jump_flag == 0 ){
		if( pl_chain_ck( w ) == 1 ){
			w->routine_3 = 0 ;
			w->chain_flag = 1 ;
			w->chained_flag = 1 ;
			pl_nml_atck_set( w ) ;
#ifdef CVS2_REV2
			cpu_level_atck( w ) ;
			pl_atck_cancel_ck( w ) ;
			return ;
#else
			cpu_level_atck( w ) ;
#endif
		}
#ifdef CVS2_REV2
		/* on the Dreamcast the fighter's own normal runs only when no chain starts */
		else pl_atck_tbl[w->pl_type]( w ) ;
#endif
	} else if( w->atck_type >= 2 && pl_chain_ck( w ) == 1 ){
		w->chain_flag = 1 ;
		w->chained_flag = 1 ;
		pl_jump_atck_set( w ) ;
		cpu_level_atck( w ) ;
	}
#ifdef CVS2_REV2
	else pl_atck_tbl[w->pl_type]( w ) ;
#endif
	pl_atck_cancel_ck( w ) ;
}

int nml_05_ck( PLAYER_WORK *w )
{
	if( w->jump_flag == 0 ){
		if( w->rl_sw.on & KEY_BUTTON ){
			if( w->atck_pk == 0 ){
				switch( w->atck_level ){
				case 0 :
					if( w->rl_sw.on & KEY_LP ) nml_05_end( w ) ;
					break ;
				case 1 :
					if( w->rl_sw.on & KEY_MP ) nml_05_end( w ) ;
					break ;
				case 2 :
					if( w->rl_sw.on & KEY_HP ) nml_05_end( w ) ;
					break ;
				}
			} else {
				switch( w->atck_level ){
				case 0 :
					if( w->rl_sw.on & KEY_LK ) nml_05_end( w ) ;
					break ;
				case 1 :
					if( w->rl_sw.on & KEY_MK ) nml_05_end( w ) ;
					break ;
				case 2 :
					if( w->rl_sw.on & KEY_HK ) nml_05_end( w ) ;
					break ;
				}
			}
		}
		return 1 ;
	}
	return 0 ;
}

static void nml_05_end( PLAYER_WORK *w )
{
	if( w->stand_flag ) pl_crouch_set( w ) ;
	else pl_nml_set( w ) ;
}

/*==============================================================*/
/*	routine_2 6: guarding										*/
/*==============================================================*/
static void nml_06( PLAYER_WORK *w )
{
	static void ( *nml_06_tbl[] )( PLAYER_WORK *w ) = {
		nml_06_0, nml_06_1, nml_06_2, nml_06_3, nml_06_4,
	} ;

	w->escape_ng = 0 ;
	nml_06_tbl[w->routine_3]( w ) ;
}

static void nml_06_0( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( Sys->time_over != 0 ){
		pl_judge_set( w ) ;
		return ;
	} else if( pl_finish_ck( w ) == 1 ){
		pl_finish_set( w ) ;
		return ;
	} else if( w->cpu_flag != 0 ){
		if( cpu_em_atck_ck( w ) == 1 ){
			if( em->low_atck_flag == 0 && ( em->jump_flag != 0 || !em->stand_flag ) ){
				w->rl_flag = w->rl_waza ;
				pl_char_move( w ) ;
				return ;
			}
			w->routine_3 = 2 ;
			w->stand_flag = 1 ;
			w->rl_flag = w->rl_waza ;
			pl_char_set( w, 0, 25 ) ;
			return ;
		}
		pl_nml_set( w ) ;
		return ;
	} else if( pl_catch_req_ck( w ) == 1 ){
		pl_catch_start( w ) ;
		return ;
	} else if( pl_nml_atck_ck( w ) == 1 ){
		pl_nml_atck_set( w ) ;
		return ;
	} else if( pl_jump_ck( w ) == 1 ){
		pl_hit_jump_set( w ) ;
		return ;
	} else if( pl_guard_ck( w ) == 0 ){
		w->routine_3 ++ ;
		if( w->rl_waza != w->rl_flag ) w->rl_flag = w->rl_waza ;
		pl_char_set( w, 0, 23 ) ;
		return ;
	} else if( w->pl_sw.now & KEY_DOWN ){
		w->routine_3 = 2 ;
		w->stand_flag = 1 ;
		w->rl_flag = w->rl_waza ;
		pl_char_set( w, 0, 25 ) ;
		return ;
	} else {
		w->rl_flag = w->rl_waza ;
		pl_char_move( w ) ;
	}
}

static void nml_06_1( PLAYER_WORK *w )
{
	/* the player's checks end with the CPU's, written in each arm */
	if( w->cpu_flag == 0 ){
		if( pl_catch_req_ck( w ) == 1 ){
			pl_catch_start( w ) ;
			return ;
		} else if( pl_nml_atck_ck( w ) == 1 ){
			pl_nml_atck_set( w ) ;
			return ;
		} else if( pl_jump_ck( w ) == 1 ){
			pl_hit_jump_set( w ) ;
			return ;
		} else if( dash_ck( w ) == 1 ){
			dash_set( w ) ;
			return ;
		} else if( back_dash_ck( w ) == 1 ){
			back_dash_set( w ) ;
			return ;
		} else if( pl_guard_ck( w ) == 1 ){
			w->routine_3 = 0 ;
			w->stand_flag = 0 ;
			w->rl_flag = w->rl_waza ;
			pl_char_set( w, 0, 22 ) ;
			return ;
		} else if( pl_walk_ck( w ) == 1 ){
			pl_walk_set( w ) ;
			return ;
		} else if( w->cg_end_flag < 0 ){
			pl_nml_set( w ) ;
			return ;
		} else {
			w->rl_flag = w->rl_waza ;
			pl_char_move( w ) ;
			return ;
		}
	} else if( w->cg_end_flag < 0 ){
		pl_nml_set( w ) ;
		return ;
	} else {
		w->rl_flag = w->rl_waza ;
		pl_char_move( w ) ;
	}
}

static void nml_06_2( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( Sys->time_over != 0 ){
		pl_judge_set( w ) ;
		return ;
	} else if( pl_finish_ck( w ) == 1 ){
		pl_finish_set( w ) ;
		return ;
	} else if( w->cpu_flag != 0 ){
		if( cpu_em_atck_ck( w ) == 1 ){
			if( em->low_atck_flag || ( em->stand_flag != 0 && !em->jump_flag ) ){
				w->rl_flag = w->rl_waza ;
				pl_char_move( w ) ;
				return ;
			}
			w->routine_3 = 0 ;
			w->stand_flag = 0 ;
			w->rl_flag = w->rl_waza ;
			pl_char_set( w, 0, 22 ) ;
			return ;
		}
		pl_crouch_set( w ) ;
		return ;
	} else if( pl_catch_req_ck( w ) == 1 ){
		pl_catch_start( w ) ;
		return ;
	} else if( pl_nml_atck_ck( w ) == 1 ){
		pl_nml_atck_set( w ) ;
		return ;
	} else if( pl_jump_ck( w ) == 1 ){
		pl_hit_jump_set( w ) ;
		return ;
	} else if( pl_guard_ck( w ) == 0 ){
		w->routine_3 ++ ;
		if( w->rl_waza != w->rl_flag ) w->rl_flag = w->rl_waza ;
		pl_char_set( w, 0, 26 ) ;
		return ;
	} else if( pl_crouch_walk_ck( w ) == 1 ){
		pl_crouch_walk_set( w ) ;
		return ;
	} else if( pl_crouch_ck( w ) == 0 ){
		w->routine_3 = 0 ;
		w->stand_flag = 0 ;
		w->rl_flag = w->rl_waza ;
		pl_char_set( w, 0, 22 ) ;

	} else {
		w->rl_flag = w->rl_waza ;
		pl_char_move( w ) ;
	}
}

static void nml_06_3( PLAYER_WORK *w )
{
	/* the player's checks end with the CPU's, written in each arm */
	if( w->cpu_flag == 0 ){
		if( pl_catch_req_ck( w ) == 1 ){
			pl_catch_start( w ) ;
			return ;
		} else if( pl_nml_atck_ck( w ) == 1 ){
			pl_nml_atck_set( w ) ;
			return ;
		} else if( pl_jump_ck( w ) == 1 ){
			pl_hit_jump_set( w ) ;
			return ;
		} else if( dash_ck( w ) == 1 ){
			dash_set( w ) ;
			return ;
		} else if( back_dash_ck( w ) == 1 ){
			back_dash_set( w ) ;
			return ;
		} else if( pl_guard_ck( w ) == 1 ){
			w->routine_3 = 2 ;
			w->stand_flag = 1 ;
			w->rl_flag = w->rl_waza ;
			pl_char_set( w, 0, 25 ) ;
			return ;
		} else if( pl_walk_ck( w ) == 1 ){
			pl_walk_set( w ) ;
			return ;
		} else if( w->cg_end_flag < 0 ){
			pl_crouch_set( w ) ;
			return ;
		} else {
			w->rl_flag = w->rl_waza ;
			pl_char_move( w ) ;
			return ;
		}
	} else if( w->cg_end_flag < 0 ){
		pl_crouch_set( w ) ;
		return ;
	} else {
		w->rl_flag = w->rl_waza ;
		pl_char_move( w ) ;
	}
}

static void nml_06_4( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	w->rl_flag = w->rl_waza ;
	w->stand_flag = 0 ;
	if( em->low_atck_flag ){
		w->stand_flag = 1 ;
		w->routine_3 = 2 ;
		pl_char_set( w, 0, 24 ) ;
	} else if( em->jump_flag == 0 && em->stand_flag ){
		w->routine_3 = 2 ;
		w->stand_flag = 1 ;
		pl_char_set( w, 0, 24 ) ;
	} else {
		w->routine_3 = 0 ;
		pl_char_set( w, 0, 21 ) ;
	}
}

/*==============================================================*/
/*	routine_2 7 and 8: each fighter's own moves					*/
/*==============================================================*/
static void nml_07( PLAYER_WORK *w )
{
	w->escape_ng = 1 ;
	w->yoke_ng_flag = 0 ;
	w->damage_flag = 0 ;
	if( w->cpu_flag == 0 ){
		pl_sp_atck_tbl[w->pl_type]( w ) ;
		pl_atck_cancel_ck( w ) ;
	} else {
		pl_cpu_sp_atck_tbl[w->pl_type]( w ) ;
	}
}

/*==============================================================*/
/*	routine_2 9														*/
/*==============================================================*/
static void nml_09( PLAYER_WORK *w )
{
	w->escape_ng = 1 ;
	pl_dash( w ) ;
}

/*==============================================================*/
/*	routine_2 10													*/
/*==============================================================*/
static void nml_10( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	em->push_prio_flag = 1 ;
	w->escape_ng = 1 ;
	if( w->cancel_flag ) w->cancel_flag -- ;
	if( w->sp_cancel_flag != 0 ) w->sp_cancel_flag -- ;
	pl_roll( w ) ;
}

/*==============================================================*/
/*	routine_2 11													*/
/*==============================================================*/
static void nml_11( PLAYER_WORK *w )
{
	static void ( *nml_11_tbl[] )( PLAYER_WORK *w ) = {
		nml_11_0, nml_11_1, nml_11_2,
	} ;

	w->escape_ng = 1 ;
	nml_11_tbl[w->routine_3]( w ) ;
}

static void nml_11_0( PLAYER_WORK *w )
{
	if( ( w->pl_sw.now & ( KEY_HP | KEY_HK ) ) != ( KEY_HP | KEY_HK ) || Sys->time_over != 0 || Sys->fight_stop != 0 || Sys->join_flag != 0 || w->win_flag != 0
	 || pl_charge_add( w ) == 1 ){
		w->routine_3 ++ ;
		w->timer0 = 4 ;
	}
	pl_char_move( w ) ;
}

static void nml_11_1( PLAYER_WORK *w )
{
	if( -- w->timer0 == 0 ){
		pl_sound52_set( w ) ;
		pl_se67_set( w ) ;
		pl_nml_set( w ) ;
		pl_char_set( w, 0, 40 ) ;
		w->routine_3 ++ ;
	} else {
		pl_char_move( w ) ;
	}
}

static void nml_11_2( PLAYER_WORK *w )
{
	if( pl_charge_add( w ) == 1 ){
		w->routine_3 = 1 ;
		w->timer0 = 4 ;
	} else {
		pl_char_move( w ) ;
	}
}

/*==============================================================*/
/*	routine_2 12													*/
/*==============================================================*/
static void nml_12( PLAYER_WORK *w )
{
	static void ( *nml_12_tbl[] )( PLAYER_WORK *w ) = { nml_12_0, nml_12_1, nml_12_2 } ;

	w->escape_ng = 1 ;
	nml_12_tbl[w->routine_3]( w ) ;
}

static void nml_12_0( PLAYER_WORK *w )
{
	Sint32 spd ;

	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 && w->rate_y < 0 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->rl_flag = w->rl_waza ;
		w->down_flag = 0 ;
		w->back_flag = 0 ;
		w->damage_flag = 0 ;
		w->dm_elem = 0 ;
		w->jump_flag = 0 ;
		w->muteki_flag = 0 ;
		w->muteki_timer = 16 ;
		w->kabe_push_ng = 1 ;
		w->rate_x = -0x40000 ;
		w->rate_y = spd = 0 ;
		w->rate_gx = spd ;
		w->rate_gy = spd ;
		pl_spd_dir_set( w ) ;
		pl_sound68_set( w ) ;
		pl_char_set( w, 0, 62 ) ;
	}
	pl_char_move( w ) ;
}

static void nml_12_1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->down_flag = 0 ;
		w->back_flag = 0 ;
		w->damage_flag = 0 ;
		w->stand_flag = 0 ;
		w->muteki_timer = 0 ;
		w->muteki_flag = 0 ;
		w->timer0 = 6 ;
	} else {
		pl_char_move( w ) ;
		if( w->cg_type == 0 ) w->xyz.x.l += w->rate_x ;
		else {
			if( w->rl_flag == 0 ) w->xyz.x.w.h -= w->cg_prm ;
			else w->xyz.x.w.h += w->cg_prm ;
			w->cg_prm = 0 ;
		}
	}
}

static void nml_12_2( PLAYER_WORK *w )
{
	if( -- w->timer0 <= 0 ) dm_end_set( w ) ;
}

/*==============================================================*/
/*	routine_2 13: an attack's end									*/
/*==============================================================*/
static void nml_13( PLAYER_WORK *w )
{
	static void ( *nml_13_tbl[] )( PLAYER_WORK *w ) = { nml_13_0 } ;

	w->escape_ng = 0 ;
	nml_13_tbl[w->routine_3]( w ) ;
}

static void nml_13_0( PLAYER_WORK *w )
{
	Uint16	sw ;
	Sint8	v ;

	pl_char_move( w ) ;
	w->com_clear_flag = 0 ;
	w->chain_sw = w->chain_sw | w->pl_sw.on | ( w->pl_sw.now & KEY_LEVER ) ;
	com_pp2( w ) ;
	com_kk2( w ) ;
	com_pp( w ) ;
	com_kk( w ) ;
	com_lplk( w ) ;
	com_mpmk( w ) ;
	com_hphk( w ) ;
	if( -- w->timer > 0 ) return ;
	sw = w->chain_sw ;
	if( w->jump_flag == 0 ){
		v = w->sjump_flag ;
		if( w->stand_flag == 0 ) pl_nml_set( w ) ;
		else pl_crouch_set( w ) ;
		w->sjump_flag = v ;
		pl_com_ck( w ) ;
		if( w->routine_2 ){
			nml_tbl[w->routine_2]( w ) ;
			return ;
		}
		w->chain_sw = sw ;
		if( turn_ck( w ) == 1 ){
			turn_set( w ) ;
			return ;
		} else if( w->cpu_flag == 0 ){
			if( pl_roll_ck( w ) == 1 ){
				pl_roll_set( w ) ;
				return ;
			} else if( pl_charge_ck( w ) == 1 ){
				pl_charge_set( w ) ;
				return ;
			} else if( catch_req_buf_ck( w ) == 1 ){
				pl_catch_start( w ) ;
				return ;
			} else if( atck_buf_ck( w ) == 1 ){
				pl_nml_atck_set( w ) ;
				return ;
			} else if( pl_crouch_walk_ck( w ) == 1 ){
				pl_crouch_walk_set( w ) ;
				return ;
			} else if( pl_crouch_ck( w ) == 1 ){
				crouch_set( w ) ;
				return ;
			} else if( pl_jump_ck( w ) == 1 ){
				pl_hit_jump_set( w ) ;
				return ;
			} else if( pl_guard_ck( w ) == 1 ){
				pl_guard_set( w ) ;
				return ;
			} else if( pl_walk_ck( w ) == 1 ){
				pl_walk_set( w ) ;
				return ;
			} else if( dash_ck( w ) == 1 ){
				dash_set( w ) ;
				return ;
			} else if( back_dash_ck( w ) == 1 ){
				back_dash_set( w ) ;
				return ;
			}
		}
		pl_char_move( w ) ;
		return ;
	} else {
		pl_jump_fall_set( w ) ;
		w->routine_3 = 1 ;
		if( w->cpu_flag == 0 ){
			pl_com_ck( w ) ;
			if( w->routine_2 != 3 || w->routine_3 != 1 ){
				nml_tbl[w->routine_2]( w ) ;
				return ;
			}
			w->chain_sw = sw ;
			if( catch_req_buf_ck( w ) == 1 ){
				pl_catch_start( w ) ;
				return ;
			} else if( atck_buf_ck( w ) == 1 ){
				pl_jump_atck_set( w ) ;
				return ;
			} else if( pl_guard_ck( w ) == 1 ){
				pl_guard_set( w ) ;
				return ;
			} else if( pl_wall_jump_ck( w ) == 1 ){
				pl_wall_jump_set( w ) ;
				return ;
			}
		} else if( cpu_jump_atck_ck( w ) != 1 ){
			if( cpu_wall_jump_ck( w ) == 1 ){
				pl_wall_jump_set( w ) ;
				return ;
			}
		} else return ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*	routine_2 14													*/
/*==============================================================*/
static void nml_14( PLAYER_WORK *w )
{
	static void ( *nml_14_tbl[] )( PLAYER_WORK *w ) = {
		nml_14_0, nml_14_1, nml_14_2, nml_14_3, pl_atck_wait,
	} ;

	w->escape_ng = 1 ;
	nml_14_tbl[w->routine_3]( w ) ;
}

static void nml_14_0( PLAYER_WORK *w )
{
	w->roll_muteki_timer = 3 ;
	if( w->cg_type == 0 ) pl_char_move( w ) ;
	if( -- w->timer0 <= 0 ){
		w->routine_3 ++ ;
		w->timer0 = 28 ;
		w->timer1 = 15 ;
	}
}

static void nml_14_1( PLAYER_WORK *w )
{
	w->roll_muteki_timer = 3 ;
	if( w->cg_type == 0 ) pl_char_move( w ) ;
	if( -- w->timer0 <= 0 ){
		w->routine_3 ++ ;
		w->timer0 = 10 ;
		nml_14_3_set( w ) ;
		return ;
	}
	if( w->timer1 == 0 ){
		if( pl_nml_atck_ck( w ) == 1 ) nml_14_set( w ) ;
	} else {
		w->timer1 -- ;
		if( w->timer1 ) return ;
		else if( w->cpu_flag == 0 ){
			if( pl_nml_atck_ck( w ) == 1 ) nml_14_set( w ) ;
		} else if( ( random() & 63 ) < w->cpu_level ) nml_14_set( w ) ;
	}
}

static void nml_14_2( PLAYER_WORK *w )
{
	w->roll_muteki_timer = 3 ;
	if( w->cpu_flag != 0 ) nml_14_3_set( w ) ;
	else if( ( w->pl_sw.now & ( KEY_LP | KEY_LK ) ) == 0 ) nml_14_3_set( w ) ;
	else if( -- w->timer0 <= 0 ) nml_14_3_set( w ) ;
}

static void nml_14_3( PLAYER_WORK *w )
{
	w->roll_muteki_timer = 3 ;
	pl_char_move( w ) ;
	if( -- w->timer0 > 0 ) return ;
	w->roll_muteki_timer = 0 ;
	if( w->cpu_flag ){
		if( cpu_em_atck_ck( w ) == 1 ){
			cpu_guard_set( w ) ;
			return ;
		} else if( w->stand_flag == 0 ) pl_nml_set( w ) ;
		else pl_crouch_set( w ) ;
		return ;
	} else if( pl_roll_ck( w ) == 1 ){
		pl_roll_set( w ) ;
		return ;
	} else if( pl_charge_ck( w ) == 1 ){
		pl_charge_set( w ) ;
		return ;
	} else if( pl_catch_req_ck( w ) == 1 ){
		pl_catch_start( w ) ;
		return ;
	} else if( pl_nml_atck_ck( w ) == 1 ){
		pl_nml_atck_set( w ) ;
		return ;
	} else if( pl_jump_ck( w ) == 1 ){
		pl_hit_jump_set( w ) ;
		return ;
	} else if( pl_guard_ck( w ) == 1 ){
		pl_guard_set( w ) ;
		return ;
	} else if( pl_walk_ck( w ) == 1 ){
		pl_walk_set( w ) ;
		return ;
	} else if( dash_ck( w ) == 1 ){
		dash_set( w ) ;
		return ;
	} else if( back_dash_ck( w ) == 1 ){
		back_dash_set( w ) ;
		return ;
	} else if( ( w->pl_sw.now & KEY_DOWN ) == 0 ) pl_nml_set( w ) ;
	else pl_crouch_set( w ) ;
}

static void nml_14_3_set( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	w->cg_ctr = 1 ;
	w->timer0 = 5 ;
	nml_14_3( w ) ;
}

/*==============================================================*/
/*	routine_2 15													*/
/*==============================================================*/
static void nml_15( PLAYER_WORK *w )
{
	static void ( *nml_15_tbl[] )( PLAYER_WORK *w ) = { nml_15_0, nml_15_1, nml_15_2 } ;

	w->escape_ng = 1 ;
	nml_15_tbl[w->routine_3]( w ) ;
}

static void nml_15_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->jump_flag == 0 ){
		w->rl_flag = w->rl_waza ;
		pl_char_set( w, 0, 67 ) ;
	} else {
		pl_char_set( w, 0, 68 ) ;
	}
}

static void nml_15_1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		w->timer0 = 28 ;
		pl_max_flash_set( w, 0, 64 ) ;
		pl_sound53_set( w ) ;
	}
}

static void nml_15_2( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( -- w->timer0 >= 0 ) return ;
	if( w->jump_flag == 0 ){
		pl_nml_set( w ) ;
	} else {
		pl_jump_fall_set( w ) ;
		w->routine_3 = 1 ;
	}
	w->sa_stop_flag = 0 ;
	w->cc_muteki_timer = 14 ;
	em->hit_stop2 = 6 ;
	pl_gauge_add( w, 72 ) ;
	pl_groove_ef_set( w, 5 ) ;
	w->orig_combo_timer = w->gauge ;
	w->orig_combo_wait = 3 ;
}

/*==============================================================*/
/*	routine_2 16													*/
/*==============================================================*/
static void nml_16( PLAYER_WORK *w )
{
	w->escape_ng = 1 ;
	if( w->pl_type == PL_MORRIGAN ) pl14_dash( w ) ;
	else pl_run( w ) ;
}

/*==============================================================*/
/*	routine_2 17													*/
/*==============================================================*/
static void nml_17( PLAYER_WORK *w )
{
	static void ( *nml_17_tbl[] )( PLAYER_WORK *w ) = { nml_17_0, nml_17_1, nml_17_2 } ;

	w->escape_ng = 1 ;
	nml_17_tbl[w->routine_3]( w ) ;
}

static void nml_17_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer0 = 7 ;
	pl_char_move( w ) ;
}

static void nml_17_1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer0 <= 0 ){
		w->routine_3 ++ ;
		w->timer0 = 12 ;
		pl_se74_set( w ) ;
		pl_sound66_set( w ) ;
		w->max_timer = 900 ;
		pl_gauge_add( w, -72 ) ;
		ef_gauge_set( w, 0, 48 ) ;
	}
}

static void nml_17_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer0 <= 0 ){
		pl_nml_set( w ) ;
		pl_char_set( w, 0, 70 ) ;
		w->routine_3 ++ ;
	}
}

/*==============================================================*/
/*	routine_2 18													*/
/*==============================================================*/
static void nml_18( PLAYER_WORK *w )
{
	static void ( *nml_18_tbl[] )( PLAYER_WORK *w ) = { nml_18_0 } ;

	w->escape_ng = 0 ;
	w->catch_ng_timer = 6 ;
	nml_18_tbl[w->routine_3]( w ) ;
}

static void nml_18_0( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	w->jd_nml_ng = 0 ;
	w->jd_sit_ng = 0 ;
	w->jd_jmp_ng = 0 ;
	if( w->jump_flag == 0 ){
		if( dm_back_move( w, 1 ) != 1 ) return ;
		if( w->cpu_flag ){
			w->em_r_no_1 = 0 ;
			w->em_r_no_2 = 0 ;
			w->em_r_no_3 = 0 ;
			w->damage_flag = 0 ;
			w->muteki_flag = 0 ;
			if( w->em_recover ) cpu_recover( w ) ;
			if( cpu_em_atck_ck( w ) == 1 ){
				cpu_guard_set( w ) ;
				return ;
			} else if( w->stand_flag == 0 ) pl_nml_set( w ) ;
			else pl_crouch_set( w ) ;
			return ;
		}
		if( w->stand_flag == 0 ) pl_nml_set( w ) ;
		else pl_crouch_set( w ) ;
		pl_com_ck( w ) ;
		if( w->routine_2 ){
			nml_tbl[w->routine_2]( w ) ;
			return ;
		} else if( pl_catch_req_ck( w ) == 1 ){
			pl_catch_start( w ) ;
			return ;
		} else if( pl_nml_atck_ck( w ) == 1 ){
			pl_nml_atck_set( w ) ;
			return ;
		} else if( pl_guard_ck2( w ) == 1 ){
			pl_guard_set( w ) ;
			return ;
		}
		pl_char_move( w ) ;
		return ;
	} else {
		pl_jump_fall_set( w ) ;
		w->routine_3 = 1 ;
		if( w->cpu_flag == 0 ){
			pl_com_ck( w ) ;
			if( w->routine_2 != 3 || w->routine_3 != 1 ){
				nml_tbl[w->routine_2]( w ) ;
				return ;
			}
			if( pl_catch_req_ck( w ) == 1 ){
				pl_catch_start( w ) ;
				return ;
			} else if( pl_nml_atck_ck( w ) == 1 ){
				pl_jump_atck_set( w ) ;
				return ;
			} else if( pl_guard_ck( w ) == 1 ){
				pl_guard_set( w ) ;
				return ;
			} else if( pl_wall_jump_ck( w ) == 1 ){
				pl_wall_jump_set( w ) ;
				return ;
			}
		} else if( cpu_jump_atck_ck( w ) != 1 ){
			if( cpu_wall_jump_ck( w ) == 1 ){
				pl_wall_jump_set( w ) ;
				return ;
			}
		} else return ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*	routine_2 19													*/
/*==============================================================*/
static void nml_19( PLAYER_WORK *w )
{
	static void ( *nml_19_tbl[] )( PLAYER_WORK *w ) = { nml_19_0, nml_19_1, pl_roll_start, pl_roll_move } ;

	w->escape_ng = 1 ;
	nml_19_tbl[w->routine_3]( w ) ;
}

static void nml_19_0( PLAYER_WORK *w )
{
	if( w->dir == -1 ){
		back_dash_set( w ) ;
		pl_groove_ef_set( w, 9 ) ;
	} else {
		w->muteki_flag = 0 ;
		w->routine_3 ++ ;
		pl_groove_ef_set( w, 10 ) ;
		w->roll_muteki_timer = 27 ;
		pl_sound6_set( w ) ;
		pl_char_set( w, 0, 30 ) ;
	}
}

static void nml_19_1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	em->push_prio_flag = 1 ;
	pl_roll_start( w ) ;
}

/****************************************************************/
/*			A fighter hit, by routine_2 (routine_1 1)			*/
/****************************************************************/
void pl_dm( PLAYER_WORK *w )
{
	static void ( *dm_tbl[] )( PLAYER_WORK *w ) = { dm_00, dm_01, dm_02 } ;

	dm_tbl[w->routine_2]( w ) ;
	pl_scr_end_set( w ) ;
}

/*==============================================================*/
/*	routine_2 0: the hit's start									*/
/*==============================================================*/
static void dm_00( PLAYER_WORK *w )
{
	static void ( *dm_00_tbl[] )( PLAYER_WORK *w ) = { dm_00_0, dm_00_1, dm_00_2 } ;

	dm_00_tbl[w->routine_3]( w ) ;
}

static void dm_00_0( PLAYER_WORK *w )
{
	static void ( *dm_set_tbl[] )( PLAYER_WORK *w ) = {
		dm_set_00, dm_set_00, dm_set_00, dm_set_00, dm_set_00, dm_set_00, dm_set_00, dm_set_00,
		dm_set_00, dm_set_00, dm_set_00, dm_set_00, dm_set_12, dm_set_13, dm_set_14, dm_set_15,
		dm_set_00, dm_set_00, dm_set_14, dm_set_19, dm_set_19, dm_set_21, dm_set_22, dm_set_22,
		dm_set_24, dm_set_25, dm_set_26, dm_set_27, dm_set_15, dm_set_15, dm_set_30, dm_set_26,
		dm_set_30, dm_set_33, dm_set_00, dm_set_35, dm_set_35, dm_set_37, dm_set_13, dm_set_39,
		dm_set_40, dm_set_40, dm_set_42, dm_set_43, dm_set_44, dm_set_45, dm_set_46, dm_set_47,
		dm_set_48, dm_set_49,
	} ;

	w->routine_3 ++ ;
	if( w->pl_type == PL_VEGA ){
		PL08_LW( w )->claw_hit_flag = 1 ;
		PL08_LW( w )->mask_hit_flag = 1 ;
	}
	dm_work_clear( w ) ;
	if( w->dam_type == -1 ){
		dm_guard_set( w ) ;
	} else {
		dm_set_tbl[w->dam_type]( w ) ;
	}
}

static void dm_set_00( PLAYER_WORK *w )
{
	w->dam_r_no = 0 ;
	dm_rl_set( w ) ;
	pl_char_set( w, 1, dm_char_tbl[w->dam_type] ) ;
	if( w->hit_stop == 0 && w->hit_stop2 == 0 ) dm_00_1( w ) ;
}

static void dm_set_49( PLAYER_WORK *w )
{
	w->dam_r_no = 0 ;
	dm_rl_set( w ) ;
	pl_char_set( w, 1, 3 ) ;
	if( w->hit_stop == 0 && w->hit_stop2 == 0 ) dm_00_1( w ) ;
}

static void dm_set_12( PLAYER_WORK *w )
{
	w->dm_elem = 0 ;
	if( w->vitality < 0 ){
		dm_set_13( w ) ;
	} else {
		w->dam_r_no = 3 ;
		dm_rl_set( w ) ;
		dm_air_set( w ) ;
	}
}

static void dm_air_set( PLAYER_WORK *w )
{
	w->jump_flag = -1 ;
	w->tobi_cnt ++ ;
	if( pl_land_ck( w ) == 1 ) pl_floor_set( w ) ;
	pl_char_set( w, 1, dm_char_tbl[w->dam_type] ) ;
}

static void dm_set_14( PLAYER_WORK *w )
{
	w->dam_r_no = 4 ;
	dm_air_set( w ) ;
}

static void dm_set_13( PLAYER_WORK *w )
{
	w->dam_r_no = 4 ;
	w->jump_flag = -1 ;
	if( w->damage_vec > 15 ){
		dm_air_set( w ) ;
		return ;
	} else if( pl_land_ck( w ) == 1 ) pl_floor_set( w ) ;
	w->tobi_cnt ++ ;
	pl_char_set( w, 1, dm_fall_tbl[w->damage_vec] ) ;
}

static void dm_set_43( PLAYER_WORK *w )
{
	w->dam_r_no = 4 ;
	w->jump_flag = -1 ;
	if( pl_land_ck( w ) == 1 ) pl_floor_set( w ) ;
	w->tobi_cnt ++ ;
	pl_char_set( w, 1, 36 ) ;
}

static void dm_set_44( PLAYER_WORK *w )
{
	w->dam_r_no = 4 ;
	w->jump_flag = -1 ;
	if( pl_land_ck( w ) == 1 ) pl_floor_set( w ) ;
	w->tobi_cnt ++ ;
	pl_char_set( w, 1, 37 ) ;
}

static void dm_set_45( PLAYER_WORK *w )
{
	w->dam_r_no = 4 ;
	w->jump_flag = -1 ;
	if( pl_land_ck( w ) == 1 ) pl_floor_set( w ) ;
	w->tobi_cnt ++ ;
	pl_char_set( w, 1, 39 ) ;
}

static void dm_set_46( PLAYER_WORK *w )
{
	w->dam_r_no = 4 ;
	w->jump_flag = -1 ;
	if( pl_land_ck( w ) == 1 ) pl_floor_set( w ) ;
	w->tobi_cnt ++ ;
	pl_char_set( w, 1, 41 ) ;
}

static void dm_set_47( PLAYER_WORK *w )
{
	w->dam_r_no = 4 ;
	w->jump_flag = -1 ;
	if( pl_land_ck( w ) == 1 ) pl_floor_set( w ) ;
	w->tobi_cnt ++ ;
	pl_char_set( w, 1, 42 ) ;
}

static void dm_set_48( PLAYER_WORK *w )
{
	w->dam_r_no = 0 ;
	w->jump_flag = 0 ;
	pl_floor_set( w ) ;
	dm_rl_set( w ) ;
	pl_char_set( w, 1, dm_char_tbl[w->dam_type] ) ;
	if( w->hit_stop == 0 && w->hit_stop2 == 0 ) dm_00_1( w ) ;
}

static void dm_set_15( PLAYER_WORK *w )
{
	dm_set_14( w ) ;
}

static void dm_quake_1( PLAYER_WORK *w )
{
	w->dm_elem = 1 ;
	ef_attr_set( w, 1 ) ;
}

static void dm_quake_3( PLAYER_WORK *w )
{
	w->dm_elem = 3 ;
	ef_attr_set( w, 3 ) ;
}

static void dm_quake_2( PLAYER_WORK *w )
{
	w->dm_elem = 2 ;
	ef_attr_set( w, 2 ) ;
}

static void dm_quake_4( PLAYER_WORK *w )
{
	w->dm_elem = 4 ;
	ef_attr_set( w, 3 ) ;
}

static void dm_set_19( PLAYER_WORK *w )
{
	w->dam_r_no = 0 ;
	dm_rl_set( w ) ;
	pl_char_set( w, 1, dm_char_tbl[w->dam_type] ) ;
	dm_quake_1( w ) ;
	if( w->hit_stop == 0 && w->hit_stop2 == 0 ) dm_00_1( w ) ;
}

static void dm_set_21( PLAYER_WORK *w )
{
	w->dam_r_no = 4 ;
	dm_quake_1( w ) ;
	dm_air_set( w ) ;
}

static void dm_set_22( PLAYER_WORK *w )
{
	w->dam_r_no = 0 ;
	dm_rl_set( w ) ;
	pl_char_set( w, 1, dm_char_tbl[w->dam_type] ) ;
	dm_quake_2( w ) ;
	if( w->hit_stop == 0 && w->hit_stop2 == 0 ) dm_00_1( w ) ;
}

static void dm_set_24( PLAYER_WORK *w )
{
	w->dam_r_no = 4 ;
	dm_quake_2( w ) ;
	dm_air_set( w ) ;
}

static void dm_set_27( PLAYER_WORK *w )
{
	w->dam_r_no = 4 ;
	dm_quake_3( w ) ;
	dm_air_set( w ) ;
}

static void dm_set_35( PLAYER_WORK *w )
{
	w->dam_r_no = 0 ;
	dm_rl_set( w ) ;
	pl_char_set( w, 1, dm_char_tbl[w->dam_type] ) ;
	dm_quake_3( w ) ;
	if( w->hit_stop == 0 && w->hit_stop2 == 0 ) dm_00_1( w ) ;
}

static void dm_set_42( PLAYER_WORK *w )
{
	w->dam_r_no = 4 ;
	dm_quake_4( w ) ;
	dm_air_set( w ) ;
}

static void dm_set_40( PLAYER_WORK *w )
{
	w->dam_r_no = 0 ;
	dm_rl_set( w ) ;
	pl_char_set( w, 1, dm_char_tbl[w->dam_type] ) ;
	dm_quake_4( w ) ;
	if( w->hit_stop == 0 && w->hit_stop2 == 0 ) dm_00_1( w ) ;
}

static void dm_set_37( PLAYER_WORK *w )
{
	w->dam_r_no = 9 ;
	dm_rl_set( w ) ;
	pl_char_set( w, 1, dm_char_tbl[w->dam_type] ) ;
	dm_quake_2( w ) ;
	if( w->hit_stop == 0 && w->hit_stop2 == 0 ) dm_00_1( w ) ;
}

static void dm_set_25( PLAYER_WORK *w )
{
	w->dam_r_no = 5 ;
	dm_air_set( w ) ;
}

static void dm_set_26( PLAYER_WORK *w )
{
	w->dam_r_no = 4 ;
	dm_air_set( w ) ;
}

void dm_air_6_set( PLAYER_WORK *w )
{
	w->dam_r_no = 4 ;
	w->jump_flag = -1 ;
	if( pl_land_ck( w ) == 1 ) pl_floor_set( w ) ;
	pl_char_set( w, 1, 6 ) ;
}

static void dm_set_33( PLAYER_WORK *w )
{
	w->dam_r_no = 8 ;
	w->dm_elem = 0 ;
	dm_rl_set( w ) ;
	w->hit_stop = 0 ;
	w->hit_stop2 = 0 ;
	w->muteki_flag = 1 ;
	pl_char_set( w, 1, 47 ) ;
}

static void dm_set_30( PLAYER_WORK *w )
{
	w->dam_r_no = 7 ;
	w->jump_flag = 0 ;
	if( w->vitality > 0 ) w->lying_flag = 1 ;
	pl_char_set( w, 1, dm_char_tbl[w->dam_type] ) ;
}

static void dm_set_39( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	w->dam_r_no = 0 ;
	w->dm_elem = 0 ;
	if( em->routine_0 == 1 && em->routine_1 == 1 ){
		w->dam_type = 13 ;
		w->down_flag = 1 ;
		dm_set_12( w ) ;
		return ;
	}
	w->jump_flag = 0 ;
	if( w->hit_box_len0 < w->hit_box_len1 ) pl_char_set( w, 1, 3 ) ;
	else pl_char_set( w, 1, 6 ) ;
}

static void dm_guard_set( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	w->routine_3 = 2 ;
	dm_rl_set( w ) ;
	if( w->jump_flag == 0 ){
		w->dam_r_no = 1 ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		if( w->guard_point < 0 ){
			dm_guard_break( w ) ;
			return ;
		} else if( w->cpu_flag == 0 ){
			if( !w->stand_flag ) pl_char_set( w, 1, 12 ) ;
			else pl_char_set( w, 1, 15 ) ;
			return ;
		}
		if( em->low_atck_flag == 0 && ( em->jump_flag != 0 || em->stand_flag == 0 ) ){
			w->stand_flag = 0 ;
			pl_char_set( w, 1, 12 ) ;
		} else {
			w->stand_flag = 1 ;
			pl_char_set( w, 1, 15 ) ;
		}
		/* the CPU's arm ends with the check after the if, written out */
		if( w->hit_stop == 0 && w->hit_stop2 == 0 ) dm_00_1( w ) ;
		return ;
	} else {
		w->dam_r_no = 2 ;
		w->jump_flag = -1 ;
		w->catch_ng_timer = 10 ;
		if( w->guard_point < 0 ){
			dm_guard_break( w ) ;
			return ;
		} else pl_char_set( w, 1, 18 ) ;
	}
	if( w->hit_stop == 0 && w->hit_stop2 == 0 ) dm_00_1( w ) ;
}

static void dm_guard_break( PLAYER_WORK *w )
{
	pl_guard_init( w ) ;
	w->stun_point = 0 ;
	w->stun_reset_timer = 0 ;
	w->guard_break_timer = 60 ;
	w->timer0 = 0 ;
	if( w->jump_flag ) pl_char_set( w, 1, 18 ) ;
	else if( w->stand_flag == 0 ) pl_char_set( w, 1, 12 ) ;
	else pl_char_set( w, 1, 15 ) ;
}

static void dm_00_1( PLAYER_WORK *w )
{
	if( w->hit_stop > 0 ) w->hit_stop -- ;
	if( w->hit_stop2 > 0 ) w->hit_stop2 -- ;
	if( w->hit_stop <= 0 && w->hit_stop2 <= 0 ){
		w->routine_2 ++ ;
		w->routine_3 = 0 ;
		w->hit_stop = 0 ;
		w->hit_stop2 = 0 ;
		dm_01( w ) ;
		return ;
	}
	if( w->dam_r_no != 1 ){
		w->quake_x = hit_quake_tbl[w->hit_stop] ;
		if( w->dm_rl == 0 ) w->quake_x = -w->quake_x ;
		pl_char_move1( w ) ;
	}
}

static void dm_00_2( PLAYER_WORK *w )
{
	if( -- w->hit_stop < 0 && -- w->hit_stop2 < 0 ){
		w->routine_2 ++ ;
		w->routine_3 = 0 ;
		w->hit_stop = 0 ;
		w->hit_stop2 = 0 ;
		dm_01( w ) ;
	}
	else {
#ifdef CVS2_REV2
		if( w->hit_stop < 0 ) w->hit_stop = 0 ;
		if( w->hit_stop2 < 0 ) w->hit_stop2 = 0 ;
#endif
		if( w->dam_r_no != 1 ){
			w->quake_x = hit_quake_tbl[w->hit_stop] ;
			if( w->dm_rl == 0 ) w->quake_x = -w->quake_x ;
			pl_char_move1( w ) ;
		}
	}
}

/*==============================================================*/
/*	routine_2 1: by the kind of the reaction						*/
/*==============================================================*/
static void dm_01( PLAYER_WORK *w )
{
	static void ( *dm_01_tbl[] )( PLAYER_WORK *w ) = {
		dm_stand, dm_guard, dm_air_guard, dm_air, dm_down,
		dm_slide, dm_piyo, dm_crumple, dm_anime, dm_catch,
	} ;

	if( w->hit_stop != 0 || w->hit_stop2 != 0 ){
		if( w->hit_stop2 != 0 ) w->hit_stop2 -- ;
		else if( w->hit_stop != 0 ){
			pl_char_move1( w ) ;
			w->hit_stop -- ;
		}
	} else dm_01_tbl[w->dam_r_no]( w ) ;
}

/*--------------------------------------------------------------*/
/*	kind 0: standing or crouching									*/
/*--------------------------------------------------------------*/
static void dm_stand( PLAYER_WORK *w )
{
	static void ( *dm_stand_tbl[] )( PLAYER_WORK *w ) = { dm_stand_0, dm_stand_1, dm_stand_2, dm_stand_3 } ;

	dm_stand_tbl[w->routine_3]( w ) ;
}

static void dm_stand_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	dm_stand_1( w ) ;
}

static void dm_stand_1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( dm_back_move( w, 0 ) == 1 ){
		if( w->dam_type == 49 ){
			if( w->vitality >= 0 ) dm_set_33( w ) ;
			else {
				w->routine_3 = 3 ;
				pl_char_set( w, 1, 48 ) ;
			}
		} else {
			w->dm_elem = 0 ;
			if( w->xyz.y.w.h != w->ground_y ){
				w->routine_0 = 1 ;
				w->routine_1 = 1 ;
				w->routine_2 = 1 ;
				w->routine_3 = 0 ;
				w->dam_type = 13 ;
				dm_set_13( w ) ;
			} else w->routine_3 ++ ;
		}
	} else if( w->vitality < 0 && w->dam_type == 34 ){
		w->routine_3 = 3 ;
		pl_char_set( w, 1, 48 ) ;
	}
}
static void dm_stand_2( PLAYER_WORK *w )
{
	if( w->vitality < 0 ){
		dm_ko_down( w ) ;
		return ;
	}
	dm_end_set( w ) ;
	w->down_flag = 0 ;
	w->back_flag = 0 ;
	w->damage_flag = 0 ;
}

static void dm_stand_3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) dm_ko_set( w ) ;
}

/*--------------------------------------------------------------*/
/*	kind 1: guarding												*/
/*--------------------------------------------------------------*/
static void dm_guard( PLAYER_WORK *w )
{
	static void ( *dm_guard_tbl[] )( PLAYER_WORK *w ) = {
		dm_guard_0, dm_guard_1, dm_guard_2, dm_guard_3, dm_guard_4,
	} ;

	dm_guard_tbl[w->routine_3]( w ) ;
}

static void dm_guard_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->dm_elem = 0 ;
	if( w->guard_break_timer == 0 ){
		dm_guard_1( w ) ;
		return ;
	}
	w->routine_3 = 3 ;
	w->escape_ng = 1 ;
	pl_char_set( w, 1, !w->stand_flag ? 43 : 44 ) ;
	dm_guard_3( w ) ;
}

static void dm_guard_1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( dm_back_move( w, 1 ) == 1 ){
		w->routine_3 ++ ;
		w->rl_flag = ( w->dm_rl ^ 1 ) & 1 ;
		dm_guard_2( w ) ;
		return ;
	} else if( w->vitality < 0 ){
		pl_char_move( w ) ;
		return ;
	} else if( w->guard_break_timer != 0 ){
		pl_char_move( w ) ;
		return ;
	} else if( w->cpu_flag != 0 ){
		if( !em->low_atck_flag && ( em->jump_flag != 0 || em->stand_flag == 0 ) ){
			w->stand_flag = 0 ;
			pl_char_set( w, 1, 12 ) ;
		} else {
			w->stand_flag = 1 ;
			pl_char_set( w, 1, 15 ) ;
		}
		return ;
	} else if( ( w->rl_sw.now & KEY_BACK ) == 0 ){
		pl_char_move( w ) ;
		return ;
	} else if( ( w->rl_sw.now & KEY_DOWN ) == 0 ){
		w->stand_flag = 0 ;
		pl_char_set( w, 1, 12 ) ;
	} else {
		w->stand_flag = 1 ;
		pl_char_set( w, 1, 15 ) ;
	}
}

int dm_up_ck( PLAYER_WORK *w )
{
	if( w->rl_sw.now & KEY_UP ) return 1 ;
	return 0 ;
}

static void dm_guard_2( PLAYER_WORK *w )
{
	if( w->vitality < 0 ){
		dm_ko_down( w ) ;
		return ;
	}
	dm_end_set( w ) ;
	w->down_flag = 0 ;
	w->back_flag = 0 ;
}

static void dm_guard_3( PLAYER_WORK *w )
{
	if( w->guard_break_timer == 0 ){
		w->routine_3 = 2 ;
		w->back_cnt = 10 ;
	} else {
		pl_char_move( w ) ;
	}
}

static void dm_guard_4( PLAYER_WORK *w )
{
	if( w->guard_break_timer == 0 ){
		w->routine_3 = 2 ;
		w->back_cnt = 10 ;
	} else {
		pl_char_move( w ) ;
	}
}

/*--------------------------------------------------------------*/
/*	kind 2: guarding in the air										*/
/*--------------------------------------------------------------*/
static void dm_air_guard( PLAYER_WORK *w )
{
	static void ( *dm_air_guard_tbl[] )( PLAYER_WORK *w ) = {
		dm_air_guard_0, dm_air_guard_1, dm_air_guard_2, dm_air_guard_3, dm_air_guard_4,
	} ;

	dm_air_guard_tbl[w->routine_3]( w ) ;
}

static void dm_air_guard_0( PLAYER_WORK *w )
{
	HIT_DATA *hd = hit_data_p[w->pl_index] ;
	PLAYER_WORK *em = w->em_w ;

	w->routine_3 ++ ;
	w->dm_elem = 0 ;
	w->dir = -1 ;
	w->jump_flag = -1 ;
	if( w->guard_break_timer == 0 ){
		if( hd->kind_of_waza == WAZA_NORMAL ){
			switch( em->atck_level ){
			case 0 :
				w->timer0 = 11 ;
				w->rate_x = -0x40000 ;
				w->rate_gx = 0 ;
				break ;
			case 1 :
				w->timer0 = 15 ;
				w->rate_x = -0x50000 ;
				w->rate_gx = 0 ;
				break ;
			case 2 :
				w->timer0 = 19 ;
				w->rate_x = -0x60000 ;
				w->rate_gx = 0 ;
				break ;
			default :
				w->timer0 = 19 ;
				w->rate_x = -0x60000 ;
				w->rate_gx = 0 ;
				break ;
			}
			pl_spd_dir_set( w ) ;
		} else {
			w->timer0 = 19 ;
			w->rate_x = -0x60000 ;
			w->rate_gx = 0 ;
			pl_spd_dir_set( w ) ;
		}
		w->rate_y = 0x10000 ;
		w->rate_gy = -0x6800 ;
		dm_air_guard_1( w ) ;
		return ;
	}
	w->routine_3 = 3 ;
	w->timer0 = 19 ;
	w->rate_x = -0x60000 ;
	w->rate_gx = 0 ;
	w->rate_y = 0x10000 ;
	w->rate_gy = -0x6800 ;
	w->escape_ng = 1 ;
	pl_spd_dir_set( w ) ;
	pl_char_set( w, 1, 45 ) ;
	dm_air_guard_3( w ) ;
}

static void dm_air_guard_1( PLAYER_WORK *w )
{
	w->back_flag = 0 ;
	if( w->kabe_flag && dm_back_move( w, 1 ) == 1 ) w->routine_3 ++ ;
	dm_air_guard_2( w ) ;
}

static void dm_air_guard_2( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 && w->rate_y < 0 ){
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 3 ;
		w->routine_3 = 2 ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		w->atck_flag = 0 ;
		if( w->sjump_flag == +0 ) pl_char_set( w, 0, 17 ) ;	/* -1 a short hop, 0 a jump, +1 a super jump */
		else pl_char_set( w, 0, 17 ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}

static void dm_air_guard_3( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->back_cnt = 10 ;
	dm_air_guard_4( w ) ;
}

static void dm_air_guard_4( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 && w->rate_y < 0 ){
		w->routine_3 = 3 ;
		w->dam_r_no = 1 ;
		w->escape_ng = 1 ;
		pl_floor_set( w ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		w->jump_flag = 0 ;
		w->atck_flag = 0 ;
		w->stand_flag = 1 ;
		w->guard_break_timer = 60 ;
		w->timer0 = 0 ;
		pl_char_set( w, 1, 35 ) ;
		dm_guard_3( w ) ;
	} else pl_char_move( w ) ;
}

/*--------------------------------------------------------------*/
/*	kind 3: knocked into the air, to land on its feet				*/
/*--------------------------------------------------------------*/
static void dm_air( PLAYER_WORK *w )
{
	static void ( *dm_air_tbl[] )( PLAYER_WORK *w ) = { dm_air_0, dm_air_1 } ;

	dm_air_tbl[w->routine_3]( w ) ;
}

static void dm_air_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
	w->back_flag = 0 ;
	w->dm_elem = 0 ;
	dm_spd_set( w, 0 ) ;
	w->jump_flag = -1 ;
	w->cg_ctr = 1 ;
	dm_air_1( w ) ;
}

static void dm_air_1( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 && w->rate_y < 0 ){
		pl_floor_set( w ) ;
		dm_end_set( w ) ;
		w->down_flag = 0 ;
		w->back_flag = 0 ;
		w->damage_flag = 0 ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
	}
	if( w->rate_y < 0 ){
		w->muteki_flag = 1 ;
		w->catch_ng_timer = 2 ;
		pl_char_move( w ) ;
	}
}

/*--------------------------------------------------------------*/
/*	kind 4: knocked down											*/
/*--------------------------------------------------------------*/
static void dm_down( PLAYER_WORK *w )
{
	static void ( *dm_down_tbl[] )( PLAYER_WORK *w ) = {
		dm_down_0, dm_down_1, dm_down_2, dm_down_3, dm_down_4, dm_down_5,
	} ;

	dm_down_tbl[w->routine_3]( w ) ;
}

static void dm_down_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
	w->back_flag = 0 ;
	dm_spd_set( w, 0 ) ;
	w->jump_flag = -1 ;
	if( w->dizzy_flag != 0 && w->vitality >= 0 ){
		w->escape_ng = 1 ;
		w->ukemi_ng = 1 ;
		ef_piyo_set( w ) ;
	}
	dm_down_1( w ) ;
}

static void dm_down_1( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 && w->rate_y < 0 ){
		w->routine_3 ++ ;
		w->timer0 = 6 ;
		pl_floor_set( w ) ;
		w->down_flag = 0 ;
		w->back_flag = 0 ;
		w->damage_flag = 0 ;
		w->dm_elem = 0 ;
		w->jump_flag = 0 ;
		if( w->vitality > 0 ) w->lying_flag = 1 ;
		dm_voice_req( w ) ;
		ef_land_shake_set( w, 0, 0 ) ;
		quake_set( 0 ) ;
		pl_se50_set( w ) ;
		pl_char_set( w, 1, 20 ) ;
	}
	pl_char_move( w ) ;
}

static void dm_down_2( PLAYER_WORK *w )
{
	if( pl_ukemi_ck( w ) == 1 ){
		pl_ukemi_set( w ) ;
	} else {
		pl_char_move( w ) ;
		if( -- w->timer0 == 0 ){
			w->routine_3 ++ ;
			w->jump_flag = -1 ;
			dm_spd_set( w, 1 ) ;
			pl_char_set( w, 1, 21 ) ;
		}
	}
}

static void dm_down_3( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 && w->rate_y < 0 ){
		w->routine_3 ++ ;
		if( w->vitality >= 0 && w->dizzy_flag == 0 && w->down_delay_ok == 1 ){
#ifdef TARGET_DC
			switch( Sys->safe_fall[w->pl_index] ){
			case 0:
#endif
			if( w->cpu_flag == 0 ){
				if( ( w->pl_sw.now & ( KEY_LP | KEY_MP ) ) == ( KEY_LP | KEY_MP ) || ( w->pl_sw.now & ( KEY_LP | KEY_HP ) ) == ( KEY_LP | KEY_HP )
				 || ( w->pl_sw.now & ( KEY_MP | KEY_HP ) ) == ( KEY_MP | KEY_HP ) ){
					w->down_timer += 15 ;
					pl_groove_ef_set( w, 4 ) ;
				}
			} else if( ( random() & 63 ) < w->cpu_level && ( random() & 1 ) == 0 ){
				w->down_timer += 15 ;
				pl_groove_ef_set( w, 4 ) ;
			}
#ifdef TARGET_DC
				break ;
			case 1:
			case 2:
				break ;
			case 3:
				w->down_timer += 15 ;
				pl_groove_ef_set( w, 4 ) ;
				break ;
			case 5:
			case 4:
				if( random() & 1 ){
					w->down_timer += 15 ;
					pl_groove_ef_set( w, 4 ) ;
				}
				break ;
			}
#endif
		}
		w->down_timer += 8 ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_se51_set( w ) ;
		pl_char_set( w, 1, 22 ) ;
	}
	pl_char_move( w ) ;
}

static void dm_down_4( PLAYER_WORK *w )
{
	if( -- w->down_timer <= 0 ){
		if( w->vitality < 0 ){
			dm_ko_down( w ) ;
			return ;
		}
		w->routine_3 ++ ;
		w->lying_flag = 0 ;
		pl_char_set( w, 1, 25 ) ;
	} else {
		pl_char_move( w ) ;
	}
}

static void dm_down_5( PLAYER_WORK *w )
{
	/* the frames it stays down, picked at random */
	static const Sint16 down_timer_tbl[16] = {
		120, 120, 120, 120, 120, 180, 180, 180, 180, 180, 180, 180, 180, 180, 300, 300,
	} ;

	if( w->cg_end_flag < 0 ){
		if( w->dizzy_flag != 0 ){
			w->dam_r_no = 6 ;
			w->routine_3 = 0 ;
			w->stun_reset_timer = 0 ;
			w->stun_point = 0 ;
			w->dizzy_flag = 0 ;
			w->stand_flag = 0 ;
			w->tobi_cnt = 0 ;
			w->muteki_flag = 0 ;
			w->escape_ng = 1 ;
			w->timer = down_timer_tbl[random() & 15] ;
			w->timer += down_timer_add[w->pl_type] ;
			pl_char_set( w, 1, 26 ) ;
			pl_groove_se2_set( w ) ;
			if( ( w->pl_type == PL_EVIL_RYU || w->pl_type == PL_OROCHI_IORI || w->pl_type == PL_SHIN_GOUKI || w->pl_type == PL_GOD_RUGAL ) && w->cpu_flag ){
				dm_end_set( w ) ;
				w->stand_flag = 0 ;
				w->muteki_flag = 0 ;
				w->down_flag = 0 ;
				w->tobi_cnt = 0 ;
				w->back_flag = 0 ;
				w->damage_flag = 0 ;
				w->timer = 0 ;
				w->dm_elem = 0 ;
				pl_se79_set( w ) ;
			}
		} else {
			dm_end_set( w ) ;
			w->down_flag = 0 ;
			w->back_flag = 0 ;
			w->damage_flag = 0 ;
			w->stand_flag = 0 ;
			w->muteki_flag = 0 ;
		}
	}
	pl_char_move( w ) ;
}

/*--------------------------------------------------------------*/
/*	kind 5: knocked down to slide along the floor					*/
/*--------------------------------------------------------------*/
static void dm_slide( PLAYER_WORK *w )
{
	static void ( *dm_slide_tbl[] )( PLAYER_WORK *w ) = { dm_down_0, dm_slide_1, dm_slide_2 } ;

	dm_slide_tbl[w->routine_3]( w ) ;
}

static void dm_slide_1( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 && w->rate_y < 0 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		w->timer0 = 4 ;
		w->muteki_flag = 1 ;
		if( w->rate_x < 0 ){
			w->rl_flag = 1 ;
			w->rate_x = -0x60000 ;
		} else {
			w->rl_flag = 0 ;
			w->rate_x = 0x60000 ;
		}
		pl_char_set( w, 1, 31 ) ;
		return ;
	}
	if( w->rate_y < 0 ) pl_char_move( w ) ;
}

static void dm_slide_2( PLAYER_WORK *w )
{
	w->xyz.x.l += w->rate_x ;
	if( w->cg_end_flag < 0 && -- w->timer0 == 0 ){
		if( w->vitality < 0 ){
			dm_ko_down( w ) ;
			return ;
		} else if( w->dizzy_flag != 0 ){
			w->dam_r_no = 4 ;
			w->routine_3 = 5 ;
			pl_char_set( w, 1, 25 ) ;
			return ;
		}
		dm_end_set( w ) ;
		w->down_flag = 0 ;
		w->back_flag = 0 ;
		w->damage_flag = 0 ;
		dm_rl_set( w ) ;
		w->stand_flag = 1 ;
	} else {
		pl_char_move( w ) ;
	}
}

/*--------------------------------------------------------------*/
/*	kind 6: dizzy, till the time is mashed away						*/
/*--------------------------------------------------------------*/
static void dm_piyo( PLAYER_WORK *w )
{
	int n ;

	if( Sys->time_over == 0 || pl_finish_ck( w ) == 0 ){
		n = piyo_sw_ck( w ) ;
		switch( n ){
		case 2 :
			pl_char_move( w ) ;
		case 1 :
			pl_char_move( w ) ;
			break ;
		case 3 :
			w->cg_ctr = 1 ;
			pl_char_move( w ) ;
			break ;
		}
		w->timer -= n ;
	}
	if( -- w->timer < 0 ){
		dm_end_set( w ) ;
		w->down_flag = 0 ;
		w->tobi_cnt = 0 ;
		w->back_flag = 0 ;
		w->damage_flag = 0 ;
		w->timer = 0 ;
		w->dm_elem = 0 ;
		pl_se79_set( w ) ;
		return ;
	}
	pl_char_move( w ) ;
}

static int piyo_sw_ck( PLAYER_WORK *w )
{
	Uint8 n = 0 ;

	if( w->pl_sw.chg & KEY_LEVER ) n = 2 ;
	if( w->pl_sw.on & KEY_BUTTON ) n ++ ;
	return n ;
}

/*--------------------------------------------------------------*/
/*	kind 7: crumpling to the floor									*/
/*--------------------------------------------------------------*/
static void dm_crumple( PLAYER_WORK *w )
{
	static void ( *dm_crumple_tbl[] )( PLAYER_WORK *w ) = { dm_crumple_0, dm_crumple_1 } ;

	dm_crumple_tbl[w->routine_3]( w ) ;
}

static void dm_crumple_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer0 = 30 ;
	if( w->dizzy_flag != 0 && w->vitality >= 0 ) ef_piyo_set( w ) ;
}

static void dm_crumple_1( PLAYER_WORK *w )
{
	if( -- w->timer0 == 0 ){
		if( w->vitality >= 0 ){
			pl_floor_set( w ) ;
			w->dam_r_no = 4 ;
			if( w->dizzy_flag == 0 ){
				w->routine_3 = 4 ;
				w->down_timer += 8 ;
				pl_char_set( w, 1, 27 ) ;
			} else {
				w->routine_3 = 5 ;
				pl_char_set( w, 1, 25 ) ;
			}
		} else {
			dm_ko_down( w ) ;
		}
	} else {
		pl_char_move( w ) ;
	}
}

/*--------------------------------------------------------------*/
/*	kind 8: to the end of its animation								*/
/*--------------------------------------------------------------*/
static void dm_anime( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		dm_end_set( w ) ;
		w->down_flag = 0 ;
		w->tobi_cnt = 0 ;
		w->back_flag = 0 ;
		w->damage_flag = 0 ;
		w->timer = 0 ;
		w->dm_elem = 0 ;
	} else {
		pl_char_move( w ) ;
	}
}

/*--------------------------------------------------------------*/
/*	kind 9: caught in a hold, till it is mashed out					*/
/*--------------------------------------------------------------*/
static void dm_catch( PLAYER_WORK *w )
{
	static void ( *dm_catch_tbl[] )( PLAYER_WORK *w ) = { dm_catch_0, dm_catch_1 } ;

	dm_catch_tbl[w->routine_3]( w ) ;
}

static void dm_catch_0( PLAYER_WORK *w )
{
	if( dm_back_move( w, 0 ) == 1 ){
		w->routine_3 ++ ;
		w->timer0 = 60 ;
	}
	pl_char_move( w ) ;
}

static void dm_catch_1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->cpu_flag ){
		w->dm_quake = 2 ;
		if( ( random() & 63 ) < w->cpu_level ) w->timer0 -= 3 ;
		if( ( random() & 63 ) < w->cpu_level ) w->timer0 -= 1 ;
	} else if( w->pl_sw.chg ){
		w->dm_quake = 2 ;
		if( w->pl_sw.chg & KEY_LEVER ) w->timer0 -= 3 ;
		if( w->pl_sw.chg & KEY_BUTTON ) w->timer0 -= 1 ;
	}
	if( -- w->timer0 <= 0 ){
		w->timer0 = 60 ;
		pl_catch_hit_set( em, w->catch_hit_no ) ;
#ifdef TARGET_DC
		if( Sys->no_death_flag && w->vitality < 0 ) w->vitality = 0 ;
#endif
		if( w->vitality < 0 || Sys->time_over != 0 || pl_finish_ck( w ) == 1 || -- w->timer1 == 0 ){
			if( w->vitality < 0 ) w->vitality = -1 ;
			w->dm_hold_flag = 0 ;
			w->dm_elem = 0 ;
			w->routine_0 = 1 ;
			w->routine_1 = 1 ;
			w->routine_2 = 1 ;
			w->routine_3 = 0 ;
			w->dam_type = 24 ;
			dm_set_13( w ) ;
		}
	}
	pl_char_move( w ) ;
}

/* on to routine_2 2, its recovery */
static void dm_end_set( PLAYER_WORK *w )
{
	w->routine_0 = 1 ;
	w->routine_1 = 1 ;
	w->routine_2 = 2 ;
	w->routine_3 = 0 ;
	w->reversal_ok = 1 ;
}

/*==============================================================*/
/*	routine_2 2: its recovery, back to its free moves				*/
/*==============================================================*/
static void dm_02( PLAYER_WORK *w )
{
	w->catch_ng_timer = 6 ;
	w->dm_elem = 0 ;
	w->stun_ng_flag = 0 ;
	w->combo_dm_cnt = 0 ;
	w->hit_stop = 0 ;
	w->hit_stop2 = 0 ;
	w->back_stop = 0 ;
	w->muteki_flag = 0 ;
	w->caught_flag = 0 ;
	w->damage_flag = 0 ;
	w->dizzy_flag = 0 ;
	w->dm_hold_flag = 0 ;
	dm_rl_set( w ) ;
	pl_dummy( w ) ;
	guard_mark_set( w ) ;
	pl_floor_set( w ) ;
	pl_flag_clear( w ) ;
	if( w->cpu_flag ){
		w->em_r_no_1 = 0 ;
		w->em_r_no_2 = 0 ;
		w->em_r_no_3 = 0 ;
		w->damage_flag = 0 ;
		w->muteki_flag = 0 ;
		w->reversal_ok = 0 ;
		if( w->em_recover ) cpu_recover( w ) ;
		if( cpu_em_atck_ck( w ) == 1 ){
			cpu_guard_set( w ) ;
			return ;
		} else if( w->stand_flag == 0 ) pl_nml_set( w ) ;
		else pl_crouch_set( w ) ;
		return ;
	}
	w->reversal_ok = 1 ;
	if( pl_roll_ck( w ) == 1 ){
		pl_roll_set( w ) ;
		return ;
	} else if( pl_charge_ck( w ) == 1 ){
		pl_charge_set( w ) ;
		return ;
	}
	w->reversal_ok = 0 ;
	if( pl_catch_req_ck( w ) == 1 ){
		pl_catch_start( w ) ;
		return ;
	} else if( pl_nml_atck_ck( w ) == 1 ){
		pl_nml_atck_set( w ) ;
		return ;
	} else if( pl_guard_ck2( w ) == 1 ){
		pl_guard_set( w ) ;
		return ;
	} else if( ( w->pl_sw.now & KEY_DOWN ) == 0 ) pl_nml_set( w ) ;
	else pl_crouch_set( w ) ;
}

/* it faces as it was hit, unless the opponent holds it */
static void dm_rl_set( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->dm_rl_keep == 0 ) w->rl_flag = w->rl_waza ;
}

/* its speeds as it is knocked away, by the hit's strength */
void dm_spd_set( PLAYER_WORK *w, int no )
{
	const Sint32 *spd ;

	no = dm_spd_no_tbl[w->damage_vec * 2 + no] ;
	spd = dm_spd_tbl[no] ;
	if( w->dm_rl == 0 ){
		w->rate_x = -spd[0] ;
		w->rate_gx = -spd[1] ;
	} else {
		w->rate_x = spd[0] ;
		w->rate_gx = spd[1] ;
	}
	w->rate_y = spd[2] ;
	w->rate_gy = spd[3] ;
}

/* beaten as it lies down */
static void dm_ko_down( PLAYER_WORK *w )
{
	dm_ko_set( w ) ;
	pl_char_set( w, 1, 27 ) ;
}

static void dm_ko_set( PLAYER_WORK *w )
{
	w->routine_0 = 1 ;
	w->routine_1 = 6 ;
	w->routine_2 = 0 ;
	w->routine_3 = 0 ;
	w->lying_flag = 1 ;
}

/* pushed back by the hit, 1 once it has gone the whole way */
static int dm_back_move( PLAYER_WORK *w, Sint8 no )
{
	PLAYER_WORK *em = w->em_w ;
	HIT_DATA *hd = hit_data_p[w->pl_index] ;
	const Sint16 *tbl ;
	int i ;
	Sint16 x ;

	w->back_flag = 0 ;
	no += w->back_no * 2 ;
	i = dm_back_no_tbl[no] ;
	tbl = dm_back_tbl[i] ;
	x = tbl[w->back_cnt] ;
	if( em->orig_combo_timer != 0 && em->jump_flag == 0 && hd->kind_of_waza == WAZA_NORMAL ){
		if( x >= 0 ) x = x / 2 ;
	}
	if( x >= 0 ){
		if( x != 0 && ( w->back_cnt & 3 ) == 0 && w->jump_flag == 0 ) ef_back_dust_set( w ) ;
		w->back_cnt ++ ;
		w->back_flag = 1 ;
		if( w->dm_rl == 0 ) x = -x ;
		if( w->vitality < 0 ) x = x * 2 ;
		if( w->back_stop == 0 ) w->xyz.x.w.h += x ;
		else w->back_stop -- ;
		return 0 ;
	}
	return 1 ;
}

/* a hit's start: what the last one left cleared */
void dm_work_clear( PLAYER_WORK *w )
{
	if( w->orig_combo_timer != 0 ){
		w->gauge = w->orig_combo_timer / 2 ;
		w->orig_combo_timer = 0 ;
	}
	w->col.a = 1.0f ;
	pl_dummy( w ) ;
	w->atck_flag = 0 ;
	w->back_flag = 0 ;
	w->back_cnt = 0 ;
	w->back_stop = 0 ;
	w->yoke_flag = 0 ;
	w->low_atck_flag = 0 ;
	if( w->muteki_keep_flag == 0 ){
		w->muteki_flag = 0 ;
		w->muteki_timer = 0 ;
		w->roll_muteki_timer = 0 ;
		w->cc_muteki_timer = 0 ;
	}
	w->muteki_keep_flag = 0 ;
	w->reversal_flag = 0 ;
	w->scroll_stop = 0 ;
	w->kabe_push_ng = 0 ;
	w->hit_end_flag = 0 ;
	w->wall_ng_flag = 0 ;
	w->bound_flag = 0 ;
	w->rate_x = 0 ;
	w->rate_y = 0 ;
	w->rate_gx = 0 ;
	w->rate_gy = 0 ;
	w->chained_flag = 0 ;
	w->guard_break_timer = 0 ;
	w->guard_break_flag = 0 ;
	w->chain_flag = 0 ;
	w->prio_flag = 0 ;
	w->dm_rl_keep = 0 ;
	w->chain_sw = 0 ;
	w->sa_cancel_flag = 0 ;
	w->atemi_ng = 0 ;
	w->orig_cancel_ng = 0 ;
	w->chouhatsu_flag = 0 ;
	w->hit_jump_flag = 0 ;
	if( w->pl_type == PL_DHALSIM ) PL05_LW( w )->air_move_flag = 0 ;
}

/****************************************************************/
/*			A fighter throwing, by routine_2 (routine_1 2)		*/
/****************************************************************/
void pl_catch( PLAYER_WORK *w )
{
	static void ( *catch_tbl[] )( PLAYER_WORK *w ) = { catch_00, catch_01, catch_02, catch_03 } ;

	catch_tbl[w->routine_2]( w ) ;
	if( w->catch_flag == 0 ) pl_scr_end_set( w ) ;
}

static void catch_00( PLAYER_WORK *w )
{
	if( w->atck_type == 0 ){
		w->routine_2 ++ ;
		if( w->catch_pk == 0 ){
			w->timer0 = 3 ;
			pl_char_set( w, 0, 54 ) ;
		} else {
			w->timer0 = 5 ;
			pl_char_set( w, 0, 55 ) ;
		}
		catch_01( w ) ;
		return ;
	}
	w->routine_2 = 3 ;
	w->escape_ng = 1 ;
	pl_catch_voice_set( w ) ;
	w->atck_level = 0 ;
	catch_03( w ) ;
}

static void catch_01( PLAYER_WORK *w )
{
	if( -- w->timer0 <= 0 ){
		w->routine_2 ++ ;
		if( w->catch_pk == 0 ){
			if( pl_catch_ck( w, w->catch_no_f ) != 1 ){
				pl_sound14_set( w ) ;
				pl_char_set( w, 0, 56 ) ;
				return ;
			}
			w->routine_2 = 3 ;
			catch_rl_set( w ) ;
			w->atck_level = 0 ;
			catch_03( w ) ;
		} else {
			if( pl_catch_ck( w, w->catch_no_b ) == 1 ){
				w->routine_2 = 3 ;
				catch_rl_set( w ) ;
				w->atck_level = 0 ;
				catch_03( w ) ;
			} else {
				pl_sound14_set( w ) ;
				pl_char_set( w, 0, 57 ) ;
			}
		}
	} else {
		pl_char_move( w ) ;
	}
}
static void catch_02( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	pl_char_move( w ) ;
}

static void catch_03( PLAYER_WORK *w )
{
	pl_catch_tbl[w->pl_type]( w ) ;
}

/* the places kept for an escape, and the way the throw goes, by the stick */
static void catch_rl_set( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	catch_rl = w->rl_flag ;
	catch_x = w->xyz.x.w.h ;
	catch_em_x = em->xyz.x.w.h ;
	if( w->cpu_flag == 0 ){
		if( w->pad_sw.now & ( KEY_LEFT | KEY_RIGHT ) ){
			if( w->pad_sw.now & KEY_LEFT ) w->rl_flag = 0 ;
			else w->rl_flag = 1 ;
		}
	} else if( scr_work.center_x.w.h > 0 ) w->rl_flag = 0 ;
	else w->rl_flag = 1 ;
	pl_catch_voice_set( w ) ;
	pl_catch_em_set( w ) ;
}

/****************************************************************/
/*			A fighter thrown, by routine_3 (routine_1 3)		*/
/****************************************************************/
void pl_caught( PLAYER_WORK *w )
{
	static void ( *caught_tbl[] )( PLAYER_WORK *w ) = { caught_00, caught_01, caught_02 } ;

	caught_tbl[w->routine_3]( w ) ;
	pl_scr_end_set2( w ) ;
}

static void caught_00( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	w->routine_3 ++ ;
	w->muteki_flag = 0 ;
	w->muteki_timer = 0 ;
	w->roll_muteki_timer = 0 ;
	w->dm_elem = 0 ;
	if( em->catch_pk == 0 ) w->timer0 = 7 ;
	else w->timer0 = 3 ;
	caught_01( w ) ;
}

/* the throw escaped by the buttons, in its first frames */
static void caught_01( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->escape_ng == 0 && w->vitality >= 0 && w->timer0 ){
		w->timer0 -- ;
		if( em->atck_type == 0 && em->routine_0 == 1 && em->routine_1 == 2 ){
			if( w->cpu_flag == 0 ){
				if( ( w->pl_sw.now & ( KEY_FORWARD | KEY_BACK ) ) && ( w->pl_sw.on & ( KEY_HP | KEY_HK ) ) ) escape_set( w ) ;
			} else if( w->timer0 == 1 && ( random() & 63 ) < w->cpu_level ){
				escape_set( w ) ;
			}
		}
	}
}

static void caught_02( PLAYER_WORK *w )
{
	if( -- w->timer1 == 0 ){
		dm_end_set( w ) ;
		w->down_flag = 0 ;
		w->tobi_cnt = 0 ;
		w->back_flag = 0 ;
		w->damage_flag = 0 ;
		w->timer = 0 ;
		w->dm_elem = 0 ;
		w->catch_ng_timer = 6 ;
	} else {
		if( -- w->timer0 ) w->xyz.x.l -= w->rate_x ;
		pl_char_move( w ) ;
	}
}

/* both fighters pushed apart by an escape */
static void escape_set( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	Sint16 x ;

	w->escape_flag = 1 ;
	w->escape_ng = 1 ;
	em->escape_ng = 1 ;
	w->combo_dm_cnt = 0 ;
	em->combo_dm_cnt = 0 ;
	w->routine_0 = 1 ;
	w->routine_1 = 3 ;
	w->routine_2 = 0 ;
	w->routine_3 = 2 ;
	em->routine_0 = 1 ;
	em->routine_1 = 3 ;
	em->routine_2 = 0 ;
	em->routine_3 = 2 ;
	w->jump_flag = 0 ;
	em->jump_flag = 0 ;
	pl_floor_set( w ) ;
	pl_floor_set( em ) ;
	w->timer1 = 32 ;
	em->timer1 = 32 ;
	em->rl_flag = catch_rl ;
	w->rl_flag = em->rl_flag ^ 1 ;
	w->xyz.x.w.h = catch_em_x ;
	em->xyz.x.w.h = catch_x ;
	if( w->rl_flag ){
		w->xyz.x.w.h += 32 ;
		em->xyz.x.w.h -= 32 ;
		w->rate_x = 0x20000 ;
		em->rate_x = -0x20000 ;
	} else {
		w->xyz.x.w.h -= 32 ;
		em->xyz.x.w.h += 32 ;
		w->rate_x = -0x20000 ;
		em->rate_x = 0x20000 ;
	}
	w->timer0 = 30 ;
	em->timer0 = 30 ;
	w->catch_ang = 0 ;
	em->catch_ang = 0 ;
	w->disp_ang = 0 ;
	em->disp_ang = 0 ;
	pl_char_set( w, 0, 52 ) ;
	pl_char_set( em, 0, 53 ) ;
	pl_se41_set( w ) ;
	x = abs( ( w->xyz.x.w.h - em->xyz.x.w.h ) / 2 ) ;
	ef_escape_set( w, x, 48 ) ;
}

/****************************************************************/
/*			A fighter's win, by routine_2 (routine_1 4)			*/
/****************************************************************/
void pl_win( PLAYER_WORK *w )
{
	static void ( *win_tbl[] )( PLAYER_WORK *w ) = { win_00, win_01, win_02, win_03 } ;

	win_tbl[w->routine_2]( w ) ;
}

static void win_00( PLAYER_WORK *w )
{
	w->routine_2 ++ ;
	w->timer0 = 10 ;
	if( w->groove_type == 1 && w->orig_combo_timer ){
		w->gauge = 0 ;
		w->orig_combo_timer = 0 ;
	}
	if( w->groove_type == 4 ) w->max_timer = 0 ;
	if( w->groove_type == 5 && w->max_timer ){
		w->max_timer = 0 ;
		w->gauge = 0 ;
	}
	if( w->groove_type == 3 ){
		w->gauge = 0 ;
		w->max_timer = 0 ;
		w->gauge_fill_cnt = 0 ;
	}
	pl_char_move( w ) ;
}

static void win_01( PLAYER_WORK *w )
{
	if( -- w->timer0 == 0 ){
		w->routine_2 ++ ;
		w->win_pose_timer = 10 ;
	}
	pl_char_move( w ) ;
}

static void win_02( PLAYER_WORK *w )
{
	if( -- w->win_pose_timer == 0 ) w->routine_2 ++ ;
	pl_t3_tbl[w->pl_type]( w ) ;
}

/* the win pose, cut short by the buttons once the loser is down */
static void win_03( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->cpu_flag == 0 ){
		if( ( w->pl_sw.on & KEY_BUTTON ) != 0 ){
			if( em->routine_1 == 4 || em->routine_1 == 6 || em->routine_1 == 5 ) pl_win_end( w ) ;
		}
	}
	pl_t3_tbl[w->pl_type]( w ) ;
}
/****************************************************************/
/*			A fighter out of time, by character (routine_1 5)	*/
/****************************************************************/
void pl_timeover( PLAYER_WORK *w )
{
	pl_timeover_tbl[w->pl_type]( w ) ;
}

/* every character's: by routine_3 */
void timeover_com( PLAYER_WORK *w )
{
	static void ( *timeover_tbl[] )( PLAYER_WORK *w ) = { timeover_00, timeover_01, timeover_02, timeover_03 } ;

	timeover_tbl[w->routine_3]( w ) ;
}

static void timeover_00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	if( w->groove_type == 1 && w->orig_combo_timer ){
		w->gauge = 0 ;
		w->orig_combo_timer = 0 ;
	}
	if( w->groove_type == 4 ) w->max_timer = 0 ;
	if( w->groove_type == 5 && w->max_timer ){
		w->max_timer = 0 ;
		w->gauge = 0 ;
	}
	if( w->groove_type == 3 ){
		w->gauge = 0 ;
		w->max_timer = 0 ;
		w->gauge_fill_cnt = 0 ;
	}
	pl_char_set( w, 0, 0 ) ;
}

static void timeover_01( PLAYER_WORK *w )
{
	if( Sys->slow_cnt == 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void timeover_02( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->win_flag == 2 ) pl_char_set( w, 0, 43 ) ;
	else pl_char_set( w, 0, 42 ) ;
}

static void timeover_03( PLAYER_WORK *w )
{
	pl_act_end( w ) ;
}

/****************************************************************/
/*			A fighter beaten, by routine_2 (routine_1 6)		*/
/****************************************************************/
void pl_ko( PLAYER_WORK *w )
{
	static void ( *ko_tbl[] )( PLAYER_WORK *w ) = { ko_00, ko_01 } ;

	ko_tbl[w->routine_2]( w ) ;
}

static void ko_00( PLAYER_WORK *w )
{
	w->routine_2 ++ ;
	w->timer0 = 10 ;
	if( w->groove_type == 1 && w->orig_combo_timer ){
		w->gauge = 0 ;
		w->orig_combo_timer = 0 ;
	}
	if( w->groove_type == 4 ) w->max_timer = 0 ;
	if( w->groove_type == 5 && w->max_timer ){
		w->max_timer = 0 ;
		w->gauge = 0 ;
	}
	if( w->groove_type == 3 ){
		w->gauge = 0 ;
		w->max_timer = 0 ;
		w->gauge_fill_cnt = 0 ;
	}
}

/* the winner's pose, cut short by the loser's buttons */
static void ko_01( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->timer0 == 0 ){
		pl_win_end( w ) ;
		if( w->cpu_flag == 0 ){
			int no = em->routine_1 ;

			if( no == 4 || no == 6 || no == 5 ){
				if( w->pl_sw.on & KEY_BUTTON ) pl_win_end( em ) ;
			}
		}
	} else {
		w->timer0 -- ;
	}
	pl_char_move( w ) ;
	pl_scr_end_set( w ) ;
}

/****************************************************************/
/*			A fighter's entrance, by routine_2 (routine_1 7)	*/
/****************************************************************/
void pl_start( PLAYER_WORK *w )
{
	static void ( *start_tbl[] )( PLAYER_WORK *w ) = { start_00, start_01, start_02 } ;

	start_tbl[w->routine_2]( w ) ;
}

/* skipped by the start button, against a boss or between two computers */
static void start_00( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	w->routine_2 ++ ;
	if( ( em->pl_type == PL_GOD_RUGAL || em->pl_type == PL_SHIN_GOUKI ) && em->cpu_flag != 0 ){
		w->routine_2 = 2 ;
		start_02( w ) ;
		return ;
	}
	if( w->cpu_flag && em->cpu_flag ){
		w->routine_2 = 2 ;
		start_02( w ) ;
		return ;
	}
	if( ( w->pl_type == PL_GOD_RUGAL || w->pl_type == PL_SHIN_GOUKI ) && w->cpu_flag ) goto sys ;	/* no button skip for these two */
	if( w->cpu_flag == 0 && ( w->rl_sw.now & KEY_START ) ){
		w->routine_2 = 2 ;
		start_02( w ) ;
		return ;
	}
	if( em->cpu_flag == 0 && ( em->rl_sw.now & KEY_START ) ){
		w->routine_2 = 2 ;
		start_02( w ) ;
		return ;
	}
sys :
#ifdef TARGET_DC
	if( Sys->home_mode == HOME_SURVIVAL || ( ( Sys->battle_type & 1 ) && Sys->round_no ) ){
#else
	if( ( Sys->battle_type & 1 ) && Sys->round_no ){
#endif
		w->routine_2 = 2 ;
		start_02( w ) ;
		return ;
	}
	pl_appear_tbl[w->pl_type]( w ) ;
}

static void start_01( PLAYER_WORK *w )
{
	pl_appear_tbl[w->pl_type]( w ) ;
}

static void start_02( PLAYER_WORK *w )
{
#ifdef CVS2_REV2
	w->xyz = pl_start_pos[w->pl_index] ;
#else
	w->xyz.x.l = pl_start_pos[w->pl_index].x.l ;
	w->xyz.y.l = pl_start_pos[w->pl_index].y.l ;
	w->xyz.z.l = pl_start_pos[w->pl_index].z.l ;
#endif
	w->ground_y = w->xyz.y.w.h ;
	pl_nml_set( w ) ;
}

/****************************************************************/
/*			The checks of the free moves, and their sets		*/
/****************************************************************/
/* turning round to the opponent */
static int turn_ck( PLAYER_WORK *w )
{
	if( w->rl_flag != w->rl_waza ) return 1 ;
	return 0 ;
}

static void turn_set( PLAYER_WORK *w )
{
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 4 ;
	w->rl_flag = w->rl_waza ;
	if( w->stand_flag == 0 ){
		w->routine_3 = 0 ;
		pl_char_set( w, 0, 10 ) ;
	} else {
		w->routine_3 = 1 ;
		pl_char_set( w, 0, 13 ) ;
	}
}

int pl_crouch_ck( PLAYER_WORK *w )
{
	if( w->cpu_flag == 0 && ( w->pl_sw.now & KEY_DOWN ) ) return 1 ;
	return 0 ;
}

static void crouch_set( PLAYER_WORK *w )
{
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 1 ;
	w->routine_3 = 0 ;
	pl_char_set( w, 0, 7 ) ;
}

static void crouch_end_set( PLAYER_WORK *w )
{
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 1 ;
	w->routine_3 = 2 ;
	pl_char_set( w, 0, 4 ) ;
}

int pl_jump_ck( PLAYER_WORK *w )
{
	if( ( w->cpu_flag == 0 || Sys->fight_stop == 0 || Sys->join_flag == 0 || Sys->time_over == 0 ) && ( w->pl_sw.now & KEY_UP ) ) return 1 ;
	return 0 ;
}

void pl_hit_jump_set( PLAYER_WORK *w )
{
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 3 ;
	w->stand_flag = 0 ;
	w->catch_ng_timer = 8 ;
	w->chain_sw = 0 ;
	w->att_hit_ok = 0 ;
	w->shot_hit_ok = 0 ;
	w->chained_flag = 0 ;
	if( w->sjump_flag == +1 ) w->routine_3 = 9 ;	/* -1 a short hop, 0 a jump, +1 a super jump */
	else w->routine_3 = 0 ;
	com_clear( &w->sys_com_w[2] ) ;
	if( w->rl_sw.now & KEY_FORWARD ) w->dir = 1 ;
	else if( w->rl_sw.now & KEY_BACK ) w->dir = -1 ;
	else w->dir = 0 ;
	if( w->small_jump_ok == 1 ) w->timer = 6 ;
	else if( w->pl_type == PL_ZANGIEF || w->pl_type == PL_HONDA || w->pl_type == PL_RAIDEN ) w->timer = 5 ;
	else w->timer = 2 ;
	pl_char_set( w, 0, 16 ) ;
	pl_jump_spd_set( w ) ;
}

/* a jump's speeds, by its way */
void pl_jump_spd_set( PLAYER_WORK *w )
{
	switch( w->dir ){
	case 0 :
		w->rate_x = w->jump_spd_tbl->way[0].rate_x ;
		w->rate_y = w->jump_spd_tbl->way[0].rate_y ;
		w->rate_gx = w->jump_spd_tbl->way[0].rate_gx ;
		w->rate_gy = w->jump_spd_tbl->way[0].rate_gy ;
		break ;
	case 1 :
		w->rate_x = w->jump_spd_tbl->way[1].rate_x ;
		w->rate_y = w->jump_spd_tbl->way[1].rate_y ;
		w->rate_gx = w->jump_spd_tbl->way[1].rate_gx ;
		w->rate_gy = w->jump_spd_tbl->way[1].rate_gy ;
		break ;
	case -1 :
		w->rate_x = w->jump_spd_tbl->way[2].rate_x ;
		w->rate_y = w->jump_spd_tbl->way[2].rate_y ;
		w->rate_gx = w->jump_spd_tbl->way[2].rate_gx ;
		w->rate_gy = w->jump_spd_tbl->way[2].rate_gy ;
	}
	if( w->rl_flag != 0 ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
}

/* a low jump straight up */
void pl_low_jump_set( PLAYER_WORK *w )
{
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 3 ;
	w->routine_3 = 0 ;
	w->stand_flag = 0 ;
	w->catch_ng_timer = 8 ;
	w->dir = 0 ;
	w->rate_x = 0 ;
	w->rate_gx = 0 ;
	w->rate_y = w->jump_spd_tbl->way[0].rate_y * 75 / 100 ;
	w->rate_gy = w->jump_spd_tbl->way[0].rate_gy ;
	if( w->small_jump_ok == 1 ) w->timer = 6 ;
	else if( w->pl_type == PL_ZANGIEF || w->pl_type == PL_HONDA || w->pl_type == PL_RAIDEN ) w->timer = 5 ;
	else w->timer = 2 ;
	pl_char_set( w, 0, 16 ) ;
}

void pl_land_set( PLAYER_WORK *w )
{
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 3 ;
	w->routine_3 = 2 ;
	w->stand_flag = 0 ;
	pl_floor_set( w ) ;
	w->jump_flag = 0 ;
	w->atck_flag = 0 ;
	w->chain_sw = 0 ;
	w->chained_flag = 0 ;
	com_clear( &w->sys_com_w[2] ) ;
	if( w->sjump_flag == -1 ){
		w->sjump_flag = 0 ;
		w->timer = 7 ;
	} else {
		w->sjump_flag = 0 ;
		w->timer = 0 ;
	}
	pl_char_set( w, 0, 17 ) ;
	pl_flag_clear( w ) ;
}

/* a throw asked for: the stick to a side and a heavy button */
int pl_catch_req_ck( PLAYER_WORK *w )
{
	if( w->cpu_flag == 0 && Sys->fight_stop == 0 && Sys->time_over == 0 && Sys->join_flag == 0 ){
		/* each arm checks the buttons itself */
		if( w->jump_flag ){
			if( ( w->pl_sw.now & KEY_LEVER ) == 0 ) return 0 ;
			if( ( w->pl_sw.now & KEY_LEVER ) != KEY_UP ){
				if( ( w->pl_sw.on & KEY_HP ) == KEY_HP ) w->catch_pk = 0 ;
				else if( ( w->pl_sw.on & KEY_HK ) == KEY_HK ) w->catch_pk = 1 ;
				else return 0 ;
				return pl_catch_try( w ) ;
			}
		} else {
			if( ( w->pl_sw.now & KEY_LEVER ) == KEY_BACK || ( w->pl_sw.now & KEY_LEVER ) == KEY_FORWARD ){
				if( ( w->pl_sw.on & KEY_HP ) == KEY_HP ) w->catch_pk = 0 ;
				else if( ( w->pl_sw.on & KEY_HK ) == KEY_HK ) w->catch_pk = 1 ;
				else return 0 ;
				return pl_catch_try( w ) ;
			}
		}
	}
	return 0 ;
}
/* the same by the buttons kept from before */
static int catch_req_buf_ck( PLAYER_WORK *w )
{
	if( w->cpu_flag == 0 && Sys->fight_stop == 0 && Sys->time_over == 0 && Sys->join_flag == 0 ){
		/* each arm checks the buttons itself */
		if( w->jump_flag ){
			if( ( w->chain_sw & KEY_LEVER ) == 0 ) return 0 ;
			if( ( w->chain_sw & KEY_LEVER ) != KEY_UP ){
				if( ( w->chain_sw & KEY_HP ) == KEY_HP ) w->catch_pk = 0 ;
				else if( ( w->chain_sw & KEY_HK ) == KEY_HK ) w->catch_pk = 1 ;
				else return 0 ;
				return pl_catch_try( w ) ;
			}
		} else {
			if( ( w->chain_sw & KEY_LEVER ) == KEY_BACK || ( w->chain_sw & KEY_LEVER ) == KEY_FORWARD ){
				if( ( w->chain_sw & KEY_HP ) == KEY_HP ) w->catch_pk = 0 ;
				else if( ( w->chain_sw & KEY_HK ) == KEY_HK ) w->catch_pk = 1 ;
				else return 0 ;
				return pl_catch_try( w ) ;
			}
		}
	}
	return 0 ;
}

/* the throw tried, on the floor or in the air: 1 if it takes */
int pl_catch_try( PLAYER_WORK *w )
{
	if( w->jump_flag == 0 ){
		if( w->catch_pk == 0 ){
			if( w->catch_no_f == 0 ) return 0 ;
			return pl_catch_ck( w, w->catch_no_f ) ;
		} else {
			if( w->catch_no_b == 0 ) return 0 ;
			return pl_catch_ck( w, w->catch_no_b ) ;
		}
	} else {
		if( w->catch_pk == 0 ){
			if( w->jcatch_no_f != 0 ){
				if( pl_jcatch_ck( w, w->jcatch_no_f ) == 1 ){
					pl_char_set( w, 0, 58 ) ;
					pl_catch_em_set( w ) ;
					return 1 ;
				}
			}
		} else {
			if( w->jcatch_no_b != 0 ){
				if( pl_jcatch_ck( w, w->jcatch_no_b ) == 1 ){
					pl_char_set( w, 0, 59 ) ;
					pl_catch_em_set( w ) ;
					return 1 ;
				}
			}
		}
	}
	return 0 ;
}
void pl_catch_start( PLAYER_WORK *w )
{
	atck_start_flag[w->pl_index] = 1 ;
	w->routine_0 = 1 ;
	w->routine_1 = 2 ;
	w->routine_2 = 0 ;
	w->routine_3 = 0 ;
	w->rl_flag = w->rl_waza ;
	w->obj_flag = 0 ;
	w->col.a = 1.0f ;
	pl_atck_gauge_add( w, 5 ) ;
	if( w->jump_flag == 0 ) w->atck_type = 0 ;
	else {
		w->atck_type = 1 ;
		pl_catch( w ) ;
	}
	cpu_level_catch( w ) ;
}

/* an attack's button pressed, or kept for a chain */
int pl_nml_atck_ck( PLAYER_WORK *w )
{
	if( w->cpu_flag == 0 ){
		if( ( w->pl_sw.on & KEY_BUTTON )
		 || ( w->chain_combo_ok == 1 && w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 5 && ( w->chain_sw & KEY_BUTTON ) )
		 || ( w->air_chain_ok == 1 && w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 3 && ( w->chain_sw & KEY_BUTTON ) ) ){
			w->chain_sw = w->pl_sw.on ;
			return 1 ;
		}
	}
	return 0 ;
}
static int atck_buf_ck( PLAYER_WORK *w )
{
	if( w->cpu_flag == 0 && ( w->chain_sw & KEY_BUTTON ) ) return 1 ;
	return 0 ;
}

void pl_nml_atck_set( PLAYER_WORK *w )
{
	atck_start_flag[w->pl_index] = 1 ;
	pl_atck_cancel_set( w ) ;
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 5 ;
	w->routine_3 = 0 ;
	if( w->pl_type == PL_BLANKA ) pl_sound53_set( w ) ;
	w->att_hit_ok = 0 ;
	w->shot_hit_ok = 0 ;
	w->atck_flag = 1 ;
	w->rl_flag = w->rl_waza ;
	w->low_atck_flag = 0 ;
	w->atemi_ng = 0 ;
	w->catch_ng_timer = 0 ;
	w->hit_end_flag = 0 ;
	w->obj_flag = 0 ;
	w->col.a = 1.0f ;
	pl_atck_type_set( w ) ;
	if( pl_crouch_ck( w ) == 0 ){
		w->stand_flag = 0 ;
		w->atck_type = 0 ;
	} else {
		w->stand_flag = 1 ;
		w->atck_type = 1 ;
	}
	nml_05( w ) ;
}

static void nml_14_set( PLAYER_WORK *w )
{
	atck_start_flag[w->pl_index] = 1 ;
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 14 ;
	w->routine_3 = 4 ;
	if( w->pl_type == PL_BLANKA ) pl_sound53_set( w ) ;
	w->cancel_flag = 0 ;
	w->sp_cancel_flag = 0 ;
	w->cancel_timer = 0 ;
	w->att_hit_ok = 0 ;
	w->shot_hit_ok = 0 ;
	w->atck_flag = 1 ;
	w->roll_muteki_timer = 0 ;
	w->rl_flag = w->rl_waza ;
	w->low_atck_flag = 0 ;
	w->atemi_ng = 0 ;
	w->catch_ng_timer = 0 ;
	w->hit_end_flag = 0 ;
	w->obj_flag = 0 ;
	w->col.a = 1.0f ;
	pl_atck_type_set( w ) ;
	w->stand_flag = 0 ;
	w->atck_type = 0 ;
	w->atck_level = 2 ;
	if( w->cpu_flag == 0 ){
		if( w->pl_sw.on & KEY_PUNCH ) pl_char_set( w, 0, 71 ) ;
		else pl_char_set( w, 0, 72 ) ;
	} else if( random() & 1 ) pl_char_set( w, 0, 71 ) ;
	else pl_char_set( w, 0, 72 ) ;
	w->cancel_flag = 0 ;
	w->sp_cancel_flag = 0 ;
	w->cancel_timer = 0 ;
}

void pl_jump_atck_set( PLAYER_WORK *w )
{
	atck_start_flag[w->pl_index] = 1 ;
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 3 ;
	if( w->pl_type == PL_BLANKA ) pl_sound53_set( w ) ;
	pl_atck_cancel_set( w ) ;
	w->att_hit_ok = 0 ;
	w->shot_hit_ok = 0 ;
	w->atck_flag = 1 ;
	w->ukemi_ng = 0 ;
	w->low_atck_flag = 0 ;
	w->atemi_ng = 0 ;
	w->catch_ng_timer = 0 ;
	w->hit_end_flag = 0 ;
	w->obj_flag = 0 ;
	w->col.a = 1.0f ;
	pl_atck_type_set( w ) ;
	w->chain_sw = 0 ;
	pl_jatck_tbl[w->pl_type]( w ) ;
}

/* an attack's strength and button, by the button pressed; the gauge it gives */
void pl_atck_type_set( PLAYER_WORK *w )
{
	Sint16 sw ;

	if( w->cpu_flag ) return ;
	if( w->chain_sw ){
		sw = w->chain_sw & KEY_BUTTON ;
		w->chain_sw = 0 ;
	} else {
		sw = w->pl_sw.on & KEY_BUTTON ;
	}
	if( sw != 0 ){
		if( sw & KEY_HK ){
			w->atck_level = 2 ;
			w->atck_pk = 1 ;
		} else if( sw & KEY_HP ){
			w->atck_level = 2 ;
			w->atck_pk = 0 ;
		} else if( sw & KEY_MK ){
			w->atck_level = 1 ;
			w->atck_pk = 1 ;
		} else if( sw & KEY_MP ){
			w->atck_level = 1 ;
			w->atck_pk = 0 ;
		} else if( sw & KEY_LK ){
			w->atck_level = 0 ;
			w->atck_pk = 1 ;
		} else if( sw & KEY_LP ){
			w->atck_level = 0 ;
			w->atck_pk = 0 ;
		}
	}
	switch( w->groove_type ){
	case 0 :
	case 1 :
	case 2 :
	case 4 :
		switch( w->atck_level ){
		case 1 :
			pl_gauge_add( w, 1 ) ;
			break ;
		case 2 :
			pl_gauge_add( w, 1 ) ;
			return ;
		case 0 :
			break ;
		}
		break ;
	case 3 :
	case 5 :
	case -1 :
		break ;
	}
}

/* a dash forward */
static int dash_ck( PLAYER_WORK *w )
{
	if( w->cpu_flag == 0 && w->dash_type ) return w->dash_req_f ;
	return 0 ;
}

static void dash_set( PLAYER_WORK *w )
{
	if( w->dash_type == -1 ){
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 16 ;
		w->routine_3 = 0 ;
	} else {
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 9 ;
		w->routine_3 = 0 ;
	}
	w->stand_flag = 0 ;
	w->dir = 1 ;
	pl_char_set( w, 0, 32 ) ;
	com_clear( &w->sys_com_w[0] ) ;
	ef_dir_set( w, w->rl_flag ) ;
}

/* a dash back */
static int back_dash_ck( PLAYER_WORK *w )
{
	if( w->cpu_flag == 0 && w->dash_type ) return w->dash_req_b ;
	return 0 ;
}

static void back_dash_set( PLAYER_WORK *w )
{
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 9 ;
	w->routine_3 = 0 ;
	w->stand_flag = 0 ;
	ef_dir_set( w, w->rl_flag ^ 1 ) ;
	w->dir = -1 ;
	pl_char_set( w, 0, 33 ) ;
	com_clear( &w->sys_com_w[1] ) ;
}

int pl_roll_ck( PLAYER_WORK *w )
{
	if( w->roll_type != 0 && w->cpu_flag == 0 && w->jump_flag == 0 ) return com_lplk( w ) ;
	return 0 ;
}
