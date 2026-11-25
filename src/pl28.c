/* Yuri (character 28): her win poses, entrance, normal attacks, special moves, super combos and
   throws, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl28_def.h"

static void pl28_t3_0( PLAYER_WORK *w ) ;
static void pl28_t3_1( PLAYER_WORK *w ) ;
static void pl28_t3_2( PLAYER_WORK *w ) ;
static void pl28_t3_3( PLAYER_WORK *w ) ;
static void pl28_t3_4( PLAYER_WORK *w ) ;
static void pl28_t3_5( PLAYER_WORK *w ) ;
static void pl28_appear_0( PLAYER_WORK *w ) ;
static void pl28_appear_1( PLAYER_WORK *w ) ;
static void pl28_appear_2( PLAYER_WORK *w ) ;
static void pl28_appear_3( PLAYER_WORK *w ) ;
static void pl28_appear_5( PLAYER_WORK *w ) ;
static void pl28_atck_p0( PLAYER_WORK *w ) ;
static void pl28_atck_k0( PLAYER_WORK *w ) ;
static void pl28_atck_k2( PLAYER_WORK *w ) ;
static void pl28_atck_k3( PLAYER_WORK *w ) ;
static void pl28_atck_cp0( PLAYER_WORK *w ) ;
static void pl28_atck_ck0( PLAYER_WORK *w ) ;
int pl28_ex_ck( PLAYER_WORK *w ) ;
static int sp3_ck( PLAYER_WORK *w ) ;
static int sp4_2_ck( PLAYER_WORK *w ) ;
static int sp4_ck( PLAYER_WORK *w ) ;
static int sp1_ck( PLAYER_WORK *w ) ;
static int sp0_ck( PLAYER_WORK *w ) ;
static int sp2_ck( PLAYER_WORK *w ) ;
static int chouhatsu_ck( PLAYER_WORK *w ) ;
static int sp7_ck( PLAYER_WORK *w ) ;
static int sp8_ck( PLAYER_WORK *w ) ;
static int sp9_ck( PLAYER_WORK *w ) ;
static void pl28_sp0( PLAYER_WORK *w ) ;
static void pl28_sp0_0( PLAYER_WORK *w ) ;
static void pl28_sp0_1( PLAYER_WORK *w ) ;
static void pl28_sp0_2( PLAYER_WORK *w ) ;
static void pl28_sp0_3( PLAYER_WORK *w ) ;
static void pl28_sp1( PLAYER_WORK *w ) ;
static void pl28_sp1_0( PLAYER_WORK *w ) ;
static void pl28_sp1_1( PLAYER_WORK *w ) ;
static void pl28_sp1_2( PLAYER_WORK *w ) ;
static void pl28_sp2( PLAYER_WORK *w ) ;
static void pl28_sp2_0( PLAYER_WORK *w ) ;
static void pl28_sp2_1( PLAYER_WORK *w ) ;
static void pl28_sp2_2( PLAYER_WORK *w ) ;
static void pl28_sp3( PLAYER_WORK *w ) ;
static void pl28_sp3_0( PLAYER_WORK *w ) ;
static void pl28_sp3_1( PLAYER_WORK *w ) ;
static void pl28_sp3_2( PLAYER_WORK *w ) ;
static void pl28_sp3_3( PLAYER_WORK *w ) ;
static void pl28_sp3_4( PLAYER_WORK *w ) ;
static void pl28_sp4( PLAYER_WORK *w ) ;
static void pl28_sp4_0( PLAYER_WORK *w ) ;
static void pl28_sp4_1( PLAYER_WORK *w ) ;
static void pl28_sp4_2( PLAYER_WORK *w ) ;
static void pl28_sp4_3( PLAYER_WORK *w ) ;
static void pl28_sp5( PLAYER_WORK *w ) ;
static void pl28_sp5_0( PLAYER_WORK *w ) ;
static void pl28_sp5_1( PLAYER_WORK *w ) ;
static void pl28_sp5_2( PLAYER_WORK *w ) ;
static void pl28_chouhatsu( PLAYER_WORK *w ) ;
static void pl28_chouhatsu0( PLAYER_WORK *w ) ;
static void pl28_sp7( PLAYER_WORK *w ) ;
static void pl28_sp7_0( PLAYER_WORK *w ) ;
static void pl28_sp7_1( PLAYER_WORK *w ) ;
static void pl28_sp7_2( PLAYER_WORK *w ) ;
static void pl28_sp7_3( PLAYER_WORK *w ) ;
static void pl28_sp7_4( PLAYER_WORK *w ) ;
static void pl28_sp8( PLAYER_WORK *w ) ;
static void pl28_sp8_0( PLAYER_WORK *w ) ;
static void pl28_sp8_1( PLAYER_WORK *w ) ;
static void pl28_sp8_2( PLAYER_WORK *w ) ;
static void pl28_sp8_3( PLAYER_WORK *w ) ;
static void pl28_sp8_4( PLAYER_WORK *w ) ;
static void pl28_sp8_5( PLAYER_WORK *w ) ;
static void pl28_sp9( PLAYER_WORK *w ) ;
static void pl28_sp9_0( PLAYER_WORK *w ) ;
static void pl28_sp9_1( PLAYER_WORK *w ) ;
static void pl28_sp9_2( PLAYER_WORK *w ) ;
static void pl28_sp9_3( PLAYER_WORK *w ) ;
static void pl28_sp9_4( PLAYER_WORK *w ) ;
static void pl28_sp9_5( PLAYER_WORK *w ) ;
static void pl28_sp9_6( PLAYER_WORK *w ) ;
static void pl28_sp9_7( PLAYER_WORK *w ) ;
static void pl28_sp9_8( PLAYER_WORK *w ) ;
static void pl28_sp9_9( PLAYER_WORK *w ) ;
static void pl28_sp9_10( PLAYER_WORK *w ) ;
static void pl28_ex( PLAYER_WORK *w ) ;
static void pl28_ex0( PLAYER_WORK *w ) ;
static void pl28_ex1( PLAYER_WORK *w ) ;
static void pl28_ex2( PLAYER_WORK *w ) ;
static void pl28_ex3( PLAYER_WORK *w ) ;
static void pl28_catch0( PLAYER_WORK *w ) ;
static void pl28_catch1( PLAYER_WORK *w ) ;
static void pl28_catch3( PLAYER_WORK *w ) ;
static void pl28_catch4( PLAYER_WORK *w ) ;
static void pl28_catch5( PLAYER_WORK *w ) ;
static void pl28_catch6( PLAYER_WORK *w ) ;
static void pl28_jcatch0( PLAYER_WORK *w ) ;
static void pl28_jcatch1( PLAYER_WORK *w ) ;
static void pl28_jcatch2( PLAYER_WORK *w ) ;
static void pl28_jcatch3( PLAYER_WORK *w ) ;
static void pl28_jcatch4( PLAYER_WORK *w ) ;

/****************************************************************/
/*			Her effects											*/
/****************************************************************/
void pl28_ef_set( PLAYER_WORK *w )
{
	shl28_ef_init( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl28_t3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl28_t3_0,
		pl28_t3_1,
		pl28_t3_2,
		pl28_t3_3,
		pl28_t3_4,
		pl28_t3_5,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl28_t3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl28_t3_1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by the win's kind, or its own when the system asks for it; held 1200 frames at most */
static void pl28_t3_2( PLAYER_WORK *w )
{
	static Uint8 win_tbl[16] = {
		0, 1, 0, 3, 4, 1, 0, 1, 0, 3, 4, 1, 0, 1, 0, 3,
	} ;

	w->routine_3 ++ ;
	w->timer = 1200 ;
	if( Sys->finish_type == 1 ) pl_char_set( w, 0, 46 ) ;
	else pl_char_set( w, 0, win_tbl[w->win_no] + 44 ) ;
}

/* her voice at the pose's frame, held as long as it lasts */
static void pl28_t3_3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->timer = pl_voice_set( w, w->cg_type ) ;
		w->cg_type = 0 ;
	}
}

