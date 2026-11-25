/* M. Bison (character 10): his win poses, entrances, normal attacks, special moves and super combos, each
   a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl10_def.h"

static void pl10_t3_0( PLAYER_WORK *w ) ;
static void pl10_t3_1( PLAYER_WORK *w ) ;
static void pl10_t3_2( PLAYER_WORK *w ) ;
static void pl10_t3_3( PLAYER_WORK *w ) ;
static void pl10_appear_0( PLAYER_WORK *w ) ;
static void pl10_appear_1( PLAYER_WORK *w ) ;
static void pl10_appear0( PLAYER_WORK *w ) ;
static void pl10_appear0_0( PLAYER_WORK *w ) ;
static void pl10_appear0_1( PLAYER_WORK *w ) ;
static void pl10_appear0_2( PLAYER_WORK *w ) ;
static void pl10_appear0_3( PLAYER_WORK *w ) ;
static void pl10_appear22( PLAYER_WORK *w ) ;
static void pl10_appear22_0( PLAYER_WORK *w ) ;
static void pl10_appear22_1( PLAYER_WORK *w ) ;
static void pl10_appear22_2( PLAYER_WORK *w ) ;
static void pl10_appear22_3( PLAYER_WORK *w ) ;
static void pl10_appear17( PLAYER_WORK *w ) ;
static void pl10_appear17_0( PLAYER_WORK *w ) ;
static void pl10_appear17_1( PLAYER_WORK *w ) ;
static void pl10_appear17_2( PLAYER_WORK *w ) ;
static void pl10_appear17_3( PLAYER_WORK *w ) ;
static void pl10_appear17_4( PLAYER_WORK *w ) ;
static void pl10_appear17_5( PLAYER_WORK *w ) ;
static void pl10_appear17_6( PLAYER_WORK *w ) ;
static void pl10_atck_p0( PLAYER_WORK *w ) ;
static void pl10_atck_k0( PLAYER_WORK *w ) ;
static void pl10_atck_cp0( PLAYER_WORK *w ) ;
static void pl10_atck_ck0( PLAYER_WORK *w ) ;
static void pl10_atck_ck2( PLAYER_WORK *w ) ;
static void pl10_atck_ck3( PLAYER_WORK *w ) ;
static void pl10_double0( PLAYER_WORK *w ) ;
static void pl10_double1( PLAYER_WORK *w ) ;
int pl10_ex_ck( PLAYER_WORK *w ) ;
static int warp421k_ck( PLAYER_WORK *w ) ;
static int warp421p_ck( PLAYER_WORK *w ) ;
static int warp623p_ck( PLAYER_WORK *w ) ;
static int warp623k_ck( PLAYER_WORK *w ) ;
static int nightmare_ck( PLAYER_WORK *w ) ;
static int fcrusher_ck( PLAYER_WORK *w ) ;
static int shot_ck( PLAYER_WORK *w ) ;
static int crusher_ck( PLAYER_WORK *w ) ;
static int skull_ck( PLAYER_WORK *w ) ;
static int press_ck( PLAYER_WORK *w ) ;
static int knee_ck( PLAYER_WORK *w ) ;
static int chouhatsu_ck( PLAYER_WORK *w ) ;
static void pl10_knee( PLAYER_WORK *w ) ;
static void pl10_warp( PLAYER_WORK *w ) ;
static void pl10_chouhatsu( PLAYER_WORK *w ) ;
static void pl10_crusher( PLAYER_WORK *w ) ;
static void pl10_nightmare( PLAYER_WORK *w ) ;
static void pl10_skull( PLAYER_WORK *w ) ;
static void pl10_press( PLAYER_WORK *w ) ;
static void pl10_shot( PLAYER_WORK *w ) ;
static void pl10_dash( PLAYER_WORK *w ) ;
static void pl10_dash_sa( PLAYER_WORK *w ) ;
static void pl10_ex( PLAYER_WORK *w ) ;
static void pl10_fcrusher( PLAYER_WORK *w ) ;
static void pl10_knee0( PLAYER_WORK *w ) ;
static void pl10_knee1( PLAYER_WORK *w ) ;
static void pl10_knee2( PLAYER_WORK *w ) ;
static void pl10_unused( PLAYER_WORK *w ) ;
static void pl10_unused0( PLAYER_WORK *w ) ;
static void pl10_unused1( PLAYER_WORK *w ) ;
static void pl10_chouhatsu0( PLAYER_WORK *w ) ;
static void pl10_warp0( PLAYER_WORK *w ) ;
static void pl10_warp1( PLAYER_WORK *w ) ;
static void pl10_warp2( PLAYER_WORK *w ) ;
static void pl10_warp3( PLAYER_WORK *w ) ;
static void pl10_warp4( PLAYER_WORK *w ) ;
static void pl10_warp5( PLAYER_WORK *w ) ;
static void pl10_crusher0( PLAYER_WORK *w ) ;
static void pl10_crusher1( PLAYER_WORK *w ) ;
static void pl10_crusher2( PLAYER_WORK *w ) ;
static void pl10_crusher3( PLAYER_WORK *w ) ;
static void pl10_nightmare0( PLAYER_WORK *w ) ;
static void pl10_nightmare1( PLAYER_WORK *w ) ;
static void pl10_nightmare2( PLAYER_WORK *w ) ;
static void pl10_nightmare3( PLAYER_WORK *w ) ;
static void pl10_nightmare4( PLAYER_WORK *w ) ;
static void pl10_nightmare5( PLAYER_WORK *w ) ;
static void pl10_nightmare6( PLAYER_WORK *w ) ;
static void pl10_nightmare7( PLAYER_WORK *w ) ;
static void pl10_nightmare8( PLAYER_WORK *w ) ;
static void pl10_nightmare9( PLAYER_WORK *w ) ;
static void pl10_skull0( PLAYER_WORK *w ) ;
static void pl10_skull1( PLAYER_WORK *w ) ;
static void pl10_skull2( PLAYER_WORK *w ) ;
static void pl10_skull3( PLAYER_WORK *w ) ;
static void pl10_press0( PLAYER_WORK *w ) ;
static void pl10_press1( PLAYER_WORK *w ) ;
static void pl10_press2( PLAYER_WORK *w ) ;
static void pl10_press3( PLAYER_WORK *w ) ;
static void pl10_press4( PLAYER_WORK *w ) ;
static void pl10_press5( PLAYER_WORK *w ) ;
static void pl10_press6( PLAYER_WORK *w ) ;
static void pl10_shot0( PLAYER_WORK *w ) ;
static void pl10_shot1( PLAYER_WORK *w ) ;
static void pl10_dash0( PLAYER_WORK *w ) ;
static void pl10_dash1( PLAYER_WORK *w ) ;
static void pl10_dash2( PLAYER_WORK *w ) ;
static void pl10_dash3( PLAYER_WORK *w ) ;
static void pl10_dash_sa0( PLAYER_WORK *w ) ;
static void pl10_dash_sa1( PLAYER_WORK *w ) ;
static void pl10_dash_sa2( PLAYER_WORK *w ) ;
static void pl10_dash_sa3( PLAYER_WORK *w ) ;
static void pl10_dash_sa4( PLAYER_WORK *w ) ;
static void pl10_dash_sa5( PLAYER_WORK *w ) ;
static void pl10_dash_sa6( PLAYER_WORK *w ) ;
static void pl10_dash_sa7( PLAYER_WORK *w ) ;
static void pl10_dash_sa9( PLAYER_WORK *w ) ;
static void pl10_ex0( PLAYER_WORK *w ) ;
static void pl10_ex1( PLAYER_WORK *w ) ;
static void pl10_ex2( PLAYER_WORK *w ) ;
static void pl10_ex3( PLAYER_WORK *w ) ;
static void pl10_fcrusher0( PLAYER_WORK *w ) ;
static void pl10_fcrusher1( PLAYER_WORK *w ) ;
static void pl10_fcrusher2( PLAYER_WORK *w ) ;
static void pl10_fcrusher3( PLAYER_WORK *w ) ;
static void pl10_fcrusher4( PLAYER_WORK *w ) ;
static void pl10_fcrusher5( PLAYER_WORK *w ) ;
static void pl10_catch0( PLAYER_WORK *w ) ;
static void pl10_catch1( PLAYER_WORK *w ) ;
static void pl10_catch_t( PLAYER_WORK *w ) ;
static void pl10_catch_t0( PLAYER_WORK *w ) ;
static void pl10_catch_h( PLAYER_WORK *w ) ;
static void pl10_catch_h0( PLAYER_WORK *w ) ;

/****************************************************************/
/*			His effects											*/
/****************************************************************/
void pl10_ef_set( PLAYER_WORK *w )
{
	shl10_ef_init( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl10_t3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl10_t3_0,
		pl10_t3_1,
		pl10_t3_2,
		pl10_t3_3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl10_t3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl10_t3_1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
	pl_step_move( w ) ;
}

/* the pose, by the win's kind */
static void pl10_t3_2( PLAYER_WORK *w )
{
	static Uint8 win_tbl[] = { 0, 1, 2, 0, 1, 2 } ;

	w->routine_3 ++ ;
	pl_char_set( w, 0, win_tbl[w->win_no] + 44 ) ;
	pl_step_move( w ) ;
}

static void pl10_t3_3( PLAYER_WORK *w )
{
	pl_act_end( w ) ;
	pl_step_move( w ) ;
}

/****************************************************************/
/*			The entrances: his own, and against three others	*/
/****************************************************************/
void pl10_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl10_appear_0,
		pl10_appear_1,
	} ;

	tbl[w->routine_3]( w ) ;
}

