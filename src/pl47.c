/* Rolento (character 47): his win poses, entrance, normal attacks, special moves, super combos and
   throws, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl47_def.h"

static void pl47_t3_0( PLAYER_WORK *w ) ;
static void pl47_t3_1( PLAYER_WORK *w ) ;
static void pl47_t3_2( PLAYER_WORK *w ) ;
static void pl47_t3_3( PLAYER_WORK *w ) ;
static void pl47_win0( PLAYER_WORK *w ) ;
static void pl47_win1( PLAYER_WORK *w ) ;
static void pl47_win1_0( PLAYER_WORK *w ) ;
static void pl47_win1_1( PLAYER_WORK *w ) ;
static void pl47_win1_2( PLAYER_WORK *w ) ;
static void pl47_win1_3( PLAYER_WORK *w ) ;
static void pl47_win1_4( PLAYER_WORK *w ) ;
static void pl47_win1_5( PLAYER_WORK *w ) ;
static void pl47_win1_6( PLAYER_WORK *w ) ;
static void pl47_win5( PLAYER_WORK *w ) ;
static void pl47_em_fall( PLAYER_WORK *w, PLAYER_WORK *em ) ;
static void pl47_timeover1( PLAYER_WORK *w ) ;
static void pl47_timeover2( PLAYER_WORK *w ) ;
static void pl47_timeover3( PLAYER_WORK *w ) ;
static void pl47_timeover3_0( PLAYER_WORK *w ) ;
static void pl47_timeover3_2( PLAYER_WORK *w ) ;
static void pl47_timeover3_3( PLAYER_WORK *w ) ;
static void pl47_timeover3_4( PLAYER_WORK *w ) ;
static void pl47_timeover3_5( PLAYER_WORK *w ) ;
static void pl47_dummy( PLAYER_WORK *w ) ;
static void pl47_appear_0( PLAYER_WORK *w ) ;
static void pl47_appear_1( PLAYER_WORK *w ) ;
static void pl47_appear_2( PLAYER_WORK *w ) ;
static void pl47_appear_3( PLAYER_WORK *w ) ;
static void pl47_appear42_0( PLAYER_WORK *w ) ;
static void pl47_appear42_1( PLAYER_WORK *w ) ;
static void pl47_appear42_2( PLAYER_WORK *w ) ;
static void pl47_appear42_3( PLAYER_WORK *w ) ;
static void pl47_appear42_4( PLAYER_WORK *w ) ;
static void pl47_appear42_5( PLAYER_WORK *w ) ;
static void pl47_appear42_6( PLAYER_WORK *w ) ;
static void pl47_atck_p0( PLAYER_WORK *w ) ;
static void pl47_atck_k0( PLAYER_WORK *w ) ;
static void pl47_atck_k2( PLAYER_WORK *w ) ;
static void pl47_atck_cp0( PLAYER_WORK *w ) ;
static void pl47_atck_ck0( PLAYER_WORK *w ) ;
static void pl47_atck_ck2( PLAYER_WORK *w ) ;
static int sp0_ck( PLAYER_WORK *w ) ;
static int sp1_ck( PLAYER_WORK *w ) ;
static int sp2_ck( PLAYER_WORK *w ) ;
static int sp3_ck( PLAYER_WORK *w ) ;
static int sp4_ck( PLAYER_WORK *w ) ;
static int sp5_ck( PLAYER_WORK *w ) ;
static int sp7_ck( PLAYER_WORK *w ) ;
static int sp6_ck( PLAYER_WORK *w ) ;
static int sp11_ck( PLAYER_WORK *w ) ;
static int sp12_ck( PLAYER_WORK *w ) ;
static int chouhatsu_ck( PLAYER_WORK *w ) ;
int pl47_ex_ck( PLAYER_WORK *w ) ;
static void pl47_prisoner( PLAYER_WORK *w ) ;
static void pl47_prisoner0( PLAYER_WORK *w ) ;
static void pl47_prisoner1( PLAYER_WORK *w ) ;
static void pl47_prisoner2( PLAYER_WORK *w ) ;
static void pl47_prisoner_miss( PLAYER_WORK *w ) ;
static void pl47_prisoner3( PLAYER_WORK *w ) ;
static void pl47_prisoner3_0( PLAYER_WORK *w ) ;
static void pl47_prisoner3_1( PLAYER_WORK *w ) ;
static void pl47_prisoner3_2( PLAYER_WORK *w ) ;
static void pl47_prisoner3_3( PLAYER_WORK *w ) ;
static void pl47_prisoner3_4( PLAYER_WORK *w ) ;
static void pl47_prisoner3_5( PLAYER_WORK *w ) ;
static void pl47_prisoner3_6( PLAYER_WORK *w ) ;
static void pl47_prisoner3_7( PLAYER_WORK *w ) ;
static void pl47_jump( PLAYER_WORK *w ) ;
static void pl47_em_move( PLAYER_WORK *w ) ;
static void pl47_mine( PLAYER_WORK *w ) ;
static void pl47_mine0( PLAYER_WORK *w ) ;
static void pl47_mine1( PLAYER_WORK *w ) ;
static void pl47_mine2( PLAYER_WORK *w ) ;
static void pl47_mine_set( PLAYER_WORK *w ) ;
static void pl47_rain( PLAYER_WORK *w ) ;
static void pl47_rain0( PLAYER_WORK *w ) ;
static void pl47_rain1( PLAYER_WORK *w ) ;
static void pl47_rain2( PLAYER_WORK *w ) ;
static void pl47_grenade_set( PLAYER_WORK *w, Sint32 i ) ;
static void pl47_patriot( PLAYER_WORK *w ) ;
static void pl47_patriot0( PLAYER_WORK *w ) ;
static void pl47_patriot1( PLAYER_WORK *w ) ;
static void pl47_patriot2( PLAYER_WORK *w ) ;
static void pl47_patriot3( PLAYER_WORK *w ) ;
static void pl47_patriot4( PLAYER_WORK *w ) ;
static void pl47_patriot_com_ck( PLAYER_WORK *w ) ;
static void pl47_patriot_end( PLAYER_WORK *w, Sint8 no ) ;
static void pl47_patriot_spd_set( PLAYER_WORK *w ) ;
static void pl47_step_move( PLAYER_WORK *w ) ;
static void pl47_patriot_voice( PLAYER_WORK *w ) ;
static void pl47_stinger( PLAYER_WORK *w ) ;
static void pl47_stinger0( PLAYER_WORK *w ) ;
static void pl47_stinger1( PLAYER_WORK *w ) ;
static void pl47_stinger2( PLAYER_WORK *w ) ;
static void pl47_stinger3( PLAYER_WORK *w ) ;
static void pl47_stinger4( PLAYER_WORK *w ) ;
static void pl47_stinger5( PLAYER_WORK *w ) ;
static void pl47_stinger_land( PLAYER_WORK *w ) ;
static void pl47_stinger_btn_ck( PLAYER_WORK *w ) ;
static void pl47_escape( PLAYER_WORK *w ) ;
static void pl47_escape0( PLAYER_WORK *w ) ;
static void pl47_escape1( PLAYER_WORK *w ) ;
static void pl47_escape2( PLAYER_WORK *w ) ;
static void pl47_escape3( PLAYER_WORK *w ) ;
static void pl47_escape_atck( PLAYER_WORK *w ) ;
static void pl47_escape_again( PLAYER_WORK *w ) ;
static void pl47_escape4( PLAYER_WORK *w ) ;
static void pl47_escape_jump( PLAYER_WORK *w ) ;
static void pl47_escape_end( PLAYER_WORK *w ) ;
static void pl47_escape5( PLAYER_WORK *w ) ;
static void pl47_escape6( PLAYER_WORK *w ) ;
static void pl47_escape_btn_ck( PLAYER_WORK *w ) ;
static void pl47_raid( PLAYER_WORK *w ) ;
static void pl47_raid0( PLAYER_WORK *w ) ;
static void pl47_raid1( PLAYER_WORK *w ) ;
static void pl47_raid2( PLAYER_WORK *w ) ;
static void pl47_raid3( PLAYER_WORK *w ) ;
static void pl47_raid4( PLAYER_WORK *w ) ;
static void pl47_raid5( PLAYER_WORK *w ) ;
static void pl47_raid6( PLAYER_WORK *w ) ;
static void pl47_raid_land( PLAYER_WORK *w ) ;
static void pl47_raid_steer( PLAYER_WORK *w, Sint16 n ) ;
static void pl47_raid_atck_set( PLAYER_WORK *w ) ;
static void pl47_raid_btn_ck( PLAYER_WORK *w ) ;
static void pl47_run( PLAYER_WORK *w ) ;
static void pl47_run0( PLAYER_WORK *w ) ;
static void pl47_run1( PLAYER_WORK *w ) ;
static void pl47_run2( PLAYER_WORK *w ) ;
static void pl47_run3( PLAYER_WORK *w ) ;
static void pl47_run_atck_set( PLAYER_WORK *w ) ;
static Uint16 pl47_punch_ck( PLAYER_WORK *w ) ;
static void pl47_dive( PLAYER_WORK *w ) ;
static void pl47_dive0( PLAYER_WORK *w ) ;
static void pl47_dive1( PLAYER_WORK *w ) ;
static void pl47_dive2( PLAYER_WORK *w ) ;
static void pl47_dive3( PLAYER_WORK *w ) ;
static void pl47_dive4( PLAYER_WORK *w ) ;
static void pl47_chouhatsu( PLAYER_WORK *w ) ;
static void pl47_chouhatsu0( PLAYER_WORK *w ) ;
static void pl47_chouhatsu1( PLAYER_WORK *w ) ;
static void pl47_ex( PLAYER_WORK *w ) ;
static void pl47_ex0( PLAYER_WORK *w ) ;
static void pl47_ex1( PLAYER_WORK *w ) ;
static void pl47_hop( PLAYER_WORK *w ) ;
static void pl47_hop0( PLAYER_WORK *w ) ;
static void pl47_hop1( PLAYER_WORK *w ) ;
static void pl47_sp12( PLAYER_WORK *w ) ;
static void pl47_sp12_0( PLAYER_WORK *w ) ;
static void pl47_sp12_1( PLAYER_WORK *w ) ;
static void pl47_sp12_2( PLAYER_WORK *w ) ;
static void pl47_sp12_3( PLAYER_WORK *w ) ;
static void pl47_catch0_0( PLAYER_WORK *w ) ;
static void pl47_catch0_1( PLAYER_WORK *w ) ;
static void pl47_catch0_2( PLAYER_WORK *w ) ;
static void pl47_catch1_0( PLAYER_WORK *w ) ;
static void pl47_catch1_1( PLAYER_WORK *w ) ;
static void pl47_catch1_2( PLAYER_WORK *w ) ;
static void pl47_catch1_3( PLAYER_WORK *w ) ;
static void pl47_catch1_4( PLAYER_WORK *w ) ;
static void pl47_catch1_5( PLAYER_WORK *w ) ;
static void pl47_catch1_6( PLAYER_WORK *w ) ;
static PL47_BTN pl47_btn_get( PLAYER_WORK *w ) ;
static int pl47_cpu_next_ck( PLAYER_WORK *w ) ;
static int pl47_cpu_wait_ck( PLAYER_WORK *w ) ;
static int pl47_cpu_never( PLAYER_WORK *w ) ;
static int pl47_cpu_always( PLAYER_WORK *w ) ;
static int pl47_cpu_fall_ck( PLAYER_WORK *w ) ;
static int pl47_cpu_near_ck( PLAYER_WORK *w ) ;
static int pl47_cpu_count_ck( PLAYER_WORK *w ) ;
static void pl47_cpu_set( PLAYER_WORK *w ) ;
static void pl47_cpu_set0( PLAYER_WORK *w ) ;
static void pl47_cpu_set2( PLAYER_WORK *w ) ;
static void pl47_cpu_set4( PLAYER_WORK *w ) ;
static void pl47_cpu_set5( PLAYER_WORK *w ) ;
static void pl47_cpu_wait_set( PLAYER_WORK *w ) ;
static void pl47_cpu_btn_set( PLAYER_WORK *w ) ;
static void pl47_btn_read( PLAYER_WORK *w, PL47_BTN *bt ) ;
static int pl47_dive_ck( PLAYER_WORK *w ) ;
static void pl47_dive_set( PLAYER_WORK *w ) ;
static int pl47_grab_ck( PLAYER_WORK *w, int no, Sint32 x ) ;
static int pl47_box_ck( PLAYER_WORK *w, PLAYER_WORK *em, HIT_DATA *hd, HIT_BOX *pb, Sint32 x ) ;
static void pl47_em_pose_set( PLAYER_WORK *w ) ;
static void pl47_step_clear( PLAYER_WORK *w ) ;


/****************************************************************/
/*			His effects											*/
/****************************************************************/
void pl47_ef_set( PLAYER_WORK *w )
{
	shl47_ef_init( w ) ;
	PL47_LW( w )->ef_cnt = 0 ;
	PL47_LW( w )->ef_col_flag = 0 ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl47_t3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl47_t3_0,
		pl47_t3_1,
		pl47_t3_2,
		pl47_t3_3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl47_t3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	PL47_LW( w )->ef_col_flag = 0 ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl47_t3_1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by the win's kind or at random */
static void pl47_t3_2( PLAYER_WORK *w )
{
	static Sint8 win_tbl[16] = {
		1, 5, 4, 3, 2, 6, 1, 5, 4, 3, 2, 6, 1, 2, 2, 2,
	} ;
	Sint8 no ;

	w->routine_3 ++ ;
	PL47_LW( w )->win_step = 0 ;
	w->timer0 = 102 ;
	no = w->win_no - 1 ;
	if( no < 0 ) no = win_tbl[random() & 15] - 1 ;
	if( ( Sys->time_over | Sys->join_flag ) && no == 1 ) no = 5 ;
	w->win_no = no ;
	w->sub_type = no ;
	if( no != 1 ) pl_voice_set( w, ( random() & 1 ) + 1 ) ;
	pl_char_set( w, 0, no + 44 ) ;
}

static void pl47_t3_3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl47_win0,
		pl47_win1,
		pl47_win0,
		pl47_win0,
		pl47_win0,
		pl47_win5,
	} ;

	if( w->timer0 && -- w->timer0 == 0 ) pl_win_end( w ) ;
	tbl[w->sub_type]( w ) ;
}

