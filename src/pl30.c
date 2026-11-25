/* Nakoruru (character 30): her win poses, entrance, normal attacks, special moves, super combos and
   throws, each a run of steps by routine_3 from the tables the shared player code calls, with
   Mamahaha, her hawk, told what to do through her own work. */
#include "player.h"
#include "pl30_def.h"

static void pl30_t3_0( PLAYER_WORK *w ) ;
static void pl30_t3_1( PLAYER_WORK *w ) ;
static void pl30_t3_2( PLAYER_WORK *w ) ;
static void pl30_t3_3( PLAYER_WORK *w ) ;
static void pl30_t3_4( PLAYER_WORK *w ) ;
static void pl30_appear_0( PLAYER_WORK *w ) ;
static void pl30_appear_1( PLAYER_WORK *w ) ;
static void pl30_appear_2( PLAYER_WORK *w ) ;
static void pl30_atck_p0( PLAYER_WORK *w ) ;
static void pl30_atck_k0( PLAYER_WORK *w ) ;
static void pl30_atck_k2( PLAYER_WORK *w ) ;
static void pl30_atck_cp0( PLAYER_WORK *w ) ;
static void pl30_atck_cp2( PLAYER_WORK *w ) ;
static void pl30_atck_ck0( PLAYER_WORK *w ) ;
static int sp2_ck( PLAYER_WORK *w ) ;
static int sp9_ck( PLAYER_WORK *w ) ;
static int sp11_ck( PLAYER_WORK *w ) ;
static int sp3_ck( PLAYER_WORK *w ) ;
static int sp1_ck( PLAYER_WORK *w ) ;
static int sp10_ck( PLAYER_WORK *w ) ;
static int sp4_ck( PLAYER_WORK *w ) ;
static int sp6_ck( PLAYER_WORK *w ) ;
static int sp7_ck( PLAYER_WORK *w ) ;
static int sp8_ck( PLAYER_WORK *w ) ;
int pl30_ex_ck( PLAYER_WORK *w ) ;
static int chouhatsu_ck( PLAYER_WORK *w ) ;
static void pl30_chouhatsu( PLAYER_WORK *w ) ;
static void pl30_chouhatsu0( PLAYER_WORK *w ) ;
static void pl30_sp1( PLAYER_WORK *w ) ;
static void pl30_sp1_0( PLAYER_WORK *w ) ;
static void pl30_sp1_1( PLAYER_WORK *w ) ;
static void pl30_sp1_2( PLAYER_WORK *w ) ;
static void pl30_sp1_3( PLAYER_WORK *w ) ;
static void pl30_sp2( PLAYER_WORK *w ) ;
static void pl30_sp2_0( PLAYER_WORK *w ) ;
static void pl30_sp2_1( PLAYER_WORK *w ) ;
static void pl30_sp2_2( PLAYER_WORK *w ) ;
static void pl30_sp2_3( PLAYER_WORK *w ) ;
static void pl30_sp2_4( PLAYER_WORK *w ) ;
static void pl30_sp2_5( PLAYER_WORK *w ) ;
static void pl30_sp3( PLAYER_WORK *w ) ;
static void pl30_sp3_0( PLAYER_WORK *w ) ;
static void pl30_sp3_1( PLAYER_WORK *w ) ;
static void pl30_sp4( PLAYER_WORK *w ) ;
static void pl30_sp4_0( PLAYER_WORK *w ) ;
static void pl30_sp4_1( PLAYER_WORK *w ) ;
static void pl30_sp4_2( PLAYER_WORK *w ) ;
static void pl30_sp4_3( PLAYER_WORK *w ) ;
static void pl30_sp4_4( PLAYER_WORK *w ) ;
static void pl30_sp5( PLAYER_WORK *w ) ;
static void pl30_sp5_0( PLAYER_WORK *w ) ;
static void pl30_sp5_1( PLAYER_WORK *w ) ;
static void pl30_sp6( PLAYER_WORK *w ) ;
static void pl30_sp6_0( PLAYER_WORK *w ) ;
static void pl30_sp6_1( PLAYER_WORK *w ) ;
static void pl30_sp6_2( PLAYER_WORK *w ) ;
static void pl30_sp6_3( PLAYER_WORK *w ) ;
static void pl30_sp6_4( PLAYER_WORK *w ) ;
static void pl30_sp6_5( PLAYER_WORK *w ) ;
static void pl30_sp6_6( PLAYER_WORK *w ) ;
static void pl30_sp7( PLAYER_WORK *w ) ;
static void pl30_sp7_0( PLAYER_WORK *w ) ;
static void pl30_sp7_1( PLAYER_WORK *w ) ;
static void pl30_sp7_2( PLAYER_WORK *w ) ;
static void pl30_sp8( PLAYER_WORK *w ) ;
static void pl30_sp8_0( PLAYER_WORK *w ) ;
static void pl30_sp8_1( PLAYER_WORK *w ) ;
static void pl30_sp8_2( PLAYER_WORK *w ) ;
static void pl30_sp9( PLAYER_WORK *w ) ;
static void pl30_sp9_0( PLAYER_WORK *w ) ;
static void pl30_sp9_1( PLAYER_WORK *w ) ;
static void pl30_sp9_2( PLAYER_WORK *w ) ;
static void pl30_sp9_3( PLAYER_WORK *w ) ;
static void pl30_sp10( PLAYER_WORK *w ) ;
static void pl30_sp10_0( PLAYER_WORK *w ) ;
static void pl30_sp10_1( PLAYER_WORK *w ) ;
static void pl30_sp10_2( PLAYER_WORK *w ) ;
static void pl30_step( PLAYER_WORK *w ) ;
static void pl30_sp11( PLAYER_WORK *w ) ;
static void pl30_sp11_0( PLAYER_WORK *w ) ;
static void pl30_sp11_1( PLAYER_WORK *w ) ;
static void pl30_sp11_2( PLAYER_WORK *w ) ;
static void pl30_sp11_3( PLAYER_WORK *w ) ;
static void pl30_sp11_4( PLAYER_WORK *w ) ;
static void pl30_sp11_5( PLAYER_WORK *w ) ;
static void pl30_sp11_6( PLAYER_WORK *w ) ;
static void pl30_sp11_7( PLAYER_WORK *w ) ;
static void pl30_sp11_8( PLAYER_WORK *w ) ;
static void pl30_sp11_9( PLAYER_WORK *w ) ;
static void pl30_sp11_10( PLAYER_WORK *w ) ;
static void pl30_ex( PLAYER_WORK *w ) ;
static void pl30_ex0( PLAYER_WORK *w ) ;
static void pl30_ex1( PLAYER_WORK *w ) ;
static void pl30_ex2( PLAYER_WORK *w ) ;
static void pl30_catch0( PLAYER_WORK *w ) ;
static void pl30_catch1( PLAYER_WORK *w ) ;
static void pl30_ncatch0( PLAYER_WORK *w ) ;
static void pl30_ncatch0_0( PLAYER_WORK *w ) ;
static void pl30_ncatch0_1( PLAYER_WORK *w ) ;
static void pl30_ncatch0_2( PLAYER_WORK *w ) ;
static void pl30_ncatch1( PLAYER_WORK *w ) ;
static void pl30_ncatch1_0( PLAYER_WORK *w ) ;
static void pl30_ncatch1_1( PLAYER_WORK *w ) ;

