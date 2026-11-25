/* Vice (character 26): her win poses, entrances, normal attacks, special moves, super combos and
   throws, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl26_def.h"

static void pl26_t3_0( PLAYER_WORK *w ) ;
static void pl26_t3_1( PLAYER_WORK *w ) ;
static void pl26_t3_2( PLAYER_WORK *w ) ;
static void pl26_t3_3( PLAYER_WORK *w ) ;
static void pl26_t3_4( PLAYER_WORK *w ) ;
static void pl26_appear_0( PLAYER_WORK *w ) ;
static void pl26_appear_1( PLAYER_WORK *w ) ;
static void pl26_appear12_0( PLAYER_WORK *w ) ;
static void pl26_appear12_1( PLAYER_WORK *w ) ;
static void pl26_appear13_0( PLAYER_WORK *w ) ;
static void pl26_appear13_1( PLAYER_WORK *w ) ;
static void pl26_appear25_0( PLAYER_WORK *w ) ;
static void pl26_appear25_1( PLAYER_WORK *w ) ;
static void pl26_atck_p0( PLAYER_WORK *w ) ;
static void pl26_atck_k0( PLAYER_WORK *w ) ;
static void pl26_atck_cp0( PLAYER_WORK *w ) ;
static void pl26_atck_ck0( PLAYER_WORK *w ) ;
int pl26_ex_ck( PLAYER_WORK *w ) ;
static int sp10_ck( PLAYER_WORK *w ) ;
static int sp3_ck( PLAYER_WORK *w ) ;
static int sp5_ck( PLAYER_WORK *w ) ;
static int sp6_ck( PLAYER_WORK *w ) ;
static int sp0_ck( PLAYER_WORK *w ) ;
static int sp4_ck( PLAYER_WORK *w ) ;
static int sp8_ck( PLAYER_WORK *w ) ;
static int sp9_ck( PLAYER_WORK *w ) ;
static int sp11_ck( PLAYER_WORK *w ) ;
static int sp12_ck( PLAYER_WORK *w ) ;
static int chouhatsu_ck( PLAYER_WORK *w ) ;
static void pl26_sp0( PLAYER_WORK *w ) ;
static void pl26_sp0_0( PLAYER_WORK *w ) ;
static void pl26_sp0_1( PLAYER_WORK *w ) ;
static void pl26_sp0_2( PLAYER_WORK *w ) ;
static void pl26_sp0_3( PLAYER_WORK *w ) ;
static void pl26_sp1( PLAYER_WORK *w ) ;
static void pl26_sp1_0( PLAYER_WORK *w ) ;
static void pl26_sp1_1( PLAYER_WORK *w ) ;
static void pl26_sp1_2( PLAYER_WORK *w ) ;
static void pl26_chouhatsu( PLAYER_WORK *w ) ;
static void pl26_chouhatsu0( PLAYER_WORK *w ) ;
static void pl26_sp3( PLAYER_WORK *w ) ;
static void pl26_sp3_0( PLAYER_WORK *w ) ;
static void pl26_sp3_1( PLAYER_WORK *w ) ;
static void pl26_sp3_2( PLAYER_WORK *w ) ;
static void pl26_sp3_3( PLAYER_WORK *w ) ;
static void pl26_sp3_4( PLAYER_WORK *w ) ;
static void pl26_sp3_5( PLAYER_WORK *w ) ;
static void pl26_sp3_6( PLAYER_WORK *w ) ;
static void pl26_sp3_7( PLAYER_WORK *w ) ;
static void pl26_sp3_8( PLAYER_WORK *w ) ;
static void pl26_sp3_9( PLAYER_WORK *w ) ;
static void pl26_sp4( PLAYER_WORK *w ) ;
static void pl26_sp4_0( PLAYER_WORK *w ) ;
static void pl26_sp4_1( PLAYER_WORK *w ) ;
static void pl26_sp4_2( PLAYER_WORK *w ) ;
static void pl26_sp5( PLAYER_WORK *w ) ;
static void pl26_sp5_0( PLAYER_WORK *w ) ;
static void pl26_sp5_1( PLAYER_WORK *w ) ;
static void pl26_sp5_3( PLAYER_WORK *w ) ;
static void pl26_sp5_4( PLAYER_WORK *w ) ;
static void pl26_sp6( PLAYER_WORK *w ) ;
static void pl26_sp6_0( PLAYER_WORK *w ) ;
static void pl26_sp6_1( PLAYER_WORK *w ) ;
static void pl26_sp6_3( PLAYER_WORK *w ) ;
static void pl26_sp7( PLAYER_WORK *w ) ;
static void pl26_sp7_0( PLAYER_WORK *w ) ;
static void pl26_sp7_1( PLAYER_WORK *w ) ;
static void pl26_sp7_2( PLAYER_WORK *w ) ;
static void pl26_sp7_3( PLAYER_WORK *w ) ;
static void pl26_sp7_4( PLAYER_WORK *w ) ;
static void pl26_sp7_5( PLAYER_WORK *w ) ;
static void pl26_sp8( PLAYER_WORK *w ) ;
static void pl26_sp8_0( PLAYER_WORK *w ) ;
static void pl26_sp8_1( PLAYER_WORK *w ) ;
static void pl26_sp8_3( PLAYER_WORK *w ) ;
static void pl26_sp8_4( PLAYER_WORK *w ) ;
static void pl26_sp9( PLAYER_WORK *w ) ;
static void pl26_sp9_0( PLAYER_WORK *w ) ;
static void pl26_sp9_1( PLAYER_WORK *w ) ;
static void pl26_sp9_3( PLAYER_WORK *w ) ;
static void pl26_sp9_4( PLAYER_WORK *w ) ;
static void pl26_sp10( PLAYER_WORK *w ) ;
static void pl26_sp10_0( PLAYER_WORK *w ) ;
static void pl26_sp10_1( PLAYER_WORK *w ) ;
static void pl26_sp10_2( PLAYER_WORK *w ) ;
static void pl26_sp10_3( PLAYER_WORK *w ) ;
static void pl26_sp10_4( PLAYER_WORK *w ) ;
static void pl26_sp10_6( PLAYER_WORK *w ) ;
static void pl26_sp10_7( PLAYER_WORK *w ) ;
static void pl26_sp10_8( PLAYER_WORK *w ) ;
static void pl26_sp10_9( PLAYER_WORK *w ) ;
static void pl26_sp10_10( PLAYER_WORK *w ) ;
static void pl26_sp10_11( PLAYER_WORK *w ) ;
static void pl26_sp10_12( PLAYER_WORK *w ) ;
static void pl26_sp11( PLAYER_WORK *w ) ;
static void pl26_sp11_0( PLAYER_WORK *w ) ;
static void pl26_sp11_1( PLAYER_WORK *w ) ;
static void pl26_sp11_3( PLAYER_WORK *w ) ;
static void pl26_sp11_4( PLAYER_WORK *w ) ;
static void pl26_sp12( PLAYER_WORK *w ) ;
static void pl26_sp12_0( PLAYER_WORK *w ) ;
static void pl26_sp12_1( PLAYER_WORK *w ) ;
static void pl26_sp12_2( PLAYER_WORK *w ) ;
static void pl26_sp12_3( PLAYER_WORK *w ) ;
static void pl26_sp12_4( PLAYER_WORK *w ) ;
static void pl26_sp12_5( PLAYER_WORK *w ) ;
static void pl26_ex( PLAYER_WORK *w ) ;
static void pl26_ex0( PLAYER_WORK *w ) ;
static void pl26_ex1( PLAYER_WORK *w ) ;
static void pl26_ex2( PLAYER_WORK *w ) ;
static void pl26_catch0( PLAYER_WORK *w ) ;
static void pl26_catch1( PLAYER_WORK *w ) ;
static void pl26_catch2( PLAYER_WORK *w ) ;

/****************************************************************/
/*			Her effects											*/
/****************************************************************/
void pl26_ef_set( PLAYER_WORK *w )
{
	w->blade_flag = 1 ;
	shl26_ef_init( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl26_t3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl26_t3_0,
		pl26_t3_1,
		pl26_t3_2,
		pl26_t3_3,
		pl26_t3_4,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl26_t3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl26_t3_1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by the win's kind: for some she walks up to the opponent first */
static void pl26_t3_2( PLAYER_WORK *w )
{
	static Uint8 win_tbl[16] = {
		0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3,
	} ;

	if( !Sys->time_over ){
		if( win_tbl[w->win_no] == 0 || win_tbl[w->win_no] == 2 || win_tbl[w->win_no] == 4 ){
			w->routine_3 ++ ;
			pl_char_set( w, 0, 2 ) ;
			return ;
		}
	}
	else w->win_no = 1 ;
	w->routine_3 = 4 ;
	pl_char_set( w, 0, win_tbl[w->win_no] + 44 ) ;
}

/* the walk, till she is near */
static void pl26_t3_3( PLAYER_WORK *w )
{
	static Uint8 win_tbl[16] = {
		0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3,
	} ;
	PLAYER_WORK *em = w->em_w ;

	if( w->rl_flag ){
		w->xyz.x.w.h += 3 ;
		if( w->xyz.x.w.h >= em->xyz.x.w.h - 56 ){
			w->routine_3 ++ ;
			pl_char_set( w, 0, win_tbl[w->win_no] + 44 ) ;
		}
	}
	else {
		w->xyz.x.w.h -= 3 ;
		if( w->xyz.x.w.h <= em->xyz.x.w.h + 56 ){
			w->routine_3 ++ ;
			pl_char_set( w, 0, win_tbl[w->win_no] + 44 ) ;
		}
	}
	pl_char_move( w ) ;
}

static void pl26_t3_4( PLAYER_WORK *w )
{
	pl_act_end( w ) ;
}

/****************************************************************/
/*			The entrance: her own, and others against Cammy,	*/
/*			Rugal, Akuma and Evil Ryu						*/
/****************************************************************/
void pl26_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl26_appear_0,
		pl26_appear_1,
	} ;
	static void ( *tbl12[] )( PLAYER_WORK *w ) = {
		pl26_appear12_0,
		pl26_appear12_1,
	} ;
	static void ( *tbl13[] )( PLAYER_WORK *w ) = {
		pl26_appear13_0,
		pl26_appear13_1,
	} ;
	static void ( *tbl15[] )( PLAYER_WORK *w ) = {
		pl26_appear13_0,
		pl26_appear13_1,
	} ;
	static void ( *tbl25[] )( PLAYER_WORK *w ) = {
		pl26_appear25_0,
		pl26_appear25_1,
	} ;
	PLAYER_WORK *em = w->em_w ;

	switch( em->pl_type ){
	case PL_CAMMY :
		tbl12[w->routine_3]( w ) ;
		break ;
	case PL_RUGAL :
		tbl25[w->routine_3]( w ) ;
		break ;
	case PL_AKUMA :
		tbl13[w->routine_3]( w ) ;
		break ;
	case PL_EVIL_RYU :
		tbl15[w->routine_3]( w ) ;
		break ;
	default :
		if( w->pl_index == Sys->winner ) pl_nml_set( w ) ;
		else tbl[w->routine_3]( w ) ;
		break ;
	}
}

