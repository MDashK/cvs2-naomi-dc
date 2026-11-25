/* Kyosuke (character 37): his win poses, entrance, normal attacks, special moves and super combos, each a run
   of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"

static void pl37_t3_0( PLAYER_WORK *w ) ;
static void pl37_t3_1( PLAYER_WORK *w ) ;
static void pl37_t3_2( PLAYER_WORK *w ) ;
static void pl37_t3_3( PLAYER_WORK *w ) ;
static void pl37_appear_0( PLAYER_WORK *w ) ;
static void pl37_appear_1( PLAYER_WORK *w ) ;
static void pl37_appear_2( PLAYER_WORK *w ) ;
static void pl37_atck_p0( PLAYER_WORK *w ) ;
static void pl37_atck_p1( PLAYER_WORK *w ) ;
static void pl37_atck_k0( PLAYER_WORK *w ) ;
static void pl37_atck_k1( PLAYER_WORK *w ) ;
static void pl37_atck_k2( PLAYER_WORK *w ) ;
static void pl37_atck_cp0( PLAYER_WORK *w ) ;
static void pl37_atck_cp1( PLAYER_WORK *w ) ;
static void pl37_atck_ck0( PLAYER_WORK *w ) ;
static void pl37_atck_ck1( PLAYER_WORK *w ) ;
static int sa3_ck( PLAYER_WORK *w ) ;
static int sa_kick_ck( PLAYER_WORK *w ) ;
static int sa_shot_ck( PLAYER_WORK *w ) ;
static int sa_cutter_ck( PLAYER_WORK *w ) ;
static int up_cutter_ck( PLAYER_WORK *w ) ;
static int cutter_ck( PLAYER_WORK *w ) ;
static int hop_ck( PLAYER_WORK *w ) ;
static int kick_ck( PLAYER_WORK *w ) ;
static int chouhatsu_ck( PLAYER_WORK *w ) ;
int pl37_ex_ck( PLAYER_WORK *w ) ;
static void pl37_cutter( PLAYER_WORK *w ) ;
static void pl37_up_cutter( PLAYER_WORK *w ) ;
static void pl37_air_cutter( PLAYER_WORK *w ) ;
static void pl37_hop( PLAYER_WORK *w ) ;
static void pl37_kick( PLAYER_WORK *w ) ;
static void pl37_sa_cutter( PLAYER_WORK *w ) ;
static void pl37_sa_kick( PLAYER_WORK *w ) ;
static void pl37_sa3( PLAYER_WORK *w ) ;
static void pl37_chouhatsu( PLAYER_WORK *w ) ;
static void pl37_sa_shot( PLAYER_WORK *w ) ;
static void pl37_ex( PLAYER_WORK *w ) ;
static void pl37_air_sa_kick( PLAYER_WORK *w ) ;
static void pl37_cutter0( PLAYER_WORK *w ) ;
static void pl37_cutter1( PLAYER_WORK *w ) ;
static void pl37_up_cutter0( PLAYER_WORK *w ) ;
static void pl37_up_cutter1( PLAYER_WORK *w ) ;
static void pl37_up_cutter2( PLAYER_WORK *w ) ;
static void pl37_air_cutter0( PLAYER_WORK *w ) ;
static void pl37_air_cutter1( PLAYER_WORK *w ) ;
static void pl37_air_cutter2( PLAYER_WORK *w ) ;
static void pl37_hop0( PLAYER_WORK *w ) ;
static void pl37_hop1( PLAYER_WORK *w ) ;
static void pl37_hop2( PLAYER_WORK *w ) ;
static void pl37_kick0( PLAYER_WORK *w ) ;
static void pl37_kick1( PLAYER_WORK *w ) ;
static void pl37_kick2( PLAYER_WORK *w ) ;
static void pl37_kick4( PLAYER_WORK *w ) ;
static void pl37_sa_cutter0( PLAYER_WORK *w ) ;
static void pl37_sa_cutter1( PLAYER_WORK *w ) ;
static void pl37_sa_cutter2( PLAYER_WORK *w ) ;
static void pl37_sa_cutter3( PLAYER_WORK *w ) ;
static void pl37_sa_kick0( PLAYER_WORK *w ) ;
static void pl37_sa_kick1( PLAYER_WORK *w ) ;
static void pl37_sa_kick2( PLAYER_WORK *w ) ;
static void pl37_sa_kick3( PLAYER_WORK *w ) ;
static void pl37_sa_kick4( PLAYER_WORK *w ) ;
static void pl37_sa_kick5( PLAYER_WORK *w ) ;
static void pl37_sa_kick6( PLAYER_WORK *w ) ;
static void pl37_sa3_0( PLAYER_WORK *w ) ;
static void pl37_sa3_1( PLAYER_WORK *w ) ;
static void pl37_sa3_2( PLAYER_WORK *w ) ;
static void pl37_sa3_3( PLAYER_WORK *w ) ;
static void pl37_sa3_4( PLAYER_WORK *w ) ;
static void pl37_sa3_5( PLAYER_WORK *w ) ;
static void pl37_sa3_6( PLAYER_WORK *w ) ;
static void pl37_sa3_7( PLAYER_WORK *w ) ;
static void pl37_sa3_8( PLAYER_WORK *w ) ;
static void pl37_chouhatsu0( PLAYER_WORK *w ) ;
static void pl37_chouhatsu1( PLAYER_WORK *w ) ;
static void pl37_sa_shot0( PLAYER_WORK *w ) ;
static void pl37_sa_shot1( PLAYER_WORK *w ) ;
static void pl37_sa_shot2( PLAYER_WORK *w ) ;
static void pl37_sa_shot3( PLAYER_WORK *w ) ;
static void pl37_sa_shot4( PLAYER_WORK *w ) ;
static void pl37_ex0( PLAYER_WORK *w ) ;
static void pl37_ex1( PLAYER_WORK *w ) ;
static void pl37_ex2( PLAYER_WORK *w ) ;
static void pl37_air_sa_kick0( PLAYER_WORK *w ) ;
static void pl37_air_sa_kick1( PLAYER_WORK *w ) ;
static void pl37_air_sa_kick2( PLAYER_WORK *w ) ;
static void pl37_air_sa_kick3( PLAYER_WORK *w ) ;
static void pl37_air_sa_kick4( PLAYER_WORK *w ) ;
static void pl37_air_sa_kick5( PLAYER_WORK *w ) ;
static void pl37_catch0( PLAYER_WORK *w ) ;
static void pl37_catch1( PLAYER_WORK *w ) ;
static void pl37_catch2( PLAYER_WORK *w ) ;

/****************************************************************/
/*			His effects											*/
/****************************************************************/
void pl37_ef_set( PLAYER_WORK *w )
{
	shl37_ef_init( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl37_t3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl37_t3_0,
		pl37_t3_1,
		pl37_t3_2,
		pl37_t3_3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl37_t3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl37_t3_1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* one of two lines, and the pose by the win */
static void pl37_t3_2( PLAYER_WORK *w )
{
	static Uint8 pose_tbl[] = { 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3 } ;

	if( random() & 1 ){
		pl_voice_set( w, 1 ) ;
		w->timer0 = 186 ;
	}
	else {
		pl_voice_set( w, 2 ) ;
		w->timer0 = 162 ;
	}
	w->routine_3 ++ ;
	pl_char_set( w, 0, pose_tbl[w->win_no] + 44 ) ;
}

static void pl37_t3_3( PLAYER_WORK *w )
{
	if( w->timer0 == 0 ){
		pl_act_end( w ) ;
		return ;
	}
	w->timer0 -- ;
	pl_char_move( w ) ;
}

/****************************************************************/
/*			The entrance										*/
/****************************************************************/
void pl37_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl37_appear_0,
		pl37_appear_1,
		pl37_appear_2,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl37_appear_0( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->pl_index == Sys->winner && em->pl_type != PL_BENIMARU ){
		pl_nml_set( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	pl_char_set( w, 0, 36 ) ;
}

static void pl37_appear_1( PLAYER_WORK *w )
{
	if( !Sys->move_stop ){
		w->routine_3 ++ ;
		pl_voice_set( w, 0 ) ;
		pl_char_move( w ) ;
	}
}

static void pl37_appear_2( PLAYER_WORK *w )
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
void pl37_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl37_atck_p0,
		pl37_atck_p1,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl37_atck_k0,
		pl37_atck_k1,
		pl37_atck_k2,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl37_atck_cp0,
		pl37_atck_cp1,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl37_atck_ck0,
		pl37_atck_ck1,
		pl37_atck_k2,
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
static void pl37_atck_p0( PLAYER_WORK *w )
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
		if( w->em_dist < 58 ) no = 4 ;
		else no = 5 ;
		break ;
	}
	pl_atck_set( w, no ) ;
}

static void pl37_atck_p1( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
}

/* the kicks, near and far */
static void pl37_atck_k0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_dist < 48 ) no = 6 ;
		else no = 7 ;
		break ;
	case 1 :
		if( w->em_dist < 50 ) no = 8 ;
		else no = 9 ;
		break ;
	case 2 :
		no = 11 ;
		break ;
	}
	pl_atck_set( w, no ) ;
}

