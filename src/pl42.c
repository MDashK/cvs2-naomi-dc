/* Hibiki (character 42): her win poses, entrances, normal attacks, special moves, super combos and
   throws, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"

static void pl42_t3_0( PLAYER_WORK *w ) ;
static void pl42_t3_1( PLAYER_WORK *w ) ;
static void pl42_t3_2( PLAYER_WORK *w ) ;
static void pl42_t3_3( PLAYER_WORK *w ) ;
static void pl42_t3_4( PLAYER_WORK *w ) ;
static void pl42_t3_5( PLAYER_WORK *w ) ;
static void pl42_t3_6( PLAYER_WORK *w ) ;
static void pl42_appear_0( PLAYER_WORK *w ) ;
static void pl42_appear_1( PLAYER_WORK *w ) ;
static void pl42_appear_2( PLAYER_WORK *w ) ;
static void pl42_appear47_0( PLAYER_WORK *w ) ;
static void pl42_appear47_1( PLAYER_WORK *w ) ;
static void pl42_appear47_2( PLAYER_WORK *w ) ;
static void pl42_appear47_3( PLAYER_WORK *w ) ;
static void pl42_appear47_4( PLAYER_WORK *w ) ;
static void pl42_appear47_5( PLAYER_WORK *w ) ;
static void pl42_atck_p0( PLAYER_WORK *w ) ;
static void pl42_atck_p1( PLAYER_WORK *w ) ;
static void pl42_atck_p2( PLAYER_WORK *w ) ;
static void pl42_atck_k0( PLAYER_WORK *w ) ;
static void pl42_atck_k1( PLAYER_WORK *w ) ;
static void pl42_atck_k2( PLAYER_WORK *w ) ;
static void pl42_atck_cp0( PLAYER_WORK *w ) ;
static void pl42_atck_cp1( PLAYER_WORK *w ) ;
static void pl42_atck_ck0( PLAYER_WORK *w ) ;
static void pl42_atck_ck1( PLAYER_WORK *w ) ;
static int sa_rush_ck( PLAYER_WORK *w ) ;
static int sa_cut_ck( PLAYER_WORK *w ) ;
static int chain_kick_ck( PLAYER_WORK *w ) ;
static int chain_ck( PLAYER_WORK *w ) ;
static int sa_chain_ck( PLAYER_WORK *w ) ;
static int step_ck( PLAYER_WORK *w ) ;
static int slash_ck( PLAYER_WORK *w ) ;
static int rush_ck( PLAYER_WORK *w ) ;
static int kick_ck( PLAYER_WORK *w ) ;
static int atemi_ck( PLAYER_WORK *w ) ;
static int chouhatsu_ck( PLAYER_WORK *w ) ;
int pl42_ex_ck( PLAYER_WORK *w ) ;
static void pl42_slash( PLAYER_WORK *w ) ;
static void pl42_slash0( PLAYER_WORK *w ) ;
static void pl42_slash1( PLAYER_WORK *w ) ;
static void pl42_rush( PLAYER_WORK *w ) ;
static void pl42_rush0( PLAYER_WORK *w ) ;
static void pl42_rush1( PLAYER_WORK *w ) ;
static void pl42_rush2( PLAYER_WORK *w ) ;
static void pl42_rush3( PLAYER_WORK *w ) ;
static void pl42_rush4( PLAYER_WORK *w ) ;
static void pl42_rush5( PLAYER_WORK *w ) ;
static void pl42_rush6( PLAYER_WORK *w ) ;
static void pl42_rush7( PLAYER_WORK *w ) ;
static void pl42_kick( PLAYER_WORK *w ) ;
static void pl42_kick0( PLAYER_WORK *w ) ;
static void pl42_atemi( PLAYER_WORK *w ) ;
static void pl42_atemi0( PLAYER_WORK *w ) ;
static void pl42_atemi1( PLAYER_WORK *w ) ;
static void pl42_atemi2( PLAYER_WORK *w ) ;
static void pl42_atemi3( PLAYER_WORK *w ) ;
static void pl42_atemi4( PLAYER_WORK *w ) ;
static void pl42_atemi5( PLAYER_WORK *w ) ;
static void pl42_step( PLAYER_WORK *w ) ;
static void pl42_step0( PLAYER_WORK *w ) ;
static void pl42_step1( PLAYER_WORK *w ) ;
static void pl42_step2( PLAYER_WORK *w ) ;
static void pl42_step3( PLAYER_WORK *w ) ;
static void pl42_step4( PLAYER_WORK *w ) ;
static void pl42_step5( PLAYER_WORK *w ) ;
static void pl42_sa_rush( PLAYER_WORK *w ) ;
static void pl42_sa_rush0( PLAYER_WORK *w ) ;
static void pl42_sa_rush1( PLAYER_WORK *w ) ;
static void pl42_sa_rush2( PLAYER_WORK *w ) ;
static void pl42_sa_rush3( PLAYER_WORK *w ) ;
static void pl42_sa_rush4( PLAYER_WORK *w ) ;
static void pl42_sa_rush5( PLAYER_WORK *w ) ;
static void pl42_sa_rush6( PLAYER_WORK *w ) ;
static void pl42_sa_rush7( PLAYER_WORK *w ) ;
static void pl42_sa_rush8( PLAYER_WORK *w ) ;
static void pl42_sa_cut( PLAYER_WORK *w ) ;
static void pl42_sa_cut0( PLAYER_WORK *w ) ;
static void pl42_sa_cut1( PLAYER_WORK *w ) ;
static void pl42_sa_cut2( PLAYER_WORK *w ) ;
static void pl42_sa_cut3( PLAYER_WORK *w ) ;
static void pl42_sa_cut4( PLAYER_WORK *w ) ;
static void pl42_sa_cut5( PLAYER_WORK *w ) ;
static void pl42_sa_cut6( PLAYER_WORK *w ) ;
static void pl42_sa_chain( PLAYER_WORK *w ) ;
static void pl42_sa_chain0( PLAYER_WORK *w ) ;
static void pl42_sa_chain1( PLAYER_WORK *w ) ;
static void pl42_sa_chain2( PLAYER_WORK *w ) ;
static void pl42_sa_chain3( PLAYER_WORK *w ) ;
static void pl42_sa_chain4( PLAYER_WORK *w ) ;
static void pl42_sa_chain5( PLAYER_WORK *w ) ;
static void pl42_sa_chain6( PLAYER_WORK *w ) ;
static void pl42_sa_chain7( PLAYER_WORK *w ) ;
static void pl42_sa_chain8( PLAYER_WORK *w ) ;
static void pl42_sa_chain9( PLAYER_WORK *w ) ;
static void pl42_sa_chain10( PLAYER_WORK *w ) ;
static void pl42_sa_chain11( PLAYER_WORK *w ) ;
static void pl42_chouhatsu( PLAYER_WORK *w ) ;
static void pl42_chouhatsu0( PLAYER_WORK *w ) ;
static void pl42_ex( PLAYER_WORK *w ) ;
static void pl42_ex0( PLAYER_WORK *w ) ;
static void pl42_catch0( PLAYER_WORK *w ) ;
static void pl42_catch1( PLAYER_WORK *w ) ;
static void pl42_catch2( PLAYER_WORK *w ) ;
/****************************************************************/
/*			Her effects											*/
/****************************************************************/
void pl42_ef_set( PLAYER_WORK *w )
{
	w->blade_flag = 1 ;
	shl42_ef_init( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl42_t3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl42_t3_0,
		pl42_t3_1,
		pl42_t3_2,
		pl42_t3_3,
		pl42_t3_4,
		pl42_t3_5,
		pl42_t3_6,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl42_t3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl42_t3_1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl42_t3_2( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->scroll_stop = 1 ;
	pl_char_set( w, 0, w->win_no + 44 ) ;
}

/* the pose, stepping by its frames' marks; some end with a cry */
static void pl42_t3_3( PLAYER_WORK *w )
{
	static Sint16 step_tbl[] = { 0, -16, -2 } ;

	pl_char_move( w ) ;
	if( w->cg_prm ){
		if( w->rl_flag ) w->xyz.x.w.h += step_tbl[w->cg_prm] ;
		else w->xyz.x.w.h -= step_tbl[w->cg_prm] ;
		w->cg_prm = 0 ;
	}
	switch( w->win_no ){
	case 0 :
	case 3 :
		if( w->cg_end_flag < 0 ){
			w->routine_3 = 5 ;
			w->timer0 = 36 ;
		}
		break ;
	case 1 :
	case 4 :
	case 2 :
	case 5 :
		if( w->cg_type ){
			w->routine_3 ++ ;
			pl_voice_set( w, 4 ) ;
			w->timer0 = 54 ;
		}
		break ;
	}
}

static void pl42_t3_4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->timer0 ){
		w->routine_3 = 6 ;
		pl_char_set( w, 0, 80 ) ;
	}
	else w->timer0 -- ;
}

