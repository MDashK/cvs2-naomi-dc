/* Mai Shiranui (character 20): her win poses, entrances, normal attacks, special moves, super combos
   and throws, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl20_def.h"

static void pl20_t3_0( PLAYER_WORK *w ) ;
static void pl20_t3_1( PLAYER_WORK *w ) ;
static void pl20_t3_2( PLAYER_WORK *w ) ;
static void pl20_t3_end( PLAYER_WORK *w ) ;
static void pl20_appear_0( PLAYER_WORK *w ) ;
static void pl20_appear_1( PLAYER_WORK *w ) ;
static void pl20_appear0_0( PLAYER_WORK *w ) ;
static void pl20_appear0_1( PLAYER_WORK *w ) ;
static void pl20_appear1_0( PLAYER_WORK *w ) ;
static void pl20_appear1_1( PLAYER_WORK *w ) ;
static void pl20_atck_p0( PLAYER_WORK *w ) ;
static void pl20_atck_k0( PLAYER_WORK *w ) ;
static void pl20_atck_k2( PLAYER_WORK *w ) ;
static void pl20_atck_cp0( PLAYER_WORK *w ) ;
static void pl20_atck_ck0( PLAYER_WORK *w ) ;
static void pl20_atck_ck2( PLAYER_WORK *w ) ;
int pl20_ex_ck( PLAYER_WORK *w ) ;
static int kachousen_ck( PLAYER_WORK *w ) ;
static int ryuuenbu_ck( PLAYER_WORK *w ) ;
static int jmusasabi_ck( PLAYER_WORK *w ) ;
static int musasabi_ck( PLAYER_WORK *w ) ;
static int shinobi_ck( PLAYER_WORK *w ) ;
static int ryuuenjin_ck( PLAYER_WORK *w ) ;
static int kagerou_ck( PLAYER_WORK *w ) ;
static int chou_shinobi_ck( PLAYER_WORK *w ) ;
static int suichou_ck( PLAYER_WORK *w ) ;
static int chouhatsu_ck( PLAYER_WORK *w ) ;
static void pl20_kachousen( PLAYER_WORK *w ) ;
static void pl20_kachousen0( PLAYER_WORK *w ) ;
static void pl20_kachousen1( PLAYER_WORK *w ) ;
static void pl20_chouhatsu( PLAYER_WORK *w ) ;
static void pl20_chouhatsu0( PLAYER_WORK *w ) ;
static void pl20_ryuuenbu( PLAYER_WORK *w ) ;
static void pl20_ryuuenbu0( PLAYER_WORK *w ) ;
static void pl20_ryuuenbu1( PLAYER_WORK *w ) ;
static void pl20_kagerou( PLAYER_WORK *w ) ;
static void pl20_kagerou0( PLAYER_WORK *w ) ;
static void pl20_kagerou1( PLAYER_WORK *w ) ;
static void pl20_kagerou2( PLAYER_WORK *w ) ;
static void pl20_kagerou3( PLAYER_WORK *w ) ;
static void pl20_shinobi( PLAYER_WORK *w ) ;
static void pl20_shinobi0( PLAYER_WORK *w ) ;
static void pl20_shinobi1( PLAYER_WORK *w ) ;
static void pl20_shinobi2( PLAYER_WORK *w ) ;
static void pl20_chou_shinobi( PLAYER_WORK *w ) ;
static void pl20_chou_shinobi0( PLAYER_WORK *w ) ;
static void pl20_chou_shinobi1( PLAYER_WORK *w ) ;
static void pl20_chou_shinobi2( PLAYER_WORK *w ) ;
static void pl20_chou_shinobi3( PLAYER_WORK *w ) ;
static void pl20_chou_shinobi4( PLAYER_WORK *w ) ;
static void pl20_jmusasabi( PLAYER_WORK *w ) ;
static void pl20_jmusasabi0( PLAYER_WORK *w ) ;
static void pl20_jmusasabi1( PLAYER_WORK *w ) ;
static void pl20_jmusasabi2( PLAYER_WORK *w ) ;
static void pl20_jmusasabi3( PLAYER_WORK *w ) ;
static void pl20_ryuuenjin( PLAYER_WORK *w ) ;
static void pl20_ryuuenjin0( PLAYER_WORK *w ) ;
static void pl20_ryuuenjin1( PLAYER_WORK *w ) ;
static void pl20_musasabi( PLAYER_WORK *w ) ;
static void pl20_musasabi0( PLAYER_WORK *w ) ;
static void pl20_musasabi1( PLAYER_WORK *w ) ;
static void pl20_musasabi2( PLAYER_WORK *w ) ;
static void pl20_musasabi4( PLAYER_WORK *w ) ;
static void pl20_musasabi_r( PLAYER_WORK *w ) ;
static void pl20_musasabi_l( PLAYER_WORK *w ) ;
static void pl20_musasabi_spd( PLAYER_WORK *w, Sint32 x ) ;
static void pl20_suichou( PLAYER_WORK *w ) ;
static void pl20_suichou0( PLAYER_WORK *w ) ;
static void pl20_suichou1( PLAYER_WORK *w ) ;
static void pl20_suichou2( PLAYER_WORK *w ) ;
static void pl20_suichou3( PLAYER_WORK *w ) ;
static void pl20_suichou4( PLAYER_WORK *w ) ;
static void pl20_ex( PLAYER_WORK *w ) ;
static void pl20_ex0( PLAYER_WORK *w ) ;
static void pl20_ex1( PLAYER_WORK *w ) ;
static void pl20_catch0( PLAYER_WORK *w ) ;
static void pl20_catch1( PLAYER_WORK *w ) ;
static void pl20_catch2( PLAYER_WORK *w ) ;
static void pl20_jcatch0( PLAYER_WORK *w ) ;
static void pl20_jcatch1( PLAYER_WORK *w ) ;
static void pl20_jcatch2( PLAYER_WORK *w ) ;
static void pl20_jcatch3( PLAYER_WORK *w ) ;

void pl20_ef_set( PLAYER_WORK *w )
{
	shl20_ef_init( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl20_t3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl20_t3_0,
		pl20_t3_1,
		pl20_t3_2,
		pl20_t3_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl20_t3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl20_t3_1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by win_no */
