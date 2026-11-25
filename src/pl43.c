/* Haohmaru (character 43): his win poses, entrances, normal attacks, special moves, super combos and
   throws, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"

static void pl43_t3_0( PLAYER_WORK *w ) ;
static void pl43_t3_1( PLAYER_WORK *w ) ;
static void pl43_t3_2( PLAYER_WORK *w ) ;
static void pl43_t3_3( PLAYER_WORK *w ) ;
static void pl43_t3_4( PLAYER_WORK *w ) ;
static void pl43_appear_0( PLAYER_WORK *w ) ;
static void pl43_appear_1( PLAYER_WORK *w ) ;
static void pl43_appear_2( PLAYER_WORK *w ) ;
static void pl43_appear_3( PLAYER_WORK *w ) ;
static void pl43_appear_4( PLAYER_WORK *w ) ;
static void pl43_appear13_0( PLAYER_WORK *w ) ;
static void pl43_appear13_1( PLAYER_WORK *w ) ;
static void pl43_appear13_2( PLAYER_WORK *w ) ;
static void pl43_atck_p0( PLAYER_WORK *w ) ;
static void pl43_atck_p2( PLAYER_WORK *w ) ;
static void pl43_atck_k0( PLAYER_WORK *w ) ;
static void pl43_atck_k2( PLAYER_WORK *w ) ;
static void pl43_atck_k3( PLAYER_WORK *w ) ;
static void pl43_atck_cp0( PLAYER_WORK *w ) ;
static void pl43_atck_ck0( PLAYER_WORK *w ) ;
static void pl43_atck_ck2( PLAYER_WORK *w ) ;
static int sa_ougi_ck( PLAYER_WORK *w ) ;
static int sa_rush_ck( PLAYER_WORK *w ) ;
static int kogetsu_ck( PLAYER_WORK *w ) ;
static int senpuu_ck( PLAYER_WORK *w ) ;
static int resshin_ck( PLAYER_WORK *w ) ;
static int sake_ck( PLAYER_WORK *w ) ;
static int chouhatsu_ck( PLAYER_WORK *w ) ;
int pl43_ex_ck( PLAYER_WORK *w ) ;
static void pl43_kogetsu( PLAYER_WORK *w ) ;
static void pl43_kogetsu0( PLAYER_WORK *w ) ;
static void pl43_kogetsu1( PLAYER_WORK *w ) ;
static void pl43_kogetsu2( PLAYER_WORK *w ) ;
static void pl43_kogetsu3( PLAYER_WORK *w ) ;
static void pl43_senpuu( PLAYER_WORK *w ) ;
static void pl43_senpuu0( PLAYER_WORK *w ) ;
static void pl43_senpuu1( PLAYER_WORK *w ) ;
static void pl43_resshin( PLAYER_WORK *w ) ;
static void pl43_resshin0( PLAYER_WORK *w ) ;
static void pl43_resshin1( PLAYER_WORK *w ) ;
static void pl43_resshin2( PLAYER_WORK *w ) ;
static void pl43_sake( PLAYER_WORK *w ) ;
static void pl43_sake0( PLAYER_WORK *w ) ;
static void pl43_sa_rush( PLAYER_WORK *w ) ;
static void pl43_sa_rush0( PLAYER_WORK *w ) ;
static void pl43_sa_rush1( PLAYER_WORK *w ) ;
static void pl43_sa_rush2( PLAYER_WORK *w ) ;
static void pl43_sa_rush3( PLAYER_WORK *w ) ;
static void pl43_sa_rush4( PLAYER_WORK *w ) ;
static void pl43_sa_rush5( PLAYER_WORK *w ) ;
static void pl43_sa_rush6( PLAYER_WORK *w ) ;
static void pl43_sa_ougi( PLAYER_WORK *w ) ;
static void pl43_sa_ougi0( PLAYER_WORK *w ) ;
static void pl43_sa_ougi1( PLAYER_WORK *w ) ;
static void pl43_sa_ougi2( PLAYER_WORK *w ) ;
static void pl43_sa_ougi3( PLAYER_WORK *w ) ;
static void pl43_sa_ougi4( PLAYER_WORK *w ) ;
static void pl43_chouhatsu( PLAYER_WORK *w ) ;
static void pl43_chouhatsu0( PLAYER_WORK *w ) ;
static void pl43_ex( PLAYER_WORK *w ) ;
static void pl43_ex0( PLAYER_WORK *w ) ;
static void pl43_ex1( PLAYER_WORK *w ) ;
static void pl43_ex2( PLAYER_WORK *w ) ;
static void pl43_ex3( PLAYER_WORK *w ) ;
static void pl43_catch0( PLAYER_WORK *w ) ;
static void pl43_catch1( PLAYER_WORK *w ) ;
static void pl43_catch2( PLAYER_WORK *w ) ;
/****************************************************************/
/*			His effects											*/
/****************************************************************/
void pl43_ef_set( PLAYER_WORK *w )
{
	w->blade_flag = 1 ;
	shl43_ef_init( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl43_t3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl43_t3_0,
		pl43_t3_1,
		pl43_t3_2,
		pl43_t3_3,
		pl43_t3_4,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl43_t3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl43_t3_1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose by the win; the first, third and fifth face the screen's middle */
static void pl43_t3_2( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, w->win_no + 44 ) ;
	if( w->win_no == 0 || w->win_no == 2 || w->win_no == 4 ){
		if( w->xyz.x.w.h < scr_work.center_x.w.h ) w->rl_flag = 0 ;
		else w->rl_flag = 1 ;
	}
}

static void pl43_t3_3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	switch( w->win_no ){
	case 0 :
	case 2 :
	case 4 :
		if( w->cg_type ){
			w->routine_3 ++ ;
			pl_voice_set( w, 5 ) ;
			w->timer0 = 66 ;
		}
		break ;
	case 1 :
	case 3 :
	case 5 :
		w->routine_3 ++ ;
		w->timer0 = 0 ;
		break ;
	}
}

