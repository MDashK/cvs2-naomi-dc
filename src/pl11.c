/* Sakura (character 11): her win poses, entrances, normal attacks, special moves and super combos, each
   a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl11_def.h"

static void pl11_t3_0( PLAYER_WORK *w ) ;
static void pl11_t3_1( PLAYER_WORK *w ) ;
static void pl11_t3_2( PLAYER_WORK *w ) ;
static void pl11_t3_end( PLAYER_WORK *w ) ;
static void pl11_t3_3( PLAYER_WORK *w ) ;
static void pl11_win0( PLAYER_WORK *w ) ;
static void pl11_win1( PLAYER_WORK *w ) ;
static void pl11_win2( PLAYER_WORK *w ) ;
static void pl11_appear_0( PLAYER_WORK *w ) ;
static void pl11_appear_1( PLAYER_WORK *w ) ;
static void pl11_appear28_0( PLAYER_WORK *w ) ;
static void pl11_appear28_1( PLAYER_WORK *w ) ;
static void pl11_appear28_2( PLAYER_WORK *w ) ;
static void pl11_appear28_3( PLAYER_WORK *w ) ;
static void pl11_appear28_4( PLAYER_WORK *w ) ;
static void pl11_appear38_0( PLAYER_WORK *w ) ;
static void pl11_appear38_1( PLAYER_WORK *w ) ;
static void pl11_appear38_2( PLAYER_WORK *w ) ;
static void pl11_appear38_3( PLAYER_WORK *w ) ;
static void pl11_atck_p0( PLAYER_WORK *w ) ;
static void pl11_atck_k0( PLAYER_WORK *w ) ;
static void pl11_atck_k1( PLAYER_WORK *w ) ;
static void pl11_atck_cp0( PLAYER_WORK *w ) ;
static void pl11_atck_ck0( PLAYER_WORK *w ) ;
int pl11_ex_ck( PLAYER_WORK *w ) ;
static int shinkuu_hadou_ck( PLAYER_WORK *w ) ;
static int midare_ck( PLAYER_WORK *w ) ;
static int haru_ck( PLAYER_WORK *w ) ;
static int shouou_ck( PLAYER_WORK *w ) ;
static int otoshi_ck( PLAYER_WORK *w ) ;
static int hadou_ck( PLAYER_WORK *w ) ;
static int shunpuu_ck( PLAYER_WORK *w ) ;
static int shunpuu2_ck( PLAYER_WORK *w ) ;
static int jshunpuu_ck( PLAYER_WORK *w ) ;
static int j236k_ck( PLAYER_WORK *w ) ;
static int chouhatsu_ck( PLAYER_WORK *w ) ;
static void pl11_sp0( PLAYER_WORK *w ) ;
static void pl11_sp0_0( PLAYER_WORK *w ) ;
static void pl11_sp0_1( PLAYER_WORK *w ) ;
static void pl11_sp0_2( PLAYER_WORK *w ) ;
static void pl11_shouou( PLAYER_WORK *w ) ;
static void pl11_shouou0( PLAYER_WORK *w ) ;
static void pl11_shouou1( PLAYER_WORK *w ) ;
static void pl11_shouou2( PLAYER_WORK *w ) ;
static void pl11_shouou3( PLAYER_WORK *w ) ;
static void pl11_shunpuu( PLAYER_WORK *w ) ;
static void pl11_shunpuu0( PLAYER_WORK *w ) ;
static void pl11_shunpuu1( PLAYER_WORK *w ) ;
static void pl11_shunpuu2( PLAYER_WORK *w ) ;
static void pl11_nml_end( PLAYER_WORK *w ) ;
static void pl11_chouhatsu( PLAYER_WORK *w ) ;
static void pl11_chouhatsu0( PLAYER_WORK *w ) ;
static void pl11_jshunpuu( PLAYER_WORK *w ) ;
static void pl11_jshunpuu0( PLAYER_WORK *w ) ;
static void pl11_jshunpuu1( PLAYER_WORK *w ) ;
static void pl11_shinkuu_hadou( PLAYER_WORK *w ) ;
static void pl11_shinkuu_hadou0( PLAYER_WORK *w ) ;
static void pl11_shinkuu_hadou1( PLAYER_WORK *w ) ;
static void pl11_shinkuu_hadou2( PLAYER_WORK *w ) ;
static void pl11_shinkuu_hadou3( PLAYER_WORK *w ) ;
static void pl11_midare( PLAYER_WORK *w ) ;
static void pl11_midare0( PLAYER_WORK *w ) ;
static void pl11_midare1( PLAYER_WORK *w ) ;
static void pl11_midare2( PLAYER_WORK *w ) ;
static void pl11_midare3( PLAYER_WORK *w ) ;
static void pl11_midare4( PLAYER_WORK *w ) ;
static void pl11_midare5( PLAYER_WORK *w ) ;
static void pl11_haru( PLAYER_WORK *w ) ;
static void pl11_haru0( PLAYER_WORK *w ) ;
static void pl11_haru1( PLAYER_WORK *w ) ;
static void pl11_haru2( PLAYER_WORK *w ) ;
static void pl11_haru3( PLAYER_WORK *w ) ;
static void pl11_haru4( PLAYER_WORK *w ) ;
static void pl11_sp8( PLAYER_WORK *w ) ;
static void pl11_sp8_0( PLAYER_WORK *w ) ;
static void pl11_sp8_1( PLAYER_WORK *w ) ;
static void pl11_sp8_2( PLAYER_WORK *w ) ;
static void pl11_sp9( PLAYER_WORK *w ) ;
static void pl11_sp9_0( PLAYER_WORK *w ) ;
static void pl11_sp9_1( PLAYER_WORK *w ) ;
static void pl11_sp9_2( PLAYER_WORK *w ) ;
static void pl11_hadou( PLAYER_WORK *w ) ;
static void pl11_hadou0( PLAYER_WORK *w ) ;
static void pl11_hadou1( PLAYER_WORK *w ) ;
static void pl11_hadou2( PLAYER_WORK *w ) ;
static void pl11_hadou3( PLAYER_WORK *w ) ;
static void pl11_shunpuu2nd( PLAYER_WORK *w ) ;
static void pl11_shunpuu2nd0( PLAYER_WORK *w ) ;
static void pl11_shunpuu2nd1( PLAYER_WORK *w ) ;
static void pl11_shunpuu2nd2( PLAYER_WORK *w ) ;
static void pl11_j236k( PLAYER_WORK *w ) ;
static void pl11_j236k0( PLAYER_WORK *w ) ;
static void pl11_j236k1( PLAYER_WORK *w ) ;
static void pl11_j236k2( PLAYER_WORK *w ) ;
static void pl11_j236k3( PLAYER_WORK *w ) ;
static void pl11_ex( PLAYER_WORK *w ) ;
static void pl11_ex0( PLAYER_WORK *w ) ;
static void pl11_ex1( PLAYER_WORK *w ) ;
static void pl11_ex2( PLAYER_WORK *w ) ;
static void pl11_ex3( PLAYER_WORK *w ) ;
static void pl11_otoshi( PLAYER_WORK *w ) ;
static void pl11_otoshi0( PLAYER_WORK *w ) ;
static void pl11_otoshi1( PLAYER_WORK *w ) ;
static void pl11_otoshi2( PLAYER_WORK *w ) ;
static void pl11_otoshi3( PLAYER_WORK *w ) ;
static void pl11_otoshi4( PLAYER_WORK *w ) ;
static void pl11_otoshi5( PLAYER_WORK *w ) ;
static void pl11_otoshi6( PLAYER_WORK *w ) ;
static void pl11_otoshi7( PLAYER_WORK *w ) ;
static void pl11_otoshi8( PLAYER_WORK *w ) ;
static void pl11_otoshi9( PLAYER_WORK *w ) ;
static void pl11_otoshi10( PLAYER_WORK *w ) ;
static void pl11_otoshi_land( PLAYER_WORK *w ) ;
static int pl11_otoshi_hit_ck( PLAYER_WORK *w ) ;
static void pl11_catch_t0( PLAYER_WORK *w ) ;
static void pl11_catch_t1( PLAYER_WORK *w ) ;
static void pl11_catch_t2( PLAYER_WORK *w ) ;
static void pl11_catch_t3( PLAYER_WORK *w ) ;
static void pl11_catch_t4( PLAYER_WORK *w ) ;
static void pl11_catch_t5( PLAYER_WORK *w ) ;
static void pl11_catch_t6( PLAYER_WORK *w ) ;
static void pl11_catch_h0( PLAYER_WORK *w ) ;
static void pl11_catch_h1( PLAYER_WORK *w ) ;
static void pl11_catch_h2( PLAYER_WORK *w ) ;
static void pl11_catch_h3( PLAYER_WORK *w ) ;

/****************************************************************/
/*			Her effects											*/
/****************************************************************/
void pl11_ef_set( PLAYER_WORK *w )
{
	shl11_ef_init( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl11_t3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl11_t3_0,
		pl11_t3_1,
		pl11_t3_2,
		pl11_t3_3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl11_t3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
	PL11_LW( w )->win_step = 0 ;
}

static void pl11_t3_1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl11_t3_2( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
}

static void pl11_t3_end( PLAYER_WORK *w )
{
	pl_act_end( w ) ;
}

/* the pose, by the win's kind */
static void pl11_t3_3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl11_win0,
		pl11_win1,
		pl11_win2,
		pl11_win1,
		pl11_win1,
		pl11_win1,
	} ;

	tbl[w->win_no]( w ) ;
}

