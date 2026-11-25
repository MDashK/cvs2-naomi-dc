/* Shin Gouki (character 45): his win poses, entrance, normal attacks, special moves, super combos and
   throws, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl45_def.h"

static void pl45_t3_0( PLAYER_WORK *w ) ;
static void pl45_t3_1( PLAYER_WORK *w ) ;
static void pl45_t3_2( PLAYER_WORK *w ) ;
static void pl45_t3_3( PLAYER_WORK *w ) ;
static void pl45_t3_4( PLAYER_WORK *w ) ;
static void pl45_t3_end( PLAYER_WORK *w ) ;
static void pl45_appear_0( PLAYER_WORK *w ) ;
static void pl45_appear_1( PLAYER_WORK *w ) ;
static void pl45_atck_p0( PLAYER_WORK *w ) ;
static void pl45_atck_p2( PLAYER_WORK *w ) ;
#ifdef CVS2_REV2
static void pl45_atck_p3( PLAYER_WORK *w ) ;
#endif
static void pl45_atck_k0( PLAYER_WORK *w ) ;
static void pl45_atck_cp0( PLAYER_WORK *w ) ;
static void pl45_atck_ck0( PLAYER_WORK *w ) ;
static void pl45_kuujin0( PLAYER_WORK *w ) ;
static void pl45_kuujin1( PLAYER_WORK *w ) ;
int pl45_ex_ck( PLAYER_WORK *w ) ;
static int sa_drop_ck( PLAYER_WORK *w ) ;
static int shungoku_ck( PLAYER_WORK *w ) ;
static int tenma_ck( PLAYER_WORK *w ) ;
static int gou_hadou_ck( PLAYER_WORK *w ) ;
static int gou_shouryu_ck( PLAYER_WORK *w ) ;
static int ashura_ck( PLAYER_WORK *w ) ;
static int ashura_k_ck( PLAYER_WORK *w ) ;
static int ashura_b_ck( PLAYER_WORK *w ) ;
static int ashura_bk_ck( PLAYER_WORK *w ) ;
static int shouryu_ck( PLAYER_WORK *w ) ;
static int shakunetsu_ck( PLAYER_WORK *w ) ;
static int hadou_ck( PLAYER_WORK *w ) ;
static int tatsu_ck( PLAYER_WORK *w ) ;
static int warp_ck( PLAYER_WORK *w ) ;
static int warp_k_ck( PLAYER_WORK *w ) ;
static int chouhatsu_ck( PLAYER_WORK *w ) ;
static void pl45_shouryu( PLAYER_WORK *w ) ;
static void pl45_shouryu0( PLAYER_WORK *w ) ;
static void pl45_shouryu1( PLAYER_WORK *w ) ;
static void pl45_shouryu2( PLAYER_WORK *w ) ;
static void pl45_shouryu3( PLAYER_WORK *w ) ;
static void pl45_hadou( PLAYER_WORK *w ) ;
static void pl45_hadou0( PLAYER_WORK *w ) ;
static void pl45_hadou1( PLAYER_WORK *w ) ;
static void pl45_tatsu( PLAYER_WORK *w ) ;
static void pl45_tatsu0( PLAYER_WORK *w ) ;
static void pl45_tatsu1( PLAYER_WORK *w ) ;
static void pl45_tatsu2( PLAYER_WORK *w ) ;
static void pl45_tatsu3( PLAYER_WORK *w ) ;
static void pl45_jtatsu( PLAYER_WORK *w ) ;
static void pl45_jtatsu0( PLAYER_WORK *w ) ;
static void pl45_jtatsu1( PLAYER_WORK *w ) ;
static void pl45_jtatsu2( PLAYER_WORK *w ) ;
static void pl45_jtatsu3( PLAYER_WORK *w ) ;
static void pl45_jtatsu_land( PLAYER_WORK *w ) ;
static void pl45_zankuu( PLAYER_WORK *w ) ;
static void pl45_zankuu0( PLAYER_WORK *w ) ;
static void pl45_zankuu1( PLAYER_WORK *w ) ;
static void pl45_zankuu2( PLAYER_WORK *w ) ;
static void pl45_zankuu3( PLAYER_WORK *w ) ;
static void pl45_zankuu_land( PLAYER_WORK *w ) ;
static void pl45_gou_hadou( PLAYER_WORK *w ) ;
static void pl45_gou_hadou0( PLAYER_WORK *w ) ;
static void pl45_gou_hadou1( PLAYER_WORK *w ) ;
static void pl45_gou_hadou2( PLAYER_WORK *w ) ;
static void pl45_gou_hadou3( PLAYER_WORK *w ) ;
static void pl45_ex( PLAYER_WORK *w ) ;
static void pl45_ex0( PLAYER_WORK *w ) ;
static void pl45_ex1( PLAYER_WORK *w ) ;
static void pl45_ex2( PLAYER_WORK *w ) ;
static void pl45_ex3( PLAYER_WORK *w ) ;
static void pl45_gou_shouryu( PLAYER_WORK *w ) ;
static void pl45_gou_shouryu0( PLAYER_WORK *w ) ;
static void pl45_gou_shouryu1( PLAYER_WORK *w ) ;
static void pl45_gou_shouryu2( PLAYER_WORK *w ) ;
static void pl45_gou_shouryu3( PLAYER_WORK *w ) ;
static void pl45_gou_shouryu4( PLAYER_WORK *w ) ;
static void pl45_gou_shouryu5( PLAYER_WORK *w ) ;
static void pl45_ashura( PLAYER_WORK *w ) ;
static void pl45_ashura0( PLAYER_WORK *w ) ;
static void pl45_ashura1( PLAYER_WORK *w ) ;
static void pl45_ashura2( PLAYER_WORK *w ) ;
static void pl45_tenma( PLAYER_WORK *w ) ;
static void pl45_tenma0( PLAYER_WORK *w ) ;
static void pl45_tenma1( PLAYER_WORK *w ) ;
static void pl45_tenma2( PLAYER_WORK *w ) ;
static void pl45_tenma3( PLAYER_WORK *w ) ;
static void pl45_tenma4( PLAYER_WORK *w ) ;
static void pl45_tenma_land( PLAYER_WORK *w ) ;
static void pl45_shakunetsu( PLAYER_WORK *w ) ;
static void pl45_shakunetsu0( PLAYER_WORK *w ) ;
static void pl45_shakunetsu1( PLAYER_WORK *w ) ;
static void pl45_shakunetsu2( PLAYER_WORK *w ) ;
static void pl45_shungoku( PLAYER_WORK *w ) ;
static void pl45_shungoku0( PLAYER_WORK *w ) ;
static void pl45_shungoku1( PLAYER_WORK *w ) ;
static void pl45_shungoku2( PLAYER_WORK *w ) ;
static void pl45_shungoku3( PLAYER_WORK *w ) ;
static void pl45_shungoku_catch( PLAYER_WORK *w ) ;
static void pl45_shungoku_miss( PLAYER_WORK *w ) ;
static void pl45_shungoku4( PLAYER_WORK *w ) ;
static void pl45_shungoku5( PLAYER_WORK *w ) ;
static void pl45_shungoku7( PLAYER_WORK *w ) ;
static void pl45_chouhatsu( PLAYER_WORK *w ) ;
static void pl45_chouhatsu0( PLAYER_WORK *w ) ;
static void pl45_chouhatsu1( PLAYER_WORK *w ) ;
static void pl45_warp( PLAYER_WORK *w ) ;
static void pl45_warp0( PLAYER_WORK *w ) ;
static void pl45_warp1( PLAYER_WORK *w ) ;
static void pl45_warp2( PLAYER_WORK *w ) ;
static void pl45_sa_drop( PLAYER_WORK *w ) ;
static void pl45_sa_drop0( PLAYER_WORK *w ) ;
static void pl45_sa_drop1( PLAYER_WORK *w ) ;
static void pl45_sa_drop2( PLAYER_WORK *w ) ;
static void pl45_sa_drop3( PLAYER_WORK *w ) ;
static void pl45_sa_drop4( PLAYER_WORK *w ) ;
static void pl45_sa_drop5( PLAYER_WORK *w ) ;
static void pl45_sa_drop6( PLAYER_WORK *w ) ;
static void pl45_catch0( PLAYER_WORK *w ) ;
static void pl45_catch1( PLAYER_WORK *w ) ;
static void pl45_catch2( PLAYER_WORK *w ) ;
static void pl45_nml_end( PLAYER_WORK *w ) ;


void pl45_ef_set( PLAYER_WORK *w )
{
	PL45_LOCAL *lw = PL45_LW( w ) ;

	if( w->cpu_flag ) w->cpu_level = 31 ;
	lw->ko_mute_flag = 0 ;
	shl45_ef_init( w ) ;
	shl45_ef_set( w, 0 ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl45_t3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl45_t3_0,
		pl45_t3_1,
		pl45_t3_2,
		pl45_t3_3,
		pl45_t3_4,
		pl45_t3_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl45_t3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl45_t3_1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by the way it faces */
