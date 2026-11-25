/* Benimaru (character 27): his win poses, entrance, normal attacks, special moves, super combos and
   throws, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl27_def.h"

static void pl27_t3_0( PLAYER_WORK *w ) ;
static void pl27_t3_1( PLAYER_WORK *w ) ;
static void pl27_t3_2( PLAYER_WORK *w ) ;
static void pl27_t3_3( PLAYER_WORK *w ) ;
static void pl27_appear_0( PLAYER_WORK *w ) ;
static void pl27_appear_1( PLAYER_WORK *w ) ;
static void pl27_atck_p0( PLAYER_WORK *w ) ;
static void pl27_atck_k0( PLAYER_WORK *w ) ;
static void pl27_atck_k2( PLAYER_WORK *w ) ;
static void pl27_atck_k3( PLAYER_WORK *w ) ;
static void pl27_atck_cp0( PLAYER_WORK *w ) ;
static void pl27_atck_ck0( PLAYER_WORK *w ) ;
static void pl27_dive0( PLAYER_WORK *w ) ;
static void pl27_dive1( PLAYER_WORK *w ) ;
static void pl27_dive2( PLAYER_WORK *w ) ;
int pl27_ex_ck( PLAYER_WORK *w ) ;
static int sp7_ck( PLAYER_WORK *w ) ;
static int sp3_ck( PLAYER_WORK *w ) ;
static int sp1_ck( PLAYER_WORK *w ) ;
static int sp0_ck( PLAYER_WORK *w ) ;
static int sp6_ck( PLAYER_WORK *w ) ;
static int sp2_ck( PLAYER_WORK *w ) ;
static int sp2_2_ck( PLAYER_WORK *w ) ;
static int sp8_ck( PLAYER_WORK *w ) ;
static int sp9_ck( PLAYER_WORK *w ) ;
static int sp10_ck( PLAYER_WORK *w ) ;
static int chouhatsu_ck( PLAYER_WORK *w ) ;
static void pl27_sp0( PLAYER_WORK *w ) ;
static void pl27_sp0_0( PLAYER_WORK *w ) ;
static void pl27_sp0_1( PLAYER_WORK *w ) ;
static void pl27_sp0_2( PLAYER_WORK *w ) ;
static void pl27_sp1( PLAYER_WORK *w ) ;
static void pl27_sp1_0( PLAYER_WORK *w ) ;
static void pl27_sp1_1( PLAYER_WORK *w ) ;
static void pl27_sp1_2( PLAYER_WORK *w ) ;
static void pl27_sp2( PLAYER_WORK *w ) ;
static void pl27_sp2_0( PLAYER_WORK *w ) ;
static void pl27_sp2_1( PLAYER_WORK *w ) ;
static void pl27_sp2_2( PLAYER_WORK *w ) ;
static void pl27_sp2_3( PLAYER_WORK *w ) ;
static void pl27_sp2_4( PLAYER_WORK *w ) ;
static void pl27_sp3( PLAYER_WORK *w ) ;
static void pl27_sp3_0( PLAYER_WORK *w ) ;
static void pl27_sp3_1( PLAYER_WORK *w ) ;
static void pl27_sp3_2( PLAYER_WORK *w ) ;
static void pl27_sp3_3( PLAYER_WORK *w ) ;
static void pl27_sp3_4( PLAYER_WORK *w ) ;
static void pl27_sp4( PLAYER_WORK *w ) ;
static void pl27_sp4_0( PLAYER_WORK *w ) ;
static void pl27_sp4_1( PLAYER_WORK *w ) ;
static void pl27_sp4_2( PLAYER_WORK *w ) ;
static void pl27_sp4_3( PLAYER_WORK *w ) ;
static void pl27_sp4_4( PLAYER_WORK *w ) ;
static void pl27_chouhatsu( PLAYER_WORK *w ) ;
static void pl27_chouhatsu0( PLAYER_WORK *w ) ;
static void pl27_sp6( PLAYER_WORK *w ) ;
static void pl27_sp6_0( PLAYER_WORK *w ) ;
static void pl27_sp6_1( PLAYER_WORK *w ) ;
static void pl27_sp6_2( PLAYER_WORK *w ) ;
static void pl27_sp7( PLAYER_WORK *w ) ;
static void pl27_sp7_0( PLAYER_WORK *w ) ;
static void pl27_sp7_1( PLAYER_WORK *w ) ;
static void pl27_sp7_2( PLAYER_WORK *w ) ;
static void pl27_sp7_3( PLAYER_WORK *w ) ;
static void pl27_sp7_4( PLAYER_WORK *w ) ;
static void pl27_sp7_5( PLAYER_WORK *w ) ;
static void pl27_sp7_6( PLAYER_WORK *w ) ;
static void pl27_sp8( PLAYER_WORK *w ) ;
static void pl27_sp8_0( PLAYER_WORK *w ) ;
static void pl27_sp8_1( PLAYER_WORK *w ) ;
static void pl27_sp8_2( PLAYER_WORK *w ) ;
static void pl27_sp9( PLAYER_WORK *w ) ;
static void pl27_sp9_0( PLAYER_WORK *w ) ;
static void pl27_sp9_1( PLAYER_WORK *w ) ;
static void pl27_sp9_2( PLAYER_WORK *w ) ;
static void pl27_sp10( PLAYER_WORK *w ) ;
static void pl27_sp10_0( PLAYER_WORK *w ) ;
static void pl27_sp10_1( PLAYER_WORK *w ) ;
static void pl27_sp10_2( PLAYER_WORK *w ) ;
static void pl27_sp10_3( PLAYER_WORK *w ) ;
static void pl27_sp10_4( PLAYER_WORK *w ) ;
static void pl27_ex( PLAYER_WORK *w ) ;
static void pl27_ex0( PLAYER_WORK *w ) ;
static void pl27_ex1( PLAYER_WORK *w ) ;
static void pl27_ex2( PLAYER_WORK *w ) ;
static void pl27_catch0( PLAYER_WORK *w ) ;
static void pl27_catch2( PLAYER_WORK *w ) ;
static void pl27_catch3( PLAYER_WORK *w ) ;
static void pl27_catch4( PLAYER_WORK *w ) ;
static void pl27_catch5( PLAYER_WORK *w ) ;
static void pl27_catch6( PLAYER_WORK *w ) ;
static void pl27_jcatch0( PLAYER_WORK *w ) ;
static void pl27_jcatch1( PLAYER_WORK *w ) ;
static void pl27_jcatch2( PLAYER_WORK *w ) ;
static void pl27_jcatch3( PLAYER_WORK *w ) ;
static void pl27_jcatch4( PLAYER_WORK *w ) ;
static void pl27_jcatch5( PLAYER_WORK *w ) ;
static void pl27_jcatch6( PLAYER_WORK *w ) ;

/****************************************************************/
/*			His effects: against Kyo on stages 1 and 2, one more	*/
/****************************************************************/
void pl27_ef_set( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	shl27_ef_init( w ) ;
	if( em->pl_type == PL_KYO && ( stage_no == 1 || stage_no == 2 ) ) shl27_ef_set( w, 7 ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl27_t3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl27_t3_0,
		pl27_t3_1,
		pl27_t3_2,
		pl27_t3_3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl27_t3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl27_t3_1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by the win's kind: its own against Kyosuke, and pose 3 against an opponent flagged in pl_sex */
static void pl27_t3_2( PLAYER_WORK *w )
{
	static Uint8 win_tbl[16] = {
		0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3,
	} ;
	PLAYER_WORK *em = w->em_w ;

	w->routine_3 ++ ;
	if( em->pl_sex == 1 ) w->win_no = 3 ;
	else if( w->win_no == 3 ) w->win_no = 0 ;
	if( em->pl_type == PL_KYOSUKE ){
		w->win_no = 1 ;
		pl_voice_set( w, 6 ) ;
	}
	else if( win_tbl[w->win_no] == 1 || win_tbl[w->win_no] == 4 ) pl_sound_set( w, 19 ) ;
	pl_char_set( w, 0, win_tbl[w->win_no] + 44 ) ;
	if( win_tbl[w->win_no] == 2 || win_tbl[w->win_no] == 5 ) shl27_ef_set( w, 4 ) ;
}

static void pl27_t3_3( PLAYER_WORK *w )
{
	pl_act_end( w ) ;
}

/****************************************************************/
/*			The entrance: its own against Kyo and Kyosuke		*/
/****************************************************************/
void pl27_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl27_appear_0,
		pl27_appear_1,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl27_appear_0( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	w->routine_3 ++ ;
	if( em->pl_type == PL_KYO || em->pl_type == PL_KYOSUKE ){
		pl_char_set( w, 0, 80 ) ;
		w->timer0 = 62 ;
	}
	else if( em->pl_sex == 1 ) pl_char_set( w, 0, 81 ) ;
	else {
		if( w->pl_index == Sys->winner ){
			pl_nml_set( w ) ;
			return ;
		}
		pl_char_set( w, 0, 36 ) ;
	}
}

static void pl27_appear_1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( Sys->move_stop == 0 ){
		if( w->cg_end_flag < 0 ){
			w->routine_0 = PL_FIGHT ;
			w->routine_1 = 0 ;
			w->routine_2 = 0 ;
			w->routine_3 = 0 ;
			w->timer0 = 0 ;
			w->entrance_flag = 0 ;
			pl_char_set( w, 0, 0 ) ;
		}
		else if( em->pl_type == PL_KYOSUKE ){
			if( w->timer0 == 0 ){
				pl_char_move( w ) ;
				if( w->cg_type == 1 ){
					w->cg_type = 0 ;
					pl_voice_set( w, 5 ) ;
				}
			}
			else w->timer0 -- ;
		}
		else {
			pl_char_move( w ) ;
			if( w->cg_type == 1 ){
				w->cg_type = 0 ;
				pl_voice_set( w, 0 ) ;
			}
		}
	}
}

/****************************************************************/
/*			The normal attacks, and the kick down from the air	*/
/****************************************************************/
void pl27_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl27_atck_p0,
		pl_atck_wait,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl27_atck_k0,
		pl_atck_wait,
		pl27_atck_k2,
		pl27_atck_k3,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl27_atck_cp0,
		pl_atck_wait,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl27_atck_ck0,
		pl_atck_wait,
	} ;
	static void ( *j_tbl[] )( PLAYER_WORK *w ) = {
		pl27_dive0,
		pl27_dive1,
		pl27_dive2,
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

/* the punches, near and far */
static void pl27_atck_p0( PLAYER_WORK *w )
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

/* the kicks, near and far: forward with the middle one a stepping kick, and the far heavy one
   moving by the stick */
static void pl27_atck_k0( PLAYER_WORK *w )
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
			w->routine_3 = 3 ;
			w->rate_x = 0x30000 ;
			if( 0 ) w->rate_x = 0x30000 ;	/* left out of the build */
			w->rate_gx = -0x1800 ;
			pl_spd_dir_set( w ) ;
			no = 32 ;
		}
		else if( w->em_dist < 50 ) no = 8 ;
		else no = 9 ;
		break ;
	case 2 :
		if( w->em_dist < 52 ) no = 10 ;
		else {
			w->routine_3 = 2 ;
			no = 11 ;
			if( w->atck_sw & KEY_BACK ){
				w->rate_x = -0x30000 ;
				w->rate_gx = 0x1800 ;
			}
			else if( w->atck_sw & KEY_FORWARD ){
				w->rate_x = 0x30000 ;
				w->rate_gx = -0x1800 ;
			}
			else {
				w->rate_x = 0 ;
				w->rate_gx = 0 ;
			}
			pl_spd_dir_set( w ) ;
		}
		break ;
	}
	pl_atck_set( w, no ) ;
}

