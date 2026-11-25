/* Rock Howard (character 41): his win poses, entrances, normal attacks, special moves, super combos and
   throws, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl41_def.h"

static void pl41_t3_0( PLAYER_WORK *w ) ;
static void pl41_t3_1( PLAYER_WORK *w ) ;
static void pl41_t3_2( PLAYER_WORK *w ) ;
static void pl41_t3_3( PLAYER_WORK *w ) ;
static void pl41_win0( PLAYER_WORK *w ) ;
static void pl41_win1( PLAYER_WORK *w ) ;
static void pl41_win2( PLAYER_WORK *w ) ;
static void pl41_win3( PLAYER_WORK *w ) ;
static void pl41_appear_0( PLAYER_WORK *w ) ;
static void pl41_appear_1( PLAYER_WORK *w ) ;
static void pl41_appear_2( PLAYER_WORK *w ) ;
static void pl41_appear22_0( PLAYER_WORK *w ) ;
static void pl41_appear22_1( PLAYER_WORK *w ) ;
static void pl41_appear22_2( PLAYER_WORK *w ) ;
static void pl41_appear22_3( PLAYER_WORK *w ) ;
static void pl41_atck_p0( PLAYER_WORK *w ) ;
static void pl41_atck_p1( PLAYER_WORK *w ) ;
static void pl41_atck_k0( PLAYER_WORK *w ) ;
static void pl41_atck_k1( PLAYER_WORK *w ) ;
static void pl41_atck_k2( PLAYER_WORK *w ) ;
static void pl41_atck_cp0( PLAYER_WORK *w ) ;
static void pl41_atck_cp1( PLAYER_WORK *w ) ;
static void pl41_atck_cp2( PLAYER_WORK *w ) ;
static void pl41_atck_ck0( PLAYER_WORK *w ) ;
static void pl41_atck_ck1( PLAYER_WORK *w ) ;
static int shine_ck( PLAYER_WORK *w ) ;
static int storm_ck( PLAYER_WORK *w ) ;
static int deadly_ck( PLAYER_WORK *w ) ;
static int deadly_end_ck( PLAYER_WORK *w ) ;
static int lk_ck( PLAYER_WORK *w ) ;
static int hp_ck( PLAYER_WORK *w ) ;
static int run_ck( PLAYER_WORK *w ) ;
static int reppu_ck( PLAYER_WORK *w ) ;
static int rising_ck( PLAYER_WORK *w ) ;
static int edge_ck( PLAYER_WORK *w ) ;
static int shinkuu_ck( PLAYER_WORK *w ) ;
static int counter_ck( PLAYER_WORK *w ) ;
static int chouhatsu_ck( PLAYER_WORK *w ) ;
int pl41_ex_ck( PLAYER_WORK *w ) ;
static void pl41_reppu( PLAYER_WORK *w ) ;
static void pl41_reppu0( PLAYER_WORK *w ) ;
static void pl41_reppu1( PLAYER_WORK *w ) ;
static void pl41_rising( PLAYER_WORK *w ) ;
static void pl41_rising0( PLAYER_WORK *w ) ;
static void pl41_rising1( PLAYER_WORK *w ) ;
static void pl41_rising2( PLAYER_WORK *w ) ;
static void pl41_rising3( PLAYER_WORK *w ) ;
static void pl41_edge( PLAYER_WORK *w ) ;
static void pl41_edge0( PLAYER_WORK *w ) ;
static void pl41_edge1( PLAYER_WORK *w ) ;
static void pl41_edge2( PLAYER_WORK *w ) ;
static void pl41_edge3( PLAYER_WORK *w ) ;
static void pl41_edge5( PLAYER_WORK *w ) ;
static void pl41_run( PLAYER_WORK *w ) ;
static void pl41_run0( PLAYER_WORK *w ) ;
static void pl41_run1( PLAYER_WORK *w ) ;
static void pl41_run2( PLAYER_WORK *w ) ;
static void pl41_run3( PLAYER_WORK *w ) ;
static void pl41_run4( PLAYER_WORK *w ) ;
static void pl41_shinkuu( PLAYER_WORK *w ) ;
static void pl41_shinkuu0( PLAYER_WORK *w ) ;
static void pl41_shinkuu1( PLAYER_WORK *w ) ;
static void pl41_shinkuu3( PLAYER_WORK *w ) ;
static void pl41_shinkuu4( PLAYER_WORK *w ) ;
static void pl41_shinkuu5( PLAYER_WORK *w ) ;
static void pl41_shinkuu6( PLAYER_WORK *w ) ;
static void pl41_shinkuu7( PLAYER_WORK *w ) ;
static int pp_ck( PLAYER_WORK *w ) ;
static int pp_hold_ck( PLAYER_WORK *w ) ;
static void pl41_counter( PLAYER_WORK *w ) ;
static void pl41_counter0( PLAYER_WORK *w ) ;
static void pl41_counter1( PLAYER_WORK *w ) ;
static void pl41_counter3( PLAYER_WORK *w ) ;
static void pl41_counter4( PLAYER_WORK *w ) ;
static void pl41_counter5( PLAYER_WORK *w ) ;
static void pl41_shine( PLAYER_WORK *w ) ;
static void pl41_shine0( PLAYER_WORK *w ) ;
static void pl41_shine1( PLAYER_WORK *w ) ;
static void pl41_shine2( PLAYER_WORK *w ) ;
static void pl41_shine3( PLAYER_WORK *w ) ;
static void pl41_shine4( PLAYER_WORK *w ) ;
static void pl41_shine5( PLAYER_WORK *w ) ;
static void hold_ck( PLAYER_WORK *w ) ;
static void pl41_storm( PLAYER_WORK *w ) ;
static void pl41_storm0( PLAYER_WORK *w ) ;
static void pl41_storm1( PLAYER_WORK *w ) ;
static void pl41_storm2( PLAYER_WORK *w ) ;
static void pl41_storm3( PLAYER_WORK *w ) ;
static void pl41_storm4( PLAYER_WORK *w ) ;
static void pl41_storm5( PLAYER_WORK *w ) ;
static void pl41_storm7( PLAYER_WORK *w ) ;
static void pl41_storm8( PLAYER_WORK *w ) ;
static void pl41_storm9( PLAYER_WORK *w ) ;
static void pl41_deadly( PLAYER_WORK *w ) ;
static void pl41_deadly0( PLAYER_WORK *w ) ;
static void pl41_deadly1( PLAYER_WORK *w ) ;
static void pl41_deadly2( PLAYER_WORK *w ) ;
static void pl41_deadly3( PLAYER_WORK *w ) ;
static void pl41_deadly4( PLAYER_WORK *w ) ;
static void pl41_deadly5( PLAYER_WORK *w ) ;
static void pl41_deadly_end( PLAYER_WORK *w ) ;
static void pl41_deadly_end0( PLAYER_WORK *w ) ;
static void pl41_deadly_end1( PLAYER_WORK *w ) ;
static void pl41_chouhatsu( PLAYER_WORK *w ) ;
static void pl41_chouhatsu0( PLAYER_WORK *w ) ;
static void pl41_ex( PLAYER_WORK *w ) ;
static void pl41_ex0( PLAYER_WORK *w ) ;
static void pl41_ex1( PLAYER_WORK *w ) ;
static void pl41_ex2( PLAYER_WORK *w ) ;
static void pl41_ex3( PLAYER_WORK *w ) ;
static void pl41_catch0( PLAYER_WORK *w ) ;
static void pl41_catch1( PLAYER_WORK *w ) ;
static void pl41_catch2( PLAYER_WORK *w ) ;
static void pl41_sp_end( PLAYER_WORK *w ) ;

/****************************************************************/
/*			His effects											*/
/****************************************************************/
void pl41_ef_set( PLAYER_WORK *w )
{
	PL41_LOCAL *lw = PL41_LW( w ) ;

	lw->win_sp_kind = 0 ;
	shl41_ef_init( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl41_t3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl41_t3_0,
		pl41_t3_1,
		pl41_t3_2,
		pl41_t3_3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl41_t3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl41_t3_1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by the super combo that won the round */
static void pl41_t3_2( PLAYER_WORK *w )
{
	PL41_LOCAL *lw = PL41_LW( w ) ;
	int no ;

	if( !Sys->round_no && !Sys->final_round ){
		w->type = 0 ;
		w->timer0 = 3 ;
		w->timer1 = 60 ;
		no = 44 ;
	}
	else {
		switch( lw->win_sp_kind ){
		case 7 :
			w->type = 2 ;
			no = 46 ;
			break ;
		case 6 :
		case 8 :
		case 9 :
			w->type = 3 ;
			no = 47 ;
			break ;
		default :
			w->type = 1 ;
			w->timer1 = 60 ;
			no = 45 ;
			break ;
		}
	}
	w->routine_3 ++ ;
	lw->win_step = 0 ;
	lw->win_sp_kind = 0 ;
	pl_char_set( w, 0, no ) ;
}

static void pl41_t3_3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl41_win0,
		pl41_win1,
		pl41_win2,
		pl41_win3,
	} ;

	tbl[w->type]( w ) ;
}

