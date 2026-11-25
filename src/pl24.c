/* Raiden (character 24): his win poses, entrance, normal attacks, special moves, super combos and
   throws, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl24_def.h"

static void pl24_t3_0( PLAYER_WORK *w ) ;
static void pl24_t3_1( PLAYER_WORK *w ) ;
static void pl24_t3_2( PLAYER_WORK *w ) ;
static void pl24_t3_3( PLAYER_WORK *w ) ;
static void pl24_appear_0( PLAYER_WORK *w ) ;
static void pl24_appear_1( PLAYER_WORK *w ) ;
static void pl24_appear04_0( PLAYER_WORK *w ) ;
static void pl24_appear04_1( PLAYER_WORK *w ) ;
static void pl24_appear04_2( PLAYER_WORK *w ) ;
static void pl24_appear04_3( PLAYER_WORK *w ) ;
static void pl24_atck_p0( PLAYER_WORK *w ) ;
static void pl24_atck_k0( PLAYER_WORK *w ) ;
static void pl24_atck_k2( PLAYER_WORK *w ) ;
static void pl24_atck_cp0( PLAYER_WORK *w ) ;
static void pl24_atck_ck0( PLAYER_WORK *w ) ;
int pl24_ex_ck( PLAYER_WORK *w ) ;
static int sp12_ck( PLAYER_WORK *w ) ;
static int sp1_ck( PLAYER_WORK *w ) ;
static int sp10_ck( PLAYER_WORK *w ) ;
static int sp6_ck( PLAYER_WORK *w ) ;
static int bomb_ck( PLAYER_WORK *w ) ;
static int drop_ck( PLAYER_WORK *w ) ;
static int drop_lv( int lv ) ;
static int dokugiri_ck( PLAYER_WORK *w ) ;
static int sp5_ck( PLAYER_WORK *w ) ;
static int sp7_ck( PLAYER_WORK *w ) ;
static int sp7_p_ck( PLAYER_WORK *w ) ;
static int sp7_k_ck( PLAYER_WORK *w ) ;
static int chouhatsu_ck( PLAYER_WORK *w ) ;
static void pl24_dokugiri( PLAYER_WORK *w ) ;
static void pl24_dokugiri0( PLAYER_WORK *w ) ;
static void pl24_dokugiri1( PLAYER_WORK *w ) ;
static void pl24_dokugiri2( PLAYER_WORK *w ) ;
static void pl24_sp1( PLAYER_WORK *w ) ;
static void pl24_sp1_0( PLAYER_WORK *w ) ;
static void pl24_sp1_1( PLAYER_WORK *w ) ;
static void pl24_sp1_2( PLAYER_WORK *w ) ;
static void pl24_sp1_3( PLAYER_WORK *w ) ;
static void pl24_sp1_4( PLAYER_WORK *w ) ;
static void pl24_chouhatsu( PLAYER_WORK *w ) ;
static void pl24_chouhatsu0( PLAYER_WORK *w ) ;
static void pl24_bomb( PLAYER_WORK *w ) ;
static void pl24_bomb0( PLAYER_WORK *w ) ;
static void pl24_bomb1( PLAYER_WORK *w ) ;
static void pl24_bomb2( PLAYER_WORK *w ) ;
static void pl24_drop( PLAYER_WORK *w ) ;
static void pl24_drop0( PLAYER_WORK *w ) ;
static void pl24_drop1( PLAYER_WORK *w ) ;
static void pl24_drop2( PLAYER_WORK *w ) ;
static void pl24_drop3( PLAYER_WORK *w ) ;
static void pl24_cpu_drop( PLAYER_WORK *w ) ;
static void pl24_cpu_drop0( PLAYER_WORK *w ) ;
static void pl24_sp5( PLAYER_WORK *w ) ;
static void pl24_sp5_0( PLAYER_WORK *w ) ;
static void pl24_sp5_1( PLAYER_WORK *w ) ;
static void pl24_sp5_2( PLAYER_WORK *w ) ;
static void pl24_sp5_3( PLAYER_WORK *w ) ;
static void pl24_sp5_4( PLAYER_WORK *w ) ;
static void pl24_sp5_5( PLAYER_WORK *w ) ;
static void pl24_sp6( PLAYER_WORK *w ) ;
static void pl24_sp6_0( PLAYER_WORK *w ) ;
static void pl24_sp6_1( PLAYER_WORK *w ) ;
static void pl24_sp6_3( PLAYER_WORK *w ) ;
static void pl24_sp6_4( PLAYER_WORK *w ) ;
static void pl24_sp6_5( PLAYER_WORK *w ) ;
static void sp6_em_move( PLAYER_WORK *w ) ;
static void pl24_sp6_6( PLAYER_WORK *w ) ;
static void pl24_sp6_7( PLAYER_WORK *w ) ;
static void pl24_sp6_8( PLAYER_WORK *w ) ;
static void pl24_sp7( PLAYER_WORK *w ) ;
static void pl24_sp7_0( PLAYER_WORK *w ) ;
static void pl24_sp7_1( PLAYER_WORK *w ) ;
static void pl24_sp7_2( PLAYER_WORK *w ) ;
static void pl24_sp7_3( PLAYER_WORK *w ) ;
static void pl24_sp8( PLAYER_WORK *w ) ;
static void pl24_sp8_0( PLAYER_WORK *w ) ;
static void pl24_sp8_1( PLAYER_WORK *w ) ;
static void pl24_sp8_2( PLAYER_WORK *w ) ;
static void pl24_cpu_sp8( PLAYER_WORK *w ) ;
static void pl24_cpu_sp7_3( PLAYER_WORK *w ) ;
static void pl24_sp9( PLAYER_WORK *w ) ;
static void pl24_sp9_0( PLAYER_WORK *w ) ;
static void pl24_sp9_1( PLAYER_WORK *w ) ;
static void pl24_sp9_2( PLAYER_WORK *w ) ;
static void pl24_sp9_3( PLAYER_WORK *w ) ;
static void pl24_sp9_5( PLAYER_WORK *w ) ;
static void pl24_sp9_6( PLAYER_WORK *w ) ;
static void pl24_cpu_sp9( PLAYER_WORK *w ) ;
static void pl24_sp10( PLAYER_WORK *w ) ;
static void pl24_sp10_0( PLAYER_WORK *w ) ;
static void pl24_sp10_1( PLAYER_WORK *w ) ;
static void pl24_sp10_2( PLAYER_WORK *w ) ;
static void pl24_sp10_3( PLAYER_WORK *w ) ;
static void pl24_sp10_5( PLAYER_WORK *w ) ;
static void pl24_sp10_6( PLAYER_WORK *w ) ;
static void pl24_sp10_7( PLAYER_WORK *w ) ;
static void pl24_sp10_8( PLAYER_WORK *w ) ;
static void pl24_sp10_9( PLAYER_WORK *w ) ;
static void pl24_sp10_10( PLAYER_WORK *w ) ;
static void pl24_sp12( PLAYER_WORK *w ) ;
static void pl24_sp12_0( PLAYER_WORK *w ) ;
static void pl24_sp12_1( PLAYER_WORK *w ) ;
static void pl24_sp12_2( PLAYER_WORK *w ) ;
static void pl24_sp12_3( PLAYER_WORK *w ) ;
static void pl24_sp12_4( PLAYER_WORK *w ) ;
static void pl24_sp12_l( PLAYER_WORK *w ) ;
static void pl24_sp12_m( PLAYER_WORK *w ) ;
static void pl24_sp12_h( PLAYER_WORK *w ) ;
static void pl24_ex( PLAYER_WORK *w ) ;
static void pl24_ex0( PLAYER_WORK *w ) ;
static void pl24_catch0_0( PLAYER_WORK *w ) ;
static void pl24_catch0_1( PLAYER_WORK *w ) ;
static void pl24_catch1_0( PLAYER_WORK *w ) ;
static void pl24_catch1_1( PLAYER_WORK *w ) ;
static void pl24_catch1_2( PLAYER_WORK *w ) ;

void pl24_ef_set( PLAYER_WORK *w )
{
	shl24_ef_init( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl24_t3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl24_t3_0,
		pl24_t3_1,
		pl24_t3_2,
		pl24_t3_3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl24_t3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl24_t3_1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by the win's kind */
