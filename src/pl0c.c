/* Cammy (character 12): her win poses, entrances, normal attacks, special moves and super combos, each
   a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl0c_def.h"

static void pl0c_win0( PLAYER_WORK *w ) ;
static void pl0c_win1( PLAYER_WORK *w ) ;
static void pl0c_win2( PLAYER_WORK *w ) ;
static void pl0c_win3( PLAYER_WORK *w ) ;
static void pl0c_appear0( PLAYER_WORK *w ) ;
static void pl0c_appear1( PLAYER_WORK *w ) ;
static void pl0c_appear10( PLAYER_WORK *w ) ;
static void pl0c_appear11( PLAYER_WORK *w ) ;
static void pl0c_appear12( PLAYER_WORK *w ) ;
static void pl0c_appear13( PLAYER_WORK *w ) ;
static void pl0c_nml_p00( PLAYER_WORK *w ) ;
static void pl0c_nml_k00( PLAYER_WORK *w ) ;
static void pl0c_sit_p00( PLAYER_WORK *w ) ;
static void pl0c_sit_k00( PLAYER_WORK *w ) ;
int cmd_gc0c_ck( PLAYER_WORK *w ) ;
static int cmd_rsb_ck( PLAYER_WORK *w ) ;
static int cmd_cns_ck( PLAYER_WORK *w ) ;
static int cmd_cns2_ck( PLAYER_WORK *w ) ;
static int cmd_sds_ck( PLAYER_WORK *w ) ;
static int cmd_csp_ck( PLAYER_WORK *w ) ;
static int cmd_fgc_ck( PLAYER_WORK *w ) ;
static int cmd_asn_ck( PLAYER_WORK *w ) ;
static int cmd_alw_ck( PLAYER_WORK *w ) ;
static int cmd_prv_ck( PLAYER_WORK *w ) ;
static void pl0c_sp0( PLAYER_WORK *w ) ;
static void pl0c_sp00( PLAYER_WORK *w ) ;
static void pl0c_sp01( PLAYER_WORK *w ) ;
static void spike_bound_set( PLAYER_WORK *w ) ;
static void pl0c_sp02( PLAYER_WORK *w ) ;
static void pl0c_sp03( PLAYER_WORK *w ) ;
static void pl0c_sp04( PLAYER_WORK *w ) ;
static void pl0c_sp05( PLAYER_WORK *w ) ;
static void pl0c_sp1( PLAYER_WORK *w ) ;
static void pl0c_sp10( PLAYER_WORK *w ) ;
static void pl0c_sp11( PLAYER_WORK *w ) ;
static void pl0c_sp12( PLAYER_WORK *w ) ;
static void pl0c_sp2( PLAYER_WORK *w ) ;
static void pl0c_sp20( PLAYER_WORK *w ) ;
static void pl0c_sp21( PLAYER_WORK *w ) ;
static void pl0c_sp22( PLAYER_WORK *w ) ;
static void pl0c_sp23( PLAYER_WORK *w ) ;
static void pl0c_sp24( PLAYER_WORK *w ) ;
static void pl0c_sp25( PLAYER_WORK *w ) ;
static void pl0c_sp26( PLAYER_WORK *w ) ;
static void pl0c_sp3( PLAYER_WORK *w ) ;
static void pl0c_sp30( PLAYER_WORK *w ) ;
static void pl0c_sp31( PLAYER_WORK *w ) ;
static void pl0c_sp32( PLAYER_WORK *w ) ;
static Sint8 hooligan_high_ck( PLAYER_WORK *w ) ;
static void pl12_hooligan_miss( PLAYER_WORK *w ) ;
static void sp5_catch_pos_ck( PLAYER_WORK *w ) ;
static void pl0c_sp33( PLAYER_WORK *w ) ;
static void pl0c_flt( PLAYER_WORK *w ) ;
static void pl0c_flt0( PLAYER_WORK *w ) ;
static void pl0c_flt1( PLAYER_WORK *w ) ;
static void pl0c_flt2( PLAYER_WORK *w ) ;
static void pl0c_flt3( PLAYER_WORK *w ) ;
static void pl0c_flt4( PLAYER_WORK *w ) ;
static void pl12_hooligan5( PLAYER_WORK *w ) ;
static void pl0c_csp0( PLAYER_WORK *w ) ;
static void pl0c_csp1( PLAYER_WORK *w ) ;
static void pl0c_csp2( PLAYER_WORK *w ) ;
static void pl0c_csp3( PLAYER_WORK *w ) ;
static void pl0c_csp4( PLAYER_WORK *w ) ;
static void pl0c_les( PLAYER_WORK *w ) ;
static void pl0c_les0( PLAYER_WORK *w ) ;
static void pl0c_les1( PLAYER_WORK *w ) ;
static void pl0c_les2( PLAYER_WORK *w ) ;
static void pl0c_miss( PLAYER_WORK *w ) ;
static void pl0c_mis0( PLAYER_WORK *w ) ;
static void pl0c_mis1( PLAYER_WORK *w ) ;
static void pl0c_strike( PLAYER_WORK *w ) ;
static void pl0c_str00( PLAYER_WORK *w ) ;
static void pl0c_str01( PLAYER_WORK *w ) ;
static void pl0c_str02( PLAYER_WORK *w ) ;
static void pl0c_str03( PLAYER_WORK *w ) ;
static void pl12_chouhatsu( PLAYER_WORK *w ) ;
static void pl0c_sp40( PLAYER_WORK *w ) ;
static void pl0c_sp41( PLAYER_WORK *w ) ;
static void pl0c_sp5( PLAYER_WORK *w ) ;
static void pl0c_sp50( PLAYER_WORK *w ) ;
static void pl0c_sp51( PLAYER_WORK *w ) ;
static void pl0c_sp52( PLAYER_WORK *w ) ;
static void pl0c_sp53( PLAYER_WORK *w ) ;
static void pl0c_sp6( PLAYER_WORK *w ) ;
static void pl0c_sp60( PLAYER_WORK *w ) ;
static void pl0c_sp61( PLAYER_WORK *w ) ;
static void pl0c_sp62( PLAYER_WORK *w ) ;
static void pl0c_sp63( PLAYER_WORK *w ) ;
static void pl0c_sp64( PLAYER_WORK *w ) ;
static void pl0c_sp65( PLAYER_WORK *w ) ;
static void pl0c_sp66( PLAYER_WORK *w ) ;
static void pl0c_sp67( PLAYER_WORK *w ) ;
static void pl0c_sp68( PLAYER_WORK *w ) ;
static void pl0c_sp7( PLAYER_WORK *w ) ;
static void pl0c_sp70( PLAYER_WORK *w ) ;
static void pl0c_sp71( PLAYER_WORK *w ) ;
static void pl0c_sp72( PLAYER_WORK *w ) ;
static void pl0c_sp73( PLAYER_WORK *w ) ;
static void pl0c_sp74( PLAYER_WORK *w ) ;
static void pl0c_sp75( PLAYER_WORK *w ) ;
static void pl0c_sp76( PLAYER_WORK *w ) ;
static void pl0c_spa( PLAYER_WORK *w ) ;
static void pl0c_spa0( PLAYER_WORK *w ) ;
static void pl0c_spa1( PLAYER_WORK *w ) ;
static void gc_bound_set( PLAYER_WORK *w ) ;
static void pl0c_spa2( PLAYER_WORK *w ) ;
static void pl0c_spa3( PLAYER_WORK *w ) ;
static void pl0c_spa4( PLAYER_WORK *w ) ;
static void pl0c_nage00( PLAYER_WORK *w ) ;
static void pl0c_nage01( PLAYER_WORK *w ) ;
static void pl0c_nage02( PLAYER_WORK *w ) ;
static void pl0c_nage03( PLAYER_WORK *w ) ;
static void pl0c_nage04( PLAYER_WORK *w ) ;
static void pl0c_nage05( PLAYER_WORK *w ) ;
static void pl0c_nage10( PLAYER_WORK *w ) ;
static void pl0c_nage11( PLAYER_WORK *w ) ;
static void pl0c_nage12( PLAYER_WORK *w ) ;
static void pl0c_nage13( PLAYER_WORK *w ) ;
static void pl0c_jnage00( PLAYER_WORK *w ) ;
static void pl0c_jnage01( PLAYER_WORK *w ) ;
static void pl0c_jnage02( PLAYER_WORK *w ) ;
static void pl0c_jnage03( PLAYER_WORK *w ) ;
static void pl0c_jnage10( PLAYER_WORK *w ) ;
static void pl0c_jnage11( PLAYER_WORK *w ) ;
static void pl0c_jnage12( PLAYER_WORK *w ) ;
static void pl0c_jnage13( PLAYER_WORK *w ) ;
static void pl0c_jnage14( PLAYER_WORK *w ) ;
static void pl0c_suki_sit( PLAYER_WORK *w ) ;

/****************************************************************/
/*			Her effects: none of her own						*/
/****************************************************************/
void pl0c_init( PLAYER_WORK *w )
{
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl0c_win( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0c_win0,
		pl0c_win1,
		pl0c_win2,
		pl0c_win3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl0c_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl0c_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by win_no */
static void pl0c_win2( PLAYER_WORK *w )
{
	static Uint8 tbl[] = { 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3 } ;

	w->routine_3 ++ ;
	pl_char_set( w, 0, tbl[w->win_no] + 44 ) ;
}

static void pl0c_win3( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

/****************************************************************/
/*			The entrances										*/
/****************************************************************/
void pl0c_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0c_appear0,
		pl0c_appear1,
	} ;
	static void ( *tbl26[] )( PLAYER_WORK *w ) = {
		pl0c_appear10,
		pl0c_appear11,
		pl0c_appear12,
		pl0c_appear13,
	} ;
	PLAYER_WORK *em = w->em_w ;

	if( em->pl_type == PL_VICE ) tbl26[w->routine_3]( w ) ;
	else tbl[w->routine_3]( w ) ;
}

static void pl0c_appear0( PLAYER_WORK *w )
{
	if( w->pl_index == Sys->winner ){
		pl_to_normal( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	pl0c_eff_set( w, 0 ) ;
	pl_char_set( w, 0, 36 ) ;
}

/* a word as the frames ask (cg_prm 2) */
static void pl0c_appear1( PLAYER_WORK *w )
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
		if( w->cg_prm == 2 ){
			w->cg_prm = 0 ;
			if( Rnd() & 1 ) pl_speech( w, 0 ) ;
			else pl_speech( w, 1 ) ;
		}
	}
}

/* against character 26 */
static void pl0c_appear10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 80 ) ;
}

