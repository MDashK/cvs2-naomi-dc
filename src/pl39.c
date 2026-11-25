/* Chang Koehan (character 39): his win poses, entrances, normal attacks, special moves and super combos,
   each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"

static void pl39_t3_0( PLAYER_WORK *w ) ;
static void pl39_t3_1( PLAYER_WORK *w ) ;
static void pl39_t3_2( PLAYER_WORK *w ) ;
static void pl39_t3_3( PLAYER_WORK *w ) ;
static void pl39_appear_0( PLAYER_WORK *w ) ;
static void pl39_appear_1( PLAYER_WORK *w ) ;
static void pl39_appear_2( PLAYER_WORK *w ) ;
static void pl39_appear_3( PLAYER_WORK *w ) ;
static void pl39_appear_4( PLAYER_WORK *w ) ;
static void pl39_appear_5( PLAYER_WORK *w ) ;
static void pl39_appear21_0( PLAYER_WORK *w ) ;
static void pl39_appear21_1( PLAYER_WORK *w ) ;
static void pl39_appear21_2( PLAYER_WORK *w ) ;
static void pl39_appear35_0( PLAYER_WORK *w ) ;
static void pl39_appear35_1( PLAYER_WORK *w ) ;
static void pl39_appear35_2( PLAYER_WORK *w ) ;
static void pl39_appear35_3( PLAYER_WORK *w ) ;
static void pl39_atck_p0( PLAYER_WORK *w ) ;
static void pl39_atck_p1( PLAYER_WORK *w ) ;
static void pl39_atck_p2( PLAYER_WORK *w ) ;
static void pl39_atck_k0( PLAYER_WORK *w ) ;
static void pl39_atck_k1( PLAYER_WORK *w ) ;
static void pl39_atck_k2( PLAYER_WORK *w ) ;
static void pl39_atck_cp0( PLAYER_WORK *w ) ;
static void pl39_atck_cp1( PLAYER_WORK *w ) ;
static void pl39_atck_cp2( PLAYER_WORK *w ) ;
static void pl39_atck_ck0( PLAYER_WORK *w ) ;
static void pl39_atck_ck1( PLAYER_WORK *w ) ;
static int sa_kick_ck( PLAYER_WORK *w ) ;
static int sa_dash_ck( PLAYER_WORK *w ) ;
static int renda_ck( PLAYER_WORK *w ) ;
static int roll_ck( PLAYER_WORK *w ) ;
static int throw_ck( PLAYER_WORK *w ) ;
static int sp3_ck( PLAYER_WORK *w ) ;
static int sp4_ck( PLAYER_WORK *w ) ;
static int sp5_ck( PLAYER_WORK *w ) ;
static int chouhatsu_ck( PLAYER_WORK *w ) ;
int pl39_ex_ck( PLAYER_WORK *w ) ;
static void pl39_renda( PLAYER_WORK *w ) ;
static void pl39_renda0( PLAYER_WORK *w ) ;
static void pl39_renda1( PLAYER_WORK *w ) ;
static void pl39_renda2( PLAYER_WORK *w ) ;
static void pl39_roll( PLAYER_WORK *w ) ;
static void pl39_roll0( PLAYER_WORK *w ) ;
static void pl39_roll1( PLAYER_WORK *w ) ;
static void pl39_throw( PLAYER_WORK *w ) ;
static void pl39_throw0( PLAYER_WORK *w ) ;
static void pl39_throw1( PLAYER_WORK *w ) ;
static void pl39_throw2( PLAYER_WORK *w ) ;
static void pl39_throw3( PLAYER_WORK *w ) ;
static void pl39_sp3( PLAYER_WORK *w ) ;
static void pl39_sp3_0( PLAYER_WORK *w ) ;
static void pl39_sp4( PLAYER_WORK *w ) ;
static void pl39_sp4_0( PLAYER_WORK *w ) ;
static void pl39_sp5( PLAYER_WORK *w ) ;
static void pl39_sp5_0( PLAYER_WORK *w ) ;
static void pl39_sa_dash( PLAYER_WORK *w ) ;
static void pl39_sa_dash0( PLAYER_WORK *w ) ;
static void pl39_sa_dash1( PLAYER_WORK *w ) ;
static void pl39_sa_dash2( PLAYER_WORK *w ) ;
static void pl39_sa_dash3( PLAYER_WORK *w ) ;
static void pl39_sa_dash4( PLAYER_WORK *w ) ;
static void pl39_sa_dash5( PLAYER_WORK *w ) ;
static void pl39_sa_dash6( PLAYER_WORK *w ) ;
static void pl39_sa_dash7( PLAYER_WORK *w ) ;
static void pl39_sa_dash8( PLAYER_WORK *w ) ;
static void pl39_sa_dash9( PLAYER_WORK *w ) ;
static void pl39_sa_dash10( PLAYER_WORK *w ) ;
static void pl39_sa_dash11( PLAYER_WORK *w ) ;
static void pl39_sa_dash12( PLAYER_WORK *w ) ;
static void pl39_sa_kick( PLAYER_WORK *w ) ;
static void pl39_sa_kick0( PLAYER_WORK *w ) ;
static void pl39_sa_kick1( PLAYER_WORK *w ) ;
static void pl39_sa_kick2( PLAYER_WORK *w ) ;
static void pl39_sa_kick3( PLAYER_WORK *w ) ;
static void pl39_chouhatsu( PLAYER_WORK *w ) ;
static void pl39_chouhatsu0( PLAYER_WORK *w ) ;
static void pl39_ex( PLAYER_WORK *w ) ;
static void pl39_ex0( PLAYER_WORK *w ) ;
static void pl39_ex1( PLAYER_WORK *w ) ;
static void pl39_catch0( PLAYER_WORK *w ) ;
static void pl39_catch1( PLAYER_WORK *w ) ;
static void pl39_catch2( PLAYER_WORK *w ) ;

/****************************************************************/
/*			His effects											*/
/****************************************************************/
void pl39_ef_set( PLAYER_WORK *w )
{
	w->blade_flag = 1 ;
	shl39_shot_set( w, 0 ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl39_t3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl39_t3_0,
		pl39_t3_1,
		pl39_t3_2,
		pl39_t3_3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl39_t3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl39_t3_1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose by the win */
static void pl39_t3_2( PLAYER_WORK *w )
{
	static Uint8 pose_tbl[] = { 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3 } ;

	w->routine_3 ++ ;
	pl_char_set( w, 0, pose_tbl[w->win_no] + 44 ) ;
}

static void pl39_t3_3( PLAYER_WORK *w )
{
	pl_act_end( w ) ;
}

/****************************************************************/
/*			The entrances, his own against Kim and Eagle		*/
/****************************************************************/
void pl39_appear( PLAYER_WORK *w )
{
	static void ( *appear_tbl[] )( PLAYER_WORK *w ) = {
		pl39_appear_0,
		pl39_appear_1,
		pl39_appear_2,
		pl39_appear_3,
		pl39_appear_4,
		pl39_appear_5,
	} ;
	static void ( *appear21_tbl[] )( PLAYER_WORK *w ) = {
		pl39_appear21_0,
		pl39_appear21_1,
		pl39_appear21_2,
	} ;
	static void ( *appear35_tbl[] )( PLAYER_WORK *w ) = {
		pl39_appear35_0,
		pl39_appear35_1,
		pl39_appear35_2,
		pl39_appear35_3,
		pl39_appear_5,
	} ;
	PLAYER_WORK *em = w->em_w ;

	if( em->pl_type == PL_KIM ) appear21_tbl[w->routine_3]( w ) ;
	else if( em->pl_type == PL_EAGLE ) appear35_tbl[w->routine_3]( w ) ;
	else appear_tbl[w->routine_3]( w ) ;
}

static void pl39_appear_0( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->pl_index == Sys->winner ){
		pl_nml_set( w ) ;
		return ;
	}
	if( em->pl_sex != 1 ){
		w->routine_3 = 4 ;
		w->timer0 = 72 ;
		pl_char_set( w, 0, 81 ) ;
	}
	else {
		w->routine_3 ++ ;
		pl_char_set( w, 0, 36 ) ;
	}
}

static void pl39_appear_1( PLAYER_WORK *w )
{
	if( Sys->move_stop ) return ;
	w->routine_3 ++ ;
	switch( random() & 1 ){
	case 0 :
		pl_voice_set( w, 0 ) ;
		break ;
	case 1 :
		pl_voice_set( w, 1 ) ;
		break ;
	}
	pl_char_move( w ) ;
}

static void pl39_appear_2( PLAYER_WORK *w )
{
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
		if( w->cg_type ){
			w->cg_type = 0 ;
			w->timer = 90 ;
			switch( random() & 1 ){
			case 0 :
				pl_voice_set( w, 5 ) ;
				break ;
			case 1 :
				pl_voice_set( w, 6 ) ;
				break ;
			}
		}
	}
}