static void pl28_t3_4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer == 0 ) w->routine_3 ++ ;
}

static void pl28_t3_5( PLAYER_WORK *w )
{
	pl_act_end( w ) ;
}

/****************************************************************/
/*			The entrance: its own against Sakura, Ryo and Dan	*/
/****************************************************************/
void pl28_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl28_appear_0,
		pl28_appear_1,
		pl28_appear_2,
		pl28_appear_3,
		pl28_appear_1,
		pl28_appear_5,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl28_appear_0( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	w->routine_3 ++ ;
	if( em->pl_type == PL_SAKURA ){
		pl_char_set( w, 0, 80 ) ;
		return ;
	}
	if( em->pl_type == PL_RYO ){
		w->routine_3 = 2 ;
		pl_char_set( w, 0, 81 ) ;
		return ;
	}
	if( em->pl_type == PL_DAN ){
		w->routine_3 = 5 ;
		w->timer = 140 ;
		pl_char_set( w, 0, 47 ) ;
		return ;
	}
	if( w->pl_index == Sys->winner ){
		pl_nml_set( w ) ;
		return ;
	}
	if( random() & 1 ) pl_char_set( w, 0, 36 ) ;
	else pl_char_set( w, 0, 82 ) ;
}

static void pl28_appear_1( PLAYER_WORK *w )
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

/* against Ryo: a hop at the frames that ask for it, then her voice */
static void pl28_appear_2( PLAYER_WORK *w )
{
	if( Sys->move_stop == 0 ){
		if( w->cg_prm ){
			pl_move_y( w ) ;
			if( w->cg_prm == 1 ){
				w->cg_prm = 2 ;
				w->jump_flag = 1 ;
				ef_hop_set( w ) ;
				w->rate_y = 0x66666 ;
				w->rate_gy = -0xa3d7 ;
			}
			if( w->cg_prm == 3 ){
				w->cg_prm = 2 ;
				pl_floor_set( w ) ;
				w->jump_flag = 0 ;
				pl_land_ef_set( w, 0, 0 ) ;
				pl_se_set( w, 64 ) ;
			}
		}
		if( w->cg_type ){
			w->routine_3 ++ ;
			w->timer = pl_voice_set( w, w->cg_type ) ;
			w->cg_type = 0 ;
		}
		pl_char_move( w ) ;
	}
}