/* special move 1's speeds and frames, by the strength */
static const Sint32 sp1_spd_tbl[3] = { -0x78000, -0x88000, -0x98000 } ;
static const Uint8 sp1_time_tbl[3] = { 18, 23, 28 } ;

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl30_t3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl30_t3_0,
		pl30_t3_1,
		pl30_t3_2,
		pl30_t3_3,
		pl30_t3_4,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl30_t3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl30_t3_1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
}

/* the pose, by the win's kind; the third against the opponent she started against, as Mamahaha
   flies in, and none without Mamahaha */
static void pl30_t3_2( PLAYER_WORK *w )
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
		else if( em->team_no == PL30_LW( w )->em_team_no ) flag = 1 ;
#ifdef TARGET_DC
		}
#endif
	}
	if( w->appear_flag == 1 && flag ) w->win_no = 3 ;
	else if( w->win_no == 3 ) w->win_no = 1 ;
	if( w->win_no == 0 && !PL30_LW( w )->hawk_flag ) w->win_no = 1 ;
	pl_char_set( w, 0, win_tbl[w->win_no] + 44 ) ;
	if( w->win_no == 0 ) PL30_LW( w )->hawk_act_no = 6 ;
	if( w->win_no == 3 ){
		w->routine_3 ++ ;
		w->rl_flag = 0 ;
		if( w->xyz.x.w.h > scr_work.center_x.w.h ) w->rl_flag ^= 1 ;
		PL30_LW( w )->hawk_act_no = 10 ;
		PL30_LW( w )->win_ef_step = 0 ;
		PL30_LW( w )->win_ef_w = shl30_ef_set( w, 5 ) ;
	}
}

static void pl30_t3_3( PLAYER_WORK *w )
{
	pl_act_end( w ) ;
}

