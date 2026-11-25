/* Blanka (character 07): his win pose, entrance, normal attacks, special moves and super combos, each a
   run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl07_def.h"

static void pl07_t3_0( PLAYER_WORK *w ) ;
static void pl07_t3_1( PLAYER_WORK *w ) ;
static void pl07_t3_2( PLAYER_WORK *w ) ;
static void pl07_t3_3( PLAYER_WORK *w ) ;
static void pl07_appear_0( PLAYER_WORK *w ) ;
static void pl07_appear_1( PLAYER_WORK *w ) ;
static void pl07_atck_p0( PLAYER_WORK *w ) ;
static void pl07_atck_k0( PLAYER_WORK *w ) ;
static void pl07_atck_cp0( PLAYER_WORK *w ) ;
static void pl07_atck_cp1( PLAYER_WORK *w ) ;
static void pl07_atck_ck0( PLAYER_WORK *w ) ;
int pl07_ex_ck( PLAYER_WORK *w ) ;
static int surprise_ck( PLAYER_WORK *w ) ;
static int shout_ck( PLAYER_WORK *w ) ;
static int tropical_ck( PLAYER_WORK *w ) ;
static int gshave_ck( PLAYER_WORK *w ) ;
static int vrolling_ck( PLAYER_WORK *w ) ;
static int rolling_ck( PLAYER_WORK *w ) ;
static int backstep_ck( PLAYER_WORK *w ) ;
static int elec_ck( PLAYER_WORK *w ) ;
static int chouhatsu_ck( PLAYER_WORK *w ) ;
static void pl07_rolling( PLAYER_WORK *w ) ;
static void pl07_backstep( PLAYER_WORK *w ) ;
static void pl07_chouhatsu( PLAYER_WORK *w ) ;
static void pl07_vrolling( PLAYER_WORK *w ) ;
static void pl07_tropical( PLAYER_WORK *w ) ;
static void pl07_elec( PLAYER_WORK *w ) ;
static void pl07_gshave( PLAYER_WORK *w ) ;
static void pl07_shout( PLAYER_WORK *w ) ;
static void pl07_surprise_f( PLAYER_WORK *w ) ;
static void pl07_surprise_b( PLAYER_WORK *w ) ;
static void pl07_ex( PLAYER_WORK *w ) ;
static void pl07_rolling0( PLAYER_WORK *w ) ;
static void pl07_rolling1( PLAYER_WORK *w ) ;
static void pl07_rolling2( PLAYER_WORK *w ) ;
static void pl07_rolling3( PLAYER_WORK *w ) ;
static void pl07_rolling4( PLAYER_WORK *w ) ;
static void pl07_backstep0( PLAYER_WORK *w ) ;
static void pl07_backstep1( PLAYER_WORK *w ) ;
static void pl07_backstep2( PLAYER_WORK *w ) ;
static void pl07_backstep3( PLAYER_WORK *w ) ;
static void pl07_backstep4( PLAYER_WORK *w ) ;
static void pl07_backstep5( PLAYER_WORK *w ) ;
static void pl07_backstep6( PLAYER_WORK *w ) ;
static void pl07_chouhatsu0( PLAYER_WORK *w ) ;
static void pl07_chouhatsu1( PLAYER_WORK *w ) ;
static void pl07_vrolling0( PLAYER_WORK *w ) ;
static void pl07_vrolling1( PLAYER_WORK *w ) ;
static void pl07_vrolling2( PLAYER_WORK *w ) ;
static void pl07_vrolling3( PLAYER_WORK *w ) ;
static void pl07_tropical0( PLAYER_WORK *w ) ;
static void pl07_tropical1( PLAYER_WORK *w ) ;
static void pl07_tropical2( PLAYER_WORK *w ) ;
static void pl07_tropical3( PLAYER_WORK *w ) ;
static void pl07_tropical4( PLAYER_WORK *w ) ;
static void pl07_tropical5( PLAYER_WORK *w ) ;
static void pl07_tropical6( PLAYER_WORK *w ) ;
static void pl07_tropical7( PLAYER_WORK *w ) ;
static void pl07_tropical8( PLAYER_WORK *w ) ;
static void pl07_roll_bound( PLAYER_WORK *w ) ;
static void pl07_vroll_bound( PLAYER_WORK *w ) ;
static void pl07_elec0( PLAYER_WORK *w ) ;
static void pl07_elec1( PLAYER_WORK *w ) ;
static void pl07_elec2( PLAYER_WORK *w ) ;
static void pl07_elec3( PLAYER_WORK *w ) ;
static void pl07_gshave0( PLAYER_WORK *w ) ;
static void pl07_gshave1( PLAYER_WORK *w ) ;
static void pl07_gshave2( PLAYER_WORK *w ) ;
static void pl07_gshave3( PLAYER_WORK *w ) ;
static void pl07_gshave4( PLAYER_WORK *w ) ;
static void pl07_gshave5( PLAYER_WORK *w ) ;
static void pl07_shout0( PLAYER_WORK *w ) ;
static void pl07_shout1( PLAYER_WORK *w ) ;
static void pl07_shout2( PLAYER_WORK *w ) ;
static void pl07_shout3( PLAYER_WORK *w ) ;
static void pl07_surprise_f0( PLAYER_WORK *w ) ;
static void pl07_surprise_f1( PLAYER_WORK *w ) ;
static void pl07_surprise_f2( PLAYER_WORK *w ) ;
static void pl07_surprise_f3( PLAYER_WORK *w ) ;
static void pl07_surprise_f4( PLAYER_WORK *w ) ;
static void pl07_surprise_b0( PLAYER_WORK *w ) ;
static void pl07_surprise_b1( PLAYER_WORK *w ) ;
static void pl07_surprise_b2( PLAYER_WORK *w ) ;
static void pl07_surprise_b3( PLAYER_WORK *w ) ;
static void pl07_ex0( PLAYER_WORK *w ) ;
static void pl07_catch_t0( PLAYER_WORK *w ) ;
static void pl07_catch_t1( PLAYER_WORK *w ) ;
static void pl07_catch_h0( PLAYER_WORK *w ) ;
static void pl07_catch_h1( PLAYER_WORK *w ) ;
static void pl07_catch_h2( PLAYER_WORK *w ) ;
static void pl07_catch_h3( PLAYER_WORK *w ) ;

/****************************************************************/
/*			His effects											*/
/****************************************************************/
void pl07_ef_set( PLAYER_WORK *w )
{
	shl07_ef_init( w ) ;
}