/* which one, by the opponent */
static void pl10_appear_0( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	w->routine_3 ++ ;
	PL10_LW( w )->entry_step = 0 ;
	if( em->pl_type == PL_GEESE ){
		w->type = 1 ;
		pl10_appear_1( w ) ;
		return ;
	}
	if( em->pl_type == PL_IORI ){
		w->type = 2 ;
		pl10_appear_1( w ) ;
		return ;
	}
	if( em->pl_type == PL_RUGAL ){
		w->type = 3 ;
		pl10_appear_1( w ) ;
		return ;
	}
	if( w->pl_index == Sys->winner ){
		pl_nml_set( w ) ;
		return ;
	}
	w->type = 0 ;
	pl10_appear_1( w ) ;
}

static void pl10_appear_1( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl10_appear0,
		pl10_appear22,
		pl10_appear17,
		pl10_appear0,
	} ;

	tbl[w->type]( w ) ;
}

/* his own: a voice, and his cape thrown off */
static void pl10_appear0( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl10_appear0_0,
		pl10_appear0_1,
		pl10_appear0_2,
		pl10_appear0_3,
	} ;

	tbl[PL10_LW( w )->entry_step]( w ) ;
}

static void pl10_appear0_0( PLAYER_WORK *w )
{
	PL10_LW( w )->entry_step ++ ;
	pl_char_set( w, 0, 36 ) ;
}

/* against character 25, only once it is ready */
static void pl10_appear0_1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( Sys->move_stop ) return ;
	if( em->pl_type == PL_RUGAL && !em->timer1 ) return ;
	PL10_LW( w )->entry_step ++ ;
	if( random() & 1 ){
		pl_voice_set( w, 0 ) ;
		w->timer0 = 84 ;
	}
	else {
		pl_voice_set( w, 1 ) ;
		w->timer0 = 138 ;
	}
}

static void pl10_appear0_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->timer0 -- ){
		PL10_LW( w )->entry_step ++ ;
		pl_char_set( w, 0, 84 ) ;
	}
}

static void pl10_appear0_3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		shl10_ef_set( w, 1, 0 ) ;
	}
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

/* against character 22: effects in a row as he waits for the other */
static void pl10_appear22( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl10_appear22_0,
		pl10_appear22_1,
		pl10_appear22_2,
		pl10_appear22_3,
	} ;

	tbl[PL10_LW( w )->entry_step]( w ) ;
}

static void pl10_appear22_0( PLAYER_WORK *w )
{
	PL10_LW( w )->entry_step ++ ;
	pl_char_set( w, 0, 81 ) ;
}

static void pl10_appear22_1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( Sys->move_stop ) return ;
	PL10_LW( w )->entry_step ++ ;
}

static void pl10_appear22_2( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( em->timer1 ){
		ef_at3_set( w, 26, 0 ) ;
#ifdef CVS2_REV2
		vib_req( w->pl_index, 4 ) ;
#endif
		pl_char_set( w, 0, 82 ) ;
		PL10_LW( w )->entry_step ++ ;
		w->timer0 = 8 ;
	}
}

static void pl10_appear22_3( PLAYER_WORK *w )
{
	static Sint16 pos_tbl[8 * 2] = {
		14, 89,
		45, 85,
		28, 74,
		17, 54,
		35, 40,
		18, 61,
		47, 59,
		29, 82,
	} ;

	if( w->timer0 ){
		w->timer0 -- ;
		ef_at3_set( w, pos_tbl[w->timer0 * 2], pos_tbl[w->timer0 * 2 + 1] ) ;
	}
	pl_sp_end( w ) ;
}

