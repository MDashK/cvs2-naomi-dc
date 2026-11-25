/* Geese Howard (character 22): his win poses, entrance, normal attacks, special moves, super combos and
   throws, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl22_def.h"

static void pl22_t3_0( PLAYER_WORK *w ) ;
static void pl22_t3_1( PLAYER_WORK *w ) ;
static void pl22_t3_2( PLAYER_WORK *w ) ;
static void pl22_t3_3( PLAYER_WORK *w ) ;
static void pl22_appear_0( PLAYER_WORK *w ) ;
static void pl22_appear_1( PLAYER_WORK *w ) ;
static void pl22_appear0( PLAYER_WORK *w ) ;
static void pl22_appear0_0( PLAYER_WORK *w ) ;
static void pl22_appear0_1( PLAYER_WORK *w ) ;
static void pl22_appear0_2( PLAYER_WORK *w ) ;
static void pl22_appear10( PLAYER_WORK *w ) ;
static void pl22_appear10_0( PLAYER_WORK *w ) ;
static void pl22_appear10_1( PLAYER_WORK *w ) ;
static void pl22_appear10_2( PLAYER_WORK *w ) ;
static void pl22_appear10_3( PLAYER_WORK *w ) ;
static void pl22_appear18( PLAYER_WORK *w ) ;
static void pl22_appear18_0( PLAYER_WORK *w ) ;
static void pl22_appear_cpu( PLAYER_WORK *w ) ;
static void pl22_appear_cpu0( PLAYER_WORK *w ) ;
static void pl22_appear_cpu1( PLAYER_WORK *w ) ;
static void pl22_appear41( PLAYER_WORK *w ) ;
static void pl22_appear41_0( PLAYER_WORK *w ) ;
static void pl22_atck_p0( PLAYER_WORK *w ) ;
static void pl22_atck_p2( PLAYER_WORK *w ) ;
static void pl22_atck_p3( PLAYER_WORK *w ) ;
static void pl22_atck_k0( PLAYER_WORK *w ) ;
static void pl22_atck_k2( PLAYER_WORK *w ) ;
static void pl22_atck_cp0( PLAYER_WORK *w ) ;
static void pl22_atck_ck0( PLAYER_WORK *w ) ;
int pl22_ex_ck( PLAYER_WORK *w ) ;
static int storm_ck( PLAYER_WORK *w ) ;
static int deadly_ck( PLAYER_WORK *w ) ;
static int deadly_end_ck( PLAYER_WORK *w ) ;
static int lk_ck( PLAYER_WORK *w, COM_WORK *cw ) ;
static int hp_ck( PLAYER_WORK *w, COM_WORK *cw ) ;
static int atemi_ck( PLAYER_WORK *w ) ;
static int reppu_ck( PLAYER_WORK *w ) ;
static int shippu_ck( PLAYER_WORK *w ) ;
static int jaei_ck( PLAYER_WORK *w ) ;
static int chouhatsu_ck( PLAYER_WORK *w ) ;
static void pl22_reppu( PLAYER_WORK *w ) ;
static void pl22_reppu0( PLAYER_WORK *w ) ;
static void pl22_reppu1( PLAYER_WORK *w ) ;
static void pl22_atemi( PLAYER_WORK *w ) ;
static void pl22_atemi0( PLAYER_WORK *w ) ;
static void pl22_atemi1( PLAYER_WORK *w ) ;
static void pl22_atemi3( PLAYER_WORK *w ) ;
static void pl22_atemi4( PLAYER_WORK *w ) ;
static void pl22_atemi5( PLAYER_WORK *w ) ;
static void pl22_atemi6( PLAYER_WORK *w ) ;
static void pl22_shippu( PLAYER_WORK *w ) ;
static void pl22_shippu0( PLAYER_WORK *w ) ;
static void pl22_shippu1( PLAYER_WORK *w ) ;
static void pl22_shippu2( PLAYER_WORK *w ) ;
static void pl22_storm( PLAYER_WORK *w ) ;
static void pl22_storm0( PLAYER_WORK *w ) ;
static void pl22_storm1( PLAYER_WORK *w ) ;
static void pl22_storm2( PLAYER_WORK *w ) ;
static void pl22_storm3( PLAYER_WORK *w ) ;
static void pl22_storm4( PLAYER_WORK *w ) ;
static void pl22_jaei( PLAYER_WORK *w ) ;
static void pl22_jaei0( PLAYER_WORK *w ) ;
static void pl22_jaei1( PLAYER_WORK *w ) ;
static void pl22_jaei2( PLAYER_WORK *w ) ;
static void pl22_jaei3( PLAYER_WORK *w ) ;
static void pl22_sp5( PLAYER_WORK *w ) ;
static void pl22_sp5_0( PLAYER_WORK *w ) ;
static void pl22_sp5_1( PLAYER_WORK *w ) ;
static void pl22_chouhatsu( PLAYER_WORK *w ) ;
static void pl22_chouhatsu0( PLAYER_WORK *w ) ;
static void pl22_chouhatsu1( PLAYER_WORK *w ) ;
static void pl22_deadly( PLAYER_WORK *w ) ;
static void pl22_deadly0( PLAYER_WORK *w ) ;
static void pl22_deadly1( PLAYER_WORK *w ) ;
static void pl22_deadly2( PLAYER_WORK *w ) ;
static void pl22_deadly3( PLAYER_WORK *w ) ;
static void pl22_deadly4( PLAYER_WORK *w ) ;
static void pl22_deadly5( PLAYER_WORK *w ) ;
static void pl22_deadly_end( PLAYER_WORK *w ) ;
static void pl22_deadly_end0( PLAYER_WORK *w ) ;
static void pl22_deadly_end1( PLAYER_WORK *w ) ;
static void pl22_ex( PLAYER_WORK *w ) ;
static void pl22_ex0( PLAYER_WORK *w ) ;
static void pl22_catch0( PLAYER_WORK *w ) ;
static void pl22_catch1( PLAYER_WORK *w ) ;
static void pl22_catch_t( PLAYER_WORK *w ) ;
static void pl22_catch_h( PLAYER_WORK *w ) ;

/****************************************************************/
/*			His effects											*/
/****************************************************************/
void pl22_ef_set( PLAYER_WORK *w )
{
	shl22_ef_init( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl22_t3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl22_t3_0,
		pl22_t3_1,
		pl22_t3_2,
		pl22_t3_3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl22_t3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl22_t3_1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by the win's kind */
static void pl22_t3_2( PLAYER_WORK *w )
{
	static Uint8 win_tbl[16] = {
		0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3,
	} ;

	w->routine_3 ++ ;
	pl_char_set( w, 0, win_tbl[w->win_no] + 44 ) ;
}

static void pl22_t3_3( PLAYER_WORK *w )
{
	pl_act_end( w ) ;
}

/****************************************************************/
/*			The entrance: his own, and others' against some		*/
/****************************************************************/
void pl22_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl22_appear_0,
		pl22_appear_1,
	} ;

	tbl[w->routine_3]( w ) ;
}