static void pl0c_appear11( PLAYER_WORK *w )
{
	if( Sys->move_stop ) return ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		PL0C_LW( w )->entry_timer = 180 ;
	}
	pl_char_move( w ) ;
}

static void pl0c_appear12( PLAYER_WORK *w )
{
	PL0C_LW( w )->entry_timer -- ;
	if( PL0C_LW( w )->entry_timer <= 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl0c_appear13( PLAYER_WORK *w )
{
	w->routine_0 = PL_FIGHT ;
	w->routine_1 = 0 ;
	w->routine_2 = 0 ;
	w->routine_3 = 0 ;
	w->entrance_flag = 0 ;
	pl_char_set( w, 0, 0 ) ;
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl0c_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl0c_nml_p00,
		pl_atck_move,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl0c_nml_k00,
		pl_atck_move,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl0c_sit_p00,
		pl_atck_move,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl0c_sit_k00,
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

/* the punches, near or far */
static void pl0c_nml_p00( PLAYER_WORK *w )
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
	pl_atck_nml( w, no ) ;
}

/* the kicks, near or far */
static void pl0c_nml_k00( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_dist < 40 ) no = 6 ;
		else no = 7 ;
		break ;
	case 1 :
		if( w->em_dist < 48 ) no = 8 ;
		else no = 9 ;
		break ;
	case 2 :
		if( w->em_dist < 48 ) no = 10 ;
		else no = 11 ;
		break ;
	}
	pl_atck_nml( w, no ) ;
}

static void pl0c_sit_p00( PLAYER_WORK *w )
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
		pl_atck_nml( w, 14 ) ;
		break ;
	}
}

static void pl0c_sit_k00( PLAYER_WORK *w )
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

/****************************************************************/
/*			The attacks in the air								*/
/****************************************************************/
void pl0c_jatck_set( PLAYER_WORK *w )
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
void pl0c_special_ck( PLAYER_WORK *w )
{
	if( cmd_rsb_ck( w ) ) return ;
	if( cmd_sds_ck( w ) ) return ;
	if( cmd_fgc_ck( w ) ) return ;
	if( cmd_csp_ck( w ) ) return ;
	if( cmd_asn_ck( w ) ) return ;
	if( cmd_cns_ck( w ) ) return ;
	if( cmd_cns2_ck( w ) ) return ;
	if( cmd_alw_ck( w ) ) return ;
	if( cmd_prv_ck( w ) ) return ;
	if( cmd_gc0c_ck( w ) ) return ;
}