static void pl26_appear_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 36 ) ;
}

static void pl26_appear_1( PLAYER_WORK *w )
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

/* against Cammy: nearer, and moved on by her frames */
static void pl26_appear12_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->scroll_stop = 1 ;
	if( !w->rl_flag ) w->xyz.x.w.h -= 48 ;
	else w->xyz.x.w.h += 48 ;
	pl_char_set( w, 0, 85 ) ;
}

static void pl26_appear12_1( PLAYER_WORK *w )
{
	if( Sys->move_stop ) return ;
	if( w->cg_end_flag < 0 ){
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = 0 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
		w->entrance_flag = 0 ;
		w->scroll_stop = 0 ;
		pl_char_set( w, 0, 0 ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_type ){
			if( w->rl_flag ) w->xyz.x.w.h -= w->cg_type ;
			else w->xyz.x.w.h += w->cg_type ;
			w->cg_type = 0 ;
		}
	}
}

/* against Akuma and Evil Ryu */
static void pl26_appear13_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->scroll_stop = 1 ;
	if( !w->rl_flag ) w->xyz.x.w.h -= 45 ;
	else w->xyz.x.w.h += 45 ;
	pl_char_set( w, 0, 82 ) ;
}

static void pl26_appear13_1( PLAYER_WORK *w )
{
	if( Sys->move_stop ) return ;
	if( w->cg_end_flag < 0 ){
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = 0 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
		w->scroll_stop = 0 ;
		w->entrance_flag = 0 ;
		pl_char_set( w, 0, 0 ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_type ){
			if( w->rl_flag ) w->xyz.x.w.h -= 47 ;
			else w->xyz.x.w.h += 47 ;
			w->cg_type = 0 ;
		}
	}
}

/* against Rugal */
static void pl26_appear25_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	shl26_ef_set( w, 5 ) ;
	pl_char_set( w, 0, 83 ) ;
}

