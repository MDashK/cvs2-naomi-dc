/* God Rugal (character 46): his win poses, entrance, normal attacks, special moves, super combos and
   throws, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl46_def.h"

static void pl46_t3_0( PLAYER_WORK *w ) ;
static void pl46_t3_1( PLAYER_WORK *w ) ;
static void pl46_t3_2( PLAYER_WORK *w ) ;
static void pl46_t3_3( PLAYER_WORK *w ) ;
static void pl46_appear_0( PLAYER_WORK *w ) ;
static void pl46_appear_1( PLAYER_WORK *w ) ;
static void pl46_appear_2( PLAYER_WORK *w ) ;
static void pl46_appear_3( PLAYER_WORK *w ) ;
static void pl46_appear_4( PLAYER_WORK *w ) ;
static void pl46_appear_5( PLAYER_WORK *w ) ;
static void pl46_atck_p0( PLAYER_WORK *w ) ;
static void pl46_atck_k0( PLAYER_WORK *w ) ;
static void pl46_atck_cp0( PLAYER_WORK *w ) ;
static void pl46_atck_ck0( PLAYER_WORK *w ) ;
static int ashura_ck( PLAYER_WORK *w ) ;
static int ashura_k_ck( PLAYER_WORK *w ) ;
static int ashura_b_ck( PLAYER_WORK *w ) ;
static int ashura_bk_ck( PLAYER_WORK *w ) ;
int pl46_ex_ck( PLAYER_WORK *w ) ;
static int shungoku_ck( PLAYER_WORK *w ) ;
static int sp13_ck( PLAYER_WORK *w ) ;
static int kaiser_ck( PLAYER_WORK *w ) ;
static int sp9_ck( PLAYER_WORK *w ) ;
static int gigantic_ck( PLAYER_WORK *w ) ;
static int genocide_ck( PLAYER_WORK *w ) ;
static int barrier_ck( PLAYER_WORK *w ) ;
static int sp8_ck( PLAYER_WORK *w ) ;
static int sp6_ck( PLAYER_WORK *w ) ;
static int godpress_ck( PLAYER_WORK *w ) ;
static int reppu_ck( PLAYER_WORK *w ) ;
static int chouhatsu_ck( PLAYER_WORK *w ) ;
static void pl46_reppu( PLAYER_WORK *w ) ;
static void pl46_reppu0( PLAYER_WORK *w ) ;
static void pl46_reppu1( PLAYER_WORK *w ) ;
static void pl46_kaiser( PLAYER_WORK *w ) ;
static void pl46_kaiser0( PLAYER_WORK *w ) ;
static void pl46_kaiser1( PLAYER_WORK *w ) ;
static void pl46_kaiser2( PLAYER_WORK *w ) ;
static void pl46_kaiser3( PLAYER_WORK *w ) ;
static void pl46_barrier( PLAYER_WORK *w ) ;
static void pl46_barrier0( PLAYER_WORK *w ) ;
static void pl46_barrier1( PLAYER_WORK *w ) ;
static void pl46_barrier2( PLAYER_WORK *w ) ;
static void pl46_genocide( PLAYER_WORK *w ) ;
static void pl46_genocide0( PLAYER_WORK *w ) ;
static void pl46_genocide1( PLAYER_WORK *w ) ;
static void pl46_genocide2( PLAYER_WORK *w ) ;
#ifdef CVS2_REV2
static void pl46_genocide4( PLAYER_WORK *w ) ;
#endif
static void pl46_godpress( PLAYER_WORK *w ) ;
static void pl46_godpress0( PLAYER_WORK *w ) ;
static void pl46_godpress1( PLAYER_WORK *w ) ;
static void pl46_godpress2( PLAYER_WORK *w ) ;
static void pl46_godpress5( PLAYER_WORK *w ) ;
static void pl46_godpress6( PLAYER_WORK *w ) ;
static void pl46_sp5( PLAYER_WORK *w ) ;
static void pl46_sp5_0( PLAYER_WORK *w ) ;
static void pl46_sp5_1( PLAYER_WORK *w ) ;
static void pl46_sp5_2( PLAYER_WORK *w ) ;
static void pl46_sp5_3( PLAYER_WORK *w ) ;
static void pl46_sp6( PLAYER_WORK *w ) ;
static void pl46_sp6_0( PLAYER_WORK *w ) ;
static void pl46_sp6_1( PLAYER_WORK *w ) ;
static void pl46_sp6_2( PLAYER_WORK *w ) ;
static void pl46_gigantic( PLAYER_WORK *w ) ;
static void pl46_gigantic0( PLAYER_WORK *w ) ;
static void pl46_gigantic1( PLAYER_WORK *w ) ;
static void pl46_gigantic2( PLAYER_WORK *w ) ;
static void pl46_gigantic3( PLAYER_WORK *w ) ;
static void pl46_gigantic4( PLAYER_WORK *w ) ;
static void pl46_gigantic7( PLAYER_WORK *w ) ;
static void pl46_gigantic8( PLAYER_WORK *w ) ;
static void pl46_gigantic9( PLAYER_WORK *w ) ;
static void pl46_gigantic10( PLAYER_WORK *w ) ;
static void pl46_gigantic11( PLAYER_WORK *w ) ;
static void pl46_sp8( PLAYER_WORK *w ) ;
static void pl46_sp8_0( PLAYER_WORK *w ) ;
static void pl46_sp8_1( PLAYER_WORK *w ) ;
static void pl46_sp8_2( PLAYER_WORK *w ) ;
static void pl46_sp8_4( PLAYER_WORK *w ) ;
static void pl46_sp9( PLAYER_WORK *w ) ;
static void pl46_sp9_0( PLAYER_WORK *w ) ;
static void pl46_sp9_1( PLAYER_WORK *w ) ;
static void pl46_sp9_2( PLAYER_WORK *w ) ;
static void pl46_sp9_3( PLAYER_WORK *w ) ;
static void pl46_sp9_4( PLAYER_WORK *w ) ;
static void pl46_sp9_5( PLAYER_WORK *w ) ;
static void pl46_sp9_7( PLAYER_WORK *w ) ;
static void pl46_chouhatsu( PLAYER_WORK *w ) ;
static void pl46_chouhatsu0( PLAYER_WORK *w ) ;
static void pl46_ex( PLAYER_WORK *w ) ;
static void pl46_ex0( PLAYER_WORK *w ) ;
static void pl46_ex1( PLAYER_WORK *w ) ;
static void pl46_ex2( PLAYER_WORK *w ) ;
static void pl46_shungoku( PLAYER_WORK *w ) ;
static void pl46_shungoku0( PLAYER_WORK *w ) ;
static void pl46_shungoku1( PLAYER_WORK *w ) ;
static void pl46_shungoku2( PLAYER_WORK *w ) ;
static void pl46_shungoku3( PLAYER_WORK *w ) ;
static void pl46_shungoku_catch( PLAYER_WORK *w ) ;
static void pl46_shungoku_miss( PLAYER_WORK *w ) ;
static void pl46_shungoku4( PLAYER_WORK *w ) ;
static void pl46_shungoku5( PLAYER_WORK *w ) ;
static void pl46_shungoku7( PLAYER_WORK *w ) ;
static void pl46_sp13( PLAYER_WORK *w ) ;
static void pl46_sp13_0( PLAYER_WORK *w ) ;
static void pl46_sp13_1( PLAYER_WORK *w ) ;
static void pl46_sp13_2( PLAYER_WORK *w ) ;
static void pl46_sp13_3( PLAYER_WORK *w ) ;
static void pl46_sp13_5( PLAYER_WORK *w ) ;
static void pl46_sp13_6( PLAYER_WORK *w ) ;
static void pl46_ashura( PLAYER_WORK *w ) ;
static void pl46_ashura0( PLAYER_WORK *w ) ;
static void pl46_ashura1( PLAYER_WORK *w ) ;
static void pl46_ashura2( PLAYER_WORK *w ) ;
static void pl46_catch0_0( PLAYER_WORK *w ) ;
static void pl46_catch0_1( PLAYER_WORK *w ) ;
static void pl46_catch0_2( PLAYER_WORK *w ) ;
static void pl46_catch1_0( PLAYER_WORK *w ) ;
static void pl46_catch1_1( PLAYER_WORK *w ) ;


/****************************************************************/
/*			His effects											*/
/****************************************************************/
void pl46_ef_set( PLAYER_WORK *w )
{
	PL46_LOCAL *lw = PL46_LW( w ) ;
	PLAYER_WORK *em = w->em_w ;

	w->blade_flag = 1 ;
	lw->em_team_no = em->team_no ;
	shl46_ef_init( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl46_t3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl46_t3_0,
		pl46_t3_1,
		pl46_t3_2,
		pl46_t3_3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl46_t3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
}

static void pl46_t3_1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose: a short one (44), or a long one (47, for 108 frames), by the match */
static void pl46_t3_2( PLAYER_WORK *w )
{
	PL46_LOCAL *lw = PL46_LW( w ) ;
	PLAYER_WORK *em = w->em_w ;
	Sint8 flag ;

	w->routine_3 ++ ;
	flag = Sys->final_round ;
	if( flag == 0 ){
#ifdef TARGET_DC
		if( Sys->home_mode != HOME_SURVIVAL ){
			if( Sys->battle_type == BATTLE_SINGLE ){
				if( w->round_win_cnt == Sys->round_win_max ) flag = 1 ;
			}
			else if( em->team_no == lw->em_team_no ) flag = 1 ;
		}
		else flag = 1 ;
#else
		if( Sys->battle_type == BATTLE_SINGLE ){
			if( w->round_win_cnt == Sys->round_win_max ) flag = 1 ;
		}
		else if( em->team_no == lw->em_team_no ) flag = 1 ;
#endif
	}
	if( flag ){
		w->timer0 = 0 ;
		pl_char_set( w, 0, 44 ) ;
	}
	else {
		w->timer0 = 108 ;
		pl_char_set( w, 0, 47 ) ;
	}
}

static void pl46_t3_3( PLAYER_WORK *w )
{
	if( w->timer0 == 0 ) pl_act_end( w ) ;
	else {
		w->timer0 -- ;
		pl_char_move( w ) ;
	}
}

/****************************************************************/
/*			The entrance										*/
/****************************************************************/
void pl46_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl46_appear_0,
		pl46_appear_1,
		pl46_appear_2,
		pl46_appear_3,
		pl46_appear_4,
		pl46_appear_5,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl46_appear_0( PLAYER_WORK *w )
{
	if( w->pl_index == Sys->winner ){
		pl_nml_set( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	if( w->cpu_flag == 0 ) pl_char_set( w, 0, 36 ) ;
	else {
		w->routine_3 = 3 ;
		pl_char_set( w, 0, 80 ) ;
	}
}

static void pl46_appear_1( PLAYER_WORK *w )
{
	if( Sys->move_stop ) return ;
	w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl46_appear_2( PLAYER_WORK *w )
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

/* the computer's: held a while, then as the player's */
static void pl46_appear_3( PLAYER_WORK *w )
{
	if( !Sys->move_stop ){
		w->routine_3 ++ ;
		w->timer0 = 30 ;
	}
	pl_char_move( w ) ;
}

static void pl46_appear_4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer0 <= 0 ){
		w->routine_3 = 2 ;
		pl_char_set( w, 0, 81 ) ;
	}
}

static void pl46_appear_5( PLAYER_WORK *w )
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
void pl46_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl46_atck_p0,
		pl_atck_wait,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl46_atck_k0,
		pl_atck_wait,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl46_atck_cp0,
		pl_atck_wait,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl46_atck_ck0,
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
static void pl46_atck_p0( PLAYER_WORK *w )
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
static void pl46_atck_k0( PLAYER_WORK *w )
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

static void pl46_atck_cp0( PLAYER_WORK *w )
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

static void pl46_atck_ck0( PLAYER_WORK *w )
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
void pl46_jatck( PLAYER_WORK *w )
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
void pl46_com_ck( PLAYER_WORK *w )
{
	if( shungoku_ck( w ) ) return ;
	if( sp13_ck( w ) ) return ;
	if( kaiser_ck( w ) ) return ;
	if( gigantic_ck( w ) ) return ;
	if( sp9_ck( w ) ) return ;
	if( ashura_ck( w ) ) return ;
	if( ashura_k_ck( w ) ) return ;
	if( ashura_b_ck( w ) ) return ;
	if( ashura_bk_ck( w ) ) return ;
	if( genocide_ck( w ) ) return ;
	if( barrier_ck( w ) ) return ;
	if( godpress_ck( w ) ) return ;
	if( sp6_ck( w ) ) return ;
	if( reppu_ck( w ) ) return ;
	if( chouhatsu_ck( w ) ) return ;
	if( sp8_ck( w ) ) return ;
	if( pl46_ex_ck( w ) ) return ;
}

/* Ashura Senkuu forward, by the punches */
static int ashura_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[14] ;

	if( com_623p( w, cw ) != 1 || com_pp2( w ) != 1 ) return 0 ;
	if( pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 14 ;
		w->rl_flag = w->rl_waza ;
		w->dir = w->rl_flag ;
		w->atck_flag = 0 ;
		pl_sp_start_p( w, cw ) ;
		w->atck_pk = 0 ;
		w->atck_level = 0 ;
		return 1 ;
	}
	return 0 ;
}

/* Ashura Senkuu forward, by the kicks */
static int ashura_k_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[16] ;

	if( com_623k( w, cw ) != 1 || com_kk2( w ) != 1 ) return 0 ;
	if( pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 14 ;
		w->rl_flag = w->rl_waza ;
		w->dir = w->rl_flag ;
		w->atck_flag = 0 ;
		pl_sp_start_k( w, cw ) ;
		w->atck_pk = 1 ;
		w->atck_level = 0 ;
		return 1 ;
	}
	return 0 ;
}