static void pl39_appear_3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer0 <= 0 ){
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = 0 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
		w->entrance_flag = 0 ;
		pl_char_set( w, 0, 0 ) ;
	}
}

static void pl39_appear_4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer0 == 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 82 ) ;
	}
}

static void pl39_appear_5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = 0 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
		w->entrance_flag = 0 ;
		pl_char_set( w, 0, 0 ) ;
	}
}

/* against Kim */
static void pl39_appear21_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 80 ) ;
}

static void pl39_appear21_1( PLAYER_WORK *w )
{
	if( !Sys->move_stop ){
		w->routine_3 ++ ;
		pl_char_move( w ) ;
	}
}

static void pl39_appear21_2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = 0 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
		w->entrance_flag = 0 ;
		pl_char_set( w, 0, 0 ) ;
	}
	else {
		if( w->cg_type ){
			w->cg_type = 0 ;
			pl_voice_set( w, 4 ) ;
		}
		pl_char_move( w ) ;
	}
}

/* against Eagle */
static void pl39_appear35_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 83 ) ;
}

static void pl39_appear35_1( PLAYER_WORK *w )
{
	if( !Sys->move_stop ){
		w->routine_3 ++ ;
		pl_voice_set( w, 0 ) ;
		pl_char_move( w ) ;
	}
}

