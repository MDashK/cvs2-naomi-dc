/* Guile (character 03): his entrance, normal attacks, special moves and super combos, each a run of
   steps by routine_3 from the tables the shared player code calls. */
#include "player.h"

static void pl03_t3_0( PLAYER_WORK *w ) ;
static void pl03_t3_1( PLAYER_WORK *w ) ;
static void pl03_t3_2( PLAYER_WORK *w ) ;
static void pl03_t3_3( PLAYER_WORK *w ) ;
static void pl03_appear_0( PLAYER_WORK *w ) ;
static void pl03_appear_1( PLAYER_WORK *w ) ;
static void pl03_appear_2( PLAYER_WORK *w ) ;
static void pl03_appear25_0( PLAYER_WORK *w ) ;
static void pl03_appear25_1( PLAYER_WORK *w ) ;
static void pl03_atck_p0( PLAYER_WORK *w ) ;
static void pl03_atck_k0( PLAYER_WORK *w ) ;
static void pl03_atck_k2( PLAYER_WORK *w ) ;
static void pl03_atck_k3( PLAYER_WORK *w ) ;
static void pl03_atck_k5( PLAYER_WORK *w ) ;
static void pl03_atck_k6( PLAYER_WORK *w ) ;
static void pl03_atck_cp0( PLAYER_WORK *w ) ;
static void pl03_atck_ck0( PLAYER_WORK *w ) ;
int pl03_ex_ck( PLAYER_WORK *w ) ;
static int strike_ck( PLAYER_WORK *w ) ;
static int sa_k_ck( PLAYER_WORK *w ) ;
static int hurricane_ck( PLAYER_WORK *w ) ;
static int smr_ck( PLAYER_WORK *w ) ;
static int sonic_ck( PLAYER_WORK *w ) ;
static int chouhatsu_ck( PLAYER_WORK *w ) ;
static void pl03_smr( PLAYER_WORK *w ) ;
static void pl03_smr0( PLAYER_WORK *w ) ;
static void pl03_smr1( PLAYER_WORK *w ) ;
static void pl03_smr2( PLAYER_WORK *w ) ;
static void pl03_smr3( PLAYER_WORK *w ) ;
static void pl03_sonic( PLAYER_WORK *w ) ;
static void pl03_sonic0( PLAYER_WORK *w ) ;
static void pl03_sonic1( PLAYER_WORK *w ) ;
static void pl03_strike( PLAYER_WORK *w ) ;
static void pl03_strike0( PLAYER_WORK *w ) ;
static void pl03_strike1( PLAYER_WORK *w ) ;
static void pl03_strike2( PLAYER_WORK *w ) ;
static void pl03_strike3( PLAYER_WORK *w ) ;
static void pl03_strike4( PLAYER_WORK *w ) ;
static void pl03_strike5( PLAYER_WORK *w ) ;
static void pl03_strike6( PLAYER_WORK *w ) ;
static void pl03_strike7( PLAYER_WORK *w ) ;
static void pl03_strike8( PLAYER_WORK *w ) ;
static void pl03_strike9( PLAYER_WORK *w ) ;
static void pl03_strike_move( PLAYER_WORK *w ) ;
static void pl03_sa_k( PLAYER_WORK *w ) ;
static void pl03_sa_k0( PLAYER_WORK *w ) ;
static void pl03_sa_k1( PLAYER_WORK *w ) ;
static void pl03_sa_k2( PLAYER_WORK *w ) ;
static void pl03_sa_k3( PLAYER_WORK *w ) ;
static void pl03_sa_k4( PLAYER_WORK *w ) ;
static void pl03_chouhatsu( PLAYER_WORK *w ) ;
static void pl03_chouhatsu0( PLAYER_WORK *w ) ;
static void pl03_hurricane( PLAYER_WORK *w ) ;
static void pl03_hurricane0( PLAYER_WORK *w ) ;
static void pl03_hurricane1( PLAYER_WORK *w ) ;
static void pl03_hurricane2( PLAYER_WORK *w ) ;
static void pl03_hurricane3( PLAYER_WORK *w ) ;
static void pl03_hurricane4( PLAYER_WORK *w ) ;
static void pl03_ex( PLAYER_WORK *w ) ;
static void pl03_ex0( PLAYER_WORK *w ) ;
static void pl03_catch0( PLAYER_WORK *w ) ;
static void pl03_catch1( PLAYER_WORK *w ) ;
static void pl03_catch2( PLAYER_WORK *w ) ;
static void pl03_catch3( PLAYER_WORK *w ) ;
static void pl03_catch4( PLAYER_WORK *w ) ;
static void pl03_catch5( PLAYER_WORK *w ) ;
static void pl03_jcatch_set( PLAYER_WORK *w ) ;
static void pl03_jcatch0_1( PLAYER_WORK *w ) ;
static void pl03_jcatch0_2( PLAYER_WORK *w ) ;
static void pl03_jcatch1_1( PLAYER_WORK *w ) ;
static void pl03_jcatch1_2( PLAYER_WORK *w ) ;
static void pl03_jcatch1_3( PLAYER_WORK *w ) ;

