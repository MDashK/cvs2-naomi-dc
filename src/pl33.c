/* Dan (character 33): his win pose, entrance, normal attacks, special moves, super combos, taunts and
   throw, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"

static void pl33_t3_0( PLAYER_WORK *w ) ;
static void pl33_t3_1( PLAYER_WORK *w ) ;
static void pl33_t3_2( PLAYER_WORK *w ) ;
static void pl33_t3_3( PLAYER_WORK *w ) ;
static void pl33_appear_0( PLAYER_WORK *w ) ;
static void pl33_appear_1( PLAYER_WORK *w ) ;
static void pl33_appear_2( PLAYER_WORK *w ) ;
static void pl33_appear09_0( PLAYER_WORK *w ) ;
static void pl33_appear09_1( PLAYER_WORK *w ) ;
static void pl33_appear09_2( PLAYER_WORK *w ) ;
static void pl33_appear28_0( PLAYER_WORK *w ) ;
static void pl33_appear28_1( PLAYER_WORK *w ) ;
static void pl33_appear28_2( PLAYER_WORK *w ) ;
static void pl33_appear34_0( PLAYER_WORK *w ) ;
static void pl33_appear34_1( PLAYER_WORK *w ) ;
static void pl33_atck_p0( PLAYER_WORK *w ) ;
static void pl33_atck_p1( PLAYER_WORK *w ) ;
static void pl33_atck_k0( PLAYER_WORK *w ) ;
static void pl33_atck_k1( PLAYER_WORK *w ) ;
static void pl33_atck_cp0( PLAYER_WORK *w ) ;
static void pl33_atck_cp1( PLAYER_WORK *w ) ;
static void pl33_atck_ck0( PLAYER_WORK *w ) ;
static void pl33_atck_ck1( PLAYER_WORK *w ) ;
static int shinkuu_gadou_ck( PLAYER_WORK *w ) ;
static int kouryu_rekka_ck( PLAYER_WORK *w ) ;
int pl33_ex_ck( PLAYER_WORK *w ) ;
static int hisshou_ck( PLAYER_WORK *w ) ;
static int kouryu_ck( PLAYER_WORK *w ) ;
static int gadou_ck( PLAYER_WORK *w ) ;
static int danku_ck( PLAYER_WORK *w ) ;
static int zenten_ck( PLAYER_WORK *w ) ;
static int kouten_ck( PLAYER_WORK *w ) ;
static int chouhatsu_ck( PLAYER_WORK *w ) ;
static int densetsu_ck( PLAYER_WORK *w ) ;
static void pl33_kouryu( PLAYER_WORK *w ) ;
static void pl33_kouryu0( PLAYER_WORK *w ) ;
static void pl33_kouryu1( PLAYER_WORK *w ) ;
static void pl33_kouryu2( PLAYER_WORK *w ) ;
static void pl33_kouryu3( PLAYER_WORK *w ) ;
static void pl33_gadou( PLAYER_WORK *w ) ;
static void pl33_gadou0( PLAYER_WORK *w ) ;
static void pl33_gadou1( PLAYER_WORK *w ) ;
static void pl33_danku( PLAYER_WORK *w ) ;
static void pl33_danku0( PLAYER_WORK *w ) ;
static void pl33_danku1( PLAYER_WORK *w ) ;
static void pl33_danku2( PLAYER_WORK *w ) ;
static void pl33_jchouhatsu( PLAYER_WORK *w ) ;
static void pl33_jchouhatsu0( PLAYER_WORK *w ) ;
static void pl33_jchouhatsu1( PLAYER_WORK *w ) ;
static void pl33_shinkuu_gadou( PLAYER_WORK *w ) ;
static void pl33_shinkuu_gadou0( PLAYER_WORK *w ) ;
static void pl33_shinkuu_gadou1( PLAYER_WORK *w ) ;
static void pl33_shinkuu_gadou2( PLAYER_WORK *w ) ;
static void pl33_shinkuu_gadou3( PLAYER_WORK *w ) ;
static void pl33_rekka( PLAYER_WORK *w ) ;
static void pl33_rekka0( PLAYER_WORK *w ) ;
static void pl33_rekka1( PLAYER_WORK *w ) ;
static void pl33_rekka2( PLAYER_WORK *w ) ;
static void pl33_rekka3( PLAYER_WORK *w ) ;
static void pl33_rekka4( PLAYER_WORK *w ) ;
static void pl33_rekka5( PLAYER_WORK *w ) ;
static void pl33_chouhatsu( PLAYER_WORK *w ) ;
static void pl33_chouhatsu0( PLAYER_WORK *w ) ;
static void pl33_chouhatsu1( PLAYER_WORK *w ) ;
static void pl33_hisshou( PLAYER_WORK *w ) ;
static void pl33_hisshou0( PLAYER_WORK *w ) ;
static void pl33_hisshou1( PLAYER_WORK *w ) ;
static void pl33_hisshou2( PLAYER_WORK *w ) ;
static void pl33_hisshou3( PLAYER_WORK *w ) ;
static void pl33_hisshou4( PLAYER_WORK *w ) ;
static void pl33_hisshou5( PLAYER_WORK *w ) ;
static void pl33_hisshou6( PLAYER_WORK *w ) ;
static void pl33_roll( PLAYER_WORK *w ) ;
static void pl33_roll0( PLAYER_WORK *w ) ;
static void pl33_roll1( PLAYER_WORK *w ) ;
static void pl33_roll2( PLAYER_WORK *w ) ;
static void pl33_jdanku( PLAYER_WORK *w ) ;
static void pl33_jdanku0( PLAYER_WORK *w ) ;
static void pl33_jdanku1( PLAYER_WORK *w ) ;
static void pl33_densetsu( PLAYER_WORK *w ) ;
static void pl33_densetsu0( PLAYER_WORK *w ) ;
static void pl33_densetsu1( PLAYER_WORK *w ) ;
static void pl33_densetsu2( PLAYER_WORK *w ) ;
static void pl33_densetsu_roll( PLAYER_WORK *w ) ;
static void pl33_densetsu_taunt( PLAYER_WORK *w ) ;
static void pl33_densetsu3( PLAYER_WORK *w ) ;
static void pl33_densetsu4( PLAYER_WORK *w ) ;
static void pl33_densetsu5( PLAYER_WORK *w ) ;
static void pl33_densetsu6( PLAYER_WORK *w ) ;
static void pl33_ex( PLAYER_WORK *w ) ;
static void pl33_ex0( PLAYER_WORK *w ) ;
static void pl33_ex1( PLAYER_WORK *w ) ;
static void pl33_ex2( PLAYER_WORK *w ) ;
static void pl33_ex3( PLAYER_WORK *w ) ;
static void pl33_catch_0( PLAYER_WORK *w ) ;
static void pl33_catch_1( PLAYER_WORK *w ) ;
static void pl33_catch_2( PLAYER_WORK *w ) ;
static void pl33_catch_3( PLAYER_WORK *w ) ;

/****************************************************************/
/*			His effects											*/
/****************************************************************/
void pl33_ef_set( PLAYER_WORK *w )
{
}

