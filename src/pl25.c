/* Rugal (character 25): his win poses, entrance, normal attacks, special moves, super combos and
   throws, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl25_def.h"

static void pl25_t3_0( PLAYER_WORK *w ) ;
static void pl25_t3_1( PLAYER_WORK *w ) ;
static void pl25_t3_2( PLAYER_WORK *w ) ;
static void pl25_t3_3( PLAYER_WORK *w ) ;
static void pl25_appear_0( PLAYER_WORK *w ) ;
static void pl25_appear_1( PLAYER_WORK *w ) ;
static void pl25_appear03_0( PLAYER_WORK *w ) ;
static void pl25_appear03_1( PLAYER_WORK *w ) ;
static void pl25_appear10_0( PLAYER_WORK *w ) ;
static void pl25_appear10_1( PLAYER_WORK *w ) ;
static void pl25_appear26_0( PLAYER_WORK *w ) ;
static void pl25_appear26_1( PLAYER_WORK *w ) ;
static void pl25_atck_p0( PLAYER_WORK *w ) ;
static void pl25_atck_k0( PLAYER_WORK *w ) ;
static void pl25_atck_cp0( PLAYER_WORK *w ) ;
static void pl25_atck_ck0( PLAYER_WORK *w ) ;
int pl25_ex_ck( PLAYER_WORK *w ) ;
static int kaiser_ck( PLAYER_WORK *w ) ;
static int sp9_ck( PLAYER_WORK *w ) ;
static int gigantic_ck( PLAYER_WORK *w ) ;
static int genocide_ck( PLAYER_WORK *w ) ;
static int barrier_ck( PLAYER_WORK *w ) ;
static int sp6_ck( PLAYER_WORK *w ) ;
static int godpress_ck( PLAYER_WORK *w ) ;
static int reppu_ck( PLAYER_WORK *w ) ;
static int chouhatsu_ck( PLAYER_WORK *w ) ;
static void pl25_reppu( PLAYER_WORK *w ) ;
static void pl25_reppu0( PLAYER_WORK *w ) ;
static void pl25_reppu1( PLAYER_WORK *w ) ;
static void pl25_kaiser( PLAYER_WORK *w ) ;
static void pl25_kaiser0( PLAYER_WORK *w ) ;
static void pl25_kaiser1( PLAYER_WORK *w ) ;
static void pl25_kaiser2( PLAYER_WORK *w ) ;
static void pl25_kaiser3( PLAYER_WORK *w ) ;
static void pl25_barrier( PLAYER_WORK *w ) ;
static void pl25_barrier0( PLAYER_WORK *w ) ;
static void pl25_barrier1( PLAYER_WORK *w ) ;
static void pl25_barrier2( PLAYER_WORK *w ) ;
static void pl25_genocide( PLAYER_WORK *w ) ;
static void pl25_genocide0( PLAYER_WORK *w ) ;
static void pl25_genocide1( PLAYER_WORK *w ) ;
static void pl25_genocide2( PLAYER_WORK *w ) ;
static void pl25_godpress( PLAYER_WORK *w ) ;
static void pl25_godpress0( PLAYER_WORK *w ) ;
static void pl25_godpress1( PLAYER_WORK *w ) ;
static void pl25_godpress2( PLAYER_WORK *w ) ;
static void pl25_godpress5( PLAYER_WORK *w ) ;
static void pl25_godpress6( PLAYER_WORK *w ) ;
static void pl25_sp5( PLAYER_WORK *w ) ;
static void pl25_sp5_0( PLAYER_WORK *w ) ;
static void pl25_sp5_1( PLAYER_WORK *w ) ;
static void pl25_sp5_2( PLAYER_WORK *w ) ;
static void pl25_sp5_3( PLAYER_WORK *w ) ;
static void pl25_sp6( PLAYER_WORK *w ) ;
static void pl25_sp6_0( PLAYER_WORK *w ) ;
static void pl25_sp6_1( PLAYER_WORK *w ) ;
static void pl25_sp6_2( PLAYER_WORK *w ) ;
static void pl25_gigantic( PLAYER_WORK *w ) ;
static void pl25_gigantic0( PLAYER_WORK *w ) ;
static void pl25_gigantic1( PLAYER_WORK *w ) ;
static void pl25_gigantic2( PLAYER_WORK *w ) ;
static void pl25_gigantic3( PLAYER_WORK *w ) ;
static void pl25_gigantic4( PLAYER_WORK *w ) ;
static void pl25_gigantic7( PLAYER_WORK *w ) ;
static void pl25_gigantic8( PLAYER_WORK *w ) ;
static void pl25_gigantic9( PLAYER_WORK *w ) ;
static void pl25_gigantic10( PLAYER_WORK *w ) ;
static void pl25_gigantic11( PLAYER_WORK *w ) ;
static void pl25_sp8( PLAYER_WORK *w ) ;
static void pl25_sp8_0( PLAYER_WORK *w ) ;
static void pl25_sp8_1( PLAYER_WORK *w ) ;
static void pl25_sp8_2( PLAYER_WORK *w ) ;
static void pl25_sp8_4( PLAYER_WORK *w ) ;
static void pl25_sp9( PLAYER_WORK *w ) ;
static void pl25_sp9_0( PLAYER_WORK *w ) ;
static void pl25_sp9_1( PLAYER_WORK *w ) ;
static void pl25_sp9_2( PLAYER_WORK *w ) ;
static void pl25_sp9_3( PLAYER_WORK *w ) ;
static void pl25_sp9_4( PLAYER_WORK *w ) ;
static void pl25_sp9_5( PLAYER_WORK *w ) ;
static void pl25_sp9_7( PLAYER_WORK *w ) ;
static void pl25_chouhatsu( PLAYER_WORK *w ) ;
static void pl25_chouhatsu0( PLAYER_WORK *w ) ;
static void pl25_ex( PLAYER_WORK *w ) ;
static void pl25_ex0( PLAYER_WORK *w ) ;
static void pl25_ex1( PLAYER_WORK *w ) ;
static void pl25_ex2( PLAYER_WORK *w ) ;
static void pl25_catch0_0( PLAYER_WORK *w ) ;
static void pl25_catch0_1( PLAYER_WORK *w ) ;
static void pl25_catch0_2( PLAYER_WORK *w ) ;
static void pl25_catch1_0( PLAYER_WORK *w ) ;
static void pl25_catch1_1( PLAYER_WORK *w ) ;

/****************************************************************/
/*			His effects											*/
/****************************************************************/
void pl25_ef_set( PLAYER_WORK *w )
{
	w->blade_flag = 1 ;
	shl25_ef_init( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl25_t3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl25_t3_0,
		pl25_t3_1,
		pl25_t3_2,
		pl25_t3_3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl25_t3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl25_t3_1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by the win's kind */
static void pl25_t3_2( PLAYER_WORK *w )
{
	static Uint8 win_tbl[16] = {
		0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3,
	} ;

	w->routine_3 ++ ;
	pl_char_set( w, 0, win_tbl[w->win_no] + 44 ) ;
}

static void pl25_t3_3( PLAYER_WORK *w )
{
	pl_act_end( w ) ;
}

/****************************************************************/
/*			The entrance: his own, and others against Guile		*/
/*			(but on stage 8), Sagat and Vice					*/
/****************************************************************/
void pl25_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl25_appear_0,
		pl25_appear_1,
	} ;
	static void ( *tbl03[] )( PLAYER_WORK *w ) = {
		pl25_appear03_0,
		pl25_appear03_1,
	} ;
	static void ( *tbl10[] )( PLAYER_WORK *w ) = {
		pl25_appear10_0,
		pl25_appear10_1,
	} ;
	static void ( *tbl26[] )( PLAYER_WORK *w ) = {
		pl25_appear26_0,
		pl25_appear26_1,
	} ;
	PLAYER_WORK *em = w->em_w ;

	switch( em->pl_type ){
	case PL_BISON :
		tbl10[w->routine_3]( w ) ;
		break ;
	case PL_VICE :
		tbl26[w->routine_3]( w ) ;
		break ;
	case PL_GUILE :
		if( stage_no != 8 ){
			tbl03[w->routine_3]( w ) ;
			break ;
		}
	default :
		if( w->pl_index == Sys->winner ) pl_nml_set( w ) ;
		else tbl[w->routine_3]( w ) ;
		break ;
	}
}