/****************************************************************/
/*			The win pose										*/
/****************************************************************/
void pl07_t3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl07_t3_0,
		pl07_t3_1,
		pl07_t3_2,
		pl07_t3_3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl07_t3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl07_t3_1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl07_t3_2( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, w->win_no + 44 ) ;
}

static void pl07_t3_3( PLAYER_WORK *w )
{
	pl_act_end( w ) ;
}

/****************************************************************/
/*			The entrance										*/
/****************************************************************/
void pl07_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl07_appear_0,
		pl07_appear_1,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl07_appear_0( PLAYER_WORK *w )
{
	if( !Sys->move_stop ){
		if( w->pl_index == Sys->winner ){
			pl_nml_set( w ) ;
			return ;
		}
		w->routine_3 ++ ;
		pl_char_set( w, 0, 36 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl07_appear_1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_0 = 1 ;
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
void pl07_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl07_atck_p0,
		pl_atck_wait,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl07_atck_k0,
		pl_atck_wait,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl07_atck_cp0,
		pl07_atck_cp1,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl07_atck_ck0,
		pl_atck_wait,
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

/* the punches, near and far, and forward with the middle */
static void pl07_atck_p0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_dist < 32 ) no = 0 ;
		else no = 1 ;
		break ;
	case 1 :
		if( w->em_dist < 48 ){
			if( w->atck_sw & ( KEY_FORWARD | KEY_BACK ) ) no = 31 ;
			else no = 2 ;
		}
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
static void pl07_atck_k0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_dist < 48 ) no = 6 ;
		else no = 7 ;
		break ;
	case 1 :
		if( w->em_dist < 50 ) no = 8 ;
		else no = 9 ;
		break ;
	case 2 :
		if( w->em_dist < 52 ) no = 10 ;
		else no = 11 ;
		break ;
	}
	pl_atck_set( w, no ) ;
}

/* the crouching punches; the heavy, forward, slides him on */
static void pl07_atck_cp0( PLAYER_WORK *w )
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
			w->rate_x = 0x90000 ;
			w->rate_gx = -0x9000 ;
			pl_spd_dir_set( w ) ;
			pl_move_x( w ) ;
			pl_atck_set( w, 30 ) ;
		}
		else pl_atck_set( w, 14 ) ;
		break ;
	}
}

static void pl07_atck_cp1( PLAYER_WORK *w )
{
	if( w->cg_type ) pl_move_x( w ) ;
	pl_atck_wait( w ) ;
}