/* the grenades going off about him */
static void pl47_win0( PLAYER_WORK *w )
{
	static Sint16 ef_tbl[12 * 2] = {	/* x, and the effect: its kind low, its sprite high */
		40, 0x5903,	116, 0x5803,	192, 0x5903,	268, 0x5803,
		344, 0x5903,	268, 0x5c04,	268, 0x5d04,	40, 0x5f04,
		116, 0x5e04,	192, 0x5f04,	268, 0x5e04,	344, 0x5f04,
	} ;
	PLAYER_WORK *ew ;
	Sint16 x, no ;

	if( w->cg_type == 1 ){
		x = ef_tbl[( w->cg_prm & 15 ) * 2] ;
		no = ef_tbl[( w->cg_prm & 15 ) * 2 + 1] ;
		ew = shl47_ef_set( w, no, 0 ) ;
		if( ew != 0 ){
			w->cg_type = 0 ;
			ew->xyz.y.w.h = w->ground_y + 240 ;
			ew->xyz.x.w.h = scr_work.center_x.w.h + x - 192 ;
			ew->dir = ( Uint16 )no >> 8 ;
		}
	}
	pl_char_move( w ) ;
}

/* the opponent tossed up and dropped, by its steps */
static void pl47_win1( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl47_win1_0,
		pl47_win1_1,
		pl47_win1_2,
		pl47_win1_3,
		pl47_win1_4,
		pl47_win1_5,
		pl47_win1_6,
	} ;

	tbl[PL47_LW( w )->win_step]( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type == 4 ){
		w->cg_type = 0 ;
		w->timer0 = 114 ;
	}
}

static void pl47_win1_0( PLAYER_WORK *w )
{
	if( w->cg_type == 1 ){
		shl47_ef_set( w, 2, 0 ) ;
		PL47_LW( w )->win_step ++ ;
		w->cg_type = 0 ;
	}
}

static void pl47_win1_1( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		PL47_LW( w )->win_step ++ ;
		w->cg_type = 0 ;
		PL47_LW( w )->ef_col_flag = 1 ;
	}
}

static void pl47_win1_2( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->cg_type == 3 ){
		PL47_LW( w )->win_step ++ ;
		w->cg_type = 0 ;
		w->rate_y = 0x5c000 ;
		w->rate_gy = -0x5400 ;
		em->jump_flag = 1 ;
		shl47_puff_set( em ) ;
		pl_se_set( em, 80 ) ;
		pl_char_set( em, 1, 19 ) ;
	}
}

static void pl47_win1_3( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl47_em_fall( w, em ) ;
	if( pl_land_ck( em ) == 1 ){
		PL47_LW( w )->win_step ++ ;
		em->jump_flag = 0 ;
		pl_floor_set( em ) ;
		w->timer1 = 4 ;
		pl_char_set( em, 1, 20 ) ;
		pl_se_set( em, 50 ) ;
	}
	else pl_char_move( em ) ;
}

static void pl47_win1_4( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( -- w->timer1 == 0 ){
		PL47_LW( w )->win_step ++ ;
		em->jump_flag = 1 ;
		w->rate_y = 0x28000 ;
		w->rate_gy = -0x4800 ;
		pl_char_set( em, 1, 21 ) ;
	}
	else pl_char_move( em ) ;
}

static void pl47_win1_5( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl47_em_fall( w, em ) ;
	if( pl_land_ck( em ) == 1 ){
		PL47_LW( w )->win_step ++ ;
		em->jump_flag = 0 ;
		pl_floor_set( em ) ;
		pl_char_set( em, 1, 22 ) ;
		pl_se_set( em, 51 ) ;
	}
	else pl_char_move( em ) ;
}

static void pl47_win1_6( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( em ) ;
}

static void pl47_win5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
}

/* the opponent moved up by w's speed */
static void pl47_em_fall( PLAYER_WORK *w, PLAYER_WORK *em )
{
	em->xyz.y.l += w->rate_y ;
	w->rate_y += w->rate_gy ;
}

/****************************************************************/
/*			The time over										*/
/****************************************************************/
void pl47_timeover( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl47_t3_0,
		pl47_timeover1,
		pl47_timeover2,
		pl47_timeover3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl47_timeover1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl47_timeover2( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL47_LW( w )->win_step = 0 ;
	w->timer0 = 120 ;
	if( w->win_flag == 2 ) pl_char_set( w, 0, 43 ) ;
	else pl_char_set( w, 0, 42 ) ;
}

/* a hop in place, by its steps */
static void pl47_timeover3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl47_timeover3_0,
		pl47_win1_1,
		pl47_timeover3_2,
		pl47_timeover3_3,
		pl47_timeover3_4,
		pl47_timeover3_5,
		pl47_dummy,
	} ;

	if( w->timer0 && -- w->timer0 == 0 ) pl_win_end( w ) ;
	tbl[PL47_LW( w )->win_step]( w ) ;
	pl_char_move( w ) ;
}

static void pl47_timeover3_0( PLAYER_WORK *w )
{
	if( w->cg_type == 1 && shl47_ef_set( w, 7, 0 ) ){
		PL47_LW( w )->win_step ++ ;
		w->cg_type = 0 ;
	}
}

static void pl47_timeover3_2( PLAYER_WORK *w )
{
	if( w->cg_type == 3 ){
		PL47_LW( w )->win_step ++ ;
		w->cg_type = 0 ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		shl47_puff_set( w ) ;
		pl_se_set( w, 80 ) ;
		w->rate_y = 0x5c000 ;
		w->rate_gy = -0x5400 ;
		w->jump_flag = 1 ;
		pl_char_set( w, 1, 19 ) ;
	}
}

static void pl47_timeover3_3( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		PL47_LW( w )->win_step ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->timer1 = 4 ;
		pl_char_set( w, 1, 20 ) ;
		pl_se_set( w, 50 ) ;
	}
}

static void pl47_timeover3_4( PLAYER_WORK *w )
{
	if( -- w->timer1 == 0 ){
		PL47_LW( w )->win_step ++ ;
		w->jump_flag = 1 ;
		w->rate_y = 0x28000 ;
		w->rate_gy = -0x4800 ;
		pl_char_set( w, 1, 21 ) ;
	}
}

static void pl47_timeover3_5( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		PL47_LW( w )->win_step ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_char_set( w, 1, 22 ) ;
		pl_se_set( w, 51 ) ;
	}
}

static void pl47_dummy( PLAYER_WORK *w )
{
}

/****************************************************************/
/*			The entrance: his own, and another against Hibiki	*/
/****************************************************************/
void pl47_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl47_appear_0,
		pl47_appear_1,
		pl47_appear_2,
		pl47_appear_3,
	} ;
	static void ( *tbl42[] )( PLAYER_WORK *w ) = {
		pl47_appear42_0,
		pl47_appear42_1,
		pl47_appear42_2,
		pl47_appear42_3,
		pl47_appear42_4,
		pl47_appear42_5,
		pl47_appear42_6,
	} ;
	PLAYER_WORK *em = w->em_w ;

	if( em->pl_type == PL_HIBIKI ) tbl42[w->routine_3]( w ) ;
	else tbl[w->routine_3]( w ) ;
}

/* down from above the screen */
static void pl47_appear_0( PLAYER_WORK *w )
{
	if( w->pl_index == Sys->winner ){
		pl_nml_set( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	w->xyz.y.w.h = w->ground_y + 240 ;
	pl_char_set( w, 0, 36 ) ;
	w->scroll_stop = 1 ;
}

static void pl47_appear_1( PLAYER_WORK *w )
{
	if( Sys->move_stop ) return ;
	w->routine_3 ++ ;
	w->jump_flag = 1 ;
	w->rate_y = 0 ;
	w->rate_gy = -0x2000 ;
	pl_char_move( w ) ;
}

static void pl47_appear_2( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	if( w->ground_y < w->xyz.y.w.h ) pl_char_move( w ) ;
	else {
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		w->rate_y = 0 ;
		w->rate_gy = 0 ;
		pl_floor_set( w ) ;
		pl_land_se_set( w ) ;
		pl_char_set( w, 0, 17 ) ;
	}
}

static void pl47_appear_3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = 0 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
		w->entrance_flag = 0 ;
		w->scroll_stop = 0 ;
		pl_char_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}

/* against Hibiki: in from the side, a grenade, and down to his place */
static void pl47_appear42_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->xyz.x.w.h += w->pl_index == 0 ? 356 : -356 ;
	w->xyz.y.w.h = w->ground_y + 64 ;
	pl_char_set( w, 0, 80 ) ;
	w->scroll_stop = 1 ;
	w->wall_ng_flag = 1 ;
	w->timer0 = 48 ;
}