/****************************************************************/
/*			The win pose										*/
/****************************************************************/
void pl33_t3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl33_t3_0,
		pl33_t3_1,
		pl33_t3_2,
		pl33_t3_3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl33_t3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl33_t3_1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by win_no; his fourth always against Sagat, and only against him */
static void pl33_t3_2( PLAYER_WORK *w )
{
	static Uint8 win_tbl[] = {
		0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3,
	} ;
	static Sint16 time_tbl[] = {
		42, 108, 72, 174, 60, 108,
	} ;

	PLAYER_WORK *em = w->em_w ;
	Uint8 no ;

	w->routine_3 ++ ;
	if( em->pl_type == PL_SAGAT ) w->win_no = 3 ;
	else if( w->win_no == 3 ) w->win_no = 0 ;
	no = win_tbl[w->win_no] ;
	pl_char_set( w, 0, no + 44 ) ;
	w->timer = time_tbl[no] ;
}

/* the end once its time has run */
static void pl33_t3_3( PLAYER_WORK *w )
{
	if( w->timer != 0 ) w->timer -- ;
	if( w->timer == 0 ) pl_act_end( w ) ;
	else pl_char_move( w ) ;
}

/****************************************************************/
/*			The entrance										*/
/****************************************************************/
void pl33_appear( PLAYER_WORK *w )
{
	static void ( *appear_tbl[] )( PLAYER_WORK *w ) = {
		pl33_appear_0,
		pl33_appear_1,
		pl33_appear_2,
	} ;
	static void ( *appear09_tbl[] )( PLAYER_WORK *w ) = {
		pl33_appear09_0,
		pl33_appear09_1,
		pl33_appear09_2,
	} ;
	static void ( *appear28_tbl[] )( PLAYER_WORK *w ) = {
		pl33_appear28_0,
		pl33_appear28_1,
		pl33_appear28_2,
		pl33_appear_2,
	} ;
	static void ( *appear34_tbl[] )( PLAYER_WORK *w ) = {
		pl33_appear34_0,
		pl33_appear34_1,
		pl33_appear_2,
	} ;

	PLAYER_WORK *em = w->em_w ;

	if( em->pl_type == PL_SAGAT ) appear09_tbl[w->routine_3]( w ) ;
	else if( em->pl_type == PL_YURI ) appear28_tbl[w->routine_3]( w ) ;
	else if( em->pl_type == PL_JOE ) appear34_tbl[w->routine_3]( w ) ;
	else appear_tbl[w->routine_3]( w ) ;
}

