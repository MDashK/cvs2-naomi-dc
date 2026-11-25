/* Evil Ryu (character 15): his win poses, entrance, normal attacks, special moves, super combos and
   throw, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl15_def.h"

static void pl15_t3_0( PLAYER_WORK *w ) ;
static void pl15_t3_1( PLAYER_WORK *w ) ;
static void pl15_t3_2( PLAYER_WORK *w ) ;
static void pl15_t3_end( PLAYER_WORK *w ) ;
static void pl15_appear_0( PLAYER_WORK *w ) ;
static void pl15_appear_1( PLAYER_WORK *w ) ;
static void pl15_appear_2( PLAYER_WORK *w ) ;
static void pl15_appear_3( PLAYER_WORK *w ) ;
static void pl15_atck_p0( PLAYER_WORK *w ) ;
static void pl15_atck_p2( PLAYER_WORK *w ) ;
#ifdef CVS2_REV2
static void pl15_atck_p3( PLAYER_WORK *w ) ;
#endif
static void pl15_atck_k0( PLAYER_WORK *w ) ;
static void pl15_atck_k2( PLAYER_WORK *w ) ;
static void pl15_atck_cp0( PLAYER_WORK *w ) ;
static void pl15_atck_ck0( PLAYER_WORK *w ) ;
static void pl15_atck_j0( PLAYER_WORK *w ) ;
static void pl15_atck_j1( PLAYER_WORK *w ) ;
int pl15_ex_ck( PLAYER_WORK *w ) ;
static int shungoku_ck( PLAYER_WORK *w ) ;
static int gou_shouryu_ck( PLAYER_WORK *w ) ;
static int shinkuu_hadou_ck( PLAYER_WORK *w ) ;
static int sa14_ck( PLAYER_WORK *w ) ;
static int shouryu_ck( PLAYER_WORK *w ) ;
static int ashura_ck( PLAYER_WORK *w ) ;
static int ashura_k_ck( PLAYER_WORK *w ) ;
static int ashura_b_ck( PLAYER_WORK *w ) ;
static int ashura_bk_ck( PLAYER_WORK *w ) ;
static int shakunetsu_ck( PLAYER_WORK *w ) ;
static int hadou_ck( PLAYER_WORK *w ) ;
static int sp15_ck( PLAYER_WORK *w ) ;
static int tatsu_ck( PLAYER_WORK *w ) ;
static int chouhatsu_ck( PLAYER_WORK *w ) ;
static void pl15_shouryu( PLAYER_WORK *w ) ;
static void pl15_shouryu0( PLAYER_WORK *w ) ;
static void pl15_shouryu1( PLAYER_WORK *w ) ;
static void pl15_shouryu2( PLAYER_WORK *w ) ;
static void pl15_shouryu3( PLAYER_WORK *w ) ;
static void pl15_hadou( PLAYER_WORK *w ) ;
static void pl15_hadou0( PLAYER_WORK *w ) ;
static void pl15_hadou1( PLAYER_WORK *w ) ;
static void pl15_tatsu( PLAYER_WORK *w ) ;
static void pl15_tatsu0( PLAYER_WORK *w ) ;
static void pl15_tatsu1( PLAYER_WORK *w ) ;
static void pl15_tatsu2( PLAYER_WORK *w ) ;
static void pl15_tatsu3( PLAYER_WORK *w ) ;
static void pl15_jtatsu( PLAYER_WORK *w ) ;
static void pl15_jtatsu0( PLAYER_WORK *w ) ;
static void pl15_jtatsu1( PLAYER_WORK *w ) ;
static void pl15_jtatsu2( PLAYER_WORK *w ) ;
static void pl15_jtatsu3( PLAYER_WORK *w ) ;
static void pl15_jtatsu_land( PLAYER_WORK *w ) ;
static void pl15_shinkuu_hadou( PLAYER_WORK *w ) ;
static void pl15_shinkuu_hadou0( PLAYER_WORK *w ) ;
static void pl15_shinkuu_hadou1( PLAYER_WORK *w ) ;
static void pl15_shinkuu_hadou2( PLAYER_WORK *w ) ;
static void pl15_shinkuu_hadou3( PLAYER_WORK *w ) ;
static void pl15_shinkuu_tatsu( PLAYER_WORK *w ) ;
static void pl15_shinkuu_tatsu0( PLAYER_WORK *w ) ;
static void pl15_shinkuu_tatsu1( PLAYER_WORK *w ) ;
static void pl15_shinkuu_tatsu2( PLAYER_WORK *w ) ;
static void pl15_shinkuu_tatsu3( PLAYER_WORK *w ) ;
static void pl15_shinkuu_tatsu4( PLAYER_WORK *w ) ;
static void pl15_shinkuu_tatsu5( PLAYER_WORK *w ) ;
static void pl15_chouhatsu( PLAYER_WORK *w ) ;
static void pl15_chouhatsu0( PLAYER_WORK *w ) ;
static void pl15_chouhatsu1( PLAYER_WORK *w ) ;
static void pl15_shungoku( PLAYER_WORK *w ) ;
static void pl15_shungoku0( PLAYER_WORK *w ) ;
static void pl15_shungoku1( PLAYER_WORK *w ) ;
static void pl15_shungoku2( PLAYER_WORK *w ) ;
static void pl15_shungoku3( PLAYER_WORK *w ) ;
static void pl15_shungoku_catch( PLAYER_WORK *w ) ;
static void pl15_shungoku_miss( PLAYER_WORK *w ) ;
static void pl15_shungoku4( PLAYER_WORK *w ) ;
static void pl15_shungoku5( PLAYER_WORK *w ) ;
static void pl15_shungoku7( PLAYER_WORK *w ) ;
static void pl15_ex( PLAYER_WORK *w ) ;
static void pl15_ex0( PLAYER_WORK *w ) ;
static void pl15_shin_shouryu( PLAYER_WORK *w ) ;
static void pl15_shin_shouryu0( PLAYER_WORK *w ) ;
static void pl15_shin_shouryu1( PLAYER_WORK *w ) ;
static void pl15_shin_shouryu2( PLAYER_WORK *w ) ;
static void pl15_shin_shouryu3( PLAYER_WORK *w ) ;
static void pl15_shin_shouryu4( PLAYER_WORK *w ) ;
static void pl15_shin_shouryu6( PLAYER_WORK *w ) ;
static void pl15_shin_shouryu7( PLAYER_WORK *w ) ;
static void pl15_gou_shouryu( PLAYER_WORK *w ) ;
static void pl15_gou_shouryu0( PLAYER_WORK *w ) ;
static void pl15_gou_shouryu1( PLAYER_WORK *w ) ;
static void pl15_gou_shouryu2( PLAYER_WORK *w ) ;
static void pl15_gou_shouryu3( PLAYER_WORK *w ) ;
static void pl15_gou_shouryu4( PLAYER_WORK *w ) ;
static void pl15_gou_shouryu5( PLAYER_WORK *w ) ;
static void pl15_ashura( PLAYER_WORK *w ) ;
static void pl15_ashura0( PLAYER_WORK *w ) ;
static void pl15_ashura1( PLAYER_WORK *w ) ;
static void pl15_ashura2( PLAYER_WORK *w ) ;
static void pl15_ashura3( PLAYER_WORK *w ) ;
static void pl15_sp13( PLAYER_WORK *w ) ;
static void pl15_sp13_0( PLAYER_WORK *w ) ;
static void pl15_sa14( PLAYER_WORK *w ) ;
static void pl15_sa14_0( PLAYER_WORK *w ) ;
static void pl15_sa14_1( PLAYER_WORK *w ) ;
static void pl15_sa14_2( PLAYER_WORK *w ) ;
static void pl15_sa14_3( PLAYER_WORK *w ) ;
static void pl15_sp15( PLAYER_WORK *w ) ;
static void pl15_sp15_0( PLAYER_WORK *w ) ;
static void pl15_sp15_1( PLAYER_WORK *w ) ;
static void pl15_sp15_2( PLAYER_WORK *w ) ;
static void pl15_sp15_3( PLAYER_WORK *w ) ;
static void pl15_sp15_4( PLAYER_WORK *w ) ;
static void pl15_sp15_land( PLAYER_WORK *w ) ;
static void pl15_catch0( PLAYER_WORK *w ) ;
static void pl15_catch1( PLAYER_WORK *w ) ;
static void pl15_catch2( PLAYER_WORK *w ) ;



void pl15_ef_set( PLAYER_WORK *w )
{
	shl15_ef_init( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl15_t3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl15_t3_0,
		pl15_t3_1,
		pl15_t3_2,
		pl15_t3_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl15_t3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl15_t3_1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by win_no, with a word half the time */
