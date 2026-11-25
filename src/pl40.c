/* Todoh (character 40): his win poses, entrance, normal attacks, special moves and super combos,
   each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"

static void pl40_t3_0( PLAYER_WORK *w ) ;
static void pl40_t3_1( PLAYER_WORK *w ) ;
static void pl40_t3_2( PLAYER_WORK *w ) ;
static void pl40_t3_3( PLAYER_WORK *w ) ;
static void pl40_t3_4( PLAYER_WORK *w ) ;
static void pl40_appear_0( PLAYER_WORK *w ) ;
static void pl40_appear_1( PLAYER_WORK *w ) ;
static void pl40_appear_2( PLAYER_WORK *w ) ;
static void pl40_appear_3( PLAYER_WORK *w ) ;
static void pl40_atck_p0( PLAYER_WORK *w ) ;
static void pl40_atck_p1( PLAYER_WORK *w ) ;
static void pl40_atck_p2( PLAYER_WORK *w ) ;
static void pl40_atck_k0( PLAYER_WORK *w ) ;
static void pl40_atck_k1( PLAYER_WORK *w ) ;
static void pl40_atck_k2( PLAYER_WORK *w ) ;
static void pl40_atck_cp0( PLAYER_WORK *w ) ;
static void pl40_atck_cp1( PLAYER_WORK *w ) ;
static void pl40_atck_cp2( PLAYER_WORK *w ) ;
static void pl40_atck_ck0( PLAYER_WORK *w ) ;
static void pl40_atck_ck1( PLAYER_WORK *w ) ;
static int sa_kuuga_ck( PLAYER_WORK *w ) ;
static int sa_atemi_ck( PLAYER_WORK *w ) ;
static int kuuga_ck( PLAYER_WORK *w ) ;
static int up_kuuga_ck( PLAYER_WORK *w ) ;
static int throw_ck( PLAYER_WORK *w ) ;
static int chouhatsu_ck( PLAYER_WORK *w ) ;
int pl40_ex_ck( PLAYER_WORK *w ) ;
static void pl40_kuuga( PLAYER_WORK *w ) ;
static void pl40_kuuga0( PLAYER_WORK *w ) ;
static void pl40_kuuga1( PLAYER_WORK *w ) ;
static void pl40_up_kuuga( PLAYER_WORK *w ) ;
static void pl40_up_kuuga0( PLAYER_WORK *w ) ;
static void pl40_up_kuuga1( PLAYER_WORK *w ) ;
static void pl40_air_kuuga( PLAYER_WORK *w ) ;
static void pl40_air_kuuga0( PLAYER_WORK *w ) ;
static void pl40_air_kuuga1( PLAYER_WORK *w ) ;
static void pl40_air_kuuga2( PLAYER_WORK *w ) ;
static void pl40_air_kuuga3( PLAYER_WORK *w ) ;
static void pl40_throw( PLAYER_WORK *w ) ;
static void pl40_throw0( PLAYER_WORK *w ) ;
static void pl40_throw1( PLAYER_WORK *w ) ;
static void pl40_throw2( PLAYER_WORK *w ) ;
static void pl40_sa_kuuga( PLAYER_WORK *w ) ;
static void pl40_sa_kuuga0( PLAYER_WORK *w ) ;
static void pl40_sa_kuuga1( PLAYER_WORK *w ) ;
static void pl40_sa_kuuga2( PLAYER_WORK *w ) ;
static void pl40_sa_kuuga3( PLAYER_WORK *w ) ;
static void pl40_sa_atemi( PLAYER_WORK *w ) ;
static void pl40_sa_atemi0( PLAYER_WORK *w ) ;
static void pl40_sa_atemi1( PLAYER_WORK *w ) ;
static void pl40_sa_atemi2( PLAYER_WORK *w ) ;
static void pl40_sa_atemi3( PLAYER_WORK *w ) ;
static void pl40_sa_atemi4( PLAYER_WORK *w ) ;
static void pl40_sa_atemi5( PLAYER_WORK *w ) ;
static void pl40_sa_atemi6( PLAYER_WORK *w ) ;
static void pl40_chouhatsu( PLAYER_WORK *w ) ;
static void pl40_chouhatsu0( PLAYER_WORK *w ) ;
static void pl40_ex( PLAYER_WORK *w ) ;
static void pl40_ex0( PLAYER_WORK *w ) ;
static void pl40_catch0( PLAYER_WORK *w ) ;
static void pl40_catch1( PLAYER_WORK *w ) ;
static void pl40_catch2( PLAYER_WORK *w ) ;

/****************************************************************/
/*			His effects											*/
/****************************************************************/
void pl40_ef_set( PLAYER_WORK *w )
{
	shl40_ef_init( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl40_t3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl40_t3_0,
		pl40_t3_1,
		pl40_t3_2,
		pl40_t3_3,
		pl40_t3_4,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl40_t3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl40_t3_1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose by the win; the third has an effect of his */
static void pl40_t3_2( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, w->win_no + 44 ) ;
	if( w->win_no == 2 ) shl40_ef_set( w, 1 ) ;
}

/* the third pose waits for its cry */
static void pl40_t3_3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	switch( w->win_no ){
	case 2 :
		if( w->cg_type ){
			w->routine_3 ++ ;
			switch( random() & 1 ){
			case 0 :
				w->timer0 = pl_voice_set( w, 7 ) ;
				break ;
			case 1 :
				w->timer0 = pl_voice_set( w, 8 ) ;
				break ;
			}
		}
		break ;
	case 0 :
	case 1 :
	case 3 :
	case 4 :
	case 5 :
		w->routine_3 ++ ;
		w->timer0 = 0 ;
		break ;
	}
}

