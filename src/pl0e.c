/* Morrigan (character 14): her win poses, entrances, normal attacks, special moves, supers and
   throws, as the per-fighter tables call them. */
#include "player.h"
#include "pl0e_def.h"

static void pl0e_win0( PLAYER_WORK *w ) ;
static void pl0e_win1( PLAYER_WORK *w ) ;
static void pl0e_win2( PLAYER_WORK *w ) ;
static void pl0e_win_char_move( PLAYER_WORK *w ) ;
static void pl0e_win3( PLAYER_WORK *w ) ;
static void pl0e_appear0( PLAYER_WORK *w ) ;
static void pl0e_appear2( PLAYER_WORK *w ) ;
static void pl14_appear_2( PLAYER_WORK *w ) ;
static void pl0e_nml_p00( PLAYER_WORK *w ) ;
static void pl0e_nml_k00( PLAYER_WORK *w ) ;
static void pl0e_sit_p00( PLAYER_WORK *w ) ;
static void pl0e_sit_k00( PLAYER_WORK *w ) ;
static void pl0e_jatck00( PLAYER_WORK *w ) ;
static void pl0e_jatck01( PLAYER_WORK *w ) ;
static void pl0e_jatck02( PLAYER_WORK *w ) ;
static void pl0e_jatck03( PLAYER_WORK *w ) ;
int cmd_gc0e_ck( PLAYER_WORK *w ) ;
static int cmd_esfist_ck( PLAYER_WORK *w ) ;
static int cmd_esblade_ck( PLAYER_WORK *w ) ;
static int cmd_vector_ck( PLAYER_WORK *w ) ;
static int cmd_val_ck( PLAYER_WORK *w ) ;
static int cmd_blade_ck( PLAYER_WORK *w ) ;
static int cmd_fist_ck( PLAYER_WORK *w ) ;
static int dummy0_ck( PLAYER_WORK *w ) ;
static int cmd_dark_ck( PLAYER_WORK *w ) ;
static int dummy1_ck( PLAYER_WORK *w ) ;
static int cmd_provoke_ck( PLAYER_WORK *w ) ;
static void pl0e_sp00( PLAYER_WORK *w ) ;
static void pl0e_sp000( PLAYER_WORK *w ) ;
static void pl0e_sp001( PLAYER_WORK *w ) ;
static void pl0e_sp002( PLAYER_WORK *w ) ;
static void pl0e_sp003( PLAYER_WORK *w ) ;
static void pl0e_sp09( PLAYER_WORK *w ) ;
static void pl0e_sp090( PLAYER_WORK *w ) ;
static void pl0e_sp091( PLAYER_WORK *w ) ;
static void pl0e_sp092( PLAYER_WORK *w ) ;
static void pl0e_sp093( PLAYER_WORK *w ) ;
static void pl0e_sp094( PLAYER_WORK *w ) ;
static void pl0e_sp01( PLAYER_WORK *w ) ;
static void pl0e_sp010( PLAYER_WORK *w ) ;
static void pl0e_sp011( PLAYER_WORK *w ) ;
static void pl0e_sp02( PLAYER_WORK *w ) ;
static void pl0e_sp020( PLAYER_WORK *w ) ;
static void pl0e_sp021( PLAYER_WORK *w ) ;
static void pl0e_sp022( PLAYER_WORK *w ) ;
static void pl0e_sp03( PLAYER_WORK *w ) ;
static void pl0e_sp030( PLAYER_WORK *w ) ;
static void pl0e_sp031( PLAYER_WORK *w ) ;
static void pl0e_sp032( PLAYER_WORK *w ) ;
static void pl0e_sp033( PLAYER_WORK *w ) ;
static void pl0e_sp034( PLAYER_WORK *w ) ;
static void pl0e_sp035( PLAYER_WORK *w ) ;
static void pl0e_sp04( PLAYER_WORK *w ) ;
static void pl0e_sp040( PLAYER_WORK *w ) ;
static void pl0e_sp041( PLAYER_WORK *w ) ;
static void pl0e_sp042( PLAYER_WORK *w ) ;
static void pl0e_sp04c( PLAYER_WORK *w ) ;
static void pl0e_sp043( PLAYER_WORK *w ) ;
static void pl0e_sp044( PLAYER_WORK *w ) ;
static void pl0e_sp045( PLAYER_WORK *w ) ;
static void pl0e_sp046( PLAYER_WORK *w ) ;
static void pl0e_sp047( PLAYER_WORK *w ) ;
static void pl0e_sp048( PLAYER_WORK *w ) ;
static void pl0e_sp049( PLAYER_WORK *w ) ;
static void pl0e_sp04a( PLAYER_WORK *w ) ;
static void pl14_sdive( PLAYER_WORK *w ) ;
static void pl0e_sp050( PLAYER_WORK *w ) ;
static void pl0e_sp051( PLAYER_WORK *w ) ;
static void pl0e_sp052( PLAYER_WORK *w ) ;
static void pl14_illusion( PLAYER_WORK *w ) ;
static void pl0e_sp060( PLAYER_WORK *w ) ;
static void pl0e_sp061( PLAYER_WORK *w ) ;
static void pl0e_sp06105( PLAYER_WORK *w ) ;
static void pl0e_sp062( PLAYER_WORK *w ) ;
static void pl0e_sp063( PLAYER_WORK *w ) ;
static void pl0e_sp064( PLAYER_WORK *w ) ;
static void pl0e_sp065( PLAYER_WORK *w ) ;
static void pl14_sa7( PLAYER_WORK *w ) ;
static void pl0e_sp070( PLAYER_WORK *w ) ;
static void pl0e_sp07005( PLAYER_WORK *w ) ;
static void pl0e_sp07006( PLAYER_WORK *w ) ;
static void pl0e_sp071( PLAYER_WORK *w ) ;
static void pl0e_sp072( PLAYER_WORK *w ) ;
static void pl0e_sp073( PLAYER_WORK *w ) ;
static void pl0e_sp074( PLAYER_WORK *w ) ;
static void pl0e_sp075( PLAYER_WORK *w ) ;
static void pl0e_sp076( PLAYER_WORK *w ) ;
static void pl0e_sp077( PLAYER_WORK *w ) ;
static void pl0e_sp0a( PLAYER_WORK *w ) ;
static void pl0e_sp0a0( PLAYER_WORK *w ) ;
static void pl0e_sp0a1( PLAYER_WORK *w ) ;
static void pl0e_sp0a2( PLAYER_WORK *w ) ;
static void pl0e_sp0a3( PLAYER_WORK *w ) ;
static void pl0e_sp0c( PLAYER_WORK *w ) ;
static void pl0e_sp0c5( PLAYER_WORK *w ) ;
static void pl0e_sp0d( PLAYER_WORK *w ) ;
static void pl0e_sp0d0( PLAYER_WORK *w ) ;
static void pl0e_sp0d1( PLAYER_WORK *w ) ;
static void pl0e_sp0d2( PLAYER_WORK *w ) ;
static void pl0e_sp0d3( PLAYER_WORK *w ) ;
static void pl0e_sp0d4( PLAYER_WORK *w ) ;
static void pl0e_sp0d5( PLAYER_WORK *w ) ;
static void pl0e_sp0e( PLAYER_WORK *w ) ;
static void pl0e_sp0e0( PLAYER_WORK *w ) ;
static void pl0e_sp0e1( PLAYER_WORK *w ) ;
static void pl0e_sp0e2( PLAYER_WORK *w ) ;
static void pl0e_sp0e3( PLAYER_WORK *w ) ;
static void pl0e_sp0e4( PLAYER_WORK *w ) ;
static void pl0e_sp0e5( PLAYER_WORK *w ) ;
static Uint8 pl0e_land_sub( PLAYER_WORK *w ) ;
static void rate0e_run0( PLAYER_WORK *w ) ;
static void rate0e_run1( PLAYER_WORK *w ) ;
static void rate0e_run2( PLAYER_WORK *w ) ;
static void rate0e_run3( PLAYER_WORK *w ) ;
static void pl14_dash4( PLAYER_WORK *w ) ;
static void rate0e_run5( PLAYER_WORK *w ) ;
static void rate0e_plus_fall_set( PLAYER_WORK *w ) ;
static void pl14_dash_drop( PLAYER_WORK *w ) ;
static void rate0e_land_set( PLAYER_WORK *w ) ;
static void pl0e_nage00( PLAYER_WORK *w ) ;
static void pl0e_nage01( PLAYER_WORK *w ) ;
static void pl0e_nage02( PLAYER_WORK *w ) ;
static void pl0e_nage10( PLAYER_WORK *w ) ;
static void pl0e_nage11( PLAYER_WORK *w ) ;
static void pl0e_nage12( PLAYER_WORK *w ) ;
static void pl0e_nage13( PLAYER_WORK *w ) ;
static void pl0e_nage14( PLAYER_WORK *w ) ;
static void pl0e_jnage0( PLAYER_WORK *w ) ;
static void pl0e_jnage4( PLAYER_WORK *w ) ;
static void pl0e_jnage5( PLAYER_WORK *w ) ;