static void pl15_t3_2( PLAYER_WORK *w )
{
	static Uint8 tbl[] = { 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3 } ;

	w->routine_3 ++ ;
	switch( random() & 1 ){
	case 0 :
		pl_sound_set( w, 19 ) ;
		break ;
	}
	pl_char_set( w, 0, tbl[w->win_no] + 44 ) ;
}

static void pl15_t3_end( PLAYER_WORK *w )
{
	pl_act_end( w ) ;
}

/****************************************************************/
/*			The entrance										*/
/****************************************************************/
void pl15_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl15_appear_0,
		pl15_appear_1,
		pl15_appear_2,
		pl15_appear_3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl15_appear_0( PLAYER_WORK *w )
{
	if( w->pl_index == Sys->winner ){
		pl_nml_set( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	pl_char_set( w, 0, 36 ) ;
}

/* one of three words, waited out */
static void pl15_appear_1( PLAYER_WORK *w )
{
	if( Sys->move_stop ) return ;
	w->routine_3 ++ ;
	switch( random() % 3 ){
	case 0 :
		w->timer0 = pl_voice_set( w, 0 ) ;
		break ;
	case 1 :
		w->timer0 = pl_voice_set( w, 1 ) ;
		break ;
	case 2 :
		w->timer0 = pl_voice_set( w, 2 ) ;
		break ;
	}
	pl_char_move( w ) ;
}

static void pl15_appear_2( PLAYER_WORK *w )
{
	if( -- w->timer0 == 0 ) w->routine_3 ++ ;
	if( w->cg_type == 0 ) pl_char_move( w ) ;
}

static void pl15_appear_3( PLAYER_WORK *w )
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

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl15_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl15_atck_p0,
		pl_atck_wait,
		pl15_atck_p2,
#ifdef CVS2_REV2
		pl15_atck_p3,
#endif
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl15_atck_k0,
		pl_atck_wait,
		pl15_atck_k2,
		pl_sp_end,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl15_atck_cp0,
		pl_atck_wait,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl15_atck_ck0,
		pl_atck_wait,
	} ;
	static void ( *j_tbl[] )( PLAYER_WORK *w ) = {
		pl15_atck_j0,
		pl15_atck_j1,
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

/* the punches, near or far; forward and the middle punch, a step in */
static void pl15_atck_p0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_dist < 32 ) no = 0 ;
		else no = 1 ;
		break ;
	case 1 :
		if( w->atck_sw & KEY_FORWARD ){
			w->routine_3 = 2 ;
			w->rate_x = 0x20000 ;
			w->rate_gx = 0 ;
			pl_spd_dir_set( w ) ;
			no = 30 ;
		}
		else if( w->em_dist < 48 ){
#ifdef CVS2_REV2
			w->routine_3 = 3 ;
#endif
			no = 2 ;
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

static void pl15_atck_p2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		if( w->cg_prm != 0 ) pl_move_x( w ) ;
		pl_char_move( w ) ;
	}
}

