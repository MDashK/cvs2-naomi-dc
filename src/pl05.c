/* Dhalsim (character 05): his win poses, entrance, normal attacks, special moves and super combos, each a
   run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl05_def.h"

static void pl05_t3_0( PLAYER_WORK *w ) ;
static void pl05_t3_1( PLAYER_WORK *w ) ;
static void pl05_t3_2( PLAYER_WORK *w ) ;
static void pl05_win0( PLAYER_WORK *w ) ;
static void pl05_win1( PLAYER_WORK *w ) ;
static void pl05_appear0( PLAYER_WORK *w ) ;
static void pl05_appear1( PLAYER_WORK *w ) ;
static void pl05_atck_p0( PLAYER_WORK *w ) ;
static void pl05_atck_k0( PLAYER_WORK *w ) ;
static void pl05_atck_cp0( PLAYER_WORK *w ) ;
static void pl05_atck_ck0( PLAYER_WORK *w ) ;
static void pl05_atck_slide( PLAYER_WORK *w ) ;
static void pl05_drill( PLAYER_WORK *w ) ;
int pl05_ex_ck( PLAYER_WORK *w ) ;
static int inferno_ck( PLAYER_WORK *w ) ;
static int strike_ck( PLAYER_WORK *w ) ;
static int stream_ck( PLAYER_WORK *w ) ;
static int teleport_623p_ck( PLAYER_WORK *w ) ;
static int teleport_623k_ck( PLAYER_WORK *w ) ;
static int teleport_421p_ck( PLAYER_WORK *w ) ;
static int teleport_421k_ck( PLAYER_WORK *w ) ;
static int flame_ck( PLAYER_WORK *w ) ;
static int blast_ck( PLAYER_WORK *w ) ;
static int fire_ck( PLAYER_WORK *w ) ;
static int chouhatsu_ck( PLAYER_WORK *w ) ;
static void pl05_fire( PLAYER_WORK *w ) ;
static void pl05_fire0( PLAYER_WORK *w ) ;
static void pl05_fire1( PLAYER_WORK *w ) ;
static void pl05_flame( PLAYER_WORK *w ) ;
static void pl05_flame0( PLAYER_WORK *w ) ;
static void pl05_flame1( PLAYER_WORK *w ) ;
static void pl05_flame2( PLAYER_WORK *w ) ;
static void pl05_blast( PLAYER_WORK *w ) ;
static void pl05_blast0( PLAYER_WORK *w ) ;
static void pl05_blast1( PLAYER_WORK *w ) ;
static void pl05_blast2( PLAYER_WORK *w ) ;
static void pl05_teleport( PLAYER_WORK *w ) ;
static void pl05_teleport0( PLAYER_WORK *w ) ;
static void pl05_teleport1( PLAYER_WORK *w ) ;
static void pl05_teleport2( PLAYER_WORK *w ) ;
static void pl05_teleport3( PLAYER_WORK *w ) ;
static void pl05_chouhatsu( PLAYER_WORK *w ) ;
static void pl05_jchouhatsu( PLAYER_WORK *w ) ;
static void pl05_sa6( PLAYER_WORK *w ) ;
static void pl05_teleport_b( PLAYER_WORK *w ) ;
static void pl05_inferno( PLAYER_WORK *w ) ;
static void pl05_strike( PLAYER_WORK *w ) ;
static void pl05_stream( PLAYER_WORK *w ) ;
static void pl05_ex( PLAYER_WORK *w ) ;
static void pl05_chouhatsu0( PLAYER_WORK *w ) ;
static void pl05_jchouhatsu0( PLAYER_WORK *w ) ;
static void pl05_jchouhatsu1( PLAYER_WORK *w ) ;
static void pl05_sa6_0( PLAYER_WORK *w ) ;
static void pl05_sa6_1( PLAYER_WORK *w ) ;
static void pl05_sa6_2( PLAYER_WORK *w ) ;
static void pl05_sa6_3( PLAYER_WORK *w ) ;
static void pl05_sa6_4( PLAYER_WORK *w ) ;
static void pl05_teleport_b0( PLAYER_WORK *w ) ;
static void pl05_teleport_b1( PLAYER_WORK *w ) ;
static void pl05_inferno0( PLAYER_WORK *w ) ;
static void pl05_inferno1( PLAYER_WORK *w ) ;
static void pl05_inferno2( PLAYER_WORK *w ) ;
static void pl05_inferno3( PLAYER_WORK *w ) ;
static void pl05_inferno4( PLAYER_WORK *w ) ;
static void pl05_strike0( PLAYER_WORK *w ) ;
static void pl05_strike1( PLAYER_WORK *w ) ;
static void pl05_strike2( PLAYER_WORK *w ) ;
static void pl05_strike3( PLAYER_WORK *w ) ;
static void pl05_strike4( PLAYER_WORK *w ) ;
static void pl05_stream0( PLAYER_WORK *w ) ;
static void pl05_stream1( PLAYER_WORK *w ) ;
static void pl05_stream2( PLAYER_WORK *w ) ;
static void pl05_stream3( PLAYER_WORK *w ) ;
static void pl05_stream4( PLAYER_WORK *w ) ;
static void pl05_ex0( PLAYER_WORK *w ) ;
static void pl05_ex1( PLAYER_WORK *w ) ;
static void pl05_catch0_0( PLAYER_WORK *w ) ;
static void pl05_catch0_1( PLAYER_WORK *w ) ;
static void pl05_catch0_2( PLAYER_WORK *w ) ;
static void pl05_catch1_0( PLAYER_WORK *w ) ;
static void pl05_catch1_1( PLAYER_WORK *w ) ;
static void pl05_catch1_2( PLAYER_WORK *w ) ;

/****************************************************************/
/*			His effects: none to set up							*/
/****************************************************************/
void pl05_ef_set( PLAYER_WORK *w )
{
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl05_t3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl05_t3_0,
		pl05_t3_1,
		pl05_t3_2,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl05_t3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl05_t3_1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !Sys->slow_cnt ){
		w->routine_3 ++ ;
		PL05_LW( w )->win_step = 0 ;
		w->type = w->win_no ;
	}
}