/****************************************************************/
void pl03_ef_set( PLAYER_WORK *w )
{
	shl03_ef_init( w ) ;
}

/****************************************************************/
void pl03_t3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl03_t3_0,
		pl03_t3_1,
		pl03_t3_2,
		pl03_t3_3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl03_t3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl03_t3_1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl03_t3_2( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, w->win_no + 44 ) ;
}

static void pl03_t3_3( PLAYER_WORK *w )
{
	pl_act_end( w ) ;
}

/****************************************************************/
/*			The entrance, his own against character 25			*/
/****************************************************************/
void pl03_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl03_appear_0,
		pl03_appear_1,
		pl03_appear_2,
	} ;
	static void ( *tbl25[] )( PLAYER_WORK *w ) = {
		pl03_appear25_0,
		pl03_appear25_1,
	} ;
	PLAYER_WORK *em = w->em_w ;

	if( em->pl_type == PL_RUGAL && stage_no != 8 ) tbl25[w->routine_3]( w ) ;
	else tbl[w->routine_3]( w ) ;
}

static void pl03_appear_0( PLAYER_WORK *w )
{
	if( w->pl_index == Sys->winner ) pl_nml_set( w ) ;
	else {
		w->routine_3 ++ ;
		pl_char_set( w, 0, 36 ) ;
	}
}

static void pl03_appear_1( PLAYER_WORK *w )
{
	if( Sys->move_stop ) return ;
	w->routine_3 ++ ;
	switch( random() % 3 ){
	case 0 :
		pl_voice_set( w, 0 ) ;
		break ;
	case 1 :
		pl_voice_set( w, 1 ) ;
		break ;
	case 2 :
		pl_voice_set( w, 2 ) ;
		break ;
	}
	pl_char_move( w ) ;
}

static void pl03_appear_2( PLAYER_WORK *w )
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

static void pl03_appear25_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 80 ) ;
}

static void pl03_appear25_1( PLAYER_WORK *w )
{
	if( Sys->move_stop == 0 ){
		if( w->cg_end_flag < 0 ){
			w->routine_0 = PL_FIGHT ;
			w->routine_1 = 0 ;
			w->routine_2 = 0 ;
			w->routine_3 = 0 ;
			w->entrance_flag = 0 ;
			pl_char_set( w, 0, 0 ) ;
		}
		else {
			pl_char_move( w ) ;
			if( w->cg_type != 0 ){
				shl03_sonic_set( w, 2 ) ;
				w->cg_type = 0 ;
			}
		}
	}
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl03_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl03_atck_p0,
		pl_atck_wait,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl03_atck_k0,
		pl_atck_wait,
		pl03_atck_k2,
		pl03_atck_k3,
		pl_sp_end,
		pl03_atck_k5,
		pl03_atck_k6,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl03_atck_cp0,
		pl_atck_wait,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl03_atck_ck0,
		pl_atck_wait,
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

/* the punches, near and far, and forward with the heavy */
static void pl03_atck_p0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_dist < 32 ) no = 0 ;
		else no = 1 ;
		break ;
	case 1 :
		if( w->em_dist < 46 ) no = 2 ;
		else no = 3 ;
		break ;
	case 2 :
		if( w->atck_sw & KEY_FORWARD ) no = 30 ;
		else if( w->em_dist < 58 ) no = 4 ;
		else no = 5 ;
		break ;
	}
	pl_atck_set( w, no ) ;
}