static void pl43_t3_4( PLAYER_WORK *w )
{
	if( w->timer0 == 0 ) pl_act_end( w ) ;
	else {
		w->timer0 -- ;
		pl_char_move( w ) ;
	}
}

/****************************************************************/
/*			The entrances, his own against Gouki, Shin Gouki,	*/
/*			Hibiki and Nakoruru									*/
/****************************************************************/
void pl43_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl43_appear_0,
		pl43_appear_1,
		pl43_appear_2,
		pl43_appear_3,
		pl43_appear_4,
	} ;
	static void ( *tbl13[] )( PLAYER_WORK *w ) = {
		pl43_appear13_0,
		pl43_appear13_1,
		pl43_appear13_2,
	} ;
	PLAYER_WORK *em = w->em_w ;

	if( em->pl_type == PL_AKUMA || em->pl_type == PL_SHIN_GOUKI || em->pl_type == PL_HIBIKI || em->pl_type == PL_NAKORURU ) tbl13[w->routine_3]( w ) ;
	else tbl[w->routine_3]( w ) ;
}

/* the second side's own entrance, one of two at random */
static void pl43_appear_0( PLAYER_WORK *w )
{
	if( w->pl_index == Sys->winner ){
		pl_nml_set( w ) ;
		return ;
	}
	if( random() & 1 ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 36 ) ;
	}
	else {
		w->routine_3 = 4 ;
		w->timer = 0 ;
		pl_char_set( w, 0, 81 ) ;
	}
}

static void pl43_appear_1( PLAYER_WORK *w )
{
	if( !Sys->move_stop ){
		w->routine_3 ++ ;
		pl_char_move( w ) ;
	}
}

static void pl43_appear_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->timer = 120 ;
		pl_voice_set( w, 1 ) ;
	}
}

static void pl43_appear_3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer <= 0 ){
		w->routine_3 ++ ;
		w->timer = 12 ;
		pl_char_set( w, 0, 82 ) ;
	}
}

