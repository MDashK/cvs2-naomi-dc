/* Kyo Kusanagi (character 16): his win poses, entrances, normal attacks, special moves, super combos
   and throw, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl16_def.h"

static void pl16_t3_0( PLAYER_WORK *w ) ;
static void pl16_t3_1( PLAYER_WORK *w ) ;
static void pl16_t3_2( PLAYER_WORK *w ) ;
static void pl16_t3_end( PLAYER_WORK *w ) ;
static void pl16_appear_0( PLAYER_WORK *w ) ;
static void pl16_appear_1( PLAYER_WORK *w ) ;
static void pl16_appear00_0( PLAYER_WORK *w ) ;
static void pl16_appear00_1( PLAYER_WORK *w ) ;
static void pl16_appear00_2( PLAYER_WORK *w ) ;
static void pl16_appear00_3( PLAYER_WORK *w ) ;
static void pl16_appear17_0( PLAYER_WORK *w ) ;
static void pl16_appear17_1( PLAYER_WORK *w ) ;
static void pl16_appear17_2( PLAYER_WORK *w ) ;
static void pl16_appear17_3( PLAYER_WORK *w ) ;
static void pl16_appear17_4( PLAYER_WORK *w ) ;
static void pl16_atck_p0( PLAYER_WORK *w ) ;
static void pl16_atck_k0( PLAYER_WORK *w ) ;
static void pl16_atck_cp0( PLAYER_WORK *w ) ;
static void pl16_atck_ck0( PLAYER_WORK *w ) ;
static void pl16_atck_j0( PLAYER_WORK *w ) ;
int pl16_ex_ck( PLAYER_WORK *w ) ;
static int orochinagi_ck( PLAYER_WORK *w ) ;
static int sa6_ck( PLAYER_WORK *w ) ;
static int kototsuki_ck( PLAYER_WORK *w ) ;
static int oniyaki_ck( PLAYER_WORK *w ) ;
static int sp2_ck( PLAYER_WORK *w ) ;
static int sp8_ck( PLAYER_WORK *w ) ;
static int kai_ck( PLAYER_WORK *w ) ;
static int aragami_next_ck( PLAYER_WORK *w ) ;
static int dokugami_next_ck( PLAYER_WORK *w ) ;
static int aragami_ck( PLAYER_WORK *w ) ;
static int chouhatsu_ck( PLAYER_WORK *w ) ;
static void pl16_chouhatsu( PLAYER_WORK *w ) ;
static void pl16_chouhatsu0( PLAYER_WORK *w ) ;
static void pl16_chouhatsu1( PLAYER_WORK *w ) ;
static void pl16_chouhatsu2( PLAYER_WORK *w ) ;
static void pl16_oniyaki( PLAYER_WORK *w ) ;
static void pl16_oniyaki0( PLAYER_WORK *w ) ;
static void pl16_oniyaki1( PLAYER_WORK *w ) ;
static void pl16_oniyaki2( PLAYER_WORK *w ) ;
static void pl16_oniyaki3( PLAYER_WORK *w ) ;
static void pl16_sp2( PLAYER_WORK *w ) ;
static void pl16_sp2_0( PLAYER_WORK *w ) ;
static void pl16_sp2_1( PLAYER_WORK *w ) ;
static void pl16_sp2_2( PLAYER_WORK *w ) ;
static void pl16_sp2_3( PLAYER_WORK *w ) ;
static void pl16_aragami( PLAYER_WORK *w ) ;
static void pl16_aragami0( PLAYER_WORK *w ) ;
static void pl16_aragami1( PLAYER_WORK *w ) ;
static void pl16_aragami2( PLAYER_WORK *w ) ;
static void pl16_aragami3( PLAYER_WORK *w ) ;
static void pl16_aragami4( PLAYER_WORK *w ) ;
static void pl16_aragami5( PLAYER_WORK *w ) ;
static void pl16_aragami6( PLAYER_WORK *w ) ;
static void pl16_kototsuki( PLAYER_WORK *w ) ;
static void pl16_kototsuki0( PLAYER_WORK *w ) ;
static void pl16_kototsuki1( PLAYER_WORK *w ) ;
static void pl16_kototsuki2( PLAYER_WORK *w ) ;
static void pl16_kototsuki4( PLAYER_WORK *w ) ;
static void pl16_kototsuki5( PLAYER_WORK *w ) ;
static void pl16_kototsuki6( PLAYER_WORK *w ) ;
static void pl16_kototsuki7( PLAYER_WORK *w ) ;
static void pl16_orochinagi( PLAYER_WORK *w ) ;
static void pl16_orochinagi0( PLAYER_WORK *w ) ;
static void pl16_orochinagi1( PLAYER_WORK *w ) ;
static void pl16_orochinagi2( PLAYER_WORK *w ) ;
static void pl16_orochinagi3( PLAYER_WORK *w ) ;
static void pl16_orochinagi4( PLAYER_WORK *w ) ;
static void pl16_orochinagi5( PLAYER_WORK *w ) ;
static void pl16_sa6( PLAYER_WORK *w ) ;
static void pl16_sa6_0( PLAYER_WORK *w ) ;
static void pl16_sa6_1( PLAYER_WORK *w ) ;
static void pl16_sa6_2( PLAYER_WORK *w ) ;
static void pl16_sa6_3( PLAYER_WORK *w ) ;
static void pl16_sa6_4( PLAYER_WORK *w ) ;
static void pl16_sa6_5( PLAYER_WORK *w ) ;
static void pl16_sa6_6( PLAYER_WORK *w ) ;
static void pl16_sa6_7( PLAYER_WORK *w ) ;
static void pl16_sa6_8( PLAYER_WORK *w ) ;
static void pl16_sa6_9( PLAYER_WORK *w ) ;
static void pl16_sa6_10( PLAYER_WORK *w ) ;
static void pl16_sa6_12( PLAYER_WORK *w ) ;
static void pl16_sp7( PLAYER_WORK *w ) ;
static void pl16_sp7_0( PLAYER_WORK *w ) ;
static void pl16_sp7_1( PLAYER_WORK *w ) ;
static void pl16_sp8( PLAYER_WORK *w ) ;
static void pl16_sp8_0( PLAYER_WORK *w ) ;
static void pl16_sp8_1( PLAYER_WORK *w ) ;
static void pl16_sp8_2( PLAYER_WORK *w ) ;
static void pl16_sp8_3( PLAYER_WORK *w ) ;
static void pl16_sp8_4( PLAYER_WORK *w ) ;
static void pl16_sp8_5( PLAYER_WORK *w ) ;
static void pl16_sp8_6( PLAYER_WORK *w ) ;
static void pl16_kai( PLAYER_WORK *w ) ;
static void kai_next_ck( PLAYER_WORK *w ) ;
static void pl16_kai0( PLAYER_WORK *w ) ;
static void pl16_kai1( PLAYER_WORK *w ) ;
static void pl16_kai2( PLAYER_WORK *w ) ;
static void pl16_kai3( PLAYER_WORK *w ) ;
static void pl16_kai4( PLAYER_WORK *w ) ;
static void pl16_ex( PLAYER_WORK *w ) ;
static void pl16_ex0( PLAYER_WORK *w ) ;
static void pl16_ex1( PLAYER_WORK *w ) ;
static void pl16_ex2( PLAYER_WORK *w ) ;
static void pl16_ex3( PLAYER_WORK *w ) ;
static void pl16_dokugami( PLAYER_WORK *w ) ;
static void pl16_dokugami0( PLAYER_WORK *w ) ;
static void pl16_dokugami1( PLAYER_WORK *w ) ;
static void pl16_dokugami2( PLAYER_WORK *w ) ;
static void pl16_dokugami3( PLAYER_WORK *w ) ;
static void pl16_dokugami4( PLAYER_WORK *w ) ;
static void pl16_dokugami5( PLAYER_WORK *w ) ;
static void pl16_catch0( PLAYER_WORK *w ) ;
static void pl16_catch1( PLAYER_WORK *w ) ;
static void pl16_catch2( PLAYER_WORK *w ) ;
static void pl16_jcatch0( PLAYER_WORK *w ) ;
static void pl16_jcatch1( PLAYER_WORK *w ) ;


void pl16_ef_set( PLAYER_WORK *w )
{
	shl16_ef_init( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl16_t3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl16_t3_0,
		pl16_t3_1,
		pl16_t3_2,
		pl16_t3_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl16_t3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl16_t3_1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by win_no; poses 1, 3 and 5 with his flames */