static void pl39_appear35_2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->timer0 = 0 ;
		pl_char_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl39_appear35_3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer0 <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 0 ) ;
	}
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl39_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl39_atck_p0,
		pl39_atck_p1,
		pl39_atck_p2,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl39_atck_k0,
		pl39_atck_k1,
		pl39_atck_k2,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl39_atck_cp0,
		pl39_atck_cp1,
		pl39_atck_cp2,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl39_atck_ck0,
		pl39_atck_ck1,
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

/* the punches, near and far; the medium ones step forward */
static void pl39_atck_p0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_dist < 38 ) no = 0 ;
		else no = 1 ;
		break ;
	case 1 :
		if( w->em_dist < 44 ){
			w->routine_3 = 2 ;
			w->rate_x = 0x60000 ;
			w->rate_gx = -0x6000 ;
			if( !w->rl_flag ){
				w->rate_x = -w->rate_x ;
				w->rate_gx = -w->rate_gx ;
			}
			no = 2 ;
		}
		else {
			w->routine_3 = 2 ;
			w->rate_x = 0x60000 ;
			w->rate_gx = -0x6000 ;
			if( !w->rl_flag ){
				w->rate_x = -w->rate_x ;
				w->rate_gx = -w->rate_gx ;
			}
			no = 3 ;
		}
		break ;
	case 2 :
		if( w->em_dist < 58 ) no = 4 ;
		else no = 5 ;
		break ;
	}
	pl_atck_set( w, no ) ;
}

static void pl39_atck_p1( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
}

static void pl39_atck_p2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ) pl_move_x( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		if( w->rl_flag ) w->xyz.x.w.h += 16 ;
		else w->xyz.x.w.h -= 16 ;
	}
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		if( w->rl_flag ) w->xyz.x.w.h += 16 ;
		else w->xyz.x.w.h -= 16 ;
	}
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