static void pl24_t3_2( PLAYER_WORK *w )
{
	static Uint8 win_tbl[16] = {
		0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3,
	} ;

	w->routine_3 ++ ;
	pl_char_set( w, 0, win_tbl[w->win_no] + 44 ) ;
}

static void pl24_t3_3( PLAYER_WORK *w )
{
	pl_act_end( w ) ;
}

/****************************************************************/
/*			The entrance: his own, and a jump in against		*/
/*			Zangief, who holds him								*/
/****************************************************************/
void pl24_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl24_appear_0,
		pl24_appear_1,
	} ;
	static void ( *tbl04[] )( PLAYER_WORK *w ) = {
		pl24_appear04_0,
		pl24_appear04_1,
		pl24_appear04_2,
		pl24_appear04_3,
	} ;
	PLAYER_WORK *em = w->em_w ;

	if( em->pl_type == PL_ZANGIEF ){
		tbl04[w->routine_3]( w ) ;
		pl_catch_move( w ) ;
	}
	else tbl[w->routine_3]( w ) ;
}

static void pl24_appear_0( PLAYER_WORK *w )
{
	if( w->pl_index == Sys->winner ){
		pl_nml_set( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	pl_char_set( w, 0, 36 ) ;
	switch( random() & 1 ){
	case 0 :
		pl_char_set( w, 0, 36 ) ;
		break ;
	case 1 :
		pl_char_set( w, 0, 80 ) ;
		break ;
	}
}

static void pl24_appear_1( PLAYER_WORK *w )
{
	if( Sys->move_stop ) return ;
	if( w->cg_end_flag < 0 ){
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = 0 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
		w->entrance_flag = 0 ;
		pl_char_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}

/* against Zangief: a wait, then the jump into his hold */
static void pl24_appear04_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->scroll_stop = 1 ;
	w->prio_flag = -1 ;
	PL24_LW( w )->air_timer = 156 ;
	w->xyz.x.w.h += w->pl_index == 0 ? 37 : -37 ;
	w->timer0 = 0 ;
	pl_char_set( w, 0, 81 ) ;
}

static void pl24_appear04_1( PLAYER_WORK *w )
{
	if( !Sys->move_stop ){
		if( -- PL24_LW( w )->air_timer <= 0 ){
			w->routine_3 ++ ;
			w->jump_flag = 1 ;
			w->rate_x = -0x20000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0x48000 ;
			w->rate_gy = -0x8000 ;
			pl_spd_dir_set( w ) ;
			pl_char_set( w, 0, 33 ) ;
		}
		else {
#ifdef CVS2_REV2
			vib_req( w->pl_index, 3 ) ;
#endif
			pl_char_move( w ) ;
		}
	}
}

static void pl24_appear04_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_se55_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 0, 35 ) ;
		w->xyz = pl_start_pos[w->pl_index] ;
		w->prio_flag = 0 ;
	}
	else pl_char_move( w ) ;
}

static void pl24_appear04_3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = 0 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
		w->scroll_stop = 0 ;
		w->entrance_flag = 0 ;
		pl_char_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl24_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl24_atck_p0,
		pl_atck_wait,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl24_atck_k0,
		pl_atck_wait,
		pl24_atck_k2,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl24_atck_cp0,
		pl_atck_wait,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl24_atck_ck0,
		pl_atck_wait,
	} ;

	if( !w->atck_type ){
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
static void pl24_atck_p0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_dist < 32 ) no = 0 ;
		else no = 1 ;
		break ;
	case 1 :
		if( w->em_dist < 50 ) no = 2 ;
		else no = 3 ;
		break ;
	case 2 :
		if( w->em_dist < 58 ) no = 4 ;
		else no = 5 ;
		break ;
	}
	pl_atck_set( w, no ) ;
}