static void pl16_t3_2( PLAYER_WORK *w )
{
	static Uint8 tbl[] = { 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3 } ;

	w->routine_3 ++ ;
	switch( w->win_no ){
	case 1 :
	case 3 :
	case 5 :
		shl16_ef_set( w, 6 ) ;
		break ;
	}
	pl_char_set( w, 0, tbl[w->win_no] + 44 ) ;
}

static void pl16_t3_end( PLAYER_WORK *w )
{
	pl_act_end( w ) ;
}

/****************************************************************/
/*			The entrances: against Ryu and Iori his own			*/
/****************************************************************/
void pl16_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl16_appear_0,
		pl16_appear_1,
	} ;
	static void ( *tbl00[] )( PLAYER_WORK *w ) = {
		pl16_appear00_0,
		pl16_appear00_1,
		pl16_appear00_2,
		pl16_appear00_3,
	} ;
	static void ( *tbl17[] )( PLAYER_WORK *w ) = {
		pl16_appear17_0,
		pl16_appear17_1,
		pl16_appear17_2,
		pl16_appear17_3,
		pl16_appear17_4,
	} ;
	PLAYER_WORK *em = w->em_w ;

	if( em->pl_type == PL_RYU ) tbl00[w->routine_3]( w ) ;
	else if( em->pl_type == PL_IORI ) tbl17[w->routine_3]( w ) ;
	else tbl[w->routine_3]( w ) ;
}

static void pl16_appear_0( PLAYER_WORK *w )
{
	if( w->pl_index == Sys->winner ){
		pl_nml_set( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	shl16_ef_set( w, 7 ) ;
	pl_char_set( w, 0, 36 ) ;
}

static void pl16_appear_1( PLAYER_WORK *w )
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

/* against Ryu */
static void pl16_appear00_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	shl16_ef_set( w, 6 ) ;
	pl_char_set( w, 0, 82 ) ;
}

static void pl16_appear00_1( PLAYER_WORK *w )
{
	if( Sys->move_stop ) return ;
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		pl_voice_set( w, 2 ) ;
		w->timer = 163 ;
	}
	pl_char_move( w ) ;
}

static void pl16_appear00_2( PLAYER_WORK *w )
{
	if( -- w->timer <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 83 ) ;
	}
	pl_char_move( w ) ;
}

static void pl16_appear00_3( PLAYER_WORK *w )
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

/* against Iori: a word, then he waits for Iori's step 4 */
static void pl16_appear17_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	shl16_ef_set( w, 6 ) ;
	pl_char_set( w, 0, 80 ) ;
}

static void pl16_appear17_1( PLAYER_WORK *w )
{
	if( Sys->move_stop ) return ;
	else if( w->cg_prm ){
		w->routine_3 ++ ;
		w->timer = pl_voice_set( w, 3 ) ;
	}
	pl_char_move( w ) ;
}

static void pl16_appear17_2( PLAYER_WORK *w )
{
	if( -- w->timer <= 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl16_appear17_3( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->routine_3 == 4 ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 81 ) ;
	}
}

static void pl16_appear17_4( PLAYER_WORK *w )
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
void pl16_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl16_atck_p0,
		pl_atck_wait,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl16_atck_k0,
		pl_atck_wait,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl16_atck_cp0,
		pl_atck_wait,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl16_atck_ck0,
		pl_atck_wait,
	} ;
	static void ( *j_tbl[] )( PLAYER_WORK *w ) = {
		pl16_atck_j0,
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
	else j_tbl[w->routine_3]( w ) ;
}

/* the punches, near or far; forward and the heavy punch, its own */
static void pl16_atck_p0( PLAYER_WORK *w )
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
		if( w->atck_sw & KEY_FORWARD ) no = 33 ;
		else if( w->em_dist < 58 ) no = 4 ;
		else no = 5 ;
		break ;
	}
	pl_atck_set( w, no ) ;
}