static void pl28_appear_3( PLAYER_WORK *w )
{
	if( -- w->timer == 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* against Dan: a wait before the entrance's second part */
static void pl28_appear_5( PLAYER_WORK *w )
{
	if( -- w->timer == 0 ){
		w->routine_3 = 1 ;
		pl_char_set( w, 0, 83 ) ;
	}
	else pl_char_move( w ) ;
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl28_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl28_atck_p0,
		pl_atck_wait,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl28_atck_k0,
		pl_atck_wait,
		pl28_atck_k2,
		pl28_atck_k3,
		pl_atck_wait,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl28_atck_cp0,
		pl_atck_wait,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl28_atck_ck0,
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
static void pl28_atck_p0( PLAYER_WORK *w )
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

/* the kicks, near and far: forward with the middle one a hopping kick */
static void pl28_atck_k0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_dist < 44 ) pl_atck_set( w, 6 ) ;
		else pl_atck_set( w, 7 ) ;
		break ;
	case 1 :
		if( w->atck_sw & KEY_FORWARD ){
			w->routine_3 = 2 ;
			pl_atck_set( w, 30 ) ;
		}
		else if( w->em_dist < 48 ) pl_atck_set( w, 8 ) ;
		else pl_atck_set( w, 9 ) ;
		break ;
	case 2 :
		if( w->em_dist < 52 ) pl_atck_set( w, 10 ) ;
		else pl_atck_set( w, 11 ) ;
		break ;
	}
}

static void pl28_atck_k2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = 0x48000 ;
		w->rate_gx = -0x1800 ;
		w->rate_y = 0x48000 ;
		w->rate_gy = -0x8000 ;
		pl_spd_dir_set( w ) ;
		ef_hop_set( w ) ;
	}
}

static void pl28_atck_k3( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_se_set( w, 64 ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 3, 31 ) ;
	}
}

static void pl28_atck_cp0( PLAYER_WORK *w )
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

static void pl28_atck_ck0( PLAYER_WORK *w )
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
void pl28_jatck( PLAYER_WORK *w )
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
void pl28_com_ck( PLAYER_WORK *w )
{
	if( sp9_ck( w ) ) return ;
	if( sp8_ck( w ) ) return ;
	if( sp7_ck( w ) ) return ;
	if( sp3_ck( w ) ) return ;
	if( sp4_2_ck( w ) ) return ;
	if( sp4_ck( w ) ) return ;
	if( sp2_ck( w ) ) return ;
	if( sp1_ck( w ) ) return ;
	if( sp0_ck( w ) ) return ;
	if( chouhatsu_ck( w ) ) return ;
	if( pl28_ex_ck( w ) ) return ;
}

int pl28_ex_ck( PLAYER_WORK *w )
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

static int sp3_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( com_63214k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* move 4's follow-up: its command again, late in move 4's heavy one and still in the air */
static int sp4_2_ck( PLAYER_WORK *w )
{
	PL28_LOCAL *lw = PL28_LW( w ) ;
	COM_WORK *cw = &w->com_w[5] ;

	if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 7 && w->pl_sp_kind == 4
	 && w->atck_level == 2 && w->routine_3 >= 2 && com_623p( w, cw ) == 1 ){
		if( w->pl_sw.chg & KEY_HP && pl_land_ck( w ) != 1 ){
			lw->follow_flag = 1 ;
			return 1 ;
		}
	}
	return 0 ;
}

static int sp4_ck( PLAYER_WORK *w )
{
	PL28_LOCAL *lw = PL28_LW( w ) ;
	COM_WORK *cw = &w->com_w[4] ;

	if( com_623p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		lw->follow_flag = 0 ;
		return 1 ;
	}
	return 0 ;
}