static void pl47_appear42_1( PLAYER_WORK *w )
{
	if( !Sys->move_stop ){
		if( -- w->timer0 <= 0 ){
			w->routine_3 ++ ;
			w->jump_flag = 1 ;
			w->timer0 = 0 ;
			w->rate_x = -0x8e666 ;
			w->rate_gx = 0 ;
			w->rate_y = 0x58000 ;
			w->rate_gy = -0x4000 ;
			pl_sound_set( w, 13 ) ;
			pl_se_set( w, 60 ) ;
			pl_spd_dir_set( w ) ;
		}
	}
}

static void pl47_appear42_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move( w ) ;
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
	}
}

static void pl47_appear42_3( PLAYER_WORK *w )
{
	PLAYER_WORK *sw ;

	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		if( ( sw = shl47_shot_set( w, 0, 6 ) ) != 0 ) sw->atck_level = 0 ;
		w->rate_x = 0 ;
		w->rate_y = 0 ;
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->timer0 = 2 ;
	}
}

static void pl47_appear42_4( PLAYER_WORK *w )
{
	if( -- w->timer0 < 0 ){
		w->routine_3 ++ ;
		w->rate_y = 0 ;
		w->rate_gy = -0x8000 ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
}

static void pl47_appear42_5( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->xyz.x.l = pl_start_pos[w->pl_index].x.l ;
		pl_land_se_set( w ) ;
		pl_char_set( w, 2, 18 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl47_appear42_6( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = 0 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
		w->entrance_flag = 0 ;
		w->scroll_stop = 0 ;
		w->wall_ng_flag = 0 ;
		pl_char_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl47_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl47_atck_p0,
		pl_atck_wait,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl47_atck_k0,
		pl_atck_wait,
		pl47_atck_k2,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl47_atck_cp0,
		pl_atck_wait,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl47_atck_ck0,
		pl_atck_wait,
		pl47_atck_ck2,
	} ;

	if( w->atck_type == 0 ){
		w->stand_flag = 0 ;
		if( !w->atck_pk ) p_tbl[w->routine_3]( w ) ;
		else k_tbl[w->routine_3]( w ) ;
	}
	else {
		w->stand_flag = 1 ;
		if( !w->atck_pk ) cp_tbl[w->routine_3]( w ) ;
		else ck_tbl[w->routine_3]( w ) ;
	}
}

/* the punches, near and far */
static void pl47_atck_p0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	w->atck_flag = 1 ;
	switch( w->atck_level ){
	case 0 :
		no = w->em_dist < 32 ? 0 : 1 ;
		break ;
	case 1 :
		no = w->em_dist < 44 ? 2 : 3 ;
		break ;
	case 2 :
		no = w->em_dist < 60 ? 4 : 5 ;
		break ;
	}
	pl_atck_set( w, no ) ;
}

/* the kicks, near and far; forward and medium, a jump in */
static void pl47_atck_k0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	w->atck_flag = 1 ;
	switch( w->atck_level ){
	case 0 :
		no = w->em_dist < 48 ? 6 : 7 ;
		break ;
	case 1 :
		if( w->atck_sw & KEY_FORWARD ){
			w->routine_3 = 2 ;
			w->jump_flag = 1 ;
			no = 30 ;
			w->rate_x = 0 ;
			w->rate_gx = 0 ;
			w->rate_y = 0 ;
			w->rate_gy = w->jump_spd_tbl->way[0].rate_gy ;
		}
		else no = w->em_dist < 48 ? 8 : 9 ;
		break ;
	case 2 :
		no = w->em_dist < 52 ? 10 : 11 ;
		break ;
	}
	pl_atck_set( w, no ) ;
}

static void pl47_atck_k2( PLAYER_WORK *w )
{
	if( w->cg_end_flag >= 0 ) pl_char_move( w ) ;
	else {
		w->jump_flag = 0 ;
		pl_nml_set( w ) ;
	}
}

/* the crouching punches */
static void pl47_atck_cp0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	w->atck_flag = 1 ;
	switch( w->atck_level ){
	case 0 :
		pl_atck_set( w, 12 ) ;
		break ;
	case 1 :
		pl_atck_set( w, 13 ) ;
		break ;
	case 2 :
		pl_atck_set( w, 14 ) ;
		break ;
	}
}

/* the crouching kicks: the heavy one a slide */
static void pl47_atck_ck0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	w->atck_flag = 1 ;
	switch( w->atck_level ){
	case 0 :
		pl_atck_set( w, 15 ) ;
		break ;
	case 1 :
		pl_atck_set( w, 16 ) ;
		break ;
	case 2 :
		w->routine_3 = 2 ;
		if( !w->rl_flag ){
			w->rate_x = -0xa0000 ;
			w->rate_gx = 0xa000 ;
		}
		else {
			w->rate_x = 0xa0000 ;
			w->rate_gx = -0xa000 ;
		}
		pl_se48_set( w ) ;
		pl_atck_set( w, 17 ) ;
		break ;
	}
}

static void pl47_atck_ck2( PLAYER_WORK *w )
{
	if( w->cg_type ) pl_move_x( w ) ;
	if( w->cg_end_flag < 0 ) pl_crouch_set( w ) ;
	else pl_char_move( w ) ;
}

/* in the air: down and medium kick, a stomp */
void pl47_jatck( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	w->atck_flag = 1 ;
	pl_atck_type_set( w ) ;
	if( w->dir == 0 ){
		if( !w->atck_pk ){
			switch( w->atck_level ){
			case 0 :
				pl_atck_set( w, 18 ) ;
				break ;
			case 1 :
				pl_atck_set( w, 19 ) ;
				break ;
			case 2 :
				pl_atck_set( w, 20 ) ;
				break ;
			}
		}
		else {
			switch( w->atck_level ){
			case 0 :
				pl_atck_set( w, 21 ) ;
				break ;
			case 1 :
				if( w->atck_sw & KEY_DOWN ) pl_char_set( w, 2, 57 ) ;
				else pl_atck_set( w, 22 ) ;
				break ;
			case 2 :
				pl_atck_set( w, 23 ) ;
				break ;
			}
		}
	}
	else {
		if( !w->atck_pk ){
			switch( w->atck_level ){
			case 0 :
				pl_atck_set( w, 24 ) ;
				break ;
			case 1 :
				pl_atck_set( w, 25 ) ;
				break ;
			case 2 :
				pl_atck_set( w, 26 ) ;
				break ;
			}
		}
		else {
			switch( w->atck_level ){
			case 0 :
				pl_atck_set( w, 27 ) ;
				break ;
			case 1 :
				if( w->atck_sw & KEY_DOWN ){
					w->rate_x >>= 1 ;
					pl_char_set( w, 2, 57 ) ;
				}
				else pl_atck_set( w, 28 ) ;
				break ;
			case 2 :
				pl_atck_set( w, 29 ) ;
				break ;
			}
		}
	}
}

/****************************************************************/
/*			The special moves' commands							*/
/****************************************************************/
void pl47_com_ck( PLAYER_WORK *w )
{
	if( sp0_ck( w ) ) return ;
	if( sp1_ck( w ) ) return ;
	if( sp2_ck( w ) ) return ;
	if( sp4_ck( w ) ) return ;
	if( sp3_ck( w ) ) return ;
	if( sp5_ck( w ) ) return ;
	if( sp7_ck( w ) ) return ;
	if( sp6_ck( w ) ) return ;
	if( sp11_ck( w ) ) return ;
	if( sp12_ck( w ) ) return ;
	if( chouhatsu_ck( w ) ) return ;
	if( pl47_ex_ck( w ) ) return ;
}