static void pl37_atck_k1( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
}

/* the launching kicks: a jump after them once they hit */
static void pl37_atck_k2( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_atck_wait( w ) ;
	if( w->att_hit_ok == 1 ){
		if( w->sjump_flag == +1 || w->atck_sw & KEY_UP ){	/* -1 a short hop, 0 a jump, +1 a super jump */
			em->tobi_cnt = 0 ;
			w->jump_flag = 1 ;
			w->sjump_flag = +1 ;
			w->hit_jump_flag = 1 ;
			pl_hit_jump_set( w ) ;
		}
	}
}

/* the crouching punches */
static void pl37_atck_cp0( PLAYER_WORK *w )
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

static void pl37_atck_cp1( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
}

/* the crouching kicks: the heavy one with forward launches */
static void pl37_atck_ck0( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		pl_atck_set( w, 15 ) ;
		break ;
	case 1 :
		pl_atck_set( w, 16 ) ;
		break ;
	case 2 :
		if( w->atck_sw & KEY_FORWARD ){
			w->routine_3 = 2 ;
			w->att_hit_ok = 0 ;
			w->sjump_flag = 0 ;
			em->juggle_timer = 0 ;
			pl_atck_set( w, 10 ) ;
		}
		else pl_atck_set( w, 17 ) ;
		break ;
	}
}