/* a pose, then another of two for a while */
static void pl11_win0( PLAYER_WORK *w )
{
	switch( PL11_LW( w )->win_step ){
	case 0 :
		PL11_LW( w )->win_step ++ ;
		w->timer0 = 30 ;
		pl_char_set( w, 0, 44 ) ;
		break ;
	case 1 :
		if( w->cg_end_flag < 0 ){
			if( random() & 1 ) pl_char_set( w, 0, 88 ) ;
			else pl_char_set( w, 0, 89 ) ;
		}
		else pl_char_move( w ) ;
		if( !w->timer0 ) pl_win_end( w ) ;
		else w->timer0 -- ;
		break ;
	}
}

static void pl11_win1( PLAYER_WORK *w )
{
	switch( PL11_LW( w )->win_step ){
	case 0 :
		PL11_LW( w )->win_step ++ ;
		pl_char_set( w, 0, w->win_no + 44 ) ;
		break ;
	case 1 :
		pl11_t3_end( w ) ;
		break ;
	}
}

/* with an effect once the pose has reached it */
static void pl11_win2( PLAYER_WORK *w )
{
	switch( PL11_LW( w )->win_step ){
	case 0 :
		PL11_LW( w )->win_step ++ ;
		pl_char_set( w, 0, w->win_no + 44 ) ;
		break ;
	case 1 :
		pl_char_move( w ) ;
		if( w->cg_type ){
			PL11_LW( w )->win_step ++ ;
			w->cg_type = 0 ;
			shl11_win_ef_set( w ) ;
		}
		break ;
	case 2 :
		pl11_t3_end( w ) ;
		break ;
	}
}