static void pl45_t3_2( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, w->rl_flag + 44 ) ;
	w->rl_flag = 0 ;
}

static void pl45_t3_3( PLAYER_WORK *w )
{
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->timer = 60 ;
		if( random() & 1 ) pl_sound_set( w, 19 ) ;
		else pl_sound_set( w, 18 ) ;
	}
	pl_char_move( w ) ;
}

static void pl45_t3_4( PLAYER_WORK *w )
{
	if( -- w->timer == 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl45_t3_end( PLAYER_WORK *w )
{
	pl_act_end( w ) ;
	pl_char_move( w ) ;
}

/****************************************************************/
/*			The entrance										*/
/****************************************************************/
void pl45_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl45_appear_0,
		pl45_appear_1,
	} ;

	tbl[w->routine_3]( w ) ;
}

/* by pl_index, and another as the computer's boss */
static void pl45_appear_0( PLAYER_WORK *w )
{
	if( w->pl_index == Sys->winner ){
		pl_nml_set( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	if( w->cpu_flag ){
		pl_char_set( w, 0, w->pl_index + 82 ) ;
		shl45_ef_set( w, 3 ) ;
	}
	else pl_char_set( w, 0, w->pl_index + 80 ) ;
	if( w->pl_index == 0 ) w->rl_flag ^= 1 ;
}

static void pl45_appear_1( PLAYER_WORK *w )
{
	if( Sys->move_stop == 0 ){
		if( w->cg_end_flag < 0 ){
			w->routine_0 = PL_FIGHT ;
			w->routine_1 = 0 ;
			w->routine_2 = 0 ;
			w->routine_3 = 0 ;
			w->entrance_flag = 0 ;
			w->rl_flag = w->rl_waza ;
			pl_char_set( w, 0, 0 ) ;
		}
		else {
			pl_char_move( w ) ;
			if( w->cg_type ){
				w->cg_type = 0 ;
				w->rl_flag = w->rl_waza ;
			}
		}
	}
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl45_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl45_atck_p0,
		pl_atck_wait,
		pl45_atck_p2,
#ifdef CVS2_REV2
		pl45_atck_p3,
#endif
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl45_atck_k0,
		pl_atck_wait,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl45_atck_cp0,
		pl_atck_wait,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl45_atck_ck0,
		pl_atck_wait,
	} ;
	static void ( *j_tbl[] )( PLAYER_WORK *w ) = {
		pl45_kuujin0,
		pl45_kuujin1,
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

/* the punches, near or far, and forward with the medium a step */
static void pl45_atck_p0( PLAYER_WORK *w )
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

static void pl45_atck_p2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		if( w->cg_prm != 0 ) pl_move_x( w ) ;
		pl_char_move( w ) ;
	}
}

#ifdef CVS2_REV2
/* the near middle punch on the Dreamcast: the heavy punch once it hits */
static void pl45_atck_p3( PLAYER_WORK *w )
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
			pl_char_set( w, 3, 32 ) ;
		}
	}
}
#endif

