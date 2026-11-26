/* Kim Kaphwan (character 21): his win poses, entrance, normal attacks, special moves and super combos,
   each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl15_def.h"

static void pl15_win0( PLAYER_WORK *w ) ;
static void pl15_win1( PLAYER_WORK *w ) ;
static void pl15_win2( PLAYER_WORK *w ) ;
static void pl15_win3( PLAYER_WORK *w ) ;
static void pl15_appear0( PLAYER_WORK *w ) ;
static void pl15_appear1( PLAYER_WORK *w ) ;
static void pl15_nml_p00( PLAYER_WORK *w ) ;
static void pl15_nml_k00( PLAYER_WORK *w ) ;
static void pl15_nml_k02( PLAYER_WORK *w ) ;
static void pl15_sit_p00( PLAYER_WORK *w ) ;
static void pl15_sit_k00( PLAYER_WORK *w ) ;
int cmd_gc15_ck( PLAYER_WORK *w ) ;
static int cmd_tenbu_ck( PLAYER_WORK *w ) ;
static int cmd_hiten_ck( PLAYER_WORK *w ) ;
static int cmd_houou_ck( PLAYER_WORK *w ) ;
static int cmd_kuusa_ck( PLAYER_WORK *w ) ;
static int cmd_hisyo_ck( PLAYER_WORK *w ) ;
static int cmd_hangetu_ck( PLAYER_WORK *w ) ;
static int cmd_hien_ck( PLAYER_WORK *w ) ;
static int cmd_ryusei_ck( PLAYER_WORK *w ) ;
static int cmd_haki_ck( PLAYER_WORK *w ) ;
static int cmd_provoke_ck( PLAYER_WORK *w ) ;
static void pl15_sp0( PLAYER_WORK *w ) ;
static void pl15_sp00( PLAYER_WORK *w ) ;
static void pl15_sp01( PLAYER_WORK *w ) ;
static void pl15_sp02( PLAYER_WORK *w ) ;
static void pl15_sp0_em( PLAYER_WORK *w ) ;
static void pl15_sp00_em( PLAYER_WORK *w ) ;
static void pl15_sp01_em( PLAYER_WORK *w ) ;
static void pl15_sp02_em( PLAYER_WORK *w ) ;
static void pl15_sp03_em( PLAYER_WORK *w ) ;
static void pl15_sp1( PLAYER_WORK *w ) ;
static void pl15_sp10( PLAYER_WORK *w ) ;
static void pl15_sp11( PLAYER_WORK *w ) ;
static void pl15_sp12( PLAYER_WORK *w ) ;
static void pl15_sp2( PLAYER_WORK *w ) ;
static void pl15_sp20( PLAYER_WORK *w ) ;
static void pl15_sp21( PLAYER_WORK *w ) ;
static int pl15_sp2_sub( PLAYER_WORK *w ) ;
static void pl15_sp22( PLAYER_WORK *w ) ;
static void pl15_sp23( PLAYER_WORK *w ) ;
static void pl15_sp24( PLAYER_WORK *w ) ;
static void pl21_haki( PLAYER_WORK *w ) ;
static void pl15_sp30( PLAYER_WORK *w ) ;
static void pl15_sp31( PLAYER_WORK *w ) ;
static void pl15_sp4( PLAYER_WORK *w ) ;
static void pl15_sp40( PLAYER_WORK *w ) ;
static void pl15_sp41( PLAYER_WORK *w ) ;
static void pl15_sp42( PLAYER_WORK *w ) ;
static void pl15_sp5( PLAYER_WORK *w ) ;
static void pl15_sp50( PLAYER_WORK *w ) ;
static void pl15_sp6( PLAYER_WORK *w ) ;
static void pl15_sp60( PLAYER_WORK *w ) ;
static void pl15_sp61( PLAYER_WORK *w ) ;
static void pl15_sp62( PLAYER_WORK *w ) ;
static void pl15_sp7( PLAYER_WORK *w ) ;
static void pl15_sp70( PLAYER_WORK *w ) ;
static void pl15_sp71( PLAYER_WORK *w ) ;
static void pl15_sp72( PLAYER_WORK *w ) ;
static void pl15_sp73( PLAYER_WORK *w ) ;
static void pl15_sp74( PLAYER_WORK *w ) ;
static void pl15_sp75( PLAYER_WORK *w ) ;
static void pl15_sp76( PLAYER_WORK *w ) ;
static void pl15_sp77( PLAYER_WORK *w ) ;
static void pl15_sp78( PLAYER_WORK *w ) ;
static void pl15_sp79( PLAYER_WORK *w ) ;
static void pl15_sp8( PLAYER_WORK *w ) ;
static void pl15_sp80( PLAYER_WORK *w ) ;
static void pl15_sp81( PLAYER_WORK *w ) ;
static void pl15_sp82( PLAYER_WORK *w ) ;
static int sp8_rate_sub( PLAYER_WORK *w ) ;
static void pl15_sp83( PLAYER_WORK *w ) ;
static void pl15_sp832( PLAYER_WORK *w ) ;
static void pl15_sp84( PLAYER_WORK *w ) ;
static void pl15_sp85( PLAYER_WORK *w ) ;
static void pl15_sp8_g( PLAYER_WORK *w ) ;
static void pl21_tenbu( PLAYER_WORK *w ) ;
static void pl15_spa0( PLAYER_WORK *w ) ;
static void pl15_spa1( PLAYER_WORK *w ) ;
static void pl15_spa2( PLAYER_WORK *w ) ;
static void pl15_spa3( PLAYER_WORK *w ) ;
static void pl15_spb( PLAYER_WORK *w ) ;
static void pl15_spb0( PLAYER_WORK *w ) ;
static void pl15_spb1( PLAYER_WORK *w ) ;
static void pl15_spb2( PLAYER_WORK *w ) ;
static void pl15_to_ura( PLAYER_WORK *w ) ;
static void pl15_spc( PLAYER_WORK *w ) ;
static void pl15_spc0( PLAYER_WORK *w ) ;
static void pl15_spc1( PLAYER_WORK *w ) ;
static void pl15_spc2( PLAYER_WORK *w ) ;
static void pl15_spc3( PLAYER_WORK *w ) ;
static void pl15_spc4( PLAYER_WORK *w ) ;
static void pl15_spc5( PLAYER_WORK *w ) ;
static void pl15_nage00( PLAYER_WORK *w ) ;
static void pl15_nage01( PLAYER_WORK *w ) ;
static void pl15_nage02( PLAYER_WORK *w ) ;
static void pl15_nage10( PLAYER_WORK *w ) ;
static void pl15_nage11( PLAYER_WORK *w ) ;

/****************************************************************/
/*			His effects: none									*/
/****************************************************************/
void pl15_init( PLAYER_WORK *w )
{
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl15_win( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl15_win0,
		pl15_win1,
		pl15_win2,
		pl15_win3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl15_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl15_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by the win's kind */
static void pl15_win2( PLAYER_WORK *w )
{
	static Uint8 win_tbl[16] = {
		0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3,
	} ;

	w->routine_3 ++ ;
	pl_char_set( w, 0, win_tbl[w->win_no] + 44 ) ;
}

static void pl15_win3( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

/****************************************************************/
/*			The entrance: his own, and others' against some		*/
/****************************************************************/
void pl21_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl15_appear0,
		pl15_appear1,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl15_appear0( PLAYER_WORK *w )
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
			pl_to_normal( w ) ;
			return ;
		}
		pl_char_set( w, 0, 36 ) ;
		break ;
	}
}