static void pl41_win0( PLAYER_WORK *w )
{
	PL41_LOCAL *lw = PL41_LW( w ) ;

	if( w->timer1 ) w->timer1 -- ;
	if( lw->win_step == 0 ){
		pl_char_move( w ) ;
		if( w->cg_type == 1 ){
			if( -- w->timer0 == 0 ){
				lw->win_step ++ ;
				pl_char_set( w, 0, 83 ) ;
			}
			w->cg_type = 0 ;
		}
	}
	else if( w->timer1 == 0 ) pl_act_end( w ) ;
	else pl_char_move( w ) ;
}

static void pl41_win1( PLAYER_WORK *w )
{
	PL41_LOCAL *lw = PL41_LW( w ) ;

	switch( lw->win_step ){
	case 0 :
		pl_char_move( w ) ;
		if( w->cg_type == 1 ){
			lw->win_step ++ ;
			w->cg_type = 0 ;
			w->timer1 = 42 ;
		}
		break ;
	case 1 :
		if( w->timer1 <= 0 ) pl_act_end( w ) ;
		else {
			w->timer1 -- ;
			pl_char_move( w ) ;
		}
		break ;
	}
}

/* the Raging Storm's pose waits for its effect */
static void pl41_win2( PLAYER_WORK *w )
{
	PL41_LOCAL *lw = PL41_LW( w ) ;

	pl_char_move( w ) ;
	if( !lw->win_step ){
		if( w->cg_type == 1 ){
			w->timer0 = 180 ;
			lw->win_step ++ ;
			lw->win_ef_end_flag = 0 ;
			shl41_ef_set( w, 2, 0 ) ;
		}
	}
	else if( lw->win_ef_end_flag || -- w->timer0 <= 0 ) pl_win_end( w ) ;
}

static void pl41_win3( PLAYER_WORK *w )
{
	PL41_LOCAL *lw = PL41_LW( w ) ;

	pl_char_move( w ) ;
	switch( lw->win_step ){
	case 0 :
		if( w->cg_type == 1 ){
			lw->win_step ++ ;
			w->timer0 = 48 ;
			shl41_ef_set( w, 3, 0 ) ;
		}
		break ;
	case 1 :
		if( -- w->timer0 == 0 ){
			lw->win_step ++ ;
			pl_char_set( w, 0, 84 ) ;
		}
		break ;
	case 2 :
		if( w->cg_type == 1 ){
			lw->win_step ++ ;
			w->timer0 = 144 ;
		}
		break ;
	case 3 :
		if( w->timer0 == 0 ){
			if( w->cg_end_flag < 0 ) pl_win_end( w ) ;
		}
		else w->timer0 -- ;
		break ;
	}
}

/****************************************************************/
/*			The entrance, his own against Geese					*/
/****************************************************************/
void pl41_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl41_appear_0,
		pl41_appear_1,
		pl41_appear_2,
	} ;
	static void ( *tbl22[] )( PLAYER_WORK *w ) = {
		pl41_appear22_0,
		pl41_appear22_1,
		pl41_appear22_2,
		pl41_appear22_3,
	} ;
	PLAYER_WORK *em = w->em_w ;

	if( em->pl_type == PL_GEESE ) tbl22[w->routine_3]( w ) ;
	else tbl[w->routine_3]( w ) ;
}

static void pl41_appear_0( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->pl_index == Sys->winner && em->pl_type != PL_TERRY ){
		pl_nml_set( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	pl_char_set( w, 0, 36 ) ;
}

/* his cry, another against Terry */
static void pl41_appear_1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( Sys->move_stop ) return ;
	w->routine_3 ++ ;
	if( em->pl_type == PL_TERRY ) pl_voice_set( w, 1 ) ;
	else pl_voice_set( w, 0 ) ;
	pl_char_move( w ) ;
}

static void pl41_appear_2( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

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
		if( w->cg_type == 1 ){
			w->cg_type = 0 ;
			if( em->pl_type == PL_TERRY ) pl_voice_set( w, 2 ) ;
			else pl_sound_set( w, 48 ) ;
		}
	}
}

static void pl41_appear22_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 81 ) ;
}

