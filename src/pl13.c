/* Akuma (character 13): his win poses, entrances, normal attacks, special moves, super combos and throw,
   each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl13_def.h"

static void pl13_t3_0( PLAYER_WORK *w ) ;
static void pl13_t3_1( PLAYER_WORK *w ) ;
static void pl13_t3_2( PLAYER_WORK *w ) ;
static void pl13_t3_end( PLAYER_WORK *w ) ;
static void pl13_appear_0( PLAYER_WORK *w ) ;
static void pl13_appear_1( PLAYER_WORK *w ) ;
static void pl13_appear_2( PLAYER_WORK *w ) ;
static void pl13_appear_3( PLAYER_WORK *w ) ;
static void pl13_atck_p0( PLAYER_WORK *w ) ;
static void pl13_atck_p2( PLAYER_WORK *w ) ;
static void pl13_atck_k0( PLAYER_WORK *w ) ;
static void pl13_atck_cp0( PLAYER_WORK *w ) ;
static void pl13_atck_ck0( PLAYER_WORK *w ) ;
static void pl13_kuujin0( PLAYER_WORK *w ) ;
static void pl13_kuujin1( PLAYER_WORK *w ) ;
int pl13_ex_ck( PLAYER_WORK *w ) ;
static int shungoku_ck( PLAYER_WORK *w ) ;
static int tenma_ck( PLAYER_WORK *w ) ;
static int gou_hadou_ck( PLAYER_WORK *w ) ;
static int gou_shouryu_ck( PLAYER_WORK *w ) ;
static int ashura_ck( PLAYER_WORK *w ) ;
static int ashura_k_ck( PLAYER_WORK *w ) ;
static int ashura_b_ck( PLAYER_WORK *w ) ;
static int ashura_bk_ck( PLAYER_WORK *w ) ;
static int shouryu_ck( PLAYER_WORK *w ) ;
static int hyakki_ck( PLAYER_WORK *w ) ;
static int shakunetsu_ck( PLAYER_WORK *w ) ;
static int hadou_ck( PLAYER_WORK *w ) ;
static int tatsu_ck( PLAYER_WORK *w ) ;
static int zenpou_ck( PLAYER_WORK *w ) ;
static int chouhatsu_ck( PLAYER_WORK *w ) ;
static void pl13_shouryu( PLAYER_WORK *w ) ;
static void pl13_shouryu0( PLAYER_WORK *w ) ;
static void pl13_shouryu1( PLAYER_WORK *w ) ;
static void pl13_shouryu2( PLAYER_WORK *w ) ;
static void pl13_shouryu3( PLAYER_WORK *w ) ;
static void pl13_hadou( PLAYER_WORK *w ) ;
static void pl13_hadou0( PLAYER_WORK *w ) ;
static void pl13_hadou1( PLAYER_WORK *w ) ;
static void pl13_tatsu( PLAYER_WORK *w ) ;
static void pl13_tatsu0( PLAYER_WORK *w ) ;
static void pl13_tatsu1( PLAYER_WORK *w ) ;
static void pl13_tatsu2( PLAYER_WORK *w ) ;
static void pl13_tatsu3( PLAYER_WORK *w ) ;
static void pl13_jtatsu( PLAYER_WORK *w ) ;
static void pl13_jtatsu0( PLAYER_WORK *w ) ;
static void pl13_jtatsu1( PLAYER_WORK *w ) ;
static void pl13_jtatsu2( PLAYER_WORK *w ) ;
static void pl13_jtatsu3( PLAYER_WORK *w ) ;
static void pl13_jtatsu_land( PLAYER_WORK *w ) ;
static void pl13_zankuu( PLAYER_WORK *w ) ;
static void pl13_zankuu0( PLAYER_WORK *w ) ;
static void pl13_zankuu1( PLAYER_WORK *w ) ;
static void pl13_zankuu2( PLAYER_WORK *w ) ;
static void pl13_zankuu3( PLAYER_WORK *w ) ;
static void pl13_zankuu_land( PLAYER_WORK *w ) ;
static void pl13_gou_hadou( PLAYER_WORK *w ) ;
static void pl13_gou_hadou0( PLAYER_WORK *w ) ;
static void pl13_gou_hadou1( PLAYER_WORK *w ) ;
static void pl13_gou_hadou2( PLAYER_WORK *w ) ;
static void pl13_gou_hadou3( PLAYER_WORK *w ) ;
static void pl13_ex( PLAYER_WORK *w ) ;
static void pl13_ex0( PLAYER_WORK *w ) ;
static void pl13_gou_shouryu( PLAYER_WORK *w ) ;
static void pl13_gou_shouryu0( PLAYER_WORK *w ) ;
static void pl13_gou_shouryu1( PLAYER_WORK *w ) ;
static void pl13_gou_shouryu2( PLAYER_WORK *w ) ;
static void pl13_gou_shouryu3( PLAYER_WORK *w ) ;
static void pl13_gou_shouryu4( PLAYER_WORK *w ) ;
static void pl13_gou_shouryu5( PLAYER_WORK *w ) ;
static void pl13_ashura( PLAYER_WORK *w ) ;
static void pl13_ashura0( PLAYER_WORK *w ) ;
static void pl13_ashura1( PLAYER_WORK *w ) ;
static void pl13_ashura2( PLAYER_WORK *w ) ;
static void pl13_ashura3( PLAYER_WORK *w ) ;
static void pl13_tenma( PLAYER_WORK *w ) ;
static void pl13_tenma0( PLAYER_WORK *w ) ;
static void pl13_tenma1( PLAYER_WORK *w ) ;
static void pl13_tenma2( PLAYER_WORK *w ) ;
static void pl13_tenma3( PLAYER_WORK *w ) ;
static void pl13_tenma4( PLAYER_WORK *w ) ;
static void pl13_tenma_land( PLAYER_WORK *w ) ;
static void pl13_shakunetsu( PLAYER_WORK *w ) ;
static void pl13_shakunetsu0( PLAYER_WORK *w ) ;
static void pl13_shakunetsu1( PLAYER_WORK *w ) ;
static void pl13_shakunetsu2( PLAYER_WORK *w ) ;
static void pl13_shungoku( PLAYER_WORK *w ) ;
static void pl13_shungoku0( PLAYER_WORK *w ) ;
static void pl13_shungoku1( PLAYER_WORK *w ) ;
static void pl13_shungoku2( PLAYER_WORK *w ) ;
static void pl13_shungoku3( PLAYER_WORK *w ) ;
static void pl13_shungoku_catch( PLAYER_WORK *w ) ;
static void pl13_shungoku_miss( PLAYER_WORK *w ) ;
static void pl13_shungoku4( PLAYER_WORK *w ) ;
static void pl13_shungoku5( PLAYER_WORK *w ) ;
static void pl13_shungoku7( PLAYER_WORK *w ) ;
static void pl13_chouhatsu( PLAYER_WORK *w ) ;
static void pl13_chouhatsu0( PLAYER_WORK *w ) ;
static void pl13_chouhatsu1( PLAYER_WORK *w ) ;
static void pl13_zenpou( PLAYER_WORK *w ) ;
static void pl13_zenpou0( PLAYER_WORK *w ) ;
static void pl13_zenpou1( PLAYER_WORK *w ) ;
static void pl13_hyakki( PLAYER_WORK *w ) ;
static void pl13_hyakki0( PLAYER_WORK *w ) ;
static void pl13_hyakki1( PLAYER_WORK *w ) ;
static void pl13_hyakki2( PLAYER_WORK *w ) ;
static void pl13_hyakki3( PLAYER_WORK *w ) ;
static void pl13_hyakki_p( PLAYER_WORK *w ) ;
static void pl13_hyakki_k( PLAYER_WORK *w ) ;
static void pl13_hyakki4( PLAYER_WORK *w ) ;
static void pl13_hyakki6( PLAYER_WORK *w ) ;
static void pl13_hyakki7( PLAYER_WORK *w ) ;
static void pl13_hyakki9( PLAYER_WORK *w ) ;
static void pl13_hyakki12( PLAYER_WORK *w ) ;
static void pl13_hyakki13( PLAYER_WORK *w ) ;
static void pl13_hyakki14( PLAYER_WORK *w ) ;
static void pl13_hyakki15( PLAYER_WORK *w ) ;
static void pl13_hyakki17( PLAYER_WORK *w ) ;
static void pl13_sp18( PLAYER_WORK *w ) ;
static void pl13_sp18_0( PLAYER_WORK *w ) ;
static void pl13_catch0( PLAYER_WORK *w ) ;
static void pl13_catch1( PLAYER_WORK *w ) ;
static void pl13_catch2( PLAYER_WORK *w ) ;
static void pl13_nml_end( PLAYER_WORK *w ) ;


void pl13_ef_set( PLAYER_WORK *w )
{
	shl13_ef_init( w ) ;
	shl13_ef_set( w, 0 ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl13_t3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl13_t3_0,
		pl13_t3_1,
		pl13_t3_2,
		pl13_t3_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl13_t3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl13_t3_1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by win_no */
