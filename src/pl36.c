/* Maki (character 36): her win poses, entrances, normal attacks, special moves and super combos, each a run
   of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"

static void pl36_t3_0( PLAYER_WORK *w ) ;
static void pl36_t3_1( PLAYER_WORK *w ) ;
static void pl36_t3_2( PLAYER_WORK *w ) ;
static void pl36_t3_3( PLAYER_WORK *w ) ;
static void pl36_t3_4( PLAYER_WORK *w ) ;
static void pl36_appear_0( PLAYER_WORK *w ) ;
static void pl36_appear_1( PLAYER_WORK *w ) ;
static void pl36_appear_2( PLAYER_WORK *w ) ;
static void pl36_appear23_0( PLAYER_WORK *w ) ;
static void pl36_appear23_1( PLAYER_WORK *w ) ;
static void pl36_appear40_0( PLAYER_WORK *w ) ;
static void pl36_appear40_1( PLAYER_WORK *w ) ;
static void pl36_appear40_2( PLAYER_WORK *w ) ;
static void pl36_appear40_3( PLAYER_WORK *w ) ;
static void pl36_atck_p0( PLAYER_WORK *w ) ;
static void pl36_atck_p1( PLAYER_WORK *w ) ;
static void pl36_atck_p2( PLAYER_WORK *w ) ;
static void pl36_atck_p3( PLAYER_WORK *w ) ;
static void pl36_atck_p4( PLAYER_WORK *w ) ;
static void pl36_atck_p5( PLAYER_WORK *w ) ;
static void pl36_atck_p6( PLAYER_WORK *w ) ;
static void pl36_atck_k0( PLAYER_WORK *w ) ;
static void pl36_atck_k1( PLAYER_WORK *w ) ;
static void pl36_atck_k2( PLAYER_WORK *w ) ;
static void pl36_atck_cp0( PLAYER_WORK *w ) ;
static void pl36_atck_cp1( PLAYER_WORK *w ) ;
static void pl36_atck_ck0( PLAYER_WORK *w ) ;
static void pl36_atck_ck1( PLAYER_WORK *w ) ;
static int ajisai_ck( PLAYER_WORK *w ) ;
static int sa_k_ck( PLAYER_WORK *w ) ;
static int rakuyo_ck( PLAYER_WORK *w ) ;
static int run_ck( PLAYER_WORK *w ) ;
static int genkou_ck( PLAYER_WORK *w ) ;
static int air_catch_ck( PLAYER_WORK *w ) ;
static int back_run_ck( PLAYER_WORK *w ) ;
static int wall_ck( PLAYER_WORK *w ) ;
static int kk_ck( PLAYER_WORK *w ) ;
static int chouhatsu_ck( PLAYER_WORK *w ) ;
int pl36_ex_ck( PLAYER_WORK *w ) ;
static void pl36_genkou( PLAYER_WORK *w ) ;
static void pl36_run( PLAYER_WORK *w ) ;
static void pl36_air_catch( PLAYER_WORK *w ) ;
static void pl36_wall( PLAYER_WORK *w ) ;
static void pl36_kk( PLAYER_WORK *w ) ;
static void pl36_ajisai( PLAYER_WORK *w ) ;
static void pl36_rakuyo( PLAYER_WORK *w ) ;
static void pl36_sa_k( PLAYER_WORK *w ) ;
static void pl36_chouhatsu( PLAYER_WORK *w ) ;
static void pl36_ex( PLAYER_WORK *w ) ;
static void pl36_back_run( PLAYER_WORK *w ) ;
static void pl36_genkou0( PLAYER_WORK *w ) ;
static void pl36_genkou1( PLAYER_WORK *w ) ;
static void pl36_run0( PLAYER_WORK *w ) ;
static void pl36_run1( PLAYER_WORK *w ) ;
static void pl36_run2( PLAYER_WORK *w ) ;
static void pl36_run3( PLAYER_WORK *w ) ;
static void pl36_run4( PLAYER_WORK *w ) ;
static void pl36_run5( PLAYER_WORK *w ) ;
static void pl36_run6( PLAYER_WORK *w ) ;
static void pl36_run7( PLAYER_WORK *w ) ;
static void pl36_run8( PLAYER_WORK *w ) ;
static void pl36_run9( PLAYER_WORK *w ) ;
static void pl36_run10( PLAYER_WORK *w ) ;
static void pl36_run11( PLAYER_WORK *w ) ;
static void pl36_run12( PLAYER_WORK *w ) ;
static void pl36_run14( PLAYER_WORK *w ) ;
static void pl36_run_lk( PLAYER_WORK *w ) ;
static void pl36_run_mk( PLAYER_WORK *w ) ;
static void pl36_run_hk( PLAYER_WORK *w ) ;
static void pl36_air_catch0( PLAYER_WORK *w ) ;
static void pl36_air_catch1( PLAYER_WORK *w ) ;
static void pl36_air_catch2( PLAYER_WORK *w ) ;
static void pl36_air_catch3( PLAYER_WORK *w ) ;
static void pl36_air_catch4( PLAYER_WORK *w ) ;
static void pl36_air_catch5( PLAYER_WORK *w ) ;
static void pl36_air_catch6( PLAYER_WORK *w ) ;
static void pl36_air_catch7( PLAYER_WORK *w ) ;
static void pl36_air_catch8( PLAYER_WORK *w ) ;
static void pl36_fly_r( PLAYER_WORK *w ) ;
static void pl36_fly_l( PLAYER_WORK *w ) ;
static void pl36_fly_set( PLAYER_WORK *w, Sint32 x ) ;
static void pl36_wall0( PLAYER_WORK *w ) ;
static void pl36_wall1( PLAYER_WORK *w ) ;
static void pl36_wall2( PLAYER_WORK *w ) ;
static void pl36_wall3( PLAYER_WORK *w ) ;
static void pl36_wall4( PLAYER_WORK *w ) ;
static void pl36_wall5( PLAYER_WORK *w ) ;
static void pl36_wall6( PLAYER_WORK *w ) ;
static void pl36_wall7( PLAYER_WORK *w ) ;
static void pl36_wall8( PLAYER_WORK *w ) ;
static void pl36_kk0( PLAYER_WORK *w ) ;
static void pl36_kk1( PLAYER_WORK *w ) ;
static void pl36_kk2( PLAYER_WORK *w ) ;
static void pl36_kk3( PLAYER_WORK *w ) ;
static void pl36_ajisai0( PLAYER_WORK *w ) ;
static void pl36_ajisai1( PLAYER_WORK *w ) ;
static void pl36_ajisai2( PLAYER_WORK *w ) ;
static void pl36_ajisai3( PLAYER_WORK *w ) ;
static void pl36_ajisai4( PLAYER_WORK *w ) ;
static void pl36_rakuyo0( PLAYER_WORK *w ) ;
static void pl36_rakuyo1( PLAYER_WORK *w ) ;
static void pl36_rakuyo2( PLAYER_WORK *w ) ;
static void pl36_rakuyo3( PLAYER_WORK *w ) ;
static void pl36_rakuyo4( PLAYER_WORK *w ) ;
static void pl36_rakuyo5( PLAYER_WORK *w ) ;
static void pl36_rakuyo6( PLAYER_WORK *w ) ;
static void pl36_rakuyo7( PLAYER_WORK *w ) ;
static void pl36_rakuyo8( PLAYER_WORK *w ) ;
static void pl36_rakuyo9( PLAYER_WORK *w ) ;
static void pl36_rakuyo10( PLAYER_WORK *w ) ;
static void pl36_rakuyo11( PLAYER_WORK *w ) ;
static void pl36_sa_k0( PLAYER_WORK *w ) ;
static void pl36_sa_k1( PLAYER_WORK *w ) ;
static void pl36_sa_k2( PLAYER_WORK *w ) ;
static void pl36_sa_k3( PLAYER_WORK *w ) ;
static void pl36_sa_k4( PLAYER_WORK *w ) ;
static void pl36_sa_k5( PLAYER_WORK *w ) ;
static void pl36_sa_k6( PLAYER_WORK *w ) ;
static void pl36_chouhatsu0( PLAYER_WORK *w ) ;
static void pl36_chouhatsu1( PLAYER_WORK *w ) ;
static void pl36_ex0( PLAYER_WORK *w ) ;
static void pl36_ex1( PLAYER_WORK *w ) ;
static void pl36_ex2( PLAYER_WORK *w ) ;
static void pl36_ex3( PLAYER_WORK *w ) ;
static void pl36_back_run0( PLAYER_WORK *w ) ;
static void pl36_back_run1( PLAYER_WORK *w ) ;
static void pl36_back_run2( PLAYER_WORK *w ) ;
static void pl36_back_run3( PLAYER_WORK *w ) ;
static void pl36_back_run4( PLAYER_WORK *w ) ;
static void pl36_back_run6( PLAYER_WORK *w ) ;
static void pl36_back_run_lk( PLAYER_WORK *w ) ;
static void pl36_back_run_mk( PLAYER_WORK *w ) ;
static void pl36_back_run_hk( PLAYER_WORK *w ) ;
static void pl36_catch_t0( PLAYER_WORK *w ) ;
static void pl36_catch_t1( PLAYER_WORK *w ) ;
static void pl36_catch_h0( PLAYER_WORK *w ) ;
static void pl36_catch_h1( PLAYER_WORK *w ) ;
static void pl36_catch_h2( PLAYER_WORK *w ) ;
static void pl36_catch_h3( PLAYER_WORK *w ) ;

/****************************************************************/
/*			Her effects											*/
/****************************************************************/
void pl36_ef_set( PLAYER_WORK *w )
{
	shl36_ef_init( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl36_t3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl36_t3_0,
		pl36_t3_1,
		pl36_t3_2,
		pl36_t3_3,
		pl36_t3_4,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl36_t3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl36_t3_1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl36_t3_2( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, w->win_no + 44 ) ;
}

/* her line, one of two by the pose, and how long she holds it */
static void pl36_t3_3( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_move( w ) ;
	switch( w->win_no ){
	case 0 :
	case 2 :
	case 4 :
		switch( random() & 1 ){
		case 0 :
			pl_voice_set( w, 3 ) ;
			break ;
		case 1 :
			pl_voice_set( w, 6 ) ;
			break ;
		}
		w->timer0 = 78 ;
		break ;
	case 1 :
	case 3 :
	case 5 :
		switch( random() & 1 ){
		case 0 :
			pl_voice_set( w, 4 ) ;
			w->timer0 = 78 ;
			break ;
		case 1 :
			pl_voice_set( w, 5 ) ;
			w->timer0 = 60 ;
			break ;
		}
		break ;
	}
}

static void pl36_t3_4( PLAYER_WORK *w )
{
	if( w->timer0 == 0 ){
		pl_act_end( w ) ;
		return ;
	}
	w->timer0 -- ;
	pl_char_move( w ) ;
}

/****************************************************************/
/*			The entrance: against Yamazaki, Todoh, and her own	*/
/****************************************************************/
void pl36_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl36_appear_0,
		pl36_appear_1,
		pl36_appear_2,
	} ;
	static void ( *tbl23[] )( PLAYER_WORK *w ) = {
		pl36_appear23_0,
		pl36_appear23_1,
	} ;
	static void ( *tbl40[] )( PLAYER_WORK *w ) = {
		pl36_appear40_0,
		pl36_appear40_1,
		pl36_appear40_2,
		pl36_appear40_3,
		pl36_appear_2,
	} ;

	PLAYER_WORK *em = w->em_w ;

	if( em->pl_type == PL_TODOH ) tbl40[w->routine_3]( w ) ;
	else if( em->pl_type == PL_YAMAZAKI ) tbl23[w->routine_3]( w ) ;
	else tbl[w->routine_3]( w ) ;
}