static void pl30_t3_4( PLAYER_WORK *w )
{
	if( PL30_LW( w )->win_ef_step == 0 ) w->cg_ctr = 1 ;
	else pl_act_end( w ) ;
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
	PL30_LW( w )->slash_w = 0 ;
	PL30_LW( w )->em_team_no = em->team_no ;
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
		pl30_appear_0,
		pl30_appear_1,
		pl30_appear_2,
	} ;

	tbl[w->routine_3]( w ) ;
}

/* at random, Mamahaha's entrance (step 1) or her own (step 2) */
static void pl30_appear_0( PLAYER_WORK *w )
{
	if( w->pl_index == Sys->winner ){
		pl_nml_set( w ) ;
		return ;
	}
	if( random() & 1 ){
		w->routine_3 ++ ;
		PL30_LW( w )->hawk_act_no = 7 ;
		pl_char_set( w, 0, 36 ) ;
		pl30_appear_1( w ) ;
		w->appear_flag = 0 ;
	}
	else {
		w->routine_3 += 2 ;
		pl_char_set( w, 0, 80 ) ;
		shl30_ef_set( w, 4 ) ;
		w->appear_flag = 1 ;
	}
}

static void pl30_appear_1( PLAYER_WORK *w )
{
	PL30_LW( w )->hawk_act_no = 7 ;
	if( !Sys->move_stop ){
		pl_char_move( w ) ;
		if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	}
}

static void pl30_appear_2( PLAYER_WORK *w )
{
	if( !Sys->move_stop ){
		pl_char_move( w ) ;
		if( w->cg_type == 1 ) w->cg_type = 0 ;
		if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	}
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl30_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl30_atck_p0,
		pl_atck_wait,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl30_atck_k0,
		pl_atck_wait,
		pl30_atck_k2,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl30_atck_cp0,
		pl_atck_wait,
		pl30_atck_cp2,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl30_atck_ck0,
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
static void pl30_atck_p0( PLAYER_WORK *w )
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
	pl_atck_set( w, no ) ;
}

/* the kicks, near and far; the heavy one lands */
static void pl30_atck_k0( PLAYER_WORK *w )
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
	pl_atck_set( w, no ) ;
}

static void pl30_atck_k2( PLAYER_WORK *w )
{
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_land_se_set( w ) ;
	}
	pl_atck_wait( w ) ;
}

/* the crouching punches; forward and the heavy one, a slide */
static void pl30_atck_cp0( PLAYER_WORK *w )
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
			w->rate_x = -0x40000 ;
			w->rate_gx = 0 ;
			if( w->rl_flag ) w->rate_x = -w->rate_x ;
			pl_atck_set( w, 30 ) ;
		}
		else pl_atck_set( w, 14 ) ;
		break ;
	}
}

static void pl30_atck_cp2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_crouch_set( w ) ;
	else {
		if( !w->cg_type ) pl_move_x( w ) ;
		pl_char_move( w ) ;
	}
}

static void pl30_atck_ck0( PLAYER_WORK *w )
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
void pl30_jatck( PLAYER_WORK *w )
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
void pl30_com_ck( PLAYER_WORK *w )
{
	if( sp9_ck( w ) ) return ;
	if( sp11_ck( w ) ) return ;
	if( sp2_ck( w ) ) return ;
	if( sp3_ck( w ) ) return ;
	if( sp10_ck( w ) ) return ;
	if( sp1_ck( w ) ) return ;
	if( sp4_ck( w ) ) return ;
	if( sp6_ck( w ) ) return ;
	if( sp7_ck( w ) ) return ;
	if( sp8_ck( w ) ) return ;
	if( pl30_ex_ck( w ) ) return ;
	if( chouhatsu_ck( w ) ) return ;
}

/* at level 3 only */
static int sp2_ck( PLAYER_WORK *w )
{
	if( com_236236k2( w, &w->com_w[2] ) == 1 && pl_gauge3_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 2 ;
		PL30_LW( w )->hawk_act_no = 5 ;
		pl_sa3_start( w ) ;
		return 1 ;
	}
	return 0 ;
}