static void pl37_atck_ck1( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
}

/****************************************************************/
/*			The attacks in the air								*/
/****************************************************************/
void pl37_jatck( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	if( !w->dir ){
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
/*			The commands, the strongest first					*/
/****************************************************************/
void pl37_com_ck( PLAYER_WORK *w )
{
	if( sa3_ck( w ) ) return ;
	if( sa_shot_ck( w ) ) return ;
	if( sa_kick_ck( w ) ) return ;
	if( sa_cutter_ck( w ) ) return ;
	if( up_cutter_ck( w ) ) return ;
	if( cutter_ck( w ) ) return ;
	if( hop_ck( w ) ) return ;
	if( kick_ck( w ) ) return ;
	if( chouhatsu_ck( w ) ) return ;
	if( pl37_ex_ck( w ) ) return ;
}

/* the level 3 super combo */
static int sa3_ck( PLAYER_WORK *w )
{
	if( com_6321463214k( w, &w->com_w[7] ) == 1 && pl_gauge3_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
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

/* the super combo by kicks, on the ground or in the air */
static int sa_kick_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( com_236236k2( w, cw ) == 1 && pl_gauge_ck( w ) == 1 ){
		if( w->jump_flag ){
			if( pl_jsa_ok_ck( w ) == 1 ){
				pl_sa_set( w ) ;
				w->pl_sp_kind = 11 ;
			}
			else return 0 ;
		}
		else {
			if( pl_sa_ok_ck( w ) != 1 ) return 0 ;
			else {
				pl_sa_set( w ) ;
				w->pl_sp_kind = 6 ;
				w->rl_flag = w->rl_waza ;
			}
		}
		w->atck_flag = 1 ;
		pl_sa_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int sa_shot_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[9] ;

	if( com_214214p( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && !w->shot_out_cnt && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 9 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int sa_cutter_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( com_236236p( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && !w->shot_out_cnt && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int up_cutter_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( com_623p( w, cw ) == 1 && !w->shot_out_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->shot_hit_ok = 0 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Cross Cutter, on the ground or high enough in the air */
static int cutter_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( com_236p( w, cw ) == 1 && w->shot_out_cnt == 0 ){
		if( w->jump_flag == 0 ){
			if( pl_sp_ok_ck( w ) == 1 ){
				pl_sp_set( w ) ;
				w->pl_sp_kind = 0 ;
				w->rl_flag = w->rl_waza ;
			}
			else return 0 ;
		}
		else {
			if( w->xyz.y.w.h <= w->ground_y + 48 || pl_jsp_ok_ck( w ) != 1 ) return 0 ;
			else {
				pl_sp_set( w ) ;
				w->pl_sp_kind = 2 ;
			}
		}
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int hop_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( com_214p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the kick: also out of the rising cutter and the super combo by kicks once they hit */
static int kick_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;
	PLAYER_WORK *em = w->em_w ;

	if( com_236k( w, cw ) != 1 ) return 0 ;
	if( w->routine_0 == 1 && w->routine_1 == 0 ){
		if( w->routine_2 == 7 && w->shot_hit_ok != 0 && w->cg_prm && w->pl_sp_kind == 1 ){
			pl_sp_set( w ) ;
			w->pl_sp_kind = 4 ;
			w->atck_flag = 1 ;
			em->tobi_cnt = 0 ;
			w->timer0 = 1 ;
			pl_sp_start_k( w, cw ) ;
			return 1 ;
		}
		if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 8 && w->shot_hit_ok != 0 && w->jump_flag != 0 && w->cg_prm && w->pl_sp_kind == 6 ){
			pl_sp_set( w ) ;
			w->pl_sp_kind = 4 ;
			w->atck_flag = 1 ;
			em->tobi_cnt = 0 ;
			w->timer0 = 2 ;
			pl_sp_start_k( w, cw ) ;
			return 1 ;
		}
		if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 8 && w->shot_hit_ok != 0 && w->jump_flag != 0 && w->cg_prm && w->pl_sp_kind == 11 ){
			pl_sp_set( w ) ;
			w->pl_sp_kind = 4 ;
			w->atck_flag = 1 ;
			em->tobi_cnt = 0 ;
			w->timer0 = 2 ;
			pl_sp_start_k( w, cw ) ;
			return 1 ;
		}
	}
	if( w->jump_flag ){
		if( w->xyz.y.w.h > w->ground_y + 48 && pl_jsp_ok_ck( w ) == 1 ){
			pl_sp_set( w ) ;
			w->pl_sp_kind = 4 ;
			w->atck_flag = 1 ;
			w->timer0 = 3 ;
			pl_sp_start_k( w, cw ) ;
			return 1 ;
		}
	}
	else if( pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->atck_flag = 1 ;
		w->rl_flag = w->rl_waza ;
		w->timer0 = 0 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the taunt */
static int chouhatsu_ck( PLAYER_WORK *w )
{
	if( com_start( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->atck_flag = 0 ;
		w->rl_flag = w->rl_waza ;
		return 1 ;
	}
	return 0 ;
}

int pl37_ex_ck( PLAYER_WORK *w )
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

/****************************************************************/
/*			Whether the special move can be cancelled			*/
/****************************************************************/
int pl37_cancel_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 8 :
		w->atck_flag = 0 ;
	case 4 :
		w->timer0 = 0 ;
		return 1 ;
		break ;
	case 3 :
		return 1 ;
	case 2 :
	case 1 :
	case 0 :
		if( !w->shot_out_cnt ) return 1 ;
		return 0 ;
	case 5 :
	case 9 :
		if( !w->shot_out_cnt ) return pl_gauge_cancel_ck( w ) ;
		break ;
	case 6 :
		return pl_gauge_cancel_ck( w ) ;
		break ;
	case 7 :
		return pl_gauge3_cancel_ck( w ) ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl37_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl37_cutter,
		pl37_up_cutter,
		pl37_air_cutter,
		pl37_hop,
		pl37_kick,
		pl37_sa_cutter,
		pl37_sa_kick,
		pl37_sa3,
		pl37_chouhatsu,
		pl37_sa_shot,
		pl37_ex,
		pl37_air_sa_kick,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Cross Cutter										*/
/*==============================================================*/
static void pl37_cutter( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl37_cutter0,
		pl37_cutter1,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl37_cutter0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 3 ) ;
}

static void pl37_cutter1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		shl37_shot_set( w, 0, 0 ) ;
	}
}

/*==============================================================*/
/*			The rising cutter									*/
/*==============================================================*/
static void pl37_up_cutter( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl37_up_cutter0,
		pl37_up_cutter1,
		pl37_up_cutter2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl37_up_cutter0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 24 ) ;
}

static void pl37_up_cutter1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		shl37_shot_set( w, 1, 0 ) ;
	}
}

static void pl37_up_cutter2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

/*==============================================================*/
/*			The cutter in the air								*/
/*==============================================================*/
static void pl37_air_cutter( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl37_air_cutter0,
		pl37_air_cutter1,
		pl37_air_cutter2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl37_air_cutter0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 6 ) ;
}

static void pl37_air_cutter1( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 9 ) ;
		return ;
	}
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		shl37_shot_set( w, 2, 0 ) ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x50000 ;
		w->rate_gy = -0x5000 ;
	}
}

static void pl37_air_cutter2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 9 ) ;
	}
}