static void pl36_appear_0( PLAYER_WORK *w )
{
	if( w->pl_index == Sys->winner ){
		pl_nml_set( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	pl_char_set( w, 0, 36 ) ;
}

static void pl36_appear_1( PLAYER_WORK *w )
{
	if( Sys->move_stop ) return ;
	w->routine_3 ++ ;
	pl_voice_set( w, 2 ) ;
	pl_char_move( w ) ;
}

static void pl36_appear_2( PLAYER_WORK *w )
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

/* against Yamazaki */
static void pl36_appear23_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 82 ) ;
}

static void pl36_appear23_1( PLAYER_WORK *w )
{
	if( Sys->move_stop ) return ;
	else {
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

/* against Todoh: she waits for his entrance */
static void pl36_appear40_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 80 ) ;
}

static void pl36_appear40_1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->routine_3 > 1 && em->timer0 == 0 ){
		w->routine_3 ++ ;
		pl_char_move( w ) ;
	}
}

static void pl36_appear40_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->timer0 = pl_voice_set( w, 1 ) ;
	}
}

static void pl36_appear40_3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer0 == 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 81 ) ;
	}
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl36_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl36_atck_p0,
		pl36_atck_p1,
		pl36_atck_p2,
		pl36_atck_p3,
		pl36_atck_p4,
		pl36_atck_p5,
		pl36_atck_p6,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl36_atck_k0,
		pl36_atck_k1,
		pl36_atck_k2,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl36_atck_cp0,
		pl36_atck_cp1,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl36_atck_ck0,
		pl36_atck_ck1,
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

/* the punches, near and far; the light one chains into more */
static void pl36_atck_p0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->routine_3 = 2 ;
		if( w->em_dist < 32 ) no = 0 ;
		else no = 1 ;
		break ;
	case 1 :
		if( w->em_dist < 46 ) no = 2 ;
		else no = 3 ;
		break ;
	case 2 :
		if( w->em_dist < 58 ) no = 4 ;
		else no = 5 ;
		break ;
	}
	pl_atck_set( w, no ) ;
}

static void pl36_atck_p1( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
}

/* the light punch: a medium punch after it carries on the chain */
static void pl36_atck_p2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		if( w->cg_type < 0 && pl_atck_ck( w ) == 1 ){
			w->routine_3 = 0 ;
			w->chain_flag = 0 ;
			return ;
		}
		if( !w->cpu_flag && w->att_hit_ok && ( w->pl_sw.on & KEY_PUNCH ) == KEY_MP && ( w->pl_sw.now & KEY_LEVER ) == 0 ){
			w->routine_3 ++ ;
			w->att_hit_ok = 0 ;
			w->atck_level = 1 ;
			w->rate_x = 0x100000 ;
			w->rate_gx = 0 ;
			pl_move_x_dir( w ) ;
			pl_char_set( w, 3, 31 ) ;
			return ;
		}
	}
	pl_char_move( w ) ;
}

/* the chain's second blow: a heavy punch after it carries on */
static void pl36_atck_p3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else if( !w->cpu_flag && w->att_hit_ok && ( w->pl_sw.on & KEY_PUNCH ) == KEY_HP && ( w->pl_sw.now & KEY_LEVER ) == 0 ){
		w->routine_3 ++ ;
		w->att_hit_ok = 0 ;
		w->atck_level = 2 ;
		w->rate_x = 0x100000 ;
		w->rate_gx = 0 ;
		pl_move_x_dir( w ) ;
		pl_char_set( w, 3, 32 ) ;
	}
}