static void pl42_t3_5( PLAYER_WORK *w )
{
	static Sint16 step_tbl[] = { 0, -16, -8 } ;

	pl_char_move( w ) ;
	if( w->cg_prm ){
		if( w->rl_flag ) w->xyz.x.w.h += step_tbl[w->cg_prm] ;
		else w->xyz.x.w.h -= step_tbl[w->cg_prm] ;
		w->cg_prm = 0 ;
	}
	if( !w->timer0 ) pl_act_end( w ) ;
	else w->timer0 -- ;
}

static void pl42_t3_6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 = 5 ;
		switch( w->win_no ){
		case 1 :
		case 4 :
		case 2 :
		case 5 :
			pl_voice_set( w, 5 ) ;
			w->timer0 = 150 ;
			break ;
		}
	}
}

/****************************************************************/
/*			The entrances										*/
/****************************************************************/
void pl42_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl42_appear_0,
		pl42_appear_1,
		pl42_appear_2,
	} ;
	static void ( *tbl47[] )( PLAYER_WORK *w ) = {
		pl42_appear47_0,
		pl42_appear47_1,
		pl42_appear47_2,
		pl42_appear47_3,
		pl42_appear47_4,
		pl42_appear47_5,
	} ;
	PLAYER_WORK *em = w->em_w ;

	if( em->pl_type == PL_ROLENTO ) tbl47[w->routine_3]( w ) ;
	else tbl[w->routine_3]( w ) ;
}

static void pl42_appear_0( PLAYER_WORK *w )
{
	if( w->pl_index == Sys->winner ){
		pl_nml_set( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	w->scroll_stop = 1 ;
	if( !w->rl_flag ) w->xyz.x.w.h += 24 ;
	else w->xyz.x.w.h -= 24 ;
	pl_char_set( w, 0, 36 ) ;
}

static void pl42_appear_1( PLAYER_WORK *w )
{
	if( !Sys->move_stop ){
		w->routine_3 ++ ;
		pl_char_move( w ) ;
	}
}

static void pl42_appear_2( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[] = { 0, 0x80000, 0x100000 } ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = 0 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
		w->entrance_flag = 0 ;
		w->scroll_stop = 0 ;
		pl_char_set( w, 0, 0 ) ;
	}
	else {
		w->rate_x = spd_tbl[w->cg_prm] ;
		w->cg_prm = 0 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
		pl_move_x( w ) ;
	}
}

/* against character 47: she comes in from off the screen with a leap */
static void pl42_appear47_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->scroll_stop = 1 ;
	if( !w->rl_flag ) w->xyz.x.l -= 0x592000 ;
	else w->xyz.x.l += 0x592000 ;
	w->timer0 = 111 ;
	pl_char_set( w, 0, 81 ) ;
}