static void pl41_appear22_1( PLAYER_WORK *w )
{
	if( !Sys->move_stop ){
		w->routine_3 ++ ;
		w->timer0 = 194 ;
		pl_voice_set( w, 3 ) ;
	}
}

static void pl41_appear22_2( PLAYER_WORK *w )
{
	if( w->timer0 ) w->timer0 -- ;
	if( w->cg_type == 1 && w->timer0 == 0 ){
		w->routine_3 ++ ;
		w->timer0 = 42 ;
		pl_sound_set( w, 9 ) ;
		pl_char_set( w, 0, 82 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl41_appear22_3( PLAYER_WORK *w )
{
	if( w->timer0 ) w->timer0 -- ;
	if( w->cg_end_flag < 0 && w->timer0 == 0 ){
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
void pl41_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl41_atck_p0,
		pl41_atck_p1,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl41_atck_k0,
		pl41_atck_k1,
		pl41_atck_k2,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl41_atck_cp0,
		pl41_atck_cp1,
		pl41_atck_cp2,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl41_atck_ck0,
		pl41_atck_ck1,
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

/* the punches, near and far */
static void pl41_atck_p0( PLAYER_WORK *w )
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

static void pl41_atck_p1( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
}

/* the kicks, near and far; forward and the medium one steps in */
static void pl41_atck_k0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_dist < 48 ) no = 6 ;
		else no = 7 ;
		break ;
	case 1 :
		if( w->atck_sw & KEY_FORWARD ){
			w->routine_3 = 2 ;
			no = 30 ;
			w->rate_x = 0x10000 ;
			w->rate_gx = 0 ;
			pl_move_x_dir( w ) ;
		}
		else if( w->em_dist < 48 ) no = 8 ;
		else no = 9 ;
		break ;
	case 2 :
		if( w->em_dist < 52 ) no = 10 ;
		else no = 11 ;
		break ;
	}
	pl_atck_set( w, no ) ;
}

static void pl41_atck_k1( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
}

static void pl41_atck_k2( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
	if( w->cg_type == 1 ) pl_move_x_dir( w ) ;
}

/* the crouching punches; the heavy one slides */
static void pl41_atck_cp0( PLAYER_WORK *w )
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
		w->routine_3 = 2 ;
		w->rate_x = 0xc0000 ;
		w->rate_gx = -0x3c000 ;
		pl_atck_set( w, 14 ) ;
		break ;
	}
}

static void pl41_atck_cp1( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
}

static void pl41_atck_cp2( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
	if( w->cg_type == 1 ){
		if( w->rate_x < 0 ){
			w->rate_x = 0 ;
			w->rate_gx = 0 ;
		}
		pl_move_x_dir( w ) ;
	}
}

static void pl41_atck_ck0( PLAYER_WORK *w )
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

static void pl41_atck_ck1( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
}

/****************************************************************/
/*			The jumping attacks									*/
/****************************************************************/
void pl41_jatck( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	if( !w->dir ){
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
/*			The commands, the strongest first					*/
/****************************************************************/
void pl41_com_ck( PLAYER_WORK *w )
{
	if( shine_ck( w ) ) return ;
	if( storm_ck( w ) ) return ;
	if( deadly_ck( w ) ) return ;
	if( deadly_end_ck( w ) ) return ;
	if( shinkuu_ck( w ) ) return ;
	if( rising_ck( w ) ) return ;
	if( run_ck( w ) ) return ;
	if( reppu_ck( w ) ) return ;
	if( edge_ck( w ) ) return ;
	if( counter_ck( w ) ) return ;
	if( chouhatsu_ck( w ) ) return ;
	if( pl41_ex_ck( w ) ) return ;
}

/* 236236p */
static int shine_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( com_236236p( w, cw ) != 1 || w->shot_out_cnt ) return 0 ;
	if( pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 236236k */
static int storm_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;

	if( com_236236k2( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 632146 with the light kick, level 3 */
static int deadly_ck( PLAYER_WORK *w )
{
	if( com_632146k( w, &w->com_w[8] ) == 1 && pl_gauge3_ck( w ) == 1 && lk_ck( w ) && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 2 ;
		pl_sa3_start( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Deadly Rave's buttons, one for each blow, and its end */
static Uint16 rave_tbl[10] = {
	0x100, 0x100, 0x10, 0x10, 0x200, 0x20, 0x400, 0x40, 0, 0,
} ;

/* while the Deadly Rave hits: its next button, or once they are done, its end (214 with the heavy punch) */
static int deadly_end_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[9] ;
	PL41_LOCAL *lw = PL41_LW( w ) ;

	if( w->routine_0 == PL_FIGHT && w->routine_1 == 0 && w->routine_2 == 8 ){
		switch( w->pl_sp_kind ){
		case 8 :
			if( w->cg_prm ){
				if( rave_tbl[lw->rave_cnt] ){
					if( w->pl_sw.on == rave_tbl[lw->rave_cnt] ){
						lw->rave_next_flag = 1 ;
						return 1 ;
					}
				}
				else if( com_214p( w, cw ) == 1 ){
					if( hp_ck( w ) ){
						pl_sa_set( w ) ;
						w->pl_sp_kind = 9 ;
						w->rl_flag = w->rl_waza ;
						w->atck_flag = 1 ;
						w->atck_level = 2 ;
						return 1 ;
					}
				}
			}
			break ;
		}
	}
	return 0 ;
}

/* the light kick just pressed */
static int lk_ck( PLAYER_WORK *w )
{
	if( w->pl_sw.chg & KEY_LK ) return 1 ;
	return 0 ;
}

/* the heavy punch just pressed */
static int hp_ck( PLAYER_WORK *w )
{
	return ( w->pl_sw.chg & KEY_HP ) ? 1 : 0 ;
}

/* 214k */
static int run_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( com_214k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 236p */
static int reppu_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( com_236p( w, cw ) != 1 || w->shot_out_cnt ) return 0 ;
	if( pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* down held, then up with a punch */
static int rising_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( com_tame28p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 214p */
static int edge_ck( PLAYER_WORK *w )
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

/* the stick turned round with a punch; also out of the heavy Rage Run's last steps */
static int shinkuu_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( com_360p( w, cw ) == 1 && ( pl_sp_ok_ck( w ) == 1
	 || w->routine_1 == 0 && w->routine_2 == 7 && w->pl_sp_kind == 3 && w->atck_level == 2 && w->cg_type >= 4 ) ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 236k */
static int counter_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( com_236k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 0 ;
		pl_sp_start_k( w, cw ) ;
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

int pl41_ex_ck( PLAYER_WORK *w )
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

/* whether a move can be cut short by another */
int pl41_cancel_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 10 :
	case 5 :
	case 4 :
		w->atck_flag = 0 ;
	case 3 :
	case 1 :
	case 2 :
		return 1 ;
		break ;
	case 0 :
		if( !w->shot_out_cnt ) return 1 ;
		else break ;
	case 6 :
		if( !w->shot_out_cnt ) return pl_gauge_cancel_ck( w ) ;
		else break ;
	case 7 :
		return pl_gauge_cancel_ck( w ) ;
		break ;
	case 8 :
		if( w->shot_out_cnt == 0 ) return pl_gauge3_cancel_ck( w ) ;
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves and super combos					*/
/****************************************************************/
void pl41_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl41_reppu,
		pl41_rising,
		pl41_edge,
		pl41_run,
		pl41_shinkuu,
		pl41_counter,
		pl41_shine,
		pl41_storm,
		pl41_deadly,
		pl41_deadly_end,
		pl41_chouhatsu,
		pl41_ex,
	} ;
	PL41_LOCAL *lw = PL41_LW( w ) ;
	PLAYER_WORK *em = w->em_w ;

	tbl[w->pl_sp_kind]( w ) ;
	if( ( w->pl_sp_kind == 6 || w->pl_sp_kind == 7 || w->pl_sp_kind == 8 || w->pl_sp_kind == 9 ) && em->vitality < 0 ){
		lw->win_sp_kind = w->pl_sp_kind ;
	}
}

/*==============================================================*/
/*			Reppuken											*/
/*==============================================================*/
static void pl41_reppu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl41_reppu0,
		pl41_reppu1,
		pl41_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl41_reppu0( PLAYER_WORK *w )
{
	PL41_LOCAL *lw = PL41_LW( w ) ;

	w->routine_3 ++ ;
	lw->reppu_flag = 0 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 3 ) ;
}

static void pl41_reppu1( PLAYER_WORK *w )
{
	PL41_LOCAL *lw = PL41_LW( w ) ;

	pl_char_move( w ) ;
	switch( w->cg_type ){
	case 1 :
		shl41_shot_set( w, 0, 0 ) ;
		lw->reppu_flag = 1 ;
		break ;
	case 2 :
		shl41_shot_set( w, 1, 0 ) ;
		break ;
	case 4 :
		w->routine_3 ++ ;
	}
	w->cg_type = 0 ;
}

/*==============================================================*/
/*			Rising Tackle										*/
/*==============================================================*/
static void pl41_rising( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl41_rising0,
		pl41_rising1,
		pl41_rising2,
		pl41_rising3,
		pl41_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl41_rising0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x10000 ;
		w->rate_y = 0x50000 ;
		break ;
	case 1 :
		w->rate_x = 0x18000 ;
		w->rate_y = 0x70000 ;
		break ;
	case 2 :
		w->rate_x = 0x1c000 ;
		w->rate_y = 0x90000 ;
		break ;
	}
	w->rate_gx = 0 ;
	w->rate_gy = -0x6000 ;
	pl_spd_dir_set( w ) ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 6 ) ;
}

static void pl41_rising1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm != 0 ){
		if( w->rl_flag == 0 ) w->xyz.x.w.h -= w->cg_prm ;
		else w->xyz.x.w.h += w->cg_prm ;
		w->cg_prm = 0 ;
	}
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
	}
}

static void pl41_rising2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move( w ) ;
	if( w->rate_y <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 9 ) ;
	}
}

static void pl41_rising3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->atck_flag = 0 ;
		pl_char_set( w, 2, w->atck_level + 12 ) ;
	}
}