/* the kicks, near or far; forward and the middle kick, its own */
static void pl16_atck_k0( PLAYER_WORK *w )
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
		if( w->em_dist < 52 ) no = 10 ;
		else no = 11 ;
		break ;
	}
	pl_atck_set( w, no ) ;
}

static void pl16_atck_cp0( PLAYER_WORK *w )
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

/* the crouching kicks; forward and the heavy kick, its own */
static void pl16_atck_ck0( PLAYER_WORK *w )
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
		if( w->atck_sw & KEY_FORWARD ) pl_atck_set( w, 31 ) ;
		else pl_atck_set( w, 17 ) ;
		break ;
	}
}

/* the heavy punch down from a jump straight up, set by pl16_jatck */
static void pl16_atck_j0( PLAYER_WORK *w )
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
void pl16_jatck( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	if( w->atck_level == 2 && !w->atck_pk && w->atck_sw & KEY_DOWN ){
		w->atck_type = 2 ;
		w->att_hit_ok = 0 ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 5 ;
		w->routine_3 = 0 ;
		pl_atck_set( w, 32 ) ;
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
void pl16_com_ck( PLAYER_WORK *w )
{
	if( orochinagi_ck( w ) ) return ;
	if( sa6_ck( w ) ) return ;
	if( kototsuki_ck( w ) ) return ;
	if( oniyaki_ck( w ) ) return ;
	if( sp8_ck( w ) ) return ;
	if( sp2_ck( w ) ) return ;
	if( kai_ck( w ) ) return ;
	if( dokugami_next_ck( w ) ) return ;
	if( aragami_next_ck( w ) ) return ;
	if( aragami_ck( w ) ) return ;
	if( chouhatsu_ck( w ) ) return ;
	if( pl16_ex_ck( w ) ) return ;
}

int pl16_ex_ck( PLAYER_WORK *w )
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

/****************************************************************/
/*			Whether the special move can be cancelled			*/
/****************************************************************/
int pl16_cancel_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 0 :
		w->atck_flag = 0 ;
	case 1 :
	case 4 :
	case 8 :
	case 9 :
	case 2 :
	case 3 :
		return 1 ;
	default :
		break ;
	case 6 :
	case 5 :
		if( w->shot_out_cnt == 0 ) return pl_gauge_cancel_ck( w ) ;
		break ;
	case 7 :
		w->pl_sp_kind = 3 ;
		return 1 ;
	}
	return 0 ;
}

/* Ura 108 Shiki Orochinagi */
static int orochinagi_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( com_214123p( w, cw ) == 1 && !w->shot_out_cnt && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the super combo by 236236 and a punch */
static int sa6_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( com_236236p( w, cw ) == 1 && !w->shot_out_cnt && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 212 Shiki Kototsuki You */
static int kototsuki_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( com_63214k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->atck_flag = 1 ;
		w->rl_flag = w->rl_waza ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 100 Shiki Oniyaki */
static int oniyaki_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( com_623p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the move by 421 and a kick */
static int sp2_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( com_421k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the move by 623 and a kick */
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

/* 75 Shiki Kai */
static int kai_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[9] ;

	if( com_236k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 9 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Aragami's next: by 236 and a punch, or by 63214 and a punch */
static int aragami_next_ck( PLAYER_WORK *w )
{
	PL16_LOCAL *lw = PL16_LW( w ) ;
	COM_WORK *cw = &w->com_w[3] ;
	COM_WORK *cw2 = &w->com_w[15] ;

	if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 7 && !lw->next_no && !lw->next_cnt
	 && w->pl_sp_kind == 3 ){
		cw->face_flag = 1 ;
		cw2->face_flag = 1 ;
		if( com_236p( w, cw ) == 1 ){
			lw->next_no = 1 ;
			pl_sp_start_p( w, cw ) ;
		}
		else if( com_63214p( w, cw2 ) == 1 ){
			lw->next_no = -1 ;
			pl_sp_start_p( w, cw2 ) ;
		}
	}
	return 0 ;
}

/* the Dokugami's next, by 63214 and a punch */
static int dokugami_next_ck( PLAYER_WORK *w )
{
	PL16_LOCAL *lw = PL16_LW( w ) ;
	COM_WORK *cw = &w->com_w[15] ;

	if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 7 && !lw->next_no && !lw->next_cnt
	 && w->pl_sp_kind == 11 ){
		cw->face_flag = 1 ;
		if( com_63214p( w, cw ) == 1 ){
			lw->next_no = 1 ;
			pl_sp_start_p( w, cw ) ;
		}
	}
	return 0 ;
}

/* 114 Shiki Aragami, or with the heavy punch 115 Shiki Dokugami */
static int aragami_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( com_236p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		if( w->atck_level == 2 ) w->pl_sp_kind = 11 ;
		return 1 ;
	}
	return 0 ;
}

/* the taunt */
static int chouhatsu_ck( PLAYER_WORK *w )
{
	if( com_start( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->atck_flag = 0 ;
		w->rl_flag = w->rl_waza ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl16_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl16_chouhatsu,
		pl16_oniyaki,
		pl16_sp2,
		pl16_aragami,
		pl16_kototsuki,
		pl16_orochinagi,
		pl16_sa6,
		pl16_sp7,
		pl16_sp8,
		pl16_kai,
		pl16_ex,
		pl16_dokugami,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl16_chouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl16_chouhatsu0,
		pl16_chouhatsu1,
		pl16_chouhatsu2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl16_chouhatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
	pl_chouhatsu_set( w ) ;
	if( !( random() & 1 ) ){
		pl_sound_set( w, 16 ) ;
		w->timer = 81 ;
	}
	else {
		pl_sound_set( w, 17 ) ;
		w->timer = 47 ;
	}
	pl_char_set( w, 2, 0 ) ;
}

static void pl16_chouhatsu1( PLAYER_WORK *w )
{
	if( -- w->timer == 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl16_chouhatsu2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 81 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			100 Shiki Oniyaki									*/
/*==============================================================*/
static void pl16_oniyaki( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl16_oniyaki0,
		pl16_oniyaki1,
		pl16_oniyaki2,
		pl16_oniyaki3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl16_oniyaki0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x10000 ;
		w->rate_y = 0x50000 ;
		break ;
	case 1 :
		w->rate_x = 0x18000 ;
		w->rate_y = 0x70000 ;
		break ;
	case 2 :
		w->rate_x = 0x20000 ;
		w->rate_y = 0x90000 ;
		break ;
	}
	w->rate_gx = -0x2000 ;
	w->rate_gy = -0x6000 ;
	pl_spd_dir_set( w ) ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 1 ) ;
	pl_step_move( w ) ;
	ef_dir_set( w, w->rl_flag ) ;
}

static void pl16_oniyaki1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm != 0 ){
		if( w->rl_flag == 0 ) w->xyz.x.w.h -= w->cg_prm ;
		else w->xyz.x.w.h += w->cg_prm ;
		w->cg_prm = 0 ;
	}
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_hop_set( w ) ;
		pl_jump_se_set( w ) ;
	}
	else if( w->cg_type == 2 ){
		w->cg_type = 1 ;
		shl16_ef_set( w, 0 ) ;
	}
}

static void pl16_oniyaki2( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( !w->rate_x ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl16_oniyaki3( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	pl_char_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->atck_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 4 ) ;
	}
}

/*==============================================================*/
/*			The jumping kick by 421								*/
/*==============================================================*/
static void pl16_sp2( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl16_sp2_0,
		pl16_sp2_1,
		pl16_sp2_2,
		pl16_sp2_3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl16_sp2_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->jump_flag = 1 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 7 ) ;
	ef_dir_set( w, w->rl_flag ) ;
	pl_jump_se_set( w ) ;
}

static void pl16_sp2_1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->rate_gy = -0x8000 ;
		w->rate_gx = 0 ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0x28000 ;
			w->rate_y = 0x80000 ;
			break ;
		case 1 :
			w->rate_x = 0x2c000 ;
			w->rate_y = 0x90000 ;
			break ;
		case 2 :
			w->rate_x = 0x30000 ;
			w->rate_y = 0xa0000 ;
			break ;
		}
		pl_spd_dir_set( w ) ;
	}
}