void pl14_cpu_sp_atck( PLAYER_WORK *w ) ;


/****************************************************************/
/*			Her effects: the bats								*/
/****************************************************************/
void pl0e_init( PLAYER_WORK *w )
{
	Uint8 i ;

	w->blade_flag = 1 ;
	for( i = 0 ; i < 4 ; i ++ ) pl0e_bat_set( w, i ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl0e_win( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0e_win0,
		pl0e_win1,
		pl0e_win2,
		pl0e_win3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl0e_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl0e_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by win_no, and her bats */
static void pl0e_win2( PLAYER_WORK *w )
{
	static Uint8 tbl[] = { 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3 } ;
	Uint8 i ;

	w->routine_3 ++ ;
	pl_char_set( w, 0, tbl[w->win_no] + 44 ) ;
	w->rate_x = w->rate_gx = 0 ;
	w->rate_y = w->rate_gy = 0 ;
	PL0E_LW( w )->win_step = 0 ;
	for( i = 4 ; i < 8 ; i ++ ) pl0e_bat_set( w, i ) ;
}

static void pl0e_win_char_move( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

/* pose 3 flies up, then hangs there */
static void pl0e_win3( PLAYER_WORK *w )
{
	if( w->win_no == 3 ){
		switch( PL0E_LW( w )->win_step ){
		case 0 :
			if( w->cg_end_flag ){
				PL0E_LW( w )->win_step ++ ;
				w->timer1 = 48 ;
				w->rate_x = w->rate_gx = 0 ;
				w->rate_y = 0x14000 ;
				w->rate_gy = -0x600 ;
			}
			pl_jump_sub( w ) ;
			if( 0 ) ;	/* left out of the build */
			break ;
		case 1 :
			w->timer1 -- ;
			if( w->timer1 <= 0 ) PL0E_LW( w )->win_step ++ ;
			pl_jump_sub( w ) ;
			break ;
		case 2 :
			break ;
		default :
			goto end ;
		}
	}
	pl0e_win_char_move( w ) ;
	return ;
end :
	;
}

/****************************************************************/
/*			The entrance										*/
/****************************************************************/
void pl0e_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0e_appear0,
		pl0e_appear2,
		pl14_appear_2,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl0e_appear0( PLAYER_WORK *w )
{
	Uint8 i ;

	if( w->pl_index == Sys->winner ){
		pl_to_normal( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	for( i = 4 ; i < 8 ; i ++ ) pl0e_bat_set( w, i ) ;
	pl_char_set( w, 0, 36 ) ;
	w->timer0 = 30 ;
}

static void pl0e_appear2( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->disp_flag = 1 ;
	pl14_appear_2( w ) ;
}

/* a word as the frames ask */
static void pl14_appear_2( PLAYER_WORK *w )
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
		if( w->cg_type ){
			w->cg_type = 0 ;
			if( Rnd() & 1 ) pl_speech( w, 0 ) ;
			else pl_speech( w, 1 ) ;
		}
	}
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl0e_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl0e_nml_p00,
		pl_atck_move,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl0e_nml_k00,
		pl_atck_move,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl0e_sit_p00,
		pl_atck_move,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl0e_sit_k00,
		pl_atck_move,
	} ;
	static void ( *j_tbl[] )( PLAYER_WORK *w ) = {
		pl0e_jatck00,
		pl0e_jatck01,
		pl0e_jatck02,
		pl0e_jatck03,
	} ;

	switch( w->atck_type ){
	case 0 :
		w->stand_flag = 0 ;
		if( !w->atck_pk ) p_tbl[w->routine_3]( w ) ;
		else k_tbl[w->routine_3]( w ) ;
		break ;
	case 1 :
		w->stand_flag = 1 ;
		if( !w->atck_pk ) cp_tbl[w->routine_3]( w ) ;
		else ck_tbl[w->routine_3]( w ) ;
		break ;
	case 2 :
		j_tbl[w->routine_3]( w ) ;
		break ;
	}
}

/* the punches, near or far */
static void pl0e_nml_p00( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_dist < 36 ) no = 0 ;
		else no = 1 ;
		break ;
	case 1 :
		if( w->em_dist < 44 ) no = 2 ;
		else no = 3 ;
		break ;
	case 2 :
		if( w->em_dist < 56 ) no = 4 ;
		else no = 5 ;
		break ;
	}
	pl_atck_nml( w, no ) ;
}

/* the kicks, near or far */
static void pl0e_nml_k00( PLAYER_WORK *w )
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
		if( w->em_dist < 54 ) no = 10 ;
		else no = 11 ;
		break ;
	}
	pl_atck_nml( w, no ) ;
}

static void pl0e_sit_p00( PLAYER_WORK *w )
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

static void pl0e_sit_k00( PLAYER_WORK *w )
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

/* a kick down from the air: her speeds halved, and down faster */
static void pl0e_jatck00( PLAYER_WORK *w )
{
	Sint32 spd ;

	w->routine_3 ++ ;
	w->low_atck_flag = 1 ;
	PL0E_LW( w )->kick_hit_cnt = 0 ;
	w->rate_gy = -0x6800 ;
	w->rate_y /= 2 ;
	w->rate_x /= 2 ;
	spd = -0x10000 ;
	if( w->rate_x >= 0 ){
		if( w->rate_x || !w->rl_flag ) spd = 0x10000 ;
	}
	w->rate_x += spd ;
}

/* landing; three hits bounce her up */
static void pl0e_jatck01( PLAYER_WORK *w )
{
	if( pl0e_land_sub( w ) ){
		w->routine_3 = 3 ;
		w->stand_flag = 0 ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		w->atck_flag = 0 ;
		w->chain_sw = 0 ;
		w->chained_flag = 0 ;
		pl_com_clr( &w->sys_com_w[2] ) ;
		pl_to_clr( w ) ;
		if( w->sjump_flag == -1 ){
			w->sjump_flag = 0 ;
			w->timer = 7 ;
		}
		else {
			w->sjump_flag = 0 ;
			w->timer = 0 ;
		}
		w->atck_flag = 0 ;
		pl_char_set( w, 2, 42 ) ;
	}
	else if( w->att_hit_ok ){
		w->att_hit_ok = 0 ;
		PL0E_LW( w )->kick_hit_cnt ++ ;
		if( PL0E_LW( w )->kick_hit_cnt >= 3 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, 41 ) ;
		}
	}
	else pl_char_move( w ) ;
}

static void pl0e_jatck02( PLAYER_WORK *w )
{
	if( pl0e_land_sub( w ) ){
		w->routine_3 = 3 ;
		w->stand_flag = 0 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		w->jump_flag = 0 ;
		w->atck_flag = 0 ;
		w->chain_sw = 0 ;
		w->chained_flag = 0 ;
		pl_com_clr( &w->sys_com_w[2] ) ;
		pl_to_clr( w ) ;
		if( w->sjump_flag == -1 ){
			w->sjump_flag = 0 ;
			w->timer = 7 ;
		}
		else {
			w->sjump_flag = 0 ;
			w->timer = 0 ;
		}
		w->atck_flag = 0 ;
		pl_char_set( w, 2, 42 ) ;
	}
	else pl_char_move( w ) ;
}

