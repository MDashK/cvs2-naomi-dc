/* Ken (character 01): his entrance, normal attacks, special moves and super combos, each a run of
   steps by routine_3 from the tables the shared player code calls. */
#include "player.h"

static void pl01_t3_0( PLAYER_WORK *w ) ;
static void pl01_t3_1( PLAYER_WORK *w ) ;
static void pl01_t3_2( PLAYER_WORK *w ) ;
static void pl01_t3_3( PLAYER_WORK *w ) ;
static void pl01_appear_0( PLAYER_WORK *w ) ;
static void pl01_appear_1( PLAYER_WORK *w ) ;
static void pl01_appear_2( PLAYER_WORK *w ) ;
static void pl01_appear00_0( PLAYER_WORK *w ) ;
static void pl01_appear00_1( PLAYER_WORK *w ) ;
static void pl01_appear00_2( PLAYER_WORK *w ) ;
static void pl01_appear00_3( PLAYER_WORK *w ) ;
static void pl01_appear00_4( PLAYER_WORK *w ) ;
static void pl01_appear18_0( PLAYER_WORK *w ) ;
static void pl01_appear18_1( PLAYER_WORK *w ) ;
static void pl01_atck_p0( PLAYER_WORK *w ) ;
static void pl01_atck_k0( PLAYER_WORK *w ) ;
static void pl01_atck_cp0( PLAYER_WORK *w ) ;
static void pl01_atck_ck0( PLAYER_WORK *w ) ;
static int shippu_ck( PLAYER_WORK *w ) ;
static int shinryu_ck( PLAYER_WORK *w ) ;
static int reppa_ck( PLAYER_WORK *w ) ;
static int shouryu_ck( PLAYER_WORK *w ) ;
static int sp10_ck( PLAYER_WORK *w ) ;
static int sp11_ck( PLAYER_WORK *w ) ;
static int zenpou_ck( PLAYER_WORK *w ) ;
static int hadou_ck( PLAYER_WORK *w ) ;
static int tatsu_ck( PLAYER_WORK *w ) ;
static int chouhatsu_ck( PLAYER_WORK *w ) ;
int pl01_ex_ck( PLAYER_WORK *w ) ;
static void pl01_shouryu( PLAYER_WORK *w ) ;
static void pl01_shouryu0( PLAYER_WORK *w ) ;
static void pl01_shouryu1( PLAYER_WORK *w ) ;
static void pl01_shouryu2( PLAYER_WORK *w ) ;
static void pl01_shouryu3( PLAYER_WORK *w ) ;
static void pl01_hadou( PLAYER_WORK *w ) ;
static void pl01_hadou0( PLAYER_WORK *w ) ;
static void pl01_hadou1( PLAYER_WORK *w ) ;
static void pl01_tatsu( PLAYER_WORK *w ) ;
static void pl01_tatsu0( PLAYER_WORK *w ) ;
static void pl01_tatsu1( PLAYER_WORK *w ) ;
static void pl01_tatsu2( PLAYER_WORK *w ) ;
static void pl01_tatsu3( PLAYER_WORK *w ) ;
static void pl01_jtatsu( PLAYER_WORK *w ) ;
static void pl01_jtatsu0( PLAYER_WORK *w ) ;
static void pl01_jtatsu1( PLAYER_WORK *w ) ;
static void pl01_jtatsu2( PLAYER_WORK *w ) ;
static void pl01_jtatsu3( PLAYER_WORK *w ) ;
static void pl01_jtatsu4( PLAYER_WORK *w ) ;
static void pl01_jtatsu_land( PLAYER_WORK *w ) ;
static void pl01_shinryu( PLAYER_WORK *w ) ;
static void pl01_shinryu0( PLAYER_WORK *w ) ;
static void pl01_shinryu1( PLAYER_WORK *w ) ;
static void pl01_shinryu2( PLAYER_WORK *w ) ;
static void pl01_shinryu_pos( PLAYER_WORK *w ) ;
static void pl01_shinryu3( PLAYER_WORK *w ) ;
static void pl01_shinryu4( PLAYER_WORK *w ) ;
static void pl01_shinryu5( PLAYER_WORK *w ) ;
static void pl01_reppa( PLAYER_WORK *w ) ;
static void pl01_reppa0( PLAYER_WORK *w ) ;
static void pl01_reppa1( PLAYER_WORK *w ) ;
static void pl01_reppa2( PLAYER_WORK *w ) ;
static void pl01_reppa3( PLAYER_WORK *w ) ;
static void pl01_reppa4( PLAYER_WORK *w ) ;
static void pl01_reppa5( PLAYER_WORK *w ) ;
static void pl01_zenpou( PLAYER_WORK *w ) ;
static void pl01_zenpou0( PLAYER_WORK *w ) ;
static void pl01_zenpou1( PLAYER_WORK *w ) ;
static void pl01_chouhatsu( PLAYER_WORK *w ) ;
static void pl01_chouhatsu0( PLAYER_WORK *w ) ;
static void pl01_sp8( PLAYER_WORK *w ) ;
static void pl01_sp8_0( PLAYER_WORK *w ) ;
static void pl01_sp8_1( PLAYER_WORK *w ) ;
static void pl01_sp8_2( PLAYER_WORK *w ) ;
static void pl01_sp8_3( PLAYER_WORK *w ) ;
static void pl01_shippu( PLAYER_WORK *w ) ;
static void pl01_shippu0( PLAYER_WORK *w ) ;
static void pl01_shippu1( PLAYER_WORK *w ) ;
static void pl01_shippu2( PLAYER_WORK *w ) ;
static void pl01_shippu3( PLAYER_WORK *w ) ;
static void pl01_shippu4( PLAYER_WORK *w ) ;
static void pl01_shippu5( PLAYER_WORK *w ) ;
static void pl01_shippu6( PLAYER_WORK *w ) ;
static void pl01_shippu7( PLAYER_WORK *w ) ;
static void pl01_shippu_step( PLAYER_WORK *w ) ;
static void pl01_sp10( PLAYER_WORK *w ) ;
static void pl01_sp10_0( PLAYER_WORK *w ) ;
static void pl01_sp10_1( PLAYER_WORK *w ) ;
static void pl01_sp10_2( PLAYER_WORK *w ) ;
static void pl01_sp10_3( PLAYER_WORK *w ) ;
static void pl01_sp11( PLAYER_WORK *w ) ;
static void pl01_sp11_0( PLAYER_WORK *w ) ;
static void pl01_sp11_1( PLAYER_WORK *w ) ;
static void pl01_sp11_2( PLAYER_WORK *w ) ;
static void pl01_ex( PLAYER_WORK *w ) ;
static void pl01_ex0( PLAYER_WORK *w ) ;
static void pl01_ex1( PLAYER_WORK *w ) ;
static void pl01_ex2( PLAYER_WORK *w ) ;
static void pl01_ex3( PLAYER_WORK *w ) ;
static void pl01_catch0_0( PLAYER_WORK *w ) ;
static void pl01_catch0_1( PLAYER_WORK *w ) ;
static void pl01_catch_end( PLAYER_WORK *w ) ;
static void pl01_catch1_0( PLAYER_WORK *w ) ;
static void pl01_catch1_1( PLAYER_WORK *w ) ;
static void pl01_jcatch0( PLAYER_WORK *w ) ;
static void pl01_jcatch1( PLAYER_WORK *w ) ;
static void pl01_jcatch2( PLAYER_WORK *w ) ;
static void pl01_jcatch3( PLAYER_WORK *w ) ;
static void pl01_jcatch4( PLAYER_WORK *w ) ;

