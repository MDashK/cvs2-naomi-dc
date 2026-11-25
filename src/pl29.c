/* King (character 29): her win poses, entrance, normal attacks, special moves, super combos and
   throws, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"

static void pl29_t3_0( PLAYER_WORK *w ) ;
static void pl29_t3_1( PLAYER_WORK *w ) ;
static void pl29_t3_2( PLAYER_WORK *w ) ;
static void pl29_t3_3( PLAYER_WORK *w ) ;
static void pl29_t3_4( PLAYER_WORK *w ) ;
static void pl29_appear_0( PLAYER_WORK *w ) ;
static void pl29_appear_1( PLAYER_WORK *w ) ;
static void pl29_atck_p0( PLAYER_WORK *w ) ;
static void pl29_atck_k0( PLAYER_WORK *w ) ;
static void pl29_atck_cp0( PLAYER_WORK *w ) ;
static void pl29_atck_ck0( PLAYER_WORK *w ) ;
static void pl29_atck_ck2( PLAYER_WORK *w ) ;
static void pl29_atck_ck3( PLAYER_WORK *w ) ;
static void pl29_atck_ck4( PLAYER_WORK *w ) ;
static void pl29_atck_ck5( PLAYER_WORK *w ) ;
int pl29_ex_ck( PLAYER_WORK *w ) ;
static int sp5_ck( PLAYER_WORK *w ) ;
static int sp8_ck( PLAYER_WORK *w ) ;
static int sp1_ck( PLAYER_WORK *w ) ;
static int sp6_ck( PLAYER_WORK *w ) ;
static int sp7_ck( PLAYER_WORK *w ) ;
static int sp4_ck( PLAYER_WORK *w ) ;
static int sp0_ck( PLAYER_WORK *w ) ;
static int sp3_ck( PLAYER_WORK *w ) ;
static int chouhatsu_ck( PLAYER_WORK *w ) ;
static void pl29_sp0( PLAYER_WORK *w ) ;
static void pl29_sp0_0( PLAYER_WORK *w ) ;
static void pl29_sp0_1( PLAYER_WORK *w ) ;
static void pl29_sp0_2( PLAYER_WORK *w ) ;
static void pl29_sp1( PLAYER_WORK *w ) ;
static void pl29_sp1_0( PLAYER_WORK *w ) ;
static void pl29_sp1_1( PLAYER_WORK *w ) ;
static void pl29_sp1_2( PLAYER_WORK *w ) ;
static void pl29_sp1_3( PLAYER_WORK *w ) ;
static void pl29_sp1_4( PLAYER_WORK *w ) ;
static void pl29_sp2( PLAYER_WORK *w ) ;
static void pl29_sp2_0( PLAYER_WORK *w ) ;
static void pl29_sp2_1( PLAYER_WORK *w ) ;
static void pl29_sp2_2( PLAYER_WORK *w ) ;
static void pl29_sp2_3( PLAYER_WORK *w ) ;
static void pl29_sp2_5( PLAYER_WORK *w ) ;
static void pl29_sp3( PLAYER_WORK *w ) ;
static void pl29_sp3_0( PLAYER_WORK *w ) ;
static void pl29_sp3_1( PLAYER_WORK *w ) ;
static void pl29_sp4( PLAYER_WORK *w ) ;
static void pl29_sp4_0( PLAYER_WORK *w ) ;
static void pl29_sp4_1( PLAYER_WORK *w ) ;
static void pl29_sp4_2( PLAYER_WORK *w ) ;
static void pl29_sp5( PLAYER_WORK *w ) ;
static void pl29_sp5_0( PLAYER_WORK *w ) ;
static void pl29_sp5_1( PLAYER_WORK *w ) ;
static void pl29_sp5_2( PLAYER_WORK *w ) ;
static void pl29_sp5_3( PLAYER_WORK *w ) ;
static void pl29_sp6( PLAYER_WORK *w ) ;
static void pl29_sp6_0( PLAYER_WORK *w ) ;
static void pl29_sp6_1( PLAYER_WORK *w ) ;
static void pl29_sp6_2( PLAYER_WORK *w ) ;
static void pl29_sp6_3( PLAYER_WORK *w ) ;
static void pl29_sp6_5( PLAYER_WORK *w ) ;
static void pl29_sp6_6( PLAYER_WORK *w ) ;
static void pl29_sp7( PLAYER_WORK *w ) ;
static void pl29_sp7_0( PLAYER_WORK *w ) ;
static void pl29_sp7_1( PLAYER_WORK *w ) ;
static void pl29_sp7_2( PLAYER_WORK *w ) ;
static void pl29_sp7_3( PLAYER_WORK *w ) ;
static void pl29_sp7_4( PLAYER_WORK *w ) ;
static void pl29_sp8( PLAYER_WORK *w ) ;
static void pl29_sp8_0( PLAYER_WORK *w ) ;
static void pl29_sp8_1( PLAYER_WORK *w ) ;
static void pl29_sp8_2( PLAYER_WORK *w ) ;
static void pl29_sp8_3( PLAYER_WORK *w ) ;
static void pl29_sp8_4( PLAYER_WORK *w ) ;
static void pl29_sp8_5( PLAYER_WORK *w ) ;
static void pl29_sp8_6( PLAYER_WORK *w ) ;
static void pl29_sp8_7( PLAYER_WORK *w ) ;
static void pl29_sp9( PLAYER_WORK *w ) ;
static void pl29_sp9_0( PLAYER_WORK *w ) ;
static void pl29_sp9_1( PLAYER_WORK *w ) ;
static void pl29_sp9_2( PLAYER_WORK *w ) ;
static void pl29_sp9_3( PLAYER_WORK *w ) ;
static void pl29_sp9_4( PLAYER_WORK *w ) ;
static void pl29_sp9_5( PLAYER_WORK *w ) ;
static void pl29_chouhatsu( PLAYER_WORK *w ) ;
static void pl29_chouhatsu0( PLAYER_WORK *w ) ;
static void pl29_ex( PLAYER_WORK *w ) ;
static void pl29_ex0( PLAYER_WORK *w ) ;
static void pl29_ex1( PLAYER_WORK *w ) ;
static void pl29_ex2( PLAYER_WORK *w ) ;
static void pl29_ex3( PLAYER_WORK *w ) ;
static void pl29_ex5( PLAYER_WORK *w ) ;
static void pl29_catch0( PLAYER_WORK *w ) ;
static void pl29_catch1( PLAYER_WORK *w ) ;
static void pl29_catch2( PLAYER_WORK *w ) ;
static void pl29_jcatch0( PLAYER_WORK *w ) ;
static void pl29_jcatch1( PLAYER_WORK *w ) ;
static void pl29_sp8_8( PLAYER_WORK *w ) ;

/****************************************************************/
/*			Her effects											*/
/****************************************************************/
void pl29_ef_set( PLAYER_WORK *w )
{
	shl29_ef_init( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl29_t3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl29_t3_0,
		pl29_t3_1,
		pl29_t3_2,
		pl29_t3_3,
		pl29_t3_4,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl29_t3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl29_t3_1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by the win's kind; poses 1, 3 and 5 with her effect */
static void pl29_t3_2( PLAYER_WORK *w )
{
	static Uint8 win_tbl[16] = {
		0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3,
	} ;

	w->routine_3 ++ ;
	pl_char_set( w, 0, win_tbl[w->win_no] + 44 ) ;
	if( win_tbl[w->win_no] == 1 || win_tbl[w->win_no] == 3 || win_tbl[w->win_no] == 5 ) shl29_ef_set( w, 0 ) ;
}

/* held from the pose's frame mark, by the win's kind */
static void pl29_t3_3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->routine_3 ++ ;
		switch( w->win_no ){
		case 0 :
		case 2 :
		case 4 :
			w->timer = 96 ;
			break ;
		case 1 :
		case 3 :
		case 5 :
			w->timer = 70 ;
			break ;
		}
	}
}

