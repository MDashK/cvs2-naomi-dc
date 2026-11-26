/* Nakoruru (character 30): her win poses, entrance, normal attacks, special moves, super combos and
   throws, each a run of steps by routine_3 from the tables the shared player code calls, with
   Mamahaha, her hawk, told what to do through her own work. */
#include "player.h"
#include "pl1e_def.h"

static void pl1e_win0( PLAYER_WORK *w ) ;
static void pl1e_win1( PLAYER_WORK *w ) ;
static void pl1e_win2( PLAYER_WORK *w ) ;
static void pl1e_win3( PLAYER_WORK *w ) ;
static void pl1e_win4( PLAYER_WORK *w ) ;
static void pl1e_app_int( PLAYER_WORK *w ) ;
static void pl1e_app_mov00( PLAYER_WORK *w ) ;
static void pl1e_app_mov10( PLAYER_WORK *w ) ;
static void pl1e_nml_p00( PLAYER_WORK *w ) ;
static void pl1e_nml_k00( PLAYER_WORK *w ) ;
static void pl1e_nml_k02( PLAYER_WORK *w ) ;
static void pl1e_sit_p00( PLAYER_WORK *w ) ;
static void pl1e_sit_p02( PLAYER_WORK *w ) ;
static void pl1e_sit_k00( PLAYER_WORK *w ) ;
static int com_heal( PLAYER_WORK *w ) ;
static int com_iru( PLAYER_WORK *w ) ;
static int com_ererusi( PLAYER_WORK *w ) ;
static int com_amube( PLAYER_WORK *w ) ;
static int com_annu( PLAYER_WORK *w ) ;
static int com_rimuse( PLAYER_WORK *w ) ;
static int com_rera( PLAYER_WORK *w ) ;
static int com_tukamaru( PLAYER_WORK *w ) ;
static int com_kamui( PLAYER_WORK *w ) ;
static int com_eye( PLAYER_WORK *w ) ;
int cmd_gc1e_ck( PLAYER_WORK *w ) ;
static int com_provoke( PLAYER_WORK *w ) ;
static void pl1e_sp0( PLAYER_WORK *w ) ;
static void pl1e_sp00( PLAYER_WORK *w ) ;
static void pl1e_sp1( PLAYER_WORK *w ) ;
static void pl1e_sp10( PLAYER_WORK *w ) ;
static void pl1e_sp11( PLAYER_WORK *w ) ;
static void pl1e_sp12( PLAYER_WORK *w ) ;
static void pl1e_sp13( PLAYER_WORK *w ) ;
static void pl30_sp2( PLAYER_WORK *w ) ;
static void pl1e_sp20( PLAYER_WORK *w ) ;
static void pl1e_sp21( PLAYER_WORK *w ) ;
static void pl1e_sp22( PLAYER_WORK *w ) ;
static void pl1e_sp23( PLAYER_WORK *w ) ;
static void pl1e_sp24( PLAYER_WORK *w ) ;
static void pl1e_sp25( PLAYER_WORK *w ) ;
static void pl1e_sp3( PLAYER_WORK *w ) ;
static void pl1e_sp30( PLAYER_WORK *w ) ;
static void pl1e_sp31( PLAYER_WORK *w ) ;
static void pl30_sp4( PLAYER_WORK *w ) ;
static void pl1e_sp40( PLAYER_WORK *w ) ;
static void pl1e_sp41( PLAYER_WORK *w ) ;
static void pl1e_sp42( PLAYER_WORK *w ) ;
static void pl1e_sp43( PLAYER_WORK *w ) ;
static void pl1e_sp44( PLAYER_WORK *w ) ;
static void pl1e_sp5( PLAYER_WORK *w ) ;
static void pl1e_sp50( PLAYER_WORK *w ) ;
static void pl1e_sp51( PLAYER_WORK *w ) ;
static void pl1e_sp6( PLAYER_WORK *w ) ;
static void pl1e_sp60( PLAYER_WORK *w ) ;
static void pl1e_sp61( PLAYER_WORK *w ) ;
static void pl1e_sp62( PLAYER_WORK *w ) ;
static void pl1e_sp63( PLAYER_WORK *w ) ;
static void pl1e_sp64( PLAYER_WORK *w ) ;
static void pl1e_sp65( PLAYER_WORK *w ) ;
static void pl1e_sp66( PLAYER_WORK *w ) ;
static void pl30_sp7( PLAYER_WORK *w ) ;
static void pl1e_sp70( PLAYER_WORK *w ) ;
static void pl1e_sp71( PLAYER_WORK *w ) ;
static void pl1e_sp72( PLAYER_WORK *w ) ;
static void pl30_sp8( PLAYER_WORK *w ) ;
static void pl1e_sp80( PLAYER_WORK *w ) ;
static void pl1e_sp81( PLAYER_WORK *w ) ;
static void pl1e_sp82( PLAYER_WORK *w ) ;
static void pl1e_sp9( PLAYER_WORK *w ) ;
static void pl1e_sp90( PLAYER_WORK *w ) ;
static void pl1e_sp91( PLAYER_WORK *w ) ;
static void pl1e_sp92( PLAYER_WORK *w ) ;
static void pl1e_sp93( PLAYER_WORK *w ) ;
static void pl1e_spa( PLAYER_WORK *w ) ;
static void pl1e_spa0( PLAYER_WORK *w ) ;
static void pl1e_spa1( PLAYER_WORK *w ) ;
static void pl1e_spa2( PLAYER_WORK *w ) ;
static void pl1e_rate_move( PLAYER_WORK *w ) ;
static void pl1e_spb( PLAYER_WORK *w ) ;
static void pl1e_spb0( PLAYER_WORK *w ) ;
static void pl1e_spb1( PLAYER_WORK *w ) ;
static void pl1e_spb2( PLAYER_WORK *w ) ;
static void pl1e_spb3( PLAYER_WORK *w ) ;
static void pl1e_spb4( PLAYER_WORK *w ) ;
static void pl1e_spb5( PLAYER_WORK *w ) ;
static void pl1e_spb6( PLAYER_WORK *w ) ;
static void pl1e_spb7( PLAYER_WORK *w ) ;
static void pl1e_spb8( PLAYER_WORK *w ) ;
static void pl1e_spb9( PLAYER_WORK *w ) ;
static void pl1e_spba( PLAYER_WORK *w ) ;
static void pl1e_spc( PLAYER_WORK *w ) ;
static void pl1e_spc0( PLAYER_WORK *w ) ;
static void pl1e_spc1( PLAYER_WORK *w ) ;
static void pl1e_spc2( PLAYER_WORK *w ) ;
static void pl1e_nage_int( PLAYER_WORK *w ) ;
static void pl1e_nage_mov( PLAYER_WORK *w ) ;
static void nage_ruten( PLAYER_WORK *w ) ;
static void ruten_mv00( PLAYER_WORK *w ) ;
static void ruten_mv01( PLAYER_WORK *w ) ;
static void ruten_mv02( PLAYER_WORK *w ) ;
static void nage_chiten( PLAYER_WORK *w ) ;
static void chiten_mv00( PLAYER_WORK *w ) ;
static void chiten_mv01( PLAYER_WORK *w ) ;

