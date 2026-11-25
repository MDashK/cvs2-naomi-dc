/* Ryu (character 00): his entrance, normal attacks, special moves and super combos, each a run of
   steps by routine_3 from the tables the shared player code calls. */
#include "player.h"

static void pl00_t3_0( PLAYER_WORK *w ) ;
static void pl00_t3_1( PLAYER_WORK *w ) ;
static void pl00_t3_2( PLAYER_WORK *w ) ;
static void pl00_t3_3( PLAYER_WORK *w ) ;
static void pl00_appear_0( PLAYER_WORK *w ) ;
static void pl00_appear_1( PLAYER_WORK *w ) ;
static void pl00_appear_2( PLAYER_WORK *w ) ;
static void pl00_appear01_0( PLAYER_WORK *w ) ;
static void pl00_appear01_1( PLAYER_WORK *w ) ;
static void pl00_appear09_0( PLAYER_WORK *w ) ;
static void pl00_appear09_1( PLAYER_WORK *w ) ;
static void pl00_appear16_0( PLAYER_WORK *w ) ;
static void pl00_appear16_1( PLAYER_WORK *w ) ;
static void pl00_appear19_0( PLAYER_WORK *w ) ;
static void pl00_appear19_1( PLAYER_WORK *w ) ;
static void pl00_appear19_2( PLAYER_WORK *w ) ;
static void pl00_appear19_3( PLAYER_WORK *w ) ;
static void pl00_appear19_4( PLAYER_WORK *w ) ;
static void pl00_atck_p0( PLAYER_WORK *w ) ;
static void pl00_atck_p2( PLAYER_WORK *w ) ;
static void pl00_atck_p3( PLAYER_WORK *w ) ;
static void pl00_atck_k0( PLAYER_WORK *w ) ;
static void pl00_atck_k2( PLAYER_WORK *w ) ;
static void pl00_atck_k3( PLAYER_WORK *w ) ;
static void pl00_atck_cp0( PLAYER_WORK *w ) ;
static void pl00_atck_ck0( PLAYER_WORK *w ) ;
static int shinkuu_tatsu_ck( PLAYER_WORK *w ) ;
static int shin_shouryu_ck( PLAYER_WORK *w ) ;
static int shinkuu_hadou_ck( PLAYER_WORK *w ) ;
static int shouryu_ck( PLAYER_WORK *w ) ;
static int shakunetsu_ck( PLAYER_WORK *w ) ;
static int hadou_ck( PLAYER_WORK *w ) ;
static int tatsu_ck( PLAYER_WORK *w ) ;
static int chouhatsu_ck( PLAYER_WORK *w ) ;
int pl00_ex_ck( PLAYER_WORK *w ) ;
static void pl00_shouryu( PLAYER_WORK *w ) ;
static void pl00_shouryu0( PLAYER_WORK *w ) ;
static void pl00_shouryu1( PLAYER_WORK *w ) ;
static void pl00_shouryu2( PLAYER_WORK *w ) ;
static void pl00_shouryu3( PLAYER_WORK *w ) ;
static void pl00_hadou( PLAYER_WORK *w ) ;
static void pl00_hadou0( PLAYER_WORK *w ) ;
static void pl00_hadou1( PLAYER_WORK *w ) ;
static void pl00_tatsu( PLAYER_WORK *w ) ;
static void pl00_tatsu0( PLAYER_WORK *w ) ;
static void pl00_tatsu1( PLAYER_WORK *w ) ;
static void pl00_tatsu2( PLAYER_WORK *w ) ;
static void pl00_tatsu3( PLAYER_WORK *w ) ;
static void pl00_jtatsu( PLAYER_WORK *w ) ;
static void pl00_jtatsu0( PLAYER_WORK *w ) ;
static void pl00_jtatsu1( PLAYER_WORK *w ) ;
static void pl00_jtatsu2( PLAYER_WORK *w ) ;
static void pl00_jtatsu3( PLAYER_WORK *w ) ;
static void pl00_jtatsu_land( PLAYER_WORK *w ) ;
static void pl00_shinkuu_hadou( PLAYER_WORK *w ) ;
static void pl00_shinkuu_hadou0( PLAYER_WORK *w ) ;
static void pl00_shinkuu_hadou1( PLAYER_WORK *w ) ;
static void pl00_shinkuu_hadou2( PLAYER_WORK *w ) ;
static void pl00_shinkuu_hadou3( PLAYER_WORK *w ) ;
static void pl00_shinkuu_tatsu( PLAYER_WORK *w ) ;
static void pl00_shinkuu_tatsu0( PLAYER_WORK *w ) ;
static void pl00_shinkuu_tatsu1( PLAYER_WORK *w ) ;
static void pl00_shinkuu_tatsu2( PLAYER_WORK *w ) ;
static void pl00_shinkuu_tatsu3( PLAYER_WORK *w ) ;
static void pl00_shinkuu_tatsu4( PLAYER_WORK *w ) ;
static void pl00_shinkuu_tatsu5( PLAYER_WORK *w ) ;
static void pl00_chouhatsu( PLAYER_WORK *w ) ;
static void pl00_chouhatsu0( PLAYER_WORK *w ) ;
static void pl00_ex( PLAYER_WORK *w ) ;
static void pl00_ex0( PLAYER_WORK *w ) ;
static void pl00_ex1( PLAYER_WORK *w ) ;
static void pl00_ex2( PLAYER_WORK *w ) ;
static void pl00_ex3( PLAYER_WORK *w ) ;
static void pl00_sp8( PLAYER_WORK *w ) ;
static void pl00_sp8_0( PLAYER_WORK *w ) ;
static void pl00_shin_shouryu( PLAYER_WORK *w ) ;
static void pl00_shin_shouryu0( PLAYER_WORK *w ) ;
static void pl00_shin_shouryu1( PLAYER_WORK *w ) ;
static void pl00_shin_shouryu2( PLAYER_WORK *w ) ;
static void pl00_shin_shouryu3( PLAYER_WORK *w ) ;
static void pl00_shin_shouryu4( PLAYER_WORK *w ) ;
static void pl00_shin_shouryu6( PLAYER_WORK *w ) ;
static void pl00_shin_shouryu7( PLAYER_WORK *w ) ;
static void pl00_catch0( PLAYER_WORK *w ) ;
static void pl00_catch1( PLAYER_WORK *w ) ;
static void pl00_catch2( PLAYER_WORK *w ) ;