static void pl33_appear_0( PLAYER_WORK *w )
{
	if( w->pl_index == Sys->winner ){
		pl_nml_set( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	pl_char_set( w, 0, 36 ) ;
}

/* one of two lines, at random */
static void pl33_appear_1( PLAYER_WORK *w )
{
	if( !Sys->move_stop ){
		w->routine_3 ++ ;
		if( random() & 1 ){
			pl_sound_set( w, 58 ) ;
			w->timer0 = 102 ;
		}
		else {
			pl_sound_set( w, 16 ) ;
			w->timer0 = 72 ;
		}
		pl_char_move( w ) ;
	}
}

static void pl33_appear_2( PLAYER_WORK *w )
{
	if( -- w->timer0 == 0 ){
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = 0 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
		w->entrance_flag = 0 ;
		pl_char_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}

/* against Sagat */
static void pl33_appear09_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 80 ) ;
}

static void pl33_appear09_1( PLAYER_WORK *w )
{
	if( !Sys->move_stop ){
		w->routine_3 ++ ;
		if( random() & 1 ){
			pl_sound_set( w, 56 ) ;
			w->timer0 = 96 ;
		}
		else {
			pl_sound_set( w, 57 ) ;
			w->timer0 = 90 ;
		}
		pl_char_move( w ) ;
	}
}

static void pl33_appear09_2( PLAYER_WORK *w )
{
	if( -- w->timer0 == 0 ){
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = 0 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
		w->entrance_flag = 0 ;
		pl_char_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}

/* against Yuri */
static void pl33_appear28_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer0 = 140 ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl33_appear28_1( PLAYER_WORK *w )
{
	if( !Sys->move_stop ){
		if( -- w->timer0 <= 0 ){
			w->routine_3 ++ ;
			w->timer0 = 96 ;
			pl_sound_set( w, 19 ) ;
			pl_char_set( w, 0, 36 ) ;
		}
		else pl_char_move( w ) ;
	}
}

static void pl33_appear28_2( PLAYER_WORK *w )
{
	if( -- w->timer0 <= 0 ){
		w->routine_3 ++ ;
		w->timer0 = 90 ;
		pl_char_set( w, 0, 46 ) ;
	}
	else pl_char_move( w ) ;
}

/* against Joe */
static void pl33_appear34_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer0 = 224 ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl33_appear34_1( PLAYER_WORK *w )
{
	if( !Sys->move_stop ){
		if( -- w->timer0 <= 0 ){
			w->routine_3 ++ ;
			w->timer0 = 72 ;
			pl_sound_set( w, 16 ) ;
			pl_char_set( w, 0, 36 ) ;
		}
		else pl_char_move( w ) ;
	}
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl33_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl33_atck_p0,
		pl33_atck_p1,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl33_atck_k0,
		pl33_atck_k1,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl33_atck_cp0,
		pl33_atck_cp1,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl33_atck_ck0,
		pl33_atck_ck1,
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

/* by the strength, and near or far */
static void pl33_atck_p0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	if( w->atck_level == 0 ){
		if( w->em_dist < 32 ) no = 0 ;
		else no = 1 ;
	}
	else if( w->atck_level == 1 ){
		if( w->em_dist < 44 ) no = 2 ;
		else no = 3 ;
	}
	else {
		if( w->em_dist < 58 ) no = 4 ;
		else no = 5 ;
	}
	pl_atck_set( w, no ) ;
}

static void pl33_atck_p1( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
}

static void pl33_atck_k0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	if( w->atck_level == 0 ){
		if( w->em_dist < 48 ) no = 6 ;
		else no = 7 ;
	}
	else if( w->atck_level == 1 ){
		if( w->em_dist < 48 ) no = 8 ;
		else no = 9 ;
	}
	else {
		if( w->em_dist < 52 ) no = 10 ;
		else no = 11 ;
	}
	pl_atck_set( w, no ) ;
}

static void pl33_atck_k1( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
}

static void pl33_atck_cp0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->atck_level == 0 ) pl_atck_set( w, 12 ) ;
	else if( w->atck_level == 1 ) pl_atck_set( w, 13 ) ;
	else pl_atck_set( w, 14 ) ;
}

static void pl33_atck_cp1( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
}

static void pl33_atck_ck0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->atck_level == 0 ) pl_atck_set( w, 15 ) ;
	else if( w->atck_level == 1 ) pl_atck_set( w, 16 ) ;
	else pl_atck_set( w, 17 ) ;
}

static void pl33_atck_ck1( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
}