/* special move 1's speeds and frames, by the strength */
static const Sint32 sp1_spd_tbl[3] = { -0x78000, -0x88000, -0x98000 } ;
static const Uint8 sp1_time_tbl[3] = { 18, 23, 28 } ;

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl1e_win( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl1e_win0,
		pl1e_win1,
		pl1e_win2,
		pl1e_win3,
		pl1e_win4,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl1e_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl1e_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
}

/* the pose, by the win's kind; the third against the opponent she started against, as Mamahaha
   flies in, and none without Mamahaha */
static void pl1e_win2( PLAYER_WORK *w )
{
	static Uint8 win_tbl[] = {
		0, 1, 2, 3, 4, 5,
	} ;
	PLAYER_WORK *em = w->em_w ;
	Sint8 flag ;

	w->routine_3 ++ ;
	flag = Sys->final_round ;
	if( flag == 0 ){
#ifdef TARGET_DC
		if( Sys->home_mode != HOME_SURVIVAL ){
#endif
		if( Sys->battle_type == BATTLE_SINGLE ){
			if( w->round_win_cnt == Sys->round_win_max ) flag = 1 ;
		}
		else if( em->team_no == PL1E_LW( w )->em_team_no ) flag = 1 ;
#ifdef TARGET_DC
		}
#endif
	}
	if( w->appear_flag == 1 && flag ) w->win_no = 3 ;
	else if( w->win_no == 3 ) w->win_no = 1 ;
	if( w->win_no == 0 && !PL1E_LW( w )->hawk_flag ) w->win_no = 1 ;
	pl_char_set( w, 0, win_tbl[w->win_no] + 44 ) ;
	if( w->win_no == 0 ) PL1E_LW( w )->hawk_act_no = 6 ;
	if( w->win_no == 3 ){
		w->routine_3 ++ ;
		w->rl_flag = 0 ;
		if( w->xyz.x.w.h > scr_work.center_x.w.h ) w->rl_flag ^= 1 ;
		PL1E_LW( w )->hawk_act_no = 10 ;
		PL1E_LW( w )->win_ef_step = 0 ;
		PL1E_LW( w )->win_ef_w = pls1e_set( w, 5 ) ;
	}
}

static void pl1e_win3( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

static void pl1e_win4( PLAYER_WORK *w )
{
	if( PL1E_LW( w )->win_ef_step == 0 ) w->cg_ctr = 1 ;
	else score_wait_wait( w ) ;
}

/****************************************************************/
/*			Her effects and Mamahaha							*/
/****************************************************************/
void pl30_ef_set( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	w->blade_flag = 1 ;
	shl30_hawk_set( w ) ;
	shl30_ef_init( w ) ;
	PL1E_LW( w )->slash_w = 0 ;
	PL1E_LW( w )->em_team_no = em->team_no ;
	if( ( em->pl_type == PL_SHIN_GOUKI || em->pl_type == PL_GOD_RUGAL ) && em->cpu_flag ) w->appear_flag = 0 ;
#ifdef TARGET_DC
	if( Sys->home_mode == HOME_SURVIVAL ) w->appear_flag = 0 ;
#endif
}

/****************************************************************/
/*			The entrance										*/
/****************************************************************/
void pl30_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl1e_app_int,
		pl1e_app_mov00,
		pl1e_app_mov10,
	} ;

	tbl[w->routine_3]( w ) ;
}

/* at random, Mamahaha's entrance (step 1) or her own (step 2) */
static void pl1e_app_int( PLAYER_WORK *w )
{
	if( w->pl_index == Sys->winner ){
		pl_to_normal( w ) ;
		return ;
	}
	if( Rnd() & 1 ){
		w->routine_3 ++ ;
		PL1E_LW( w )->hawk_act_no = 7 ;
		pl_char_set( w, 0, 36 ) ;
		pl1e_app_mov00( w ) ;
		w->appear_flag = 0 ;
	}
	else {
		w->routine_3 += 2 ;
		pl_char_set( w, 0, 80 ) ;
		pls1e_set( w, 4 ) ;
		w->appear_flag = 1 ;
	}
}

static void pl1e_app_mov00( PLAYER_WORK *w )
{
	PL1E_LW( w )->hawk_act_no = 7 ;
	if( !Sys->move_stop ){
		pl_char_move( w ) ;
		if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	}
}