/* against character 17: he comes in from the side and leaps to his place */
static void pl10_appear17( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl10_appear17_0,
		pl10_appear17_1,
		pl10_appear17_2,
		pl10_appear17_3,
		pl10_appear17_4,
		pl10_appear17_5,
		pl10_appear17_6,
	} ;

	tbl[PL10_LW( w )->entry_step]( w ) ;
}

static void pl10_appear17_0( PLAYER_WORK *w )
{
	PL10_LW( w )->entry_step ++ ;
	w->scroll_stop = 1 ;
	pl_char_set( w, 0, 83 ) ;
	if( !w->pl_index ) w->xyz.x.l = pl_start_pos[w->pl_index].x.l + 0xb00000 ;
	else w->xyz.x.l = pl_start_pos[w->pl_index].x.l - 0xb00000 ;
	w->rl_flag ^= 1 ;
	w->timer1 = 0 ;
}

static void pl10_appear17_1( PLAYER_WORK *w )
{
	if( !w->pl_index ) w->rl_flag = 0 ;
	else w->rl_flag = 1 ;
	pl_char_move( w ) ;
	if( Sys->move_stop ) return ;
	PL10_LW( w )->entry_step ++ ;
	w->timer0 = pl_voice_set( w, 0 ) ;
}

static void pl10_appear17_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->timer0 -- ){
		PL10_LW( w )->entry_step ++ ;
		w->timer1 = 1 ;
		w->timer0 = 30 ;
	}
}

static void pl10_appear17_3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->timer0 -- ){
		PL10_LW( w )->entry_step ++ ;
		pl_char_set( w, 2, 21 ) ;
	}
}

static void pl10_appear17_4( PLAYER_WORK *w )
{
	int x ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		PL10_LW( w )->entry_step ++ ;
		pl_char_set( w, 2, 22 ) ;
		x = pl_start_pos[w->pl_index].x.l - w->xyz.x.l ;
		x = x / 48 ;
		w->rate_x = x ;
		w->rate_gx = 0 ;
		w->rate_y = 0x90000 ;
		w->rate_gy = -0x6000 ;
	}
}

static void pl10_appear17_5( PLAYER_WORK *w )
{
	pl_move( w ) ;
	pl_char_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		pl_floor_set( w ) ;
		w->xyz.x.l = pl_start_pos[w->pl_index].x.l ;
		PL10_LW( w )->entry_step ++ ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 23 ) ;
		w->scroll_stop = 0 ;
	}
}

static void pl10_appear17_6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->rl_flag ^= 1 ;
		pl_nml_set( w ) ;
	}
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl10_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl10_atck_p0,
		pl_atck_wait,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl10_atck_k0,
		pl_atck_wait,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl10_atck_cp0,
		pl_atck_wait,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl10_atck_ck0,
		pl_atck_wait,
		pl10_atck_ck2,
		pl10_atck_ck3,
		pl_atck_wait,
	} ;
	static void ( *j_tbl[] )( PLAYER_WORK *w ) = {
		pl10_double0,
		pl10_double1,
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

/* the punches, near or far */
static void pl10_atck_p0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_dist < 40 ) no = 0 ;
		else no = 1 ;
		break ;
	case 1 :
		if( w->em_dist < 48 ) no = 2 ;
		else no = 3 ;
		break ;
	case 2 :
		if( w->em_dist < 56 ) no = 4 ;
		else no = 5 ;
		break ;
	}
	pl_atck_set( w, no ) ;
}

/* the kicks, near or far */
static void pl10_atck_k0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_dist < 50 ) no = 6 ;
		else no = 7 ;
		break ;
	case 1 :
		if( w->em_dist < 50 ) no = 8 ;
		else no = 9 ;
		break ;
	case 2 :
		if( w->em_dist < 50 ) no = 10 ;
		else no = 11 ;
		break ;
	}
	pl_atck_set( w, no ) ;
}

static void pl10_atck_cp0( PLAYER_WORK *w )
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

/* the crouching kicks: the heavy one slides */
static void pl10_atck_ck0( PLAYER_WORK *w )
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
		w->routine_3 = 2 ;
		pl_atck_set( w, 17 ) ;
		break ;
	}
}