/* the chain's third blow: a heavy kick goes on to a kick, down and a heavy punch to a throw */
static void pl36_atck_p4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else if( !w->cpu_flag && w->att_hit_ok ){
		if( ( w->pl_sw.on & KEY_KICK ) == KEY_HK && ( w->pl_sw.now & KEY_LEVER ) == 0 ){
			w->routine_3 = 2 ;
			w->att_hit_ok = 0 ;
			w->atck_pk = 1 ;
			w->rate_x = 0x80000 ;
			w->rate_gx = 0 ;
			if( !w->rl_flag ) w->rate_x = -w->rate_x ;
			pl_move_x( w ) ;
			pl_char_set( w, 3, 33 ) ;
		}
		else if( ( w->pl_sw.on & KEY_PUNCH ) == KEY_HP && ( w->pl_sw.now & KEY_LEVER ) == KEY_DOWN ){
			if( pl_catch2_ck( w, 40 ) == 1 && w->att_hit_ok == 1 ){
				w->routine_3 ++ ;
				pl_catch_em_set( w ) ;
				pl_catch_voice_set( w ) ;
				pl_char_set( w, 2, 1 ) ;
				pl_catch_pos_set( w ) ;
			}
			else {
				w->routine_3 = 6 ;
				pl_char_set( w, 0, 56 ) ;
			}
			w->att_hit_ok = 0 ;
		}
	}
}

static void pl36_atck_p5( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		pl_catch_set( w, 40 ) ;
	}
	else {
		pl_char_move( w ) ;
		pl_catch_move( w ) ;
	}
}

static void pl36_atck_p6( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else pl_char_move( w ) ;
}

/* the kicks, near and far; the far heavy one steps in */
static void pl36_atck_k0( PLAYER_WORK *w )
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
		if( w->em_dist < 42 ) no = 10 ;
		else {
			w->routine_3 = 2 ;
			w->rate_x = 0x80000 ;
			w->rate_gx = 0 ;
			if( !w->rl_flag ) w->rate_x = -w->rate_x ;
			no = 11 ;
		}
		break ;
	}
	pl_atck_set( w, no ) ;
}

static void pl36_atck_k1( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
}

static void pl36_atck_k2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		pl_move_x( w ) ;
	}
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

/* the crouching punches */
static void pl36_atck_cp0( PLAYER_WORK *w )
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

static void pl36_atck_cp1( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
}

/* the crouching kicks */
static void pl36_atck_ck0( PLAYER_WORK *w )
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

static void pl36_atck_ck1( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
}