static void pl07_atck_ck0( PLAYER_WORK *w )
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
void pl07_jatck( PLAYER_WORK *w )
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
void pl07_com_ck( PLAYER_WORK *w )
{
	if( gshave_ck( w ) ) return ;
	if( tropical_ck( w ) ) return ;
	if( shout_ck( w ) ) return ;
	if( surprise_ck( w ) ) return ;
	if( vrolling_ck( w ) ) return ;
	if( rolling_ck( w ) ) return ;
	if( backstep_ck( w ) ) return ;
	if( elec_ck( w ) ) return ;
	if( chouhatsu_ck( w ) ) return ;
	if( pl07_ex_ck( w ) ) return ;
}

int pl07_ex_ck( PLAYER_WORK *w )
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

/* the Surprise Forward and Back, two kicks together, by the stick */
static int surprise_ck( PLAYER_WORK *w )
{
	if( com_kk( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		if( w->atck_sw & KEY_BACK ) w->pl_sp_kind = 9 ;
		else w->pl_sp_kind = 8 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 0 ;
		w->atck_level = 0 ;
		return 1 ;
	}
	return 0 ;
}

/* the Shout of Earth: down-back held, down-forward, down-back, up and a punch */
static int shout_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;

	if( com_tame1318p( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Tropical Hazard: back held, then forward, back, forward and a kick */
static int tropical_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( com_tame4646k( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_k( w, cw ) ;
		PL07_LW( w )->hazard_kick = w->pl_sw.chg & KEY_KICK ;
		return 1 ;
	}
	return 0 ;
}

/* the Ground Shave Rolling: back held, then forward, back, forward and a punch */
static int gshave_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( com_tame4646p( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Vertical Rolling: down held, then up and a kick */
static int vrolling_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( com_tame28k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Rolling Attack: back held, then forward and a punch */
static int rolling_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( com_tame46p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Backstep Rolling: back held, then forward and a kick */
static int backstep_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( com_tame46k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Electric Thunder, a punch pressed fast */
static int elec_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( com_renda_p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 5 ;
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
		w->pl_sp_kind = 2 ;
		w->rl_flag = w->rl_waza ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			Which moves can be cancelled into a super combo		*/
/****************************************************************/
int pl07_cancel_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 6 :
	case 7 :
	case 4 :
		if( !w->jump_flag ) return pl_gauge_cancel_ck( w ) ;
		break ;
	case 2 :
	case 8 :
	case 9 :
		w->atck_flag = 0 ;
	case 0 :
	case 1 :
	case 3 :
	case 5 :
		if( !w->jump_flag ) return 1 ;
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl07_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl07_rolling,
		pl07_backstep,
		pl07_chouhatsu,
		pl07_vrolling,
		pl07_tropical,
		pl07_elec,
		pl07_gshave,
		pl07_shout,
		pl07_surprise_f,
		pl07_surprise_b,
		pl07_ex,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/* the computer's are the same */
void pl07_cpu_sp_atck( PLAYER_WORK *w )
{
	pl07_sp_atck( w ) ;
}

/* the Rolling Attack: he rolls forward till he hits, reaches a wall or his time runs out */
static void pl07_rolling( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl07_rolling0,
		pl07_rolling1,
		pl07_rolling2,
		pl07_rolling3,
		pl07_rolling4,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl07_rolling0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->jump_flag = 1 ;
	pl_atck_gauge_add( w, 4 ) ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x60000 ;
		PL07_LW( w )->move_timer = 25 ;
		break ;
	case 1 :
		w->rate_x = 0x80000 ;
		PL07_LW( w )->move_timer = 32 ;
		break ;
	case 2 :
		w->rate_x = 0xa0000 ;
		PL07_LW( w )->move_timer = 40 ;
		break ;
	}
	w->rate_gx = 0 ;
	pl_spd_dir_set( w ) ;
	pl_move_x( w ) ;
	pl_char_set( w, 2, w->atck_level * 2 + 6 ) ;
}

static void pl07_rolling1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
}

static void pl07_rolling2( PLAYER_WORK *w )
{
	if( w->att_hit_ok ){
		w->routine_3 = 3 ;
		pl07_roll_bound( w ) ;
	}
	else {
		if( !( w->kabe_flag & ( 1 << w->rl_flag ) ) && !w->push_flag ){
			PL07_LW( w )->move_timer -- ;
			if( PL07_LW( w )->move_timer > 0 ){
				pl_move_x( w ) ;
				pl_char_move( w ) ;
				return ;
			}
		}
		w->routine_3 = 4 ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level * 2 + 7 ) ;
	}
}

/* bounced back off the opponent */
static void pl07_rolling3( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( w->rate_y < 0 && pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level * 2 + 7 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl07_rolling4( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_crouch_set( w ) ;
	else pl_char_move( w ) ;
}

/* the Backstep Rolling: a hop back, then a roll up and forward */
static void pl07_backstep( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl07_backstep0,
		pl07_backstep1,
		pl07_backstep2,
		pl07_backstep3,
		pl07_backstep4,
		pl07_backstep5,
		pl07_backstep6,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl07_backstep0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->yoke_ng_flag = 0 ;
	w->jump_flag = 1 ;
	pl_atck_gauge_add( w, 4 ) ;
	w->rate_x = -0x50000 ;
	w->rate_gx = 0x3000 ;
	w->rate_y = 0x30000 ;
	w->rate_gy = -0x7000 ;
	pl_spd_dir_set( w ) ;
	pl_move_x( w ) ;
	pl_char_set( w, 2, w->atck_level * 2 + 21 ) ;
}

static void pl07_backstep1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->cg_type = 0 ;
		ef_hop_set( w ) ;
	}
}

static void pl07_backstep2( PLAYER_WORK *w )
{
	if( !w->cg_type ) pl_char_move( w ) ;
	pl_move( w ) ;
	if( w->rate_y < 0 && pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		w->cg_ctr = 1 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
}

static void pl07_backstep3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_hop_set( w ) ;
		w->cg_type = 0 ;
		w->xyz.y.w.h = 40 ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0x58000 ;
			w->rate_gx = -0x1c00 ;
			w->rate_y = 0x60000 ;
			w->rate_gy = -0x6800 ;
			break ;
		case 1 :
			w->rate_x = 0x74000 ;
			w->rate_gx = -0x2600 ;
			w->rate_y = 0x80000 ;
			w->rate_gy = -0x7e00 ;
			break ;
		case 2 :
			w->rate_x = 0x90000 ;
			w->rate_gx = -0x3000 ;
			w->rate_y = 0xa0000 ;
			w->rate_gy = -0x9400 ;
			break ;
		}
		pl_spd_dir_set( w ) ;
	}
}

static void pl07_backstep4( PLAYER_WORK *w )
{
	if( w->att_hit_ok ){
		w->routine_3 = 5 ;
		w->rate_x = -0x20000 ;
		w->rate_gx = 0x400 ;
		w->rate_y = 0x48000 ;
		w->rate_gy = -0x5000 ;
		pl_spd_dir_set( w ) ;
	}
	else pl07_backstep5( w ) ;
}

static void pl07_backstep5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move( w ) ;
	if( w->rate_y < 0 && pl_land_ck( w ) == 1 ){
		w->routine_3 = 6 ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		w->cg_ctr = 1 ;
		PL07_LW( w )->move_timer = 0 ;
		pl_char_set( w, 2, w->atck_level * 2 + 7 ) ;
	}
}

static void pl07_backstep6( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else pl_char_move( w ) ;
}

/* the taunt */
static void pl07_chouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl07_chouhatsu0,
		pl07_chouhatsu1,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl07_chouhatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	pl_chouhatsu_set( w ) ;
	PL07_LW( w )->move_timer = 2 ;
	pl_char_set( w, 2, 50 ) ;
}

static void pl07_chouhatsu1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_type = 0 ;
		if( !PL07_LW( w )->move_timer -- ) pl_nml_set( w ) ;
	}
	pl_char_move( w ) ;
}

