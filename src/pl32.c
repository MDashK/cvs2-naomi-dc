/* Balrog (character 32): his win pose, entrance, normal attacks, special moves, super combos and
   throw, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl32_def.h"

static void pl32_t3_0( PLAYER_WORK *w ) ;
static void pl32_t3_1( PLAYER_WORK *w ) ;
static void pl32_t3_2( PLAYER_WORK *w ) ;
static void pl32_t3_3( PLAYER_WORK *w ) ;
static void pl32_appear_0( PLAYER_WORK *w ) ;
static void pl32_appear_1( PLAYER_WORK *w ) ;
static void pl32_atck_p0( PLAYER_WORK *w ) ;
static void pl32_atck_k0( PLAYER_WORK *w ) ;
static void pl32_atck_cp0( PLAYER_WORK *w ) ;
static void pl32_atck_ck0( PLAYER_WORK *w ) ;
static void pl32_jatck_press( PLAYER_WORK *w ) ;
int pl32_ex_ck( PLAYER_WORK *w ) ;
static int gigaton_ck( PLAYER_WORK *w ) ;
static int buffalo_ck( PLAYER_WORK *w ) ;
static int straight_ck( PLAYER_WORK *w ) ;
static int upper_ck( PLAYER_WORK *w ) ;
static int gstraight_ck( PLAYER_WORK *w ) ;
static int gupper_ck( PLAYER_WORK *w ) ;
static int headbutt_ck( PLAYER_WORK *w ) ;
static int turn_lmp_ck( PLAYER_WORK *w ) ;
static int turn_lhp_ck( PLAYER_WORK *w ) ;
static int turn_mhp_ck( PLAYER_WORK *w ) ;
static int turn_lmk_ck( PLAYER_WORK *w ) ;
static int turn_lhk_ck( PLAYER_WORK *w ) ;
static int turn_mhk_ck( PLAYER_WORK *w ) ;
static int chouhatsu_ck( PLAYER_WORK *w ) ;
static void pl32_dash( PLAYER_WORK *w ) ;
static void pl32_dash0( PLAYER_WORK *w ) ;
static void pl32_dash1( PLAYER_WORK *w ) ;
static void pl32_dash2( PLAYER_WORK *w ) ;
static void pl32_dash3( PLAYER_WORK *w ) ;
static void pl32_headbutt( PLAYER_WORK *w ) ;
static void pl32_headbutt0( PLAYER_WORK *w ) ;
static void pl32_headbutt1( PLAYER_WORK *w ) ;
static void pl32_headbutt2( PLAYER_WORK *w ) ;
static void pl32_headbutt3( PLAYER_WORK *w ) ;
static void pl32_turn( PLAYER_WORK *w ) ;
static void pl32_turn0( PLAYER_WORK *w ) ;
static void pl32_turn1( PLAYER_WORK *w ) ;
static void pl32_turn2( PLAYER_WORK *w ) ;
static void pl32_chouhatsu( PLAYER_WORK *w ) ;
static void pl32_chouhatsu0( PLAYER_WORK *w ) ;
static void pl32_chouhatsu1( PLAYER_WORK *w ) ;
static void pl32_chouhatsu2( PLAYER_WORK *w ) ;
static void pl32_chouhatsu3( PLAYER_WORK *w ) ;
static void pl32_gigaton( PLAYER_WORK *w ) ;
static void pl32_gigaton0( PLAYER_WORK *w ) ;
static void pl32_gigaton1( PLAYER_WORK *w ) ;
static void pl32_gigaton2( PLAYER_WORK *w ) ;
static void pl32_gigaton3( PLAYER_WORK *w ) ;
static void pl32_gigaton4( PLAYER_WORK *w ) ;
static void pl32_buffalo( PLAYER_WORK *w ) ;
static void pl32_buffalo0( PLAYER_WORK *w ) ;
static void pl32_buffalo1( PLAYER_WORK *w ) ;
static void pl32_buffalo2( PLAYER_WORK *w ) ;
static void pl32_buffalo3( PLAYER_WORK *w ) ;
static void pl32_buffalo4( PLAYER_WORK *w ) ;
static void pl32_buffalo5( PLAYER_WORK *w ) ;
static void pl32_move_x_dir( PLAYER_WORK *w ) ;
static void pl32_dummy( PLAYER_WORK *w ) ;
static void pl32_ex( PLAYER_WORK *w ) ;
static void pl32_ex0( PLAYER_WORK *w ) ;
static void pl32_ex1( PLAYER_WORK *w ) ;
static void pl32_ex2( PLAYER_WORK *w ) ;
static void pl32_ex3( PLAYER_WORK *w ) ;
static void pl32_catch0_0( PLAYER_WORK *w ) ;
static void pl32_catch0_1( PLAYER_WORK *w ) ;
static void pl32_catch0_2( PLAYER_WORK *w ) ;
static void pl32_catch0_3( PLAYER_WORK *w ) ;
static void pl32_catch0_4( PLAYER_WORK *w ) ;
static void pl32_catch1_0( PLAYER_WORK *w ) ;
static void pl32_catch1_1( PLAYER_WORK *w ) ;

/****************************************************************/
/*			His effects											*/
/****************************************************************/
void pl32_ef_set( PLAYER_WORK *w )
{
}