static void pl05_t3_2( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl05_win0,
		pl05_win1,
		pl05_win0,
		pl05_win1,
		pl05_win0,
#ifdef CVS2_REV2
		pl05_win0,
#else
		pl05_win1,
#endif
	} ;

	tbl[w->type]( w ) ;
}

/* floating up and down */
static void pl05_win0( PLAYER_WORK *w )
{
	if( !PL05_LW( w )->win_step ){
		pl_char_set( w, 0, w->type + 44 ) ;
		PL05_LW( w )->win_step ++ ;
		w->timer0 = 120 ;
		w->rate_y = 0 ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_type ){
			w->rate_y += 0x400 ;
			w->xyz.y.l = w->ground_y + get_cos( w->rate_y ) * 10 ;
		}
		if( w->timer0 -- == 0 ) pl_win_end( w ) ;
	}
}

static void pl05_win1( PLAYER_WORK *w )
{
	if( !PL05_LW( w )->win_step ){
		pl_char_set( w, 0, w->type + 44 ) ;
		PL05_LW( w )->win_step ++ ;
		w->timer0 = 120 ;
	}
	else {
		pl_char_move( w ) ;
		if( w->timer0 -- == 0 ) pl_win_end( w ) ;
	}
}

/****************************************************************/
/*			The entrance: one of two at random					*/
/****************************************************************/
void pl05_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl05_appear0,
		pl05_appear1,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl05_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->pl_index == Sys->winner ){
		pl_nml_set( w ) ;
		return ;
	}
	if( random() & 1 ) pl_char_set( w, 0, 36 ) ;
	else pl_char_set( w, 0, 80 ) ;
}

static void pl05_appear1( PLAYER_WORK *w )
{
	if( Sys->move_stop ) return ;
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		shl05_ef_set( w, 0, 0 ) ;
	}
	pl_sp_end( w ) ;
}

/****************************************************************/
/*			The normal attacks: with the stick back, the far	*/
/*			ones													*/
/****************************************************************/
void pl05_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl05_atck_p0,
		pl_atck_wait,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl05_atck_k0,
		pl_atck_wait,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl05_atck_cp0,
		pl_atck_wait,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl05_atck_ck0,
		pl_atck_wait,
		pl05_atck_slide,
	} ;
	static void ( *j_tbl[] )( PLAYER_WORK *w ) = {
		pl05_drill,
	} ;

	if( w->atck_type == 0 ){
		w->stand_flag = 0 ;
		if( !w->atck_pk ) p_tbl[w->routine_3]( w ) ;
		else k_tbl[w->routine_3]( w ) ;
	}
	else if( w->atck_type == 1 ){
		w->stand_flag = 1 ;
		if( !w->atck_pk ) cp_tbl[w->routine_3]( w ) ;
		else ck_tbl[w->routine_3]( w ) ;
	}
	else if( w->atck_type == 2 ) j_tbl[w->routine_3]( w ) ;
}

static void pl05_atck_p0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->atck_sw & KEY_BACK ) no = 0 ;
		else no = 1 ;
		break ;
	case 1 :
		if( w->atck_sw & KEY_BACK ) no = 2 ;
		else no = 3 ;
		break ;
	case 2 :
		if( w->atck_sw & KEY_BACK ) no = 4 ;
		else no = 5 ;
		break ;
	}
	pl_atck_set( w, no ) ;
}