static void pl25_appear_0( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	w->routine_3 ++ ;
	shl25_ef_set( w, 2 ) ;
	if( ( random() & 1 ) == 1 || em->pl_sex == 1 ) pl_char_set( w, 0, 36 ) ;
	else pl_char_set( w, 0, 81 ) ;
}

static void pl25_appear_1( PLAYER_WORK *w )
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

/* against Guile: blows into the air */
static void pl25_appear03_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	shl25_ef_set( w, 0 ) ;
	pl_char_set( w, 0, 82 ) ;
}

static void pl25_appear03_1( PLAYER_WORK *w )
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
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 1 ) w->cg_type = 0 ;
		if( w->cg_type == 2 ){
			ef_blow_set( w, -96, 0 ) ;
			ef_blow_set( w, -80, 80 ) ;
			w->cg_type = 0 ;
		}
		if( w->cg_type == 3 ){
			ef_blow_set( w, -96, 48 ) ;
			ef_blow_set( w, -112, 32 ) ;
			w->cg_type = 0 ;
		}
		if( w->cg_type == 4 ){
			ef_blow_set( w, -96, 80 ) ;
			ef_blow_set( w, -80, 32 ) ;
			w->cg_type = 0 ;
		}
		if( w->cg_type == 5 ){
			ef_spark2_set( w, -8, 64 ) ;
			w->cg_type = 0 ;
			pl_hit_se_set( w ) ;
		}
	}
}

