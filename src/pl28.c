/* Todoh (character 40): his win poses, entrance, normal attacks, special moves and super combos,
   each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"

static void pl28_win0( PLAYER_WORK *w ) ;
static void pl28_win1( PLAYER_WORK *w ) ;
static void pl28_win2( PLAYER_WORK *w ) ;
static void pl28_win3( PLAYER_WORK *w ) ;
static void pl28_win4( PLAYER_WORK *w ) ;
static void pl28_appear0( PLAYER_WORK *w ) ;
static void pl28_appear1( PLAYER_WORK *w ) ;
static void pl28_appear2( PLAYER_WORK *w ) ;
static void pl28_appear3( PLAYER_WORK *w ) ;
static void pl28_nml_p00( PLAYER_WORK *w ) ;
static void pl40_atck_p1( PLAYER_WORK *w ) ;
static void pl28_nml_p02( PLAYER_WORK *w ) ;
static void pl28_nml_k00( PLAYER_WORK *w ) ;
static void pl40_atck_k1( PLAYER_WORK *w ) ;
static void pl28_nml_k02( PLAYER_WORK *w ) ;
static void pl28_sit_p00( PLAYER_WORK *w ) ;
static void pl40_atck_cp1( PLAYER_WORK *w ) ;
static void pl28_sit_p02( PLAYER_WORK *w ) ;
static void pl28_sit_k00( PLAYER_WORK *w ) ;
static void pl40_atck_ck1( PLAYER_WORK *w ) ;
static int cmd_sp_ate_ck( PLAYER_WORK *w ) ;
static int cmd_sp_singan_ck( PLAYER_WORK *w ) ;
static int cms_nml_ate_ck( PLAYER_WORK *w ) ;
static int cmd_vsa_ate_ck( PLAYER_WORK *w ) ;
static int cmd_yoroke_ck( PLAYER_WORK *w ) ;
static int cmd_provoke_ck( PLAYER_WORK *w ) ;
int cmd_gc28_ck( PLAYER_WORK *w ) ;
static void pl40_kuuga( PLAYER_WORK *w ) ;
static void pl28_sp00( PLAYER_WORK *w ) ;
static void pl28_sp01( PLAYER_WORK *w ) ;
static void pl40_up_kuuga( PLAYER_WORK *w ) ;
static void pl28_sp10( PLAYER_WORK *w ) ;
static void pl28_sp11( PLAYER_WORK *w ) ;
static void pl40_air_kuuga( PLAYER_WORK *w ) ;
static void pl28_sp20( PLAYER_WORK *w ) ;
static void pl28_sp21( PLAYER_WORK *w ) ;
static void pl28_sp22( PLAYER_WORK *w ) ;
static void pl28_sp23( PLAYER_WORK *w ) ;
static void pl28_sp3( PLAYER_WORK *w ) ;
static void pl28_sp30( PLAYER_WORK *w ) ;
static void pl28_sp31( PLAYER_WORK *w ) ;
static void pl28_sp32( PLAYER_WORK *w ) ;
static void pl28_sp4( PLAYER_WORK *w ) ;
static void pl28_sp40( PLAYER_WORK *w ) ;
static void pl28_sp41( PLAYER_WORK *w ) ;
static void pl28_sp42( PLAYER_WORK *w ) ;
static void pl28_sp43( PLAYER_WORK *w ) ;
static void pl28_sp5( PLAYER_WORK *w ) ;
static void pl28_sp50( PLAYER_WORK *w ) ;
static void pl28_sp51( PLAYER_WORK *w ) ;
static void pl28_sp52( PLAYER_WORK *w ) ;
static void pl28_sp53( PLAYER_WORK *w ) ;
static void pl28_sp54( PLAYER_WORK *w ) ;
static void pl28_sp55( PLAYER_WORK *w ) ;
static void pl28_sp56( PLAYER_WORK *w ) ;
static void pl28_sp6( PLAYER_WORK *w ) ;
static void pl28_sp60( PLAYER_WORK *w ) ;
static void pl40_ex( PLAYER_WORK *w ) ;
static void pl28_sp70( PLAYER_WORK *w ) ;
static void pl28_nage0( PLAYER_WORK *w ) ;
static void pl28_nage1( PLAYER_WORK *w ) ;
static void pl28_nage2( PLAYER_WORK *w ) ;

/****************************************************************/
/*			His effects											*/
/****************************************************************/
void pl28_init( PLAYER_WORK *w )
{
	efct28_set( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl28_win( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl28_win0,
		pl28_win1,
		pl28_win2,
		pl28_win3,
		pl28_win4,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl28_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl28_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose by the win; the third has an effect of his */
static void pl28_win2( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, w->win_no + 44 ) ;
	if( w->win_no == 2 ) pls28_set( w, 1 ) ;
}

/* the third pose waits for its cry */
static void pl28_win3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	switch( w->win_no ){
	case 2 :
		if( w->cg_type ){
			w->routine_3 ++ ;
			switch( Rnd() & 1 ){
			case 0 :
				w->timer0 = pl_speech( w, 7 ) ;
				break ;
			case 1 :
				w->timer0 = pl_speech( w, 8 ) ;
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

static void pl28_win4( PLAYER_WORK *w )
{
	if( -- w->timer0 <= 0 ) score_wait_wait( w ) ;
	else pl_char_move( w ) ;
}

/****************************************************************/
/*			The entrance, his own against Maki					*/
/****************************************************************/
void pl40_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl28_appear0,
		pl28_appear1,
		pl28_appear2,
		pl28_appear3,
	} ;
	PLAYER_WORK *em = w->em_w ;

	tbl[w->routine_3]( w ) ;
}

static void pl28_appear0( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->pl_index == Sys->winner && em->pl_type != PL_MAKI ){
		pl_to_normal( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	pl_char_set( w, 0, 36 ) ;
	pls28_set( w, 0 ) ;
}

static void pl28_appear1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( Sys->move_stop == 0 ){
		if( w->cg_type ){
			w->routine_3 ++ ;
			w->cg_type = 0 ;
			if( em->pl_type == PL_MAKI ) w->timer0 = pl_speech( w, 3 ) ;
			else {
				switch( Rnd() & 1 ){
				case 0 :
					w->timer0 = pl_speech( w, 0 ) ;
					break ;
				case 1 :
					w->timer0 = pl_speech( w, 1 ) ;
					break ;
				}
			}
		}
		pl_char_move( w ) ;
	}
}

/* until his cry is over */
static void pl28_appear2( PLAYER_WORK *w )
{
	if( w->timer0 ) w->timer0 -- ;
	if( w->timer0 == 0 && w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 80 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl28_appear3( PLAYER_WORK *w )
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
void pl28_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl28_nml_p00,
		pl40_atck_p1,
		pl28_nml_p02,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl28_nml_k00,
		pl40_atck_k1,
		pl28_nml_k02,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl28_sit_p00,
		pl40_atck_cp1,
		pl28_sit_p02,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl28_sit_k00,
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
static void pl28_nml_p00( PLAYER_WORK *w )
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
	pl_atck_nml( w, no ) ;
}

static void pl40_atck_p1( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/* the slide, its speed by the frame's mark */
static void pl28_nml_p02( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[] = { 0, 0x200000, 0x100000, -0x100000, -0x200000, 0, 0, 0 } ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		w->rate_x = spd_tbl[w->cg_prm] ;
		w->cg_prm = 0 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
		pl_rate_add_x( w ) ;
	}
}

/* the kicks, near and far; forward and the medium one, and the far heavy one slide */
static void pl28_nml_k00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_dist < 48 ) pl_atck_nml( w, 6 ) ;
		else pl_atck_nml( w, 7 ) ;
		break ;
	case 1 :
		if( w->atck_sw & KEY_FORWARD ){
			w->routine_3 = 2 ;
			pl_atck_nml( w, 30 ) ;
			w->low_atck_flag = 1 ;
			break ;
		}
		else if( w->em_dist < 50 ) pl_atck_nml( w, 8 ) ;
		else pl_atck_nml( w, 9 ) ;
		break ;
	case 2 :
		if( w->em_dist < 54 ) pl_atck_nml( w, 10 ) ;
		else {
			w->routine_3 = 2 ;
			w->rate_gx = 0 ;
			pl_atck_nml( w, 11 ) ;
		}
		break ;
	}
}

static void pl40_atck_k1( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl28_nml_k02( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[] = { 0, 0x100000, 0x80000, 0, 0, 0, 0, 0 } ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		w->rate_x = spd_tbl[w->cg_prm] ;
		w->cg_prm = 0 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
		pl_rate_add_x( w ) ;
	}
}

/* the crouching punches; the heavy one slides */
static void pl28_sit_p00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		pl_atck_nml( w, 12 ) ;
		break ;
	case 1 :
		pl_atck_nml( w, 13 ) ;
		break ;
	case 2 :
		w->routine_3 = 2 ;
		pl_atck_nml( w, 14 ) ;
		break ;
	}
}