/* a super combo, by quarter circles forward twice and a punch */
static int sp0_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( com_236236p( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->atck_flag = 1 ;
		w->rl_flag = w->rl_waza ;
		pl_sa_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* a super combo, by quarter circles back twice and a punch */
static int sp1_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( com_214214p( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->atck_flag = 1 ;
		w->rl_flag = w->rl_waza ;
		pl_sa_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* a super combo, by quarter circles forward twice and a kick */
static int sp2_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( com_236236k2( w, cw ) == 1 && !w->shot_out_cnt && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->atck_flag = 1 ;
		w->rl_flag = w->rl_waza ;
		pl_sa_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Patriot Circle, by a quarter circle forward and a punch */
static int sp3_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( com_236p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->atck_flag = 1 ;
		w->rl_flag = w->rl_waza ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* by forward, down, down-forward and a kick */
static int sp4_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( com_623k( w, cw ) == 1 && !w->shot_out_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->atck_flag = 1 ;
		w->rl_flag = w->rl_waza ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* by two punches */
static int sp5_ck( PLAYER_WORK *w )
{
	if( com_pp( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->atck_flag = 1 ;
		w->rl_flag = w->rl_waza ;
		return 1 ;
	}
	return 0 ;
}

/* by a quarter circle back and a punch */
static int sp7_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;

	if( com_214p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->atck_flag = 1 ;
		w->rl_flag = w->rl_waza ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* by a quarter circle back and a kick */
static int sp6_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( com_214k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->atck_flag = 1 ;
		w->rl_flag = w->rl_waza ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* a roll by two kicks, back while back is held */
static int sp11_ck( PLAYER_WORK *w )
{
	if( com_kk( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		w->dir = ( w->pl_sw.now & KEY_BACK ) == 0 ? 1 : -1 ;
		pl_sp_set( w ) ;
		w->pl_sp_kind = 11 ;
		w->atck_flag = 0 ;
		w->rl_flag = w->rl_waza ;
		return 1 ;
	}
	return 0 ;
}

/* the same falling near the floor */
static int sp12_ck( PLAYER_WORK *w )
{
	if( com_kk( w ) == 1 && pl_jsp_ok_ck( w ) == 1 && w->jump_flag && w->rate_y < 0
	 && ( Uint16 )( w->ground_y + 32 ) >= ( Uint16 )w->xyz.y.w.h ){
		w->dir = ( w->pl_sw.now & KEY_FORWARD ) == 0 ? -1 : 1 ;
		pl_sp_set( w ) ;
		w->pl_sp_kind = 12 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 0 ;
		return 1 ;
	}
	return 0 ;
}

static int chouhatsu_ck( PLAYER_WORK *w )
{
	if( com_start( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 9 ;
#ifdef CVS2_REV2
		w->atck_flag = 1 ;	/* the Dreamcast's taunt can be cancelled */
#else
		w->atck_flag = 0 ;
#endif
		w->rl_flag = w->rl_waza ;
		return 1 ;
	}
	return 0 ;
}

int pl47_ex_ck( PLAYER_WORK *w )
{
	if( w->gc_attack_ok == 1 && com_6mpmk( w ) == 1 && pl_ex_ok_ck( w ) == 1 ){
		w->pl_sp_kind = 10 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 1 ;
		pl_ex_set( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* whether a move can be cancelled into another */
int pl47_cancel_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
#ifdef CVS2_REV2
	case 11 :
		w->atck_flag = 0 ;
	case 9 :
#else
	case 9 :
	case 11 :
		w->atck_flag = 0 ;
#endif
	case 5 :
	case 6 :
	case 7 :
	case 3 :
		return 1 ;
	default :
		break ;
	case 4 :
		if( w->shot_out_cnt == 0 ) return 1 ;
		break ;
	case 2 :
	case 1 :
		if( w->shot_out_cnt ) break ;
	case 0 :
		return pl_gauge_cancel_ck( w ) ;
	}
	return 0 ;
}


/****************************************************************/
/*			The special moves and super combos					*/
/****************************************************************/
void pl47_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl47_prisoner,
		pl47_mine,
		pl47_rain,
		pl47_patriot,
		pl47_stinger,
		pl47_escape,
		pl47_raid,
		pl47_run,
		pl47_dive,
		pl47_chouhatsu,
		pl47_ex,
		pl47_hop,
		pl47_sp12,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/****************************************************************/
/*			Take No Prisoner: a dash, a grab, a leap and a slam	*/
/****************************************************************/
static void pl47_prisoner( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl47_prisoner0,
		pl47_prisoner1,
		pl47_prisoner2,
		pl47_prisoner3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl47_prisoner0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL47_LW( w )->dash_x = 0 ;
	PL47_LW( w )->slam_flag = 0 ;
	w->low_atck_flag = 1 ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 50 ) ;
}

/* off at the speed of the punch's strength */
static void pl47_prisoner1( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[3] = { 0x40000, 0x80000, 0x100000 } ;
	static Uint8 hit_tbl[3] = { 4, 7, 10 } ;

	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
		w->muteki_timer = hit_tbl[w->atck_level] ;
		w->rate_x = spd_tbl[w->atck_level] ;
		if( w->rl_flag == 0 ) w->rate_x = -w->rate_x ;
		pl_char_set( w, 2, w->atck_level + 53 ) ;
		pl_sound_set( w, 46 ) ;
	}
	else if( w->cg_type != 2 ){
		w->cg_type = 2 ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -29, 5 ) ;
	}
}

/* the dash, until it grabs the opponent, is stopped or leaves the screen */
static void pl47_prisoner2( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	SCR_WORK *sw = &scr_work ;
	Sint32 pos ;
	Sint16 x ;
	int rc ;

	if( ( Uint8 )w->cg_type != 0x80 ){
		PL47_LW( w )->dash_x += w->rate_x ;
		shl47_dash_ef_set( w, 0 ) ;
		if( w->cg_end_flag >= 0 ){
			pos = PL47_LW( w )->dash_x + w->xyz.x.l ;
			if( ( Uint32 )( pos - sw->center_x.l + 0xc00000 ) <= 0x1800000 ){
				rc = pl47_grab_ck( w, w->atck_level + 62, pos ) ;
				if( rc == 0 ){
					pl_char_move( w ) ;
					return ;
				}
				if( rc < 0 ){
					if( rc == -1 ){
						x = PL47_LW( w )->dash_x >> 16 ;
						if( x >= 0 ) x = -x ;
						ef_spark2_set( w, x, 0 ) ;
						pl_se_set( em, 44 ) ;
					}
				}
				else {
					w->routine_3 ++ ;
					pl47_step_clear( w ) ;
					w->muteki_timer = -1 ;
					em->scroll_stop = 0 ;
					w->scroll_stop = 1 ;
					x = em->xyz.x.w.h - w->xyz.x.w.h ;
					if( x < 0 ) x = -x ;
					x -= 16 ;
					x >>= 3 ;
					if( ( Uint16 )x >= 45 ) x = 44 ;
					pl_char_set( w, 2, 65 ) ;
					w->cg_adrs = w->cg_adrs + x ;
					frame_set( w, w->cg_adrs ) ;
					shl47_ef_set( w, 0, 0 ) ;
					pl47_em_pose_set( w ) ;
					return ;
				}
			}
		}
		pl47_prisoner_miss( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl47_prisoner_miss( PLAYER_WORK *w )
{
	w->routine_3 = 4 ;
	shl47_dash_ef_set( w, 1 ) ;
	pl_char_set( w, 2, 56 ) ;
}

/* the throw, by its steps */
static void pl47_prisoner3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl47_prisoner3_0,
		pl47_prisoner3_1,
		pl47_prisoner3_2,
		pl47_prisoner3_3,
		pl47_prisoner3_4,
		pl47_prisoner3_5,
		pl47_prisoner3_6,
		pl47_prisoner3_7,
	} ;

	tbl[PL47_LW( w )->step_no]( w ) ;
	pl47_em_pose_set( w ) ;
}

static void pl47_prisoner3_0( PLAYER_WORK *w )
{
	Sint16 x ;

	PL47_LW( w )->step_no ++ ;
	w->timer0 = 32 ;
	x = PL47_LW( w )->dash_x >> 16 ;
	if( x >= 0 ) x = -x ;
	ef_at4_set( w, x, 0 ) ;
}

static void pl47_prisoner3_1( PLAYER_WORK *w )
{
	if( -- w->timer0 < 0 ){
		PL47_LW( w )->step_no ++ ;
		w->muteki_timer = 0 ;
		pl_char_set( w, 2, 51 ) ;
	}
}

static void pl47_prisoner3_2( PLAYER_WORK *w )
{
	if( w->cg_type == 0 ){
		PL47_LW( w )->step_no ++ ;
		w->jump_flag = 1 ;
		w->rate_x = 0x90000 ;
		w->rate_gx = -0xc000 ;
		w->rate_y = 0x78000 ;
		w->rate_gy = -0x8000 ;
	}
	pl_char_move( w ) ;
}

static void pl47_prisoner3_3( PLAYER_WORK *w )
{
	pl47_jump( w ) ;
	if( w->rate_y < 0 ){
		PL47_LW( w )->step_no ++ ;
		w->timer0 = 6 ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		w->rate_y = 0 ;
		w->rate_gy = -0x17000 ;
		pl_sound_set( w, 47 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl47_prisoner3_4( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( -- w->timer0 < 0 ){
		pl47_jump( w ) ;
		PL47_LW( w )->step_no ++ ;
		PL47_LW( w )->em_rate_y = 0 ;
		PL47_LW( w )->em_rate_gy = 0xa800 ;
		PL47_LW( w )->em_rate_gx = 0 ;
		PL47_LW( w )->em_rate_x = ( w->xyz.x.l - em->xyz.x.l ) >> 4 ;
	}
	pl_char_move( w ) ;
}

static void pl47_prisoner3_5( PLAYER_WORK *w )
{
	w->scroll_stop = 0 ;
	pl47_em_move( w ) ;
	pl47_jump( w ) ;
	if( pl_land_ck( w ) == 1 ){
		PL47_LW( w )->step_no ++ ;
		pl_floor_set( w ) ;
		pl_land_se_set( w ) ;
		w->cg_ctr = 1 ;
		w->jump_flag = 0 ;
		pl_sound_set( w, 29 ) ;
	}
	pl_char_move( w ) ;
}

static void pl47_prisoner3_6( PLAYER_WORK *w )
{
	pl47_em_move( w ) ;
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		PL47_LW( w )->step_no ++ ;
		quake_set( 0 ) ;
		w->cg_type = 0 ;
		PL47_LW( w )->em_rate_x = 0 ;
		PL47_LW( w )->em_rate_gx = 0 ;
		PL47_LW( w )->em_rate_y = -0x80000 ;
		PL47_LW( w )->em_rate_gy = -0x8000 ;
		pl_catch_hit_set( w, w->atck_level + 62 ) ;
		pl_char_set( w, 2, 52 ) ;
	}
}

static void pl47_prisoner3_7( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		pl47_em_move( w ) ;
		if( pl_land_ck( em ) == 1 ){
			w->routine_3 ++ ;
			quake_set( 0 ) ;
			PL47_LW( w )->step_no = 0 ;
			em->xyz.x.w.l = 0 ;
			pl_floor_set( em ) ;
			em->down_flag = 1 ;
			ef_slam_set( em, 0, 0 ) ;
			pl_catch_set( w, 67 ) ;
			PL47_LW( w )->slam_flag = 1 ;
		}
	}
}

/* moved by its speeds, x slowing to a stop */
static void pl47_jump( PLAYER_WORK *w )
{
	if( w->rate_x ){
		if( w->rl_flag == 0 ) w->xyz.x.l -= w->rate_x ;
		else w->xyz.x.l += w->rate_x ;
		w->rate_x += w->rate_gx ;
		if( w->rate_x < 0 ) w->rate_x = 0 ;
	}
	w->xyz.y.l += w->rate_y ;
	w->rate_y += w->rate_gy ;
}

/* the held opponent moved by its own speeds */
static void pl47_em_move( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	em->xyz.x.l += PL47_LW( w )->em_rate_x ;
	em->xyz.y.l += PL47_LW( w )->em_rate_y ;
	PL47_LW( w )->em_rate_x += PL47_LW( w )->em_rate_gx ;
	PL47_LW( w )->em_rate_y += PL47_LW( w )->em_rate_gy ;
}

/****************************************************************/
/*			Mine Sweeper: a roll, laying a mine at each turn	*/
/****************************************************************/
static void pl47_mine( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl47_mine0,
		pl47_mine1,
		pl47_mine2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl47_mine0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 47 ) ;
}

static void pl47_mine1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_shot_set( w ) ;
		w->rate_x = w->rl_flag == 0 ? 0x50000 : -0x50000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0 ;
		w->rate_gy = 0 ;
		w->timer0 = w->atck_level + 1 ;
		w->timer1 = 0 ;
		pl47_mine_set( w ) ;
		pl_char_set( w, 2, 48 ) ;
		pl_se_set( w, 63 ) ;
	}
	else if( w->cg_type != 2 ){
		w->cg_type = 2 ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -37, 58 ) ;
	}
}

/* a mine at each turn, as many more turns as the punch's strength */
static void pl47_mine2( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( w->cg_type == 1 ){
		if( w->timer1 == 2 ) pl_sound_set( w, 26 ) ;
		if( -- w->timer0 < 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, 49 ) ;
			return ;
		}
		else {
			w->cg_type = 0 ;
			pl47_mine_set( w ) ;
		}
	}
	pl_char_move( w ) ;
}

/* the next mine, counted in timer1 */
static void pl47_mine_set( PLAYER_WORK *w )
{
	if( shl47_shot_set( w, 1, w->timer1 ) ) w->timer1 ++ ;
}

/****************************************************************/
/*			Steel Rain: grenades thrown up in a spread			*/
/****************************************************************/
static void pl47_rain( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl47_rain0,
		pl47_rain1,
		pl47_rain2,
	} ;

	PL47_LW( w )->ef_cnt ++ ;
	tbl[w->routine_3]( w ) ;
}

static void pl47_rain0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 62 ) ;
}

static void pl47_rain1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->sa_stop_flag = 0 ;
		pl_sa_shot_set( w ) ;
		pl_char_set( w, 2, 63 ) ;
	}
	else if( w->cg_type != 2 ){
		w->cg_type = 2 ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -87, 49 ) ;
	}
}

/* three, five or seven grenades by the kick's strength */
static void pl47_rain2( PLAYER_WORK *w )
{
	static Uint8 unused_tbl[6] = { 2, 2, 2, 4, 7, 10 } ;	/* not used */
	int i, n ;

	pl_char_move( w ) ;
	if( w->cg_end_flag >= 0 ){
		if( w->cg_type ){
			w->cg_type = 0 ;
			n = w->atck_level * 2 + 3 ;
			for( i = 0 ; i < n ; i ++ ) pl47_grenade_set( w, i ) ;
		}
	}
	else pl_nml_set( w ) ;
}

/* the grenade i of the spread, at its own speed */
static void pl47_grenade_set( PLAYER_WORK *w, Sint32 i )
{
	static Sint32 spd_tbl[9 * 2] = {	/* x and y */
		0, 0,
		-0x100000, 0x100000,
		0x80000, 0x200000,
		-0x140000, 0x300000,
		0x200000, 0x400000,
		0xc0000, 0x500000,
		0x300000, 0x600000,
		-0x380000, 0x700000,
		0, 0x800000,
	} ;
	static Sint8 no_tbl[9] = { 3, 4, 5, 3, 4, 5, 3, 4, 5 } ;
	PLAYER_WORK *ew ;

	if( ( ew = shl47_shot_set( w, 0, no_tbl[i] ) ) != 0 ){
		ew->rate_x = spd_tbl[i * 2] ;
		ew->rate_y = spd_tbl[i * 2 + 1] ;
	}
}

/****************************************************************/
/*			The Patriot Circle: three blows, each by another	*/
/*			quarter circle and punch in time					*/
/****************************************************************/
static void pl47_patriot( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl47_patriot0,
		pl47_patriot1,
		pl47_patriot2,
		pl47_patriot3,
		pl47_patriot4,
	} ;

	PL47_LW( w )->ef_cnt ++ ;
	tbl[w->routine_3]( w ) ;
}