#ifdef CVS2_REV2
/* the near middle punch on the Dreamcast: the heavy punch once it hits */
static void pl15_atck_p3( PLAYER_WORK *w )
{
	Uint16 sw ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else if( !w->cpu_flag && w->att_hit_ok ){
		if( w->chain_sw ){
			sw = w->chain_sw ;
			w->chain_sw = 0 ;
		}
		else sw = w->pl_sw.on ;
		if( sw & KEY_HP && !( w->pl_sw.now & KEY_LEVER ) ){
			w->routine_3 = 1 ;
			w->att_hit_ok = 0 ;
			pl_char_set( w, 3, 35 ) ;
		}
	}
}
#endif

/* the kicks, near or far; forward and the middle kick, a hop */
static void pl15_atck_k0( PLAYER_WORK *w )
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
			w->rate_x = 0x36000 ;
			w->rate_y = 0x40000 ;
			w->rate_gx = 0 ;
			w->rate_gy = -0x6000 ;
			ef_hop_set( w ) ;
			pl_spd_dir_set( w ) ;
			no = 31 ;
		}
		else if( w->em_dist < 50 ) no = 8 ;
		else no = 9 ;
		break ;
	case 2 :
		if( w->em_dist < 52 ) no = 10 ;
		else no = 11 ;
		break ;
	}
	pl_atck_set( w, no ) ;
}