/****************************************************************/
/*			The win pose										*/
/****************************************************************/
void pl32_t3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl32_t3_0,
		pl32_t3_1,
		pl32_t3_2,
		pl32_t3_3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl32_t3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl32_t3_1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by win_no */
static void pl32_t3_2( PLAYER_WORK *w )
{
	static Uint8 win_tbl[] = {
		0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3,
	} ;

	w->routine_3 ++ ;
	w->timer0 = 30 ;
	pl_char_set( w, 0, win_tbl[w->win_no] + 44 ) ;
}

/* two effects at the pose's mark; the end 30 frames after it */
static void pl32_t3_3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( w->timer0 ){
			if( -- w->timer0 == 0 ) pl_win_end( w ) ;
		}
	}
	else if( w->cg_type == 9 ){
		w->cg_type = 0 ;
		shl32_ef_set( w, 0, 0 ) ;
		shl32_ef_set( w, 1, 0 ) ;
	}
	pl_char_move( w ) ;
}

/****************************************************************/
/*			The entrance										*/
/****************************************************************/
void pl32_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl32_appear_0,
		pl32_appear_1,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl32_appear_0( PLAYER_WORK *w )
{
	if( !Sys->move_stop ){
		if( w->pl_index == Sys->winner ){
			pl_nml_set( w ) ;
			return ;
		}
		w->routine_3 ++ ;
		pl_char_set( w, 0, 36 ) ;
	}
}

static void pl32_appear_1( PLAYER_WORK *w )
{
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

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl32_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl32_atck_p0,
		pl_atck_wait,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl32_atck_k0,
		pl_atck_wait,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl32_atck_cp0,
		pl_atck_wait,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl32_atck_ck0,
		pl_atck_wait,
	} ;
	static void ( *j_tbl[] )( PLAYER_WORK *w ) = {
		pl32_jatck_press,
	} ;

	if( w->atck_type == 0 ){
		w->stand_flag = 0 ;
		if( !w->atck_pk ) p_tbl[w->routine_3]( w ) ;
		else k_tbl[w->routine_3]( w ) ;
	}
	else if( w->atck_type == 1 ){
		w->stand_flag = 1 ;
		if( !w->atck_pk ) cp_tbl[w->routine_3]( w ) ;
		else ck_tbl[w->routine_3]( w ) ;
	}
	else j_tbl[w->routine_3]( w ) ;
}

/* the punches, near and far */
static void pl32_atck_p0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_dist < 32 ) no = 0 ;
		else no = 1 ;
		break ;
	case 1 :
		if( w->em_dist < 48 ) no = 2 ;
		else no = 3 ;
		break ;
	case 2 :
		if( w->em_dist < 58 ) no = 4 ;
		else no = 5 ;
		break ;
	}
	pl_atck_set( w, no ) ;
}

/* the kicks, near and far */
static void pl32_atck_k0( PLAYER_WORK *w )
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
		if( w->em_dist < 52 ) no = 10 ;
		else no = 11 ;
		break ;
	}
	pl_atck_set( w, no ) ;
}

static void pl32_atck_cp0( PLAYER_WORK *w )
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

static void pl32_atck_ck0( PLAYER_WORK *w )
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
		pl_atck_set( w, 17 ) ;
		break ;
	}
}