static void pl20_t3_2( PLAYER_WORK *w )
{
	static Uint8 tbl[] = { 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3 } ;

	w->routine_3 ++ ;
	pl_char_set( w, 0, tbl[w->win_no] + 44 ) ;
}

static void pl20_t3_end( PLAYER_WORK *w )
{
	pl_act_end( w ) ;
}

/****************************************************************/
/*			The entrances: against Chun-Li and Joe her own		*/
/****************************************************************/
void pl20_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl20_appear_0,
		pl20_appear_1,
	} ;
	static void ( *tbl0[] )( PLAYER_WORK *w ) = {
		pl20_appear0_0,
		pl20_appear0_1,
	} ;
	static void ( *tbl1[] )( PLAYER_WORK *w ) = {
		pl20_appear1_0,
		pl20_appear1_1,
	} ;
	PLAYER_WORK *em = w->em_w ;

	switch( em->pl_type ){
	case PL_CHUN_LI :
		tbl0[w->routine_3]( w ) ;
		break ;
	case PL_JOE :
		tbl1[w->routine_3]( w ) ;
		break ;
	default :
		if( w->pl_index == Sys->winner ) pl_nml_set( w ) ;
		else tbl[w->routine_3]( w ) ;
		break ;
	}
}

static void pl20_appear_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 36 ) ;
}

static void pl20_appear_1( PLAYER_WORK *w )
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
	else pl_char_move( w ) ;
}

/* against Chun-Li */
static void pl20_appear0_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 80 ) ;
}

static void pl20_appear0_1( PLAYER_WORK *w )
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
	else pl_char_move( w ) ;
}

/* against Joe */
static void pl20_appear1_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 81 ) ;
}

