/* Kim Kaphwan (character 21): his win poses, entrance, normal attacks, special moves and super combos,
   each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl21_def.h"

static void pl21_t3_0( PLAYER_WORK *w ) ;
static void pl21_t3_1( PLAYER_WORK *w ) ;
static void pl21_t3_2( PLAYER_WORK *w ) ;
static void pl21_t3_3( PLAYER_WORK *w ) ;
static void pl21_appear_0( PLAYER_WORK *w ) ;
static void pl21_appear_1( PLAYER_WORK *w ) ;
static void pl21_atck_p0( PLAYER_WORK *w ) ;
static void pl21_atck_k0( PLAYER_WORK *w ) ;
static void pl21_atck_k2( PLAYER_WORK *w ) ;
static void pl21_atck_cp0( PLAYER_WORK *w ) ;
static void pl21_atck_ck0( PLAYER_WORK *w ) ;
int pl21_ex_ck( PLAYER_WORK *w ) ;
static int jhouou_ck( PLAYER_WORK *w ) ;
static int tenbu_ck( PLAYER_WORK *w ) ;
static int houou_ck( PLAYER_WORK *w ) ;
static int ryuusei_ck( PLAYER_WORK *w ) ;
static int hishou_ck( PLAYER_WORK *w ) ;
static int hangetsu_ck( PLAYER_WORK *w ) ;
static int hienzan_ck( PLAYER_WORK *w ) ;
static int sp12_ck( PLAYER_WORK *w ) ;
static int haki_ck( PLAYER_WORK *w ) ;
static int chouhatsu_ck( PLAYER_WORK *w ) ;
static void pl21_kick( PLAYER_WORK *w ) ;
static void pl21_kick0( PLAYER_WORK *w ) ;
static void pl21_kick1( PLAYER_WORK *w ) ;
static void pl21_kick_end( PLAYER_WORK *w ) ;
static void pl21_cpu_kick( PLAYER_WORK *w ) ;
static void pl21_cpu_kick0( PLAYER_WORK *w ) ;
static void pl21_cpu_kick1( PLAYER_WORK *w ) ;
static void pl21_cpu_kick2( PLAYER_WORK *w ) ;
static void pl21_cpu_kick3( PLAYER_WORK *w ) ;
static void pl21_hangetsu( PLAYER_WORK *w ) ;
static void pl21_hangetsu0( PLAYER_WORK *w ) ;
static void pl21_hangetsu1( PLAYER_WORK *w ) ;
static void pl21_hangetsu2( PLAYER_WORK *w ) ;
static void pl21_hienzan( PLAYER_WORK *w ) ;
static void pl21_hienzan0( PLAYER_WORK *w ) ;
static void pl21_hienzan1( PLAYER_WORK *w ) ;
static int pl21_hienzan_move( PLAYER_WORK *w ) ;
static void pl21_hienzan2( PLAYER_WORK *w ) ;
static void pl21_hienzan3( PLAYER_WORK *w ) ;
static void pl21_hienzan4( PLAYER_WORK *w ) ;
static void pl21_haki( PLAYER_WORK *w ) ;
static void pl21_haki0( PLAYER_WORK *w ) ;
static void pl21_haki1( PLAYER_WORK *w ) ;
static void pl21_hishou( PLAYER_WORK *w ) ;
static void pl21_hishou0( PLAYER_WORK *w ) ;
static void pl21_hishou1( PLAYER_WORK *w ) ;
static void pl21_hishou2( PLAYER_WORK *w ) ;
static void pl21_chouhatsu( PLAYER_WORK *w ) ;
static void pl21_chouhatsu0( PLAYER_WORK *w ) ;
static void pl21_ryuusei( PLAYER_WORK *w ) ;
static void pl21_ryuusei0( PLAYER_WORK *w ) ;
static void pl21_ryuusei1( PLAYER_WORK *w ) ;
static void pl21_ryuusei2( PLAYER_WORK *w ) ;
static void pl21_houou( PLAYER_WORK *w ) ;
static void pl21_houou0( PLAYER_WORK *w ) ;
static void pl21_houou1( PLAYER_WORK *w ) ;
static void pl21_houou2( PLAYER_WORK *w ) ;
static void pl21_houou3( PLAYER_WORK *w ) ;
static void pl21_houou4( PLAYER_WORK *w ) ;
static void pl21_houou5( PLAYER_WORK *w ) ;
static void pl21_houou6( PLAYER_WORK *w ) ;
static void pl21_houou7( PLAYER_WORK *w ) ;
static void pl21_houou8( PLAYER_WORK *w ) ;
static void pl21_houou9( PLAYER_WORK *w ) ;
static void pl21_jhouou( PLAYER_WORK *w ) ;
static void pl21_jhouou0( PLAYER_WORK *w ) ;
static void pl21_jhouou1( PLAYER_WORK *w ) ;
static void pl21_jhouou2( PLAYER_WORK *w ) ;
static int pl21_jhouou_land( PLAYER_WORK *w ) ;
static void pl21_jhouou3( PLAYER_WORK *w ) ;
static void pl21_jhouou4( PLAYER_WORK *w ) ;
static void pl21_jhouou5( PLAYER_WORK *w ) ;
static void pl21_jhouou6( PLAYER_WORK *w ) ;
static void pl21_jhouou8( PLAYER_WORK *w ) ;
static void pl21_tenbu( PLAYER_WORK *w ) ;
static void pl21_tenbu0( PLAYER_WORK *w ) ;
static void pl21_tenbu1( PLAYER_WORK *w ) ;
static void pl21_tenbu2( PLAYER_WORK *w ) ;
static void pl21_tenbu3( PLAYER_WORK *w ) ;
static void pl21_ex( PLAYER_WORK *w ) ;
static void pl21_ex0( PLAYER_WORK *w ) ;
static void pl21_ex1( PLAYER_WORK *w ) ;
static void pl21_ex2( PLAYER_WORK *w ) ;
static void pl21_kick_set( PLAYER_WORK *w ) ;
static void pl21_sp12( PLAYER_WORK *w ) ;
static void pl21_sp12_0( PLAYER_WORK *w ) ;
static void pl21_sp12_1( PLAYER_WORK *w ) ;
static void pl21_sp12_2( PLAYER_WORK *w ) ;
static void pl21_sp12_3( PLAYER_WORK *w ) ;
static void pl21_sp12_4( PLAYER_WORK *w ) ;
static void pl21_sp12_5( PLAYER_WORK *w ) ;
static void pl21_catch_t0( PLAYER_WORK *w ) ;
static void pl21_catch_t1( PLAYER_WORK *w ) ;
static void pl21_catch_t2( PLAYER_WORK *w ) ;
static void pl21_catch_h0( PLAYER_WORK *w ) ;
static void pl21_catch_h1( PLAYER_WORK *w ) ;

/****************************************************************/
/*			His effects: none									*/
/****************************************************************/
void pl21_ef_set( PLAYER_WORK *w )
{
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl21_t3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl21_t3_0,
		pl21_t3_1,
		pl21_t3_2,
		pl21_t3_3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl21_t3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl21_t3_1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by the win's kind */
static void pl21_t3_2( PLAYER_WORK *w )
{
	static Uint8 win_tbl[16] = {
		0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3,
	} ;

	w->routine_3 ++ ;
	pl_char_set( w, 0, win_tbl[w->win_no] + 44 ) ;
}

static void pl21_t3_3( PLAYER_WORK *w )
{
	pl_act_end( w ) ;
}

/****************************************************************/
/*			The entrance: his own, and others' against some		*/
/****************************************************************/
void pl21_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl21_appear_0,
		pl21_appear_1,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl21_appear_0( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	w->routine_3 ++ ;
	switch( em->pl_type ){
	case PL_KIM :
		pl_char_set( w, 0, 81 ) ;
		break ;
	case PL_CHANG :
		pl_char_set( w, 0, 82 ) ;
		break ;
	case PL_BISON :
	case PL_BALROG :
	case PL_VEGA :
	case PL_AKUMA :
	case PL_EVIL_RYU :
	case PL_IORI :
	case PL_GEESE :
	case PL_RAIDEN :
	case PL_YAMAZAKI :
	case PL_RUGAL :
	case PL_VICE :
	case PL_OROCHI_IORI :
	case PL_GOD_RUGAL :
	case PL_SHIN_GOUKI :
	case PL_ROLENTO :
		pl_char_set( w, 0, 80 ) ;
		break ;
	default :
		if( w->pl_index == Sys->winner ){
			pl_nml_set( w ) ;
			return ;
		}
		pl_char_set( w, 0, 36 ) ;
		break ;
	}
}

/* his words, against himself and against Chang */
static void pl21_appear_1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( Sys->move_stop ) return ;
	if( w->cg_end_flag < 0 ){		/* the fight starts */
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = 0 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
		w->entrance_flag = 0 ;
		pl_char_set( w, 0, 0 ) ;
		return ;
	}
	else pl_char_move( w ) ;
	if( w->cg_type == 1 && em->pl_type == PL_KIM ){
		pl_voice_set( w, w->pl_index == 0 ? 0 : 6 ) ;
		w->cg_type = 0 ;
	}
	else if( w->cg_type == 2 && em->pl_type == PL_CHANG ){
		pl_sound_set( w, 16 ) ;
		w->cg_type = 0 ;
	}
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl21_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl21_atck_p0,
		pl_atck_wait,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl21_atck_k0,
		pl_atck_wait,
		pl21_atck_k2,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl21_atck_cp0,
		pl_atck_wait,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl21_atck_ck0,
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
static void pl21_atck_p0( PLAYER_WORK *w )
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

/* the kicks, near and far; the heavy one, or forward and heavy, goes on to a second while it is held */
static void pl21_atck_k0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_dist < 42 ) no = 6 ;
		else no = 7 ;
		break ;
	case 1 :
		if( w->em_dist < 48 ) no = 8 ;
		else no = 9 ;
		break ;
	case 2 :
		w->routine_3 = 2 ;
		if( w->atck_sw & KEY_FORWARD ){
			no = 30 ;
			PL21_LW( w )->kick2_no = 8 ;
			PL21_LW( w )->kick2_sw = 64 ;
		}
		else {
			if( w->em_dist < 52 ) no = 10 ;
			else no = 11 ;
			PL21_LW( w )->kick2_no = 9 ;
			PL21_LW( w )->kick2_sw = 64 ;
		}
		break ;
	}
	pl_atck_set( w, no ) ;
}