/****************************************************************/
/*			The attacks in the air: down with the medium punch	*/
/*			is her elbow drop									*/
/****************************************************************/
void pl36_jatck( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	if( !w->dir ){
		if( !w->atck_pk ){
			switch( w->atck_level ){
			case 0 :
				pl_atck_set( w, 18 ) ;
				break ;
			case 1 :
				if( w->atck_sw & KEY_DOWN ) pl_atck_set( w, 30 ) ;
				else pl_atck_set( w, 19 ) ;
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
				if( w->atck_sw & KEY_DOWN ){
					w->rate_x /= 2 ;
					pl_atck_set( w, 30 ) ;
				}
				else pl_atck_set( w, 25 ) ;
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
void pl36_com_ck( PLAYER_WORK *w )
{
	if( rakuyo_ck( w ) ) return ;
	if( ajisai_ck( w ) ) return ;
	if( sa_k_ck( w ) ) return ;
	if( run_ck( w ) ) return ;
	if( genkou_ck( w ) ) return ;
	if( wall_ck( w ) ) return ;
	if( air_catch_ck( w ) ) return ;
	if( back_run_ck( w ) ) return ;
	if( kk_ck( w ) ) return ;
	if( chouhatsu_ck( w ) ) return ;
	if( pl36_ex_ck( w ) ) return ;
}

/* the Ajisai */
static int ajisai_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( com_236236p( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the super combo by kicks */
static int sa_k_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;

	if( com_236236k2( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Rakuyo, on the ground or in the air */
static int rakuyo_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( com_720p( w, cw ) == 1 ){
		if( w->jump_flag == 1 ){
			if( pl_gauge_ck( w ) == 1 && pl_jsa_ok_ck( w ) == 1 ){
				pl_sa_set( w ) ;
				w->pl_sp_kind = 6 ;
			}
			else return 0 ;
		}
		else if( pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
			pl_sa_set( w ) ;
			w->pl_sp_kind = 6 ;
			w->rl_flag = w->rl_waza ;
		}
		else return 0 ;
		w->atck_flag = 1 ;
		pl_sa_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Hayagake: also out of the run back */
static int run_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( com_236k( w, cw ) == 1 ){
		if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 7 && w->routine_3 == 1 && w->pl_sp_kind == 10 ){
			pl_sp_set( w ) ;
			w->pl_sp_kind = 1 ;
			w->atck_flag = 1 ;
			w->dir = 1 ;
		}
		else if( pl_sp_ok_ck( w ) == 1 ){
			pl_sp_set( w ) ;
			w->pl_sp_kind = 1 ;
			w->rl_flag = w->rl_waza ;
			w->atck_flag = 1 ;
			w->dir = 0 ;
		}
		else return 0 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Genkou */
static int genkou_ck( PLAYER_WORK *w )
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

/* the throw in the air */
static int air_catch_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( com_41236p( w, cw ) == 1 && pl_jsp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the run back: also out of the Hayagake, and by a wall in the air the kick off it */
static int back_run_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( com_214k( w, cw ) == 1 ){
		if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 7 && w->routine_3 == 1 && w->pl_sp_kind == 1 ){
			pl_sp_set( w ) ;
			w->pl_sp_kind = 10 ;
			w->atck_flag = 0 ;
			w->dir = 1 ;
			pl_sp_start_k( w, cw ) ;
			return 1 ;
		}
		if( w->kabe_flag && pl_jsp_ok_ck( w ) == 1 ){
			pl_sp_set( w ) ;
			w->pl_sp_kind = 3 ;
			w->atck_flag = 1 ;
			w->atck_pk = 1 ;
			pl_sp_start_k( w, cw ) ;
			return 1 ;
		}
		if( pl_sp_ok_ck( w ) == 1 ){
			pl_sp_set( w ) ;
			w->pl_sp_kind = 10 ;
			w->rl_flag = w->rl_waza ;
			w->atck_flag = 0 ;
			w->dir = 0 ;
			pl_sp_start_k( w, cw ) ;
			return 1 ;
		}
	}
	return 0 ;
}

/* off a wall in the air, by a punch */
static int wall_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[11] ;

	if( com_214p( w, cw ) == 1 && w->kabe_flag && pl_jsp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->atck_flag = 1 ;
		w->atck_pk = 0 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* both kicks: paid for with her vitality */
static int kk_ck( PLAYER_WORK *w )
{
	if( com_kk( w ) == 1 && w->vitality > 0 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		return 1 ;
	}
	return 0 ;
}

/* the taunt */
static int chouhatsu_ck( PLAYER_WORK *w )
{
	if( com_start( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->atck_flag = 0 ;
		w->rl_flag = w->rl_waza ;
		return 1 ;
	}
	return 0 ;
}

int pl36_ex_ck( PLAYER_WORK *w )
{
	if( w->gc_attack_ok == 1 && com_6mpmk( w ) == 1 && pl_ex_ok_ck( w ) == 1 ){
		w->pl_sp_kind = 9 ;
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
int pl36_cancel_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 1 :
		w->dir = 0 ;
	case 8 :
		w->atck_flag = 0 ;
		return 1 ;
	case 0 :
		return 1 ;
	case 4 :
		if( w->vitality > 0 ) return 1 ;
		break ;
	case 3 :
		if( !w->jump_flag ) break ;
		if( w->kabe_flag ){
			w->atck_pk = 1 ;
			return 1 ;
		}
		break ;
	case 11 :
		if( w->jump_flag && w->kabe_flag ){
			w->atck_pk = 0 ;
			return 1 ;
		}
		break ;
	case 2 :
		if( w->jump_flag ) return 1 ;
		break ;
	case 6 :
		if( w->jump_flag == 0 ) break ;
		return pl_gauge_cancel_ck( w ) ;
	case 5 :
		return pl_gauge_cancel_ck( w ) ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl36_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl36_genkou,
		pl36_run,
		pl36_air_catch,
		pl36_wall,
		pl36_kk,
		pl36_ajisai,
		pl36_rakuyo,
		pl36_sa_k,
		pl36_chouhatsu,
		pl36_ex,
		pl36_back_run,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Genkou												*/
/*==============================================================*/
static void pl36_genkou( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl36_genkou0,
		pl36_genkou1,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl36_genkou0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x40000 ;
		w->rate_gx = -0x4000 ;
		break ;
	case 1 :
		w->rate_x = 0x60000 ;
		w->rate_gx = -0x6000 ;
		break ;
	case 2 :
		w->rate_x = 0x80000 ;
		w->rate_gx = -0x8000 ;
		break ;
	}
	w->timer0 = 0 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 5 ) ;
}

static void pl36_genkou1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else if( w->cg_type ){
		pl_move_x_dir( w ) ;
		if( w->timer0 == 0 ){
			w->timer0 ++ ;
			ef_dir_set( w, w->rl_flag ) ;
		}
	}
}

/*==============================================================*/
/*			Hayagake: the run, and its kicks					*/
/*==============================================================*/
static void pl36_run( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl36_run0,
		pl36_run1,
		pl36_run2,
		pl36_run3,
		pl36_run4,
		pl36_run5,
		pl36_run6,
		pl36_run7,
		pl36_run8,
		pl36_run9,
		pl36_run10,
		pl36_run11,
		pl36_run12,
		pl_sp_end,
		pl36_run14,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl36_run0( PLAYER_WORK *w )
{
	if( w->dir ){
		w->routine_3 = 14 ;
		w->rate_gx = 0x8000 ;
		if( !w->rl_flag ) w->rate_gx = -w->rate_gx ;
		pl_char_set( w, 2, 62 ) ;
		return ;
	}
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	w->timer0 = 60 ;
	w->rate_x = 0x80000 ;
	w->rate_gx = 0 ;
	if( !w->rl_flag ) w->rate_x = -w->rate_x ;
	pl_char_set( w, 2, 11 ) ;
	pl_se62_set( w ) ;
}

/* running: a kick picks one of three; the computer picks by its distance */
static void pl36_run1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->cpu_flag == 0 ){
		if( w->pl_sw.on & KEY_LK ){
			pl36_run_lk( w ) ;
			return ;
		}
		if( w->pl_sw.on & KEY_MK ){
			pl36_run_mk( w ) ;
			return ;
		}
		if( w->pl_sw.on & KEY_HK ){
			pl36_run_hk( w ) ;
			return ;
		}
	}
	else {
		switch( w->em_r_buff2 & 15 ){
		case 0 :
		case 1 :
			if( w->em_dist < 48 ){
				pl36_run_lk( w ) ;
				return ;
			}
			break ;
		case 2 :
			if( w->em_dist < 112 ){
				pl36_run_mk( w ) ;
				return ;
			}
			break ;
		case 3 :
			if( w->em_dist < 96 ){
				pl36_run_hk( w ) ;
				return ;
			}
			break ;
		case 4 :
		case 5 :
		case 6 :
			if( w->em_dist < 64 ){
				w->pl_sp_kind = 10 ;
				w->atck_flag = 0 ;
				w->dir = 1 ;
				w->routine_3 = 0 ;
				w->em_r_buff2 -= 3 ;
				return ;
			}
			break ;
		}
	}
	if( w->cpu_flag == 0 ){
		if( -- w->timer0 == 0 ) pl36_run_lk( w ) ;
		else {
			pl_move_x( w ) ;
			pl_char_move( w ) ;
		}
	}
	else {
		if( -- w->timer0 == 0 || ( w->rl_flag == em->rl_flag && w->em_dist >= 128 ) ) pl36_run_lk( w ) ;
		else {
			pl_move_x( w ) ;
			pl_char_move( w ) ;
		}
	}
}

static void pl36_run2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		if( w->cg_type ) pl_move_x( w ) ;
		pl_char_move( w ) ;
	}
}

/* the slide: it throws what it meets */
static void pl36_run3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else if( w->att_hit_ok == 1 ){
		w->routine_3 = 5 ;
		pl_char_set( w, 2, 19 ) ;
		pl_catch_em_set( w ) ;
		pl_catch_voice_set( w ) ;
		pl_catch_pos_set( w ) ;
	}
	else {
		if( w->cg_type ) pl_move_x( w ) ;
		pl_char_move( w ) ;
	}
}

/* the hop: it throws what it meets */
static void pl36_run4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 = 13 ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 15 ) ;
	}
	if( w->att_hit_ok == 1 ){
		w->routine_3 = 9 ;
		pl_char_set( w, 2, 16 ) ;
		pl_catch_em_set( w ) ;
		pl_catch_voice_set( w ) ;
		pl_catch_pos_set( w ) ;
	}
}

/* the slide's throw */
static void pl36_run5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm == 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = 0x30000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x60000 ;
		w->rate_gy = -0x6000 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
		pl_catch_move( w ) ;
	}
	else pl_catch_pos_set( w ) ;
}

static void pl36_run6( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_se_set( w ) ;
		pl_char_set( w, 2, 20 ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		ef_slam_set( w, -28, 0 ) ;
		pl_se52_set( w ) ;
		pl_se6_set( em ) ;
	}
	pl_catch_move( w ) ;
}

static void pl36_run7( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		pl_catch_set( w, 42 ) ;
	}
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = 0x30000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x40000 ;
		w->rate_gy = -0x6000 ;
		if( w->rl_flag ) w->rate_x = -w->rate_x ;
	}
	pl_catch_move( w ) ;
}

static void pl36_run8( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 = 13 ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 21 ) ;
		pl_land_se_set( w ) ;
		pl_floor_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
}

/* the hop's throw */
static void pl36_run9( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm == 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = 0x30000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x40000 ;
		w->rate_gy = -0x6000 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
		pl_catch_move( w ) ;
	}
	else pl_catch_pos_set( w ) ;
}

static void pl36_run10( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_se_set( w ) ;
		pl_char_set( w, 2, 17 ) ;
		pl_catch_move( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		ef_slam_set( w, -46, 0 ) ;
		pl_se52_set( w ) ;
		pl_se6_set( em ) ;
		pl_catch_hit_set( w, 41 ) ;
	}
	pl_catch_move( w ) ;
}

static void pl36_run11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		pl_catch_set( w, 83 ) ;
	}
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = 0x30000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x40000 ;
		w->rate_gy = -0x6000 ;
		if( w->rl_flag ) w->rate_x = -w->rate_x ;
	}
	pl_catch_move( w ) ;
}