static void pl27_atck_k2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		if( w->cg_type == 0 ) pl_move_x( w ) ;
		pl_char_move( w ) ;
	}
}

static void pl27_atck_k3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		if( w->cg_type != 0 ) pl_move_x( w ) ;
		pl_char_move( w ) ;
		pl_step_move( w ) ;
	}
}

static void pl27_atck_cp0( PLAYER_WORK *w )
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

static void pl27_atck_ck0( PLAYER_WORK *w )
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

/* the kick down from the air: straight down and forward */
static void pl27_dive0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_y = -0x40000 ;
	w->rate_gy = 0 ;
	w->rate_gx = 0 ;
	if( w->rl_flag ) w->rate_x = 0x40000 ;
	else w->rate_x = -0x40000 ;
	pl27_dive1( w ) ;
}

static void pl27_dive1( PLAYER_WORK *w )
{
	if( !w->cg_type ) pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->stand_flag = 0 ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		w->atck_flag = 0 ;
		w->chain_sw = 0 ;
		w->chained_flag = 0 ;
		com_clear( &w->sys_com_w[2] ) ;
		pl_flag_clear( w ) ;
		if( w->sjump_flag == -1 ){
			w->sjump_flag = 0 ;
			w->timer = 7 ;
		}
		else {
			w->sjump_flag = 0 ;
			w->timer = 0 ;
		}
		w->atck_flag = 0 ;
		pl_char_set( w, 3, 31 ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}

/* the landing, held a while after a hit */
static void pl27_dive2( PLAYER_WORK *w )
{
	if( w->timer ) w->timer -- ;
	else if( w->cg_end_flag < 0 ){
		if( pl_crouch_ck( w ) == 1 ) pl_crouch_set( w ) ;
		else pl_nml_set( w ) ;
	}
	else pl_char_move( w ) ;
}

/* in the air: down with the heavy kick held high enough, the kick down */
void pl27_jatck( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	if( w->atck_level == 2 && w->atck_pk && w->atck_sw & KEY_DOWN && w->ground_y + 80 < w->xyz.y.w.h ){
		w->atck_type = 2 ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 5 ;
		w->routine_3 = 0 ;
		if( !w->rl_flag ) w->xyz.x.w.h -= 32 ;
		else w->xyz.x.w.h += 32 ;
		pl_atck_set( w, 30 ) ;
		return ;
	}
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
void pl27_com_ck( PLAYER_WORK *w )
{
	if( sp10_ck( w ) ) return ;
	if( sp7_ck( w ) ) return ;
	if( sp3_ck( w ) ) return ;
	if( sp9_ck( w ) ) return ;
	if( sp1_ck( w ) ) return ;
	if( sp8_ck( w ) ) return ;
	if( sp6_ck( w ) ) return ;
	if( sp0_ck( w ) ) return ;
	if( sp2_ck( w ) ) return ;
	if( sp2_2_ck( w ) ) return ;
	if( chouhatsu_ck( w ) ) return ;
	if( pl27_ex_ck( w ) ) return ;
}

int pl27_ex_ck( PLAYER_WORK *w )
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

static int sp7_ck( PLAYER_WORK *w )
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

static int sp3_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( com_236236p( w, cw ) == 1 && !w->shot_out_cnt && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int sp1_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( com_623p( w, cw ) == 1 && !w->shot_out_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int sp0_ck( PLAYER_WORK *w )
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

static int sp6_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( com_63214k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int sp2_ck( PLAYER_WORK *w )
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

/* the command for move 2's follow-up, once it has hit: its strength kept for it */
static int sp2_2_ck( PLAYER_WORK *w )
{
	PL27_LOCAL *lw = PL27_LW( w ) ;
	COM_WORK *cw = &w->com_w[12] ;
	Uint8 lv ;

	if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 7 && w->pl_sp_kind == 2
	 && com_28k( w, cw ) == 1 && w->att_hit_ok != 0 ){
		lw->follow_flag = 1 ;
		lv = w->atck_level ;
		pl_sp_start_k( w, cw ) ;
		lw->follow_level = w->atck_level ;
		w->atck_level = lv ;
	}
	return 0 ;
}

static int sp8_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[8] ;

	if( com_623k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int sp9_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[9] ;

	if( com_632146p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 9 ;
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

	if( com_6321463214p2( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 10 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int chouhatsu_ck( PLAYER_WORK *w )
{
	if( com_start( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->atck_flag = 0 ;
		w->rl_flag = w->rl_waza ;
		return 1 ;
	}
	return 0 ;
}

/* whether a move can be cancelled into another: super combo 4 as super combo 3 */
int pl27_cancel_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 5 :
	case 9 :
		w->atck_flag = 0 ;
	case 8 :
	case 1 :
	case 0 :
	case 2 :
	case 6 :
		return 1 ;
	default :
		break ;
	case 4 :
		w->pl_sp_kind = 3 ;
		return pl_gauge_cancel_ck( w ) ;
	case 10 :
		w->atck_flag = 0 ;
	case 3 :
	case 7 :
		return pl_gauge_cancel_ck( w ) ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves and super combos					*/
/****************************************************************/
void pl27_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl27_sp0,
		pl27_sp1,
		pl27_sp2,
		pl27_sp3,
		pl27_sp4,
		pl27_chouhatsu,
		pl27_sp6,
		pl27_sp7,
		pl27_sp8,
		pl27_sp9,
		pl27_sp10,
		pl27_ex,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Special move 0: a shot								*/
/*==============================================================*/
static void pl27_sp0( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl27_sp0_0,
		pl27_sp0_1,
		pl27_sp0_2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl27_sp0_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level ) ;
}

static void pl27_sp0_1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->routine_3 ++ ;
		shl27_shot_set( w, 0 ) ;
	}
}

/* held till the shot is gone */
static void pl27_sp0_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->ef_w ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 66 ) ;
	}
}

/*==============================================================*/
/*			Special move 1: a shot upward						*/
/*==============================================================*/
static void pl27_sp1( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl27_sp1_0,
		pl27_sp1_1,
		pl27_sp1_2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl27_sp1_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->low_atck_flag = 1 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, 5 ) ;
	shl27_ef_set( w, 10 ) ;
}

static void pl27_sp1_1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->routine_3 ++ ;
		shl27_shot_set( w, 1 ) ;
	}
}