static void pl21_atck_k2( PLAYER_WORK *w )
{
	if( w->cg_type != 0 ){
		if( ( w->atck_sw & PL21_LW( w )->kick2_sw ) == PL21_LW( w )->kick2_sw ) pl21_kick_set( w ) ;
	}
	pl_atck_wait( w ) ;
}

/* the crouching punches */
static void pl21_atck_cp0( PLAYER_WORK *w )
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

/* the crouching kicks */
static void pl21_atck_ck0( PLAYER_WORK *w )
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
/*			The attacks in the air								*/
/****************************************************************/
void pl21_jatck( PLAYER_WORK *w )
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
/*			The commands, the strongest first					*/
/****************************************************************/
void pl21_com_ck( PLAYER_WORK *w )
{
	if( jhouou_ck( w ) ) return ;
	if( houou_ck( w ) ) return ;
	if( tenbu_ck( w ) ) return ;
	if( hangetsu_ck( w ) ) return ;
	if( hishou_ck( w ) ) return ;
	if( sp12_ck( w ) ) return ;
	if( hienzan_ck( w ) ) return ;
	if( ryuusei_ck( w ) ) return ;
	if( haki_ck( w ) ) return ;
	if( chouhatsu_ck( w ) ) return ;
	if( pl21_ex_ck( w ) ) return ;
}