/*==============================================================*/
/*			The hop												*/
/*==============================================================*/
static void pl37_hop( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl37_hop0,
		pl37_hop1,
		pl37_hop2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl37_hop0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 12 ) ;
}

static void pl37_hop1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->att_hit_ok = 0 ;
		w->jump_flag = 1 ;
		shl37_ef_set( w, 2, 0 ) ;
		w->rate_gx = 0 ;
		w->rate_y = 0x60000 ;
		w->rate_gy = -0x5800 ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0x20000 ;
			break ;
		case 1 :
			w->rate_x = 0x30000 ;
			break ;
		case 2 :
			w->rate_x = 0x40000 ;
			break ;
		}
	}
}

static void pl37_hop2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move_x_dir( w ) ;
	if( w->rate_x < 0 ) w->rate_x = w->rate_gx = 0 ;
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 15 ) ;
	}
}

/*==============================================================*/
/*			The kick, and its follow-ups						*/
/*==============================================================*/
static void pl37_kick( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl37_kick0,
		pl37_kick1,
		pl37_kick2,
		pl_sp_end,
		pl37_kick4,
	} ;

	tbl[w->routine_3]( w ) ;
}

/* by where it started: on the ground, after the cutter, after the super combo, in the air */
static void pl37_kick0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	switch( w->timer0 ){
	case 0 :
		pl_char_set( w, 2, w->atck_level + 18 ) ;
		break ;
	case 1 :
		pl_char_set( w, 2, 43 ) ;
		break ;
	case 2 :
		pl_char_set( w, 2, 44 ) ;
		break ;
	case 3 :
		w->routine_3 = 4 ;
		pl_char_set( w, 2, w->atck_level + 45 ) ;
		break ;
	}
}