static void pl40_atck_cp1( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

static void pl28_sit_p02( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
	else if( w->cg_prm ){
		w->rate_x = 0x100000 ;
		w->cg_prm = 0 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
		pl_rate_add_x( w ) ;
	}
}

static void pl28_sit_k00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		pl_atck_nml( w, 15 ) ;
		break ;
	case 1 :
		pl_atck_nml( w, 16 ) ;
		break ;
	case 2 :
		pl_atck_nml( w, 17 ) ;
		break ;
	}
}

static void pl40_atck_ck1( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
}

/****************************************************************/
/*			The jumping attacks									*/
/****************************************************************/
void pl28_jatck_set( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	if( !w->dir ){
		if( !w->atck_pk ){
			switch( w->atck_level ){
			case 0 :
				pl_atck_nml( w, 18 ) ;
				break ;
			case 1 :
				pl_atck_nml( w, 19 ) ;
				break ;
			case 2 :
				pl_atck_nml( w, 20 ) ;
				break ;
			}
		}
		else {
			switch( w->atck_level ){
			case 0 :
				pl_atck_nml( w, 21 ) ;
				break ;
			case 1 :
				pl_atck_nml( w, 22 ) ;
				break ;
			case 2 :
				pl_atck_nml( w, 23 ) ;
				break ;
			}
		}
	}
	else {
		if( !w->atck_pk ){
			switch( w->atck_level ){
			case 0 :
				pl_atck_nml( w, 24 ) ;
				break ;
			case 1 :
				pl_atck_nml( w, 25 ) ;
				break ;
			case 2 :
				pl_atck_nml( w, 26 ) ;
				break ;
			}
		}
		else {
			switch( w->atck_level ){
			case 0 :
				pl_atck_nml( w, 27 ) ;
				break ;
			case 1 :
				pl_atck_nml( w, 28 ) ;
				break ;
			case 2 :
				pl_atck_nml( w, 29 ) ;
				break ;
			}
		}
	}
}