static void pl1e_app_mov10( PLAYER_WORK *w )
{
	if( !Sys->move_stop ){
		pl_char_move( w ) ;
		if( w->cg_type == 1 ) w->cg_type = 0 ;
		if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	}
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl1e_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl1e_nml_p00,
		pl_atck_move,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl1e_nml_k00,
		pl_atck_move,
		pl1e_nml_k02,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl1e_sit_p00,
		pl_atck_move,
		pl1e_sit_p02,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl1e_sit_k00,
		pl_atck_move,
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
static void pl1e_nml_p00( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_dist < 32 ) no = 0 ;
		else no = 1 ;
		break ;
	case 1 :
		if( w->em_dist < 50 ) no = 2 ;
		else no = 3 ;
		break ;
	case 2 :
		if( w->em_dist < 58 ) no = 4 ;
		else no = 5 ;
		break ;
	}
	pl_atck_nml( w, no ) ;
}

/* the kicks, near and far; the heavy one lands */
static void pl1e_nml_k00( PLAYER_WORK *w )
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
		w->routine_3 = 2 ;
		if( w->em_dist < 48 ) no = 10 ;
		else no = 11 ;
		break ;
	}
	pl_atck_nml( w, no ) ;
}

static void pl1e_nml_k02( PLAYER_WORK *w )
{
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
	}
	pl_atck_move( w ) ;
}

/* the crouching punches; forward and the heavy one, a slide */
static void pl1e_sit_p00( PLAYER_WORK *w )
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
		if( w->atck_sw & KEY_FORWARD ){
			w->routine_3 = 2 ;
			w->rate_x = -0x40000 ;
			w->rate_gx = 0 ;
			if( w->rl_flag ) w->rate_x = -w->rate_x ;
			pl_atck_nml( w, 30 ) ;
		}
		else pl_atck_nml( w, 14 ) ;
		break ;
	}
}

static void pl1e_sit_p02( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
	else {
		if( !w->cg_type ) pl_rate_add_x( w ) ;
		pl_char_move( w ) ;
	}
}

static void pl1e_sit_k00( PLAYER_WORK *w )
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