/* the kicks, near or far */
static void pl45_atck_k0( PLAYER_WORK *w )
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

static void pl45_atck_cp0( PLAYER_WORK *w )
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

static void pl45_atck_ck0( PLAYER_WORK *w )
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

/* Tenma Kuujinkyaku: the kick down from a jump forward, set by pl45_jatck */
static void pl45_kuujin0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_y = -0x4c000 ;
	if( w->rl_flag ) w->rate_x = 0x40000 ;
	else w->rate_x = -0x40000 ;
	w->rate_gx = 0 ;
	w->rate_gy = 0 ;
	pl45_kuujin1( w ) ;
}

static void pl45_kuujin1( PLAYER_WORK *w )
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
void pl45_jatck( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	if( w->atck_level == 1 && w->atck_pk && w->dir == 1 && w->atck_sw & KEY_DOWN
	 && w->ground_y + 64 < w->xyz.y.w.h ){
		w->atck_type = 2 ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 5 ;
		w->routine_3 = 0 ;
		pl_char_set( w, 3, 31 ) ;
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
void pl45_com_ck( PLAYER_WORK *w )
{
	if( shungoku_ck( w ) ) return ;
	if( sa_drop_ck( w ) ) return ;
	if( tenma_ck( w ) ) return ;
	if( gou_hadou_ck( w ) ) return ;
	if( gou_shouryu_ck( w ) ) return ;
	if( ashura_ck( w ) ) return ;
	if( ashura_k_ck( w ) ) return ;
	if( ashura_b_ck( w ) ) return ;
	if( ashura_bk_ck( w ) ) return ;
	if( shouryu_ck( w ) ) return ;
	if( shakunetsu_ck( w ) ) return ;
	if( hadou_ck( w ) ) return ;
	if( tatsu_ck( w ) ) return ;
	if( warp_ck( w ) ) return ;
	if( warp_k_ck( w ) ) return ;
	if( chouhatsu_ck( w ) ) return ;
	if( pl45_ex_ck( w ) ) return ;
}

int pl45_ex_ck( PLAYER_WORK *w )
{
	if( w->gc_attack_ok == 1 && com_6mpmk( w ) == 1 && pl_ex_ok_ck( w ) == 1 ){
		w->pl_sp_kind = 6 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 1 ;
		pl_ex_set( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* the drop from above, level 3 only */
static int sa_drop_ck( PLAYER_WORK *w )
{
	if( com_6321463214k( w, &w->com_w[12] ) == 1 && pl_gauge3_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 12 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 2 ;
		pl_sa3_start( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* Shun Goku Satsu, level 3 only */
static int shungoku_ck( PLAYER_WORK *w )
{
	if( com_shungoku( w, &w->com_w[11] ) == 1 && pl_gauge3_ck( w ) == 1 && pl_shungoku_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 11 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 2 ;
		pl_sa3_start( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* Tenma Gou Zankuu, in the air */
static int tenma_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[9] ;

	if( com_236236p( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && !w->shot_out_cnt && pl_jsa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 9 ;
		w->atck_flag = 1 ;
		pl_sa_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Messatsu Gou Hadou */
static int gou_hadou_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( com_6321463214p2( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && !w->shot_out_cnt && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Messatsu Gou Shoryu */
static int gou_shouryu_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;

	if( com_236236p2( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Ashura Senkuu forward, by the punches */
static int ashura_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[8] ;

	if( com_623p( w, cw ) != 1 || com_pp2( w ) != 1 ) return 0 ;
	if( pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 8 ;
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
		w->pl_sp_kind = 8 ;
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
	COM_WORK *cw = &w->com_w[15] ;

	if( com_421p( w, cw ) != 1 || com_pp2( w ) != 1 ) return 0 ;
	if( pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 8 ;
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
	COM_WORK *cw = &w->com_w[17] ;

	if( com_421k( w, cw ) != 1 || com_kk2( w ) != 1 ) return 0 ;
	if( pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 8 ;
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

/* Gou Shoryuken */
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

/* Shakunetsu Hadouken */
static int shakunetsu_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[10] ;

	if( com_63214p( w, cw ) == 1 && !w->shot_out_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 10 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Gou Hadouken, or Zankuu Hadouken in the air */
static int hadou_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( com_236p( w, cw ) == 1 && w->shot_out_cnt == 0 ){
		if( w->jump_flag == 0 ){
			if( pl_sp_ok_ck( w ) == 1 ){
				pl_sp_set( w ) ;
				w->pl_sp_kind = 1 ;
				w->rl_flag = w->rl_waza ;
				w->atck_flag = 1 ;
				pl_sp_start_p( w, cw ) ;
				return 1 ;
			}
		}
		else if( pl_jsp_ok_ck( w ) == 1 ){
			pl_sp_set( w ) ;
			w->pl_sp_kind = 4 ;
			w->atck_flag = 1 ;
			pl_sp_start_p( w, cw ) ;
			return 1 ;
		}
	}
	return 0 ;
}

/* Tatsumaki Zankuukyaku, on the ground or in the air */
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

/* the warp above the opponent, by the punches */
static int warp_ck( PLAYER_WORK *w )
{
	if( com_22p( w, &w->com_w[13] ) == 1 && com_pp( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 13 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		return 1 ;
	}
	return 0 ;
}

/* the warp, by the kicks */
static int warp_k_ck( PLAYER_WORK *w )
{
	if( com_22k( w, &w->com_w[14] ) == 1 && com_kk( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 14 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		return 1 ;
	}
	return 0 ;
}

/* the taunt */
static int chouhatsu_ck( PLAYER_WORK *w )
{
	if( com_start( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 18 ;
		w->atck_flag = 0 ;
		w->rl_flag = w->rl_waza ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			Whether the special move can be cancelled			*/
/****************************************************************/
int pl45_cancel_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 8 :
	case 15 :
	case 16 :
	case 17 :
		w->dir = w->rl_flag ^ w->em_dir ;
		if( w->atck_level == 0 ) w->atck_pk = 1 ;
		else w->atck_pk = 0 ;
		w->atck_flag = 0 ;
		return 1 ;
	case 13 :
	case 14 :
	case 18 :
		w->atck_flag = 0 ;
	case 0 :
	case 2 :
		return 1 ;
		break ;
	case 1 :
	case 10 :
		if( !w->shot_out_cnt ) return 1 ;
		break ;
	case 4 :
		if( w->shot_out_cnt ) break ;
		if( w->jump_flag ) return 1 ;
		break ;
	case 3 :
		if( w->jump_flag ) return 1 ;
		break ;
	case 5 :
		if( !w->shot_out_cnt ) return pl_gauge_cancel_ck( w ) ;
		break ;
	case 7 :
		return pl_gauge_cancel_ck( w ) ;
	case 9 :
		if( w->shot_out_cnt == 0 && w->jump_flag != 0 ) return pl_gauge_cancel_ck( w ) ;
		break ;
	case 11 :
		w->atck_flag = 0 ;
	case 12 :
		return pl_gauge3_cancel_ck( w ) ;
	case 6 :
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl45_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl45_shouryu,
		pl45_hadou,
		pl45_tatsu,
		pl45_jtatsu,
		pl45_zankuu,
		pl45_gou_hadou,
		pl45_ex,
		pl45_gou_shouryu,
		pl45_ashura,
		pl45_tenma,
		pl45_shakunetsu,
		pl45_shungoku,
		pl45_sa_drop,
		pl45_warp,
		pl45_warp,
		pl45_ashura,
		pl45_ashura,
		pl45_ashura,
		pl45_chouhatsu,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Gou Shoryuken										*/
/*==============================================================*/
static void pl45_shouryu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl45_shouryu0,
		pl45_shouryu1,
		pl45_shouryu2,
		pl45_shouryu3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl45_shouryu0( PLAYER_WORK *w )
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

static void pl45_shouryu1( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_se_set( w ) ;
		ef_hop_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl45_shouryu2( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( !w->rate_x ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl45_shouryu3( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		w->atck_flag = 0 ;
		pl_char_set( w, 2, w->atck_level + 3 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Gou Hadouken										*/
/*==============================================================*/
static void pl45_hadou( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl45_hadou0,
		pl45_hadou1,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl45_hadou0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 6 ) ;
}

static void pl45_hadou1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		shl45_hadou_set( w, 0 ) ;
		w->shot_out_cnt ++ ;
	}
}

/*==============================================================*/
/*			Tatsumaki Zankuukyaku								*/
/*==============================================================*/
static void pl45_tatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl45_tatsu0,
		pl45_tatsu1,
		pl45_tatsu2,
		pl45_tatsu3,
		pl45_nml_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl45_tatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->jump_flag = 1 ;
	w->low_atck_flag = 1 ;
	ef_hop_set( w ) ;
	w->timer1 = 8 ;
	w->rate_y = 0x2ec00 ;
	w->rate_gy = -0x6000 ;
	w->rate_gx = 0 ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x28000 ;
		w->timer0 = 0 ;
		break ;
	case 1 :
		w->rate_x = 0x32000 ;
		w->timer0 = 2 ;
		break ;
	case 2 :
		w->rate_x = 0x3c000 ;
		w->timer0 = 3 ;
		break ;
	}
	pl_spd_dir_set( w ) ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, 9 ) ;
}

/* the rise, for unk_1e's frames */
static void pl45_tatsu1( PLAYER_WORK *w )
{
	pl_move_x( w ) ;
	w->xyz.y.l += w->rate_y ;
	if( -- w->timer1 <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 10 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl45_tatsu2( PLAYER_WORK *w )
{
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		if( -- w->timer0 < 0 ){
			w->routine_3 ++ ;
			w->rate_y = -0x2000 ;
			w->rate_gy = -0x6000 ;
			pl_char_set( w, 2, 13 ) ;
			return ;
		}
	}
	pl_move_x( w ) ;
	pl_char_move( w ) ;
}

static void pl45_tatsu3( PLAYER_WORK *w )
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
/*			Tatsumaki Zankuukyaku in the air					*/
/*==============================================================*/
static void pl45_jtatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl45_jtatsu0,
		pl45_jtatsu1,
		pl45_jtatsu2,
		pl45_jtatsu3,
		pl45_nml_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl45_jtatsu0( PLAYER_WORK *w )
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
	pl_char_set( w, 2, w->atck_level + 14 ) ;
}

static void pl45_jtatsu1( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		pl45_jtatsu_land( w ) ;
		return ;
	}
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

static void pl45_jtatsu2( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		pl45_jtatsu_land( w ) ;
		return ;
	}
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->rate_gy = -0x5000 ;
		pl_char_set( w, 0, 51 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl45_jtatsu3( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl45_jtatsu_land( w ) ;
		return ;
	}
	pl_char_move( w ) ;
}

static void pl45_jtatsu_land( PLAYER_WORK *w )
{
	w->routine_3 = 4 ;
	pl_floor_set( w ) ;
	pl_land_ef_set( w, 0, 0 ) ;
	w->jump_flag = 0 ;
	w->atck_flag = 0 ;
	pl_char_set( w, 2, 17 ) ;
}

/*==============================================================*/
/*			Zankuu Hadouken, in the air							*/
/*==============================================================*/
static void pl45_zankuu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl45_zankuu0,
		pl45_zankuu1,
		pl45_zankuu2,
		pl45_zankuu3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl45_zankuu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_gx = 0 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 18 ) ;
}

/* the shot: on cg_type 2 a first one, on 1 the last */
static void pl45_zankuu1( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ) pl45_zankuu_land( w ) ;
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 2 ){
			w->cg_type = 0 ;
			pl_sound_set( w, 8 ) ;
			pl_sound_set( w, 40 ) ;
			shl45_hadou_set( w, 1 ) ;
			w->shot_out_cnt ++ ;
		}
		if( w->cg_type == 1 ){
			w->routine_3 ++ ;
			shl45_hadou_set( w, 1 ) ;
			w->shot_out_cnt ++ ;
		}
	}
}

static void pl45_zankuu2( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ) pl45_zankuu_land( w ) ;
	else if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->atck_flag = 0 ;
		pl_char_set( w, 0, 51 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl45_zankuu3( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ) pl45_zankuu_land( w ) ;
	else pl_char_move( w ) ;
}

static void pl45_zankuu_land( PLAYER_WORK *w )
{
	pl_floor_set( w ) ;
	pl_land_ef_set( w, 0, 0 ) ;
	w->jump_flag = 0 ;
	w->atck_flag = 0 ;
	pl_crouch_set( w ) ;
}

/*==============================================================*/
/*			Messatsu Gou Hadou									*/
/*==============================================================*/
static void pl45_gou_hadou( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl45_gou_hadou0,
		pl45_gou_hadou1,
		pl45_gou_hadou2,
		pl45_gou_hadou3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl45_gou_hadou0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 24 ) ;
}

static void pl45_gou_hadou1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->timer = 50 ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 30, 48 ) ;
	}
	pl_char_move( w ) ;
}

static void pl45_gou_hadou2( PLAYER_WORK *w )
{
	if( -- w->timer <= 0 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_shot_set( w ) ;
		pl_char_set( w, 2, w->atck_level + 25 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl45_gou_hadou3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		shl45_hadou_set( w, w->atck_level + 5 ) ;
		w->shot_out_cnt ++ ;
	}
}

/*==============================================================*/
/*			The EX: a hop forward								*/
/*==============================================================*/
static void pl45_ex( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl45_ex0,
		pl45_ex1,
		pl45_ex2,
		pl45_ex3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl45_ex0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0x60000 ;
	w->rate_y = 0x70000 ;
	w->rate_gx = -0x8000 ;
	w->rate_gy = -0x6000 ;
	pl_spd_dir_set( w ) ;
	pl_char_set( w, 2, 47 ) ;
}

static void pl45_ex1( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_se_set( w ) ;
		ef_hop_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl45_ex2( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( !w->rate_x ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl45_ex3( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->atck_flag = 0 ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 48 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Messatsu Gou Shoryu									*/
/*==============================================================*/
static void pl45_gou_shouryu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl45_gou_shouryu0,
		pl45_gou_shouryu1,
		pl45_gou_shouryu2,
		pl45_gou_shouryu3,
		pl45_gou_shouryu4,
		pl45_gou_shouryu5,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl45_gou_shouryu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->dir = 1 ;
	w->rate_x = 0x80000 ;
	w->rate_gx = -0x8000 ;
	pl_spd_dir_set( w ) ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 28 ) ;
}

static void pl45_gou_shouryu1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -15, 54 ) ;
	}
	pl_char_move( w ) ;
}

/* the three rises: the first two by cg_type 2, the last by its sign */
static void pl45_gou_shouryu2( PLAYER_WORK *w )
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

static void pl45_gou_shouryu3( PLAYER_WORK *w )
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

static void pl45_gou_shouryu4( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	if( w->rate_y < 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl45_gou_shouryu5( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		w->atck_flag = 0 ;
		pl_char_set( w, 2, w->atck_level + 31 ) ;
	}
	else if( !w->cg_type ) pl_char_move( w ) ;
}

/*==============================================================*/
/*			Ashura Senkuu										*/
/*==============================================================*/
static void pl45_ashura( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl45_ashura0,
		pl45_ashura1,
		pl45_ashura2,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl45_ashura0( PLAYER_WORK *w )
{
	PL45_LOCAL *lw = PL45_LW( w ) ;

	w->routine_3 ++ ;
	w->orig_cancel_ng = 1 ;
	lw->ashura_flag = 1 ;
	w->atck_flag = 0 ;
	if( w->atck_pk == 0 ) w->rate_x = 0xb8000 ;
	else w->rate_x = 0x80000 ;
	w->rate_gx = -0x3000 ;
	pl_groove_ef_set( w, 3 ) ;
	pl_char_set( w, 2, 34 ) ;
}

static void pl45_ashura1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl45_ashura2( w ) ;
	}
	else {
		w->xyz.x.w.h += w->cg_type ;
		pl_char_move( w ) ;
	}
}

/* the glide, dir's way, until it slows or reaches the screen's edge */
static void pl45_ashura2( PLAYER_WORK *w )
{
	Sint32 spd ;

	if( !w->dir ) w->xyz.x.l -= w->rate_x ;
	else w->xyz.x.l += w->rate_x ;
	w->rate_x += w->rate_gx ;
	w->rl_flag = w->rl_waza ;
	if( ( ( w->dir == 0 && w->kabe_flag == 1 ) || ( w->dir == 1 && w->kabe_flag == 2 ) ) ){
		w->push_prio_flag = 1 ;
		pl_land_se_set( w ) ;
		pl_nml_set( w ) ;
	}
	else {
		if( w->atck_pk == 0 ) spd = 0x30000 ;
		else spd = 0x24000 ;
		if( w->rate_x <= spd ){
			pl_land_se_set( w ) ;
			pl_nml_set( w ) ;
		}
		else pl_char_move( w ) ;
	}
}

/*==============================================================*/
/*			Tenma Gou Zankuu									*/
/*==============================================================*/
static void pl45_tenma( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl45_tenma0,
		pl45_tenma1,
		pl45_tenma2,
		pl45_tenma3,
		pl45_tenma4,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl45_tenma0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->yoke_flag = 1 ;
	w->rate_gx = 0 ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 35 ) ;
}

static void pl45_tenma1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_shot_set( w ) ;
	}
	else if( w->cg_type == 1 && w->sa_stop_flag == 0 ){
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -52, 44 ) ;
	}
}

static void pl45_tenma2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		w->timer = 8 ;
		shl45_hadou_set( w, w->atck_level + 8 ) ;
		w->shot_out_cnt ++ ;
	}
}

/* held still for timer's frames, then thrown back up by the shot */
static void pl45_tenma3( PLAYER_WORK *w )
{
	if( w->timer ){
		if( -- w->timer == 0 ){
			if( !w->rl_flag ){
				w->rate_x = 0x10000 ;
				w->rate_gx = -0x500 ;
			}
			else {
				w->rate_x = -0x10000 ;
				w->rate_gx = 0x500 ;
			}
			w->rate_y = 0x74000 ;
			w->rate_gy = -0x5000 ;
		}
	}
	else {
		pl_jump_move( w ) ;
		if( pl_land_ck( w ) == 1 ){
			pl45_tenma_land( w ) ;
			return ;
		}
		else if( w->cg_end_flag < 0 ){
			w->routine_3 ++ ;
			w->atck_flag = 0 ;
			pl_char_set( w, 0, 51 ) ;
			return ;
		}
		pl_char_move( w ) ;
		return ;
	}
	pl_char_move( w ) ;
}

static void pl45_tenma4( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ) pl45_tenma_land( w ) ;
}

static void pl45_tenma_land( PLAYER_WORK *w )
{
	pl_floor_set( w ) ;
	w->jump_flag = 0 ;
	pl_land_ef_set( w, 0, 0 ) ;
	pl_crouch_set( w ) ;
}

/*==============================================================*/
/*			Shakunetsu Hadouken									*/
/*==============================================================*/
static void pl45_shakunetsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl45_shakunetsu0,
		pl45_shakunetsu1,
		pl45_shakunetsu2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl45_shakunetsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, 37 ) ;
}

static void pl45_shakunetsu1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 38 ) ;
	}
	pl_char_move( w ) ;
}

static void pl45_shakunetsu2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		shl45_hadou_set( w, w->atck_level + 2 ) ;
		w->shot_out_cnt ++ ;
	}
}

/*==============================================================*/
/*			Shun Goku Satsu										*/
/*==============================================================*/
static void pl45_shungoku( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl45_shungoku0,
		pl45_shungoku1,
		pl45_shungoku2,
		pl45_shungoku3,
		pl45_shungoku4,
		pl45_shungoku5,
		pl_sp_end,
		pl45_shungoku7,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl45_shungoku0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->dir = w->rl_flag ;
	w->atck_flag = 0 ;
	w->atck_level = 2 ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 41 ) ;
}