int cmd_gc0c_ck( PLAYER_WORK *w )
{
	if( w->gc_attack_ok == 1 && cmd_gc_check( w ) == 1 && pl_sp_ok_ck3( w ) == 1 ){
		w->pl_sp_kind = 10 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 1 ;
		pl_gc_set( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* Killer Bee Spin */
static int cmd_rsb_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;

	if( cmd_214214k_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Cannon Strike, in the air, high enough */
static int cmd_cns_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;
	int y ;

	if( cmd_214k_check( w, cw ) == 1 && w->jump_flag ){
		y = 64 ;
		if( w->rate_y < 0 ) y = 88 ;
		if( w->xyz.y.w.h + w->ground_y > y ){
			if( pl_sp_ok_ck2( w ) == 1 ){
				pl_special_set( w ) ;
				w->pl_sp_kind = 5 ;
				w->atck_flag = 1 ;
				pl_sp_kick( w, cw ) ;
				return 1 ;
			}
		}
	}
	return 0 ;
}

/* a kick during the Hooligan Combination's leap, high enough: which one, kept for its landing */
static int cmd_cns2_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[9] ;
	Sint16 y ;

	if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 7 && w->pl_sp_kind == 3 && w->jump_flag ){
		cw->face_flag = 1 ;
		if( w->pl_sw.chg & KEY_KICK ){
			y = 64 ;
			if( w->rate_y < 0 ) y = 56 ;
			if( w->xyz.y.w.h + w->ground_y > y ){
				PL0C_LW( w )->strike_flag = 1 ;
				if( w->pl_sw.chg & KEY_HK ) PL0C_LW( w )->strike_level = 2 ;
				else if( w->pl_sw.chg & KEY_MK ) PL0C_LW( w )->strike_level = 1 ;
				else PL0C_LW( w )->strike_level = 0 ;
				pl_com_clr( cw ) ;
			}
		}
	}
	return 0 ;
}

/* Spin Drive Smasher */
static int cmd_sds_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( cmd_23623k_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Cannon Spike */
static int cmd_csp_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( com_623k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Hooligan Combination */
static int cmd_fgc_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( cmd_1239p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Cannon Revenge */
static int cmd_asn_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( cmd_63214p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Spiral Arrow */
static int cmd_alw_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( cmd_236k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the taunt */
static int cmd_prv_ck( PLAYER_WORK *w )
{
	if( cmd_start_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->rl_flag = w->rl_waza ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			Whether a move can be cancelled						*/
/****************************************************************/
int em0c_special_ck( PLAYER_WORK *w )
{
	Sint16 y ;

	switch( w->pl_sp_kind ){
	case 4 :
		w->atck_flag = 0 ;
	case 0 :
	case 3 :
		return 1 ;
	default :
		break ;
	case 2 :
		if( !w->jump_flag ) return 1 ;
		break ;
	case 5 :
		if( w->jump_flag && w->dir < 0 ){
			y = 64 ;
			if( w->rate_y < 0 ) y = 88 ;
			y += w->ground_y ;
			if( w->xyz.y.w.h > y ) return 1 ;
		}
		break ;
	case 6 :
	case 7 :
		if( em_super_ck( w ) == 1 ) return 1 ;
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl0c_special( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0c_sp0,
		pl0c_sp1,
		pl0c_sp2,
		pl0c_sp3,
		pl12_chouhatsu,
		pl0c_sp5,
		pl0c_sp6,
		pl0c_sp7,
		pl0c_sp5,
		pl0c_sp5,
		pl0c_spa,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/* the computer's, the same */
void pl12_cpu_sp_atck( PLAYER_WORK *w )
{
	pl0c_special( w ) ;
}

/*==============================================================*/
/*			Cannon Spike										*/
/*==============================================================*/
static void pl0c_sp0( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0c_sp00,
		pl0c_sp01,
		pl0c_sp02,
		pl0c_sp03,
		pl0c_sp04,
		pl0c_sp05,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl0c_sp00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, w->atck_level + 3 ) ;
	super_add( w, 4 ) ;
}

/* off the ground */
static void pl0c_sp01( PLAYER_WORK *w )
{
	PL0C_LOCAL *lw = PL0C_LW( w ) ;

	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
		lw->move_timer = 7 ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0x70000 ;
			w->rate_gx = -0x3000 ;
			break ;
		case 1 :
			w->rate_x = 0x70000 ;
			w->rate_gx = -0x3000 ;
			break ;
		case 2 :
			w->rate_x = 0x70000 ;
			w->rate_gx = -0x3000 ;
			break ;
		}
	}
	pl_char_move( w ) ;
}

/* the hit: she bounces back off it */
static void spike_bound_set( PLAYER_WORK *w )
{
	w->bound_flag = 1 ;
	if( w->pl_sp_kind == 0 ) w->routine_3 = 4 ;
	else w->routine_3 = 8 ;
	w->rate_x = -0x18000 ;
	w->rate_gx = 0 ;
	w->rate_y = 0xa0000 ;
	w->rate_gy = -0x8000 ;
	pl_char_set( w, 2, 9 ) ;
}

/* along, then up by the button's strength; a hit bounces her back */
static void pl0c_sp02( PLAYER_WORK *w )
{
	if( !w->att_hit_ok ){
		pl_rate_dir_x( w ) ;
		PL0C_LW( w )->move_timer -- ;
		if( PL0C_LW( w )->move_timer <= 0 ){
			w->routine_3 ++ ;
			switch( w->atck_level ){
			case 0 :
				w->rate_y = 0x60000 ;
				break ;
			case 1 :
				w->rate_y = 0x80000 ;
				break ;
			case 2 :
				w->rate_y = 0xa0000 ;
				break ;
			}
			w->rate_gy = -0x6000 ;
		}
		pl_char_move( w ) ;
	}
	else spike_bound_set( w ) ;
}

static void pl0c_sp03( PLAYER_WORK *w )
{
	if( w->att_hit_ok ) spike_bound_set( w ) ;
	else {
		pl_rate_dir( w ) ;
		if( w->rate_x < 0 ) w->rate_x = w->rate_gx = 0 ;
		if( w->rate_y < 0 ){
			w->routine_3 ++ ;
			w->rate_x = 0x8000 ;
			w->rate_gx = 0 ;
			pl_char_set( w, 2, w->atck_level + 6 ) ;
		}
		pl_char_move( w ) ;
	}
}

static void pl0c_sp04( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		w->atck_flag = 0 ;
		pl_char_set( w, 2, 12 ) ;
		w->cg_ctr = w->atck_level + 3 ;
	}
	else pl_char_move( w ) ;
}

static void pl0c_sp05( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Cannon Revenge										*/
/*==============================================================*/
static void pl0c_sp1( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0c_sp10,
		pl0c_sp11,
		pl0c_sp12,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl0c_sp10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	w->stand_flag = 0 ;
	pl_char_set( w, 2, w->atck_level + 20 ) ;
}

static void pl0c_sp11( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0x40000 ;
			w->rate_gx = -0x1200 ;
			w->rate_y = 0x40000 ;
			w->rate_gy = -0x7000 ;
			break ;
		case 1 :
			w->rate_x = 0x50000 ;
			w->rate_gx = -0x1900 ;
			w->rate_y = 0x4e000 ;
			w->rate_gy = -0x8000 ;
			break ;
		case 2 :
			w->rate_x = 0x60000 ;
			w->rate_gx = -0x2000 ;
			w->rate_y = 0x5c000 ;
			w->rate_gy = -0x9000 ;
			break ;
		}
	}
	pl_char_move( w ) ;
}

static void pl0c_sp12( PLAYER_WORK *w )
{
	if( !w->cg_type ) pl_char_move( w ) ;
	pl_rate_dir( w ) ;
	if( w->rate_y < 0 && land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		land_pos_set( w ) ;
		w->rate_gx = 0 ;
		w->rate_x = 0 ;
		w->rate_gy = 0 ;
		w->rate_y = 0 ;
		if( w->rl_flag ) w->xyz.x.w.h += 24 ;
		else w->xyz.x.w.h -= 24 ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
}

/*==============================================================*/
/*			Spiral Arrow										*/
/*==============================================================*/
static void pl0c_sp2( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0c_sp20,
		pl0c_sp21,
		pl0c_sp22,
		pl0c_sp23,
		pl0c_sp24,
		pl0c_sp25,
		pl0c_sp26,
	} ;

	tbl[w->routine_3]( w ) ;
}

/* from the ground or, as the Cannon Drill, the air (drill_flag) */
static void pl0c_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->low_atck_flag = 1 ;
	w->stand_flag = 0 ;
	super_add( w, 4 ) ;
	if( w->jump_flag ) pl_char_set( w, 2, w->atck_level + 49 ) ;
	else pl_char_set( w, 2, w->atck_level + 13 ) ;
	PL0C_LW( w )->drill_flag = w->jump_flag ;
}

static void pl0c_sp21( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[][4] = {
		{ 0x68000, 0, -0x1000, -0x1800 },
		{ 0x78000, 0, -0x1000, -0x1800 },
		{ 0x88000, 0, -0x1000, -0x1800 },
	} ;

	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
		ef_smoke_attack_set( w, 16 ) ;
		w->rate_x = spd_tbl[w->atck_level][0] ;
		w->rate_y = spd_tbl[w->atck_level][1] ;
		w->rate_gx = spd_tbl[w->atck_level][2] ;
		w->rate_gy = spd_tbl[w->atck_level][3] ;
		PL0C_LW( w )->arrow_timer = w->atck_level * 4 + 12 ;
	}
}

/* the drill: from the air, it runs out unless it hits; else down to the ground */
static void pl0c_sp22( PLAYER_WORK *w )
{
	Uint16 h ;

	if( PL0C_LW( w )->drill_flag && w->att_hit_ok >= 0 ){
		PL0C_LW( w )->arrow_timer -- ;
		if( PL0C_LW( w )->arrow_timer <= 0 ){
			w->routine_3 = 6 ;
			w->rate_x = 0x20000 ;
			w->rate_y = 0 ;
			w->rate_gx = 0 ;
			w->rate_gy = -0x6000 ;
			pl_char_set( w, 2, 52 ) ;
			return ;
		}
	}
	pl_rate_dir( w ) ;
	h = w->cg_adrs->jphos ;
	if( w->ground_y > w->xyz.y.w.h + h ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		w->rate_gy = 0 ;
		w->rate_y = 0 ;
		w->rate_x = 0x30000 ;
		switch( w->atck_level ){
		case 0 :
			w->rate_gx = -0x4000 ;
			break ;
		case 1 :
			w->rate_gx = -0x3800 ;
			break ;
		case 2 :
			w->rate_gx = -0x3000 ;
			break ;
		}
		pl_char_set( w, 2, 16 ) ;
	}
	else pl_char_move( w ) ;
}

/* the slide on the ground, till it stops */
static void pl0c_sp23( PLAYER_WORK *w )
{
	pl_rate_dir_x( w ) ;
	if( w->rate_x < 0 ){
		w->routine_3 ++ ;
		w->rate_x = w->rate_gx = 0 ;
	}
}

static void pl0c_sp24( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
	else pl_char_move( w ) ;
}

static void pl0c_sp25( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( w->rate_y < 0 && land_pos_ck( w ) == 1 ){
		w->routine_3 = 3 ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 44 ) ;
	}
	else pl_char_move( w ) ;
}

/* the drill run out: down, then a slide */
static void pl0c_sp26( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( w->rate_y < 0 && land_pos_ck( w ) == 1 ){
		w->routine_3 = 3 ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		w->rate_gx = -0x4000 ;
		pl_char_set( w, 2, 53 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Hooligan Combination								*/
/*==============================================================*/
static void pl0c_sp3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0c_sp30,
		pl0c_sp31,
		pl0c_sp32,
		pl0c_sp33,
		pl0c_flt,
		pl12_hooligan5,
		pl0c_les,
		pl0c_miss,
		pl0c_strike,
	} ;

	tbl[w->routine_3]( w ) ;
}

/* catch_y: how far above the opponent she can still catch it, by its character */
static void pl0c_sp30( PLAYER_WORK *w )
{
	static Sint16 tbl[PL_MAX] = {
		48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48,
		48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48,
		48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48,
	} ;
	PLAYER_WORK *em = w->em_w ;

	w->routine_3 ++ ;
	w->stand_flag = 0 ;
	w->yoke_flag = 1 ;
	w->yoke_ng_flag = 1 ;
	super_add( w, 4 ) ;
	PL0C_LW( w )->catch_y = tbl[em->pl_type] ;
	PL0C_LW( w )->hooligan_step = 0 ;
	PL0C_LW( w )->strike_flag = 0 ;
	PL0C_LW( w )->strike_level = 0 ;
	pl_char_set( w, 2, 23 ) ;
}

/* the leap, by the button's strength */
static void pl0c_sp31( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_jmp_set( w ) ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0x20000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0x70000 ;
			w->rate_gy = -0x5800 ;
			break ;
		case 1 :
			w->rate_x = 0x3c000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0x64000 ;
			w->rate_gy = -0x5800 ;
			break ;
		case 2 :
			w->rate_x = 0x58000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0x58000 ;
			w->rate_gy = -0x5800 ;
			break ;
		}
	}
}

static void pl0c_sp32( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->xyz.y.w.h += 40 ;
		CpSnd_cm_vo_Req( w, 61 ) ;
	}
}

/* coming down, still well above the floor */
static Sint8 hooligan_high_ck( PLAYER_WORK *w )
{
	if( w->rate_y < 0 && w->xyz.y.w.h > w->ground_y + 16 ) return 1 ;
	return 0 ;
}

/* the button with no throw: the kick down */
static void pl12_hooligan_miss( PLAYER_WORK *w )
{
	w->routine_3 = 7 ;
	w->atck_flag = 0 ;
	pl_char_set( w, 2, 27 ) ;
}

/* the catch: the Fatal Leg Twister, or the Cross Scissors Pressure on one in the air or close below */
static void sp5_catch_pos_ck( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	int no = 24 ;
	Sint16 dy ;	/* how far above the opponent she is */

	pl_catch_sd( w ) ;
	w->routine_3 = 4 ;
	if( em->jump_flag ) goto high ;
	if( !em->stand_flag ){
		dy = w->xyz.y.w.h - em->xyz.y.w.h ;
		if( PL0C_LW( w )->catch_y > dy ){
high:
			w->routine_3 = 5 ;
			no = 25 ;
		}
	}
	pl_char_set( w, 2, no ) ;
	ok_catch( w ) ;
	if( no == 24 ) catch_hosei1( w ) ;
	else catch_hosei0( w ) ;
}

static void pl0c_sp33( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( w->rate_y < 0 && land_pos_ck( w ) ){
		w->routine_3 = 6 ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 109 ) ;
		return ;
	}
	if( !hooligan_high_ck( w ) ) pl_char_move( w ) ;
	else {
		if( !w->cpu_flag ){
			if( w->pl_sw.chg & KEY_PUNCH ){
				if( w->rl_sw.now & ( KEY_FORWARD | KEY_BACK ) && pl_jcatch2_ck( w, 89 ) ) sp5_catch_pos_ck( w ) ;
				else pl12_hooligan_miss( w ) ;
			}
			else if( !PL0C_LW( w )->strike_flag ) pl_char_move( w ) ;
			else w->routine_3 = 8 ;
		}
		else if( !pl_jcatch2_ck( w, 89 ) ) pl_char_move( w ) ;
		else sp5_catch_pos_ck( w ) ;
	}
}