static void pl43_appear_4( PLAYER_WORK *w )
{
	if( w->timer ) w->timer -- ;
	if( w->cg_end_flag < 0 ){
		if( !w->timer ){
			w->routine_0 = PL_FIGHT ;
			w->routine_1 = 0 ;
			w->routine_2 = 0 ;
			w->routine_3 = 0 ;
			w->entrance_flag = 0 ;
			pl_char_set( w, 0, 0 ) ;
		}
	}
	else pl_char_move( w ) ;
}

/* against Gouki, Shin Gouki, Hibiki and Nakoruru */
static void pl43_appear13_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 80 ) ;
}

static void pl43_appear13_1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( !Sys->move_stop ){
		pl_char_move( w ) ;
		if( w->cg_type ){
			w->routine_3 ++ ;
			if( em->pl_type == PL_AKUMA || em->pl_type == PL_SHIN_GOUKI ) pl_voice_set( w, 3 ) ;
			else pl_voice_set( w, 2 ) ;
		}
	}
}

static void pl43_appear13_2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( !w->timer ){
			w->routine_0 = PL_FIGHT ;
			w->routine_1 = 0 ;
			w->routine_2 = 0 ;
			w->routine_3 = 0 ;
			w->entrance_flag = 0 ;
			pl_char_set( w, 0, 0 ) ;
		}
	}
	else pl_char_move( w ) ;
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl43_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl43_atck_p0,
		pl_atck_wait,
		pl43_atck_p2,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl43_atck_k0,
		pl_atck_wait,
		pl43_atck_k2,
		pl43_atck_k3,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl43_atck_cp0,
		pl_atck_wait,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl43_atck_ck0,
		pl_atck_wait,
		pl43_atck_ck2,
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

/* the slashes, near and far; the far heavy one steps in */
static void pl43_atck_p0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_dist < 32 ) no = 0 ;
		else no = 1 ;
		break ;
	case 1 :
		if( w->em_dist < 68 ) no = 2 ;
		else no = 3 ;
		break ;
	case 2 :
		if( w->em_dist < 72 ){
			if( w->orig_combo_timer ) no = 31 ;
			else no = 4 ;
		}
		else {
			w->routine_3 = 2 ;
			w->rate_gx = 0 ;
			if( w->orig_combo_timer ) no = 30 ;
			else no = 5 ;
		}
		break ;
	}
	pl_atck_set( w, no ) ;
}

static void pl43_atck_p2( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[] = { 0, 0x1a0000, 0x180000, 0xf0000, 0x160000, -0x120000, -0x190000, -0xe0000, -0x1e0000 } ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		w->rate_x = spd_tbl[w->cg_prm] ;
		w->cg_prm = 0 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
		pl_move_x( w ) ;
	}
}

/* the kicks, near and far; the far medium and heavy ones step in */
static void pl43_atck_k0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_dist < 48 ) no = 6 ;
		else no = 7 ;
		break ;
	case 1 :
		if( w->em_dist < 54 ) no = 8 ;
		else {
			no = 9 ;
			w->routine_3 = 3 ;
			w->rate_gx = 0 ;
		}
		break ;
	case 2 :
		if( w->em_dist < 52 ) no = 10 ;
		else {
			no = 11 ;
			w->routine_3 = 2 ;
			w->rate_gx = 0 ;
		}
		break ;
	}
	pl_atck_set( w, no ) ;
}

static void pl43_atck_k2( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[] = { 0, 0x90000, 0x70000, 0xa0000, 0x70000, 0x100000 } ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		w->rate_x = spd_tbl[w->cg_prm] ;
		w->cg_prm = 0 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
		pl_move_x( w ) ;
	}
}

static void pl43_atck_k3( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[] = { 0, 0x70000, 0x120000, 0x80000, -0xa0000, -0xd0000, -0x90000, -0x10000 } ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		w->rate_x = spd_tbl[w->cg_prm] ;
		w->cg_prm = 0 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
		pl_move_x( w ) ;
	}
}