/* Ashura Senkuu back, by the punches */
static int ashura_b_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[15] ;

	if( com_421p( w, cw ) != 1 || com_pp2( w ) != 1 ) return 0 ;
	if( pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 14 ;
		w->rl_flag = w->rl_waza ;
		w->dir = w->rl_flag ^ 1 ;
		w->atck_flag = 0 ;
		pl_sp_start_p( w, cw ) ;
		w->atck_pk = 0 ;
		w->atck_level = 0 ;
		return 1 ;
	}
	return 0 ;
}

/* Ashura Senkuu back, by the kicks */
static int ashura_bk_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[17] ;

	if( com_421k( w, cw ) != 1 || com_kk2( w ) != 1 ) return 0 ;
	if( pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 14 ;
		w->rl_flag = w->rl_waza ;
		w->dir = w->rl_flag ^ 1 ;
		w->atck_flag = 0 ;
		pl_sp_start_k( w, cw ) ;
		w->atck_pk = 1 ;
		w->atck_level = 0 ;
		return 1 ;
	}
	return 0 ;
}

int pl46_ex_ck( PLAYER_WORK *w )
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

/* Shun Goku Satsu, level 3 only */
static int shungoku_ck( PLAYER_WORK *w )
{
	if( com_shungoku( w, &w->com_w[12] ) == 1 && pl_gauge3_ck( w ) == 1 && pl_shungoku_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 12 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 2 ;
		pl_sa3_start( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* the level 3 super combo */
static int sp13_ck( PLAYER_WORK *w )
{
	if( com_6321463214p( w, &w->com_w[13] ) == 1 && pl_gauge3_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 13 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 2 ;
		return 1 ;
	}
	return 0 ;
}

/* the Kaiser Wave */
static int kaiser_ck( PLAYER_WORK *w )
{
	PL46_LOCAL *lw = PL46_LW( w ) ;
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

/* the leap that grabs */
static int sp8_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[8] ;

	if( com_63214k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 8 ;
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
		w->rl_flag = w->rl_waza ;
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
int pl46_cancel_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 14 :
	case 15 :
	case 16 :
	case 17 :
		w->dir = w->rl_flag ^ w->em_dir ;
		if( w->atck_level == 0 ) w->atck_pk = 1 ;
		else w->atck_pk = 0 ;
		w->atck_flag = 0 ;
		return 1 ;
	case 8 :
	case 10 :
		w->atck_flag = 0 ;
	case 3 :
	case 4 :
		return 1 ;
		break ;
	case 0 :
	case 1 :
	case 2 :
		if( !w->shot_out_cnt ) return 1 ;
		break ;
	case 5 :
		break ;
	case 6 :
		if( w->jump_flag ) return 1 ;
		else break ;
	case 7 :
	case 9 :
		return pl_gauge_cancel_ck( w ) ;
		break ;
	case 12 :
	case 13 :
		return pl_gauge3_cancel_ck( w ) ;
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves and super combos					*/
/****************************************************************/
void pl46_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl46_reppu,
		pl46_kaiser,
		pl46_barrier,
		pl46_genocide,
		pl46_godpress,
		pl46_sp5,
		pl46_sp6,
		pl46_gigantic,
		pl46_sp8,
		pl46_sp9,
		pl46_chouhatsu,
		pl46_ex,
		pl46_shungoku,
		pl46_sp13,
		pl46_ashura,
		pl46_ashura,
		pl46_ashura,
		pl46_ashura,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			The Reppuken										*/
/*==============================================================*/
static void pl46_reppu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl46_reppu0,
		pl46_reppu1,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl46_reppu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level ) ;
}

static void pl46_reppu1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		pl_nml_set( w ) ;
		return ;
	}
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		shl46_shot_set( w, 0 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			The Kaiser Wave: charged while its button is held	*/
/*==============================================================*/
static void pl46_kaiser( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl46_kaiser0,
		pl46_kaiser1,
		pl46_kaiser2,
		pl46_kaiser3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl46_kaiser0( PLAYER_WORK *w )
{
	PL46_LOCAL *lw = PL46_LW( w ) ;

	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	lw->move_timer = 0 ;
	lw->wave_level = 0 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, 3 ) ;
}

static void pl46_kaiser1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 4 ) ;
	}
	else pl_char_move( w ) ;
}