static int sp9_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[9] ;

	if( com_6321463214p2( w, cw ) != 1 ) return 0 ;
	if( !PL30_LW( w )->hawk_flag ) return 0 ;
	if( pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 9 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int sp11_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[11] ;

	if( com_6321463214k( w, cw ) != 1 ) return 0 ;
	if( !PL30_LW( w )->hawk_flag ) return 0 ;
	if( pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 11 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		PL30_LW( w )->ride_flag = 0 ;
		PL30_LW( w )->hawk_act_no = 3 ;
		pl_sa_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int sp3_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( com_63214p( w, cw ) != 1 ) return 0 ;
	if( !PL30_LW( w )->hawk_flag ) return 0 ;
	if( w->shot_out_cnt == 0 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int sp1_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( com_412p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int sp10_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[10] ;

	if( com_421p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 10 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int sp4_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( com_236p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int sp6_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( com_214k( w, cw ) != 1 ) return 0 ;
	if( !PL30_LW( w )->hawk_flag ) return 0 ;
	if( pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 0 ;
		PL30_LW( w )->ride_flag = 0 ;
		PL30_LW( w )->hawk_act_no = 3 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* from move 6, while on Mamahaha */
static int sp7_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;

	if( com_214p( w, cw ) == 1 && PL30_LW( w )->ride_flag && w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 7 && w->pl_sp_kind == 6 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int sp8_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[8] ;

	if( com_236p( w, cw ) == 1 && PL30_LW( w )->ride_flag && w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 7 && w->pl_sp_kind == 6 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

int pl30_ex_ck( PLAYER_WORK *w )
{
	if( w->gc_attack_ok == 1 && com_6mpmk( w ) == 1 && pl_ex_ok_ck( w ) == 1 ){
		w->pl_sp_kind = 12 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 1 ;
		pl_ex_set( w ) ;
		return 1 ;
	}
	return 0 ;
}

static int chouhatsu_ck( PLAYER_WORK *w )
{
	if( com_start( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->atck_flag = 0 ;
		w->rl_flag = w->rl_waza ;
		return 1 ;
	}
	return 0 ;
}

/* whether a move can be cancelled into another; most of them only with Mamahaha */
int pl30_cancel_ck( PLAYER_WORK *w )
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
		if( PL30_LW( w )->ride_flag ) return 1 ;
		break ;
	case 3 :
	case 5 :
		if( PL30_LW( w )->hawk_flag && !w->shot_out_cnt ) return 1 ;
		break ;
	case 6 :
		if( PL30_LW( w )->hawk_flag ) return 1 ;
		w->atck_flag = 0 ;
		break ;
	case 9 :
	case 11 :
		if( PL30_LW( w )->hawk_flag && !w->shot_out_cnt ) return pl_gauge_cancel_ck( w ) ;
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
		pl30_chouhatsu,
		pl30_sp1,
		pl30_sp2,
		pl30_sp3,
		pl30_sp4,
		pl30_sp5,
		pl30_sp6,
		pl30_sp7,
		pl30_sp8,
		pl30_sp9,
		pl30_sp10,
		pl30_sp11,
		pl30_ex,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/****************************************************************/
/*			The taunt											*/
/****************************************************************/
static void pl30_chouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl30_chouhatsu0,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl30_chouhatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
	pl_chouhatsu_set( w ) ;
	pl_char_set( w, 2, 2 ) ;
}

/****************************************************************/
/*			Special move 1: a slide back						*/
/****************************************************************/
static void pl30_sp1( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl30_sp1_0,
		pl30_sp1_1,
		pl30_sp1_2,
		pl30_sp1_3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl30_sp1_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->low_atck_flag = 1 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_spd_clear( w ) ;
	pl_char_set( w, 2, w->atck_level + 4 ) ;
}

static void pl30_sp1_1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->rate_x = sp1_spd_tbl[w->atck_level] ;
		if( w->rl_flag ) w->rate_x = -w->rate_x ;
		w->timer0 = sp1_time_tbl[w->atck_level] ;
		shl30_ef_set( w, 2 ) ;
	}
}

/* the slide, its sound halfway */
static void pl30_sp1_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move_x( w ) ;
	if( w->timer0 == sp1_time_tbl[w->atck_level] / 2 ) pl_se48_set( w ) ;
	if( w->timer0 -- == 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 7 ) ;
		w->rate_gx = 0x8000 ;
		if( w->rl_flag ) w->rate_gx = -w->rate_gx ;
	}
}

/* slowing till she stops */
static void pl30_sp1_3( PLAYER_WORK *w )
{
	if( w->rate_x * w->rate_gx < 0 ) pl_move_x( w ) ;
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_crouch_set( w ) ;
}

/****************************************************************/
/*			Super combo 2: a prayer that heals her, at level 3	*/
/****************************************************************/
static void pl30_sp2( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl30_sp2_0,
		pl30_sp2_1,
		pl30_sp2_2,
		pl30_sp2_3,
		pl30_sp2_4,
		pl30_sp2_5,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl30_sp2_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	PL30_LW( w )->pray_timer = 40 ;
	PL30_LW( w )->pray_end_flag = 0 ;
	w->atck_level = 2 ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 10 ) ;
	PL30_LW( w )->hawk_act_no = 5 ;
}

static void pl30_sp2_1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_flash_set( w, -1, 67 ) ;
		PL30_LW( w )->hawk_act_no = 0 ;
	}
	pl_char_move( w ) ;
}

static void pl30_sp2_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
		w->timer1 = 130 ;
		w->timer0 = 1 ;
		shl30_ef_set( w, 0 ) ;
		shl30_ef_set( w, 1 ) ;
		pl_sound_set( w, 44 ) ;
	}
}

