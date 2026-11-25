/* Ryo Sakazaki (character 19): his win poses, entrances, normal attacks, special moves, super combos
   and throw, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl19_def.h"

static void pl19_t3_0( PLAYER_WORK *w ) ;
static void pl19_t3_1( PLAYER_WORK *w ) ;
static void pl19_t3_2( PLAYER_WORK *w ) ;
static void pl19_t3_end( PLAYER_WORK *w ) ;
static void pl19_appear_0( PLAYER_WORK *w ) ;
static void pl19_appear_1( PLAYER_WORK *w ) ;
static void pl19_appear0_0( PLAYER_WORK *w ) ;
static void pl19_appear0_1( PLAYER_WORK *w ) ;
static void pl19_appear0_2( PLAYER_WORK *w ) ;
static void pl19_appear0_3( PLAYER_WORK *w ) ;
static void pl19_appear0_4( PLAYER_WORK *w ) ;
static void pl19_atck_p0( PLAYER_WORK *w ) ;
static void pl19_atck_k0( PLAYER_WORK *w ) ;
static void pl19_atck_cp0( PLAYER_WORK *w ) ;
static void pl19_atck_ck0( PLAYER_WORK *w ) ;
int pl19_ex_ck( PLAYER_WORK *w ) ;
static int haoh_ck( PLAYER_WORK *w ) ;
static int ranbu_ck( PLAYER_WORK *w ) ;
static int tenchi_ck( PLAYER_WORK *w ) ;
static int gekiheki_ck( PLAYER_WORK *w ) ;
static int mouko_ck( PLAYER_WORK *w ) ;
static int kohou_ck( PLAYER_WORK *w ) ;
static int zanretsu_ck( PLAYER_WORK *w ) ;
static int hien_ck( PLAYER_WORK *w ) ;
static int kouou_ck( PLAYER_WORK *w ) ;
static int chouhatsu_ck( PLAYER_WORK *w ) ;
static void pl19_haoh( PLAYER_WORK *w ) ;
static void pl19_haoh0( PLAYER_WORK *w ) ;
static void pl19_haoh1( PLAYER_WORK *w ) ;
static void pl19_haoh2( PLAYER_WORK *w ) ;
static void pl19_haoh3( PLAYER_WORK *w ) ;
static void pl19_kouou( PLAYER_WORK *w ) ;
static void pl19_kouou0( PLAYER_WORK *w ) ;
static void pl19_kouou1( PLAYER_WORK *w ) ;
static void pl19_kouou3( PLAYER_WORK *w ) ;
static void pl19_kouou4( PLAYER_WORK *w ) ;
static void pl19_kouou5( PLAYER_WORK *w ) ;
static void pl19_zanretsu( PLAYER_WORK *w ) ;
static void pl19_zanretsu0( PLAYER_WORK *w ) ;
static void pl19_zanretsu1( PLAYER_WORK *w ) ;
static void pl19_zanretsu3( PLAYER_WORK *w ) ;
static void pl19_zanretsu4( PLAYER_WORK *w ) ;
static void pl19_kohou( PLAYER_WORK *w ) ;
static void pl19_kohou0( PLAYER_WORK *w ) ;
static void pl19_kohou1( PLAYER_WORK *w ) ;
static void pl19_kohou2( PLAYER_WORK *w ) ;
static void pl19_kohou3( PLAYER_WORK *w ) ;
static void pl19_hien( PLAYER_WORK *w ) ;
static void pl19_hien0( PLAYER_WORK *w ) ;
static void pl19_hien1( PLAYER_WORK *w ) ;
static void pl19_hien2( PLAYER_WORK *w ) ;
static void pl19_hien3( PLAYER_WORK *w ) ;
static void pl19_hien4( PLAYER_WORK *w ) ;
static void pl19_hien5( PLAYER_WORK *w ) ;
static void pl19_mouko( PLAYER_WORK *w ) ;
static void pl19_mouko0( PLAYER_WORK *w ) ;
static void pl19_mouko1( PLAYER_WORK *w ) ;
static void pl19_mouko2( PLAYER_WORK *w ) ;
static void pl19_mouko3( PLAYER_WORK *w ) ;
static void pl19_chouhatsu( PLAYER_WORK *w ) ;
static void pl19_chouhatsu0( PLAYER_WORK *w ) ;
static void pl19_chouhatsu1( PLAYER_WORK *w ) ;
static void pl19_ranbu( PLAYER_WORK *w ) ;
static void pl19_ranbu0( PLAYER_WORK *w ) ;
static void pl19_ranbu1( PLAYER_WORK *w ) ;
static void pl19_ranbu2( PLAYER_WORK *w ) ;
static void pl19_ranbu3( PLAYER_WORK *w ) ;
static void pl19_ranbu4( PLAYER_WORK *w ) ;
static void pl19_ranbu5( PLAYER_WORK *w ) ;
static void pl19_ranbu6( PLAYER_WORK *w ) ;
static void pl19_ranbu7( PLAYER_WORK *w ) ;
static void pl19_ranbu8( PLAYER_WORK *w ) ;
static void pl19_ranbu9( PLAYER_WORK *w ) ;
static void pl19_ranbu10( PLAYER_WORK *w ) ;
static void pl19_ranbu11( PLAYER_WORK *w ) ;
static void pl19_ranbu12( PLAYER_WORK *w ) ;
static void pl19_tenchi( PLAYER_WORK *w ) ;
static void pl19_tenchi0( PLAYER_WORK *w ) ;
static void pl19_tenchi1( PLAYER_WORK *w ) ;
static void pl19_tenchi2( PLAYER_WORK *w ) ;
static void pl19_tenchi3( PLAYER_WORK *w ) ;
static void pl19_tenchi4( PLAYER_WORK *w ) ;
static void pl19_gekiheki( PLAYER_WORK *w ) ;
static void pl19_gekiheki0( PLAYER_WORK *w ) ;
static void pl19_gekiheki1( PLAYER_WORK *w ) ;
static void pl19_gekiheki2( PLAYER_WORK *w ) ;
static void pl19_gekiheki3( PLAYER_WORK *w ) ;
static void pl19_gekiheki4( PLAYER_WORK *w ) ;
static void pl19_gekiheki5( PLAYER_WORK *w ) ;
static void pl19_gekiheki6( PLAYER_WORK *w ) ;
static void pl19_unused( PLAYER_WORK *w ) ;
static void pl19_unused0( PLAYER_WORK *w ) ;
static void pl19_unused1( PLAYER_WORK *w ) ;
static void pl19_unused2( PLAYER_WORK *w ) ;
static void pl19_ex( PLAYER_WORK *w ) ;
static void pl19_ex0( PLAYER_WORK *w ) ;
static void pl19_ex1( PLAYER_WORK *w ) ;
static void pl19_ex2( PLAYER_WORK *w ) ;
static void pl19_ex3( PLAYER_WORK *w ) ;
static void pl19_catch0( PLAYER_WORK *w ) ;
static void pl19_catch1( PLAYER_WORK *w ) ;
static void pl19_catch2( PLAYER_WORK *w ) ;

void pl19_ef_set( PLAYER_WORK *w )
{
	shl19_ef_init( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl19_t3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl19_t3_0,
		pl19_t3_1,
		pl19_t3_2,
		pl19_t3_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl19_t3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl19_t3_1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by win_no */