static void pl36_run12( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 18 ) ;
		pl_land_se_set( w ) ;
		pl_floor_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
}

/* out of the run back: the turn into the run */
static void pl36_run14( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move_x( w ) ;
	if( w->cg_type == 0 ){
		w->routine_3 = 1 ;
		pl_atck_gauge_add( w, 4 ) ;
		w->timer0 = 60 ;
		w->rate_x = 0x80000 ;
		w->rate_gx = 0 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
		pl_se62_set( w ) ;
	}
}

/* the light kick: a stop with a low kick */
static void pl36_run_lk( PLAYER_WORK *w )
{
	w->routine_3 = 2 ;
	w->rate_gx = -0x8000 ;
	if( !w->rl_flag ) w->rate_gx = -w->rate_gx ;
	pl_char_set( w, 2, 12 ) ;
	pl_se75_set( w ) ;
}

/* the medium kick: the slide */
static void pl36_run_mk( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	w->low_atck_flag = 1 ;
	w->rate_x = 0x80000 ;
	w->rate_gx = -0x4000 ;
	if( !w->rl_flag ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
	pl_char_set( w, 2, 13 ) ;
}

/* the heavy kick: the hop */
static void pl36_run_hk( PLAYER_WORK *w )
{
	w->routine_3 = 4 ;
	w->jump_flag = 1 ;
	w->rate_x = 0x40000 ;
	w->rate_gx = -0x1000 ;
	w->rate_y = 0x78000 ;
	w->rate_gy = -0x8000 ;
	if( !w->rl_flag ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
	pl_char_set( w, 2, 14 ) ;
}

/*==============================================================*/
/*			The throw in the air								*/
/*==============================================================*/
static void pl36_air_catch( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl36_air_catch0,
		pl36_air_catch1,
		pl36_air_catch2,
		pl36_air_catch3,
		pl36_air_catch4,
		pl36_air_catch5,
		pl36_air_catch6,
		pl36_air_catch7,
		pl36_air_catch8,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl36_air_catch0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 4 ) ;
}

/* her reach, by the strength, at each try */
static void pl36_air_catch1( PLAYER_WORK *w )
{
	Sint16 dx ;

	pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_nml_set( w ) ;
		return ;
	}
	if( w->cg_type ){
		w->cg_type = 0 ;
		switch( w->atck_level ){
		case 0 :
			dx = 4 ;
			break ;
		case 1 :
			dx = 8 ;
			break ;
		case 2 :
			dx = 12 ;
			break ;
		}
		if( w->rl_flag ) w->xyz.x.w.h += dx ;
		else w->xyz.x.w.h -= dx ;
		if( pl_jcatch_ck( w, w->atck_level + 77 ) == 1 ){
			w->routine_3 ++ ;
			pl_atck_gauge_add( w, 4 ) ;
			pl_char_set( w, 2, 22 ) ;
			pl_catch_em_set( w ) ;
			pl_catch_voice_set( w ) ;
			pl_catch_move( w ) ;
		}
	}
}

/* away to the screen's side behind her */
static void pl36_air_catch2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm == 0 ){
		w->routine_3 ++ ;
		w->scroll_stop = 1 ;
		if( !w->rl_flag ) pl36_fly_l( w ) ;
		else pl36_fly_r( w ) ;
		pl_sound_set( w, 8 ) ;
		pl_se_set( w, 84 ) ;
	}
	pl_catch_move( w ) ;
}

/* off the screen's side */
static void pl36_air_catch3( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->cg_type == 0 ) pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( w->kabe_flag == w->rl_flag + 1 || em->kabe_flag == w->rl_flag + 1 ){
		w->routine_3 ++ ;
		pl_catch_hit_set( w, w->atck_level + 71 ) ;
		ef_wall_set( w, -32, 62 ) ;
		pl_se_set( w, 52 ) ;
		pl_se6_set( em ) ;
	}
	pl_catch_move( w ) ;
}

static void pl36_air_catch4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm == 0 ){
		w->routine_3 ++ ;
		w->rate_x = 0x40000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x40000 ;
		w->rate_gy = -0x8000 ;
		if( w->rl_flag ) w->rate_x = -w->rate_x ;
		pl_se49_set( w ) ;
		pl_sound_set( w, 25 ) ;
	}
	pl_catch_move( w ) ;
}

static void pl36_air_catch5( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->scroll_stop = 0 ;
		pl_floor_set( w ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 23 ) ;
		pl_catch_hit_set( w, w->atck_level + 77 ) ;
		ef_slam_set( w, -24, 0 ) ;
		pl_se52_set( w ) ;
		pl_se6_set( em ) ;
	}
	pl_catch_move( w ) ;
}

static void pl36_air_catch6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = -1 ;
		pl_catch_set( w, 45 ) ;
	}
	if( w->cg_prm == 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = 0x30000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x40000 ;
		w->rate_gy = -0x6000 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
	}
	pl_catch_move( w ) ;
}

static void pl36_air_catch7( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 24 ) ;
		pl_land_se_set( w ) ;
		pl_floor_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
}

static void pl36_air_catch8( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->rl_flag ^= 1 ;
		pl_nml_set( w ) ;
	}
}

/* her leap to the screen's right or left side */
static void pl36_fly_r( PLAYER_WORK *w )
{
	Sint32 x = scr_work.center_x.l + 0x3400000 ;

	pl36_fly_set( w, x ) ;
}

static void pl36_fly_l( PLAYER_WORK *w )
{
	Sint32 x = scr_work.center_x.l + 0x1c00000 ;

	pl36_fly_set( w, x ) ;
}

static void pl36_fly_set( PLAYER_WORK *w, Sint32 x )
{
	x -= w->xyz.x.l + 0x2800000 ;
	w->rate_x = x / 256 * 12 ;
	w->rate_gx = 0 ;
	w->rate_y = 0x30000 ;
	w->rate_gy = -0x2000 ;
}

/*==============================================================*/
/*			Off a wall											*/
/*==============================================================*/
static void pl36_wall( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl36_wall0,
		pl36_wall1,
		pl36_wall2,
		pl36_wall3,
		pl36_wall4,
		pl36_wall5,
		pl36_wall6,
		pl36_wall7,
		pl36_wall8,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

/* away from the wall: a punch, a kick, and the light ones */
static void pl36_wall0( PLAYER_WORK *w )
{
	if( w->kabe_flag != 1 ) w->rl_flag = 0 ;
	else w->rl_flag = 1 ;
	if( w->atck_pk ){
		switch( w->atck_level ){
		case 0 :
			w->routine_3 ++ ;
			pl_char_set( w, 2, 29 ) ;
			break ;
		case 1 :
			w->routine_3 = 4 ;
			pl_atck_gauge_add( w, 4 ) ;
			pl_char_set( w, 2, 25 ) ;
			break ;
		case 2 :
			w->routine_3 = 4 ;
			pl_atck_gauge_add( w, 4 ) ;
			pl_char_set( w, 2, 25 ) ;
			break ;
		}
	}
	else {
		switch( w->atck_level ){
		case 0 :
			w->routine_3 ++ ;
			pl_char_set( w, 2, 29 ) ;
			break ;
		case 1 :
			w->routine_3 = 6 ;
			pl_atck_gauge_add( w, 4 ) ;
			pl_char_set( w, 2, 27 ) ;
			break ;
		case 2 :
			w->routine_3 = 6 ;
			pl_atck_gauge_add( w, 4 ) ;
			pl_char_set( w, 2, 27 ) ;
			break ;
		}
	}
}

/* the light one: a jump off the wall */
static void pl36_wall1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		w->rate_y = 0 ;
		w->rate_gy = -0x6000 ;
	}
	if( !w->atck_pk && w->cg_prm ){
		w->jump_flag = 1 ;
		w->sjump_flag = 0 ;
		pl_hit_jump_set( w ) ;
		w->dir = 1 ;
		w->routine_3 = 1 ;
		w->rate_x = -0x78000 ;
		w->rate_y = w->jump_spd_tbl->way[1].rate_y >> 1 ;
		w->rate_gx = w->jump_spd_tbl->way[1].rate_gx ;
		w->rate_gy = w->jump_spd_tbl->way[1].rate_gy ;
		if( w->rl_flag != 0 ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		pl_char_set( w, 0, 19 ) ;
		pl_se49_set( w ) ;
	}
}