static void pl40_t3_4( PLAYER_WORK *w )
{
	if( -- w->timer0 <= 0 ) pl_act_end( w ) ;
	else pl_char_move( w ) ;
}

/****************************************************************/
/*			The entrance, his own against Maki					*/
/****************************************************************/
void pl40_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl40_appear_0,
		pl40_appear_1,
		pl40_appear_2,
		pl40_appear_3,
	} ;
	PLAYER_WORK *em = w->em_w ;

	tbl[w->routine_3]( w ) ;
}

static void pl40_appear_0( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->pl_index == Sys->winner && em->pl_type != PL_MAKI ){
		pl_nml_set( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	pl_char_set( w, 0, 36 ) ;
	shl40_ef_set( w, 0 ) ;
}

static void pl40_appear_1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( Sys->move_stop == 0 ){
		if( w->cg_type ){
			w->routine_3 ++ ;
			w->cg_type = 0 ;
			if( em->pl_type == PL_MAKI ) w->timer0 = pl_voice_set( w, 3 ) ;
			else {
				switch( random() & 1 ){
				case 0 :
					w->timer0 = pl_voice_set( w, 0 ) ;
					break ;
				case 1 :
					w->timer0 = pl_voice_set( w, 1 ) ;
					break ;
				}
			}
		}
		pl_char_move( w ) ;
	}
}

/* until his cry is over */
static void pl40_appear_2( PLAYER_WORK *w )
{
	if( w->timer0 ) w->timer0 -- ;
	if( w->timer0 == 0 && w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 80 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl40_appear_3( PLAYER_WORK *w )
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
void pl40_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl40_atck_p0,
		pl40_atck_p1,
		pl40_atck_p2,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl40_atck_k0,
		pl40_atck_k1,
		pl40_atck_k2,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl40_atck_cp0,
		pl40_atck_cp1,
		pl40_atck_cp2,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl40_atck_ck0,
		pl40_atck_ck1,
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

/* the punches, near and far; the far heavy one slides forward */
static void pl40_atck_p0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_dist < 32 ) no = 0 ;
		else no = 1 ;
		break ;
	case 1 :
		if( w->em_dist < 44 ) no = 2 ;
		else no = 3 ;
		break ;
	case 2 :
		if( w->em_dist < 58 ) no = 4 ;
		else {
			w->routine_3 = 2 ;
			no = 5 ;
			w->rate_gx = 0 ;
		}
		break ;
	}
	pl_atck_set( w, no ) ;
}

static void pl40_atck_p1( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
}

/* the slide, its speed by the frame's mark */
static void pl40_atck_p2( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[] = { 0, 0x200000, 0x100000, -0x100000, -0x200000, 0, 0, 0 } ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		w->rate_x = spd_tbl[w->cg_prm] ;
		w->cg_prm = 0 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
		pl_move_x( w ) ;
	}
}

/* the kicks, near and far; forward and the medium one, and the far heavy one slide */
static void pl40_atck_k0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_dist < 48 ) pl_atck_set( w, 6 ) ;
		else pl_atck_set( w, 7 ) ;
		break ;
	case 1 :
		if( w->atck_sw & KEY_FORWARD ){
			w->routine_3 = 2 ;
			pl_atck_set( w, 30 ) ;
			w->low_atck_flag = 1 ;
			break ;
		}
		else if( w->em_dist < 50 ) pl_atck_set( w, 8 ) ;
		else pl_atck_set( w, 9 ) ;
		break ;
	case 2 :
		if( w->em_dist < 54 ) pl_atck_set( w, 10 ) ;
		else {
			w->routine_3 = 2 ;
			w->rate_gx = 0 ;
			pl_atck_set( w, 11 ) ;
		}
		break ;
	}
}

static void pl40_atck_k1( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
}

static void pl40_atck_k2( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[] = { 0, 0x100000, 0x80000, 0, 0, 0, 0, 0 } ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		w->rate_x = spd_tbl[w->cg_prm] ;
		w->cg_prm = 0 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
		pl_move_x( w ) ;
	}
}