/* his words, against himself and against Chang */
static void pl15_appear1( PLAYER_WORK *w )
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
		pl_speech( w, w->pl_index == 0 ? 0 : 6 ) ;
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
void pl15_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl15_nml_p00,
		pl_atck_move,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl15_nml_k00,
		pl_atck_move,
		pl15_nml_k02,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl15_sit_p00,
		pl_atck_move,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl15_sit_k00,
		pl_atck_move,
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
static void pl15_nml_p00( PLAYER_WORK *w )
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
	pl_atck_nml( w, no ) ;
}

/* the kicks, near and far; the heavy one, or forward and heavy, goes on to a second while it is held */
static void pl15_nml_k00( PLAYER_WORK *w )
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
			PL15_LW( w )->kick2_no = 8 ;
			PL15_LW( w )->kick2_sw = 64 ;
		}
		else {
			if( w->em_dist < 52 ) no = 10 ;
			else no = 11 ;
			PL15_LW( w )->kick2_no = 9 ;
			PL15_LW( w )->kick2_sw = 64 ;
		}
		break ;
	}
	pl_atck_nml( w, no ) ;
}

static void pl15_nml_k02( PLAYER_WORK *w )
{
	if( w->cg_type != 0 ){
		if( ( w->atck_sw & PL15_LW( w )->kick2_sw ) == PL15_LW( w )->kick2_sw ) pl15_to_ura( w ) ;
	}
	pl_atck_move( w ) ;
}