static void pl29_t3_4( PLAYER_WORK *w )
{
	if( w->timer == 0 ) pl_act_end( w ) ;
	else w->timer -- ;
	pl_char_move( w ) ;
}

/****************************************************************/
/*			The entrance: its own against Sagat and Joe			*/
/****************************************************************/
void pl29_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl29_appear_0,
		pl29_appear_1,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl29_appear_0( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	w->routine_3 ++ ;
	if( em->pl_type == PL_SAGAT || em->pl_type == PL_JOE ){
		pl_char_set( w, 0, 36 ) ;
		return ;
	}
	if( w->pl_index == Sys->winner ){
		pl_nml_set( w ) ;
		return ;
	}
	pl_char_set( w, 0, 80 ) ;
	shl29_ef_set( w, 1 ) ;
}

static void pl29_appear_1( PLAYER_WORK *w )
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
		else pl_char_move( w ) ;
	}
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl29_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl29_atck_p0,
		pl_atck_wait,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl29_atck_k0,
		pl_atck_wait,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl29_atck_cp0,
		pl_atck_wait,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl29_atck_ck0,
		pl_atck_wait,
		pl29_atck_ck2,
		pl29_atck_ck3,
		pl29_atck_ck4,
		pl29_atck_ck5,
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
static void pl29_atck_p0( PLAYER_WORK *w )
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
static void pl29_atck_k0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_dist < 48 ) no = 6 ;
		else no = 7 ;
		break ;
	case 1 :
		if( w->em_dist < 52 ) no = 8 ;
		else no = 9 ;
		break ;
	case 2 :
		if( w->em_dist < 48 ) no = 10 ;
		else no = 11 ;
		break ;
	}
	pl_atck_set( w, no ) ;
}