/* the crouching punches; the heavy one slides */
static void pl40_atck_cp0( PLAYER_WORK *w )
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
		w->routine_3 = 2 ;
		pl_atck_set( w, 14 ) ;
		break ;
	}
}

static void pl40_atck_cp1( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
}

static void pl40_atck_cp2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_crouch_set( w ) ;
	else if( w->cg_prm ){
		w->rate_x = 0x100000 ;
		w->cg_prm = 0 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
		pl_move_x( w ) ;
	}
}

static void pl40_atck_ck0( PLAYER_WORK *w )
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

static void pl40_atck_ck1( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
}

/****************************************************************/
/*			The jumping attacks									*/
/****************************************************************/
void pl40_jatck( PLAYER_WORK *w )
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
void pl40_com_ck( PLAYER_WORK *w )
{
	if( sa_atemi_ck( w ) ) return ;
	if( sa_kuuga_ck( w ) ) return ;
	if( up_kuuga_ck( w ) ) return ;
	if( kuuga_ck( w ) ) return ;
	if( throw_ck( w ) ) return ;
	if( chouhatsu_ck( w ) ) return ;
	if( pl40_ex_ck( w ) ) return ;
}

/* 236236p */
static int sa_kuuga_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( com_236236p( w, cw ) == 1 && !w->shot_out_cnt && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 236321p */
static int sa_atemi_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( com_236321p( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 0 ;
		pl_sa_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 236p, on the ground or in the air */
static int kuuga_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( com_236p( w, cw ) == 1 && w->shot_out_cnt == 0 ){
		if( !w->jump_flag ){
			if( pl_sp_ok_ck( w ) == 1 ){
				pl_sp_set( w ) ;
				w->pl_sp_kind = 0 ;
				w->rl_flag = w->rl_waza ;
			}
			else return 0 ;
		}
		else {
			if( pl_jsp_ok_ck( w ) != 1 ) return 0 ;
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

/* 623p */
static int up_kuuga_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( com_623p( w, cw ) == 1 && !w->shot_out_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 63214p */
static int throw_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( com_63214p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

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

int pl40_ex_ck( PLAYER_WORK *w )
{
	if( w->gc_attack_ok == 1 && com_6mpmk( w ) == 1 && pl_ex_ok_ck( w ) == 1 ){
		w->pl_sp_kind = 7 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 1 ;
		pl_ex_set( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* whether a move can be cut short by another */
int pl40_cancel_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 6 :
		w->atck_flag = 0 ;
	case 3 :
		return 1 ;
		break ;
	case 2 :
		if( !w->jump_flag ) break ;
	case 1 :
	case 0 :
		if( !w->shot_out_cnt ) return 1 ;
		else break ;
	case 5 :
		if( w->shot_out_cnt != 0 ) break ;
	case 4 :
		return pl_gauge_cancel_ck( w ) ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl40_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl40_kuuga,
		pl40_up_kuuga,
		pl40_air_kuuga,
		pl40_throw,
		pl40_sa_kuuga,
		pl40_sa_atemi,
		pl40_chouhatsu,
		pl40_ex,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			The Kuuga, his waves along the ground				*/
/*==============================================================*/
static void pl40_kuuga( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl40_kuuga0,
		pl40_kuuga1,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl40_kuuga0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 3 ) ;
}

static void pl40_kuuga1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		shl40_shot_set( w, 0, 0 ) ;
		shl40_shot_set( w, 0, 1 ) ;
		shl40_shot_set( w, 0, 2 ) ;
	}
}

/*==============================================================*/
/*			The Kuuga upward (623p)								*/
/*==============================================================*/
static void pl40_up_kuuga( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl40_up_kuuga0,
		pl40_up_kuuga1,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl40_up_kuuga0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 6 ) ;
}

static void pl40_up_kuuga1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		shl40_shot_set( w, 1, 0 ) ;
		shl40_shot_set( w, 1, 1 ) ;
		shl40_shot_set( w, 1, 2 ) ;
	}
}

/*==============================================================*/
/*			The Kuuga in the air								*/
/*==============================================================*/
static void pl40_air_kuuga( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl40_air_kuuga0,
		pl40_air_kuuga1,
		pl40_air_kuuga2,
		pl40_air_kuuga3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl40_air_kuuga0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 9 ) ;
}

static void pl40_air_kuuga1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) w->routine_3 ++ ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		shl40_shot_set( w, 2, 0 ) ;
		shl40_shot_set( w, 2, 1 ) ;
		shl40_shot_set( w, 2, 2 ) ;
	}
}

/* the fall */
static void pl40_air_kuuga2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ){
		w->routine_3 ++ ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x20000 ;
		w->rate_gy = -0x6000 ;
	}
}