/* against Sagat */
static void pl25_appear10_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	shl25_ef_set( w, 3 ) ;
	pl_char_set( w, 0, 83 ) ;
	w->timer1 = 0 ;
}

static void pl25_appear10_1( PLAYER_WORK *w )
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
	else {
		pl_char_move( w ) ;
		if( w->cg_type ) w->timer1 = 1 ;
	}
}

/* against Vice */
static void pl25_appear26_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 80 ) ;
}

static void pl25_appear26_1( PLAYER_WORK *w )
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

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl25_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl25_atck_p0,
		pl_atck_wait,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl25_atck_k0,
		pl_atck_wait,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl25_atck_cp0,
		pl_atck_wait,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl25_atck_ck0,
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

/* the punches, near and far */
static void pl25_atck_p0( PLAYER_WORK *w )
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
		else no = 5 ;
		break ;
	}
	pl_atck_set( w, no ) ;
}

/* the kicks, near and far */
static void pl25_atck_k0( PLAYER_WORK *w )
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
		if( w->em_dist < 46 ) no = 10 ;
		else no = 11 ;
		break ;
	}
	pl_atck_set( w, no ) ;
}

static void pl25_atck_cp0( PLAYER_WORK *w )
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

static void pl25_atck_ck0( PLAYER_WORK *w )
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

/* in the air */
void pl25_jatck( PLAYER_WORK *w )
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
void pl25_com_ck( PLAYER_WORK *w )
{
	if( kaiser_ck( w ) ) return ;
	if( gigantic_ck( w ) ) return ;
	if( sp9_ck( w ) ) return ;
	if( genocide_ck( w ) ) return ;
	if( barrier_ck( w ) ) return ;
	if( godpress_ck( w ) ) return ;
	if( sp6_ck( w ) ) return ;
	if( reppu_ck( w ) ) return ;
	if( chouhatsu_ck( w ) ) return ;
	if( pl25_ex_ck( w ) ) return ;
}

int pl25_ex_ck( PLAYER_WORK *w )
{
	if( w->gc_attack_ok == 1 && com_6mpmk( w ) == 1 && pl_ex_ok_ck( w ) == 1 ){
		w->pl_sp_kind = 11 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 1 ;
		pl_ex_set( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Kaiser Wave */
static int kaiser_ck( PLAYER_WORK *w )
{
	PL25_LOCAL *lw = PL25_LW( w ) ;
	COM_WORK *cw = &w->com_w[1] ;

	if( com_641236p( w, cw ) == 1 && !w->shot_out_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		lw->unk_3ca = 0 ;
		return 1 ;
	}
	return 0 ;
}

static int sp9_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[9] ;

	if( com_236236k2( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 9 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Gigantic Pressure */
static int gigantic_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;

	if( com_236321p( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Genocide Cutter */
static int genocide_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( com_623k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Dark Barrier */
static int barrier_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( com_41236k( w, cw ) == 1 && !w->shot_out_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* in the air */
static int sp6_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( w->jump_flag && com_236p( w, cw ) == 1 && !pl_land_y_ck( w, -24 ) && !w->shot_out_cnt
	 && pl_jsp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the God Press */
static int godpress_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( com_63214p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Reppuken */
static int reppu_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( com_236p( w, cw ) == 1 && !w->shot_out_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 0 ;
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
		w->pl_sp_kind = 10 ;
		w->atck_flag = 0 ;
		w->rl_flag = w->rl_waza ;
		return 1 ;
	}
	return 0 ;
}

/* whether a move can be cancelled into another */
int pl25_cancel_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 10 :
		w->atck_flag = 0 ;
	case 3 :
	case 4 :
		return 1 ;
	default :
		break ;
	case 1 :
	case 0 :
	case 2 :
		if( w->shot_out_cnt != 0 ) break ;
		return 1 ;
	case 8 :
	case 5 :
		break ;
	case 6 :
		if( w->jump_flag != 0 ) return 1 ;
		break ;
	case 9 :
	case 7 :
		return pl_gauge_cancel_ck( w ) ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves and super combos					*/
/****************************************************************/
void pl25_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl25_reppu,
		pl25_kaiser,
		pl25_barrier,
		pl25_genocide,
		pl25_godpress,
		pl25_sp5,
		pl25_sp6,
		pl25_gigantic,
		pl25_sp8,
		pl25_sp9,
		pl25_chouhatsu,
		pl25_ex,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			The Reppuken										*/
/*==============================================================*/
static void pl25_reppu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl25_reppu0,
		pl25_reppu1,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl25_reppu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level ) ;
}

static void pl25_reppu1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		pl_nml_set( w ) ;
		return ;
	}
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		shl25_shot_set( w, 0 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			The Kaiser Wave: charged while its button is held	*/
/*==============================================================*/
static void pl25_kaiser( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl25_kaiser0,
		pl25_kaiser1,
		pl25_kaiser2,
		pl25_kaiser3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl25_kaiser0( PLAYER_WORK *w )
{
	PL25_LOCAL *lw = PL25_LW( w ) ;

	w->routine_3 ++ ;
	w->yoke_ng_flag = 1 ;
	lw->sp_timer = 0 ;
	lw->kaiser_level = 0 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, 3 ) ;
}

static void pl25_kaiser1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 4 ) ;
	}
	else pl_char_move( w ) ;
}

/* the charge: a level every 50 frames, up to 2, till the button is let go */
static void pl25_kaiser2( PLAYER_WORK *w )
{
	PL25_LOCAL *lw = PL25_LW( w ) ;
	int end = 0 ;

	if( !w->cpu_flag ){
		lw->sp_timer ++ ;
		if( lw->sp_timer == 50 ){
			lw->kaiser_level ++ ;
			lw->sp_timer = 0 ;
			if( lw->kaiser_level >= 3 ){
				lw->kaiser_level = 2 ;
				end = 1 ;
			}
			pl_char_set( w, 2, lw->kaiser_level + 4 ) ;
		}
		switch( w->atck_level ){
		case 0 :
			if( w->rl_sw.now & KEY_LP ) break ;
			end = 1 ;
			break ;
		case 1 :
			if( w->rl_sw.now & KEY_MP ) break ;
			else end = 1 ;
			break ;
		case 2 :
			if( w->rl_sw.now & KEY_HP ) break ;
			end = 1 ;
			break ;
		}
	}
	else end = 1 ;
	if( end ){
		w->routine_3 ++ ;
		w->atck_level = lw->kaiser_level ;
		w->yoke_ng_flag = 0 ;
		w->atck_flag = 1 ;
		pl_char_set( w, 2, 7 ) ;
	}
	pl_char_move( w ) ;
}

static void pl25_kaiser3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) w->routine_3 ++ ;
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 1 ){
			w->cg_type = 0 ;
			shl25_shot_set( w, 1 ) ;
		}
	}
}

/*==============================================================*/
/*			The Dark Barrier: a shot, held till it is gone		*/
/*==============================================================*/
static void pl25_barrier( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl25_barrier0,
		pl25_barrier1,
		pl25_barrier2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl25_barrier0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 8 ) ;
}