/* in the air */
void pl1e_jatck_set( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	if( w->dir == 0 ){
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
void pl1e_special_ck( PLAYER_WORK *w )
{
	if( com_iru( w ) ) return ;
	if( com_ererusi( w ) ) return ;
	if( com_heal( w ) ) return ;
	if( com_amube( w ) ) return ;
	if( com_rimuse( w ) ) return ;
	if( com_annu( w ) ) return ;
	if( com_rera( w ) ) return ;
	if( com_tukamaru( w ) ) return ;
	if( com_kamui( w ) ) return ;
	if( com_eye( w ) ) return ;
	if( cmd_gc1e_ck( w ) ) return ;
	if( com_provoke( w ) ) return ;
}

/* at level 3 only */
static int com_heal( PLAYER_WORK *w )
{
	if( cmd_236236k_check( w, &w->com_w[2] ) == 1 && super3_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 2 ;
		PL1E_LW( w )->hawk_act_no = 5 ;
		pl_com_all_clr( w ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_iru( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[9] ;

	if( cmd_632163214p_check( w, cw ) != 1 ) return 0 ;
	if( !PL1E_LW( w )->hawk_flag ) return 0 ;
	if( super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 9 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_ererusi( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[11] ;

	if( com_6321463214k( w, cw ) != 1 ) return 0 ;
	if( !PL1E_LW( w )->hawk_flag ) return 0 ;
	if( super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 11 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		PL1E_LW( w )->ride_flag = 0 ;
		PL1E_LW( w )->hawk_act_no = 3 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_amube( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( cmd_63214p_check( w, cw ) != 1 ) return 0 ;
	if( !PL1E_LW( w )->hawk_flag ) return 0 ;
	if( w->shot_out_cnt == 0 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_annu( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( com_412p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_rimuse( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[10] ;

	if( com_421p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 10 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_rera( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( cmd_236p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_tukamaru( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( cmd_214k_check( w, cw ) != 1 ) return 0 ;
	if( !PL1E_LW( w )->hawk_flag ) return 0 ;
	if( pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 0 ;
		PL1E_LW( w )->ride_flag = 0 ;
		PL1E_LW( w )->hawk_act_no = 3 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* from move 6, while on Mamahaha */
static int com_kamui( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;

	if( cmd_214p_check( w, cw ) == 1 && PL1E_LW( w )->ride_flag && w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 7 && w->pl_sp_kind == 6 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_eye( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[8] ;

	if( cmd_236p_check( w, cw ) == 1 && PL1E_LW( w )->ride_flag && w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 7 && w->pl_sp_kind == 6 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

int cmd_gc1e_ck( PLAYER_WORK *w )
{
	if( w->gc_attack_ok == 1 && cmd_gc_check( w ) == 1 && pl_sp_ok_ck3( w ) == 1 ){
		w->pl_sp_kind = 12 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 1 ;
		pl_gc_set( w ) ;
		return 1 ;
	}
	return 0 ;
}

static int com_provoke( PLAYER_WORK *w )
{
	if( cmd_start_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->atck_flag = 0 ;
		w->rl_flag = w->rl_waza ;
		return 1 ;
	}
	return 0 ;
}

/* whether a move can be cancelled into another; most of them only with Mamahaha */
int em1e_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 0 :
		w->atck_flag = 0 ;
		return 1 ;
	case 1 :
		return 1 ;
	case 4 :
		return 1 ;
	case 10 :
		return 1 ;
	case 7 :
	case 8 :
		if( PL1E_LW( w )->ride_flag ) return 1 ;
		break ;
	case 3 :
	case 5 :
		if( PL1E_LW( w )->hawk_flag && !w->shot_out_cnt ) return 1 ;
		break ;
	case 6 :
		if( PL1E_LW( w )->hawk_flag ) return 1 ;
		w->atck_flag = 0 ;
		break ;
	case 9 :
	case 11 :
		if( PL1E_LW( w )->hawk_flag && !w->shot_out_cnt ) return em_super_ck( w ) ;
		break ;
	case 2 :
		return pl_gauge3_cancel_ck( w ) ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves and super combos					*/
/****************************************************************/
void pl30_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl1e_sp0,
		pl1e_sp1,
		pl30_sp2,
		pl1e_sp3,
		pl30_sp4,
		pl1e_sp5,
		pl1e_sp6,
		pl30_sp7,
		pl30_sp8,
		pl1e_sp9,
		pl1e_spa,
		pl1e_spb,
		pl1e_spc,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/****************************************************************/
/*			The taunt											*/
/****************************************************************/
static void pl1e_sp0( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl1e_sp00,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl1e_sp00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 2, 2 ) ;
}

/****************************************************************/
/*			Special move 1: a slide back						*/
/****************************************************************/
static void pl1e_sp1( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl1e_sp10,
		pl1e_sp11,
		pl1e_sp12,
		pl1e_sp13,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl1e_sp10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->low_atck_flag = 1 ;
	super_add( w, 4 ) ;
	pl_rate_clr( w ) ;
	pl_char_set( w, 2, w->atck_level + 4 ) ;
}

static void pl1e_sp11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->rate_x = sp1_spd_tbl[w->atck_level] ;
		if( w->rl_flag ) w->rate_x = -w->rate_x ;
		w->timer0 = sp1_time_tbl[w->atck_level] ;
		pls1e_set( w, 2 ) ;
	}
}

/* the slide, its sound halfway */
static void pl1e_sp12( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add_x( w ) ;
	if( w->timer0 == sp1_time_tbl[w->atck_level] / 2 ) pl_se48_set( w ) ;
	if( w->timer0 -- == 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 7 ) ;
		w->rate_gx = 0x8000 ;
		if( w->rl_flag ) w->rate_gx = -w->rate_gx ;
	}
}

/* slowing till she stops */
static void pl1e_sp13( PLAYER_WORK *w )
{
	if( w->rate_x * w->rate_gx < 0 ) pl_rate_add_x( w ) ;
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
}

/****************************************************************/
/*			Super combo 2: a prayer that heals her, at level 3	*/
/****************************************************************/
static void pl30_sp2( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl1e_sp20,
		pl1e_sp21,
		pl1e_sp22,
		pl1e_sp23,
		pl1e_sp24,
		pl1e_sp25,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl1e_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	PL1E_LW( w )->pray_timer = 40 ;
	PL1E_LW( w )->pray_end_flag = 0 ;
	w->atck_level = 2 ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 10 ) ;
	PL1E_LW( w )->hawk_act_no = 5 ;
}

static void pl1e_sp21( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_spcom_ef2( w, -1, 67 ) ;
		PL1E_LW( w )->hawk_act_no = 0 ;
	}
	pl_char_move( w ) ;
}

static void pl1e_sp22( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		super_time_set( w ) ;
		w->timer1 = 130 ;
		w->timer0 = 1 ;
		pls1e_set( w, 0 ) ;
		pls1e_set( w, 1 ) ;
		pl_sound_set( w, 44 ) ;
	}
}

/* her vitality up every 10 frames, till it is full, the time is up or the round ends */
static void pl1e_sp23( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( cmd_KKK_check( w ) == 1 || Sys->fight_stop != 0 || Sys->time_over != 0 || Sys->join_flag != 0 ) w->timer1 = 1 ;
	if( -- w->timer1 == 0 ) w->routine_3 ++ ;
	else if( -- w->timer0 == 0 ){
		w->timer0 = 10 ;
		w->vitality += 300 ;
#ifdef TARGET_DC
		if( Sys->home_mode == HOME_VERSUS || Sys->home_mode == HOME_REPLAY ){
			if( w->vitality > w->hdcp_vital_max ){
				w->routine_3 ++ ;
				w->vitality = w->hdcp_vital_max ;
			}
		}
		else if( w->vitality > w->vital_max ){
			w->routine_3 ++ ;
			w->vitality = w->vital_max ;
		}
#else
		if( w->vitality > w->vital_max ){
			w->routine_3 ++ ;
			w->vitality = w->vital_max ;
		}
#endif
	}
}

static void pl1e_sp24( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL1E_LW( w )->pray_timer = 40 ;
	PL1E_LW( w )->pray_end_flag = 1 ;
}

static void pl1e_sp25( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( PL1E_LW( w )->pray_timer -- == 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 11 ) ;
	}
}

/****************************************************************/
/*			Special move 3: Mamahaha sent at the opponent		*/
/****************************************************************/
static void pl1e_sp3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl1e_sp30,
		pl1e_sp31,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl1e_sp30( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 12 ) ;
}

static void pl1e_sp31( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		PL1E_LW( w )->hawk_act_no = 1 ;
	}
}

/****************************************************************/
/*			Special move 4: a leap forward						*/
/****************************************************************/
static void pl30_sp4( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl1e_sp40,
		pl1e_sp41,
		pl1e_sp42,
		pl1e_sp43,
		pl1e_sp44,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl1e_sp40( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_rate_clr( w ) ;
	pl_char_set( w, 2, w->atck_level + 15 ) ;
}

/* the leap's speeds and frames, by the strength */
static void pl1e_sp41( PLAYER_WORK *w )
{
	static const Sint32 spd_tbl[6] = {
		0x68000, 0x68000, 0x80000, 0x68000, 0x98000, 0x68000,
	} ;
	static const Uint8 time_tbl[3] = { 10, 12, 14 } ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = spd_tbl[w->atck_level * 2] ;
		w->rate_y = spd_tbl[w->atck_level * 2 + 1] ;
		w->timer0 = time_tbl[w->atck_level] ;
		pls1e_set( w, 3 ) ;
	}
}

static void pl1e_sp42( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_dir( w ) ;
	if( w->timer0 -- == 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 18 ) ;
		w->rate_gx = -0x3000 ;
		w->rate_gy = -0x6000 ;
	}
}

static void pl1e_sp43( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->rate_x > 0 ) pl_rate_dir_x( w ) ;
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 19 ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
	}
}

static void pl1e_sp44( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
}

/****************************************************************/
/*			Special move 5: Mamahaha sent up (no command calls	*/
/*			it)													*/
/****************************************************************/
static void pl1e_sp5( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl1e_sp50,
		pl1e_sp51,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl1e_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 21 ) ;
}

static void pl1e_sp51( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		PL1E_LW( w )->hawk_act_no = 2 ;
	}
}

/****************************************************************/
/*			Special move 6: a leap onto Mamahaha, and a flight	*/
/****************************************************************/
static void pl1e_sp6( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl1e_sp60,
		pl1e_sp61,
		pl1e_sp62,
		pl1e_sp63,
		pl1e_sp64,
		pl1e_sp65,
		pl1e_sp66,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl1e_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	PL1E_LW( w )->hawk_act_no = 3 ;
	PL1E_LW( w )->ride_flag = 0 ;
	pl_rate_clr( w ) ;
	w->rate_y = 0x80000 ;
	w->rate_gy = -0x5000 ;
	w->jump_flag = 1 ;
	w->timer0 = 360 ;
	pl_jump_sd( w ) ;
	pl_char_set( w, 2, 24 ) ;
	if( w->cpu_flag ) w->timer1 = 30 ;
}

/* up to Mamahaha */
static void pl1e_sp61( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	pl_char_move( w ) ;
	if( !land_pos_ck2( w, -80 ) ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 25 ) ;
		PL1E_LW( w )->ride_flag = 1 ;
		w->xyz.y.w.h -= 32 ;
		pl_sound_set( w, 46 ) ;
	}
}

static void pl1e_sp62( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 26 ) ;
	}
}

/* the flight, by the stick, bobbing as Mamahaha beats her wings; it ends at a button, at
   its time or at the round's end, and the punches and kicks attack from it */
static void pl1e_sp63( PLAYER_WORK *w )
{
	static Sint8 dir_tbl[16] = {
		-1, 0, 16, -1, 24, 28, 20, -1, 8, 4, 12, -1, -1, -1, -1, -1,
	} ;
	static Sint16 bob_tbl[16] = {
		0, 1, 0, 1, 1, -1, -1, -1, 0, 1, 0, 0, 2, 0, -2, -1,
	} ;
	PLAYER_WORK *hawk = w->ef_w ;
	Uint16 lever = w->atck_sw & KEY_LEVER ;
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	w->rl_flag = w->rl_waza ;
	lever &= 15 ;
	w->dir = dir_tbl[lever] ;
	if( w->dir != -1 ){
		if( w->rl_flag ){
			w->dir = 32 - w->dir ;
			w->dir &= 31 ;
		}
		pl1e_rate_sub( w, 130 ) ;
		if( land_pos_ck( w ) == 1 ) land_pos_set( w ) ;
		if( !land_pos_ck2( w, -128 ) ){
			land_pos_set( w ) ;
			w->xyz.y.w.h += 128 ;
		}
	}
	w->xyz.y.w.h += bob_tbl[hawk->cg_prm] ;
	hawk->cg_prm = 0 ;
	if( w->cpu_flag ){
		if( Sys->time_over != 0 || Sys->fight_stop != 0 || Sys->join_flag != 0 || w->win_flag != 0 ){
			w->routine_3 ++ ;
			if( !( Rnd() & 1 ) ){
				w->rate_x = 0 ;
				w->rate_gx = 0 ;
				pl_char_set( w, 2, 24 ) ;
			}
			else {
				w->atck_flag = 1 ;
				w->rate_x = 0 ;
				w->rate_gx = 0 ;
				pl_char_set( w, 2, 30 ) ;
			}
			PL1E_LW( w )->ride_flag = 0 ;
			pl_rate_clr( w ) ;
			w->rate_gy = -0x5000 ;
		}
		else if( w->timer1 -- == 0 ){
			switch( w->em_r_buff2 & 15 ){
			case 1 :
				w->pl_sp_kind = 7 ;
				w->routine_3 = 0 ;
				w->atck_flag = 1 ;
				w->atck_level = w->em_r_buff2 >> 13 ;
				break ;
			case 2 :
				w->pl_sp_kind = 8 ;
				w->routine_3 = 0 ;
				w->atck_flag = 1 ;
				w->atck_level = w->em_r_buff2 >> 13 ;
				break ;
			default :
				break ;
			}
		}
		return ;
	}
	if( em->vitality < 0 ) w->timer0 = 1 ;
	if( w->pl_sw.on & KEY_HK || w->pl_sw.on & KEY_HP || -- w->timer0 <= 0
	 || Sys->time_over != 0 || Sys->fight_stop != 0 || Sys->join_flag != 0 || w->win_flag != 0 ){
		w->routine_3 ++ ;
		pl_rate_clr( w ) ;
		w->rate_gy = -0x5000 ;
		if( w->pl_sw.on & KEY_HP ){
			w->atck_flag = 1 ;
			if( w->atck_sw & KEY_FORWARD ) w->rate_x = 0x30000 ;
			else if( w->atck_sw & KEY_BACK ) w->rate_x = -0x30000 ;
			w->xyz.y.w.h += 24 ;
			pl_char_set( w, 2, 30 ) ;
		}
		else pl_char_set( w, 2, 24 ) ;
		PL1E_LW( w )->ride_flag = 0 ;
		return ;
	}
	if( w->pl_sw.on & KEY_LP ){
		w->routine_3 = 6 ;
		w->atck_flag = 1 ;
		pl_char_set( w, 2, 28 ) ;
		return ;
	}
	if( w->pl_sw.on & KEY_MP ){
		w->routine_3 = 6 ;
		w->atck_flag = 1 ;
		pl_char_set( w, 2, 29 ) ;
		return ;
	}
	if( w->pl_sw.on & KEY_LK ){
		w->routine_3 = 6 ;
		w->atck_flag = 1 ;
		pl_char_set( w, 2, 31 ) ;
		return ;
	}
	if( w->pl_sw.on & KEY_MK ){
		w->routine_3 = 6 ;
		w->atck_flag = 1 ;
		pl_char_set( w, 2, 32 ) ;
		return ;
	}
}

/* off Mamahaha, falling */
static void pl1e_sp64( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_dir( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 27 ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
	}
}

static void pl1e_sp65( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
	pl_char_move( w ) ;
}

/* an attack from Mamahaha, back to the flight */
static void pl1e_sp66( PLAYER_WORK *w )
{
	w->timer0 -- ;
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		pl_char_set( w, 2, 26 ) ;
		w->routine_3 = 3 ;
		w->atck_flag = 0 ;
	}
}

/****************************************************************/
/*			Special move 7: a dive off Mamahaha					*/
/****************************************************************/
static void pl30_sp7( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl1e_sp70,
		pl1e_sp71,
		pl1e_sp72,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl1e_sp70( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[6] = {
		-0x68000, -0x50000, -0x80000, -0x4c000, -0x98000, -0x48000,
	} ;

	w->routine_3 ++ ;
	pl_char_set( w, 2, w->atck_level + 33 ) ;
	PL1E_LW( w )->ride_flag = 0 ;
	super_add( w, 4 ) ;
	pl_rate_clr( w ) ;
	w->rate_x = spd_tbl[w->atck_level * 2] ;
	w->rate_y = spd_tbl[w->atck_level * 2 + 1] ;
	if( w->rl_flag ) w->rate_x = -w->rate_x ;
	w->xyz.y.w.h += 48 ;
	pl_sound_set( w, 24 ) ;
	pl_sound_set( w, 40 ) ;
}

static void pl1e_sp71( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, w->atck_level + 36 ) ;
		pl_rate_clr_y( w ) ;
		w->rate_gx = 0x8000 ;
		if( w->rl_flag ) w->rate_gx = -w->rate_gx ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
	}
}

static void pl1e_sp72( PLAYER_WORK *w )
{
	if( w->rate_x * w->rate_gx < 0 ) pl_rate_add_x( w ) ;
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
}

/****************************************************************/
/*			Special move 8: a hop off Mamahaha, as she flies on	*/
/****************************************************************/
static void pl30_sp8( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl1e_sp80,
		pl1e_sp81,
		pl1e_sp82,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl1e_sp80( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, 39 ) ;
	PL1E_LW( w )->ride_flag = 0 ;
	PL1E_LW( w )->hawk_act_no = 1 ;
	pl_rate_clr( w ) ;
	w->rate_x = 0x10000 ;
	w->rate_gx = -0x400 ;
	w->rate_y = 0x50000 ;
	w->rate_gy = -0x5000 ;
	if( w->rl_flag ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
	pl_sound_set( w, 30 ) ;
}

static void pl1e_sp81( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->rate_x * w->rate_gx < 0 ) pl_rate_add_x( w ) ;
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 40 ) ;
		pl_rate_clr( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
	}
}

static void pl1e_sp82( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
}

/****************************************************************/
/*			Super combo 9: Mamahaha sent at the opponent, its	*/
/*			flash by Mamahaha									*/
/****************************************************************/
static void pl1e_sp9( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl1e_sp90,
		pl1e_sp91,
		pl1e_sp92,
		pl1e_sp93,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl1e_sp90( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 41 ) ;
}

static void pl1e_sp91( PLAYER_WORK *w )
{
	PLAYER_WORK *hawk = w->ef_w ;
	Sint16 x, y ;

	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		if( !w->rl_flag ) x = hawk->xyz.x.w.h - w->xyz.x.w.h ;
		else x = w->xyz.x.w.h - hawk->xyz.x.w.h ;
		x -= 5 ;
		y = hawk->xyz.y.w.h - w->xyz.y.w.h + 34 ;
		pl_spcom_ef( w, x, y ) ;
	}
	pl_char_move( w ) ;
}

static void pl1e_sp92( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type != 1 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		super_time_set( w ) ;
	}
}