/* the hop, to its landing */
static void pl15_atck_k2( PLAYER_WORK *w )
{
	if( w->cg_type != 1 ){
		w->jump_flag = 1 ;
		pl_jump_move( w ) ;
		if( pl_land_ck( w ) == 1 ){
			w->routine_3 ++ ;
			pl_floor_set( w ) ;
			w->jump_flag = 0 ;
			w->atck_flag = 0 ;
			pl_char_set( w, 3, 32 ) ;
		}
		else pl_char_move( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl15_atck_cp0( PLAYER_WORK *w )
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

static void pl15_atck_ck0( PLAYER_WORK *w )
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

/* the kick down from a jump forward, set by pl15_jatck */
static void pl15_atck_j0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_y = -0x4c000 ;
	w->rate_x = 0x40000 ;
	w->rate_gx = 0 ;
	w->rate_gy = 0 ;
	pl_spd_dir_set( w ) ;
	pl15_atck_j1( w ) ;
}

static void pl15_atck_j1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ) pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		pl_land_set( w ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
}

/****************************************************************/
/*			The attacks in the air								*/
/****************************************************************/
void pl15_jatck( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	if( w->atck_level == 1 && w->atck_pk && w->dir == 1 && w->atck_sw & KEY_DOWN && w->ground_y + 80 < w->xyz.y.w.h ){
		w->atck_type = 2 ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 5 ;
		w->routine_3 = 0 ;
		pl_char_set( w, 3, 33 ) ;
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
void pl15_com_ck( PLAYER_WORK *w )
{
	if( shungoku_ck( w ) ) return ;
	if( sa14_ck( w ) ) return ;
	if( gou_shouryu_ck( w ) ) return ;
	if( shinkuu_hadou_ck( w ) ) return ;
	if( ashura_ck( w ) ) return ;
	if( ashura_k_ck( w ) ) return ;
	if( ashura_b_ck( w ) ) return ;
	if( ashura_bk_ck( w ) ) return ;
	if( shouryu_ck( w ) ) return ;
	if( shakunetsu_ck( w ) ) return ;
	if( hadou_ck( w ) ) return ;
	if( sp15_ck( w ) ) return ;
	if( tatsu_ck( w ) ) return ;
	if( chouhatsu_ck( w ) ) return ;
	if( pl15_ex_ck( w ) ) return ;
}

int pl15_ex_ck( PLAYER_WORK *w )
{
	if( w->gc_attack_ok == 1 && com_6mpmk( w ) == 1 && pl_ex_ok_ck( w ) == 1 ){
		w->pl_sp_kind = 8 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 1 ;
		pl_ex_set( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* Shun Goku Satsu, level 3 only */
static int shungoku_ck( PLAYER_WORK *w )
{
	if( com_shungoku( w, &w->com_w[7] ) == 1 && pl_gauge3_ck( w ) == 1 && pl_shungoku_ok_ck( w ) == 1 ){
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

/* Messatsu Gou Shoryu */
static int gou_shouryu_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[11] ;

	if( com_236236p2( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 11 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Shinkuu Hadouken, here by 6321463214 and a punch */
static int shinkuu_hadou_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( com_6321463214p2( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && !w->shot_out_cnt && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the same by a kick, level 3 only */
static int sa14_ck( PLAYER_WORK *w )
{
	if( com_6321463214k2( w, &w->com_w[14] ) == 1 && pl_gauge3_ck( w ) == 1 && !w->shot_out_cnt && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 14 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa3_start( w ) ;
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

/* Ashura Senkuu forward, by the punches */
static int ashura_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[12] ;

	if( com_623p( w, cw ) != 1 || com_pp2( w ) != 1 ) return 0 ;
	if( pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 12 ;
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

/* Ashura Senkuu forward, by the kicks */
static int ashura_k_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[16] ;

	if( com_623k( w, cw ) != 1 || com_kk2( w ) != 1 ) return 0 ;
	if( pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 12 ;
		w->rl_flag = w->rl_waza ;
		w->dir = w->rl_flag ;
		w->atck_flag = 0 ;
		pl_sp_start_k( w, cw ) ;
		w->atck_pk = 1 ;
		w->atck_level = 0 ;
		return 1 ;
	}
	return 0 ;
}

/* Ashura Senkuu back, by the punches */
static int ashura_b_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[17] ;

	if( com_421p( w, cw ) != 1 || com_pp2( w ) != 1 ) return 0 ;
	if( pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 12 ;
		w->rl_flag = w->rl_waza ;
		w->dir = w->rl_flag ^ 1 ;
		w->atck_flag = 0 ;
		pl_sp_start_p( w, cw ) ;
		w->atck_pk = 0 ;
		w->atck_level = 0 ;
		return 1 ;
	}
	return 0 ;
}

/* Ashura Senkuu back, by the kicks */
static int ashura_bk_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[18] ;

	if( com_421k( w, cw ) != 1 || com_kk2( w ) != 1 ) return 0 ;
	if( pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 12 ;
		w->rl_flag = w->rl_waza ;
		w->dir = w->rl_flag ^ 1 ;
		w->atck_flag = 0 ;
		pl_sp_start_k( w, cw ) ;
		w->atck_pk = 1 ;
		w->atck_level = 0 ;
		return 1 ;
	}
	return 0 ;
}

/* Shakunetsu Hadouken */
static int shakunetsu_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[9] ;

	if( com_41236p( w, cw ) == 1 && !w->shot_out_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 9 ;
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

/* special move 15 by 63214 and a kick, in the air only */
static int sp15_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[15] ;

	if( com_63214k( w, cw ) == 1 && w->jump_flag == 1 && pl_jsp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 15 ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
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

/* the taunt */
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

/****************************************************************/
/*			Whether the special move can be cancelled			*/
/****************************************************************/
int pl15_cancel_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 12 :
	case 16 :
	case 17 :
	case 18 :
		w->dir = w->rl_flag ^ w->em_dir ;
		if( w->atck_level == 0 ) w->atck_pk = 1 ;
		else w->atck_pk = 0 ;
		w->atck_flag = 0 ;
		return 1 ;
		break ;
	case 6 :
		w->atck_flag = 0 ;
	case 0 :
	case 2 :
		return 1 ;
		break ;
	case 3 :
		if( random() & 1 ) w->pl_sp_kind = 15 ;
		return 1 ;
		break ;
	case 1 :
	case 9 :
		if( !w->shot_out_cnt ) return 1 ;
		break ;
	case 4 :
		if( !w->shot_out_cnt ) return pl_gauge_cancel_ck( w ) ;
		else break ;
	case 14 :
		if( !w->shot_out_cnt ) return pl_gauge3_cancel_ck( w ) ;
		break ;
	case 7 :
		w->atck_flag = 0 ;
		return pl_gauge3_cancel_ck( w ) ;
		break ;
	case 11 :
		return pl_gauge_cancel_ck( w ) ;
		break ;
	case 5 :
	case 8 :
	case 10 :
	case 13 :
	case 15 :
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl15_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl15_shouryu,
		pl15_hadou,
		pl15_tatsu,
		pl15_jtatsu,
		pl15_shinkuu_hadou,
		pl15_shinkuu_tatsu,
		pl15_chouhatsu,
		pl15_shungoku,
		pl15_ex,
		pl15_hadou,
		pl15_shin_shouryu,
		pl15_gou_shouryu,
		pl15_ashura,
		pl15_sp13,
		pl15_sa14,
		pl15_sp15,
		pl15_ashura,
		pl15_ashura,
		pl15_ashura,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Shoryuken											*/
/*==============================================================*/
static void pl15_shouryu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl15_shouryu0,
		pl15_shouryu1,
		pl15_shouryu2,
		pl15_shouryu3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl15_shouryu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x40000 ;
		w->rate_y = 0x50000 ;
		break ;
	case 1 :
		w->rate_x = 0x60000 ;
		w->rate_y = 0x70000 ;
		break ;
	case 2 :
		w->rate_x = 0x80000 ;
		w->rate_y = 0x90000 ;
		break ;
	}
	w->rate_gx = -0x8000 ;
	w->rate_gy = -0x6000 ;
	pl_spd_dir_set( w ) ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level ) ;
}

static void pl15_shouryu1( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_se_set( w ) ;
		ef_hop_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl15_shouryu2( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( !w->rate_x ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl15_shouryu3( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->atck_flag = 0 ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 3 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Hadouken and Shakunetsu Hadouken					*/
/*==============================================================*/
static void pl15_hadou( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl15_hadou0,
		pl15_hadou1,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl15_hadou0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	if( w->pl_sp_kind == 1 ) no = 6 ;
	else no = 9 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + no ) ;
}

static void pl15_hadou1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( w->pl_sp_kind == 1 ) shl15_hadou_set( w, 0 ) ;
		else shl15_hadou_set( w, 1 ) ;
		w->shot_out_cnt ++ ;
	}
}

/*==============================================================*/
/*			Tatsumaki Senpuukyaku								*/
/*==============================================================*/
static void pl15_tatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl15_tatsu0,
		pl15_tatsu1,
		pl15_tatsu2,
		pl15_tatsu3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl15_tatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->low_atck_flag = 1 ;
	w->jump_flag = 1 ;
	w->rate_y = 0x40000 ;
	w->rate_gy = -0x6000 ;
	w->rate_gx = 0 ;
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
	pl_char_set( w, 2, 12 ) ;
}

/* the rise, to its top */
static void pl15_tatsu1( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( w->rate_y <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 13 ) ;
	}
	else pl_char_move( w ) ;
}

/* the turns, timer0 more of them */
static void pl15_tatsu2( PLAYER_WORK *w )
{
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		if( -- w->timer0 < 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, 16 ) ;
			return ;
		}
	}
	pl_move_x( w ) ;
	pl_char_move( w ) ;
}

static void pl15_tatsu3( PLAYER_WORK *w )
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
static void pl15_jtatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl15_jtatsu0,
		pl15_jtatsu1,
		pl15_jtatsu2,
		pl15_jtatsu3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl15_jtatsu0( PLAYER_WORK *w )
{
	Sint32 spd, acc ;	/* the speed it adds, and its change */

	spd = acc = 0 ;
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
	w->rate_gx = acc ;
	pl_atck_gauge_add( w, 4 ) ;
	w->timer0 = 2 ;
	pl_char_set( w, 2, w->atck_level + 17 ) ;
}

static void pl15_jtatsu1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ) pl15_jtatsu_land( w ) ;
	else if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		if( -- w->timer0 == 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, 16 ) ;
		}
	}
}

static void pl15_jtatsu2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ) pl15_jtatsu_land( w ) ;
	else if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->rate_gy = -0x5000 ;
		pl_char_set( w, 0, 51 ) ;
	}
}

static void pl15_jtatsu3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ) pl15_jtatsu_land( w ) ;
}

