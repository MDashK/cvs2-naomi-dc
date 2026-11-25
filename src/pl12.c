/* Cammy (character 12): her win poses, entrances, normal attacks, special moves and super combos, each
   a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl12_def.h"

static void pl12_t3_0( PLAYER_WORK *w ) ;
static void pl12_t3_1( PLAYER_WORK *w ) ;
static void pl12_t3_2( PLAYER_WORK *w ) ;
static void pl12_t3_end( PLAYER_WORK *w ) ;
static void pl12_appear_0( PLAYER_WORK *w ) ;
static void pl12_appear_1( PLAYER_WORK *w ) ;
static void pl12_appear26_0( PLAYER_WORK *w ) ;
static void pl12_appear26_1( PLAYER_WORK *w ) ;
static void pl12_appear26_2( PLAYER_WORK *w ) ;
static void pl12_appear26_3( PLAYER_WORK *w ) ;
static void pl12_atck_p0( PLAYER_WORK *w ) ;
static void pl12_atck_k0( PLAYER_WORK *w ) ;
static void pl12_atck_cp0( PLAYER_WORK *w ) ;
static void pl12_atck_ck0( PLAYER_WORK *w ) ;
int pl12_ex_ck( PLAYER_WORK *w ) ;
static int killerbee_ck( PLAYER_WORK *w ) ;
static int strike_ck( PLAYER_WORK *w ) ;
static int hooligan2_ck( PLAYER_WORK *w ) ;
static int smasher_ck( PLAYER_WORK *w ) ;
static int spike_ck( PLAYER_WORK *w ) ;
static int hooligan_ck( PLAYER_WORK *w ) ;
static int revenge_ck( PLAYER_WORK *w ) ;
static int arrow_ck( PLAYER_WORK *w ) ;
static int chouhatsu_ck( PLAYER_WORK *w ) ;
static void pl12_spike( PLAYER_WORK *w ) ;
static void pl12_spike0( PLAYER_WORK *w ) ;
static void pl12_spike1( PLAYER_WORK *w ) ;
static void pl12_spike_hit( PLAYER_WORK *w ) ;
static void pl12_spike2( PLAYER_WORK *w ) ;
static void pl12_spike3( PLAYER_WORK *w ) ;
static void pl12_spike4( PLAYER_WORK *w ) ;
static void pl12_spike5( PLAYER_WORK *w ) ;
static void pl12_revenge( PLAYER_WORK *w ) ;
static void pl12_revenge0( PLAYER_WORK *w ) ;
static void pl12_revenge1( PLAYER_WORK *w ) ;
static void pl12_revenge2( PLAYER_WORK *w ) ;
static void pl12_arrow( PLAYER_WORK *w ) ;
static void pl12_arrow0( PLAYER_WORK *w ) ;
static void pl12_arrow1( PLAYER_WORK *w ) ;
static void pl12_arrow2( PLAYER_WORK *w ) ;
static void pl12_arrow3( PLAYER_WORK *w ) ;
static void pl12_arrow4( PLAYER_WORK *w ) ;
static void pl12_arrow5( PLAYER_WORK *w ) ;
static void pl12_arrow6( PLAYER_WORK *w ) ;
static void pl12_hooligan( PLAYER_WORK *w ) ;
static void pl12_hooligan0( PLAYER_WORK *w ) ;
static void pl12_hooligan1( PLAYER_WORK *w ) ;
static void pl12_hooligan2( PLAYER_WORK *w ) ;
static Sint8 hooligan_high_ck( PLAYER_WORK *w ) ;
static void pl12_hooligan_miss( PLAYER_WORK *w ) ;
static void pl12_hooligan_catch( PLAYER_WORK *w ) ;
static void pl12_hooligan3( PLAYER_WORK *w ) ;
static void pl12_hooligan4( PLAYER_WORK *w ) ;
static void pl12_twister0( PLAYER_WORK *w ) ;
static void pl12_twister1( PLAYER_WORK *w ) ;
static void pl12_twister2( PLAYER_WORK *w ) ;
static void pl12_twister3( PLAYER_WORK *w ) ;
static void pl12_twister4( PLAYER_WORK *w ) ;
static void pl12_hooligan5( PLAYER_WORK *w ) ;
static void pl12_scissors0( PLAYER_WORK *w ) ;
static void pl12_scissors1( PLAYER_WORK *w ) ;
static void pl12_scissors2( PLAYER_WORK *w ) ;
static void pl12_scissors3( PLAYER_WORK *w ) ;
static void pl12_scissors4( PLAYER_WORK *w ) ;
static void pl12_hooligan6( PLAYER_WORK *w ) ;
static void pl12_slide0( PLAYER_WORK *w ) ;
static void pl12_slide1( PLAYER_WORK *w ) ;
static void pl12_slide2( PLAYER_WORK *w ) ;
static void pl12_hooligan7( PLAYER_WORK *w ) ;
static void pl12_kick0( PLAYER_WORK *w ) ;
static void pl12_kick1( PLAYER_WORK *w ) ;
static void pl12_hooligan8( PLAYER_WORK *w ) ;
static void pl12_hstrike0( PLAYER_WORK *w ) ;
static void pl12_hstrike1( PLAYER_WORK *w ) ;
static void pl12_hstrike2( PLAYER_WORK *w ) ;
static void pl12_hstrike3( PLAYER_WORK *w ) ;
static void pl12_chouhatsu( PLAYER_WORK *w ) ;
static void pl12_chouhatsu0( PLAYER_WORK *w ) ;
static void pl12_chouhatsu1( PLAYER_WORK *w ) ;
static void pl12_strike( PLAYER_WORK *w ) ;
static void pl12_strike0( PLAYER_WORK *w ) ;
static void pl12_strike1( PLAYER_WORK *w ) ;
static void pl12_strike2( PLAYER_WORK *w ) ;
static void pl12_strike3( PLAYER_WORK *w ) ;
static void pl12_smasher( PLAYER_WORK *w ) ;
static void pl12_smasher0( PLAYER_WORK *w ) ;
static void pl12_smasher1( PLAYER_WORK *w ) ;
static void pl12_smasher2( PLAYER_WORK *w ) ;
static void pl12_smasher3( PLAYER_WORK *w ) ;
static void pl12_smasher4( PLAYER_WORK *w ) ;
static void pl12_smasher5( PLAYER_WORK *w ) ;
static void pl12_smasher6( PLAYER_WORK *w ) ;
static void pl12_smasher7( PLAYER_WORK *w ) ;
static void pl12_smasher8( PLAYER_WORK *w ) ;
static void pl12_killerbee( PLAYER_WORK *w ) ;
static void pl12_killerbee0( PLAYER_WORK *w ) ;
static void pl12_killerbee1( PLAYER_WORK *w ) ;
static void pl12_killerbee2( PLAYER_WORK *w ) ;
static void pl12_killerbee3( PLAYER_WORK *w ) ;
static void pl12_killerbee4( PLAYER_WORK *w ) ;
static void pl12_killerbee5( PLAYER_WORK *w ) ;
static void pl12_killerbee6( PLAYER_WORK *w ) ;
static void pl12_ex( PLAYER_WORK *w ) ;
static void pl12_ex0( PLAYER_WORK *w ) ;
static void pl12_ex1( PLAYER_WORK *w ) ;
static void pl12_ex_hit( PLAYER_WORK *w ) ;
static void pl12_ex2( PLAYER_WORK *w ) ;
static void pl12_ex3( PLAYER_WORK *w ) ;
static void pl12_ex4( PLAYER_WORK *w ) ;
static void pl12_catch_t0( PLAYER_WORK *w ) ;
static void pl12_catch_t1( PLAYER_WORK *w ) ;
static void pl12_catch_t2( PLAYER_WORK *w ) ;
static void pl12_catch_t3( PLAYER_WORK *w ) ;
static void pl12_catch_t4( PLAYER_WORK *w ) ;
static void pl12_catch_t5( PLAYER_WORK *w ) ;
static void pl12_catch_h0( PLAYER_WORK *w ) ;
static void pl12_catch_h1( PLAYER_WORK *w ) ;
static void pl12_catch_h2( PLAYER_WORK *w ) ;
static void pl12_catch_h3( PLAYER_WORK *w ) ;
static void pl12_jcatch_t0( PLAYER_WORK *w ) ;
static void pl12_jcatch_t1( PLAYER_WORK *w ) ;
static void pl12_jcatch_t2( PLAYER_WORK *w ) ;
static void pl12_jcatch_t3( PLAYER_WORK *w ) ;
static void pl12_jcatch_h0( PLAYER_WORK *w ) ;
static void pl12_jcatch_h1( PLAYER_WORK *w ) ;
static void pl12_jcatch_h2( PLAYER_WORK *w ) ;
static void pl12_jcatch_h3( PLAYER_WORK *w ) ;
static void pl12_jcatch_h4( PLAYER_WORK *w ) ;
static void pl12_nml_end( PLAYER_WORK *w ) ;

/****************************************************************/
/*			Her effects: none of her own						*/
/****************************************************************/
void pl12_ef_set( PLAYER_WORK *w )
{
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl12_t3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl12_t3_0,
		pl12_t3_1,
		pl12_t3_2,
		pl12_t3_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl12_t3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl12_t3_1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by win_no */
static void pl12_t3_2( PLAYER_WORK *w )
{
	static Uint8 tbl[] = { 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3 } ;

	w->routine_3 ++ ;
	pl_char_set( w, 0, tbl[w->win_no] + 44 ) ;
}

static void pl12_t3_end( PLAYER_WORK *w )
{
	pl_act_end( w ) ;
}

/****************************************************************/
/*			The entrances										*/
/****************************************************************/
void pl12_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl12_appear_0,
		pl12_appear_1,
	} ;
	static void ( *tbl26[] )( PLAYER_WORK *w ) = {
		pl12_appear26_0,
		pl12_appear26_1,
		pl12_appear26_2,
		pl12_appear26_3,
	} ;
	PLAYER_WORK *em = w->em_w ;

	if( em->pl_type == PL_VICE ) tbl26[w->routine_3]( w ) ;
	else tbl[w->routine_3]( w ) ;
}