static void pl05_atck_k0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->atck_sw & KEY_BACK ) no = 6 ;
		else no = 7 ;
		break ;
	case 1 :
		if( w->atck_sw & KEY_BACK ) no = 8 ;
		else no = 9 ;
		break ;
	case 2 :
		if( w->atck_sw & KEY_BACK ) no = 10 ;
		else no = 11 ;
		break ;
	}
	pl_atck_set( w, no ) ;
}

static void pl05_atck_cp0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->atck_sw & KEY_BACK ) pl_atck_set( w, 12 ) ;
		else pl_atck_set( w, 30 ) ;
		break ;
	case 1 :
		if( w->atck_sw & KEY_BACK ) pl_atck_set( w, 13 ) ;
		else pl_atck_set( w, 31 ) ;
		break ;
	case 2 :
		if( w->atck_sw & KEY_BACK ) pl_atck_set( w, 14 ) ;
		else pl_atck_set( w, 32 ) ;
		break ;
	}
}

/* the crouching kicks: without the stick back, a slide */
static void pl05_atck_ck0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->atck_sw & KEY_BACK ) pl_atck_set( w, 15 ) ;
		else {
			w->routine_3 = 2 ;
			w->rate_x = 0x80000 ;
			w->rate_gx = -0x10000 ;
			pl_atck_set( w, 33 ) ;
			ef_dir_set( w, w->rl_flag ) ;
		}
		break ;
	case 1 :
		if( w->atck_sw & KEY_BACK ) pl_atck_set( w, 16 ) ;
		else {
			w->routine_3 = 2 ;
			w->rate_x = 0x98000 ;
			w->rate_gx = -0x10000 ;
			pl_atck_set( w, 34 ) ;
			ef_dir_set( w, w->rl_flag ) ;
		}
		break ;
	case 2 :
		if( w->atck_sw & KEY_BACK ) pl_atck_set( w, 17 ) ;
		else {
			w->routine_3 = 2 ;
			w->rate_x = 0xb0000 ;
			w->rate_gx = -0x10000 ;
			pl_atck_set( w, 35 ) ;
			ef_dir_set( w, w->rl_flag ) ;
		}
		break ;
	}
}

/* the slide, till its speed runs out */
static void pl05_atck_slide( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ) pl_move_x_dir( w ) ;
	if( w->rate_x < 0 ){
		w->routine_3 = 1 ;
		pl_spd_clear( w ) ;
		pl_char_set( w, 3, w->atck_level + 36 ) ;
	}
}

/****************************************************************/
/*			The jumping attacks: down with a kick high enough,	*/
/*			the drill											*/
/****************************************************************/
void pl05_jatck( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 = 3 ;
	if( !w->atck_pk && w->atck_level == 2 && w->atck_sw & KEY_DOWN && w->ground_y + 48 < w->xyz.y.w.h ){
		w->atck_type = 2 ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 5 ;
		w->routine_3 = 0 ;
		w->rate_x = 0x54000 ;
		if( 0 ) w->rate_x = 0x54000 ;	/* left out of the build */
		w->rate_gx = 0 ;
		w->rate_y = -0x1f000 ;
		w->rate_gy = 0 ;
		pl_spd_dir_set( w ) ;
		pl_atck_set( w, 51 ) ;
		return ;
	}
	if( w->atck_pk && w->atck_sw & KEY_DOWN && w->ground_y + 48 < w->xyz.y.w.h ){
		w->atck_type = 2 ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 5 ;
		w->routine_3 = 0 ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0x54000 ;
			w->rate_gx = 0 ;
			w->rate_y = -0x1f000 ;
			w->rate_gy = 0 ;
			break ;
		case 1 :
			w->rate_x = 0x34000 ;
			w->rate_gx = 0 ;
			w->rate_y = -0x2e000 ;
			w->rate_gy = 0 ;
			break ;
		case 2 :
			w->rate_x = 0x14000 ;
			w->rate_gx = 0 ;
			w->rate_y = -0x3d000 ;
			w->rate_gy = 0 ;
			break ;
		}
		pl_spd_dir_set( w ) ;
		pl_atck_set( w, w->atck_level + 52 ) ;
		return ;
	}
	{
		if( w->dir == 0 ){
			if( !w->atck_pk ){
				switch( w->atck_level ){
				case 0 :
					no = 18 ;
					break ;
				case 1 :
					no = 19 ;
					break ;
				case 2 :
					no = 20 ;
					break ;
				}
			}
			else {
				switch( w->atck_level ){
				case 0 :
					no = 21 ;
					break ;
				case 1 :
					no = 22 ;
					break ;
				case 2 :
					no = 23 ;
					break ;
				}
			}
		}
		else {
			if( !w->atck_pk ){
				switch( w->atck_level ){
				case 0 :
					no = 24 ;
					break ;
				case 1 :
					no = 25 ;
					break ;
				case 2 :
					no = 26 ;
					break ;
				}
			}
			else {
				switch( w->atck_level ){
				case 0 :
					no = 27 ;
					break ;
				case 1 :
					no = 28 ;
					break ;
				case 2 :
					no = 29 ;
					break ;
				}
			}
		}
		if( ( w->atck_sw & KEY_BACK ) != KEY_BACK ) no += 21 ;
		pl_atck_set( w, no ) ;
	}
}