/****************************************************************/
void pl01_ef_set( PLAYER_WORK *w )
{
	shl01_ef_init( w ) ;
}

/****************************************************************/
void pl01_t3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl01_t3_0,
		pl01_t3_1,
		pl01_t3_2,
		pl01_t3_3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl01_t3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl01_t3_1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl01_t3_2( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->win_no ){
	case 0 :
	case 3 :
		pl_voice_set( w, 4 ) ;
		break ;
	case 2 :
	case 5 :
		pl_voice_set( w, 5 ) ;
		break ;
	}
	pl_char_set( w, 0, w->win_no + 44 ) ;
}

static void pl01_t3_3( PLAYER_WORK *w )
{
	pl_act_end( w ) ;
}

/****************************************************************/
/*			The entrance: against Ryu and character 18 his own	*/
/****************************************************************/
void pl01_appear( PLAYER_WORK *w )
{
	static void ( *appear_tbl[] )( PLAYER_WORK *w ) = {
		pl01_appear_0,
		pl01_appear_1,
		pl01_appear_2,
	} ;
	static void ( *appear00_tbl[] )( PLAYER_WORK *w ) = {
		pl01_appear00_0,
		pl01_appear00_1,
		pl01_appear00_2,
		pl01_appear00_3,
		pl01_appear00_4,
	} ;
	static void ( *appear18_tbl[] )( PLAYER_WORK *w ) = {
		pl01_appear18_0,
		pl01_appear18_1,
	} ;

	PLAYER_WORK *em = w->em_w ;

	if( em->pl_type == PL_RYU ) appear00_tbl[w->routine_3]( w ) ;
	else if( em->pl_type == PL_TERRY ) appear18_tbl[w->routine_3]( w ) ;
	else appear_tbl[w->routine_3]( w ) ;
}