/*==============================================================*/
/*			Hard Edge											*/
/*==============================================================*/
static void pl41_edge( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl41_edge0,
		pl41_edge1,
		pl41_edge2,
		pl41_edge3,
		pl41_sp_end,
		pl41_edge5,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl41_edge0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0xa0000 ;
		w->rate_y = 0x5000 ;
		break ;
	case 1 :
		w->rate_x = 0xb0000 ;
		w->rate_y = 0x7000 ;
		break ;
	case 2 :
		w->rate_x = 0xc0000 ;
		w->rate_y = 0xa000 ;
		break ;
	}
	w->rate_gx = -0x400 ;
	w->rate_gy = -0x1000 ;
	pl_spd_dir_set( w ) ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 15 ) ;
}

/* the dash starts, his shadows behind */
static void pl41_edge1( PLAYER_WORK *w )
{
	PL41_LOCAL *lw = PL41_LW( w ) ;

	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		shl41_ef_set( w, 4, 0 ) ;
	}
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_se_set( w, 84 ) ;
		pl_se_set( w, 48 ) ;
		shl41_ef_set( w, 5, 0 ) ;
		lw->shadow_timer = 1 ;
		lw->shadow_cnt = 3 ;
	}
}

/* the dash, till it lands; the heavy one goes on once it hits */
static void pl41_edge2( PLAYER_WORK *w )
{
	PL41_LOCAL *lw = PL41_LW( w ) ;

	pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( w->att_hit_ok && w->atck_level == 2 ){
		w->routine_3 = 5 ;
		w->rate_gx = w->rl_flag ? -0x10000 : 0x10000 ;
		pl_char_set( w, 2, 21 ) ;
		return ;
	}
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->atck_flag = 0 ;
		w->rate_gx = w->rl_flag ? -0x18000 : 0x18000 ;
		pl_char_set( w, 2, w->atck_level + 18 ) ;
	}
	else if( -- lw->shadow_timer == 0 ){
		lw->shadow_timer = 1 ;
		if( lw->shadow_cnt ) lw->shadow_cnt -- ;
		shl41_ef_set( w, 6, lw->shadow_cnt ) ;
	}
}

static void pl41_edge3( PLAYER_WORK *w )
{
	PL41_LOCAL *lw = PL41_LW( w ) ;

	pl_move_x( w ) ;
	pl_char_move( w ) ;
	switch( w->cg_type ){
	case 1 :
		w->routine_3 ++ ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		break ;
	case 2 :
		w->cg_type = 0 ;
		shl41_ef_set( w, 6, 3 ) ;
		shl41_ef_set( w, 6, 4 ) ;
		shl41_ef_set( w, 6, 5 ) ;
		break ;
	case 3 :
		w->cg_type = 0 ;
		shl41_ef_set( w, 5, 1 ) ;
		break ;
	case 4 :
		if( -- lw->shadow_timer == 0 ){
			lw->shadow_timer = 1 ;
			if( lw->shadow_cnt ) lw->shadow_cnt -- ;
			shl41_ef_set( w, 6, lw->shadow_cnt ) ;
		}
		break ;
	}
}