/* the charge: a level every 50 frames (25 on the Dreamcast), up to 2, till the button is let go */
static void pl46_kaiser2( PLAYER_WORK *w )
{
	PL46_LOCAL *lw = PL46_LW( w ) ;
	int end = 0 ;

	if( !w->cpu_flag ){
		lw->move_timer ++ ;
#ifdef CVS2_REV2
		if( lw->move_timer == 25 ){
#else
		if( lw->move_timer == 50 ){
#endif
			lw->wave_level ++ ;
			lw->move_timer = 0 ;
			if( lw->wave_level >= 3 ){
				lw->wave_level = 2 ;
				end = 1 ;
			}
			pl_char_set( w, 2, lw->wave_level + 4 ) ;
		}
		switch( w->atck_level ){
		case 0 :
			if( w->rl_sw.now & KEY_LP ) break ;
			end = 1 ;
			break ;
		case 1 :
			if( w->rl_sw.now & KEY_MP ) break ;
			else {			/* the button let go */
				end = 1 ;
				break ;
			}
		case 2 :
			if( w->rl_sw.now & KEY_HP ) break ;
			end = 1 ;
			break ;
		}
	}
	else end = 1 ;
	if( end ){
		w->routine_3 ++ ;
		w->atck_level = lw->wave_level ;
		w->atck_flag = 1 ;
		pl_char_set( w, 2, 7 ) ;
	}
	pl_char_move( w ) ;
}

static void pl46_kaiser3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) w->routine_3 ++ ;
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 1 ){
			w->cg_type = 0 ;
			shl46_shot_set( w, 1 ) ;
		}
	}
}