static void pl27_sp1_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->ef_w ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 69 ) ;
	}
}

/*==============================================================*/
/*			Special move 2: a kick, and its follow-up, a leap	*/
/*==============================================================*/
static void pl27_sp2( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl27_sp2_0,
		pl27_sp2_1,
		pl27_sp2_2,
		pl27_sp2_3,
		pl27_sp2_4,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl27_sp2_0( PLAYER_WORK *w )
{
	PL27_LOCAL *lw = PL27_LW( w ) ;

	w->routine_3 ++ ;
	lw->follow_flag = 0 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 8 ) ;
}

/* the kick: the follow-up, if asked for, at its own strength */
static void pl27_sp2_1( PLAYER_WORK *w )
{
	PL27_LOCAL *lw = PL27_LW( w ) ;

	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		pl_char_move( w ) ;
		if( lw->follow_flag ){
			w->routine_3 ++ ;
			w->atck_level = lw->follow_level ;
			switch( w->atck_level ){
			case 0 :
				w->rate_x = 0x38000 ;
				break ;
			case 1 :
				w->rate_x = 0x38000 ;
				break ;
			case 2 :
				w->rate_x = 0x38000 ;
				break ;
			}
			w->rate_gx = 0 ;
			pl_spd_dir_set( w ) ;
			pl_char_set( w, 2, w->atck_level + 60 ) ;
		}
	}
}