/* the heavy one's blows after it hits */
static void pl41_edge5( PLAYER_WORK *w )
{
	pl_move_x( w ) ;
	pl_char_move( w ) ;
	switch( w->cg_type ){
	case 1 :
		w->cg_type = 0 ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		shl41_ef_set( w, 5, 1 ) ;
		break ;
	case 2 :
		w->routine_3 = 4 ;
		w->cg_type = 0 ;
		shl41_ef_set( w, 6, 3 ) ;
		shl41_ef_set( w, 6, 4 ) ;
		shl41_ef_set( w, 6, 5 ) ;
		break ;
	}
}

/*==============================================================*/
/*			Rage Run											*/
/*==============================================================*/
static void pl41_run( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl41_run0,
		pl41_run1,
		pl41_run2,
		pl41_run3,
		pl41_run4,
		pl41_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl41_run0( PLAYER_WORK *w )
{
	static Sint16 time_tbl[] = { 22, 22, 32 } ;
	static Sint16 wait_tbl[] = { 12, 12, 0 } ;

	w->routine_3 ++ ;
	w->rate_x = w->rl_flag ? 0x68000 : -0x68000 ;
	w->rate_gx = 0 ;
	w->timer0 = time_tbl[w->atck_level] ;
	w->timer1 = wait_tbl[w->atck_level] ;
	if( w->atck_level == 2 ) w->orig_cancel_ng = 1 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 22 ) ;
	pl_se_set( w, 62 ) ;
}

/* the run, till it is near the opponent or its time ends: then the light one hops, the heavy one slides */
static void pl41_run1( PLAYER_WORK *w )
{
	static Uint16 near_tbl[] = { 112, 112, 64 } ;
	PLAYER_WORK *em = w->em_w ;
	int d ;

	d = ( w->xyz.x.w.h - em->xyz.x.w.h < 0 ) ? em->xyz.x.w.h - w->xyz.x.w.h : w->xyz.x.w.h - em->xyz.x.w.h ;
	if( d <= near_tbl[w->atck_level] && w->timer1 == 0 ){
		if( w->atck_level == 0 ){
			w->routine_3 = 3 ;
			w->jump_flag = 1 ;
			w->rate_x = 0x60000 ;
			w->rate_gx = -0x4000 ;
			w->rate_y = 0x60000 ;
			w->rate_gy = -0x8000 ;
			if( !w->rl_flag ){
				w->rate_x = -w->rate_x ;
				w->rate_gx = -w->rate_gx ;
			}
			pl_char_set( w, 2, w->atck_level + 25 ) ;
			ef_hop_set( w ) ;
			pl_se_set( w, 60 ) ;
			return ;
		}
		else if( w->atck_level != 1 ){
			w->rate_x = w->rl_flag ? 0xa8000 : -0xa8000 ;
			w->routine_3 = 4 ;
			pl_char_set( w, 2, 27 ) ;
			w->obj_flag = OBJ_TRNSL ;
			w->col.a = 0.9f ;
			pl_sound_set( w, 6 ) ;
			pl_sound_set( w, 42 ) ;
			return ;
		}
	}
	else {
		pl_char_move( w ) ;
		pl_move_x( w ) ;
		if( w->timer1 ) w->timer1 -- ;
		if( -- w->timer0 ) return ;
	}
	w->routine_3 ++ ;
	w->rate_gx = w->rl_flag ? -0x8000 : 0x8000 ;
	pl_char_set( w, 2, w->atck_level + 28 ) ;
}

static void pl41_run2( PLAYER_WORK *w )
{
	pl_move_x( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->routine_3 = 5 ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
	}
}

/* the hop */
static void pl41_run3( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		shl41_ef_set( w, 8, 0 ) ;
	}
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 = 5 ;
		w->obj_flag = 0 ;
		w->col.a = 1.0f ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 31 ) ;
	}
}

/* the slide, fading out and back in; the computer may throw out of it */
static void pl41_run4( PLAYER_WORK *w )
{
	pl_move_x( w ) ;
	pl_char_move( w ) ;
	switch( w->cg_type ){
	case 1 :
		w->obj_flag = OBJ_TRNSL ;
		w->col.a -= 0.1f ;
		if( w->col.a < 0.1f ) w->col.a = 0.1f ;
		break ;
	case 2 :
		w->obj_flag = OBJ_TRNSL ;
		w->col.a += 0.2f ;
		if( w->col.a > 1.0f ) w->col.a = 1.0f ;
		break ;
	case 3 :
		w->cg_type = 0 ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		w->obj_flag = 0 ;
		w->col.a = 1.0f ;
		pl_se_set( w, 75 ) ;
		if( ( w->rl_flag == 0 && w->kabe_flag == 1 ) || ( w->rl_flag == 1 && w->kabe_flag == 2 ) ) w->push_prio_flag = 1 ;
		break ;
	case 4 :
		if( w->cpu_flag != 0 && w->cg_prm != 0 ){
			if( w->cpu_level >= w->cg_prm && ( random() & 3 ) == 0 ){
				w->routine_3 = 0 ;
				w->pl_sp_kind = 4 ;
				w->rl_flag = w->rl_waza ;
			}
			w->cg_prm = 0 ;
		}
		break ;
	case 8 :
		w->rl_flag ^= 1 ;
		pl41_sp_end( w ) ;
		break ;
	}
}

/*==============================================================*/
/*			Shinkuu Nage										*/
/*==============================================================*/
static void pl41_shinkuu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl41_shinkuu0,
		pl41_shinkuu1,
		pl41_sp_end,
		pl41_shinkuu3,
		pl41_shinkuu4,
		pl41_shinkuu5,
		pl41_shinkuu6,
		pl41_shinkuu7,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl41_shinkuu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer1 = -1 ;
	w->atck_flag = 0 ;
	pl_char_set( w, 2, 33 ) ;
}

static void pl41_shinkuu1( PLAYER_WORK *w )
{
	PL41_LOCAL *lw = PL41_LW( w ) ;

	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		if( pl_catch_ck( w, 48 ) == 1 ){
			w->routine_3 = 3 ;
			w->timer0 = 16 ;
			lw->pp_flag = 0 ;
			lw->hold_result = 0 ;
			lw->hold_timer = 0 ;
			pl_atck_gauge_add( w, 4 ) ;
			pl_catch_em_set( w ) ;
			pl_catch_voice_set( w ) ;
		}
		else {
			w->routine_3 ++ ;
			pl_char_set( w, 2, 35 ) ;
		}
	}
}