/* the drill, down to the floor */
static void pl05_drill( PLAYER_WORK *w )
{
	pl_move( w ) ;
	pl_char_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		pl_land_set( w ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		w->timer += 5 ;
	}
}

/****************************************************************/
/*			The commands, the strongest first					*/
/****************************************************************/
void pl05_com_ck( PLAYER_WORK *w )
{
	if( strike_ck( w ) ) return ;
	if( inferno_ck( w ) ) return ;
	if( stream_ck( w ) ) return ;
	if( teleport_623p_ck( w ) ) return ;
	if( teleport_623k_ck( w ) ) return ;
	if( teleport_421p_ck( w ) ) return ;
	if( teleport_421k_ck( w ) ) return ;
	if( flame_ck( w ) ) return ;
	if( blast_ck( w ) ) return ;
	if( fire_ck( w ) ) return ;
	if( chouhatsu_ck( w ) ) return ;
	if( pl05_ex_ck( w ) ) return ;
}

int pl05_ex_ck( PLAYER_WORK *w )
{
	if( w->gc_attack_ok == 1 && com_6mpmk( w ) == 1 && pl_ex_ok_ck( w ) == 1 ){
		w->pl_sp_kind = 13 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 1 ;
		pl_ex_set( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Yoga Inferno */
static int inferno_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[8] ;

	if( com_236236p( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && !w->shot_out_cnt && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Yoga Strike, at level 3 only */
static int strike_ck( PLAYER_WORK *w )
{
	if( com_6321463214p( w, &w->com_w[9] ) == 1 && pl_gauge3_ck( w ) == 1 && !w->shot_out_cnt && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 9 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 2 ;
		pl_sa3_start( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Yoga Stream */
static int stream_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[10] ;

	if( com_236236k2( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && !w->shot_out_cnt && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 10 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Yoga Teleports, with three punches or kicks; once in a jump */
static int teleport_623p_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( com_623p( w, cw ) == 1 && com_pp2( w ) == 1 ){
		if( !w->jump_flag ){
			if( pl_sp_ok_ck( w ) == 1 ){
				pl_sp_set( w ) ;
				w->pl_sp_kind = 3 ;
				w->rl_flag = w->rl_waza ;
				w->atck_flag = 0 ;
				pl_sp_start_p( w, cw ) ;
				w->atck_pk = 0 ;
				w->atck_level = 0 ;
				return 1 ;
			}
		}
		else if( !PL05_LW( w )->air_move_flag && pl_jsp_ok_ck( w ) == 1 ){
			pl_sp_set( w ) ;
			w->pl_sp_kind = 3 ;
			w->atck_flag = 0 ;
			pl_sp_start_p( w, cw ) ;
			w->atck_pk = 0 ;
			w->atck_level = 0 ;
			PL05_LW( w )->air_move_flag = 1 ;
			return 1 ;
		}
	}
	return 0 ;
}

static int teleport_623k_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[11] ;

	if( com_623k( w, cw ) == 1 && com_kk2( w ) == 1 ){
		if( !w->jump_flag ){
			if( pl_sp_ok_ck( w ) == 1 ){
				pl_sp_set( w ) ;
				w->pl_sp_kind = 3 ;
				w->rl_flag = w->rl_waza ;
				w->atck_flag = 0 ;
				pl_sp_start_k( w, cw ) ;
				w->atck_pk = 1 ;
				w->atck_level = 0 ;
				return 1 ;
			}
		}
		else if( !PL05_LW( w )->air_move_flag && pl_jsp_ok_ck( w ) == 1 ){
			pl_sp_set( w ) ;
			w->pl_sp_kind = 3 ;
			w->atck_flag = 0 ;
			pl_sp_start_k( w, cw ) ;
			w->atck_pk = 1 ;
			w->atck_level = 0 ;
			PL05_LW( w )->air_move_flag = 1 ;
			return 1 ;
		}
	}
	return 0 ;
}

static int teleport_421p_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;

	if( com_421p( w, cw ) == 1 && com_pp2( w ) == 1 ){
		if( !w->jump_flag ){
			if( pl_sp_ok_ck( w ) == 1 ){
				pl_sp_set( w ) ;
				w->pl_sp_kind = 7 ;
				w->rl_flag = w->rl_waza ;
				w->atck_flag = 0 ;
				pl_sp_start_p( w, cw ) ;
				w->atck_pk = 0 ;
				w->atck_level = 0 ;
				return 1 ;
			}
		}
		else if( !PL05_LW( w )->air_move_flag && pl_jsp_ok_ck( w ) == 1 ){
			pl_sp_set( w ) ;
			w->pl_sp_kind = 7 ;
			w->atck_flag = 0 ;
			pl_sp_start_p( w, cw ) ;
			w->atck_pk = 0 ;
			w->atck_level = 0 ;
			PL05_LW( w )->air_move_flag = 1 ;
			return 1 ;
		}
	}
	return 0 ;
}

static int teleport_421k_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[12] ;

	if( com_421k( w, cw ) == 1 && com_kk2( w ) == 1 ){
		if( !w->jump_flag ){
			if( pl_sp_ok_ck( w ) == 1 ){
				pl_sp_set( w ) ;
				w->pl_sp_kind = 7 ;
				w->rl_flag = w->rl_waza ;
				w->atck_flag = 0 ;
				pl_sp_start_k( w, cw ) ;
				w->atck_pk = 1 ;
				w->atck_level = 0 ;
				return 1 ;
			}
		}
		else if( !PL05_LW( w )->air_move_flag && pl_jsp_ok_ck( w ) == 1 ){
			pl_sp_set( w ) ;
			w->pl_sp_kind = 7 ;
			w->atck_flag = 0 ;
			pl_sp_start_k( w, cw ) ;
			w->atck_pk = 1 ;
			w->atck_level = 0 ;
			PL05_LW( w )->air_move_flag = 1 ;
			return 1 ;
		}
	}
	return 0 ;
}

/* the Yoga Flame */
static int flame_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( com_63214p( w, cw ) == 1 && !w->shot_out_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Yoga Blast */
static int blast_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( com_63214k( w, cw ) == 1 && !w->shot_out_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Yoga Fire */
static int fire_ck( PLAYER_WORK *w )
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

/* the taunt: on the ground, or once in a jump */
static int chouhatsu_ck( PLAYER_WORK *w )
{
	if( com_start( w ) == 1 ){
		if( w->jump_flag ){
			if( !PL05_LW( w )->air_move_flag && pl_jsp_ok_ck( w ) == 1 ){
				pl_sp_set( w ) ;
				w->pl_sp_kind = 5 ;
				w->rl_flag = w->rl_waza ;
				return 1 ;
			}
		}
		else if( pl_sp_ok_ck( w ) == 1 ){
			pl_sp_set( w ) ;
			w->pl_sp_kind = 4 ;
			w->rl_flag = w->rl_waza ;
			return 1 ;
		}
	}
	return 0 ;
}

/****************************************************************/
/*			Whether the special move can be cancelled			*/
/****************************************************************/
int pl05_cancel_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 3 :
	case 7 :
	case 11 :
	case 12 :
		w->dir = w->rl_flag ^ w->em_dir ;
		if( !w->atck_level ) w->atck_pk = 0 ;
		else w->atck_pk = 1 ;
		w->atck_flag = 0 ;
		return 1 ;
	default :
		break ;
	case 4 :
		if( !w->jump_flag ){
			w->atck_flag = 0 ;
			return 1 ;
		}
		break ;
	case 0 :
	case 1 :
	case 2 :
		if( w->jump_flag == 0 && w->shot_out_cnt == 0 ) return 1 ;
		break ;
	case 5 :
		if( w->jump_flag != 0 ){
			w->atck_flag = 0 ;
			return 1 ;
		}
		break ;
	case 9 :
		if( w->jump_flag == 0 && w->shot_out_cnt == 0 ) return pl_gauge3_cancel_ck( w ) ;
		break ;
	case 8 :
	case 10 :
		if( w->jump_flag == 0 && w->shot_out_cnt == 0 ) return pl_gauge_cancel_ck( w ) ;
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl05_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl05_fire,
		pl05_flame,
		pl05_blast,
		pl05_teleport,
		pl05_chouhatsu,
		pl05_jchouhatsu,
		pl05_sa6,
		pl05_teleport_b,
		pl05_inferno,
		pl05_strike,
		pl05_stream,
		pl05_teleport,
		pl05_teleport,
		pl05_ex,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/* the Yoga Fire */
static void pl05_fire( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl05_fire0,
		pl05_fire1,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl05_fire0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 11 ) ;
}

static void pl05_fire1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		shl05_fire_set( w, 0, 0 ) ;
		pl_sound_set( w, 40 ) ;
	}
}

/* the Yoga Flame: held till its flame is gone */
static void pl05_flame( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl05_flame0,
		pl05_flame1,
		pl05_flame2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl05_flame0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 14 ) ;
}

static void pl05_flame1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		shl05_fire_set( w, 1, 0 ) ;
		pl_sound_set( w, 41 ) ;
	}
}

static void pl05_flame2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->ef_w ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 17 ) ;
	}
}