static void pl13_t3_2( PLAYER_WORK *w )
{
	static Uint8 tbl[] = { 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3 } ;

	w->routine_3 ++ ;
	pl_char_set( w, 0, tbl[w->win_no] + 44 ) ;
}

static void pl13_t3_end( PLAYER_WORK *w )
{
	pl_act_end( w ) ;
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		shl13_ef_set( w, 2 ) ;
	}
}

/****************************************************************/
/*			The entrances										*/
/****************************************************************/
void pl13_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl13_appear_0,
		pl13_appear_1,
		pl13_appear_2,
		pl13_appear_3,
	} ;
	PLAYER_WORK *em = w->em_w ;	/* not used */

	tbl[w->routine_3]( w ) ;
}

static void pl13_appear_0( PLAYER_WORK *w )
{
	if( w->pl_index == Sys->winner ){
		pl_nml_set( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	pl_char_set( w, 0, 36 ) ;
}

static void pl13_appear_1( PLAYER_WORK *w )
{
	if( Sys->move_stop ) return ;
	else if( w->cg_end_flag < 0 ){
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = 0 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
		w->entrance_flag = 0 ;
		pl_char_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}

/* the other entrance, from step 2 */
static void pl13_appear_2( PLAYER_WORK *w )
{
	if( w->pl_index == Sys->winner ){
		pl_nml_set( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	pl_char_set( w, 0, 80 ) ;
}

static void pl13_appear_3( PLAYER_WORK *w )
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
			shl13_ef_set( w, 3 ) ;
		}
	}
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl13_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl13_atck_p0,
		pl_atck_wait,
		pl13_atck_p2,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl13_atck_k0,
		pl_atck_wait,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl13_atck_cp0,
		pl_atck_wait,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl13_atck_ck0,
		pl_atck_wait,
	} ;
	static void ( *j_tbl[] )( PLAYER_WORK *w ) = {
		pl13_kuujin0,
		pl13_kuujin1,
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
static void pl13_atck_p0( PLAYER_WORK *w )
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
		else if( w->em_dist < 48 ) no = 2 ;
		else no = 3 ;
		break ;
	case 2 :
		if( w->em_dist < 58 ) no = 4 ;
		else no = 5 ;
		break ;
	}
	pl_atck_set( w, no ) ;
}

static void pl13_atck_p2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		if( w->cg_prm != 0 ) pl_move_x( w ) ;
		pl_char_move( w ) ;
	}
}