/*==============================================================*/
/*			The Dark Barrier: a shot, held till it is gone		*/
/*==============================================================*/
static void pl46_barrier( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl46_barrier0,
		pl46_barrier1,
		pl46_barrier2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl46_barrier0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 8 ) ;
}

static void pl46_barrier1( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		shl46_shot_set( w, 2 ) ;
	}
	pl_char_move( w ) ;
}

static void pl46_barrier2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->ef_w ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 11 ) ;
	}
}

static void pl46_genocide( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl46_genocide0,
		pl46_genocide1,
		pl46_genocide2,
		pl_sp_end,
#ifdef CVS2_REV2
		pl46_genocide4,
#endif
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl46_genocide0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
#ifdef CVS2_REV2
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x8000 ;
		w->rate_y = 0x50000 ;
		w->rate_gy = -0x6000 ;
		break ;
	case 1 :
		w->rate_x = 0xc000 ;
		w->rate_y = 0x70000 ;
		w->rate_gy = -0x6000 ;
		break ;
	case 2 :
		w->rate_x = 0x10000 ;
		w->rate_y = 0x50000 ;
		w->rate_gy = -0x4000 ;
		break ;
	}
	w->rate_gx = 0 ;
#else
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
#endif
	pl_char_set( w, 2, w->atck_level + 14 ) ;
}