static void pl20_appear1_1( PLAYER_WORK *w )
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
	else pl_char_move( w ) ;
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl20_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl20_atck_p0,
		pl_atck_wait,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl20_atck_k0,
		pl_atck_wait,
		pl20_atck_k2,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl20_atck_cp0,
		pl_atck_wait,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl20_atck_ck0,
		pl_atck_wait,
		pl20_atck_ck2,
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

/* the punches, near or far */
static void pl20_atck_p0( PLAYER_WORK *w )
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

/* the kicks, near or far; forward and the far medium kick, a step (step 2) */
static void pl20_atck_k0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_dist < 48 ) no = 6 ;
		else no = 7 ;
		break ;
	case 1 :
		if( w->em_dist < 40 ) no = 8 ;
		else {
			if( w->atck_sw & KEY_FORWARD ){
				w->routine_3 = 2 ;
				w->rate_x = 0x14000 ;
				w->rate_gx = 0 ;
			}
			no = 9 ;
		}
		break ;
	case 2 :
		if( w->em_dist < 52 ) no = 10 ;
		else no = 11 ;
		break ;
	}
	pl_atck_set( w, no ) ;
}

static void pl20_atck_k2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		pl_nml_set( w ) ;
		return ;
	}
	if( w->cg_type ) pl_move_x_dir( w ) ;
}

static void pl20_atck_cp0( PLAYER_WORK *w )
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

/* the crouching kicks; the medium one slides (step 2) */
static void pl20_atck_ck0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		pl_atck_set( w, 15 ) ;
		break ;
	case 1 :
		w->routine_3 = 2 ;
		w->rate_x = 0x98000 ;
		w->rate_gx = -0x10000 ;
		pl_atck_set( w, 16 ) ;
		ef_dir_set( w, w->rl_flag ) ;
		break ;
	case 2 :
		pl_atck_set( w, 17 ) ;
		break ;
	}
}

static void pl20_atck_ck2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ) pl_move_x_dir( w ) ;
	if( w->rate_x < 0 ){
		w->routine_3 = 1 ;
		pl_spd_clear( w ) ;
		pl_char_set( w, 3, 30 ) ;
	}
}

/****************************************************************/
/*			The attacks in the air								*/
/****************************************************************/
void pl20_jatck( PLAYER_WORK *w )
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
void pl20_com_ck( PLAYER_WORK *w )
{
	if( suichou_ck( w ) ) return ;
	if( chou_shinobi_ck( w ) ) return ;
	if( kagerou_ck( w ) ) return ;
	if( kachousen_ck( w ) ) return ;
	if( ryuuenbu_ck( w ) ) return ;
	if( jmusasabi_ck( w ) ) return ;
	if( musasabi_ck( w ) ) return ;
	if( ryuuenjin_ck( w ) ) return ;
	if( shinobi_ck( w ) ) return ;
	if( chouhatsu_ck( w ) ) return ;
	if( pl20_ex_ck( w ) ) return ;
}

int pl20_ex_ck( PLAYER_WORK *w )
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

/* Ka Chou Sen, not while shot_out_cnt is set */
static int kachousen_ck( PLAYER_WORK *w )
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