/* in the air: straight up or not, punch or kick, by strength */
void pl33_jatck( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	if( w->dir == 0 ){
		if( !w->atck_pk ){
			if( w->atck_level == 0 ) pl_atck_set( w, 18 ) ;
			else if( w->atck_level == 1 ) pl_atck_set( w, 19 ) ;
			else pl_atck_set( w, 20 ) ;
		}
		else {
			if( w->atck_level == 0 ) pl_atck_set( w, 21 ) ;
			else if( w->atck_level == 1 ) pl_atck_set( w, 22 ) ;
			else pl_atck_set( w, 23 ) ;
		}
	}
	else {
		if( w->atck_pk == 0 ){
			if( w->atck_level == 0 ) pl_atck_set( w, 24 ) ;
			else if( w->atck_level == 1 ) pl_atck_set( w, 25 ) ;
			else pl_atck_set( w, 26 ) ;
		}
		else {
			if( w->atck_level == 0 ) pl_atck_set( w, 27 ) ;
			else if( w->atck_level == 1 ) pl_atck_set( w, 28 ) ;
			else pl_atck_set( w, 29 ) ;
		}
	}
}

/****************************************************************/
/*			The commands										*/
/****************************************************************/
void pl33_com_ck( PLAYER_WORK *w )
{
	if( densetsu_ck( w ) ) return ;
	if( zenten_ck( w ) ) return ;
	if( kouten_ck( w ) ) return ;
	if( shinkuu_gadou_ck( w ) ) return ;
	if( kouryu_rekka_ck( w ) ) return ;
	if( hisshou_ck( w ) ) return ;
	if( kouryu_ck( w ) ) return ;
	if( gadou_ck( w ) ) return ;
	if( danku_ck( w ) ) return ;
	if( chouhatsu_ck( w ) ) return ;
	if( pl33_ex_ck( w ) ) return ;
}

/* the Shinkuu Gadouken */
static int shinkuu_gadou_ck( PLAYER_WORK *w )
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

/* the Kouryuu Rekka */
static int kouryu_rekka_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( com_236236k2( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

int pl33_ex_ck( PLAYER_WORK *w )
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

/* the Hisshou Buraiken */
static int hisshou_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;

	if( com_214214k( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Kouryuuken */
static int kouryu_ck( PLAYER_WORK *w )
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

/* the Gadouken */
static int gadou_ck( PLAYER_WORK *w )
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

/* the Dankuukyaku, on the ground or in the air */
static int danku_ck( PLAYER_WORK *w )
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
			w->pl_sp_kind = 10 ;
			w->atck_flag = 1 ;
			pl_sp_start_k( w, cw ) ;
			return 1 ;
		}
	}
	return 0 ;
}

/* the rolling taunt, forward */
static int zenten_ck( PLAYER_WORK *w )
{
	if( com_236s( w, &w->com_w[8] ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		return 1 ;
	}
	return 0 ;
}

/* the rolling taunt, back */
static int kouten_ck( PLAYER_WORK *w )
{
	if( com_214s( w, &w->com_w[9] ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 9 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		return 1 ;
	}
	return 0 ;
}

/* the taunt, on the ground or in the air */
static int chouhatsu_ck( PLAYER_WORK *w )
{
	if( com_start( w ) == 1 ){
		if( !w->jump_flag ){
			if( pl_sp_ok_ck( w ) == 1 ){
				pl_sp_set( w ) ;
				w->pl_sp_kind = 6 ;
				w->atck_flag = 0 ;
				w->rl_flag = w->rl_waza ;
				return 1 ;
			}
		}
		else if( pl_jsp_ok_ck( w ) == 1 ){
			pl_sp_set( w ) ;
			w->pl_sp_kind = 3 ;
			w->atck_flag = 0 ;
			return 1 ;
		}
	}
	return 0 ;
}

/* the Chouhatsu Densetsu: the taunts as a super combo */
static int densetsu_ck( PLAYER_WORK *w )
{
	if( com_236236s( w, &w->com_w[11] ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 11 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 0 ;
		return 1 ;
	}
	return 0 ;
}

int pl33_cancel_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 6 :
		w->atck_flag = 0 ;
		return 1 ;
	case 0 :
		return 1 ;
	case 2 :
		return 1 ;
	case 1 :
		if( w->shot_out_cnt == 0 ) return 1 ;
		break ;
	case 3 :
		if( w->jump_flag ) return 1 ;
		break ;
	case 11 :
	case 5 :
	case 7 :
		return pl_gauge_cancel_ck( w ) ;
	case 4 :
		if( !w->shot_out_cnt ) return pl_gauge_cancel_ck( w ) ;
		break ;
	}
	return 0 ;
}

void pl33_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl33_kouryu,
		pl33_gadou,
		pl33_danku,
		pl33_jchouhatsu,
		pl33_shinkuu_gadou,
		pl33_rekka,
		pl33_chouhatsu,
		pl33_hisshou,
		pl33_roll,
		pl33_roll,
		pl33_jdanku,
		pl33_densetsu,
		pl33_ex,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Kouryuuken											*/
/*==============================================================*/
static void pl33_kouryu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl33_kouryu0,
		pl33_kouryu1,
		pl33_kouryu2,
		pl33_kouryu3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

/* one time in eight, muteki_flag set and elem_disp held for three frames */
static void pl33_kouryu0( PLAYER_WORK *w )
{
	Sint32 spd = 0x50000 ;	/* the weak one's rise and the middle one's advance */

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x30000 ;
		w->rate_y = spd ;
		break ;
	case 1 :
		w->rate_x = spd ;
		w->rate_y = 0x70000 ;
		break ;
	case 2 :
		w->rate_x = 0x70000 ;
		w->rate_y = 0x90000 ;
		break ;
	}
	w->rate_gx = -0x8000 ;
	w->rate_gy = -0x6000 ;
	pl_spd_dir_set( w ) ;
	w->dir = 1 ;
	w->timer0 = 0 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 4 ) ;
	if( ( random() & 7 ) == 3 ){
		w->muteki_flag = 1 ;
		w->elem_disp = 6 ;
		w->timer0 = 3 ;
	}
	w->catch_ng_timer = 16 ;
}