/* the kicks, near and far; the heavy ones leave the ground */
static void pl24_atck_k0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_dist < 48 ) no = 6 ;
		else no = 7 ;
		break ;
	case 1 :
		if( w->em_dist < 48 ) no = 8 ;
		else no = 9 ;
		break ;
	case 2 :
		if( w->em_dist < 52 ){
			w->routine_3 = 2 ;
			w->rate_x = 0 ;
			w->rate_gx = 0 ;
			w->rate_y = 0 ;
			w->rate_gy = w->jump_spd_tbl->way[0].rate_gy ;
			no = 10 ;
		}
		else {
			w->routine_3 = 2 ;
			no = 11 ;
			w->rate_x = 0 ;
			w->rate_gx = 0 ;
			w->rate_y = 0 ;
			w->rate_gy = w->jump_spd_tbl->way[0].rate_gy ;
		}
		break ;
	}
	pl_atck_set( w, no ) ;
}

static void pl24_atck_k2( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
	w->jump_flag = w->cg_type ;
}

/* the crouching punches */
static void pl24_atck_cp0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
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

/* the crouching kicks: the heavy one forward a slide */
static void pl24_atck_ck0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		pl_atck_set( w, 15 ) ;
		break ;
	case 1 :
		pl_atck_set( w, 16 ) ;
		break ;
	case 2 :
		if( w->atck_sw & KEY_FORWARD ) pl_atck_set( w, 31 ) ;
		else pl_atck_set( w, 17 ) ;
		break ;
	}
}

/****************************************************************/
/*			The attacks in the air								*/
/****************************************************************/
void pl24_jatck( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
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
				pl_atck_set( w, 22 ) ;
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
				if( w->atck_sw & KEY_DOWN ) pl_atck_set( w, 30 ) ;
				else pl_atck_set( w, 26 ) ;
				break ;
			}
		}
		else {
			switch( w->atck_level ){
			case 0 :
				pl_atck_set( w, 27 ) ;
				break ;
			case 1 :
				pl_atck_set( w, 28 ) ;
				break ;
			case 2 :
				pl_atck_set( w, 29 ) ;
				break ;
			}
		}
	}
}

/****************************************************************/
/*			The commands										*/
/****************************************************************/
void pl24_com_ck( PLAYER_WORK *w )
{
	if( sp10_ck( w ) ) return ;
	if( sp1_ck( w ) ) return ;
	if( sp12_ck( w ) ) return ;
	if( sp6_ck( w ) ) return ;
	if( dokugiri_ck( w ) ) return ;
	if( sp5_ck( w ) ) return ;
	if( sp7_ck( w ) ) return ;
	if( sp7_p_ck( w ) ) return ;
	if( sp7_k_ck( w ) ) return ;
	if( bomb_ck( w ) ) return ;
	if( drop_ck( w ) ) return ;
	if( chouhatsu_ck( w ) ) return ;
	if( pl24_ex_ck( w ) ) return ;
}