static void pl29_atck_cp0( PLAYER_WORK *w )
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

/* the crouching kicks; forward and the heavy kick, a slide */
static void pl29_atck_ck0( PLAYER_WORK *w )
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
		if( w->atck_sw & KEY_FORWARD ){
			w->routine_3 = 2 ;
			pl_atck_set( w, 30 ) ;
		}
		else pl_atck_set( w, 17 ) ;
		break ;
	}
}

static void pl29_atck_ck2( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->rl_flag == 0 ){
		w->rate_x = -0xc0000 ;
		w->rate_gx = 0x10000 ;
	}
	else {
		w->rate_x = 0xc0000 ;
		w->rate_gx = -0x10000 ;
	}
	ef_dir_set( w, w->rl_flag ) ;
	pl_char_move( w ) ;
}

static void pl29_atck_ck3( PLAYER_WORK *w )
{
	if( w->cg_type ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* sliding till she stops */
static void pl29_atck_ck4( PLAYER_WORK *w )
{
	pl_move_x( w ) ;
	if( w->rate_x == 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl29_atck_ck5( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_crouch_set( w ) ;
	else pl_char_move( w ) ;
}

/* in the air */
void pl29_jatck( PLAYER_WORK *w )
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
void pl29_com_ck( PLAYER_WORK *w )
{
	if( sp7_ck( w ) ) return ;
	if( sp8_ck( w ) ) return ;
	if( sp5_ck( w ) ) return ;
	if( sp1_ck( w ) ) return ;
	if( sp6_ck( w ) ) return ;
	if( sp4_ck( w ) ) return ;
	if( sp3_ck( w ) ) return ;
	if( sp0_ck( w ) ) return ;
	if( chouhatsu_ck( w ) ) return ;
	if( pl29_ex_ck( w ) ) return ;
}

int pl29_ex_ck( PLAYER_WORK *w )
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

static int sp5_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( com_236236k2( w, cw ) == 1 && !w->shot_out_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int sp8_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[8] ;

	if( com_236321k( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int sp1_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( com_63214k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int sp6_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( com_623k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int sp7_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;

	if( com_214214k( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int sp4_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( com_421k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int sp0_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( com_236k( w, cw ) == 1 && !w->shot_out_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int sp3_ck( PLAYER_WORK *w )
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

/* whether a move can be cancelled into another: moves 0 and 5 only while no shot is out */
int pl29_cancel_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 10 :
		w->atck_flag = 0 ;
	case 1 :
	case 3 :
	case 4 :
	case 6 :
		return 1 ;
	default :
		break ;
	case 0 :
	case 5 :
		if( w->shot_out_cnt == 0 ) return 1 ;
		break ;
	case 7 :
	case 8 :
		return pl_gauge_cancel_ck( w ) ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves and super combos					*/
/****************************************************************/
void pl29_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl29_sp0,
		pl29_sp1,
		pl29_sp2,
		pl29_sp3,
		pl29_sp4,
		pl29_sp5,
		pl29_sp6,
		pl29_sp7,
		pl29_sp8,
		pl29_sp9,
		pl29_chouhatsu,
		pl29_ex,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Special move 0: a kicked shot						*/
/*==============================================================*/
static void pl29_sp0( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl29_sp0_0,
		pl29_sp0_1,
		pl29_sp0_2,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl29_sp0_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level ) ;
}

static void pl29_sp0_1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		shl29_shot_set( w, 0 ) ;
	}
	pl_char_move( w ) ;
}

static void pl29_sp0_2( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Special move 1: a leaping kick						*/
/*==============================================================*/
static void pl29_sp1( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl29_sp1_0,
		pl29_sp1_1,
		pl29_sp1_2,
		pl29_sp1_3,
		pl29_sp1_4,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl29_sp1_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 3 ) ;
}

static void pl29_sp1_1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0x28000 ;
			w->rate_gx = 0x200 ;
			break ;
		case 1 :
			w->rate_x = 0x36000 ;
			w->rate_gx = 0x220 ;
			break ;
		case 2 :
			w->rate_x = 0x44000 ;
			w->rate_gx = 0x240 ;
			break ;
		}
		pl_spd_dir_set( w ) ;
		w->rate_y = 0x48000 ;
		w->rate_gy = -0x4000 ;
		pl_char_set( w, 2, w->atck_level + 6 ) ;
		w->jump_flag = 1 ;
		ef_hop_set( w ) ;
	}
	pl_char_move( w ) ;
}

/* the kick's frames over, a fast fall */
static void pl29_sp1_2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->rate_y = 0 ;
		w->rate_gy = -0x28000 ;
	}
	pl_char_move( w ) ;
	pl_move( w ) ;
}

static void pl29_sp1_3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move( w ) ;
	if( pl_land_y_ck( w, -24 ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_se_set( w, 64 ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 9 ) ;
	}
	pl_char_move( w ) ;
}

static void pl29_sp1_4( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_crouch_set( w ) ;
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Special move 2: a hop and a kick that rebounds		*/
/*			off a hit (no command calls it)						*/
/*==============================================================*/
static void pl29_sp2( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl29_sp2_0,
		pl29_sp2_1,
		pl29_sp2_2,
		pl29_sp2_3,
		pl_sp_end,
		pl29_sp2_5,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl29_sp2_0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	if( w->atck_level == 0 ) no = 15 ;
	else no = 16 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, no ) ;
}

static void pl29_sp2_1( PLAYER_WORK *w )
{
	int no ;

	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		if( w->atck_level == 0 ){
			no = 17 ;
			w->rate_x = 0x24000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0x78000 ;
		}
		else {
			no = 18 ;
			w->rate_x = 0x3a000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0x80000 ;
		}
		pl_spd_dir_set( w ) ;
		w->rate_gy = -0x5800 ;
		pl_char_set( w, 2, no ) ;
		w->jump_flag = 1 ;
		pl_sound_set( w, 31 ) ;
		ef_hop_set( w ) ;
	}
	pl_char_move( w ) ;
}

/* the kick: a hit rebounds her */
static void pl29_sp2_2( PLAYER_WORK *w )
{
	int no ;

	pl_move( w ) ;
	if( w->cg_end_flag < 0 ){
		if( w->att_hit_ok == 1 ){
			w->routine_3 = 5 ;
			w->att_hit_ok = 0 ;
			w->rate_x = 0x20000 ;
			pl_spd_dir_set( w ) ;
			if( w->atck_level == 0 ) no = 19 ;
			else no = 20 ;
			pl_char_set( w, 2, no ) ;
			pl_se_set( w, 37 ) ;
		}
	}
	else pl_char_move( w ) ;
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		w->rate_y = -0x10000 ;
		if( w->cg_end_flag < 0 ) return ;
	}
	else return ;
	if( w->atck_level == 0 ) no = 21 ;
	else no = 22 ;
	pl_char_set( w, 2, no ) ;
}

static void pl29_sp2_3( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( w->att_hit_ok == 1 ){
		w->att_hit_ok = 0 ;
		w->rate_x = 0x4000 ;
		pl_spd_dir_set( w ) ;
	}
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_se_set( w, 64 ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
	if( w->cg_end_flag < 0 ){
		if( !w->atck_level ) pl_char_set( w, 2, 21 ) ;
		else pl_char_set( w, 2, 22 ) ;
	}
	pl_char_move( w ) ;
}

/* the rebound, falling back to step 3 */
static void pl29_sp2_5( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( w->rate_y < 0 ){
		w->routine_3 = 3 ;
		w->rate_y = -0x10000 ;
		if( !w->atck_level ) pl_char_set( w, 2, 21 ) ;
		else pl_char_set( w, 2, 22 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Special move 3: a dash								*/
/*==============================================================*/
static void pl29_sp3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl29_sp3_0,
		pl29_sp3_1,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl29_sp3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = w->rl_flag ? 0x40000 : -0x40000 ;
		w->rate_gx = 0 ;
		break ;
	case 1 :
		w->rate_x = w->rl_flag ? 0x50000 : -0x50000 ;
		w->rate_gx = 0 ;
		break ;
	case 2 :
		w->rate_x = w->rl_flag ? 0x60000 : -0x60000 ;
		w->rate_gx = 0 ;
		break ;
	}
	w->orig_cancel_ng = 1 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 12 ) ;
}

static void pl29_sp3_1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) w->routine_3 ++ ;
	if( w->cg_type ) pl_move_x( w ) ;
}

/*==============================================================*/
/*			Special move 4: a dash that catches					*/
/*==============================================================*/
static void pl29_sp4( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl29_sp4_0,
		pl29_sp4_1,
		pl29_sp4_2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl29_sp4_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = w->rl_flag ? 0 : 0 ;
		break ;
	case 1 :
		w->rate_x = w->rl_flag ? 0x24000 : -0x24000 ;
		break ;
	case 2 :
		w->rate_x = w->rl_flag ? 0x48000 : -0x48000 ;
		break ;
	}
	w->rate_gx = 0 ;
	w->orig_cancel_ng = 1 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 15 ) ;
}