static void pl40_air_kuuga3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->atck_flag = 0 ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 12 ) ;
	}
}

/*==============================================================*/
/*			The throw by command (63214p)						*/
/*==============================================================*/
static void pl40_throw( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl40_throw0,
		pl40_throw1,
		pl40_throw2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl40_throw0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, w->atck_level + 13 ) ;
}

static void pl40_throw1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		pl_nml_set( w ) ;
		return ;
	}
	if( w->cg_type ){
		w->cg_type = 0 ;
		if( pl_catch_ck( w, w->atck_level + 34 ) == 1 ){
			w->routine_3 ++ ;
			pl_atck_gauge_add( w, 4 ) ;
			pl_catch_em_set( w ) ;
			pl_char_set( w, 2, w->atck_level + 16 ) ;
			pl_catch_voice_set( w ) ;
			pl_catch_move( w ) ;
		}
	}
}

static void pl40_throw2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		pl_catch_set( w, w->atck_level + 34 ) ;
		pl_char_set( w, 2, w->atck_level + 19 ) ;
	}
	pl_catch_move( w ) ;
}

/*==============================================================*/
/*			The super combo of waves (236236p)					*/
/*==============================================================*/
static void pl40_sa_kuuga( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl40_sa_kuuga0,
		pl40_sa_kuuga1,
		pl40_sa_kuuga2,
		pl40_sa_kuuga3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl40_sa_kuuga0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 22 ) ;
}

static void pl40_sa_kuuga1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 24, 126 ) ;
	}
	pl_char_move( w ) ;
}

static void pl40_sa_kuuga2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

static void pl40_sa_kuuga3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		shl40_shot_set( w, 3, 0 ) ;
		shl40_shot_set( w, 3, 1 ) ;
		shl40_shot_set( w, 3, 2 ) ;
		shl40_shot_set( w, 3, 3 ) ;
		shl40_shot_set( w, 3, 4 ) ;
		shl40_shot_set( w, 3, 5 ) ;
	}
}

/*==============================================================*/
/*			The counter super combo (236321p)					*/
/*==============================================================*/
static void pl40_sa_atemi( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl40_sa_atemi0,
		pl40_sa_atemi1,
		pl40_sa_atemi2,
		pl40_sa_atemi3,
		pl40_sa_atemi4,
		pl40_sa_atemi5,
		pl40_sa_atemi6,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl40_sa_atemi0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 31 ) ;
}

static void pl40_sa_atemi1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -32, 80 ) ;
	}
	pl_char_move( w ) ;
}

/* the stance, longer by the level */
static void pl40_sa_atemi2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
		w->muteki_timer = 0 ;
		switch( w->atck_level ){
		case 0 :
			w->cg_ctr = 20 ;
			break ;
		case 1 :
			w->cg_ctr = 30 ;
			break ;
		case 2 :
			w->cg_ctr = 40 ;
			break ;
		}
	}
}

static void pl40_sa_atemi3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

/* an attack caught */
static void pl40_sa_atemi4( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	w->routine_3 ++ ;
	em->hit_stop = 10 ;
	pl_catch_em_set( w ) ;
	pl_catch_voice_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 25 ) ;
	ef_atemi_set( w, -42, 68 ) ;
}

static void pl40_sa_atemi5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pl_catch_move( w ) ;
	}
}

static void pl40_sa_atemi6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		ef_slam_set( w, -96, 0 ) ;
		pl_catch_hit_set( w, 46 ) ;
	}
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_catch_set( w, 40 ) ;
		w->all_hit_ok = 1 ;
		pl_char_set( w, 2, w->atck_level + 28 ) ;
		return ;
	}
	pl_catch_move( w ) ;
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl40_chouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl40_chouhatsu0,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl40_chouhatsu0( PLAYER_WORK *w )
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
static void pl40_ex( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl40_ex0,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl40_ex0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 32 ) ;
}

/****************************************************************/
/*			The throws											*/
/****************************************************************/
void pl40_catch( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl40_catch0,
		pl40_catch1,
		pl40_catch2,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl40_catch0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( !w->catch_pk ){
		w->rl_flag ^= 1 ;
		pl_char_set( w, 2, 1 ) ;
	}
	else pl_char_set( w, 2, 2 ) ;
}

static void pl40_catch1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->cg_type ){
		w->routine_3 ++ ;
		if( !w->catch_pk ){
			pl_catch_set( w, 32 ) ;
			ef_slam_set( em, 0, 0 ) ;
		}
		else {
			ef_at_set( w, -56, 96 ) ;
			pl_catch_set( w, 33 ) ;
		}
	}
	else pl_char_move( w ) ;
}

static void pl40_catch2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( !w->catch_pk ) w->rl_flag ^= 1 ;
		pl_nml_set( w ) ;
	}
	else pl_char_move( w ) ;
}