static void pl26_appear25_1( PLAYER_WORK *w )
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
void pl26_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl26_atck_p0,
		pl_atck_wait,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl26_atck_k0,
		pl_atck_wait,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl26_atck_cp0,
		pl_atck_wait,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl26_atck_ck0,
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
static void pl26_atck_p0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_dist < 32 ) no = 0 ;
		else no = 1 ;
		break ;
	case 1 :
		if( w->em_dist < 46 ) no = 2 ;
		else no = 3 ;
		break ;
	case 2 :
		if( w->em_dist < 56 ) no = 4 ;
		else no = 5 ;
		break ;
	}
	pl_atck_set( w, no ) ;
}

/* the kicks, near and far */
static void pl26_atck_k0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_dist < 48 ) no = 6 ;
		else no = 7 ;
		break ;
	case 1 :
		if( w->em_dist < 48 ) no = 8 ;
		else no = 9 ;
		break ;
	case 2 :
		if( w->em_dist < 52 ) no = 10 ;
		else no = 11 ;
		break ;
	}
	pl_atck_set( w, no ) ;
}

static void pl26_atck_cp0( PLAYER_WORK *w )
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

static void pl26_atck_ck0( PLAYER_WORK *w )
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

/* in the air */
void pl26_jatck( PLAYER_WORK *w )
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
void pl26_com_ck( PLAYER_WORK *w )
{
	if( sp10_ck( w ) ) return ;
	if( sp3_ck( w ) ) return ;
	if( sp5_ck( w ) ) return ;
	if( sp6_ck( w ) ) return ;
	if( sp9_ck( w ) ) return ;
	if( sp0_ck( w ) ) return ;
	if( sp8_ck( w ) ) return ;
	if( sp4_ck( w ) ) return ;
	if( sp12_ck( w ) ) return ;
	if( chouhatsu_ck( w ) ) return ;
	if( sp11_ck( w ) ) return ;
	if( pl26_ex_ck( w ) ) return ;
}

int pl26_ex_ck( PLAYER_WORK *w )
{
	if( w->gc_attack_ok == 1 && com_6mpmk( w ) == 1 && pl_ex_ok_ck( w ) == 1 ){
		w->pl_sp_kind = 13 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 1 ;
		pl_ex_set( w ) ;
		return 1 ;
	}
	return 0 ;
}

static int sp10_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[10] ;

	if( com_236236p( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 10 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int sp3_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( com_6321463214k2( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int sp5_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( com_632146p( w, cw ) == 1 && !w->jump_flag && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int sp6_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( com_41236p( w, cw ) == 1 && !w->jump_flag && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* on the ground move 0, in the air move 1 */
static int sp0_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( com_214k( w, cw ) == 1 ){
		if( !w->jump_flag ){
			if( pl_sp_ok_ck( w ) == 1 ){
				pl_sp_set( w ) ;
				w->pl_sp_kind = 0 ;
				w->rl_flag = w->rl_waza ;
				w->atck_flag = 1 ;
				pl_sp_start_k( w, cw ) ;
				return 1 ;
			}
		}
		else if( pl_jsp_ok_ck( w ) == 1 ){
			pl_sp_set( w ) ;
			w->pl_sp_kind = 1 ;
			w->atck_flag = 1 ;
			pl_sp_start_k( w, cw ) ;
			return 1 ;
		}
	}
	return 0 ;
}

static int sp4_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( com_214p( w, cw ) == 1 && !w->jump_flag && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int sp8_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[8] ;

	if( com_41236k( w, cw ) == 1 && !w->jump_flag && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int sp9_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[9] ;

	if( com_623k( w, cw ) == 1 && !w->jump_flag && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 9 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the command again during move 4, once it has caught: move 11 follows */
static int sp11_ck( PLAYER_WORK *w )
{
	PL26_LOCAL *lw = PL26_LW( w ) ;
	COM_WORK *cw = &w->com_w[11] ;

	if( w->routine_0 == PL_FIGHT && w->routine_1 == 0 && w->routine_2 == 7 && w->pl_sp_kind == 4
	 && com_623k( w, cw ) == 1 && w->att_hit_ok == 1 ) lw->follow_flag = 1 ;
	return 0 ;
}

/* the same during move 5: move 12 follows */
static int sp12_ck( PLAYER_WORK *w )
{
	PL26_LOCAL *lw = PL26_LW( w ) ;
	COM_WORK *cw = &w->com_w[12] ;

	if( w->routine_0 == PL_FIGHT && w->routine_1 == 0 && w->routine_2 == 7 && w->pl_sp_kind == 5
	 && com_623p( w, cw ) == 1 && w->att_hit_ok == 1 ) lw->follow_flag = 1 ;
	return 0 ;
}

static int chouhatsu_ck( PLAYER_WORK *w )
{
	if( com_start( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->atck_flag = 0 ;
		w->rl_flag = w->rl_waza ;
		return 1 ;
	}
	return 0 ;
}

/* whether a move can be cancelled into another */
int pl26_cancel_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 2 :
		w->atck_flag = 0 ;
	case 8 :
	case 6 :
	case 0 :
	case 5 :
	case 4 :
	case 9 :
		return 1 ;
	default :
		break ;
	case 1 :
		if( w->jump_flag != 0 ) return 1 ;
		break ;
	case 10 :
	case 3 :
		return pl_gauge_cancel_ck( w ) ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves and super combos					*/
/****************************************************************/
void pl26_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl26_sp0,
		pl26_sp1,
		pl26_chouhatsu,
		pl26_sp3,
		pl26_sp4,
		pl26_sp5,
		pl26_sp6,
		pl26_sp7,
		pl26_sp8,
		pl26_sp9,
		pl26_sp10,
		pl26_sp11,
		pl26_sp12,
		pl26_ex,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Special move 0: the heavy one leaps first			*/
/*==============================================================*/
static void pl26_sp0( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl26_sp0_0,
		pl26_sp0_1,
		pl26_sp0_2,
		pl26_sp0_3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl26_sp0_0( PLAYER_WORK *w )
{
	if( w->atck_level == 2 ) w->routine_3 ++ ;
	else w->routine_3 = 3 ;
	pl_atck_gauge_add( w, 4 ) ;
	w->timer0 = w->atck_level + 1 ;
	pl_char_set( w, 2, w->atck_level ) ;
}

static void pl26_sp0_1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = 0x40000 ;
		w->rate_y = 0x40000 ;
		w->rate_gx = -0x1000 ;
		w->rate_gy = -0x8000 ;
		pl_spd_dir_set( w ) ;
	}
}

static void pl26_sp0_2( PLAYER_WORK *w )
{
	if( w->cg_type == 1 ) pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_floor_set( w ) ;
		if( w->rl_flag ) w->xyz.x.w.h += 18 ;
		else w->xyz.x.w.h -= 18 ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
}

/* its frames played over once for each strength */
static void pl26_sp0_3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 && -- w->timer0 <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 3 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Special move 1: special move 0 in the air			*/
/*==============================================================*/
static void pl26_sp1( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl26_sp1_0,
		pl26_sp1_1,
		pl26_sp1_2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl26_sp1_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 6 ) ;
}

static void pl26_sp1_1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ) w->routine_3 ++ ;
}

static void pl26_sp1_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, w->atck_level + 12 ) ;
	}
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl26_chouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl26_chouhatsu0,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl26_chouhatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
	pl_chouhatsu_set( w ) ;
	pl_char_set( w, 2, 15 ) ;
}

/*==============================================================*/
/*			Super combo 3: a grab, the opponent thrown up and	*/
/*			slammed down										*/
/*==============================================================*/
static void pl26_sp3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl26_sp3_0,
		pl26_sp3_1,
		pl26_sp3_2,
		pl26_sp3_3,
		pl26_sp3_4,
		pl26_sp3_5,
		pl26_sp3_6,
		pl26_sp3_7,
		pl26_sp3_8,
		pl26_sp3_9,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
	if( w->cg_type == 7 ) pl_catch_pos_set( w ) ;
	else pl_catch_move( w ) ;
}

static void pl26_sp3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 16 ) ;
}