static void pl12_appear_0( PLAYER_WORK *w )
{
	if( w->pl_index == Sys->winner ){
		pl_nml_set( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	shl12_appear_set( w, 0 ) ;
	pl_char_set( w, 0, 36 ) ;
}

/* a word as the frames ask (cg_prm 2) */
static void pl12_appear_1( PLAYER_WORK *w )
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
			if( random() & 1 ) pl_voice_set( w, 0 ) ;
			else pl_voice_set( w, 1 ) ;
		}
	}
}

/* against character 26 */
static void pl12_appear26_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 80 ) ;
}

static void pl12_appear26_1( PLAYER_WORK *w )
{
	if( Sys->move_stop ) return ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		PL12_LW( w )->entry_timer = 180 ;
	}
	pl_char_move( w ) ;
}

static void pl12_appear26_2( PLAYER_WORK *w )
{
	PL12_LW( w )->entry_timer -- ;
	if( PL12_LW( w )->entry_timer <= 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl12_appear26_3( PLAYER_WORK *w )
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
void pl12_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl12_atck_p0,
		pl_atck_wait,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl12_atck_k0,
		pl_atck_wait,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl12_atck_cp0,
		pl_atck_wait,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl12_atck_ck0,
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
static void pl12_atck_p0( PLAYER_WORK *w )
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

/* the kicks, near or far */
static void pl12_atck_k0( PLAYER_WORK *w )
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
	pl_atck_set( w, no ) ;
}

static void pl12_atck_cp0( PLAYER_WORK *w )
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

static void pl12_atck_ck0( PLAYER_WORK *w )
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
void pl12_jatck( PLAYER_WORK *w )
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
void pl12_com_ck( PLAYER_WORK *w )
{
	if( killerbee_ck( w ) ) return ;
	if( smasher_ck( w ) ) return ;
	if( hooligan_ck( w ) ) return ;
	if( spike_ck( w ) ) return ;
	if( revenge_ck( w ) ) return ;
	if( strike_ck( w ) ) return ;
	if( hooligan2_ck( w ) ) return ;
	if( arrow_ck( w ) ) return ;
	if( chouhatsu_ck( w ) ) return ;
	if( pl12_ex_ck( w ) ) return ;
}

int pl12_ex_ck( PLAYER_WORK *w )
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

/* Killer Bee Spin */
static int killerbee_ck( PLAYER_WORK *w )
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

/* Cannon Strike, in the air, high enough */
static int strike_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;
	int y ;

	if( com_214k( w, cw ) == 1 && w->jump_flag ){
		y = 64 ;
		if( w->rate_y < 0 ) y = 88 ;
		if( w->xyz.y.w.h + w->ground_y > y ){
			if( pl_jsp_ok_ck( w ) == 1 ){
				pl_sp_set( w ) ;
				w->pl_sp_kind = 5 ;
				w->atck_flag = 1 ;
				pl_sp_start_k( w, cw ) ;
				return 1 ;
			}
		}
	}
	return 0 ;
}