static void pl42_appear47_1( PLAYER_WORK *w )
{
	if( !Sys->move_stop ){
		if( -- w->timer0 <= 0 ){
			w->routine_3 ++ ;
			w->rate_x = -0x58000 ;
			w->rate_gx = 0x1000 ;
			w->rate_y = 0x48000 ;
			w->rate_gy = -0x8000 ;
			pl_spd_dir_set( w ) ;
			pl_char_set( w, 0, 82 ) ;
		}
		else pl_char_move( w ) ;
	}
}

static void pl42_appear47_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
	}
}

static void pl42_appear47_3( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->xyz.x.l = pl_start_pos[w->pl_index].x.l ;
		pl_char_set( w, 0, 17 ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl42_appear47_4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->timer0 = 40 ;
		w->timer1 = 0 ;
		pl_char_set( w, 0, 0 ) ;
	}
}

static void pl42_appear47_5( PLAYER_WORK *w )
{
	if( -- w->timer0 <= 0 ){
		if( w->timer1 == 0 ){
			pl_voice_set( w, 1 ) ;
			w->timer1 ++ ;
			w->timer0 = 32 ;
		}
		else {
			w->routine_0 = PL_FIGHT ;
			w->routine_1 = 0 ;
			w->routine_2 = 0 ;
			w->routine_3 = 0 ;
			w->entrance_flag = 0 ;
			w->scroll_stop = 0 ;
		}
	}
	pl_char_move( w ) ;
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl42_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl42_atck_p0,
		pl42_atck_p1,
		pl42_atck_p2,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl42_atck_k0,
		pl42_atck_k1,
		pl42_atck_k2,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl42_atck_cp0,
		pl42_atck_cp1,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl42_atck_ck0,
		pl42_atck_ck1,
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

/* the punches, near and far; the near heavy one goes on to another while it is held */
static void pl42_atck_p0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_dist < 32 ) no = 0 ;
		else no = 1 ;
		break ;
	case 1 :
		if( w->em_dist < 54 ) no = 2 ;
		else no = 3 ;
		break ;
	case 2 :
		if( w->em_dist < 58 ){
			w->routine_3 = 2 ;
			no = 4 ;
		}
		else no = 5 ;
		break ;
	}
	pl_atck_set( w, no ) ;
}

static void pl42_atck_p1( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
}

static void pl42_atck_p2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		pl_nml_set( w ) ;
	}
	else if( w->cg_prm && !w->cpu_flag && ( w->pl_sw.now & KEY_HP ) ){
		w->routine_3 = 1 ;
		pl_atck_set( w, 30 ) ;
	}
}

/* the kicks, near and far; the far medium one steps in */
static void pl42_atck_k0( PLAYER_WORK *w )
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
		else {
			no = 9 ;
			w->routine_3 = 2 ;
		}
		break ;
	case 2 :
		if( w->em_dist < 52 ) no = 10 ;
		else no = 11 ;
		break ;
	}
	pl_atck_set( w, no ) ;
}

static void pl42_atck_k1( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
}

static void pl42_atck_k2( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[] = { 0, 0x1a0000, 0x180000, -0x1a0000, -0x180000 } ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		pl_nml_set( w ) ;
	}
	else {
		w->rate_x = spd_tbl[w->cg_prm] ;
		w->cg_prm = 0 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
		pl_move_x( w ) ;
	}
}

/* crouching */
static void pl42_atck_cp0( PLAYER_WORK *w )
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

static void pl42_atck_cp1( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
}

static void pl42_atck_ck0( PLAYER_WORK *w )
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

static void pl42_atck_ck1( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
}

/****************************************************************/
/*			The attacks in the air								*/
/****************************************************************/
void pl42_jatck( PLAYER_WORK *w )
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
	else if( !w->atck_pk ){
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

/****************************************************************/
/*			The commands										*/
/****************************************************************/
void pl42_com_ck( PLAYER_WORK *w )
{
	if( chain_ck( w ) ) return ;
	if( chain_kick_ck( w ) ) return ;
	if( sa_rush_ck( w ) ) return ;
	if( sa_cut_ck( w ) ) return ;
	if( sa_chain_ck( w ) ) return ;
	if( kick_ck( w ) ) return ;
	if( slash_ck( w ) ) return ;
	if( rush_ck( w ) ) return ;
	if( atemi_ck( w ) ) return ;
	if( step_ck( w ) ) return ;
	if( chouhatsu_ck( w ) ) return ;
	if( pl42_ex_ck( w ) ) return ;
}

/* 2141236p, also out of the rush's end or the kick */
static int sa_rush_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( com_2141236p( w, cw ) == 1 && pl_gauge_ck( w ) == 1 ){
		if( w->routine_0 == PL_FIGHT && w->routine_1 == 0 && w->routine_2 == 7 && w->routine_3 >= 5 && w->att_hit_ok == 1 && w->rl_flag != w->rl_waza && w->pl_sp_kind == 1 ){
			pl_sa_set( w ) ;
			w->pl_sp_kind = 5 ;
			w->rl_flag = w->rl_waza ;
			w->atck_flag = 1 ;
			pl_sa_start_p( w, cw ) ;
			return 1 ;
		}
		if( w->routine_0 == PL_FIGHT && w->routine_1 == 0 && w->routine_2 == 7 && w->att_hit_ok == 1 && w->pl_sp_kind == 2 ){
			pl_sa_set( w ) ;
			w->pl_sp_kind = 5 ;
			w->rl_flag = w->rl_waza ;
			w->atck_flag = 1 ;
			pl_sa_start_p( w, cw ) ;
			return 1 ;
		}
		if( pl_sa_ok_ck( w ) == 1 ){
			pl_sa_set( w ) ;
			w->pl_sp_kind = 5 ;
			w->rl_flag = w->rl_waza ;
			w->atck_flag = 1 ;
			pl_sa_start_p( w, cw ) ;
			return 1 ;
		}
	}
	return 0 ;
}