static void pl1e_sp93( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		PL1E_LW( w )->hawk_act_no = 4 ;
	}
}

/****************************************************************/
/*			Special move 10: a slash and its shot, and a second	*/
/*			at a button										*/
/****************************************************************/
static void pl1e_spa( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl1e_spa0,
		pl1e_spa1,
		pl1e_spa2,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl1e_spa0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->att_hit_ok = 0 ;
	PL1E_LW( w )->slash_w = 0 ;
	PL1E_LW( w )->slash2_flag = 0 ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 42 ) ;
}

static void pl1e_spa1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		pshl1e_set2( w, 3, 0 ) ;
	}
	if( w->cg_type & 2 && PL1E_LW( w )->slash2_flag == 0 ){
		if( w->pl_sw.on & KEY_PUNCH ) PL1E_LW( w )->slash2_flag = 1 ;
	}
	if( w->cg_type & 4 ){
		w->routine_3 ++ ;
		if( PL1E_LW( w )->slash2_flag == 1 && w->att_hit_ok ) pl_char_set( w, 2, w->atck_level + 45 ) ;
	}
	pl1e_rate_move( w ) ;
}

static void pl1e_spa2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		pl_to_normal( w ) ;
		if( !PL1E_LW( w )->slash2_flag ){
			w->routine_3 ++ ;
			w->cg_ctr = 1 ;
			pl_char_move( w ) ;
		}
		PL1E_LW( w )->slash2_flag = 0 ;
	}
	else {
		pl_char_move( w ) ;
		pl1e_rate_move( w ) ;
	}
}