static void pl45_shungoku1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -13, 101 ) ;
#ifdef CVS2_REV2
		w->rate_x = 0x80000 ;
#else
		w->rate_x = 0x48000 ;
#endif
		w->rate_gx = 0 ;
		pl_spd_dir_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl45_shungoku2( PLAYER_WORK *w )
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
static void pl45_shungoku3( PLAYER_WORK *w )
{
	if( -- w->timer1 == 0 ) pl45_shungoku_miss( w ) ;
	else if( w->timer == 0 ){
		pl_move_x( w ) ;
		if( ( w->dir == 0 && w->kabe_flag == 1 ) || ( w->dir == 1 && w->kabe_flag == 2 ) ) pl45_shungoku_miss( w ) ;
		else if( pl_catch_ck( w, 83 ) == 1 ) pl45_shungoku_catch( w ) ;
		else pl_char_move( w ) ;
	}
	else w->timer -- ;
}

static void pl45_shungoku_catch( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer1 = 30 ;
	pl_char_set( w, 2, 42 ) ;
	pl_catch_em_set( w ) ;
	pl_catch_voice_set( w ) ;
}

static void pl45_shungoku_miss( PLAYER_WORK *w )
{
	w->routine_3 = 7 ;
	w->timer = 8 ;
	pl_land_se_set( w ) ;
	pl_char_set( w, 0, 0 ) ;
}