/* the kicks, near or far */
static void pl13_atck_k0( PLAYER_WORK *w )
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

static void pl13_atck_cp0( PLAYER_WORK *w )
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

static void pl13_atck_ck0( PLAYER_WORK *w )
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

/* Tenma Kuujinkyaku: the kick down from a jump forward, set by pl13_jatck */
static void pl13_kuujin0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_y = -0x4c000 ;
	if( w->rl_flag ) w->rate_x = 0x40000 ;
	else w->rate_x = -0x40000 ;
	w->rate_gx = 0 ;
	w->rate_gy = 0 ;
	pl13_kuujin1( w ) ;
}

static void pl13_kuujin1( PLAYER_WORK *w )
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
void pl13_jatck( PLAYER_WORK *w )
{
	if( w->atck_level == 1 && w->atck_pk && w->dir == 1 && w->atck_sw & KEY_DOWN
	 && w->ground_y + 80 < w->xyz.y.w.h ){
		w->atck_type = 2 ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 5 ;
		w->routine_3 = 0 ;
		pl_char_set( w, 3, 31 ) ;
		return ;
	}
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
void pl13_com_ck( PLAYER_WORK *w )
{
	if( shungoku_ck( w ) ) return ;
	if( tenma_ck( w ) ) return ;
	if( gou_hadou_ck( w ) ) return ;
	if( gou_shouryu_ck( w ) ) return ;
	if( ashura_ck( w ) ) return ;
	if( ashura_k_ck( w ) ) return ;
	if( ashura_b_ck( w ) ) return ;
	if( ashura_bk_ck( w ) ) return ;
	if( shouryu_ck( w ) ) return ;
	if( hyakki_ck( w ) ) return ;
	if( shakunetsu_ck( w ) ) return ;
	if( hadou_ck( w ) ) return ;
	if( tatsu_ck( w ) ) return ;
	if( zenpou_ck( w ) ) return ;
	if( chouhatsu_ck( w ) ) return ;
	if( pl13_ex_ck( w ) ) return ;
}

int pl13_ex_ck( PLAYER_WORK *w )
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

/* Hyakki Shuu */
static int hyakki_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[14] ;

	if( com_623k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 14 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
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

/* Zenpou Tenshin, the roll forward */
static int zenpou_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[13] ;

	if( com_214p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 13 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the taunt */
static int chouhatsu_ck( PLAYER_WORK *w )
{
	if( com_start( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 12 ;
		w->atck_flag = 0 ;
		w->rl_flag = w->rl_waza ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			Whether the special move can be cancelled			*/
/****************************************************************/
int pl13_cancel_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 8 :
	case 15 :
		w->dir = w->rl_flag ^ w->em_dir ;
		if( w->atck_level == 0 ) w->atck_pk = 1 ;
		else w->atck_pk = 0 ;
		w->atck_flag = 0 ;
		return 1 ;
	case 12 :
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
		return pl_gauge3_cancel_ck( w ) ;
	case 6 :
	case 13 :
	case 14 :
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl13_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl13_shouryu,
		pl13_hadou,
		pl13_tatsu,
		pl13_jtatsu,
		pl13_zankuu,
		pl13_gou_hadou,
		pl13_ex,
		pl13_gou_shouryu,
		pl13_ashura,
		pl13_tenma,
		pl13_shakunetsu,
		pl13_shungoku,
		pl13_chouhatsu,
		pl13_zenpou,
		pl13_hyakki,
		pl13_ashura,
		pl13_ashura,
		pl13_ashura,
		pl13_sp18,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Gou Shoryuken										*/
/*==============================================================*/
static void pl13_shouryu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl13_shouryu0,
		pl13_shouryu1,
		pl13_shouryu2,
		pl13_shouryu3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl13_shouryu0( PLAYER_WORK *w )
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

static void pl13_shouryu1( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_se_set( w ) ;
		ef_hop_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl13_shouryu2( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( !w->rate_x ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl13_shouryu3( PLAYER_WORK *w )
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
static void pl13_hadou( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl13_hadou0,
		pl13_hadou1,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl13_hadou0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 6 ) ;
}

static void pl13_hadou1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		shl13_hadou_set( w, 0 ) ;
		w->shot_out_cnt ++ ;
	}
}

/*==============================================================*/
/*			Tatsumaki Zankuukyaku								*/
/*==============================================================*/
static void pl13_tatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl13_tatsu0,
		pl13_tatsu1,
		pl13_tatsu2,
		pl13_tatsu3,
		pl13_nml_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl13_tatsu0( PLAYER_WORK *w )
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
static void pl13_tatsu1( PLAYER_WORK *w )
{
	pl_move_x( w ) ;
	w->xyz.y.l += w->rate_y ;
	if( -- w->timer1 <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 10 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl13_tatsu2( PLAYER_WORK *w )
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

static void pl13_tatsu3( PLAYER_WORK *w )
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
static void pl13_jtatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl13_jtatsu0,
		pl13_jtatsu1,
		pl13_jtatsu2,
		pl13_jtatsu3,
		pl13_nml_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl13_jtatsu0( PLAYER_WORK *w )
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

static void pl13_jtatsu1( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		pl13_jtatsu_land( w ) ;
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

static void pl13_jtatsu2( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		pl13_jtatsu_land( w ) ;
		return ;
	}
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->rate_gy = -0x5000 ;
		pl_char_set( w, 0, 51 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl13_jtatsu3( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl13_jtatsu_land( w ) ;
		return ;
	}
	pl_char_move( w ) ;
}

static void pl13_jtatsu_land( PLAYER_WORK *w )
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
static void pl13_zankuu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl13_zankuu0,
		pl13_zankuu1,
		pl13_zankuu2,
		pl13_zankuu3,
		pl13_nml_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl13_zankuu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_gx = 0 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 18 ) ;
}

static void pl13_zankuu1( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ) pl13_zankuu_land( w ) ;
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 1 ){
			w->routine_3 ++ ;
			shl13_hadou_set( w, 1 ) ;
			w->shot_out_cnt ++ ;
		}
	}
}

static void pl13_zankuu2( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ) pl13_zankuu_land( w ) ;
	else if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->atck_flag = 0 ;
		pl_char_set( w, 0, 51 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl13_zankuu3( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ) pl13_zankuu_land( w ) ;
	else pl_char_move( w ) ;
}

static void pl13_zankuu_land( PLAYER_WORK *w )
{
	pl_floor_set( w ) ;
	pl_land_ef_set( w, 0, 0 ) ;
	w->jump_flag = 0 ;
	w->atck_flag = 0 ;
	w->routine_3 = 4 ;
	pl_char_set( w, 2, w->atck_level + 21 ) ;
}

/*==============================================================*/
/*			Messatsu Gou Hadou									*/
/*==============================================================*/
static void pl13_gou_hadou( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl13_gou_hadou0,
		pl13_gou_hadou1,
		pl13_gou_hadou2,
		pl13_gou_hadou3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl13_gou_hadou0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 24 ) ;
}

static void pl13_gou_hadou1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->timer = 50 ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 30, 48 ) ;
	}
	pl_char_move( w ) ;
}