/* the kicks, near and far; the medium ones step forward */
static void pl39_atck_k0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_dist < 48 ) no = 6 ;
		else no = 7 ;
		break ;
	case 1 :
		if( w->em_dist < 48 ){
			w->routine_3 = 2 ;
			w->rate_x = 0x60000 ;
			w->rate_gx = -0x6000 ;
			if( !w->rl_flag ){
				w->rate_x = -w->rate_x ;
				w->rate_gx = -w->rate_gx ;
			}
			no = 8 ;
		}
		else {
			w->routine_3 = 2 ;
			w->rate_x = 0x60000 ;
			w->rate_gx = -0x6000 ;
			if( !w->rl_flag ){
				w->rate_x = -w->rate_x ;
				w->rate_gx = -w->rate_gx ;
			}
			no = 9 ;
		}
		break ;
	case 2 :
		if( w->em_dist < 56 ) no = 10 ;
		else no = 11 ;
		break ;
	}
	pl_atck_set( w, no ) ;
}

static void pl39_atck_k1( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
}

static void pl39_atck_k2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ) pl_move_x( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

/* the crouching punches; forward and the heavy one is a slide */
static void pl39_atck_cp0( PLAYER_WORK *w )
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
		if( w->atck_sw & KEY_FORWARD ){
			w->routine_3 = 2 ;
			w->rate_x = 0xb0000 ;
			w->rate_gx = -0x10000 ;
			ef_dir_set( w, w->rl_flag ) ;
			pl_atck_set( w, 30 ) ;
		}
		else pl_atck_set( w, 14 ) ;
		break ;
	}
}

static void pl39_atck_cp1( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
}

static void pl39_atck_cp2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ) pl_move_x_dir( w ) ;
	if( w->cg_end_flag < 0 ) pl_crouch_set( w ) ;
}

static void pl39_atck_ck0( PLAYER_WORK *w )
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

static void pl39_atck_ck1( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
}

/****************************************************************/
/*			The jumping attacks									*/
/****************************************************************/
void pl39_jatck( PLAYER_WORK *w )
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
/*			The commands										*/
/****************************************************************/
void pl39_com_ck( PLAYER_WORK *w )
{
	if( sa_kick_ck( w ) ) return ;
	if( sa_dash_ck( w ) ) return ;
	if( throw_ck( w ) ) return ;
	if( roll_ck( w ) ) return ;
	if( sp3_ck( w ) ) return ;
	if( sp4_ck( w ) ) return ;
	if( sp5_ck( w ) ) return ;
	if( renda_ck( w ) ) return ;
	if( chouhatsu_ck( w ) ) return ;
	if( pl39_ex_ck( w ) ) return ;
}