static void pl16_sp2_2( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 10 ) ;
	}
	else {
		pl_move_x( w ) ;
		pl_char_move( w ) ;
	}
}

static void pl16_sp2_3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_crouch_set( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			114 Shiki Aragami and its next moves				*/
/*==============================================================*/
static void pl16_aragami( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl16_aragami0,
		pl16_aragami1,
		pl16_aragami2,
		pl16_aragami3,
		pl16_aragami4,
		pl16_aragami5,
		pl16_aragami6,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl16_aragami0( PLAYER_WORK *w )
{
	PL16_LOCAL *lw = PL16_LW( w ) ;

	w->routine_3 ++ ;
	lw->next_no = 0 ;
	lw->next_cnt = 0 ;
	w->rate_x = 0x6c000 ;
	w->rate_gx = 0 ;
	pl_spd_dir_set( w ) ;
	pl_atck_gauge_add( w, 4 ) ;
	ef_follow_set( w, 16 ) ;
	pl_char_set( w, 2, w->atck_level + 13 ) ;
}

/* the Aragami: its next move once aragami_next_ck has read one */
static void pl16_aragami1( PLAYER_WORK *w )
{
	PL16_LOCAL *lw = PL16_LW( w ) ;

	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		pl_char_move( w ) ;
		pl_step_move( w ) ;
		if( w->cg_type == 1 ) pl_move_x( w ) ;
		if( w->cg_type == -1 ){
			switch( lw->next_no ){
			case 1 :
				w->routine_3 = 2 ;
				lw->next_no = 0 ;
				lw->next_cnt ++ ;
				pl_char_set( w, 2, w->atck_level + 16 ) ;
				if( w->rl_flag == 0 ) w->xyz.x.w.h -= 10 ;
				else w->xyz.x.w.h += 10 ;
				pl_sound_set( w, 33 ) ;
				break ;
			case -1 :
				w->routine_3 = 3 ;
				lw->next_no = 0 ;
				lw->next_cnt ++ ;
				pl_char_set( w, 2, w->atck_level + 19 ) ;
				pl_sound_set( w, 32 ) ;
				break ;
			}
		}
	}
}

/* the second blow: a punch or a kick picks the third */
static void pl16_aragami2( PLAYER_WORK *w )
{
	PL16_LOCAL *lw = PL16_LW( w ) ;

	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		pl_char_move( w ) ;
		pl_step_move( w ) ;
		if( w->pl_sw.on & KEY_BUTTON ){
			if( lw->next_no == 0 ){
				if( w->pl_sw.on & KEY_PUNCH ) lw->next_no = 1 ;
				else lw->next_no = -1 ;
			}
		}
		if( w->cg_type && lw->next_cnt == 1 ){
			switch( lw->next_no ){
			case 1 :
				w->routine_3 = 3 ;
				lw->next_no = 0 ;
				lw->next_cnt ++ ;
				pl_char_set( w, 2, w->atck_level + 19 ) ;
				if( w->rl_flag == 0 ) w->xyz.x.w.h -= 29 ;
				else w->xyz.x.w.h += 29 ;
				break ;
			case -1 :
				w->routine_3 = 5 ;
				lw->next_no = 0 ;
				lw->next_cnt ++ ;
				w->rate_x = -0x6c000 ;
				w->rate_gx = 0 ;
				if( w->rl_flag != 0 ) w->rate_x = -w->rate_x ;
				pl_char_set( w, 2, w->atck_level + 22 ) ;
				break ;
			}
		}
	}
}

static void pl16_aragami3( PLAYER_WORK *w )
{
	PL16_LOCAL *lw = PL16_LW( w ) ;

	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		pl_char_move( w ) ;
		pl_step_move( w ) ;
		if( w->pl_sw.on & KEY_BUTTON ){
			if( lw->next_no == 0 ){
				if( w->pl_sw.on & KEY_PUNCH ) lw->next_no = 1 ;
				else lw->next_no = -1 ;
			}
		}
		if( w->cg_type && lw->next_cnt == 1 ){
			switch( lw->next_no ){
			case 1 :
				w->routine_3 = 4 ;
				w->all_hit_ok = 1 ;
				w->att_hit_ok = 0 ;
				lw->next_no = 0 ;
				lw->next_cnt ++ ;
				pl_char_set( w, 2, w->atck_level + 25 ) ;
				break ;
			case -1 :
				w->routine_3 = 5 ;
				lw->next_no = 0 ;
				lw->next_cnt ++ ;
				w->rate_x = -0x6c000 ;
				w->rate_gx = 0 ;
				if( w->rl_flag != 0 ) w->rate_x = -w->rate_x ;
				pl_char_set( w, 2, w->atck_level + 22 ) ;
				break ;
			}
		}
	}
}