/* the landing, held a while after a hit */
static void pl0e_jatck03( PLAYER_WORK *w )
{
	if( w->timer ) w->timer -- ;
	else if( w->cg_end_flag < 0 ){
		if( pl_sit_ck( w ) == 1 ) pl_to_sit( w ) ;
		else pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

/****************************************************************/
/*			The attacks in the air								*/
/****************************************************************/
void pl0e_jatck_set( PLAYER_WORK *w )
{
	if( w->cpu_flag && w->em_r_buff2 & 0x800 ){
		switch( ( Uint8 )w->em_r_buff2 ){
		case 32 :
			w->pl_sp_kind = 2 ;
			w->routine_0 = 1 ;
			w->routine_1 = 0 ;
			w->routine_2 = 7 ;
			w->routine_3 = 0 ;
			pl14_cpu_sp_atck( w ) ;
			return ;
		}
	}
	w->routine_3 = 3 ;
	if( w->atck_level == 2 && w->atck_pk && w->atck_sw & KEY_DOWN && w->ground_y + 32 < w->xyz.y.w.h ){
		pl_atck_nml( w, 30 ) ;
		w->atck_type = 2 ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 5 ;
		w->routine_3 = 0 ;
		return ;
	}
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
void pl0e_special_ck( PLAYER_WORK *w )
{
	if( cmd_dark_ck( w ) ) return ;
	if( dummy0_ck( w ) ) return ;
	if( cmd_esfist_ck( w ) ) return ;
	if( cmd_esblade_ck( w ) ) return ;
	if( cmd_val_ck( w ) ) return ;
	if( cmd_vector_ck( w ) ) return ;
	if( cmd_blade_ck( w ) ) return ;
	if( cmd_fist_ck( w ) ) return ;
	if( dummy1_ck( w ) ) return ;
	if( cmd_provoke_ck( w ) ) return ;
	if( cmd_gc0e_ck( w ) ) return ;
}

int cmd_gc0e_ck( PLAYER_WORK *w )
{
	if( w->gc_attack_ok == 1 && cmd_gc_check( w ) == 1 && pl_sp_ok_ck3( w ) == 1 ){
		w->pl_sp_kind = 14 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 1 ;
		pl_gc_set( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Finishing Shower, on the ground or in the air */
static int cmd_esfist_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( cmd_23623p_check( w, cw ) == 1 && !w->shot_out_cnt ){
		if( w->jump_flag ){
			if( super_ck( w ) == 1 && super_ok_ck2( w ) == 1 ){
				if( w->routine_2 == 16 ) w->rl_flag = w->rl_waza ;
				pl_super_set( w ) ;
				w->pl_sp_kind = 9 ;
				w->atck_flag = 1 ;
				combo_punch( w, cw ) ;
				return 1 ;
			}
		}
		else if( super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
			pl_super_set( w ) ;
			w->pl_sp_kind = 0 ;
			w->rl_flag = w->rl_waza ;
			w->atck_flag = 1 ;
			combo_punch( w, cw ) ;
			return 1 ;
		}
	}
	return 0 ;
}

static int cmd_esblade_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[13] ;

	if( cmd_23623k_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 13 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int cmd_vector_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( cmd_63214p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int cmd_val_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;

	if( cmd_63214k_check( w, cw ) == 1 && super_ck( w ) == 1 ){
		if( w->jump_flag ){
			if( super_ok_ck2( w ) == 1 ){
				if( w->routine_2 == 16 ) w->rl_flag = w->rl_waza ;
				pl_super_set( w ) ;
				w->pl_sp_kind = 7 ;
				w->atck_flag = 1 ;
				combo_kick( w, cw ) ;
				return 1 ;
			}
		}
		else if( super_ok_ck( w ) == 1 ){
			pl_super_set( w ) ;
			w->pl_sp_kind = 7 ;
			w->rl_flag = w->rl_waza ;
			w->atck_flag = 1 ;
			combo_kick( w, cw ) ;
			return 1 ;
		}
	}
	return 0 ;
}

/* the Shadow Blade */
static int cmd_blade_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( cmd_623p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Soul Fist, on the ground or in the air */
static int cmd_fist_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( cmd_236p_check( w, cw ) == 1 && !w->shot_out_cnt ){
		if( w->jump_flag ){
			if( pl_sp_ok_ck2( w ) == 1 ){
				if( w->routine_2 == 16 ) w->rl_flag = w->rl_waza ;
				pl_special_set( w ) ;
				w->pl_sp_kind = 2 ;
				w->atck_flag = 1 ;
				pl_sp_punch( w, cw ) ;
				return 1 ;
			}
		}
		else if( pl_sp_ok_ck( w ) == 1 ){
			pl_special_set( w ) ;
			w->pl_sp_kind = 1 ;
			w->rl_flag = w->rl_waza ;
			w->atck_flag = 1 ;
			pl_sp_punch( w, cw ) ;
			return 1 ;
		}
	}
	return 0 ;
}

/* no command here: a check turned off */
static int dummy0_ck( PLAYER_WORK *w )
{
	if( 1 ) return 0 ;
	return 1 ;
}

/* the Darkness Illusion, on the ground or in the air */
static int cmd_dark_ck( PLAYER_WORK *w )
{
	if( com_shungoku( w, &w->com_w[6] ) == 1 && super3_ck( w ) == 1 ){
		if( !w->jump_flag ){
			if( pl_btn_ck( w ) == 1 ){
				pl_super_set( w ) ;
				w->pl_sp_kind = 6 ;
				w->atck_flag = 1 ;
				w->atck_level = 2 ;
				w->rl_flag = w->rl_waza ;
				pl_com_all_clr( w ) ;
				return 1 ;
			}
		}
		else if( pl_btn_ck2( w ) == 1 ){
			if( w->routine_2 == 16 ) w->rl_flag = w->rl_waza ;
			pl_super_set( w ) ;
			w->pl_sp_kind = 6 ;
			w->atck_flag = 1 ;
			w->atck_level = 2 ;
			pl_com_all_clr( w ) ;
			return 1 ;
		}
	}
	return 0 ;
}

/* no command here: a check turned off */
static int dummy1_ck( PLAYER_WORK *w )
{
	if( 1 ) return 0 ;
	return 1 ;
}

static int cmd_provoke_ck( PLAYER_WORK *w )
{
	if( cmd_start_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 10 ;
		w->atck_flag = 0 ;
		w->rl_flag = w->rl_waza ;
		return 1 ;
	}
	return 0 ;
}

/* a special move, cancelling a normal one */
int em0e_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 4 :
		if( pl_catch_ck( w, 23 ) == 1 ) return 1 ;
		break ;
	case 7 :
		if( em_super_ck( w ) ){
			w->pl_sp_kind = 12 ;
			return 1 ;
		}
		break ;
	case 10 :
		w->atck_flag = 0 ;
	case 3 :
		return 1 ;
	default :
		break ;
	case 1 :
		if( !w->shot_out_cnt ) return 1 ;
		break ;
	case 6 :
		if( pl_gauge3_cancel_ck( w ) == 1 ) return 1 ;
		break ;
	case 5 :
		if( w->jump_flag && w->xyz.y.w.h - w->ground_y >= 24 ) return 1 ;
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl0e_special( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0e_sp00,
		pl0e_sp01,
		pl0e_sp02,
		pl0e_sp03,
		pl0e_sp04,
		pl14_sdive,
		pl14_illusion,
		pl14_sa7,
		pl0e_sp03,
		pl0e_sp09,
		pl0e_sp0a,
		pl0e_sp03,
		pl0e_sp0c,
		pl0e_sp0d,
		pl0e_sp0e,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

void pl14_cpu_sp_atck( PLAYER_WORK *w )
{
	pl0e_special( w ) ;
}

/*==============================================================*/
/*			The Finishing Shower								*/
/*==============================================================*/
static void pl0e_sp00( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0e_sp000,
		pl0e_sp001,
		pl0e_sp002,
		pl0e_sp003,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl0e_sp000( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 2, w->atck_level + 51 ) ;
}

static void pl0e_sp001( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_spcom_ef( w, 42, 78 ) ;
	}
	pl_char_move( w ) ;
}

static void pl0e_sp002( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		shl_super_time_set( w ) ;
	}
}

/* its shots */
static void pl0e_sp003( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( pshl0e_es_set( w ) ) w->shot_out_cnt ++ ;
	}
}

/* in the air: her speeds cut to an eighth */
static void pl0e_sp09( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0e_sp090,
		pl0e_sp091,
		pl0e_sp092,
		pl0e_sp093,
		pl0e_sp094,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl0e_sp090( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x /= 8 ;
	w->rate_gx /= 8 ;
	w->rate_y /= 8 ;
	w->rate_gy /= 8 ;
	combo_calc( w ) ;
	pl_char_set( w, 2, w->atck_level + 54 ) ;
}

static void pl0e_sp091( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_spcom_ef( w, 9, 105 ) ;
	}
	pl_char_move( w ) ;
}

static void pl0e_sp092( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		shl_super_time_set( w ) ;
	}
}

/* its shots, and she is thrown back up by them */
static void pl0e_sp093( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		if( pshl0e_esj_set( w ) ) w->shot_out_cnt ++ ;
		if( w->rl_flag ){
			w->rate_x = -0x10000 ;
			w->rate_gx = 0x400 ;
		}
		else {
			w->rate_x = 0x10000 ;
			w->rate_gx = -0x400 ;
		}
		w->rate_y = 0x38000 ;
		w->rate_gy = -0x3000 ;
	}
	else {
		pl_char_move( w ) ;
		pl_jump_sub( w ) ;
		if( land_pos_ck( w ) == 1 ){
			land_pos_set( w ) ;
			pl_rate_clr( w ) ;
		}
	}
}

static void pl0e_sp094( PLAYER_WORK *w )
{
	if( pl0e_land_sub( w ) ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 58 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The Soul Fist										*/
/*==============================================================*/
static void pl0e_sp01( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0e_sp010,
		pl0e_sp011,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl0e_sp010( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 3 ) ;
}

static void pl0e_sp011( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( pshl0e_00_set( w ) ) w->shot_out_cnt ++ ;
	}
}

/* in the air: her speeds cut to an eighth */
static void pl0e_sp02( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0e_sp020,
		pl0e_sp021,
		pl0e_sp022,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl0e_sp020( PLAYER_WORK *w )
{
	int no = w->atck_level + 6 ;

	w->routine_3 ++ ;
	w->rate_x /= 8 ;
	w->rate_gx /= 8 ;
	w->rate_y /= 8 ;
	w->rate_gy /= 8 ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, no ) ;
}

/* its shot, and she is thrown back up by it */
static void pl0e_sp021( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		if( pshl0e_01_set( w ) ) w->shot_out_cnt ++ ;
		if( w->rl_flag ){
			w->rate_x = -0x10000 ;
			w->rate_gx = 0x400 ;
		}
		else {
			w->rate_x = 0x10000 ;
			w->rate_gx = -0x400 ;
		}
		w->rate_y = 0x38000 ;
		w->rate_gy = -0x3000 ;
	}
	else {
		pl_char_move( w ) ;
		pl_jump_sub( w ) ;
		if( land_pos_ck( w ) == 1 ){
			land_pos_set( w ) ;
			pl_rate_clr( w ) ;
		}
	}
}

static void pl0e_sp022( PLAYER_WORK *w )
{
	if( pl0e_land_sub( w ) ) w->routine_3 = 3 ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The Shadow Blade									*/
/*==============================================================*/
static void pl0e_sp03( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0e_sp030,
		pl0e_sp031,
		pl0e_sp032,
		pl0e_sp033,
		pl0e_sp034,
		pl0e_sp035,
	} ;

	tbl[w->routine_3]( w ) ;
}

/* her speeds by the button */
static void pl0e_sp030( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[][4] = {
		{ 0x48000, -0x6800, 0x50000, -0x5800 },
		{ 0x7c000, -0x6c00, 0x78000, -0x6400 },
		{ 0xb0000, -0x7000, 0xa0000, -0x7000 },
	} ;
	Sint32 *spd ;

	w->routine_3 ++ ;
	spd = spd_tbl[w->atck_level] ;
	w->rate_x = *spd++ ;
	w->rate_gx = *spd++ ;
	w->rate_y = *spd++ ;
	w->rate_gy = *spd ;
	if( !w->rl_flag ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 9 ) ;
	CpSnd_cm_vo_Req( w, 61 ) ;
}

/* off the ground as the frames ask */
static void pl0e_sp031( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		if( w->cg_type < 0 ){
			w->routine_3 ++ ;
			w->jump_flag = 1 ;
			ef_jmp_set( w ) ;
			if( w->rl_flag ) w->xyz.x.w.h += 29 ;
			else w->xyz.x.w.h -= 29 ;
		}
		else w->cg_type = 0 ;
	}
}

static void pl0e_sp032( PLAYER_WORK *w )
{
	if( !w->cg_type ) w->routine_3 ++ ;
	pl_jump_sub( w ) ;
	if( w->rate_y <= 0 ){
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
	}
	pl_char_move( w ) ;
}

static void pl0e_sp033( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( w->rate_y <= 0 ){
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
	}
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->rate_x /= 64 ;
		w->rate_gx = -w->rate_x ;
		pl_char_set( w, 2, w->atck_level + 12 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl0e_sp034( PLAYER_WORK *w )
{
	if( pl0e_land_sub( w ) ){
		w->routine_3 ++ ;
		w->timer0 = 6 ;
		w->atck_flag = 0 ;
	}
	else {
		pl_char_move( w ) ;
		if( w->rate_y <= 0 ){
			w->rate_x = 0 ;
			w->rate_gx = 0 ;
		}
	}
}

static void pl0e_sp035( PLAYER_WORK *w )
{
	w->timer0 -- ;
	if( !w->timer0 ) pl_to_normal( w ) ;
}

/*==============================================================*/
/*			The Vector Drain									*/
/*==============================================================*/
static void pl0e_sp04( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0e_sp040,
		pl0e_sp041,
		pl0e_sp042,
		pl0e_sp043,
		pl0e_sp044,
		pl0e_sp045,
		pl0e_sp046,
		pl0e_sp047,
		pl0e_sp048,
		pl0e_sp049,
		pl0e_sp04a,
		pl_suki_move,
		pl0e_sp04c,
	} ;

	tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl0e_sp040( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	pl_char_set( w, 0, 54 ) ;
}

/* the reach: a catch, or a miss */
static void pl0e_sp041( PLAYER_WORK *w )
{
	if( w->cg_end_flag >= 0 ) pl_char_move( w ) ;
	else if( pl_catch_ck( w, 23 ) == 1 ){
		w->routine_3 = 3 ;
		super_add( w, 4 ) ;
		ok_catch( w ) ;
		pl_catch_sd( w ) ;
	}
	else {
		w->routine_3 ++ ;
		pl_char_set( w, 0, 56 ) ;
		pl_sound14_set( w ) ;
	}
}

static void pl0e_sp042( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 = 12 ;
		w->timer0 = 10 ;
	}
	else pl_char_move( w ) ;
}

static void pl0e_sp04c( PLAYER_WORK *w )
{
	w->timer0 -- ;
	if( w->timer0 <= 0 ) pl_to_normal( w ) ;
}

static void pl0e_sp043( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl0e_eff_set( w, 6, 0 ) ;
		pl_char_set( w, 2, 15 ) ;
	}
	else pl_char_move( w ) ;
}

/* up with the opponent */
static void pl0e_sp044( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		if( w->rl_flag ){
			w->rate_x = 0x40000 ;
			w->rate_gx = -0x1000 ;
		}
		else {
			w->rate_x = -0x40000 ;
			w->rate_gx = 0x1000 ;
		}
		w->rate_y = 0x34000 ;
		w->rate_gy = -0x1000 ;
		pl_jump_sub( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl0e_sp045( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		if( w->rl_flag ) w->rate_x = 0x8000 ;
		else w->rate_x = -0x8000 ;
		w->rate_y = 0x4000 ;
		w->rate_gx = w->rate_gy = 0 ;
	}
	pl_jump_sub( w ) ;
	pl_char_move( w ) ;
}

static void pl0e_sp046( PLAYER_WORK *w )
{
	if( w->cg_type < 0 ){
		w->routine_3 ++ ;
		if( w->rl_flag ) w->rate_gx = -0x4000 ;
		else w->rate_gx = 0x4000 ;
		w->rate_x = 0 ;
		w->rate_y = 0x1f000 ;
		w->rate_gy = -0x1000 ;
		pl_sound_set( w, 27 ) ;
	}
	pl_jump_sub( w ) ;
	pl_char_move( w ) ;
}

static void pl0e_sp047( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->rate_x = w->rate_gx = 0 ;
		w->rate_y = -0x28000 ;
		w->rate_gy = -0x4000 ;
	}
	pl_jump_sub( w ) ;
	pl_char_move( w ) ;
}

/* down on the opponent */
static void pl0e_sp048( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( w->xyz.y.w.h <= w->ground_y - 32 ){
		w->routine_3 ++ ;
		w->xyz.y.w.h = w->ground_y - 32 ;
		ef_sp_gr_hit_set( w, 0, 32 ) ;
		ef_gr_hit_set( w, 0, 32 ) ;
		w->cg_ctr = 1 ;
		catch_dm_calc( w, 65 ) ;
		pl_char_set( w, 2, 16 ) ;
		PL0E_LW( w )->move_timer = 14 ;
		CpSnd_cm_vo_Req( w, 52 ) ;
		CpSnd_cm_vo_Req( w->em_w, 5 ) ;
	}
	else pl_char_move( w ) ;
}

/* off the opponent */
static void pl0e_sp049( PLAYER_WORK *w )
{
	PLAYER_WORK *em ;

	PL0E_LW( w )->move_timer -- ;
	if( !PL0E_LW( w )->move_timer ){
		em = w->em_w ;
		w->routine_3 ++ ;
		catch_out( w, 66 ) ;
		land_pos_set( w ) ;
		land_pos_set( em ) ;
		pl_char_set( w, 2, 17 ) ;
		if( w->rl_flag ) w->rate_x = -0x28000 ;
		else w->rate_x = 0x28000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x5f000 ;
		w->rate_gy = -0x5000 ;
	}
}

static void pl0e_sp04a( PLAYER_WORK *w )
{
	if( pl0e_land_sub( w ) ){
		w->routine_3 ++ ;
		w->atck_flag = 0 ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			The kick down from the air, as a special move		*/
/*==============================================================*/
static void pl14_sdive( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0e_sp050,
		pl0e_sp051,
		pl0e_sp052,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl0e_sp050( PLAYER_WORK *w )
{
	Sint32 spd = -0x10000 ;

	w->routine_3 ++ ;
	w->low_atck_flag = 1 ;
	PL0E_LW( w )->kick_hit_cnt = 0 ;
	w->rate_gy = -0x6800 ;
	w->rate_y /= 2 ;
	w->rate_x /= 2 ;
	if( w->rate_x >= 0 ){
		if( w->rate_x || !w->rl_flag ) spd = 0x10000 ;
	}
	w->rate_x += spd ;
	pl_char_set( w, 2, 40 ) ;
}

static void pl0e_sp051( PLAYER_WORK *w )
{
	if( pl0e_land_sub( w ) ){
		w->routine_3 = 3 ;
		w->atck_flag = 0 ;
		pl_char_set( w, 2, 42 ) ;
	}
	else if( w->att_hit_ok ){
		w->att_hit_ok = 0 ;
		PL0E_LW( w )->kick_hit_cnt ++ ;
		if( PL0E_LW( w )->kick_hit_cnt >= 3 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, 41 ) ;
		}
	}
	else pl_char_move( w ) ;
}

static void pl0e_sp052( PLAYER_WORK *w )
{
	if( pl0e_land_sub( w ) ){
		w->routine_3 ++ ;
		w->atck_flag = 0 ;
		pl_char_set( w, 2, 42 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The Darkness Illusion								*/
/*==============================================================*/
static void pl14_illusion( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0e_sp060,
		pl0e_sp061,
		pl0e_sp06105,
		pl0e_sp062,
		pl0e_sp063,
		pl0e_sp064,
		pl0e_sp065,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl0e_sp060( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_level = 2 ;
	w->att_hit_ok = 0 ;
	if( w->jump_flag ) PL0E_LW( w )->illusion_char = 34 ;
	else PL0E_LW( w )->illusion_char = 29 ;
	w->jump_flag = 1 ;
	combo_calc( w ) ;
	pl_char_set( w, 2, PL0E_LW( w )->illusion_char ) ;
}

/* the dash */
static void pl0e_sp061( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_spcom_ef( w, -24, 72 ) ;
		if( w->rl_flag ) w->rate_x = 0x70000 ;
		else w->rate_x = -0x70000 ;
		w->rate_gx = w->rate_y = w->rate_gy = 0 ;
		PL0E_LW( w )->move_timer = 48 ;
	}
	pl_char_move( w ) ;
}

static void pl0e_sp06105( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		super_time_set( w ) ;
	}
}

/* a catch: up to the opponent and its hits; or a miss */
static void pl0e_sp062( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	Sint8 no = 34 ;

	if( w->att_hit_ok ){
		pl_sound53_set( w ) ;
		if( w->att_hit_ok == -1 ){
			w->routine_3 = 6 ;
			w->rate_gx = 0 ;
			if( w->rl_flag ) w->rate_x = -0x18000 ;
			else w->rate_x = 0x18000 ;
			w->rate_y = 0x70000 ;
			w->rate_gy = -0x5000 ;
			pl_char_set( w, 2, PL0E_LW( w )->illusion_char + 3 ) ;
		}
		else {
			w->routine_3 ++ ;
			w->hit_stop = 60 ;
			em->hit_stop = 60 ;
			w->muteki_flag = 1 ;
			w->rl_flag = w->rl_waza ;
			w->kabe_flag = 0 ;
			PL0E_LW( w )->move_timer = 10 ;
			if( w->rl_flag ) PL0E_LW( w )->hold_x = 0x400000 ;
			else PL0E_LW( w )->hold_x = -0x400000 ;
			w->xyz.x.l = em->xyz.x.l - PL0E_LW( w )->hold_x ;
			w->xyz.y.l = em->xyz.y.l ;
			if( em->ground_y == em->xyz.y.w.h && PL0E_LW( w )->illusion_char == 29 ) no = 29 ;
			PL0E_LW( w )->illusion_char = no ;
			pl_char_set( w, 2, PL0E_LW( w )->illusion_char + 1 ) ;
			PL0E_LW( w )->hold_flag = 1 ;
			shl14_illusion_set( w ) ;
		}
	}
	else {
		PL0E_LW( w )->move_timer -- ;
		if( PL0E_LW( w )->move_timer <= 0 ){
			w->routine_3 = 6 ;
			pl_sound53_set( w ) ;
			if( land_pos_ck( w ) == 1 ){
				w->routine_3 = 7 ;
				pl_land_sd( w ) ;
				w->jump_flag = 0 ;
				pl_land_ef_set( w, 0, 0 ) ;
				land_pos_set( w ) ;
				pl_char_set( w, 0, 17 ) ;
			}
			else {
				w->rate_x = w->rate_gx = w->rate_y = 0 ;
				w->rate_gy = -0x5000 ;
				pl_char_set( w, 2, PL0E_LW( w )->illusion_char + 4 ) ;
			}
		}
		else {
			pl_jump_sub( w ) ;
			pl_char_move( w ) ;
		}
	}
}

/* the hits, the opponent held before her */
static void pl0e_sp063( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	PL0E_LW( w )->move_timer -- ;
	if( PL0E_LW( w )->move_timer <= 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, PL0E_LW( w )->illusion_char + 2 ) ;
	}
	w->xyz.x.l = em->xyz.x.l - PL0E_LW( w )->hold_x ;
	em->xyz.y.l = w->xyz.y.l ;
	pl_char_move( w ) ;
}

/* away off the opponent */
static void pl0e_sp064( PLAYER_WORK *w )
{
	Sint8 turn ;

	pl_char_move( w ) ;
	if( w->cg_type < 0 ){
		w->routine_3 ++ ;
		PL0E_LW( w )->hold_flag = 0 ;
		w->jump_flag = 1 ;
		if( PL0E_LW( w )->illusion_char == 29 ){
			w->rate_x = 0x42000 ;
			w->rate_gx = -0x500 ;
			w->rate_y = 0x78000 ;
			darkness_eff_set( w, w, 0 ) ;
		}
		else {
			w->rate_x = -0x38000 ;
			w->rate_gx = 0x500 ;
			w->rate_y = 0x78000 ;
			darkness_eff_set( w, w, 1 ) ;
		}
		w->rate_gy = -0x5800 ;
		if( w->rl_flag ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
	turn = w->cg_type ;
	turn &= 3 ;
	if( turn ){
		w->cg_type &= 0x8c ;
		w->rl_flag ^= turn ;
	}
}

static void pl0e_sp065( PLAYER_WORK *w )
{
	if( pl0e_land_sub( w ) ) w->routine_3 ++ ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The super combo by 63214 and a kick: off the screen and back, kicking	*/
/*==============================================================*/
static void pl14_sa7( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0e_sp070,
		pl0e_sp07005,
		pl0e_sp07006,
		pl0e_sp071,
		pl0e_sp072,
		pl0e_sp073,
		pl0e_sp074,
		pl0e_sp075,
		pl0e_sp076,
		pl0e_sp077,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl0e_sp070( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	w->dir = 0 ;
	w->timer1 = 0 ;
	w->xyz.y.w.h += 32 ;
	w->scroll_stop = 1 ;
	w->orig_cancel_ng = 1 ;
	pl_char_set( w, 2, 18 ) ;
	w->jump_flag = 1 ;
	combo_calc( w ) ;
}

static void pl0e_sp07005( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_spcom_ef( w, -16, 58 ) ;
	}
}

static void pl0e_sp07006( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		super_time_set( w ) ;
	}
}

/* across to a place by the screen's side, in eight frames */
static void pl0e_sp071( PLAYER_WORK *w )
{
	Sint32 x ;
	Sint16 y ;

	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->timer0 = 8 ;
		w->wall_ng_flag = 1 ;
		x = scr_work.center_x.l ;
		if( w->rl_flag ) x += -0x800000 ;
		else x += 0x800000 ;
		x -= w->xyz.x.l ;
		x /= 8 ;
		w->rate_x = x ;
		w->rate_gx = w->rate_gy = 0 ;
		y = w->ground_y + 32 ;
		y -= w->xyz.y.w.h ;
		y /= 8 ;
		w->rate_y = y << 16 ;
	}
	pl_char_move( w ) ;
}

/* back from the far side */
static void pl0e_sp072( PLAYER_WORK *w )
{
	w->timer0 -- ;
	if( w->timer0 <= 0 ){
		w->routine_3 ++ ;
		if( pl0e_eff_set( w, 0, 0 ) ) ;
		w->timer0 = 8 ;
		w->kabe_flag = 0 ;
		if( w->rl_flag ) w->rate_x = 0x100000 ;
		else w->rate_x = -0x100000 ;
		w->rate_y = 0 ;
		pl_sound_set( w, 40 ) ;
		pl_sound_set( w, 26 ) ;
	}
	pl_jump_sub( w ) ;
	pl_char_move( w ) ;
}

static void pl0e_sp073( PLAYER_WORK *w )
{
	w->timer0 -- ;
	if( w->timer0 <= 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* on until she is far enough from the screen's middle */
static void pl0e_sp074( PLAYER_WORK *w )
{
	Sint32 len ;

	pl_jump_sub( w ) ;
	len = w->xyz.x.l - scr_work.center_x.l ;
	if( len < 0 ) len = -len ;
	if( len > 0xa00000 ){
		w->dir = 1 ;
		if( len > 0x1800000 ){
			w->routine_3 ++ ;
			w->dir = 0 ;
			w->timer0 = 4 ;
		}
	}
	pl_char_move( w ) ;
}

/* in again from the screen's side, high or low as the stick asks */
static void pl0e_sp075( PLAYER_WORK *w )
{
	w->timer0 -- ;
	if( w->timer0 <= 0 ){
		w->routine_3 ++ ;
		w->timer0 = 12 ;
		w->rate_y = w->rate_gy = 0 ;
		land_pos_set( w ) ;
		if( !w->cpu_flag && w->atck_sw & ( KEY_UP | KEY_DOWN ) ){
			if( w->atck_sw & KEY_UP ){
				if( 1 ) w->xyz.y.w.h += 128 ;
				else w->xyz.y.w.h += 128 ;	/* never run */
				w->rate_gy = -0x800 ;
			}
			else {
				w->xyz.y.w.h += 33 ;
				w->rate_gy = -0xd80 ;
			}
		}
		else {
			w->xyz.y.w.h += 80 ;
			w->rate_gy = -0x800 ;
		}
		w->rl_flag ^= 1 ;
		if( w->rl_flag ){
			w->rate_x = 0x80000 ;
			w->rate_gx = -0x1000 ;
		}
		else {
			w->rate_x = -0x80000 ;
			w->rate_gx = 0x1000 ;
		}
		pl_jump_sub( w ) ;
		pl_char_set( w, 2, 57 ) ;
	}
	pl_char_move( w ) ;
}

/* a kick if one is pressed, else on to the floor */
static void pl0e_sp076( PLAYER_WORK *w )
{
	if( w->timer0 ){
		w->timer0 -- ;
		if( w->timer0 <= 0 ){
			w->low_atck_flag = 1 ;
			w->att_hit_ok = 0 ;
			w->orig_cancel_ng = 0 ;
			w->dir = 1 ;
		}
	}
	if( !w->cpu_flag && !( w->rl_sw.on & KEY_KICK ) ){
		if( pl0e_land_sub( w ) ){
			w->routine_3 = 10 ;
			w->scroll_stop = 0 ;
			pl_sound53_set( w ) ;
		}
		else pl_char_move( w ) ;
		if( w->dir ) w->muteki_flag = 0 ;
	}
	else {
		w->routine_3 ++ ;
		w->att_hit_ok = 0 ;
		w->dir = 1 ;
		pl_char_set( w, 2, w->atck_level + 24 ) ;
		if( w->dir ) w->muteki_flag = 0 ;
	}
}

static void pl0e_sp077( PLAYER_WORK *w )
{
	if( pl0e_land_sub( w ) ){
		w->routine_3 ++ ;
		w->atck_flag = 0 ;
		pl_sound53_set( w ) ;
		w->scroll_stop = 0 ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl0e_sp0a( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0e_sp0a0,
		pl0e_sp0a1,
		pl0e_sp0a2,
		pl0e_sp0a3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl0e_sp0a0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 2, 27 ) ;
	pl_sound_set( w, 17 ) ;
}

/* up, slowly */
static void pl0e_sp0a1( PLAYER_WORK *w )
{
	if( w->cg_end_flag ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->timer0 = 72 ;
		w->rate_x = w->rate_gx = 0 ;
		w->rate_y = 0x14000 ;
		w->rate_gy = -0x600 ;
	}
	pl_char_move( w ) ;
}

static void pl0e_sp0a2( PLAYER_WORK *w )
{
	w->timer0 -- ;
	if( w->timer0 <= 0 ){
		w->routine_3 ++ ;
		w->rate_y = 0 ;
		w->rate_gy = -0x6800 ;
		pl_char_set( w, 2, 28 ) ;
	}
	pl_jump_sub( w ) ;
	pl_char_move( w ) ;
}

static void pl0e_sp0a3( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		land_pos_set( w ) ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The same super combo, from a cancel					*/
/*==============================================================*/
static void pl0e_sp0c( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0e_sp070,
		pl0e_sp07005,
		pl0e_sp07006,
		pl0e_sp071,
		pl0e_sp072,
		pl0e_sp073,
		pl0e_sp074,
		pl0e_sp0c5,
		pl0e_sp076,
		pl0e_sp077,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

/* in again from the screen's side, higher for the strong kicks; a kick if one is pressed */
static void pl0e_sp0c5( PLAYER_WORK *w )
{
	w->timer0 -- ;
	if( w->timer0 <= 0 ){
		w->routine_3 ++ ;
		w->timer0 = 12 ;
		w->rate_y = w->rate_gy = 0 ;
		land_pos_set( w ) ;
		if( w->atck_level ){
			w->xyz.y.w.h += 48 ;
			w->rate_gy = -0xd80 ;
		}
		else {
			w->xyz.y.w.h += 24 ;
			w->rate_gy = -0x800 ;
		}
		w->rl_flag ^= 1 ;
		if( w->rl_flag ){
			w->rate_x = 0x80000 ;
			w->rate_gx = -0x1000 ;
		}
		else {
			w->rate_x = -0x80000 ;
			w->rate_gx = 0x1000 ;
		}
		pl_jump_sub( w ) ;
		if( !w->dir && !w->cpu_flag && w->rl_sw.on & KEY_KICK ){
			w->dir = 1 ;
			pl_char_set( w, 2, w->atck_level + 24 ) ;
		}
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			The Silhouette Blade: the Shadow Blade as a super combo			*/
/*==============================================================*/
static void pl0e_sp0d( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0e_sp0d0,
		pl0e_sp0d1,
		pl0e_sp0d2,
		pl0e_sp0d3,
		pl0e_sp0d4,
		pl0e_sp0d5,
		pl0e_sp034,
		pl0e_sp035,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl0e_sp0d0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x70000 ;
		w->rate_gx = -0x5000 ;
		break ;
	case 1 :
		w->rate_x = 0x90000 ;
		w->rate_gx = -0x6000 ;
		break ;
	case 2 :
		w->rate_x = 0xb0000 ;
		w->rate_gx = -0x7000 ;
		break ;
	}
	w->rate_y = 0xa0000 ;
	w->rate_gy = -0x7000 ;
	if( !w->rl_flag ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
	combo_calc( w ) ;
	pl_char_set( w, 2, w->atck_level + 44 ) ;
	CpSnd_cm_vo_Req( w, 61 ) ;
}

static void pl0e_sp0d1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_spcom_ef( w, -24, 72 ) ;
	}
}

static void pl0e_sp0d2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		super_time_set( w ) ;
	}
}

static void pl0e_sp0d3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		if( w->cg_type < 0 ){
			w->routine_3 ++ ;
			w->jump_flag = 1 ;
			ef_jmp_set( w ) ;
		}
		else w->cg_type = 0 ;
	}
}

static void pl0e_sp0d4( PLAYER_WORK *w )
{
	if( !w->cg_type ) w->routine_3 ++ ;
	pl_jump_sub( w ) ;
	pl_char_move( w ) ;
}

static void pl0e_sp0d5( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->rate_x /= 64 ;
		w->rate_gx = -w->rate_x ;
		pl_char_set( w, 2, 12 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The EX move: a Shadow Blade							*/
/*==============================================================*/
static void pl0e_sp0e( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0e_sp0e0,
		pl0e_sp0e1,
		pl0e_sp0e2,
		pl0e_sp0e3,
		pl0e_sp0e4,
		pl0e_sp0e5,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl0e_sp0e0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0x7c000 ;
	w->rate_gx = -0x6c00 ;
	w->rate_y = 0x78000 ;
	w->rate_gy = -0x6400 ;
	if( !w->rl_flag ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
	pl_char_set( w, 2, 49 ) ;
	CpSnd_cm_vo_Req( w, 61 ) ;
}

static void pl0e_sp0e1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		if( w->cg_type < 0 ){
			w->routine_3 ++ ;
			w->jump_flag = 1 ;
			ef_jmp_set( w ) ;
			if( w->rl_flag ) w->xyz.x.w.h += 29 ;
			else w->xyz.x.w.h -= 29 ;
		}
		else w->cg_type = 0 ;
	}
}

static void pl0e_sp0e2( PLAYER_WORK *w )
{
	if( !w->cg_type ) w->routine_3 ++ ;
	pl_jump_sub( w ) ;
	if( w->rate_y <= 0 ){
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
	}
	pl_char_move( w ) ;
}

static void pl0e_sp0e3( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( w->rate_y <= 0 ){
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
	}
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->rate_x /= 64 ;
		w->rate_gx = -w->rate_x ;
		pl_char_set( w, 2, 50 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl0e_sp0e4( PLAYER_WORK *w )
{
	if( pl0e_land_sub( w ) ){
		w->routine_3 ++ ;
		w->timer0 = 6 ;
		w->atck_flag = 0 ;
	}
	else {
		pl_char_move( w ) ;
		if( w->rate_y <= 0 ){
			w->rate_x = 0 ;
			w->rate_gx = 0 ;
		}
	}
}

static void pl0e_sp0e5( PLAYER_WORK *w )
{
	w->timer0 -- ;
	if( !w->timer0 ) pl_to_normal( w ) ;
}

/* her fall: 1 once she lands */
static Uint8 pl0e_land_sub( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		land_pos_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 0, 17 ) ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			Her dash: a flight forward, held by the stick		*/
/****************************************************************/
void pl14_dash( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		rate0e_run0,
		rate0e_run1,
		rate0e_run2,
		rate0e_run3,
		pl14_dash4,
		rate0e_run5,
	} ;

	tbl[w->routine_3]( w ) ;
}

/* off the floor */
static void rate0e_run0( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type != 0 ) return ;
	w->stand_flag = 0 ;
	w->jump_flag = 1 ;
	w->routine_3 ++ ;
	w->rate_x = *w->run_spd_tbl ;
	w->rate_gx = 0 ;
	w->rate_y = 0x20000 ;
	w->rate_gy = -0x5000 ;
	w->timer0 = 12 ;
	w->timer1 = 127 ;
	rate_x_dir( w ) ;
	pl_char_set( w, 0, 37 ) ;
}

/* the flight, as long as the stick holds it; up to the forward and up */
static void rate0e_run1( PLAYER_WORK *w )
{
	Sint32 spd ;

	pl_rate_add_x( w ) ;
	w->xyz.y.l += w->rate_y ;
	if( w->xyz.y.w.h > ( Sint16 )( w->ground_y + 128 ) ){
		w->xyz.y.w.h = w->ground_y + 128 ;
		w->timer1 = 0 ;
	}
	pl_char_move( w ) ;
	if( w->timer0 == 0 ){
		if( w->cpu_flag == 0 ){
			spd = 0 ;
			if( pl_nage_ck( w ) == 1 ){
				pl_sound53_set( w ) ;
				w->rl_flag = w->rl_waza ;
				w->rate_gy = -0x5000 ;
				if( w->rate_y > 0 ) w->rate_y = spd ;
				pl_nage_set( w ) ;
			}
			else if( pl_nml_atck_ck( w ) == 1 ){
				pl_sound53_set( w ) ;
				w->rl_flag = w->rl_waza ;
				w->rate_x = w->rate_x / 2 ;
				w->rate_gy = -0x5000 ;
				if( w->rate_y > 0 ) w->rate_y = spd ;
				pl_jatck_set( w ) ;
			}
			else if( !( w->pl_sw.now & ( KEY_UP | KEY_FORWARD ) ) || -- w->timer1 <= 0 ){
				pl14_dash_drop( w ) ;
				pl_char_set( w, 0, 51 ) ;
			}
			else if( w->pl_sw.now & KEY_UP ){
				w->routine_3 ++ ;
				w->rate_x = w->rate_x / 2 ;
				w->rate_y = 0x58000 ;
				pl_char_set( w, 0, 32 ) ;
			}
		}
	}
	else w->timer0 -- ;
}

/* up */
static void rate0e_run2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add_x( w ) ;
	w->xyz.y.l += w->rate_y ;
	if( w->xyz.y.w.h > ( Sint16 )( w->ground_y + 128 ) ){
		w->xyz.y.w.h = w->ground_y + 128 ;
		w->timer1 = 0 ;
	}
	if( land_pos_ck( w ) == 1 && w->rate_y < 0 ){
		w->atck_flag = 0 ;
		w->chain_sw = 0 ;
		w->chained_flag = 0 ;
		rate0e_land_set( w ) ;
	}
	if( w->timer1 ) w->timer1 -- ;
	if( w->cpu_flag ) return ;
	if( pl_nage_ck( w ) == 1 ){
		pl_sound53_set( w ) ;
		w->rl_flag = w->rl_waza ;
		w->rate_gy = -0x5000 ;
		if( w->rate_y > 0 ) w->rate_y = +0 ;	/* +0 in a register of its own */
		pl_nage_set( w ) ;
	}
	else if( pl_nml_atck_ck( w ) == 1 ){
		pl_sound53_set( w ) ;
		w->rl_flag = w->rl_waza ;
		w->rate_gy = -0x5000 ;
		if( w->rate_y > 0 ) w->rate_y = +0 ;	/* +0 in a register of its own */
		w->rate_x /= 2 ;
		pl_jatck_set( w ) ;
	}
	else if( !( w->pl_sw.now & ( KEY_UP | KEY_FORWARD ) ) || w->timer1 <= 0 ) rate0e_plus_fall_set( w ) ;
}

/* the fall */
static void rate0e_run3( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( w->xyz.y.w.h > ( Sint16 )( w->ground_y + 128 ) ){
		w->xyz.y.w.h = w->ground_y + 128 ;
		w->timer1 = 0 ;
	}
	if( land_pos_ck( w ) == 1 && w->rate_y < 0 ){
		pl_sound53_set( w ) ;
		w->atck_flag = 0 ;
		w->chain_sw = 0 ;
		w->chained_flag = 0 ;
		rate0e_land_set( w ) ;
	}
	pl_char_move( w ) ;
	if( w->timer0 == 0 ){
		if( w->cpu_flag == 0 ){
			if( pl_nage_ck( w ) == 1 ){
				pl_sound53_set( w ) ;
				w->rl_flag = w->rl_waza ;
				if( w->rate_y > 0 ) w->rate_y = +0 ;	/* +0 in a register of its own */
				w->rate_gy = -0x5000 ;
				pl_nage_set( w ) ;
			}
			else if( pl_nml_atck_ck( w ) == 1 ){
				pl_sound53_set( w ) ;
				w->rl_flag = w->rl_waza ;
				if( w->rate_y > 0 ) w->rate_y = +0 ;	/* +0 in a register of its own */
				w->rate_gy = -0x5000 ;
				pl_jatck_set( w ) ;
			}
		}
	}
	else w->timer0 -- ;
}

static void pl14_dash4( PLAYER_WORK *w )
{
	rate0e_run3( w ) ;
}

/* landed */
static void rate0e_run5( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( pl_sit_ck( w ) == 1 ) pl_to_sit( w ) ;
		else pl_to_normal( w ) ;
	}
	pl_char_move( w ) ;
}

/* on to the fall */
static void rate0e_plus_fall_set( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	pl_sound53_set( w ) ;
	if( w->rate_y > 0 ) w->rate_y = 0 ;
	w->rate_gy = -0x5000 ;
	pl_char_set( w, 0, 51 ) ;
}

/* the stick let go: down, at half the speed */
static void pl14_dash_drop( PLAYER_WORK *w )
{
	w->routine_3 = 4 ;
	pl_sound53_set( w ) ;
	if( w->rate_x < 0 ){
		w->rate_x = -w->rate_x ;
		w->rate_x = w->rate_x / 2 ;
		w->rate_x = -w->rate_x ;
	}
	else w->rate_x = w->rate_x / 2 ;
	if( w->rate_y > 0 ) w->rate_y = 0 ;
	w->rate_gy = -0x5000 ;
}

static void rate0e_land_set( PLAYER_WORK *w )
{
	w->routine_3 = 5 ;
	w->jump_flag = 0 ;
	pl_land_sd( w ) ;
	pl_land_ef_set( w, 0, 0 ) ;
	land_pos_set( w ) ;
	pl_char_set( w, 0, 38 ) ;
}

/****************************************************************/
/*			The throws											*/
/****************************************************************/
void pl0e_nage( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0e_nage00,
		pl0e_nage01,
		pl0e_nage02,
		pl_suki_move,
	} ;
	static void ( *b_tbl[] )( PLAYER_WORK *w ) = {
		pl0e_nage10,
		pl0e_nage11,
		pl0e_nage12,
		pl0e_nage13,
		pl0e_nage14,
		pl_suki_move,
	} ;
	static void ( *j_tbl[] )( PLAYER_WORK *w ) = {
		pl0e_jnage0,
		pl0e_sp045,
		pl0e_sp046,
		pl0e_sp047,
		pl0e_jnage4,
		pl0e_jnage5,
		pl0e_sp04a,
		pl_suki_move,
	} ;

	if( w->atck_type ){
		j_tbl[w->routine_3]( w ) ;
		catch_hosei0( w ) ;
	}
	else if( w->catch_pk ) b_tbl[w->routine_3]( w ) ;
	else {
		tbl[w->routine_3]( w ) ;
		catch_hosei0( w ) ;
	}
}

static void pl0e_nage00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 0 ) ;
}

/* slammed down */
static void pl0e_nage01( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_dm_calc( w, 67 ) ;
		w->cg_ctr = 2 ;
		w->timer1 = 14 ;
		w->scroll_stop = 0 ;
		quake_set( 0 ) ;
		ef_sp_gr_hit_set( w, -48, 0 ) ;
		CpSnd_cm_vo_Req( w->em_w, 5 ) ;
	}
	pl_char_move( w ) ;
}

static void pl0e_nage02( PLAYER_WORK *w )
{
	w->timer1 -- ;
	if( w->timer1 <= 0 ){
		w->routine_3 ++ ;
		catch_out( w, 21 ) ;
		land_pos_set( w->em_w ) ;
	}
}

/* thrown the other way, into the screen's side */
static void pl0e_nage10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 1 ) ;
}