/* which one, by the opponent: M. Bison, Terry, Rock, or the computer's */
static void pl22_appear_0( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	w->routine_3 ++ ;
	PL22_LW( w )->step_no = 0 ;
	if( em->pl_type == PL_BISON ){
		w->type = 1 ;
		pl22_appear_1( w ) ;
		return ;
	}
	if( em->pl_type == PL_TERRY ){
		w->type = 2 ;
		pl22_appear_1( w ) ;
		return ;
	}
	if( em->pl_type == PL_ROCK ){
		w->type = 4 ;
		pl22_appear_1( w ) ;
		return ;
	}
	if( w->pl_index == Sys->winner ){
		pl_nml_set( w ) ;
		return ;
	}
	if( w->cpu_flag ) w->type = 3 ;
	else w->type = 0 ;
	pl22_appear_1( w ) ;
}

static void pl22_appear_1( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl22_appear0,
		pl22_appear10,
		pl22_appear18,
		pl22_appear_cpu,
		pl22_appear41,
	} ;

	tbl[w->type]( w ) ;
}

/* his own: a voice, and a wait */
static void pl22_appear0( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl22_appear0_0,
		pl22_appear0_1,
		pl22_appear0_2,
	} ;

	tbl[PL22_LW( w )->step_no]( w ) ;
}