/* the Fatal Leg Twister */
static void pl0c_flt( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0c_flt0,
		pl0c_flt1,
		pl0c_flt2,
		pl0c_flt3,
		pl0c_flt4,
		pl0c_suki_sit,
	} ;

	tbl[PL0C_LW( w )->hooligan_step]( w ) ;
	if( w->cg_type >= 0 ) catch_hosei0( w ) ;
	else catch_hosei1( w ) ;
}

static void pl0c_flt0( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type >= 0 ) PL0C_LW( w )->hooligan_step ++ ;
}

static void pl0c_flt1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		PL0C_LW( w )->hooligan_step ++ ;
		w->rate_x = 0x10000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x40000 ;
		w->rate_gy = -0x7000 ;
	}
}

static void pl0c_flt2( PLAYER_WORK *w )
{
	static Sint32 pos_tbl[] = { 88, 0 } ;	/* not read */

	if( w->cg_type != 2 ) pl_char_move( w ) ;
	pl_rate_dir( w ) ;
	if( w->rate_y < 0 && land_pos_ck( w ) == 1 ){
		PL0C_LW( w )->hooligan_step ++ ;
		w->jump_flag = 0 ;
		pl_land_ef_set( w, 88, 0 ) ;
		ef_sp_gr_hit_set( w, 88, 0 ) ;
		land_pos_set( w ) ;
		catch_dm_calc( w, 91 ) ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
		CpSnd_cm_vo_Req( w, 52 ) ;
		CpSnd_cm_vo_Req( w->em_w, 5 ) ;
	}
}