int pl21_ex_ck( PLAYER_WORK *w )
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

/****************************************************************/
/*			Whether the special move can be cancelled			*/
/****************************************************************/
int pl21_cancel_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 7 :
	case 10 :
		return pl_gauge_cancel_ck( w ) ;
	default :
		break ;
	case 8 :
		if( w->jump_flag ) return pl_gauge_cancel_ck( w ) ;
		break ;
	case 4 :
		if( w->jump_flag ) return 1 ;
		break ;
	case 5 :
		w->atck_flag = 0 ;
	case 1 :
	case 3 :
	case 0 :
	case 2 :
		return 1 ;
	}
	return 0 ;
}

/* the Houou Kyaku in the air */
static int jhouou_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[8] ;

	if( com_236321k( w, cw ) == 1 && w->jump_flag && !pl_land_y_ck( w, -24 ) && pl_gauge_ck( w ) == 1
	 && pl_jsa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->atck_flag = 1 ;
		pl_sa_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Houou Tenbu Kyaku */
static int tenbu_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[10] ;

	if( com_236236k2( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 10 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Houou Kyaku; the Haki Kyaku can go into it */
static int houou_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;
	Uint8 lv = w->atck_level ;

	if( com_2141236k( w, cw ) == 1 && pl_gauge_ck( w ) == 1 ){
		if( pl_sa_ok_ck( w ) == 1 ){
			pl_sa_set( w ) ;
			w->pl_sp_kind = 7 ;
			w->rl_flag = w->rl_waza ;
			w->atck_flag = 1 ;
			pl_sa_start_k( w, cw ) ;
			return 1 ;
		}
		if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 7 && w->pl_sp_kind == 3
		 && !PL21_LW( w )->houou_flag ){
			PL21_LW( w )->houou_flag = 1 ;
			pl_sa_start_k( w, cw ) ;
			PL21_LW( w )->haki_level = w->atck_level ;
			w->atck_level = lv ;
		}
	}
	return 0 ;
}

/* the Ryuuseiraku */
static int ryuusei_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( com_tame28p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Hishou Kyaku, in the air */
static int hishou_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( com_236k( w, cw ) == 1 && w->jump_flag && !pl_land_y_ck( w, -24 ) && pl_jsp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Hangetsuzan */
static int hangetsu_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( com_214k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Hienzan */
static int hienzan_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( com_tame28k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* back held, then forward with a kick */
static int sp12_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[12] ;

	if( com_tame46k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 12 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Haki Kyaku */
static int haki_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( com_22k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 3 ;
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
		w->pl_sp_kind = 5 ;
		w->atck_flag = 0 ;
		w->rl_flag = w->rl_waza ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
/* the computer's: its heavy kick's second kicks are its own */
void pl21_cpu_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl21_cpu_kick,
		pl21_hangetsu,
		pl21_hienzan,
		pl21_haki,
		pl21_hishou,
		pl21_chouhatsu,
		pl21_ryuusei,
		pl21_houou,
		pl21_jhouou,
		pl21_hienzan,
		pl21_tenbu,
		pl21_ex,
		pl21_sp12,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

void pl21_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl21_kick,
		pl21_hangetsu,
		pl21_hienzan,
		pl21_haki,
		pl21_hishou,
		pl21_chouhatsu,
		pl21_ryuusei,
		pl21_houou,
		pl21_jhouou,
		pl21_hienzan,
		pl21_tenbu,
		pl21_ex,
		pl21_sp12,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			The heavy kick's second kicks						*/
/*==============================================================*/
/* its steps from 3 on are pl21_cpu_kick's, whose table follows this one */
static void pl21_kick( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl21_kick0,
		pl21_kick1,
		pl21_kick_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl21_kick0( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->atck_flag = 0 ;
		pl_char_set( w, 2, 0 ) ;
	}
	else {
		pl_char_move( w ) ;
		pl_step_move( w ) ;
	}
}

/* while its button is held, a kick by the button pressed: one turns into a guard */
static void pl21_kick1( PLAYER_WORK *w )
{
	if( ( w->atck_sw & PL21_LW( w )->kick2_sw ) != PL21_LW( w )->kick2_sw ){
		w->routine_3 = 2 ;
		pl_char_set( w, 2, 1 ) ;
	}
	else if( ( w->pl_sw.on & KEY_MP ) == KEY_MP ){
		w->routine_3 = 2 ;
		w->atck_flag = 1 ;
		pl_char_set( w, 2, 2 ) ;
		w->rate_x = w->rate_gx = 0 ;
		if( w->atck_sw & KEY_FORWARD ){
			w->rate_x = 0x30000 ;
			w->rate_gx = -0x1800 ;
		}
		else if( w->atck_sw & KEY_BACK ){
			w->rate_x = -0x28000 ;
			w->rate_gx = 0x1800 ;
		}
		w->rate_y = w->rate_gy = 0 ;
	}
	else if( ( w->pl_sw.on & KEY_LP ) == KEY_LP ){
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = 0 ;
		w->routine_2 = 5 ;
		w->routine_3 = 1 ;
		w->att_hit_ok = 0 ;
		w->shot_hit_ok = 0 ;
		w->atck_flag = 1 ;
		w->escape_ng = 0 ;
		w->rl_flag = w->rl_waza ;
		w->low_atck_flag = 0 ;
		w->atemi_ng = 0 ;
		w->catch_ng_timer = 0 ;
		w->rate_x = w->rate_gx = 0 ;
		w->rate_y = w->rate_gy = 0 ;
		w->atck_flag = 1 ;
		w->obj_flag = 0 ;
		w->col.a = 1.0f ;
		w->cancel_flag = 11 ;
		w->sp_cancel_flag = 11 ;
		pl_char_set( w, 2, 3 ) ;
		nml_05( w ) ;
	}
	else if( ( w->pl_sw.on & KEY_MK ) == KEY_MK ){
		w->routine_3 = 2 ;
		w->atck_flag = 1 ;
		pl_char_set( w, 2, 4 ) ;
		w->rate_x = w->rate_gx = 0 ;
		w->rate_y = w->rate_gy = 0 ;
	}
	else if( ( w->pl_sw.on & KEY_HP ) == KEY_HP ){
		w->routine_3 = 2 ;
		w->atck_flag = 1 ;
		pl_char_set( w, 2, 5 ) ;
		w->rate_x = w->rate_gx = 0 ;
		w->rate_y = w->rate_gy = 0 ;
	}
	else if( ( w->pl_sw.on & KEY_LK ) == KEY_LK ){
		w->routine_3 = 2 ;
		w->atck_flag = 1 ;
		pl_char_set( w, 2, 6 ) ;
		w->rate_x = w->rate_gx = 0 ;
		w->rate_y = w->rate_gy = 0 ;
	}
	else {
		if( w->rl_flag != w->rl_waza ){
			w->rl_flag = w->rl_waza ;
			pl_char_set( w, 2, 7 ) ;
		}
		pl_char_move( w ) ;
	}
}

static void pl21_kick_end( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		pl_char_move( w ) ;
		pl_step_move( w ) ;
		if( w->cg_type ) pl_move_dir( w ) ;
	}
}

/*==============================================================*/
/*			The heavy kick's second kick, the computer's		*/
/*==============================================================*/
static void pl21_cpu_kick( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl21_cpu_kick0,
		pl21_cpu_kick1,
		pl21_cpu_kick2,
		pl21_cpu_kick3,
		pl21_kick_end,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl21_cpu_kick0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	w->atck_flag = 1 ;
	if( w->atck_sw & KEY_FORWARD ){
		no = 30 ;
		PL21_LW( w )->kick2_no = 8 ;
		PL21_LW( w )->kick2_sw = 64 ;
	}
	else {
		if( w->em_dist < 48 ) no = 10 ;
		else no = 11 ;
		PL21_LW( w )->kick2_no = 9 ;
		PL21_LW( w )->kick2_sw = 64 ;
	}
	pl_atck_set( w, no ) ;
}

static void pl21_cpu_kick1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_step_move( w ) ;
	if( w->cg_type ){
		pl_char_set( w, 2, PL21_LW( w )->kick2_no ) ;
		w->routine_3 ++ ;
		w->atck_flag = 0 ;
		w->stand_flag = 0 ;
	}
}

static void pl21_cpu_kick2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 0 ) ;
		w->timer0 = 2 ;
	}
	else {
		pl_char_move( w ) ;
		pl_step_move( w ) ;
	}
}

/* the computer's choice of what follows, by its level */
static void pl21_cpu_kick3( PLAYER_WORK *w )
{
	if( w->rl_flag != w->rl_waza ){
		w->rl_flag = w->rl_waza ;
		pl_char_set( w, 2, 7 ) ;
	}
	pl_char_move( w ) ;
	w->rate_x = w->rate_gx = 0 ;
	w->rate_y = w->rate_gy = 0 ;
	w->timer0 -- ;
	if( w->timer0 > 0 ) return ;
	w->routine_3 = 4 ;
	w->atck_flag = 1 ;
	switch( w->em_r_buff2 & 15 ){
	case 1 :
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = 0 ;
		w->routine_2 = 5 ;
		w->routine_3 = 1 ;
		w->att_hit_ok = 0 ;
		w->shot_hit_ok = 0 ;
		w->atck_flag = 1 ;
		w->escape_ng = 0 ;
		w->rl_flag = w->rl_waza ;
		w->low_atck_flag = 0 ;
		w->atemi_ng = 0 ;
		w->catch_ng_timer = 0 ;
		w->rate_x = w->rate_gx = 0 ;
		w->rate_y = w->rate_gy = 0 ;
		w->atck_flag = 1 ;
		w->obj_flag = 0 ;
		w->col.a = 1.0f ;
		w->cancel_flag = 5 ;
		w->sp_cancel_flag = 8 ;
		pl_char_set( w, 2, 3 ) ;
		nml_05( w ) ;
		break ;
	case 2 :
		w->atck_flag = 1 ;
		pl_char_set( w, 2, 2 ) ;
		w->rate_x = w->rate_gx = 0 ;
		if( w->atck_sw & KEY_FORWARD ){
			w->rate_x = 0x30000 ;
			w->rate_gx = -0x1800 ;
		}
		else if( w->atck_sw & KEY_BACK ){
			w->rate_x = -0x28000 ;
			w->rate_gx = 0x1800 ;
		}
		w->rate_y = w->rate_gy = 0 ;
		break ;
	case 3 :
		w->atck_flag = 1 ;
		pl_char_set( w, 2, 5 ) ;
		w->rate_x = w->rate_gx = 0 ;
		w->rate_y = w->rate_gy = 0 ;
		break ;
	case 4 :
		w->atck_flag = 1 ;
		pl_char_set( w, 2, 6 ) ;
		w->rate_x = w->rate_gx = 0 ;
		w->rate_y = w->rate_gy = 0 ;
		break ;
	case 5 :
		w->atck_flag = 1 ;
		pl_char_set( w, 2, 4 ) ;
		w->rate_x = w->rate_gx = 0 ;
		w->rate_y = w->rate_gy = 0 ;
		break ;
	default :
		if( random() & 1 ){
			if( w->rl_flag != w->rl_waza ){
				w->rl_flag = w->rl_waza ;
				pl_char_set( w, 2, 7 ) ;
			}
		}
		else {
			pl_char_set( w, 2, 1 ) ;
			w->atck_flag = 0 ;
		}
		break ;
	}
}

/*==============================================================*/
/*			Hangetsuzan											*/
/*==============================================================*/
static void pl21_hangetsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl21_hangetsu0,
		pl21_hangetsu1,
		pl21_hangetsu2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl21_hangetsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x36000 ;
		w->rate_y = 0x30000 ;
		break ;
	case 1 :
		w->rate_x = 0x51000 ;
		w->rate_y = 0x38000 ;
		break ;
	case 2 :
		w->rate_x = 0x6c000 ;
		w->rate_y = 0x40000 ;
		break ;
	}
	w->rate_gx = 0 ;
	w->rate_gy = -0x6000 ;
	pl_spd_dir_set( w ) ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 10 ) ;
}