static void pl22_appear0_0( PLAYER_WORK *w )
{
	PL22_LW( w )->step_no ++ ;
	pl_char_set( w, 0, 36 ) ;
}

static void pl22_appear0_1( PLAYER_WORK *w )
{
	if( Sys->move_stop ) return ;
	PL22_LW( w )->step_no ++ ;
	if( random() & 1 ){
		pl_voice_set( w, 0 ) ;
		w->timer0 = 132 ;
	}
	else {
		pl_voice_set( w, 1 ) ;
		w->timer0 = 138 ;
	}
}

static void pl22_appear0_2( PLAYER_WORK *w )
{
	if( w->timer0 ) w->timer0 -- ;
	else pl_char_move( w ) ;
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		shl22_ef_set( w, 4, 0 ) ;
	}
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

/* against M. Bison: the Reppuken thrown at him */
static void pl22_appear10( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl22_appear10_0,
		pl22_appear10_1,
		pl22_appear10_2,
		pl22_appear10_3,
	} ;

	tbl[PL22_LW( w )->step_no]( w ) ;
}

static void pl22_appear10_0( PLAYER_WORK *w )
{
	PL22_LW( w )->step_no ++ ;
	PL22_LW( w )->reppu_flag = 0 ;
	w->timer1 = 0 ;
}

static void pl22_appear10_1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( Sys->move_stop ) return ;
	PL22_LW( w )->step_no ++ ;
	pl_char_set( w, 2, 2 ) ;
}

static void pl22_appear10_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		shl22_reppu_set( w, 1, 1 ) ;
		PL22_LW( w )->reppu_flag = 1 ;
	}
	if( w->cg_type & 2 ){
		w->cg_type &= 0xfd ;
		w->atck_level = 1 ;
		shl22_reppu_set( w, 2, 1 ) ;
	}
	if( w->cg_type & 4 ){
		w->cg_type &= 0xfb ;
		shl22_ef_set( w, 1, 0 ) ;
	}
	if( w->cg_type & 8 ){
		w->cg_type &= 0xf7 ;
		shl22_ef_set( w, 1, 1 ) ;
	}
	if( w->cg_end_flag < 0 ){
		PL22_LW( w )->step_no ++ ;
		pl_char_set( w, 0, 81 ) ;
	}
}

static void pl22_appear10_3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		pl_sound16_set( w ) ;
	}
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

/* against Terry */
static void pl22_appear18( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl22_appear18_0,
		pl_sp_end,
	} ;

	tbl[PL22_LW( w )->step_no]( w ) ;
}

static void pl22_appear18_0( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( Sys->move_stop ) return ;
	PL22_LW( w )->step_no ++ ;
	pl_char_set( w, 0, 81 ) ;
}

/* the computer's */
static void pl22_appear_cpu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl22_appear_cpu0,
		pl22_appear_cpu1,
		pl_sp_end,
	} ;

	tbl[PL22_LW( w )->step_no]( w ) ;
}

static void pl22_appear_cpu0( PLAYER_WORK *w )
{
	PL22_LW( w )->step_no ++ ;
	pl_char_set( w, 0, 80 ) ;
}

static void pl22_appear_cpu1( PLAYER_WORK *w )
{
	if( Sys->move_stop ) return ;
	PL22_LW( w )->step_no ++ ;
	w->timer0 = 138 ;
}

/* against Rock */
static void pl22_appear41( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl22_appear41_0,
		pl_sp_end,
	} ;

	tbl[PL22_LW( w )->step_no]( w ) ;
}

static void pl22_appear41_0( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( Sys->move_stop ) return ;
	PL22_LW( w )->step_no ++ ;
	pl_char_set( w, 0, 82 ) ;
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl22_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl22_atck_p0,
		pl_atck_wait,
		pl22_atck_p2,
		pl22_atck_p3,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl22_atck_k0,
		pl_atck_wait,
		pl22_atck_k2,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl22_atck_cp0,
		pl_atck_wait,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl22_atck_ck0,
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

/* the punches, near and far; the heavy one with forward held steps in twice */
static void pl22_atck_p0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_dist < 32 ) no = 0 ;
		else no = 1 ;
		break ;
	case 1 :
		if( w->em_dist < 46 ) no = 2 ;
		else no = 3 ;
		break ;
	case 2 :
		if( w->atck_sw & KEY_FORWARD ){
			w->routine_3 = 3 ;
			no = 30 ;
		}
		else if( w->em_dist < 58 ){
			no = 4 ;
			w->routine_3 = 2 ;
		}
		else no = 5 ;
		break ;
	}
	pl_atck_set( w, no ) ;
}