int pl24_ex_ck( PLAYER_WORK *w )
{
	if( w->gc_attack_ok == 1 && com_6mpmk( w ) == 1 && pl_ex_ok_ck( w ) == 1 ){
		w->pl_sp_kind = 14 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 1 ;
		pl_ex_set( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* whether a move can be cancelled into another */
int pl24_cancel_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 2 :
	case 5 :
	case 6 :
		w->atck_flag = 0 ;
	case 3 :
	case 4 :
	case 7 :
	case 8 :
	case 9 :
	case 11 :
	case 13 :
	case 15 :
	case 16 :
	case 17 :
		return 1 ;
		break ;
	case 0 :
		if( w->shot_out_cnt ) return 0 ;
		return 1 ;
		break ;
	case 10 :
		w->atck_flag = 0 ;
	case 1 :
	case 12 :
		return pl_gauge_cancel_ck( w ) ;
		break ;
	}
	return 0 ;
}

static int sp12_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[12] ;

	if( com_236236p( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 12 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int sp1_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( com_6321463214p2( w, cw ) == 1 && !w->shot_out_cnt && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int sp10_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[10] ;

	if( com_720k( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 10 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int sp6_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( com_360k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int bomb_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( com_tame46p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* two kicks held and let go: their pair picks the move, the time held its strength */
static int drop_ck( PLAYER_WORK *w )
{
	COM_WORK *cw4 = &w->com_w[4] ;
	COM_WORK *cw11 = &w->com_w[11] ;
	COM_WORK *cw13 = &w->com_w[13] ;
	COM_WORK *cw15 = &w->com_w[15], *cw16 = &w->com_w[16], *cw17 = &w->com_w[17] ;	/* moves 15 to 17, drop kicks with no command: left out of the build */
	int lv ;

	lv = com_hold_mhk( w, cw13 ) ;
	if( lv ){
		if( pl_sp_ok_ck( w ) == 1 ){
			pl_sp_set( w ) ;
			w->pl_sp_kind = 13 ;
			w->rl_flag = w->rl_waza ;
			w->atck_level = drop_lv( lv ) ;
			w->atck_flag = 1 ;
			com_clear( cw13 ) ;
			return 1 ;
		}
	}
	lv = com_hold_lhk( w, cw11 ) ;
	if( lv ){
		if( pl_sp_ok_ck( w ) == 1 ){
			pl_sp_set( w ) ;
			w->pl_sp_kind = 11 ;
			w->rl_flag = w->rl_waza ;
			w->atck_level = drop_lv( lv ) ;
			w->atck_flag = 1 ;
			com_clear( cw11 ) ;
			return 1 ;
		}
	}
	lv = com_hold_lmk( w, cw4 ) ;
	if( lv ){
		if( pl_sp_ok_ck( w ) == 1 ){
			pl_sp_set( w ) ;
			w->pl_sp_kind = 4 ;
			w->rl_flag = w->rl_waza ;
			w->atck_level = drop_lv( lv ) ;
			w->atck_flag = 1 ;
			com_clear( cw4 ) ;
			return 1 ;
		}
	}
	return 0 ;
}

/* the strength by the time held */
static int drop_lv( int lv )
{
	switch( lv ){
	case 1 :
	case 2 :
		return 0 ;
	case 3 :
	case 4 :
		return 1 ;
	case 5 :
	case 6 :
	case 7 :
	case 8 :
		return 2 ;
	case 9 :
	case 10 :
		return 3 ;
	}
	return 0 ;
}

static int dokugiri_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( com_63214p( w, cw ) == 1 && !w->shot_out_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int sp5_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( com_623p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int sp7_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;

	if( com_421p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* during special move 7: its follow-up by a punch */
static int sp7_p_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[8] ;

	if( w->routine_0 == PL_FIGHT && w->routine_1 == 0 && w->routine_2 == 7 && w->pl_sp_kind == 7 && w->cg_type ){
		cw->face_flag = 1 ;
		if( com_214p( w, cw ) == 1 ){
			PL24_LW( w )->rush_follow = 1 ;
			pl_sp_start_p( w, cw ) ;
			com_clear( cw ) ;
		}
	}
	return 0 ;
}

/* and by a kick */
static int sp7_k_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[9] ;

	if( w->routine_0 == PL_FIGHT && w->routine_1 == 0 && w->routine_2 == 7 && w->pl_sp_kind == 7 && w->cg_type ){
		cw->face_flag = 1 ;
		if( com_214k( w, cw ) == 1 ){
			PL24_LW( w )->rush_follow = 2 ;
			pl_sp_start_k( w, cw ) ;
			com_clear( cw ) ;
		}
	}
	return 0 ;
}

static int chouhatsu_ck( PLAYER_WORK *w )
{
	if( com_start( w ) == 1 ){
		if( pl_sp_ok_ck( w ) == 1 ){
			pl_sp_set( w ) ;
			w->pl_sp_kind = 2 ;
			w->atck_flag = 0 ;
			w->rl_flag = w->rl_waza ;
		}
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves and super combos					*/
/****************************************************************/
/* the computer's: its drop kick's strength is its own pick, and its moves 8 and 9 start with move 7 */
void pl24_cpu_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl24_dokugiri,
		pl24_sp1,
		pl24_chouhatsu,
		pl24_bomb,
		pl24_cpu_drop,
		pl24_sp5,
		pl24_sp6,
		pl24_sp7,
		pl24_cpu_sp8,
		pl24_cpu_sp9,
		pl24_sp10,
		pl24_cpu_drop,
		pl24_sp12,
		pl24_cpu_drop,
		pl24_ex,
		pl24_cpu_drop,
		pl24_cpu_drop,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

void pl24_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl24_dokugiri,
		pl24_sp1,
		pl24_chouhatsu,
		pl24_bomb,
		pl24_drop,
		pl24_sp5,
		pl24_sp6,
		pl24_sp7,
		pl24_sp8,
		pl24_sp9,
		pl24_sp10,
		pl24_drop,
		pl24_sp12,
		pl24_drop,
		pl24_ex,
		pl24_drop,
		pl24_drop,
		pl24_drop,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Dokugiri: the poison mist							*/
/*==============================================================*/
static void pl24_dokugiri( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl24_dokugiri0,
		pl24_dokugiri1,
		pl24_dokugiri2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl24_dokugiri0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->low_atck_flag = 1 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level ) ;
}

static void pl24_dokugiri1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		shl24_shot_set( w, 0 ) ;
		w->routine_3 ++ ;
	}
}

static void pl24_dokugiri2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->ef_w ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 59 ) ;
	}
}

/*==============================================================*/
/*			Super combo 1: a bigger mist						*/
/*==============================================================*/
static void pl24_sp1( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl24_sp1_0,
		pl24_sp1_1,
		pl24_sp1_2,
		pl24_sp1_3,
		pl24_sp1_4,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl24_sp1_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atemi_ng = 1 ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 3 ) ;
}

static void pl24_sp1_1( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 0, 96 ) ;
	}
	pl_char_move( w ) ;
}

static void pl24_sp1_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

static void pl24_sp1_3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		shl24_shot_set( w, 1 ) ;
		w->routine_3 ++ ;
		w->kabe_push_ng = 1 ;
	}
}

static void pl24_sp1_4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->ef_w ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 56 ) ;
	}
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl24_chouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl24_chouhatsu0,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl24_chouhatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
	pl_chouhatsu_set( w ) ;
	pl_char_set( w, 2, 6 ) ;
}

/*==============================================================*/
/*			Giant Bomb: a charge, body first					*/
/*==============================================================*/
static void pl24_bomb( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl24_bomb0,
		pl24_bomb1,
		pl24_bomb2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl24_bomb0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0xc8000 ;
		break ;
	case 1 :
		w->rate_x = 0xd8000 ;
		break ;
	case 2 :
		w->rate_x = 0xe8000 ;
		break ;
	}
	w->rate_gx = -0x8000 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 7 ) ;
}

static void pl24_bomb1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		pl_se_set( w, 61 ) ;
		ef_follow_set( w, 16 ) ;
	}
	pl_char_move( w ) ;
}