/* the fight starts */
#define FIGHT_SET( w )	( ( w )->routine_0 = PL_FIGHT, ( w )->routine_1 = 0, ( w )->routine_2 = 0, \
	( w )->routine_3 = 0, ( w )->entrance_flag = 0, pl_char_set( w, 0, 0 ) )

/****************************************************************/
void pl00_ef_set( PLAYER_WORK *w )
{
}

/****************************************************************/
void pl00_t3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl00_t3_0,
		pl00_t3_1,
		pl00_t3_2,
		pl00_t3_3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl00_t3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl00_t3_1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl00_t3_2( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, w->win_no + 44 ) ;
}

static void pl00_t3_3( PLAYER_WORK *w )
{
	pl_act_end( w ) ;
}

/****************************************************************/
/*			The entrance: against Ken, Sagat, Kyo and Ryo his own	*/
/****************************************************************/
void pl00_appear( PLAYER_WORK *w )
{
	static void ( *appear_tbl[] )( PLAYER_WORK *w ) = {
		pl00_appear_0,
		pl00_appear_1,
		pl00_appear_2,
	} ;
	static void ( *appear01_tbl[] )( PLAYER_WORK *w ) = {
		pl00_appear01_0,
		pl00_appear01_1,
	} ;
	static void ( *appear09_tbl[] )( PLAYER_WORK *w ) = {
		pl00_appear09_0,
		pl00_appear09_1,
	} ;
	static void ( *appear16_tbl[] )( PLAYER_WORK *w ) = {
		pl00_appear16_0,
		pl00_appear16_1,
	} ;
	static void ( *appear19_tbl[] )( PLAYER_WORK *w ) = {
		pl00_appear19_0,
		pl00_appear19_1,
		pl00_appear19_2,
		pl00_appear19_3,
		pl00_appear19_4,
	} ;

	PLAYER_WORK *em = w->em_w ;

	if( em->pl_type == PL_KEN ) appear01_tbl[w->routine_3]( w ) ;
	else if( em->pl_type == PL_SAGAT ) appear09_tbl[w->routine_3]( w ) ;
	else if( em->pl_type == PL_KYO ) appear16_tbl[w->routine_3]( w ) ;
	else if( em->pl_type == PL_RYO ) appear19_tbl[w->routine_3]( w ) ;
	else appear_tbl[w->routine_3]( w ) ;
}