/* the rise; on the Dreamcast, the heavy one's top turns into a dive forward */
static void pl46_genocide1( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->jump_flag = 1 ;
		pl_move_dir( w ) ;
		if( w->rate_y <= 0 ){
#ifdef CVS2_REV2
			if( w->atck_level == 2 ){
				w->routine_3 = 4 ;
				w->rate_x = 0x38000 ;
				w->rate_y = 0x48000 ;
				w->rate_gx = 0 ;
				w->rate_gy = -0x4000 ;
				pl_char_set( w, 2, 77 ) ;
			}
			else {
				w->routine_3 ++ ;
				w->rate_x = 0x8000 ;
				pl_char_set( w, 2, w->atck_level + 17 ) ;
			}
#else
			w->routine_3 ++ ;
			w->rate_x = 0x8000 ;
			pl_char_set( w, 2, w->atck_level + 17 ) ;
#endif
		}
	}
	pl_char_move( w ) ;
}

static void pl46_genocide2( PLAYER_WORK *w )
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

#ifdef CVS2_REV2
/* the dive's rise, then the fall of step 2 */
static void pl46_genocide4( PLAYER_WORK *w )
{
	pl_move_dir( w ) ;
	if( w->rate_y <= 0 ){
		w->routine_3 = 2 ;
		w->rate_x = 0x10000 ;
		w->rate_gx = 0 ;
	}
	pl_char_move( w ) ;
}
#endif

/*==============================================================*/
/*			The God Press: a rush that grabs and carries the	*/
/*			opponent into the screen's side						*/
/*==============================================================*/
static void pl46_godpress( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl46_godpress0,
		pl46_godpress1,
		pl46_godpress2,
		pl_sp_end,
		pl_sp_end,
		pl46_godpress5,
		pl46_godpress6,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl46_godpress0( PLAYER_WORK *w )
{
	PL46_LOCAL *lw = PL46_LW( w ) ;

	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x60000 ;
		lw->move_timer = 30 ;
		break ;
	case 1 :
		w->rate_x = 0x70000 ;
		lw->move_timer = 45 ;
		break ;
	case 2 :
		w->rate_x = 0x80000 ;
		lw->move_timer = 60 ;
		break ;
	}
	w->rate_gx = 0 ;
	pl_spd_dir_set( w ) ;
	pl_char_set( w, 2, 23 ) ;
}

static void pl46_godpress1( PLAYER_WORK *w )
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
static void pl46_godpress2( PLAYER_WORK *w )
{
	PL46_LOCAL *lw = PL46_LW( w ) ;

	pl_move_x( w ) ;
	lw->move_timer = lw->move_timer - 1 ;
	if( lw->move_timer <= 0 || w->kabe_flag || w->push_flag ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 25 ) ;
	}
	if( w->att_hit_ok == 1 ){
		pl_catch_em_set( w ) ;
		w->scroll_stop = 0 ;
		lw->move_timer = 120 ;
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
static void pl46_godpress5( PLAYER_WORK *w )
{
	PL46_LOCAL *lw = PL46_LW( w ) ;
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
	lw->move_timer = lw->move_timer - 1 ;
	if( lw->move_timer <= 0 ){
		w->routine_3 = 6 ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_char_set( w, 2, 28 ) ;
	}
	pl_char_move( w ) ;
}

static void pl46_godpress6( PLAYER_WORK *w )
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
static void pl46_sp5( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl46_sp5_0,
		pl46_sp5_1,
		pl46_sp5_2,
		pl46_sp5_3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl46_sp5_0( PLAYER_WORK *w )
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

static void pl46_sp5_1( PLAYER_WORK *w )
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

static void pl46_sp5_2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 49 ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 2 ){
			w->cg_type = 1 ;
			shl46_shot_set( w, 3 ) ;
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

static void pl46_sp5_3( PLAYER_WORK *w )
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
static void pl46_sp6( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl46_sp6_0,
		pl46_sp6_1,
		pl46_sp6_2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl46_sp6_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 30 ) ;
	shl46_shot_set( w, 4 ) ;
}

static void pl46_sp6_1( PLAYER_WORK *w )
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

static void pl46_sp6_2( PLAYER_WORK *w )
{
	pl_move( w ) ;
	pl_char_move( w ) ;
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
static void pl46_gigantic( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl46_gigantic0,
		pl46_gigantic1,
		pl46_gigantic2,
		pl46_gigantic3,
		pl46_gigantic4,
		pl_sp_end,
		pl_sp_end,
		pl46_gigantic7,
		pl46_gigantic8,
		pl46_gigantic9,
		pl46_gigantic10,
		pl46_gigantic11,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl46_gigantic0( PLAYER_WORK *w )
{
	PL46_LOCAL *lw = PL46_LW( w ) ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x60000 ;
		lw->move_timer = 30 ;
		break ;
	case 1 :
		w->rate_x = 0x70000 ;
		lw->move_timer = 45 ;
		break ;
	case 2 :
		w->rate_x = 0x80000 ;
		lw->move_timer = 60 ;
		break ;
	}
	w->rate_gx = 0 ;
	pl_spd_dir_set( w ) ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 34 ) ;
}

static void pl46_gigantic1( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 48, 88 ) ;
	}
	pl_char_move( w ) ;
}