/* Ryuu En Bu */
static int ryuuenbu_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( com_214p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Kuuchuu Musasabi no Mai: in the air, high enough */
static int jmusasabi_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( com_214p( w, cw ) == 1 && w->jump_flag && pl_land_y_ck( w, -22 ) == 0 && pl_jsp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Musasabi no Mai: the buttons kept for the wall she goes to */
static int musasabi_ck( PLAYER_WORK *w )
{
	PL20_LOCAL *lw = PL20_LW( w ) ;
	COM_WORK *cw = &w->com_w[8] ;

	if( com_tame28p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		lw->musasabi_lever = cw->sw & 15 ;
		return 1 ;
	}
	return 0 ;
}

/* Hissatsu Shinobi Bachi */
static int shinobi_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( com_41236k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Hishou Ryuu En Jin */
static int ryuuenjin_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;

	if( com_tame28k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Kagerou no Mai */
static int kagerou_ck( PLAYER_WORK *w )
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

/* Chou Hissatsu Shinobi Bachi */
static int chou_shinobi_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( com_214123k( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Suichou no Mai: in the air, high enough */
static int suichou_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[9] ;

	if( com_214214p( w, cw ) == 1 && w->jump_flag && pl_land_y_ck( w, -16 ) == 0 && pl_gauge_ck( w ) == 1 && pl_jsa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 9 ;
		w->atck_flag = 1 ;
		pl_sa_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the taunt */
static int chouhatsu_ck( PLAYER_WORK *w )
{
	if( com_start( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->atck_flag = 0 ;
		w->rl_flag = w->rl_waza ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			Whether the special move can be cancelled			*/
/****************************************************************/
int pl20_cancel_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 1 :
		w->atck_flag = 0 ;
	case 2 :
	case 7 :
	case 4 :
	case 8 :
		return 1 ;
		break ;
	case 0 :
		if( w->shot_out_cnt ) break ;
		return 1 ;
		break ;
	case 6 :
		if( !w->jump_flag ) break ;
		return 1 ;
		break ;
	case 3 :
		if( !w->shot_out_cnt ) return pl_gauge_cancel_ck( w ) ;
		break ;
	case 5 :
		return pl_gauge_cancel_ck( w ) ;
		break ;
	case 9 :
		if( !w->jump_flag ) break ;
		return pl_gauge_cancel_ck( w ) ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves; the computer's are the same		*/
/****************************************************************/
void pl20_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl20_kachousen,
		pl20_chouhatsu,
		pl20_ryuuenbu,
		pl20_kagerou,
		pl20_shinobi,
		pl20_chou_shinobi,
		pl20_jmusasabi,
		pl20_ryuuenjin,
		pl20_musasabi,
		pl20_suichou,
		pl20_ex,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Ka Chou Sen											*/
/*==============================================================*/
static void pl20_kachousen( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl20_kachousen0,
		pl20_kachousen1,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl20_kachousen0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level ) ;
}

static void pl20_kachousen1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		shl20_shot_set( w, 0 ) ;
	}
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl20_chouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl20_chouhatsu0,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl20_chouhatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
	pl_chouhatsu_set( w ) ;
	pl_char_set( w, 2, 3 ) ;
}

/*==============================================================*/
/*			Ryuu En Bu											*/
/*==============================================================*/
static void pl20_ryuuenbu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl20_ryuuenbu0,
		pl20_ryuuenbu1,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl20_ryuuenbu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 4 ) ;
}

/* the flame at cg_type; her steps by cg_prm */
static void pl20_ryuuenbu1( PLAYER_WORK *w )
{
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		shl20_shot_set( w, 1 ) ;
	}
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		pl_char_move( w ) ;
		if( w->cg_prm != 0 ){
			if( w->rl_flag == 0 ) w->xyz.x.w.h -= w->cg_prm ;
			else w->xyz.x.w.h += w->cg_prm ;
			w->cg_prm = 0 ;
		}
	}
}

/*==============================================================*/
/*			Kagerou no Mai										*/
/*==============================================================*/
static void pl20_kagerou( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl20_kagerou0,
		pl20_kagerou1,
		pl20_kagerou2,
		pl20_kagerou3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl20_kagerou0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 7 ) ;
}

static void pl20_kagerou1( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 36, 54 ) ;
	}
	pl_char_move( w ) ;
}

static void pl20_kagerou2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_shot_set( w ) ;
	}
}

/* her shots by cg_type till 4: 3 is the last, the greater at level 3 */
static void pl20_kagerou3( PLAYER_WORK *w )
{
	PL20_LOCAL *lw = PL20_LW( w ) ;

	pl_char_move( w ) ;
	if( w->cg_type == 4 ) w->routine_3 ++ ;
	else if( w->cg_type ){
		if( w->cg_type == 3 ){
			lw->shot_no = w->cg_type ;
			if( w->atck_level != 2 ) shl20_shot_set( w, 3 ) ;
			else shl20_shot_set( w, 6 ) ;
			w->cg_type = 0 ;
		}
		else {
			lw->shot_no = w->cg_type ;
			shl20_shot_set( w, 2 ) ;
			w->cg_type = 0 ;
		}
	}
}