static void pl13_gou_hadou2( PLAYER_WORK *w )
{
	if( -- w->timer <= 0 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_shot_set( w ) ;
		pl_char_set( w, 2, w->atck_level + 25 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl13_gou_hadou3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		shl13_hadou_set( w, w->atck_level + 5 ) ;
		w->shot_out_cnt ++ ;
	}
}

/*==============================================================*/
/*			The EX												*/
/*==============================================================*/
static void pl13_ex( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl13_ex0,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl13_ex0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 68 ) ;
}

/*==============================================================*/
/*			Messatsu Gou Shoryu									*/
/*==============================================================*/
static void pl13_gou_shouryu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl13_gou_shouryu0,
		pl13_gou_shouryu1,
		pl13_gou_shouryu2,
		pl13_gou_shouryu3,
		pl13_gou_shouryu4,
		pl13_gou_shouryu5,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl13_gou_shouryu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->dir = 1 ;
	w->rate_x = 0x80000 ;
	w->rate_gx = -0x8000 ;
	pl_spd_dir_set( w ) ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 28 ) ;
}

static void pl13_gou_shouryu1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -15, 54 ) ;
	}
	pl_char_move( w ) ;
}

/* the three rises: the first two by cg_type 2, the last by its sign */
static void pl13_gou_shouryu2( PLAYER_WORK *w )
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