static void pl15_jtatsu_land( PLAYER_WORK *w )
{
	w->routine_3 = 4 ;
	pl_floor_set( w ) ;
	pl_land_se_set( w ) ;
	pl_land_ef_set( w, 0, 0 ) ;
	w->jump_flag = 0 ;
	w->atck_flag = 0 ;
	pl_char_set( w, 2, 20 ) ;
}

/*==============================================================*/
/*			Shinkuu Hadouken									*/
/*==============================================================*/
static void pl15_shinkuu_hadou( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl15_shinkuu_hadou0,
		pl15_shinkuu_hadou1,
		pl15_shinkuu_hadou2,
		pl15_shinkuu_hadou3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl15_shinkuu_hadou0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 29 ) ;
}

static void pl15_shinkuu_hadou1( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 10, 71 ) ;
	}
	pl_char_move( w ) ;
}

static void pl15_shinkuu_hadou2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_shot_set( w ) ;
	}
}

static void pl15_shinkuu_hadou3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else if( w->cg_end_flag == 0 && w->cg_type != 0 ){
		w->cg_type = 0 ;
		shl15_hadou_set( w, w->atck_level + 2 ) ;
		w->shot_out_cnt ++ ;
	}
}

/*==============================================================*/
/*			Shinkuu Tatsumaki Senpuukyaku, which no command starts	*/
/*==============================================================*/
static void pl15_shinkuu_tatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl15_shinkuu_tatsu0,
		pl15_shinkuu_tatsu1,
		pl15_shinkuu_tatsu2,
		pl15_shinkuu_tatsu3,
		pl15_shinkuu_tatsu4,
		pl15_shinkuu_tatsu5,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl15_shinkuu_tatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0 ;
	w->rate_gx = 0 ;
	w->rate_y = 0x40000 ;
	w->rate_gy = -0x6000 ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 21 ) ;
}