/* her vitality up every 10 frames, till it is full, the time is up or the round ends */
static void pl30_sp2_3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( com_kk( w ) == 1 || Sys->fight_stop != 0 || Sys->time_over != 0 || Sys->join_flag != 0 ) w->timer1 = 1 ;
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

static void pl30_sp2_4( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL30_LW( w )->pray_timer = 40 ;
	PL30_LW( w )->pray_end_flag = 1 ;
}

static void pl30_sp2_5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( PL30_LW( w )->pray_timer -- == 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 11 ) ;
	}
}

/****************************************************************/
/*			Special move 3: Mamahaha sent at the opponent		*/
/****************************************************************/
static void pl30_sp3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl30_sp3_0,
		pl30_sp3_1,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl30_sp3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 12 ) ;
}

static void pl30_sp3_1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		PL30_LW( w )->hawk_act_no = 1 ;
	}
}

/****************************************************************/
/*			Special move 4: a leap forward						*/
/****************************************************************/
static void pl30_sp4( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl30_sp4_0,
		pl30_sp4_1,
		pl30_sp4_2,
		pl30_sp4_3,
		pl30_sp4_4,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl30_sp4_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_spd_clear( w ) ;
	pl_char_set( w, 2, w->atck_level + 15 ) ;
}

/* the leap's speeds and frames, by the strength */
static void pl30_sp4_1( PLAYER_WORK *w )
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
		shl30_ef_set( w, 3 ) ;
	}
}

static void pl30_sp4_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move_dir( w ) ;
	if( w->timer0 -- == 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 18 ) ;
		w->rate_gx = -0x3000 ;
		w->rate_gy = -0x6000 ;
	}
}

static void pl30_sp4_3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->rate_x > 0 ) pl_move_x_dir( w ) ;
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 19 ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_land_se_set( w ) ;
	}
}

static void pl30_sp4_4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_crouch_set( w ) ;
}

/****************************************************************/
/*			Special move 5: Mamahaha sent up (no command calls	*/
/*			it)													*/
/****************************************************************/
static void pl30_sp5( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl30_sp5_0,
		pl30_sp5_1,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl30_sp5_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 21 ) ;
}

static void pl30_sp5_1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		PL30_LW( w )->hawk_act_no = 2 ;
	}
}

/****************************************************************/
/*			Special move 6: a leap onto Mamahaha, and a flight	*/
/****************************************************************/
static void pl30_sp6( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl30_sp6_0,
		pl30_sp6_1,
		pl30_sp6_2,
		pl30_sp6_3,
		pl30_sp6_4,
		pl30_sp6_5,
		pl30_sp6_6,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl30_sp6_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	PL30_LW( w )->hawk_act_no = 3 ;
	PL30_LW( w )->ride_flag = 0 ;
	pl_spd_clear( w ) ;
	w->rate_y = 0x80000 ;
	w->rate_gy = -0x5000 ;
	w->jump_flag = 1 ;
	w->timer0 = 360 ;
	pl_jump_se_set( w ) ;
	pl_char_set( w, 2, 24 ) ;
	if( w->cpu_flag ) w->timer1 = 30 ;
}

/* up to Mamahaha */
static void pl30_sp6_1( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	pl_char_move( w ) ;
	if( !pl_land_y_ck( w, -80 ) ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 25 ) ;
		PL30_LW( w )->ride_flag = 1 ;
		w->xyz.y.w.h -= 32 ;
		pl_sound_set( w, 46 ) ;
	}
}

static void pl30_sp6_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 26 ) ;
	}
}

/* the flight, by the stick, bobbing as Mamahaha beats her wings; it ends at a button, at
   its time or at the round's end, and the punches and kicks attack from it */