/* 641236p, level 3 */
static int sa_cut_ck( PLAYER_WORK *w )
{
	if( com_641236p( w, &w->com_w[6] ) == 1 && pl_gauge3_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 2 ;
		pl_sa3_start( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* 236k at the chain's last blow: its kick end */
static int chain_kick_ck( PLAYER_WORK *w )
{
	if( com_236k( w, &w->com_w[10] ) == 1 && w->routine_0 == PL_FIGHT && w->routine_1 == 0 && w->routine_2 == 8
	 && w->routine_3 == 5 && w->att_hit_ok == 1 && w->timer0 == 2 && w->timer1 == 9
	 && ( w->pl_sw.chg & KEY_BUTTON ) == KEY_HK && w->pl_sp_kind == 7 ){
		w->routine_3 = 10 ;
		return 1 ;
	}
	return 0 ;
}

/* the chain's blows, one table of frames for each way it goes */
static const Uint8 chain0_tbl[11] = { 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 39 } ;
static const Uint8 chain1_tbl[11] = { 39, 40, 41, 42, 50, 51, 52, 53, 39, 39, 39 } ;
static const Uint8 chain2_tbl[11] = { 39, 40, 41, 42, 43, 44, 45, 54, 55, 56, 39 } ;

/* the chain's next button, pressed as a blow hits; the light kick turns it at the fourth and seventh */
static int chain_ck( PLAYER_WORK *w )
{
	Uint16 sw0_tbl[10] = { 0, 0x100, 0x200, 0x400, 0x100, 0x200, 0x400, 0x100, 0x200, 0 } ;
	Uint16 sw1_tbl[10] = { 0, 0x100, 0x200, 0x400, 0x10, 0x20, 0x10, 0x40, 0, 0 } ;
	Uint16 sw2_tbl[10] = { 0, 0x100, 0x200, 0x400, 0x100, 0x200, 0x400, 0x10, 0x20, 0 } ;

	if( w->routine_0 != PL_FIGHT || w->routine_1 || w->routine_2 != 8 || w->routine_3 != 5 || !w->att_hit_ok || w->pl_sp_kind != 7 ) return 0 ;
	switch( w->timer0 ){
	case 0 :
		if( w->timer1 == 4 && ( w->pl_sw.on & KEY_BUTTON ) == KEY_LK ){
			w->routine_3 = 4 ;
			w->timer0 = 1 ;
		}
		else if( w->timer1 == 7 && ( w->pl_sw.on & KEY_BUTTON ) == KEY_LK ){
			w->routine_3 = 4 ;
			w->timer0 = 2 ;
		}
		else if( ( w->pl_sw.on & KEY_BUTTON ) == sw0_tbl[w->timer1] && sw0_tbl[w->timer1] ) w->routine_3 = 4 ;
		break ;
	case 1 :
		if( ( w->pl_sw.on & KEY_BUTTON ) == sw1_tbl[w->timer1] && sw1_tbl[w->timer1] ) w->routine_3 = 4 ;
		break ;
	case 2 :
		if( ( w->pl_sw.on & KEY_BUTTON ) == sw2_tbl[w->timer1] && sw2_tbl[w->timer1] ) w->routine_3 = 4 ;
		break ;
	}
	return 0 ;
}

/* 632146k, level 3 */
static int sa_chain_ck( PLAYER_WORK *w )
{
	if( com_632146k( w, &w->com_w[7] ) == 1 && pl_gauge3_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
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

/* both kicks */
static int step_ck( PLAYER_WORK *w )
{
	if( com_kk( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		return 1 ;
	}
	return 0 ;
}

/* 236p, also out of the kick and the rush's end, and the chain's punch end */
static int slash_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( com_236p( w, cw ) != 1 ) return 0 ;
	if( w->routine_0 == PL_FIGHT && w->routine_1 == 0 && w->routine_2 == 7 && w->att_hit_ok == 1 && w->pl_sp_kind == 2 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->atck_flag = 1 ;
		w->timer0 = 0 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	if( w->routine_0 == PL_FIGHT && w->routine_1 == 0 && w->routine_2 == 7 && w->routine_3 >= 5 && w->att_hit_ok == 1
	 && w->rl_flag != w->rl_waza && w->pl_sp_kind == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->atck_flag = 1 ;
		w->rl_flag = w->rl_waza ;
		w->timer0 = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	if( w->routine_0 == PL_FIGHT && w->routine_1 == 0 && w->routine_2 == 8 && w->routine_3 == 5 && w->att_hit_ok == 1
	 && w->timer0 == 0 && w->timer1 == 9 && ( w->pl_sw.chg & KEY_BUTTON ) == KEY_HP && w->pl_sp_kind == 7 ){
		w->routine_3 = 6 ;
		return 1 ;
	}
	else if( pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->timer0 = 0 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 214p */
static int rush_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( com_214p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 623k */
static int kick_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( com_623k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 41236k, also out of the rush's end */
static int atemi_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( com_41236k( w, cw ) == 1
	 && ( ( w->routine_0 == PL_FIGHT && w->routine_1 == 0 && w->routine_2 == 7 && w->routine_3 >= 5 && w->att_hit_ok == 1
	     && w->rl_flag != w->rl_waza && w->pl_sp_kind == 1 )
	   || pl_sp_ok_ck( w ) == 1 ) ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 0 ;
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
		w->pl_sp_kind = 8 ;
		w->atck_flag = 0 ;
		w->rl_flag = w->rl_waza ;
		return 1 ;
	}
	return 0 ;
}

/* forward with the medium punch and kick */
int pl42_ex_ck( PLAYER_WORK *w )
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

/* 1 when a move may be cancelled */
int pl42_cancel_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 8 :
	case 4 :
		w->atck_flag = 0 ;
	case 1 :
	case 0 :
	case 3 :
	case 2 :
		return 1 ;
		break ;
	case 5 :
		return pl_gauge_cancel_ck( w ) ;
		break ;
	case 6 :
	case 7 :
		return pl_gauge3_cancel_ck( w ) ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves and super combos					*/
/****************************************************************/
void pl42_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl42_slash,
		pl42_rush,
		pl42_kick,
		pl42_atemi,
		pl42_step,
		pl42_sa_rush,
		pl42_sa_cut,
		pl42_sa_chain,
		pl42_chouhatsu,
		pl42_ex,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			The slash, 236p										*/
/*==============================================================*/
static void pl42_slash( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl42_slash0,
		pl42_slash1,
	} ;

	tbl[w->routine_3]( w ) ;
}

/* another frame and sound when it follows the rush */
static void pl42_slash0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	if( !w->timer0 ){
		switch( w->atck_level ){
		case 2 :
			w->low_atck_flag = 1 ;
			pl_sound_set( w, 25 ) ;
			break ;
		default :
			pl_sound_set( w, 24 ) ;
			break ;
		}
		pl_char_set( w, 2, w->atck_level + 10 ) ;
	}
	else {
		pl_sound_set( w, 25 ) ;
		pl_char_set( w, 2, w->atck_level + 20 ) ;
	}
}

static void pl42_slash1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		pl_nml_set( w ) ;
	}
	else if( w->cg_prm ){
		shl42_ef_set( w, 1, w->cg_prm - 1 ) ;
		w->cg_prm = 0 ;
	}
}

/*==============================================================*/
/*			The rush, 214p, kept up while the punch is held		*/
/*==============================================================*/
static void pl42_rush( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl42_rush0,
		pl42_rush1,
		pl42_rush2,
		pl42_rush3,
		pl42_rush4,
		pl42_rush5,
		pl42_rush6,
		pl42_rush7,
	} ;

	w->push_prio_flag = 1 ;
	tbl[w->routine_3]( w ) ;
}

static void pl42_rush0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	w->rate_x = 0x60000 ;
	w->rate_gx = 0 ;
	if( !w->rl_flag ) w->rate_x = -w->rate_x ;
	switch( w->atck_level ){
	case 0 :
		w->timer0 = 10 ;
		w->timer1 = 60 ;
		break ;
	case 1 :
		w->timer0 = 20 ;
		w->timer1 = 90 ;
		break ;
	case 2 :
		w->timer0 = 30 ;
		w->timer1 = 120 ;
		break ;
	}
	pl_char_set( w, 2, 13 ) ;
}

static void pl42_rush1( PLAYER_WORK *w )
{
	if( !w->cg_type ) pl_move_x( w ) ;
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		if( w->atck_level ){
			if( w->rl_flag ) w->xyz.x.l += 0x120000 ;
			else w->xyz.x.l -= 0x120000 ;
		}
	}
	if( -- w->timer0 == 0 || w->em_dist < 32 ) w->routine_3 ++ ;
	else if( !w->cpu_flag && !( w->pl_sw.now & KEY_PUNCH ) ) w->timer1 = 0 ;
	pl_char_move( w ) ;
}

/* held: on until the time is up; then near, the end; far, a slash */
static void pl42_rush2( PLAYER_WORK *w )
{
	pl_move_x( w ) ;
	if( w->timer1 ) w->timer1 -- ;
	if( !w->cpu_flag ){
		if( !( w->pl_sw.now & KEY_PUNCH ) || !w->timer1 ){
			if( w->em_dist > 32 ){
				w->routine_3 ++ ;
				w->rate_gx = -0x2000 ;
				if( !w->rl_flag ) w->rate_gx = -w->rate_gx ;
				pl_char_set( w, 2, w->atck_level + 14 ) ;
			}
			else {
				w->routine_3 = 5 ;
				w->rate_x = 0xa0000 ;
				w->push_prio_flag = 1 ;
				if( !w->rl_flag ) w->rate_x = -w->rate_x ;
				pl_char_set( w, 2, w->atck_level + 17 ) ;
			}
		}
		else pl_char_move( w ) ;
	}
	else {
		if( w->em_dist > 32 ){
			w->routine_3 ++ ;
			w->rate_gx = -0x2000 ;
			if( !w->rl_flag ) w->rate_gx = -w->rate_gx ;
			pl_char_set( w, 2, w->atck_level + 14 ) ;
		}
		else {
			w->routine_3 = 5 ;
			w->rate_x = 0xa0000 ;
			if( !w->rl_flag ) w->rate_x = -w->rate_x ;
			pl_char_set( w, 2, w->atck_level + 17 ) ;
		}
	}
}

static void pl42_rush3( PLAYER_WORK *w )
{
	pl_move_x( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type ) w->routine_3 ++ ;
	if( w->cg_prm ){
		shl42_ef_set( w, 1, w->cg_prm - 1 ) ;
		w->cg_prm = 0 ;
	}
}

static void pl42_rush4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

static void pl42_rush5( PLAYER_WORK *w )
{
	pl_move_x( w ) ;
	pl_char_move( w ) ;
	if( w->cg_prm ){
		shl42_ef_set( w, 1, w->cg_prm - 1 ) ;
		w->cg_prm = 0 ;
	}
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->rate_x = 0xb0000 ;
		w->rate_gx = -0x8000 ;
		pl_se75_set( w ) ;
	}
}

static void pl42_rush6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move_x_dir( w ) ;
	if( w->rate_x < 0 ){
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
	}
	if( !w->cg_type ) w->routine_3 ++ ;
}

static void pl42_rush7( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->rl_flag = w->rl_waza ;
		pl_nml_set( w ) ;
	}
}