/* the Vertical Rolling: a roll straight up, then down */
static void pl07_vrolling( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl07_vrolling0,
		pl07_vrolling1,
		pl07_vrolling2,
		pl07_vrolling3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl07_vrolling0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->jump_flag = 1 ;
	ef_hop_set( w ) ;
	pl_atck_gauge_add( w, 4 ) ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x40000 ;
		w->rate_gx = -0x4000 ;
		w->rate_y = 0x88000 ;
		w->rate_gy = -0x8000 ;
		break ;
	case 1 :
		w->rate_x = 0xc0000 ;
		w->rate_gx = -0xa000 ;
		w->rate_y = 0xb4000 ;
		w->rate_gy = -0xb400 ;
		break ;
	case 2 :
		w->rate_x = 0x140000 ;
		w->rate_gx = -0x10000 ;
		w->rate_y = 0xe0000 ;
		w->rate_gy = -0xe800 ;
		break ;
	}
	pl_spd_dir_set( w ) ;
	pl_move_x( w ) ;
	pl_sound_set( w, 25 ) ;
	pl_char_set( w, 2, w->atck_level * 2 + 27 ) ;
}

static void pl07_vrolling1( PLAYER_WORK *w )
{
	if( w->att_hit_ok ){
		w->routine_3 = 2 ;
		pl07_vroll_bound( w ) ;
	}
	else {
		pl_move( w ) ;
		if( w->rate_y < 0 ){
			w->routine_3 ++ ;
			w->rate_gx = 0 ;
			w->rate_x = 0 ;
			w->rate_y = 0 ;
			w->rate_gy = -0x7000 ;
			pl_spd_dir_set( w ) ;
			pl_move_x( w ) ;
			pl_char_set( w, 2, w->atck_level * 2 + 28 ) ;
		}
		else pl_char_move( w ) ;
	}
}