static void pl36_wall2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 30 ) ;
		pl_land_se_set( w ) ;
		pl_floor_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
}

static void pl36_wall3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

/* the kick off the wall */
static void pl36_wall4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		if( w->atck_level == 1 ){
			w->rate_x = 0x20000 ;
			w->rate_gx = 0 ;
			w->rate_y = -0x20000 ;
			w->rate_gy = -0x8000 ;
		}
		else {
			w->rate_x = 0x80000 ;
			w->rate_gx = 0 ;
			w->rate_y = -0x10000 ;
			w->rate_gy = -0x8000 ;
		}
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
	}
}

static void pl36_wall5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 = 3 ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 26 ) ;
		pl_land_se_set( w ) ;
		pl_floor_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
}

/* the punch off the wall: a dive, that throws who it meets on the ground */
static void pl36_wall6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		if( w->atck_level == 1 ){
			w->rate_x = 0x40000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0 ;
			w->rate_gy = -0x6000 ;
		}
		else {
			w->rate_x = 0x80000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0 ;
			w->rate_gy = -0x6000 ;
		}
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
	}
}

static void pl36_wall7( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		w->rate_x = 0x60000 ;
		w->rate_gx = -0x6000 ;
		w->rate_y = 0 ;
		w->rate_gy = -0x6000 ;
		if( !w->rl_flag ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		pl_char_set( w, 2, 28 ) ;
		pl_land_se_set( w ) ;
		pl_floor_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
	else if( w->cg_prm && pl_jcatch3_ck( w, 47 ) == 1 ){
		w->pl_sp_kind = 1 ;
		w->routine_3 = 9 ;
		pl_char_set( w, 2, 16 ) ;
		pl_catch_em_set( w ) ;
		pl_catch_voice_set( w ) ;
		pl_sound_set( w, 38 ) ;
		pl_catch_pos_set( w ) ;
	}
}

static void pl36_wall8( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ) pl_move_x( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

/*==============================================================*/
/*			Both kicks											*/
/*==============================================================*/
static void pl36_kk( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl36_kk0,
		pl36_kk1,
		pl36_kk2,
		pl36_kk3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl36_kk0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer0 = 3 ;
	w->sub_type = 1 ;
	w->att_hit_ok = 0 ;
#ifdef CVS2_REV2
	if( Sys->vital_mode[w->pl_index] != 3 ){
		w->vitality -= 600 ;
		if( w->vitality < 0 ) w->vitality = 0 ;
	}
#else
	w->vitality -= 600 ;
	if( w->vitality < 0 ) w->vitality = 0 ;
#endif
	pl_char_set( w, 2, 8 ) ;
}

static void pl36_kk1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		if( -- w->timer0 == 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, 9 ) ;
		}
		if( w->sub_type == 1 ){
			w->sub_type = 0 ;
			shl36_ef_set( w, 1 ) ;
		}
	}
}

static void pl36_kk2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		w->rate_x = 0x40000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x40000 ;
		w->rate_gy = -0x6000 ;
		w->jump_flag = 1 ;
		if( w->rl_flag ) w->rate_x = -w->rate_x ;
	}
}

static void pl36_kk3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 10 ) ;
		pl_land_se_set( w ) ;
		pl_floor_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
}

/*==============================================================*/
/*			Ajisai												*/
/*==============================================================*/
static void pl36_ajisai( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl36_ajisai0,
		pl36_ajisai1,
		pl36_ajisai2,
		pl36_ajisai3,
		pl36_ajisai4,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl36_ajisai0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 49 ) ;
}

static void pl36_ajisai1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 32, 80 ) ;
	}
	pl_char_move( w ) ;
}

static void pl36_ajisai2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		w->rate_gx = 0 ;
		w->rate_x = 0x100000 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
		pl_sa_atck_set( w ) ;
	}
}

/* the blows, then the rise by the level */
static void pl36_ajisai3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		pl_move_x( w ) ;
	}
	if( w->cg_type != 2 ) return ;
	w->cg_type = 0 ;
	w->routine_3 ++ ;
	w->rate_x = 0 ;
	w->rate_gx = 0 ;
	switch( w->atck_level ){
	case 0 :
		w->rate_y = 0x40000 ;
		w->rate_gy = -0x6000 ;
		break ;
	case 1 :
		w->rate_y = 0x60000 ;
		w->rate_gy = -0x6000 ;
		break ;
	case 2 :
		w->rate_y = 0x80000 ;
		w->rate_gy = -0x6000 ;
		break ;
	}
	w->jump_flag = 1 ;
}

static void pl36_ajisai4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_floor_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 52 ) ;
	}
}

/*==============================================================*/
/*			Rakuyo												*/
/*==============================================================*/
static void pl36_rakuyo( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl36_rakuyo0,
		pl36_rakuyo1,
		pl36_rakuyo2,
		pl36_rakuyo3,
		pl36_rakuyo4,
		pl36_rakuyo5,
		pl36_rakuyo6,
		pl36_rakuyo7,
		pl36_rakuyo8,
		pl36_rakuyo9,
		pl36_rakuyo10,
		pl36_rakuyo11,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl36_rakuyo0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer1 = 1 ;
	w->sub_type = 0 ;
	pl_sa_freeze_set( w ) ;
	if( !w->jump_flag ){
		w->timer2 = 0 ;
		pl_char_set( w, 2, 3 ) ;
	}
	else {
		w->timer2 = 1 ;
		pl_char_set( w, 2, 38 ) ;
	}
}

static void pl36_rakuyo1( PLAYER_WORK *w )
{
	Sint16 x, y ;

	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		if( w->jump_flag == 0 ){
			y = 48 ;
			x = 32 ;
		}
		else {
			pl_spd_clear( w ) ;
			w->rate_gy = -0x6000 ;
			y = 64 ;
			x = 30 ;
		}
		pl_sa_ef_set( w, x, y ) ;
	}
	pl_char_move( w ) ;
}

static void pl36_rakuyo2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

/* the grab, on the ground or in the air, its reach by the strength */
static void pl36_rakuyo3( PLAYER_WORK *w )
{
	Sint16 dx ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 && !w->jump_flag ){
		pl_nml_set( w ) ;
		return ;
	}
	if( w->jump_flag && w->cg_type ){
		pl_jump_move( w ) ;
		if( pl_land_ck( w ) == 1 ){
			w->jump_flag = 0 ;
			pl_land_se_set( w ) ;
			pl_floor_set( w ) ;
			pl_land_ef_set( w, 0, 0 ) ;
			pl_nml_set( w ) ;
			return ;
		}
	}
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		if( w->jump_flag == 0 ){
			if( pl_catch_ck( w, w->atck_level + 74 ) == 1 ){
				w->routine_3 ++ ;
				pl_catch_em_set( w ) ;
				pl_char_set( w, 2, 31 ) ;
				pl_catch_voice_set( w ) ;
				pl_catch_pos_set( w ) ;
			}
		}
		else {
			switch( w->atck_level ){
			case 0 :
				dx = 4 ;
				break ;
			case 1 :
				dx = 8 ;
				break ;
			case 2 :
				dx = 12 ;
				break ;
			}
			if( w->rl_flag ) w->xyz.x.w.h += dx ;
			else w->xyz.x.w.h -= dx ;
			if( pl_jcatch_ck( w, w->atck_level + 48 ) == 1 ){
				w->routine_3 ++ ;
				pl_catch_em_set( w ) ;
				pl_char_set( w, 2, 39 ) ;
				pl_catch_voice_set( w ) ;
				pl_catch_move( w ) ;
			}
		}
	}
}