static void pl24_bomb2( PLAYER_WORK *w )
{
	pl_move_x_dir( w ) ;
	if( w->rate_x < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 10 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			The drop kick: a leap, feet first, as far as the	*/
/*			kicks were held										*/
/*==============================================================*/
static void pl24_drop( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl24_drop0,
		pl24_drop1,
		pl24_drop2,
		pl24_drop3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl24_drop0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x80000 ;
		w->rate_y = 0x18000 ;
		PL24_LW( w )->air_timer = 8 ;
		break ;
	case 1 :
		w->rate_x = 0xa0000 ;
		w->rate_y = 0x16000 ;
		PL24_LW( w )->air_timer = 10 ;
		break ;
	case 2 :
		w->rate_x = 0xc0000 ;
		w->rate_y = 0x14000 ;
		PL24_LW( w )->air_timer = 12 ;
		break ;
	case 3 :
		w->rate_x = 0xe0000 ;
		w->rate_y = 0x12000 ;
		PL24_LW( w )->air_timer = 14 ;
		break ;
	}
	w->rate_gx = -0x6000 ;
	w->rate_gy = -0x1000 ;
	pl_spd_dir_set( w ) ;
	pl_char_set( w, 2, 13 ) ;
	pl_atck_gauge_add( w, 4 ) ;
}

static void pl24_drop1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_hop_set( w ) ;
		pl_char_set( w, 2, w->atck_level + 14 ) ;
	}
	else pl_char_move( w ) ;
}

/* the flight: it falls faster once its time is up */
static void pl24_drop2( PLAYER_WORK *w )
{
	PL24_LW( w )->air_timer -- ;
	if( PL24_LW( w )->air_timer <= 0 ) w->rate_gy = -0x8000 ;
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->xyz.y.w.h += 32 ;
		pl_char_set( w, 2, w->atck_level + 18 ) ;
		quake_set( 0 ) ;
	}
	pl_char_move( w ) ;
}

static void pl24_drop3( PLAYER_WORK *w )
{
	if( w->cg_type == 1 ){
		pl_move( w ) ;
		if( pl_land_ck( w ) == 1 ){
			pl_floor_set( w ) ;
			w->jump_flag = 0 ;
			ef_land_shake_set( w, 0, 0 ) ;
		}
	}
	else if( pl_land_ck( w ) == 1 ){
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
	}
	pl_sp_end( w ) ;
}

/* the computer's: its strength from its own pick */
static void pl24_cpu_drop( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl24_cpu_drop0,
		pl24_drop1,
		pl24_drop2,
		pl24_drop3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl24_cpu_drop0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->em_r_buff2 & 15 ){
	case 0 :
		w->rate_x = 0x80000 ;
		w->rate_y = 0x18000 ;
		PL24_LW( w )->air_timer = 8 ;
		break ;
	case 1 :
		w->rate_x = 0xa0000 ;
		w->rate_y = 0x16000 ;
		PL24_LW( w )->air_timer = 10 ;
		break ;
	case 2 :
		w->rate_x = 0xc0000 ;
		w->rate_y = 0x14000 ;
		PL24_LW( w )->air_timer = 12 ;
		break ;
	case 3 :
		w->rate_x = 0xe0000 ;
		w->rate_y = 0x12000 ;
		PL24_LW( w )->air_timer = 14 ;
		break ;
	}
	w->rate_gx = -0x6000 ;
	w->rate_gy = -0x1000 ;
	pl_spd_dir_set( w ) ;
	pl_char_set( w, 2, 13 ) ;
	pl_atck_gauge_add( w, 4 ) ;
}

/*==============================================================*/
/*			Special move 5: a leap that grabs the opponent		*/
/*			as it falls, then slams it							*/
/*==============================================================*/
static void pl24_sp5( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl24_sp5_0,
		pl24_sp5_1,
		pl24_sp5_2,
		pl24_sp5_3,
		pl24_sp5_4,
		pl24_sp5_5,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl24_sp5_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x48000 ;
		break ;
	case 1 :
		w->rate_x = 0x68000 ;
		break ;
	case 2 :
		w->rate_x = 0x90000 ;
		break ;
	}
	w->rate_gx = 0 ;
	w->rate_y = 0x60000 ;
	w->rate_gy = -0x8000 ;
	pl_spd_dir_set( w ) ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, 22 ) ;
}

static void pl24_sp5_1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_char_set( w, 2, 24 ) ;
		pl_se_set( w, 61 ) ;
	}
	else pl_char_move( w ) ;
}

/* falling: the grab, or a landing without it */
static void pl24_sp5_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move( w ) ;
	if( w->rate_y > 0 ) return ;
	if( pl_catch_stand_ck( w, 25 ) == 1 ){
		w->routine_3 ++ ;
		pl_catch_em_set( w ) ;
		pl_catch_voice_set( w ) ;
		pl_sound_set( w, 31 ) ;
		pl_char_set( w, 2, 25 ) ;
	}
	else w->routine_3 = 5 ;
}

static void pl24_sp5_3( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		pl_floor_set( w ) ;
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
		ef_slam_set( w, 0, -10 ) ;
		w->scroll_stop = 0 ;
		quake_set( 0 ) ;
	}
}

static void pl24_sp5_4( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		pl_catch_set( w, w->atck_level + 85 ) ;
		w->cg_type = 0 ;
	}
	pl_sp_end( w ) ;
}

static void pl24_sp5_5( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_char_set( w, 2, 23 ) ;
		pl_se_set( w, 51 ) ;
	}
}

/*==============================================================*/
/*			Special move 6: a throw high into the air, and		*/
/*			a fall onto the opponent							*/
/*==============================================================*/
static void pl24_sp6( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl24_sp6_0,
		pl24_sp6_1,
		pl_sp_end,
		pl24_sp6_3,
		pl24_sp6_4,
		pl24_sp6_5,
		pl24_sp6_6,
		pl24_sp6_7,
		pl24_sp6_8,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl24_sp6_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	pl_char_set( w, 2, 26 ) ;
}

/* the grab: on to step 3 if it takes */
static void pl24_sp6_1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( pl_catch_ck( w, w->atck_level + 43 ) == 1 ){
			pl_atck_gauge_add( w, 4 ) ;
			pl_catch_em_set( w ) ;
			pl_catch_voice_set( w ) ;
			w->routine_3 = 3 ;
			pl_char_set( w, 2, 28 ) ;
		}
		else {
			w->routine_3 ++ ;
			pl_char_set( w, 2, 40 ) ;
		}
	}
	else pl_char_move( w ) ;
	pl_catch_move( w ) ;
}