/****************************************************************/
/*			The commands										*/
/****************************************************************/
void pl28_special_ck( PLAYER_WORK *w )
{
	if( cmd_sp_singan_ck( w ) ) return ;
	if( cmd_sp_ate_ck( w ) ) return ;
	if( cmd_vsa_ate_ck( w ) ) return ;
	if( cms_nml_ate_ck( w ) ) return ;
	if( cmd_yoroke_ck( w ) ) return ;
	if( cmd_provoke_ck( w ) ) return ;
	if( cmd_gc28_ck( w ) ) return ;
}

/* 236236p */
static int cmd_sp_ate_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( cmd_236236p_check( w, cw ) == 1 && !w->shot_out_cnt && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 236321p */
static int cmd_sp_singan_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( cmd_2363214p_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 0 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 236p, on the ground or in the air */
static int cms_nml_ate_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( cmd_236p_check( w, cw ) == 1 && w->shot_out_cnt == 0 ){
		if( !w->jump_flag ){
			if( pl_sp_ok_ck( w ) == 1 ){
				pl_special_set( w ) ;
				w->pl_sp_kind = 0 ;
				w->rl_flag = w->rl_waza ;
			}
			else return 0 ;
		}
		else {
			if( pl_sp_ok_ck2( w ) != 1 ) return 0 ;
			else {
				pl_special_set( w ) ;
				w->pl_sp_kind = 2 ;
			}
		}
		w->atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 623p */
static int cmd_vsa_ate_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( cmd_623p_check( w, cw ) == 1 && !w->shot_out_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 63214p */
static int cmd_yoroke_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( cmd_63214p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int cmd_provoke_ck( PLAYER_WORK *w )
{
	if( cmd_start_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->atck_flag = 0 ;
		w->rl_flag = w->rl_waza ;
		return 1 ;
	}
	return 0 ;
}

int cmd_gc28_ck( PLAYER_WORK *w )
{
	if( w->gc_attack_ok == 1 && cmd_gc_check( w ) == 1 && pl_sp_ok_ck3( w ) == 1 ){
		w->pl_sp_kind = 7 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 1 ;
		pl_gc_set( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* whether a move can be cut short by another */
int em28_special_ck( PLAYER_WORK *w )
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
		return em_super_ck( w ) ;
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
		pl28_sp3,
		pl28_sp4,
		pl28_sp5,
		pl28_sp6,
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
		pl28_sp00,
		pl28_sp01,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl28_sp00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 3 ) ;
}

static void pl28_sp01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		pshl28_set( w, 0, 0 ) ;
		pshl28_set( w, 0, 1 ) ;
		pshl28_set( w, 0, 2 ) ;
	}
}

/*==============================================================*/
/*			The Kuuga upward (623p)								*/
/*==============================================================*/
static void pl40_up_kuuga( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl28_sp10,
		pl28_sp11,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl28_sp10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 6 ) ;
}

static void pl28_sp11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		pshl28_set( w, 1, 0 ) ;
		pshl28_set( w, 1, 1 ) ;
		pshl28_set( w, 1, 2 ) ;
	}
}

/*==============================================================*/
/*			The Kuuga in the air								*/
/*==============================================================*/
static void pl40_air_kuuga( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl28_sp20,
		pl28_sp21,
		pl28_sp22,
		pl28_sp23,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl28_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 9 ) ;
}