/****************************************************************/
/*			The entrances: her own, and against two others		*/
/****************************************************************/
void pl11_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl11_appear_0,
		pl11_appear_1,
	} ;
	static void ( *tbl28[] )( PLAYER_WORK *w ) = {
		pl11_appear28_0,
		pl11_appear28_1,
		pl11_appear28_2,
		pl11_appear28_3,
		pl11_appear28_4,
	} ;
	static void ( *tbl38[] )( PLAYER_WORK *w ) = {
		pl11_appear38_0,
		pl11_appear38_1,
		pl11_appear38_2,
		pl11_appear38_3,
	} ;
	PLAYER_WORK *em = w->em_w ;

	if( em->pl_type == PL_YURI ) tbl28[w->routine_3]( w ) ;
	else if( em->pl_type == PL_ATHENA ) tbl38[w->routine_3]( w ) ;
	else tbl[w->routine_3]( w ) ;
}

static void pl11_appear_0( PLAYER_WORK *w )
{
	if( w->pl_index == Sys->winner ){
		pl_nml_set( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	pl_char_set( w, 0, 36 ) ;
}

static void pl11_appear_1( PLAYER_WORK *w )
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

static void pl11_appear28_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL11_LW( w )->entry_timer = 42 ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl11_appear28_1( PLAYER_WORK *w )
{
	if( !Sys->move_stop ){
		PL11_LW( w )->entry_timer -- ;
	if( PL11_LW( w )->entry_timer <= 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 0, 84 ) ;
			PL11_LW( w )->entry_timer = 40 ;
		}
	}
	pl_char_move( w ) ;
}

static void pl11_appear28_2( PLAYER_WORK *w )
{
	PL11_LW( w )->entry_timer -- ;
	if( PL11_LW( w )->entry_timer <= 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl11_appear28_3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 85 ) ;
	}
	pl_char_move( w ) ;
}

static void pl11_appear28_4( PLAYER_WORK *w )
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

static void pl11_appear38_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl11_appear38_1( PLAYER_WORK *w )
{
	if( !Sys->move_stop ){
		w->routine_3 ++ ;
		PL11_LW( w )->entry_timer = 56 ;
		pl_char_set( w, 0, 84 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl11_appear38_2( PLAYER_WORK *w )
{
	PL11_LW( w )->entry_timer -- ;
	if( PL11_LW( w )->entry_timer <= 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl11_appear38_3( PLAYER_WORK *w )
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
void pl11_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl11_atck_p0,
		pl_atck_wait,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl11_atck_k0,
		pl11_atck_k1,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl11_atck_cp0,
		pl_atck_wait,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl11_atck_ck0,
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

/* the punches, near or far */
static void pl11_atck_p0( PLAYER_WORK *w )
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
		if( w->em_dist < 68 ) no = 4 ;
		else no = 5 ;
		break ;
	}
	pl_atck_set( w, no ) ;
}

/* the kicks, near or far, and the medium forward */
static void pl11_atck_k0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_dist < 48 ) no = 6 ;
		else no = 7 ;
		break ;
	case 1 :
		if( w->atck_sw & KEY_FORWARD ) no = 30 ;
		else if( w->em_dist < 48 ) no = 8 ;
		else no = 9 ;
		break ;
	case 2 :
		if( w->em_dist < 54 ) no = 10 ;
		else no = 11 ;
		break ;
	}
	pl_atck_set( w, no ) ;
}

/* stepped forward as the kick's frame says */
static void pl11_atck_k1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		if( w->rl_flag ) w->xyz.x.w.h += 2 ;
		else w->xyz.x.w.h -= 2 ;
	}
	pl_atck_wait( w ) ;
}

static void pl11_atck_cp0( PLAYER_WORK *w )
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

static void pl11_atck_ck0( PLAYER_WORK *w )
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
/*			The attacks in the air								*/
/****************************************************************/
void pl11_jatck( PLAYER_WORK *w )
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
/*			Whether a move can be cancelled						*/
/****************************************************************/
int pl11_cancel_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 5 :
		if( w->shot_out_cnt ) break ;
		return pl_gauge_cancel_ck( w ) ;
	case 7 :
	case 6 :
		return pl_gauge_cancel_ck( w ) ;
		break ;
	case 0 :
		if( !w->shot_out_cnt ){
			w->pl_sp_kind = 10 ;
			return 1 ;
		}
		break ;
	case 4 :
		if( w->jump_flag ) return 1 ;
		break ;
	case 11 :
		if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 7 && w->pl_sp_kind == 2 ) return 1 ;
		break ;
	case 1 :
	case 2 :
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			The commands										*/
/****************************************************************/
void pl11_com_ck( PLAYER_WORK *w )
{
	if( shinkuu_hadou_ck( w ) ) return ;
	if( midare_ck( w ) ) return ;
	if( haru_ck( w ) ) return ;
	if( shouou_ck( w ) ) return ;
	if( hadou_ck( w ) ) return ;
	if( otoshi_ck( w ) ) return ;
	if( shunpuu_ck( w ) ) return ;
	if( shunpuu2_ck( w ) ) return ;
	if( jshunpuu_ck( w ) ) return ;
	if( j236k_ck( w ) ) return ;
	if( chouhatsu_ck( w ) ) return ;
	if( pl11_ex_ck( w ) ) return ;
}