static void pl19_t3_2( PLAYER_WORK *w )
{
	static Uint8 tbl[] = { 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3 } ;

	w->routine_3 ++ ;
	pl_char_set( w, 0, tbl[w->win_no] + 44 ) ;
}

static void pl19_t3_end( PLAYER_WORK *w )
{
	pl_act_end( w ) ;
}

/****************************************************************/
/*			The entrances: against Ryu his own					*/
/****************************************************************/
void pl19_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl19_appear_0,
		pl19_appear_1,
	} ;
	static void ( *tbl0[] )( PLAYER_WORK *w ) = {
		pl19_appear0_0,
		pl19_appear0_1,
		pl19_appear0_2,
		pl19_appear0_3,
		pl19_appear0_4,
	} ;
	PLAYER_WORK *em = w->em_w ;

	if( em->pl_type == PL_RYU ) tbl0[w->routine_3]( w ) ;
	else tbl[w->routine_3]( w ) ;
}

/* against Yuri a pose of his own */
static void pl19_appear_0( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->pl_type == PL_YURI ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 80 ) ;
	}
	else if( w->pl_index == Sys->winner ) pl_nml_set( w ) ;
	else {
		w->routine_3 ++ ;
		pl_char_set( w, 0, 36 ) ;
	}
}

static void pl19_appear_1( PLAYER_WORK *w )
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