static void pl29_sp4_1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->cg_prm ){
		w->cg_prm = 0 ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
	if( w->cg_type ) pl_move_x( w ) ;
	if( w->att_hit_ok == 1 ){
		w->routine_3 ++ ;
		pl_catch_em_set( w ) ;
		pl_catch_move( w ) ;
		em->jump_flag = 0 ;
		em->down_flag = 0 ;
		em->stand_flag = 0 ;
		w->muteki_flag = 1 ;
		w->no_stun_flag = 1 ;
	}
	pl_sp_end( w ) ;
}

static void pl29_sp4_2( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_catch_set( w, 88 ) ;
		pl_char_set( w, 2, w->atck_level + 18 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Special move 5: two kicked shots					*/
/*==============================================================*/
static void pl29_sp5( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl29_sp5_0,
		pl29_sp5_1,
		pl29_sp5_2,
		pl29_sp5_3,
		pl29_sp5_2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl29_sp5_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 21 ) ;
}

static void pl29_sp5_1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		shl29_shot_set( w, 1 ) ;
	}
	pl_char_move( w ) ;
}

static void pl29_sp5_2( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		w->routine_3 ++ ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
	pl_char_move( w ) ;
}

static void pl29_sp5_3( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		shl29_shot_set( w, 2 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Special move 6: a rising kick, rebounding off a hit	*/
/*==============================================================*/
static void pl29_sp6( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl29_sp6_0,
		pl29_sp6_1,
		pl29_sp6_2,
		pl29_sp6_3,
		pl_sp_end,
		pl29_sp6_5,
		pl29_sp6_6,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl29_sp6_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 24 ) ;
}

static void pl29_sp6_1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0x30000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0xb0000 ;
			w->rate_gy = -0x8000 ;
			break ;
		case 1 :
			w->rate_x = 0x30000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0xb8000 ;
			w->rate_gy = -0x8000 ;
			break ;
		case 2 :
			w->rate_x = 0x30000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0xc0000 ;
			w->rate_gy = -0x8000 ;
			break ;
		}
		pl_spd_dir_set( w ) ;
		ef_hop_set( w ) ;
	}
	pl_char_move( w ) ;
}