static void pl25_barrier1( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		shl25_shot_set( w, 2 ) ;
	}
	pl_char_move( w ) ;
}

static void pl25_barrier2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->ef_w ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 11 ) ;
	}
}

/*==============================================================*/
/*			The Genocide Cutter									*/
/*==============================================================*/
static void pl25_genocide( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl25_genocide0,
		pl25_genocide1,
		pl25_genocide2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl25_genocide0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x8000 ;
		w->rate_y = 0x50000 ;
		break ;
	case 1 :
		w->rate_x = 0xc000 ;
		w->rate_y = 0x70000 ;
		break ;
	case 2 :
		w->rate_x = 0x10000 ;
		w->rate_y = 0x90000 ;
		break ;
	}
	w->rate_gx = 0 ;
	w->rate_gy = -0x6000 ;
	pl_char_set( w, 2, w->atck_level + 14 ) ;
}

static void pl25_genocide1( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->jump_flag = 1 ;
		pl_move_dir( w ) ;
		if( w->rate_y <= 0 ){
			w->routine_3 ++ ;
			w->rate_x = 0x8000 ;
			pl_char_set( w, 2, w->atck_level + 17 ) ;
		}
	}
	pl_char_move( w ) ;
}

static void pl25_genocide2( PLAYER_WORK *w )
{
	pl_move_dir( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_char_set( w, 2, w->atck_level + 20 ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			The God Press: a rush that grabs and carries the	*/
/*			opponent into the screen's side						*/
/*==============================================================*/
static void pl25_godpress( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl25_godpress0,
		pl25_godpress1,
		pl25_godpress2,
		pl_sp_end,
		pl_sp_end,
		pl25_godpress5,
		pl25_godpress6,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl25_godpress0( PLAYER_WORK *w )
{
	PL25_LOCAL *lw = PL25_LW( w ) ;

	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x60000 ;
		lw->sp_timer = 30 ;
		break ;
	case 1 :
		w->rate_x = 0x70000 ;
		lw->sp_timer = 45 ;
		break ;
	case 2 :
		w->rate_x = 0x80000 ;
		lw->sp_timer = 60 ;
		break ;
	}
	w->rate_gx = 0 ;
	pl_spd_dir_set( w ) ;
	pl_char_set( w, 2, 23 ) ;
}

static void pl25_godpress1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 24 ) ;
		pl_move_x( w ) ;
	}
	else pl_char_move( w ) ;
}

/* the rush: the grab (on to step 5), or a stop at the end of its time, a wall or
   when it is blocked (on to step 6) */