static void pl10_atck_ck2( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->rate_x = -0xe0000 ;
		w->rate_gx = 0x8000 ;
		if( w->rl_flag ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

static void pl10_atck_ck3( PLAYER_WORK *w )
{
	pl_move_x( w ) ;
	if( !w->rate_x ){
		w->routine_3 ++ ;
		pl_spd_x_clear( w ) ;
		pl_char_move( w ) ;
	}
}

/* a second attack in the same jump, once the button is pressed */
static void pl10_double0( PLAYER_WORK *w )
{
	pl_move( w ) ;
	pl_char_move( w ) ;
	if( w->cpu_flag == 0 && w->cg_type == 0 ){
		if( w->chain_sw & KEY_MP || w->pl_sw.on & KEY_MP ){
			w->routine_3 ++ ;
			pl_atck_set( w, 30 ) ;
			return ;
		}
	}
	if( pl_land_ck( w ) == 1 ){
		pl_land_set( w ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
}

static void pl10_double1( PLAYER_WORK *w )
{
	pl_move( w ) ;
	pl_char_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		pl_land_set( w ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
}

/****************************************************************/
/*			The attacks in the air								*/
/****************************************************************/
void pl10_jatck( PLAYER_WORK *w )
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
				w->atck_type = 2 ;
				w->routine_0 = PL_FIGHT ;
				w->routine_1 = 0 ;
				w->routine_2 = 5 ;
				w->routine_3 = 0 ;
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
void pl10_com_ck( PLAYER_WORK *w )
{
	if( fcrusher_ck( w ) ) return ;
	if( nightmare_ck( w ) ) return ;
	if( warp421k_ck( w ) ) return ;
	if( warp421p_ck( w ) ) return ;
	if( warp623p_ck( w ) ) return ;
	if( warp623k_ck( w ) ) return ;
	if( shot_ck( w ) ) return ;
	if( skull_ck( w ) ) return ;
	if( press_ck( w ) ) return ;
	if( crusher_ck( w ) ) return ;
	if( knee_ck( w ) ) return ;
	if( chouhatsu_ck( w ) ) return ;
	if( pl10_ex_ck( w ) ) return ;
}

/* the EX move */
int pl10_ex_ck( PLAYER_WORK *w )
{
	if( w->gc_attack_ok == 1 && com_6mpmk( w ) == 1 && pl_ex_ok_ck( w ) == 1 ){
		w->pl_sp_kind = 12 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 1 ;
		pl_ex_set( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Bison Warp, before or behind, by three buttons */
static int warp421k_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( com_421k( w, cw ) != 1 || com_kk2( w ) != 1 ) return 0 ;
	if( pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->rl_flag = w->rl_waza ;
		w->dir = w->rl_flag ;
		w->atck_flag = 0 ;
		pl_sp_start_k( w, cw ) ;
		w->atck_pk = 0 ;
		w->atck_level = 0 ;
		return 1 ;
	}
	return 0 ;
}

static int warp421p_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( com_421p( w, cw ) != 1 || com_pp2( w ) != 1 ) return 0 ;
	if( pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->rl_flag = w->rl_waza ;
		w->dir = w->rl_flag ;
		w->atck_flag = 0 ;
		pl_sp_start_p( w, cw ) ;
		w->atck_pk = 0 ;
		w->atck_level = 0 ;
		return 1 ;
	}
	return 0 ;
}

static int warp623p_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( com_623p( w, cw ) != 1 || com_pp2( w ) != 1 ) return 0 ;
	if( pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->rl_flag = w->rl_waza ;
		w->dir = w->rl_flag ;
		w->atck_flag = 0 ;
		pl_sp_start_p( w, cw ) ;
		w->atck_pk = 0 ;
		w->atck_level = 0 ;
		return 1 ;
	}
	return 0 ;
}

static int warp623k_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[13] ;

	if( com_623k( w, cw ) != 1 || com_kk2( w ) != 1 ) return 0 ;
	if( pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 13 ;
		w->rl_flag = w->rl_waza ;
		w->dir = w->rl_flag ;
		w->atck_flag = 0 ;
		pl_sp_start_k( w, cw ) ;
		w->atck_pk = 0 ;
		w->atck_level = 0 ;
		return 1 ;
	}
	return 0 ;
}

/* the Knee Press Nightmare */
static int nightmare_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( com_tame4646k( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Final Psycho Crusher, level 3 only */
static int fcrusher_ck( PLAYER_WORK *w )
{
	if( com_tame4646p( w, &w->com_w[14] ) == 1 && pl_gauge3_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 14 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 2 ;
		pl_sa3_start( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Psycho Shot */
static int shot_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[9] ;

	if( com_623p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 9 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Psycho Crusher */
static int crusher_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( com_tame46p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Somersault Skull Diver */
static int skull_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;

	if( com_tame28p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Head Press */
static int press_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[8] ;

	if( com_tame28k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Double Knee Press */
static int knee_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( com_tame46k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 0 ;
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
		w->pl_sp_kind = 2 ;
		w->rl_flag = w->rl_waza ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			Whether a move can be cancelled						*/
/****************************************************************/
int pl10_cancel_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 2 :
		w->atck_flag = 0 ;
	case 0 :
	case 1 :
	case 3 :
	case 4 :
	case 5 :
	case 7 :
	case 8 :
	case 9 :
	case 13 :
		if( w->jump_flag == 0 ) return 1 ;
	case 10 :
	case 11 :
		break ;
	case 6 :
		if( w->jump_flag == 0 ) return pl_gauge_cancel_ck( w ) ;
		break ;
	case 14 :
		if( w->jump_flag == 0 ) return pl_gauge3_cancel_ck( w ) ;
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves, the computer's the same			*/
/****************************************************************/
void pl10_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl10_knee,
		pl10_warp,
		pl10_chouhatsu,
		pl10_warp,
		pl10_warp,
		pl10_crusher,
		pl10_nightmare,
		pl10_skull,
		pl10_press,
		pl10_shot,
		pl10_dash,
		pl10_dash_sa,
		pl10_ex,
		pl10_warp,
		pl10_fcrusher,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Double Knee Press									*/
/*==============================================================*/
static void pl10_knee( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl10_knee0,
		pl10_knee1,
		pl10_knee2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl10_knee0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level ) ;
}

/* off the ground, by the button's strength */
static void pl10_knee1( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[] = {
		0x60000, -0x1800, 0x18000, -0x3000,
		0x90000, -0x2000, 0x20000, -0x3000,
		0xb0000, -0x2800, 0x28000, -0x3000,
	} ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = spd_tbl[w->atck_level * 4] ;
		w->rate_gx = spd_tbl[w->atck_level * 4 + 1] ;
		w->rate_y = spd_tbl[w->atck_level * 4 + 2] ;
		w->rate_gy = spd_tbl[w->atck_level * 4 + 3] ;
		pl_spd_dir_set( w ) ;
	}
}

static void pl10_knee2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, w->atck_level + 3 ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_land_se_set( w ) ;
	}
}

/*==============================================================*/
/*			A move no command starts							*/
/*==============================================================*/
static void pl10_unused( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl10_unused0,
		pl10_unused1,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl10_unused0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	if( w->atck_level == 0 ) no = 2 ;
	else no = 4 ;
	pl_char_set( w, 2, no ) ;
}

static void pl10_unused1( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl10_chouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl10_chouhatsu0,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl10_chouhatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	pl_chouhatsu_set( w ) ;
	pl_char_set( w, 2, 6 ) ;
}

/*==============================================================*/
/*			Bison Warp: he fades out, and back in by the other	*/
/*==============================================================*/
static void pl10_warp( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl10_warp0,
		pl10_warp1,
		pl10_warp2,
		pl10_warp3,
		pl10_warp4,
		pl10_warp5,
	} ;

	w->push_prio_flag = 1 ;
	tbl[w->routine_3]( w ) ;
}

static void pl10_warp0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
#ifdef CVS2_REV2
	PL10_LW( w )->warp_alpha = 10 ;
#else
	PL10_LW( w )->warp_alpha = 1.0f ;
#endif
	pl_char_set( w, 2, 59 ) ;
	pl_step_move( w ) ;
}

static void pl10_warp1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_step_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->timer0 = 12 ;
		shl10_ef_set( w, 2, 0 ) ;
		shl10_ef_set( w, 2, 1 ) ;
	}
}

/* fading out, then to his new place: by the screen's edge, or past the opponent */
static void pl10_warp2( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	pl_step_move( w ) ;
#ifdef CVS2_REV2
	if( PL10_LW( w )->warp_alpha > 0 ){
		PL10_LW( w )->warp_alpha = PL10_LW( w )->warp_alpha - 1 ;
		w->obj_flag = OBJ_TRNSL ;
		w->col.a = PL10_LW( w )->warp_alpha / 10.0f ;
	}
#else
	if( PL10_LW( w )->warp_alpha > 0.0f ){
		PL10_LW( w )->warp_alpha = PL10_LW( w )->warp_alpha - 0.1f ;
		w->obj_flag = OBJ_TRNSL ;
		w->col.a = PL10_LW( w )->warp_alpha ;
	}
#endif
	if( -- w->timer0 <= 0 ){
		w->routine_3 ++ ;
		w->timer0 = 16 ;
		w->col.a = 0.0f ;
		switch( w->pl_sp_kind ){
		case 1 :
			if( w->rl_flag ) w->xyz.x.w.h = scr_work.left_x - 64 ;
			else w->xyz.x.w.h = scr_work.right_x + 64 ;
			break ;
		case 3 :
			if( w->rl_flag ) w->xyz.x.w.h -= 96 ;
			else w->xyz.x.w.h += 96 ;
			break ;
		case 4 :
			if( w->rl_flag ) w->xyz.x.w.h += 96 ;
			else w->xyz.x.w.h -= 96 ;
			break ;
		case 13 :
			if( w->rl_flag ) w->xyz.x.w.h = scr_work.right_x + 64 ;
			else w->xyz.x.w.h = scr_work.left_x - 64 ;
			break ;
		default :
			break ;
		}
		if( w->xyz.x.w.h - em->xyz.x.w.h < 0 ) w->rl_flag = 1 ;
		else w->rl_flag = 0 ;
		pl_char_set( w, 2, 60 ) ;
		pl_step_move( w ) ;
	}
}

static void pl10_warp3( PLAYER_WORK *w )
{
	if( -- w->timer0 == 0 ) w->routine_3 ++ ;
}

static void pl10_warp4( PLAYER_WORK *w )
{
#ifdef CVS2_REV2
	if( PL10_LW( w )->warp_alpha < 10 ){
		PL10_LW( w )->warp_alpha = PL10_LW( w )->warp_alpha + 1 ;
		w->obj_flag = OBJ_TRNSL ;
		w->col.a = PL10_LW( w )->warp_alpha / 10.0f ;
	}
	else {
		w->routine_3 ++ ;
		w->obj_flag = 0 ;
		w->col.a = 1.0f ;
	}
#else
	if( PL10_LW( w )->warp_alpha < 1.0f ){
		PL10_LW( w )->warp_alpha = PL10_LW( w )->warp_alpha + 0.1f ;
		w->obj_flag = OBJ_TRNSL ;
		w->col.a = PL10_LW( w )->warp_alpha ;
	}
	else {
		w->routine_3 ++ ;
		w->obj_flag = 0 ;
	}
#endif
}

static void pl10_warp5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_step_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

/*==============================================================*/
/*			Psycho Crusher										*/
/*==============================================================*/
static void pl10_crusher( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl10_crusher0,
		pl10_crusher1,
		pl10_crusher2,
		pl10_crusher3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl10_crusher0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_spd_clear( w ) ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 7 ) ;
}

/* off, with its speed, time and hits by the button's strength */
static void pl10_crusher1( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[3] = { -0x50000, -0x70000, -0x90000 } ;
	static Sint16 time_tbl[3] = { 32, 64, 96 } ;
	static Sint16 hit_tbl[3] = { 3, 3, 3 } ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->kabe_push_ng = 1 ;
		w->push_flag = 0 ;
		w->rate_x = spd_tbl[w->atck_level] ;
		w->rate_gx = 0 ;
		w->timer0 = time_tbl[w->atck_level] ;
		w->timer1 = hit_tbl[w->atck_level] ;
		if( w->rl_flag ) w->rate_x = -w->rate_x ;
	}
}

/* till its hits are done, it reaches the opponent or its time runs out */
static void pl10_crusher2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move_x( w ) ;
	if( w->att_hit_ok ){
		w->att_hit_ok = 0 ;
		if( -- w->timer1 == 0 ) w->hit_end_flag = 1 ;
	}
	if( w->kabe_flag - w->rl_flag == 1 || w->timer0 -- == 0 ){
		w->routine_3 ++ ;
		w->push_flag = 1 ;
		pl_char_set( w, 2, 10 ) ;
		if( w->rl_flag ) w->rate_gx = -w->rate_gx ;
	}
}

static void pl10_crusher3( PLAYER_WORK *w )
{
	pl_move_x( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		w->jump_flag = 0 ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_spd_clear( w ) ;
		pl_land_se_set( w ) ;
		pl_floor_set( w ) ;
	}
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

/*==============================================================*/
/*			Knee Press Nightmare								*/
/*==============================================================*/
static void pl10_nightmare( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl10_nightmare0,
		pl10_nightmare1,
		pl10_nightmare2,
		pl10_nightmare3,
		pl10_nightmare4,
		pl10_nightmare5,
		pl10_nightmare6,
		pl10_nightmare7,
		pl10_nightmare8,
		pl10_nightmare9,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl10_nightmare0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->jump_flag = 0 ;
	pl_char_set( w, 2, w->atck_level + 11 ) ;
	pl_sa_freeze_set( w ) ;
}

static void pl10_nightmare1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -28, 53 ) ;
	}
}

static void pl10_nightmare2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

/* the first knee */
static void pl10_nightmare3( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[] = {
		-0x70000, 0x4000, 0x20000, -0x4000,
		-0x70000, 0x4000, 0x20000, -0x4000,
		-0x70000, 0x4000, 0x20000, -0x4000,
	} ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = spd_tbl[w->atck_level * 4] ;
		w->rate_gx = spd_tbl[w->atck_level * 4 + 1] ;
		w->rate_y = spd_tbl[w->atck_level * 4 + 2] ;
		w->rate_gy = spd_tbl[w->atck_level * 4 + 3] ;
		if( w->rl_flag ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

/* the second, as he lands */
static void pl10_nightmare4( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[] = {
		-0x90000, 0x1000, 0x20000, -0x4000,
		-0x90000, 0x1000, 0x20000, -0x4000,
		-0x90000, 0x1000, 0x20000, -0x4000,
	} ;

	pl_char_move( w ) ;
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_land_se_set( w ) ;
		pl_char_set( w, 2, w->atck_level + 14 ) ;
		w->rate_x = spd_tbl[w->atck_level * 4] ;
		w->rate_gx = spd_tbl[w->atck_level * 4 + 1] ;
		w->rate_y = spd_tbl[w->atck_level * 4 + 2] ;
		w->rate_gy = spd_tbl[w->atck_level * 4 + 3] ;
		if( w->rl_flag ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

/* landed: what follows, by the button's strength */
static void pl10_nightmare5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		pl_move( w ) ;
		if( pl_land_ck( w ) == 1 ){
			pl_floor_set( w ) ;
			pl_land_ef_set( w, 0, 0 ) ;
			pl_land_se_set( w ) ;
			w->jump_flag = 0 ;
			switch( w->atck_level ){
			case 0 :
				w->routine_3 = 10 ;
				pl_char_set( w, 2, 17 ) ;
				break ;
			case 1 :
				w->routine_3 ++ ;
				w->low_atck_flag = 1 ;
				pl_char_set( w, 2, 18 ) ;
				break ;
			case 2 :
				w->routine_3 = 8 ;
				w->jump_flag = 1 ;
				pl_char_set( w, 2, 19 ) ;
				w->rate_x = -0x8000 ;
				if( w->rl_flag ) w->rate_x = -w->rate_x ;
				break ;
			}
		}
	}
}

static void pl10_nightmare6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->rate_x = -0x80000 ;
		w->rate_gx = 0x4000 ;
		if( w->rl_flag ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

static void pl10_nightmare7( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move_x( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 = 10 ;
	}
}

/* the heavy one's last leap */
static void pl10_nightmare8( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move_x( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->rate_x = 0x24000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x70000 ;
		w->rate_gy = -0x5000 ;
		if( w->rl_flag ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

static void pl10_nightmare9( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( !w->cg_type ) pl_char_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		pl_char_set( w, 2, 20 ) ;
		w->jump_flag = 0 ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_land_se_set( w ) ;
	}
}

/*==============================================================*/
/*			Somersault Skull Diver								*/
/*==============================================================*/
static void pl10_skull( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl10_skull0,
		pl10_skull1,
		pl10_skull2,
		pl10_skull3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

/* the computer comes down after a time by its level */
static void pl10_skull0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, 21 ) ;
	PL10_LW( w )->diver_drop_flag = 0 ;
	PL10_LW( w )->turn_flag = 0 ;
	if( w->cpu_flag ){
		switch( w->em_r_buff2 & 15 ){
		case 1 :
			w->timer0 = 10 ;
			break ;
		case 2 :
			w->timer0 = 24 ;
			break ;
		default :
			w->timer0 = 0xff ;
			break ;
		}
	}
}

/* the leap, to above the opponent */
static void pl10_skull1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	int x ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_char_set( w, 2, 22 ) ;
		pl_jump_se_set( w ) ;
		x = em->xyz.x.l - w->xyz.x.l ;
		x = x / 80 * 24 / 16 ;
		w->rate_x = x ;
		w->rate_gx = 0 ;
		w->rate_y = 0x90000 ;
		w->rate_gy = -0x6000 ;
	}
}

/* up, till a button (or the computer's time) sends him down at the opponent */
static void pl10_skull2( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 = 4 ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 23 ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_land_se_set( w ) ;
		return ;
	}
	pl_char_move( w ) ;
	if( w->xyz.y.w.h >= w->ground_y + 64 ){
		if( !w->cpu_flag ){
			if( w->pl_sw.chg & KEY_PUNCH ) PL10_LW( w )->diver_drop_flag = 1 ;
		}
		else if( !w->timer0 -- ) PL10_LW( w )->diver_drop_flag = 1 ;
	}
	if( PL10_LW( w )->diver_drop_flag ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 24 ) ;
		if( w->xyz.x.w.h < em->xyz.x.w.h ) w->rl_flag = 0 ;
		else w->rl_flag = 1 ;
		w->rate_x = -0x50000 ;
		w->rate_gx = 0x2000 ;
		w->rate_y = 0x60000 ;
		w->rate_gy = -0x6000 ;
		if( w->rl_flag ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

/* down, steered by the stick, turning to the opponent once near the floor */
static void pl10_skull3( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		w->rl_flag ^= 1 ;
	}
	if( !w->cg_type ){
		if( w->atck_sw & KEY_FORWARD ){
			if( !w->rl_flag ) w->rate_x = -0x30000 ;
			else w->rate_x = 0x30000 ;
		}
		if( w->atck_sw & KEY_BACK ){
			if( !w->rl_flag ) w->rate_x = 0x30000 ;
			else w->rate_x = -0x30000 ;
		}
	}
	if( !PL10_LW( w )->turn_flag && w->xyz.y.w.h < w->ground_y + 64 ){
		PL10_LW( w )->turn_flag = 1 ;
		if( w->xyz.x.w.h < em->xyz.x.w.h ) w->rl_flag = 0 ;
		else w->rl_flag = 1 ;
	}
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 23 ) ;
		w->rl_flag ^= 1 ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_land_se_set( w ) ;
	}
}

/*==============================================================*/
/*			Head Press: a leap onto the opponent's head			*/
/*==============================================================*/
static void pl10_press( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl10_press0,
		pl10_press1,
		pl10_press2,
		pl10_press3,
		pl10_press4,
		pl10_press5,
		pl10_press6,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl10_press0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, 21 ) ;
	PL10_LW( w )->press_drop_flag = 0 ;
	PL10_LW( w )->unk_3d3 = 0 ;
	if( w->cpu_flag ){
		if( ( w->em_r_buff2 & 15 ) == 1 ) w->timer0 = 32 ;
		else w->timer0 = 0xff ;
	}
}