/* a kick during the Hooligan Combination's leap, high enough: which one, kept for its landing */
static int hooligan2_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[9] ;
	Sint16 y ;

	if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 7 && w->pl_sp_kind == 3 && w->jump_flag ){
		cw->face_flag = 1 ;
		if( w->pl_sw.chg & KEY_KICK ){
			y = 64 ;
			if( w->rate_y < 0 ) y = 56 ;
			if( w->xyz.y.w.h + w->ground_y > y ){
				PL12_LW( w )->strike_flag = 1 ;
				if( w->pl_sw.chg & KEY_HK ) PL12_LW( w )->strike_level = 2 ;
				else if( w->pl_sw.chg & KEY_MK ) PL12_LW( w )->strike_level = 1 ;
				else PL12_LW( w )->strike_level = 0 ;
				com_clear( cw ) ;
			}
		}
	}
	return 0 ;
}

/* Spin Drive Smasher */
static int smasher_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( com_236236k( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Cannon Spike */
static int spike_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( com_623k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Hooligan Combination */
static int hooligan_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( com_1239p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Cannon Revenge */
static int revenge_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( com_63214p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Spiral Arrow */
static int arrow_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( com_236k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the taunt */
static int chouhatsu_ck( PLAYER_WORK *w )
{
	if( com_start( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->rl_flag = w->rl_waza ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			Whether a move can be cancelled						*/
/****************************************************************/
int pl12_cancel_ck( PLAYER_WORK *w )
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
		if( pl_gauge_cancel_ck( w ) == 1 ) return 1 ;
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl12_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl12_spike,
		pl12_revenge,
		pl12_arrow,
		pl12_hooligan,
		pl12_chouhatsu,
		pl12_strike,
		pl12_smasher,
		pl12_killerbee,
		pl12_strike,
		pl12_strike,
		pl12_ex,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/* the computer's, the same */
void pl12_cpu_sp_atck( PLAYER_WORK *w )
{
	pl12_sp_atck( w ) ;
}

/*==============================================================*/
/*			Cannon Spike										*/
/*==============================================================*/
static void pl12_spike( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl12_spike0,
		pl12_spike1,
		pl12_spike2,
		pl12_spike3,
		pl12_spike4,
		pl12_spike5,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl12_spike0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, w->atck_level + 3 ) ;
	pl_atck_gauge_add( w, 4 ) ;
}

/* off the ground */
static void pl12_spike1( PLAYER_WORK *w )
{
	PL12_LOCAL *lw = PL12_LW( w ) ;

	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_se_set( w ) ;
		ef_hop_set( w ) ;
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
static void pl12_spike_hit( PLAYER_WORK *w )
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
static void pl12_spike2( PLAYER_WORK *w )
{
	if( !w->att_hit_ok ){
		pl_move_x_dir( w ) ;
		PL12_LW( w )->move_timer -- ;
		if( PL12_LW( w )->move_timer <= 0 ){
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
	else pl12_spike_hit( w ) ;
}

static void pl12_spike3( PLAYER_WORK *w )
{
	if( w->att_hit_ok ) pl12_spike_hit( w ) ;
	else {
		pl_move_dir( w ) ;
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

static void pl12_spike4( PLAYER_WORK *w )
{
	pl_move_dir( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		w->atck_flag = 0 ;
		pl_char_set( w, 2, 12 ) ;
		w->cg_ctr = w->atck_level + 3 ;
	}
	else pl_char_move( w ) ;
}

static void pl12_spike5( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Cannon Revenge										*/
/*==============================================================*/
static void pl12_revenge( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl12_revenge0,
		pl12_revenge1,
		pl12_revenge2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl12_revenge0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	w->stand_flag = 0 ;
	pl_char_set( w, 2, w->atck_level + 20 ) ;
}

static void pl12_revenge1( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_se_set( w ) ;
		ef_hop_set( w ) ;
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

static void pl12_revenge2( PLAYER_WORK *w )
{
	if( !w->cg_type ) pl_char_move( w ) ;
	pl_move_dir( w ) ;
	if( w->rate_y < 0 && pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_floor_set( w ) ;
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
static void pl12_arrow( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl12_arrow0,
		pl12_arrow1,
		pl12_arrow2,
		pl12_arrow3,
		pl12_arrow4,
		pl12_arrow5,
		pl12_arrow6,
	} ;

	tbl[w->routine_3]( w ) ;
}

/* from the ground or, as the Cannon Drill, the air (drill_flag) */
static void pl12_arrow0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->low_atck_flag = 1 ;
	w->stand_flag = 0 ;
	pl_atck_gauge_add( w, 4 ) ;
	if( w->jump_flag ) pl_char_set( w, 2, w->atck_level + 49 ) ;
	else pl_char_set( w, 2, w->atck_level + 13 ) ;
	PL12_LW( w )->drill_flag = w->jump_flag ;
}

static void pl12_arrow1( PLAYER_WORK *w )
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
		pl_jump_se_set( w ) ;
		ef_follow_set( w, 16 ) ;
		w->rate_x = spd_tbl[w->atck_level][0] ;
		w->rate_y = spd_tbl[w->atck_level][1] ;
		w->rate_gx = spd_tbl[w->atck_level][2] ;
		w->rate_gy = spd_tbl[w->atck_level][3] ;
		PL12_LW( w )->arrow_timer = w->atck_level * 4 + 12 ;
	}
}

/* the drill: from the air, it runs out unless it hits; else down to the ground */
static void pl12_arrow2( PLAYER_WORK *w )
{
	Uint16 h ;

	if( PL12_LW( w )->drill_flag && w->att_hit_ok >= 0 ){
		PL12_LW( w )->arrow_timer -- ;
		if( PL12_LW( w )->arrow_timer <= 0 ){
			w->routine_3 = 6 ;
			w->rate_x = 0x20000 ;
			w->rate_y = 0 ;
			w->rate_gx = 0 ;
			w->rate_gy = -0x6000 ;
			pl_char_set( w, 2, 52 ) ;
			return ;
		}
	}
	pl_move_dir( w ) ;
	h = w->cg_adrs->jphos ;
	if( w->ground_y > w->xyz.y.w.h + h ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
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
static void pl12_arrow3( PLAYER_WORK *w )
{
	pl_move_x_dir( w ) ;
	if( w->rate_x < 0 ){
		w->routine_3 ++ ;
		w->rate_x = w->rate_gx = 0 ;
	}
}

static void pl12_arrow4( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_crouch_set( w ) ;
	else pl_char_move( w ) ;
}

static void pl12_arrow5( PLAYER_WORK *w )
{
	pl_move_dir( w ) ;
	if( w->rate_y < 0 && pl_land_ck( w ) == 1 ){
		w->routine_3 = 3 ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 44 ) ;
	}
	else pl_char_move( w ) ;
}

/* the drill run out: down, then a slide */
static void pl12_arrow6( PLAYER_WORK *w )
{
	pl_move_dir( w ) ;
	if( w->rate_y < 0 && pl_land_ck( w ) == 1 ){
		w->routine_3 = 3 ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		w->rate_gx = -0x4000 ;
		pl_char_set( w, 2, 53 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Hooligan Combination								*/
/*==============================================================*/
static void pl12_hooligan( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl12_hooligan0,
		pl12_hooligan1,
		pl12_hooligan2,
		pl12_hooligan3,
		pl12_hooligan4,
		pl12_hooligan5,
		pl12_hooligan6,
		pl12_hooligan7,
		pl12_hooligan8,
	} ;

	tbl[w->routine_3]( w ) ;
}

/* catch_y: how far above the opponent she can still catch it, by its character */
static void pl12_hooligan0( PLAYER_WORK *w )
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
	pl_atck_gauge_add( w, 4 ) ;
	PL12_LW( w )->catch_y = tbl[em->pl_type] ;
	PL12_LW( w )->hooligan_step = 0 ;
	PL12_LW( w )->strike_flag = 0 ;
	PL12_LW( w )->strike_level = 0 ;
	pl_char_set( w, 2, 23 ) ;
}

/* the leap, by the button's strength */
static void pl12_hooligan1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_hop_set( w ) ;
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

static void pl12_hooligan2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->xyz.y.w.h += 40 ;
		pl_se_set( w, 61 ) ;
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
static void pl12_hooligan_catch( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	int no = 24 ;
	Sint16 dy ;	/* how far above the opponent she is */

	pl_catch_voice_set( w ) ;
	w->routine_3 = 4 ;
	if( em->jump_flag ) goto high ;
	if( !em->stand_flag ){
		dy = w->xyz.y.w.h - em->xyz.y.w.h ;
		if( PL12_LW( w )->catch_y > dy ){
high:
			w->routine_3 = 5 ;
			no = 25 ;
		}
	}
	pl_char_set( w, 2, no ) ;
	pl_catch_em_set( w ) ;
	if( no == 24 ) pl_catch_pos_set( w ) ;
	else pl_catch_move( w ) ;
}

static void pl12_hooligan3( PLAYER_WORK *w )
{
	pl_move_dir( w ) ;
	if( w->rate_y < 0 && pl_land_ck( w ) ){
		w->routine_3 = 6 ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 109 ) ;
		return ;
	}
	if( !hooligan_high_ck( w ) ) pl_char_move( w ) ;
	else {
		if( !w->cpu_flag ){
			if( w->pl_sw.chg & KEY_PUNCH ){
				if( w->rl_sw.now & ( KEY_FORWARD | KEY_BACK ) && pl_jcatch2_ck( w, 89 ) ) pl12_hooligan_catch( w ) ;
				else pl12_hooligan_miss( w ) ;
			}
			else if( !PL12_LW( w )->strike_flag ) pl_char_move( w ) ;
			else w->routine_3 = 8 ;
		}
		else if( !pl_jcatch2_ck( w, 89 ) ) pl_char_move( w ) ;
		else pl12_hooligan_catch( w ) ;
	}
}

/* the Fatal Leg Twister */
static void pl12_hooligan4( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl12_twister0,
		pl12_twister1,
		pl12_twister2,
		pl12_twister3,
		pl12_twister4,
		pl12_nml_end,
	} ;

	tbl[PL12_LW( w )->hooligan_step]( w ) ;
	if( w->cg_type >= 0 ) pl_catch_move( w ) ;
	else pl_catch_pos_set( w ) ;
}

static void pl12_twister0( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type >= 0 ) PL12_LW( w )->hooligan_step ++ ;
}

static void pl12_twister1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		PL12_LW( w )->hooligan_step ++ ;
		w->rate_x = 0x10000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x40000 ;
		w->rate_gy = -0x7000 ;
	}
}

static void pl12_twister2( PLAYER_WORK *w )
{
	static Sint32 pos_tbl[] = { 88, 0 } ;	/* not read */

	if( w->cg_type != 2 ) pl_char_move( w ) ;
	pl_move_dir( w ) ;
	if( w->rate_y < 0 && pl_land_ck( w ) == 1 ){
		PL12_LW( w )->hooligan_step ++ ;
		w->jump_flag = 0 ;
		pl_land_ef_set( w, 88, 0 ) ;
		ef_slam_set( w, 88, 0 ) ;
		pl_floor_set( w ) ;
		pl_catch_hit_set( w, 91 ) ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
		pl_se_set( w, 52 ) ;
		pl_se_set( w->em_w, 5 ) ;
	}
}

static void pl12_twister3( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	PL12_LW( w )->hooligan_step ++ ;
	w->jump_flag = 1 ;
	em->down_flag = 1 ;
	pl_catch_set( w, 96 ) ;
	w->rate_x = 0x13000 ;
	w->rate_gx = 0 ;
	w->rate_y = 0x80000 ;
	w->rate_gy = -0xb000 ;
}

static void pl12_twister4( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
	pl_move_dir( w ) ;
	if( w->rate_y < 0 && pl_land_ck( w ) == 1 ){
		PL12_LW( w )->hooligan_step ++ ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
}

/* the Cross Scissors Pressure */
static void pl12_hooligan5( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl12_scissors0,
		pl12_scissors1,
		pl12_scissors2,
		pl12_scissors3,
		pl12_scissors4,
	} ;

	tbl[PL12_LW( w )->hooligan_step]( w ) ;
}

static void pl12_scissors0( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		PL12_LW( w )->hooligan_step ++ ;
		w->jump_flag = 1 ;
		w->rate_x = 0x40000 ;
		w->rate_gx = -0x800 ;
		w->rate_y = 0x48000 ;
		w->rate_gy = -0x3800 ;
		pl_catch_move( w ) ;
	}
	else {
		pl_char_move( w ) ;
		pl_catch_pos_set( w ) ;
	}
}

static void pl12_scissors1( PLAYER_WORK *w )
{
	if( w->rate_y < 0 && pl_land_ck( w ) ){
		PL12_LW( w )->hooligan_step ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
		pl_catch_move( w ) ;
		ef_slam_set( w, -48, 0 ) ;
	}
	else {
		pl_move_dir( w ) ;
		if( !w->cg_type ) pl_char_move( w ) ;
		pl_catch_move( w ) ;
	}
}

static void pl12_scissors2( PLAYER_WORK *w )
{
	PL12_LW( w )->hooligan_step ++ ;
	w->scroll_stop = 0 ;
	quake_set( 0 ) ;
	pl_land_ef_set( w, -64, -8 ) ;
	w->down_flag = 1 ;
	PL12_LW( w )->move_timer = 16 ;
	pl_catch_hit_set( w, 90 ) ;
	pl_se_set( w, 5 ) ;
	pl_catch_move( w ) ;
	pl_se_set( w, 52 ) ;
}

static void pl12_scissors3( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	PL12_LW( w )->move_timer -- ;
	if( PL12_LW( w )->move_timer <= 0 ){
		PL12_LW( w )->hooligan_step ++ ;
		em->down_flag = 1 ;
		pl_catch_set( w, 97 ) ;
		w->rate_x = -0x20000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x50000 ;
		w->rate_gy = -0x3c00 ;
	}
}

static void pl12_scissors4( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
	pl_move_dir( w ) ;
	if( w->rate_y < 0 && pl_land_ck( w ) == 1 ) pl_crouch_set( w ) ;
	else pl_char_move( w ) ;
}

/* landed with nothing done: the slide to a stop */
static void pl12_hooligan6( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl12_slide0,
		pl12_slide1,
		pl12_slide2,
	} ;

	tbl[PL12_LW( w )->hooligan_step]( w ) ;
}

static void pl12_slide0( PLAYER_WORK *w )
{
	PL12_LW( w )->hooligan_step ++ ;
	w->stand_flag = 1 ;
	w->atck_flag = 1 ;
	w->rate_gx = -0x3800 ;
	w->rate_gy = w->rate_y = 0 ;
}

static void pl12_slide1( PLAYER_WORK *w )
{
	pl_move_x_dir( w ) ;
	if( w->rate_x < 0 ) w->rate_x = w->rate_gx = 0 ;
	if( w->rate_x == 0 ){
		PL12_LW( w )->hooligan_step ++ ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
	else if( !w->cg_type ) pl_char_move( w ) ;
}

static void pl12_slide2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else pl_char_move( w ) ;
}

/* the kick down */
static void pl12_hooligan7( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl12_kick0,
		pl12_kick1,
	} ;

	tbl[PL12_LW( w )->hooligan_step]( w ) ;
}

static void pl12_kick0( PLAYER_WORK *w )
{
	pl_move_dir( w ) ;
	if( pl_land_ck( w ) == 1 ){
		PL12_LW( w )->hooligan_step ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 28 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl12_kick1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else pl_char_move( w ) ;
}

/* the Cannon Strike out of it (strike_flag), by the kick's strength */
static void pl12_hooligan8( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl12_hstrike0,
		pl12_hstrike1,
		pl12_hstrike2,
		pl12_hstrike3,
		pl12_nml_end,
	} ;

	tbl[PL12_LW( w )->hooligan_step]( w ) ;
}

static void pl12_hstrike0( PLAYER_WORK *w )
{
	PL12_LW( w )->hooligan_step ++ ;
	w->jump_flag = 1 ;
	w->att_hit_ok = 0 ;
	w->atck_flag = 1 ;
	pl_atck_gauge_add( w, 4 ) ;
	w->atck_level = PL12_LW( w )->strike_level ;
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

static void pl12_hstrike1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		PL12_LW( w )->hooligan_step ++ ;
		if( !w->rl_flag ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

static void pl12_hstrike2( PLAYER_WORK *w )
{
	if( pl_jump_move( w ) ){
		PL12_LW( w )->hooligan_step = 4 ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 44 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl12_hstrike3( PLAYER_WORK *w )
{
	pl_move_dir( w ) ;
	if( pl_land_y_ck( w, -40 ) == 1 ){
		PL12_LW( w )->hooligan_step = 4 ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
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
		pl12_chouhatsu0,
		pl12_chouhatsu1,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl12_chouhatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->stand_flag = 0 ;
	w->atck_flag = 0 ;
	pl_chouhatsu_set( w ) ;
	pl_char_set( w, 2, 0 ) ;
}

static void pl12_chouhatsu1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Cannon Strike										*/
/*==============================================================*/
static void pl12_strike( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl12_strike0,
		pl12_strike1,
		pl12_strike2,
		pl12_strike3,
		pl12_nml_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl12_strike0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->jump_flag = 1 ;
	pl_atck_gauge_add( w, 4 ) ;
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

static void pl12_strike1( PLAYER_WORK *w )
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

static void pl12_strike2( PLAYER_WORK *w )
{
	if( pl_jump_move( w ) ){
		w->routine_3 = 4 ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 44 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl12_strike3( PLAYER_WORK *w )
{
	pl_move_dir( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 = 4 ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 44 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Spin Drive Smasher									*/
/*==============================================================*/
static void pl12_smasher( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl12_smasher0,
		pl12_smasher1,
		pl12_smasher2,
		pl12_smasher3,
		pl12_smasher4,
		pl12_smasher5,
		pl12_smasher6,
		pl12_smasher7,
		pl12_smasher8,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl12_smasher0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->stand_flag = 0 ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 33 ) ;
}

static void pl12_smasher1( PLAYER_WORK *w )
{
	if( w->cg_type < 0 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 24, 32 ) ;
	}
	pl_char_move( w ) ;
}

/* the Spiral Arrow part, its length by the level (arrow_timer) */
static void pl12_smasher2( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[] = { 0x68000, 0x78000, 0x88000 } ;

	pl_char_move( w ) ;
	if( w->cg_type >= 0 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
		w->jump_flag = 1 ;
		pl_jump_se_set( w ) ;
		ef_hop_set( w ) ;
		w->rate_x = spd_tbl[w->atck_level] ;
		w->rate_gx = -0x1000 ;
		w->rate_y = 0 ;
		w->rate_gy = -0x1800 ;
		switch( w->atck_level ){
		case 0 :
			PL12_LW( w )->arrow_timer = 12 ;
			break ;
		case 1 :
			PL12_LW( w )->arrow_timer = 16 ;
			break ;
		case 2 :
		default :
			PL12_LW( w )->arrow_timer = 20 ;
			break ;
		}
		pl_se_set( w, 36 ) ;
	}
}

static void pl12_smasher3( PLAYER_WORK *w )
{
	pl_move_x_dir( w ) ;
	PL12_LW( w )->arrow_timer -- ;
	if( PL12_LW( w )->arrow_timer == 0 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		pl_land_se_set( w ) ;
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

static void pl12_smasher4( PLAYER_WORK *w )
{
	pl_move_x_dir( w ) ;
	if( w->rate_x < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 37 ) ;
	}
	else pl_char_move( w ) ;
}

/* the Cannon Spike part */
static void pl12_smasher5( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_hop_set( w ) ;
		PL12_LW( w )->move_timer = 5 ;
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

static void pl12_smasher6( PLAYER_WORK *w )
{
	pl_move_x_dir( w ) ;
	if( w->cg_type && w->att_hit_ok ){
		pl12_spike_hit( w ) ;
		return ;
	}
	w->att_hit_ok = 0 ;
	PL12_LW( w )->move_timer -- ;
	if( PL12_LW( w )->move_timer <= 0 ){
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

static void pl12_smasher7( PLAYER_WORK *w )
{
	if( w->cg_type && w->att_hit_ok ){
		pl12_spike_hit( w ) ;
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
	pl_move_dir( w ) ;
	pl_char_move( w ) ;
}

static void pl12_smasher8( PLAYER_WORK *w )
{
	if( !w->cg_type ) pl_char_move( w ) ;
	pl_move_dir( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 74 ) ;
	}
}

/*==============================================================*/
/*			Killer Bee Spin										*/
/*==============================================================*/
static void pl12_killerbee( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl12_killerbee0,
		pl12_killerbee1,
		pl12_killerbee2,
		pl12_killerbee3,
		pl12_killerbee4,
		pl12_killerbee5,
		pl12_killerbee6,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl12_killerbee0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->stand_flag = 1 ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level * 2 + 54 ) ;
}

/* timer0: the hits it has left */
static void pl12_killerbee1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type < 0 ){
		w->routine_3 ++ ;
		w->timer0 = 9 ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 9, 76 ) ;
	}
}

static void pl12_killerbee2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type >= 0 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

static void pl12_killerbee3( PLAYER_WORK *w )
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
static void pl12_killerbee4( PLAYER_WORK *w )
{
	if( w->orig_combo_timer && w->atck_level == 0 && w->att_hit_ok ){
		w->att_hit_ok = 0 ;
		if( -- w->timer0 == 0 ) w->hit_end_flag = 1 ;
	}
	pl_move_y( w ) ;
	if( w->rate_y >= 0 ){
		if( w->cpu_flag ){
			if( random() & 1 ) w->cg_ctr = 1 ;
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

static void pl12_killerbee5( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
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

static void pl12_killerbee6( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		w->atck_flag = 0 ;
		pl_char_set( w, 2, w->atck_level + 99 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Her EX move: a Cannon Spike							*/
/*==============================================================*/
static void pl12_ex( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl12_ex0,
		pl12_ex1,
		pl12_ex2,
		pl12_ex3,
		pl12_ex4,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl12_ex0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 102 ) ;
}

static void pl12_ex1( PLAYER_WORK *w )
{
	PL12_LOCAL *lw = PL12_LW( w ) ;

	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_se_set( w ) ;
		ef_hop_set( w ) ;
		lw->move_timer = 7 ;
		w->rate_x = 0x50000 ;
		w->rate_gx = -0x3000 ;
	}
	pl_char_move( w ) ;
}

static void pl12_ex_hit( PLAYER_WORK *w )
{
	w->bound_flag = 1 ;
	w->routine_3 = 4 ;
	w->rate_x = -0x18000 ;
	w->rate_gx = 0 ;
	w->rate_y = 0xa0000 ;
	w->rate_gy = -0x8000 ;
	pl_char_set( w, 2, 104 ) ;
}

static void pl12_ex2( PLAYER_WORK *w )
{
	if( !w->att_hit_ok ){
		pl_move_x_dir( w ) ;
		PL12_LW( w )->move_timer -- ;
		if( PL12_LW( w )->move_timer <= 0 ){
			w->routine_3 ++ ;
			w->rate_y = 0x60000 ;
			w->rate_gy = -0x6000 ;
		}
		pl_char_move( w ) ;
	}
	else pl12_ex_hit( w ) ;
}

static void pl12_ex3( PLAYER_WORK *w )
{
	if( w->att_hit_ok ) pl12_ex_hit( w ) ;
	else {
		pl_move_dir( w ) ;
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

static void pl12_ex4( PLAYER_WORK *w )
{
	pl_move_dir( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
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
void pl12_catch( PLAYER_WORK *w )
{
	static void ( *t_tbl[] )( PLAYER_WORK *w ) = {
		pl12_catch_t0,
		pl12_catch_t1,
		pl12_catch_t2,
		pl12_catch_t3,
		pl12_catch_t4,
		pl12_catch_t5,
		pl_sp_end,
	} ;
	static void ( *h_tbl[] )( PLAYER_WORK *w ) = {
		pl12_catch_h0,
		pl12_catch_h1,
		pl12_catch_h2,
		pl12_catch_h3,
		pl_sp_end,
	} ;
	static void ( *jt_tbl[] )( PLAYER_WORK *w ) = {
		pl12_jcatch_t0,
		pl12_jcatch_t1,
		pl12_jcatch_t2,
		pl12_jcatch_t3,
	} ;
	static void ( *jh_tbl[] )( PLAYER_WORK *w ) = {
		pl12_jcatch_h0,
		pl12_jcatch_h1,
		pl12_jcatch_h2,
		pl12_jcatch_h3,
		pl12_jcatch_h4,
		pl12_nml_end,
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
	pl12_catch( w ) ;
}

/* over her, the one held thrown back the other way */
static void pl12_catch_t0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = ( w->rl_flag + 1 ) & 1 ;
	w->rl_waza = ( w->rl_waza + 1 ) & 1 ;
	pl_char_set( w, 2, 29 ) ;
	pl_catch_pos_set( w ) ;
}

static void pl12_catch_t1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->rate_x = -0x10000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x40000 ;
		w->rate_gy = -0x7000 ;
		pl_catch_move( w ) ;
	}
	else pl_catch_pos_set( w ) ;
}

static void pl12_catch_t2( PLAYER_WORK *w )
{
	if( w->cg_type != 2 ) pl_char_move( w ) ;
	pl_move_dir( w ) ;
	if( w->rate_y < 0 && pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
	pl_catch_move( w ) ;
}

static void pl12_catch_t3( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	ef_slam_set( w, 88, 0 ) ;
	w->scroll_stop = 0 ;
	quake_set( 0 ) ;
	pl_catch_hit_set( w, 93 ) ;
	pl_catch_move( w ) ;
	pl_se_set( w, 5 ) ;
	pl_se_set( w, 52 ) ;
}

static void pl12_catch_t4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type < 0 ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->rate_x = 0x13000 ;
		w->rate_y = 0x80000 ;
		w->rate_gx = 0 ;
		w->rate_gy = -0xb000 ;
		pl_catch_move( w ) ;
		pl_catch_set( w, 199 ) ;
	}
	else pl_catch_move( w ) ;
}

static void pl12_catch_t5( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
	pl_move_dir( w ) ;
	if( w->rate_y < 0 && pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
}

/* thrown down in front of her */
static void pl12_catch_h0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 30 ) ;
}

static void pl12_catch_h1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		if( w->cg_type < 0 ) pl_catch_pos_set( w ) ;
		else {
			w->routine_3 ++ ;
			w->cg_type = 0 ;
		}
	}
}

static void pl12_catch_h2( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		ef_slam_set( w, -64, 0 ) ;
		w->scroll_stop = 0 ;
		quake_set( 0 ) ;
		pl_catch_hit_set( w, 92 ) ;
		pl_se_set( w, 52 ) ;
		pl_se_set( w, 5 ) ;
	}
	pl_char_move( w ) ;
	pl_catch_move( w ) ;
}

static void pl12_catch_h3( PLAYER_WORK *w )
{
	if( w->cg_type < 0 ){
		w->routine_3 ++ ;
		pl_char_move( w ) ;
		pl_catch_move( w ) ;
		pl_catch_set( w, 85 ) ;
	}
	else {
		pl_char_move( w ) ;
		pl_catch_move( w ) ;
	}
}

/* in the air, turned to face the middle of the screen */
static void pl12_jcatch_t0( PLAYER_WORK *w )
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
	pl_catch_move( w ) ;
}

static void pl12_jcatch_t1( PLAYER_WORK *w )
{
	w->timer0 -- ;
	if( w->timer0 <= 0 ) w->routine_3 ++ ;
	pl_catch_move( w ) ;
}

static void pl12_jcatch_t2( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		pl_catch_set( w, 87 ) ;
	}
	pl_char_move( w ) ;
	pl_catch_move( w ) ;
}

static void pl12_jcatch_t3( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	if( w->rate_y < 0 && pl_land_ck( w ) == 1 ){
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_nml_set( w ) ;
		return ;
	}
	pl_char_move( w ) ;
}

/* in the air, the other way: carried down to the floor */
static void pl12_jcatch_h0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag ^= 1 ;
	w->rate_x = w->rate_y = w->rate_gx = 0 ;
	w->rate_gy = -0x4000 ;
	w->timer0 = 12 ;
	pl_char_set( w, 2, 31 ) ;
	pl_catch_pos_set( w ) ;
}

static void pl12_jcatch_h1( PLAYER_WORK *w )
{
	w->timer0 -- ;
	if( w->timer0 <= 0 ) w->routine_3 ++ ;
	pl_catch_pos_set( w ) ;
}

static void pl12_jcatch_h2( PLAYER_WORK *w )
{
	if( !w->cg_type ) pl_char_move( w ) ;
	pl_move_dir( w ) ;
	if( pl_land_ck( w ) == 1 ){
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		if( w->cg_type ){
			w->routine_3 ++ ;
			w->rate_x = 0x20000 ;
			w->rate_y = 0x80000 ;
			w->rate_gx = 0 ;
			w->rate_gy = -0x6000 ;
			w->scroll_stop = 0 ;
			quake_set( 0 ) ;
			ef_slam_set( w, 48, -4 ) ;
			pl_catch_hit_set( w, 94 ) ;
			pl_se_set( w, 52 ) ;
		}
	}
	pl_catch_move( w ) ;
}

static void pl12_jcatch_h3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type >= 0 ) pl_catch_move( w ) ;
	else {
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->jump_flag = 1 ;
		pl_catch_set( w, 88 ) ;
	}
}

static void pl12_jcatch_h4( PLAYER_WORK *w )
{
	if( !w->cg_type ) pl_char_move( w ) ;
	pl_move_dir( w ) ;
	if( w->rate_y < 0 && pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
}

/* the end of a move: back to normal when the animation ends */
static void pl12_nml_end( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else pl_char_move( w ) ;
}