static void pl13_gou_shouryu3( PLAYER_WORK *w )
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

static void pl13_gou_shouryu4( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	if( w->rate_y < 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl13_gou_shouryu5( PLAYER_WORK *w )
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
static void pl13_ashura( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl13_ashura0,
		pl13_ashura1,
		pl13_ashura2,
		pl13_ashura3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl13_ashura0( PLAYER_WORK *w )
{
	PL13_LOCAL *lw = PL13_LW( w ) ;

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

static void pl13_ashura1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl13_ashura2( w ) ;
	}
	else {
		w->xyz.x.w.h += w->cg_type ;
		pl_char_move( w ) ;
	}
}

/* the glide, dir's way, until it slows or reaches the screen's edge */
static void pl13_ashura2( PLAYER_WORK *w )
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

static void pl13_ashura3( PLAYER_WORK *w )
{
	if( -- w->timer == 0 ){
		w->rl_flag = w->rl_waza ;
		pl_nml_set( w ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Tenma Gou Zankuu									*/
/*==============================================================*/
static void pl13_tenma( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl13_tenma0,
		pl13_tenma1,
		pl13_tenma2,
		pl13_tenma3,
		pl13_tenma4,
		pl13_nml_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl13_tenma0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->yoke_flag = 1 ;
	w->rate_gx = 0 ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 35 ) ;
}

static void pl13_tenma1( PLAYER_WORK *w )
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

static void pl13_tenma2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		w->timer = 8 ;
		shl13_hadou_set( w, w->atck_level + 8 ) ;
		w->shot_out_cnt ++ ;
	}
}

/* held still for timer's frames, then thrown back up by the shot */
static void pl13_tenma3( PLAYER_WORK *w )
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
		pl_char_move( w ) ;
	}
	else {
		pl_jump_move( w ) ;
		if( pl_land_ck( w ) == 1 ) pl13_tenma_land( w ) ;
		else if( w->cg_end_flag < 0 ){
			w->routine_3 ++ ;
			w->atck_flag = 0 ;
			pl_char_set( w, 0, 51 ) ;
		}
		else pl_char_move( w ) ;
	}
}

static void pl13_tenma4( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ) pl13_tenma_land( w ) ;
}

static void pl13_tenma_land( PLAYER_WORK *w )
{
	w->routine_3 = 5 ;
	pl_floor_set( w ) ;
	w->jump_flag = 0 ;
	pl_land_ef_set( w, 0, 0 ) ;
	pl_char_set( w, 2, 36 ) ;
}

/*==============================================================*/
/*			Shakunetsu Hadouken									*/
/*==============================================================*/
static void pl13_shakunetsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl13_shakunetsu0,
		pl13_shakunetsu1,
		pl13_shakunetsu2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl13_shakunetsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, 37 ) ;
}