/* the jumping attacks; the heavy punch straight up is a normal attack of its own */
void pl32_jatck( PLAYER_WORK *w )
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
				w->atck_type = 2 ;
				w->routine_0 = 1 ;
				w->routine_1 = 0 ;
				w->routine_2 = 5 ;
				w->routine_3 = 0 ;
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
				pl_atck_set( w, 28 ) ;
				break ;
			case 2 :
				pl_atck_set( w, 29 ) ;
				break ;
			}
		}
	}
}

/* the heavy punch straight up: the stick steers him */
static void pl32_jatck_press( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		if( w->atck_sw & KEY_FORWARD ){
			switch( w->sjump_flag ){
			case -1 :
				w->rate_x = -0x10000 ;
				break ;
			case 0 :
				w->rate_x = -0x18000 ;
				break ;
			case 1 :
				w->rate_x = -0x28000 ;
				break ;
			}
			if( w->rl_flag ) w->rate_x = -w->rate_x ;
		}
		else if( w->atck_sw & KEY_BACK ){
			switch( w->sjump_flag ){
			case -1 :
				w->rate_x = 0x10000 ;
				break ;
			case 0 :
				w->rate_x = 0x18000 ;
				break ;
			case 1 :
				w->rate_x = 0x28000 ;
				break ;
			}
			if( w->rl_flag ) w->rate_x = -w->rate_x ;
		}
		else w->rate_x = 0 ;
	}
	else w->rate_x = 0 ;
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		pl_land_set( w ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
}

/****************************************************************/
/*			The commands										*/
/****************************************************************/
void pl32_com_ck( PLAYER_WORK *w )
{
	if( gigaton_ck( w ) ) return ;
	if( buffalo_ck( w ) ) return ;
	if( straight_ck( w ) ) return ;
	if( upper_ck( w ) ) return ;
	if( gstraight_ck( w ) ) return ;
	if( gupper_ck( w ) ) return ;
	if( headbutt_ck( w ) ) return ;
	if( turn_lmp_ck( w ) ) return ;
	if( turn_lhp_ck( w ) ) return ;
	if( turn_mhp_ck( w ) ) return ;
	if( turn_lmk_ck( w ) ) return ;
	if( turn_lhk_ck( w ) ) return ;
	if( turn_mhk_ck( w ) ) return ;
	if( chouhatsu_ck( w ) ) return ;
	if( pl32_ex_ck( w ) ) return ;
}