static void pl15_shinkuu_tatsu1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 38, 29 ) ;
	}
	pl_char_move( w ) ;
}

static void pl15_shinkuu_tatsu2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

/* the rise, to its top */
static void pl15_shinkuu_tatsu3( PLAYER_WORK *w )
{
	if( w->cg_type == 0 ){
		if( !w->jump_flag ) ef_hop_set( w ) ;
		w->jump_flag = 1 ;
		pl_move_y( w ) ;
		if( w->rate_y < 0 ){
			w->routine_3 ++ ;
			w->timer = w->atck_level * 2 + 1 ;
			pl_char_set( w, 2, w->atck_level + 22 ) ;
		}
	}
	pl_char_move( w ) ;
}

/* timer more turns at the top, rising a little */
static void pl15_shinkuu_tatsu4( PLAYER_WORK *w )
{
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		if( -- w->timer == 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, w->atck_level + 25 ) ;
			return ;
		}
	}
	w->xyz.y.l += 0x2000 ;
	pl_char_move( w ) ;
}

static void pl15_shinkuu_tatsu5( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		pl_floor_set( w ) ;
		w->routine_3 ++ ;
		pl_char_set( w, 2, 28 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl15_chouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl15_chouhatsu0,
		pl15_chouhatsu1,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl15_chouhatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->stand_flag = 0 ;
	w->atck_flag = 0 ;
	pl_chouhatsu_set( w ) ;
	pl_char_set( w, 2, 30 ) ;
}

static void pl15_chouhatsu1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		if( w->cg_type != 0 ){
			w->cg_type = 0 ;
			quake_set( 0 ) ;
		}
		pl_char_move( w ) ;
	}
}

/*==============================================================*/
/*			Shun Goku Satsu										*/
/*==============================================================*/
static void pl15_shungoku( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl15_shungoku0,
		pl15_shungoku1,
		pl15_shungoku2,
		pl15_shungoku3,
		pl15_shungoku4,
		pl15_shungoku5,
		pl_sp_end,
		pl15_shungoku7,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl15_shungoku0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->dir = w->rl_flag ;
	w->atck_flag = 0 ;
	w->atck_level = 2 ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 43 ) ;
}

static void pl15_shungoku1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -13, 101 ) ;
		w->rate_x = 0x48000 ;
		w->rate_gx = 0 ;
		pl_spd_dir_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl15_shungoku2( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
		w->timer1 = 48 ;
		w->timer = 4 ;
		w->yoke_ng_flag = 1 ;
	}
	pl_char_move( w ) ;
}

/* the glide: a grab, or a miss when the time runs out or at the screen's edge */
static void pl15_shungoku3( PLAYER_WORK *w )
{
	if( -- w->timer1 == 0 ) pl15_shungoku_miss( w ) ;
	else if( w->timer == 0 ){
		pl_move_x( w ) ;
		if( ( w->dir == 0 && w->kabe_flag == 1 ) || ( w->dir == 1 && w->kabe_flag == 2 ) ) pl15_shungoku_miss( w ) ;
		else if( pl_catch_ck( w, 83 ) == 1 ) pl15_shungoku_catch( w ) ;
		else pl_char_move( w ) ;
	}
	else w->timer -- ;
}

static void pl15_shungoku_catch( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer1 = 16 ;
	pl_char_set( w, 2, 44 ) ;
	pl_catch_em_set( w ) ;
	pl_catch_voice_set( w ) ;
}

static void pl15_shungoku_miss( PLAYER_WORK *w )
{
	w->routine_3 = 7 ;
	w->timer = 8 ;
	pl_land_se_set( w ) ;
	pl_char_set( w, 0, 0 ) ;
}

/* the screen goes dark */
static void pl15_shungoku4( PLAYER_WORK *w )
{
	if( -- w->timer1 == 0 ){
		w->routine_3 ++ ;
		w->timer1 = 60 ;
		pl_disp_off( ) ;
		pl_char_move( w ) ;
	}
}

/* the hits in the dark, then the last one */
static void pl15_shungoku5( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	Sint16 x ;

	if( -- w->timer1 == 0 ){
		w->routine_3 ++ ;
		pl_char_move( w ) ;
		em->down_flag = 1 ;
		x = -( random() & 31 ) - 48 ;
		ef_at_set( w, x, +32 + ( random() & 31 ) ) ;	/* +32 in a register of its own */
		pl_catch_last_set( w, 83 ) ;
		pl_disp_on( em ) ;
		if( em->vitality < 0 ){
			w->routine_0 = PL_FIGHT ;
			w->routine_1 = 4 ;
			w->routine_2 = 2 ;
			w->routine_3 = 3 ;
			pl_char_set( w, 2, 45 ) ;
			pl_char_move( w ) ;
			shl15_ef_set( w, 0 ) ;
		}
		else pl_sound_set( w, 17 ) ;
	}
	else {
		w->timer ++ ;
		if( !( w->timer & 3 ) ){
			x = -( random() & 31 ) - 48 ;
			ef_at_set( w, x, +32 + ( random() & 31 ) ) ;
			pl_catch_hit_set( w, ( random() & 1 ) + 86 ) ;
		}
	}
}