static void pl46_gigantic2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

static void pl46_gigantic3( PLAYER_WORK *w )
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
static void pl46_gigantic4( PLAYER_WORK *w )
{
	PL46_LOCAL *lw = PL46_LW( w ) ;

	pl_move_x( w ) ;
	lw->move_timer = lw->move_timer - 1 ;
	if( lw->move_timer <= 0 || w->kabe_flag || w->push_flag ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 36 ) ;
	}
	if( w->att_hit_ok == 1 ){
		pl_catch_em_set( w ) ;
		w->scroll_stop = 0 ;
		lw->move_timer = 120 ;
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
static void pl46_gigantic7( PLAYER_WORK *w )
{
	PL46_LOCAL *lw = PL46_LW( w ) ;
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
		lw->move_timer = 120 ;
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
	lw->move_timer = lw->move_timer - 1 ;
	if( lw->move_timer <= 0 ){
		lw->move_timer = 120 ;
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

static void pl46_gigantic8( PLAYER_WORK *w )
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
				shl46_shot_set( w, 5 ) ;
				pl_catch_hit_set( w, 70 ) ;
			}
			else pl_catch_hit_set( w, 69 ) ;
		}
	}
}

/* turned round to carry the opponent back */
static void pl46_gigantic9( PLAYER_WORK *w )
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
static void pl46_gigantic10( PLAYER_WORK *w )
{
	PL46_LOCAL *lw = PL46_LW( w ) ;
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
	lw->move_timer = lw->move_timer - 1 ;
	if( lw->move_timer <= 0 ){
		w->routine_3 = 11 ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_char_set( w, 2, 44 ) ;
	}
	pl_char_move( w ) ;
	if( !w->rate_y && w->cg_type == 1 ) w->cg_type = 0 ;
}

static void pl46_gigantic11( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 1 ){
			w->cg_type = 0 ;
			pl_catch_set( w, w->atck_level + 31 ) ;
			shl46_shot_set( w, 5 ) ;
			quake_set( 3 ) ;
		}
	}
}

/*==============================================================*/
/*			Special move 8: a leap that grabs					*/
/*==============================================================*/
static void pl46_sp8( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl46_sp8_0,
		pl46_sp8_1,
		pl46_sp8_2,
		pl_sp_end,
		pl46_sp8_4,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl46_sp8_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 68 ) ;
}

/* nearer the opponent if it is in the air or far off */
static void pl46_sp8_1( PLAYER_WORK *w )
{
	PL46_LOCAL *lw = PL46_LW( w ) ;
	PLAYER_WORK *em = w->em_w ;

	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		switch( w->atck_level ){
		case 0 :
			lw->move_timer = 10 ;
			w->rate_x = 0x70000 ;
			w->rate_y = 0 ;
			w->rate_gx = 0 ;
			w->rate_gy = 0 ;
			break ;
		case 1 :
			lw->move_timer = 30 ;
			w->rate_x = 0x88000 ;
			w->rate_y = 0 ;
			w->rate_gx = 0 ;
			w->rate_gy = 0 ;
			break ;
		case 2 :
			lw->move_timer = 30 ;
			w->rate_x = 0xa0000 ;
			w->rate_y = 0 ;
			w->rate_gx = 0 ;
			w->rate_gy = 0 ;
			break ;
		}
		pl_spd_dir_set( w ) ;
		pl_char_set( w, 2, w->atck_level + 71 ) ;
		if( em->jump_flag || w->em_dist >= 64 ){
			if( w->rl_flag == 0 ) w->xyz.x.w.h -= 63 ;
			else w->xyz.x.w.h += 63 ;
		}
		shl46_ef_set( w, 5 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl46_sp8_2( PLAYER_WORK *w )
{
	PL46_LOCAL *lw = PL46_LW( w ) ;

	pl_move_x( w ) ;
	lw->move_timer -- ;
	if( !lw->move_timer ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 75 ) ;
	}
	else {
		if( pl_catch_ck( w, 38 ) == 1 ){
			pl_catch_em_set( w ) ;
			pl_catch_voice_set( w ) ;
			w->routine_3 = 4 ;
			pl_char_set( w, 2, 74 ) ;
		}
		pl_char_move( w ) ;
		if( w->cg_type == 2 ){
			w->cg_type = 0 ;
			shl46_ef_set( w, 6 ) ;
		}
	}
}

static void pl46_sp8_4( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 2 ){
			w->cg_type = 0 ;
			shl46_ef_set( w, 4 ) ;
		}
		if( w->cg_type == 1 ){
			w->cg_type = 0 ;
			switch( w->atck_level ){
			case 0 :
				pl_catch_set( w, 67 ) ;
				break ;
			case 1 :
				pl_catch_set( w, 98 ) ;
				break ;
			case 2 :
				pl_catch_set( w, 68 ) ;
				break ;
			}
			ef_blow_set( w, -66, 131 ) ;
		}
	}
}