static void pl0c_flt3( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	PL0C_LW( w )->hooligan_step ++ ;
	w->jump_flag = 1 ;
	em->down_flag = 1 ;
	catch_out( w, 96 ) ;
	w->rate_x = 0x13000 ;
	w->rate_gx = 0 ;
	w->rate_y = 0x80000 ;
	w->rate_gy = -0xb000 ;
}

static void pl0c_flt4( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
	pl_rate_dir( w ) ;
	if( w->rate_y < 0 && land_pos_ck( w ) == 1 ){
		PL0C_LW( w )->hooligan_step ++ ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
}

/* the Cross Scissors Pressure */
static void pl12_hooligan5( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0c_csp0,
		pl0c_csp1,
		pl0c_csp2,
		pl0c_csp3,
		pl0c_csp4,
	} ;

	tbl[PL0C_LW( w )->hooligan_step]( w ) ;
}

static void pl0c_csp0( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		PL0C_LW( w )->hooligan_step ++ ;
		w->jump_flag = 1 ;
		w->rate_x = 0x40000 ;
		w->rate_gx = -0x800 ;
		w->rate_y = 0x48000 ;
		w->rate_gy = -0x3800 ;
		catch_hosei0( w ) ;
	}
	else {
		pl_char_move( w ) ;
		catch_hosei1( w ) ;
	}
}

static void pl0c_csp1( PLAYER_WORK *w )
{
	if( w->rate_y < 0 && land_pos_ck( w ) ){
		PL0C_LW( w )->hooligan_step ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
		catch_hosei0( w ) ;
		ef_sp_gr_hit_set( w, -48, 0 ) ;
	}
	else {
		pl_rate_dir( w ) ;
		if( !w->cg_type ) pl_char_move( w ) ;
		catch_hosei0( w ) ;
	}
}

static void pl0c_csp2( PLAYER_WORK *w )
{
	PL0C_LW( w )->hooligan_step ++ ;
	w->scroll_stop = 0 ;
	quake_set( 0 ) ;
	pl_land_ef_set( w, -64, -8 ) ;
	w->down_flag = 1 ;
	PL0C_LW( w )->move_timer = 16 ;
	catch_dm_calc( w, 90 ) ;
	CpSnd_cm_vo_Req( w, 5 ) ;
	catch_hosei0( w ) ;
	CpSnd_cm_vo_Req( w, 52 ) ;
}

static void pl0c_csp3( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	PL0C_LW( w )->move_timer -- ;
	if( PL0C_LW( w )->move_timer <= 0 ){
		PL0C_LW( w )->hooligan_step ++ ;
		em->down_flag = 1 ;
		catch_out( w, 97 ) ;
		w->rate_x = -0x20000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x50000 ;
		w->rate_gy = -0x3c00 ;
	}
}

static void pl0c_csp4( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
	pl_rate_dir( w ) ;
	if( w->rate_y < 0 && land_pos_ck( w ) == 1 ) pl_to_sit( w ) ;
	else pl_char_move( w ) ;
}

/* landed with nothing done: the slide to a stop */
static void pl0c_les( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0c_les0,
		pl0c_les1,
		pl0c_les2,
	} ;

	tbl[PL0C_LW( w )->hooligan_step]( w ) ;
}