static void pl15_shungoku7( PLAYER_WORK *w )
{
	if( -- w->timer == 0 ) pl_nml_set( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The EX												*/
/*==============================================================*/
static void pl15_ex( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl15_ex0,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl15_ex0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 48 ) ;
}

/*==============================================================*/
/*			Shin Shoryuken, which no command starts			*/
/*==============================================================*/
static void pl15_shin_shouryu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl15_shin_shouryu0,
		pl15_shin_shouryu1,
		pl15_shin_shouryu2,
		pl15_shin_shouryu3,
		pl15_shin_shouryu4,
		pl_sp_end,
		pl15_shin_shouryu6,
		pl15_shin_shouryu7,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl15_shin_shouryu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_level = 2 ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 32 ) ;
}

static void pl15_shin_shouryu1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 27, 56 ) ;
	}
}

static void pl15_shin_shouryu2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		w->att_hit_ok = 0 ;
		w->rate_x = -0x80000 ;
		w->rate_gx = 0x8000 ;
		w->rate_y = 0xa0000 ;
		w->rate_gy = -0x6000 ;
		pl_spd_dir_set( w ) ;
		pl_sa_atck_set( w ) ;
		w->muteki_flag = 10 ;
	}
}

/* on a hit (att_hit_ok) the rise, else a leap off */
static void pl15_shin_shouryu3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		if( !w->att_hit_ok ){
			w->routine_3 = 6 ;
			w->jump_flag = 1 ;
			pl_char_set( w, 2, 34 ) ;
		}
	}
	else if( w->cg_prm ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
	}
}

static void pl15_shin_shouryu4( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( w->rate_x <= 0 ){
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
	}
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_char_set( w, 2, 33 ) ;
	}
	pl_char_move( w ) ;
}

static void pl15_shin_shouryu6( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( !w->rate_x ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl15_shin_shouryu7( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->atck_flag = 0 ;
		pl_char_set( w, 2, 35 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Messatsu Gou Shoryu									*/
/*==============================================================*/
static void pl15_gou_shouryu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl15_gou_shouryu0,
		pl15_gou_shouryu1,
		pl15_gou_shouryu2,
		pl15_gou_shouryu3,
		pl15_gou_shouryu4,
		pl15_gou_shouryu5,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl15_gou_shouryu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->dir = 1 ;
	w->rate_x = 0x80000 ;
	w->rate_gx = -0x8000 ;
	pl_spd_dir_set( w ) ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 36 ) ;
}

static void pl15_gou_shouryu1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -15, 54 ) ;
	}
	pl_char_move( w ) ;
}

/* the dashes by cg_type 2, then the rise by its sign */
static void pl15_gou_shouryu2( PLAYER_WORK *w )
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
		w->sjump_flag = 1 ;
		pl_jump_se_set( w ) ;
		w->sjump_flag = 0 ;
		ef_hop_set( w ) ;
		return ;
	}
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		w->rate_x = 0x80000 ;
		w->rate_gx = -0x8000 ;
		pl_spd_dir_set( w ) ;
		pl_jump_se_set( w ) ;
		ef_hop_set( w ) ;
	}
	if( w->cg_type == 0 ){
		if( w->sa_stop_flag ){
			w->sa_stop_flag = 0 ;
			pl_sa_atck_set( w ) ;
		}
		pl_move_x( w ) ;
		if( !w->rate_x ){
			w->rate_x = 0 ;
			w->rate_gx = 0 ;
		}
	}
}

static void pl15_gou_shouryu3( PLAYER_WORK *w )
{
	if( !w->rate_x ){
		w->routine_3 ++ ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
	}
	else if( w->cg_type == 0 ){
		if( w->jump_flag == 0 ){
			w->jump_flag = 1 ;
			ef_hop_set( w ) ;
		}
		pl_move_y( w ) ;
	}
	pl_move_x( w ) ;
	pl_char_move( w ) ;
}

static void pl15_gou_shouryu4( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	if( w->rate_y < 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl15_gou_shouryu5( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->atck_flag = 0 ;
		pl_char_set( w, 2, w->atck_level + 39 ) ;
	}
	else if( !w->cg_type ) pl_char_move( w ) ;
}

/*==============================================================*/
/*			Ashura Senkuu										*/
/*==============================================================*/
static void pl15_ashura( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl15_ashura0,
		pl15_ashura1,
		pl15_ashura2,
		pl15_ashura3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl15_ashura0( PLAYER_WORK *w )
{
	PL15_LOCAL *lw = PL15_LW( w ) ;

	w->routine_3 ++ ;
	lw->ashura_flag = 1 ;
	w->orig_cancel_ng = 1 ;
	w->atck_flag = 0 ;
	w->rate_gx = -0x3000 ;
	if( w->atck_pk == 0 ) w->rate_x = 0xb8000 ;
	else w->rate_x = 0x80000 ;
	pl_groove_ef_set( w, 3 ) ;
	pl_char_set( w, 2, 42 ) ;
}

static void pl15_ashura1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl15_ashura2( w ) ;
	}
	else {
		w->xyz.x.w.h += w->cg_type ;
		pl_char_move( w ) ;
	}
}