/* the Yoga Blast */
static void pl05_blast( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl05_blast0,
		pl05_blast1,
		pl05_blast2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl05_blast0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->low_atck_flag = 1 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 18 ) ;
}

static void pl05_blast1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		shl05_fire_set( w, 2, 0 ) ;
		pl_sound_set( w, 41 ) ;
	}
}

static void pl05_blast2( PLAYER_WORK *w )
{
	if( !w->ef_w ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 21 ) ;
	}
}

/* the Yoga Teleport: he fades out, moves by the opponent and fades back in */
static void pl05_teleport( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl05_teleport0,
		pl05_teleport1,
		pl05_teleport2,
		pl05_teleport3,
		pl_sp_end,
	} ;

	w->push_prio_flag = 1 ;
	tbl[w->routine_3]( w ) ;
}

static void pl05_teleport0( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->orig_cancel_ng = 1 ;
	PL05_LW( w )->warp_em_x = em->xyz.x.w.h ;
#ifdef CVS2_REV2
	PL05_LW( w )->warp_alpha = 10 ;
#else
	PL05_LW( w )->warp_alpha = 1.0f ;
#endif
	pl_char_set( w, 2, 7 ) ;
}

static void pl05_teleport1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
#ifdef CVS2_REV2
	if( PL05_LW( w )->warp_alpha > 0 ){
		PL05_LW( w )->warp_alpha = PL05_LW( w )->warp_alpha - 1 ;
		w->obj_flag = OBJ_TRNSL ;
		w->col.a = PL05_LW( w )->warp_alpha / 10.0f ;
	}