static void pl25_godpress2( PLAYER_WORK *w )
{
	PL25_LOCAL *lw = PL25_LW( w ) ;

	pl_move_x( w ) ;
	lw->sp_timer = lw->sp_timer - 1 ;
	if( lw->sp_timer <= 0 || w->kabe_flag || w->push_flag ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 25 ) ;
	}
	if( w->att_hit_ok == 1 ){
		pl_catch_em_set( w ) ;
		w->scroll_stop = 0 ;
		lw->sp_timer = 120 ;
		w->jump_flag = 1 ;
		w->rate_x = 0xa0000 ;
		w->rate_y = 0x18000 ;
		w->rate_gy = -0x3000 ;
		pl_spd_dir_set( w ) ;
		pl_char_set( w, 2, 26 ) ;
		w->routine_3 = 5 ;
		pl_catch_voice_set( w ) ;
	}
	if( w->att_hit_ok < 0 ){
		pl_char_set( w, 2, 27 ) ;
		w->routine_3 = 6 ;
	}
	pl_char_move( w ) ;
	if( !w->rate_y && w->cg_type == 1 ) w->cg_type = 0 ;
}

/* carried till the screen's side or the end of its time */
static void pl25_godpress5( PLAYER_WORK *w )
{
	PL25_LOCAL *lw = PL25_LW( w ) ;
	PLAYER_WORK *em = w->em_w ;
	int wall ;
	Sint16 x ;

	w->scroll_stop = 0 ;
	em->scroll_stop = 0 ;
	wall = 0 ;
	if( !w->cg_type ) pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->rate_y = 0 ;
		w->rate_gy = 0 ;
		pl_char_set( w, 2, 29 ) ;
		ef_follow_set( w, 16 ) ;
		ef_dir_set( w, w->rl_flag ) ;
	}
	if( x = scr_work.center_x.w.h, !w->rl_flag ){	/* the screen's place read and left unused */
		if( 0 ) w->xyz.x.w.h = x ;	/* left out of the build */
		x = w->xyz.x.w.h ;
		x += 0x180 ;
		if( ( Uint16 )x <= 112 ) wall = 1 ;
	}
	else {
		x = w->xyz.x.w.h ;
		x += 0x180 ;
		if( ( Uint16 )x >= 0x290 ) wall = 1 ;
	}
	if( wall ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_char_set( w, 2, 28 ) ;
		ef_wall_set( w, -112, 72 ) ;
	}
	lw->sp_timer = lw->sp_timer - 1 ;
	if( lw->sp_timer <= 0 ){
		w->routine_3 = 6 ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_char_set( w, 2, 28 ) ;
	}
	pl_char_move( w ) ;
}

static void pl25_godpress6( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 1 ){
			w->cg_type = 0 ;
			pl_catch_set( w, w->atck_level + 25 ) ;
			ef_blow_set( w, -112, 80 ) ;
			quake_set( 3 ) ;
		}
	}
}

/*==============================================================*/
/*			Special move 5: a shot, slid back from				*/
/*==============================================================*/
static void pl25_sp5( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl25_sp5_0,
		pl25_sp5_1,
		pl25_sp5_2,
		pl25_sp5_3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl25_sp5_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 45 ) ;
	if( !w->atck_level ){
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
	}
	else {
		w->rate_x = 0x54000 ;
		w->rate_gx = -0x4000 ;
	}
}

static void pl25_sp5_1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 47 ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 2 ) w->cg_type = 0 ;
	}
}

static void pl25_sp5_2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 49 ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 2 ){
			w->cg_type = 1 ;
			shl25_shot_set( w, 3 ) ;
		}
		if( w->cg_type ){
			pl_move_x_dir( w ) ;
			if( w->rate_x <= 0 ){
				w->rate_x = 0 ;
				w->rate_gx = 0 ;
			}
		}
	}
}

static void pl25_sp5_3( PLAYER_WORK *w )
{
	pl_move_x_dir( w ) ;
	if( w->rate_x <= 0 ){
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
	}
	pl_sp_end( w ) ;
}

/*==============================================================*/
/*			Special move 6: a shot from the air					*/
/*==============================================================*/
static void pl25_sp6( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl25_sp6_0,
		pl25_sp6_1,
		pl25_sp6_2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl25_sp6_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 30 ) ;
}

static void pl25_sp6_1( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->rate_x = 0x70000 ;
		w->rate_gx = 0 ;
		w->rate_y = -0x30000 ;
		w->rate_gy = -0x1000 ;
		pl_spd_dir_set( w ) ;
	}
	else {
		if( w->cg_type == 1 ) w->cg_type = 0 ;
		pl_char_move( w ) ;
	}
}

static void pl25_sp6_2( PLAYER_WORK *w )
{
	pl_move( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->cg_type = 1 ;
		shl25_shot_set( w, 4 ) ;
	}
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_char_set( w, 2, 33 ) ;
	}
}