/* 6321463214k, while his iron ball's dir is below 2 */
static int sa_kick_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;
	PLAYER_WORK *sw = w->shot_w ;

	if( com_6321463214k( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && sw->dir < 2 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 236321p */
static int sa_dash_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( com_236321p( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the punches pressed fast */
static int renda_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( com_renda_p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* back held, then forward with a punch */
static int roll_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( com_tame46p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 632146p */
static int throw_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( com_632146p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 63214k, while his iron ball's dir is below 2 */
static int sp3_ck( PLAYER_WORK *w )
{
	PLAYER_WORK *sw = w->shot_w ;
	COM_WORK *cw = &w->com_w[3] ;

	if( com_63214k( w, cw ) == 1 && sw->dir < 2 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 623k, the same */
static int sp4_ck( PLAYER_WORK *w )
{
	PLAYER_WORK *sw = w->shot_w ;
	COM_WORK *cw = &w->com_w[4] ;

	if( com_623k( w, cw ) == 1 && sw->dir < 2 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 41236k, the same */
static int sp5_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;
	PLAYER_WORK *sw = w->shot_w ;

	if( com_41236k( w, cw ) == 1 && sw->dir < 2 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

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

int pl39_ex_ck( PLAYER_WORK *w )
{
	if( w->gc_attack_ok == 1 && com_6mpmk( w ) == 1 && pl_ex_ok_ck( w ) == 1 ){
		w->pl_sp_kind = 9 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 1 ;
		pl_ex_set( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* whether a move can be cut short by another */
int pl39_cancel_ck( PLAYER_WORK *w )
{
	PLAYER_WORK *sw = w->shot_w ;

	switch( w->pl_sp_kind ){
	case 8 :
		w->atck_flag = 0 ;
	case 2 :
	case 1 :
	case 0 :
		return 1 ;
		break ;
	case 3 :
	case 4 :
	case 5 :
		if( sw->dir < 2 ) return 1 ;
		break ;
	case 6 :
		return pl_gauge_cancel_ck( w ) ;
		break ;
	case 7 :
		if( sw->dir < 2 ) return pl_gauge_cancel_ck( w ) ;
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl39_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl39_renda,
		pl39_roll,
		pl39_throw,
		pl39_sp3,
		pl39_sp4,
		pl39_sp5,
		pl39_sa_dash,
		pl39_sa_kick,
		pl39_chouhatsu,
		pl39_ex,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			The punches pressed fast: his shot, steered			*/
/*==============================================================*/
static void pl39_renda( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl39_renda0,
		pl39_renda1,
		pl39_renda2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl39_renda0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer0 = w->atck_level * 2 + 4 ;
	w->timer1 = 31 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 3 ) ;
}

static void pl39_renda1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->rate_x = 0x8000 ;
		shl39_shot_set( w, 1 ) ;
	}
}

/* led left and right with the stick until both punches are pressed */
static void pl39_renda2( PLAYER_WORK *w )
{
	if( -- w->timer1 == 0 ){
		if( -- w->timer0 == 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, w->atck_level + 6 ) ;
		}
		else w->timer1 = 31 ;
	}
	else {
		if( !w->cpu_flag ){
			if( com_pp( w ) == 1 ){
				w->routine_3 ++ ;
				pl_char_set( w, 2, w->atck_level + 6 ) ;
				pl_sound_set( w, 52 ) ;
				return ;
			}
			if( w->pad_sw.now & KEY_LEFT ) w->xyz.x.l -= w->rate_x ;
			if( w->pad_sw.now & KEY_RIGHT ) w->xyz.x.l += w->rate_x ;
		}
		pl_char_move( w ) ;
	}
}

/*==============================================================*/
/*			The rolling dash (back held, then forward)			*/
/*==============================================================*/
static void pl39_roll( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl39_roll0,
		pl39_roll1,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl39_roll0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		break ;
	case 1 :
		w->rate_x = 0x80000 ;
		w->rate_gx = -0x10000 ;
		break ;
	case 2 :
		w->rate_x = 0x100000 ;
		w->rate_gx = -0x20000 ;
		break ;
	}
	if( !w->rl_flag ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 12 ) ;
}

static void pl39_roll1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		pl_nml_set( w ) ;
		return ;
	}
	if( w->cg_type ) pl_move_x( w ) ;
}

/*==============================================================*/
/*			The throw by command (632146p)						*/
/*==============================================================*/
static void pl39_throw( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl39_throw0,
		pl39_throw1,
		pl39_throw2,
		pl39_throw3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl39_throw0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 11 ) ;
}

static void pl39_throw1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		if( pl_catch_ck( w, w->atck_level + 34 ) == 1 ){
			w->routine_3 ++ ;
			w->cg_type = 0 ;
			pl_atck_gauge_add( w, 4 ) ;
			w->timer0 = 8 ;
			pl_catch_em_set( w ) ;
			pl_catch_voice_set( w ) ;
			pl_sound_set( w, 8 ) ;
			pl_char_set( w, 2, 9 ) ;
			pl_catch_move( w ) ;
			return ;
		}
		w->routine_3 = 4 ;
	}
	pl_char_move( w ) ;
}

/* the opponent slammed from side to side, then thrown */
static void pl39_throw2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_catch_move( w ) ;
	if( w->cg_type ){
		if( -- w->timer0 ){
			if( w->cg_type == 2 ) ef_slam_set( w, -48, 0 ) ;
			else ef_slam_set( w, 48, 0 ) ;
			w->cg_type = 0 ;
			pl_catch_hit_set( w, w->atck_level + 34 ) ;
			pl_se_set( w, 53 ) ;
			pl_se_set( w, 5 ) ;
		}
		else {
			w->routine_3 ++ ;
			pl_se_set( w, 53 ) ;
			pl_se_set( w, 5 ) ;
			ef_slam_set( w, -48, 0 ) ;
			pl_char_set( w, 2, 10 ) ;
			pl_catch_set( w, w->atck_level + 37 ) ;
		}
	}
}

static void pl39_throw3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_crouch_set( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The kicks by 63214k, 623k and 41236k				*/
/*==============================================================*/
static void pl39_sp3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl39_sp3_0,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl39_sp3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, 19 ) ;
}

static void pl39_sp4( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl39_sp4_0,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl39_sp4_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, 17 ) ;
}

static void pl39_sp5( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl39_sp5_0,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl39_sp5_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, 18 ) ;
}

/*==============================================================*/
/*			The super combo by 236321p: a dash that grabs		*/
/*==============================================================*/
static void pl39_sa_dash( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl39_sa_dash0,
		pl39_sa_dash1,
		pl39_sa_dash2,
		pl39_sa_dash3,
		pl39_sa_dash4,
		pl39_sa_dash5,
		pl39_sa_dash6,
		pl39_sa_dash7,
		pl39_sa_dash8,
		pl39_sa_dash9,
		pl39_sa_dash10,
		pl39_sa_dash11,
		pl39_sa_dash12,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl39_sa_dash0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 20 ) ;
}

static void pl39_sa_dash1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 0, 146 ) ;
	}
	pl_char_move( w ) ;
}