/* the crouching punches */
static void pl15_sit_p00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		pl_atck_nml( w, 12 ) ;
		break ;
	case 1 :
		pl_atck_nml( w, 13 ) ;
		break ;
	case 2 :
		pl_atck_nml( w, 14 ) ;
		break ;
	}
}

/* the crouching kicks */
static void pl15_sit_k00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		pl_atck_nml( w, 15 ) ;
		break ;
	case 1 :
		pl_atck_nml( w, 16 ) ;
		break ;
	case 2 :
		pl_atck_nml( w, 17 ) ;
		break ;
	}
}

/****************************************************************/
/*			The attacks in the air								*/
/****************************************************************/
void pl15_jatck_set( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	if( w->dir == 0 ){
		if( !w->atck_pk ){
			switch( w->atck_level ){
			case 0 :
				pl_atck_nml( w, 18 ) ;
				break ;
			case 1 :
				pl_atck_nml( w, 19 ) ;
				break ;
			case 2 :
				pl_atck_nml( w, 20 ) ;
				break ;
			}
		}
		else {
			switch( w->atck_level ){
			case 0 :
				pl_atck_nml( w, 21 ) ;
				break ;
			case 1 :
				pl_atck_nml( w, 22 ) ;
				break ;
			case 2 :
				pl_atck_nml( w, 23 ) ;
				break ;
			}
		}
	}
	else {
		if( !w->atck_pk ){
			switch( w->atck_level ){
			case 0 :
				pl_atck_nml( w, 24 ) ;
				break ;
			case 1 :
				pl_atck_nml( w, 25 ) ;
				break ;
			case 2 :
				pl_atck_nml( w, 26 ) ;
				break ;
			}
		}
		else {
			switch( w->atck_level ){
			case 0 :
				pl_atck_nml( w, 27 ) ;
				break ;
			case 1 :
				pl_atck_nml( w, 28 ) ;
				break ;
			case 2 :
				pl_atck_nml( w, 29 ) ;
				break ;
			}
		}
	}
}

/****************************************************************/
/*			The commands, the strongest first					*/
/****************************************************************/
void pl15_special_ck( PLAYER_WORK *w )
{
	if( cmd_tenbu_ck( w ) ) return ;
	if( cmd_houou_ck( w ) ) return ;
	if( cmd_hiten_ck( w ) ) return ;
	if( cmd_hangetu_ck( w ) ) return ;
	if( cmd_hisyo_ck( w ) ) return ;
	if( cmd_ryusei_ck( w ) ) return ;
	if( cmd_hien_ck( w ) ) return ;
	if( cmd_kuusa_ck( w ) ) return ;
	if( cmd_haki_ck( w ) ) return ;
	if( cmd_provoke_ck( w ) ) return ;
	if( cmd_gc15_ck( w ) ) return ;
}