static void pl00_appear_0( PLAYER_WORK *w )
{
	if( w->pl_index == Sys->winner ){
		pl_nml_set( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	pl_char_set( w, 0, 36 ) ;
}

static void pl00_appear_1( PLAYER_WORK *w )
{
	if( Sys->move_stop ) return ;
	w->routine_3 ++ ;
	switch( random() & 1 ){
	case 0 :
		pl_voice_set( w, 1 ) ;
		break ;
	case 1 :
		pl_voice_set( w, 2 ) ;
		break ;
	}
	pl_char_move( w ) ;
}

static void pl00_appear_2( PLAYER_WORK *w )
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

static void pl00_appear01_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 81 ) ;
}

static void pl00_appear01_1( PLAYER_WORK *w )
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

static void pl00_appear09_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 82 ) ;
}

static void pl00_appear09_1( PLAYER_WORK *w )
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

static void pl00_appear16_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 80 ) ;
}

static void pl00_appear16_1( PLAYER_WORK *w )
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

static void pl00_appear19_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer = 10 ;
	w->scroll_stop = 1 ;
	if( w->pl_index == 0 ) w->xyz.x.w.h = -18 ;
	else w->xyz.x.w.h = 18 ;
}

static void pl00_appear19_1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( Sys->move_stop == 0 ){
		if( w->timer -- < 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 0, 16 ) ;
		}
	}
}

static void pl00_appear19_2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = -0x20000 ;
		w->rate_y = 0x74000 ;
		w->rate_gx = 0x500 ;
		w->rate_gy = -0x5000 ;
		pl_spd_dir_set( w ) ;
		pl_char_set( w, 0, 20 ) ;
		pl_jump_se_set( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl00_appear19_3( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		w->scroll_stop = 0 ;
#ifdef CVS2_REV2
		w->xyz = pl_start_pos[w->pl_index] ;
#else
		w->xyz.x.l = pl_start_pos[w->pl_index].x.l ;
		w->xyz.y.l = pl_start_pos[w->pl_index].y.l ;
		w->xyz.z.l = pl_start_pos[w->pl_index].z.l ;
#endif
		pl_char_set( w, 0, 17 ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl00_appear19_4( PLAYER_WORK *w )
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
/*			The normal attacks, standing and crouching			*/
/****************************************************************/
void pl00_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl00_atck_p0,
		pl_atck_wait,
		pl00_atck_p2,
		pl00_atck_p3,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl00_atck_k0,
		pl_atck_wait,
		pl00_atck_k2,
		pl00_atck_k3,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl00_atck_cp0,
		pl_atck_wait,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl00_atck_ck0,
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

/* the punches: near and far, and forward with the medium and heavy */
static void pl00_atck_p0( PLAYER_WORK *w )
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
			no = 30 ;
		}
		else if( w->em_dist < 46 ) no = 2 ;
		else no = 3 ;
		break ;
	case 2 :
		if( w->atck_sw & KEY_FORWARD ){
			w->routine_3 = 3 ;
			no = 33 ;
			w->rate_x = 0xa0000 ;
			w->rate_gx = -0xc000 ;
			pl_spd_dir_set( w ) ;
		}
		else if( w->em_dist < 58 ) no = 4 ;
		else no = 5 ;
		break ;
	}
	pl_atck_set( w, no ) ;
}

static void pl00_atck_p2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		if( w->cg_prm != 0 ){
			w->rate_x = 0x20000 ;
			w->rate_gx = 0 ;
			pl_spd_dir_set( w ) ;
			pl_move_x( w ) ;
		}
		pl_char_move( w ) ;
	}
}