static void pl01_appear_0( PLAYER_WORK *w )
{
	if( w->pl_index == Sys->winner ){
		pl_nml_set( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	pl_char_set( w, 0, 36 ) ;
}

static void pl01_appear_1( PLAYER_WORK *w )
{
	if( Sys->move_stop ) return ;
	w->routine_3 ++ ;
	switch( random() & 1 ){
	case 0 :
		pl_voice_set( w, 0 ) ;
		break ;
	case 1 :
		pl_voice_set( w, 1 ) ;
		break ;
	}
	pl_char_move( w ) ;
}

static void pl01_appear_2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = 0 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
		w->entrance_flag = 0 ;
		pl_char_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}

/* against Ryu: he jumps in from off the screen */
static void pl01_appear00_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->scroll_stop = 1 ;
	if( w->pl_index == 0 ) w->xyz.x.w.h = -30 ;
	else w->xyz.x.w.h = 30 ;
	pl_char_set( w, 0, 80 ) ;
}

static void pl01_appear00_1( PLAYER_WORK *w )
{
	if( Sys->move_stop == 0 ){
		if( w->cg_end_flag < 0 ){
			w->routine_3 ++ ;
			pl_sound_set( w, 59 ) ;
			pl_char_set( w, 0, 33 ) ;
		}
		else pl_char_move( w ) ;
	}
}

static void pl01_appear00_2( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = 0x58000 ;
		w->rate_y = 0x68000 ;
		w->rate_gx = -0x1000 ;
		w->rate_gy = -0x8000 ;
		if( w->rl_flag != 0 ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		pl_se63_set( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl01_appear00_3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move_x( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		w->scroll_stop = 0 ;
		if( w->pl_index == 0 ) w->xyz.x.l = -0x640000 ;
		else w->xyz.x.l = 0x640000 ;
		pl_floor_set( w ) ;
		pl_se55_set( w ) ;
		pl_char_set( w, 0, 35 ) ;
	}
}

static void pl01_appear00_4( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = 0 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
		w->entrance_flag = 0 ;
		pl_char_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl01_appear18_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 81 ) ;
}

static void pl01_appear18_1( PLAYER_WORK *w )
{
	if( Sys->move_stop == 0 ){
		if( w->cg_end_flag < 0 ){
			w->routine_0 = PL_FIGHT ;
			w->routine_1 = 0 ;
			w->routine_2 = 0 ;
			w->routine_3 = 0 ;
			w->entrance_flag = 0 ;
			pl_char_set( w, 0, 0 ) ;
		}
		else pl_char_move( w ) ;
	}
}

/****************************************************************/
/*			The normal attacks, standing and crouching			*/
/****************************************************************/
void pl01_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl01_atck_p0,
		pl_atck_wait,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl01_atck_k0,
		pl_atck_wait,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl01_atck_cp0,
		pl_atck_wait,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl01_atck_ck0,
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
static void pl01_atck_p0( PLAYER_WORK *w )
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
		if( w->em_dist < 58 ) no = 4 ;
		else no = 5 ;
		break ;
	}
	pl_atck_set( w, no ) ;
}

/* the kicks, near and far, and forward with the medium and heavy */
static void pl01_atck_k0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_dist < 48 ) no = 6 ;
		else no = 7 ;
		break ;
	case 1 :
		if( w->atck_sw & KEY_FORWARD ) no = 30 ;
		else if( w->em_dist < 48 ) no = 8 ;
		else no = 9 ;
		break ;
	case 2 :
		if( w->atck_sw & KEY_FORWARD ) no = 31 ;
		else if( w->em_dist < 56 ) no = 10 ;
		else no = 11 ;
		break ;
	}
	pl_atck_set( w, no ) ;
}

static void pl01_atck_cp0( PLAYER_WORK *w )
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

static void pl01_atck_ck0( PLAYER_WORK *w )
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
/*			The normal attacks in a jump						*/
/****************************************************************/
void pl01_jatck( PLAYER_WORK *w )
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
void pl01_com_ck( PLAYER_WORK *w )
{
	if( shippu_ck( w ) ) return ;
	if( shinryu_ck( w ) ) return ;
	if( reppa_ck( w ) ) return ;
	if( shouryu_ck( w ) ) return ;
	if( sp10_ck( w ) ) return ;
	if( sp11_ck( w ) ) return ;
	if( zenpou_ck( w ) ) return ;
	if( hadou_ck( w ) ) return ;
	if( tatsu_ck( w ) ) return ;
	if( chouhatsu_ck( w ) ) return ;
	if( pl01_ex_ck( w ) ) return ;
}