static void pl30_sp6_3( PLAYER_WORK *w )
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
		pl30_dir_move( w, 130 ) ;
		if( pl_land_ck( w ) == 1 ) pl_floor_set( w ) ;
		if( !pl_land_y_ck( w, -128 ) ){
			pl_floor_set( w ) ;
			w->xyz.y.w.h += 128 ;
		}
	}
	w->xyz.y.w.h += bob_tbl[hawk->cg_prm] ;
	hawk->cg_prm = 0 ;
	if( w->cpu_flag ){
		if( Sys->time_over != 0 || Sys->fight_stop != 0 || Sys->join_flag != 0 || w->win_flag != 0 ){
			w->routine_3 ++ ;
			if( !( random() & 1 ) ){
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
			PL30_LW( w )->ride_flag = 0 ;
			pl_spd_clear( w ) ;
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
		pl_spd_clear( w ) ;
		w->rate_gy = -0x5000 ;
		if( w->pl_sw.on & KEY_HP ){
			w->atck_flag = 1 ;
			if( w->atck_sw & KEY_FORWARD ) w->rate_x = 0x30000 ;
			else if( w->atck_sw & KEY_BACK ) w->rate_x = -0x30000 ;
			w->xyz.y.w.h += 24 ;
			pl_char_set( w, 2, 30 ) ;
		}
		else pl_char_set( w, 2, 24 ) ;
		PL30_LW( w )->ride_flag = 0 ;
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
static void pl30_sp6_4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move_dir( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 27 ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_land_se_set( w ) ;
	}
}

static void pl30_sp6_5( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_crouch_set( w ) ;
	pl_char_move( w ) ;
}

/* an attack from Mamahaha, back to the flight */
static void pl30_sp6_6( PLAYER_WORK *w )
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
		pl30_sp7_0,
		pl30_sp7_1,
		pl30_sp7_2,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl30_sp7_0( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[6] = {
		-0x68000, -0x50000, -0x80000, -0x4c000, -0x98000, -0x48000,
	} ;

	w->routine_3 ++ ;
	pl_char_set( w, 2, w->atck_level + 33 ) ;
	PL30_LW( w )->ride_flag = 0 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_spd_clear( w ) ;
	w->rate_x = spd_tbl[w->atck_level * 2] ;
	w->rate_y = spd_tbl[w->atck_level * 2 + 1] ;
	if( w->rl_flag ) w->rate_x = -w->rate_x ;
	w->xyz.y.w.h += 48 ;
	pl_sound_set( w, 24 ) ;
	pl_sound_set( w, 40 ) ;
}

static void pl30_sp7_1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, w->atck_level + 36 ) ;
		pl_spd_y_clear( w ) ;
		w->rate_gx = 0x8000 ;
		if( w->rl_flag ) w->rate_gx = -w->rate_gx ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_land_se_set( w ) ;
	}
}

static void pl30_sp7_2( PLAYER_WORK *w )
{
	if( w->rate_x * w->rate_gx < 0 ) pl_move_x( w ) ;
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_crouch_set( w ) ;
}

/****************************************************************/
/*			Special move 8: a hop off Mamahaha, as she flies on	*/
/****************************************************************/
static void pl30_sp8( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl30_sp8_0,
		pl30_sp8_1,
		pl30_sp8_2,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl30_sp8_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, 39 ) ;
	PL30_LW( w )->ride_flag = 0 ;
	PL30_LW( w )->hawk_act_no = 1 ;
	pl_spd_clear( w ) ;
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

static void pl30_sp8_1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->rate_x * w->rate_gx < 0 ) pl_move_x( w ) ;
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 40 ) ;
		pl_spd_clear( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_land_se_set( w ) ;
	}
}

static void pl30_sp8_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_crouch_set( w ) ;
}

/****************************************************************/
/*			Super combo 9: Mamahaha sent at the opponent, its	*/
/*			flash by Mamahaha									*/
/****************************************************************/
static void pl30_sp9( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl30_sp9_0,
		pl30_sp9_1,
		pl30_sp9_2,
		pl30_sp9_3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl30_sp9_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 41 ) ;
}

static void pl30_sp9_1( PLAYER_WORK *w )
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
		pl_sa_ef_set( w, x, y ) ;
	}
	pl_char_move( w ) ;
}

static void pl30_sp9_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type != 1 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

static void pl30_sp9_3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		PL30_LW( w )->hawk_act_no = 4 ;
	}
}

/****************************************************************/
/*			Special move 10: a slash and its shot, and a second	*/
/*			at a button										*/
/****************************************************************/
static void pl30_sp10( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl30_sp10_0,
		pl30_sp10_1,
		pl30_sp10_2,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl30_sp10_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->att_hit_ok = 0 ;
	PL30_LW( w )->slash_w = 0 ;
	PL30_LW( w )->slash2_flag = 0 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 42 ) ;
}

static void pl30_sp10_1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		shl30_shot_set( w, 3, 0 ) ;
	}
	if( w->cg_type & 2 && PL30_LW( w )->slash2_flag == 0 ){
		if( w->pl_sw.on & KEY_PUNCH ) PL30_LW( w )->slash2_flag = 1 ;
	}
	if( w->cg_type & 4 ){
		w->routine_3 ++ ;
		if( PL30_LW( w )->slash2_flag == 1 && w->att_hit_ok ) pl_char_set( w, 2, w->atck_level + 45 ) ;
	}
	pl30_step( w ) ;
}