static void pl07_vrolling2( PLAYER_WORK *w )
{
	if( w->cg_type ){
		pl_move( w ) ;
		if( pl_land_ck( w ) == 1 ){
			w->routine_3 ++ ;
			w->jump_flag = 0 ;
			pl_floor_set( w ) ;
			pl_land_se_set( w ) ;
			pl_land_ef_set( w, 0, 0 ) ;
			pl_char_set( w, 2, w->atck_level + 33 ) ;
		}
		else pl_char_move( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl07_vrolling3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_crouch_set( w ) ;
	else pl_char_move( w ) ;
}

/* the Tropical Hazard: a roll along the ground, held on by the command's kicks, then up at the opponent */
static void pl07_tropical( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl07_tropical0,
		pl07_tropical1,
		pl07_tropical2,
		pl07_tropical3,
		pl07_tropical4,
		pl07_tropical5,
		pl07_tropical6,
		pl07_tropical7,
		pl07_tropical8,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl07_tropical0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->stand_flag = 0 ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level * 2 + 51 ) ;
}

static void pl07_tropical1( PLAYER_WORK *w )
{
	if( w->cg_type < 0 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -32, 40 ) ;
	}
	pl_char_move( w ) ;
}

static void pl07_tropical2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type >= 0 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

static void pl07_tropical3( PLAYER_WORK *w )
{
	if( !w->cg_prm ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0 ;
			w->rate_y = 0x60000 ;
			break ;
		case 1 :
			w->rate_x = 0x8000 ;
			w->rate_y = 0x80000 ;
			break ;
		case 2 :
			w->rate_x = 0x10000 ;
			w->rate_y = 0xa0000 ;
			break ;
		}
		w->rate_gx = 0 ;
		w->rate_gy = -0xa800 ;
		pl_spd_dir_set( w ) ;
		pl_move_x( w ) ;
		pl_se_set( w, 61 ) ;
		pl_sound_set( w, 27 ) ;
	}
	pl_char_move( w ) ;
}

static void pl07_tropical4( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		w->timer0 = 90 ;
		pl_floor_set( w ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
	pl_char_move( w ) ;
}

/* held while the command's kicks are, up to 90 frames; the longer, the faster the roll */
static void pl07_tropical5( PLAYER_WORK *w )
{
	Sint8 ctr, type ;

	pl_char_move( w ) ;
	if( !w->push_flag && !w->cpu_flag && w->rl_sw.now & PL07_LW( w )->hazard_kick ){
		w->timer0 -- ;
		if( w->timer0 > 0 ){
			if( w->timer0 & 15 ){
				/* nothing between the sixteenths */
			}
			return ;
		}
	}
	w->routine_3 ++ ;
	pl_se_set( w, 48 ) ;
	pl_sound_set( w, 24 ) ;
	w->rl_flag = w->rl_waza ;
	w->att_hit_ok = 0 ;
	w->rate_gy = 0 ;
	w->rate_y = 0 ;
	ctr = w->cg_ctr ;
	type = w->cg_type ;
	pl_char_set( w, 2, w->atck_level * 2 + 52 ) ;
	w->cg_adrs += type ;
	w->cg_ctr = ctr ;
	w->timer1 = w->atck_level + 1 ;
	if( w->timer0 > 60 ){
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0x70000 ;
			break ;
		case 1 :
			w->rate_x = 0x90000 ;
			break ;
		case 2 :
			w->rate_x = 0xc0000 ;
			break ;
		}
	}
	else if( w->timer0 > 30 ){
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0x80000 ;
			break ;
		case 1 :
			w->rate_x = 0xa0000 ;
			break ;
		case 2 :
			w->rate_x = 0xd0000 ;
			break ;
		}
	}
	else {
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0x90000 ;
			break ;
		case 1 :
			w->rate_x = 0xb0000 ;
			break ;
		case 2 :
			w->rate_x = 0xe0000 ;
			break ;
		}
	}
	w->rate_gx = -0x1000 ;
	pl_spd_dir_set( w ) ;
	pl_move_x( w ) ;
	w->timer0 = 30 ;
}