static void pl13_shakunetsu1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 38 ) ;
	}
	pl_char_move( w ) ;
}

static void pl13_shakunetsu2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		shl13_hadou_set( w, w->atck_level + 2 ) ;
		w->shot_out_cnt ++ ;
	}
}

/*==============================================================*/
/*			Shun Goku Satsu										*/
/*==============================================================*/
static void pl13_shungoku( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl13_shungoku0,
		pl13_shungoku1,
		pl13_shungoku2,
		pl13_shungoku3,
		pl13_shungoku4,
		pl13_shungoku5,
		pl_sp_end,
		pl13_shungoku7,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl13_shungoku0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->dir = w->rl_flag ;
	w->atck_flag = 0 ;
	w->atck_level = 2 ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 41 ) ;
}

static void pl13_shungoku1( PLAYER_WORK *w )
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

static void pl13_shungoku2( PLAYER_WORK *w )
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
static void pl13_shungoku3( PLAYER_WORK *w )
{
	if( -- w->timer1 == 0 ) pl13_shungoku_miss( w ) ;
	else if( w->timer == 0 ){
		pl_move_x( w ) ;
		if( ( w->dir == 0 && w->kabe_flag == 1 ) || ( w->dir == 1 && w->kabe_flag == 2 ) ) pl13_shungoku_miss( w ) ;
		else if( pl_catch_ck( w, 83 ) == 1 ) pl13_shungoku_catch( w ) ;
		else pl_char_move( w ) ;
	}
	else w->timer -- ;
}

static void pl13_shungoku_catch( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer1 = 30 ;
	pl_char_set( w, 2, 42 ) ;
	pl_catch_em_set( w ) ;
	pl_catch_voice_set( w ) ;
}

static void pl13_shungoku_miss( PLAYER_WORK *w )
{
	w->routine_3 = 7 ;
	w->timer = 8 ;
	pl_land_se_set( w ) ;
	pl_char_set( w, 0, 0 ) ;
}

/* the screen goes dark */
static void pl13_shungoku4( PLAYER_WORK *w )
{
	if( -- w->timer1 == 0 ){
		w->routine_3 ++ ;
		w->timer1 = 60 ;
		pl_disp_off( ) ;
		pl_char_move( w ) ;
	}
}

/* the hits in the dark, then the last one */
static void pl13_shungoku5( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	Sint16 x ;

	if( -- w->timer1 == 0 ){
		w->routine_3 ++ ;
#ifndef CVS2_REV2
		shl13_ef_set( w, 1 ) ;
#endif
		pl_char_move( w ) ;
		em->down_flag = 1 ;
		x = -( random() & 31 ) - 48 ;
		ef_at_set( w, x, +32 + ( random() & 31 ) ) ;	/* +32 in a register of its own */
		pl_catch_last_set( w, 83 ) ;
		pl_disp_on( em ) ;
		if( em->vitality < 0 ){
#ifdef CVS2_REV2
			shl13_ef_set( w, 5 ) ;
#endif
			w->routine_0 = PL_FIGHT ;
			w->routine_1 = 4 ;
			w->routine_2 = 2 ;
			w->routine_3 = 3 ;
			pl_char_set( w, 2, 43 ) ;
			shl13_ef_set( w, 4 ) ;
		}
		else {
#ifdef CVS2_REV2
			shl13_ef_set( w, 1 ) ;
#endif
			pl_sound_set( w, 18 ) ;
		}
	}
	else {
		w->timer ++ ;
		if( !( w->timer & 3 ) ){
			x = -( random() & 31 ) - 48 ;
			ef_at_set( w, x, +32 + ( random() & 31 ) ) ;
			pl_catch_hit_set( w, ( Sint16 )( ( random() & 1 ) + 89 ) ) ;
		}
	}
}

static void pl13_shungoku7( PLAYER_WORK *w )
{
	if( -- w->timer == 0 ) pl_nml_set( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl13_chouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl13_chouhatsu0,
		pl13_chouhatsu1,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl13_chouhatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->stand_flag = 0 ;
	w->atck_flag = 0 ;
	pl_chouhatsu_set( w ) ;
	pl_char_set( w, 2, 44 ) ;
}

static void pl13_chouhatsu1( PLAYER_WORK *w )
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
/*			Zenpou Tenshin										*/
/*==============================================================*/
static void pl13_zenpou( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl13_zenpou0,
		pl13_zenpou1,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl13_zenpou0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->orig_cancel_ng = 1 ;
	if( w->rl_flag == 0 ) w->rate_x = -0x40000 ;
	else w->rate_x = 0x40000 ;
	w->rate_gx = 0 ;
	pl_char_set( w, 2, w->atck_level + 70 ) ;
}

static void pl13_zenpou1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		if( w->cg_type == 0 ) pl_move_x( w ) ;
		pl_char_move( w ) ;
	}
}