static void pl10_press1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	int x ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_char_set( w, 2, 22 ) ;
		pl_jump_se_set( w ) ;
		x = em->xyz.x.l - w->xyz.x.l ;
		x = x / 40 * 15 / 16 ;
		w->rate_x = x ;
		w->rate_gx = 0 ;
		w->rate_y = 0x90000 ;
		w->rate_gy = -0x6000 ;
	}
}

static void pl10_press2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 = 7 ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 23 ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_land_se_set( w ) ;
		return ;
	}
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 27 ) ;
	}
}

/* coming down, till it lands on the opponent */
static void pl10_press3( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 = 7 ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 23 ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_land_se_set( w ) ;
		return ;
	}
	if( w->att_hit_ok ){
		w->routine_3 ++ ;
		em->hit_stop = 16 ;
		pl_char_set( w, 2, 30 ) ;
	}
}

/* the bounce off the head, back or forward by the stick */
static void pl10_press4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x60000 ;
		w->rate_gy = -0x5000 ;
		if( w->atck_sw & KEY_FORWARD ){
			w->rate_x = 0x80000 ;
			w->rate_gx = -0x5000 ;
			if( w->rl_flag ){
				w->rate_x = -w->rate_x ;
				w->rate_gx = -w->rate_gx ;
			}
		}
		if( w->atck_sw & KEY_BACK ){
			w->rate_x = -0x80000 ;
			w->rate_gx = 0x5000 ;
			if( w->rl_flag ){
				w->rate_x = -w->rate_x ;
				w->rate_gx = -w->rate_gx ;
			}
		}
		pl_char_set( w, 2, 31 ) ;
	}
}