/* against Ryu: he waits near the middle, then jumps back to his place */
static void pl19_appear0_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer = 10 ;
	if( w->pl_index == 0 ) w->xyz.x.w.h = -18 ;
	else w->xyz.x.w.h = 18 ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl19_appear0_1( PLAYER_WORK *w )
{
	if( Sys->move_stop == 0 ){
		if( w->timer -- < 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 0, 16 ) ;
		}
		else pl_char_move( w ) ;
	}
}

static void pl19_appear0_2( PLAYER_WORK *w )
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

static void pl19_appear0_3( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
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

static void pl19_appear0_4( PLAYER_WORK *w )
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
void pl19_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl19_atck_p0,
		pl_atck_wait,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl19_atck_k0,
		pl_atck_wait,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl19_atck_cp0,
		pl_atck_wait,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl19_atck_ck0,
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

/* the punches, near or far; forward and the medium punch, its own */
static void pl19_atck_p0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_dist < 32 ) no = 0 ;
		else no = 1 ;
		break ;
	case 1 :
		if( w->atck_sw & KEY_FORWARD ) no = 30 ;
		else if( w->em_dist < 44 ) no = 2 ;
		else no = 3 ;
		break ;
	case 2 :
		if( w->em_dist < 58 ) no = 4 ;
		else no = 5 ;
		break ;
	}
	pl_atck_set( w, no ) ;
}

/* the kicks, near or far */
static void pl19_atck_k0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_dist < 48 ) no = 6 ;
		else no = 7 ;
		break ;
	case 1 :
		if( w->em_dist < 56 ) no = 8 ;
		else no = 9 ;
		break ;
	case 2 :
		if( w->em_dist < 52 ) no = 10 ;
		else no = 11 ;
		break ;
	}
	pl_atck_set( w, no ) ;
}

static void pl19_atck_cp0( PLAYER_WORK *w )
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

static void pl19_atck_ck0( PLAYER_WORK *w )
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
void pl19_jatck( PLAYER_WORK *w )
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
/*			Whether the special move can be cancelled			*/
/****************************************************************/
int pl19_cancel_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 0 :
		if( w->shot_out_cnt != 0 ) break ;
	case 7 :
		return pl_gauge_cancel_ck( w ) ;
		break ;
	case 8 :
		return pl_gauge3_cancel_ck( w ) ;
		break ;
	case 1 :
		if( !w->shot_out_cnt ) return 1 ;
		break ;
	case 6 :
		w->atck_flag = 0 ;
	case 2 :
	case 9 :
	case 4 :
	case 3 :
	case 5 :
		return 1 ;
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The commands										*/
/****************************************************************/
void pl19_com_ck( PLAYER_WORK *w )
{
	if( ranbu_ck( w ) ) return ;
	if( tenchi_ck( w ) ) return ;
	if( haoh_ck( w ) ) return ;
	if( kohou_ck( w ) ) return ;
	if( zanretsu_ck( w ) ) return ;
	if( gekiheki_ck( w ) ) return ;
	if( hien_ck( w ) ) return ;
	if( mouko_ck( w ) ) return ;
	if( kouou_ck( w ) ) return ;
	if( chouhatsu_ck( w ) ) return ;
	if( pl19_ex_ck( w ) ) return ;
}

int pl19_ex_ck( PLAYER_WORK *w )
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