static int sp1_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( com_236p( w, cw ) == 1 && !w->shot_out_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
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

static int sp2_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( com_214p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 2 ;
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

static int sp7_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;

	if( com_641236p( w, cw ) == 1 && !w->shot_out_cnt && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int sp8_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[8] ;

	if( com_236236p2( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int sp9_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[9] ;

	if( com_236321k( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 9 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* whether a move can be cancelled into another: moves 0 to 2 only while no shot is out */
int pl28_cancel_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 6 :
		w->atck_flag = 0 ;
	case 3 :
	case 4 :
	case 5 :
		return 1 ;
	default :
		break ;
	case 0 :
	case 2 :
	case 1 :
		if( w->shot_out_cnt == 0 ) return 1 ;
		break ;
	case 7 :
		if( w->shot_out_cnt ) break ;
	case 8 :
	case 9 :
		return pl_gauge_cancel_ck( w ) ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves and super combos					*/
/****************************************************************/
void pl28_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl28_sp0,
		pl28_sp1,
		pl28_sp2,
		pl28_sp3,
		pl28_sp4,
		pl28_sp5,
		pl28_chouhatsu,
		pl28_sp7,
		pl28_sp8,
		pl28_sp9,
		pl28_ex,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Special move 0: a hop and a shot down from it		*/
/*==============================================================*/
static void pl28_sp0( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl28_sp0_0,
		pl28_sp0_1,
		pl28_sp0_2,
		pl28_sp0_3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl28_sp0_0( PLAYER_WORK *w )
{
	pl_se_set( w, 60 ) ;
	w->routine_3 ++ ;
	w->jump_flag = 1 ;
	switch( w->atck_level ){
	case 0 :
		w->rate_y = 0x48000 ;
		w->rate_gy = -0x3c00 ;
		break ;
	case 1 :
		w->rate_y = 0x50000 ;
		w->rate_gy = -0x3e00 ;
		break ;
	case 2 :
		w->rate_y = 0x58000 ;
		w->rate_gy = -0x4000 ;
		break ;
	}
	ef_hop_set( w ) ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level ) ;
}

static void pl28_sp0_1( PLAYER_WORK *w )
{
	if( !w->cg_type ) pl_move_y( w ) ;
	if( w->rate_y <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 3 ) ;
	}
	pl_char_move( w ) ;
}

static void pl28_sp0_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		shl28_shot_set( w, w->atck_level + 3 ) ;
	}
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 6 ) ;
	}
}

static void pl28_sp0_3( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_se_set( w, 64 ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
	else if( !w->cg_type ) pl_char_move( w ) ;
}

/*==============================================================*/
/*			Special move 1: a shot								*/
/*==============================================================*/
static void pl28_sp1( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl28_sp1_0,
		pl28_sp1_1,
		pl28_sp1_2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl28_sp1_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 9 ) ;
}

static void pl28_sp1_1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		shl28_shot_set( w, w->atck_level + 6 ) ;
	}
	pl_char_move( w ) ;
}

/* held till the shot is gone */
static void pl28_sp1_2( PLAYER_WORK *w )
{
	if( !w->shot_w ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Special move 2: a blast at arm's length				*/
/*==============================================================*/
static void pl28_sp2( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl28_sp2_0,
		pl28_sp2_1,
		pl28_sp2_2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl28_sp2_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 12 ) ;
}

static void pl28_sp2_1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		shl28_shot_set( w, w->atck_level + 9 ) ;
	}
}

static void pl28_sp2_2( PLAYER_WORK *w )
{
	if( !w->shot_w ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 15 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Special move 3: a rush that catches and slaps		*/
/*==============================================================*/
static void pl28_sp3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl28_sp3_0,
		pl28_sp3_1,
		pl28_sp3_2,
		pl28_sp3_3,
		pl28_sp3_4,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl28_sp3_0( PLAYER_WORK *w )
{
	PL28_LOCAL *lw = PL28_LW( w ) ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = w->rl_flag ? 0x60000 : -0x60000 ;
		w->rate_gx = w->rl_flag ? 0 : 0 ;
		lw->rush_timer = 20 ;
		break ;
	case 1 :
		w->rate_x = w->rl_flag ? 0x60000 : -0x60000 ;
		w->rate_gx = w->rl_flag ? 0 : 0 ;
		lw->rush_timer = 32 ;
		break ;
	case 2 :
		w->rate_x = w->rl_flag ? 0x60000 : -0x60000 ;
		w->rate_gx = w->rl_flag ? 0 : 0 ;
		lw->rush_timer = 44 ;
		break ;
	}
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 18 ) ;
	ef_dir_set( w, w->rl_flag ) ;
}

/* the rush: a catch, or a stop at its time, a hit or the screen's side */
static void pl28_sp3_1( PLAYER_WORK *w )
{
	PL28_LOCAL *lw = PL28_LW( w ) ;

	if( !w->cg_type ) pl_move_x( w ) ;
	if( w->att_hit_ok == 1 ){
		pl_catch_em_set( w ) ;
		pl_catch_voice_set( w ) ;
		w->routine_3 = 3 ;
		pl_char_set( w, 2, w->atck_level + 21 ) ;
		w->timer0 = w->atck_level + 2 ;
		ef_at3_set( w, -50, 60 ) ;
	}
	else if( -- lw->rush_timer == 0 || w->att_hit_ok < 0 || ( !w->rl_flag && w->kabe_flag == 1 )
	 || ( w->rl_flag == 1 && w->kabe_flag == 2 ) ){
		w->routine_3 ++ ;
		ef_dir_set( w, w->rl_flag ) ;
		if( w->att_hit_ok < 0 ){
			w->rate_x = - w->rate_x ;
			w->rate_gx = - ( w->rate_x / 30 ) ;
			pl_char_set( w, 2, w->atck_level + 27 ) ;
			w->jump_flag = 1 ;
			w->rate_y = 0x66666 ;
			w->rate_gy = -0x6d3a ;
			w->rate_x = w->rl_flag ? -0x22222 : 0x22222 ;
			w->rate_gx = 0 ;
		}
		else {
			pl_char_set( w, 2, w->atck_level + 30 ) ;
			w->rate_gx = - ( w->rate_x / 20 ) ;
			w->rate_y = 0 ;
			w->rate_gy = 0 ;
		}
	}
	else pl_char_move( w ) ;
}