static void pl21_hangetsu1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_hop_set( w ) ;
	}
}

static void pl21_hangetsu2( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	pl_char_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, w->atck_level + 13 ) ;
		pl_se_set( w, 50 ) ;
		ef_land_shake_set( w, 0, 0 ) ;
	}
}

/*==============================================================*/
/*			Hienzan												*/
/*==============================================================*/
static void pl21_hienzan( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl21_hienzan0,
		pl21_hienzan1,
		pl21_hienzan2,
		pl21_hienzan3,
		pl21_hienzan4,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl21_hienzan0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL21_LW( w )->turn_flag = 0 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 16 ) ;
}

static void pl21_hienzan1( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_hop_set( w ) ;
		pl_se_set( w, 60 ) ;
		switch( w->atck_level ){
		case 0 :
			w->rate_y = 0x60000 ;
			break ;
		case 1 :
			w->rate_y = 0x70000 ;
			break ;
		case 2 :
			w->rate_y = 0x80000 ;
			break ;
		}
		w->rate_x = 0x18000 ;
		w->rate_gx = 0 ;
		w->rate_gy = -0x5000 ;
		pl_spd_dir_set( w ) ;
	}
	pl_char_move( w ) ;
}

/* moved through the air: once landed, its landing, and 0 */
static int pl21_hienzan_move( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 = 5 ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 19 ) ;
		return 0 ;
	}
	return 1 ;
}