/* Haoh Shoukou Ken */
static int haoh_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( com_641236p( w, cw ) == 1 && !w->shot_out_cnt && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Ryuuko Ranbu */
static int ranbu_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;

	if( com_236321p( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Tenchi Haoh Ken, at level 3 only */
static int tenchi_ck( PLAYER_WORK *w )
{
	if( com_236236p( w, &w->com_w[8] ) == 1 && pl_gauge3_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 2 ;
		pl_sa3_start( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* Gekiheki Haisui Shou */
static int gekiheki_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[9] ;

	if( com_63214p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 9 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Mouko Raijin Setsu */
static int mouko_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( com_421p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Kohou */
static int kohou_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( com_623p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Zanretsu Ken */
static int zanretsu_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( com_646p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Hien Shippuu Kyaku */
static int hien_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( com_tame16k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Ko-Ou Ken, not while shot_out_cnt is set; in the air too, rising or high enough */
static int kouou_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( com_236p( w, cw ) == 1 && !w->shot_out_cnt ){
		if( w->jump_flag ){
			if( w->rate_y < 0 && w->xyz.y.w.h - w->ground_y > 32 || w->rate_y >= 0.0f ){
				if( pl_jsp_ok_ck( w ) == 1 ){
					pl_sp_set( w ) ;
					w->pl_sp_kind = 1 ;
					w->atck_flag = 1 ;
					pl_sp_start_p( w, cw ) ;
					return 1 ;
				}
			}
		}
		else if( pl_sp_ok_ck( w ) == 1 ){
			pl_sp_set( w ) ;
			w->pl_sp_kind = 1 ;
			w->rl_flag = w->rl_waza ;
			w->atck_flag = 1 ;
			pl_sp_start_p( w, cw ) ;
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
/*			The special moves									*/
/****************************************************************/
void pl19_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl19_haoh,
		pl19_kouou,
		pl19_zanretsu,
		pl19_kohou,
		pl19_hien,
		pl19_mouko,
		pl19_chouhatsu,
		pl19_ranbu,
		pl19_tenchi,
		pl19_gekiheki,
		pl19_unused,
		pl19_ex,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/* the computer's are the same */
void pl19_cpu_sp_atck( PLAYER_WORK *w )
{
	pl19_sp_atck( w ) ;
}

/*==============================================================*/
/*			Haoh Shoukou Ken									*/
/*==============================================================*/
static void pl19_haoh( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl19_haoh0,
		pl19_haoh1,
		pl19_haoh2,
		pl19_haoh3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl19_haoh0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL19_LW( w )->unk_3c4 = 0 ;
	PL19_LW( w )->unk_3c6 = 0 ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 0 ) ;
}

static void pl19_haoh1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 0, 68 ) ;
		w->timer0 = 50 ;
	}
}

/* the shot, once the time is up */
static void pl19_haoh2( PLAYER_WORK *w )
{
	w->timer0 -- ;
	if( w->timer0 <= 0 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_shot_set( w ) ;
		pl_char_set( w, 2, w->atck_level + 1 ) ;
		pl_sound_set( w, 30 ) ;
		pl_sound_set( w, 41 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl19_haoh3( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_type = 0 ;
		shl19_shot_set( w, 2 ) ;
	}
	pl_sp_end( w ) ;
}

/*==============================================================*/
/*			Ko-Ou Ken; in the air from step 3					*/
/*==============================================================*/
static void pl19_kouou( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl19_kouou0,
		pl19_kouou1,
		pl_sp_end,
		pl19_kouou3,
		pl19_kouou4,
		pl19_kouou5,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl19_kouou0( PLAYER_WORK *w )
{
	if( w->jump_flag ){
		w->routine_3 = 3 ;
		pl19_kouou3( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	pl_char_set( w, 2, w->atck_level + 4 ) ;
	pl_atck_gauge_add( w, 4 ) ;
}

static void pl19_kouou1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		shl19_shot_set( w, 0 ) ;
	}
}

static void pl19_kouou3( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 7 ) ;
}

/* the shot holds him in the air a moment */
static void pl19_kouou4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->timer0 = 8 ;
		shl19_shot_set( w, 1 ) ;
		w->rate_gx = 0 ;
	}
}

static void pl19_kouou5( PLAYER_WORK *w )
{
	if( w->timer0 ) w->timer0 -- ;
	else {
		pl_jump_move( w ) ;
		if( pl_land_ck( w ) == 1 ){
			w->routine_3 ++ ;
			w->jump_flag = 0 ;
			pl_floor_set( w ) ;
			pl_land_se_set( w ) ;
			pl_land_ef_set( w, 0, 0 ) ;
			pl_char_set( w, 2, 10 ) ;
		}
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Zanretsu Ken: the opponent held for the blows		*/
/*==============================================================*/
static void pl19_zanretsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl19_zanretsu0,
		pl19_zanretsu1,
		pl_sp_end,
		pl19_zanretsu3,
		pl19_zanretsu4,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl19_zanretsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->att_hit_ok = 0 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 11 ) ;
}

/* a hit holds the opponent (step 3); else he stops */
static void pl19_zanretsu1( PLAYER_WORK *w )
{
	if( w->att_hit_ok == 1 ){
		PLAYER_WORK *em = w->em_w ;

		w->routine_3 = 3 ;
		pl_catch_em_set( w ) ;
		em->jump_flag = 0 ;
		em->down_flag = 0 ;
		em->stand_flag = 0 ;
		w->orig_cancel_ng = 1 ;
		pl_char_set( w, 2, w->atck_level + 17 ) ;
	}
	else if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 14 ) ;
	}
	else pl_char_move0( w ) ;
}

static void pl19_zanretsu3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		pl_catch_set( w, 21 ) ;
	}
}

static void pl19_zanretsu4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		if( w->cg_type == 2 ){
			w->routine_3 ++ ;
			w->orig_cancel_ng = 0 ;
		}
		else {
			PLAYER_WORK *em = w->em_w ;

			em->xyz.y.w.h += 3 ;
			w->cg_type = 0 ;
		}
	}
}

/*==============================================================*/
/*			Kohou												*/
/*==============================================================*/
static void pl19_kohou( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl19_kohou0,
		pl19_kohou1,
		pl19_kohou2,
		pl19_kohou3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl19_kohou0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x18000 ;
		w->rate_y = 0x50000 ;
		break ;
	case 1 :
		w->rate_x = 0x20000 ;
		w->rate_y = 0x68000 ;
		break ;
	case 2 :
		w->rate_x = 0x28000 ;
		w->rate_y = 0x80000 ;
		break ;
	}
	w->rate_gx = -0x1000 ;
	w->rate_gy = -0x6000 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 20 ) ;
}

static void pl19_kohou1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_hop_set( w ) ;
		pl_char_set( w, 2, w->atck_level + 23 ) ;
		pl_se_set( w, 58 ) ;
	}
	pl_char_move( w ) ;
}