int cmd_gc15_ck( PLAYER_WORK *w )
{
	if( w->gc_attack_ok == 1 && cmd_gc_check( w ) == 1 && pl_sp_ok_ck3( w ) == 1 ){
		w->pl_sp_kind = 11 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 1 ;
		pl_gc_set( w ) ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			Whether the special move can be cancelled			*/
/****************************************************************/
int em15_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 7 :
	case 10 :
		return em_super_ck( w ) ;
	default :
		break ;
	case 8 :
		if( w->jump_flag ) return em_super_ck( w ) ;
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
static int cmd_tenbu_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[8] ;

	if( cmd_2363214k_check( w, cw ) == 1 && w->jump_flag && !land_pos_ck2( w, -24 ) && super_ck( w ) == 1
	 && super_ok_ck2( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Houou Tenbu Kyaku */
static int cmd_hiten_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[10] ;

	if( cmd_236236k_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 10 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Houou Kyaku; the Haki Kyaku can go into it */
static int cmd_houou_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;
	Uint8 lv = w->atck_level ;

	if( com_2141236k( w, cw ) == 1 && super_ck( w ) == 1 ){
		if( super_ok_ck( w ) == 1 ){
			pl_super_set( w ) ;
			w->pl_sp_kind = 7 ;
			w->rl_flag = w->rl_waza ;
			w->atck_flag = 1 ;
			combo_kick( w, cw ) ;
			return 1 ;
		}
		if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 7 && w->pl_sp_kind == 3
		 && !PL15_LW( w )->houou_flag ){
			PL15_LW( w )->houou_flag = 1 ;
			combo_kick( w, cw ) ;
			PL15_LW( w )->haki_level = w->atck_level ;
			w->atck_level = lv ;
		}
	}
	return 0 ;
}

/* the Ryuuseiraku */
static int cmd_kuusa_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( chg_28p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Hishou Kyaku, in the air */
static int cmd_hisyo_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( cmd_236k_check( w, cw ) == 1 && w->jump_flag && !land_pos_ck2( w, -24 ) && pl_sp_ok_ck2( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Hangetsuzan */
static int cmd_hangetu_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( cmd_214k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Hienzan */
static int cmd_hien_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( chg_28k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* back held, then forward with a kick */
static int cmd_ryusei_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[12] ;

	if( chg_46k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 12 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Haki Kyaku */
static int cmd_haki_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( com_22k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the taunt */
static int cmd_provoke_ck( PLAYER_WORK *w )
{
	if( cmd_start_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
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
		pl15_sp0_em,
		pl15_sp1,
		pl15_sp2,
		pl21_haki,
		pl15_sp4,
		pl15_sp5,
		pl15_sp6,
		pl15_sp7,
		pl15_sp8,
		pl15_sp2,
		pl21_tenbu,
		pl15_spb,
		pl15_spc,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

void pl21_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl15_sp0,
		pl15_sp1,
		pl15_sp2,
		pl21_haki,
		pl15_sp4,
		pl15_sp5,
		pl15_sp6,
		pl15_sp7,
		pl15_sp8,
		pl15_sp2,
		pl21_tenbu,
		pl15_spb,
		pl15_spc,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			The heavy kick's second kicks						*/
/*==============================================================*/
/* its steps from 3 on are pl15_sp0_em's, whose table follows this one */
static void pl15_sp0( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl15_sp00,
		pl15_sp01,
		pl15_sp02,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl15_sp00( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->atck_flag = 0 ;
		pl_char_set( w, 2, 0 ) ;
	}
	else {
		pl_char_move( w ) ;
		pl_at_mv_x( w ) ;
	}
}

/* while its button is held, a kick by the button pressed: one turns into a guard */
static void pl15_sp01( PLAYER_WORK *w )
{
	if( ( w->atck_sw & PL15_LW( w )->kick2_sw ) != PL15_LW( w )->kick2_sw ){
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
		pl_mv05( w ) ;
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

static void pl15_sp02( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		pl_char_move( w ) ;
		pl_at_mv_x( w ) ;
		if( w->cg_type ) pl_rate_dir( w ) ;
	}
}

/*==============================================================*/
/*			The heavy kick's second kick, the computer's		*/
/*==============================================================*/
static void pl15_sp0_em( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl15_sp00_em,
		pl15_sp01_em,
		pl15_sp02_em,
		pl15_sp03_em,
		pl15_sp02,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl15_sp00_em( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	w->atck_flag = 1 ;
	if( w->atck_sw & KEY_FORWARD ){
		no = 30 ;
		PL15_LW( w )->kick2_no = 8 ;
		PL15_LW( w )->kick2_sw = 64 ;
	}
	else {
		if( w->em_dist < 48 ) no = 10 ;
		else no = 11 ;
		PL15_LW( w )->kick2_no = 9 ;
		PL15_LW( w )->kick2_sw = 64 ;
	}
	pl_atck_nml( w, no ) ;
}

static void pl15_sp01_em( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_at_mv_x( w ) ;
	if( w->cg_type ){
		pl_char_set( w, 2, PL15_LW( w )->kick2_no ) ;
		w->routine_3 ++ ;
		w->atck_flag = 0 ;
		w->stand_flag = 0 ;
	}
}

static void pl15_sp02_em( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 0 ) ;
		w->timer0 = 2 ;
	}
	else {
		pl_char_move( w ) ;
		pl_at_mv_x( w ) ;
	}
}

/* the computer's choice of what follows, by its level */
static void pl15_sp03_em( PLAYER_WORK *w )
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
		pl_mv05( w ) ;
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
		if( Rnd() & 1 ){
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
static void pl15_sp1( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl15_sp10,
		pl15_sp11,
		pl15_sp12,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl15_sp10( PLAYER_WORK *w )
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
	rate_x_dir( w ) ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 10 ) ;
}

static void pl15_sp11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_jmp_set( w ) ;
	}
}

static void pl15_sp12( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	pl_char_move( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, w->atck_level + 13 ) ;
		CpSnd_cm_vo_Req( w, 50 ) ;
		ef_gr_hit_set( w, 0, 0 ) ;
	}
}

/*==============================================================*/
/*			Hienzan												*/
/*==============================================================*/
static void pl15_sp2( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl15_sp20,
		pl15_sp21,
		pl15_sp22,
		pl15_sp23,
		pl15_sp24,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl15_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL15_LW( w )->turn_flag = 0 ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 16 ) ;
}

static void pl15_sp21( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_jmp_set( w ) ;
		CpSnd_cm_vo_Req( w, 60 ) ;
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
		rate_x_dir( w ) ;
	}
	pl_char_move( w ) ;
}

/* moved through the air: once landed, its landing, and 0 */
static int pl15_sp2_sub( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 = 5 ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 19 ) ;
		return 0 ;
	}
	return 1 ;
}

/* the heavy one turns over and comes down with a kick, its button pressed with up */
static void pl15_sp22( PLAYER_WORK *w )
{
	if( pl15_sp2_sub( w ) ){
		pl_char_move( w ) ;
		if( w->cg_prm ){
			if( w->atck_level == 2 ){
				if( !w->cpu_flag ){
					if( ( w->atck_sw & KEY_DOWN ) && ( w->rl_sw.on & KEY_HK ) == KEY_HK ) PL15_LW( w )->turn_flag = 1 ;
				}
				else if( w->cpu_level > 24 ) PL15_LW( w )->turn_flag = 1 ;
				if( PL15_LW( w )->turn_flag && w->att_hit_ok ){
					w->routine_3 ++ ;
					w->att_hit_ok = 0 ;
				}
			}
		}
		else w->routine_3 = 4 ;
	}
}

static void pl15_sp23( PLAYER_WORK *w )
{
	if( pl15_sp2_sub( w ) ){
		pl_char_move( w ) ;
		if( !w->cg_prm ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, 22 ) ;
			w->rate_gy = -0x8000 ;
		}
	}
}

static void pl15_sp24( register PLAYER_WORK *w )
{
	if( pl15_sp2_sub( w ) ) pl_char_move( w ) ;
}

/*==============================================================*/
/*			Haki Kyaku											*/
/*==============================================================*/
static void pl21_haki( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl15_sp30,
		pl15_sp31,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl15_sp30( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->stand_flag = 0 ;
	w->low_atck_flag = 1 ;
	PL15_LW( w )->houou_flag = 0 ;
	super_add( w, 4 ) ;
	PL15_LW( w )->kick2_no = 29 ;
	PL15_LW( w )->kick2_sw = 64 ;
	pl_char_set( w, 2, w->atck_level + 26 ) ;
}

/* the kick, with a landing that shakes the floor; with the kick's button held it can go on */
static void pl15_sp31( PLAYER_WORK *w )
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
		CpSnd_cm_vo_Req( w, 52 ) ;
	}
	if( w->cg_type == 3 && PL15_LW( w )->houou_flag && w->att_hit_ok && super_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->atck_flag = 1 ;
		w->atck_level = PL15_LW( w )->haki_level ;
		return ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else if( w->atck_level == 2 && w->cg_type == 1 ){
		if( ( w->atck_sw & PL15_LW( w )->kick2_sw ) == PL15_LW( w )->kick2_sw ) pl15_to_ura( w ) ;
	}
}

/*==============================================================*/
/*			Hishou Kyaku										*/
/*==============================================================*/
static void pl15_sp4( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl15_sp40,
		pl15_sp41,
		pl15_sp42,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl15_sp40( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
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
	rate_x_dir( w ) ;
	pl_char_set( w, 2, w->atck_level + 30 ) ;
}

static void pl15_sp41( PLAYER_WORK *w )
{
	if( w->cg_type ) w->routine_3 ++ ;
	else pl_char_move( w ) ;
}

static void pl15_sp42( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_land_sd( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, w->atck_level + 33 ) ;
	}
	else if( w->att_hit_ok ) pl_char_move( w ) ;
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl15_sp5( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl15_sp50,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl15_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 2, 36 ) ;
}

/*==============================================================*/
/*			Ryuuseiraku											*/
/*==============================================================*/
static void pl15_sp6( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl15_sp60,
		pl15_sp61,
		pl15_sp62,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl15_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 37 ) ;
}

/* the leap: its speeds by the strength */
static void pl15_sp61( PLAYER_WORK *w )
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
		pl_jump_sd( w ) ;
		w->rate_x = spd_tbl[w->atck_level][0] ;
		w->rate_y = spd_tbl[w->atck_level][1] ;
		w->rate_gx = 0 ;
		w->rate_gy = -0x2000 ;
		rate_x_dir( w ) ;
		w->xyz.y.w.h -= 16 ;
	}
}

static void pl15_sp62( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 9 ){
		w->cg_type = 0 ;
		w->rate_gy = -0x8000 ;
	}
	pl_jump_sub( w ) ;
	if( w->rate_y < 0 && land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 40 ) ;
	}
}