/* the kicks, near and far, and with the stick forward or back: hops and a flip kick */
static void pl03_atck_k0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->atck_sw & ( KEY_FORWARD | KEY_BACK ) && !w->yoke_ng_flag ){
			w->routine_3 = 5 ;
			no = 33 ;
		}
		else if( w->em_dist < 48 ) no = 6 ;
		else no = 7 ;
		break ;
	case 1 :
		if( w->atck_sw & ( KEY_FORWARD | KEY_BACK ) ){
			w->routine_3 = 2 ;
			no = 31 ;
			ef_hop_set( w ) ;
			if( w->atck_sw & KEY_FORWARD ){
				w->rate_x = 0x30000 ;
				w->rate_gx = -0x1800 ;
			}
			else {
				w->rate_x = -0x30000 ;
				w->rate_gx = 0x1800 ;
			}
			pl_spd_dir_set( w ) ;
			pl_move_x( w ) ;
		}
		else if( w->em_dist < 46 ) no = 8 ;
		else no = 9 ;
		break ;
	case 2 :
		if( w->atck_sw & ( KEY_FORWARD | KEY_BACK ) && w->em_dist < 72 ){
			no = 32 ;
			ef_hop_set( w ) ;
		}
		else if( w->em_dist < 54 ) no = 10 ;
		else {
			w->routine_3 = 3 ;
			w->jump_flag = 1 ;
			ef_hop_set( w ) ;
			w->rate_x = 0x60000 ;
			w->rate_gx = -0x1000 ;
			w->rate_y = 0x20000 ;
			w->rate_gy = -0x9c00 ;
			pl_spd_dir_set( w ) ;
			pl_move_x( w ) ;
			no = 11 ;
		}
		break ;
	}
	pl_atck_set( w, no ) ;
}

static void pl03_atck_k2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		if( w->cg_type == 0 ) pl_move_x( w ) ;
		pl_char_move( w ) ;
	}
}

static void pl03_atck_k3( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( w->rate_y < 0 && pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
}

static void pl03_atck_k5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = 0x40000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x30000 ;
		w->rate_gy = -0x8000 ;
		pl_spd_dir_set( w ) ;
	}
}

static void pl03_atck_k6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move( w ) ;
	if( w->rate_y < 0 && pl_land_ck( w ) == 1 ){
		w->routine_3 = 4 ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 3, 34 ) ;
	}
}

static void pl03_atck_cp0( PLAYER_WORK *w )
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

static void pl03_atck_ck0( PLAYER_WORK *w )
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

/****************************************************************/
/*			The jumping attacks									*/
/****************************************************************/
void pl03_jatck( PLAYER_WORK *w )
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

/****************************************************************/
/*			The commands										*/
/****************************************************************/
void pl03_com_ck( PLAYER_WORK *w )
{
	if( strike_ck( w ) ) return ;
	if( sa_k_ck( w ) ) return ;
	if( hurricane_ck( w ) ) return ;
	if( smr_ck( w ) ) return ;
	if( sonic_ck( w ) ) return ;
	if( chouhatsu_ck( w ) ) return ;
	if( pl03_ex_ck( w ) ) return ;
}

/****************************************************************/
/*			Whether the special move can be cancelled			*/
/****************************************************************/
int pl03_cancel_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 2 :
	case 3 :
		if( !w->jump_flag ) return pl_gauge_cancel_ck( w ) ;
		break ;
	case 4 :
		w->atck_flag = 0 ;
	case 0 :
		if( !w->jump_flag ) return 1 ;
		break ;
	case 1 :
		if( w->jump_flag == 0 && !w->shot_out_cnt ) return 1 ;
		else break ;
	case 5 :
		if( w->jump_flag == 0 && w->shot_out_cnt == 0 ) return pl_gauge3_cancel_ck( w ) ;
		break ;
	}
	return 0 ;
}