int pl11_ex_ck( PLAYER_WORK *w )
{
	if( w->gc_attack_ok == 1 && com_6mpmk( w ) == 1 && pl_ex_ok_ck( w ) == 1 ){
		w->pl_sp_kind = 13 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 1 ;
		pl_ex_set( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* Shinkuu Hadouken */
static int shinkuu_hadou_ck( PLAYER_WORK *w )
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

/* Midare Zakura */
static int midare_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( com_236236k2( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Haru Ichiban */
static int haru_ck( PLAYER_WORK *w )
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

/* Shouoken */
static int shouou_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( com_623p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Sakura Otoshi */
static int otoshi_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[14] ;

	if( com_623k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 14 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Hadouken */
static int hadou_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[10] ;

	if( com_236p( w, cw ) == 1 && !w->shot_out_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 10 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Shunpuukyaku */
static int shunpuu_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( com_214k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the command again during the Shunpuukyaku, once she is up: its kick kept */
static int shunpuu2_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[11] ;

	if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 7 && w->pl_sp_kind == 2 ){
		cw->face_flag = 1 ;
		if( com_214k( w, cw ) == 1 && w->jump_flag ){
			PL11_LW( w )->shunpuu2_flag = 1 ;
			PL11_LW( w )->shunpuu2_level = 0 ;
			if( w->pl_sw.chg & KEY_HK ) PL11_LW( w )->shunpuu2_level = 2 ;
			else if( w->pl_sw.chg & KEY_MK ) PL11_LW( w )->shunpuu2_level = 1 ;
			com_clear( cw ) ;
		}
	}
	return 0 ;
}

/* Shunpuukyaku in the air */
static int jshunpuu_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( com_214k( w, cw ) == 1 && w->jump_flag && pl_jsp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* a kick down from the air, high enough */
static int j236k_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[12] ;
	int y ;

	if( com_236k( w, cw ) == 1 && w->jump_flag ){
		y = 64 ;
		if( w->rate_y < 0 ) y = 88 ;
		if( w->xyz.y.w.h + w->ground_y > y ){
			if( pl_jsp_ok_ck( w ) == 1 ){
				pl_sp_set( w ) ;
				w->pl_sp_kind = 12 ;
				w->atck_flag = 1 ;
				pl_sp_start_k( w, cw ) ;
				return 1 ;
			}
		}
	}
	return 0 ;
}

/* the taunt */
static int chouhatsu_ck( PLAYER_WORK *w )
{
	if( com_start( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->atck_flag = 1 ;
		w->rl_flag = w->rl_waza ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl11_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl11_sp0,
		pl11_shouou,
		pl11_shunpuu,
		pl11_chouhatsu,
		pl11_jshunpuu,
		pl11_shinkuu_hadou,
		pl11_midare,
		pl11_haru,
		pl11_sp8,
		pl11_sp9,
		pl11_hadou,
		pl11_shunpuu2nd,
		pl11_j236k,
		pl11_ex,
		pl11_otoshi,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/* the computer's, the same */
void pl11_cpu_sp_atck( PLAYER_WORK *w )
{
	pl11_sp_atck( w ) ;
}

/*==============================================================*/
/*			A Hadouken held to grow								*/
/*==============================================================*/
static void pl11_sp0( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl11_sp0_0,
		pl11_sp0_1,
		pl11_sp0_2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl11_sp0_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL11_LW( w )->hadou_btn_flag = 0 ;
	PL11_LW( w )->hadou_level = 0 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, 14 ) ;
}

/* its button pressed again while the pose runs makes it one step bigger, up to two */
static void pl11_sp0_1( PLAYER_WORK *w )
{
	static Uint16 sw_tbl[] = { 0x100, 0x200, 0x400 } ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		if( PL11_LW( w )->hadou_btn_flag ){
			PL11_LW( w )->hadou_btn_flag = 0 ;
			if( PL11_LW( w )->hadou_level != 2 ){
				PL11_LW( w )->hadou_level ++ ;
				pl_char_set( w, 2, PL11_LW( w )->hadou_level + 15 ) ;
				return ;
			}
		}
		w->routine_3 ++ ;
		w->yoke_flag = 1 ;
		w->atck_level = PL11_LW( w )->hadou_level ;
		pl_char_set( w, 2, w->atck_level + 18 ) ;
	}
	else if( sw_tbl[w->atck_level] & w->rl_sw.on ) PL11_LW( w )->hadou_btn_flag = 1 ;
}

static void pl11_sp0_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pl_sound_set( w, 40 ) ;
		w->shot_out_cnt ++ ;
		shl11_hadou_set( w, 0 ) ;
	}
}

/*==============================================================*/
/*			Shouoken											*/
/*==============================================================*/
static void pl11_shouou( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl11_shouou0,
		pl11_shouou1,
		pl11_shouou2,
		pl11_shouou3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl11_shouou0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	w->rate_x = 0x60000 ;
	w->rate_gx = 0 ;
	w->rate_gy = -0x6000 ;
	pl_spd_dir_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 10 ) ;
}

/* the run, then up by the button's strength */
static void pl11_shouou1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type < 0 ) pl_move_x( w ) ;
	else if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->jump_flag = 1 ;
		pl_jump_se_set( w ) ;
		ef_hop_set( w ) ;
		w->rate_x = 0x18000 ;
		w->rate_gx = 0 ;
		w->rate_gy = -0x6000 ;
		switch( w->atck_level ){
		case 0:
			w->rate_y = 0x50000 ;
			break ;
		case 1:
			w->rate_y = 0x60000 ;
			break ;
		case 2:
			w->rate_y = 0x78000 ;
			break ;
		}
		pl_spd_dir_set( w ) ;
	}
}

static void pl11_shouou2( PLAYER_WORK *w )
{
	if( w->rate_y < 0 ) w->rate_gy = -0x5000 ;
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 13 ) ;
	}
	else {
		pl_move_x( w ) ;
		pl_char_move( w ) ;
	}
}

static void pl11_shouou3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Shunpuukyaku										*/
/*==============================================================*/
static void pl11_shunpuu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl11_shunpuu0,
		pl11_shunpuu1,
		pl11_shunpuu2,
		pl11_nml_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl11_shunpuu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->stand_flag = 0 ;
	pl_atck_gauge_add( w, 4 ) ;
	PL11_LW( w )->shunpuu2_flag = 0 ;
	pl_char_set( w, 2, w->atck_level + 85 ) ;
}