static void pl47_patriot0( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	w->routine_3 ++ ;
	w->orig_cancel_ng = 1 ;
	w->timer0 = 60 ;
	w->timer1 = 60 ;
	PL47_LW( w )->next_flag = 0 ;
	PL47_LW( w )->voice_cnt = 0 ;
	com_clear( cw ) ;
	pl47_patriot_spd_set( w ) ;
	pl_atck_gauge_add( w, 4 ) ;
	pl47_cpu_set( w ) ;
	pl_char_set( w, 2, 19 ) ;
}

static void pl47_patriot1( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( -- w->timer0 >= 0 ){
		if( w->cg_prm & 1 && PL47_LW( w )->next_flag ){
			w->routine_3 ++ ;
			w->timer0 = 60 ;
			w->timer1 = 60 ;
			PL47_LW( w )->next_flag = 0 ;
			PL47_LW( w )->voice_cnt = 0 ;
			com_clear( cw ) ;
			cw->face_flag = 1 ;
			pl47_patriot_spd_set( w ) ;
			pl_char_set( w, 2, 20 ) ;
			return ;
		}
		if( -- w->timer1 >= 0 ) pl47_patriot_com_ck( w ) ;
		pl_char_move( w ) ;
		pl47_step_move( w ) ;
	}
	else pl47_patriot_end( w, 0 ) ;
	pl47_patriot_voice( w ) ;
}

static void pl47_patriot2( PLAYER_WORK *w )
{
	if( -- w->timer0 >= 0 ){
		if( w->cg_prm & 1 && PL47_LW( w )->next_flag ){
			w->routine_3 ++ ;
			w->timer0 = 40 ;
			PL47_LW( w )->voice_cnt = 0 ;
			pl47_patriot_spd_set( w ) ;
			pl_char_set( w, 2, 21 ) ;
			pl47_step_move( w ) ;
			return ;
		}
		if( -- w->timer1 >= 0 ) pl47_patriot_com_ck( w ) ;
		pl_char_move( w ) ;
		pl47_step_move( w ) ;
	}
	else pl47_patriot_end( w, 1 ) ;
	pl47_patriot_voice( w ) ;
}

static void pl47_patriot3( PLAYER_WORK *w )
{
	if( -- w->timer0 < 0 ){
		w->orig_cancel_ng = 0 ;
		pl47_patriot_end( w, 2 ) ;
	}
	else {
		pl_char_move( w ) ;
		pl47_step_move( w ) ;
		pl47_patriot_voice( w ) ;
	}
}

static void pl47_patriot4( PLAYER_WORK *w )
{
	if( w->cg_end_flag >= 0 ){
		pl_char_move( w ) ;
		pl47_step_move( w ) ;
	}
	else pl_nml_set( w ) ;
}

/* the next blow's command, the computer's by its own reading */
static void pl47_patriot_com_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( w->cpu_flag == 0 ){
		cw->face_flag = 1 ;
		if( !com_236p( w, cw ) ) return ;
	}
	else if( !pl47_cpu_next_ck( w ) ) return ;
	PL47_LW( w )->next_flag = -1 ;
	com_clear( cw ) ;
	cw->face_flag = 1 ;
}

/* the last blow's end, no for the blow */
static void pl47_patriot_end( PLAYER_WORK *w, Sint8 no )
{
	w->routine_3 = 4 ;
	pl_char_set( w, 2, no + 22 ) ;
	pl47_step_move( w ) ;
}

/* a blow's step forward, by the punch's strength */
static void pl47_patriot_spd_set( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[3 * 2] = {
		0x40000, -0x800,
		0x50000, -0xa00,
		0x60000, -0xc00,
	} ;

	w->rate_x = spd_tbl[w->atck_level * 2] ;
	w->rate_gx = spd_tbl[w->atck_level * 2 + 1] ;
	if( w->rl_flag == 0 ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
}

/* moved by the frame's step, or by its speed until that stops */
static void pl47_step_move( PLAYER_WORK *w )
{
	if( w->cg_type ){
		if( w->cg_type >= 0 ){
			if( w->rl_flag == 0 ) w->xyz.x.w.h -= w->cg_type ;
			else w->xyz.x.w.h += w->cg_type ;
			w->cg_type = 0 ;
		}
		if( w->rate_x ){
			pl_move_x( w ) ;
			if( ( w->rate_x ^ w->rate_gx ) >= 0 ){
				w->rate_x = 0 ;
				w->rate_gx = 0 ;
			}
		}
	}
}

/* his cry, again every sixteen frames while it lasts */
static void pl47_patriot_voice( PLAYER_WORK *w )
{
	if( PL47_LW( w )->voice_cnt == 0 ){
		if( w->cg_prm & 2 ) PL47_LW( w )->voice_cnt = 2 ;
		else return ;
	}
	else {
		if( -- w->timer2 ) return ;
		if( PL47_LW( w )->voice_cnt == 0 ) return ;
		PL47_LW( w )->voice_cnt -- ;
	}
	w->timer2 = 16 ;
	pl_sound_set( w, 41 ) ;
}

/****************************************************************/
/*			The Stinger: a leap and a knife thrown from it		*/
/****************************************************************/
static void pl47_stinger( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl47_stinger0,
		pl47_stinger1,
		pl47_stinger2,
		pl47_stinger3,
		pl47_stinger4,
		pl47_stinger5,
		pl_sp_end,
	} ;

	PL47_LW( w )->ef_cnt ++ ;
	tbl[w->routine_3]( w ) ;
}

static void pl47_stinger0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_y = 0 ;
	w->rate_gy = 0 ;
	PL47_LW( w )->next_flag = 0 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl47_cpu_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 12 ) ;
}

static void pl47_stinger1( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[2 * 3] = {
		0x88000, 0x98000, 0xa8000,
		-0x6800, -0x7800, -0x8800,
	} ;

	if( PL47_LW( w )->next_flag == 0 ) pl47_stinger_btn_ck( w ) ;
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->jump_flag = 1 ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		w->rate_y = spd_tbl[w->atck_level] ;
		w->rate_gy = spd_tbl[w->atck_level + 3] ;
		pl_sound_set( w, 8 ) ;
		pl_se_set( w, 60 ) ;
	}
	pl_char_move( w ) ;
}

static void pl47_stinger2( PLAYER_WORK *w )
{
	if( PL47_LW( w )->next_flag == 0 ) pl47_stinger_btn_ck( w ) ;
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		pl47_stinger_land( w ) ;
	}
	else {
		if( ( Uint16 )( w->ground_y + 24 ) < ( Uint16 )w->xyz.y.w.h && PL47_LW( w )->next_flag ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, w->atck_level + 15 ) ;
			return ;
		}
		pl_char_move( w ) ;
	}
}

static void pl47_stinger3( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( w->cg_type == 1 ){
		if( ( ew = shl47_shot_set( w, 0, w->dir ) ) != 0 ){
			ew->atck_level = w->dir ;
			w->rate_x = 0 ;
			w->rate_y = 0 ;
		}
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->timer0 = 2 ;
	}
	pl_char_move( w ) ;
}

static void pl47_stinger4( PLAYER_WORK *w )
{
	if( -- w->timer0 < 0 ){
		w->routine_3 ++ ;
		w->rate_y = 0 ;
		w->rate_gy = -0x8000 ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
}

static void pl47_stinger5( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ) pl47_stinger_land( w ) ;
	else pl_char_move( w ) ;
}

static void pl47_stinger_land( PLAYER_WORK *w )
{
	w->routine_3 = 6 ;
	w->jump_flag = 0 ;
	pl_floor_set( w ) ;
	pl_land_se_set( w ) ;
	pl_char_set( w, 2, 18 ) ;
}

/* any button, the knife's strength; the computer's by its own reading */
static void pl47_stinger_btn_ck( PLAYER_WORK *w )
{
	PL47_BTN bt ;

	if( w->cpu_flag ){
		if( pl47_cpu_next_ck( w ) ){
			bt = pl47_btn_get( w ) ;
			w->dir = bt.no ;
		}
	}
	else if( w->pl_sw.chg & w->pl_sw.on & KEY_BUTTON ){
		bt = pl47_btn_get( w ) ;
		w->dir = bt.no ;
	}
}

/****************************************************************/
/*			The Mekong Delta Escape: a roll back, and a punch	*/
/*			in it for the Mekong Delta Attack					*/
/****************************************************************/
static void pl47_escape( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl47_escape0,
		pl47_escape1,
		pl47_escape2,
		pl47_escape3,
		pl47_escape4,
		pl47_escape5,
		pl47_escape6,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl47_escape0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL47_LW( w )->next_flag = 0 ;
	pl47_cpu_set( w ) ;
	pl_char_set( w, 2, 32 ) ;
}

static void pl47_escape1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		if( w->rl_flag == 0 ){
			w->rate_x = 0x50000 ;
			w->rate_gx = -0x1800 ;
		}
		else {
			w->rate_x = -0x50000 ;
			w->rate_gx = 0x1800 ;
		}
		w->rate_y = 0x48000 ;
		w->rate_gy = -0x5000 ;
		pl_sound_set( w, 8 ) ;
		pl_se_set( w, 60 ) ;
	}
	pl_char_move( w ) ;
}