/****************************************************************/
/*			Whether the special move can be cancelled			*/
/****************************************************************/
int pl01_cancel_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 4 :
	case 5 :
		if( !w->jump_flag ) return pl_gauge_cancel_ck( w ) ;
		break ;
	case 9 :
		if( !w->jump_flag ) return pl_gauge3_cancel_ck( w ) ;
		break ;
	case 6 :
	case 7 :
		w->atck_flag = 0 ;
	case 0 :
	case 2 :
	case 10 :
		if( w->jump_flag == 0 ) return 1 ;
		break ;
	case 13 :
		if( !w->jump_flag ){
			w->atck_level = 0 ;
			return 1 ;
		}
		break ;
	case 12 :
		if( w->jump_flag == 0 ){
			w->atck_level = 1 ;
			return 1 ;
		}
		break ;
	case 11 :
		if( w->jump_flag == 0 ){
			w->atck_level = 2 ;
			return 1 ;
		}
		else break ;
	case 8 :
		break ;
	case 1 :
		if( w->jump_flag == 0 && w->shot_out_cnt == 0 ) return 1 ;
		break ;
	case 3 :
		if( w->jump_flag ) return 1 ;
		break ;
	}
	return 0 ;
}

int pl01_ex_ck( PLAYER_WORK *w )
{
	if( w->gc_attack_ok == 1 && com_6mpmk( w ) == 1 && pl_ex_ok_ck( w ) == 1 ){
		w->pl_sp_kind = 14 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 1 ;
		pl_ex_set( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* Shippuu Jinraikyaku, level 3 only */
static int shippu_ck( PLAYER_WORK *w )
{
	if( com_214214k( w, &w->com_w[9] ) == 1 && pl_gauge3_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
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

/* Shinryuken */
static int shinryu_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( com_236236k( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Shoryureppa */
static int reppa_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( com_236236p2( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Shoryuken */
static int shouryu_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( com_623p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* move 10, read from back, down, down-back and a kick */
static int sp10_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[10] ;

	if( com_421k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 10 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Zenpou Tenshin, the roll */
static int zenpou_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( com_214p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Hadouken */
static int hadou_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( com_236p( w, cw ) == 1 && !w->shot_out_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Tatsumaki Senpuukyaku, on the ground or in the air */
static int tatsu_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( com_214k( w, cw ) == 1 ){
		if( !w->jump_flag ){
			if( pl_sp_ok_ck( w ) == 1 ){
				pl_sp_set( w ) ;
				w->pl_sp_kind = 2 ;
				w->rl_flag = w->rl_waza ;
				w->atck_flag = 1 ;
				pl_sp_start_k( w, cw ) ;
				return 1 ;
			}
		}
		else if( pl_jsp_ok_ck( w ) == 1 ){
			pl_sp_set( w ) ;
			w->pl_sp_kind = 3 ;
			w->atck_flag = 1 ;
			pl_sp_start_k( w, cw ) ;
			return 1 ;
		}
	}
	return 0 ;
}

/* move 11, from a half circle forward from the back and a kick */
static int sp11_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[11] ;

	if( com_41236k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 11 ;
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
		w->pl_sp_kind = 7 ;
		w->atck_flag = 0 ;
		w->rl_flag = w->rl_waza ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl01_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl01_shouryu,
		pl01_hadou,
		pl01_tatsu,
		pl01_jtatsu,
		pl01_shinryu,
		pl01_reppa,
		pl01_zenpou,
		pl01_chouhatsu,
		pl01_sp8,
		pl01_shippu,
		pl01_sp10,
		pl01_sp11,
		pl01_sp11,
		pl01_sp11,
		pl01_ex,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Shoryuken											*/
/*==============================================================*/
static void pl01_shouryu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl01_shouryu0,
		pl01_shouryu1,
		pl01_shouryu2,
		pl01_shouryu3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl01_shouryu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x40000 ;
		w->rate_y = 0x50000 ;
		break ;
	case 1 :
		w->rate_x = 0x78000 ;
		w->rate_y = 0x78000 ;
		break ;
	case 2 :
		w->rate_x = 0xb0000 ;
		w->rate_y = 0xa0000 ;
		shl01_ef_set( w, 0 ) ;
		break ;
	}
	w->rate_gx = -0x8000 ;
	w->rate_gy = -0x6000 ;
	pl_spd_dir_set( w ) ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level ) ;
}

static void pl01_shouryu1( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_se_set( w ) ;
		ef_hop_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl01_shouryu2( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( !w->rate_x ){
		w->routine_3 ++ ;
		if( w->atck_level == 2 ) shl01_ef_set( w, 1 ) ;
	}
	pl_char_move( w ) ;
}

static void pl01_shouryu3( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->atck_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 3 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Hadouken											*/
/*==============================================================*/
static void pl01_hadou( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl01_hadou0,
		pl01_hadou1,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl01_hadou0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 6 ) ;
}

static void pl01_hadou1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		shl01_hadou_set( w, 0 ) ;
		w->shot_out_cnt ++ ;
	}
}

/*==============================================================*/
/*			Tatsumaki Senpuukyaku								*/
/*==============================================================*/
static void pl01_tatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl01_tatsu0,
		pl01_tatsu1,
		pl01_tatsu2,
		pl01_tatsu3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl01_tatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->low_atck_flag = 1 ;
	w->jump_flag = 1 ;
	ef_hop_set( w ) ;
	w->rate_y = 0x40000 ;
	w->rate_gx = 0 ;
	w->rate_gy = -0x6000 ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x28000 ;
		w->timer0 = 0 ;
		break ;
	case 1 :
		w->rate_x = 0x32000 ;
		w->timer0 = 3 ;
		break ;
	case 2 :
		w->rate_x = 0x3c000 ;
		w->timer0 = 4 ;
		break ;
	}
	pl_spd_dir_set( w ) ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, 9 ) ;
}

static void pl01_tatsu1( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( w->rate_y <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 10 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl01_tatsu2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 && -- w->timer0 < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 13 ) ;
		return ;
	}
	pl_move_x( w ) ;
	pl_char_move( w ) ;
}

static void pl01_tatsu3( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 0, 17 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Tatsumaki Senpuukyaku in the air					*/
/*==============================================================*/
static void pl01_jtatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl01_jtatsu0,
		pl01_jtatsu1,
		pl01_jtatsu2,
		pl01_jtatsu3,
		pl01_jtatsu4,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl01_jtatsu0( PLAYER_WORK *w )
{
	Sint32 spd = 0 ;

	w->routine_3 ++ ;
	w->low_atck_flag = 1 ;
	if( w->rate_y >= 0 && w->xyz.y.w.h - w->ground_y > 40 ) w->rate_gy = -0x2000 ;
	if( w->rate_y >= 0 ){
		switch( w->atck_level ){
		case 0 :
			spd = 0x10000 ;
			break ;
		case 1 :
			spd = 0x18000 ;
			break ;
		case 2 :
			spd = 0x20000 ;
			break ;
		}
	}
	if( !w->rate_x ){
		if( w->rl_flag == 0 ) spd = -spd ;
	}
	else if( w->rate_x < 0 ) spd = -spd ;
	w->rate_x += spd ;
	w->rate_gx = 0 ;
	pl_atck_gauge_add( w, 4 ) ;
	w->timer0 = 2 ;
	pl_char_set( w, 2, w->atck_level + 14 ) ;
}

static void pl01_jtatsu1( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ) pl01_jtatsu_land( w ) ;
	else {
		if( w->cg_type != 0 ){
			w->cg_type = 0 ;
			if( -- w->timer0 == 0 ){
				w->routine_3 ++ ;
				pl_char_set( w, 2, 13 ) ;
				return ;
			}
		}
		pl_char_move( w ) ;
	}
}

static void pl01_jtatsu2( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ) pl01_jtatsu_land( w ) ;
	else if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->rate_gy = -0x5000 ;
		pl_char_set( w, 0, 51 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl01_jtatsu3( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ) pl01_jtatsu_land( w ) ;
	else pl_char_move( w ) ;
}

static void pl01_jtatsu4( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_crouch_set( w ) ;
	else pl_char_move( w ) ;
}

static void pl01_jtatsu_land( PLAYER_WORK *w )
{
	w->routine_3 = 4 ;
	pl_floor_set( w ) ;
	w->jump_flag = 0 ;
	w->atck_flag = 0 ;
	pl_land_se_set( w ) ;
	pl_land_ef_set( w, 0, 0 ) ;
	pl_char_set( w, 2, 17 ) ;
}

/*==============================================================*/
/*			Shinryuken											*/
/*==============================================================*/
static void pl01_shinryu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl01_shinryu0,
		pl01_shinryu1,
		pl01_shinryu2,
		pl01_shinryu3,
		pl01_shinryu4,
		pl01_shinryu5,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl01_shinryu0( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[] = { 0x70000, 0x80000, 0x90000 } ;

	w->routine_3 ++ ;
	w->rate_y = spd_tbl[w->atck_level] ;
	w->rate_gy = -0x6000 ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 18 ) ;
}

static void pl01_shinryu1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->timer0 = 9 ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -14, 26 ) ;
		pl01_shinryu_pos( w ) ;
	}
}

static void pl01_shinryu2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
		pl_char_set( w, 2, w->atck_level + 19 ) ;
	}
	else pl01_shinryu_pos( w ) ;
}