/* a step forward as the animation says */
static void pl22_atck_p2( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		if( !w->rl_flag ) w->xyz.x.w.h -= 16 ;
		else w->xyz.x.w.h += 16 ;
	}
}

static void pl22_atck_p3( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		if( !w->rl_flag ) w->xyz.x.w.h -= 32 ;
		else w->xyz.x.w.h += 32 ;
	}
	if( w->cg_type & 2 ){
		w->cg_type &= 0xfd ;
		if( !w->rl_flag ) w->xyz.x.w.h -= 16 ;
		else w->xyz.x.w.h += 16 ;
	}
}

/* the kicks, near and far; the far heavy one slides forward */
static void pl22_atck_k0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_dist < 52 ) no = 6 ;
		else no = 7 ;
		break ;
	case 1 :
		if( w->em_dist < 48 ) no = 8 ;
		else no = 9 ;
		break ;
	case 2 :
		if( w->em_dist < 56 ) no = 10 ;
		else {
			w->routine_3 = 2 ;
			no = 11 ;
			w->rate_x = 0x60000 ;
			w->rate_gx = -0x2000 ;
		}
		break ;
	}
	pl_atck_set( w, no ) ;
}

static void pl22_atck_k2( PLAYER_WORK *w )
{
	if( w->cg_type & 1 ){
		pl_move_x_dir( w ) ;
		if( w->rate_x < 0 ) pl_spd_clear( w ) ;
	}
	if( w->cg_type & 2 ){
		w->cg_type &= 0xfd ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_land_se_set( w ) ;
	}
	pl_atck_wait( w ) ;
}

/* the crouching punches */
static void pl22_atck_cp0( PLAYER_WORK *w )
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

/* the crouching kicks */
static void pl22_atck_ck0( PLAYER_WORK *w )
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
void pl22_jatck( PLAYER_WORK *w )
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
/*			The commands, the strongest first					*/
/****************************************************************/
void pl22_com_ck( PLAYER_WORK *w )
{
	if( storm_ck( w ) ) return ;
	if( deadly_ck( w ) ) return ;
	if( deadly_end_ck( w ) ) return ;
	if( reppu_ck( w ) ) return ;
	if( shippu_ck( w ) ) return ;
	if( atemi_ck( w ) ) return ;
	if( jaei_ck( w ) ) return ;
	if( chouhatsu_ck( w ) ) return ;
	if( pl22_ex_ck( w ) ) return ;
}

int pl22_ex_ck( PLAYER_WORK *w )
{
	if( w->gc_attack_ok == 1 && com_6mpmk( w ) == 1 && pl_ex_ok_ck( w ) == 1 ){
		w->pl_sp_kind = 9 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 1 ;
		pl_ex_set( w ) ;
		return 1 ;
	}
	return 0 ;
}