static void pl11_shunpuu1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->rate_x = 0x38000 ;
		w->rate_gx = 0 ;
		w->rate_gy = -0x6000 ;
		switch( w->atck_level ){
		case 0:
			w->rate_y = 0x30000 ;
			break ;
		case 1:
			w->rate_y = 0x48000 ;
			break ;
		case 2:
			w->rate_y = 0x60000 ;
			break ;
		}
		pl_spd_dir_set( w ) ;
		w->jump_flag = 1 ;
		pl_jump_se_set( w ) ;
		ef_hop_set( w ) ;
	}
}

/* down: a second one if its command came in the air */
static void pl11_shunpuu2( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		if( PL11_LW( w )->shunpuu2_flag ){
			pl_sp_set( w ) ;
			w->pl_sp_kind = 11 ;
			w->atck_level = PL11_LW( w )->shunpuu2_level ;
		}
		else pl_char_set( w, 2, 24 ) ;
	}
	else {
		pl_move_x( w ) ;
		pl_char_move( w ) ;
	}
}

/* the end of a move: back to standing once its frames are done */
static void pl11_nml_end( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl11_chouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl11_chouhatsu0,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl11_chouhatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->stand_flag = 0 ;
	pl_chouhatsu_set( w ) ;
	pl_char_set( w, 2, 9 ) ;
}

/*==============================================================*/
/*			Shunpuukyaku in the air								*/
/*==============================================================*/
static void pl11_jshunpuu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl11_jshunpuu0,
		pl11_jshunpuu1,
		pl11_nml_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

/* a push on the way she was going, by the button's strength */
static void pl11_jshunpuu0( PLAYER_WORK *w )
{
	Sint32 spd ;

	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	w->stand_flag = 0 ;
	if( w->rate_y >= 0 && w->xyz.y.w.h - w->ground_y > 40 ) w->rate_gy = -0x2800 ;
	switch( w->atck_level ){
	case 0:
		spd = 0xc000 ;
		break ;
	case 1:
		spd = 0x14000 ;
		break ;
	case 2:
		spd = 0x1c000 ;
		break ;
	}
	if( w->dir < 0 ) w->rate_x /= 2 ;
	if( w->rl_flag ){
		if( w->rate_x < 0 ) spd = -spd ;
	}
	else if( w->rate_x <= 0 ) spd = -spd ;
	w->rate_x += spd ;
	w->rate_gx = 0 ;
	pl_char_set( w, 2, 47 ) ;
}

static void pl11_jshunpuu1( PLAYER_WORK *w )
{
	pl_move_x( w ) ;
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 48 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Shinkuu Hadouken									*/
/*==============================================================*/
static void pl11_shinkuu_hadou( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl11_shinkuu_hadou0,
		pl11_shinkuu_hadou1,
		pl11_shinkuu_hadou2,
		pl11_shinkuu_hadou3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl11_shinkuu_hadou0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 28 ) ;
}

static void pl11_shinkuu_hadou1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->timer0 = 50 ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 16, 58 ) ;
	}
	pl_char_move( w ) ;
}

static void pl11_shinkuu_hadou2( PLAYER_WORK *w )
{
	w->timer0 -- ;
	if( w->timer0 <= 0 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_shot_set( w ) ;
		pl_char_set( w, 2, 29 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl11_shinkuu_hadou3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		shl11_hadou_set( w, w->atck_level + 1 ) ;
		w->shot_out_cnt ++ ;
	}
}

/*==============================================================*/
/*			Midare Zakura										*/
/*==============================================================*/
static void pl11_midare( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl11_midare0,
		pl11_midare1,
		pl11_midare2,
		pl11_midare3,
		pl11_midare4,
		pl11_midare5,
		pl11_nml_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl11_midare0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0x80000 ;
	w->rate_gx = -0x8000 ;
	pl_spd_dir_set( w ) ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 30 ) ;
}

static void pl11_midare1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 15, 68 ) ;
		ef_follow_set( w, 16 ) ;
	}
	pl_char_move( w ) ;
}

/* the dash in, till she slows to a stop */
static void pl11_midare2( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[][2] = {
		{ 0x80000, 0x80000 },
		{ 0x90000, 0x90000 },
		{ 0xa0000, 0xa0000 },
	} ;
	Sint32 spd ;

	pl_char_move( w ) ;
	if( w->cg_type < 0 ){
		w->routine_3 ++ ;
		w->rate_gx = -0x8000 ;
		w->rate_gy = -0x6000 ;
		w->rate_x = spd_tbl[w->atck_level][0] ;
		w->rate_y = spd_tbl[w->atck_level][1] ;
		pl_spd_dir_set( w ) ;
		return ;
	}
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		w->rate_x = 0x80000 ;
		w->rate_gx = -0x8000 ;
		pl_spd_dir_set( w ) ;
	}
	if( !w->cg_type ){
		if( w->sa_stop_flag ){
			w->sa_stop_flag = 0 ;
			pl_sa_atck_set( w ) ;
		}
		pl_move_x( w ) ;
		if( w->rl_flag ) spd = w->rate_x ;
		else spd = -w->rate_x ;
		if( spd < 0 ){
			w->rate_gx = 0 ;
			w->rate_x = 0 ;
		}
	}
}