static void pl0c_les0( PLAYER_WORK *w )
{
	PL0C_LW( w )->hooligan_step ++ ;
	w->stand_flag = 1 ;
	w->atck_flag = 1 ;
	w->rate_gx = -0x3800 ;
	w->rate_gy = w->rate_y = 0 ;
}

static void pl0c_les1( PLAYER_WORK *w )
{
	pl_rate_dir_x( w ) ;
	if( w->rate_x < 0 ) w->rate_x = w->rate_gx = 0 ;
	if( w->rate_x == 0 ){
		PL0C_LW( w )->hooligan_step ++ ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
	else if( !w->cg_type ) pl_char_move( w ) ;
}

static void pl0c_les2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else pl_char_move( w ) ;
}

/* the kick down */
static void pl0c_miss( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0c_mis0,
		pl0c_mis1,
	} ;

	tbl[PL0C_LW( w )->hooligan_step]( w ) ;
}

static void pl0c_mis0( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( land_pos_ck( w ) == 1 ){
		PL0C_LW( w )->hooligan_step ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 28 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl0c_mis1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else pl_char_move( w ) ;
}

/* the Cannon Strike out of it (strike_flag), by the kick's strength */
static void pl0c_strike( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0c_str00,
		pl0c_str01,
		pl0c_str02,
		pl0c_str03,
		pl0c_suki_sit,
	} ;

	tbl[PL0C_LW( w )->hooligan_step]( w ) ;
}

static void pl0c_str00( PLAYER_WORK *w )
{
	PL0C_LW( w )->hooligan_step ++ ;
	w->jump_flag = 1 ;
	w->att_hit_ok = 0 ;
	w->atck_flag = 1 ;
	super_add( w, 4 ) ;
	w->atck_level = PL0C_LW( w )->strike_level ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x40000 ;
		w->rate_gx = -0x1000 ;
		break ;
	case 1 :
		w->rate_x = 0x60000 ;
		w->rate_gx = -0x1800 ;
		break ;
	case 2 :
		w->rate_x = 0x80000 ;
		w->rate_gx = -0x2000 ;
		break ;
	}
	w->rate_y = -0x40000 ;
	w->rate_gy = -0x8000 ;
	pl_char_set( w, 2, w->atck_level + 106 ) ;
}