/* the heavy one turns over and comes down with a kick, its button pressed with up */
static void pl21_hienzan2( PLAYER_WORK *w )
{
	if( pl21_hienzan_move( w ) ){
		pl_char_move( w ) ;
		if( w->cg_prm ){
			if( w->atck_level == 2 ){
				if( !w->cpu_flag ){
					if( ( w->atck_sw & KEY_DOWN ) && ( w->rl_sw.on & KEY_HK ) == KEY_HK ) PL21_LW( w )->turn_flag = 1 ;
				}
				else if( w->cpu_level > 24 ) PL21_LW( w )->turn_flag = 1 ;
				if( PL21_LW( w )->turn_flag && w->att_hit_ok ){
					w->routine_3 ++ ;
					w->att_hit_ok = 0 ;
				}
			}
		}
		else w->routine_3 = 4 ;
	}
}

static void pl21_hienzan3( PLAYER_WORK *w )
{
	if( pl21_hienzan_move( w ) ){
		pl_char_move( w ) ;
		if( !w->cg_prm ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, 22 ) ;
			w->rate_gy = -0x8000 ;
		}
	}
}

static void pl21_hienzan4( register PLAYER_WORK *w )
{
	if( pl21_hienzan_move( w ) ) pl_char_move( w ) ;
}

/*==============================================================*/
/*			Haki Kyaku											*/
/*==============================================================*/
static void pl21_haki( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl21_haki0,
		pl21_haki1,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl21_haki0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->stand_flag = 0 ;
	w->low_atck_flag = 1 ;
	PL21_LW( w )->houou_flag = 0 ;
	pl_atck_gauge_add( w, 4 ) ;
	PL21_LW( w )->kick2_no = 29 ;
	PL21_LW( w )->kick2_sw = 64 ;
	pl_char_set( w, 2, w->atck_level + 26 ) ;
}