static void pl11_midare3( PLAYER_WORK *w )
{
	Sint32 spd ;

	if( w->rl_flag ) spd = w->rate_x ;
	else spd = -w->rate_x ;
	if( spd < 0 ){
		w->routine_3 ++ ;
		w->rate_x = w->rate_gx = 0 ;
	}
	else {
		if( !w->cg_type ){
			w->jump_flag = 1 ;
			pl_move_y( w ) ;
		}
		pl_move_x( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl11_midare4( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	if( w->rate_y < 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl11_midare5( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->atck_flag = 0 ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_move( w ) ;
	}
	else if( !w->cg_type ) pl_char_move( w ) ;
}

/*==============================================================*/
/*			Haru Ichiban										*/
/*==============================================================*/
static void pl11_haru( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl11_haru0,
		pl11_haru1,
		pl11_haru2,
		pl11_haru3,
		pl11_haru4,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl11_haru0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->stand_flag = 1 ;
	w->low_atck_flag = 1 ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 33 ) ;
}

static void pl11_haru1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -32, 28 ) ;
	}
}

static void pl11_haru2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
		w->rate_x = 0x30000 ;
		w->rate_gx = 0 ;
		ef_follow_set( w, 16 ) ;
	}
}

static void pl11_haru3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->rate_gx = -0x4000 ;
	}
	if( w->rate_x >= 0 ) pl_move_x_dir( w ) ;
}

/* the slides, each frame's step in cg_prm */
static void pl11_haru4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		if( w->rl_flag ) w->xyz.x.w.h += w->cg_prm ;
		else w->xyz.x.w.h -= w->cg_prm ;
		w->cg_prm = 0 ;
	}
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else if( w->rate_x >= 0 ) pl_move_x_dir( w ) ;
}

/*==============================================================*/
/*			Special move 8: a hop forward						*/
/*==============================================================*/
static void pl11_sp8( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl11_sp8_0,
		pl11_sp8_1,
		pl11_sp8_2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl11_sp8_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	switch( w->atck_level ){
	case 0:
		w->rate_x = 0x48000 ;
		break ;
	case 1:
		w->rate_x = 0x60000 ;
		break ;
	case 2:
		w->rate_x = 0x78000 ;
		break ;
	}
	w->rate_gx = 0 ;
	w->rate_y = -0x50000 ;
	w->rate_gy = 0 ;
	pl_spd_dir_set( w ) ;
	pl_move( w ) ;
	pl_char_set( w, 2, w->atck_level + 82 ) ;
}

static void pl11_sp8_1( PLAYER_WORK *w )
{
	if( w->att_hit_ok < 0 ){
		w->routine_3 ++ ;
		w->rate_x = -0x8000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x80000 ;
		w->rate_gy = -0x8000 ;
		pl_spd_dir_set( w ) ;
		pl_char_set( w, 2, 76 ) ;
	}
	else {
		if( w->cg_type != 0 ){
			pl_move( w ) ;
			if( pl_land_ck( w ) == 1 ){
				w->routine_3 += 2 ;
				pl_floor_set( w ) ;
				w->jump_flag = 0 ;
				pl_land_se_set( w ) ;
				pl_char_set( w, 0, 17 ) ;
			}
		}
		pl_char_move( w ) ;
	}
}

static void pl11_sp8_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_char_set( w, 0, 17 ) ;
	}
}

/*==============================================================*/
/*			Special move 9: a step forward						*/
/*==============================================================*/
static void pl11_sp9( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl11_sp9_0,
		pl11_sp9_1,
		pl11_sp9_2,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl11_sp9_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	w->rate_x = 0x60000 ;
	w->rate_gx = 0 ;
	w->rate_gy = 0 ;
	w->rate_y = 0 ;
	pl_spd_dir_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 74 ) ;
	ef_follow_set( w, 16 ) ;
}

static void pl11_sp9_1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type < 0 ) pl_move_x( w ) ;
	else if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->rate_x = 0x18000 ;
		w->rate_gx = 0 ;
		pl_spd_dir_set( w ) ;
	}
}

static void pl11_sp9_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else pl_move_x( w ) ;
}

/*==============================================================*/
/*			Hadouken											*/
/*==============================================================*/
static void pl11_hadou( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl11_hadou0,
		pl11_hadou1,
		pl11_hadou2,
		pl11_hadou3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl11_hadou0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, 14 ) ;
}

static void pl11_hadou1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->yoke_flag = 1 ;
		pl_char_set( w, 2, w->atck_level + 60 ) ;
	}
}

static void pl11_hadou2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pl_sound_set( w, 40 ) ;
		w->shot_out_cnt ++ ;
		PL11_LW( w )->shot_end_flag = 0 ;
		shl11_hadou_set( w, 4 ) ;
	}
}

/* held till the shot is done */
static void pl11_hadou3( PLAYER_WORK *w )
{
	if( PL11_LW( w )->shot_end_flag ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 63 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The second Shunpuukyaku, from the first's landing	*/
/*==============================================================*/
static void pl11_shunpuu2nd( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl11_shunpuu2nd0,
		pl11_shunpuu2nd1,
		pl11_shunpuu2nd2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl11_shunpuu2nd0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 66 ) ;
	w->low_atck_flag = 1 ;
}

static void pl11_shunpuu2nd1( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 = 3 ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_end_flag < 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 0, 51 ) ;
		}
	}
}

static void pl11_shunpuu2nd2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_floor_set( w ) ;
		if( w->atck_level ) pl_crouch_set( w ) ;
		else pl_nml_set( w ) ;
	}
}

/*==============================================================*/
/*			A kick down from the air							*/
/*==============================================================*/
static void pl11_j236k( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl11_j236k0,
		pl11_j236k1,
		pl11_j236k2,
		pl11_j236k3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl11_j236k0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	switch( w->atck_level ){
	case 0:
		w->rate_x = 0x34000 ;
		break ;
	case 1:
		w->rate_x = 0x42000 ;
		break ;
	case 2:
		w->rate_x = 0x50000 ;
		break ;
	}
	w->rate_gx = 0 ;
	w->rate_y = -0x30000 ;
	w->rate_gy = -0x6000 ;
	PL11_LW( w )->kick_hit_cnt = 0 ;
	pl_char_set( w, 2, w->atck_level + 82 ) ;
}