/* the screen goes dark */
static void pl45_shungoku4( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( -- w->timer1 == 0 ){
		w->routine_3 ++ ;
		w->timer1 = 32 ;
		w->timer0 = 12 ;
		pl_disp_off( ) ;
		pl_char_move( w ) ;
		pl_sound_set( em, 23 ) ;
	}
}

/* the hits in the dark, timed by the tables, then the last one */
static void pl45_shungoku5( PLAYER_WORK *w )
{
	static Sint8 wait_tbl[] = {
		2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
		4, 4, 4, 4, 4, 4, 4, 4, 8, 8, 16, 8, 8, 8, 16, 4,
	} ;
	static Sint8 hit_tbl[] = {
		0, 1, 0, 0, 1, 0, 1, 0, 0, 1, 0, 0, 1, 0, 1, 0,
		0, 1, 0, 1, 0, 0, 1, 0, 1, 0, 1, 0, 1, 0, 0, 1,
	} ;
	PLAYER_WORK *em = w->em_w ;
	PL45_LOCAL *lw = PL45_LW( w ) ;
	Sint16 x ;

	if( w->timer1 == 0 ){
		if( -- w->timer0 <= 0 ){
			w->routine_3 ++ ;
			pl_char_move( w ) ;
			if( 0 ) pl_char_move( w ) ;	/* left out of the build */
			em->down_flag = 1 ;
			x = -( random() & 31 ) - 48 ;
			ef_at_set( w, x, +32 + ( random() & 31 ) ) ;
			pl_catch_last_set( w, 83 ) ;
			pl_disp_on( em ) ;
			if( em->vitality < 0 ){
				w->rl_flag = 0 ;
				w->routine_0 = PL_FIGHT ;
				w->routine_1 = 4 ;
				w->routine_2 = 2 ;
				w->routine_3 = 4 ;
				w->timer = 60 ;
				pl_char_set( w, 2, w->rl_waza + 50 ) ;
				pl_sound_set( w, 56 ) ;
				lw->ko_mute_flag = 1 ;
				shl45_ef_set( w, 7 ) ;
			}
			else {
				shl45_ef_set( w, 8 ) ;
				pl_sound_set( w, 18 ) ;
			}
		}
	}
	else if( -- w->timer0 == 0 ){
		w->timer1 -- ;
		w->timer0 = wait_tbl[w->timer1] ;
		x = -( random() & 31 ) - 48 ;
		ef_at_set( w, x, +32 + ( random() & 31 ) ) ;
		pl_catch_hit_set( w, ( Sint16 )( hit_tbl[w->timer1] + 89 ) ) ;	/* the hit's number as a short */
	}
}