/*==============================================================*/
/*			The Gigantic Pressure: the God Press as a super		*/
/*			combo, the opponent carried into both sides			*/
/*==============================================================*/
static void pl25_gigantic( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl25_gigantic0,
		pl25_gigantic1,
		pl25_gigantic2,
		pl25_gigantic3,
		pl25_gigantic4,
		pl_sp_end,
		pl_sp_end,
		pl25_gigantic7,
		pl25_gigantic8,
		pl25_gigantic9,
		pl25_gigantic10,
		pl25_gigantic11,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl25_gigantic0( PLAYER_WORK *w )
{
	PL25_LOCAL *lw = PL25_LW( w ) ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x60000 ;
		lw->sp_timer = 30 ;
		break ;
	case 1 :
		w->rate_x = 0x70000 ;
		lw->sp_timer = 45 ;
		break ;
	case 2 :
		w->rate_x = 0x80000 ;
		lw->sp_timer = 60 ;
		break ;
	}
	w->rate_gx = 0 ;
	pl_spd_dir_set( w ) ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 34 ) ;
}

static void pl25_gigantic1( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 48, 88 ) ;
	}
	pl_char_move( w ) ;
}

static void pl25_gigantic2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

static void pl25_gigantic3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 35 ) ;
		pl_move_x( w ) ;
		w->kabe_flag = 0 ;
	}
	else pl_char_move( w ) ;
}

/* the rush: the grab (on to step 7, or 10 for the light one), or a stop */
static void pl25_gigantic4( PLAYER_WORK *w )
{
	PL25_LOCAL *lw = PL25_LW( w ) ;

	pl_move_x( w ) ;
	lw->sp_timer = lw->sp_timer - 1 ;
	if( lw->sp_timer <= 0 || w->kabe_flag || w->push_flag ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 36 ) ;
	}
	if( w->att_hit_ok == 1 ){
		pl_catch_em_set( w ) ;
		w->scroll_stop = 0 ;
		lw->sp_timer = 120 ;
		lw->bounce_flag = 4 ;
		w->jump_flag = 1 ;
		w->rate_x = 0xa0000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x18000 ;
		w->rate_gy = -0x3000 ;
		pl_spd_dir_set( w ) ;
		if( !w->atck_level ){
			w->routine_3 = 10 ;
			pl_char_set( w, 2, 37 ) ;
		}
		else {
			w->routine_3 = 7 ;
			pl_char_set( w, 2, 38 ) ;
		}
		pl_catch_voice_set( w ) ;
	}
	if( w->att_hit_ok < 0 ){
		pl_char_set( w, 2, 39 ) ;
		w->routine_3 = 6 ;
	}
	pl_char_move( w ) ;
}

/* carried into the side ahead, bounced back off it */
static void pl25_gigantic7( PLAYER_WORK *w )
{
	PL25_LOCAL *lw = PL25_LW( w ) ;
	int wall ;
	Sint16 x ;

	wall = 0 ;
	if( !w->cg_type ){
		pl_move( w ) ;
		if( !w->rate_y ){
			if( lw->bounce_flag ){
				lw->bounce_flag = 0 ;
				pl_floor_set( w ) ;
				w->xyz.y.w.h += 2 ;
			}
			else {
				lw->bounce_flag = 1 ;
				pl_floor_set( w ) ;
			}
		}
	}
	if( pl_land_ck( w ) == 1 ){
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->rate_y = 0 ;
		w->rate_gy = 0 ;
		pl_char_set( w, 2, 40 ) ;
		ef_follow_set( w, 8 ) ;
		ef_dir_set( w, w->rl_flag ) ;
	}
	if( x = scr_work.center_x.w.h, !w->rl_flag ){	/* the screen's place read and left unused */
		if( 0 ) w->xyz.x.w.h = x ;	/* left out of the build */
		x = w->xyz.x.w.h ;
		x = x + 0x180 ;
		if( ( Uint16 )x <= 112 ) wall = 1 ;
	}
	else {
		x = w->xyz.x.w.h ;
		x += 0x180 ;
		if( ( Uint16 )x >= 0x290 ) wall = 1 ;
	}
	if( wall ){
		w->routine_3 ++ ;
		lw->sp_timer = 120 ;
		w->kabe_flag = 0 ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->rate_x = -0xa0000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x18000 ;
		w->rate_gy = -0x2000 ;
		pl_spd_dir_set( w ) ;
		pl_char_set( w, 2, 41 ) ;
		quake_set( 2 ) ;
		ef_wall_set( w, -112, 72 ) ;
		ef_blow_set( w, -112, 80 ) ;
	}
	lw->sp_timer = lw->sp_timer - 1 ;
	if( lw->sp_timer <= 0 ){
		lw->sp_timer = 120 ;
		w->routine_3 = 8 ;
		w->kabe_flag = 0 ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->rate_x = 0xa0000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x18000 ;
		w->rate_gy = -0x2000 ;
		pl_spd_dir_set( w ) ;
		pl_char_set( w, 2, 41 ) ;
	}
	pl_char_move( w ) ;
	if( !w->rate_y && w->cg_type == 1 ) w->cg_type = 0 ;
}

static void pl25_gigantic8( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 42 ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 1 ){
			w->cg_type = 0 ;
			if( w->atck_level == 2 ){
				shl25_shot_set( w, 5 ) ;
				pl_catch_hit_set( w, 70 ) ;
			}
			else pl_catch_hit_set( w, 69 ) ;
		}
	}
}