/* the crouching slashes */
static void pl43_atck_cp0( PLAYER_WORK *w )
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

/* the crouching kicks; the heavy one slides */
static void pl43_atck_ck0( PLAYER_WORK *w )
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
		w->rate_x = 0x80000 ;
		w->rate_gx = -0x6000 ;
		pl_atck_set( w, 17 ) ;
		break ;
	}
}

static void pl43_atck_ck2( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
	if( w->cg_type && w->rate_x > 0 ) pl_move_x_dir( w ) ;
}

/****************************************************************/
/*			The attacks in the air								*/
/****************************************************************/
void pl43_jatck( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	if( !w->dir ){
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
	else if( !w->atck_pk ){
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

/****************************************************************/
/*			The commands										*/
/****************************************************************/
void pl43_com_ck( PLAYER_WORK *w )
{
	if( sa_ougi_ck( w ) ) return ;
	if( sa_rush_ck( w ) ) return ;
	if( kogetsu_ck( w ) ) return ;
	if( senpuu_ck( w ) ) return ;
	if( resshin_ck( w ) ) return ;
	if( sake_ck( w ) ) return ;
	if( chouhatsu_ck( w ) ) return ;
	if( pl43_ex_ck( w ) ) return ;
}

/* 632146p, level 3: always at full strength */
static int sa_ougi_ck( PLAYER_WORK *w )
{
	if( com_632146p( w, &w->com_w[5] ) == 1 && pl_gauge3_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 2 ;
		return 1 ;
	}
	return 0 ;
}

/* 236236p */
static int sa_rush_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( com_236236p2( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 623p */
static int kogetsu_ck( PLAYER_WORK *w )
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

/* 236p, while no tornado of his is out */
static int senpuu_ck( PLAYER_WORK *w )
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

/* 214p */
static int resshin_ck( PLAYER_WORK *w )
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

/* 236k, the same */
static int sake_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( com_236k( w, cw ) == 1 && !w->shot_out_cnt && pl_sp_ok_ck( w ) == 1 ){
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
		w->pl_sp_kind = 6 ;
		w->atck_flag = 0 ;
		w->rl_flag = w->rl_waza ;
		return 1 ;
	}
	return 0 ;
}

/* forward with the medium punch and kick */
int pl43_ex_ck( PLAYER_WORK *w )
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

/* 1 when a move may be cancelled */
int pl43_cancel_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 6 :
	case 3 :
		w->atck_flag = 0 ;
	case 0 :
	case 2 :
		return 1 ;
		break ;
	case 1 :
		if( !w->shot_out_cnt ) return 1 ;
		else break ;
	case 4 :
		return pl_gauge_cancel_ck( w ) ;
		break ;
	case 5 :
		return pl_gauge3_cancel_ck( w ) ;
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves and super combos					*/
/****************************************************************/
void pl43_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl43_kogetsu,
		pl43_senpuu,
		pl43_resshin,
		pl43_sake,
		pl43_sa_rush,
		pl43_sa_ougi,
		pl43_chouhatsu,
		pl43_ex,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			The rising slash, 623p								*/
/*==============================================================*/
static void pl43_kogetsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl43_kogetsu0,
		pl43_kogetsu1,
		pl43_kogetsu2,
		pl43_kogetsu3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl43_kogetsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x4000 ;
		break ;
	case 1 :
		w->rate_x = 0x8000 ;
		break ;
	case 2 :
		w->rate_x = 0x10000 ;
		break ;
	}
	w->rate_gx = 0 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 6 ) ;
}

/* in along the ground, then up as the frames' mark ends */
static void pl43_kogetsu1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->cg_type = 1 ;
		shl43_ef_set( w, 2 ) ;
	}
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_se_set( w ) ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0x40000 ;
			w->rate_y = 0x70000 ;
			break ;
		case 1 :
			w->rate_x = 0x60000 ;
			w->rate_y = 0x90000 ;
			break ;
		case 2 :
			w->rate_x = 0x80000 ;
			w->rate_y = 0xb0000 ;
			break ;
		}
		w->rate_gx = -0x8000 ;
		w->rate_gy = -0x6000 ;
	}
	else pl_move_x_dir( w ) ;
}