/*==============================================================*/
/*			The kick, 623k										*/
/*==============================================================*/
static void pl42_kick( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl42_kick0,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl42_kick0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 7 ) ;
}

/*==============================================================*/
/*			The counter, 41236k: an attack caught, a throw		*/
/*==============================================================*/
static void pl42_atemi( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl42_atemi0,
		pl42_atemi1,
		pl42_atemi2,
		pl42_atemi3,
		pl42_atemi4,
		pl42_atemi5,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl42_atemi0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 23 ) ;
}

static void pl42_atemi1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

/* an attack caught */
static void pl42_atemi2( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_catch_em_set( w ) ;
	pl_catch_voice_set( w ) ;
	pl_char_set( w, 2, 24 ) ;
	ef_atemi_set( w, -50, 64 ) ;
}

static void pl42_atemi3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		pl_catch_move( w ) ;
	}
}

static void pl42_atemi4( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[] = { 0, 0x80000, 0x100000, 0x200000 } ;
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	w->rate_x = spd_tbl[w->cg_prm] ;
	w->cg_prm = 0 ;
	if( w->rl_flag ) w->rate_x = -w->rate_x ;
	pl_move_x( w ) ;
	pl_catch_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pl_catch_set( w, 49 ) ;
		em->hit_stop = 0 ;
		em->hit_stop2 = 0 ;
	}
}