static void pl33_kouryu1( PLAYER_WORK *w )
{
	if( w->timer0 > 0 ){
		if( -- w->timer0 > 0 ) w->elem_disp = 6 ;
	}
	else w->elem_disp = 0 ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->muteki_flag = 0 ;
		w->catch_ng_timer = 0 ;
		pl_jump_se_set( w ) ;
		ef_hop_set( w ) ;
	}
	pl_char_move( w ) ;
}

/* rising till the speed in x turns */
static void pl33_kouryu2( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( w->rate_gx > 0 ){
		if( w->rate_x >= 0 ){
			w->routine_3 ++ ;
			w->rate_gx = w->rate_x = 0 ;
		}
	}
	else if( w->rate_x <= 0 ){
		w->routine_3 ++ ;
		w->rate_gx = w->rate_x = 0 ;
	}
	pl_char_move( w ) ;
}

static void pl33_kouryu3( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_se_set( w ) ;
		w->atck_flag = 0 ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
	else if( !w->cg_type ) pl_char_move( w ) ;
}

/*==============================================================*/
/*			Gadouken											*/
/*==============================================================*/
static void pl33_gadou( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl33_gadou0,
		pl33_gadou1,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl33_gadou0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 7 ) ;
}

static void pl33_gadou1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		shl33_shot_set( w, 0 ) ;
		w->shot_out_cnt ++ ;
	}
}

/*==============================================================*/
/*			Dankuukyaku											*/
/*==============================================================*/
static void pl33_danku( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl33_danku0,
		pl33_danku1,
		pl33_danku2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl33_danku0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->jump_flag = 1 ;
	w->low_atck_flag = 1 ;
	w->dir = 1 ;
	pl_jump_se_set( w ) ;
	ef_hop_set( w ) ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 10 ) ;
}

static void pl33_danku1( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		if( w->atck_level == 0 ){
			w->rate_x = 0x48000 ;
			w->rate_gx = -0x600 ;
			w->rate_y = 0x78000 ;
			w->rate_gy = -0x8800 ;
		}
		else if( w->atck_level == 1 ){
			w->rate_x = 0x50000 ;
			w->rate_gx = -0x600 ;
			w->rate_y = 0x56000 ;
			w->rate_gy = -0x5400 ;
		}
		else {
			w->rate_x = 0x58000 ;
			w->rate_gx = -0x600 ;
			w->rate_y = 0x34000 ;
			w->rate_gy = -0x2000 ;
		}
		pl_spd_dir_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl33_danku2( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 16 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The taunt in the air								*/
/*==============================================================*/
static void pl33_jchouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl33_jchouhatsu0,
		pl33_jchouhatsu1,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl33_jchouhatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	pl_chouhatsu_set( w ) ;
	w->rate_gx = 0 ;
	pl_char_set( w, 2, 29 ) ;
}

static void pl33_jchouhatsu1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( pl_jump_move( w ) == 1 ){
		w->routine_3 ++ ;
		pl_land_se_set( w ) ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 24 ) ;
	}
}

/*==============================================================*/
/*			Shinkuu Gadouken									*/
/*==============================================================*/
static void pl33_shinkuu_gadou( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl33_shinkuu_gadou0,
		pl33_shinkuu_gadou1,
		pl33_shinkuu_gadou2,
		pl33_shinkuu_gadou3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl33_shinkuu_gadou0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 17 ) ;
}

static void pl33_shinkuu_gadou1( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 31, 88 ) ;
	}
	pl_char_move( w ) ;
}

static void pl33_shinkuu_gadou2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_shot_set( w ) ;
	}
}

static void pl33_shinkuu_gadou3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else if( w->cg_end_flag == 0 && w->cg_type != 0 ){
		w->cg_type = 0 ;
		shl33_shot_set( w, w->atck_level + 1 ) ;
		w->shot_out_cnt ++ ;
	}
}