/* at the top, a turn over and a fast fall */
static void pl29_sp6_2( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		w->att_hit_ok = 0 ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0x30000 ;
			break ;
		case 1 :
			w->rate_x = 0x48000 ;
			break ;
		case 2 :
			w->rate_x = 0x60000 ;
			break ;
		}
		w->rate_gx = 0 ;
		w->rate_y = -0x50000 ;
		w->rate_gy = -0x4700 ;
		pl_spd_dir_set( w ) ;
		pl_char_set( w, 2, w->atck_level + 27 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl29_sp6_3( PLAYER_WORK *w )
{
	if( w->att_hit_ok ){
		w->routine_3 = 5 ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		w->cg_type = 0 ;
	}
	else {
		if( pl_land_ck( w ) == 1 ){
			w->routine_3 ++ ;
			w->jump_flag = 0 ;
			pl_floor_set( w ) ;
			pl_char_set( w, 2, w->atck_level + 30 ) ;
			pl_land_ef_set( w, 0, 0 ) ;
			return ;
		}
		if( !w->cg_type ) pl_char_move( w ) ;
		pl_move( w ) ;
	}
}

/* the rebound, at a frame mark or unless the kick has hit */
static void pl29_sp6_5( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->rate_x = -0x32000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x60000 ;
		w->rate_gy = -0x6000 ;
		pl_char_set( w, 2, w->atck_level + 33 ) ;
		pl_spd_dir_set( w ) ;
		pl_move_y( w ) ;
	}
	else if( w->att_hit_ok < 0 || w->att_hit_ok == 0 ){
		w->routine_3 ++ ;
		w->rate_x = -0x12000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x60000 ;
		w->rate_gy = -0x6000 ;
		pl_char_set( w, 2, w->atck_level + 33 ) ;
		pl_spd_dir_set( w ) ;
		pl_move_y( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl29_sp6_6( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_char_set( w, 2, w->atck_level + 30 ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Super combo 7: a slide that kicks the opponent up	*/
/*==============================================================*/
static void pl29_sp7( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl29_sp7_0,
		pl29_sp7_1,
		pl29_sp7_2,
		pl29_sp7_3,
		pl29_sp7_4,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl29_sp7_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_sa_freeze_set( w ) ;
	w->rate_x = w->rl_flag ? -0x34000 : 0x34000 ;
	w->rate_gx = 0 ;
	w->att_hit_ok = 0 ;
	pl_char_set( w, 2, w->atck_level + 36 ) ;
	w->jump_flag = 1 ;
}

static void pl29_sp7_1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -23, 77 ) ;
	}
	pl_char_move( w ) ;
}

/* the slide: on a hit, a leap after the opponent */
static void pl29_sp7_2( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[3][2] = {
		{ 0x6db6d, -0x5397 },
		{ 0x92492, -0x6f74 },
		{ 0xc30c3, -0x949b },
	} ;

	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		w->jump_flag = 0 ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_se_set( w, 64 ) ;
	}
	if( w->cg_prm == 1 ){
		w->cg_prm = 0 ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
	w->rate_x += w->rate_gx ;
	if( w->cg_end_flag < 0 ){
		if( w->att_hit_ok != 1 ){
			w->routine_3 = 5 ;
			pl_char_set( w, 2, w->atck_level + 39 ) ;
		}
		else {
			w->routine_3 ++ ;
			w->jump_flag = 1 ;
			w->rate_y = spd_tbl[w->atck_level][0] ;
			w->rate_gy = spd_tbl[w->atck_level][1] ;
			pl_char_set( w, 2, w->atck_level + 42 ) ;
		}
	}
	else pl_char_move( w ) ;
}

static void pl29_sp7_3( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		shl29_ef_set( w, 2 ) ;
		ef_hop_set( w ) ;
		pl_se_set( w, 84 ) ;
	}
	pl_char_move( w ) ;
}

static void pl29_sp7_4( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	if( w->cg_prm == 1 ){
		w->cg_prm = 0 ;
		w->xyz.x.w.h += w->rl_flag ? 0xc0000 : -0xc0000 ;
	}
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_char_set( w, 0, 17 ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_se_set( w, 64 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Super combo 8: a leap that catches, and a run of	*/
/*			kicks by a table									*/
/*==============================================================*/
/* step 5's pictures, by the strength: one kick after another till the leap off (61) */
static const Sint32 sp8_char_tbl[3][10] = {
	{ 53, 54, 56, 57, 61, 0, 0, 0, 0, 0 },
	{ 62, 64, 66, 68, 70, 58, 61, 0, 0, 0 },
	{ 63, 65, 67, 69, 71, 72, 59, 60, 61, 0 },
} ;

static void pl29_sp8( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl29_sp8_0,
		pl29_sp8_1,
		pl29_sp8_2,
		pl29_sp8_3,
		pl29_sp8_4,
		pl29_sp8_5,
		pl29_sp8_6,
		pl29_sp8_7,
		pl29_sp8_8,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl29_sp8_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 45 ) ;
}

static void pl29_sp8_1( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->cg_prm = 0 ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -23, 77 ) ;
	}
	pl_char_move( w ) ;
}

static void pl29_sp8_2( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->cg_prm = 0 ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
		w->att_hit_ok = 0 ;
		w->rate_x = w->rl_flag ? -0x60000 : 0x60000 ;
		w->rate_gx = 0 ;
	}
	pl_char_move( w ) ;
}