/*==============================================================*/
/*			Hissatsu Shinobi Bachi								*/
/*==============================================================*/
static void pl20_shinobi( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl20_shinobi0,
		pl20_shinobi1,
		pl20_shinobi2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl20_shinobi0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x50000 ;
		w->rate_y = 0x40000 ;
		break ;
	case 1 :
		w->rate_x = 0x50000 ;
		w->rate_y = 0x40000 ;
		break ;
	case 2 :
		w->rate_x = 0x50000 ;
		w->rate_y = 0x40000 ;
		break ;
	}
	w->rate_gx = 0 ;
	w->rate_gy = -0x4000 ;
	pl_spd_dir_set( w ) ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 10 ) ;
}

/* a hop till cg_type, then the dash by strength at its 2 */
static void pl20_shinobi1( PLAYER_WORK *w )
{
	if( w->cg_type == 0 ){
		w->jump_flag = 1 ;
		pl_move_x( w ) ;
	}
	else if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0x60000 ;
			break ;
		case 1 :
			w->rate_x = 0x64000 ;
			break ;
		case 2 :
			w->rate_x = 0x68000 ;
			break ;
		}
		pl_spd_dir_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl20_shinobi2( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_char_set( w, 2, w->atck_level + 13 ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Chou Hissatsu Shinobi Bachi							*/
/*==============================================================*/
static void pl20_chou_shinobi( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl20_chou_shinobi0,
		pl20_chou_shinobi1,
		pl20_chou_shinobi2,
		pl20_chou_shinobi3,
		pl20_chou_shinobi4,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl20_chou_shinobi0( PLAYER_WORK *w )
{
	PL20_LOCAL *lw = PL20_LW( w ) ;

	w->routine_3 ++ ;
	lw->hit_cnt = 0 ;
	pl_sa_freeze_set( w ) ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x50000 ;
		w->rate_y = 0x40000 ;
		break ;
	case 1 :
		w->rate_x = 0x68000 ;
		w->rate_y = 0x40000 ;
		break ;
	case 2 :
		w->rate_x = 0 ;
		w->rate_y = 0x40000 ;
		break ;
	}
	w->rate_gx = 0 ;
	w->rate_gy = -0x4000 ;
	pl_spd_dir_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 16 ) ;
}

static void pl20_chou_shinobi1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		if( w->atck_level == 2 ) pl_sa_ef_set( w, 0, 58 ) ;
		else pl_sa_ef_set( w, -14, 44 ) ;
	}
}

static void pl20_chou_shinobi2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

static void pl20_chou_shinobi3( PLAYER_WORK *w )
{
	if( w->cg_type == 0 ){
		w->jump_flag = 1 ;
		pl_move_x( w ) ;
	}
	else if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->att_hit_ok = 0 ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0x60000 ;
			break ;
		case 1 :
			w->rate_x = 0x68000 ;
			break ;
		case 2 :
			w->rate_x = 0xa0000 ;
			break ;
		}
		pl_spd_dir_set( w ) ;
	}
	pl_char_move( w ) ;
}