/* up and away to a side of the screen */
static void pl36_rakuyo4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->scroll_stop = 1 ;
		if( w->timer1 ){
			if( w->rl_flag == 0 ){
				w->dir = 1 ;
				pl36_fly_l( w ) ;
			}
			else {
				w->dir = 2 ;
				pl36_fly_r( w ) ;
			}
			w->rate_y = 0x60000 ;
			w->rate_gy = -0x6000 ;
		}
		else {
			w->rate_x = 0xc0000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0x40000 ;
			w->rate_gy = -0x4000 ;
			w->dir = 2 ;
			if( w->rl_flag == 0 ){
				w->dir = 1 ;
				w->rate_x = -w->rate_x ;
				w->rate_gx = -w->rate_gx ;
			}
			pl_sound_set( w, 35 ) ;
			pl_se_set( w, 84 ) ;
		}
	}
	if( w->cg_prm == 0 ) pl_catch_move( w ) ;
	else pl_catch_pos_set( w ) ;
}

/* against the screen's side */
static void pl36_rakuyo5( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( w->kabe_flag == w->dir || em->kabe_flag == w->dir ){
		w->routine_3 ++ ;
		pl_catch_hit_set( w, w->atck_level + 80 ) ;
		ef_wall_set( w, -32, 62 ) ;
		pl_se_set( w, 52 ) ;
		pl_se6_set( em ) ;
		pl_char_set( w, 2, 32 ) ;
	}
	pl_catch_move( w ) ;
}

/* across to the other side */
static void pl36_rakuyo6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		w->rate_x = 0xc0000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x40000 ;
		w->rate_gy = -0x4000 ;
		w->dir = 2 ;
		if( w->rl_flag ){
			w->dir = 1 ;
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		if( w->atck_level == 2 && w->timer1 == 0 ) pl_sound_set( w, 36 ) ;
		else pl_sound_set( w, 34 ) ;
		pl_se_set( w, 84 ) ;
	}
	pl_catch_move( w ) ;
}

/* against the other side: the level 3 goes back across once more */
static void pl36_rakuyo7( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( w->kabe_flag == w->dir || em->kabe_flag == w->dir ){
		w->rl_flag ^= 1 ;
		ef_wall_set( w, -32, 62 ) ;
		w->rl_flag ^= 1 ;
		pl_catch_hit_set( w, w->atck_level + 80 ) ;
		pl_se_set( w, 52 ) ;
		pl_se6_set( em ) ;
		switch( w->atck_level ){
		case 0 :
			w->routine_3 ++ ;
			pl_char_set( w, 2, 33 ) ;
			break ;
		case 1 :
			w->routine_3 ++ ;
			pl_char_set( w, 2, 36 ) ;
			break ;
		case 2 :
			if( w->timer1 ){
				w->routine_3 = 4 ;
				w->timer1 -- ;
				pl_char_set( w, 2, 37 ) ;
			}
			else {
				w->routine_3 ++ ;
				pl_char_set( w, 2, 36 ) ;
			}
			break ;
		}
	}
	pl_catch_move( w ) ;
}

/* up high */
static void pl36_rakuyo8( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		w->rate_x = 0x60000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0xa0000 ;
		w->rate_gy = 0 ;
		w->timer0 = 24 ;
		if( !w->rl_flag ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		pl_se_set( w, 84 ) ;
	}
	pl_catch_move( w ) ;
}

/* and down */
static void pl36_rakuyo9( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( -- w->timer0 == 0 ){
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		w->rate_y = -0x10000 ;
		w->rate_gy = -0x8000 ;
		w->scroll_stop = 0 ;
		switch( w->atck_level ){
		case 0 :
			pl_sound_set( w, 37 ) ;
			break ;
		case 1 :
			pl_sound_set( w, 37 ) ;
			w->sub_type = 1 ;
			break ;
		case 2 :
			pl_sound_set( w, 39 ) ;
			w->sub_type = 1 ;
			break ;
		}
	}
	if( w->rate_y < 0 && w->sub_type == 1 && w->xyz.y.w.h < 96 ){
		shl36_ef_set( w, 0 ) ;
		w->sub_type = 0 ;
	}
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 34 ) ;
		pl_land_se_set( w ) ;
		pl_floor_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		ef_slam_set( w, -28, 0 ) ;
		pl_se6_set( em ) ;
	}
	pl_catch_move( w ) ;
}

static void pl36_rakuyo10( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		if( w->timer2 == 0 ) pl_catch_set( w, w->atck_level + 74 ) ;
		else pl_catch_set( w, w->atck_level + 48 ) ;
	}
	if( w->cg_prm == 0 ){
		w->routine_3 ++ ;
		w->rate_x = 0x40000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x40000 ;
		w->rate_gy = -0x6000 ;
		if( w->rl_flag ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
	pl_catch_move( w ) ;
}

static void pl36_rakuyo11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 35 ) ;
		pl_land_se_set( w ) ;
		pl_floor_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
}

/*==============================================================*/
/*			The super combo by kicks							*/
/*==============================================================*/
static void pl36_sa_k( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl36_sa_k0,
		pl36_sa_k1,
		pl36_sa_k2,
		pl36_sa_k3,
		pl36_sa_k4,
		pl36_sa_k5,
		pl36_sa_k6,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl36_sa_k0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 40 ) ;
}

static void pl36_sa_k1( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 10, 53 ) ;
	}
	pl_char_move( w ) ;
}

static void pl36_sa_k2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm == 0 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

static void pl36_sa_k3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->timer0 = 60 ;
		w->rate_x = 0x60000 ;
		w->rate_gx = 0 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
		ef_dir_set( w, w->rl_flag ) ;
	}
}

/* the dash: a kick on it goes on to the kicks */
static void pl36_sa_k4( PLAYER_WORK *w )
{
	if( -- w->timer0 == 0 ){
		w->routine_3 = 6 ;
		w->rate_gx = -0x4000 ;
		if( !w->rl_flag ) w->rate_gx = -w->rate_gx ;
		pl_char_set( w, 2, 65 ) ;
	}
	else {
		pl_char_move( w ) ;
		pl_move_x( w ) ;
		if( w->pl_sw.on & KEY_KICK ){
			w->routine_3 ++ ;
			w->timer0 = 24 ;
			w->rate_x = 0x80000 ;
			if( !w->rl_flag ) w->rate_x = -w->rate_x ;
			pl_char_set( w, 2, w->atck_level + 43 ) ;
		}
	}
}

static void pl36_sa_k5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		pl_move_x( w ) ;
		if( -- w->timer0 == 0 ){
			w->routine_3 ++ ;
			w->rate_gx = -0x4000 ;
			if( !w->rl_flag ) w->rate_gx = -w->rate_gx ;
			pl_char_set( w, 2, w->atck_level + 46 ) ;
		}
	}
}