static void pl00_atck_p3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		if( w->cg_prm != 0 ) pl_move_x( w ) ;
		pl_char_move( w ) ;
	}
}

/* the kicks: near and far, and the medium forward a hop */
static void pl00_atck_k0( PLAYER_WORK *w )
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
		else if( w->em_dist < 48 ) no = 8 ;
		else no = 9 ;
		break ;
	case 2 :
		if( w->em_dist < 52 ) no = 10 ;
		else no = 11 ;
		break ;
	}
	pl_atck_set( w, no ) ;
}

static void pl00_atck_k2( PLAYER_WORK *w )
{
	if( w->cg_type == 1 ) pl_char_move( w ) ;
	else {
		w->jump_flag = 1 ;
		pl_jump_move( w ) ;
		if( !pl_land_ck( w ) ) pl_char_move( w ) ;
		else {
			w->routine_3 ++ ;
			pl_floor_set( w ) ;
			w->jump_flag = 0 ;
			pl_land_ef_set( w, 0, 0 ) ;
			w->atck_flag = 0 ;
			pl_char_set( w, 3, 32 ) ;
		}
	}
}

static void pl00_atck_k3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else pl_char_move( w ) ;
}

static void pl00_atck_cp0( PLAYER_WORK *w )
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

static void pl00_atck_ck0( PLAYER_WORK *w )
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
void pl00_jatck( PLAYER_WORK *w )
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
void pl00_com_ck( PLAYER_WORK *w )
{
	if( shinkuu_tatsu_ck( w ) ) return ;
	if( shin_shouryu_ck( w ) ) return ;
	if( shinkuu_hadou_ck( w ) ) return ;
	if( shouryu_ck( w ) ) return ;
	if( shakunetsu_ck( w ) ) return ;
	if( hadou_ck( w ) ) return ;
	if( tatsu_ck( w ) ) return ;
	if( chouhatsu_ck( w ) ) return ;
	if( pl00_ex_ck( w ) ) return ;
}