/* slowing to a stop, or bounced back off a hit, till the screen's side or the ground */
static void pl28_sp3_2( PLAYER_WORK *w )
{
	if( ( w->rl_flag == 0 && w->kabe_flag == 1 ) || ( w->rl_flag == 1 && w->kabe_flag == 2 ) ){
		w->routine_3 = 5 ;
		pl_char_set( w, 2, 96 ) ;
		return ;
	}
	if( !w->cg_type ){
		pl_move_x( w ) ;
		if( w->jump_flag ){
			pl_move_y( w ) ;
			if( pl_land_ck( w ) == 1 ){
				w->routine_3 = 5 ;
				pl_char_set( w, 2, 96 ) ;
				w->jump_flag = 0 ;
				pl_floor_set( w ) ;
				pl_land_ef_set( w, 0, 0 ) ;
			}
		}
	}
	if( w->cg_end_flag < 0 ){
		w->jump_flag = 0 ;
		w->routine_3 = 5 ;
		pl_char_set( w, 2, 96 ) ;
		pl_floor_set( w ) ;
	}
	else pl_char_move( w ) ;
}

/* the slaps, as many as the strength */
static void pl28_sp3_3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_catch_move( w ) ;
	if( w->cg_prm ){
		if( w->cg_prm != 2 ) pl_catch_hit_set( w, w->atck_level + 85 ) ;
		ef_at3_set( w, -31, 78 ) ;
		w->cg_prm = 0 ;
	}
	if( w->cg_type ){
		w->cg_type = 0 ;
		if( -- w->timer0 <= 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, w->atck_level + 24 ) ;
		}
	}
}

static void pl28_sp3_4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_catch_move( w ) ;
	if( w->cg_prm ){
		if( w->cg_prm != 2 ) pl_catch_hit_set( w, w->atck_level + 85 ) ;
		ef_at3_set( w, -31, 78 ) ;
		w->cg_prm = 0 ;
	}
	if( w->cg_type ){
		w->routine_3 ++ ;
		pl_catch_set( w, 88 ) ;
		ef_at3_set( w, -31, 78 ) ;
	}
}

/*==============================================================*/
/*			Special move 4: a rising punch, and its follow-up	*/
/*==============================================================*/
static void pl28_sp4( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl28_sp4_0,
		pl28_sp4_1,
		pl28_sp4_2,
		pl28_sp4_3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl28_sp4_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = w->rl_flag ? 0x40000 : -0x40000 ;
		w->rate_gx = w->rl_flag ? -0x1000 : 0x1000 ;
		w->rate_y = 0x50000 ;
		w->rate_gy = -0x6000 ;
		break ;
	case 1 :
		w->rate_x = w->rl_flag ? 0x44000 : -0x44000 ;
		w->rate_gx = w->rl_flag ? -0x1000 : 0x1000 ;
		w->rate_y = 0x6c000 ;
		w->rate_gy = -0x6000 ;
		break ;
	case 2 :
		w->rate_x = w->rl_flag ? 0x48000 : -0x48000 ;
		w->rate_gx = w->rl_flag ? -0x1000 : 0x1000 ;
		w->rate_y = 0x70000 ;
		w->rate_gy = -0x6000 ;
		break ;
	}
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 33 ) ;
}

static void pl28_sp4_1( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->jump_flag = 1 ;
		ef_hop_set( w ) ;
		w->cg_prm = 0 ;
		pl_se_set( w, 33 ) ;
	}
	if( w->cg_type ){
		if( w->cg_type == 2 ) pl_move_x( w ) ;
		else pl_move( w ) ;
		if( w->rate_x == 0 ) w->rate_gx = 0 ;
		if( w->rate_y <= 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, w->atck_level + 36 ) ;
		}
	}
	pl_char_move( w ) ;
	if( w->cg_type == 3 ){
		w->cg_type = 2 ;
		if( w->rl_flag ) w->xyz.x.w.h += 16 ;
		else w->xyz.x.w.h -= 16 ;
	}
}