static void pl27_sp2_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move_x( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->dir = w->rl_flag ;
		pl_char_set( w, 2, w->atck_level + 63 ) ;
		switch( w->atck_level ){
		case 0 :
			w->rate_y = 0x48000 ;
			w->rate_gy = -0x4800 ;
			break ;
		case 1 :
			w->rate_y = 0x58000 ;
			w->rate_gy = -0x4800 ;
			break ;
		case 2 :
			w->rate_y = 0x68000 ;
			w->rate_gy = -0x4800 ;
			break ;
		}
		shl27_ef_set( w, 6 ) ;
		ef_hop_set( w ) ;
	}
}

static void pl27_sp2_3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_sound_set( w, 40 ) ;
		pl_move_y( w ) ;
	}
}

static void pl27_sp2_4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->rate_y = w->rate_gy = 0 ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 75 ) ;
	}
}

/*==============================================================*/
/*			Super combo 3: a shot								*/
/*==============================================================*/
static void pl27_sp3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl27_sp3_0,
		pl27_sp3_1,
		pl27_sp3_2,
		pl27_sp3_3,
		pl27_sp3_4,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl27_sp3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->low_atck_flag = 1 ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 11 ) ;
	shl27_ef_set( w, 11 ) ;
}

static void pl27_sp3_1( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 37, 88 ) ;
	}
	pl_char_move( w ) ;
}