static void pl45_shungoku7( PLAYER_WORK *w )
{
	if( -- w->timer == 0 ) pl_nml_set( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl45_chouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl45_chouhatsu0,
		pl45_chouhatsu1,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl45_chouhatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->stand_flag = 0 ;
	w->atck_flag = 0 ;
	pl_chouhatsu_set( w ) ;
	pl_char_set( w, 2, 44 ) ;
}

static void pl45_chouhatsu1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		if( w->cg_type != 0 ){
			w->cg_type = 0 ;
			quake_set( 1 ) ;
		}
		pl_char_move( w ) ;
	}
}

/*==============================================================*/
/*			The warp: down twice and two buttons, to over the	*/
/*			opponent, and the drop onto it						*/
/*==============================================================*/
static void pl45_warp( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl45_warp0,
		pl_sp_end,	/* the vanish plays out */
		pl45_warp1,
		pl45_warp2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl45_warp0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
	if( w->pl_sp_kind == 13 ) pl_char_set( w, 2, 52 ) ;
	else pl_char_set( w, 2, 53 ) ;
}

/* high over the opponent, a little behind it */
static void pl45_warp1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	w->routine_3 ++ ;
	shl45_ef_set( w, w->pl_sp_kind == 13 ? 1 : 2 ) ;
	pl_char_set( w, 2, 54 ) ;
	w->muteki_flag = 0 ;
	w->xyz = em->xyz ;
	w->xyz.y.w.h = w->ground_y + 192 ;
	w->rl_flag = w->rl_waza ;
	if( w->rl_flag ) w->xyz.x.w.h -= 16 ;
	else w->xyz.x.w.h += 16 ;
	w->rl_flag = w->rl_waza ;
	w->jump_flag = 1 ;
	w->rate_x = 0 ;
	w->rate_y = -0x4c000 ;
	w->rate_gx = 0 ;
	w->rate_gy = -0x5000 ;
}