/* a step by the frame's mark */
static void pl1e_rate_move( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		if( !w->rl_flag ) w->xyz.x.w.h -= w->cg_prm ;
		else w->xyz.x.w.h += w->cg_prm ;
		w->cg_prm = 0 ;
	}
}

/****************************************************************/
/*			Super combo 11: a leap onto Mamahaha, a dive that	*/
/*			catches, and slashes								*/
/****************************************************************/
static void pl1e_spb( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl1e_spb0,
		pl1e_spb1,
		pl1e_spb2,
		pl1e_spb3,
		pl1e_spb4,
		pl1e_spb5,
		pl1e_spb6,
		pl1e_spb7,
		pl1e_spb8,
		pl1e_spb9,
		pl1e_spba,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl1e_spb0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL1E_LW( w )->hawk_act_no = 3 ;
	PL1E_LW( w )->ride_flag = 0 ;
	pl_rate_clr( w ) ;
	w->rate_y = 0x80000 ;
	w->rate_gy = -0x5000 ;
	w->jump_flag = 1 ;
	w->timer0 = 360 ;
	pl_jump_sd( w ) ;
	pl_char_set( w, 2, 24 ) ;
	if( w->cpu_flag ) w->timer1 = 30 ;
}

/* up to Mamahaha, and the flash */
static void pl1e_spb1( PLAYER_WORK *w )
{
	if( w->cg_type != 2 ){
		pl_rate_add_y( w ) ;
		pl_char_move( w ) ;
		if( !land_pos_ck2( w, -80 ) ){
			pl_char_set( w, 2, 48 ) ;
			PL1E_LW( w )->ride_flag = 1 ;
			w->xyz.y.w.h -= 32 ;
			pl_sound_set( w, 46 ) ;
			combo_calc( w ) ;
		}
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_type != 2 ){
			w->routine_3 ++ ;
			w->sa_stop_flag = 1 ;
			pl_spcom_ef( w, 16, 76 ) ;
		}
	}
}