/* the roll: it bounces off the opponent for each hit it has left, and ends at a wall or in time */
static void pl07_tropical6( PLAYER_WORK *w )
{
	Sint8 end = 0 ;

	if( w->kabe_flag & ( 1 << w->rl_flag ) ) end = 1 ;
	else {
		w->timer0 -- ;
		if( w->timer0 <= 0 ) end = 1 ;
		else {
			if( w->att_hit_ok ){
				w->att_hit_ok = 0 ;
				w->timer1 -- ;
				if( w->timer1 < 0 ){
					w->routine_3 = 7 ;
					w->hit_end_flag = 1 ;
					w->jump_flag = 1 ;
					pl07_roll_bound( w ) ;
					pl_char_move( w ) ;
					return ;
				}
			}
			pl_move_x( w ) ;
			pl_char_move( w ) ;
		}
	}
	if( end ){
		w->routine_3 = 8 ;
		w->timer0 = 14 ;
		pl_char_set( w, 2, w->atck_level * 2 + 7 ) ;
	}
}

static void pl07_tropical7( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		w->timer0 = 4 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level * 2 + 7 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl07_tropical8( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->timer0 -- ;
		if( w->timer0 <= 0 ) pl_crouch_set( w ) ;
	}
}

/* the Electric Thunder: it goes on while a punch is held, at the strongest punch held */
static void pl07_elec( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl07_elec0,
		pl07_elec1,
		pl07_elec2,
		pl07_elec3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl07_elec0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->stand_flag = 0 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 12 ) ;
}

static void pl07_elec1( PLAYER_WORK *w )
{
	if( !w->cg_type ) pl_char_move( w ) ;
	else {
		w->routine_3 ++ ;
		w->timer0 = 15 ;
		PL07_LW( w )->keep_flag = 0 ;
		switch( w->atck_level ){
		case 0 :
			PL07_LW( w )->thunder_btn = 0x100 ;
			break ;
		case 1 :
			PL07_LW( w )->thunder_btn = 0x200 ;
			break ;
		case 2 :
			PL07_LW( w )->thunder_btn = 0x400 ;
			break ;
		}
	}
}

static void pl07_elec2( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( !w->cpu_flag ) PL07_LW( w )->punch_on = w->rl_sw.on & KEY_PUNCH ;
	if( em->vitality < 0 || w->cpu_flag != 0 || Sys->fight_stop != 0 || Sys->time_over != 0 || Sys->join_flag != 0 ) PL07_LW( w )->punch_on = 0 ;
	if( w->cpu_flag ){
		if( w->cg_end_flag < 0 ){
			w->routine_3 ++ ;
			pl_sound53_set( w ) ;
			switch( PL07_LW( w )->thunder_btn ){
			case 0x100 :
				pl_char_set( w, 2, 18 ) ;
				break ;
			case 0x200 :
				pl_char_set( w, 2, 19 ) ;
				break ;
			case 0x400 :
				pl_char_set( w, 2, 20 ) ;
				break ;
			}
		}
	}
	else {
		if( !PL07_LW( w )->punch_on ){
			if( -- w->timer0 <= 0 ){
				w->routine_3 ++ ;
				pl_sound53_set( w ) ;
				switch( PL07_LW( w )->thunder_btn ){
				case 0x100 :
					pl_char_set( w, 2, 18 ) ;
					break ;
				case 0x200 :
					pl_char_set( w, 2, 19 ) ;
					break ;
				case 0x400 :
					pl_char_set( w, 2, 20 ) ;
					break ;
				}
			}
		}
		else {
			w->yoke_ng_flag = 1 ;
			PL07_LW( w )->keep_flag = 1 ;
			if( ( PL07_LW( w )->punch_on & 0x100 ) == 0x100 ){
				w->timer0 = 16 ;
				PL07_LW( w )->thunder_btn = 0x100 ;
			}
			if( ( PL07_LW( w )->punch_on & 0x200 ) == 0x200 ){
				w->timer0 = 14 ;
				PL07_LW( w )->thunder_btn = 0x200 ;
			}
			if( ( PL07_LW( w )->punch_on & 0x400 ) == 0x400 ){
				w->timer0 = 12 ;
				PL07_LW( w )->thunder_btn = 0x400 ;
			}
		}
		if( w->cg_end_flag < 0 && PL07_LW( w )->keep_flag ){
			PL07_LW( w )->keep_flag = 0 ;
			switch( PL07_LW( w )->thunder_btn ){
			case 0x100 :
				pl_char_set( w, 2, 15 ) ;
				break ;
			case 0x200 :
				pl_char_set( w, 2, 16 ) ;
				break ;
			case 0x400 :
				pl_char_set( w, 2, 17 ) ;
				break ;
			}
		}
	}
}

static void pl07_elec3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