/* her hits counted: enough by strength sets hit_end_flag */
static void pl20_chou_shinobi4( PLAYER_WORK *w )
{
	PL20_LOCAL *lw = PL20_LW( w ) ;

	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		w->hit_end_flag = 0 ;
		pl_floor_set( w ) ;
		pl_char_set( w, 2, w->atck_level + 19 ) ;
		ef_slam_set( w, 0, 0 ) ;
	}
	else if( w->att_hit_ok ){
		w->att_hit_ok = 0 ;
		lw->hit_cnt ++ ;
		switch( w->atck_level ){
		case 0 :
			if( lw->hit_cnt >= 4 ) w->hit_end_flag = 1 ;
			break ;
		case 1 :
			if( lw->hit_cnt >= 6 ) w->hit_end_flag = 1 ;
			break ;
		case 2 :
			if( lw->hit_cnt >= 9 ) w->hit_end_flag = 1 ;
			break ;
		}
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Kuuchuu Musasabi no Mai								*/
/*==============================================================*/
static void pl20_jmusasabi( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl20_jmusasabi0,
		pl20_jmusasabi1,
		pl20_jmusasabi2,
		pl20_jmusasabi3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl20_jmusasabi0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x58000 ;
		break ;
	case 1 :
		w->rate_x = 0x7c000 ;
		break ;
	case 2 :
		w->rate_x = 0xa0000 ;
		break ;
	}
	w->rate_gx = 0 ;
	w->rate_y = -0x50000 ;
	w->rate_gy = 0 ;
	pl_spd_dir_set( w ) ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 22 ) ;
}

static void pl20_jmusasabi1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 25 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl20_jmusasabi2( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_char_set( w, 2, w->atck_level + 28 ) ;
	}
	pl_char_move( w ) ;
}

static void pl20_jmusasabi3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		pl_char_move( w ) ;
		if( w->cg_type ){
			w->cg_type = 0 ;
			pl_land_ef_set( w, 0, 0 ) ;
		}
	}
}

/*==============================================================*/
/*			Hishou Ryuu En Jin									*/
/*==============================================================*/
static void pl20_ryuuenjin( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl20_ryuuenjin0,
		pl20_ryuuenjin1,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

/* its frames by strength */
static void pl20_ryuuenjin0( PLAYER_WORK *w )
{
	PL20_LOCAL *lw = PL20_LW( w ) ;

	w->routine_3 ++ ;
	lw->hit_cnt = 0 ;
	switch( w->atck_level ){
	case 0 :
		lw->move_timer = 70 ;
		break ;
	case 1 :
		lw->move_timer = 85 ;
		break ;
	case 2 :
		lw->move_timer = 100 ;
		break ;
	}
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 31 ) ;
}

/* till the time is up or it hits */
static void pl20_ryuuenjin1( PLAYER_WORK *w )
{
	PL20_LOCAL *lw = PL20_LW( w ) ;

	lw->move_timer = lw->move_timer - 1 ;
	if( lw->move_timer == 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 34 ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->att_hit_ok ){
			w->routine_3 ++ ;
			lw->move_timer = 0 ;
			pl_char_set( w, 2, w->atck_level + 34 ) ;
		}
	}
}