/* his height off the floor by the animation's frame */
static void pl01_shinryu_pos( PLAYER_WORK *w )
{
	static Sint16 pos_tbl[] = { 0, 0, 16, 36 } ;

	w->xyz.y.w.h = w->ground_y - pos_tbl[w->cg_type] ;
}

static void pl01_shinryu3( PLAYER_WORK *w )
{
	if( w->orig_combo_timer && w->atck_level == 0 && w->att_hit_ok ){
		w->att_hit_ok = 0 ;
		if( -- w->timer0 == 0 ) w->hit_end_flag = 1 ;
	}
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_hop_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl01_shinryu4( PLAYER_WORK *w )
{
	if( w->orig_combo_timer && w->atck_level == 0 && w->att_hit_ok ){
		w->att_hit_ok = 0 ;
		if( -- w->timer0 == 0 ) w->hit_end_flag = 1 ;
	}
	pl_move_y( w ) ;
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 22 ) ;
	}
	else if( w->cpu_flag ){
		if( ( random() & 31 ) < w->cpu_level ) w->cg_ctr = 1 ;
	}
	else if( w->pl_sw.chg != 0 ) w->cg_ctr = 1 ;
	pl_char_move( w ) ;
}

static void pl01_shinryu5( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->atck_flag = 0 ;
		pl_char_set( w, 2, w->atck_level + 23 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Shoryureppa										*/
/*==============================================================*/
static void pl01_reppa( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl01_reppa0,
		pl01_reppa1,
		pl01_reppa2,
		pl01_reppa3,
		pl01_reppa4,
		pl01_reppa5,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl01_reppa0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->dir = 1 ;
	w->rate_x = 0x80000 ;
	w->rate_gx = -0x8000 ;
	pl_spd_dir_set( w ) ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 26 ) ;
}

static void pl01_reppa1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -14, 26 ) ;
	}
	pl_char_move( w ) ;
}