/*==============================================================*/
/*			Houou Kyaku											*/
/*==============================================================*/
static void pl15_sp7( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl15_sp70,
		pl15_sp71,
		pl15_sp72,
		pl15_sp73,
		pl15_sp74,
		pl15_sp75,
		pl15_sp76,
		pl15_sp77,
		pl15_sp78,
		pl15_sp79,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl15_sp70( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 2, w->atck_level + 43 ) ;
}

static void pl15_sp71( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_spcom_ef( w, -8, 88 ) ;
	}
}

static void pl15_sp72( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		super_time_set( w ) ;
	}
}

/* the rush forward, for a time by the level */
static void pl15_sp73( PLAYER_WORK *w )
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
		rate_x_dir( w ) ;
		w->timer0 = time_tbl[w->atck_level] ;
		w->rate_y = 0 ;
		w->rate_gy = -0x1800 ;
		ef_smoke_attack_set( w, 16 ) ;
	}
}

/* till a kick lands: then the kicks on the one caught, or a fall back if it was guarded */
static void pl15_sp74( PLAYER_WORK *w )
{
	PL15_LOCAL *lw = PL15_LW( w ) ;
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	pl_rate_add_x( w ) ;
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
			land_pos_set( em ) ;
			if( w->att_hit_ok != -2 ) ok_catch( w ) ;
			em->jump_flag = 0 ;
			pl_land_sd( w ) ;
			pl_land_ef_set( w, 0, 0 ) ;
			em->down_flag = 0 ;
			em->stand_flag = 0 ;
			land_pos_set( w ) ;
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

static void pl15_sp75( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( w->att_hit_ok != -2 ) catch_out( w, 156 ) ;
	}
}