/*==============================================================*/
/*			Super combo 9: a leap								*/
/*==============================================================*/
static void pl46_sp9( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl46_sp9_0,
		pl46_sp9_1,
		pl46_sp9_2,
		pl46_sp9_3,
		pl46_sp9_4,
		pl46_sp9_5,
		pl_sp_end,
		pl46_sp9_7,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl46_sp9_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 45 ) ;
}

static void pl46_sp9_1( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -42, 118 ) ;
	}
	pl_char_move( w ) ;
}

static void pl46_sp9_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
	if( w->cg_type == 3 ) w->cg_type = 2 ;
}

static void pl46_sp9_3( PLAYER_WORK *w )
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
static void pl46_sp9_4( PLAYER_WORK *w )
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

static void pl46_sp9_5( PLAYER_WORK *w )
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

static void pl46_sp9_7( PLAYER_WORK *w )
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
static void pl46_chouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl46_chouhatsu0,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl46_chouhatsu0( PLAYER_WORK *w )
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
static void pl46_ex( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl46_ex0,
		pl46_ex1,
		pl46_ex2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl46_ex0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0xc000 ;
	w->rate_y = 0x70000 ;
	w->rate_gx = 0 ;
	w->rate_gy = -0x6000 ;
	pl_char_set( w, 2, 57 ) ;
}

static void pl46_ex1( PLAYER_WORK *w )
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

static void pl46_ex2( PLAYER_WORK *w )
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

static void pl46_shungoku( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl46_shungoku0,
		pl46_shungoku1,
		pl46_shungoku2,
		pl46_shungoku3,
		pl46_shungoku4,
		pl46_shungoku5,
		pl_sp_end,
		pl46_shungoku7,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl46_shungoku0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->dir = w->rl_flag ;
	w->atck_flag = 0 ;
	w->atck_level = 2 ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 61 ) ;
}

static void pl46_shungoku1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -14, 106 ) ;
		w->rate_x = 0x48000 ;
		w->rate_gx = 0 ;
		pl_spd_dir_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl46_shungoku2( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
		w->timer1 = 48 ;
		w->timer = 4 ;
		w->yoke_ng_flag = 1 ;
	}
	pl_char_move( w ) ;
}

/* the glide: a grab, or a miss when the time runs out or at the screen's edge */
static void pl46_shungoku3( PLAYER_WORK *w )
{
	if( -- w->timer1 == 0 ) pl46_shungoku_miss( w ) ;
	else if( w->timer == 0 ){
		pl_move_x( w ) ;
		if( ( w->dir == 0 && w->kabe_flag == 1 ) || ( w->dir == 1 && w->kabe_flag == 2 ) ) pl46_shungoku_miss( w ) ;
		else if( pl_catch_ck( w, 87 ) == 1 ) pl46_shungoku_catch( w ) ;
		else pl_char_move( w ) ;
	}
	else w->timer -- ;
}

static void pl46_shungoku_catch( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer1 = 30 ;
	pl_char_set( w, 2, 62 ) ;
	pl_catch_em_set( w ) ;
	pl_catch_voice_set( w ) ;
}

static void pl46_shungoku_miss( PLAYER_WORK *w )
{
	w->routine_3 = 7 ;
	w->timer = 8 ;
	pl_land_se_set( w ) ;
	pl_char_set( w, 0, 0 ) ;
}

/* the screen goes dark */
static void pl46_shungoku4( PLAYER_WORK *w )
{
	if( -- w->timer1 == 0 ){
		w->routine_3 ++ ;
		w->timer1 = 60 ;
		pl_disp_off( ) ;
		pl_char_move( w ) ;
	}
}

/* the hits in the dark, then the last one */
static void pl46_shungoku5( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	Sint16 x ;

	if( -- w->timer1 == 0 ){
		w->routine_3 ++ ;
		pl_char_move( w ) ;
		em->down_flag = 1 ;
		pl_floor_set( em ) ;
		x = -( random() & 31 ) - 48 ;
		ef_at_set( w, x, +32 + ( random() & 31 ) ) ;
		pl_catch_last_set( w, 87 ) ;
		pl_disp_on( em ) ;
		if( 0 ) pl_disp_on( em ) ;	/* left out of the build */
		pl_sound_set( w, 25 ) ;
		if( em->vitality < 0 ){
			w->routine_0 = PL_FIGHT ;
			w->routine_1 = 4 ;
			w->routine_2 = 2 ;
			w->routine_3 = 3 ;
			shl46_ef_set( w, 0 ) ;
		}
	}
	else {
		w->timer ++ ;
		if( !( w->timer & 3 ) ){
			x = -( random() & 31 ) - 48 ;
			ef_at_set( w, x, +32 + ( random() & 31 ) ) ;
			pl_catch_hit_set( w, ( Sint16 )( ( random() & 1 ) + 85 ) ) ;
		}
	}
}