static void pl28_sp4_2( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( w->rate_x == 0 ) w->rate_gx = 0 ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_char_set( w, 2, w->atck_level + 39 ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}

/* landed: the follow-up, if a player asked for it, as move 5 */
static void pl28_sp4_3( PLAYER_WORK *w )
{
	PL28_LOCAL *lw = PL28_LW( w ) ;

	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	pl_char_move( w ) ;
	if( !w->cpu_flag && lw->follow_flag ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->atck_flag = 1 ;
		w->atck_level = 2 ;
	}
}

/*==============================================================*/
/*			Special move 5: move 4's follow-up, a second rise	*/
/*==============================================================*/
static void pl28_sp5( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl28_sp5_0,
		pl28_sp5_1,
		pl28_sp5_2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl28_sp5_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0x20000 ;
	w->rate_gx = 0 ;
	w->rate_y = 0x80000 ;
	w->rate_gy = -0x4000 ;
	pl_spd_dir_set( w ) ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, 42 ) ;
}

static void pl28_sp5_1( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->jump_flag = 1 ;
		ef_hop_set( w ) ;
		w->cg_prm = 0 ;
		pl_se_set( w, 33 ) ;
	}
	if( w->cg_type != 0 ){
		pl_move( w ) ;
		if( w->rate_y <= 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, 43 ) ;
		}
	}
	pl_char_move( w ) ;
}

static void pl28_sp5_2( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 44 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl28_chouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl28_chouhatsu0,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl28_chouhatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
	pl_chouhatsu_set( w ) ;
	pl_char_set( w, 2, 45 ) ;
}

/*==============================================================*/
/*			Super combo 7: a great shot							*/
/*==============================================================*/
static void pl28_sp7( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl28_sp7_0,
		pl28_sp7_1,
		pl28_sp7_2,
		pl28_sp7_3,
		pl28_sp7_4,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl28_sp7_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 46 ) ;
}

static void pl28_sp7_1( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -13, 53 ) ;
	}
	pl_char_move( w ) ;
}

static void pl28_sp7_2( PLAYER_WORK *w )
{
	if( !w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_shot_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl28_sp7_3( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->timer0 = 35 ;
		shl28_shot_set( w, w->atck_level ) ;
	}
	pl_char_move( w ) ;
}

static void pl28_sp7_4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer0 <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 49 ) ;
	}
}

/*==============================================================*/
/*			Super combo 8: a rush into a rising punch			*/
/*==============================================================*/
static void pl28_sp8( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl28_sp8_0,
		pl28_sp8_1,
		pl28_sp8_2,
		pl28_sp8_3,
		pl28_sp8_4,
		pl28_sp8_5,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl28_sp8_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0x80000 ;
	w->rate_gx = -0x8000 ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 50 ) ;
}

static void pl28_sp8_1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 16, 61 ) ;
	}
	pl_char_move( w ) ;
}

/* the rush, till its frames start the rise or it slows to a stop */
static void pl28_sp8_2( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[6] = {
		0x80000, 0x80000,
		0xc0000, 0xa0000,
		0xc0000, 0xa0000,
	} ;

	pl_char_move( w ) ;
	if( w->cg_type < 0 ){
		w->routine_3 ++ ;
		w->rate_gx = -0x8000 ;
		w->rate_gy = -0x6000 ;
		w->rate_x = spd_tbl[w->atck_level * 2] ;
		w->rate_y = spd_tbl[w->atck_level * 2 + 1] ;
		return ;
	}
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		w->rate_x = 0x80000 ;
		w->rate_gx = -0x8000 ;
	}
	if( w->cg_type == 0 ){
		if( w->sa_stop_flag ){
			w->sa_stop_flag = 0 ;
			pl_sa_atck_set( w ) ;
			ef_follow_set( w, 16 ) ;
		}
		pl_move_x_dir( w ) ;
		if( w->rate_x < 0 ){
			w->rate_x = 0 ;
			w->rate_gx = 0 ;
		}
	}
}

static void pl28_sp8_3( PLAYER_WORK *w )
{
	if( w->rate_x < 0 ) w->routine_3 ++ ;
	else {
		if( w->cg_type == 0 ){
			if( w->jump_flag == 0 ){
				w->jump_flag = 1 ;
				ef_hop_set( w ) ;
				if( w->atck_level == 1 ) pl_sound_set( w, 34 ) ;
				pl_se_set( w, 33 ) ;
				pl_se_set( w, 60 ) ;
			}
			pl_move_y( w ) ;
		}
		pl_move_x_dir( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl28_sp8_4( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 53 ) ;
	}
	pl_char_move( w ) ;
}

static void pl28_sp8_5( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_floor_set( w ) ;
		w->atck_flag = 0 ;
		pl_char_set( w, 2, w->atck_level + 56 ) ;
	}
	else if( !w->cg_type ) pl_char_move( w ) ;
}

/*==============================================================*/
/*			Super combo 9: a rushing kick that catches, and		*/
/*			the kicks up after the opponent						*/
/*==============================================================*/
static void pl28_sp9( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl28_sp9_0,
		pl28_sp9_1,
		pl28_sp9_2,
		pl28_sp9_3,
		pl28_sp9_4,
		pl28_sp9_5,
		pl28_sp9_6,
		pl28_sp9_7,
		pl28_sp9_8,
		pl28_sp9_9,
		pl28_sp9_10,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl28_sp9_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 59 ) ;
}