static void pl43_kogetsu2( PLAYER_WORK *w )
{
	pl_move_x_dir( w ) ;
	pl_move_y( w ) ;
	if( w->rate_x < 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl43_kogetsu3( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->atck_flag = 0 ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 9 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			The tornado, 236p									*/
/*==============================================================*/
static void pl43_senpuu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl43_senpuu0,
		pl43_senpuu1,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl43_senpuu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 3 ) ;
}

static void pl43_senpuu1( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[] = { 0, 0x130000, 0x30000, 0x110000, 0x100000, 0xa0000, -0xd0000, -0x1a0000, -0x1a0000 } ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		w->rate_x = spd_tbl[w->cg_prm] ;
		w->cg_prm = 0 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
		pl_move_x( w ) ;
		if( w->cg_type ){
			w->cg_type = 0 ;
			shl43_shot_set( w, 0 ) ;
			w->shot_out_cnt ++ ;
		}
	}
}

/*==============================================================*/
/*			The leaping slash, 214p								*/
/*==============================================================*/
static void pl43_resshin( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl43_resshin0,
		pl43_resshin1,
		pl43_resshin2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl43_resshin0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_gx = 0 ;
	w->rate_gy = -0x6000 ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x30000 ;
		w->rate_y = 0x40000 ;
		break ;
	case 1 :
		w->rate_x = 0x48000 ;
		w->rate_y = 0x50000 ;
		break ;
	case 2 :
		w->rate_x = 0x60000 ;
		w->rate_y = 0x60000 ;
		break ;
	}
	if( !w->rl_flag ) w->rate_x = -w->rate_x ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 12 ) ;
}

static void pl43_resshin1( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_se_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl43_resshin2( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		shl43_ef_set( w, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 15 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The sake, 236k										*/
/*==============================================================*/
static void pl43_sake( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl43_sake0,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl43_sake0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, w->atck_level + 18 ) ;
}

/*==============================================================*/
/*			The rushing super combo, 236236p: cuts on the way	*/
/*			in, then a leap										*/
/*==============================================================*/
static void pl43_sa_rush( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl43_sa_rush0,
		pl43_sa_rush1,
		pl43_sa_rush2,
		pl43_sa_rush3,
		pl43_sa_rush4,
		pl43_sa_rush5,
		pl43_sa_rush6,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl43_sa_rush0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 21 ) ;
}

static void pl43_sa_rush1( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 48, 68 ) ;
	}
	pl_char_move( w ) ;
}

/* the rush, its cuts by the strength */
static void pl43_sa_rush2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
		switch( w->atck_level ){
		case 0 :
			w->timer0 = 1 ;
			w->rate_x = -0x10000 ;
			break ;
		case 1 :
			w->timer0 = 2 ;
			w->rate_x = -0x18000 ;
			break ;
		case 2 :
			w->timer0 = 3 ;
			w->rate_x = -0x20000 ;
			break ;
		}
		w->rate_gx = 0 ;
		if( w->rl_flag ) w->rate_x = -w->rate_x ;
	}
}

static void pl43_sa_rush3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move_x( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		if( -- w->timer0 == 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, w->atck_level + 24 ) ;
		}
	}
}

/* the leap */
static void pl43_sa_rush4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move_x( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		shl43_ef_set( w, 2 ) ;
		switch( w->atck_level ){
		case 0 :
			w->rate_y = 0x90000 ;
			w->rate_gy = -0x6000 ;
			break ;
		case 1 :
			w->rate_y = 0xb0000 ;
			w->rate_gy = -0x6000 ;
			break ;
		case 2 :
			w->rate_y = 0xd0000 ;
			w->rate_gy = -0x6000 ;
			break ;
		}
		w->rate_x = -0x80000 ;
		w->rate_gx = 0x8000 ;
		if( w->rl_flag ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		pl_jump_se_set( w ) ;
	}
}