static int storm_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( com_1632143p( w, cw ) != 1 || w->shot_out_cnt ) return 0 ;
	if( pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int deadly_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;

	if( com_632146k( w, cw ) == 1 && lk_ck( w, cw ) && pl_gauge3_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 7 ;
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

/* while the Deadly Rave hits: its next button, or once they are done, its end */
static int deadly_end_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[8] ;
	Uint16 sw ;

	if( w->routine_0 == PL_FIGHT && w->routine_1 == 0 && w->routine_2 == 8 ){
		switch( w->pl_sp_kind ){
		case 7 :
			if( w->cg_prm ){
				sw = rave_tbl[PL22_LW( w )->rave_cnt] ;
				if( sw ){
					if( w->pl_sw.on == sw ){
						PL22_LW( w )->rave_next_flag = 1 ;
						return 1 ;
					}
				}
				else if( com_214p( w, cw ) == 1 && hp_ck( w, cw ) ){
					pl_sa_set( w ) ;
					w->pl_sp_kind = 8 ;
					w->rl_flag = w->rl_waza ;
					w->atck_flag = 1 ;
					pl_sa_start_p( w, cw ) ;
					return 1 ;
				}
			}
			break ;
		}
	}
	return 0 ;
}

/* the light kick just pressed */
static int lk_ck( PLAYER_WORK *w, COM_WORK *cw )
{
	if( w->pl_sw.chg & KEY_LK ) return 1 ;
	return 0 ;
}

/* the heavy punch just pressed */
static int hp_ck( PLAYER_WORK *w, COM_WORK *cw )
{
	if( w->pl_sw.chg & KEY_HP ) return 1 ;
	return 0 ;
}

static int atemi_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( com_63214p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->pl_sp_kind = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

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

static int shippu_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( com_214p( w, cw ) != 1 || w->shot_out_cnt ) return 0 ;
	if( pl_jsp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int jaei_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( com_63214k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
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

/* whether a move can be cancelled into another */
int pl22_cancel_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 1 :
	case 6 :
		w->atck_flag = 0 ;
	case 4 :
		return 1 ;
		break ;
	case 0 :
		if( !w->shot_out_cnt ) return 1 ;
		else break ;
	case 2 :
		if( w->jump_flag != 0 && !w->shot_out_cnt ) return 1 ;
		break ;
	case 3 :
		return pl_gauge_cancel_ck( w ) ;
		break ;
	case 7 :
	case 8 :
		return pl_gauge3_cancel_ck( w ) ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves and super combos					*/
/****************************************************************/
void pl22_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl22_reppu,
		pl22_atemi,
		pl22_shippu,
		pl22_storm,
		pl22_jaei,
		pl22_sp5,
		pl22_chouhatsu,
		pl22_deadly,
		pl22_deadly_end,
		pl22_ex,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Reppuken											*/
/*==============================================================*/
static void pl22_reppu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl22_reppu0,
		pl22_reppu1,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl22_reppu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level ) ;
	PL22_LW( w )->reppu_flag = 0 ;
}

/* the shot and its effects, as the animation says */
static void pl22_reppu1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		shl22_reppu_set( w, 1, 0 ) ;
		PL22_LW( w )->reppu_flag = 1 ;
	}
	if( w->cg_type & 2 ){
		w->cg_type &= 0xfd ;
		shl22_reppu_set( w, 2, 0 ) ;
	}
	if( w->cg_type & 4 ){
		w->cg_type &= 0xfb ;
		shl22_ef_set( w, 1, 0 ) ;
	}
	if( w->cg_type & 8 ){
		w->cg_type &= 0xf7 ;
		shl22_ef_set( w, 1, 1 ) ;
	}
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

/*==============================================================*/
/*			Atemi Nage: a counter that throws					*/
/*==============================================================*/
static void pl22_atemi( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl22_atemi0,
		pl22_atemi1,
		pl_sp_end,
		pl22_atemi3,
		pl22_atemi4,
		pl22_atemi5,
		pl22_atemi6,
	} ;

	tbl[w->routine_3]( w ) ;
}

/* the stance; the computer's strength by its choice */
static void pl22_atemi0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	pl_atck_gauge_add( w, 4 ) ;
	if( w->cpu_flag ){
		switch( w->em_r_buff2 & 15 ){
		case 0 :
			w->atck_level = 0 ;
			break ;
		case 1 :
			w->atck_level = 1 ;
			break ;
		case 2 :
			w->atck_level = 2 ;
			break ;
		}
	}
	pl_char_set( w, 2, w->atck_level + 3 ) ;
}

static void pl22_atemi1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ) w->routine_3 ++ ;
}

static void pl22_atemi3( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, w->atck_level + 6 ) ;
	pl_catch_move( w ) ;
}

/* the one caught slammed down, then let go */
static void pl22_atemi4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type & 2 ){
		w->cg_type &= 0xfd ;
		switch( w->atck_level ){
		case 0 :
			quake_set( 0 ) ;
			pl_catch_hit_set( w, 50 ) ;
			ef_slam_set( w, 64, 0 ) ;
			pl_se52_set( w ) ;
			break ;
		case 1 :
			quake_set( 0 ) ;
			pl_catch_hit_set( w, 51 ) ;
			ef_slam_set( w, -64, 0 ) ;
			pl_se52_set( w ) ;
			break ;
		}
	}
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		w->routine_3 ++ ;
		pl_catch_set( w, w->atck_level + 23 ) ;
	}
	pl_catch_move( w ) ;
}