static void pl30_sp10_2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		pl_nml_set( w ) ;
		if( !PL30_LW( w )->slash2_flag ){
			w->routine_3 ++ ;
			w->cg_ctr = 1 ;
			pl_char_move( w ) ;
		}
		PL30_LW( w )->slash2_flag = 0 ;
	}
	else {
		pl_char_move( w ) ;
		pl30_step( w ) ;
	}
}

/* a step by the frame's mark */
static void pl30_step( PLAYER_WORK *w )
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
static void pl30_sp11( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl30_sp11_0,
		pl30_sp11_1,
		pl30_sp11_2,
		pl30_sp11_3,
		pl30_sp11_4,
		pl30_sp11_5,
		pl30_sp11_6,
		pl30_sp11_7,
		pl30_sp11_8,
		pl30_sp11_9,
		pl30_sp11_10,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl30_sp11_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL30_LW( w )->hawk_act_no = 3 ;
	PL30_LW( w )->ride_flag = 0 ;
	pl_spd_clear( w ) ;
	w->rate_y = 0x80000 ;
	w->rate_gy = -0x5000 ;
	w->jump_flag = 1 ;
	w->timer0 = 360 ;
	pl_jump_se_set( w ) ;
	pl_char_set( w, 2, 24 ) ;
	if( w->cpu_flag ) w->timer1 = 30 ;
}

/* up to Mamahaha, and the flash */
static void pl30_sp11_1( PLAYER_WORK *w )
{
	if( w->cg_type != 2 ){
		pl_move_y( w ) ;
		pl_char_move( w ) ;
		if( !pl_land_y_ck( w, -80 ) ){
			pl_char_set( w, 2, 48 ) ;
			PL30_LW( w )->ride_flag = 1 ;
			w->xyz.y.w.h -= 32 ;
			pl_sound_set( w, 46 ) ;
			pl_sa_freeze_set( w ) ;
		}
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_type != 2 ){
			w->routine_3 ++ ;
			w->sa_stop_flag = 1 ;
			pl_sa_ef_set( w, 16, 76 ) ;
		}
	}
}

static void pl30_sp11_2( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[6] = {
		-0x57c00, -0x43800, -0x6c000, -0x40200, -0x80400, -0x3cc00,
	} ;

	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->att_hit_ok = 0 ;
		PL30_LW( w )->ride_flag = 0 ;
		pl_char_set( w, 2, w->atck_level + 49 ) ;
		pl_spd_clear( w ) ;
		w->rate_x = spd_tbl[w->atck_level * 2] ;
		w->rate_y = spd_tbl[w->atck_level * 2 + 1] ;
		if( w->rl_flag ) w->rate_x = -w->rate_x ;
		w->xyz.y.w.h += 48 ;
		pl_sound_set( w, 40 ) ;
		pl_sound_set( w, 30 ) ;
	}
}

/* the dive: on a hit, the opponent caught */
static void pl30_sp11_3( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	pl_move( w ) ;
	if( w->att_hit_ok ){
		w->routine_3 = 5 ;
		w->rate_x = w->rl_flag ? -0x3000 : 0x3000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x48000 ;
		w->rate_gy = -0x9000 ;
		pl_char_set( w, 0, 20 ) ;
		if( w->att_hit_ok == 1 && em->jump_flag == 0 && em->vitality >= 0 ) pl_catch_em_set( w ) ;
	}
	else if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, w->atck_level + 36 ) ;
		pl_spd_y_clear( w ) ;
		w->rate_gx = 0x8000 ;
		if( w->rl_flag ) w->rate_gx = -w->rate_gx ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_land_se_set( w ) ;
	}
}

static void pl30_sp11_4( PLAYER_WORK *w )
{
	if( w->rate_x * w->rate_gx < 0 ) pl_move_x( w ) ;
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_crouch_set( w ) ;
}

static void pl30_sp11_5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_se_set( w ) ;
		pl_spd_y_clear( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 0, 17 ) ;
	}
}

/* the slashes' count, by the strength */
static void pl30_sp11_6( PLAYER_WORK *w )
{
	Sint8 cnt_tbl[3] = { 2, 2, 4 } ;
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		if( w->att_hit_ok < 0 || em->vitality < 0 ) pl_nml_set( w ) ;
		else {
			w->routine_3 ++ ;
			w->timer0 = cnt_tbl[w->atck_level] ;
			pl_char_set( w, 2, w->atck_level + 52 ) ;
			if( w->catch_flag ) pl_catch_set( w, 78 ) ;
		}
	}
}