static void pl1e_spb2( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[6] = {
		-0x57c00, -0x43800, -0x6c000, -0x40200, -0x80400, -0x3cc00,
	} ;

	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->sa_stop_flag = 0 ;
		super_time_set( w ) ;
	}
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->att_hit_ok = 0 ;
		PL1E_LW( w )->ride_flag = 0 ;
		pl_char_set( w, 2, w->atck_level + 49 ) ;
		pl_rate_clr( w ) ;
		w->rate_x = spd_tbl[w->atck_level * 2] ;
		w->rate_y = spd_tbl[w->atck_level * 2 + 1] ;
		if( w->rl_flag ) w->rate_x = -w->rate_x ;
		w->xyz.y.w.h += 48 ;
		pl_sound_set( w, 40 ) ;
		pl_sound_set( w, 30 ) ;
	}
}

/* the dive: on a hit, the opponent caught */
static void pl1e_spb3( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( w->att_hit_ok ){
		w->routine_3 = 5 ;
		w->rate_x = w->rl_flag ? -0x3000 : 0x3000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x48000 ;
		w->rate_gy = -0x9000 ;
		pl_char_set( w, 0, 20 ) ;
		if( w->att_hit_ok == 1 && em->jump_flag == 0 && em->vitality >= 0 ) ok_catch( w ) ;
	}
	else if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, w->atck_level + 36 ) ;
		pl_rate_clr_y( w ) ;
		w->rate_gx = 0x8000 ;
		if( w->rl_flag ) w->rate_gx = -w->rate_gx ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
	}
}

static void pl1e_spb4( PLAYER_WORK *w )
{
	if( w->rate_x * w->rate_gx < 0 ) pl_rate_add_x( w ) ;
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
}

static void pl1e_spb5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		pl_rate_clr_y( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 0, 17 ) ;
	}
}

/* the slashes' count, by the strength */
static void pl1e_spb6( PLAYER_WORK *w )
{
	Sint8 cnt_tbl[3] = { 2, 2, 4 } ;
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		if( w->att_hit_ok < 0 || em->vitality < 0 ) pl_to_normal( w ) ;
		else {
			w->routine_3 ++ ;
			w->timer0 = cnt_tbl[w->atck_level] ;
			pl_char_set( w, 2, w->atck_level + 52 ) ;
			if( w->catch_flag ) catch_out( w, 78 ) ;
		}
	}
}

static void pl1e_spb7( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		if( -- w->timer0 == 0 ){
			if( !w->atck_level ) w->routine_3 ++ ;
			else w->routine_3 = 9 ;
			pl_char_set( w, 2, w->atck_level + 55 ) ;
		}
	}
	pl1e_rate_move( w ) ;
}

static void pl1e_spb8( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		pl_char_move( w ) ;
		pl1e_rate_move( w ) ;
	}
}

static void pl1e_spb9( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 58 ) ;
	}
	else {
		pl_char_move( w ) ;
		pl1e_rate_move( w ) ;
	}
}

static void pl1e_spba( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		PL1E_LW( w )->hawk_act_no = 9 ;
	}
}