static void pl0c_str01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		PL0C_LW( w )->hooligan_step ++ ;
		if( !w->rl_flag ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

static void pl0c_str02( PLAYER_WORK *w )
{
	if( pl_jump_sub( w ) ){
		PL0C_LW( w )->hooligan_step = 4 ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 44 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl0c_str03( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( land_pos_ck2( w, -40 ) == 1 ){
		PL0C_LW( w )->hooligan_step = 4 ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 44 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl12_chouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0c_sp40,
		pl0c_sp41,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl0c_sp40( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->stand_flag = 0 ;
	w->atck_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 2, 0 ) ;
}

static void pl0c_sp41( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Cannon Strike										*/
/*==============================================================*/
static void pl0c_sp5( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0c_sp50,
		pl0c_sp51,
		pl0c_sp52,
		pl0c_sp53,
		pl0c_suki_sit,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl0c_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->jump_flag = 1 ;
	super_add( w, 4 ) ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x34000 ;
		break ;
	case 1 :
		w->rate_x = 0x42000 ;
		break ;
	case 2 :
		w->rate_x = 0x50000 ;
		break ;
	}
	w->rate_y = -0x30000 ;
	w->rate_gy = -0x6000 ;
	pl_char_set( w, 2, w->atck_level + 41 ) ;
}

static void pl0c_sp51( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		if( !w->rl_flag ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

static void pl0c_sp52( PLAYER_WORK *w )
{
	if( pl_jump_sub( w ) ){
		w->routine_3 = 4 ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 44 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl0c_sp53( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 = 4 ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 44 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Spin Drive Smasher									*/
/*==============================================================*/
static void pl0c_sp6( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0c_sp60,
		pl0c_sp61,
		pl0c_sp62,
		pl0c_sp63,
		pl0c_sp64,
		pl0c_sp65,
		pl0c_sp66,
		pl0c_sp67,
		pl0c_sp68,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl0c_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->stand_flag = 0 ;
	combo_calc( w ) ;
	pl_char_set( w, 2, w->atck_level + 33 ) ;
}

static void pl0c_sp61( PLAYER_WORK *w )
{
	if( w->cg_type < 0 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_spcom_ef( w, 24, 32 ) ;
	}
	pl_char_move( w ) ;
}

/* the Spiral Arrow part, its length by the level (arrow_timer) */
static void pl0c_sp62( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[] = { 0x68000, 0x78000, 0x88000 } ;

	pl_char_move( w ) ;
	if( w->cg_type >= 0 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		super_time_set( w ) ;
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
		w->rate_x = spd_tbl[w->atck_level] ;
		w->rate_gx = -0x1000 ;
		w->rate_y = 0 ;
		w->rate_gy = -0x1800 ;
		switch( w->atck_level ){
		case 0 :
			PL0C_LW( w )->arrow_timer = 12 ;
			break ;
		case 1 :
			PL0C_LW( w )->arrow_timer = 16 ;
			break ;
		case 2 :
		default :
			PL0C_LW( w )->arrow_timer = 20 ;
			break ;
		}
		CpSnd_cm_vo_Req( w, 36 ) ;
	}
}

static void pl0c_sp63( PLAYER_WORK *w )
{
	pl_rate_dir_x( w ) ;
	PL0C_LW( w )->arrow_timer -- ;
	if( PL0C_LW( w )->arrow_timer == 0 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		w->jump_flag = 0 ;
		w->rate_x = 0x30000 ;
		w->rate_gx = -0x4000 ;
		w->rate_gy = 0 ;
		w->rate_y = 0 ;
		pl_char_set( w, 2, 36 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl0c_sp64( PLAYER_WORK *w )
{
	pl_rate_dir_x( w ) ;
	if( w->rate_x < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 37 ) ;
	}
	else pl_char_move( w ) ;
}

/* the Cannon Spike part */
static void pl0c_sp65( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_jmp_set( w ) ;
		PL0C_LW( w )->move_timer = 5 ;
		w->att_hit_ok = 0 ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0x50000 ;
			break ;
		case 1 :
			w->rate_x = 0x60000 ;
			break ;
		case 2 :
		default :
			w->rate_x = 0x70000 ;
			break ;
		}
		w->rate_gx = -0x3000 ;
		w->rate_gy = 0 ;
		w->rate_y = 0 ;
	}
	pl_char_move( w ) ;
}

static void pl0c_sp66( PLAYER_WORK *w )
{
	pl_rate_dir_x( w ) ;
	if( w->cg_type && w->att_hit_ok ){
		spike_bound_set( w ) ;
		return ;
	}
	w->att_hit_ok = 0 ;
	PL0C_LW( w )->move_timer -- ;
	if( PL0C_LW( w )->move_timer <= 0 ){
		w->routine_3 ++ ;
		switch( w->atck_level ){
		case 0 :
			w->rate_y = 0x60000 ;
			break ;
		case 1 :
			w->rate_y = 0x80000 ;
			break ;
		case 2 :
		default :
			w->rate_y = 0xa0000 ;
			break ;
		}
		w->rate_gy = -0x6000 ;
	}
	pl_char_move( w ) ;
}

static void pl0c_sp67( PLAYER_WORK *w )
{
	if( w->cg_type && w->att_hit_ok ){
		spike_bound_set( w ) ;
		return ;
	}
	w->att_hit_ok = 0 ;
	if( w->rate_x < 0 ) w->rate_x = w->rate_gx = 0 ;
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->rate_x = 0x8000 ;
		w->rate_gx = 0 ;
		pl_char_set( w, 2, w->atck_level + 6 ) ;
	}
	pl_rate_dir( w ) ;
	pl_char_move( w ) ;
}

static void pl0c_sp68( PLAYER_WORK *w )
{
	if( !w->cg_type ) pl_char_move( w ) ;
	pl_rate_dir( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 74 ) ;
	}
}

/*==============================================================*/
/*			Killer Bee Spin										*/
/*==============================================================*/
static void pl0c_sp7( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0c_sp70,
		pl0c_sp71,
		pl0c_sp72,
		pl0c_sp73,
		pl0c_sp74,
		pl0c_sp75,
		pl0c_sp76,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl0c_sp70( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->stand_flag = 1 ;
	combo_calc( w ) ;
	pl_char_set( w, 2, w->atck_level * 2 + 54 ) ;
}

/* timer0: the hits it has left */
static void pl0c_sp71( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type < 0 ){
		w->routine_3 ++ ;
		w->timer0 = 9 ;
		w->sa_stop_flag = 1 ;
		pl_spcom_ef( w, 9, 76 ) ;
	}
}

static void pl0c_sp72( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type >= 0 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		super_time_set( w ) ;
	}
}

static void pl0c_sp73( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[][2] = {
		{ 0x70000, -0x5800 },
		{ 0x80000, -0x5800 },
		{ 0x90000, -0x5800 },
	} ;

	if( w->orig_combo_timer && w->atck_level == 0 && w->att_hit_ok ){
		w->att_hit_ok = 0 ;
		if( -- w->timer0 == 0 ) w->hit_end_flag = 1 ;
	}
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_y = spd_tbl[w->atck_level][0] ;
		w->rate_gy = spd_tbl[w->atck_level][1] ;
	}
}

/* up, the hits spun on by the buttons */
static void pl0c_sp74( PLAYER_WORK *w )
{
	if( w->orig_combo_timer && w->atck_level == 0 && w->att_hit_ok ){
		w->att_hit_ok = 0 ;
		if( -- w->timer0 == 0 ) w->hit_end_flag = 1 ;
	}
	pl_rate_add_y( w ) ;
	if( w->rate_y >= 0 ){
		if( w->cpu_flag ){
			if( Rnd() & 1 ) w->cg_ctr = 1 ;
		}
		else if( w->rl_sw.on & ( KEY_LEVER | KEY_BUTTON ) ) w->cg_ctr = 1 ;
	}
	else {
		w->routine_3 ++ ;
		w->rate_gy = -0x800 ;
		w->hit_end_flag = 1 ;
		w->timer0 = 0 ;
	}
	pl_char_move( w ) ;
}

static void pl0c_sp75( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		w->rate_gy = -0x5800 ;
		pl_char_set( w, 2, w->atck_level * 2 + 55 ) ;
		return ;
	}
	w->timer0 ++ ;
	w->timer0 &= 1 ;
	if( !( w->timer & 1 ) ) pl_char_move( w ) ;
}

static void pl0c_sp76( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		w->atck_flag = 0 ;
		pl_char_set( w, 2, w->atck_level + 99 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Her EX move: a Cannon Spike							*/
/*==============================================================*/
static void pl0c_spa( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0c_spa0,
		pl0c_spa1,
		pl0c_spa2,
		pl0c_spa3,
		pl0c_spa4,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl0c_spa0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 102 ) ;
}

static void pl0c_spa1( PLAYER_WORK *w )
{
	PL0C_LOCAL *lw = PL0C_LW( w ) ;

	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
		lw->move_timer = 7 ;
		w->rate_x = 0x50000 ;
		w->rate_gx = -0x3000 ;
	}
	pl_char_move( w ) ;
}

static void gc_bound_set( PLAYER_WORK *w )
{
	w->bound_flag = 1 ;
	w->routine_3 = 4 ;
	w->rate_x = -0x18000 ;
	w->rate_gx = 0 ;
	w->rate_y = 0xa0000 ;
	w->rate_gy = -0x8000 ;
	pl_char_set( w, 2, 104 ) ;
}

static void pl0c_spa2( PLAYER_WORK *w )
{
	if( !w->att_hit_ok ){
		pl_rate_dir_x( w ) ;
		PL0C_LW( w )->move_timer -- ;
		if( PL0C_LW( w )->move_timer <= 0 ){
			w->routine_3 ++ ;
			w->rate_y = 0x60000 ;
			w->rate_gy = -0x6000 ;
		}
		pl_char_move( w ) ;
	}
	else gc_bound_set( w ) ;
}

static void pl0c_spa3( PLAYER_WORK *w )
{
	if( w->att_hit_ok ) gc_bound_set( w ) ;
	else {
		pl_rate_dir( w ) ;
		if( w->rate_x < 0 ) w->rate_x = w->rate_gx = 0 ;
		if( w->rate_y < 0 ){
			w->routine_3 ++ ;
			w->rate_x = 0x8000 ;
			w->rate_gx = 0 ;
			pl_char_set( w, 2, 103 ) ;
		}
		pl_char_move( w ) ;
	}
}

static void pl0c_spa4( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		w->atck_flag = 0 ;
		pl_char_set( w, 2, 105 ) ;
		w->cg_ctr += 3 ;
	}
	else pl_char_move( w ) ;
}

/****************************************************************/
/*			The throws											*/
/****************************************************************/
void pl0c_nage( PLAYER_WORK *w )
{
	static void ( *t_tbl[] )( PLAYER_WORK *w ) = {
		pl0c_nage00,
		pl0c_nage01,
		pl0c_nage02,
		pl0c_nage03,
		pl0c_nage04,
		pl0c_nage05,
		pl_suki_move,
	} ;
	static void ( *h_tbl[] )( PLAYER_WORK *w ) = {
		pl0c_nage10,
		pl0c_nage11,
		pl0c_nage12,
		pl0c_nage13,
		pl_suki_move,
	} ;
	static void ( *jt_tbl[] )( PLAYER_WORK *w ) = {
		pl0c_jnage00,
		pl0c_jnage01,
		pl0c_jnage02,
		pl0c_jnage03,
	} ;
	static void ( *jh_tbl[] )( PLAYER_WORK *w ) = {
		pl0c_jnage10,
		pl0c_jnage11,
		pl0c_jnage12,
		pl0c_jnage13,
		pl0c_jnage14,
		pl0c_suki_sit,
	} ;
	static Sint32 pos_tbl[] = { 16, 0 } ;	/* not read */

	if( w->atck_type ){
		if( w->catch_pk ) jh_tbl[w->routine_3]( w ) ;
		else jt_tbl[w->routine_3]( w ) ;
	}
	else {
		if( !w->catch_pk ) h_tbl[w->routine_3]( w ) ;
		else t_tbl[w->routine_3]( w ) ;
	}
}

/* the computer's, the same */
void pl12_cpu_catch( PLAYER_WORK *w )
{
	pl0c_nage( w ) ;
}

/* over her, the one held thrown back the other way */
static void pl0c_nage00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = ( w->rl_flag + 1 ) & 1 ;
	w->rl_waza = ( w->rl_waza + 1 ) & 1 ;
	pl_char_set( w, 2, 29 ) ;
	catch_hosei1( w ) ;
}

static void pl0c_nage01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->rate_x = -0x10000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x40000 ;
		w->rate_gy = -0x7000 ;
		catch_hosei0( w ) ;
	}
	else catch_hosei1( w ) ;
}