/* the last Shoryuken's speeds in x and y, by the level */
static void pl01_reppa2( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[] = {
		0x80000, 0x80000,
		0xc0000, 0xa0000,
		0xc0000, 0xa0000,
	} ;

	pl_char_move( w ) ;
	if( w->cg_type < 0 ){
		w->routine_3 ++ ;
		w->rate_gx = -0x8000 ;
		w->rate_gy = -0x6000 ;
		w->rate_x = spd_tbl[w->atck_level * 2] ;
		w->rate_y = spd_tbl[w->atck_level * 2 + 1] ;
		pl_spd_dir_set( w ) ;
		return ;
	}
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		w->rate_x = 0x80000 ;
		w->rate_gx = -0x8000 ;
		pl_spd_dir_set( w ) ;
	}
	if( w->cg_type == 0 ){
		if( w->sa_stop_flag ){
			w->sa_stop_flag = 0 ;
			pl_sa_atck_set( w ) ;
			ef_follow_set( w, 16 ) ;
		}
		pl_move_x( w ) ;
		if( !w->rate_x ){
			w->rate_x = 0 ;
			w->rate_gx = 0 ;
		}
	}
}

static void pl01_reppa3( PLAYER_WORK *w )
{
	if( !w->rate_x ){
		w->routine_3 ++ ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
	}
	else {
		if( w->cg_type == 0 ){
			if( w->jump_flag == 0 ){
				w->jump_flag = 1 ;
				ef_hop_set( w ) ;
			}
			pl_move_y( w ) ;
		}
		pl_move_x( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl01_reppa4( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	if( w->rate_y < 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl01_reppa5( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_floor_set( w ) ;
		w->atck_flag = 0 ;
		pl_char_set( w, 2, w->atck_level + 29 ) ;
	}
	else if( !w->cg_type ) pl_char_move( w ) ;
}

/*==============================================================*/
/*			Zenpou Tenshin, the roll							*/
/*==============================================================*/
static void pl01_zenpou( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl01_zenpou0,
		pl01_zenpou1,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl01_zenpou0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->orig_cancel_ng = 1 ;
	if( w->rl_flag == 0 ) w->rate_x = -0x40000 ;
	else w->rate_x = 0x40000 ;
	w->rate_gx = 0 ;
	pl_char_set( w, 2, w->atck_level + 32 ) ;
}

static void pl01_zenpou1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		if( w->cg_type == 0 ) pl_move_x( w ) ;
		pl_char_move( w ) ;
	}
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl01_chouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl01_chouhatsu0,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl01_chouhatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
	pl_chouhatsu_set( w ) ;
	if( ( random() & 1 ) == 0 ) pl_sound_set( w, 16 ) ;
	else pl_sound_set( w, 17 ) ;
	pl_char_set( w, 2, 35 ) ;
}

/*==============================================================*/
/*			Move 8, a hop										*/
/*==============================================================*/
static void pl01_sp8( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl01_sp8_0,
		pl01_sp8_1,
		pl01_sp8_2,
		pl01_sp8_3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl01_sp8_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->jump_flag = 1 ;
	ef_hop_set( w ) ;
	w->rate_x = 0 ;
	w->rate_gx = 0 ;
	w->rate_y = 0x40000 ;
	w->rate_gy = -0x6000 ;
	pl_spd_dir_set( w ) ;
	pl_char_set( w, 2, 36 ) ;
}

static void pl01_sp8_1( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	if( w->rate_y <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 13 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl01_sp8_2( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_land_se_set( w ) ;
		pl_char_set( w, 0, 6 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl01_sp8_3( PLAYER_WORK *w )
{
	pl_nml_set( w ) ;
}

/*==============================================================*/
/*			Shippuu Jinraikyaku									*/
/*==============================================================*/
static void pl01_shippu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl01_shippu0,
		pl01_shippu1,
		pl01_shippu2,
		pl01_shippu3,
		pl01_shippu4,
		pl01_shippu5,
		pl01_shippu6,
		pl01_shippu7,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl01_shippu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_level = 2 ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 37 ) ;
}

static void pl01_shippu1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 1, 25 ) ;
		ef_follow_set( w, 16 ) ;
	}
}

static void pl01_shippu2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		w->timer = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

static void pl01_shippu3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type != 0 ){
		if( w->cg_type < 0 ) w->routine_3 ++ ;
		w->cg_type = 0 ;
		pl01_shippu_step( w ) ;
	}
}