/* the kick, with a landing that shakes the floor; with the kick's button held it can go on */
static void pl21_haki1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		if( !w->rl_flag ) w->xyz.x.w.h -= w->cg_prm ;
		else w->xyz.x.w.h += w->cg_prm ;
		w->cg_prm = 0 ;
	}
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		pl_land_ef_set( w, -32, 0 ) ;
		shl21_haki_set( w ) ;
		w->scroll_stop = 0 ;
		quake_set( 0 ) ;
		pl_se_set( w, 52 ) ;
	}
	if( w->cg_type == 3 && PL21_LW( w )->houou_flag && w->att_hit_ok && pl_gauge_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->atck_flag = 1 ;
		w->atck_level = PL21_LW( w )->haki_level ;
		return ;
	}
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else if( w->atck_level == 2 && w->cg_type == 1 ){
		if( ( w->atck_sw & PL21_LW( w )->kick2_sw ) == PL21_LW( w )->kick2_sw ) pl21_kick_set( w ) ;
	}
}

/*==============================================================*/
/*			Hishou Kyaku										*/
/*==============================================================*/
static void pl21_hishou( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl21_hishou0,
		pl21_hishou1,
		pl21_hishou2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl21_hishou0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x30000 ;
		break ;
	case 1 :
		w->rate_x = 0x40000 ;
		break ;
	case 2 :
		w->rate_x = 0x50000 ;
		break ;
	}
	w->rate_gx = 0 ;
	w->rate_y = -0x36000 ;
	w->rate_gy = 0 ;
	pl_spd_dir_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 30 ) ;
}

static void pl21_hishou1( PLAYER_WORK *w )
{
	if( w->cg_type ) w->routine_3 ++ ;
	else pl_char_move( w ) ;
}

static void pl21_hishou2( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_char_set( w, 2, w->atck_level + 33 ) ;
	}
	else if( w->att_hit_ok ) pl_char_move( w ) ;
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl21_chouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl21_chouhatsu0,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl21_chouhatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
	pl_chouhatsu_set( w ) ;
	pl_char_set( w, 2, 36 ) ;
}

/*==============================================================*/
/*			Ryuuseiraku											*/
/*==============================================================*/
static void pl21_ryuusei( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl21_ryuusei0,
		pl21_ryuusei1,
		pl21_ryuusei2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl21_ryuusei0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 37 ) ;
}

/* the leap: its speeds by the strength */
static void pl21_ryuusei1( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[3][2] = {
		{ 0x30000, 0x50000 },
		{ 0x38000, 0x54000 },
		{ 0x40000, 0x58000 },
	} ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_se_set( w ) ;
		w->rate_x = spd_tbl[w->atck_level][0] ;
		w->rate_y = spd_tbl[w->atck_level][1] ;
		w->rate_gx = 0 ;
		w->rate_gy = -0x2000 ;
		pl_spd_dir_set( w ) ;
		w->xyz.y.w.h -= 16 ;
	}
}

static void pl21_ryuusei2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 9 ){
		w->cg_type = 0 ;
		w->rate_gy = -0x8000 ;
	}
	pl_jump_move( w ) ;
	if( w->rate_y < 0 && pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 40 ) ;
	}
}

/*==============================================================*/
/*			Houou Kyaku											*/
/*==============================================================*/
static void pl21_houou( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl21_houou0,
		pl21_houou1,
		pl21_houou2,
		pl21_houou3,
		pl21_houou4,
		pl21_houou5,
		pl21_houou6,
		pl21_houou7,
		pl21_houou8,
		pl21_houou9,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl21_houou0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 43 ) ;
}

static void pl21_houou1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -8, 88 ) ;
	}
}

static void pl21_houou2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

/* the rush forward, for a time by the level */
static void pl21_houou3( PLAYER_WORK *w )
{
	static Sint16 time_tbl[3] = { 26, 48, 60 } ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0x80000 ;
			break ;
		case 1 :
			w->rate_x = 0x9c000 ;
			break ;
		case 2 :
			w->rate_x = 0xb8000 ;
			break ;
		}
		w->rate_gx = -0x3000 ;
		pl_spd_dir_set( w ) ;
		w->timer0 = time_tbl[w->atck_level] ;
		w->rate_y = 0 ;
		w->rate_gy = -0x1800 ;
		ef_follow_set( w, 16 ) ;
	}
}

/* till a kick lands: then the kicks on the one caught, or a fall back if it was guarded */
static void pl21_houou4( PLAYER_WORK *w )
{
	PL21_LOCAL *lw = PL21_LW( w ) ;
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	pl_move_x( w ) ;
	if( w->att_hit_ok ){
		if( w->att_hit_ok == -1 ){
			w->routine_3 = 9 ;
			lw->miss_timer = 30 ;
			pl_char_set( w, 2, w->atck_level + 46 ) ;
			w->rate_y = 0x10000 ;
			w->rate_gy = -0x1800 ;
			w->jump_flag = 1 ;
		}
		else {
			w->routine_3 ++ ;
			pl_floor_set( em ) ;
			if( w->att_hit_ok != -2 ) pl_catch_em_set( w ) ;
			em->jump_flag = 0 ;
			pl_land_se_set( w ) ;
			pl_land_ef_set( w, 0, 0 ) ;
			em->down_flag = 0 ;
			em->stand_flag = 0 ;
			pl_floor_set( w ) ;
			pl_char_set( w, 2, 49 ) ;
		}
	}
	else {
		w->timer0 -- ;
		if( w->timer0 <= 0 ){
			w->routine_3 = 9 ;
			pl_char_set( w, 2, w->atck_level + 46 ) ;
		}
	}
}