/* the dash, longer by the level */
static void pl39_sa_dash2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
		switch( w->atck_level ){
		case 0 :
			w->timer0 = 10 ;
			break ;
		case 1 :
			w->timer0 = 20 ;
			break ;
		case 2 :
			w->timer0 = 30 ;
			break ;
		}
		w->rate_x = 0x60000 ;
		w->rate_gx = 0 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
	}
}

/* the opponent caught, or a hop at the dash's end */
static void pl39_sa_dash3( PLAYER_WORK *w )
{
	if( w->att_hit_ok == 1 ){
		w->routine_3 = 6 ;
		pl_char_set( w, 2, w->atck_level + 24 ) ;
		pl_catch_em_set( w ) ;
		pl_catch_move( w ) ;
	}
	else if( w->att_hit_ok < 0 || -- w->timer0 == 0 ){
		w->routine_3 ++ ;
		w->rate_y = 0x40000 ;
		w->rate_gy = -0x6000 ;
		w->rate_x = 0x20000 ;
		w->rate_gx = 0 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
		w->jump_flag = 1 ;
		pl_char_set( w, 2, 21 ) ;
	}
	else {
		pl_move_x( w ) ;
		pl_char_move( w ) ;
	}
}

static void pl39_sa_dash4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 22 ) ;
	}
}

static void pl39_sa_dash5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

/* the opponent held: at level 3 a throw, else one of four blows by chance */
static void pl39_sa_dash6( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->catch_flag ) pl_catch_set( w, 76 ) ;
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->timer1 = 0 ;
		shl39_ef_set( w, 4, 0 ) ;
	}
	if( w->cg_end_flag < 0 ){
		if( w->atck_level != 2 ){
			switch( random() & 3 ){
			case 0 :
				w->routine_3 = 7 ;
				w->rate_x = 0xb0000 ;
				w->rate_gx = -0x10000 ;
				ef_dir_set( w, w->rl_flag ) ;
				pl_char_set( w, 2, w->atck_level + 27 ) ;
				break ;
			case 1 :
				w->routine_3 = 8 ;
				w->rate_y = 0x80000 ;
				w->rate_gy = -0x6000 ;
				w->rate_x = 0x40000 ;
				w->rate_gx = 0 ;
				if( !w->rl_flag ) w->rate_x = -w->rate_x ;
				w->jump_flag = 1 ;
				pl_char_set( w, 2, w->atck_level + 29 ) ;
				break ;
			case 2 :
				w->routine_3 = 9 ;
				pl_char_set( w, 2, w->atck_level + 31 ) ;
				break ;
			case 3 :
				w->routine_3 = 10 ;
				w->rate_x = 0x80000 ;
				w->rate_gx = 0 ;
				pl_char_set( w, 2, w->atck_level + 33 ) ;
				break ;
			}
		}
		else {
			if( em->vitality < 0 ) goto miss ;
			if( pl_catch2_ck( w, 78 ) == 1 ){
				w->routine_3 = 11 ;
				w->timer0 = 4 ;
				pl_catch_em_set( w ) ;
				pl_char_set( w, 2, 35 ) ;
				pl_catch_move( w ) ;
				return ;
			}
miss : ;
			w->routine_3 = 9 ;
			pl_char_set( w, 2, 38 ) ;
		}
	}
}