static void pl0e_nage11( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		if( w->cg_type < 0 ){
			w->routine_3 ++ ;
			em->jump_flag = 1 ;
			em->rate_gy = 0 ;
			em->rate_y = 0 ;
			if( w->rl_flag ){
				em->rate_x = 0x20000 ;
				em->rate_gx = 0x10000 ;
				em->xyz.x.w.h = w->xyz.x.w.h + 96 ;
			}
			else {
				em->rate_x = -0x20000 ;
				em->rate_gx = -0x10000 ;
				em->xyz.x.w.h = w->xyz.x.w.h - 96 ;
			}
		}
		else {
			w->cg_type = 0 ;
			pl0e_eff_set( w, 8, 0 ) ;
		}
	}
	catch_hosei0( w ) ;
}

/* until the opponent meets the screen's side */
static void pl0e_nage12( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	pl_jump_sub( em ) ;
	if( !w->rl_flag ){
		if( em->kabe_flag == 1 ) goto hit ;
		return ;
	}
	if( em->kabe_flag != 2 ) return ;
hit :
	w->routine_3 ++ ;
	w->scroll_stop = 1 ;
	w->timer1 = 10 ;
	CpSnd_cm_vo_Req( w, 52 ) ;
	CpSnd_cm_vo_Req( w->em_w, 5 ) ;
	catch_out( w, 22 ) ;
}