static void pl16_aragami4( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else pl_char_move( w ) ;
}

/* the hop back */
static void pl16_aragami5( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_hop_set( w ) ;
		w->timer0 = 16 ;
		if( w->rl_flag == 0 ) w->xyz.x.w.h -= 20 ;
		else w->xyz.x.w.h += 20 ;
	}
	else pl_char_move( w ) ;
}

static void pl16_aragami6( PLAYER_WORK *w )
{
	pl_move_x( w ) ;
	if( -- w->timer0 < 0 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_ef_set( w, 0, 0 ) ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
	else if( w->cg_type ) pl_char_move( w ) ;
}

/*==============================================================*/
/*			212 Shiki Kototsuki You								*/
/*==============================================================*/
static void pl16_kototsuki( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl16_kototsuki0,
		pl16_kototsuki1,
		pl16_kototsuki2,
		pl_sp_end,
		pl16_kototsuki4,
		pl16_kototsuki5,
		pl16_kototsuki6,
		pl16_kototsuki7,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

/* the run, its length by the button's strength */
static void pl16_kototsuki0( PLAYER_WORK *w )
{
	static const Sint16 time_tbl[] = { 32, 48, 64 } ;

	w->routine_3 ++ ;
	w->timer0 = time_tbl[w->atck_level] ;
	w->rate_x = 0x60000 ;
	w->rate_gx = 0 ;
	pl_spd_dir_set( w ) ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 28 ) ;
}

static void pl16_kototsuki1( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		ef_follow_set( w, 16 ) ;
	}
	pl_char_move( w ) ;
}

/* running: the blow once near the opponent, or the stop once the time is out */
static void pl16_kototsuki2( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	Sint16 x ;

	pl_char_move( w ) ;
	pl_move_x( w ) ;
	x = ( w->xyz.x.w.h - em->xyz.x.w.h < 0 ) ? em->xyz.x.w.h - w->xyz.x.w.h : w->xyz.x.w.h - em->xyz.x.w.h ;
	if( x < 64 ){
		w->routine_3 = 4 ;
		pl_char_set( w, 2, w->atck_level + 34 ) ;
		pl_step_move( w ) ;
	}
	else if( -- w->timer0 < 0 ){
		w->routine_3 = 3 ;
		pl_char_set( w, 2, w->atck_level + 31 ) ;
	}
}

/* the blow: guarded, or a hit that catches */
static void pl16_kototsuki4( PLAYER_WORK *w )
{
	if( w->att_hit_ok != 0 ){
		if( w->att_hit_ok < 0 ){
			w->routine_3 = 5 ;
			pl_char_set( w, 2, w->atck_level + 37 ) ;
		}
		else {
			w->routine_3 = 6 ;
			pl_char_set( w, 2, w->atck_level + 40 ) ;
			pl_catch_em_set( w ) ;
		}
	}
	else if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else pl_char_move( w ) ;
	pl_step_move( w ) ;
}

static void pl16_kototsuki5( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		pl_char_move( w ) ;
		pl_step_move( w ) ;
	}
}

static void pl16_kototsuki6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_step_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		shl16_fire_set( w, 0, -34, 124 ) ;
		pl_catch_set( w, w->atck_level + 111 ) ;
	}
}

static void pl16_kototsuki7( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		pl_char_move( w ) ;
		pl_step_move( w ) ;
		if( w->cg_type == 1 ){
			w->cg_type = 0 ;
			shl16_fire_set( w, 0, -50, 108 ) ;
		}
		if( w->cg_type == 2 ){
			w->cg_type = 0 ;
			shl16_fire_set( w, 0, -18, 116 ) ;
		}
	}
}

/*==============================================================*/
/*			Ura 108 Shiki Orochinagi							*/
/*==============================================================*/
static void pl16_orochinagi( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl16_orochinagi0,
		pl16_orochinagi1,
		pl16_orochinagi2,
		pl16_orochinagi3,
		pl16_orochinagi4,
		pl16_orochinagi5,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl16_orochinagi0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atemi_ng = 1 ;
	pl_sa_freeze_set( w ) ;
	if( w->atck_level != 2 ){
		shl16_ef_set( w, 1 ) ;
		pl_char_set( w, 2, 43 ) ;
	}
	else {
		shl16_ef_set( w, 3 ) ;
		pl_char_set( w, 2, 44 ) ;
	}
}

static void pl16_orochinagi1( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		w->timer0 = 50 ;
		pl_sa_ef_set( w, -32, 101 ) ;
	}
	pl_char_move( w ) ;
}

static void pl16_orochinagi2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer0 <= 0 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
		w->timer0 = 60 ;
		pl_char_set( w, 2, w->atck_level + 45 ) ;
	}
}

/* held while the punch is held, for a time at most */
static void pl16_orochinagi3( PLAYER_WORK *w )
{
	if( !( w->atck_sw & KEY_PUNCH ) || -- w->timer0 == 0 ){
		w->routine_3 ++ ;
		shl16_ef_set( w, 2 ) ;
		pl_char_set( w, 2, w->atck_level + 48 ) ;
	}
	else pl_char_move( w ) ;
}

/* the flame let go */
static void pl16_orochinagi4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == -1 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->shot_out_cnt ++ ;
		switch( w->atck_level ){
		case 0 :
		case 1 :
		case 2 :
			w->rate_x = 0x70000 ;
			w->rate_gx = -0x4000 ;
			break ;
		}
		pl_spd_dir_set( w ) ;
		shl16_shot_set( w, 0 ) ;
	}
}