/*==============================================================*/
/*			Musasabi no Mai: to a wall, then down from it		*/
/*==============================================================*/
static void pl20_musasabi( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl20_musasabi0,
		pl20_musasabi1,
		pl20_musasabi2,
		pl_sp_end,
		pl20_musasabi4,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

/* the wall behind or ahead by her buttons */
static void pl20_musasabi0( PLAYER_WORK *w )
{
	PL20_LOCAL *lw = PL20_LW( w ) ;

	w->routine_3 ++ ;
	w->jump_flag = 1 ;
	w->push_flag = 1 ;
	lw->move_timer = 50 ;
	if( w->rl_flag == 0 ){
		if( !( lw->musasabi_lever & 4 ) ){
			w->rl_flag = 0 ;
			pl_char_set( w, 2, w->atck_level + 37 ) ;
			pl20_musasabi_r( w ) ;
		}
		else {
			w->rl_flag = 1 ;
			pl_char_set( w, 2, w->atck_level + 40 ) ;
			pl20_musasabi_l( w ) ;
		}
		w->rate_x = -w->rate_x ;
	}
	else {
		if( !( lw->musasabi_lever & 8 ) ){
			w->rl_flag = 1 ;
			pl_char_set( w, 2, w->atck_level + 37 ) ;
			pl20_musasabi_l( w ) ;
		}
		else {
			w->rl_flag = 0 ;
			pl_char_set( w, 2, w->atck_level + 40 ) ;
			pl20_musasabi_r( w ) ;
		}
	}
	w->rate_y = 0x90000 ;
	w->rate_gx = 0 ;
	w->rate_gy = -0x6000 ;
	pl_spd_dir_set( w ) ;
	pl_atck_gauge_add( w, 4 ) ;
}

/* no higher than 176: when the time is up she drops (step 4), else high at a wall (kabe_flag) she dives */
static void pl20_musasabi1( PLAYER_WORK *w )
{
	PL20_LOCAL *lw = PL20_LW( w ) ;

	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		pl_move( w ) ;
		if( pl_land_y_ck( w, -176 ) == 0 ){
			pl_floor_set( w ) ;
			w->xyz.y.w.h += 176 ;
		}
		lw->move_timer = lw->move_timer - 1 ;
		if( lw->move_timer == 0 ){
			w->routine_3 = 4 ;
			w->rate_x = 0x10000 ;
			w->rate_y = 0 ;
			w->rate_gx = 0 ;
			w->rate_gy = -0x8000 ;
			pl_spd_dir_set( w ) ;
			pl_char_set( w, 2, 43 ) ;
		}
		else if( pl_land_y_ck( w, -64 ) == 0 && w->kabe_flag ){
			w->routine_3 ++ ;
			w->push_flag = 0 ;
			switch( w->atck_level ){
			case 0 :
				w->rate_x = 0x70000 ;
				break ;
			case 1 :
				w->rate_x = 0x8c000 ;
				break ;
			case 2 :
				w->rate_x = 0xa8000 ;
				break ;
			}
			w->rate_y = -0x50000 ;
			w->rate_gx = 0 ;
			w->rate_gy = 0 ;
			pl_spd_dir_set( w ) ;
			pl_char_set( w, 2, w->atck_level + 44 ) ;
		}
	}
}

/* at cg_type she is kept 160 from the screen's middle */
static void pl20_musasabi2( PLAYER_WORK *w )
{
	if( !w->cg_type ) pl_move( w ) ;
	else if( w->rl_flag ) w->xyz.x.l = scr_work.center_x.l - 0xa00000 ;
	else w->xyz.x.l = scr_work.center_x.l + 0xa00000 ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_char_set( w, 2, 47 ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
	pl_char_move( w ) ;
}

static void pl20_musasabi4( PLAYER_WORK *w )
{
	if( !w->cg_type ) pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_char_set( w, 0, 17 ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
	pl_char_move( w ) ;
}

/* her speed in x to the right wall */
static void pl20_musasabi_r( PLAYER_WORK *w )
{
	Sint32 x ;

	x = scr_work.center_x.l + 0x3400000 ;
	pl20_musasabi_spd( w, x ) ;
}

/* to the left */
static void pl20_musasabi_l( PLAYER_WORK *w )
{
	Sint32 x ;

	x = scr_work.center_x.l + 0x1c00000 ;
	pl20_musasabi_spd( w, x ) ;
}

/* the speed to reach x, at most 7 */
static void pl20_musasabi_spd( PLAYER_WORK *w, Sint32 x )
{
	x -= w->xyz.x.l + 0x2800000 ;
	w->rate_x = x / 256 * 12 ;
	if( w->rate_x >= 0x70000 ) w->rate_x = 0x70000 ;
	if( w->rate_x <= -0x70000 ) w->rate_x = -0x70000 ;
}

/*==============================================================*/
/*			Suichou no Mai										*/
/*==============================================================*/
static void pl20_suichou( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl20_suichou0,
		pl20_suichou1,
		pl20_suichou2,
		pl20_suichou3,
		pl20_suichou4,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl20_suichou0( PLAYER_WORK *w )
{
	PL20_LOCAL *lw = PL20_LW( w ) ;

	w->routine_3 ++ ;
	lw->hit_cnt = 0 ;
	w->rate_x = 0x80000 ;
	w->rate_y = -0x38000 ;
	w->rate_gx = 0 ;
	w->rate_gy = 0 ;
	pl_spd_dir_set( w ) ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 48 ) ;
}

static void pl20_suichou1( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 16, 26 ) ;
	}
	pl_char_move( w ) ;
}

static void pl20_suichou2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