/* the EX move */
int pl32_ex_ck( PLAYER_WORK *w )
{
	if( w->gc_attack_ok == 1 && com_6mpmk( w ) == 1 && pl_ex_ok_ck( w ) == 1 ){
		w->pl_sp_kind = 12 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 1 ;
		pl_ex_set( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Gigaton Blow: back held, forward, back, forward and a kick, level 3 only */
static int gigaton_ck( PLAYER_WORK *w )
{
	if( com_tame4646k( w, &w->com_w[7] ) == 1 && pl_gauge3_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 2 ;
		pl_sa3_start( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Crazy Buffalo: back held, forward, back, forward and a punch */
static int buffalo_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[8] ;

	if( com_tame4646p( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Dash Straight: back held, then forward and a punch */
static int straight_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( com_tame46p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Dash Upper: back held, then forward and a kick */
static int upper_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( com_tame46k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Dash Ground Straight: back held, then down-forward and a punch */
static int gstraight_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( com_tame43p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Dash Ground Upper: back held, then down-forward and a kick */
static int gupper_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( com_tame43k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Buffalo Headbutt: down held, then up and a punch */
static int headbutt_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( com_tame28p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Turn Punch: two buttons held and let go, its level by the time held */
static int turn_lmp_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;
	int lv ;

	lv = com_hold_lmp( w, cw ) ;
	if( lv && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = lv - 1 ;
		com_clear( cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int turn_lhp_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[9] ;
	int lv ;

	lv = com_hold_lhp( w, cw ) ;
	if( lv && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 9 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = lv - 1 ;
		com_clear( cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int turn_mhp_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[10] ;
	int lv ;

	lv = com_hold_mhp( w, cw ) ;
	if( lv && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 10 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = lv - 1 ;
		com_clear( cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int turn_lmk_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[11] ;
	int lv ;

	lv = com_hold_lmk( w, cw ) ;
	if( lv && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 11 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = lv - 1 ;
		com_clear( cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* this one's command is in com_w[13], but it sets move 14 as the next does */
static int turn_lhk_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[13] ;
	int lv ;

	lv = com_hold_lhk( w, cw ) ;
	if( lv && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 14 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = lv - 1 ;
		com_clear( cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int turn_mhk_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[14] ;
	int lv ;

	lv = com_hold_mhk( w, cw ) ;
	if( lv && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 14 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = lv - 1 ;
		com_clear( cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the taunt */
static int chouhatsu_ck( PLAYER_WORK *w )
{
	if( com_start( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->atck_flag = 0 ;
		w->rl_flag = w->rl_waza ;
		return 1 ;
	}
	return 0 ;
}

/* which moves a normal attack can be cancelled into */
int pl32_cancel_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 7 :
		return pl_gauge3_cancel_ck( w ) ;
		break ;
	case 8 :
		return pl_gauge_cancel_ck( w ) ;
		break ;
	case 6 :
		w->atck_flag = 0 ;
	case 0 :
	case 1 :
	case 2 :
	case 3 :
	case 4 :
	case 5 :
	case 9 :
	case 10 :
	case 11 :
		return 1 ;
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl32_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl32_dash,
		pl32_dash,
		pl32_dash,
		pl32_dash,
		pl32_headbutt,
		pl32_turn,
		pl32_chouhatsu,
		pl32_gigaton,
		pl32_buffalo,
		pl32_turn,
		pl32_turn,
		pl32_turn,
		pl32_ex,
		pl32_turn,
		pl32_turn,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/* the computer's are the same */
void pl32_cpu_sp_atck( PLAYER_WORK *w )
{
	pl32_sp_atck( w ) ;
}

/****************************************************************/
/*			The dashes: Straight, Upper and the Ground ones		*/
/****************************************************************/
static void pl32_dash( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl32_dash0,
		pl32_dash1,
		pl32_dash2,
		pl32_dash3,
	} ;

	tbl[w->routine_3]( w ) ;
}

/* the distance by the strength, the blow by the move */
static void pl32_dash0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->low_atck_flag = 1 ;
	switch( w->atck_level ){
	case 0 :
		w->rate_y = 0x400000 ;
		break ;
	case 1 :
		w->rate_y = 0x800000 ;
		break ;
	case 2 :
		w->rate_y = 0xc00000 ;
		break ;
	}
	pl_atck_gauge_add( w, 4 ) ;
	w->rate_gy = 64 ;
	w->rate_x = 0x80000 ;
	w->rate_gx = 0 ;
	w->timer0 = 255 ;
	if( w->pl_sp_kind >= 2 ) w->stand_flag = 1 ;
	else w->stand_flag = 0 ;
	w->rate_x = 0x80000 ;
	switch( w->pl_sp_kind ){
	case 0 :
		pl_char_set( w, 2, w->atck_level + 11 ) ;
		break ;
	case 1 :
		pl_char_set( w, 2, w->atck_level + 14 ) ;
		break ;
	case 2 :
		pl_char_set( w, 2, w->atck_level + 17 ) ;
		break ;
	case 3 :
		pl_char_set( w, 2, w->atck_level + 20 ) ;
		break ;
	}
	pl_se_set( w, 61 ) ;
	ef_follow_set( w, 16 ) ;
}

/* the run in: it ends at its distance, near the opponent or at a wall */
static void pl32_dash1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	Sint8 end = 0 ;
	Sint16 len ;

	w->rate_y -= w->rate_x ;
	if( w->rate_y < 0 || w->push_flag ) end = 1 ;
	else {
		len = w->xyz.x.w.h - em->xyz.x.w.h ;
		if( len < 0 ) len = -len ;
		if( w->rate_gy > len ) end = 1 ;
		else if( w->kabe_flag & ( 1 << w->rl_flag ) ) end = 1 ;
		else {
			pl32_dummy( w ) ;
			pl32_move_x_dir( w ) ;
			if( !w->cg_type ) pl_char_move( w ) ;
		}
	}
	if( end ){
		w->routine_3 ++ ;
		w->cg_ctr = 1 ;
		w->rate_gx = -0xa000 ;
		pl_char_move( w ) ;
	}
}

static void pl32_dash2( PLAYER_WORK *w )
{
	pl32_move_x_dir( w ) ;
	if( w->rate_x < 0 ){
		w->routine_3 ++ ;
		pl_se_set( w, 54 ) ;
	}
	pl_char_move( w ) ;
}

/* the low ones end crouching */
static void pl32_dash3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( w->pl_sp_kind >= 2 ) pl_crouch_set( w ) ;
		else pl_nml_set( w ) ;
	}
	else pl_char_move( w ) ;
}

/****************************************************************/
/*			The Buffalo Headbutt								*/
/****************************************************************/
static void pl32_headbutt( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl32_headbutt0,
		pl32_headbutt1,
		pl32_headbutt2,
		pl32_headbutt3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl32_headbutt0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->low_atck_flag = 1 ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x68000 ;
		w->rate_gx = -0x5800 ;
		break ;
	case 1 :
		w->rate_x = 0x88000 ;
		w->rate_gx = -0x2800 ;
		break ;
	case 2 :
		w->rate_x = 0xa8000 ;
		w->rate_gx = 0 ;
		break ;
	}
	w->rate_y = 0xc0000 ;
	w->rate_gy = -0x12000 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 34 ) ;
}

static void pl32_headbutt1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_se_set( w, 61 ) ;
		pl_sound_set( w, 38 ) ;
		ef_hop_set( w ) ;
	}
}

/* up, then a fall straight down */
static void pl32_headbutt2( PLAYER_WORK *w )
{
	pl_move_dir( w ) ;
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		w->rate_gx = 0 ;
		w->rate_x = 0 ;
		w->rate_y = 0 ;
		w->rate_gy = -0x7000 ;
	}
	if( !w->cg_type ) pl_char_move( w ) ;
}

static void pl32_headbutt3( PLAYER_WORK *w )
{
	pl_move_dir( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
	if( !w->cg_type ) pl_char_move( w ) ;
}

/****************************************************************/
/*			The Turn Punch										*/
/****************************************************************/
static void pl32_turn( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl32_turn0,
		pl32_turn1,
		pl32_turn2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl32_turn0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL32_LW( w )->punch_cnt = w->atck_level ;
	w->timer0 = 24 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 23 ) ;
}

/* the step in, faster by the level */
static void pl32_turn1( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[] = {
		0x70000, 0x80000, 0x90000, 0xa0000, 0xb0000,
		0xc0000, 0xd0000, 0xe0000, 0xf0000, 0x100000,
	} ;

	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->rate_x = spd_tbl[w->atck_level] ;
		w->rate_gx = -0x6000 ;
		pl_se_set( w, 61 ) ;
		ef_follow_set( w, 16 ) ;
	}
	pl_char_move( w ) ;
}

static void pl32_turn2( PLAYER_WORK *w )
{
	pl32_dummy( w ) ;
	pl32_move_x_dir( w ) ;
	if( w->rate_x < 0 ) w->routine_3 ++ ;
	if( !w->cg_type ) pl_char_move( w ) ;
}

/****************************************************************/
/*			The taunt											*/
/****************************************************************/
static void pl32_chouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl32_chouhatsu0,
		pl32_chouhatsu1,
		pl32_chouhatsu2,
		pl32_chouhatsu3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl32_chouhatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->stand_flag = 0 ;
	w->atck_flag = 0 ;
	pl_char_set( w, 2, 50 ) ;
	pl_chouhatsu_set( w ) ;
	if( random() & 1 ) pl_sound_set( w, 16 ) ;
	else pl_sound_set( w, 17 ) ;
}

static void pl32_chouhatsu1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 51 ) ;
	}
	pl_char_move( w ) ;
}

static void pl32_chouhatsu2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 52 ) ;
	}
	pl_char_move( w ) ;
}

static void pl32_chouhatsu3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 55 ) ;
	}
	pl_char_move( w ) ;
}

/****************************************************************/
/*			The Gigaton Blow									*/
/****************************************************************/
static void pl32_gigaton( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl32_gigaton0,
		pl32_gigaton1,
		pl32_gigaton2,
		pl32_gigaton3,
		pl32_gigaton4,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl32_gigaton0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->stand_flag = 0 ;
	w->sa_stop_flag = 0 ;
	w->timer0 = 255 ;
	w->atck_level = 2 ;
	pl_sa_freeze_set( w ) ;
	shl32_ef_set( w, 5, 0 ) ;
	shl32_ef_set( w, 6, 0 ) ;
	pl_char_set( w, 2, 49 ) ;
}

static void pl32_gigaton1( PLAYER_WORK *w )
{
	if( w->cg_type < 0 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 50, 68 ) ;
	}
	pl_char_move( w ) ;
}

static void pl32_gigaton2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type >= 0 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

/* the step in, with his shot */
static void pl32_gigaton3( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[] = {
		0xd0000, 0xe0000, 0xf0000,
	} ;

	if( !w->cg_type ){
		w->routine_3 ++ ;
		shl32_shot_set( w, 0 ) ;
		w->rate_x = spd_tbl[w->atck_level] ;
		w->rate_gx = -0x6000 ;
		pl_se_set( w, 61 ) ;
		pl_sound_set( w, 22 ) ;
		pl_sound_set( w, 41 ) ;
		ef_follow_set( w, 16 ) ;
	}
	pl_char_move( w ) ;
}

static void pl32_gigaton4( PLAYER_WORK *w )
{
	pl32_move_x_dir( w ) ;
	if( w->rate_x < 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/****************************************************************/
/*			The Crazy Buffalo									*/
/****************************************************************/
static void pl32_buffalo( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl32_buffalo0,
		pl32_buffalo1,
		pl32_buffalo2,
		pl32_buffalo3,
		pl32_buffalo4,
		pl32_buffalo5,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

/* a punch more for each level */
static void pl32_buffalo0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->stand_flag = 0 ;
	w->sa_stop_flag = 0 ;
	w->timer0 = 12 ;
	pl_sa_freeze_set( w ) ;
	PL32_LW( w )->punch_max = w->atck_level + 1 ;
	PL32_LW( w )->punch_cnt = w->atck_level + 1 ;
	pl_char_set( w, 2, 37 ) ;
}

static void pl32_buffalo1( PLAYER_WORK *w )
{
	if( w->cg_type < 0 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -21, 84 ) ;
	}
	pl_char_move( w ) ;
}

/* the first punch: an upper while a kick is held */
static void pl32_buffalo2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type >= 0 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
		w->rate_gy = 0x400000 ;
		w->rate_x = 0x80000 ;
		w->rate_gx = -0xa000 ;
		w->timer0 = 12 ;
		if( w->rl_sw.now & KEY_KICK ) pl_char_set( w, 2, w->atck_level + 43 ) ;
		else pl_char_set( w, 2, w->atck_level + 40 ) ;
		pl_sound_set( w, 39 ) ;
		ef_follow_set( w, 20 ) ;
	}
}

/* the punches after: each a straight or an upper, the last its own */
static void pl32_buffalo3( PLAYER_WORK *w )
{
	int no ;

	if( !w->cg_type ){
		if( w->rate_x ){
			pl32_dummy( w ) ;
			pl32_move_x_dir( w ) ;
			if( w->rate_x < 0 ) w->rate_x = 0 ;
		}
		if( w->cg_end_flag < 0 ){
			w->rate_x = 0x80000 ;
			w->rate_gx = -0xa000 ;
			w->timer0 = 12 ;
			if( !w->cpu_flag ){
				if( w->rl_sw.now & KEY_KICK ) no = 43 ;
				else no = 40 ;
			}
			else if( w->jump_flag ) no = 40 ;
			else no = 43 ;
			PL32_LW( w )->punch_cnt -- ;
			if( PL32_LW( w )->punch_cnt < 0 ){
				w->routine_3 ++ ;
				no = w->atck_level + 46 ;
			}
			pl_char_set( w, 2, no ) ;
			pl_se_set( w, 61 ) ;
		}
		else pl_char_move( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl32_buffalo4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ) w->routine_3 ++ ;
}

static void pl32_buffalo5( PLAYER_WORK *w )
{
	pl32_dummy( w ) ;
	pl32_move_x_dir( w ) ;
	if( w->rate_x < 0 ){
		w->routine_3 ++ ;
		pl_char_move( w ) ;
	}
	else if( !w->cg_type ) pl_char_move( w ) ;
}

/* pl_move_x_dir's own copy */
static void pl32_move_x_dir( PLAYER_WORK *w )
{
	if( w->rl_flag ) w->xyz.x.l += w->rate_x ;
	else w->xyz.x.l -= w->rate_x ;
	w->rate_x += w->rate_gx ;
}

/* does nothing; called before each of his steps forward */
static void pl32_dummy( PLAYER_WORK *w )
{
}

/****************************************************************/
/*			The EX move: a Buffalo Headbutt						*/
/****************************************************************/
static void pl32_ex( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl32_ex0,
		pl32_ex1,
		pl32_ex2,
		pl32_ex3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl32_ex0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->low_atck_flag = 1 ;
	w->rate_x = 0x68000 ;
	w->rate_gx = -0x5800 ;
	w->rate_y = 0xc0000 ;
	w->rate_gy = -0x12000 ;
	pl_char_set( w, 2, 7 ) ;
}

static void pl32_ex1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_se_set( w, 61 ) ;
		pl_sound_set( w, 38 ) ;
		ef_hop_set( w ) ;
	}
}

static void pl32_ex2( PLAYER_WORK *w )
{
	pl_move_dir( w ) ;
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		w->rate_gx = 0 ;
		w->rate_x = 0 ;
		w->rate_y = 0 ;
		w->rate_gy = -0x7000 ;
	}
	if( !w->cg_type ) pl_char_move( w ) ;
}

static void pl32_ex3( PLAYER_WORK *w )
{
	pl_move_dir( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
	if( !w->cg_type ) pl_char_move( w ) ;
}

/****************************************************************/
/*			The throws											*/
/****************************************************************/
void pl32_catch( PLAYER_WORK *w )
{
	static void ( *tbl0[] )( PLAYER_WORK *w ) = {
		pl32_catch0_0,
		pl32_catch0_1,
		pl32_catch0_2,
		pl32_catch0_3,
		pl32_catch0_4,
		pl_sp_end,
	} ;
	static void ( *tbl1[] )( PLAYER_WORK *w ) = {
		pl32_catch1_0,
		pl32_catch1_1,
	} ;

	if( !w->catch_pk ) tbl0[w->routine_3]( w ) ;
	else tbl1[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

/* the throw forward: a blow at the mark; from step 2, held and punched */
static void pl32_catch0_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 1 ) ;
}

static void pl32_catch0_1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_type = 0 ;
		ef_at_set( w, -72, 56 ) ;
		pl_catch_set( w, 92 ) ;
		pl_se_set( w->em_w, 2 ) ;
	}
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else pl_char_move( w ) ;
}