static void pl24_sp6_3( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		ef_slam_set( w, -64, -8 ) ;
		w->scroll_stop = 0 ;
		quake_set( 0 ) ;
		pl_catch_hit_set( w, w->atck_level + 67 ) ;
	}
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_se_set( w, 61 ) ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0x20000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0x80000 ;
			w->rate_gy = -0x8000 ;
			break ;
		case 1 :
			w->rate_x = 0x20000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0x90000 ;
			w->rate_gy = -0x8000 ;
			break ;
		case 2 :
			w->rate_x = 0x20000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0xa0000 ;
			w->rate_gy = -0x8000 ;
			break ;
		}
		pl_spd_dir_set( w ) ;
		pl_char_set( w, 2, 29 ) ;
	}
	else pl_char_move( w ) ;
	pl_catch_move( w ) ;
}

static void pl24_sp6_4( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( w->rate_y <= 0 ) w->routine_3 ++ ;
	if( !w->cg_type ) pl_char_move( w ) ;
	pl_catch_move( w ) ;
}

/* the opponent let go, thrown up and away */
static void pl24_sp6_5( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		pl_catch_set( w, 89 ) ;
		w->rate_x = -0x30000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x50000 ;
		w->rate_gy = -0x4000 ;
		PL24_LW( w )->em_land_flag = 0 ;
		if( w->rl_flag ) em->rate_x = 0x50000 ;
		else em->rate_x = -0x50000 ;
		em->rate_gx = 0 ;
		em->rate_y = -0x20000 ;
		em->rate_gy = -0x8000 ;
	}
	else {
		pl_char_move( w ) ;
		pl_catch_move( w ) ;
	}
}

/* the opponent's fall, and the hit as it lands */
static void sp6_em_move( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	switch( PL24_LW( w )->em_land_flag ){
	case 0 :
		pl_jump_move( em ) ;
		if( pl_land_ck( em ) == 1 ){
			PL24_LW( w )->em_land_flag ++ ;
			pl_catch_set( w, w->atck_level + 43 ) ;
		}
		break ;
	case 1 :
		break ;
	}
}

static void pl24_sp6_6( PLAYER_WORK *w )
{
	pl_move_dir( w ) ;
	sp6_em_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_floor_set( w ) ;
		pl_char_set( w, 0, 17 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl24_sp6_7( PLAYER_WORK *w )
{
	sp6_em_move( w ) ;
	if( w->cg_end_flag < 0 ){
		if( PL24_LW( w )->em_land_flag ) pl_nml_set( w ) ;
		else {
			w->routine_3 ++ ;
			pl_char_set( w, 0, 0 ) ;
		}
	}
	else pl_char_move( w ) ;
}

static void pl24_sp6_8( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( PL24_LW( w )->em_land_flag ) pl_nml_set( w ) ;
}

/*==============================================================*/
/*			Special move 7: a rush forward, which a punch or	*/
/*			a kick follows up (moves 8 and 9)					*/
/*==============================================================*/
static void pl24_sp7( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl24_sp7_0,
		pl24_sp7_1,
		pl24_sp7_2,
		pl24_sp7_3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl24_sp7_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, w->atck_level + 30 ) ;
	pl_atck_gauge_add( w, 4 ) ;
}

static void pl24_sp7_1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ) return ;
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x300000 ;
		break ;
	case 1 :
		w->rate_x = 0x380000 ;
		break ;
	case 2 :
		w->rate_x = 0x400000 ;
		break ;
	}
	w->rate_gx = 0 ;
	pl_spd_dir_set( w ) ;
	w->rate_x /= 9 ;
	pl_move_x( w ) ;
}

static void pl24_sp7_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ) w->routine_3 ++ ;
	else pl_move_x( w ) ;
}

/* the follow-up asked for starts now */
static void pl24_sp7_3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 33 ) ;
		return ;
	}
	if( w->cg_type == 2 && PL24_LW( w )->rush_follow ){
		pl_sp_set( w ) ;
		if( PL24_LW( w )->rush_follow == 1 ) w->pl_sp_kind = 8 ;
		else w->pl_sp_kind = 9 ;
		PL24_LW( w )->rush_follow = 0 ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Special move 8: the punch after it, a dash			*/
/*==============================================================*/
static void pl24_sp8( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl24_sp8_0,
		pl24_sp8_1,
		pl24_sp8_2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl24_sp8_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL24_LW( w )->rush_follow = 0 ;
	pl_char_set( w, 2, w->atck_level + 34 ) ;
	if( w->rl_flag ) w->rate_x = 0x480000 ;
	else w->rate_x = -0x480000 ;
	w->rate_gx = 0 ;
	w->rate_x /= 6 ;
}

static void pl24_sp8_1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->routine_3 ++ ;
		pl_move_x( w ) ;
	}
}

static void pl24_sp8_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ) w->routine_3 ++ ;
	else pl_move_x( w ) ;
}

/* the computer's: move 7 and its punch in one */
static void pl24_cpu_sp8( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl24_sp7_0,
		pl24_sp7_1,
		pl24_sp7_2,
		pl24_cpu_sp7_3,
		pl24_sp8_0,
		pl24_sp8_1,
		pl24_sp8_2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl24_cpu_sp7_3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) w->routine_3 ++ ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Special move 9: the kick after it, a dash that		*/
/*			grabs and slams										*/
/*==============================================================*/
static void pl24_sp9( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl24_sp9_0,
		pl24_sp9_1,
		pl24_sp9_2,
		pl24_sp9_3,
		pl_sp_end,
		pl24_sp9_5,
		pl24_sp9_6,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl24_sp9_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	PL24_LW( w )->rush_follow = 0 ;
	w->timer0 = 0 ;
	pl_char_set( w, 2, 37 ) ;
}