static void pl37_kick1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		w->rate_x = 0x280000 ;
		w->rate_gx = 0 ;
		pl_move_x_dir( w ) ;
	}
	if( w->cg_type ) return ;
	w->routine_3 ++ ;
	w->cg_type = 0 ;
	w->jump_flag = 1 ;
	w->rate_gx = 0 ;
	if( !w->timer0 ){
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0 ;
			w->rate_y = 0x60000 ;
			w->rate_gy = -0x6000 ;
			break ;
		case 1 :
			w->rate_x = 0x8000 ;
			w->rate_y = 0x70000 ;
			w->rate_gy = -0x6000 ;
			break ;
		case 2 :
			w->rate_x = 0x10000 ;
			w->rate_y = 0x80000 ;
			w->rate_gy = -0x6000 ;
			break ;
		}
	}
	else if( w->timer0 == 1 ){
		w->rate_x = 0x8000 ;
		w->rate_y = 0x70000 ;
		w->rate_gy = -0x6000 ;
	}
	else if( w->timer0 == 2 ){
		w->rate_x = 0x8000 ;
		w->rate_y = 0x20000 ;
		w->rate_gy = -0x6000 ;
	}
}

static void pl37_kick2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move_x_dir( w ) ;
	pl_move_y( w ) ;
	if( w->rate_y < 0 ){
		w->rate_gx = 0 ;
		w->rate_x = 0 ;
	}
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		shl37_ef_set( w, 1, 20 ) ;
	}
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 21 ) ;
	}
}