static void pl26_sp3_1( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 0, 58 ) ;
	}
	pl_char_move( w ) ;
}

static void pl26_sp3_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type != 2 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

/* the grab (on to step 5), or a leap back if it misses */
static void pl26_sp3_3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		if( pl_catch_ck( w, 39 ) == 1 ){
			pl_catch_em_set( w ) ;
			pl_catch_voice_set( w ) ;
			w->routine_3 = 5 ;
		}
		else {
			w->routine_3 ++ ;
			pl_char_set( w, 2, 19 ) ;
			w->rate_x = -0x60000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0x44000 ;
			w->rate_gy = -0x8000 ;
			w->jump_flag = 1 ;
			pl_spd_dir_set( w ) ;
		}
	}
}

static void pl26_sp3_4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 16 ){
		pl_move( w ) ;
		w->jump_flag = 1 ;
	}
	else {
		if( w->cg_prm ){
			if( w->rl_flag ) w->xyz.x.w.h -= w->cg_prm ;
			else w->xyz.x.w.h += w->cg_prm ;
			w->cg_prm = 0 ;
		}
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
	}
	if( w->cg_end_flag < 0 ){
		w->jump_flag = 0 ;
		pl_nml_set( w ) ;
	}
}

static void pl26_sp3_5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		quake_set( 0 ) ;
		pl_catch_hit_set( w, w->atck_level + 65 ) ;
		ef_slam_set( w, 0, 0 ) ;
	}
	if( w->cg_type == 10 ){
		w->cg_type = 0 ;
#ifndef CVS2_REV2
		quake_set( 0 ) ;
		ef_slam_set( w, 0, 0 ) ;
#endif
		w->routine_3 ++ ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x38000 ;
		w->rate_gy = -0x4000 ;
		pl_spd_dir_set( w ) ;
	}
	if( w->cg_prm ){
		if( w->rl_flag ) w->xyz.x.w.h -= w->cg_prm ;
		else w->xyz.x.w.h += w->cg_prm ;
		w->cg_prm = 0 ;
	}
	if( w->cg_type == 8 ){
		w->cg_type = 0 ;
		pl_floor_set( w ) ;
	}
}

static void pl26_sp3_6( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ) pl_floor_set( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		quake_set( 0 ) ;
		pl_catch_hit_set( w, w->atck_level + 65 ) ;
		ef_slam_set( w, 0, 0 ) ;
	}
	if( w->cg_type == 3 ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->jump_flag = 1 ;
		w->rate_x = -0x20000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x88000 ;
		w->rate_gy = -0x8000 ;
		pl_spd_dir_set( w ) ;
	}
	if( w->cg_type == 8 ){
		w->cg_type = 0 ;
		pl_floor_set( w ) ;
		quake_set( 0 ) ;
		pl_catch_hit_set( w, w->atck_level + 65 ) ;
		ef_slam_set( w, 0, 0 ) ;
	}
}

static void pl26_sp3_7( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		ef_slam_set( w, 0, 0 ) ;
		quake_set( 1 ) ;
		pl_catch_hit_set( w, w->atck_level + 71 ) ;
	}
	if( !w->cg_type ) pl_char_move( w ) ;
}

static void pl26_sp3_8( PLAYER_WORK *w )
{
	if( w->cg_type == 5 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->cg_type = 0 ;
		w->rate_x = 0x30000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0xa0000 ;
		w->rate_gy = -0x8000 ;
		pl_spd_dir_set( w ) ;
		pl_catch_set( w, w->atck_level + 82 ) ;
	}
	pl_char_move( w ) ;
}

/* the opponent let go: down with the effects her frames ask for */
static void pl26_sp3_9( PLAYER_WORK *w )
{
	PL26_LOCAL *lw = PL26_LW( w ) ;

	if( !w->cg_type ) pl_char_move( w ) ;
	if( w->cg_prm ){
		if( w->cg_prm != 99 ){
			shl26_ef_set( w, w->cg_prm ) ;
			lw->ef_no = w->cg_prm ;
		}
		w->cg_prm = 99 ;
	}
	else lw->ef_no = 0 ;
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_char_set( w, 2, 20 ) ;
		lw->ef_no = 0 ;
	}
}

/*==============================================================*/
/*			Special move 4: a dive along the ground, which a	*/
/*			catch and the command again turn into move 11		*/
/*==============================================================*/
static void pl26_sp4( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl26_sp4_0,
		pl26_sp4_1,
		pl26_sp4_2,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl26_sp4_0( PLAYER_WORK *w )
{
	PL26_LOCAL *lw = PL26_LW( w ) ;

	w->routine_3 ++ ;
	lw->move_cnt = 0 ;
	lw->dust_flag = 0 ;
	lw->follow_flag = 0 ;
	pl_atck_gauge_add( w, 4 ) ;
	/* rate_gx and rate_y are cleared with a zero of their own (+0) */
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x80000 ;
		w->rate_gx = +0 ;
		w->rate_y = +0 ;
		w->rate_gy = 0 ;
		lw->move_timer = 20 ;
		break ;
	case 1 :
		w->rate_x = 0x90000 ;
		w->rate_gx = +0 ;
		w->rate_y = +0 ;
		w->rate_gy = 0 ;
		lw->move_timer = 23 ;
		break ;
	case 2 :
		w->rate_x = 0xa0000 ;
		w->rate_gx = +0 ;
		w->rate_y = +0 ;
		w->rate_gy = 0 ;
		lw->move_timer = 26 ;
		break ;
	}
	pl_spd_dir_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 21 ) ;
}