static void pl28_sp21( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) w->routine_3 ++ ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		pshl28_set( w, 2, 0 ) ;
		pshl28_set( w, 2, 1 ) ;
		pshl28_set( w, 2, 2 ) ;
	}
}

/* the fall */
static void pl28_sp22( PLAYER_WORK *w )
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

static void pl28_sp23( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->atck_flag = 0 ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 12 ) ;
	}
}

/*==============================================================*/
/*			The throw by command (63214p)						*/
/*==============================================================*/
static void pl28_sp3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl28_sp30,
		pl28_sp31,
		pl28_sp32,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl28_sp30( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, w->atck_level + 13 ) ;
}

static void pl28_sp31( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		pl_to_normal( w ) ;
		return ;
	}
	if( w->cg_type ){
		w->cg_type = 0 ;
		if( pl_catch_ck( w, w->atck_level + 34 ) == 1 ){
			w->routine_3 ++ ;
			super_add( w, 4 ) ;
			ok_catch( w ) ;
			pl_char_set( w, 2, w->atck_level + 16 ) ;
			pl_catch_sd( w ) ;
			catch_hosei0( w ) ;
		}
	}
}

static void pl28_sp32( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		catch_out( w, w->atck_level + 34 ) ;
		pl_char_set( w, 2, w->atck_level + 19 ) ;
	}
	catch_hosei0( w ) ;
}

/*==============================================================*/
/*			The super combo of waves (236236p)					*/
/*==============================================================*/
static void pl28_sp4( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl28_sp40,
		pl28_sp41,
		pl28_sp42,
		pl28_sp43,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl28_sp40( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 22 ) ;
}

static void pl28_sp41( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_spcom_ef( w, 24, 126 ) ;
	}
	pl_char_move( w ) ;
}

static void pl28_sp42( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		super_time_set( w ) ;
	}
}

static void pl28_sp43( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		pshl28_set( w, 3, 0 ) ;
		pshl28_set( w, 3, 1 ) ;
		pshl28_set( w, 3, 2 ) ;
		pshl28_set( w, 3, 3 ) ;
		pshl28_set( w, 3, 4 ) ;
		pshl28_set( w, 3, 5 ) ;
	}
}

/*==============================================================*/
/*			The counter super combo (236321p)					*/
/*==============================================================*/
static void pl28_sp5( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl28_sp50,
		pl28_sp51,
		pl28_sp52,
		pl28_sp53,
		pl28_sp54,
		pl28_sp55,
		pl28_sp56,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl28_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 31 ) ;
}

static void pl28_sp51( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_spcom_ef( w, -32, 80 ) ;
	}
	pl_char_move( w ) ;
}

/* the stance, longer by the level */
static void pl28_sp52( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		super_time_set( w ) ;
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

static void pl28_sp53( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/* an attack caught */
static void pl28_sp54( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	w->routine_3 ++ ;
	em->hit_stop = 10 ;
	ok_catch( w ) ;
	pl_catch_sd( w ) ;
	pl_char_set( w, 2, w->atck_level + 25 ) ;
	ef_pgcancel_set( w, -42, 68 ) ;
}

static void pl28_sp55( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_hosei0( w ) ;
	}
}

static void pl28_sp56( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		ef_sp_gr_hit_set( w, -96, 0 ) ;
		catch_dm_calc( w, 46 ) ;
	}
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		catch_out( w, 40 ) ;
		w->all_hit_ok = 1 ;
		pl_char_set( w, 2, w->atck_level + 28 ) ;
		return ;
	}
	catch_hosei0( w ) ;
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl28_sp6( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl28_sp60,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl28_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 2, 0 ) ;
}

/*==============================================================*/
/*			The move with the medium punch and kick				*/
/*==============================================================*/
static void pl40_ex( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl28_sp70,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl28_sp70( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 32 ) ;
}

/****************************************************************/
/*			The throws											*/
/****************************************************************/
void pl28_nage( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl28_nage0,
		pl28_nage1,
		pl28_nage2,
	} ;

	tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl28_nage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( !w->catch_pk ){
		w->rl_flag ^= 1 ;
		pl_char_set( w, 2, 1 ) ;
	}
	else pl_char_set( w, 2, 2 ) ;
}

static void pl28_nage1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->cg_type ){
		w->routine_3 ++ ;
		if( !w->catch_pk ){
			catch_out( w, 32 ) ;
			ef_sp_gr_hit_set( em, 0, 0 ) ;
		}
		else {
			ef_phit_set( w, -56, 96 ) ;
			catch_out( w, 33 ) ;
		}
	}
	else pl_char_move( w ) ;
}

static void pl28_nage2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( !w->catch_pk ) w->rl_flag ^= 1 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}