static void pl19_kohou2( PLAYER_WORK *w )
{
	pl_move_dir( w ) ;
	if( w->rate_y <= 0 ){
		w->routine_3 ++ ;
		w->rate_gx = 0 ;
		pl_char_set( w, 2, w->atck_level + 26 ) ;
	}
	pl_char_move( w ) ;
}

static void pl19_kohou3( PLAYER_WORK *w )
{
	pl_move_dir( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 29 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Hien Shippuu Kyaku									*/
/*==============================================================*/
static void pl19_hien( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl19_hien0,
		pl19_hien1,
		pl19_hien2,
		pl19_hien3,
		pl19_hien4,
		pl19_hien5,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl19_hien0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->att_hit_ok = 0 ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x48000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x1d000 ;
		w->rate_gy = -0x1f00 ;
		break ;
	case 1 :
		w->rate_x = 0x64000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x1e800 ;
		w->rate_gy = -0x1f80 ;
		break ;
	case 2 :
		w->rate_x = 0x80000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x20000 ;
		w->rate_gy = -0x2000 ;
		break ;
	}
	pl_spd_dir_set( w ) ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 30 ) ;
}

static void pl19_hien1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_hop_set( w ) ;
		pl_char_set( w, 2, w->atck_level + 33 ) ;
		pl_se_set( w, 84 ) ;
	}
}

/* a hit halves his speed and goes on to step 4 */
static void pl19_hien2( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( w->att_hit_ok ){
		w->routine_3 = 4 ;
		w->rate_x /= 2 ;
		if( w->att_hit_ok == 1 ) pl_char_set( w, 2, w->atck_level + 36 ) ;
	}
	else {
		if( pl_land_ck( w ) == 1 ){
			w->routine_3 ++ ;
			pl_floor_set( w ) ;
			w->jump_flag = 0 ;
			pl_land_se_set( w ) ;
			pl_land_ef_set( w, 0, 0 ) ;
			pl_char_set( w, 2, w->atck_level + 42 ) ;
		}
		pl_char_move( w ) ;
	}
}

static void pl19_hien3( PLAYER_WORK *w )
{
	pl_move_x( w ) ;
	pl_sp_end( w ) ;
}

static void pl19_hien4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		pl_move( w ) ;
		if( pl_land_ck( w ) == 1 ){
			w->routine_3 ++ ;
			pl_spd_clear( w ) ;
			w->jump_flag = 0 ;
			pl_floor_set( w ) ;
			pl_land_se_set( w ) ;
			pl_land_ef_set( w, 0, 0 ) ;
			pl_char_set( w, 2, 45 ) ;
		}
	}
	else pl_move_x( w ) ;
}