/* the dive, slowed for its last frames, till its time is out or it meets the opponent */
static void pl26_sp4_1( PLAYER_WORK *w )
{
	PL26_LOCAL *lw = PL26_LW( w ) ;

	pl_char_move( w ) ;
	if( w->cg_prm ){
		if( !w->rl_flag ) w->xyz.x.w.h -= w->cg_prm ;
		else w->xyz.x.w.h += w->cg_prm ;
		w->cg_prm = 0 ;
		ef_follow_set( w, 8 ) ;
		ef_dir_set( w, w->rl_flag ) ;
	}
	if( !w->cg_type ){
		pl_move( w ) ;
		if( !lw->dust_flag ){
			ef_follow_set( w, 8 ) ;
			ef_dir_set( w, w->rl_flag ) ;
		}
		lw->dust_flag = 1 ;
		lw->move_cnt ++ ;
		lw->move_timer -- ;
		if( lw->move_timer == 6 ){
			w->rate_x = 0x60000 ;
			w->rate_gx = -0x4000 ;
			w->rate_y = 0 ;
			w->rate_gy = 0 ;
			pl_spd_dir_set( w ) ;
			ef_follow_set( w, 8 ) ;
		}
		if( !lw->move_timer || lw->move_cnt > 5 && w->kabe_flag || lw->move_cnt > 5 && w->push_flag ){
			w->routine_3 ++ ;
			w->jump_flag = 0 ;
			pl_floor_set( w ) ;
			pl_char_set( w, 2, w->atck_level + 24 ) ;
		}
	}
	if( lw->follow_flag && w->att_hit_ok == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 11 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 1 ;
	}
}

static void pl26_sp4_2( PLAYER_WORK *w )
{
	PL26_LOCAL *lw = PL26_LW( w ) ;

	if( w->cg_end_flag < 0 ){
		lw->follow_flag = 0 ;
		pl_nml_set( w ) ;
	}
	else {
		pl_char_move( w ) ;
		if( lw->follow_flag && w->att_hit_ok == 1 ){
			pl_sp_set( w ) ;
			w->pl_sp_kind = 11 ;
			w->rl_flag = w->rl_waza ;
			w->atck_flag = 1 ;
			w->atck_level = 1 ;
		}
	}
}

/*==============================================================*/
/*			Special move 5: a grab and a slide, which the		*/
/*			command again turns into move 12					*/
/*==============================================================*/
static void pl26_sp5( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl26_sp5_0,
		pl26_sp5_1,
		pl_sp_end,
		pl26_sp5_3,
		pl26_sp5_4,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl26_sp5_0( PLAYER_WORK *w )
{
	PL26_LOCAL *lw = PL26_LW( w ) ;

	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	lw->follow_flag = 0 ;
	pl_char_set( w, 2, w->atck_level + 27 ) ;
}

/* the grab (on to step 3), or a miss */
static void pl26_sp5_1( PLAYER_WORK *w )
{
	PL26_LOCAL *lw = PL26_LW( w ) ;
	Sint32 spd ;

	lw->move_timer = 0 ;
	lw->move_cnt = 0 ;
	pl_char_move( w ) ;
	if( w->cg_type ){
		if( pl_catch_ck( w, w->atck_level + 96 ) == 1 ){
			w->routine_3 = 3 ;
			pl_atck_gauge_add( w, 4 ) ;
			pl_catch_em_set( w ) ;
			pl_catch_voice_set( w ) ;
			spd = 0 ;
			switch( w->atck_level ){
			case 0 :
				w->rate_x = 0x70000 ;
				w->rate_gx = 0 ;
				w->rate_y = spd ;
				w->rate_gy = 0 ;
				lw->move_timer = 52 ;
				break ;
			case 1 :
				w->rate_x = 0x78000 ;
				w->rate_gx = 0 ;
				w->rate_y = spd ;
				w->rate_gy = 0 ;
				lw->move_timer = 55 ;
				break ;
			case 2 :
				w->rate_x = 0x80000 ;
				w->rate_gx = 0 ;
				w->rate_y = spd ;
				w->rate_gy = 0 ;
				lw->move_timer = 58 ;
				break ;
			}
			pl_char_set( w, 2, w->atck_level + 30 ) ;
		}
		else w->routine_3 ++ ;
	}
}

/* the slide with the opponent, its dust every 12 frames */
static void pl26_sp5_3( PLAYER_WORK *w )
{
	PL26_LOCAL *lw = PL26_LW( w ) ;

	pl_char_move( w ) ;
	if( w->cg_prm ){
		if( !w->rl_flag ) w->xyz.x.w.h -= w->cg_prm ;
		else w->xyz.x.w.h += w->cg_prm ;
		w->cg_prm = 0 ;
		ef_follow_set( w, 16 ) ;
		ef_dir_set( w, w->rl_flag ) ;
	}
	if( w->cg_type == 2 ){
		pl_move_x_dir( w ) ;
		lw->move_cnt ++ ;
		if( lw->move_cnt == 12 ){
			lw->move_cnt = 0 ;
			ef_follow_set( w, 16 ) ;
			ef_dir_set( w, w->rl_flag ) ;
		}
		if( lw->move_timer != 0 ) lw->move_timer -- ;
		if( !lw->move_timer || w->kabe_flag ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, w->atck_level + 33 ) ;
			w->rate_x = 0x50000 ;
			w->rate_gx = -0x4000 ;
		}
	}
}

static void pl26_sp5_4( PLAYER_WORK *w )
{
	PL26_LOCAL *lw = PL26_LW( w ) ;
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( w->cg_prm ){
		if( !w->rl_flag ) w->xyz.x.w.h -= w->cg_prm ;
		else w->xyz.x.w.h += w->cg_prm ;
		w->cg_prm = 0 ;
	}
	if( w->rate_x < 0 ){
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
	}
	pl_move_x_dir( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		w->att_hit_ok = 1 ;
		pl_catch_set( w, w->atck_level + 96 ) ;
		em->muteki_flag = 1 ;
	}
	if( w->cg_end_flag < 0 ){
		lw->follow_flag = 0 ;
		pl_nml_set( w ) ;
	}
	if( lw->follow_flag && w->att_hit_ok == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 12 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 1 ;
	}
}