/* held: both punches pressed in time, then held, make its stronger end */
static void pl41_shinkuu3( PLAYER_WORK *w )
{
	PL41_LOCAL *lw = PL41_LW( w ) ;

	if( w->timer0 ){
		w->timer0 -- ;
		if( pp_ck( w ) == 1 ){
			lw->pp_flag = 1 ;
			lw->hold_result = 0 ;
			lw->hold_timer = 0 ;
			w->timer0 = 0 ;
		}
	}
	else if( lw->pp_flag == 1 && lw->hold_result == 0 ){
		if( pp_hold_ck( w ) == 1 ){
			if( ++ lw->hold_timer == 7 ){
				lw->hold_result = 1 ;
				lw->hold_timer = 180 ;
			}
		}
		else lw->hold_result = -1 ;
	}
	else if( lw->hold_result == 1 && pp_hold_ck( w ) == 0 ) lw->hold_timer = 0 ;
	pl_char_move( w ) ;
	pl_catch_move( w ) ;
	if( w->cg_type == 4 ){
		w->cg_type = 0 ;
		pl_groove_ef_set( w, 8 ) ;
	}
	if( w->cg_type == 2 ){
		if( w->cpu_flag ){
			w->cg_type = 0 ;
			if( ( random() & 3 ) == 0 ){
				lw->pp_flag = 1 ;
				w->timer0 = 0 ;
			}
			else lw->pp_flag = 0 ;
		}
		if( lw->pp_flag == 1 ){
			w->cg_type = 0 ;
			pl_char_set( w, 2, 34 ) ;
		}
	}
	if( w->cg_type == 1 ){
		if( w->cpu_flag && lw->pp_flag == 1 ){
			if( ( random() & 1 ) == 1 ){
				lw->hold_result = 1 ;
				lw->hold_timer = 30 ;
			}
		}
		w->cg_type = 0 ;
		switch( lw->hold_result ){
		case 1 :
			w->routine_3 = 4 ;
			break ;
		default :
			w->routine_3 = 6 ;
			break ;
		}
		pl_catch_set( w, 48 ) ;
	}
}

/* the stronger end: he turns */
static void pl41_shinkuu4( PLAYER_WORK *w )
{
	PL41_LOCAL *lw = PL41_LW( w ) ;

	if( pp_hold_ck( w ) == 0 ) lw->hold_timer = 0 ;
	pl_char_move( w ) ;
	if( w->cg_type == 3 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->rl_flag ^= 1 ;
		w->atck_flag = 1 ;
		pl_char_set( w, 2, 36 ) ;
		w->timer1 = w->spr_no ;
		lw->nage_ef_flag = 0 ;
	}
}

/* held while the punches are */
static void pl41_shinkuu5( PLAYER_WORK *w )
{
	PL41_LOCAL *lw = PL41_LW( w ) ;

	if( lw->hold_timer ) lw->hold_timer -- ;
	if( pp_hold_ck( w ) == 0 ) lw->hold_timer = 0 ;
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		if( lw->hold_timer == 0 ){
			w->cg_type = 0 ;
			w->routine_3 = 7 ;
			w->timer1 = 0 ;
			w->atemi_ng = 1 ;
			pl_char_set( w, 2, 37 ) ;
		}
		else if( lw->nage_ef_flag == 0 ){
			lw->nage_ef_flag = 1 ;
			shl41_ef_set( w, 3, 1 ) ;
		}
	}
}

static void pl41_shinkuu6( PLAYER_WORK *w )
{
	PL41_LOCAL *lw = PL41_LW( w ) ;
	PLAYER_WORK *em = w->em_w ;

	if( w->cg_type == 7 ){
		w->cg_type = 0 ;
		w->timer1 = w->spr_no ;
	}
	pl41_sp_end( w ) ;
	if( w->cg_end_flag < 0 ) em->tobi_cnt = 0 ;
	if( w->cg_type == 1 && lw->hold_result != 1 ){
		w->cg_type = 0 ;
		w->rl_flag ^= 1 ;
	}
}

static void pl41_shinkuu7( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		w->routine_3 = 6 ;
		w->timer1 = -1 ;
		pl_groove_ef_set( w, 8 ) ;
	}
}

/* both punches pressed together */
static int pp_ck( PLAYER_WORK *w )
{
	if( com_pp( w ) == 1 ) return 1 ;
	return 0 ;
}

/* two of the punches held, or the computer */
static int pp_hold_ck( PLAYER_WORK *w )
{
	Uint16 sw ;

	if( w->cpu_flag ) return 1 ;
	if( ( ( sw = w->pl_sw.now ) & ( KEY_LP | KEY_MP ) ) == ( KEY_LP | KEY_MP ) || ( sw & ( KEY_MP | KEY_HP ) ) == ( KEY_MP | KEY_HP ) || ( sw & ( KEY_LP | KEY_HP ) ) == ( KEY_LP | KEY_HP ) ) return 1 ;
	return 0 ;
}

/*==============================================================*/
/*			Crack Counter										*/
/*==============================================================*/
static void pl41_counter( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl41_counter0,
		pl41_counter1,
		pl_sp_end,
		pl41_counter3,
		pl41_counter4,
		pl41_counter5,
		pl41_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl41_counter0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer1 = -1 ;
	pl_atck_gauge_add( w, 2 ) ;
	pl_char_set( w, 2, w->atck_level + 38 ) ;
}

static void pl41_counter1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ) w->routine_3 ++ ;
}

/* an attack caught: the kick up */
static void pl41_counter3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		pl_groove_ef_set( w, 8 ) ;
	}
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = 0x30000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x50000 ;
		w->rate_gy = -0x8000 ;
		pl_spd_dir_set( w ) ;
	}
}

static void pl41_counter4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 44 ) ;
	}
}

static void pl41_counter5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		w->timer1 = w->spr_no ;
	}
}

/* an attack caught by the counter, from the hits */
void pl41_counter_hit( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_sp_set( w ) ;
	w->routine_3 = 3 ;
	w->pl_sp_kind = 5 ;
	w->hit_stop2 = 8 ;
	em->hit_stop2 = 32 ;
	w->atck_flag = 1 ;
	pl_se76_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 41 ) ;
	switch( w->atck_level ){
	case 0 :
		ef_atemi_set( w, -28, 88 ) ;
		break ;
	case 1 :
		ef_atemi_set( w, -28, 64 ) ;
		break ;
	case 2 :
		ef_atemi_set( w, -20, 32 ) ;
		break ;
	}
}