static void pl20_suichou3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 49 ) ;
	}
	else pl_char_move( w ) ;
}

/* her hits counted: the strength and 3 sets hit_end_flag */
static void pl20_suichou4( PLAYER_WORK *w )
{
	PL20_LOCAL *lw = PL20_LW( w ) ;

	pl_move( w ) ;
	if( w->att_hit_ok ){
		w->att_hit_ok = 0 ;
		lw->hit_cnt ++ ;
		if( lw->hit_cnt >= w->atck_level + 3 ) w->hit_end_flag = 1 ;
	}
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_char_set( w, 2, 52 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			The EX move, a lesser Ryuu En Bu					*/
/*==============================================================*/
static void pl20_ex( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl20_ex0,
		pl20_ex1,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl20_ex0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_level = 0 ;
	pl_char_set( w, 2, 56 ) ;
}

static void pl20_ex1( PLAYER_WORK *w )
{
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		shl20_shot_set( w, 5 ) ;
	}
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		pl_char_move( w ) ;
		if( w->cg_prm != 0 ){
			if( w->rl_flag == 0 ) w->xyz.x.w.h -= w->cg_prm ;
			else w->xyz.x.w.h += w->cg_prm ;
			w->cg_prm = 0 ;
		}
	}
}

/****************************************************************/
/*			The throws: forward or back, and in the air			*/
/****************************************************************/
void pl20_catch( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl20_catch0,
		pl20_catch1,
		pl20_catch2,
	} ;
	static void ( *jtbl[] )( PLAYER_WORK *w ) = {
		pl20_jcatch0,
		pl20_jcatch1,
		pl20_jcatch2,
		pl20_jcatch3,
	} ;

	if( w->atck_type == 0 ){
		tbl[w->routine_3]( w ) ;
		if( w->catch_pk == 0 ){
			if( w->cg_type == 0 ){
				pl_catch_pos_set( w ) ;
				return ;
			}
			else pl_floor_set( w ) ;
		}
	}
	else jtbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl20_catch0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->catch_pk == 0 ) pl_char_set( w, 2, 53 ) ;
	else {
		w->rl_flag = ( w->rl_flag + 1 ) & 1 ;
		w->rl_waza = ( w->rl_waza + 1 ) & 1 ;
		pl_char_set( w, 2, 54 ) ;
	}
	pl_step_move( w ) ;
}

static void pl20_catch1( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		if( w->catch_pk ) ef_slam_set( w, 48, 0 ) ;
		w->cg_type = 0 ;
	}
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		if( w->catch_pk == 0 ) pl_catch_set( w, 21 ) ;
		else pl_catch_set( w, 22 ) ;
	}
	else {
		pl_char_move( w ) ;
		pl_step_move( w ) ;
	}
}

static void pl20_catch2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( w->catch_pk == 1 ) w->rl_flag = ( w->rl_flag + 1 ) & 1 ;
		pl_nml_set( w ) ;
	}
	else {
		pl_char_move( w ) ;
		pl_step_move( w ) ;
	}
}

/* in the air: the opponent taken down to the floor */
static void pl20_jcatch0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0 ;
	w->rate_gx = 0 ;
	w->rate_y = 0 ;
	w->rate_gy = -0x8000 ;
}

static void pl20_jcatch1( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		pl_move_y( w ) ;
		if( pl_land_y_ck( w, -16 ) == 1 ){
			w->routine_3 ++ ;
			w->jump_flag = 0 ;
			pl_floor_set( w ) ;
			w->xyz.y.w.h ++ ;
			w->rate_x = -0x30000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0x98000 ;
			w->rate_gy = -0x8000 ;
			pl_spd_dir_set( w ) ;
			quake_set( 1 ) ;
			ef_slam_set( w, 0, 0 ) ;
			pl_char_set( w, 2, 55 ) ;
		}
	}
	pl_char_move( w ) ;
}

static void pl20_jcatch2( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		pl_catch_set( w, 47 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl20_jcatch3( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 15 ) ;
		pl_nml_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}