/* in the air: down, then up again */
static void pl37_kick4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 = 3 ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 21 ) ;
		return ;
	}
	if( w->cg_type ) return ;
	w->routine_3 = 2 ;
	w->cg_type = 0 ;
	w->jump_flag = 1 ;
	w->rate_gx = 0 ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0 ;
		w->rate_y = 0x40000 ;
		w->rate_gy = -0x6000 ;
		break ;
	case 1 :
		w->rate_x = 0 ;
		w->rate_y = 0x58000 ;
		w->rate_gy = -0x6000 ;
		break ;
	case 2 :
		w->rate_x = 0 ;
		w->rate_y = 0x70000 ;
		w->rate_gy = -0x6000 ;
		break ;
	}
}

/*==============================================================*/
/*			The super combo of cutters							*/
/*==============================================================*/
static void pl37_sa_cutter( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl37_sa_cutter0,
		pl37_sa_cutter1,
		pl37_sa_cutter2,
		pl37_sa_cutter3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl37_sa_cutter0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 27 ) ;
}

static void pl37_sa_cutter1( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -34, 54 ) ;
	}
	pl_char_move( w ) ;
}

static void pl37_sa_cutter2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm == 0 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

/* the cutters, one more for each level */
static void pl37_sa_cutter3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		switch( w->atck_level ){
		case 0 :
			shl37_shot_set( w, 7, 0 ) ;
			shl37_shot_set( w, 7, 1 ) ;
			shl37_shot_set( w, 7, 2 ) ;
			shl37_shot_set( w, 7, 3 ) ;
			break ;
		case 1 :
			shl37_shot_set( w, 7, 0 ) ;
			shl37_shot_set( w, 7, 1 ) ;
			shl37_shot_set( w, 7, 2 ) ;
			shl37_shot_set( w, 7, 3 ) ;
			shl37_shot_set( w, 7, 4 ) ;
			break ;
		case 2 :
			shl37_shot_set( w, 7, 0 ) ;
			shl37_shot_set( w, 7, 1 ) ;
			shl37_shot_set( w, 7, 2 ) ;
			shl37_shot_set( w, 7, 3 ) ;
			shl37_shot_set( w, 7, 4 ) ;
			shl37_shot_set( w, 7, 5 ) ;
			break ;
		}
	}
}

/*==============================================================*/
/*			The super combo by kicks							*/
/*==============================================================*/
static void pl37_sa_kick( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl37_sa_kick0,
		pl37_sa_kick1,
		pl37_sa_kick2,
		pl37_sa_kick3,
		pl37_sa_kick4,
		pl37_sa_kick5,
		pl37_sa_kick6,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl37_sa_kick0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 33 ) ;
}

static void pl37_sa_kick1( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->shot_hit_ok = 0 ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 24, 14 ) ;
	}
	pl_char_move( w ) ;
}

static void pl37_sa_kick2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm == 0 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

static void pl37_sa_kick3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->cg_type = 0 ;
		w->shot_hit_ok = 0 ;
		w->rate_x = 0x20000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x40000 ;
		w->rate_gy = -0x8000 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
		shl37_ef_set( w, 1, 27 ) ;
	}
}

static void pl37_sa_kick4( PLAYER_WORK *w )
{
	if( w->cg_type == 0 ) pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		w->cg_type = 0 ;
		pl_floor_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_move( w ) ;
	}
}

static void pl37_sa_kick5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->cg_type = 0 ;
		w->rate_x = 0x280000 ;
		w->rate_gx = 0 ;
		pl_move_x_dir( w ) ;
		w->rate_x = 0x30000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x60000 ;
		w->rate_gy = -0x4000 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
		shl37_ef_set( w, 1, 36 ) ;
	}
}

static void pl37_sa_kick6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		shl37_shot_set( w, 6, 0 ) ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x50000 ;
		w->rate_gy = -0x5000 ;
	}
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 36 ) ;
	}
}

/*==============================================================*/
/*			The level 3 super combo								*/
/*==============================================================*/
static void pl37_sa3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl37_sa3_0,
		pl37_sa3_1,
		pl37_sa3_2,
		pl37_sa3_3,
		pl37_sa3_4,
		pl37_sa3_5,
		pl37_sa3_6,
		pl37_sa3_7,
		pl37_sa3_8,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl37_sa3_0( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	w->routine_3 ++ ;
	w->atck_level = 2 ;
	if( em->juggle_timer ){
		em->juggle_timer = 0 ;
		em->tobi_cnt = 1 ;
	}
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 39 ) ;
}