static void pl22_atemi5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		if( !w->atck_level ) w->rl_flag ^= 1 ;
		pl_nml_set( w ) ;
	}
}

static void pl22_atemi6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 = 4 ;
		pl_catch_move( w ) ;
	}
}

/* an attack caught by the stance (from the hits): the counter starts, the opponent held */
void pl22_atemi_set( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_sp_set( w ) ;
	w->routine_3 = 6 ;
	w->pl_sp_kind = 1 ;
	w->atck_flag = 1 ;
	w->hit_stop2 = 8 ;
	em->hit_stop2 = 16 ;
	pl_hit_se_set( em ) ;
	pl_catch_voice_set( w ) ;
	pl_catch_em_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 6 ) ;
	switch( w->atck_level ){
	case 0 :
		ef_atemi_set( w, -35, 99 ) ;
		break ;
	case 1 :
		ef_atemi_set( w, -26, 73 ) ;
		break ;
	case 2 :
		ef_atemi_set( w, -31, 34 ) ;
		break ;
	}
}

/*==============================================================*/
/*			Shippuken: the Reppuken in the air					*/
/*==============================================================*/
static void pl22_shippu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl22_shippu0,
		pl22_shippu1,
		pl22_shippu2,
		pl_atck_wait,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl22_shippu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 9 ) ;
}

/* the shot, and he is thrown back and up by it */
static void pl22_shippu1( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[] = {
		-0x20000, 0x600, 0x40000, -0x5000,
		-0x28000, 0x700, 0x50000, -0x5000,
		-0x30000, 0x800, 0x60000, -0x5000,
	} ;

	pl_char_move( w ) ;
	if( w->cg_type & 2 ){
		w->cg_type &= 0xfd ;
		shl22_ef_set( w, 0, 0 ) ;
	}
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		w->routine_3 ++ ;
		shl22_reppu_set( w, 0, 0 ) ;
		w->rate_x = spd_tbl[w->atck_level * 4] ;
		w->rate_gx = spd_tbl[w->atck_level * 4 + 1] ;
		w->rate_y = spd_tbl[w->atck_level * 4 + 2] ;
		w->rate_gy = spd_tbl[w->atck_level * 4 + 3] ;
		pl_spd_dir_set( w ) ;
	}
}

static void pl22_shippu2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_land_se_set( w ) ;
		pl_char_set( w, 2, 47 ) ;
	}
}

/*==============================================================*/
/*			Raging Storm										*/
/*==============================================================*/
static void pl22_storm( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl22_storm0,
		pl22_storm1,
		pl22_storm2,
		pl22_storm3,
		pl22_storm4,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl22_storm0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL22_LW( w )->storm_end_flag = 0 ;
	pl_char_set( w, 2, w->atck_level + 12 ) ;
	pl_sa_freeze_set( w ) ;
}

static void pl22_storm1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 1, 126 ) ;
	}
}

static void pl22_storm2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		w->atemi_ng = 1 ;
		pl_sa_atck_set( w ) ;
	}
}

/* the storm raised: its hits by the level */
static void pl22_storm3( PLAYER_WORK *w )
{
	static Uint8 hit_tbl[3] = { 3, 4, 5 } ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		shl22_ef_set( w, 3, 0 ) ;
		shl22_ef_set( w, 3, 1 ) ;
		shl22_reppu_set( w, 3, 0 ) ;
		PL22_LW( w )->storm_hit_cnt = hit_tbl[w->atck_level] ;
		w->timer1 = 0 ;
	}
}

static void pl22_storm4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		if( -- PL22_LW( w )->storm_hit_cnt <= 0 ){
			w->routine_3 ++ ;
			PL22_LW( w )->storm_end_flag = 1 ;
			pl_char_set( w, 2, w->atck_level + 44 ) ;
		}
	}
}