/*==============================================================*/
/*			Shine Knuckle, kept back while a punch is held		*/
/*==============================================================*/
static void pl41_shine( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl41_shine0,
		pl41_shine1,
		pl41_shine2,
		pl41_shine3,
		pl41_shine4,
		pl41_shine5,
		pl41_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl41_shine0( PLAYER_WORK *w )
{
	PL41_LOCAL *lw = PL41_LW( w ) ;

	w->routine_3 ++ ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 47 ) ;
	w->timer0 = 60 ;
	lw->knuckle_end_flag = 0 ;
	lw->nage_ef_flag = 0 ;
	w->atemi_ng = 1 ;
	hold_ck( w ) ;
}

static void pl41_shine1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	hold_ck( w ) ;
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		if( w->atck_level == 2 ) pl_sa_ef_set( w, -2, 70 ) ;
		else pl_sa_ef_set( w, 3, 114 ) ;
	}
}

static void pl41_shine2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	hold_ck( w ) ;
	if( w->cg_type != 1 ){
		w->routine_3 = w->atck_level == 2 ? 3 : 4 ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

/* held back */
static void pl41_shine3( PLAYER_WORK *w )
{
	PL41_LOCAL *lw = PL41_LW( w ) ;

	pl_char_move( w ) ;
	hold_ck( w ) ;
	if( w->timer0 ) w->timer0 -- ;
	if( w->cg_type == 2 ){
		if( w->timer0 == 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, w->atck_level + 50 ) ;
		}
		else if( lw->nage_ef_flag == 0 ){
			lw->nage_ef_flag = 1 ;
			shl41_ef_set( w, 3, 2 ) ;
			shl41_ef_set( w, 3, 3 ) ;
		}
	}
}

/* the punch: its hits by the strength */
static void pl41_shine4( PLAYER_WORK *w )
{
	static Uint8 time_tbl[] = { 36, 48, 60 } ;
	static Sint8 hit_tbl[] = { 3, 4, 5 } ;
	PL41_LOCAL *lw = PL41_LW( w ) ;

	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		lw->knuckle_hit_cnt = hit_tbl[w->atck_level] ;
		w->timer0 = time_tbl[w->atck_level] ;
		w->timer1 = 0 ;
		if( w->atck_level == 2 ){
			shl41_ef_set( w, 1, 1 ) ;
			shl41_ef_set( w, 1, 2 ) ;
			shl41_ef_set( w, 1, 4 ) ;
		}
		else {
			shl41_ef_set( w, 1, 0 ) ;
			shl41_ef_set( w, 1, 3 ) ;
		}
		shl41_shot_set( w, 3, 0 ) ;
	}
}

static void pl41_shine5( PLAYER_WORK *w )
{
	PL41_LOCAL *lw = PL41_LW( w ) ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		if( -- lw->knuckle_hit_cnt <= 0 ){
			w->routine_3 ++ ;
			lw->knuckle_end_flag = 1 ;
			pl_char_set( w, 2, w->atck_level + 53 ) ;
		}
	}
}

/* never read: two words, as halves the light, medium and heavy punches */
static Uint32 sw_tbl[] = { 0x02000100, 0x400 } ;

/* the punch let go: no more waiting */
static void hold_ck( PLAYER_WORK *w )
{
	if( !( w->atck_sw & KEY_PUNCH ) ) w->timer0 = 0 ;
}

/*==============================================================*/
/*			Raging Storm										*/
/*==============================================================*/
static void pl41_storm( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl41_storm0,
		pl41_storm1,
		pl41_storm2,
		pl41_storm3,
		pl41_storm4,
		pl41_storm5,
		pl41_sp_end,
		pl41_storm7,
		pl41_storm8,
		pl41_storm9,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl41_storm0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 56 ) ;
}

static void pl41_storm1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 52, 72 ) ;
	}
	pl_char_move( w ) ;
}

static void pl41_storm2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

static void pl41_storm3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->jump_flag = 1 ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0xc0000 ;
			w->rate_y = 0x5000 ;
			break ;
		case 1 :
			w->rate_x = 0xc0000 ;
			w->rate_y = 0x8000 ;
			break ;
		case 2 :
			w->rate_x = 0xc0000 ;
			w->rate_y = 0xa000 ;
			break ;
		}
		w->rate_gx = 0 ;
		w->rate_gy = -0x1000 ;
		pl_spd_dir_set( w ) ;
		pl_sound_set( w, 32 ) ;
		shl41_ef_set( w, 10, w->atck_level ) ;
	}
}

/* the leap, till it lands; level 3's goes on once it hits */
static void pl41_storm4( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	pl_char_move( w ) ;
	if( w->att_hit_ok == 1 && w->atck_level == 2 && w->cg_type == 1 ){
		w->cg_type = 0 ;
		w->rate_gx = w->rl_flag ? -0x1000 : 0x1000 ;
		w->routine_3 = 7 ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_char_set( w, 2, 62 ) ;
	}
	else if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		w->atck_flag = 0 ;
		w->rate_gx = w->rl_flag ? -0x18000 : 0x18000 ;
		pl_floor_set( w ) ;
		pl_char_set( w, 2, w->atck_level + 59 ) ;
	}
}

static void pl41_storm5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move_x( w ) ;
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		pl_spd_x_clear( w ) ;
	}
}

static void pl41_storm7( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		pl_spd_clear( w ) ;
	}
	else pl_move_x( w ) ;
	if( w->cg_type == 3 ){
		w->cg_type = 0 ;
		em->tobi_cnt = 0 ;
	}
	if( w->cg_prm != 0 ){
		if( w->rl_flag == 0 ) w->xyz.x.w.h -= w->cg_prm ;
		else w->xyz.x.w.h += w->cg_prm ;
		w->cg_prm = 0 ;
	}
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = 0x1c000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x90000 ;
		w->rate_gy = -0x6000 ;
		pl_spd_dir_set( w ) ;
	}
}

static void pl41_storm8( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move( w ) ;
	if( w->rate_y <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 63 ) ;
	}
}

static void pl41_storm9( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 = 6 ;
		w->jump_flag = 0 ;
		w->atck_flag = 0 ;
		pl_floor_set( w ) ;
		pl_spd_clear( w ) ;
		pl_char_set( w, 2, 64 ) ;
	}
}

/*==============================================================*/
/*			Deadly Rave											*/
/*==============================================================*/
static void pl41_deadly( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl41_deadly0,
		pl41_deadly1,
		pl41_deadly2,
		pl41_deadly3,
		pl41_deadly4,
		pl41_deadly5,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl41_deadly0( PLAYER_WORK *w )
{
	PL41_LOCAL *lw = PL41_LW( w ) ;

	w->routine_3 ++ ;
	lw->rave_next_flag = 0 ;
	lw->rave_cnt = 0 ;
	w->atck_level = 2 ;
	pl_sa_freeze_set( w ) ;
	pl_spd_clear( w ) ;
	pl_char_set( w, 2, 65 ) ;
}

static void pl41_deadly1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 0, 72 ) ;
	}
}