static void pl01_shippu4( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->jump_flag = 1 ;
	w->rate_x = 0x60000 ;
	w->rate_gx = -0x5000 ;
	w->rate_y = 0x78000 ;
	w->rate_gy = -0x3000 ;
	pl_jump_se_set( w ) ;
	pl_char_set( w, 2, 38 ) ;
}

static void pl01_shippu5( PLAYER_WORK *w )
{
	pl01_shippu_step( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_move_dir( w ) ;
		pl_char_set( w, 2, 39 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl01_shippu6( PLAYER_WORK *w )
{
	pl_move_dir( w ) ;
	if( w->rate_x < 0 ){
		w->routine_3 ++ ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		w->rate_gy = -0x3800 ;
		pl_char_set( w, 2, 40 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl01_shippu7( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->atck_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 0, 17 ) ;
	}
	else pl_char_move( w ) ;
}

/* a step forward by the animation's */
static void pl01_shippu_step( PLAYER_WORK *w )
{
	if( !w->rl_flag ) w->xyz.x.w.h -= w->cg_prm ;
	else w->xyz.x.w.h += w->cg_prm ;
}

/*==============================================================*/
/*			Move 10, a jumping kick								*/
/*==============================================================*/
static void pl01_sp10( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl01_sp10_0,
		pl01_sp10_1,
		pl01_sp10_2,
		pl01_sp10_3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl01_sp10_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->jump_flag = 1 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 41 ) ;
	ef_dir_set( w, w->rl_flag ) ;
	pl_jump_se_set( w ) ;
}

static void pl01_sp10_1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->rate_gx = 0 ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0x28000 ;
			w->rate_y = 0x80000 ;
			w->rate_gy = -0x8000 ;
			break ;
		case 1 :
			w->rate_x = 0x30000 ;
			w->rate_y = 0x88000 ;
			w->rate_gy = -0x8000 ;
			break ;
		case 2 :
			w->rate_x = 0x38000 ;
			w->rate_y = 0x90000 ;
			w->rate_gy = -0x8000 ;
			break ;
		}
		pl_spd_dir_set( w ) ;
	}
}

static void pl01_sp10_2( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 44 ) ;
	}
	else {
		pl_move_x( w ) ;
		pl_char_move( w ) ;
	}
}