/* the Ground Shave Rolling: a roll along the ground, its sparks shown as it goes */
static void pl07_gshave( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl07_gshave0,
		pl07_gshave1,
		pl07_gshave2,
		pl07_gshave3,
		pl07_gshave4,
		pl07_gshave5,
		pl07_rolling4,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl07_gshave0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->jump_flag = 1 ;
	w->timer0 = 30 ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x80000 ;
		break ;
	case 1 :
		w->rate_x = 0xa0000 ;
		break ;
	case 2 :
		w->rate_x = 0xc0000 ;
		break ;
	}
	w->rate_gx = 0 ;
	pl_spd_dir_set( w ) ;
	pl_move_x( w ) ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 69 ) ;
}

static void pl07_gshave1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -16, 48 ) ;
	}
}

static void pl07_gshave2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

static void pl07_gshave3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_ctr = 1 ;
		shl07_ef_set( w, 0 ) ;
		pl_sound_set( w, 24 ) ;
		pl_sound_set( w, 41 ) ;
		ef_dir_set( w, w->rl_flag ) ;
	}
}

/* the roll: its frames set off the sparks, and it ends at a wall, in time or bouncing off the opponent */
static void pl07_gshave4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move_x( w ) ;
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		shl07_ef_set( w, 1 ) ;
	}
	if( w->cg_type == 3 ){
		w->cg_type = 0 ;
		shl07_ef_set( w, 2 ) ;
	}
	if( w->cg_type == 4 ){
		w->cg_type = 0 ;
		shl07_ef_set( w, 3 ) ;
	}
	if( w->kabe_flag & ( 1 << w->rl_flag ) || -- w->timer0 == 0 ){
		w->routine_3 = 6 ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 0, 17 ) ;
	}
	else {
		if( w->att_hit_ok ){
			w->routine_3 = 5 ;
			pl07_roll_bound( w ) ;
			pl_char_set( w, 2, w->atck_level + 75 ) ;
		}
	}
}

static void pl07_gshave5( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 78 ) ;
	}
	pl_char_move( w ) ;
}

/* the Shout of Earth: its hits are counted down as they land, and the buttons keep it on */
static void pl07_shout( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl07_shout0,
		pl07_shout1,
		pl07_shout2,
		pl07_shout3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl07_shout0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 63 ) ;
}

static void pl07_shout1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_flash_set( w, 8, 104 ) ;
	}
}

static void pl07_shout2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->timer0 = 50 ;
		switch( w->atck_level ){
		case 0 :
			w->timer1 = 6 ;
			break ;
		case 1 :
			w->timer1 = 10 ;
			break ;
		case 2 :
			w->timer1 = 14 ;
			break ;
		}
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
		pl_sound_set( w, 57 ) ;
	}
}

static void pl07_shout3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	/* a player's button press (not the CPU's) moves the shout on again */
	if( w->cpu_flag ) goto skip ;
	if( w->pl_sw.chg & KEY_BUTTON ){
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
skip :
	if( w->att_hit_ok ){
		w->att_hit_ok = 0 ;
		w->timer1 -- ;
	}
	w->timer0 -- ;
	if( w->timer0 <= 0 || !w->timer1 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 66 ) ;
		pl_sound53_set( w ) ;
	}
}

/* the Surprise Forward: a hop forward */
static void pl07_surprise_f( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl07_surprise_f0,
		pl07_surprise_f1,
		pl07_surprise_f2,
		pl07_surprise_f3,
		pl07_surprise_f4,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl07_surprise_f0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->stand_flag = 0 ;
	w->atck_flag = 0 ;
	pl_char_set( w, 2, 2 ) ;
}

static void pl07_surprise_f1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_hop_set( w ) ;
		pl_se_set( w, 59 ) ;
		w->rate_x = 0x70000 ;
		w->rate_gx = -0x1000 ;
		w->rate_y = 0x40000 ;
		w->rate_gy = -0x7000 ;
		pl_spd_dir_set( w ) ;
		pl_move_x( w ) ;
	}
}

static void pl07_surprise_f2( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 3 ) ;
	}
}

static void pl07_surprise_f3( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_land_se_set( w ) ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
}

static void pl07_surprise_f4( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->rl_flag = w->rl_waza ;
		pl_crouch_set( w ) ;
	}
	else pl_char_move( w ) ;
}

/* the Surprise Back: a hop back */
static void pl07_surprise_b( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl07_surprise_b0,
		pl07_surprise_b1,
		pl07_surprise_b2,
		pl07_surprise_b3,
		pl07_surprise_f4,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl07_surprise_b0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->stand_flag = 0 ;
	w->atck_flag = 0 ;
	pl_char_set( w, 2, 4 ) ;
}