/*==============================================================*/
/*			Hyakki Shuu, and what follows it: a punch	(Gozan)	*/
/*			or a kick (Gojin), or a throw by either button		*/
/*==============================================================*/
static void pl13_hyakki( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl13_hyakki0,
		pl13_hyakki1,
		pl13_hyakki2,
		pl13_hyakki3,
		pl13_hyakki4,
		pl13_nml_end,
		pl13_hyakki6,
		pl13_hyakki7,
		pl13_nml_end,
		pl13_hyakki9,
		pl_sp_end,
		pl_sp_end,
		pl13_hyakki12,
		pl13_hyakki13,
		pl13_hyakki14,
		pl13_hyakki15,
		pl_sp_end,
		pl13_hyakki17,
		pl13_nml_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl13_hyakki0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->stand_flag = 0 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, 46 ) ;
}

/* the leap, by the button's strength */
static void pl13_hyakki1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->jump_flag = 1 ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0x20000 ;
			break ;
		case 1 :
			w->rate_x = 0x30000 ;
			break ;
		case 2 :
			w->rate_x = 0x40000 ;
			break ;
		}
		w->rate_gx = 0 ;
		w->rate_y = 0x70000 ;
		w->rate_gy = -0x5800 ;
		pl_spd_dir_set( w ) ;
	}
}

static void pl13_hyakki2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
	}
	pl_move( w ) ;
}

/* a slide on landing, or a button on the way down */
static void pl13_hyakki3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		w->stand_flag = 1 ;
		pl_floor_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		w->atck_flag = 1 ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0x30000 ;
			w->rate_gx = -0x3800 ;
			break ;
		case 1 :
			w->rate_x = 0x30000 ;
			w->rate_gx = -0x4800 ;
			break ;
		case 2 :
			w->rate_x = 0x30000 ;
			w->rate_gx = -0x5800 ;
			break ;
		}
		pl_spd_dir_set( w ) ;
		pl_char_set( w, 2, w->atck_level + 50 ) ;
	}
	else if( w->rate_y < 0 && !w->cpu_flag ){
		if( w->rl_sw.on & KEY_PUNCH ) pl13_hyakki_p( w ) ;
		else if( w->rl_sw.on & KEY_KICK ) pl13_hyakki_k( w ) ;
	}
}

/* a punch: the throw if the opponent stands near, else Hyakki Gozan */
static void pl13_hyakki_p( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->rl_sw.now & ( KEY_FORWARD | KEY_BACK ) && !em->kabe_flag && pl_catch_stand_ck( w, w->atck_level + 113 ) == 1 ){
		pl_catch_em_set( w ) ;
		pl_catch_voice_set( w ) ;
		w->routine_3 = 6 ;
		w->rate_y = 0x40000 ;
		w->rate_gy = -0x5800 ;
		w->rate_gx = 0 ;
		w->rate_x = 0x20000 ;
		pl_spd_dir_set( w ) ;
		pl_char_set( w, 2, 47 ) ;
		pl_catch_pos_set( w ) ;
	}
	else {
		w->routine_3 = 17 ;
		w->atck_flag = 1 ;
		pl_char_set( w, 2, w->atck_level + 63 ) ;
	}
}

/* a kick: the throw if the opponent stands near, else Hyakki Gojin */
static void pl13_hyakki_k( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->rl_sw.now & ( KEY_FORWARD | KEY_BACK ) && !em->kabe_flag && pl_catch_stand_ck( w, w->atck_level + 116 ) == 1 ){
		pl_catch_em_set( w ) ;
		pl_catch_voice_set( w ) ;
		w->routine_3 = 12 ;
		w->rate_y = 0x58000 ;
		w->rate_gy = -0x1800 ;
		w->rate_gx = 0 ;
		w->rate_x = 0x20000 ;
		pl_spd_dir_set( w ) ;
		pl_char_set( w, 2, 60 ) ;
		pl_catch_pos_set( w ) ;
	}
	else {
		w->routine_3 = 9 ;
		w->atck_flag = 1 ;
		pl_char_set( w, 2, w->atck_level + 55 ) ;
	}
}