/*==============================================================*/
/*			Kouryuu Rekka										*/
/*==============================================================*/
static void pl33_rekka( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl33_rekka0,
		pl33_rekka1,
		pl33_rekka2,
		pl33_rekka3,
		pl33_rekka4,
		pl33_rekka5,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl33_rekka0( PLAYER_WORK *w )
{
	static const Sint32 spd_tbl[] = { 0, 0x60000, 0x90000 } ;

	w->routine_3 ++ ;
	w->dir = 0 ;
	w->rate_x = spd_tbl[w->atck_level] ;
	w->rate_gx = -0x8000 ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 13 ) ;
}

static void pl33_rekka1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -17, 48 ) ;
	}
	pl_char_move( w ) ;
}

/* the kicks on the ground, slowing */
static void pl33_rekka2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		if( w->sa_stop_flag != 0 ){
			w->sa_stop_flag = 0 ;
			pl_se62_set( w ) ;
			pl_sa_atck_set( w ) ;
		}
		pl_move_x_dir( w ) ;
		if( w->rate_x < 0 ){
			w->routine_3 ++ ;
			pl_spd_x_clear( w ) ;
		}
	}
}

static void pl33_rekka3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type < 0 ){
		w->routine_3 ++ ;
		w->rate_y = 0x90000 ;
		w->rate_gy = -0x6000 ;
	}
	pl_move_x_dir( w ) ;
	if( w->rate_x < 0 ) pl_spd_x_clear( w ) ;
}

/* the last kick, rising */
static void pl33_rekka4( PLAYER_WORK *w )
{
	if( w->cg_type == 0 ){
		if( w->jump_flag == 0 ){
			w->jump_flag = 1 ;
			w->sjump_flag = 1 ;
			pl_jump_se_set( w ) ;
			w->sjump_flag = 0 ;
			ef_hop_set( w ) ;
		}
		pl_move_y( w ) ;
		if( w->rate_y < 0 ) w->routine_3 ++ ;
	}
	pl_char_move( w ) ;
}

static void pl33_rekka5( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		w->atck_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_move( w ) ;
	}
	else if( w->cg_type == 0 ) pl_char_move( w ) ;
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl33_chouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl33_chouhatsu0,
		pl33_chouhatsu1,
	} ;

	tbl[w->routine_3]( w ) ;
}

/* standing or crouching: the player by the stick held down */
static void pl33_chouhatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	pl_chouhatsu_set( w ) ;
	if( !w->cpu_flag ){
		if( !( w->atck_sw & KEY_DOWN ) ){
			w->stand_flag = 0 ;
			w->timer = 64 ;
			pl_char_set( w, 2, 27 ) ;
		}
		else {
			pl_char_set( w, 2, 28 ) ;
			w->timer = 80 ;
			w->stand_flag = 1 ;
		}
	}
	else if( w->stand_flag == 0 ){
		w->timer = 64 ;
		pl_char_set( w, 2, 27 ) ;
	}
	else {
		w->timer = 80 ;
		pl_char_set( w, 2, 28 ) ;
	}
}

static void pl33_chouhatsu1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer < 0 ){
		if( w->stand_flag == 0 ) pl_nml_set( w ) ;
		else pl_crouch_set( w ) ;
	}
}

/*==============================================================*/
/*			Hisshou Buraiken									*/
/*==============================================================*/
static void pl33_hisshou( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl33_hisshou0,
		pl33_hisshou1,
		pl33_hisshou2,
		pl33_hisshou3,
		pl33_hisshou4,
		pl33_hisshou5,
		pl33_hisshou6,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl33_hisshou0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->dir = 1 ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 21 ) ;
}

static void pl33_hisshou1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 6, 85 ) ;
	}
	pl_char_move( w ) ;
}

static void pl33_hisshou2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

static void pl33_hisshou3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ) w->routine_3 ++ ;
}

/* the last kick, a leap */
static void pl33_hisshou4( PLAYER_WORK *w )
{
	static const Sint32 spd_tbl[] = { 0x30000, 0x60000, 0x90000 } ;

	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_se_set( w ) ;
		ef_hop_set( w ) ;
		w->rate_x = spd_tbl[w->atck_level] ;
		w->rate_gx = -0x8000 ;
		w->rate_y = 0x90000 ;
		w->rate_gy = -0x6000 ;
		pl_spd_dir_set( w ) ;
	}
}