/*==============================================================*/
/*			Special move 6: a grab								*/
/*==============================================================*/
static void pl26_sp6( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl26_sp6_0,
		pl26_sp6_1,
		pl_sp_end,
		pl26_sp6_3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl26_sp6_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	pl_char_set( w, 2, 36 ) ;
}

static void pl26_sp6_1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		if( pl_catch_ck( w, w->atck_level + 44 ) == 1 ){
			pl_atck_gauge_add( w, 4 ) ;
			pl_catch_em_set( w ) ;
			pl_catch_voice_set( w ) ;
			w->routine_3 = 3 ;
			pl_char_set( w, 2, 37 ) ;
		}
		else w->routine_3 ++ ;
	}
}

static void pl26_sp6_3( PLAYER_WORK *w )
{
	PL26_LOCAL *lw = PL26_LW( w ) ;

	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		w->cg_prm = 99 ;
#ifdef CVS2_REV2
		vib_req( w->pl_index, 4 ) ;
#endif
		pl_catch_set( w, w->atck_level + 44 ) ;
	}
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		shl26_ef_set( w, 7 ) ;
	}
	if( w->cg_type == 4 ){
		w->cg_type = 0 ;
		shl26_ef_set( w, 2 ) ;
		shl26_ef_set( w, 6 ) ;
	}
	if( w->cg_prm ){
		if( w->cg_prm != 99 ) lw->ef_no = w->cg_prm ;
		w->cg_prm = 99 ;
	}
	else lw->ef_no = 0 ;
}

/*==============================================================*/
/*			Special move 7: a leap that grabs a standing		*/
/*			opponent and slams it down							*/
/*==============================================================*/
static void pl26_sp7( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl26_sp7_0,
		pl26_sp7_1,
		pl26_sp7_2,
		pl26_sp7_3,
		pl26_sp7_4,
		pl26_sp7_5,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl26_sp7_0( PLAYER_WORK *w )
{
	Sint32 spd ;

	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	pl_atck_gauge_add( w, 4 ) ;
	spd = 0 ;
	if( w->atck_level == 0 ){
		w->rate_x = 0x30000 ;
		w->rate_gx = spd ;
		w->rate_y = 0x80000 ;
		w->rate_gy = -0x8000 ;
	}
	else {
		w->rate_x = 0x40000 ;
		w->rate_gx = spd ;
		w->rate_y = 0xa0000 ;
		w->rate_gy = -0x8000 ;
	}
	if( w->rl_flag == 0 ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
	w->jump_flag = 1 ;
	pl_char_set( w, 2, 25 ) ;
}

static void pl26_sp7_1( PLAYER_WORK *w )
{
	if( w->cg_type != 1 ){
		pl_move( w ) ;
		w->jump_flag = 1 ;
	}
	if( w->cg_type == 2 && pl_catch_stand_ck( w, w->atck_level + 107 ) == 1 ){
		pl_catch_em_set( w ) ;
		pl_catch_voice_set( w ) ;
		w->routine_3 = 3 ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x70000 ;
		w->rate_gy = -0x8000 ;
		if( w->rl_flag == 0 ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		pl_char_set( w, 2, 26 ) ;
	}
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 27 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl26_sp7_2( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_char_set( w, 2, 20 ) ;
		pl_nml_set( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl26_sp7_3( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		quake_set( 1 ) ;
		ef_slam_set( w, 0, 0 ) ;
	}
	if( w->cg_type != 1 ) pl_char_move( w ) ;
}

static void pl26_sp7_4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 3 ){
		w->routine_3 ++ ;
		w->rate_x = -0x60000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x44000 ;
		w->rate_gy = -0x8000 ;
		if( w->rl_flag == 0 ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		pl_catch_set( w, w->atck_level + 108 ) ;
		pl_char_set( w, 2, 52 ) ;
	}
}

static void pl26_sp7_5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 16 ) pl_move( w ) ;
	else {
		if( w->cg_prm ){
			if( w->rl_flag ) w->xyz.x.w.h -= w->cg_prm ;
			else w->xyz.x.w.h += w->cg_prm ;
			w->cg_prm = 0 ;
		}
		pl_floor_set( w ) ;
	}
	if( w->cg_type == 3 ) pl_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_char_set( w, 2, 20 ) ;
		pl_nml_set( w ) ;
	}
}

/*==============================================================*/
/*			Special move 8: a grab								*/
/*==============================================================*/
static void pl26_sp8( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl26_sp8_0,
		pl26_sp8_1,
		pl_sp_end,
		pl26_sp8_3,
		pl26_sp8_4,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl26_sp8_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	w->low_atck_flag = 1 ;
	pl_char_set( w, 2, w->atck_level + 38 ) ;
}

static void pl26_sp8_1( PLAYER_WORK *w )
{
	if( w->att_hit_ok == 1 ){
		pl_catch_em_set( w ) ;
		pl_catch_voice_set( w ) ;
		w->routine_3 = 3 ;
		pl_char_set( w, 2, 41 ) ;
	}
	else if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 42 ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_prm ){
			if( w->rl_flag ) w->xyz.x.w.h += w->cg_prm ;
			else w->xyz.x.w.h -= w->cg_prm ;
			w->cg_prm = 0 ;
		}
	}
}

static void pl26_sp8_3( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		pl_catch_set( w, w->atck_level + 49 ) ;
	}
	pl_char_move( w ) ;
}

/* the throw: she turns round as it ends */
static void pl26_sp8_4( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 2 ){
			w->cg_type = 0 ;
			if( w->rl_flag ) w->rl_flag = 0 ;
			else w->rl_flag = 1 ;
		}
	}
}

/*==============================================================*/
/*			Special move 9: a grab								*/
/*==============================================================*/
static void pl26_sp9( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl26_sp9_0,
		pl26_sp9_1,
		pl_sp_end,
		pl26_sp9_3,
		pl26_sp9_4,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl26_sp9_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 43 ) ;
}

static void pl26_sp9_1( PLAYER_WORK *w )
{
	if( w->att_hit_ok == 1 ){
		pl_catch_em_set( w ) ;
		pl_catch_voice_set( w ) ;
		w->routine_3 = 3 ;
		pl_char_set( w, 2, w->atck_level + 46 ) ;
	}
	else {
		if( w->cg_end_flag < 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, w->atck_level + 49 ) ;
		}
		pl_char_move( w ) ;
		if( w->cg_prm ){
			if( w->rl_flag ) w->xyz.x.w.h += w->cg_prm ;
			else w->xyz.x.w.h -= w->cg_prm ;
			w->cg_prm = 0 ;
		}
	}
}