static void pl42_atemi5( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->rl_flag = w->rl_waza ;
		em->tobi_cnt = 0 ;
		em->muteki_keep_flag = 0 ;
		pl_nml_set( w ) ;
	}
}

/*==============================================================*/
/*			The step, both kicks, then forward or back			*/
/*==============================================================*/
static void pl42_step( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl42_step0,
		pl42_step1,
		pl42_step2,
		pl42_step3,
		pl42_step4,
		pl42_step5,
		pl_sp_end,
	} ;

	w->push_prio_flag = 1 ;
	tbl[w->routine_3]( w ) ;
}

static void pl42_step0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->prio_flag = -1 ;
	pl_char_set( w, 2, 3 ) ;
}

/* a kick pressed with forward runs, with back hops back; the computer's pick is in em_r_buff2 */
static void pl42_step1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else if( !w->cpu_flag ){
		if( !( w->pl_sw.on & KEY_KICK ) ) return ;
		if( ( w->rl_sw.now & KEY_FORWARD ) == KEY_FORWARD ){
			w->routine_3 ++ ;
			w->rate_x = 0x60000 ;
			w->rate_gx = 0 ;
			w->timer0 = 30 ;
			if( !w->rl_flag ) w->rate_x = -w->rate_x ;
			pl_char_set( w, 2, 4 ) ;
			pl_groove_ef_set( w, 6 ) ;
		}
		else if( ( w->rl_sw.now & KEY_BACK ) == KEY_BACK ){
			w->routine_3 = 4 ;
			w->rate_x = -0x48000 ;
			w->rate_gx = 0x1000 ;
			w->rate_y = 0x68000 ;
			w->rate_gy = -0x8000 ;
			if( !w->rl_flag ){
				w->rate_x = -w->rate_x ;
				w->rate_gx = -w->rate_gx ;
			}
			pl_char_set( w, 2, 6 ) ;
			pl_groove_ef_set( w, 6 ) ;
		}
	}
	else {
		switch( w->em_r_buff2 & 15 ){
		case 1 :
			w->routine_3 ++ ;
			w->rate_x = 0x60000 ;
			w->rate_gx = 0 ;
			w->timer0 = 30 ;
			if( !w->rl_flag ) w->rate_x = -w->rate_x ;
			pl_char_set( w, 2, 4 ) ;
			pl_groove_ef_set( w, 6 ) ;
			break ;
		case 2 :
			w->routine_3 = 4 ;
			w->rate_x = -0x48000 ;
			w->rate_gx = 0x1000 ;
			w->rate_y = 0x68000 ;
			w->rate_gy = -0x8000 ;
			if( !w->rl_flag ){
				w->rate_x = -w->rate_x ;
				w->rate_gx = -w->rate_gx ;
			}
			pl_char_set( w, 2, 6 ) ;
			pl_groove_ef_set( w, 6 ) ;
			break ;
		}
	}
}

/* the run, on while forward is held */
static void pl42_step2( PLAYER_WORK *w )
{
	if( w->timer0 ) w->timer0 -- ;
	if( !w->cg_type ) pl_move_x( w ) ;
	pl_char_move( w ) ;
	if( ( w->cpu_flag || ( w->rl_sw.now & KEY_LEVER ) != KEY_FORWARD ) && !w->timer0 ){
		w->routine_3 ++ ;
		w->rate_gx = -0x6000 ;
		if( !w->rl_flag ) w->rate_gx = -w->rate_gx ;
		pl_char_set( w, 2, 5 ) ;
	}
}

static void pl42_step3( PLAYER_WORK *w )
{
	pl_move_x( w ) ;
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

/* the hop back */
static void pl42_step4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
	}
}

static void pl42_step5( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_char_set( w, 0, 17 ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
	else {
		pl_char_move( w ) ;
		if( pl_nml_atck_ck( w ) == 1 ) pl_jump_atck_set( w ) ;
	}
}

/*==============================================================*/
/*			The rushing super combo, 2141236p: a grab, a dash		*/
/*			through and a cut									*/
/*==============================================================*/
static void pl42_sa_rush( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl42_sa_rush0,
		pl42_sa_rush1,
		pl42_sa_rush2,
		pl42_sa_rush3,
		pl42_sa_rush4,
		pl42_sa_rush5,
		pl42_sa_rush6,
		pl42_sa_rush7,
		pl42_sa_rush8,
	} ;

	w->push_prio_flag = 1 ;
	tbl[w->routine_3]( w ) ;
}

static void pl42_sa_rush0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 25 ) ;
}

static void pl42_sa_rush1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 40, 29 ) ;
	}
	pl_char_move( w ) ;
}