static void pl21_houou5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( w->att_hit_ok != -2 ) pl_catch_set( w, 156 ) ;
	}
}

/* the last kick up */
static void pl21_houou6( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[3] = { 0x20000, 0x18000, 0x1a000 } ;
	Sint32 spd ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 50 ) ;
		w->rate_y = spd_tbl[w->atck_level] ;
		w->jump_flag = 1 ;
		spd = 0 ;
		w->rate_gy = 0 ;
		if( w->atck_level == 2 ) w->rate_x = 0x20000 ;
		else w->rate_x = spd ;
		w->rate_gx = spd ;
		if( !w->rl_flag ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

static void pl21_houou7( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( w->cg_type == 3 ){
		w->cg_type = 0 ;
		w->rate_y = 0x20000 ;
	}
	if( ( Sint8 )pl_char_move( w ) < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 51 ) ;
		w->rate_gy = -0x8000 ;
	}
}

static void pl21_houou8( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	pl_char_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 = 10 ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 79 ) ;
	}
}

static void pl21_houou9( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 0, 17 ) ;
	}
}

/*==============================================================*/
/*			Houou Kyaku in the air								*/
/*==============================================================*/
static void pl21_jhouou( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl21_jhouou0,
		pl21_jhouou1,
		pl21_jhouou2,
		pl21_jhouou3,
		pl21_jhouou4,
		pl21_jhouou5,
		pl21_jhouou6,
		pl_sp_end,
		pl21_jhouou8,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl21_jhouou0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 53 ) ;
}

static void pl21_jhouou1( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -16, 64 ) ;
	}
}

/* the dive down */
static void pl21_jhouou2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type != 2 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
		w->rate_y = -0x36000 ;
		w->rate_gx = 0 ;
		if( w->atck_level ) w->rate_x = 0x58000 ;
		else w->rate_x = 0x50000 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
		w->timer0 = 3 ;
	}
}

/* moved through the air while not stopped: 0 once landed */
static int pl21_jhouou_land( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		pl_jump_move( w ) ;
		if( pl_land_ck( w ) == 1 ){
			w->routine_3 = 7 ;
			pl_floor_set( w ) ;
			pl_land_se_set( w ) ;
			pl_land_ef_set( w, 0, 0 ) ;
			w->jump_flag = 0 ;
			pl_char_set( w, 2, 54 ) ;
			return 0 ;
		}
	}
	return 1 ;
}

/* till the dive hits: the one hit is caught, or he bounces off a guard */
static void pl21_jhouou3( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->att_hit_ok == 1 ){
		w->routine_3 ++ ;
		w->att_hit_ok = 0 ;
		w->rate_x = 0 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
		w->rate_y = 0x22000 ;
		w->rate_gy = -0xc00 ;
		pl_char_set( w, 2, w->atck_level + 55 ) ;
		pl_sound_set( w, 35 ) ;
		pl_catch_em_set( w ) ;
		em->tobi_cnt = 0 ;
	}
	else if( w->att_hit_ok ){
		w->att_hit_ok = 0 ;
		w->routine_3 = 8 ;
		w->rate_x = -0x28000 ;
		w->rate_gx = 0 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
		w->rate_y = 0x54000 ;
		w->rate_gy = -0x4800 ;
		pl_char_set( w, 2, 58 ) ;
	}
	else {
		pl_char_move( w ) ;
		pl21_jhouou_land( w ) ;
	}
}

static void pl21_jhouou4( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_catch_pos_set( w ) ;
	pl_catch_set( w, 106 ) ;
}

static void pl21_jhouou5( PLAYER_WORK *w )
{
	if( pl21_jhouou_land( w ) ){
		pl_char_move( w ) ;
		if( w->cg_end_flag < 0 ){
			w->routine_3 ++ ;
			w->rate_x = 0x20000 ;
			w->rate_y = 0xc000 ;
			w->rate_gy = 0 ;
			if( w->atck_level == 2 ){
				w->rate_x = 0x30000 ;
				w->rate_y = 0x6000 ;
				w->rate_gy = 0 ;
			}
			if( !w->rl_flag ) w->rate_x = -w->rate_x ;
			pl_char_set( w, 2, w->atck_level + 59 ) ;
		}
	}
}

static void pl21_jhouou6( PLAYER_WORK *w )
{
	if( pl21_jhouou_land( w ) ){
		pl_char_move( w ) ;
		if( w->cg_type ){
			w->cg_type = 0 ;
			w->rate_x = 0 ;
			w->rate_gy = -0x8000 ;
		}
	}
}

/* the fall back off a guard */
static void pl21_jhouou8( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 = 7 ;
		pl_floor_set( w ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 54 ) ;
	}
}

/*==============================================================*/
/*			Houou Tenbu Kyaku									*/
/*==============================================================*/
static void pl21_tenbu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl21_tenbu0,
		pl21_tenbu1,
		pl21_tenbu2,
		pl21_tenbu3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl21_tenbu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 62 ) ;
}

static void pl21_tenbu1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -8, 88 ) ;
	}
}

static void pl21_tenbu2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