/* turned round to carry the opponent back */
static void pl25_gigantic9( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->rl_waza = ( w->rl_waza + 1 ) & 1 ;
		w->rl_flag = w->rl_waza ;
		pl_char_set( w, 2, 43 ) ;
	}
	else pl_char_move( w ) ;
}

/* carried into the other side */
static void pl25_gigantic10( PLAYER_WORK *w )
{
	PL25_LOCAL *lw = PL25_LW( w ) ;
	int wall ;
	Sint16 x ;

	wall = 0 ;
	if( !w->cg_type ){
		pl_move( w ) ;
		if( !w->rate_y ){
			if( lw->bounce_flag ){
				lw->bounce_flag = 0 ;
				pl_floor_set( w ) ;
				w->xyz.y.w.h += 2 ;
			}
			else {
				lw->bounce_flag = 1 ;
				pl_floor_set( w ) ;
			}
		}
	}
	if( pl_land_ck( w ) == 1 ){
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->rate_y = 0 ;
		w->rate_gy = 0 ;
		pl_char_set( w, 2, 40 ) ;
		ef_follow_set( w, 8 ) ;
		ef_dir_set( w, w->rl_flag ) ;
	}
	if( x = scr_work.center_x.w.h, !w->rl_flag ){	/* the screen's place read and left unused */
		if( 0 ) w->xyz.x.w.h = x ;	/* left out of the build */
		x = w->xyz.x.w.h ;
		x += 0x180 ;
		if( ( Uint16 )x <= 112 ) wall = 1 ;
	}
	else {
		x = w->xyz.x.w.h ;
		x += 0x180 ;
		if( ( Uint16 )x >= 0x290 ) wall = 1 ;
	}
	if( wall ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_char_set( w, 2, 44 ) ;
		quake_set( 2 ) ;
		ef_wall_set( w, -112, 72 ) ;
		ef_blow_set( w, -112, 80 ) ;
	}
	lw->sp_timer = lw->sp_timer - 1 ;
	if( lw->sp_timer <= 0 ){
		w->routine_3 = 11 ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_char_set( w, 2, 44 ) ;
	}
	pl_char_move( w ) ;
	if( !w->rate_y && w->cg_type == 1 ) w->cg_type = 0 ;
}

static void pl25_gigantic11( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 1 ){
			w->cg_type = 0 ;
			pl_catch_set( w, w->atck_level + 31 ) ;
			shl25_shot_set( w, 5 ) ;
			quake_set( 3 ) ;
		}
	}
}

/*==============================================================*/
/*			Special move 8: a leap that grabs					*/
/*==============================================================*/
static void pl25_sp8( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl25_sp8_0,
		pl25_sp8_1,
		pl25_sp8_2,
		pl_sp_end,
		pl25_sp8_4,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl25_sp8_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 53 ) ;
}

/* nearer the opponent if it is in the air or far off */
static void pl25_sp8_1( PLAYER_WORK *w )
{
	PL25_LOCAL *lw = PL25_LW( w ) ;
	PLAYER_WORK *em = w->em_w ;

	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		if( w->atck_level == 0 ){
			lw->sp_timer = 10 ;
			w->rate_x = 0x70000 ;
			w->rate_y = 0 ;
			w->rate_gx = 0 ;
			w->rate_gy = 0 ;
		}
		else {
			lw->sp_timer = 30 ;
			w->rate_x = 0xa0000 ;
			w->rate_y = 0 ;
			w->rate_gx = 0 ;
			w->rate_gy = 0 ;
		}
		pl_spd_dir_set( w ) ;
		pl_char_set( w, 2, w->atck_level + 55 ) ;
		if( em->jump_flag || w->em_dist >= 64 ){
			if( w->rl_flag == 0 ) w->xyz.x.w.h -= 63 ;
			else w->xyz.x.w.h += 63 ;
		}
		shl25_ef_set( w, 5 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl25_sp8_2( PLAYER_WORK *w )
{
	PL25_LOCAL *lw = PL25_LW( w ) ;

	pl_move_x( w ) ;
	lw->sp_timer -- ;
	if( !lw->sp_timer ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 58 ) ;
	}
	else {
		if( w->att_hit_ok == 1 ){
			pl_catch_em_set( w ) ;
			pl_catch_voice_set( w ) ;
			w->routine_3 = 4 ;
			pl_char_set( w, 2, 57 ) ;
		}
		else if( w->att_hit_ok ){
			w->routine_3 = 3 ;
			pl_char_set( w, 2, 58 ) ;
		}
		pl_char_move( w ) ;
		if( w->cg_type == 2 ){
			w->cg_type = 0 ;
			shl25_ef_set( w, 6 ) ;
		}
	}
}

static void pl25_sp8_4( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 2 ){
			w->cg_type = 0 ;
			shl25_ef_set( w, 4 ) ;
		}
		if( w->cg_type == 1 ){
			w->cg_type = 0 ;
			pl_catch_set( w, w->atck_level + 67 ) ;
			ef_blow_set( w, -66, 131 ) ;
		}
	}
}