static void pl27_sp3_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
		w->timer = ( w->atck_level + 1 ) * 4 ;
	}
}

static void pl27_sp3_3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->cg_prm = 0 ;
		shl27_shot_set( w, 2 ) ;
	}
}

static void pl27_sp3_4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->ef_w ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 14 ) ;
	}
}

/*==============================================================*/
/*			Super combo 4: another shot							*/
/*==============================================================*/
static void pl27_sp4( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl27_sp4_0,
		pl27_sp4_1,
		pl27_sp4_2,
		pl27_sp4_3,
		pl27_sp4_4,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl27_sp4_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->low_atck_flag = 1 ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 15 ) ;
	shl27_ef_set( w, 12 ) ;
}

static void pl27_sp4_1( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 45, 78 ) ;
	}
	pl_char_move( w ) ;
}

static void pl27_sp4_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
		w->timer = ( w->atck_level + 1 ) * 4 ;
	}
}

static void pl27_sp4_3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->cg_prm = 0 ;
		shl27_shot_set( w, 3 ) ;
	}
}

static void pl27_sp4_4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->ef_w ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 18 ) ;
	}
}

/*==============================================================*/
/*			The taunt: another against a flagged opponent		*/
/*==============================================================*/
static void pl27_chouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl27_chouhatsu0,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl27_chouhatsu0( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
	pl_chouhatsu_set( w ) ;
	if( !em->pl_sex ) pl_char_set( w, 2, 19 ) ;
	else pl_char_set( w, 2, 20 ) ;
}

/*==============================================================*/
/*			Special move 6: kicks, kept up by the kicks pressed	*/
/*==============================================================*/
static void pl27_sp6( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl27_sp6_0,
		pl27_sp6_1,
		pl27_sp6_2,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl27_sp6_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->stand_flag = 0 ;
	w->timer = ( w->atck_level + 1 ) * 2 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 21 ) ;
}

static void pl27_sp6_1( PLAYER_WORK *w )
{
	if( com_kk( w ) == 1 ) w->timer = 1 ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		if( -- w->timer == 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, w->atck_level + 24 ) ;
		}
	}
	pl_char_move( w ) ;
}

static void pl27_sp6_2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else pl_char_move( w ) ;
	if( w->cg_prm != 0 ){
		if( w->rl_flag == 0 ) w->xyz.x.w.h -= w->cg_prm ;
		else w->xyz.x.w.h += w->cg_prm ;
		w->cg_prm = 0 ;
	}
}

/*==============================================================*/
/*			Super combo 7: a rush that catches, the opponent	*/
/*			hit as he fades out									*/
/*==============================================================*/
static void pl27_sp7( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl27_sp7_0,
		pl27_sp7_1,
		pl27_sp7_2,
		pl27_sp7_3,
		pl27_sp7_4,
		pl27_sp7_5,
		pl27_sp7_6,
		pl_sp_end,
	} ;

	w->push_prio_flag = 1 ;
	tbl[w->routine_3]( w ) ;
}