/* a hit takes from the opponent's count, by the level */
static void pl21_tenbu3( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		pl_nml_set( w ) ;
		return ;
	}
	if( w->att_hit_ok == 1 ){
		w->routine_3 ++ ;
		switch( w->atck_level ){
		case 0 :
			break ;
		case 1 :
			em->tobi_cnt -- ;
			break ;
		case 2 :
			if( em->tobi_cnt < 2 ) em->tobi_cnt = 0 ;
			else em->tobi_cnt -= 2 ;
			break ;
		}
	}
}

/*==============================================================*/
/*			The EX move											*/
/*==============================================================*/
static void pl21_ex( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl21_ex0,
		pl21_ex1,
		pl21_ex2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl21_ex0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL21_LW( w )->turn_flag = 0 ;
	w->atck_level = 0 ;
	pl_char_set( w, 2, 65 ) ;
}

static void pl21_ex1( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_hop_set( w ) ;
		pl_se_set( w, 60 ) ;
		w->rate_y = 0x60000 ;
		w->rate_x = 0x18000 ;
		w->rate_gx = 0 ;
		w->rate_gy = -0x5000 ;
		pl_spd_dir_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl21_ex2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 66 ) ;
	}
}

/* the heavy kick's second kick started */
static void pl21_kick_set( PLAYER_WORK *w )
{
	pl_char_set( w, 2, PL21_LW( w )->kick2_no ) ;
	pl_sp_set( w ) ;
	w->pl_sp_kind = 0 ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
}

/*==============================================================*/
/*			Back held, then forward with a kick					*/
/*==============================================================*/
static void pl21_sp12( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl21_sp12_0,
		pl21_sp12_1,
		pl21_sp12_2,
		pl21_sp12_3,
		pl21_sp12_4,
		pl21_sp12_5,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl21_sp12_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->low_atck_flag = 1 ;
	w->stand_flag = 1 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 67 ) ;
}

/* a run forward, for a time by the strength */
static void pl21_sp12_1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0x30000 ;
			w->timer0 = 9 ;
			break ;
		case 1 :
			w->rate_x = 0x48000 ;
			w->timer0 = 14 ;
			break ;
		case 2 :
			w->rate_x = 0x60000 ;
			w->timer0 = 18 ;
			break ;
		}
	}
	pl_char_move( w ) ;
	pl_step_move( w ) ;
}

/* then up, as the time ends or the run hits */
static void pl21_sp12_2( PLAYER_WORK *w )
{
	pl_move_x_dir( w ) ;
	pl_char_move( w ) ;
	pl_step_move( w ) ;
	if( --w->timer0 <= 0 || w->att_hit_ok ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_char_set( w, 2, w->atck_level + 70 ) ;
		ef_hop_set( w ) ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0x28000 ;
			w->rate_y = 0x40000 ;
			w->rate_gx = -0x500 ;
			w->rate_gy = -0x4800 ;
			break ;
		case 1 :
			w->rate_x = 0x30000 ;
			w->rate_y = 0x48000 ;
			w->rate_gx = -0x500 ;
			w->rate_gy = -0x4800 ;
			break ;
		case 2 :
			w->rate_x = 0x38000 ;
			w->rate_y = 0x50000 ;
			w->rate_gx = -0x500 ;
			w->rate_gy = -0x4800 ;
			break ;
		}
	}
}

static void pl21_sp12_3( PLAYER_WORK *w )
{
	if( w->cg_type ) pl_move_dir( w ) ;
	pl_char_move( w ) ;
	pl_step_move( w ) ;
	if( w->rate_y <= 0 ){
		w->routine_3 ++ ;
		w->rate_gy = -0x20000 ;
		pl_char_set( w, 2, w->atck_level + 73 ) ;
	}
}

static void pl21_sp12_4( PLAYER_WORK *w )
{
	pl_move_dir( w ) ;
	pl_char_move( w ) ;
	pl_step_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 76 ) ;
	}
}

static void pl21_sp12_5( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		pl_char_move( w ) ;
		pl_step_move( w ) ;
	}
}

/****************************************************************/
/*			The throws											*/
/****************************************************************/
void pl21_catch( PLAYER_WORK *w )
{
	static void ( *t_tbl[] )( PLAYER_WORK *w ) = {
		pl21_catch_t0,
		pl21_catch_t1,
		pl21_catch_t2,
	} ;
	static void ( *h_tbl[] )( PLAYER_WORK *w ) = {
		pl21_catch_h0,
		pl21_catch_h1,
		pl_sp_end,
	} ;

	if( w->catch_pk ) h_tbl[w->routine_3]( w ) ;
	else t_tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

/* the throw behind him: he turns round */
static void pl21_catch_t0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = ( w->rl_flag + 1 ) & 1 ;
	w->rl_waza = ( w->rl_waza + 1 ) & 1 ;
	pl_char_set( w, 2, 24 ) ;
}

static void pl21_catch_t1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pl_catch_set( w, 44 ) ;
	}
}

static void pl21_catch_t2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->rl_flag ^= 1 ;
		pl_nml_set( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl21_catch_h0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 25 ) ;
}

/* the kicks on the one held, then a step and the last */
static void pl21_catch_h1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		ef_at_set( w, -64, 64 ) ;
		pl_catch_hit_set( w, 77 ) ;
		w->cg_prm = 0 ;
	}
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( w->rl_flag ) w->xyz.x.w.h += 16 ;
		else w->xyz.x.w.h -= 16 ;
		ef_at_set( w, -64, 64 ) ;
		pl_catch_set( w, 45 ) ;
	}
}