/* the slide, until it stops */
static void pl13_hyakki4( PLAYER_WORK *w )
{
	if( !w->cg_type ) pl_char_move( w ) ;
	pl_move_x( w ) ;
	if( w->rate_gx < 0 ){
		if( w->rate_x < 0 ){
			w->routine_3 ++ ;
			w->cg_ctr = 1 ;
			pl_char_set( w, 2, 53 ) ;
		}
	}
	else if( w->rate_x > 0 ){
		w->routine_3 ++ ;
		w->cg_ctr = 1 ;
		pl_char_set( w, 2, 53 ) ;
	}
}

/* the punch's throw */
static void pl13_hyakki6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		pl_move( w ) ;
		if( pl_land_ck( w ) == 1 ){
			w->routine_3 ++ ;
			w->jump_flag = 0 ;
			pl_floor_set( w ) ;
#ifdef CVS2_REV2
			ef_slam_set( w, 0, 0 ) ;
#else
			pl_land_ef_set( w, 0, 0 ) ;
#endif
			pl_land_se_set( w ) ;
			pl_catch_hit_set( w, w->atck_level + 113 ) ;
			pl_char_set( w, 2, 48 ) ;
		}
		pl_catch_move( w ) ;
	}
	else pl_catch_pos_set( w ) ;
}

static void pl13_hyakki7( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		em->down_flag = 1 ;
		pl_catch_set( w, 120 ) ;
		pl_char_set( w, 2, 54 ) ;
	}
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		if( Sys->slow_cnt == 0 ){
			Sys->slow_cnt = 10 ;
			Sys->slow_timer = 2 ;
			Sys->slow_wait = 2 ;
		}
	}
	pl_catch_move( w ) ;
}

/* Hyakki Gojin's landing */
static void pl13_hyakki9( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		w->rate_x = 0x20000 ;
		switch( w->atck_level ){
		case 0 :
			w->rate_gx = -0x2800 ;
			break ;
		case 1 :
			w->rate_gx = -0x3800 ;
			break ;
		case 2 :
			w->rate_gx = -0x4800 ;
			break ;
		}
		pl_spd_dir_set( w ) ;
		pl_char_set( w, 2, 58 ) ;
	}
}

/* the kick's throw */
static void pl13_hyakki12( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->rl_flag = w->rl_flag ^ 1 ;
	}
	pl_catch_move( w ) ;
}

static void pl13_hyakki13( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		w->rate_y = 0 ;
		w->rate_gy = -0x9000 ;
		pl_char_set( w, 2, 61 ) ;
	}
	else pl_char_move( w ) ;
	pl_catch_move( w ) ;
}

static void pl13_hyakki14( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
#ifdef CVS2_REV2
		ef_slam_set( w, 0, 0 ) ;
#else
		pl_land_ef_set( w, 0, 0 ) ;
#endif
		pl_land_se_set( w ) ;
		pl_catch_hit_set( w, w->atck_level + 116 ) ;
		pl_char_set( w, 2, 62 ) ;
	}
	else pl_char_move( w ) ;
	pl_catch_move( w ) ;
}

static void pl13_hyakki15( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		em->down_flag = 1 ;
		pl_catch_set( w, 119 ) ;
		em->muteki_flag = 1 ;
	}
	pl_catch_move( w ) ;
}

/* Hyakki Gozan's landing */
static void pl13_hyakki17( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_land_se_set( w ) ;
		pl_char_set( w, 2, 66 ) ;
	}
}

/*==============================================================*/
/*			Move 18: a pose										*/
/*==============================================================*/
static void pl13_sp18( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl13_sp18_0,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl13_sp18_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
	pl_char_set( w, 2, 69 ) ;
}

/****************************************************************/
/*			The throw											*/
/****************************************************************/
void pl13_catch( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl13_catch0,
		pl13_catch1,
		pl13_catch2,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

/* by catch_pk: 0 the punch's, else the kick's */
static void pl13_catch0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( !w->catch_pk ){
		w->rl_flag ^= 1 ;
		pl_char_set( w, 2, 45 ) ;
	}
	else {
		w->rl_flag ^= 1 ;
		pl_char_set( w, 2, 67 ) ;
	}
}

static void pl13_catch1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( !w->catch_pk ) pl_catch_set( w, 62 ) ;
		else pl_catch_set( w, 63 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl13_catch2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->rl_flag ^= 1 ;
		pl_nml_set( w ) ;
	}
	else pl_char_move( w ) ;
}

/* the end of a move in the air: crouched once its frames are done */
static void pl13_nml_end( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_crouch_set( w ) ;
	else pl_char_move( w ) ;
}