int pl00_ex_ck( PLAYER_WORK *w )
{
	if( w->gc_attack_ok == 1 && com_6mpmk( w ) == 1 && pl_ex_ok_ck( w ) == 1 ){
		w->pl_sp_kind = 7 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 1 ;
		pl_ex_set( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* Shinkuu Tatsumaki Senpuukyaku */
static int shinkuu_tatsu_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( com_214214k( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Shin Shoryuken, level 3 only */
static int shin_shouryu_ck( PLAYER_WORK *w )
{
	if( com_236236k( w, &w->com_w[10] ) == 1 && pl_gauge3_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 10 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 2 ;
		pl_sa3_start( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* Shinkuu Hadouken */
static int shinkuu_hadou_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( com_236236p( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && !w->shot_out_cnt && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 4 ;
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
int pl00_cancel_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 6 :
		w->atck_flag = 0 ;
	case 0 :
	case 2 :
		if( w->jump_flag == 0 ) return 1 ;
		break ;
	case 1 :
	case 9 :
		if( w->jump_flag == 0 && !w->shot_out_cnt ) return 1 ;
		else break ;
	case 8 :
		break ;
	case 3 :
		if( w->jump_flag ) return 1 ;
		else break ;
	case 4 :
		if( w->jump_flag == 0 && !w->shot_out_cnt ) return pl_gauge_cancel_ck( w ) ;
		break ;
	case 5 :
		if( w->jump_flag == 0 ) return pl_gauge_cancel_ck( w ) ;
		break ;
	case 10 :
		if( w->jump_flag == 0 ) return pl_gauge3_cancel_ck( w ) ;
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl00_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl00_shouryu,
		pl00_hadou,
		pl00_tatsu,
		pl00_jtatsu,
		pl00_shinkuu_hadou,
		pl00_shinkuu_tatsu,
		pl00_chouhatsu,
		pl00_ex,
		pl00_sp8,
		pl00_hadou,
		pl00_shin_shouryu,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Shoryuken											*/
/*==============================================================*/
static void pl00_shouryu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl00_shouryu0,
		pl00_shouryu1,
		pl00_shouryu2,
		pl00_shouryu3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl00_shouryu0( PLAYER_WORK *w )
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

static void pl00_shouryu1( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_se_set( w ) ;
		ef_hop_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl00_shouryu2( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( !w->rate_x ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl00_shouryu3( PLAYER_WORK *w )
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
/*			Hadouken, and Shakunetsu Hadouken					*/
/*==============================================================*/
static void pl00_hadou( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl00_hadou0,
		pl00_hadou1,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl00_hadou0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	if( w->pl_sp_kind == 1 ) no = 6 ;
	else no = 9 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + no ) ;
}

static void pl00_hadou1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( w->pl_sp_kind == 1 ) shl00_hadou_set( w, 0 ) ;
		else shl00_hadou_set( w, 1 ) ;
		w->shot_out_cnt ++ ;
	}
}

/*==============================================================*/
/*			Tatsumaki Senpuukyaku								*/
/*==============================================================*/
static void pl00_tatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl00_tatsu0,
		pl00_tatsu1,
		pl00_tatsu2,
		pl00_tatsu3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl00_tatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->jump_flag = 1 ;
	w->low_atck_flag = 1 ;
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
		w->timer0 = 2 ;
		break ;
	case 2 :
		w->rate_x = 0x3c000 ;
		w->timer0 = 3 ;
		break ;
	}
	pl_spd_dir_set( w ) ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, 12 ) ;
}

static void pl00_tatsu1( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( w->rate_y <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 13 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl00_tatsu2( PLAYER_WORK *w )
{
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		if( -- w->timer0 < 0 ){
			w->routine_3 ++ ;
			w->rate_y = -0x2000 ;
			w->rate_gy = -0x6000 ;
			pl_char_set( w, 2, 16 ) ;
			return ;
		}
	}
	pl_move_x( w ) ;
	pl_char_move( w ) ;
}

static void pl00_tatsu3( PLAYER_WORK *w )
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
static void pl00_jtatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl00_jtatsu0,
		pl00_jtatsu1,
		pl00_jtatsu2,
		pl00_jtatsu3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl00_jtatsu0( PLAYER_WORK *w )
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

static void pl00_jtatsu1( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ) pl00_jtatsu_land( w ) ;
	else {
		if( w->cg_type != 0 ){
			w->cg_type = 0 ;
			if( -- w->timer0 == 0 ){
				w->routine_3 ++ ;
				pl_char_set( w, 2, 16 ) ;
				return ;
			}
		}
		pl_char_move( w ) ;
	}
}

static void pl00_jtatsu2( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ) pl00_jtatsu_land( w ) ;
	else if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->rate_gy = -0x5000 ;
		pl_char_set( w, 0, 51 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl00_jtatsu3( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ) pl00_jtatsu_land( w ) ;
	else pl_char_move( w ) ;
}

static void pl00_jtatsu_land( PLAYER_WORK *w )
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
static void pl00_shinkuu_hadou( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl00_shinkuu_hadou0,
		pl00_shinkuu_hadou1,
		pl00_shinkuu_hadou2,
		pl00_shinkuu_hadou3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl00_shinkuu_hadou0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 29 ) ;
}

static void pl00_shinkuu_hadou1( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 13, 70 ) ;
	}
	pl_char_move( w ) ;
}

static void pl00_shinkuu_hadou2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_shot_set( w ) ;
	}
}

static void pl00_shinkuu_hadou3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else if( w->cg_end_flag == 0 && w->cg_type != 0 ){
		w->cg_type = 0 ;
		shl00_hadou_set( w, w->atck_level + 2 ) ;
		w->shot_out_cnt ++ ;
	}
}

/*==============================================================*/
/*			Shinkuu Tatsumaki Senpuukyaku						*/
/*==============================================================*/
static void pl00_shinkuu_tatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl00_shinkuu_tatsu0,
		pl00_shinkuu_tatsu1,
		pl00_shinkuu_tatsu2,
		pl00_shinkuu_tatsu3,
		pl00_shinkuu_tatsu4,
		pl00_shinkuu_tatsu5,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl00_shinkuu_tatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0 ;
	w->rate_gx = 0 ;
	w->rate_y = 0x40000 ;
	w->rate_gy = -0x6000 ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 21 ) ;
}