static void pl28_sp9_1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 16, 61 ) ;
	}
	pl_char_move( w ) ;
}

static void pl28_sp9_2( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
		w->timer0 = 30 ;
		w->rate_x = w->rl_flag ? 0x80000 : -0x80000 ;
		w->rate_gx = 0 ;
		pl_char_set( w, 2, w->atck_level + 62 ) ;
		pl_sound_set( w, 41 ) ;
		ef_dir_set( w, w->rl_flag ) ;
	}
	pl_char_move( w ) ;
}

/* the rush: a catch, a hop back off a hit, or a stop at its time */
static void pl28_sp9_3( PLAYER_WORK *w )
{
	PLAYER_WORK *em ;

	if( w->cg_type ){
		pl_char_move( w ) ;
		return ;
	}
	pl_move_x( w ) ;
	if( w->att_hit_ok < 0 ){
		w->routine_3 = 6 ;
		w->jump_flag = 1 ;
		w->rate_x = w->rl_flag ? -0x38000 : 0x38000 ;
		w->rate_y = 0x68000 ;
		w->rate_gy = -0x5800 ;
		pl_char_set( w, 2, w->atck_level + 65 ) ;
		ef_hop_set( w ) ;
		return ;
	}
	if( w->att_hit_ok ){
		em = w->em_w ;
		w->routine_3 ++ ;
		pl_catch_em_set( w ) ;
		em->jump_flag = 0 ;
		em->down_flag = 0 ;
		em->stand_flag = 0 ;
		w->muteki_flag = 1 ;
		switch( w->atck_level ){
		case 0 :
			w->timer0 = 3 ;
			break ;
		case 1 :
			w->timer0 = 5 ;
			break ;
		case 2 :
			w->timer0 = 7 ;
			break ;
		}
		w->jump_flag = 1 ;
		w->rate_y = 0x1800 ;
		w->rate_gy = 0 ;
		pl_char_set( w, 2, w->atck_level + 68 ) ;
		ef_hop_set( w ) ;
		pl_catch_move( w ) ;
		pl_catch_set( w, 81 ) ;
	}
	else if( -- w->timer0 <= 0 ){
		w->routine_3 = 7 ;
		w->rate_gx = w->rl_flag ? -0xaaaa : 0xaaaa ;
		pl_char_set( w, 2, w->atck_level + 71 ) ;
	}
	pl_char_move( w ) ;
}

/* the kicks up, one at each of the frames that ask for one; the heavy one ends on its own */
static void pl28_sp9_4( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		if( -- w->timer0 <= 0 ){
			if( w->atck_level == 2 ){
				w->routine_3 = 8 ;
				w->rate_x = w->rl_flag ? -0x18000 : 0x18000 ;
				pl_char_set( w, 2, 74 ) ;
				w->rate_y = 0x6c000 ;
				w->rate_gy = -0x6c00 ;
			}
			else {
				w->routine_3 ++ ;
				w->xyz.y.l += 0x200000 ;
				w->rate_x = w->rl_flag ? -0x3c000 : 0x3c000 ;
				w->rate_y = 0x7b6db ;
				w->rate_gy = -0x8d0f ;
				pl_char_set( w, 2, w->atck_level + 75 ) ;
			}
		}
	}
	pl_char_move( w ) ;
}

static void pl28_sp9_5( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 = 7 ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->rate_x = w->rate_gx = 0 ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 78 ) ;
	}
	pl_char_move( w ) ;
}

static void pl28_sp9_6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		w->rate_gx = 0 ;
		w->rate_x = 0 ;
		w->rate_gy = 0 ;
		w->rate_y = 0 ;
		pl_char_set( w, 2, w->atck_level + 81 ) ;
	}
}