static void pl0e_nage13( PLAYER_WORK *w )
{
	if( w->timer1 ){
		w->timer1 -- ;
		if( w->timer1 <= 0 ){
			w->routine_3 ++ ;
			w->timer1 = 32 ;
			w->scroll_stop = 0 ;
		}
	}
	pl_char_move( w ) ;
}

static void pl0e_nage14( PLAYER_WORK *w )
{
	w->timer1 -- ;
	if( w->timer1 <= 0 ){
		w->routine_3 ++ ;
		w->dir = 1 ;
		pl_char_set( w, 2, 39 ) ;
	}
}

/* in the air: up with the opponent, as the Vector Drain */
static void pl0e_jnage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_sound_set( w, 40 ) ;
	pl_char_set( w, 2, 43 ) ;
	if( w->rl_flag ){
		w->rate_x = 0x40000 ;
		w->rate_gx = -0x1000 ;
	}
	else {
		w->rate_x = -0x40000 ;
		w->rate_gx = 0x1000 ;
	}
	w->rate_y = 0x20000 ;
	w->rate_gy = -0x1000 ;
	pl_jump_sub( w ) ;
}

/* down on the opponent */
static void pl0e_jnage4( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( w->xyz.y.w.h <= w->ground_y - 32 ){
		w->routine_3 ++ ;
		ef_sp_gr_hit_set( w, 0, 32 ) ;
		ef_gr_hit_set( w, 0, 32 ) ;
		w->cg_ctr = 1 ;
		catch_dm_calc( w, 104 ) ;
		pl_char_set( w, 2, 16 ) ;
		PL0E_LW( w )->move_timer = 14 ;
		CpSnd_cm_vo_Req( w, 52 ) ;
		CpSnd_cm_vo_Req( w->em_w, 5 ) ;
	}
	else pl_char_move( w ) ;
}

/* off the opponent */
static void pl0e_jnage5( PLAYER_WORK *w )
{
	PLAYER_WORK *em ;

	PL0E_LW( w )->move_timer -- ;
	if( !PL0E_LW( w )->move_timer ){
		em = w->em_w ;
		w->routine_3 ++ ;
		catch_out( w, 74 ) ;
		land_pos_set( w ) ;
		land_pos_set( em ) ;
		pl_char_set( w, 2, 17 ) ;
		if( w->rl_flag ) w->rate_x = -0x28000 ;
		else w->rate_x = 0x28000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x5f000 ;
		w->rate_gy = -0x5000 ;
#ifndef CVS2_REV2
		ef_sp_gr_hit_set( w, 0, 0 ) ;
#endif
	}
}