static void pl27_sp7_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->dir = w->rl_flag ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 27 ) ;
}

static void pl27_sp7_1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 7, 35 ) ;
		if( w->rl_flag == 0 ) w->rate_x = -0x80000 ;
		else w->rate_x = 0x80000 ;
		w->rate_gx = 0 ;
		pl_sound_set( w, 43 ) ;
	}
}

static void pl27_sp7_2( PLAYER_WORK *w )
{
	static const Sint16 time_tbl[3] = {
		28, 32, 36,
	} ;

	pl_char_move( w ) ;
	if( !w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		w->timer1 = w->atck_level + 2 ;
		w->timer = time_tbl[w->atck_level] ;
		pl_sa_atck_set( w ) ;
		shl27_ef_set( w, 1 ) ;
	}
}

/* the rush, till it catches or its time is out */
static void pl27_sp7_3( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->att_hit_ok ){
		w->routine_3 ++ ;
		w->obj_flag = OBJ_TRNSL ;
		w->col.a = 1.0f ;
		if( w->att_hit_ok == 1 ){
			w->timer0 = 3 ;
			em->jump_flag = 0 ;
			em->down_flag = 0 ;
			em->stand_flag = 0 ;
			w->muteki_flag = 1 ;
			w->dm_rl_keep = 1 ;
			pl_catch_em_set( w ) ;
			pl_catch_move( w ) ;
		}
		pl_char_set( w, 2, 28 ) ;
		return ;
	}
	if( -- w->timer <= 0 ){
		w->routine_3 = 5 ;
		pl_char_set( w, 2, 29 ) ;
		pl_se_set( w, 64 ) ;
	}
	pl_char_move( w ) ;
	pl_move_x( w ) ;
	if( !( random() & 7 ) ) shl27_ef_set( w, 3 ) ;
}

/* fading out, the opponent hit every 3 frames */
static void pl27_sp7_4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	w->obj_flag = OBJ_TRNSL ;
	w->col.a -= 0.05f ;
	if( w->att_hit_ok == 1 && -- w->timer0 <= 0 ){
		if( -- w->timer1 <= 0 ) w->timer0 = 100 ;
		else {
			w->timer0 = 3 ;
			pl_catch_hit_set( w, w->atck_level + 75 ) ;
			ef_at4_set( w, -43, 43 ) ;
		}
	}
	if( w->col.a < 0.0f ){
		w->routine_3 ++ ;
		w->obj_flag = 0 ;
		w->col.a = 1.0f ;
		pl_char_set( w, 2, 30 ) ;
		if( w->att_hit_ok == 1 ){
			shl27_ef_set( w, 2 ) ;
			pl_sound_set( w, 33 ) ;
			pl_sound_set( w, 44 ) ;
		}
	}
	else pl_move_x( w ) ;
}

static void pl27_sp7_5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		if( w->att_hit_ok == 1 ){
			pl_char_set( w, 2, 30 ) ;
			pl_catch_set( w, w->atck_level + 78 ) ;
		}
		else pl_char_set( w, 2, 31 ) ;
	}
}

static void pl27_sp7_6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 32 ) ;
	}
}

/*==============================================================*/
/*			Special move 8: a leaping kick						*/
/*==============================================================*/
static void pl27_sp8( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl27_sp8_0,
		pl27_sp8_1,
		pl27_sp8_2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl27_sp8_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->dir = w->rl_flag ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 33 ) ;
	switch( w->atck_level ){
	case 0 :
		w->rate_y = 0x48000 ;
		w->rate_gy = -0x4800 ;
		break ;
	case 1 :
		w->rate_y = 0x58000 ;
		w->rate_gy = -0x4800 ;
		break ;
	case 2 :
		w->rate_y = 0x68000 ;
		w->rate_gy = -0x4800 ;
		break ;
	}
	shl27_ef_set( w, 6 ) ;
}

static void pl27_sp8_1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_hop_set( w ) ;
		pl_move_y( w ) ;
	}
}

static void pl27_sp8_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->rate_y = w->rate_gy = 0 ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 72 ) ;
	}
}