static void pl37_sa3_1( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 32, 88 ) ;
	}
	pl_char_move( w ) ;
}

static void pl37_sa3_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm == 0 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

/* the grab */
static void pl37_sa3_3( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else if( w->cg_type && w->att_hit_ok == 1 ){
		w->routine_3 ++ ;
		pl_catch_em_set( w ) ;
		w->scroll_stop = 1 ;
		em->jump_flag = 0 ;
		em->down_flag = 0 ;
		em->stand_flag = 0 ;
		em->tobi_cnt = 0 ;
		pl_floor_set( em ) ;
		pl_char_set( w, 2, 40 ) ;
		w->rate_x = 0x20000 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
	}
}

/* up with the one caught, toward the middle of the screen */
static void pl37_sa3_4( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( w->rl_flag == 0 ) w->rate_x = ( scr_work.center_x.l - w->xyz.x.l + 0x800000 ) / 32 ;
		else w->rate_x = ( scr_work.center_x.l - w->xyz.x.l - 0x800000 ) / 32 ;
		w->rate_gx = 0 ;
		w->rate_y = 0xa0000 ;
		w->rate_gy = -0xa000 ;
		ef_at4_set( w, -104, 110 ) ;
		pl_se4_set( em ) ;
		pl_catch_set( w, 31 ) ;
	}
}

/* the one caught thrown higher, then brought down by the middle */
static void pl37_sa3_5( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		if( w->rl_flag ) em->rate_x = ( scr_work.center_x.l - em->xyz.x.l + 0x500000 ) / 64 ;
		else em->rate_x = ( scr_work.center_x.l - em->xyz.x.l - 0x500000 ) / 64 ;
		em->rate_y = 0xc0000 ;
		em->rate_gy = -0x5000 ;
		em->rate_gx = 0 ;
	}
	if( w->cg_type ){
		pl_jump_move( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	pl_floor_set( w ) ;
	pl_floor_set( em ) ;
	em->xyz.y.l += 0xd00000 ;
	em->xyz.x.l = scr_work.center_x.l ;
	if( w->rl_flag ) em->xyz.x.l += 0x500000 ;
	else em->xyz.x.l -= 0x500000 ;
	em->rate_y = 0 ;
	em->rate_gy = -0x6000 ;
	em->rate_x = 0 ;
	em->rate_gx = 0 ;
	shl37_shot_set( w, 3, 0 ) ;
}

static void pl37_sa3_6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		shl37_shot_set( w, 4, 0 ) ;
	}
}

/* down after the one thrown */
static void pl37_sa3_7( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		w->cg_type = 0 ;
		if( w->rl_flag ) w->rate_x = ( Sint32 )( ( em->xyz.x.l - w->xyz.x.l ) - w->scale.x * 0x400000 ) / 34 ;
		else w->rate_x = ( Sint32 )( ( em->xyz.x.l - w->xyz.x.l ) + w->scale.x * 0x400000 ) / 34 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x80000 ;
		w->rate_gy = -0x6000 ;
	}
}

static void pl37_sa3_8( PLAYER_WORK *w )
{
	if( w->cg_type == 0 ) pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_move( w ) ;
	}
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl37_chouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl37_chouhatsu0,
		pl37_chouhatsu1,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl37_chouhatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
	if( ( random() & 1 ) == 0 ){
		pl_sound_set( w, 16 ) ;
		w->timer0 = 96 ;
	}
	else {
		pl_sound_set( w, 17 ) ;
		w->timer0 = 78 ;
	}
	pl_chouhatsu_set( w ) ;
	pl_char_set( w, 2, 0 ) ;
}

static void pl37_chouhatsu1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->timer0 <= 0 ){
		if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	}
	else w->timer0 -- ;
}

/*==============================================================*/
/*			The super combo by punches							*/
/*==============================================================*/
static void pl37_sa_shot( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl37_sa_shot0,
		pl37_sa_shot1,
		pl37_sa_shot2,
		pl37_sa_shot3,
		pl37_sa_shot4,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl37_sa_shot0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->shot_hit_ok = 0 ;
	w->sjump_flag = 0 ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 30 ) ;
}