static void pl28_sp9_7( PLAYER_WORK *w )
{
	pl_move_x( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else pl_char_move( w ) ;
}

static void pl28_sp9_8( PLAYER_WORK *w )
{
	if( w->cg_type ) pl_move_y( w ) ;
	if( w->cg_prm ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl28_sp9_9( PLAYER_WORK *w )
{
	if( w->cg_type ) pl_move_y( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 84 ) ;
	}
	pl_char_move( w ) ;
}

static void pl28_sp9_10( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		pl_se_set( w, 64 ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_nml_set( w ) ;
	}
	pl_char_move( w ) ;
	if( w->cg_type ) w->cg_type = 0 ;
}

/*==============================================================*/
/*			The EX move: move 4's light rise					*/
/*==============================================================*/
static void pl28_ex( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl28_ex0,
		pl28_ex1,
		pl28_ex2,
		pl28_ex3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl28_ex0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = w->rl_flag ? 0x40000 : -0x40000 ;
	w->rate_gx = w->rl_flag ? -0x1000 : 0x1000 ;
	w->rate_y = 0x50000 ;
	w->rate_gy = -0x6000 ;
#ifdef CVS2_REV2
	pl_char_set( w, 2, 92 ) ;
#else
	w->jump_flag = 1 ;
	pl_char_set( w, 2, 92 ) ;
	ef_hop_set( w ) ;
#endif
}

static void pl28_ex1( PLAYER_WORK *w )
{
	if( w->cg_prm ){
#ifdef CVS2_REV2
		w->jump_flag = 1 ;
		ef_hop_set( w ) ;
#endif
		w->cg_prm = 0 ;
		pl_se_set( w, 33 ) ;
	}
	if( w->cg_type ){
		if( w->cg_type == 2 ) pl_move_x( w ) ;
		else pl_move( w ) ;
		if( w->rate_x == 0 ) w->rate_gx = 0 ;
		if( w->rate_y <= 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, 93 ) ;
		}
	}
	pl_char_move( w ) ;
}

static void pl28_ex2( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( w->rate_x == 0 ) w->rate_gx = 0 ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_char_set( w, 2, 94 ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl28_ex3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else pl_char_move( w ) ;
}

/****************************************************************/
/*			The throws: on the ground, forward or behind, and	*/
/*			in the air											*/
/****************************************************************/
void pl28_catch( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl28_catch0,
		pl28_catch1,
		pl_sp_end,
		pl28_catch3,
		pl28_catch4,
		pl28_catch5,
		pl28_catch6,
	} ;
	static void ( *j_tbl[] )( PLAYER_WORK *w ) = {
		pl28_jcatch0,
		pl28_jcatch1,
		pl28_jcatch2,
		pl28_jcatch3,
		pl28_jcatch4,
	} ;

	if( w->atck_type ){
		if( !w->catch_pk ) j_tbl[w->routine_3]( w ) ;
	}
	else tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl28_catch0( PLAYER_WORK *w )
{
	if( !w->catch_pk ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 85 ) ;
	}
	else {
		w->routine_3 = 3 ;
		w->rl_flag = ( w->rl_flag + 1 ) & 1 ;
		w->rl_waza = ( w->rl_waza + 1 ) & 1 ;
		pl_char_set( w, 2, 86 ) ;
	}
}

static void pl28_catch1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		if( w->cg_prm != 2 ) pl_se_set( w, 33 ) ;
		else ef_at_set( w, -31, 78 ) ;
		w->cg_prm = 0 ;
	}
	if( w->cg_type ){
		w->routine_3 ++ ;
		pl_catch_set( w, 66 ) ;
	}
}

static void pl28_catch3( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		pl_catch_set( w, 67 ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_prm ){
			w->xyz.x.w.h += w->rl_flag ? -w->cg_prm : w->cg_prm ;
			w->cg_prm = 0 ;
		}
	}
}

/* thrown: a hop back over the opponent */
static void pl28_catch4( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = w->rl_flag ? 0 : 0 ;
		w->rate_y = 0x45d17 ;
		w->rate_gy = -0x32c6 ;
		pl_char_set( w, 2, 95 ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_prm ){
			w->xyz.x.w.h += w->rl_flag ? -w->cg_prm : w->cg_prm ;
			w->cg_prm = 0 ;
		}
	}
}

static void pl28_catch5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_se_set( w, 64 ) ;
		pl_char_set( w, 2, 88 ) ;
	}
}

static void pl28_catch6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->rl_flag ^= 1 ;
		pl_nml_set( w ) ;
	}
}

static void pl28_jcatch0( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	w->routine_3 ++ ;
	pl_char_set( w, 2, 87 ) ;
	if( w->rate_y > 0 ) w->rate_y = 0 ;
}

/* down with the opponent, slammed */
static void pl28_jcatch1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		pl_jump_move( w ) ;
		if( pl_land_ck( w ) == 1 ){
			w->routine_3 ++ ;
			pl_floor_set( w ) ;
			w->jump_flag = 0 ;
			pl_land_ef_set( w, 0, 0 ) ;
			ef_slam_set( w, -32, 0 ) ;
			pl_se52_set( w ) ;
			pl_se5_set( w ) ;
			pl_char_set( w, 2, 89 ) ;
		}
	}
	pl_char_move( w ) ;
}

/* the opponent turned and thrown, and a leap back off */
static void pl28_jcatch2( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_catch_set( w, 77 ) ;
		em->rl_flag ^= 1 ;
		w->jump_flag = 1 ;
		w->rate_x = w->rl_flag ? 0x24924 : -0x24924 ;
		w->rate_gx = w->rl_flag ? -0xa72 : 0xa72 ;
		w->rate_y = 0x49249 ;
		w->rate_gy = -0x29cb ;
		pl_char_set( w, 2, 90 ) ;
	}
}

static void pl28_jcatch3( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_se_set( w, 64 ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 91 ) ;
	}
	pl_char_move( w ) ;
}

static void pl28_jcatch4( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->rl_flag ^= 1 ;
		pl_nml_set( w ) ;
	}
	pl_char_move( w ) ;
}