static void pl47_escape2( PLAYER_WORK *w )
{
	if( !w->cg_type && PL47_LW( w )->next_flag == 0 ) pl47_escape_btn_ck( w ) ;
	pl_move( w ) ;
	if( pl_land_ck( w ) ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		w->att_hit_ok = 0 ;
		pl_floor_set( w ) ;
		pl_land_se_set( w ) ;
		pl_char_set( w, 2, 33 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl47_escape3( PLAYER_WORK *w )
{
	if( !w->cg_type && PL47_LW( w )->next_flag == 0 ) pl47_escape_btn_ck( w ) ;
	if( w->cg_end_flag < 0 ){
		if( PL47_LW( w )->next_flag == 0 ) pl_crouch_set( w ) ;
		else if( PL47_LW( w )->next_flag < 0 ) pl47_escape_again( w ) ;
		else pl47_escape_atck( w ) ;
	}
	else pl_char_move( w ) ;
}

/* the Mekong Delta Attack: a dive forward, its length by the punch */
static void pl47_escape_atck( PLAYER_WORK *w )
{
	static Sint8 time_tbl[4] = { 16, 20, 24, 0 } ;

	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_se48_set( w ) ;
	pl_sound_set( w, 29 ) ;
	w->rate_y = 0 ;
	w->rate_gy = 0 ;
	w->timer1 = 7 ;
	w->timer0 = time_tbl[w->dir & 3] ;
	if( !w->rl_flag ){
		w->rate_x = -0x30000 ;
		w->rate_gx = -0x8000 ;
	}
	else {
		w->rate_x = 0x30000 ;
		w->rate_gx = 0x8000 ;
	}
	pl_char_set( w, 2, w->dir + 34 ) ;
}

/* another roll, unless the round's play has stopped */
static void pl47_escape_again( PLAYER_WORK *w )
{
	if( !( Sys->round_over | Sys->time_over ) ){
		w->routine_3 ++ ;
		PL47_LW( w )->next_flag = 0 ;
		pl_atck_gauge_add( w, 4 ) ;
		pl_char_set( w, 2, 32 ) ;
	}
	else pl_crouch_set( w ) ;
}

static void pl47_escape4( PLAYER_WORK *w )
{
	Sint8 dir ;

	pl_move( w ) ;
	if( w->att_hit_ok == 0 ){
		if( -- w->timer0 >= 0 ){
			dir = w->rl_flag == 0 ? 1 : 2 ;
			if( w->kabe_flag != dir ){
				w->timer1 ++ ;
				w->timer1 &= 7 ;
				if( w->timer1 == 0 ) ;	/* an empty test, there in the arcade's code */
				pl_char_move( w ) ;
				return ;
			}
		}
		else {
			pl47_escape_end( w ) ;
			return ;
		}
	}
	pl47_escape_jump( w ) ;
}

/* a hop up off the dive */
static void pl47_escape_jump( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->jump_flag = 1 ;
	w->rate_y = 0x80000 ;
	w->rate_gy = -0x8000 ;
	if( w->rl_flag == 0 ){
		w->rate_x = 0x20000 ;
		w->rate_gx = 0x1000 ;
	}
	else {
		w->rate_x = -0x20000 ;
		w->rate_gx = -0x1000 ;
	}
	pl_char_move( w ) ;
}

static void pl47_escape_end( PLAYER_WORK *w )
{
	w->routine_3 = 7 ;
	w->jump_flag = 0 ;
	w->xyz.x.w.l = 0 ;
	pl_floor_set( w ) ;
	pl_char_set( w, 2, 38 ) ;
}

static void pl47_escape5( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_char_set( w, 2, 37 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl47_escape6( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 = 7 ;
		w->jump_flag = 0 ;
		w->xyz.x.w.l = 0 ;
		pl_floor_set( w ) ;
		pl_land_se_set( w ) ;
		pl_char_set( w, 2, 38 ) ;
	}
	else pl_char_move( w ) ;
}

/* a punch for the attack; the computer's by its own reading */
static void pl47_escape_btn_ck( PLAYER_WORK *w )
{
	PL47_BTN bt ;

	if( w->cpu_flag ){
		if( pl47_cpu_next_ck( w ) ){
			bt = pl47_btn_get( w ) ;
			w->dir = bt.no ;
			PL47_LW( w )->next_flag = 1 ;
		}
	}
	else if( w->pl_sw.chg & w->pl_sw.on & KEY_PUNCH ){
		bt = pl47_btn_get( w ) ;
		w->dir = bt.no ;
		PL47_LW( w )->next_flag = 1 ;
	}
}

/****************************************************************/
/*			The Mekong Delta Air Raid: a leap at the opponent,	*/
/*			steered, and a blow from it							*/
/****************************************************************/
static void pl47_raid( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl47_raid0,
		pl47_raid1,
		pl47_raid2,
		pl47_raid3,
		pl47_raid4,
		pl47_raid5,
		pl47_raid6,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl47_raid0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL47_LW( w )->next_flag = 0 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl47_cpu_set( w ) ;
	pl_char_set( w, 2, 39 ) ;
}

/* the leap, longer the nearer the opponent */
static void pl47_raid1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	Sint32 x ;

	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_y = 0x68000 ;
		w->rate_gy = -0x4800 ;
		x = em->xyz.x.l - w->xyz.x.l ;
		if( x >= 0 ) x = -x ;
		x += 0x1800000 ;
		if( w->rl_flag ) x = -x ;
		w->rate_x = x >> 5 ;
		w->rate_gx = 0 ;
		pl_char_set( w, 2, 40 ) ;
		pl_sound_set( w, 6 ) ;
		pl_se_set( w, 60 ) ;
	}
	else pl_char_move( w ) ;
}

/* back held high in the leap: he clings to the wall */
static void pl47_raid2( PLAYER_WORK *w )
{
	Sint8 dir ;
	Sint16 h ;

	pl_move( w ) ;
	h = w->ground_y ;
	if( w->xyz.y.w.h >= h ){
		if( ( Uint16 )w->xyz.y.w.h >= ( Uint16 )( h + 48 ) ){
			dir = w->rl_flag == 0 ? 2 : 1 ;
			if( w->kabe_flag == dir ){
				w->routine_3 ++ ;
				w->rate_y = 0 ;
				w->rate_gy = 0 ;
				pl_char_set( w, 2, 41 ) ;
				pl_se49_set( w ) ;
				return ;
			}
		}
		pl_char_move( w ) ;
	}
	else pl47_raid_land( w ) ;
}

static void pl47_raid3( PLAYER_WORK *w )
{
	if( PL47_LW( w )->next_flag == 0 ) pl47_raid_btn_ck( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->rate_gx = 0 ;
		w->rate_y = 0x90000 ;
		w->rate_gy = -0x8000 ;
		w->rate_x = w->rl_flag == 0 ? -0x60000 : 0x60000 ;
		pl_char_set( w, 2, 42 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl47_raid4( PLAYER_WORK *w )
{
	if( PL47_LW( w )->next_flag == 0 ) pl47_raid_btn_ck( w ) ;
	pl_move( w ) ;
	pl47_raid_steer( w, 3 ) ;
	if( com_kk( w ) == 1 && w->jump_flag && w->rate_y < 0 && ( Uint16 )( w->ground_y + 32 ) >= ( Uint16 )w->xyz.y.w.h ){
		w->dir = ( w->pl_sw.now & KEY_FORWARD ) == 0 ? -1 : 1 ;
		pl_sp_set( w ) ;
		w->pl_sp_kind = 12 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 0 ;
		return ;
	}
	if( PL47_LW( w )->next_flag ){
		w->routine_3 ++ ;
		if( pl47_dive_ck( w ) ) pl47_dive_set( w ) ;
		else pl47_raid_atck_set( w ) ;
	}
	else {
		if( pl_land_ck( w ) == 1 ) pl47_raid_land( w ) ;
		else pl_char_move( w ) ;
	}
}

static void pl47_raid5( PLAYER_WORK *w )
{
	pl_move( w ) ;
	pl47_raid_steer( w, 5 ) ;
	if( pl_land_ck( w ) == 1 ) pl47_raid_land( w ) ;
	else pl_char_move( w ) ;
}

static void pl47_raid6( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else pl_char_move( w ) ;
}

static void pl47_raid_land( PLAYER_WORK *w )
{
	w->routine_3 = 6 ;
	w->jump_flag = 0 ;
	pl_floor_set( w ) ;
	pl_land_se_set( w ) ;
	pl_char_set( w, 2, 43 ) ;
}

/* steered by the stick, n dots a frame */
static void pl47_raid_steer( PLAYER_WORK *w, Sint16 n )
{
	if( w->cpu_flag == 0 && w->pl_sw.now & ( KEY_FORWARD | KEY_BACK ) ){
		if( ( w->rl_flag == 0 && w->pl_sw.now & KEY_FORWARD ) || ( w->rl_flag != 0 && w->pl_sw.now & KEY_BACK ) ) n = -n ;
		w->xyz.x.w.h += n ;
	}
}

/* the blow: a jumping attack of the button read */
static void pl47_raid_atck_set( PLAYER_WORK *w )
{
	int no ;

	if( w->atck_pk == 0 ) no = w->atck_level + 24 ;
	else no = w->atck_level + 27 ;
	pl_char_set( w, 3, no ) ;
	w->dir = 1 ;
}

/* any button, the blow's */
static void pl47_raid_btn_ck( PLAYER_WORK *w )
{
	PL47_BTN bt ;

	if( w->cpu_flag ){
		if( pl47_cpu_next_ck( w ) ){
			bt = pl47_btn_get( w ) ;
			w->atck_level = bt.no ;
			w->atck_pk = bt.kick ;
		}
	}
	else if( w->pl_sw.chg & w->pl_sw.on & KEY_BUTTON ){
		bt = pl47_btn_get( w ) ;
		w->atck_level = bt.no ;
		w->atck_pk = bt.kick ;
	}
}

/****************************************************************/
/*			A run forward, and a leaping blow by a punch in it	*/
/****************************************************************/
static void pl47_run( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl47_run0,
		pl47_run1,
		pl47_run2,
		pl47_run3,
		pl47_patriot4,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl47_run0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl47_cpu_set( w ) ;
	w->timer0 = 8 ;
	w->rate_x = w->rl_flag == 0 ? 0x50000 : -0x50000 ;
	w->rate_gx = 0 ;
	w->rate_y = 0 ;
	w->rate_gy = 0 ;
	pl_char_set( w, 2, w->atck_level + 25 ) ;
	pl_se_set( w, 63 ) ;
	pl_sound_set( w, 13 ) ;
}

static void pl47_run1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	PL47_BTN bt ;

	if( w->cg_type == 0 && pl47_punch_ck( w ) ){
		pl47_btn_read( w, &bt ) ;
		w->dir = bt.no ;
		pl47_run_atck_set( w ) ;
		return ;
	}
	pl_move( w ) ;
	if( w->cg_end_flag < 0 ){
		em->catch_ng_timer = 5 ;
		pl_crouch_set( w ) ;
		pl_land_se_set( w ) ;
	}
	else pl_char_move( w ) ;
}

/* the leap, by the punch's strength */
static void pl47_run2( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[3 * 4] = {
		-0x30000, -0x1000, 0x98000, -0xa000,
		-0x48000, -0x1000, 0x98000, -0xa000,
		-0x60000, -0x1000, 0x98000, -0xa000,
	} ;

	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = spd_tbl[w->dir * 4] ;
		w->rate_gx = spd_tbl[w->dir * 4 + 1] ;
		w->rate_y = spd_tbl[w->dir * 4 + 2] ;
		w->rate_gy = spd_tbl[w->dir * 4 + 3] ;
		if( w->rl_flag != 0 ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
	pl_char_move( w ) ;
}

static void pl47_run3( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_se_set( w ) ;
		pl_char_set( w, 2, 31 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl47_run_atck_set( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->dir + 28 ) ;
}

/* a punch just pressed; the computer's by its own reading */
static Uint16 pl47_punch_ck( PLAYER_WORK *w )
{
	if( w->cpu_flag == 0 ) return w->pl_sw.chg & w->pl_sw.on & KEY_PUNCH ;
	return pl47_cpu_next_ck( w ) ;
}

/****************************************************************/
/*			The dive: down and a medium kick in the air, and	*/
/*			a bounce off the floor								*/
/****************************************************************/
static void pl47_dive( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl47_dive0,
		pl47_dive1,
		pl47_dive2,
		pl47_dive3,
		pl47_dive4,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl47_dive0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x >>= 1 ;
	pl_char_set( w, 2, 57 ) ;
	pl47_dive1( w ) ;
	PL47_LW( w )->dive_flag = 1 ;
	w->att_hit_ok = 0 ;
}

static void pl47_dive1( PLAYER_WORK *w )
{
	if( pl_jump_move( w ) ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		w->atck_flag = 0 ;
		if( w->att_hit_ok == 0 ){
			pl_char_set( w, 2, 2 ) ;
			pl_sound_set( w, 43 ) ;
		}
		else {
			pl_land_se_set( w ) ;
			pl_crouch_set( w ) ;
		}
	}
	else pl_char_move( w ) ;
}

/* the bounce, back or forward */
static void pl47_dive2( PLAYER_WORK *w )
{
	int no ;

	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_y = 0x50000 ;
		w->rate_gy = -0x5000 ;
		if( w->dir < 0 ){
			no = 4 ;
			w->rate_x = 0x40000 ;
			w->rate_gx = -0x500 ;
		}
		else {
			no = 3 ;
			w->rate_x = -0x38000 ;
			w->rate_gx = 0x500 ;
		}
		if( w->rl_flag != 0 ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		pl_char_set( w, 2, no ) ;
	}
	else pl_char_move( w ) ;
}

/* falling from the bounce: an ordinary jump's fall */
static void pl47_dive3( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( w->rate_y < 0 ){
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 3 ;
		w->routine_3 = 1 ;
	}
	pl_char_move( w ) ;
}

static void pl47_dive4( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->jump_flag = 0 ;
		w->xyz.x.w.l = 0 ;
		pl_floor_set( w ) ;
		pl_land_se_set( w ) ;
		pl_crouch_set( w ) ;
	}
	else pl_char_move( w ) ;
}

/* down and a medium kick pressed (not used) */
int pl47_dive_com_ck( PLAYER_WORK *w )
{
	if( w->pl_sw.now & KEY_DOWN && w->pl_sw.on & KEY_MK ) return 1 ;
	return 0 ;
}

/****************************************************************/
/*			The taunt: a grenade thrown up						*/
/****************************************************************/
static void pl47_chouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl47_chouhatsu0,
		pl47_chouhatsu1,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl47_chouhatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
#ifndef CVS2_REV2
	w->atck_flag = 0 ;
#endif
	w->stand_flag = 0 ;
	pl_chouhatsu_set( w ) ;
	pl_sound_set( w, ( random() & 1 ) + 16 ) ;
	pl_char_set( w, 2, 46 ) ;
}

static void pl47_chouhatsu1( PLAYER_WORK *w )
{
	PLAYER_WORK *ew, *sw ;

	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		if( ( ew = shl47_ef_set( w, 6, 0 ) ) != 0 ){
			if( ( sw = shl47_shot_set( w, 2, 0 ) ) != 0 ) sw->ef_w = ew ;
		}
	}
}

/****************************************************************/
/*			A slide forward										*/
/****************************************************************/
static void pl47_ex( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl47_ex0,
		pl47_ex1,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl47_ex0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( !w->rl_flag ){
		w->rate_x = -0xa0000 ;
		w->rate_gx = 0xa000 ;
	}
	else {
		w->rate_x = 0xa0000 ;
		w->rate_gx = -0xa000 ;
	}
	pl_se48_set( w ) ;
	pl_char_set( w, 2, 44 ) ;
}

static void pl47_ex1( PLAYER_WORK *w )
{
	if( w->cg_type ) pl_move_x( w ) ;
	if( w->cg_end_flag < 0 ) pl_crouch_set( w ) ;
	else pl_char_move( w ) ;
}

/****************************************************************/
/*			A hop, back or forward								*/
/****************************************************************/
static void pl47_hop( PLAYER_WORK *w )
{
	if( w->routine_3 == 0 ) pl47_hop0( w ) ;
	else pl47_hop1( w ) ;
}

static void pl47_hop0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->cpu_flag ) w->dir = w->em_dir ;
	pl_char_set( w, 2, 8 ) ;
}

static void pl47_hop1( PLAYER_WORK *w )
{
	int no ;

	if( w->cg_end_flag < 0 ){
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 3 ;
		w->routine_3 = 1 ;
		w->jump_flag = 1 ;
		w->stand_flag = 0 ;
		if( w->dir < 0 ){
			w->rate_x = 0x78000 ;
			w->rate_y = 0x74000 ;
			w->rate_gx = -0x500 ;
			w->rate_gy = -0x5a00 ;
			no = 11 ;
		}
		else {
			no = 10 ;
			w->rate_x = -0x78000 ;
			w->rate_y = 0x70000 ;
			w->rate_gx = 0x500 ;
			w->rate_gy = -0x5a00 ;
		}
		if( w->rl_flag ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		pl_char_set( w, 2, no ) ;
	}
	else pl_char_move( w ) ;
}

/****************************************************************/
/*			Both kicks in the air: a drop to the floor and a	*/
/*			bounce off it										*/
/****************************************************************/
static void pl47_sp12( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl47_sp12_0,
		pl47_sp12_1,
		pl47_sp12_2,
		pl47_sp12_3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl47_sp12_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_gy = -0x6000 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl47_sp12_1( w ) ;
}

static void pl47_sp12_1( PLAYER_WORK *w )
{
	Uint16 h ;

	if( pl_jump_move( w ) ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		w->atck_flag = 0 ;
		pl_char_set( w, 2, 2 ) ;
		return ;
	}
	h = w->xyz.y.w.h - w->ground_y ;
	if( h <= 16 ) pl_char_set( w, 2, 7 ) ;
	else if( h <= 32 ) pl_char_set( w, 2, 6 ) ;
	else pl_char_move( w ) ;
}

/* the bounce, back or forward */
static void pl47_sp12_2( PLAYER_WORK *w )
{
	int no ;

	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_y = 0x50000 ;
		w->rate_gy = -0x5000 ;
		if( w->dir < 0 ){
			no = 4 ;
			w->rate_x = 0x40000 ;
			w->rate_gx = -0x500 ;
		}
		else {
			no = 3 ;
			w->rate_x = -0x38000 ;
			w->rate_gx = 0x500 ;
		}
		if( w->rl_flag != 0 ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		pl_char_set( w, 2, no ) ;
	}
	else pl_char_move( w ) ;
}

static void pl47_sp12_3( PLAYER_WORK *w )
{
	if( w->rate_y < 0 ){
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 3 ;
		w->routine_3 = 1 ;
		return ;
	}
	if( pl_jump_move( w ) ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		w->atck_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_char_set( w, 2, 5 ) ;
	}
	else pl_char_move( w ) ;
}

/****************************************************************/
/*			The throws: a toss, and a leap with the opponent	*/
/*			to slam them down									*/
/****************************************************************/
void pl47_catch( PLAYER_WORK *w )
{
	static void ( *tbl0[] )( PLAYER_WORK *w ) = {
		pl47_catch0_0,
		pl47_catch0_1,
		pl47_catch0_2,
	} ;
	static void ( *tbl1[] )( PLAYER_WORK *w ) = {
		pl47_catch1_0,
		pl47_catch1_1,
		pl47_catch1_2,
		pl47_catch1_3,
		pl47_catch1_4,
		pl47_catch1_5,
		pl47_catch1_6,
	} ;

	if( w->catch_pk == 0 ){
		tbl0[w->routine_3]( w ) ;
		pl_catch_move( w ) ;
	}
	else tbl1[w->routine_3]( w ) ;
}

/* turned round; the computer's toward the screen's middle */
static void pl47_catch0_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag ^= 1 ;
	if( w->cpu_flag != 0 ){
		w->rl_flag = 0 ;
		if( scr_work.center_x.w.h < w->xyz.x.w.h ) w->rl_flag ++ ;
	}
	pl_char_set( w, 2, 0 ) ;
}

static void pl47_catch0_1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		pl_catch_set( w, 38 ) ;
	}
	pl_char_move( w ) ;
}