/*==============================================================*/
/*			Jaei Ken: a rush and blows							*/
/*==============================================================*/
static void pl22_jaei( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl22_jaei0,
		pl22_jaei1,
		pl22_jaei2,
		pl22_jaei3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl22_jaei0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 15 ) ;
}

/* the rush: its speed and time by the strength */
static void pl22_jaei1( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[3] = { 0x70000, 0x78000, 0x80000 } ;
	static Sint16 time_tbl[3] = { 20, 24, 28 } ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->rate_x = spd_tbl[w->atck_level] ;
		w->rate_gx = 0 ;
		pl_spd_dir_set( w ) ;
		w->timer0 = time_tbl[w->atck_level] ;
		pl_se_set( w, 82 ) ;
	}
}

/* near the opponent, the blows; or the rush ends */
static void pl22_jaei2( PLAYER_WORK *w )
{
	pl_move_x( w ) ;
	pl_char_move( w ) ;
	if( w->em_dist < 56 ){
		w->routine_3 ++ ;
		w->rate_x /= 2 ;
		pl_char_set( w, 2, w->atck_level + 18 ) ;
		return ;
	}
	if( w->timer0 -- == 0 ){
		w->cg_type = 0 ;
		pl_char_set( w, 2, w->atck_level + 21 ) ;
		pl_land_se_set( w ) ;
		w->routine_3 = 4 ;
	}
}

static void pl22_jaei3( PLAYER_WORK *w )
{
	int ax ;

	pl_move_x( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		pl_spd_clear( w ) ;
		if( !w->rl_flag ) ax = -16 ;
		else ax = 16 ;
		w->xyz.x.w.h += ax ;
	}
	if( w->cg_end_flag < 0 ){
		pl_spd_clear( w ) ;
		pl_char_set( w, 2, w->atck_level + 48 ) ;
		w->routine_3 ++ ;
	}
}

/*==============================================================*/
/*			Three shots, which no command starts				*/
/*==============================================================*/
static void pl22_sp5( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl22_sp5_0,
		pl22_sp5_1,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl22_sp5_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 24 ) ;
}

static void pl22_sp5_1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		shl22_reppu_set( w, 3, 0 ) ;
	}
	if( w->cg_type & 2 ){
		w->cg_type &= 0xfd ;
		w->kabe_push_ng = 1 ;
		shl22_reppu_set( w, 3, 1 ) ;
	}
	if( w->cg_type & 16 ){
		w->cg_type &= 0xef ;
		w->kabe_push_ng = 0 ;
		shl22_reppu_set( w, 3, 2 ) ;
	}
	if( w->cg_type & 4 ){
		w->cg_type &= 0xfb ;
		shl22_ef_set( w, 2, 0 ) ;
	}
	if( w->cg_type & 8 ){
		w->cg_type &= 0xf7 ;
		shl22_ef_set( w, 2, 1 ) ;
	}
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl22_chouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl22_chouhatsu0,
		pl22_chouhatsu1,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl22_chouhatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
	pl_chouhatsu_set( w ) ;
	pl_char_set( w, 2, 27 ) ;
}

/* one of two voices */
static void pl22_chouhatsu1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		if( random() & 1 ) pl_sound16_set( w ) ;
		else pl_sound17_set( w ) ;
	}
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

/*==============================================================*/
/*			Deadly Rave											*/
/*==============================================================*/
static void pl22_deadly( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl22_deadly0,
		pl22_deadly1,
		pl22_deadly2,
		pl22_deadly3,
		pl22_deadly4,
		pl22_deadly5,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl22_deadly0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_spd_clear( w ) ;
	pl_char_set( w, 2, 29 ) ;
	w->atck_level = 2 ;
	pl_sa_freeze_set( w ) ;
	PL22_LW( w )->rave_cnt = 0 ;
	PL22_LW( w )->rave_next_flag = 0 ;
}

static void pl22_deadly1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 7, 80 ) ;
	}
}

static void pl22_deadly2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

static void pl22_deadly3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->rate_x = 0x70000 ;
		w->rate_gx = 0 ;
		pl_spd_dir_set( w ) ;
		w->timer0 = 40 ;
		pl_se_set( w, 82 ) ;
	}
}