#else
	if( PL05_LW( w )->warp_alpha > 0.0f ){
		PL05_LW( w )->warp_alpha = PL05_LW( w )->warp_alpha - 0.1f ;
		w->obj_flag = OBJ_TRNSL ;
		w->col.a = PL05_LW( w )->warp_alpha ;
	}
#endif
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		PL05_LW( w )->move_timer = 32 ;
		if( ( PL05_LW( w )->warp_dist = w->xyz.x.w.h - PL05_LW( w )->warp_em_x ) < 0 ) PL05_LW( w )->warp_dist = -PL05_LW( w )->warp_dist ;
		if( !w->atck_pk ) w->rate_x = 0x40000 ;
		else w->rate_x = 0x80000 ;
		w->rate_gx = 0 ;
		pl_spd_dir_set( w ) ;
	}
}

/* out of sight, then back facing the opponent */
static void pl05_teleport2( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_move_x( w ) ;
	if( PL05_LW( w )->move_timer -- == 0 ){
		w->routine_3 ++ ;
		w->obj_flag = OBJ_TRNSL ;
		w->col.a = 0.0f ;
		pl_char_set( w, 2, 8 ) ;
		pl_move_x( w ) ;
		if( w->xyz.x.w.h - em->xyz.x.w.h < 0 ) w->rl_flag = 1 ;
		else w->rl_flag = 0 ;
	}
}

static void pl05_teleport3( PLAYER_WORK *w )
{
	Sint32 spd ;

#ifdef CVS2_REV2
	if( PL05_LW( w )->warp_alpha < 20 ){
		PL05_LW( w )->warp_alpha = PL05_LW( w )->warp_alpha + 1 ;
		w->obj_flag = OBJ_TRNSL ;
		w->col.a = PL05_LW( w )->warp_alpha / 20.0f ;
	}
#else
	if( PL05_LW( w )->warp_alpha < 1.0f ){
		PL05_LW( w )->warp_alpha = PL05_LW( w )->warp_alpha + 0.05f ;
		w->obj_flag = OBJ_TRNSL ;
		w->col.a = PL05_LW( w )->warp_alpha ;
	}
#endif
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		if( !w->jump_flag ){
			w->routine_3 ++ ;
			w->obj_flag = 0 ;
			w->col.a = 1.0f ;
			pl_land_se_set( w ) ;
			pl_char_set( w, 2, 44 ) ;
		}
		else {
			w->dir = 0 ;
			w->rate_x = spd = 0 ;
			w->rate_gx = spd ;
			w->rate_y = spd ;
			w->rate_gy = -0x5000 ;
			pl_jump_fall_set( w ) ;
			w->orig_cancel_ng = 0 ;
			w->routine_3 = 1 ;
		}
	}
}

/* the taunt, on the ground */
static void pl05_chouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl05_chouhatsu0,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl05_chouhatsu0( PLAYER_WORK *w )
{
	pl_chouhatsu_set( w ) ;
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	pl_char_set( w, 2, 9 ) ;
}

/* the taunt in the air: he floats down, and can drift with the stick */
static void pl05_jchouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl05_jchouhatsu0,
		pl05_jchouhatsu1,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl05_jchouhatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	pl_chouhatsu_set( w ) ;
	w->timer = 240 ;
	w->rate_x = 0 ;
	w->rate_gx = 0 ;
	w->rate_y = 0x8000 ;
	w->rate_gy = -0x800 ;
	pl_char_set( w, 2, 10 ) ;
}