static void pl47_catch0_2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->rl_flag ^= 1 ;
		pl_nml_set( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl47_catch1_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag ^= 1 ;
	PL47_LW( w )->ef_col_flag = 0 ;
	if( w->cpu_flag ){
		w->rl_flag = 0 ;
		if( scr_work.center_x.w.h < w->xyz.x.w.h ) w->rl_flag ++ ;
	}
	pl_char_set( w, 2, 1 ) ;
	pl_catch_pos_set( w ) ;
}

static void pl47_catch1_1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		em->scroll_stop = 0 ;
		shl47_ef_set( w, 5, 0 ) ;
		shl47_ef_set( w, 5, 1 ) ;
		shl47_ef_set( w, 5, 2 ) ;
	}
	else pl_catch_pos_set( w ) ;
}

/* the leap */
static void pl47_catch1_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->cg_type = 0 ;
		w->rate_y = 0x28000 ;
		w->rate_gy = -0x4000 ;
		if( w->rl_flag == 0 ){
			w->rate_x = -0xa0000 ;
			w->rate_gx = 0x2000 ;
		}
		else {
			w->rate_x = 0xa0000 ;
			w->rate_gx = -0x2000 ;
		}
	}
	pl47_em_pose_set( w ) ;
}

static void pl47_catch1_3( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_move( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		if( em->down_flag != 0 ){
			PL47_LW( w )->ef_col_flag = 1 ;
			pl_sound_set( w, 26 ) ;
		}
	}
	pl47_em_pose_set( w ) ;
}

/* the slam */
static void pl47_catch1_4( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_move( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		em->xyz.x.w.l = 0 ;
		if( em->down_flag == 0 ) pl_catch_set( w, 40 ) ;
		else pl_catch_set( w, 39 ) ;
	}
	else pl47_em_pose_set( w ) ;
}

static void pl47_catch1_5( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		w->xyz.x.w.l = 0 ;
		pl_floor_set( w ) ;
		pl_land_se_set( w ) ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
	else pl47_em_pose_set( w ) ;
}

static void pl47_catch1_6( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->rl_flag ^= 1 ;
		pl_nml_set( w ) ;
	}
	else pl_char_move( w ) ;
}

/* the button read for a move's next blow; the computer's from its own choice */
static PL47_BTN pl47_btn_get( PLAYER_WORK *w )
{
	PL47_BTN bt ;

	PL47_LW( w )->next_flag = -1 ;
	if( !w->cpu_flag ) pl47_btn_read( w, &bt ) ;
	else {
		bt.no = PL47_LW( w )->cpu_btn ;
		bt.kick = PL47_LW( w )->cpu_kick ;
	}
	return bt ;
}

/* whether the computer presses its next button now, by its way of play */
static int pl47_cpu_next_ck( PLAYER_WORK *w )
{
	static int ( *tbl[16] )( PLAYER_WORK *w ) = {
		pl47_cpu_wait_ck,
		pl47_cpu_never,
		pl47_cpu_always,
		pl47_cpu_fall_ck,
		pl47_cpu_near_ck,
		pl47_cpu_count_ck,
		pl47_cpu_wait_ck,
		pl47_cpu_wait_ck,
		pl47_cpu_wait_ck,
		pl47_cpu_wait_ck,
		pl47_cpu_wait_ck,
		pl47_cpu_wait_ck,
		pl47_cpu_wait_ck,
		pl47_cpu_wait_ck,
		pl47_cpu_wait_ck,
		pl47_cpu_wait_ck,
	} ;

	return tbl[w->atck_sw & KEY_LEVER]( w ) ;
}

static int pl47_cpu_wait_ck( PLAYER_WORK *w )
{
	if( -- PL47_LW( w )->cpu_wait < 0 ) return 1 ;
	return 0 ;
}

static int pl47_cpu_never( PLAYER_WORK *w )
{
	return 0 ;
}

static int pl47_cpu_always( PLAYER_WORK *w )
{
	return 1 ;
}

static int pl47_cpu_fall_ck( PLAYER_WORK *w )
{
	if( w->rate_y < 0 ) return 1 ;
	return 0 ;
}

/* after the wait, with the opponent far enough; the strength by the distance */
static int pl47_cpu_near_ck( PLAYER_WORK *w )
{
	Sint8 no ;

	if( -- PL47_LW( w )->cpu_wait < 0 ){
		if( ( Uint16 )w->em_dist >= 88 ){
			no = 0 ;
			if( ( Uint16 )w->em_dist >= 144 ){
				no = 1 ;
				if( ( Uint16 )w->em_dist >= 192 ) no = 2 ;
			}
			PL47_LW( w )->cpu_btn = no ;
			return 1 ;
		}
	}
	return 0 ;
}