static void pl42_sa_rush2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

static void pl42_sa_rush3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->timer0 = 16 ;
		w->att_hit_ok = 0 ;
		w->rate_x = 0x40000 ;
		w->rate_gx = 0x8000 ;
		if( !w->rl_flag ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		shl42_ef_set( w, 1, 6 ) ;
	}
	if( w->cg_type ) w->cg_type = 0 ;
}

/* the grab: the opponent held in front; missed, the end */
static void pl42_sa_rush4( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_move_x( w ) ;
	pl_char_move( w ) ;
	if( w->att_hit_ok == 1 ){
		w->routine_3 ++ ;
		pl_catch_em_set( w ) ;
		w->timer0 = 40 ;
		w->rate_x = 0x10000 ;
		w->rate_gx = 0 ;
		if( !w->rl_flag ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		em->jump_flag = 0 ;
		em->down_flag = 0 ;
		em->stand_flag = 0 ;
		shl42_ef_set( w, 1, 5 ) ;
		pl_char_set( w, 2, w->atck_level + 28 ) ;
		pl_catch_pos_set( w ) ;
		em->xyz.x.w.h = w->xyz.x.w.h ;
		em->xyz.y.w.h = w->xyz.y.w.h = w->ground_y ;
	}
	else if( -- w->timer0 == 0 ){
		w->routine_3 = 7 ;
		w->rate_gx = -0x10000 ;
		if( !w->rl_flag ) w->rate_gx = -w->rate_gx ;
		pl_char_set( w, 2, w->atck_level + 34 ) ;
	}
}

static void pl42_sa_rush5( PLAYER_WORK *w )
{
	pl_move_x( w ) ;
	pl_char_move( w ) ;
	if( -- w->timer0 == 0 ){
		w->routine_3 ++ ;
		w->timer0 = 4 ;
		w->rate_x = 0x120000 ;
		w->rate_gx = 0 ;
		pl_sound_set( w, 45 ) ;
		if( !w->rl_flag ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		pl_char_set( w, 2, w->atck_level + 31 ) ;
	}
}

static void pl42_sa_rush6( PLAYER_WORK *w )
{
	if( w->kabe_flag ) w->rate_x = w->rate_gx = 0 ;
	pl_move_x( w ) ;
	pl_char_move( w ) ;
	if( -- w->timer0 == 0 ){
		w->routine_3 ++ ;
		w->rate_x = 0x90000 ;
		w->rate_gx = -0x8000 ;
		if( !w->rl_flag ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

static void pl42_sa_rush7( PLAYER_WORK *w )
{
	if( w->kabe_flag ) w->rate_x = w->rate_gx = 0 ;
	pl_char_move( w ) ;
	if( w->cg_prm ) pl_move_x( w ) ;
	else w->routine_3 ++ ;
}

static void pl42_sa_rush8( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->rl_flag = w->rl_waza ;
		pl_nml_set( w ) ;
	}
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->dm_rl_keep = 1 ;
		pl_catch_set( w, w->atck_level + 73 ) ;
		shl42_ef_set( w, 3, 0 ) ;
	}
}

/*==============================================================*/
/*			The level 3 cut, 641236p: a grab, the screen dark	*/
/*			and then white, one cut								*/
/*==============================================================*/
static void pl42_sa_cut( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl42_sa_cut0,
		pl42_sa_cut1,
		pl42_sa_cut2,
		pl42_sa_cut3,
		pl42_sa_cut4,
		pl42_sa_cut5,
		pl42_sa_cut6,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl42_sa_cut0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_level = 2 ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 57 ) ;
}

static void pl42_sa_cut1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 40, 29 ) ;
	}
	pl_char_move( w ) ;
}

static void pl42_sa_cut2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		w->att_hit_ok = 0 ;
		pl_sa_atck_set( w ) ;
		shl42_ef_set( w, 1, 4 ) ;
	}
}

/* caught: the screen goes dark and the song quiet; another frame when the cut will win */
static void pl42_sa_cut3( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

#ifndef CVS2_REV2
	pl_char_move( w ) ;
#endif
	if( w->cg_prm && w->att_hit_ok == 1 ){
		w->routine_3 ++ ;
		pl_catch_em_set( w ) ;
		pl_disp_off2() ;
		s3l_vol_set( 0 ) ;
		shl42_ef_set( w, 0, 0 ) ;
		if( dm_ko_ck( w, 69 ) ){
			w->timer1 = 1 ;
			pl_char_set( w, 2, 60 ) ;
		}
		else {
			w->timer1 = 0 ;
			pl_char_set( w, 2, 58 ) ;
		}
		em->jump_flag = 0 ;
		em->down_flag = 0 ;
		em->stand_flag = 0 ;
		pl_catch_move( w ) ;
	}
	else {
#ifdef CVS2_REV2
		pl_char_move( w ) ;
		if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
#else
		if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
		if( w->cg_prm ){
			shl42_ef_set( w, 1, 4 ) ;
			w->cg_prm = 0 ;
		}
#endif
	}
}

static void pl42_sa_cut4( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pl_disp_flash() ;
		w->elem_disp = em->elem_disp = 5 ;
		w->timer0 = 72 ;
	}
}

static void pl42_sa_cut5( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( -- w->timer0 == 0 ){
		w->routine_3 ++ ;
		w->elem_disp = w->em_w->elem_disp = 0 ;
		if( w->timer1 ) pl_char_set( w, 2, 61 ) ;
		else pl_char_set( w, 2, 59 ) ;
		s3l_fade_in_set( 30 ) ;
		pl_disp_flash_end( em ) ;
	}
}

/* the cut: a beaten opponent leaves the fight on its own end */
static void pl42_sa_cut6( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( w->cg_prm ) w->cg_prm = 0 ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		pl_catch_set( w, 69 ) ;
		shl42_ef_set( w, 3, 0 ) ;
		if( em->vitality < 0 ){
			w->routine_0 = PL_FIGHT ;
			w->routine_1 = 4 ;
			w->routine_2 = 2 ;
			w->routine_3 = 5 ;
			w->timer0 = 120 ;
		}
	}
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