/* down; from the second hit on (att_hit_ok) it no longer hits */
static void pl11_j236k1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		pl_move_dir( w ) ;
		if( pl_land_ck( w ) == 1 ){
			w->routine_3 += 2 ;
			w->jump_flag = 0 ;
			pl_floor_set( w ) ;
			pl_land_se_set( w ) ;
			if( w->att_hit_ok ) pl_char_set( w, 2, 77 ) ;
			else pl_char_set( w, 2, 78 ) ;
		}
		else if( w->att_hit_ok ){
			w->att_hit_ok = 0 ;
			PL11_LW( w )->kick_hit_cnt ++ ;
			if( PL11_LW( w )->kick_hit_cnt >= 2 ) w->hit_end_flag = 1 ;
		}
	}
}

static void pl11_j236k2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move_dir( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 = 4 ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_se_set( w ) ;
		pl_char_set( w, 0, 17 ) ;
	}
}

static void pl11_j236k3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_crouch_set( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The EX move											*/
/*==============================================================*/
static void pl11_ex( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl11_ex0,
		pl11_ex1,
		pl11_ex2,
		pl11_ex3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl11_ex0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0x60000 ;
	w->rate_gx = 0 ;
	w->rate_gy = -0x6000 ;
	pl_spd_dir_set( w ) ;
	pl_char_set( w, 2, 0 ) ;
}

static void pl11_ex1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type < 0 ) pl_move_x( w ) ;
	else if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->jump_flag = 1 ;
		pl_jump_se_set( w ) ;
		ef_hop_set( w ) ;
		w->rate_x = 0x18000 ;
		w->rate_gx = 0 ;
		w->rate_gy = -0x6000 ;
		w->rate_y = 0x50000 ;
		pl_spd_dir_set( w ) ;
	}
}

static void pl11_ex2( PLAYER_WORK *w )
{
	if( w->rate_y < 0 ) w->rate_gy = -0x5000 ;
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 1 ) ;
	}
	else {
		pl_move_x( w ) ;
		pl_char_move( w ) ;
	}
}

static void pl11_ex3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Sakura Otoshi										*/
/*==============================================================*/
static void pl11_otoshi( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl11_otoshi0,
		pl11_otoshi1,
		pl11_otoshi2,
		pl11_otoshi3,
		pl11_otoshi4,
		pl11_otoshi5,
		pl11_otoshi6,
		pl11_otoshi7,
		pl11_otoshi8,
		pl11_otoshi9,
		pl11_otoshi10,
	} ;

	tbl[w->routine_3]( w ) ;
}

/* timer0: the frames before a kick can end the jump; timer1: the punches left */
static void pl11_otoshi0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	w->timer0 = 10 ;
	w->timer1 = 3 ;
	PL11_LW( w )->otoshi_punch_flag = 0 ;
	pl_char_set( w, 2, 36 ) ;
}

static void pl11_otoshi1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->jump_flag = 1 ;
		pl_jump_se_set( w ) ;
		ef_hop_set( w ) ;
		w->rate_gx = 0 ;
		w->rate_gy = -0x6000 ;
		switch( w->atck_level ){
		case 0:
			w->rate_x = 0x18000 ;
			w->rate_y = 0x60000 ;
			break ;
		case 1:
			w->rate_x = 0x20000 ;
			w->rate_y = 0x70000 ;
			break ;
		case 2:
			w->rate_x = 0x28000 ;
			w->rate_y = 0x80000 ;
			break ;
		}
		pl_spd_dir_set( w ) ;
	}
}

/* up: a punch hits down, a kick drops her */
static void pl11_otoshi2( PLAYER_WORK *w )
{
	if( w->timer1 ){
		if( w->rl_sw.on & KEY_PUNCH ){
			PL11_LW( w )->otoshi_punch_flag = 1 ;
			w->timer1 -- ;
			w->routine_3 = 4 ;
		}
		else if( w->timer0 == 0 ){
			if( !PL11_LW( w )->otoshi_punch_flag && w->rl_sw.on & KEY_KICK ){
				w->routine_3 = 9 ;
				w->rate_x = 0 ;
				w->rate_gx = 0 ;
				w->rate_y = 0 ;
				w->rate_gy = -0x5000 ;
				pl_sound_set( w, 7 ) ;
				pl_char_set( w, 0, 51 ) ;
			}
		}
		else w->timer0 -- ;
	}
	if( w->rate_y < 0 ) w->rate_gy = -0x5000 ;
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		pl11_otoshi_land( w ) ;
	}
	else pl_move_x( w ) ;
}

static void pl11_otoshi3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

/* a punch: on a hit, or a shot met, she bounces up */
static void pl11_otoshi4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->att_hit_ok || pl11_otoshi_hit_ck( w ) == 1 ){
		w->routine_3 = 8 ;
		w->rate_y = 0x58000 ;
	}
	if( w->rate_y < 0 ) w->rate_gy = -0x5000 ;
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		pl11_otoshi_land( w ) ;
	}
	else {
		pl_move_x( w ) ;
		pl_char_move( w ) ;
	}
}

static void pl11_otoshi5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->rate_y < 0 ) w->rate_gy = -0x5000 ;
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		pl11_otoshi_land( w ) ;
	}
	else pl_move_x( w ) ;
}

/* landed facing away: the slide back */
static void pl11_otoshi6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		pl_move_x( w ) ;
		if( w->rate_x * w->rate_gx > 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, 42 ) ;
		}
	}
}

static void pl11_otoshi7( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->rl_flag = w->rl_waza ;
		pl_nml_set( w ) ;
	}
}