static void pl26_sp9_3( PLAYER_WORK *w )
{
	if( w->cg_type == 3 ){
		w->cg_type = 0 ;
		pl_catch_hit_set( w, w->atck_level + 105 ) ;
		quake_set( 0 ) ;
		ef_slam_set( w, 0, 0 ) ;
	}
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		pl_catch_set( w, 88 ) ;
	}
	pl_char_move( w ) ;
}

/* the throw: she turns round as it ends */
static void pl26_sp9_4( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 2 ){
			w->cg_type = 0 ;
			if( w->rl_flag ) w->rl_flag = 0 ;
			else w->rl_flag = 1 ;
		}
		if( w->cg_prm ){
			if( w->rl_flag ) w->xyz.x.w.h -= w->cg_prm ;
			else w->xyz.x.w.h += w->cg_prm ;
			w->cg_prm = 0 ;
		}
	}
}

/*==============================================================*/
/*			Super combo 10: a leap that grabs on landing, the	*/
/*			opponent carried up and slammed down				*/
/*==============================================================*/
static void pl26_sp10( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl26_sp10_0,
		pl26_sp10_1,
		pl26_sp10_2,
		pl26_sp10_3,
		pl26_sp10_4,
		pl_sp_end,
		pl26_sp10_6,
		pl26_sp10_7,
		pl26_sp10_8,
		pl26_sp10_9,
		pl26_sp10_10,
		pl26_sp10_11,
		pl26_sp10_12,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl26_sp10_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 52 ) ;
}

static void pl26_sp10_1( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 0, 58 ) ;
	}
	pl_char_move( w ) ;
}

static void pl26_sp10_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

static void pl26_sp10_3( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->jump_flag = 1 ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x50000 ;
		w->rate_gx = 0 ;
		break ;
	case 1 :
		w->rate_x = 0x70000 ;
		w->rate_gx = 0 ;
		break ;
	case 2 :
		w->rate_x = 0x90000 ;
		w->rate_gx = 0 ;
		break ;
	}
	pl_spd_dir_set( w ) ;
	w->rate_y = 0x60000 ;
	w->rate_gy = -0x8000 ;
}

/* the landing: the grab (on to step 6), or a miss */
static void pl26_sp10_4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		pl_jump_move( w ) ;
		if( pl_land_ck( w ) == 1 ){
			w->jump_flag = 0 ;
			pl_floor_set( w ) ;
			if( pl_catch_ck( w, w->atck_level + 57 ) == 1 ){
				pl_catch_em_set( w ) ;
				pl_catch_voice_set( w ) ;
				w->routine_3 = 6 ;
				pl_char_set( w, 2, w->atck_level + 54 ) ;
			}
			else {
				w->routine_3 ++ ;
				pl_char_set( w, 2, 53 ) ;
			}
		}
	}
}

static void pl26_sp10_6( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 57 ) ;
	}
	else {
		if( w->cg_type == 2 ){
			w->cg_type = 0 ;
			quake_set( 0 ) ;
			pl_catch_hit_set( w, w->atck_level + 68 ) ;
			ef_slam_set( w, -64, 0 ) ;
		}
		pl_char_move( w ) ;
	}
}

static void pl26_sp10_7( PLAYER_WORK *w )
{
	if( w->cg_type ) pl_catch_set( w, w->atck_level + 74 ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 58 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl26_sp10_8( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = 0x48000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x80000 ;
		w->rate_gy = -0x8000 ;
		pl_spd_dir_set( w ) ;
	}
	else pl_char_move( w ) ;
}

/* the top of the leap: the opponent caught again */
static void pl26_sp10_9( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		pl_catch_em_set( w ) ;
		pl_catch_voice_set( w ) ;
		w->scroll_stop = 0 ;
		w->rate_x = 0x48000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x20000 ;
		w->rate_gy = -0x8000 ;
		pl_spd_dir_set( w ) ;
	}
}

static void pl26_sp10_10( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		w->rate_x = 0x48000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0 ;
		w->rate_gy = -0x8000 ;
		pl_spd_dir_set( w ) ;
	}
}

/* down with the effects her frames ask for */
static void pl26_sp10_11( PLAYER_WORK *w )
{
	PL26_LOCAL *lw = PL26_LW( w ) ;

	pl_char_move( w ) ;
	if( w->cg_prm ){
		if( w->cg_prm != 99 ){
			shl26_ef_set( w, w->cg_prm ) ;
			lw->ef_no = w->cg_prm ;
		}
		w->cg_prm = 99 ;
	}
	else lw->ef_no = 0 ;
	if( w->cg_type != 3 ){
		w->scroll_stop = 0 ;
		pl_jump_move( w ) ;
	}
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, w->atck_level + 61 ) ;
		lw->ef_no = 0 ;
	}
}

static void pl26_sp10_12( PLAYER_WORK *w )
{
	if( w->cg_type == 1 ){
		pl_catch_set( w, w->atck_level + 79 ) ;
		w->cg_type = 0 ;
	}
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		if( w->atck_level >= 1 ){
			shl26_ef_set( w, 1 ) ;
			shl26_ef_set( w, 2 ) ;
		}
		quake_set( 1 ) ;
		ef_blow_set( w, -72, 0 ) ;
		ef_slam_set( w, -72, 0 ) ;
		pl_catch_hit_set( w, w->atck_level + 60 ) ;
	}
	if( w->cg_type == 3 ){
		w->cg_type = 0 ;
		shl26_ef_set( w, 4 ) ;
	}
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Special move 11: move 4's follow-up, a grab			*/
/*==============================================================*/
static void pl26_sp11( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl26_sp11_0,
		pl26_sp11_1,
		pl_sp_end,
		pl26_sp11_3,
		pl26_sp11_4,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl26_sp11_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->jump_flag = 0 ;
	w->att_hit_ok = 0 ;
	pl_floor_set( w ) ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 64 ) ;
}

static void pl26_sp11_1( PLAYER_WORK *w )
{
	if( w->att_hit_ok == 1 ){
		pl_catch_em_set( w ) ;
		pl_catch_voice_set( w ) ;
		w->routine_3 = 3 ;
		pl_char_set( w, 2, w->atck_level + 67 ) ;
	}
	else {
		if( w->cg_end_flag < 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, w->atck_level + 70 ) ;
		}
		pl_char_move( w ) ;
		if( w->cg_prm ){
			if( w->rl_flag ) w->xyz.x.w.h += w->cg_prm ;
			else w->xyz.x.w.h -= w->cg_prm ;
			w->cg_prm = 0 ;
		}
	}
}