static void pl00_shinkuu_tatsu1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 40, 29 ) ;
	}
	pl_char_move( w ) ;
}

static void pl00_shinkuu_tatsu2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

static void pl00_shinkuu_tatsu3( PLAYER_WORK *w )
{
	if( w->cg_type == 0 ){
		if( !w->jump_flag ){
			shl00_ef_set( w, 0 ) ;
			ef_hop_set( w ) ;
		}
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

static void pl00_shinkuu_tatsu4( PLAYER_WORK *w )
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

static void pl00_shinkuu_tatsu5( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->routine_3 ++ ;
		pl_char_set( w, 2, 28 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl00_chouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl00_chouhatsu0,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl00_chouhatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
	pl_chouhatsu_set( w ) ;
	if( ( random() & 1 ) == 0 ) pl_sound_set( w, 16 ) ;
	else pl_sound_set( w, 17 ) ;
	pl_char_set( w, 2, 30 ) ;
}

/*==============================================================*/
/*			Move 7												*/
/*==============================================================*/
static void pl00_ex( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl00_ex0,
		pl00_ex1,
		pl00_ex2,
		pl00_ex3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl00_ex0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0x60000 ;
	w->rate_y = 0x70000 ;
	w->rate_gx = -0x8000 ;
	w->rate_gy = -0x6000 ;
	pl_spd_dir_set( w ) ;
	pl_char_set( w, 2, 38 ) ;
}

static void pl00_ex1( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_se_set( w ) ;
		ef_hop_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl00_ex2( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( !w->rate_x ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl00_ex3( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->atck_flag = 0 ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 39 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Move 8												*/
/*==============================================================*/
static void pl00_sp8( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl00_sp8_0,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl00_sp8_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
	pl_char_set( w, 2, 31 ) ;
}

/*==============================================================*/
/*			Shin Shoryuken										*/
/*==============================================================*/
static void pl00_shin_shouryu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl00_shin_shouryu0,
		pl00_shin_shouryu1,
		pl00_shin_shouryu2,
		pl00_shin_shouryu3,
		pl00_shin_shouryu4,
		pl_sp_end,
		pl00_shin_shouryu6,
		pl00_shin_shouryu7,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl00_shin_shouryu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_level = 2 ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 32 ) ;
}

static void pl00_shin_shouryu1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 28, 56 ) ;
	}
}

static void pl00_shin_shouryu2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		w->rate_x = -0x80000 ;
		w->rate_gx = 0x8000 ;
		w->rate_y = 0xa0000 ;
		w->rate_gy = -0x6000 ;
		if( w->rl_flag != 0 ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		pl_sa_atck_set( w ) ;
	}
}

static void pl00_shin_shouryu3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		if( w->att_hit_ok != 1 ){
			w->routine_3 = 6 ;
			w->jump_flag = 1 ;
			pl_char_set( w, 2, 34 ) ;
		}
	}
	else if( w->cg_prm == 1 ){
		w->cg_prm = 0 ;
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
	}
	else if( w->cg_prm == 2 ){
		w->cg_prm = 0 ;
		w->att_hit_ok = 0 ;
	}
}

static void pl00_shin_shouryu4( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( !w->rate_x ){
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

static void pl00_shin_shouryu6( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( !w->rate_x ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl00_shin_shouryu7( PLAYER_WORK *w )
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

/****************************************************************/
/*			The throw											*/
/****************************************************************/
void pl00_catch( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl00_catch0,
		pl00_catch1,
		pl00_catch2,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl00_catch0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag ^= 1 ;
	if( w->catch_pk == 0 ) pl_char_set( w, 2, 36 ) ;
	else pl_char_set( w, 2, 37 ) ;
}

static void pl00_catch1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( !w->catch_pk ) pl_catch_set( w, 62 ) ;
		else pl_catch_set( w, 63 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl00_catch2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->rl_flag ^= 1 ;
		pl_nml_set( w ) ;
	}
	else pl_char_move( w ) ;
}