/* up again, steered, till a button (or the computer's time) sends him down at the opponent */
static void pl10_press5( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->atck_sw & KEY_FORWARD ){
		if( !w->rl_flag ) w->rate_x = -0x40000 ;
		else w->rate_x = 0x40000 ;
	}
	if( w->atck_sw & KEY_BACK ){
		if( !w->rl_flag ) w->rate_x = 0x40000 ;
		else w->rate_x = -0x40000 ;
	}
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 = 7 ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 23 ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_land_se_set( w ) ;
		return ;
	}
	pl_char_move( w ) ;
	if( w->xyz.y.w.h >= w->ground_y + 64 ){
		if( !w->cpu_flag ){
			if( w->pl_sw.chg & KEY_PUNCH ) PL10_LW( w )->press_drop_flag = 1 ;
		}
		else if( !w->timer0 -- ) PL10_LW( w )->press_drop_flag = 1 ;
	}
	if( PL10_LW( w )->press_drop_flag && !w->cg_type ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 32 ) ;
		w->rl_flag = em->rl_flag ^ 1 ;
	}
}

static void pl10_press6( PLAYER_WORK *w )
{
	if( w->atck_sw & KEY_FORWARD ){
		if( !w->rl_flag ) w->rate_x = -0x40000 ;
		else w->rate_x = 0x40000 ;
	}
	if( w->atck_sw & KEY_BACK ){
		if( !w->rl_flag ) w->rate_x = 0x40000 ;
		else w->rate_x = -0x40000 ;
	}
	pl_move( w ) ;
	pl_char_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 23 ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_land_se_set( w ) ;
	}
}