static void pl26_sp11_3( PLAYER_WORK *w )
{
	if( w->cg_type == 3 ){
		w->cg_type = 0 ;
		quake_set( 0 ) ;
		ef_slam_set( w, 0, 0 ) ;
		pl_catch_hit_set( w, 86 ) ;
	}
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		pl_catch_set( w, 88 ) ;
	}
	pl_char_move( w ) ;
}

/* the throw: she turns round as it ends */
static void pl26_sp11_4( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 2 ){
			w->cg_type = 0 ;
			if( w->rl_flag ) w->rl_flag = 0 ;
			else w->rl_flag = 1 ;
		}
		if( w->cg_prm ){
			if( w->rl_flag ) w->xyz.x.w.h -= w->cg_prm ;
			else w->xyz.x.w.h += w->cg_prm ;
			w->cg_prm = 0 ;
		}
	}
}

/*==============================================================*/
/*			Special move 12: move 5's follow-up, a leap that	*/
/*			grabs from the air and slams down					*/
/*==============================================================*/
static void pl26_sp12( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl26_sp12_0,
		pl26_sp12_1,
		pl26_sp12_2,
		pl26_sp12_3,
		pl26_sp12_4,
		pl26_sp12_5,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl26_sp12_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	pl_atck_gauge_add( w, 4 ) ;
	w->rate_x = 0x40000 ;
	w->rate_gx = 0 ;
	w->rate_y = 0xa0000 ;
	w->rate_gy = -0x8000 ;
	pl_spd_dir_set( w ) ;
	w->jump_flag = 1 ;
	pl_char_set( w, 2, 73 ) ;
}

static void pl26_sp12_1( PLAYER_WORK *w )
{
	if( w->cg_type != 1 ){
		pl_move( w ) ;
		w->jump_flag = 1 ;
	}
	if( w->cg_type == 2 && pl_jcatch4_ck( w, 87 ) == 1 ){
		pl_catch_em_set( w ) ;
		pl_catch_voice_set( w ) ;
		w->routine_3 = 3 ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x70000 ;
		w->rate_gy = -0x8000 ;
		pl_spd_dir_set( w ) ;
		pl_char_set( w, 2, 74 ) ;
	}
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 75 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl26_sp12_2( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_char_set( w, 2, 20 ) ;
		pl_nml_set( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl26_sp12_3( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		quake_set( 1 ) ;
		ef_slam_set( w, 0, 0 ) ;
	}
	if( w->cg_type != 1 ) pl_char_move( w ) ;
}

static void pl26_sp12_4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 3 ){
		w->routine_3 ++ ;
		w->rate_x = -0x60000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x44000 ;
		w->rate_gy = -0x8000 ;
		pl_spd_dir_set( w ) ;
		pl_catch_set( w, 87 ) ;
		pl_char_set( w, 2, 76 ) ;
	}
}

static void pl26_sp12_5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 16 ) pl_move( w ) ;
	else {
		if( w->cg_prm ){
			if( w->rl_flag ) w->xyz.x.w.h -= w->cg_prm ;
			else w->xyz.x.w.h += w->cg_prm ;
			w->cg_prm = 0 ;
		}
		pl_floor_set( w ) ;
	}
	if( w->cg_type == 3 ) pl_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_char_set( w, 2, 20 ) ;
		pl_nml_set( w ) ;
	}
}

/*==============================================================*/
/*			The EX move: move 4's dive							*/
/*==============================================================*/
static void pl26_ex( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl26_ex0,
		pl26_ex1,
		pl26_ex2,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl26_ex0( PLAYER_WORK *w )
{
	PL26_LOCAL *lw = PL26_LW( w ) ;
	Sint32 spd ;

	w->routine_3 ++ ;
	lw->move_cnt = 0 ;
	lw->dust_flag = 0 ;
	w->rate_x = 0x80000 ;
	spd = 0 ;
	w->rate_gx = 0 ;
	w->rate_y = spd ;
	w->rate_gy = spd ;
	lw->move_timer = 20 ;
	pl_spd_dir_set( w ) ;
	pl_char_set( w, 2, 79 ) ;
}

static void pl26_ex1( PLAYER_WORK *w )
{
	PL26_LOCAL *lw = PL26_LW( w ) ;

	pl_char_move( w ) ;
	if( w->cg_prm ){
		if( !w->rl_flag ) w->xyz.x.w.h -= w->cg_prm ;
		else w->xyz.x.w.h += w->cg_prm ;
		w->cg_prm = 0 ;
		ef_follow_set( w, 8 ) ;
		ef_dir_set( w, w->rl_flag ) ;
	}
	if( !w->cg_type ){
		pl_move( w ) ;
		if( !lw->dust_flag ){
			ef_follow_set( w, 8 ) ;
			ef_dir_set( w, w->rl_flag ) ;
		}
		lw->dust_flag = 1 ;
		lw->move_cnt ++ ;
		lw->move_timer -- ;
		if( lw->move_timer == 6 ){
			w->rate_x = 0x60000 ;
			w->rate_gx = -0x4000 ;
			w->rate_y = 0 ;
			w->rate_gy = 0 ;
			pl_spd_dir_set( w ) ;
			ef_follow_set( w, 8 ) ;
		}
		if( !lw->move_timer || lw->move_cnt > 5 && w->kabe_flag || lw->move_cnt > 5 && w->push_flag ){
			w->routine_3 ++ ;
			pl_floor_set( w ) ;
			pl_char_set( w, 2, 80 ) ;
		}
	}
}

static void pl26_ex2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else pl_char_move( w ) ;
}

/****************************************************************/
/*			The throw: forward, or turned round to throw behind	*/
/****************************************************************/
void pl26_catch( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl26_catch0,
		pl26_catch1,
		pl26_catch2,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl26_catch0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( !w->catch_pk ) pl_char_set( w, 2, 77 ) ;
	else {
		w->rl_flag = ( w->rl_flag + 1 ) & 1 ;
		pl_char_set( w, 2, 78 ) ;
	}
}

static void pl26_catch1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( !w->catch_pk ){
			ef_at_set( w, -50, 82 ) ;
			pl_catch_set( w, 63 ) ;
		}
		else pl_catch_set( w, 64 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl26_catch2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( w->catch_pk != 0 ) ;	/* nothing more for a throw behind */
		pl_nml_set( w ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 2 && w->catch_pk == 1 ){
			w->rl_flag = ( w->rl_flag + 1 ) & 1 ;
			w->cg_type = 0 ;
		}
	}
}