static void pl0c_nage02( PLAYER_WORK *w )
{
	if( w->cg_type != 2 ) pl_char_move( w ) ;
	pl_rate_dir( w ) ;
	if( w->rate_y < 0 && land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
	catch_hosei0( w ) ;
}

static void pl0c_nage03( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	ef_sp_gr_hit_set( w, 88, 0 ) ;
	w->scroll_stop = 0 ;
	quake_set( 0 ) ;
	catch_dm_calc( w, 93 ) ;
	catch_hosei0( w ) ;
	CpSnd_cm_vo_Req( w, 5 ) ;
	CpSnd_cm_vo_Req( w, 52 ) ;
}

static void pl0c_nage04( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type < 0 ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->rate_x = 0x13000 ;
		w->rate_y = 0x80000 ;
		w->rate_gx = 0 ;
		w->rate_gy = -0xb000 ;
		catch_hosei0( w ) ;
		catch_out( w, 199 ) ;
	}
	else catch_hosei0( w ) ;
}

static void pl0c_nage05( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
	pl_rate_dir( w ) ;
	if( w->rate_y < 0 && land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
}

/* thrown down in front of her */
static void pl0c_nage10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 30 ) ;
}

static void pl0c_nage11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		if( w->cg_type < 0 ) catch_hosei1( w ) ;
		else {
			w->routine_3 ++ ;
			w->cg_type = 0 ;
		}
	}
}

static void pl0c_nage12( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		ef_sp_gr_hit_set( w, -64, 0 ) ;
		w->scroll_stop = 0 ;
		quake_set( 0 ) ;
		catch_dm_calc( w, 92 ) ;
		CpSnd_cm_vo_Req( w, 52 ) ;
		CpSnd_cm_vo_Req( w, 5 ) ;
	}
	pl_char_move( w ) ;
	catch_hosei0( w ) ;
}

static void pl0c_nage13( PLAYER_WORK *w )
{
	if( w->cg_type < 0 ){
		w->routine_3 ++ ;
		pl_char_move( w ) ;
		catch_hosei0( w ) ;
		catch_out( w, 85 ) ;
	}
	else {
		pl_char_move( w ) ;
		catch_hosei0( w ) ;
	}
}

/* in the air, turned to face the middle of the screen */
static void pl0c_jnage00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->cpu_flag ){
		if( w->rl_flag ){
			if( w->xyz.x.w.h > scr_work.center_x.w.h ) w->rl_flag = 0 ;
		}
		else if( w->xyz.x.w.h < scr_work.center_x.w.h ) w->rl_flag = 1 ;
	}
	else if( w->rl_sw.now & KEY_BACK ) w->rl_flag ^= 1 ;
	pl_char_set( w, 2, 32 ) ;
	w->timer0 = 12 ;
	w->rate_y = 0 ;
	catch_hosei0( w ) ;
}

static void pl0c_jnage01( PLAYER_WORK *w )
{
	w->timer0 -- ;
	if( w->timer0 <= 0 ) w->routine_3 ++ ;
	catch_hosei0( w ) ;
}

static void pl0c_jnage02( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, 87 ) ;
	}
	pl_char_move( w ) ;
	catch_hosei0( w ) ;
}

static void pl0c_jnage03( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( w->rate_y < 0 && land_pos_ck( w ) == 1 ){
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_to_normal( w ) ;
		return ;
	}
	pl_char_move( w ) ;
}

/* in the air, the other way: carried down to the floor */
static void pl0c_jnage10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag ^= 1 ;
	w->rate_x = w->rate_y = w->rate_gx = 0 ;
	w->rate_gy = -0x4000 ;
	w->timer0 = 12 ;
	pl_char_set( w, 2, 31 ) ;
	catch_hosei1( w ) ;
}

static void pl0c_jnage11( PLAYER_WORK *w )
{
	w->timer0 -- ;
	if( w->timer0 <= 0 ) w->routine_3 ++ ;
	catch_hosei1( w ) ;
}

static void pl0c_jnage12( PLAYER_WORK *w )
{
	if( !w->cg_type ) pl_char_move( w ) ;
	pl_rate_dir( w ) ;
	if( land_pos_ck( w ) == 1 ){
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		if( w->cg_type ){
			w->routine_3 ++ ;
			w->rate_x = 0x20000 ;
			w->rate_y = 0x80000 ;
			w->rate_gx = 0 ;
			w->rate_gy = -0x6000 ;
			w->scroll_stop = 0 ;
			quake_set( 0 ) ;
			ef_sp_gr_hit_set( w, 48, -4 ) ;
			catch_dm_calc( w, 94 ) ;
			CpSnd_cm_vo_Req( w, 52 ) ;
		}
	}
	catch_hosei0( w ) ;
}

static void pl0c_jnage13( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type >= 0 ) catch_hosei0( w ) ;
	else {
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->jump_flag = 1 ;
		catch_out( w, 88 ) ;
	}
}

static void pl0c_jnage14( PLAYER_WORK *w )
{
	if( !w->cg_type ) pl_char_move( w ) ;
	pl_rate_dir( w ) ;
	if( w->rate_y < 0 && land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
}

/* the end of a move: back to normal when the animation ends */
static void pl0c_suki_sit( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else pl_char_move( w ) ;
}