/* the end, once its flame has stopped hitting */
static void pl16_orochinagi5( PLAYER_WORK *w )
{
	PLAYER_WORK *ef ;

	if( w->ef_w ){
		ef = w->ef_w ;
		if( ef->hit_stop2 != 0 ) return ;
	}
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		if( w->cg_prm != 0 ){
			pl_move_x( w ) ;
			if( !w->rate_x ) w->rate_gx = 0 ;
		}
		pl_char_move( w ) ;
	}
}

/*==============================================================*/
/*			The super combo by 236236 and a punch				*/
/*==============================================================*/
static void pl16_sa6( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl16_sa6_0,
		pl16_sa6_1,
		pl16_sa6_2,
		pl16_sa6_3,
		pl16_sa6_4,
		pl16_sa6_5,
		pl16_sa6_6,
		pl16_sa6_7,
		pl16_sa6_8,
		pl16_sa6_9,
		pl16_sa6_10,
		pl_sp_end,
		pl16_sa6_12,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl16_sa6_0( PLAYER_WORK *w )
{
	PL16_LOCAL *lw = PL16_LW( w ) ;

	w->routine_3 ++ ;
	lw->renda_cnt = 0 ;
	pl_sa_freeze_set( w ) ;
	shl16_ef_set( w, 1 ) ;
	pl_char_set( w, 2, 51 ) ;
}

static void pl16_sa6_1( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		w->timer0 = 50 ;
		pl_sa_ef_set( w, -32, 101 ) ;
	}
	pl_char_move( w ) ;
}

static void pl16_sa6_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer0 <= 0 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		w->kabe_push_ng = 1 ;
		pl_sa_atck_set( w ) ;
		w->timer0 = 60 ;
		shl16_ef_set( w, 2 ) ;
		pl_char_set( w, 2, w->atck_level + 52 ) ;
	}
}

static void pl16_sa6_3( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl16_sa6_4( w ) ;
}

/* the rush, counting the buttons mashed */
static void pl16_sa6_4( PLAYER_WORK *w )
{
	PL16_LOCAL *lw = PL16_LW( w ) ;

	if( 0 ) pl_char_move( w ) ;	/* left out of the build */
	pl_char_move( w ) ;
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		shl16_ef_set( w, 4 ) ;
	}
	if( w->pl_sw.chg & KEY_BUTTON ) lw->renda_cnt ++ ;
}

static void pl16_sa6_5( PLAYER_WORK *w )
{
	PL16_LOCAL *lw = PL16_LW( w ) ;

	if( 0 ) pl_char_move( w ) ;	/* left out of the build */
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 55 ) ;
		pl_step_move( w ) ;
	}
	if( w->pl_sw.chg & KEY_BUTTON ) lw->renda_cnt ++ ;
}

/* the finish, by its level: at level 1 more blows once mashed enough */
static void pl16_sa6_6( PLAYER_WORK *w )
{
	PL16_LOCAL *lw = PL16_LW( w ) ;

	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		switch( w->atck_level ){
		case 0 :
			/* more blows once mashed enough, or for the computer by its level */
			if( !w->cpu_flag ){
				if( lw->renda_cnt > 15 ) goto more ;
			}
			else if( w->cpu_level < 10 ){
			more :
				w->routine_3 = 12 ;
				w->timer = 104 ;
				pl_char_set( w, 2, 58 ) ;
				break ;
			}
			pl_nml_set( w ) ;
			break ;
		case 1 :
			pl_char_set( w, 2, 59 ) ;
			pl_step_move( w ) ;
			break ;
		case 2 :
			pl_char_set( w, 2, 60 ) ;
			pl_step_move( w ) ;
			break ;
		}
		if( w->atck_level && w->att_hit_ok != 1 ){
			w->routine_3 = 11 ;
			pl_char_set( w, 2, 89 ) ;
		}
	}
	else {
		pl_char_move( w ) ;
		pl_step_move( w ) ;
		if( w->cg_type == 1 ){
			w->cg_type = 0 ;
			shl16_ef_set( w, 5 ) ;
		}
		if( w->pl_sw.chg & KEY_BUTTON ) lw->renda_cnt ++ ;
	}
}

static void pl16_sa6_7( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( w->atck_level == 1 ) pl_nml_set( w ) ;
		else {
			w->routine_3 ++ ;
			w->rate_x = 0x20000 ;
			w->rate_y = 0x90000 ;
			w->rate_gx = -0x2000 ;
			w->rate_gy = -0x6000 ;
			pl_spd_dir_set( w ) ;
			pl_char_set( w, 2, 61 ) ;
			pl_step_move( w ) ;
		}
	}
	else {
		pl_char_move( w ) ;
		pl_step_move( w ) ;
	}
}

static void pl16_sa6_8( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm != 0 ){
		if( w->rl_flag == 0 ) w->xyz.x.w.h -= w->cg_prm ;
		else w->xyz.x.w.h += w->cg_prm ;
		w->cg_prm = 0 ;
	}
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_hop_set( w ) ;
	}
	else if( w->cg_type == 2 ){
		w->cg_type = 1 ;
		shl16_ef_set( w, 0 ) ;
	}
}

static void pl16_sa6_9( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( !w->rate_x ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl16_sa6_10( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	pl_char_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->atck_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 62 ) ;
	}
}

/* level 1's more blows */
static void pl16_sa6_12( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer < 0 ){
		w->routine_3 = 11 ;
		pl_nml_set( w ) ;
	}
}

/*==============================================================*/
/*			The flame thrown, which no command starts			*/
/*==============================================================*/
static void pl16_sp7( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl16_sp7_0,
		pl16_sp7_1,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl16_sp7_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, 63 ) ;
}

static void pl16_sp7_1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->routine_3 ++ ;
		shl16_shot_set( w, 1 ) ;
		w->shot_out_cnt ++ ;
	}
}