static void pl33_hisshou5( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( w->rate_gx < 0 ){
		if( w->rate_x < 0 ) w->routine_3 ++ ;
	}
	else if( w->rate_x > 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl33_hisshou6( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		w->atck_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
	else if( w->cg_type == 0 ) pl_char_move( w ) ;
}

/*==============================================================*/
/*			The rolling taunts									*/
/*==============================================================*/
static void pl33_roll( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl33_roll0,
		pl33_roll1,
		pl33_roll2,
	} ;

	tbl[w->routine_3]( w ) ;
}

/* forward or back */
static void pl33_roll0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->jump_flag = 0 ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
	pl_se62_set( w ) ;
	if( w->pl_sp_kind == 8 ){
		w->rate_x = 0x40000 ;
		w->rate_gx = 0 ;
		pl_char_set( w, 2, 18 ) ;
	}
	else {
		w->rate_x = -0x30000 ;
		w->rate_gx = 0 ;
		pl_char_set( w, 2, 19 ) ;
	}
	pl_spd_dir_set( w ) ;
}

/* the taunt once the roll ends */
static void pl33_roll1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		w->timer0 = 72 ;
		w->rl_flag = w->rl_waza ;
		pl_chouhatsu_set( w ) ;
		if( w->pl_sp_kind == 8 ) pl_char_set( w, 2, 20 ) ;
		else pl_char_set( w, 2, 49 ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_type != 0 ) pl_move_x( w ) ;
	}
}

static void pl33_roll2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer0 <= 0 ) pl_nml_set( w ) ;
}

/*==============================================================*/
/*			Dankuukyaku in the air								*/
/*==============================================================*/
static void pl33_jdanku( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl33_jdanku0,
		pl33_jdanku1,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

/* the speeds by the strength; from a jump back, half the speed in x */
static void pl33_jdanku0( PLAYER_WORK *w )
{
	static const Sint32 spd_tbl[3][4] = {
		{ 0x10000, -0x600, 0x38000, -0x8800 },
		{ 0x20000, -0x600, 0x38000, -0x5000 },
		{ 0x30000, -0x600, 0x38000, -0x2000 },
	} ;

	Sint32 x ;

	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	w->rate_y = spd_tbl[w->atck_level][2] ;
	w->rate_gy = spd_tbl[w->atck_level][3] ;
	x = spd_tbl[w->atck_level][0] ;
	w->rate_gx = spd_tbl[w->atck_level][1] ;
	if( w->dir < 0 ){
		x = -x ;
		w->rate_x = w->rate_x >> 1 ;
	}
	if( !w->rl_flag ) x = -x ;
	w->rate_x += x ;
	pl_char_set( w, 2, w->atck_level + 39 ) ;
}

static void pl33_jdanku1( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		w->stand_flag = 1 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 16 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Chouhatsu Densetsu									*/
/*==============================================================*/
static void pl33_densetsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl33_densetsu0,
		pl33_densetsu1,
		pl33_densetsu2,
		pl33_densetsu_roll,
		pl33_densetsu_taunt,
		pl33_densetsu_roll,
		pl33_densetsu_taunt,
		pl33_densetsu_roll,
		pl33_densetsu_taunt,
		pl33_densetsu_roll,
		pl33_densetsu_taunt,
		pl33_densetsu_roll,
		pl33_densetsu_taunt,
		pl33_densetsu_roll,
		pl33_densetsu3,
		pl33_densetsu4,
		pl33_densetsu5,
		pl33_densetsu6,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl33_densetsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
	w->atck_level = 2 ;
	w->orig_cancel_ng = 1 ;
	w->dir = 1 ;
	pl_sa_freeze_set( w ) ;
	w->gauge = 0 ;
	pl_char_set( w, 2, 3 ) ;
}

static void pl33_densetsu1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		w->timer = 50 ;
		pl_sa_ef_set( w, -38, 62 ) ;
	}
	pl_char_move( w ) ;
}

/* timer from here counts the taunts */
static void pl33_densetsu2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer == 0 ){
		w->routine_3 ++ ;
		w->timer = 0 ;
		w->timer0 = 0 ;
		w->timer1 = 1 ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

/* a roll forward */
static void pl33_densetsu_roll( PLAYER_WORK *w )
{
	if( -- w->timer1 == 0 ){
		w->routine_3 ++ ;
		w->rate_x = 0x48000 ;
		w->rate_gx = 0 ;
		pl_spd_dir_set( w ) ;
		pl_char_set( w, 2, 33 ) ;
		pl_se62_set( w ) ;
	}
	pl_char_move( w ) ;
}

/* a taunt, each with its line and its points; none once the round is over */
static void pl33_densetsu_taunt( PLAYER_WORK *w )
{
	static const Uint8 voice_tbl[] = { 17, 7, 18, 19, 22 } ;
	static const Uint8 time_tbl[] = { 48, 48, 48, 66, 60 } ;
	static const Sint32 score_tbl[] = { 1, 10, 100, 1000, 10000 } ;

	if( w->cg_end_flag < 0 ){
		if( !Sys->fight_stop || !Sys->time_over || !Sys->join_flag ){
			w->routine_3 ++ ;
			pl_sound_set( w, voice_tbl[w->timer] ) ;
			w->timer1 = time_tbl[w->timer] ;
			score_add( w, score_tbl[w->timer], -1 ) ;
			w->timer ++ ;
			w->timer0 ++ ;
			w->rl_flag = w->rl_waza ;
			pl_chouhatsu_set( w ) ;
			pl_char_set( w, 2, 30 ) ;
		}
		else pl_crouch_set( w ) ;
	}
	else {
		if( w->cg_type != 0 ) pl_move_x( w ) ;
		pl_char_move( w ) ;
	}
}

static void pl33_densetsu3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->timer1 = 48 ;
		pl_char_set( w, 2, 31 ) ;
	}
	else {
		if( w->cg_type ) pl_move_x( w ) ;
		pl_char_move( w ) ;
	}
}