static void pl11_otoshi8( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->rate_y < 0 ) w->rate_gy = -0x5000 ;
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		pl11_otoshi_land( w ) ;
	}
	else {
		pl_move_x( w ) ;
		if( w->timer1 ){
			w->routine_3 = 2 ;
			w->att_hit_ok = 0 ;
			pl_char_set( w, 2, 46 - w->timer1 ) ;
		}
	}
}

static void pl11_otoshi9( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->timer0 = 5 ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 0, 17 ) ;
	}
}

static void pl11_otoshi10( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( --w->timer0 <= 0 ) pl_nml_set( w ) ;
}

/* the landing: after a punch, the pose; else she turns and slides */
static void pl11_otoshi_land( PLAYER_WORK *w )
{
	pl_floor_set( w ) ;
	w->jump_flag = 0 ;
	pl_land_se_set( w ) ;
	pl_land_ef_set( w, 0, 0 ) ;
	if( PL11_LW( w )->otoshi_punch_flag ){
		w->routine_3 = 3 ;
		pl_char_set( w, 2, 39 ) ;
	}
	else {
		w->routine_3 = 6 ;
		w->rl_flag ^= 1 ;
		w->rate_x = -0x20000 ;
		w->rate_gx = 0x2000 ;
		pl_spd_dir_set( w ) ;
		pl_char_set( w, 2, 40 ) ;
	}
}

/* her attack against the shots out: 1 when it meets one */
static int pl11_otoshi_hit_ck( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	HIT_BOX *box ;

	if( w->cg_adrs->atck_no ){
		box = &w->hit_data_tbl[w->cg_adrs->atck_no].box ;
		ew = shot_top[0] ;
		if( ew ){
			do {
				if( ew->disp_flag && !ew->muteki_flag && ew->be_flag == 1 && ew->routine_0 == 1 && ew->frame_box->body_box0 ){
					if( box_ck( w, ew, box, &ew->body_box_tbl0[ew->frame_box->body_box0] ) == 1 ) return 1 ;
				}
			} while( ( ew = ew->behind_w ) ) ;
		}
	}
	return 0 ;
}

/****************************************************************/
/*			The throws											*/
/****************************************************************/
void pl11_catch( PLAYER_WORK *w )
{
	static void ( *t_tbl[] )( PLAYER_WORK *w ) = {
		pl11_catch_t0,
		pl11_catch_t1,
		pl11_catch_t2,
		pl11_catch_t3,
		pl11_catch_t4,
		pl11_catch_t5,
		pl11_catch_t6,
		pl_sp_end,
	} ;
	static void ( *h_tbl[] )( PLAYER_WORK *w ) = {
		pl11_catch_h0,
		pl11_catch_h1,
		pl11_catch_h2,
		pl11_catch_h3,
		pl_sp_end,
	} ;

	if( w->catch_pk ) h_tbl[w->routine_3]( w ) ;
	else t_tbl[w->routine_3]( w ) ;
	pl_catch_pos_set( w ) ;
}

/* timer0: set once the first hit is in; timer1: set once the one held breaks out */
static void pl11_catch_t0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer = 180 ;
	w->timer0 = 0 ;
	w->timer1 = 0 ;
	w->rl_flag = ( w->rl_flag + 1 ) & 1 ;
	w->rl_waza = ( w->rl_waza + 1 ) & 1 ;
	PL11_LW( w )->unk_3cd = 0 ;
	pl_char_set( w, 2, 2 ) ;
}

/* the hits on the one held, sped by the buttons */
static void pl11_catch_t1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_catch_renda_move( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		if( !w->timer0 ){
			w->timer0 ++ ;
			pl_catch_hold_hit_set( w, 3 ) ;
		}
		else pl_catch_hold_hit_set( w, 2 ) ;
		if( em->vitality <= 0 || w->timer1 ){
			w->routine_3 ++ ;
			w->jump_flag = 1 ;
			pl_char_set( w, 2, 3 ) ;
			return ;
		}
	}
	if( w->timer0 && pl_catch_escape_ck( w, em ) == 1 ) w->timer1 = 1 ;
}

static void pl11_catch_t2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 4 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl11_catch_t3( PLAYER_WORK *w )
{
	PLAYER_WORK *em ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		em = w->em_w ;
		w->routine_3 ++ ;
		w->rate_x = w->rate_gx = w->rate_y = 0 ;
		w->rate_gy = -0x6000 ;
		pl_catch_set( w, 1 ) ;
#ifdef CVS2_REV2
		vib_req( w->pl_index, 3 ) ;
#endif
		ef_at_set( w, 28, 70 ) ;
		if( em->down_flag ) em->caught_flag = 0 ;
	}
}

static void pl11_catch_t4( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 5 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl11_catch_t5( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->rl_flag ^= 1 ;
		pl_nml_set( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl11_catch_t6( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( w->rate_y < 0 && pl_land_ck( w ) == 1 ){
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_nml_set( w ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		return ;
	}
	pl_char_move( w ) ;
	pl_char_move( w ) ;
}

static void pl11_catch_h0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 6 ) ;
}

/* in the air: up and over */
static void pl11_catch_h1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->jump_flag = 1 ;
		ef_at_set( w, -72, 48 ) ;
		w->rate_gx = 0 ;
		w->rate_y = 0x40000 ;
		w->rate_gy = -0x6000 ;
		if( !w->rl_flag ) w->rate_x = 0x36000 ;
		else w->rate_x = -0x36000 ;
		pl_catch_set( w, 5 ) ;
	}
}

static void pl11_catch_h2( PLAYER_WORK *w )
{
	pl_move( w ) ;
	pl_char_move( w ) ;
	if( w->rate_y < 0 && w->xyz.y.w.h <= w->ground_y + 80 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 7 ) ;
	}
}

static void pl11_catch_h3( PLAYER_WORK *w )
{
	pl_move( w ) ;
	pl_char_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 8 ) ;
	}
}