int pl03_ex_ck( PLAYER_WORK *w )
{
	if( w->gc_attack_ok == 1 && com_6mpmk( w ) == 1 && pl_ex_ok_ck( w ) == 1 ){
		w->pl_sp_kind = 6 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 1 ;
		pl_ex_set( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Somersault Strike: it starts the move but lets the other checks run on */
static int strike_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( com_tame1318k( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_k( w, cw ) ;
	}
	return 0 ;
}

/* the kicks' super combo */
static int sa_k_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( com_tame4646k( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Sonic Hurricane, level 3 only */
static int hurricane_ck( PLAYER_WORK *w )
{
	if( com_tame4646p( w, &w->com_w[5] ) == 1 && !w->shot_out_cnt && pl_gauge3_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 2 ;
		pl_sa3_start( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Somersault Kick */
static int smr_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( com_tame28k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Sonic Boom */
static int sonic_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( com_tame46p( w, cw ) == 1 && !w->shot_out_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the taunt */
static int chouhatsu_ck( PLAYER_WORK *w )
{
	if( com_start( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->atck_flag = 0 ;
		w->rl_flag = w->rl_waza ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl03_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl03_smr,
		pl03_sonic,
		pl03_strike,
		pl03_sa_k,
		pl03_chouhatsu,
		pl03_hurricane,
		pl03_ex,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/* the Somersault Kick */
static void pl03_smr( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl03_smr0,
		pl03_smr1,
		pl03_smr2,
		pl03_smr3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl03_smr0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level * 2 + 11 ) ;
}

static void pl03_smr1( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_hop_set( w ) ;
		switch( w->atck_level ){
		case 0 :
			w->rate_y = 0x80000 ;
			break ;
		case 1 :
			w->rate_y = 0x90000 ;
			break ;
		case 2 :
			w->rate_y = 0xa0000 ;
			break ;
		}
		w->rate_x = 0x18000 ;
		w->rate_gx = 0 ;
		w->rate_gy = -0x6000 ;
		pl_spd_dir_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl03_smr2( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, w->atck_level * 2 + 12 ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl03_smr3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_crouch_set( w ) ;
	pl_char_move( w ) ;
}

/* the Sonic Boom */
static void pl03_sonic( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl03_sonic0,
		pl03_sonic1,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl03_sonic0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->yoke_flag = 1 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 8 ) ;
}

static void pl03_sonic1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		shl03_sonic_set( w, 0 ) ;
	}
}

/* the Somersault Strike: a run of somersaults, two at the heavy level */
static void pl03_strike( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl03_strike0,
		pl03_strike1,
		pl03_strike2,
		pl03_strike3,
		pl03_strike4,
		pl03_strike5,
		pl03_strike6,
		pl03_strike7,
		pl03_strike8,
		pl03_strike9,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl03_strike0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 23 ) ;
}

static void pl03_strike1( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -10, 101 ) ;
	}
	pl_char_move( w ) ;
}

static void pl03_strike2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm >= 0 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

static void pl03_strike3( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		if( w->atck_level != 2 ) w->routine_3 = 6 ;
		w->rate_x = 0x30000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x50000 ;
		w->rate_gy = -0x8000 ;
		pl_spd_dir_set( w ) ;
		pl_move_x( w ) ;
		w->jump_flag = 1 ;
	}
	pl_char_move( w ) ;
}

static void pl03_strike4( PLAYER_WORK *w )
{
	pl_move_x( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 26 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl03_strike5( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->rate_x = 0x30000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x50000 ;
		w->rate_gy = -0x8000 ;
		pl_spd_dir_set( w ) ;
		pl_move_x( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl03_strike6( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( w->rate_y < 0 && pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, w->atck_level + 27 ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		return ;
	}
	pl_char_move( w ) ;
}

static void pl03_strike7( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0x18000 ;
			break ;
		case 1 :
			w->rate_x = 0x20000 ;
			break ;
		case 2 :
			w->rate_x = 0x28000 ;
			break ;
		}
		w->rate_gx = 0 ;
		w->rate_y = 0x80000 ;
		w->rate_gy = -0x6000 ;
		pl_spd_dir_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl03_strike8( PLAYER_WORK *w )
{
	pl03_strike_move( w ) ;
	pl_move_y( w ) ;
	if( w->rate_y < 0 && pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, w->atck_level + 30 ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		return ;
	}
	pl_char_move( w ) ;
}

static void pl03_strike9( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_crouch_set( w ) ;
	pl_char_move( w ) ;
}

/* the last somersault's move in x, slowing it while it rises */
static void pl03_strike_move( PLAYER_WORK *w )
{
	if( w->rate_y > 0 ) w->rate_gy = -0x8000 ;
	pl_move_x( w ) ;
}

/* the kicks' super combo: a rush forward */
static void pl03_sa_k( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl03_sa_k0,
		pl03_sa_k1,
		pl03_sa_k2,
		pl03_sa_k3,
		pl03_sa_k4,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl03_sa_k0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 37 ) ;
}

static void pl03_sa_k1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -6, 91 ) ;
	}
	pl_char_move( w ) ;
}

static void pl03_sa_k2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
		if( w->rl_flag != 0 ) w->rate_x = 0x30000 ;
		else w->rate_x = -0x30000 ;
		w->rate_y = 0 ;
		w->rate_gx = 0 ;
		w->rate_gy = 0 ;
		ef_follow_set( w, 16 ) ;
	}
}

static void pl03_sa_k3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		pl_char_move( w ) ;
		pl_jump_move( w ) ;
	}
}

static void pl03_sa_k4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
}

/* the taunt */
static void pl03_chouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl03_chouhatsu0,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl03_chouhatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
	pl_chouhatsu_set( w ) ;
	if( ( random() & 1 ) == 0 ) pl_sound_set( w, 16 ) ;
	else pl_sound_set( w, 17 ) ;
	pl_char_set( w, 2, 17 ) ;
}