static void pl45_warp2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ) pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
#ifdef CVS2_REV2
		w->jump_flag = 0 ;
#endif
		pl_floor_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_land_se_set( w ) ;
		pl_char_set( w, 2, 55 ) ;
	}
}

/*==============================================================*/
/*			The drop from above, level 3: up out of sight, over	*/
/*			the opponent, and down into the ground				*/
/*==============================================================*/
static void pl45_sa_drop( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl45_sa_drop0,
		pl45_sa_drop1,
		pl45_sa_drop2,
		pl45_sa_drop3,
		pl45_sa_drop4,
		pl45_sa_drop5,
		pl45_sa_drop6,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl45_sa_drop0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->muteki_flag = 0 ;
	w->atck_level = 2 ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 58 ) ;
}

static void pl45_sa_drop1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 5, 59 ) ;
		w->timer0 = 50 ;
	}
}

static void pl45_sa_drop2( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( -- w->timer0 <= 0 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
		w->timer1 = 8 ;
		w->timer = 4 ;
		shl45_ef_set( w, 6 ) ;
		pl_sound_set( w, 42 ) ;
		w->xyz = em->xyz ;
		w->xyz.y.w.h = w->ground_y + 192 ;
		w->rl_flag = w->rl_waza ;
		if( w->rl_flag ) w->xyz.x.w.h -= 16 ;
		else w->xyz.x.w.h += 16 ;
		w->rl_flag = w->rl_waza ;
		w->jump_flag = 1 ;
		w->rate_x = 0 ;
		w->rate_y = -0xe4000 ;
		w->rate_gx = 0 ;
		w->rate_gy = -0x5000 ;
		pl_char_set( w, 2, 56 ) ;
	}
}