/*==============================================================*/
/*			The flip kick by 623								*/
/*==============================================================*/
static void pl16_sp8( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl16_sp8_0,
		pl16_sp8_1,
		pl16_sp8_2,
		pl16_sp8_3,
		pl16_sp8_4,
		pl16_sp8_5,
		pl16_sp8_6,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl16_sp8_0( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->juggle_timer ){
		em->juggle_timer = 0 ;
		em->tobi_cnt = 0 ;
	}
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 64 ) ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x40000 ;
		w->rate_y = 0x40000 ;
		w->rate_gy = -0x6000 ;
		break ;
	case 1 :
		w->rate_x = 0x40000 ;
		w->rate_y = 0x40000 ;
		w->rate_gy = -0x4000 ;
		break ;
	case 2 :
		w->rate_x = 0x40000 ;
		w->rate_y = 0x40000 ;
		w->rate_gy = -0x2000 ;
		break ;
	}
	w->rate_gx = 0 ;
}

static void pl16_sp8_1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm != 0 ){
		if( w->rl_flag ) w->xyz.x.w.h += w->cg_prm ;
		else w->xyz.x.w.h -= w->cg_prm ;
		w->cg_prm = 0 ;
	}
	if( w->cg_type == 2 ){
		w->cg_type = 1 ;
		w->jump_flag = 1 ;
		ef_hop_set( w ) ;
		pl_jump_se_set( w ) ;
	}
	if( !w->cg_type ) w->routine_3 ++ ;
}

/* in the air: the light kick lands, the others turn over */
static void pl16_sp8_2( PLAYER_WORK *w )
{
	pl_move_dir( w ) ;
	pl_char_move( w ) ;
	switch( w->atck_level ){
	case 0 :
		if( pl_land_ck( w ) == 1 ){
			w->routine_3 = 6 ;
			pl_floor_set( w ) ;
			w->jump_flag = 0 ;
			pl_land_se_set( w ) ;
			pl_land_ef_set( w, 0, 0 ) ;
			pl_char_set( w, 2, 70 ) ;
		}
		break ;
	case 1 :
		if( w->cg_end_flag < 0 ){
			w->routine_3 ++ ;
			w->rate_gy = -0x1000 ;
			pl_char_set( w, 2, 67 ) ;
		}
		break ;
	case 2 :
		if( w->cg_end_flag < 0 ){
			w->routine_3 ++ ;
			w->rate_gy = -0x1000 ;
			pl_char_set( w, 2, 68 ) ;
		}
		break ;
	}
}

static void pl16_sp8_3( PLAYER_WORK *w )
{
	pl_move_dir( w ) ;
	pl_char_move( w ) ;
	if( w->atck_level == 1 ){
		if( pl_land_ck( w ) == 1 ){
			w->routine_3 = 6 ;
			pl_floor_set( w ) ;
			w->jump_flag = 0 ;
			pl_land_se_set( w ) ;
			pl_land_ef_set( w, 0, 0 ) ;
			pl_char_set( w, 2, 71 ) ;
		}
		else if( w->cg_type ){
			w->cg_type = 0 ;
			w->rate_gy = -0x6000 ;
		}
	}
	else if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->att_hit_ok = 0 ;
		w->rate_gy = -0x2000 ;
		pl_char_set( w, 2, 69 ) ;
	}
}

static void pl16_sp8_4( PLAYER_WORK *w )
{
	pl_move_dir( w ) ;
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->rate_gy = -0x6000 ;
	}
}

static void pl16_sp8_5( PLAYER_WORK *w )
{
	pl_move_dir( w ) ;
	pl_char_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 72 ) ;
	}
}

static void pl16_sp8_6( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_crouch_set( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			75 Shiki Kai										*/
/*==============================================================*/
static void pl16_kai( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl16_kai0,
		pl16_kai1,
		pl16_kai2,
		pl16_kai3,
		pl16_kai4,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

/* the second kick asked for: a kick, or for the computer its level */
static void kai_next_ck( PLAYER_WORK *w )
{
	if( w->cpu_flag == 0 ){
		if( w->cg_type && w->rl_sw.on & KEY_KICK ) PL16_LW( w )->kick2_flag = 1 ;
	}
	else if( w->cg_type && w->cpu_level > 19 ) PL16_LW( w )->kick2_flag = 1 ;
}

static void pl16_kai0( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	w->routine_3 ++ ;
	em->juggle_timer = 0 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 73 ) ;
	PL16_LW( w )->kick2_flag = 0 ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x8000 ;
		break ;
	case 1 :
		w->rate_x = 0xc000 ;
		break ;
	case 2 :
		w->rate_x = 0x10000 ;
		break ;
	}
	w->rate_gx = 0 ;
	w->rate_gy = 0 ;
	w->rate_y = 0 ;
}

static void pl16_kai1( PLAYER_WORK *w )
{
	kai_next_ck( w ) ;
	pl_move_dir( w ) ;
	pl_char_move( w ) ;
	pl_step_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_se_set( w ) ;
		ef_hop_set( w ) ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0x38000 ;
			w->rate_y = 0x50000 ;
			break ;
		case 1 :
			w->rate_x = 0x40000 ;
			w->rate_y = 0x58000 ;
			break ;
		case 2 :
			w->rate_x = 0x48000 ;
			w->rate_y = 0x60000 ;
			break ;
		}
		w->rate_gx = 0 ;
		w->rate_gy = -0x6000 ;
	}
}

/* the first kick: the second once asked for */
static void pl16_kai2( PLAYER_WORK *w )
{
	kai_next_ck( w ) ;
	pl_move_dir( w ) ;
	if( w->xyz.y.w.h <= w->ground_y - 16 ){
		w->routine_3 = 5 ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_end_flag < 0 ){
			if( PL16_LW( w )->kick2_flag ){
				w->routine_3 ++ ;
				w->att_hit_ok = 0 ;
				pl_char_set( w, 2, w->atck_level + 76 ) ;
			}
			else {
				w->routine_3 = 4 ;
				pl_char_set( w, 2, 79 ) ;
			}
		}
	}
}

static void pl16_kai3( PLAYER_WORK *w )
{
	pl_move_dir( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 = 5 ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 80 ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_end_flag < 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, 79 ) ;
		}
	}
}

static void pl16_kai4( PLAYER_WORK *w )
{
	pl_move_dir( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 = 5 ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 80 ) ;
	}
}