static void pl24_sp9_1( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		if( w->rl_flag ) w->rate_x = 0x400000 ;
		else w->rate_x = -0x400000 ;
		w->rate_gx = 0 ;
		w->rate_x /= 14 ;
	}
	pl_char_move( w ) ;
}

static void pl24_sp9_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ) w->routine_3 ++ ;
	else pl_move_x( w ) ;
}

/* the grab, tried once */
static void pl24_sp9_3( PLAYER_WORK *w )
{
	if( pl_catch_ck( w, 40 ) == 1 && !w->timer0 ){
		pl_catch_em_set( w ) ;
		pl_catch_voice_set( w ) ;
		pl_char_set( w, 2, 38 ) ;
		w->routine_3 += 2 ;
	}
	else {
		PL24_LW( w )->rush_follow = 0 ;
		w->timer0 = 1 ;
		if( w->cg_end_flag < 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, 27 ) ;
		}
		else pl_char_move( w ) ;
	}
}

static void pl24_sp9_5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		pl_catch_set( w, 29 ) ;
		ef_slam_set( w, 160, -16 ) ;
		w->scroll_stop = 0 ;
		quake_set( 0 ) ;
	}
}

static void pl24_sp9_6( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		w->rl_flag ^= 1 ;
		w->rl_waza ^= 1 ;
	}
	if( w->cg_end_flag < 0 ){
		PL24_LW( w )->rush_follow = 0 ;
		pl_nml_set( w ) ;
	}
	else pl_char_move( w ) ;
}

/* the computer's: move 7 and its kick in one */
static void pl24_cpu_sp9( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl24_sp7_0,
		pl24_sp7_1,
		pl24_sp7_2,
		pl24_cpu_sp7_3,
		pl24_sp9_0,
		pl24_sp9_1,
		pl24_sp9_2,
		pl24_sp9_3,
		pl_sp_end,
		pl24_sp9_5,
		pl24_sp9_6,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

/*==============================================================*/
/*			Super combo 10: the grab, a leap with the			*/
/*			opponent and a fall onto it							*/
/*==============================================================*/
static void pl24_sp10( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl24_sp10_0,
		pl24_sp10_1,
		pl24_sp10_2,
		pl24_sp10_3,
		pl_sp_end,
		pl24_sp10_5,
		pl24_sp10_6,
		pl24_sp10_7,
		pl24_sp10_8,
		pl24_sp10_9,
		pl24_sp10_10,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl24_sp10_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 39 ) ;
}

static void pl24_sp10_1( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -16, 90 ) ;
	}
	pl_char_move( w ) ;
}

static void pl24_sp10_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

/* the grab: on to step 5 if it takes */
static void pl24_sp10_3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( pl_catch_ck( w, w->atck_level + 55 ) == 1 ){
			pl_catch_voice_set( w ) ;
			pl_catch_em_set( w ) ;
			w->routine_3 = 5 ;
			pl_char_set( w, 2, w->atck_level + 41 ) ;
		}
		else {
			w->routine_3 ++ ;
			pl_char_set( w, 2, 40 ) ;
		}
	}
	else pl_char_move( w ) ;
}

static void pl24_sp10_5( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_se_set( w, 61 ) ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0x20000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0x80000 ;
			w->rate_gy = -0x8000 ;
			break ;
		case 1 :
			w->rate_x = 0x20000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0x90000 ;
			w->rate_gy = -0x8000 ;
			break ;
		case 2 :
			w->rate_x = 0x20000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0xa0000 ;
			w->rate_gy = -0x8000 ;
			break ;
		}
		pl_spd_dir_set( w ) ;
		pl_char_set( w, 2, 29 ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_prm ){
			w->cg_prm = 0 ;
			ef_slam_set( w, -64, 0 ) ;
			pl_catch_hit_set( w, w->atck_level + 58 ) ;
			w->scroll_stop = 0 ;
			quake_set( 1 ) ;
		}
	}
}

static void pl24_sp10_6( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( w->rate_y <= 0 ) w->routine_3 ++ ;
	if( !w->cg_type ) pl_char_move( w ) ;
}

static void pl24_sp10_7( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->rate_x = 0x58000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x40000 ;
		w->rate_gy = -0x8000 ;
		pl_spd_dir_set( w ) ;
		pl_char_set( w, 2, 44 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl24_sp10_8( PLAYER_WORK *w )
{
	if( w->cg_type != 3 ) pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->xyz.y.w.h += 24 ;
		pl_char_set( w, 2, 45 ) ;
#ifndef CVS2_REV2
		ef_slam_set( w, 32, -10 ) ;
#endif
		w->scroll_stop = 0 ;
		quake_set( 1 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl24_sp10_9( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
#ifdef CVS2_REV2
		ef_slam_set( w, 32, 0 ) ;
#else
		ef_slam_set( w, 0, -10 ) ;
#endif
		w->scroll_stop = 0 ;
		quake_set( 1 ) ;
	}
}

static void pl24_sp10_10( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		pl_catch_set( w, w->atck_level + 55 ) ;
		w->cg_type = 0 ;
	}
	pl_sp_end( w ) ;
}

/*==============================================================*/
/*			Super combo 12: a walk in, and three charges		*/
/*==============================================================*/
static void pl24_sp12( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl24_sp12_0,
		pl24_sp12_1,
		pl24_sp12_2,
		pl24_sp12_3,
		pl24_sp12_4,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl24_sp12_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 46 ) ;
}

static void pl24_sp12_1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -24, 122 ) ;
	}
	pl_char_move( w ) ;
}

static void pl24_sp12_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

static void pl24_sp12_3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_step_move( w ) ;
	if( w->cg_type == 9 ){
		w->routine_3 ++ ;
		PL24_LW( w )->charge_step = 0 ;
		w->cg_type = 0 ;
	}
}

/* the charges, by the level */
static void pl24_sp12_4( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl24_sp12_l,
		pl24_sp12_m,
		pl24_sp12_h,
	} ;

	tbl[w->atck_level]( w ) ;
}