/*==============================================================*/
/*			Psycho Shot											*/
/*==============================================================*/
static void pl10_shot( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl10_shot0,
		pl10_shot1,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl10_shot0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 35 ) ;
}

static void pl10_shot1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		shl10_shot_set( w ) ;
	}
}

/*==============================================================*/
/*			A dash and a blow, no command starts it				*/
/*==============================================================*/
static void pl10_dash( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl10_dash0,
		pl10_dash1,
		pl10_dash2,
		pl10_dash3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl10_dash0( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[] = {
		-0x80000, 0x3800,
		-0xa0000, 0x4000,
		-0xc0000, 0x4800,
	} ;
	static Uint8 time_tbl[] = { 12, 19, 26 } ;

	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	w->rate_x = spd_tbl[w->atck_level * 2] ;
	w->rate_gx = spd_tbl[w->atck_level * 2 + 1] ;
	if( w->rl_flag ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
	w->timer0 = time_tbl[w->atck_level] ;
	pl_char_set( w, 2, w->atck_level + 38 ) ;
	pl_sound_set( w, 6 ) ;
	pl_se_set( w, 61 ) ;
}

/* till its time runs out or it nears the opponent */
static void pl10_dash1( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[] = {
		-0x40000, 0x1000,
		-0x40000, 0x1000,
		-0x40000, 0x1000,
	} ;

	pl_char_move( w ) ;
	if( w->cg_type == 0 ) return ;
	pl_move_x( w ) ;
	if( w->timer0 -- != 0 && w->em_dist >= 56 ) return ;
	w->routine_3 ++ ;
	pl_char_set( w, 2, w->atck_level + 41 ) ;
	w->rate_x = spd_tbl[w->atck_level * 2] ;
	w->rate_gx = spd_tbl[w->atck_level * 2 + 1] ;
	if( w->rl_flag ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
}

static void pl10_dash2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->rate_x * w->rate_gx < 0 ) pl_move_x( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 44 ) ;
	}
}

static void pl10_dash3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		if( w->cg_type & 2 ){
			w->cg_type &= 0xfd ;
			if( !w->rl_flag ) w->xyz.x.w.h -= 32 ;
			else w->xyz.x.w.h += 32 ;
		}
		else if( w->rate_x * w->rate_gx < 0 ) pl_move_x( w ) ;
	}
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

/*==============================================================*/
/*			A super combo: a dash that grabs, no command		*/
/*			starts it											*/
/*==============================================================*/
static void pl10_dash_sa( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl10_dash_sa0,
		pl10_dash_sa1,
		pl10_dash_sa2,
		pl10_dash_sa3,
		pl10_dash_sa4,
		pl10_dash_sa5,
		pl10_dash_sa6,
		pl10_dash_sa7,
		pl_sp_end,
		pl10_dash_sa9,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl10_dash_sa0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->jump_flag = 1 ;
	w->push_flag = 0 ;
	pl_spd_x_clear( w ) ;
	pl_char_set( w, 2, 47 ) ;
	pl_sa_freeze_set( w ) ;
}

static void pl10_dash_sa1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 19, 63 ) ;
	}
}

static void pl10_dash_sa2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

static Sint32 sa_spd_tbl[] = {
	-0x60000, 0x6000,
	-0x78000, 0x7800,
	-0x90000, 0x9000,
} ;

static void pl10_dash_sa3( PLAYER_WORK *w )
{
	static Uint8 time_tbl[] = { 24, 26, 28 } ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->rate_x = sa_spd_tbl[w->atck_level * 2] ;
		if( w->rl_flag ) w->rate_x = -w->rate_x ;
		w->timer0 = time_tbl[w->atck_level] ;
	}
}

/* the dash: a grab if it hits, a leap back if it is blocked, a stop as its time runs out */
static void pl10_dash_sa4( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	pl_move_x( w ) ;
	if( w->att_hit_ok ){
		if( w->att_hit_ok < 0 ){
			w->routine_3 = 7 ;
			pl_char_set( w, 2, 53 ) ;
			w->jump_flag = 1 ;
			w->rate_x = 0x14000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0x70000 ;
			w->rate_gy = -0x5000 ;
			if( w->rl_flag ){
				w->rate_x = -w->rate_x ;
				w->rate_gx = -w->rate_gx ;
			}
			pl_sound53_set( w ) ;
		}
		else {
			w->routine_3 ++ ;
			w->jump_flag = 0 ;
			pl_char_set( w, 2, w->atck_level + 48 ) ;
			pl_floor_set( em ) ;
			pl_catch_em_set( w ) ;
			pl_sound_set( w, 29 ) ;
			pl_se19_set( em ) ;
			pl_se53_set( w ) ;
			pl_se_set( em, 21 ) ;
			pl_catch_pos_set( w ) ;
			em->rate_x = -0x8000 ;
			em->rate_gx = 0 ;
			if( w->rl_flag ) em->rate_x = -em->rate_x ;
		}
	}
	else if( w->timer0 -- == 0 || w->kabe_flag - w->rl_flag == 1 ){
		w->routine_3 = 9 ;
		pl_char_set( w, 2, 52 ) ;
		w->rate_gx = sa_spd_tbl[w->atck_level * 2 + 1] ;
		if( w->rl_flag ) w->rate_gx = -w->rate_gx ;
		pl_sound53_set( w ) ;
	}
}