/* the last kick up */
static void pl15_sp76( PLAYER_WORK *w )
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

static void pl15_sp77( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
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

static void pl15_sp78( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	pl_char_move( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 = 10 ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 79 ) ;
	}
}

static void pl15_sp79( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 0, 17 ) ;
	}
}

/*==============================================================*/
/*			Houou Kyaku in the air								*/
/*==============================================================*/
static void pl15_sp8( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl15_sp80,
		pl15_sp81,
		pl15_sp82,
		pl15_sp83,
		pl15_sp832,
		pl15_sp84,
		pl15_sp85,
		pl_suki_move,
		pl15_sp8_g,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl15_sp80( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 53 ) ;
}

static void pl15_sp81( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_spcom_ef( w, -16, 64 ) ;
	}
}

/* the dive down */
static void pl15_sp82( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type != 2 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		super_time_set( w ) ;
		w->rate_y = -0x36000 ;
		w->rate_gx = 0 ;
		if( w->atck_level ) w->rate_x = 0x58000 ;
		else w->rate_x = 0x50000 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
		w->timer0 = 3 ;
	}
}

/* moved through the air while not stopped: 0 once landed */
static int sp8_rate_sub( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		pl_jump_sub( w ) ;
		if( land_pos_ck( w ) == 1 ){
			w->routine_3 = 7 ;
			land_pos_set( w ) ;
			pl_land_sd( w ) ;
			pl_land_ef_set( w, 0, 0 ) ;
			w->jump_flag = 0 ;
			pl_char_set( w, 2, 54 ) ;
			return 0 ;
		}
	}
	return 1 ;
}