/* the leap, by the strength */
static void pl29_sp8_3( PLAYER_WORK *w )
{
	Sint32 spd_tbl[3][2] = {
		{ 0x64000, 0 },
		{ 0x74000, 0 },
		{ 0x84000, 0 },
	} ;

	if( w->cg_prm ){
		w->cg_prm = 0 ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
	if( w->cg_type ) pl_move_x( w ) ;
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = w->rl_flag ? spd_tbl[w->atck_level][0] : -spd_tbl[w->atck_level][0] ;
		w->rate_y = 0x49249 ;
		w->rate_gy = -0x5397 ;
		pl_sound_set( w, 10 ) ;
		ef_hop_set( w ) ;
	}
	else pl_char_move( w ) ;
}

/* a catch brings both down; a landing or the screen's side ends it */
static void pl29_sp8_4( PLAYER_WORK *w )
{
	PLAYER_WORK *em ;

	if( w->cg_type ) pl_move( w ) ;
	if( w->att_hit_ok == 1 ){
		em = w->em_w ;
		w->routine_3 ++ ;
		pl_catch_em_set( w ) ;
		em->jump_flag = 0 ;
		em->down_flag = 0 ;
		em->stand_flag = 0 ;
		pl_floor_set( em ) ;
		w->muteki_flag = 1 ;
		w->timer0 = 0 ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_char_set( w, 2, 46 ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_catch_move( w ) ;
		pl_catch_set( w, 108 ) ;
		return ;
	}
	if( pl_land_ck( w ) == 1 || ( !w->rl_flag && w->kabe_flag == 1 ) || ( w->rl_flag == 1 && w->kabe_flag == 2 ) ){
		w->routine_3 = 8 ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_char_set( w, 2, w->atck_level + 47 ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}

/* the kicks, one picture after another from the table */
static void pl29_sp8_5( PLAYER_WORK *w )
{
	Sint32 no ;

	if( w->cg_end_flag < 0 ){
		if( ( no = sp8_char_tbl[w->atck_level][w->timer0] ) == 61 ){
			w->routine_3 ++ ;
			w->rate_x = w->rl_flag ? 0x38000 : -0x38000 ;
			w->rate_gx = w->rl_flag ? -0x240 : 0x240 ;
			w->rate_y = 0x48000 ;
			w->rate_gy = -0x4000 ;
			w->jump_flag = 1 ;
			ef_hop_set( w ) ;
			w->timer0 ++ ;
			if( w->atck_level ) pl_char_set( w, 2, w->atck_level + 72 ) ;
			else pl_char_set( w, 2, no ) ;
		}
		else {
			w->timer0 ++ ;
			pl_char_set( w, 2, no ) ;
		}
	}
	pl_char_move( w ) ;
}

static void pl29_sp8_6( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->rate_y = 0 ;
		w->rate_gy = -0x28000 ;
	}
	pl_char_move( w ) ;
	pl_move( w ) ;
}

static void pl29_sp8_7( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move( w ) ;
	if( pl_land_y_ck( w, 24 ) == 1 ){
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_se_set( w, 64 ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 50 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Super combo 9: two great kicked shots (no command	*/
/*			calls it)											*/
/*==============================================================*/
static void pl29_sp9( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl29_sp9_0,
		pl29_sp9_1,
		pl29_sp9_2,
		pl29_sp9_3,
		pl29_sp9_4,
		pl29_sp9_5,
		pl29_sp9_4,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl29_sp9_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 50 ) ;
}

static void pl29_sp9_1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -19, 43 ) ;
	}
	pl_char_move( w ) ;
}

static void pl29_sp9_2( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_shot_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl29_sp9_3( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		shl29_shot_set( w, 3 ) ;
	}
	pl_char_move( w ) ;
}

static void pl29_sp9_4( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		w->routine_3 ++ ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
	pl_char_move( w ) ;
}

static void pl29_sp9_5( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		shl29_shot_set( w, 4 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl29_chouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl29_chouhatsu0,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl29_chouhatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
	pl_chouhatsu_set( w ) ;
	pl_char_set( w, 2, 75 ) ;
}

/*==============================================================*/
/*			The EX move: move 2's hop and kick					*/
/*==============================================================*/
static void pl29_ex( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl29_ex0,
		pl29_ex1,
		pl29_ex2,
		pl29_ex3,
		pl_sp_end,
		pl29_ex5,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl29_ex0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 78 ) ;
}

static void pl29_ex1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->att_hit_ok = 0 ;
		w->rate_x = 0x24000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x78000 ;
		pl_spd_dir_set( w ) ;
		w->rate_gy = -0x5800 ;
		pl_char_set( w, 2, 79 ) ;
		w->jump_flag = 1 ;
		pl_sound_set( w, 31 ) ;
		ef_hop_set( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl29_ex2( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( w->cg_end_flag < 0 ){
		if( w->att_hit_ok == 1 ){
			w->routine_3 = 5 ;
			w->att_hit_ok = 0 ;
			w->rate_x = 0x20000 ;
			pl_spd_dir_set( w ) ;
			pl_char_set( w, 2, 80 ) ;
			pl_se_set( w, 37 ) ;
		}
	}
	else pl_char_move( w ) ;
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		w->rate_y = -0x10000 ;
		if( w->cg_end_flag < 0 ) return ;
	}
	else return ;
	pl_char_set( w, 2, 81 ) ;
}

static void pl29_ex3( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( w->att_hit_ok == 1 ){
		w->att_hit_ok = 0 ;
		w->rate_x = 0x4000 ;
		pl_spd_dir_set( w ) ;
	}
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_se_set( w, 64 ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
	if( w->cg_end_flag < 0 ) pl_char_set( w, 2, 81 ) ;
	pl_char_move( w ) ;
}

static void pl29_ex5( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( w->rate_y < 0 ){
		w->routine_3 = 3 ;
		w->rate_y = -0x10000 ;
		pl_char_set( w, 2, 81 ) ;
	}
	pl_char_move( w ) ;
}

/****************************************************************/
/*			The throws: on the ground, forward or behind, and	*/
/*			in the air											*/
/****************************************************************/
void pl29_catch( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl29_catch0,
		pl29_catch1,
		pl29_catch2,
	} ;
	static void ( *j_tbl[] )( PLAYER_WORK *w ) = {
		pl29_jcatch0,
		pl29_jcatch1,
	} ;

	if( w->atck_type ){
		if( !w->catch_pk ) j_tbl[w->routine_3]( w ) ;
	}
	else tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl29_catch0( PLAYER_WORK *w )
{
	if( !w->catch_pk ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 76 ) ;
	}
	else {
		w->routine_3 = 2 ;
		w->rl_flag ^= 1 ;
		pl_char_set( w, 2, 77 ) ;
	}
}

/* the hits, one at each frame mark */
static void pl29_catch1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		if( w->cg_type < 0 ) pl_catch_set( w, 68 ) ;
		else if( w->cg_type == 3 ) em->muteki_flag = 1 ;
		else {
			ef_at_set( w, -45, 81 ) ;
			if( w->cg_type == 1 ) pl_catch_hit_set( w, 109 ) ;
		}
		w->cg_type = 0 ;
	}
	if( w->cg_prm ){
		w->xyz.x.w.h += w->rl_flag ? w->cg_prm : -w->cg_prm ;
		w->cg_prm = 0 ;
	}
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

/* the throw behind */
static void pl29_catch2( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_type = 0 ;
		pl_catch_set( w, 72 ) ;
	}
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->xyz.x.w.h += w->rl_flag ? -w->cg_prm : w->cg_prm ;
		if( w->cg_prm == 24 ) pl_land_ef_set( w, 0, 0 ) ;
		w->cg_prm = 0 ;
	}
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

static void pl29_jcatch0( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		pl_catch_set( w, 4 ) ;
	}
	pl_char_move( w ) ;
}

static void pl29_jcatch1( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_nml_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}

/* super combo 8's last step */
static void pl29_sp8_8( PLAYER_WORK *w )
{
	pl_sp_end( w ) ;
}