/* after the wait, as many times as its count */
static int pl47_cpu_count_ck( PLAYER_WORK *w )
{
	if( PL47_LW( w )->next_flag == 0 ){
		if( -- PL47_LW( w )->cpu_wait >= 0 ) return 0 ;
		else if( -- PL47_LW( w )->cpu_btn >= 0 ) pl47_cpu_wait_set( w ) ;
		else return 0 ;
	}
	return 1 ;
}

/* the computer's choices made as a move starts */
static void pl47_cpu_set( PLAYER_WORK *w )
{
	static void ( *tbl[16] )( PLAYER_WORK *w ) = {
		pl47_cpu_set0,
		pl47_dummy,
		pl47_cpu_set2,
		pl47_cpu_set2,
		pl47_cpu_set4,
		pl47_cpu_set5,
		pl47_cpu_set0,
		pl47_cpu_set0,
		pl47_cpu_set0,
		pl47_cpu_set0,
		pl47_cpu_set0,
		pl47_cpu_set0,
		pl47_cpu_set0,
		pl47_cpu_set0,
		pl47_cpu_set0,
		pl47_cpu_set0,
	} ;

	if( w->cpu_flag ) tbl[w->atck_sw & KEY_LEVER]( w ) ;
}

static void pl47_cpu_set0( PLAYER_WORK *w )
{
	pl47_cpu_wait_set( w ) ;
	pl47_cpu_btn_set( w ) ;
}

static void pl47_cpu_set2( PLAYER_WORK *w )
{
	PL47_LW( w )->cpu_btn = w->atck_level ;
	PL47_LW( w )->cpu_kick = 0 ;
}

static void pl47_cpu_set4( PLAYER_WORK *w )
{
	pl47_cpu_wait_set( w ) ;
}

static void pl47_cpu_set5( PLAYER_WORK *w )
{
	Sint16 n ;

	PL47_LW( w )->cpu_btn = w->atck_level ;
	PL47_LW( w )->cpu_kick = 0 ;
	pl47_cpu_wait_set( w ) ;
	n = PL47_LW( w )->cpu_wait ;
	n += n >> 1 ;	/* half as long again */
	PL47_LW( w )->cpu_wait = n ;
}

/* the computer's wait, shorter the higher its level, and a little at random */
static void pl47_cpu_wait_set( PLAYER_WORK *w )
{
	static Sint16 wait_tbl[32] = {
		30, 26, 24, 22, 20, 18, 16, 15, 14, 13, 12, 11, 10, 10, 9, 9,
		8, 7, 6, 5, 4, 4, 3, 3, 2, 2, 2, 2, 1, 1, 1, 1,
	} ;

	PL47_LW( w )->cpu_wait = wait_tbl[w->cpu_level] + ( random() & 31 ) ;
}

/* the computer's button at random */
static void pl47_cpu_btn_set( PLAYER_WORK *w )
{
	static Sint8 no_tbl[3] = { 0, 1, 2 } ;

	PL47_LW( w )->cpu_btn = no_tbl[random() % 3] ;
	PL47_LW( w )->cpu_kick = random() & 1 ;
}

/* the button just pressed, kicks first */
static void pl47_btn_read( PLAYER_WORK *w, PL47_BTN *bt )
{
	Uint16 sw = w->pl_sw.chg ;

	if( sw & KEY_LP ){
		bt->no = 0 ;
		bt->kick = 0 ;
	}
	else if( sw & KEY_MP ){
		bt->no = 1 ;
		bt->kick = 0 ;
	}
	else if( sw & KEY_HP ){
		bt->no = 2 ;
		bt->kick = 0 ;
	}
	else if( sw & KEY_LK ){
		bt->no = 0 ;
		bt->kick = 1 ;
	}
	else if( sw & KEY_MK ){
		bt->no = 1 ;
		bt->kick = 1 ;
	}
	else if( sw & KEY_HK ){
		bt->no = 2 ;
		bt->kick = 1 ;
	}
	else {
		bt->no = 0 ;
		bt->kick = 0 ;
	}
}

/* a medium kick with the stick down: his dive instead */
static int pl47_dive_ck( PLAYER_WORK *w )
{
	if( w->atck_pk && w->atck_level == 1 && w->atck_sw & KEY_DOWN ) return 1 ;
	return 0 ;
}

static void pl47_dive_set( PLAYER_WORK *w )
{
	w->rate_x >>= 1 ;
	pl_char_set( w, 2, 57 ) ;
}

/* the dash's grab, its attack no struck at x: 1 grabbed, 0 missed, -1 guarded, -2 parried */
static int pl47_grab_ck( PLAYER_WORK *w, int no, Sint32 x )
{
	PLAYER_WORK *em = w->em_w ;
	HIT_DATA *hd ;
	FRAME_DATA *cg ;
	Uint8 rc ;
	int act ;
	HIT_DATA *hb ;
	HIT_BOX *pb ;

	if( em->catch_ng_timer || em->muteki_flag || em->muteki_timer || em->roll_muteki_timer || em->cc_muteki_timer ) return 0 ;
	if( !( em->routine_0 == 1 && em->routine_1 == 2 ) ){
		if( !( em->routine_0 == 1 && !em->routine_1 ) ){
			if( !em->guard_break_timer ){
				if( em->routine_0 != 1 ) return 0 ;
				if( em->routine_1 != 1 ) return 0 ;
				if( em->dam_r_no != 6 && em->dam_r_no != 0 && em->dam_r_no != 1 ) return 0 ;
			}
		}
	}
	if( Sys->fight_stop || em->jump_flag || em->catch_flag ) return 0 ;
	if( em->frame_box->body_box0 == 0 && em->frame_box->body_box1 == 0 && em->frame_box->body_box2 == 0 ) return 0 ;
	hb = &w->hit_data_tbl[no] ;
	pb = &em->push_box_tbl[em->frame_box->catch_box] ;
	if( pl47_box_ck( w, em, hb, pb, x ) == 0 ) return 0 ;
	hd = &w->hit_data_tbl[no] ;
	rc = parry_ck( em, hd ) ;
	if( rc != 0 ){
		parry_set( em, w, rc ) ;
		return -2 ;
	}
	rc = jd_ck( em, hd ) ;
	if( rc != 0 ){
#ifdef CVS2_REV2
		em->hit_data_adrs = hd ;
#endif
		jd_set( em, w, rc, hd ) ;
		return -2 ;
	}
#ifdef CVS2_REV2
	w->gc_1st = 0 ;
#endif
	if( Sys->dummy_guard[em->pl_index] && em->jump_flag == 0 ){
		if( ( ( act = em->routine_1 ) == 0 && ( em->routine_2 == 0 || em->routine_2 == 1 || em->routine_2 == 2
		     || em->routine_2 == 4 || em->routine_2 == 13 || em->routine_2 == 6 ) )
		 || ( act == 1 && em->dam_type == -1 ) || ( act == 1 && em->routine_2 == 2 ) ){
			switch( Sys->dummy_guard[em->pl_index] ){
#ifdef CVS2_REV2
			case 0 :	/* on the Dreamcast, a setting that doesn't escape lets the grab go on */
			case 4 :
			case 5 :
			case 6 :
			case 7 :
				break ;
			case 3 :
				if( random() & 1 ) break ;
			case 8 :
			case 9 :
			case 10 :
			case 11 :
			case 12 :
				auto_guard[em->pl_index] = 1 ;
			case 1 :
			case 2 :
				break ;
#else
			case 0 :
			case 4 :
			case 5 :
			case 6 :
			case 7 :
				return 0 ;
				break ;
			case 3 :
				if( random() & 1 ) return 0 ;
				else auto_guard[em->pl_index] = 1 ;
				break ;
			case 1 :
			case 2 :
				break ;
			case 8 :
			case 9 :
			case 10 :
			case 11 :
				auto_guard[em->pl_index] = 1 ;
				break ;
#endif
			}
		}
	}
#ifdef CVS2_REV2
	if( em->guard_break_timer || em->guard_break_flag || em->orig_combo_timer || Sys->dummy_guard[em->pl_index] == 13 || em->damage_flag ){
#else
	if( em->guard_break_timer || em->guard_break_flag || em->orig_combo_timer || Sys->dummy_guard[em->pl_index] == 12 || em->damage_flag ){
#endif
		auto_guard[em->pl_index] = 0 ;
	}
	if( em->cg_adrs->guard != 2 ){
		if( !( cg = em->cg_adrs )->guard || cg->guard >= 4 || !em->stand_flag ){
			if( auto_guard[em->master_id] ){
				em->stand_flag = 1 ;
				pl_char_set( em, 1, 15 ) ;
				em->rl_flag = em->rl_waza ;
				em->routine_0 = 1 ;
				em->routine_1 = 0 ;
				em->routine_2 = 6 ;
				em->routine_3 = 2 ;
			}
			else {
				pl_catch_em_set( w ) ;
				pl_se2_set( em ) ;
				return 1 ;
			}
		}
		em->hit_stop = 14 ;
		em->catch_ng_timer = 20 ;
		return -1 ;
	}
	em->hit_stop = 14 ;
	em->catch_ng_timer = 20 ;
	return -1 ;
}

/* whether the attack's box at x meets the opponent's push box */
static int pl47_box_ck( PLAYER_WORK *w, PLAYER_WORK *em, HIT_DATA *hd, HIT_BOX *pb, Sint32 x )
{
	Sint16 ax, bx, px ;
	Uint16 len, size ;

	px = x >> 16 ;
	if( !w->rl_flag ) ax = hd->box.x + px ;
	else ax = -hd->box.x + px ;
	if( !em->rl_flag ) bx = pb->x + em->xyz.x.w.h ;
	else bx = -pb->x + em->xyz.x.w.h ;
	len = bx - ax ;
	if( ( Sint16 )len < 0 ) len = -len ;
	size = hd->box.w + pb->w ;
	if( size < len ) return 0 ;
	size = hd->box.y + w->xyz.y.w.h ;
	len = pb->y + em->xyz.y.w.h ;
	len -= size ;
	if( ( Sint16 )len < 0 ) len = -len ;
	size = hd->box.h + pb->h ;
	if( size >= len ) return 1 ;
	return 0 ;
}

/* the held opponent turned and posed by his frame's hold */
static void pl47_em_pose_set( PLAYER_WORK *w )
{
	PLAYER_WORK *em ;
	PL_DATA_HEAD *hd ;
	Sint32 *tbl ;
	CATCH_POS *cp ;

	hd = ( PL_DATA_HEAD * )w->pl_adrs->data_adrs ;
	em = w->em_w ;
	tbl = ( Sint32 * )( hd->catch_pos_tbl + w->pl_adrs->data_adrs ) ;
	cp = ( CATCH_POS * )( tbl[em->pl_type] + w->pl_adrs->data_adrs ) ;
	cp += w->cg_adrs->catch_pos ;
	if( w->catch_flag ){
		em->rl_flag = w->rl_flag ^ cp->rl_flag ;
		em->catch_ang = cp->angle << 8 ;
		em->disp_ang = em->catch_ang ;
		if( cp->front_flag == 0 ) em->catch_front_flag = 0 ;
		else em->catch_front_flag = 1 ;
		pl_char_set2( em, cp->no ) ;
	}
}

static void pl47_step_clear( PLAYER_WORK *w )
{
	PL47_LW( w )->step_no = 0 ;
	PL47_LW( w )->unk_3dd = 0 ;
	PL47_LW( w )->unk_3de = 0 ;
	PL47_LW( w )->unk_3df = 0 ;
}