static void pl39_sa_dash7( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ) pl_move_x_dir( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

static void pl39_sa_dash8( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 = 5 ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 23 ) ;
	}
}

static void pl39_sa_dash9( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

static void pl39_sa_dash10( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ) pl_move_x_dir( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

/* the level 3's throw, as the throw by command */
static void pl39_sa_dash11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_catch_move( w ) ;
	if( w->cg_type ){
		if( -- w->timer0 ){
			if( w->cg_type == 2 ) ef_slam_set( w, -48, 0 ) ;
			else ef_slam_set( w, 48, 0 ) ;
			w->cg_type = 0 ;
			pl_catch_hit_set( w, 73 ) ;
			pl_se_set( w, 53 ) ;
			pl_se_set( w, 5 ) ;
		}
		else {
			w->routine_3 ++ ;
			pl_se_set( w, 53 ) ;
			pl_se_set( w, 5 ) ;
			ef_slam_set( w, -48, 0 ) ;
			pl_char_set( w, 2, 36 ) ;
			pl_catch_set( w, 74 ) ;
		}
	}
}

static void pl39_sa_dash12( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

/*==============================================================*/
/*			The super combo by 6321463214k						*/
/*==============================================================*/
static void pl39_sa_kick( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl39_sa_kick0,
		pl39_sa_kick1,
		pl39_sa_kick2,
		pl39_sa_kick3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl39_sa_kick0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 15 ) ;
}

static void pl39_sa_kick1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 0, 64 ) ;
	}
	pl_char_move( w ) ;
}

static void pl39_sa_kick2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
		w->timer0 = 120 ;
	}
}

static void pl39_sa_kick3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer0 == 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 16 ) ;
	}
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl39_chouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl39_chouhatsu0,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl39_chouhatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
	pl_chouhatsu_set( w ) ;
	pl_char_set( w, 2, 0 ) ;
}

/*==============================================================*/
/*			The move with the medium punch and kick				*/
/*==============================================================*/
static void pl39_ex( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl39_ex0,
		pl39_ex1,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl39_ex0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0xb0000 ;
	w->rate_gx = -0x10000 ;
	ef_dir_set( w, w->rl_flag ) ;
	pl_char_set( w, 2, 37 ) ;
}

static void pl39_ex1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ) pl_move_x_dir( w ) ;
	if( w->cg_end_flag < 0 ) pl_crouch_set( w ) ;
}

/****************************************************************/
/*			The throws											*/
/****************************************************************/
void pl39_catch( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl39_catch0,
		pl39_catch1,
		pl39_catch2,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl39_catch0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( !w->catch_pk ) pl_char_set( w, 2, 1 ) ;
	else {
		w->rl_flag = w->rl_waza ;
		pl_char_set( w, 2, 2 ) ;
	}
}

static void pl39_catch1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->cg_type ){
		w->routine_3 ++ ;
		if( !w->catch_pk ){
			pl_catch_set( w, 32 ) ;
			ef_at_set( w, -80, 76 ) ;
		}
		else {
			w->prio_flag = -1 ;
			pl_catch_set( w, 33 ) ;
			em->muteki_keep_flag = 0 ;
		}
	}
	else pl_char_move( w ) ;
}

static void pl39_catch2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else pl_char_move( w ) ;
}