/*==============================================================*/
/*			The level 3 chain, 632146k: a dash, then blows by	*/
/*			button												*/
/*==============================================================*/
static void pl42_sa_chain( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl42_sa_chain0,
		pl42_sa_chain1,
		pl42_sa_chain2,
		pl42_sa_chain3,
		pl42_sa_chain4,
		pl42_sa_chain5,
		pl42_sa_chain6,
		pl42_sa_chain7,
		pl42_sa_chain8,
		pl42_sa_chain9,
		pl42_sa_chain10,
		pl42_sa_chain11,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl42_sa_chain0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_level = 2 ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 38 ) ;
}

static void pl42_sa_chain1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 32, 52 ) ;
	}
	pl_char_move( w ) ;
}

static void pl42_sa_chain2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
		w->rate_x = 0x80000 ;
		w->rate_gx = 0 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
		w->timer0 = 72 ;
	}
}

/* the dash, until near; the computer picks the way the chain goes */
static void pl42_sa_chain3( PLAYER_WORK *w )
{
	pl_move_x( w ) ;
	pl_char_move( w ) ;
	if( -- w->timer0 == 0 || w->em_dist < 32 ){
		w->routine_3 ++ ;
		if( w->cpu_flag ) w->timer0 = w->em_r_buff2 & 15 ;
		else w->timer0 = 0 ;
		w->timer1 = 0 ;
		w->rate_x = 0x10000 ;
		w->rate_gx = 0 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
	}
}

/* the next blow */
static void pl42_sa_chain4( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->att_hit_ok = 0 ;
	switch( w->timer0 ){
	case 0 :
		pl_char_set( w, 2, chain0_tbl[w->timer1] ) ;
		break ;
	case 1 :
		pl_char_set( w, 2, chain1_tbl[w->timer1] ) ;
		break ;
	case 2 :
		pl_char_set( w, 2, chain2_tbl[w->timer1] ) ;
		break ;
	}
	w->timer1 ++ ;
}

/* the blow; the computer goes on as it hits */
static void pl42_sa_chain5( PLAYER_WORK *w )
{
	pl_move_x( w ) ;
	pl_char_move( w ) ;
	if( w->cpu_flag && w->att_hit_ok ){
		if( w->timer0 == 0 && w->timer1 == 9 ){
			w->routine_3 = 6 ;
			return ;
		}
		if( w->timer0 == 2 && w->timer1 == 9 ){
			w->routine_3 = 10 ;
			return ;
		}
		switch( w->timer0 ){
		case 0 :
			if( chain0_tbl[w->timer1] != 39 ) w->routine_3 = 4 ;
			break ;
		case 1 :
			if( chain1_tbl[w->timer1] != 39 ) w->routine_3 = 4 ;
			break ;
		case 2 :
			if( chain2_tbl[w->timer1] != 39 ) w->routine_3 = 4 ;
			break ;
		}
	}
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

/* the punch end */
static void pl42_sa_chain6( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0xa0000 ;
	w->rate_gx = 0 ;
	if( !w->rl_flag ) w->rate_x = -w->rate_x ;
	pl_char_set( w, 2, 49 ) ;
}

static void pl42_sa_chain7( PLAYER_WORK *w )
{
	pl_move_x( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->rate_x = 0xb0000 ;
		w->rate_gx = -0x8000 ;
		pl_se75_set( w ) ;
	}
}

static void pl42_sa_chain8( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move_x_dir( w ) ;
	if( w->rate_x < 0 ){
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
	}
	if( !w->cg_type ) w->routine_3 ++ ;
}

static void pl42_sa_chain9( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->rl_flag = w->rl_waza ;
		pl_nml_set( w ) ;
	}
}

/* the kick end */
static void pl42_sa_chain10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 56 ) ;
}

static void pl42_sa_chain11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl42_chouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl42_chouhatsu0,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl42_chouhatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
	pl_chouhatsu_set( w ) ;
	pl_char_set( w, 2, 0 ) ;
}

/*==============================================================*/
/*			Forward with the medium punch and kick				*/
/*==============================================================*/
static void pl42_ex( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl42_ex0,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl42_ex0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 62 ) ;
}

/****************************************************************/
/*			The throws											*/
/****************************************************************/
void pl42_catch( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl42_catch0,
		pl42_catch1,
		pl42_catch2,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl42_catch0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( !w->catch_pk ){
		w->rl_flag ^= 1 ;
		pl_char_set( w, 2, 1 ) ;
	}
	else pl_char_set( w, 2, 2 ) ;
}

static void pl42_catch1( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[] = { 0, 0x80000, 0x100000, 0x200000 } ;
	PLAYER_WORK *em = w->em_w ;

	if( w->cg_type ){
		w->routine_3 ++ ;
		if( !w->catch_pk ) pl_catch_set( w, 44 ) ;
		else {
			pl_catch_set( w, 45 ) ;
#ifdef CVS2_REV2
			vib_req( em->pl_index, 3 ) ;
#endif
			combo_add( w, em ) ;
			em->muteki_keep_flag = 0 ;
		}
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_prm == 119 ){
			w->cg_prm = 0 ;
			ef_at_set( w, -36, 50 ) ;
			pl_se4_set( em ) ;
		}
		w->rate_x = spd_tbl[w->cg_prm] ;
		w->cg_prm = 0 ;
		if( w->rl_flag ) w->rate_x = -w->rate_x ;
		pl_move_x( w ) ;
	}
}

static void pl42_catch2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( !w->catch_pk ) w->rl_flag ^= 1 ;
		pl_nml_set( w ) ;
	}
	else pl_char_move( w ) ;
}