/* the rush, till it hits or its time ends */
static void pl22_deadly4( PLAYER_WORK *w )
{
	pl_move_x( w ) ;
	pl_char_move( w ) ;
	if( w->att_hit_ok ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 31 ) ;
		w->rate_x /= 4 ;
		return ;
	}
	if( w->timer0 -- == 0 ){
		pl_char_set( w, 2, 30 ) ;
		pl_land_se_set( w ) ;
		w->routine_3 = 6 ;
	}
}

/* the blows, each as its button is pressed; the computer presses them all, then the end */
static void pl22_deadly5( PLAYER_WORK *w )
{
	static Uint8 char_tbl[8] = { 32, 33, 34, 35, 36, 37, 38, 39 } ;
	Uint16 sw ;

	pl_move_x( w ) ;
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		pl_nml_set( w ) ;
		return ;
	}
	if( w->cpu_flag && w->cg_prm == 2 ){
		sw = rave_tbl[PL22_LW( w )->rave_cnt] ;
		if( sw ) PL22_LW( w )->rave_next_flag = 1 ;
		else {
			w->routine_3 = 0 ;
			w->pl_sp_kind = 8 ;
			return ;
		}
	}
	if( PL22_LW( w )->rave_next_flag ){
		PL22_LW( w )->rave_next_flag = 0 ;
		pl_char_set( w, 2, char_tbl[PL22_LW( w )->rave_cnt] ) ;
		PL22_LW( w )->rave_cnt ++ ;
	}
}

/*==============================================================*/
/*			The Deadly Rave's end								*/
/*==============================================================*/
static void pl22_deadly_end( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl22_deadly_end0,
		pl22_deadly_end1,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl22_deadly_end0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 40 ) ;
}

static void pl22_deadly_end1( PLAYER_WORK *w )
{
	pl_move_x( w ) ;
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		pl_nml_set( w ) ;
		return ;
	}
	if( w->cg_type == 14 ){
		w->cg_type = 0 ;
		pl_spd_clear( w ) ;
	}
}

/*==============================================================*/
/*			The EX move											*/
/*==============================================================*/
static void pl22_ex( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl22_ex0,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl22_ex0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 43 ) ;
}

/****************************************************************/
/*			The throws: one over his back, one slammed down		*/
/****************************************************************/
void pl22_catch( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl22_catch0,
		pl22_catch1,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

/* both turned round; which throw, by the way it was made */
static void pl22_catch0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL22_LW( w )->step_no = 0 ;
	if( !w->catch_pk ){
		w->type = 0 ;
		w->rl_flag ^= 1 ;
		w->rl_waza ^= 1 ;
		pl_char_set( w, 2, 41 ) ;
	}
	else {
		w->rl_flag ^= 1 ;
		w->rl_waza ^= 1 ;
		w->type = 1 ;
		pl_char_set( w, 2, 42 ) ;
	}
}

static void pl22_catch1( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl22_catch_t,
		pl22_catch_h,
	} ;

	tbl[w->type]( w ) ;
}

static void pl22_catch_t( PLAYER_WORK *w )
{
	if( !PL22_LW( w )->step_no ){
		if( w->cg_type & 1 ){
			w->cg_type &= 0xfe ;
			PL22_LW( w )->step_no ++ ;
			pl_catch_set( w, 21 ) ;
		}
		pl_char_move( w ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_end_flag < 0 ){
			w->rl_flag ^= 1 ;
			pl_nml_set( w ) ;
		}
	}
}

static void pl22_catch_h( PLAYER_WORK *w )
{
	if( !PL22_LW( w )->step_no ){
		pl_char_move( w ) ;
		if( w->cg_type & 1 ){
			w->cg_type &= 0xfe ;
			PL22_LW( w )->step_no ++ ;
			pl_catch_set( w, 22 ) ;
		}
		if( w->cg_type & 2 ){
			w->cg_type &= 0xfd ;
			pl_catch_hit_set( w, 47 ) ;
			ef_slam_set( w, 64, 0 ) ;
			pl_se52_set( w ) ;
			quake_set( 0 ) ;
		}
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_end_flag < 0 ){
			w->rl_flag ^= 1 ;
			pl_nml_set( w ) ;
		}
	}
}