static void pl36_sa_k6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		ef_dir_set( w, w->rl_flag ) ;
	}
	if( w->cg_type ) pl_move_x( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl36_chouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl36_chouhatsu0,
		pl36_chouhatsu1,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl36_chouhatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
	pl_sound_set( w, 17 ) ;
	w->timer0 = 84 ;
	pl_chouhatsu_set( w ) ;
	pl_char_set( w, 2, 0 ) ;
}

static void pl36_chouhatsu1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->timer0 <= 0 ){
		if( w->cg_end_flag < 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, 58 ) ;
		}
	}
	else w->timer0 -- ;
}

/*==============================================================*/
/*			The EX move											*/
/*==============================================================*/
static void pl36_ex( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl36_ex0,
		pl36_ex1,
		pl36_ex2,
		pl36_ex3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl36_ex0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer0 = 3 ;
	w->sub_type = 1 ;
	pl_char_set( w, 2, 55 ) ;
}

static void pl36_ex1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		if( -- w->timer0 == 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, 56 ) ;
		}
		if( w->sub_type == 1 ){
			shl36_ef_set( w, 1 ) ;
			w->sub_type = 0 ;
		}
	}
}

static void pl36_ex2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		w->rate_x = 0x40000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x40000 ;
		w->rate_gy = -0x6000 ;
		w->jump_flag = 1 ;
		if( w->rl_flag ) w->rate_x = -w->rate_x ;
	}
}

static void pl36_ex3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 57 ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
}

/*==============================================================*/
/*			The run back, and its kicks							*/
/*==============================================================*/
static void pl36_back_run( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl36_back_run0,
		pl36_back_run1,
		pl36_back_run2,
		pl36_back_run3,
		pl36_back_run4,
		pl_sp_end,
		pl36_back_run6,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl36_back_run0( PLAYER_WORK *w )
{
	if( w->dir ){
		w->routine_3 = 6 ;
		w->rate_gx = -0x8000 ;
		if( !w->rl_flag ) w->rate_gx = -w->rate_gx ;
	}
	else {
		w->routine_3 ++ ;
		w->timer0 = 60 ;
		w->rate_x = -0x80000 ;
		w->rate_gx = 0 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
	}
	pl_char_set( w, 2, 61 ) ;
}

/* running back: a kick picks one of three */
static void pl36_back_run1( PLAYER_WORK *w )
{
	if( w->cpu_flag == 0 ){
		if( w->pl_sw.on & KEY_LK ){
			pl36_back_run_lk( w ) ;
			return ;
		}
		if( w->pl_sw.on & KEY_MK ){
			pl36_back_run_mk( w ) ;
			return ;
		}
		if( w->pl_sw.on & KEY_HK ){
			pl36_back_run_hk( w ) ;
			return ;
		}
	}
	else {
		switch( w->em_r_buff2 & 15 ){
		case 0 :
			if( w->timer0 < 20 ){
				pl36_back_run_lk( w ) ;
				return ;
			}
			break ;
		case 1 :
			if( w->timer0 < 20 ){
				pl36_back_run_mk( w ) ;
				return ;
			}
			break ;
		case 2 :
			if( w->timer0 < 20 ){
				pl36_back_run_hk( w ) ;
				return ;
			}
			break ;
		}
	}
	if( -- w->timer0 == 0 ) pl36_back_run_lk( w ) ;
	else {
		pl_char_move( w ) ;
		if( !w->cg_type ) pl_move_x( w ) ;
	}
}

static void pl36_back_run2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		if( w->cg_type ) pl_move_x( w ) ;
		pl_char_move( w ) ;
	}
}

/* the medium kick: up and forward */
static void pl36_back_run3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->sjump_flag = 1 ;
		w->jump_flag = 1 ;
		pl_hit_jump_set( w ) ;
		w->dir = 1 ;
		pl_jump_spd_set( w ) ;
	}
	else {
		if( w->cg_type ) pl_move_x( w ) ;
		pl_char_move( w ) ;
	}
}

/* the heavy kick: up and back */
static void pl36_back_run4( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->sjump_flag = 1 ;
		w->jump_flag = 1 ;
		pl_hit_jump_set( w ) ;
		w->dir = -1 ;
		pl_jump_spd_set( w ) ;
	}
	else {
		if( w->cg_type ) pl_move_x( w ) ;
		pl_char_move( w ) ;
	}
}

/* out of the Hayagake: the turn into the run back */
static void pl36_back_run6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move_x( w ) ;
	if( w->cg_type == 0 ){
		w->routine_3 = 1 ;
		w->timer0 = 60 ;
		w->rate_x = -0x80000 ;
		w->rate_gx = 0 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
		pl_se62_set( w ) ;
	}
}

static void pl36_back_run_lk( PLAYER_WORK *w )
{
	w->routine_3 = 2 ;
	w->rate_gx = 0x8000 ;
	if( !w->rl_flag ) w->rate_gx = -w->rate_gx ;
	pl_char_set( w, 2, 60 ) ;
	pl_se75_set( w ) ;
}

static void pl36_back_run_mk( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	w->rate_gx = 0x8000 ;
	if( !w->rl_flag ) w->rate_gx = -w->rate_gx ;
	pl_char_set( w, 2, 63 ) ;
	pl_se75_set( w ) ;
}

static void pl36_back_run_hk( PLAYER_WORK *w )
{
	w->routine_3 = 4 ;
	w->rate_gx = 0x8000 ;
	if( !w->rl_flag ) w->rate_gx = -w->rate_gx ;
	pl_char_set( w, 2, 64 ) ;
	pl_se75_set( w ) ;
}

/****************************************************************/
/*			The throws: a toss, and a hold with knees			*/
/****************************************************************/
void pl36_catch( PLAYER_WORK *w )
{
	static void ( *t_tbl[] )( PLAYER_WORK *w ) = {
		pl36_catch_t0,
		pl36_catch_t1,
		pl_sp_end,
	} ;
	static void ( *h_tbl[] )( PLAYER_WORK *w ) = {
		pl36_catch_h0,
		pl36_catch_h1,
		pl36_catch_h2,
		pl36_catch_h3,
	} ;

	if( !w->catch_pk ) t_tbl[w->routine_3]( w ) ;
	else h_tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl36_catch_t0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 2 ) ;
}

static void pl36_catch_t1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->cg_type ){
		w->routine_3 ++ ;
		pl_catch_set( w, 39 ) ;
		em->muteki_keep_flag = 0 ;
	}
	else pl_char_move( w ) ;
}

static void pl36_catch_h0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer = 180 ;
	w->timer0 = 0 ;
	pl_char_set( w, 2, 53 ) ;
	pl36_catch_h1( w ) ;
}

/* the knees, sped by the buttons, until the hold ends or is broken */
static void pl36_catch_h1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		ef_at_set( w, -56, 68 ) ;
		if( !w->timer0 ){
			w->timer0 ++ ;
			pl_catch_hold_hit_set( w, 69 ) ;
		}
		else pl_catch_hold_hit_set( w, 70 ) ;
		if( em->vitality <= 0 ){
			w->routine_3 ++ ;
			pl36_catch_h2( w ) ;
			return ;
		}
	}
	pl_catch_renda_move( w ) ;
	if( w->timer0 != 0 && pl_catch_escape_ck( w, em ) == 1 ){
		w->routine_3 ++ ;
		pl36_catch_h2( w ) ;
	}
}

static void pl36_catch_h2( PLAYER_WORK *w )
{
	if( w->cg_prm == 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 54 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl36_catch_h3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		pl_catch_set( w, 68 ) ;
		ef_at_set( w, -72, 80 ) ;
	}
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}