static void pl01_sp10_3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Move 11, a kick that goes on while a kick is held	*/
/*==============================================================*/
static void pl01_sp11( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl01_sp11_0,
		pl01_sp11_1,
		pl01_sp11_2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl01_sp11_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->stand_flag = 0 ;
	pl_atck_gauge_add( w, 4 ) ;
	switch( w->atck_level ){
	case 0 :
		pl_char_set( w, 2, 47 ) ;
		break ;
	case 1 :
		pl_char_set( w, 2, 50 ) ;
		break ;
	case 2 :
		pl_char_set( w, 2, 53 ) ;
		break ;
	}
	if( w->rl_flag == 0 ) w->xyz.x.w.h -= 8 ;
	else w->xyz.x.w.h += 8 ;
}

static void pl01_sp11_1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		pl_char_move( w ) ;
		if( w->cg_type != 0 ){
			w->cg_type = 0 ;
			if( w->atck_sw & KEY_KICK ){
				w->routine_3 ++ ;
				pl_char_set( w, 2, 56 ) ;
			}
		}
	}
}

static void pl01_sp11_2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Move 14, with the medium punch and kick				*/
/*==============================================================*/
static void pl01_ex( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl01_ex0,
		pl01_ex1,
		pl01_ex2,
		pl01_ex3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl01_ex0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0x78000 ;
	w->rate_y = 0x78000 ;
	w->rate_gx = -0x8000 ;
	w->rate_gy = -0x6000 ;
	pl_spd_dir_set( w ) ;
	pl_char_set( w, 2, 64 ) ;
}

static void pl01_ex1( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_se_set( w ) ;
		ef_hop_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl01_ex2( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( !w->rate_x ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl01_ex3( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_se_set( w ) ;
		w->atck_flag = 0 ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 65 ) ;
	}
	pl_char_move( w ) ;
}

/****************************************************************/
/*			The throws: two on the ground, and one in the air	*/
/****************************************************************/
void pl01_catch( PLAYER_WORK *w )
{
	static void ( *tbl0[] )( PLAYER_WORK *w ) = {
		pl01_catch0_0,
		pl01_catch0_1,
		pl01_catch_end,
	} ;
	static void ( *tbl1[] )( PLAYER_WORK *w ) = {
		pl01_catch1_0,
		pl01_catch1_1,
		pl01_catch_end,
	} ;
	static void ( *jtbl[] )( PLAYER_WORK *w ) = {
		pl01_jcatch0,
		pl01_jcatch1,
		pl01_jcatch2,
		pl01_jcatch3,
		pl01_jcatch4,
		pl_sp_end,
	} ;

	if( w->atck_type ) jtbl[w->routine_3]( w ) ;
	else if( !w->catch_pk ) tbl0[w->routine_3]( w ) ;
	else tbl1[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl01_catch0_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = ( w->rl_flag + 1 ) & 1 ;
	w->rl_waza = ( w->rl_waza + 1 ) & 1 ;
	pl_char_set( w, 2, 57 ) ;
}

static void pl01_catch0_1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		pl_catch_set( w, 48 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl01_catch_end( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->rl_flag ^= 1 ;
		pl_nml_set( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl01_catch1_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = ( w->rl_flag + 1 ) & 1 ;
	w->rl_waza = ( w->rl_waza + 1 ) & 1 ;
	if( w->rl_flag ) w->rate_x = -0x30000 ;
	else w->rate_x = 0x30000 ;
	w->rate_gx = 0 ;
	pl_char_set( w, 2, 58 ) ;
}

static void pl01_catch1_1( PLAYER_WORK *w )
{
	if( w->cg_prm ) pl_move_x( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pl_catch_set( w, 49 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl01_jcatch0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 59 ) ;
	w->scroll_stop = 1 ;
	if( w->rate_x ){
		if( w->rate_x < 0 ) w->rl_flag = 1 ;
		else w->rl_flag = 0 ;
	}
	w->timer0 = 10 ;
}

static void pl01_jcatch1( PLAYER_WORK *w )
{
	w->timer0 -- ;
	if( w->timer0 <= 0 ) w->routine_3 ++ ;
	w->rate_gx = 0 ;
	pl_char_move( w ) ;
}

static void pl01_jcatch2( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		w->scroll_stop = 0 ;
		pl_se50_set( w ) ;
		if( w->rl_flag ) w->rate_x = -0x60000 ;
		else w->rate_x = 0x60000 ;
		w->rate_gy = 0 ;
		w->rate_y = 0 ;
	}
	pl_char_move( w ) ;
}

static void pl01_jcatch3( PLAYER_WORK *w )
{
	pl_move( w ) ;
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 60 ) ;
	}
}

static void pl01_jcatch4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pl_catch_set( w, 113 ) ;
	}
}