/*==============================================================*/
/*			The EX: an Oniyaki									*/
/*==============================================================*/
static void pl16_ex( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl16_ex0,
		pl16_ex1,
		pl16_ex2,
		pl16_ex3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl16_ex0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0x18000 ;
	w->rate_y = 0x70000 ;
	w->rate_gx = -0x2000 ;
	w->rate_gy = -0x6000 ;
	pl_spd_dir_set( w ) ;
	pl_char_set( w, 2, 84 ) ;
	pl_step_move( w ) ;
	ef_dir_set( w, w->rl_flag ) ;
}

static void pl16_ex1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm != 0 ){
		if( w->rl_flag == 0 ) w->xyz.x.w.h -= w->cg_prm ;
		else w->xyz.x.w.h += w->cg_prm ;
		w->cg_prm = 0 ;
	}
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_hop_set( w ) ;
		pl_jump_se_set( w ) ;
	}
	else if( w->cg_type == 2 ){
		w->cg_type = 1 ;
		shl16_ef_set( w, 0 ) ;
	}
}

static void pl16_ex2( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( !w->rate_x ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl16_ex3( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	pl_char_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->atck_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 85 ) ;
	}
}

/*==============================================================*/
/*			115 Shiki Dokugami and its next moves				*/
/*==============================================================*/
static void pl16_dokugami( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl16_dokugami0,
		pl16_dokugami1,
		pl16_dokugami2,
		pl16_dokugami3,
		pl16_dokugami4,
		pl16_dokugami5,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl16_dokugami0( PLAYER_WORK *w )
{
	PL16_LOCAL *lw = PL16_LW( w ) ;

	w->routine_3 ++ ;
	lw->next_no = 0 ;
	lw->next_cnt = 0 ;
	w->rate_x = 0x6c000 ;
	w->rate_gx = 0 ;
	pl_spd_dir_set( w ) ;
	pl_atck_gauge_add( w, 4 ) ;
	ef_follow_set( w, 16 ) ;
	pl_char_set( w, 2, 15 ) ;
	pl_step_move( w ) ;
}

/* the Dokugami: 401 Shiki Tsumiyomi once dokugami_next_ck has read it */
static void pl16_dokugami1( PLAYER_WORK *w )
{
	PL16_LOCAL *lw = PL16_LW( w ) ;

	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		pl_char_move( w ) ;
		pl_step_move( w ) ;
		if( w->cg_type == 1 ) pl_move_x( w ) ;
		if( w->cg_type == -1 && lw->next_no ){
			w->routine_3 = 2 ;
			lw->next_no = 0 ;
			lw->next_cnt ++ ;
			pl_char_set( w, 2, 86 ) ;
			if( w->rl_flag == 0 ) w->xyz.x.w.h -= 10 ;
			else w->xyz.x.w.h += 10 ;
		}
	}
}

/* 401 Shiki Tsumiyomi: forward and a punch for 402 Shiki Batsuyomi */
static void pl16_dokugami2( PLAYER_WORK *w )
{
	PL16_LOCAL *lw = PL16_LW( w ) ;

	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		pl_char_move( w ) ;
		pl_step_move( w ) ;
		if( w->pl_sw.on & KEY_BUTTON ){
			if( lw->next_no == 0 ){
				if( ( w->atck_sw & KEY_LEVER ) == KEY_FORWARD ){
					if( w->pl_sw.on & KEY_PUNCH ) lw->next_no = 1 ;
				}
			}
		}
		if( w->cg_type && lw->next_cnt == 1 && lw->next_no ){
			w->routine_3 = 3 ;
			lw->next_no = 0 ;
			lw->next_cnt ++ ;
			pl_char_set( w, 2, 87 ) ;
			if( w->rl_flag == 0 ) w->xyz.x.w.h -= 29 ;
			else w->xyz.x.w.h += 29 ;
		}
	}
}

/* 402 Shiki Batsuyomi */
static void pl16_dokugami3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_hop_set( w ) ;
		pl_jump_se_set( w ) ;
		w->rate_x = 0x40000 ;
		w->rate_y = 0x70000 ;
		w->rate_gx = -0x8000 ;
		w->rate_gy = -0x6000 ;
		pl_spd_dir_set( w ) ;
	}
}

static void pl16_dokugami4( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( !w->rate_x ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl16_dokugami5( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	pl_char_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->atck_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 88 ) ;
	}
}

/****************************************************************/
/*			The throws											*/
/****************************************************************/
void pl16_catch( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl16_catch0,
		pl16_catch1,
		pl16_catch2,
	} ;
	static void ( *jtbl[] )( PLAYER_WORK *w ) = {
		pl16_jcatch0,
		pl16_jcatch1,
	} ;

	if( w->catch_pk != 2 ) tbl[w->routine_3]( w ) ;
	else jtbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

/* by catch_pk: 1 the kick's, turned round to throw behind */
static void pl16_catch0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->catch_pk == 1 ){
		w->rl_flag = ( w->rl_flag + 1 ) & 1 ;
		w->rl_waza = ( w->rl_waza + 1 ) & 1 ;
		pl_char_set( w, 2, 82 ) ;
	}
	else pl_char_set( w, 2, 83 ) ;
}

static void pl16_catch1( PLAYER_WORK *w )
{
	if( w->cg_prm == 1 && w->catch_pk == 1 ){
		w->cg_prm = 0 ;
		pl_catch_hit_set( w, 44 ) ;
		ef_land_shake_set( w, 80, 0 ) ;
	}
	if( w->cg_prm == 2 && w->catch_pk == 1 ){
		w->cg_prm = 0 ;
		pl_catch_hit_set( w, 82 ) ;
		ef_slam_set( w, 80, 0 ) ;
	}
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( w->catch_pk == 1 ) pl_catch_set( w, 71 ) ;
		else {
			pl_catch_set( w, 45 ) ;
			ef_at_set( w, -61, 58 ) ;
		}
	}
	else pl_char_move( w ) ;
}

static void pl16_catch2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( w->catch_pk == 1 ) w->rl_flag ^= 1 ;
		pl_nml_set( w ) ;
	}
	else pl_char_move( w ) ;
}

/* in the air */
static void pl16_jcatch0( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		pl_catch_set( w, 4 ) ;
	}
	pl_char_move( w ) ;
}

static void pl16_jcatch1( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_nml_set( w ) ;
	}
	else pl_char_move( w ) ;
}