/* the glide, dir's way, until it slows or reaches the screen's edge */
static void pl15_ashura2( PLAYER_WORK *w )
{
	Sint32 spd ;

	if( !w->dir ) w->xyz.x.l -= w->rate_x ;
	else w->xyz.x.l += w->rate_x ;
	w->rate_x += w->rate_gx ;
	w->rl_flag = w->rl_waza ;
	if( ( w->dir == 0 && w->kabe_flag == 1 ) || ( w->dir == 1 && w->kabe_flag == 2 ) ){
		w->push_prio_flag = 1 ;
		w->routine_3 ++ ;
		w->timer = 10 ;
		pl_land_se_set( w ) ;
		pl_char_set( w, 0, 0 ) ;
	}
	else {
		if( !w->atck_pk ) spd = 0x30000 ;
		else spd = 0x24000 ;
		if( w->rate_x <= spd ){
			w->routine_3 ++ ;
			w->timer = 10 ;
			pl_land_se_set( w ) ;
			pl_char_set( w, 0, 0 ) ;
		}
		else pl_char_move( w ) ;
	}
}

static void pl15_ashura3( PLAYER_WORK *w )
{
	if( -- w->timer == 0 ){
		w->rl_flag = w->rl_waza ;
		pl_nml_set( w ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Special move 13: a pose								*/
/*==============================================================*/
static void pl15_sp13( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl15_sp13_0,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl15_sp13_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->stand_flag = 0 ;
	w->atck_flag = 0 ;
	pl_char_set( w, 2, 31 ) ;
}

/*==============================================================*/
/*			The super combo by 6321463214 and a kick			*/
/*==============================================================*/
static void pl15_sa14( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl15_sa14_0,
		pl15_sa14_1,
		pl15_sa14_2,
		pl15_sa14_3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl15_sa14_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_level = 2 ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 49 ) ;
}

static void pl15_sa14_1( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 10, 71 ) ;
	}
	pl_char_move( w ) ;
}

static void pl15_sa14_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_shot_set( w ) ;
		w->yoke_ng_flag = 1 ;
	}
}

static void pl15_sa14_3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else if( w->cg_end_flag == 0 && w->cg_type != 0 ){
		w->cg_type = 0 ;
		shl15_hadou_set( w, 5 ) ;
		w->shot_out_cnt ++ ;
	}
}

/*==============================================================*/
/*			Special move 15: a flat Tatsumaki in the air		*/
/*==============================================================*/
static void pl15_sp15( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl15_sp15_0,
		pl15_sp15_1,
		pl15_sp15_2,
		pl15_sp15_3,
		pl15_sp15_4,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl15_sp15_0( PLAYER_WORK *w )
{
	Sint32 spd ;

	w->routine_3 ++ ;
	w->low_atck_flag = 1 ;
	switch( w->atck_level ){
	case 0 :
		w->timer0 = 0 ;
		spd = 0x50000 ;
		break ;
	case 1 :
		w->timer0 = 2 ;
		spd = 0x50000 ;
		break ;
	case 2 :
		w->timer0 = 3 ;
		spd = 0x50000 ;
		break ;
	}
	if( !w->rate_x ){
		if( w->rl_flag == 0 ) spd = -spd ;
	}
	else if( w->rate_x < 0 ) spd = -spd ;
	w->rate_x = spd ;
	w->rate_gx = 0 ;
	w->rate_y = spd = 0 ;
	w->rate_gy = spd ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 17 ) ;
}

static void pl15_sp15_1( PLAYER_WORK *w )
{
	pl_move_x( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		if( -- w->timer0 <= 0 ) w->routine_3 ++ ;
	}
}

static void pl15_sp15_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move_x( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->rate_gy = -0x6000 ;
	}
}

static void pl15_sp15_3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ) pl15_sp15_land( w ) ;
}

static void pl15_sp15_4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_crouch_set( w ) ;
}

static void pl15_sp15_land( PLAYER_WORK *w )
{
	w->routine_3 = 4 ;
	pl_floor_set( w ) ;
	pl_land_se_set( w ) ;
	pl_land_ef_set( w, 0, 0 ) ;
	w->jump_flag = 0 ;
	w->atck_flag = 0 ;
	pl_char_set( w, 2, 20 ) ;
}

/****************************************************************/
/*			The throws											*/
/****************************************************************/
void pl15_catch( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl15_catch0,
		pl15_catch1,
		pl15_catch2,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

/* by catch_pk: 0 the punch's, else the kick's */
static void pl15_catch0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( !w->catch_pk ){
		w->rl_flag ^= 1 ;
		pl_char_set( w, 2, 46 ) ;
	}
	else {
		w->rl_flag ^= 1 ;
		pl_char_set( w, 2, 47 ) ;
	}
}

static void pl15_catch1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( !w->catch_pk ) pl_catch_set( w, 62 ) ;
		else pl_catch_set( w, 63 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl15_catch2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->rl_flag ^= 1 ;
		pl_nml_set( w ) ;
	}
	else pl_char_move( w ) ;
}