static void pl19_hien5( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->jump_flag = 0 ;
		pl_nml_set( w ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Mouko Raijin Setsu									*/
/*==============================================================*/
static void pl19_mouko( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl19_mouko0,
		pl19_mouko1,
		pl19_mouko2,
		pl19_mouko3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl19_mouko0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->jump_flag = 1 ;
	ef_hop_set( w ) ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x30000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x68000 ;
		w->rate_gy = -0x8000 ;
		break ;
	case 1 :
		w->rate_x = 0x3e000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x6c000 ;
		w->rate_gy = -0x7800 ;
		break ;
	case 2 :
		w->rate_x = 0x4c000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x70000 ;
		w->rate_gy = -0x7000 ;
		break ;
	}
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 46 ) ;
}

static void pl19_mouko1( PLAYER_WORK *w )
{
	if( w->cg_type != 1 ) pl_move_dir( w ) ;
	if( w->rate_y <= 0 ) w->routine_3 ++ ;
	else if( w->cg_type != 2 ) pl_char_move( w ) ;
}

static void pl19_mouko2( PLAYER_WORK *w )
{
	pl_move_dir( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 49 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl19_mouko3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_crouch_set( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl19_chouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl19_chouhatsu0,
		pl19_chouhatsu1,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl19_chouhatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
	pl_chouhatsu_set( w ) ;
	pl_char_set( w, 2, 52 ) ;
}

/* one of his two words */
static void pl19_chouhatsu1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_type = 0 ;
		if( random() & 1 ) pl_sound_set( w, 16 ) ;
		else pl_sound_set( w, 17 ) ;
	}
	pl_sp_end( w ) ;
}

/*==============================================================*/
/*			Ryuuko Ranbu										*/
/*==============================================================*/
static void pl19_ranbu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl19_ranbu0,
		pl19_ranbu1,
		pl19_ranbu2,
		pl19_ranbu3,
		pl19_ranbu4,
		pl19_ranbu5,
		pl19_ranbu6,
		pl19_ranbu7,
		pl19_ranbu8,
		pl19_ranbu9,
		pl19_ranbu10,
		pl19_ranbu11,
		pl19_ranbu12,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl19_ranbu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 53 ) ;
}

static void pl19_ranbu1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -8, 76 ) ;
	}
}

static void pl19_ranbu2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

/* the dash, for a time by strength */
static void pl19_ranbu3( PLAYER_WORK *w )
{
	static Sint16 time_tbl[] = { 26, 48, 60 } ;
	static Sint32 spd_tbl[][2] = { { 0x30000, -0x6000 }, { 0x1d89d, -0x245a }, { 0x15555, -0x12f6 } } ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_char_set( w, 2, w->atck_level + 54 ) ;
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
		w->rate_y = spd_tbl[w->atck_level][0] ;
		w->rate_gy = spd_tbl[w->atck_level][1] ;
		pl_spd_dir_set( w ) ;
		w->timer0 = time_tbl[w->atck_level] ;
		ef_hop_set( w ) ;
		pl_se_set( w, 84 ) ;
	}
}

/* a hit (157 1 or -2) holds the opponent; else at the time's end, or by kabe_flag, he stops */
static void pl19_ranbu4( PLAYER_WORK *w )
{
	if( w->att_hit_ok == 1 || w->att_hit_ok == -2 ){
		PLAYER_WORK *em = w->em_w ;

		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 57 ) ;
		em->jump_flag = 0 ;
		em->down_flag = 0 ;
		em->stand_flag = 0 ;
		pl_floor_set( w ) ;
		if( w->att_hit_ok != -2 ) pl_catch_em_set( w ) ;
		else pl_floor_set( em ) ;
	}
	else {
		w->timer0 -- ;
		if( w->timer0 <= 0 || w->kabe_flag - w->rl_flag == 1 ){
			w->routine_3 = 13 ;
			pl_char_set( w, 2, 92 ) ;
			w->jump_flag = 0 ;
			pl_floor_set( w ) ;
			pl_se_set( w, 54 ) ;
		}
		else {
			pl_move( w ) ;
			if( pl_land_ck( w ) == 1 ){
				w->jump_flag = 0 ;
				pl_floor_set( w ) ;
				pl_char_set( w, 2, 58 ) ;
			}
			pl_char_move( w ) ;
		}
	}
}