static void pl07_surprise_b1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_hop_set( w ) ;
		pl_se_set( w, 59 ) ;
		w->rate_x = -0x90000 ;
		w->rate_gx = 0x2000 ;
		w->rate_y = 0x40000 ;
		w->rate_gy = -0x7000 ;
		pl_spd_dir_set( w ) ;
		pl_move_x( w ) ;
	}
}

static void pl07_surprise_b2( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		w->rate_x = -0x10000 ;
		w->rate_gx = 0x1000 ;
		pl_spd_dir_set( w ) ;
		pl_move_x( w ) ;
		pl_char_set( w, 2, 5 ) ;
	}
}

static void pl07_surprise_b3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_land_se_set( w ) ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
}

/* a roll bounces back off the opponent */
static void pl07_roll_bound( PLAYER_WORK *w )
{
	w->bound_flag = 1 ;
	w->rate_x = -0x28000 ;
	w->rate_gx = 0 ;
	w->rate_y = 0x90000 ;
	w->rate_gy = -0x8000 ;
	pl_spd_dir_set( w ) ;
}

static void pl07_vroll_bound( PLAYER_WORK *w )
{
	w->bound_flag = 1 ;
	w->rate_x = -0x20000 ;
	w->rate_gx = 0 ;
	w->rate_y = 0x90000 ;
	w->rate_gy = -0x8000 ;
	pl_spd_dir_set( w ) ;
}

/* the EX move */
static void pl07_ex( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl07_ex0,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl07_ex0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 82 ) ;
}

/****************************************************************/
/*			The throws: the bite he holds, and one behind		*/
/****************************************************************/
void pl07_catch( PLAYER_WORK *w )
{
	static void ( *t_tbl[] )( PLAYER_WORK *w ) = {
		pl07_catch_t0,
		pl07_catch_t1,
		pl_sp_end,
	} ;
	static void ( *h_tbl[] )( PLAYER_WORK *w ) = {
		pl07_catch_h0,
		pl07_catch_h1,
		pl07_catch_h2,
		pl07_catch_h3,
	} ;

	if( !w->catch_pk ){
		h_tbl[w->routine_3]( w ) ;
		pl_catch_pos_set( w ) ;
	}
	else {
		t_tbl[w->routine_3]( w ) ;
		if( w->cg_type == 2 ) pl_catch_pos_set( w ) ;
		else pl_catch_move( w ) ;
	}
}

/* the computer's are the same */
void pl07_cpu_catch( PLAYER_WORK *w )
{
	pl07_catch( w ) ;
}

/* the throw behind: he turns and slides back with the opponent */
static void pl07_catch_t0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = ( w->rl_flag + 1 ) & 1 ;
	w->rl_waza = ( w->rl_waza + 1 ) & 1 ;
	pl_char_set( w, 2, 81 ) ;
	w->rate_x = -0x40000 ;
	w->rate_gx = 0 ;
	pl_spd_dir_set( w ) ;
	pl_move_x( w ) ;
	w->timer = 120 ;
}

static void pl07_catch_t1( PLAYER_WORK *w )
{
	if( w->cg_type != 2 ){
		pl_move_x( w ) ;
		pl_floor_set( w ) ;
	}
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		pl_catch_set( w, 93 ) ;
		pl_sound_set( w, 9 ) ;
	}
	else pl_char_move( w ) ;
}

/* the bite: held till the opponent breaks out or is out, then let go */
static void pl07_catch_h0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer = 180 ;
	w->timer0 = 0 ;
	pl_char_set( w, 2, 0 ) ;
	pl07_catch_h1( w ) ;
}

static void pl07_catch_h1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		if( !w->timer0 ){
			w->timer0 ++ ;
			ef_at_set( w, -48, 72 ) ;
			if( pl_catch_hold_hit_set( w, 91 ) == 1 || em->vitality <= 0 ){
				w->routine_3 ++ ;
				pl_char_set( w, 2, 1 ) ;
				return ;
			}
		}
		else {
			ef_at_set( w, -48, 72 ) ;
			if( pl_catch_hold_hit_set( w, 92 ) == 1 || em->vitality <= 0 ){
				w->routine_3 ++ ;
				pl_char_set( w, 2, 1 ) ;
				return ;
			}
		}
	}
	pl_catch_renda_move( w ) ;
	if( w->timer0 && pl_catch_escape_ck( w, em ) == 1 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 1 ) ;
	}
}

static void pl07_catch_h2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		pl_catch_set( w, 39 ) ;
		ef_at_set( w, -48, 72 ) ;
	}
}

static void pl07_catch_h3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		pl_nml_set( w ) ;
		return ;
	}
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		pl_floor_set( w ) ;
	}
}