static void pl41_deadly2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

static void pl41_deadly3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->timer0 = 40 ;
		w->rate_x = 0x68000 ;
		w->rate_gx = 0 ;
		pl_spd_dir_set( w ) ;
	}
}

/* the rush, till it hits or its time ends */
static void pl41_deadly4( PLAYER_WORK *w )
{
	pl_move_x( w ) ;
	pl_char_move( w ) ;
	if( w->att_hit_ok ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		w->rate_x /= 4 ;
		pl_sa_atck_set( w ) ;
		pl_char_set( w, 2, 68 ) ;
		return ;
	}
	if( -- w->timer0 == 0 ){
		w->routine_3 = 6 ;
		pl_char_set( w, 2, 67 ) ;
		pl_land_se_set( w ) ;
	}
}

/* the blows, each as its button is pressed; the computer presses them all, then the end */
static void pl41_deadly5( PLAYER_WORK *w )
{
	static Uint8 char_tbl[8] = { 69, 70, 71, 72, 73, 74, 75, 76 } ;
	PL41_LOCAL *lw = PL41_LW( w ) ;

	pl_move_x( w ) ;
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		pl_nml_set( w ) ;
	}
	else {
		if( w->cpu_flag && w->cg_prm == 2 ){
			if( rave_tbl[lw->rave_cnt] ) lw->rave_next_flag = 1 ;
			else {
				w->routine_3 = 0 ;
				w->pl_sp_kind = 9 ;
				return ;
			}
		}
		if( lw->rave_next_flag ){
			lw->rave_next_flag = 0 ;
			pl_char_set( w, 2, char_tbl[lw->rave_cnt] ) ;
			lw->rave_cnt ++ ;
		}
	}
}

/*==============================================================*/
/*			The Deadly Rave's end								*/
/*==============================================================*/
static void pl41_deadly_end( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl41_deadly_end0,
		pl41_deadly_end1,
		pl41_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl41_deadly_end0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 66 ) ;
	w->atemi_ng = 1 ;
	Sys->finish_timer = -1 ;
	shl41_ef_set( w, 9, 0 ) ;
	pl_spd_clear( w ) ;
}

static void pl41_deadly_end1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		if( Sys->finish_timer <= -1 ) Sys->finish_timer = 0 ;
		w->routine_3 ++ ;
	}
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl41_chouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl41_chouhatsu0,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl41_chouhatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
	pl_chouhatsu_set( w ) ;
	pl_char_set( w, 2, 0 ) ;
}

/*==============================================================*/
/*			The EX move, a Hard Edge							*/
/*==============================================================*/
static void pl41_ex( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl41_ex0,
		pl41_ex1,
		pl41_ex2,
		pl41_ex3,
		pl41_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl41_ex0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0xa0000 ;
	w->rate_y = 0x5000 ;
	w->rate_gx = 0 ;
	w->rate_gy = -0x1000 ;
	pl_spd_dir_set( w ) ;
	pl_char_set( w, 2, 77 ) ;
}

static void pl41_ex1( PLAYER_WORK *w )
{
	PL41_LOCAL *lw = PL41_LW( w ) ;

	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		shl41_ef_set( w, 4, 0 ) ;
	}
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_se_set( w, 84 ) ;
		pl_se_set( w, 48 ) ;
		shl41_ef_set( w, 5, 0 ) ;
		lw->shadow_timer = 1 ;
		lw->shadow_cnt = 3 ;
	}
}

static void pl41_ex2( PLAYER_WORK *w )
{
	PL41_LOCAL *lw = PL41_LW( w ) ;

	pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->atck_flag = 0 ;
		w->rate_gx = w->rl_flag ? -0xc000 : 0xc000 ;
		pl_char_set( w, 2, 78 ) ;
	}
	else if( -- lw->shadow_timer == 0 ){
		lw->shadow_timer = 1 ;
		if( lw->shadow_cnt ) lw->shadow_cnt -- ;
		shl41_ef_set( w, 6, lw->shadow_cnt ) ;
	}
}

static void pl41_ex3( PLAYER_WORK *w )
{
	PL41_LOCAL *lw = PL41_LW( w ) ;

	pl_move_x( w ) ;
	pl_char_move( w ) ;
	switch( w->cg_type ){
	case 1 :
		w->routine_3 ++ ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		break ;
	case 2 :
		w->cg_type = 0 ;
		shl41_ef_set( w, 6, 3 ) ;
		shl41_ef_set( w, 6, 4 ) ;
		shl41_ef_set( w, 6, 5 ) ;
		break ;
	case 3 :
		w->cg_type = 0 ;
		shl41_ef_set( w, 5, 1 ) ;
		break ;
	case 4 :
		if( -- lw->shadow_timer == 0 ){
			lw->shadow_timer = 1 ;
			if( lw->shadow_cnt ) lw->shadow_cnt -- ;
			shl41_ef_set( w, 6, lw->shadow_cnt ) ;
		}
		break ;
	}
}

/****************************************************************/
/*			The throws											*/
/****************************************************************/
void pl41_catch( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl41_catch0,
		pl41_catch1,
		pl41_catch2,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl41_catch0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( !w->catch_pk ){
		w->rl_flag ^= 1 ;
		pl_char_set( w, 2, 1 ) ;
	}
	else pl_char_set( w, 2, 2 ) ;
}

static void pl41_catch1( PLAYER_WORK *w )
{
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		if( w->catch_pk == 0 ) pl_catch_set( w, 73 ) ;
		else pl_catch_set( w, 74 ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 2 ){
			w->cg_type = 0 ;
			if( !w->catch_pk ){
				pl_catch_hit_set( w, 75 ) ;
				quake_set( 0 ) ;
				ef_slam_set( w, 64, 0 ) ;
				pl_se52_set( w ) ;
			}
			else {
				pl_catch_hit_set( w, 76 ) ;
				ef_at_set( w, -36, 76 ) ;
			}
		}
	}
}

static void pl41_catch2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( !w->catch_pk ) w->rl_flag ^= 1 ;
		pl_nml_set( w ) ;
	}
	else pl_char_move( w ) ;
}

/* a move's last step, his own: also over at the animation's mark 8 */
static void pl41_sp_end( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 || w->cg_type == 8 ){
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = 0 ;
		w->routine_2 = 0 ;
		w->routine_3 = 1 ;
		pl_floor_set( w ) ;
		pl_flag_clear( w ) ;
		w->stand_flag = 0 ;
	}
	else pl_char_move( w ) ;
}