/* the Sonic Hurricane */
static void pl03_hurricane( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl03_hurricane0,
		pl03_hurricane1,
		pl03_hurricane2,
		pl03_hurricane3,
		pl03_hurricane4,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl03_hurricane0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->yoke_flag = 1 ;
	w->atck_level = 2 ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 20 ) ;
}

static void pl03_hurricane1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -12, 61 ) ;
	}
	pl_char_move( w ) ;
}

static void pl03_hurricane2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
		ef_follow_set( w, 16 ) ;
	}
}

static void pl03_hurricane3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		shl03_sonic_set( w, 1 ) ;
	}
}

/* on until the shot has gone */
static void pl03_hurricane4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->shot_w ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 40 ) ;
	}
}

/* the move with the medium punch and kick */
static void pl03_ex( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl03_ex0,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl03_ex0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 33 ) ;
}

/****************************************************************/
/*			The throws: on the ground forward or back, and two	*/
/*			in the air											*/
/****************************************************************/
void pl03_catch( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl03_catch0,
		pl03_catch1,
		pl03_catch2,
		pl03_catch3,
		pl03_catch4,
		pl03_catch5,
		pl_sp_end,
	} ;
	static void ( *jtbl0[] )( PLAYER_WORK *w ) = {
		pl03_jcatch_set,
		pl03_jcatch0_1,
		pl03_jcatch0_2,
	} ;
	static void ( *jtbl1[] )( PLAYER_WORK *w ) = {
		pl03_jcatch_set,
		pl03_jcatch1_1,
		pl03_jcatch1_2,
		pl03_jcatch1_3,
		pl_sp_end,
	} ;

	if( w->atck_type ){
		if( !w->catch_pk ) jtbl0[w->routine_3]( w ) ;
		else jtbl1[w->routine_3]( w ) ;
	}
	else tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl03_catch0( PLAYER_WORK *w )
{
	if( !w->catch_pk ){
		w->routine_3 = 2 ;
		pl_char_set( w, 2, 0 ) ;
		w->rl_flag ^= 1 ;
	}
	else if( w->catch_pk == 1 ){
		w->routine_3 = 4 ;
		pl_char_set( w, 2, 1 ) ;
	}
}

static void pl03_catch1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else pl_char_move( w ) ;
}

static void pl03_catch2( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		pl_catch_set( w, 80 ) ;
	}
	pl_char_move( w ) ;
}

static void pl03_catch3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->rl_flag ^= 1 ;
		pl_nml_set( w ) ;
	}
	else pl_char_move( w ) ;
}

/* the slam: the screen shakes */
static void pl03_catch4( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		pl_catch_hit_set( w, 82 ) ;
		w->scroll_stop = 0 ;
		quake_set( 0 ) ;
		ef_slam_set( w, -112, 0 ) ;
	}
	pl_char_move( w ) ;
}

static void pl03_catch5( PLAYER_WORK *w )
{
	if( w->cg_type < 0 ){
		w->routine_3 ++ ;
		pl_catch_set( w, 81 ) ;
	}
	pl_char_move( w ) ;
}

/* in the air, turned to face the middle of the screen */
static void pl03_jcatch_set( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( !w->catch_pk ) pl_char_set( w, 2, 2 ) ;
	else pl_char_set( w, 2, 3 ) ;
	if( w->cpu_flag ){
		if( w->rl_flag ){
			if( w->xyz.x.w.h > scr_work.center_x.w.h ) w->rl_flag = 0 ;
		}
		else if( w->xyz.x.w.h < scr_work.center_x.w.h ) w->rl_flag = 1 ;
	}
	else if( w->rl_sw.now & KEY_BACK ) w->rl_flag ^= 1 ;
	pl_char_move( w ) ;
}

static void pl03_jcatch0_1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		pl_catch_set( w, 83 ) ;
	}
	pl_char_move( w ) ;
}

static void pl03_jcatch0_2( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		pl_floor_set( w ) ;
		pl_land_se_set( w ) ;
		pl_crouch_set( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl03_jcatch1_1( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->rate_gx = 0 ;
		w->rate_x = 0 ;
		w->rate_y = 0 ;
	}
	pl_char_move( w ) ;
}

/* down together onto the floor */
static void pl03_jcatch1_2( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	if( w->rate_y < 0 && pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_catch_hit_set( w, 86 ) ;
		pl_catch_hit_set( w, 85 ) ;
		pl_char_set( w, 2, 4 ) ;
		ef_at_set( w, -21, 72 ) ;
		ef_slam_set( w, 0, 0 ) ;
		return ;
	}
	pl_char_move( w ) ;
}

static void pl03_jcatch1_3( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		pl_catch_set( w, 84 ) ;
	}
	pl_char_move( w ) ;
}