static void pl19_ranbu5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( w->att_hit_ok != -2 ) pl_catch_set( w, 50 ) ;
	}
}

static void pl19_ranbu6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->rate_x = 0x18000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x50000 ;
		w->rate_gy = -0x6000 ;
		pl_spd_dir_set( w ) ;
		pl_char_set( w, 2, w->atck_level + 59 ) ;
	}
}

static void pl19_ranbu7( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_hop_set( w ) ;
		pl_se_set( w, 60 ) ;
		pl_char_set( w, 2, w->atck_level + 62 ) ;
		if( w->atck_level == 0 ){
			pl_sound_set( w, 33 ) ;
			pl_sound_set( w, 42 ) ;
		}
	}
	pl_char_move( w ) ;
}

static void pl19_ranbu8( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( w->rate_y <= 0 ){
		w->routine_3 ++ ;
		w->rate_gx = 0 ;
		pl_char_set( w, 2, 26 ) ;
	}
	pl_char_move( w ) ;
}

/* landed: the light one ends here, the others go on to the last blow */
static void pl19_ranbu9( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		if( w->atck_level == 0 ){
			w->routine_3 = 13 ;
			pl_char_set( w, 2, 65 ) ;
		}
		else {
			w->routine_3 ++ ;
			pl_char_set( w, 0, 17 ) ;
		}
	}
	pl_char_move( w ) ;
}

static void pl19_ranbu10( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_hop_set( w ) ;
		pl_se_set( w, 60 ) ;
		pl_se_set( w, 17 ) ;
		w->rate_x = 0x28000 ;
		w->rate_gx = 0 ;
		pl_spd_dir_set( w ) ;
		if( w->atck_level == 1 ){
			w->rate_y = 0x80000 ;
			pl_char_set( w, 2, 68 ) ;
		}
		else {
			w->rate_y = 0xa0000 ;
			pl_char_set( w, 2, 69 ) ;
		}
		pl_sound_set( w, 42 ) ;
	}
}

static void pl19_ranbu11( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( w->rate_y <= 0 ){
		w->routine_3 ++ ;
		w->rate_gx = 0 ;
		if( w->atck_level == 1 ) pl_char_set( w, 2, 26 ) ;
		else pl_char_set( w, 2, 70 ) ;
	}
	pl_char_move( w ) ;
}

static void pl19_ranbu12( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		pl_floor_set( w ) ;
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 65 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Tenchi Haoh Ken										*/
/*==============================================================*/
static void pl19_tenchi( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl19_tenchi0,
		pl19_tenchi1,
		pl19_tenchi2,
		pl19_tenchi3,
		pl19_tenchi4,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl19_tenchi0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_level = 2 ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 71 ) ;
}

static void pl19_tenchi1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 16, 64 ) ;
	}
}

static void pl19_tenchi2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

/* on a hit the blow's end; else he moves 16 and stops */
static void pl19_tenchi3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		if( w->att_hit_ok == 1 ) pl_char_set( w, 2, 74 ) ;
		else {
			w->xyz.x.w.h += w->rl_flag ? 16 : -16 ;
			pl_nml_set( w ) ;
		}
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_type && w->att_hit_ok == 1 ){
			w->cg_type = 0 ;
			pl_se53_set( w ) ;
		}
	}
}

static void pl19_tenchi4( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Gekiheki Haisui Shou								*/
/*==============================================================*/
static void pl19_gekiheki( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl19_gekiheki0,
		pl19_gekiheki1,
		pl19_gekiheki2,
		pl19_gekiheki3,
		pl19_gekiheki4,
		pl19_gekiheki5,
		pl19_gekiheki6,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl19_gekiheki0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 75 ) ;
}

/* a step forward at cg_type; both ends go on to step 6 */
static void pl19_gekiheki1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ) w->xyz.x.l += w->rl_flag ? 0x28000 : -0x28000 ;
	if( w->cg_end_flag < 0 ){
		if( w->att_hit_ok == 1 ){
			w->routine_3 = 6 ;
			pl_char_set( w, 2, w->atck_level + 81 ) ;
		}
		else {
			w->routine_3 = 6 ;
			pl_char_set( w, 2, w->atck_level + 78 ) ;
		}
	}
}