/*==============================================================*/
/*			Special move 9: a grab, the opponent held and		*/
/*			hit a while											*/
/*==============================================================*/
static void pl27_sp9( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl27_sp9_0,
		pl27_sp9_1,
		pl27_sp9_2,
		pl_sp_end,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl27_sp9_0( PLAYER_WORK *w )
{
	w->routine_3 = 1 ;
	w->atck_flag = 0 ;
	pl_char_set( w, 2, w->atck_level + 36 ) ;
}

static void pl27_sp9_1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
#ifdef CVS2_REV2
	PL27_LOCAL *lw = PL27_LW( w ) ;
#endif

	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		if( pl_catch_ck( w, w->atck_level + 52 ) == 1 ){
			w->routine_3 = 2 ;
			w->timer0 = 60 ;
			pl_atck_gauge_add( w, 4 ) ;
			pl_catch_em_set( w ) ;
			pl_catch_voice_set( w ) ;
			pl_catch_move( w ) ;
			em->elem_disp = 3 ;
			shl27_ef_set( w, 6 ) ;
			shl27_ef_set( w, 13 ) ;
			pl_sound_set( w, 42 ) ;
			w->timer1 = 64 ;
#ifdef CVS2_REV2
			lw->grab_hit_flag = 0 ;
#endif
		}
		else {
			w->routine_3 = 4 ;
			pl_char_set( w, 2, w->atck_level + 42 ) ;
			pl_sound_set( w, 14 ) ;
		}
	}
}

static void pl27_sp9_2( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
#ifdef CVS2_REV2
	PL27_LOCAL *lw = PL27_LW( w ) ;
#endif

	pl_char_move( w ) ;
	pl_catch_move( w ) ;
	em->elem_disp = 3 ;
	if( w->cg_type ){
		w->cg_type = 0 ;
#ifdef CVS2_REV2
		if( lw->grab_hit_flag == 0 ){
			lw->grab_hit_flag ++ ;
			pl_catch_hit_set( w, w->atck_level + 81 ) ;
		}
		else pl_catch_hit2_set( w, w->atck_level + 81 ) ;
#else
		pl_catch_hit2_set( w, w->atck_level + 81 ) ;
#endif
	}
	if( -- w->timer0 <= 0 ){
		w->routine_3 = 3 ;
		pl_catch_set( w, w->atck_level + 39 ) ;
		pl_char_set( w, 2, w->atck_level + 39 ) ;
		em->elem_disp = 0 ;
	}
	else if( -- w->timer1 <= 0 ){
		w->timer1 = 64 ;
		pl_sound_set( w, 42 ) ;
	}
}

/*==============================================================*/
/*			Super combo 10: a grab, the opponent hit a while	*/
/*==============================================================*/
static void pl27_sp10( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl27_sp10_0,
		pl27_sp10_1,
		pl27_sp10_2,
		pl27_sp10_3,
		pl27_sp10_4,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl27_sp10_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 45 ) ;
}

static void pl27_sp10_1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		if( w->atck_level == 2 ) pl_sa_ef_set( w, 0, 65 ) ;
		else pl_sa_ef_set( w, 23, 76 ) ;
	}
}

static void pl27_sp10_2( PLAYER_WORK *w )
{
	static Sint16 time_tbl[3] = {
		60, 90, 102,
	} ;
	PLAYER_WORK *em = w->em_w ;
#ifdef CVS2_REV2
	PL27_LOCAL *lw = PL27_LW( w ) ;
#endif

	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
	if( w->cg_type ){
		if( pl_catch_ck( w, w->atck_level + 48 ) == 1 ){
			w->routine_3 ++ ;
			w->timer0 = time_tbl[w->atck_level] ;
			w->timer1 = 1 ;
			w->type = 15 ;
			w->sub_type = 0 ;
			pl_catch_em_set( w ) ;
			pl_catch_voice_set( w ) ;
			pl_catch_move( w ) ;
			em->elem_disp = 3 ;
			shl27_ef_set( w, 13 ) ;
			shl27_ef_set( w, 6 ) ;
			pl_sound_set( w, 44 ) ;
#ifdef CVS2_REV2
			lw->grab_hit_flag = 0 ;
#endif
		}
		else {
			w->routine_3 = 5 ;
			pl_char_set( w, 2, w->atck_level + 51 ) ;
			pl_sound_set( w, 14 ) ;
		}
	}
}

/* the opponent held and hit, its sound three times */
static void pl27_sp10_3( PLAYER_WORK *w )
{
	static Sint16 hit_tbl[3] = {
		3, 3, 3,
	} ;
	PLAYER_WORK *em = w->em_w ;
#ifdef CVS2_REV2
	PL27_LOCAL *lw = PL27_LW( w ) ;
#endif

	em->elem_disp = 3 ;
	pl_char_move( w ) ;
	pl_catch_move( w ) ;
	if( -- w->timer1 <= 0 ){
		w->timer1 = hit_tbl[w->atck_level] ;
#ifdef CVS2_REV2
		if( lw->grab_hit_flag == 0 ){
			lw->grab_hit_flag ++ ;
			pl_catch_hit_set( w, w->atck_level + 66 ) ;
		}
		else pl_catch_hit2_set( w, w->atck_level + 66 ) ;
#else
		pl_catch_hit2_set( w, w->atck_level + 66 ) ;
#endif
	}
	if( -- w->timer0 <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 48 ) ;
	}
	if( -- w->type == 0 ){
		w->type = 15 ;
		if( ++ w->sub_type == 3 ) w->type = 100 ;
		pl_sound_set( w, 44 ) ;
	}
}