/*==============================================================*/
/*			Super combo 9: a leap								*/
/*==============================================================*/
static void pl25_sp9( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl25_sp9_0,
		pl25_sp9_1,
		pl25_sp9_2,
		pl25_sp9_3,
		pl25_sp9_4,
		pl25_sp9_5,
		pl_sp_end,
		pl25_sp9_7,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl25_sp9_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 45 ) ;
}

static void pl25_sp9_1( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -42, 118 ) ;
	}
	pl_char_move( w ) ;
}

static void pl25_sp9_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
	if( w->cg_type == 3 ) w->cg_type = 2 ;
}

static void pl25_sp9_3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->rate_x = 0x10000 ;
		w->rate_y = 0x60000 ;
		w->rate_gx = 0 ;
		w->rate_gy = -0x4000 ;
		if( w->atck_level == 2 ) w->rate_y = 0x50000 ;
		pl_spd_dir_set( w ) ;
		pl_char_set( w, 2, w->atck_level + 48 ) ;
	}
	else pl_char_move( w ) ;
}

/* the top of the leap: the heavy one leaps again */
static void pl25_sp9_4( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->jump_flag = 1 ;
		pl_move( w ) ;
		if( w->rate_y <= 0 ){
			if( w->atck_level == 2 ){
				w->routine_3 = 7 ;
				pl_char_set( w, 2, 53 ) ;
				w->rate_x = 0x38000 ;
				w->rate_y = 0x48000 ;
				w->rate_gx = 0 ;
				w->rate_gy = -0x4000 ;
			}
			else {
				w->routine_3 ++ ;
				w->rate_x = 0x10000 ;
				w->rate_gx = 0 ;
				pl_char_set( w, 2, 51 ) ;
			}
			pl_spd_dir_set( w ) ;
		}
	}
	pl_char_move( w ) ;
}

static void pl25_sp9_5( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_char_set( w, 2, 52 ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
	pl_char_move( w ) ;
}

static void pl25_sp9_7( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( w->rate_y <= 0 ){
		w->routine_3 = 5 ;
		w->rate_x = 0x10000 ;
		w->rate_gx = 0 ;
		pl_spd_dir_set( w ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl25_chouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl25_chouhatsu0,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl25_chouhatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
	pl_chouhatsu_set( w ) ;
	pl_char_set( w, 2, 54 ) ;
}

/*==============================================================*/
/*			The EX move: a jump								*/
/*==============================================================*/
static void pl25_ex( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl25_ex0,
		pl25_ex1,
		pl25_ex2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl25_ex0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0xc000 ;
	w->rate_y = 0x70000 ;
	w->rate_gx = 0 ;
	w->rate_gy = -0x6000 ;
	pl_char_set( w, 2, 57 ) ;
}

static void pl25_ex1( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->jump_flag = 1 ;
		pl_move_dir( w ) ;
		if( w->rate_y <= 0 ){
			w->routine_3 ++ ;
			w->rate_x = 0x8000 ;
			pl_char_set( w, 2, 58 ) ;
		}
	}
	pl_char_move( w ) ;
}

static void pl25_ex2( PLAYER_WORK *w )
{
	pl_move_dir( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_char_set( w, 2, 59 ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
	pl_char_move( w ) ;
}

/****************************************************************/
/*			The throws: on the ground, and in the air			*/
/****************************************************************/
void pl25_catch( PLAYER_WORK *w )
{
	static void ( *tbl0[] )( PLAYER_WORK *w ) = {
		pl25_catch0_0,
		pl25_catch0_1,
		pl25_catch0_2,
	} ;
	static void ( *tbl1[] )( PLAYER_WORK *w ) = {
		pl25_catch1_0,
		pl25_catch1_1,
	} ;

	if( w->catch_pk != 2 ) tbl0[w->routine_3]( w ) ;
	else tbl1[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

/* forward, or turned round to throw behind */
static void pl25_catch0_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( !w->catch_pk ) pl_char_set( w, 2, 55 ) ;
	else {
		w->rl_flag = ( w->rl_flag + 1 ) & 1 ;
		w->rl_waza = ( w->rl_waza + 1 ) & 1 ;
		pl_char_set( w, 2, 56 ) ;
	}
}

static void pl25_catch0_1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->cg_prm != 0 ){
		w->cg_prm = 0 ;
		pl_se19_set( em ) ;
		pl_se21_set( em ) ;
	}
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( !w->catch_pk ) pl_catch_set( w, 65 ) ;
		else pl_catch_set( w, 66 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl25_catch0_2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( w->catch_pk ) w->rl_flag = ( w->rl_flag + 1 ) & 1 ;
		pl_nml_set( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl25_catch1_0( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		pl_catch_set( w, 4 ) ;
	}
	pl_char_move( w ) ;
}

static void pl25_catch1_1( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_nml_set( w ) ;
	}
	else pl_char_move( w ) ;
}