/* kept over the opponent for timer1's frames */
static void pl45_sa_drop3( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( -- w->timer1 <= 0 ){
		w->routine_3 ++ ;
		pl_char_move( w ) ;
	}
	w->xyz = em->xyz ;
	w->xyz.y.w.h = w->ground_y + 192 ;
	w->rl_flag = w->rl_waza ;
	if( w->rl_flag ) w->xyz.x.w.h -= 16 ;
	else w->xyz.x.w.h += 16 ;
	w->rl_flag = w->rl_waza ;
}

static void pl45_sa_drop4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->timer0 = 7 ;
		quake_set( 1 ) ;
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_land_se_set( w ) ;
		pl_char_set( w, 2, 57 ) ;
	}
}

/* the blow into the ground, by whether it hit */
static void pl45_sa_drop5( PLAYER_WORK *w )
{
	if( -- w->timer0 == 0 ){
		w->timer0 = 7 ;
		quake_set( 1 ) ;
	}
	pl_char_move( w ) ;
	w->routine_3 ++ ;
	if( w->att_hit_ok == 1 ){
		pl_sound_set( w, 44 ) ;
		shl45_ef_set( w, 4 ) ;
	}
	else shl45_ef_set( w, 5 ) ;
}

static void pl45_sa_drop6( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		pl_char_move( w ) ;
		if( w->cg_type ){
			w->cg_type = 0 ;
			if( w->att_hit_ok != 1 ) pl_char_set( w, 2, 59 ) ;
		}
	}
}

/****************************************************************/
/*			The throw											*/
/****************************************************************/
void pl45_catch( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl45_catch0,
		pl45_catch1,
		pl45_catch2,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

/* by catch_pk: 0 the punch's, else the kick's */
static void pl45_catch0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( !w->catch_pk ){
		w->rl_flag ^= 1 ;
		pl_char_set( w, 2, 45 ) ;
	}
	else {
		w->rl_flag ^= 1 ;
		pl_char_set( w, 2, 46 ) ;
	}
}

static void pl45_catch1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( !w->catch_pk ) pl_catch_set( w, 62 ) ;
		else pl_catch_set( w, 63 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl45_catch2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->rl_flag ^= 1 ;
		pl_nml_set( w ) ;
	}
	else pl_char_move( w ) ;
}

/* the end of a move in the air: crouched once its frames are done */
static void pl45_nml_end( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_crouch_set( w ) ;
	else pl_char_move( w ) ;
}