static void pl30_sp11_7( PLAYER_WORK *w )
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
	pl30_step( w ) ;
}

static void pl30_sp11_8( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		pl_char_move( w ) ;
		pl30_step( w ) ;
	}
}

static void pl30_sp11_9( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 58 ) ;
	}
	else {
		pl_char_move( w ) ;
		pl30_step( w ) ;
	}
}

static void pl30_sp11_10( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		PL30_LW( w )->hawk_act_no = 9 ;
	}
}

/****************************************************************/
/*			The EX move: move 10's slash, its shot the other	*/
/****************************************************************/
static void pl30_ex( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl30_ex0,
		pl30_ex1,
		pl30_ex2,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl30_ex0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 61 ) ;
}

static void pl30_ex1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type & 1 ){
		w->routine_3 ++ ;
		w->cg_type &= 0xfe ;
		shl30_shot_set( w, 3, 1 ) ;
	}
	pl30_step( w ) ;
}

static void pl30_ex2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		pl_nml_set( w ) ;
		w->routine_3 ++ ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
	else {
		pl_char_move( w ) ;
		pl30_step( w ) ;
	}
}

/****************************************************************/
/*			The throws: forward and behind						*/
/****************************************************************/
void pl30_catch( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl30_catch0,
		pl30_catch1,
	} ;

	tbl[w->routine_3]( w ) ;
	if( !w->catch_pk && !w->cg_prm ) pl_catch_move( w ) ;
	else pl_catch_pos_set( w ) ;
}

static void pl30_catch0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL30_LW( w )->step_no = 0 ;
	if( !w->catch_pk ){
		w->type = 0 ;
		pl_char_set( w, 2, 0 ) ;
	}
	else {
		w->type = 1 ;
		pl_char_set( w, 2, 1 ) ;
	}
}

static void pl30_catch1( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl30_ncatch0,
		pl30_ncatch1,
	} ;

	tbl[w->type]( w ) ;
}

/* forward: a hit, then a leap off the opponent */
static void pl30_ncatch0( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl30_ncatch0_0,
		pl30_ncatch0_1,
		pl30_ncatch0_2,
	} ;

	tbl[PL30_LW( w )->step_no]( w ) ;
}

static void pl30_ncatch0_0( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->cg_type & 2 ){
		w->cg_type &= 0xfd ;
		pl_catch_hit_set( w, 40 ) ;
		ef_at_em_set( em, -16, 22 ) ;
	}
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		PL30_LW( w )->step_no ++ ;
		pl_catch_set( w, 41 ) ;
		w->rate_x = 0x30000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x60000 ;
		w->rate_gy = -0x5000 ;
		if( w->rl_flag ) w->rate_x = -w->rate_x ;
	}
	pl_char_move( w ) ;
}

static void pl30_ncatch0_1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move( w ) ;
	if( w->rate_y < 0 && pl_land_y_ck( w, -44 ) == 1 ){
		PL30_LW( w )->step_no ++ ;
		pl_char_set( w, 2, 3 ) ;
	}
}

static void pl30_ncatch0_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		pl_floor_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_land_se_set( w ) ;
		pl_nml_set( w ) ;
	}
}

/* behind: the hits at the frame marks, then a leap off */
static void pl30_ncatch1( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl30_ncatch1_0,
		pl30_ncatch1_1,
	} ;

	tbl[PL30_LW( w )->step_no]( w ) ;
}

static void pl30_ncatch1_0( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		switch( w->cg_prm ){
		case 42 :
			ef_at_set( w, -71, 55 ) ;
			break ;
		case 43 :
			ef_at_set( w, -102, 56 ) ;
			break ;
		case 44 :
			ef_at_set( w, -18, 2 ) ;
			break ;
		}
		pl_catch_hit_set( w, w->cg_prm ) ;
		w->cg_prm = 0 ;
	}
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		PL30_LW( w )->step_no ++ ;
		pl_catch_set( w, 45 ) ;
		w->rate_x = 0x18000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x60000 ;
		w->rate_gy = -0x5000 ;
		if( w->rl_flag ) w->rate_x = -w->rate_x ;
	}
	pl_char_move( w ) ;
}

static void pl30_ncatch1_1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		pl_floor_set( w ) ;
		pl_spd_clear( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_land_se_set( w ) ;
		pl_nml_set( w ) ;
	}
}

/****************************************************************/
/*			Directions, for her flight and Mamahaha's			*/
/****************************************************************/
/* a move of spd hundredths of a dot along its dir, 0 to 31 */
void pl30_dir_move( PLAYER_WORK *w, int spd )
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