/* the one grabbed shaken and hit */
static void pl10_dash_sa5( PLAYER_WORK *w )
{
	static Sint16 shake_tbl[] = { 4, -4, 2, -2 } ;
	PLAYER_WORK *em = w->em_w ;

	pl_move_x( em ) ;
	w->timer0 ++ ;
	w->timer0 &= 3 ;
	em->xyz.x.w.h += shake_tbl[w->timer0] ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		pl_catch_hit_set( w, w->atck_level + 33 ) ;
		ef_at4_set( w, -79, 54 ) ;
		pl_se19_set( em ) ;
		pl_se_set( em, 21 ) ;
	}
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 51 ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_land_se_set( w ) ;
	}
	pl_char_move( w ) ;
	pl_catch_pos_set( w ) ;
}

static void pl10_dash_sa6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_catch_move( w ) ;
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		pl_catch_set( w, w->atck_level + 75 ) ;
	}
	if( w->cg_type & 2 ){
		w->cg_type &= 0xfd ;
		w->rl_flag ^= 1 ;
	}
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

static void pl10_dash_sa7( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_char_set( w, 0, 17 ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_land_se_set( w ) ;
	}
}

static void pl10_dash_sa9( PLAYER_WORK *w )
{
	if( w->rate_x * w->rate_gx < 0 ) pl_move_x( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		w->jump_flag = 0 ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_land_se_set( w ) ;
		pl_floor_set( w ) ;
	}
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

/*==============================================================*/
/*			The EX move: a dash and a blow						*/
/*==============================================================*/
static void pl10_ex( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl10_ex0,
		pl10_ex1,
		pl10_ex2,
		pl10_ex3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl10_ex0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = -0x80000 ;
	w->rate_gx = 0x3800 ;
	if( w->rl_flag ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
	w->timer0 = 12 ;
	pl_char_set( w, 2, 56 ) ;
	pl_sound_set( w, 6 ) ;
	pl_se_set( w, 61 ) ;
}

static void pl10_ex1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ) return ;
	pl_move_x( w ) ;
	if( w->timer0 -- != 0 && w->em_dist >= 56 ) return ;
	w->routine_3 ++ ;
	pl_char_set( w, 2, 57 ) ;
	w->rate_x = -0x40000 ;
	w->rate_gx = 0x1000 ;
	if( w->rl_flag ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
}

static void pl10_ex2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->rate_x * w->rate_gx < 0 ) pl_move_x( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 58 ) ;
	}
}

static void pl10_ex3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		if( w->cg_type & 2 ){
			w->cg_type &= 0xfd ;
			if( !w->rl_flag ) w->xyz.x.w.h -= 32 ;
			else w->xyz.x.w.h += 32 ;
		}
		else if( w->rate_x * w->rate_gx < 0 ) pl_move_x( w ) ;
	}
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

/*==============================================================*/
/*			Final Psycho Crusher								*/
/*==============================================================*/
static void pl10_fcrusher( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl10_fcrusher0,
		pl10_fcrusher1,
		pl10_fcrusher2,
		pl10_fcrusher3,
		pl10_fcrusher4,
		pl10_fcrusher5,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl10_fcrusher0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_level = 2 ;
	w->jump_flag = 0 ;
	pl_char_set( w, 2, 61 ) ;
	pl_sa_freeze_set( w ) ;
}

static void pl10_fcrusher1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 21, 61 ) ;
	}
}

static void pl10_fcrusher2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

static void pl10_fcrusher3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->kabe_push_ng = 1 ;
		w->push_flag = 0 ;
		w->rate_x = -0x90000 ;
		w->rate_gx = 0 ;
		w->timer0 = 96 ;
		w->timer1 = 9 ;
		if( w->rl_flag ) w->rate_x = -w->rate_x ;
	}
}

static void pl10_fcrusher4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move_x( w ) ;
	if( w->att_hit_ok ){
		w->att_hit_ok = 0 ;
		if( -- w->timer1 == 0 ) w->hit_end_flag = 1 ;
	}
	if( w->kabe_flag - w->rl_flag == 1 || w->timer0 -- == 0 ){
		w->routine_3 ++ ;
		w->push_flag = 1 ;
		pl_char_set( w, 2, 62 ) ;
	}
}

static void pl10_fcrusher5( PLAYER_WORK *w )
{
	pl_move_x( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		w->jump_flag = 0 ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_spd_clear( w ) ;
		pl_land_se_set( w ) ;
		pl_floor_set( w ) ;
	}
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

/****************************************************************/
/*			The throws, the computer's the same: one thrown,	*/
/*			and a hold he hits									*/
/****************************************************************/
void pl10_catch( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl10_catch0,
		pl10_catch1,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl10_catch0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	PL10_LW( w )->entry_step = 0 ;
	if( !w->catch_pk ){
		w->type = 0 ;
		no = 54 ;
	}
	else {
		w->type = 1 ;
		no = 55 ;
	}
	pl_char_set( w, 2, no ) ;
	w->rl_flag ^= 1 ;
}

static void pl10_catch1( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl10_catch_t,
		pl10_catch_h,
	} ;

	tbl[w->type]( w ) ;
}

static void pl10_catch_t( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl10_catch_t0,
	} ;

	tbl[PL10_LW( w )->entry_step]( w ) ;
}

static void pl10_catch_t0( PLAYER_WORK *w )
{
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		pl_catch_set( w, 22 ) ;
	}
	if( w->cg_type & 2 ){
		w->cg_type &= 0xfd ;
		w->rl_flag ^= 1 ;
	}
	pl_sp_end( w ) ;
}

static void pl10_catch_h( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl10_catch_h0,
	} ;

	tbl[PL10_LW( w )->entry_step]( w ) ;
}

static void pl10_catch_h0( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		pl_catch_set( w, 23 ) ;
	}
	if( w->cg_type & 2 ){
		w->cg_type &= 0xfd ;
		w->rl_flag ^= 1 ;
	}
	if( w->cg_type & 4 ){
		w->cg_type &= 0xfb ;
		ef_at_set( w, -87, 23 ) ;
		pl_catch_hit_set( w, 73 ) ;
	}
	if( w->cg_type & 8 ){
		w->cg_type &= 0xf7 ;
		ef_at_set( w, -61, 122 ) ;
		pl_catch_hit_set( w, 74 ) ;
	}
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}