static void pl27_sp10_4( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	pl_catch_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		pl_catch_set( w, w->atck_level + 60 ) ;
		em->elem_disp = 0 ;
	}
}

/*==============================================================*/
/*			The EX move: special move 8's leap					*/
/*==============================================================*/
static void pl27_ex( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl27_ex0,
		pl27_ex1,
		pl27_ex2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl27_ex0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->dir = w->rl_flag ;
	pl_char_set( w, 2, 59 ) ;
	w->rate_y = 0x58000 ;
	w->rate_gy = -0x4800 ;
	shl27_ef_set( w, 6 ) ;
	ef_hop_set( w ) ;
}

static void pl27_ex1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_move_y( w ) ;
	}
}

static void pl27_ex2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->rate_y = w->rate_gy = 0 ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 78 ) ;
	}
}

/****************************************************************/
/*			The throws: on the ground, forward or behind, and	*/
/*			in the air											*/
/****************************************************************/
void pl27_catch( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl27_catch0,
		pl_sp_end,
		pl27_catch2,
		pl27_catch3,
		pl27_catch4,
		pl27_catch5,
		pl27_catch6,
		pl_sp_end,
	} ;
	static void ( *j_tbl[] )( PLAYER_WORK *w ) = {
		pl27_jcatch0,
		pl27_jcatch1,
		pl27_jcatch2,
		pl27_jcatch3,
		pl27_jcatch4,
		pl27_jcatch5,
		pl27_jcatch6,
		pl_sp_end,
	} ;

	if( w->atck_type ){
		if( !w->catch_pk ) j_tbl[w->routine_3]( w ) ;
	}
	else tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl27_catch0( PLAYER_WORK *w )
{
	if( !w->catch_pk ){
		w->routine_3 = 2 ;
		w->rl_flag ^= 1 ;
		pl_char_set( w, 2, 55 ) ;
	}
	else {
		w->routine_3 = 6 ;
		pl_char_set( w, 2, 54 ) ;
	}
}

static void pl27_catch2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		shl27_ef_set( w, 8 ) ;
	}
}

static void pl27_catch3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
	}
	if( w->cg_prm ){
		w->xyz.x.w.h += w->rl_flag ? -w->cg_prm : w->cg_prm ;
		w->cg_prm = 0 ;
	}
}

static void pl27_catch4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		pl_se_set( w, 52 ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		ef_slam_set( w, 32, 0 ) ;
	}
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		pl_catch_set( w, 56 ) ;
	}
}

static void pl27_catch5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 = 7 ;
		w->rl_flag ^= 1 ;
	}
}

static void pl27_catch6( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		ef_at_set( w, -62, 76 ) ;
	}
	if( w->cg_type ){
		w->routine_3 ++ ;
		pl_catch_set( w, 55 ) ;
	}
	pl_char_move( w ) ;
}

static void pl27_jcatch0( PLAYER_WORK *w )
{
	pl_catch_em_set( w ) ;
	w->routine_3 = 2 ;
	pl_char_set( w, 2, 56 ) ;
}

static void pl27_jcatch1( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_nml_set( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl27_jcatch2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		if( w->rate_y > 0 ) w->rate_y = 0 ;
	}
}

/* down with the opponent, slammed */
static void pl27_jcatch3( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_move_y( w ) ;
	if( pl_land_y_ck( w, -12 ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->xyz.y.w.h += 12 ;
		w->jump_flag = 0 ;
		pl_land_ef_set( w, 0, -12 ) ;
		ef_slam_set( w, -16, -12 ) ;
		pl_se52_set( w ) ;
		pl_se5_set( em ) ;
		pl_char_set( w, 2, 57 ) ;
		pl_catch_hit_set( w, 63 ) ;
		quake_set( 1 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl27_jcatch4( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		pl_catch_set( w, 58 ) ;
		em->muteki_flag = 1 ;
	}
}

/* a leap back off the opponent */
static void pl27_jcatch5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		w->jump_flag = 1 ;
		pl_floor_set( w ) ;
	}
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = w->rl_flag ? -0x30000 : 0x30000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x95555 ;
		w->rate_gy = -0xc71c ;
	}
}

static void pl27_jcatch6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_ef_set( w, 16, 0 ) ;
		pl_se_set( w, 64 ) ;
		pl_char_set( w, 2, 58 ) ;
	}
}