static void pl46_shungoku7( PLAYER_WORK *w )
{
	if( -- w->timer == 0 ) pl_nml_set( w ) ;
	else pl_char_move( w ) ;
}

static void pl46_sp13( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl46_sp13_0,
		pl46_sp13_1,
		pl46_sp13_2,
		pl46_sp13_3,
		pl_sp_end,
		pl46_sp13_5,
		pl46_sp13_6,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl46_sp13_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_level = 2 ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 63 ) ;
}

static void pl46_sp13_1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -20, 108 ) ;
	}
	pl_char_move( w ) ;
}

static void pl46_sp13_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

/* a grab when the attack hits */
static void pl46_sp13_3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		if( w->att_hit_ok > 0 ){
			w->routine_3 = 5 ;
			w->timer0 = 0 ;
			w->timer1 = ( w->atck_level + 1 ) * 2 + 6 ;
			pl_catch_em_set( w ) ;
			pl_sound_set( w, 57 ) ;
			pl_char_set( w, 2, 66 ) ;
		}
		else w->routine_3 ++ ;
	}
}

/* the hits on the one held, then the throw */
static void pl46_sp13_5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ) return ;
	if( -- w->timer1 <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 67 ) ;
	}
	else {
		w->cg_type = 0 ;
		if( w->timer0 ) w->timer0 = 0 ;
		else w->timer0 = 1 ;
		shl46_shot_set( w, 6 ) ;
		pl_catch_hit_set( w, w->atck_level + 91 ) ;
	}
}

static void pl46_sp13_6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		shl46_shot_set( w, 6 ) ;
		w->timer0 ^= 1 ;
		pl_catch_set( w, w->atck_level + 94 ) ;
	}
}

static void pl46_ashura( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl46_ashura0,
		pl46_ashura1,
		pl46_ashura2,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl46_ashura0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->orig_cancel_ng = 1 ;
	w->atck_flag = 0 ;
	if( w->atck_pk == 0 ) w->rate_x = 0xb8000 ;
	else w->rate_x = 0x80000 ;
	w->rate_gx = -0x3000 ;
	pl_groove_ef_set( w, 3 ) ;
	pl_char_set( w, 2, 76 ) ;
}

static void pl46_ashura1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		pl46_ashura2( w ) ;
	}
	else pl_char_move( w ) ;
}

/* the glide, dir's way, until it slows or reaches the screen's edge */
static void pl46_ashura2( PLAYER_WORK *w )
{
	Sint32 spd ;

	if( !w->dir ) w->xyz.x.l -= w->rate_x ;
	else w->xyz.x.l += w->rate_x ;
	w->rate_x += w->rate_gx ;
	w->rl_flag = w->rl_waza ;
	if( ( ( w->dir == 0 && w->kabe_flag == 1 ) || ( w->dir == 1 && w->kabe_flag == 2 ) ) ){
		w->push_prio_flag = 1 ;
		pl_land_se_set( w ) ;
		pl_nml_set( w ) ;
	}
	else {
		if( w->atck_pk == 0 ) spd = 0x30000 ;
		else spd = 0x24000 ;
		if( w->rate_x <= spd ){
			pl_land_se_set( w ) ;
			pl_nml_set( w ) ;
		}
		else pl_char_move( w ) ;
	}
}

/****************************************************************/
/*			The throws: on the ground, and in the air			*/
/****************************************************************/
void pl46_catch( PLAYER_WORK *w )
{
	static void ( *tbl0[] )( PLAYER_WORK *w ) = {
		pl46_catch0_0,
		pl46_catch0_1,
		pl46_catch0_2,
	} ;
	static void ( *tbl1[] )( PLAYER_WORK *w ) = {
		pl46_catch1_0,
		pl46_catch1_1,
	} ;

	if( w->catch_pk != 2 ) tbl0[w->routine_3]( w ) ;
	else tbl1[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

/* forward, or turned round to throw behind */
static void pl46_catch0_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( !w->catch_pk ) pl_char_set( w, 2, 55 ) ;
	else {
		w->rl_flag = ( w->rl_flag + 1 ) & 1 ;
		w->rl_waza = ( w->rl_waza + 1 ) & 1 ;
		pl_char_set( w, 2, 56 ) ;
	}
}

static void pl46_catch0_1( PLAYER_WORK *w )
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

static void pl46_catch0_2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( w->catch_pk ) w->rl_flag = ( w->rl_flag + 1 ) & 1 ;
		pl_nml_set( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl46_catch1_0( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		pl_catch_set( w, 4 ) ;
	}
	pl_char_move( w ) ;
}

static void pl46_catch1_1( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_nml_set( w ) ;
	}
	else pl_char_move( w ) ;
}