static void pl37_sa_shot1( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -10, 58 ) ;
	}
	pl_char_move( w ) ;
}

static void pl37_sa_shot2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm == 0 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

static void pl37_sa_shot3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		shl37_shot_set( w, 5, 0 ) ;
	}
}

/* a jump after it once it hits */
static void pl37_sa_shot4( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else if( w->shot_hit_ok == 2 ){
		if( w->sjump_flag == +1 || w->atck_sw & KEY_UP ){	/* -1 a short hop, 0 a jump, +1 a super jump */
			em->tobi_cnt = 0 ;
			w->jump_flag = 1 ;
			w->sjump_flag = +1 ;
			w->hit_jump_flag = 1 ;
			pl_hit_jump_set( w ) ;
		}
	}
}

/*==============================================================*/
/*			The EX move											*/
/*==============================================================*/
static void pl37_ex( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl37_ex0,
		pl37_ex1,
		pl37_ex2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl37_ex0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 41 ) ;
}

static void pl37_ex1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		w->rate_x = 0x280000 ;
		w->rate_gx = 0 ;
		pl_move_x_dir( w ) ;
	}
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->jump_flag = 1 ;
		w->rate_x = 0x8000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x70000 ;
		w->rate_gy = -0x6000 ;
	}
}

static void pl37_ex2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move_x_dir( w ) ;
	pl_move_y( w ) ;
	if( w->rate_y < 0 ){
		w->rate_gx = 0 ;
		w->rate_x = 0 ;
	}
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		shl37_ef_set( w, 1, 20 ) ;
	}
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 42 ) ;
	}
}

/*==============================================================*/
/*			The super combo by kicks in the air					*/
/*==============================================================*/
static void pl37_air_sa_kick( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl37_air_sa_kick0,
		pl37_air_sa_kick1,
		pl37_air_sa_kick2,
		pl37_air_sa_kick3,
		pl37_air_sa_kick4,
		pl37_air_sa_kick5,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl37_air_sa_kick0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 48 ) ;
}

static void pl37_air_sa_kick1( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->shot_hit_ok = 0 ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -24, 80 ) ;
	}
	pl_char_move( w ) ;
}

static void pl37_air_sa_kick2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm == 0 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

static void pl37_air_sa_kick3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->shot_hit_ok = 0 ;
		w->rate_x = 0x10000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x30000 ;
		w->rate_gy = -0x3000 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
		shl37_ef_set( w, 1, 27 ) ;
	}
}

static void pl37_air_sa_kick4( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type == 0 ) return ;
	w->routine_3 ++ ;
	w->cg_type = 0 ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x10000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x50000 ;
		w->rate_gy = -0x3000 ;
		break ;
	case 1 :
		w->rate_x = 0x10000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x58000 ;
		w->rate_gy = -0x3000 ;
		break ;
	case 2 :
		w->rate_x = 0x10000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x60000 ;
		w->rate_gy = -0x3000 ;
		break ;
	}
	if( !w->rl_flag ) w->rate_x = -w->rate_x ;
	shl37_ef_set( w, 1, 36 ) ;
}

static void pl37_air_sa_kick5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		shl37_shot_set( w, 6, 0 ) ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x50000 ;
		w->rate_gy = -0x5000 ;
	}
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 36 ) ;
	}
}

/****************************************************************/
/*			The throws											*/
/****************************************************************/
void pl37_catch( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl37_catch0,
		pl37_catch1,
		pl37_catch2,
	} ;

	tbl[w->routine_3]( w ) ;
	if( w->cg_prm == 0 ) pl_catch_move( w ) ;
	else pl_catch_pos_set( w ) ;
}

/* back over his head, or forward */
static void pl37_catch0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->catch_pk == 0 ){
		w->rl_flag ^= 1 ;
		pl_char_set( w, 2, 1 ) ;
	}
	else pl_char_set( w, 2, 2 ) ;
}

static void pl37_catch1( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->cg_prm = 0 ;
		ef_at_set( w, -94, 78 ) ;
	}
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( w->catch_pk == 0 ) pl_catch_set( w, 34 ) ;
		else pl_catch_set( w, 35 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl37_catch2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		pl_floor_set( w ) ;
	}
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else pl_char_move( w ) ;
}