/* the leap */
static void pl33_densetsu4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->sjump_flag = 1 ;
		pl_jump_se_set( w ) ;
		w->sjump_flag = 0 ;
		ef_hop_set( w ) ;
		w->rate_x = 0x1c000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x80000 ;
		w->rate_gy = -0x5000 ;
		pl_spd_dir_set( w ) ;
		score_add( w, 100000, -1 ) ;
	}
}

/* landed: points, and super combo gauge for both, by their grooves */
static void pl33_densetsu5( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		if( Sys->fight_stop == 0 || Sys->time_over == 0 || Sys->join_flag == 0 ){
			w->timer0 = 112 ;
			w->rl_flag = w->rl_waza ;
			score_add( w, 100000, -1 ) ;
			switch( w->groove_type ){
			case 0 :
				pl_gauge_add( w, 168 ) ;
				break ;
			case 1 :
				pl_gauge_add( w, 144 ) ;
				break ;
			case 2 :
				pl_gauge_add( w, 192 ) ;
				break ;
			case 3 :
				pl_gauge_add( w, 100 ) ;
				break ;
			case 4 :
				pl_gauge_add( w, 216 ) ;
				break ;
			case 5 :
				pl_gauge_add( w, 72 ) ;
				break ;
			case -1 :
				break ;
			}
			pl_gauge_max_ck( w ) ;
			switch( em->groove_type ){
			case 0 :
				pl_gauge_add( em, 64 ) ;
				break ;
			case 1 :
				pl_gauge_add( em, 55 ) ;
				break ;
			case 2 :
				pl_gauge_add( em, 73 ) ;
				break ;
			case 3 :
				pl_gauge_add( em, 37 ) ;
				break ;
			case 4 :
				pl_gauge_add( em, 82 ) ;
				break ;
			case 5 :
				pl_gauge_add( em, 28 ) ;
				break ;
			case -1 :
				break ;
			}
			pl_gauge_max_ck( em ) ;
			pl_char_set( w, 2, 32 ) ;
		}
		else pl_nml_set( w ) ;
	}
}

static void pl33_densetsu6( PLAYER_WORK *w )
{
	if( -- w->timer0 == 0 ){
		pl_sound_set( w, 21 ) ;
		pl_nml_set( w ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The EX move											*/
/*==============================================================*/
static void pl33_ex( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl33_ex0,
		pl33_ex1,
		pl33_ex2,
		pl33_ex3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl33_ex0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0x50000 ;
	w->rate_y = 0x70000 ;
	w->rate_gx = -0x8000 ;
	w->rate_gy = -0x6000 ;
	pl_char_set( w, 2, 50 ) ;
}

static void pl33_ex1( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_se_set( w ) ;
		ef_hop_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl33_ex2( PLAYER_WORK *w )
{
	pl_move_dir( w ) ;
	if( w->rate_x < 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl33_ex3( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_se_set( w ) ;
		w->atck_flag = 0 ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
	else if( !w->cg_type ) pl_char_move( w ) ;
}

/****************************************************************/
/*			The throw											*/
/****************************************************************/
void pl33_catch( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl33_catch_0,
		pl33_catch_1,
		pl33_catch_2,
		pl33_catch_3,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl33_catch_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag ^= 1 ;
	if( w->catch_pk == 0 ) pl_char_set( w, 2, 0 ) ;
	else pl_char_set( w, 2, 0 ) ;
}

static void pl33_catch_1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( !w->catch_pk ) pl_catch_set( w, 87 ) ;
		else pl_catch_set( w, 88 ) ;
	}
	else pl_char_move( w ) ;
}

/* then a taunt, standing or crouching */
static void pl33_catch_2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->rl_flag ^= 1 ;
		w->timer = 32 ;
		if( !w->catch_pk ){
			w->stand_flag = 0 ;
			pl_char_set( w, 2, 27 ) ;
		}
		else {
			w->stand_flag = 1 ;
			pl_char_set( w, 2, 28 ) ;
		}
	}
	else pl_char_move( w ) ;
}

static void pl33_catch_3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer < 0 ){
		if( w->stand_flag == 0 ) pl_nml_set( w ) ;
		else pl_crouch_set( w ) ;
	}
}