/* steps 2 to 5, a Kohou, which no step here goes on to */
static void pl19_gekiheki2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0x18000 ;
			w->rate_y = 0x50000 ;
			break ;
		case 1 :
			w->rate_x = 0x20000 ;
			w->rate_y = 0x68000 ;
			break ;
		case 2 :
			w->rate_x = 0x28000 ;
			w->rate_y = 0x80000 ;
			break ;
		}
		w->rate_gx = -0x1000 ;
		w->rate_gy = -0x6000 ;
		pl_char_set( w, 2, w->atck_level + 84 ) ;
	}
}

static void pl19_gekiheki3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_hop_set( w ) ;
		pl_char_set( w, 2, w->atck_level + 87 ) ;
		pl_se_set( w, 58 ) ;
	}
	pl_char_move( w ) ;
}

static void pl19_gekiheki4( PLAYER_WORK *w )
{
	pl_move_dir( w ) ;
	if( w->rate_y <= 0 ){
		w->routine_3 ++ ;
		w->rate_gx = 0 ;
		pl_char_set( w, 2, w->atck_level + 26 ) ;
	}
	pl_char_move( w ) ;
}

static void pl19_gekiheki5( PLAYER_WORK *w )
{
	pl_move_dir( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 29 ) ;
	}
	pl_char_move( w ) ;
}

/* the palm's end: on its hit he can jump from it */
static void pl19_gekiheki6( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		pl_char_move( w ) ;
		if( w->cg_prm == 1 ){
			w->cg_prm = 0 ;
			w->att_hit_ok = 0 ;
			w->sjump_flag = 0 ;
			com_clear( &w->sys_com_w[2] ) ;
		}
		if( w->cg_type == 1 && w->att_hit_ok ){
			if( w->sjump_flag == +1 ){	/* -1 a short hop, 0 a jump, +1 a super jump */
				em->tobi_cnt = 0 ;
				w->jump_flag = 1 ;
				pl_hit_jump_set( w ) ;
			}
		}
	}
}

/*==============================================================*/
/*			Move 10, which no command sets						*/
/*==============================================================*/
static void pl19_unused( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl19_unused0,
		pl19_unused1,
		pl19_unused2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl19_unused0( PLAYER_WORK *w )
{
	pl_nml_set( w ) ;
}

static void pl19_unused1( PLAYER_WORK *w )
{
	pl_nml_set( w ) ;
}

static void pl19_unused2( PLAYER_WORK *w )
{
	pl_nml_set( w ) ;
}

/*==============================================================*/
/*			The EX move, a lesser Kohou							*/
/*==============================================================*/
static void pl19_ex( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl19_ex0,
		pl19_ex1,
		pl19_ex2,
		pl19_ex3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl19_ex0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0x20000 ;
	w->rate_y = 0x68000 ;
	w->rate_gx = -0x1000 ;
	w->rate_gy = -0x6000 ;
	pl_char_set( w, 2, 93 ) ;
}

static void pl19_ex1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_hop_set( w ) ;
		pl_char_set( w, 2, 94 ) ;
		pl_se_set( w, 58 ) ;
	}
	pl_char_move( w ) ;
}

static void pl19_ex2( PLAYER_WORK *w )
{
	pl_move_dir( w ) ;
	if( w->rate_y <= 0 ){
		w->routine_3 ++ ;
		w->rate_gx = 0 ;
		pl_char_set( w, 2, 95 ) ;
	}
	pl_char_move( w ) ;
}

static void pl19_ex3( PLAYER_WORK *w )
{
	pl_move_dir( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 96 ) ;
	}
	pl_char_move( w ) ;
}

/****************************************************************/
/*			The throw: forward or back							*/
/****************************************************************/
void pl19_catch( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl19_catch0,
		pl19_catch1,
		pl19_catch2,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl19_catch0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->catch_pk == 0 ) pl_char_set( w, 2, 90 ) ;
	else {
		w->rl_flag = ( w->rl_flag + 1 ) & 1 ;
		w->rl_waza = ( w->rl_waza + 1 ) & 1 ;
		pl_char_set( w, 2, 91 ) ;
	}
}

static void pl19_catch1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( w->catch_pk == 0 ){
			ef_at_set( w, -64, 64 ) ;
			pl_catch_set( w, 39 ) ;
		}
		else pl_catch_set( w, 40 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl19_catch2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( w->catch_pk ) w->rl_flag ^= 1 ;
		pl_nml_set( w ) ;
	}
	else pl_char_move( w ) ;
}