static void pl24_sp12_l( PLAYER_WORK *w )
{
	switch( PL24_LW( w )->charge_step ){
	case 0 :
		PL24_LW( w )->charge_step ++ ;
		w->rate_x = 0x100000 ;
		w->rate_gx = -0x10000 ;
		w->rate_y = w->rate_gy = 0 ;
		break ;
	case 1 :
		if( w->cg_type ){
			PL24_LW( w )->charge_step ++ ;
			pl_se_set( w, 61 ) ;
			ef_follow_set( w, 16 ) ;
		}
		pl_char_move( w ) ;
		break ;
	case 2 :
		pl_move_dir( w ) ;
		if( w->rate_x < 0 ){
			PL24_LW( w )->charge_step ++ ;
			pl_char_set( w, 2, 49 ) ;
		}
		pl_char_move( w ) ;
		break ;
	case 3 :
		pl_sp_end( w ) ;
		break ;
	}
}

static void pl24_sp12_m( PLAYER_WORK *w )
{
	switch( PL24_LW( w )->charge_step ){
	case 0 :
		PL24_LW( w )->charge_step ++ ;
		w->rate_x = 0x100000 ;
		w->rate_gx = -0x10000 ;
		w->rate_y = w->rate_gy = 0 ;
		break ;
	case 1 :
		if( w->cg_type ){
			PL24_LW( w )->charge_step ++ ;
			pl_se_set( w, 61 ) ;
			ef_follow_set( w, 16 ) ;
		}
		pl_char_move( w ) ;
		break ;
	case 2 :
		pl_move_dir( w ) ;
		if( w->rate_x < 0 ){
			PL24_LW( w )->charge_step ++ ;
			pl_char_set( w, 2, 49 ) ;
		}
		pl_char_move( w ) ;
		break ;
	case 3 :
		pl_sp_end( w ) ;
		break ;
	}
}

static void pl24_sp12_h( PLAYER_WORK *w )
{
	switch( PL24_LW( w )->charge_step ){
	case 0 :
		PL24_LW( w )->charge_step ++ ;
		w->rate_x = 0x100000 ;
		w->rate_gx = -0x10000 ;
		w->rate_y = w->rate_gy = 0 ;
		break ;
	case 1 :
		if( w->cg_type ){
			PL24_LW( w )->charge_step ++ ;
			pl_se_set( w, 61 ) ;
			ef_follow_set( w, 16 ) ;
		}
		pl_char_move( w ) ;
		break ;
	case 2 :
		pl_move_dir( w ) ;
		if( w->rate_x < 0 ){
			PL24_LW( w )->charge_step ++ ;
			pl_char_set( w, 2, 49 ) ;
		}
		pl_char_move( w ) ;
		break ;
	case 3 :
		pl_sp_end( w ) ;
		break ;
	}
}

/*==============================================================*/
/*			The EX move											*/
/*==============================================================*/
static void pl24_ex( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl24_ex0,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl24_ex0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 54 ) ;
}

/****************************************************************/
/*			The throws: a slam, and a hold he strikes			*/
/****************************************************************/
void pl24_catch( PLAYER_WORK *w )
{
	static void ( *tbl0[] )( PLAYER_WORK *w ) = {
		pl24_catch0_0,
		pl24_catch0_1,
		pl_sp_end,
	} ;
	static void ( *tbl1[] )( PLAYER_WORK *w ) = {
		pl24_catch1_0,
		pl24_catch1_1,
		pl24_catch1_2,
		pl_sp_end,
	} ;

	if( !w->catch_pk ) tbl0[w->routine_3]( w ) ;
	else tbl1[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl24_catch0_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 50 ) ;
}

static void pl24_catch0_1( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		ef_slam_set( w, -40, -10 ) ;
		pl_catch_hit_set( w, 74 ) ;
		w->scroll_stop = 0 ;
		quake_set( 0 ) ;
	}
	if( w->cg_type ){
		w->routine_3 ++ ;
		pl_catch_set( w, 24 ) ;
		pl_char_set( w, 2, 51 ) ;
	}
	else pl_char_move( w ) ;
}

/* the hold: blows till the opponent breaks free or has no more strength */
static void pl24_catch1_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer = 120 ;
	w->timer0 = 0 ;
	w->timer1 = 0 ;
	pl_char_set( w, 2, 52 ) ;
	pl24_catch1_1( w ) ;
}

static void pl24_catch1_1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		ef_at_set( w, -55, 108 ) ;
		pl_se19_set( em ) ;
		if( !w->timer0 ){
			w->timer0 ++ ;
			pl_catch_hold_hit_set( w, 33 ) ;
		}
		else pl_catch_hold_hit_set( w, 34 ) ;
		if( em->vitality <= 0 || w->timer1 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, 53 ) ;
			return ;
		}
	}
	pl_catch_renda_move( w ) ;
	if( w->timer0 && pl_catch_escape_ck( w, em ) == 1 ) w->timer1 = 1 ;
	pl_char_move( w ) ;
}

static void pl24_catch1_2( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		ef_at_set( w, -55, 108 ) ;
		pl_se19_set( em ) ;
		pl_catch_set( w, 108 ) ;
	}
}

/* his commands cleared, all but the kicks held for the drop kick */
void pl24_com_clear( PLAYER_WORK *w )
{
	com_clear( &w->com_w[0] ) ;
	com_clear( &w->com_w[1] ) ;
	com_clear( &w->com_w[2] ) ;
	com_clear( &w->com_w[3] ) ;
	com_clear( &w->com_w[5] ) ;
	com_clear( &w->com_w[6] ) ;
	com_clear( &w->com_w[7] ) ;
	com_clear( &w->com_w[8] ) ;
	com_clear( &w->com_w[9] ) ;
	com_clear( &w->com_w[10] ) ;
	com_clear( &w->com_w[12] ) ;
	com_clear( &w->com_w[14] ) ;
}

/*NEXT*/