static void pl05_jchouhatsu1( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	pl_char_move( w ) ;
	if( w->rate_y < -0x20000 ) w->rate_y -= w->rate_gy ;
	if( !w->cpu_flag && w->pad_sw.now & ( KEY_LEFT | KEY_RIGHT ) ){
		if( w->pad_sw.now & KEY_LEFT ) w->xyz.x.l -= 0x4000 ;
		else w->xyz.x.l += 0x4000 ;
	}
	if( pl_land_ck( w ) == 1 || -- w->timer == 0 ) pl_jump_fall_set( w ) ;
}

/* a super combo no command here starts */
static void pl05_sa6( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl05_sa6_0,
		pl05_sa6_1,
		pl05_sa6_2,
		pl05_sa6_3,
		pl05_sa6_4,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl05_sa6_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL05_LW( w )->move_timer = 50 ;
	w->kabe_push_ng = 1 ;
	pl_char_set( w, 2, 25 ) ;
	pl_sa_freeze_set( w ) ;
}

static void pl05_sa6_1( PLAYER_WORK *w )
{
	PL05_LW( w )->move_timer -- ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 36, 90 ) ;
		pl_sound_set( w, 29 ) ;
	}
	pl_char_move( w ) ;
}

static void pl05_sa6_2( PLAYER_WORK *w )
{
	if( PL05_LW( w )->move_timer -- <= 0 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
		w->dir = 16 ;
		pl_char_set( w, 2, w->atck_level + 26 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl05_sa6_3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pl_sound_set( w, 30 ) ;
	}
}

static void pl05_sa6_4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->kabe_push_ng = 0 ;
		pl_char_set( w, 2, w->atck_level + 39 ) ;
	}
}

/* the Yoga Teleport backwards */
static void pl05_teleport_b( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl05_teleport_b0,
		pl05_teleport_b1,
		pl05_teleport2,
		pl05_teleport3,
		pl_sp_end,
	} ;

	w->push_prio_flag = 1 ;
	tbl[w->routine_3]( w ) ;
}

static void pl05_teleport_b0( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->orig_cancel_ng = 1 ;
	PL05_LW( w )->warp_em_x = em->xyz.x.w.h ;
#ifdef CVS2_REV2
	PL05_LW( w )->warp_alpha = 10 ;
#else
	PL05_LW( w )->warp_alpha = 1.0f ;
#endif
	pl_char_set( w, 2, 7 ) ;
}

static void pl05_teleport_b1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
#ifdef CVS2_REV2
	if( PL05_LW( w )->warp_alpha > 0 ){
		PL05_LW( w )->warp_alpha = PL05_LW( w )->warp_alpha - 1 ;
		w->obj_flag = OBJ_TRNSL ;
		w->col.a = PL05_LW( w )->warp_alpha / 10.0f ;
	}
#else
	if( PL05_LW( w )->warp_alpha > 0.0f ){
		PL05_LW( w )->warp_alpha = PL05_LW( w )->warp_alpha - 0.1f ;
		w->obj_flag = OBJ_TRNSL ;
		w->col.a = PL05_LW( w )->warp_alpha ;
	}
#endif
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		PL05_LW( w )->move_timer = 22 ;
		if( ( PL05_LW( w )->warp_dist = w->xyz.x.w.h - PL05_LW( w )->warp_em_x ) < 0 ) PL05_LW( w )->warp_dist = -PL05_LW( w )->warp_dist ;
		if( !w->atck_pk ) w->rate_x = -0x700000 ;
		else w->rate_x = -0xf00000 ;
		w->rate_gx = 0 ;
		pl_spd_dir_set( w ) ;
		pl_move_x( w ) ;
	}
}

/* the Yoga Inferno */
static void pl05_inferno( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl05_inferno0,
		pl05_inferno1,
		pl05_inferno2,
		pl05_inferno3,
		pl05_inferno4,
		pl_sp_end,
	} ;
	static Uint8 lv_tbl[] = { 3, 5, 7 } ;	/* not read */

	tbl[w->routine_3]( w ) ;
}

static void pl05_inferno0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->kabe_push_ng = 1 ;
	pl_char_set( w, 2, 37 ) ;
	pl_sa_freeze_set( w ) ;
}

static void pl05_inferno1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 36, 90 ) ;
		pl_sound_set( w, 29 ) ;
	}
	pl_char_move( w ) ;
}

static void pl05_inferno2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

static void pl05_inferno3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		shl05_fire_set( w, 3, 0 ) ;
		pl_sound_set( w, 31 ) ;
		pl_se48_set( w ) ;
		pl_sound_set( w, 44 ) ;
	}
}

static void pl05_inferno4( PLAYER_WORK *w )
{
	if( !w->ef_w ){
		w->routine_3 ++ ;
		w->kabe_push_ng = 0 ;
		pl_char_set( w, 2, 38 ) ;
	}
}