/* till the dive hits: the one hit is caught, or he bounces off a guard */
static void pl15_sp83( PLAYER_WORK *w )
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
		ok_catch( w ) ;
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
		sp8_rate_sub( w ) ;
	}
}

static void pl15_sp832( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	catch_hosei1( w ) ;
	catch_out( w, 106 ) ;
}

static void pl15_sp84( PLAYER_WORK *w )
{
	if( sp8_rate_sub( w ) ){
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

static void pl15_sp85( PLAYER_WORK *w )
{
	if( sp8_rate_sub( w ) ){
		pl_char_move( w ) ;
		if( w->cg_type ){
			w->cg_type = 0 ;
			w->rate_x = 0 ;
			w->rate_gy = -0x8000 ;
		}
	}
}

/* the fall back off a guard */
static void pl15_sp8_g( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 = 7 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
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
		pl15_spa0,
		pl15_spa1,
		pl15_spa2,
		pl15_spa3,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl15_spa0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 2, w->atck_level + 62 ) ;
}

static void pl15_spa1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_spcom_ef( w, -8, 88 ) ;
	}
}

static void pl15_spa2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		super_time_set( w ) ;
	}
}

/* a hit takes from the opponent's count, by the level */
static void pl15_spa3( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		pl_to_normal( w ) ;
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
static void pl15_spb( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl15_spb0,
		pl15_spb1,
		pl15_spb2,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl15_spb0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL15_LW( w )->turn_flag = 0 ;
	w->atck_level = 0 ;
	pl_char_set( w, 2, 65 ) ;
}

static void pl15_spb1( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_jmp_set( w ) ;
		CpSnd_cm_vo_Req( w, 60 ) ;
		w->rate_y = 0x60000 ;
		w->rate_x = 0x18000 ;
		w->rate_gx = 0 ;
		w->rate_gy = -0x5000 ;
		rate_x_dir( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl15_spb2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 66 ) ;
	}
}