/****************************************************************/
/*			The EX move: move 10's slash, its shot the other	*/
/****************************************************************/
static void pl1e_spc( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl1e_spc0,
		pl1e_spc1,
		pl1e_spc2,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl1e_spc0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 61 ) ;
}

static void pl1e_spc1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type & 1 ){
		w->routine_3 ++ ;
		w->cg_type &= 0xfe ;
		pshl1e_set2( w, 3, 1 ) ;
	}
	pl1e_rate_move( w ) ;
}

static void pl1e_spc2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		pl_to_normal( w ) ;
		w->routine_3 ++ ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
	else {
		pl_char_move( w ) ;
		pl1e_rate_move( w ) ;
	}
}

/****************************************************************/
/*			The throws: forward and behind						*/
/****************************************************************/
void pl1e_nage( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl1e_nage_int,
		pl1e_nage_mov,
	} ;

	tbl[w->routine_3]( w ) ;
	if( !w->catch_pk && !w->cg_prm ) catch_hosei0( w ) ;
	else catch_hosei1( w ) ;
}

static void pl1e_nage_int( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL1E_LW( w )->step_no = 0 ;
	if( !w->catch_pk ){
		w->type = 0 ;
		pl_char_set( w, 2, 0 ) ;
	}
	else {
		w->type = 1 ;
		pl_char_set( w, 2, 1 ) ;
	}
}

static void pl1e_nage_mov( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		nage_ruten,
		nage_chiten,
	} ;

	tbl[w->type]( w ) ;
}

/* forward: a hit, then a leap off the opponent */
static void nage_ruten( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		ruten_mv00,
		ruten_mv01,
		ruten_mv02,
	} ;

	tbl[PL1E_LW( w )->step_no]( w ) ;
}

static void ruten_mv00( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->cg_type & 2 ){
		w->cg_type &= 0xfd ;
		catch_dm_calc( w, 40 ) ;
		ef_phit_blade_set( em, -16, 22 ) ;
	}
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		PL1E_LW( w )->step_no ++ ;
		catch_out( w, 41 ) ;
		w->rate_x = 0x30000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x60000 ;
		w->rate_gy = -0x5000 ;
		if( w->rl_flag ) w->rate_x = -w->rate_x ;
	}
	pl_char_move( w ) ;
}

static void ruten_mv01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( w->rate_y < 0 && land_pos_ck2( w, -44 ) == 1 ){
		PL1E_LW( w )->step_no ++ ;
		pl_char_set( w, 2, 3 ) ;
	}
}

static void ruten_mv02( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		land_pos_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
		pl_to_normal( w ) ;
	}
}

/* behind: the hits at the frame marks, then a leap off */
static void nage_chiten( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		chiten_mv00,
		chiten_mv01,
	} ;

	tbl[PL1E_LW( w )->step_no]( w ) ;
}

static void chiten_mv00( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		switch( w->cg_prm ){
		case 42 :
			ef_phit_set( w, -71, 55 ) ;
			break ;
		case 43 :
			ef_phit_set( w, -102, 56 ) ;
			break ;
		case 44 :
			ef_phit_set( w, -18, 2 ) ;
			break ;
		}
		catch_dm_calc( w, w->cg_prm ) ;
		w->cg_prm = 0 ;
	}
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		PL1E_LW( w )->step_no ++ ;
		catch_out( w, 45 ) ;
		w->rate_x = 0x18000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x60000 ;
		w->rate_gy = -0x5000 ;
		if( w->rl_flag ) w->rate_x = -w->rate_x ;
	}
	pl_char_move( w ) ;
}

static void chiten_mv01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		land_pos_set( w ) ;
		pl_rate_clr( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_land_sd( w ) ;
		pl_to_normal( w ) ;
	}
}

/****************************************************************/
/*			Directions, for her flight and Mamahaha's			*/
/****************************************************************/
/* a move of spd hundredths of a dot along its dir, 0 to 31 */
void pl1e_rate_sub( PLAYER_WORK *w, int spd )
{
	Sint16 ang = ( w->dir * 8 ) & 0xff ;

	w->xyz.y.l += sin_tbl[( ang + 64 ) & 0xff] * spd / 100 ;
	w->xyz.x.l += sin_tbl[ang] * spd / 100 ;
}

/* the direction, 0 to 31, from one place to another */
int pl30_dir_get( XYZ *from, XYZ *to )
{
	Sint8 dir_tbl[64] = {
		24, 25, 26, 27, 28, 0, 0, 0, 0, 31, 30, 29, 28, 0, 0, 0,
		8, 7, 6, 5, 4, 0, 0, 0, 0, 1, 2, 3, 4, 0, 0, 0,
		24, 23, 22, 21, 20, 0, 0, 0, 16, 17, 18, 19, 20, 0, 0, 0,
		8, 9, 10, 11, 12, 0, 0, 0, 16, 15, 14, 13, 12, 0, 0, 0,
	} ;
	int dx, dy, big, small, step ;
	int i = 0 ;

	dy = to->y.l - from->y.l ;
	if( dy < 0 ){
		i = 4 ;
		dy = -dy ;
	}
	dx = to->x.l - from->x.l ;
	if( dx < 0 ) dx = -dx ;
	else i += 2 ;
	big = dx ;
	small = dy ;
	if( dy > dx ){
		big = dy ;
		small = dx ;
		i ++ ;
	}
	i *= 8 ;
	big /= 8 ;
	big *= 2 ;
	step = big ;
	if( big < small ){
		i ++ ;
		big += step ;
		if( big < small ){
			i ++ ;
			big += step ;
			if( big < small ){
				i ++ ;
				big += step ;
				if( big < small ) i ++ ;
			}
		}
	}
	return dir_tbl[i] ;
}