/* the Yoga Strike */
static void pl05_strike( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl05_strike0,
		pl05_strike1,
		pl05_strike2,
		pl05_strike3,
		pl05_strike4,
		pl_sp_end,
	} ;
	static Uint8 lv_tbl[] = { 3, 5, 7 } ;	/* not read */

	tbl[w->routine_3]( w ) ;
}

static void pl05_strike0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->kabe_push_ng = 1 ;
	w->atck_level = 2 ;
	pl_char_set( w, 2, 35 ) ;
	pl_sa_freeze_set( w ) ;
}

static void pl05_strike1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 36, 90 ) ;
		pl_sound_set( w, 29 ) ;
	}
	pl_char_move( w ) ;
}

static void pl05_strike2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

static void pl05_strike3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		shl05_fire_set( w, 5, 0 ) ;
		pl_sound_set( w, 44 ) ;
	}
}

static void pl05_strike4( PLAYER_WORK *w )
{
	if( !w->ef_w ){
		w->routine_3 ++ ;
		w->kabe_push_ng = 0 ;
		pl_char_set( w, 2, 36 ) ;
	}
}

/* the Yoga Stream */
static void pl05_stream( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl05_stream0,
		pl05_stream1,
		pl05_stream2,
		pl05_stream3,
		pl05_stream4,
		pl_sp_end,
	} ;
	static Uint8 lv_tbl[] = { 3, 5, 7 } ;	/* not read */

	tbl[w->routine_3]( w ) ;
}

static void pl05_stream0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->low_atck_flag = 1 ;
	w->kabe_push_ng = 1 ;
	pl_char_set( w, 2, 42 ) ;
	pl_sa_freeze_set( w ) ;
}

static void pl05_stream1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 59, 41 ) ;
		pl_sound_set( w, 29 ) ;
	}
	pl_char_move( w ) ;
}

static void pl05_stream2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

static void pl05_stream3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		shl05_fire_set( w, 4, 0 ) ;
		pl_sound_set( w, 44 ) ;
	}
}

static void pl05_stream4( PLAYER_WORK *w )
{
	if( !w->ef_w ){
		w->routine_3 ++ ;
		w->kabe_push_ng = 0 ;
		pl_char_set( w, 2, 43 ) ;
	}
}

/* the EX move: a slide forward */
static void pl05_ex( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl05_ex0,
		pl05_ex1,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl05_ex0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0xb0000 ;
	w->rate_gx = -0x10000 ;
	ef_dir_set( w, w->rl_flag ) ;
	pl_char_set( w, 2, 45 ) ;
}

static void pl05_ex1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ) pl_move_x_dir( w ) ;
	if( w->rate_x < 0 ){
		w->routine_3 ++ ;
		pl_spd_clear( w ) ;
		pl_char_set( w, 2, 46 ) ;
	}
}

/****************************************************************/
/*			The throws											*/
/****************************************************************/
void pl05_catch( PLAYER_WORK *w )
{
	static void ( *tbl0[] )( PLAYER_WORK *w ) = {
		pl05_catch0_0,
		pl05_catch0_1,
		pl05_catch0_2,
		pl_sp_end,
	} ;
	static void ( *tbl1[] )( PLAYER_WORK *w ) = {
		pl05_catch1_0,
		pl05_catch1_1,
		pl05_catch1_2,
	} ;

	if( !w->catch_pk ) tbl0[w->routine_3]( w ) ;
	else tbl1[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

/* the hold: he strikes the opponent held till it breaks free */
static void pl05_catch0_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer = 180 ;
	w->timer0 = 0 ;
	w->timer1 = 0 ;
	pl_char_set( w, 2, 4 ) ;
	pl05_catch0_1( w ) ;
}

static void pl05_catch0_1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		ef_at_set( w, -46, 70 ) ;
		if( !w->timer0 ){
			w->timer0 ++ ;
			pl_catch_hold_hit_set( w, 2 ) ;
		}
		else pl_catch_hold_hit_set( w, 3 ) ;
		if( em->vitality <= 0 || w->timer1 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, 5 ) ;
			return ;
		}
	}
	pl_catch_renda_move( w ) ;
	if( w->timer0 != 0 && pl_catch_escape_ck( w, em ) == 1 ) w->timer1 = 1 ;
}

static void pl05_catch0_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		pl_catch_set( w, 1 ) ;
		ef_at_set( w, -46, 70 ) ;
	}
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

/* the throw behind */
static void pl05_catch1_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 6 ) ;
	w->rl_flag ^= 1 ;
	w->rl_waza ^= 1 ;
}

static void pl05_catch1_1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		pl_catch_set( w, 4 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl05_catch1_2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->rl_flag ^= 1 ;
		pl_nml_set( w ) ;
	}
	else pl_char_move( w ) ;
}