/* the heavy kick's second kick started */
static void pl15_to_ura( PLAYER_WORK *w )
{
	pl_char_set( w, 2, PL15_LW( w )->kick2_no ) ;
	pl_special_set( w ) ;
	w->pl_sp_kind = 0 ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
}

/*==============================================================*/
/*			Back held, then forward with a kick					*/
/*==============================================================*/
static void pl15_spc( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl15_spc0,
		pl15_spc1,
		pl15_spc2,
		pl15_spc3,
		pl15_spc4,
		pl15_spc5,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl15_spc0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->low_atck_flag = 1 ;
	w->stand_flag = 1 ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 67 ) ;
}

/* a run forward, for a time by the strength */
static void pl15_spc1( PLAYER_WORK *w )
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
	pl_at_mv_x( w ) ;
}

/* then up, as the time ends or the run hits */
static void pl15_spc2( PLAYER_WORK *w )
{
	pl_rate_dir_x( w ) ;
	pl_char_move( w ) ;
	pl_at_mv_x( w ) ;
	if( --w->timer0 <= 0 || w->att_hit_ok ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_char_set( w, 2, w->atck_level + 70 ) ;
		ef_jmp_set( w ) ;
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

static void pl15_spc3( PLAYER_WORK *w )
{
	if( w->cg_type ) pl_rate_dir( w ) ;
	pl_char_move( w ) ;
	pl_at_mv_x( w ) ;
	if( w->rate_y <= 0 ){
		w->routine_3 ++ ;
		w->rate_gy = -0x20000 ;
		pl_char_set( w, 2, w->atck_level + 73 ) ;
	}
}

static void pl15_spc4( PLAYER_WORK *w )
{
	pl_rate_dir( w ) ;
	pl_char_move( w ) ;
	pl_at_mv_x( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 76 ) ;
	}
}

static void pl15_spc5( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		pl_char_move( w ) ;
		pl_at_mv_x( w ) ;
	}
}

/****************************************************************/
/*			The throws											*/
/****************************************************************/
void pl15_nage( PLAYER_WORK *w )
{
	static void ( *t_tbl[] )( PLAYER_WORK *w ) = {
		pl15_nage00,
		pl15_nage01,
		pl15_nage02,
	} ;
	static void ( *h_tbl[] )( PLAYER_WORK *w ) = {
		pl15_nage10,
		pl15_nage11,
		pl_suki_move,
	} ;

	if( w->catch_pk ) h_tbl[w->routine_3]( w ) ;
	else t_tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

/* the throw behind him: he turns round */
static void pl15_nage00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = ( w->rl_flag + 1 ) & 1 ;
	w->rl_waza = ( w->rl_waza + 1 ) & 1 ;
	pl_char_set( w, 2, 24 ) ;
}

static void pl15_nage01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, 44 ) ;
	}
}

static void pl15_nage02( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->rl_flag ^= 1 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl15_nage10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 25 ) ;
}

/* the kicks on the one held, then a step and the last */
static void pl15_nage11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		ef_phit_set( w, -64, 64 ) ;
		catch_dm_calc( w, 77 ) ;
		w->cg_prm = 0 ;
	}
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( w->rl_flag ) w->xyz.x.w.h += 16 ;
		else w->xyz.x.w.h -= 16 ;
		ef_phit_set( w, -64, 64 ) ;
		catch_out( w, 45 ) ;
	}
}