static void pl43_sa_rush5( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( !w->rate_x ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl43_sa_rush6( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->atck_flag = 0 ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 27 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			The level 3 super combo, 632146p					*/
/*==============================================================*/
static void pl43_sa_ougi( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl43_sa_ougi0,
		pl43_sa_ougi1,
		pl43_sa_ougi2,
		pl43_sa_ougi3,
		pl43_sa_ougi4,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl43_sa_ougi0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->att_hit_ok = 0 ;
	w->atck_level = 2 ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 30 ) ;
}

static void pl43_sa_ougi1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -32, 60 ) ;
	}
	pl_char_move( w ) ;
}

static void pl43_sa_ougi2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	w->routine_3 = w->routine_3 + 1 ;
}

static void pl43_sa_ougi3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

/* the cut, with a cry as it hits */
static void pl43_sa_ougi4( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[] = { 0, 0x1a0000, 0x180000, 0xf0000, 0x160000, -0x120000, -0x190000, -0xe0000, -0x1e0000 } ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		w->rate_x = spd_tbl[w->cg_prm] ;
		w->cg_prm = 0 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
		pl_move_x( w ) ;
		if( w->att_hit_ok == 1 ){
			w->att_hit_ok = 0 ;
			pl_sound_set( w, 48 ) ;
		}
	}
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl43_chouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl43_chouhatsu0,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl43_chouhatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
	pl_chouhatsu_set( w ) ;
	pl_char_set( w, 2, 0 ) ;
}

/*==============================================================*/
/*			The EX move: the rising slash at its medium			*/
/*			strength											*/
/*==============================================================*/
static void pl43_ex( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl43_ex0,
		pl43_ex1,
		pl43_ex2,
		pl43_ex3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl43_ex0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0x8000 ;
	w->rate_gx = 0 ;
	pl_char_set( w, 2, 31 ) ;
}

static void pl43_ex1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->cg_type = 1 ;
		shl43_ef_set( w, 2 ) ;
	}
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_se_set( w ) ;
		w->rate_x = 0x60000 ;
		w->rate_y = 0x90000 ;
		w->rate_gx = -0x8000 ;
		w->rate_gy = -0x6000 ;
	}
	else pl_move_x_dir( w ) ;
}

static void pl43_ex2( PLAYER_WORK *w )
{
	pl_move_x_dir( w ) ;
	pl_move_y( w ) ;
	if( w->rate_x < 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl43_ex3( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->atck_flag = 0 ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 32 ) ;
	}
	pl_char_move( w ) ;
}

/****************************************************************/
/*			The throws											*/
/****************************************************************/
void pl43_catch( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl43_catch0,
		pl43_catch1,
		pl43_catch2,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl43_catch0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( !w->catch_pk ){
		w->rl_flag ^= 1 ;
		pl_char_set( w, 2, 1 ) ;
	}
	else pl_char_set( w, 2, 2 ) ;
}

static void pl43_catch1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->cg_type ){
		w->routine_3 ++ ;
		if( !w->catch_pk ){
			ef_slam_set( w, 96, 0 ) ;
#ifdef CVS2_REV2
			vib_req( w->pl_index, 3 ) ;
#endif
			pl_catch_set( w, 31 ) ;
		}
		else {
			pl_catch_set( w, 32 ) ;
			ef_at_set( w, -32, 32 ) ;
#ifdef CVS2_REV2
			vib_req( w->pl_index, 3 ) ;
#endif
			pl_se4_set( em ) ;
		}
	}
	else pl_char_move( w ) ;
}

static void pl43_catch2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( !w->catch_pk ) w->rl_flag ^= 1 ;
		pl_nml_set( w ) ;
	}
	else pl_char_move( w ) ;
}