static void pl32_catch0_2( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer = 180 ;
	w->timer0 = 0 ;
	pl_char_set( w, 2, 60 ) ;
	pl32_catch0_3( w ) ;
}

/* a punch at each mark, until the opponent is beaten or breaks free */
static void pl32_catch0_3( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		ef_at_set( w, -46, 70 ) ;
		if( w->timer0 == 0 ){
			w->timer0 ++ ;
			pl_catch_hit_set( w, 100 ) ;
		}
		else pl_catch_hit_set( w, 101 ) ;
		if( em->vitality < 0 ){
			w->routine_3 ++ ;
			pl_catch_set( w, 99 ) ;
			return ;
		}
	}
	pl_catch_renda_move( w ) ;
	if( w->timer0 != 0 && pl_catch_escape_ck( w, em ) == 1 ){
		w->routine_3 ++ ;
		pl_catch_set( w, 99 ) ;
		return ;
	}
	pl_char_move( w ) ;
}

static void pl32_catch0_4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
	}
}

/* the throw behind: turned round, and slammed down at the mark */
static void pl32_catch1_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = ( w->rl_flag + 1 ) & 1 ;
	w->rl_waza = ( w->rl_waza + 1 ) & 1 ;
	pl_char_set( w, 2, 5 ) ;
}

static void pl32_catch1_1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->cg_type ){
		w->cg_type = 0 ;
		pl_catch_set( w, 98 ) ;
		pl_se_set( em, 5 ) ;
#ifdef CVS2_REV2
		vib_req( w->pl_index, 3 ) ;
#endif
		ef_slam_set( em, 0, 0 ) ;
		w->scroll_stop = 0 ;
		quake_set( 0 ) ;
	}
	if( w->cg_end_flag < 0 ){
		w->rl_flag = w->rl_waza ;
		pl_nml_set( w ) ;
	}
	else pl_char_move( w ) ;
}

/* his commands cleared, all but the buttons held for the Turn Punch */
void pl32_com_clear( PLAYER_WORK *w )
{
	com_clear( &w->com_w[0] ) ;
	com_clear( &w->com_w[1] ) ;
	com_clear( &w->com_w[2] ) ;
	com_clear( &w->com_w[3] ) ;
	com_clear( &w->com_w[4] ) ;
	com_clear( &w->com_w[6] ) ;
	com_clear( &w->com_w[7] ) ;
	com_clear( &w->com_w[8] ) ;
}
