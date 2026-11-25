/* Zangief (character 04): his entrance, normal attacks, special moves and super combos, each a run of
   steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl04_def.h"

static void pl04_t3_0( PLAYER_WORK *w ) ;
static void pl04_t3_1( PLAYER_WORK *w ) ;
static void pl04_t3_2( PLAYER_WORK *w ) ;
static void pl04_t3_3( PLAYER_WORK *w ) ;
static void pl04_appear_set( PLAYER_WORK *w ) ;
static void pl04_appear_main( PLAYER_WORK *w ) ;
static void pl04_appear_nml( PLAYER_WORK *w ) ;
static void pl04_appear24( PLAYER_WORK *w ) ;
static void pl04_appear24_0( PLAYER_WORK *w ) ;
static void pl04_appear24_1( PLAYER_WORK *w ) ;
static void pl04_appear24_2( PLAYER_WORK *w ) ;
static void pl04_appear24_3( PLAYER_WORK *w ) ;
static void pl04_appear35( PLAYER_WORK *w ) ;
static void pl04_appear35_0( PLAYER_WORK *w ) ;
static void pl04_appear35_1( PLAYER_WORK *w ) ;
static void pl04_appear35_2( PLAYER_WORK *w ) ;
static void pl04_appear35_3( PLAYER_WORK *w ) ;
static void pl04_appear35_4( PLAYER_WORK *w ) ;
static void pl04_atck_p0( PLAYER_WORK *w ) ;
static void pl04_atck_k0( PLAYER_WORK *w ) ;
static void pl04_atck_cp0( PLAYER_WORK *w ) ;
static void pl04_atck_ck0( PLAYER_WORK *w ) ;
int pl04_ex_ck( PLAYER_WORK *w ) ;
static int fab_ck( PLAYER_WORK *w ) ;
static int suplex_ck( PLAYER_WORK *w ) ;
static int screw_ck( PLAYER_WORK *w ) ;
static int banish_ck( PLAYER_WORK *w ) ;
static int lariat_ck( PLAYER_WORK *w ) ;
static int qlariat_ck( PLAYER_WORK *w ) ;
static int russian_ck( PLAYER_WORK *w ) ;
static int chouhatsu_ck( PLAYER_WORK *w ) ;
static void pl04_chouhatsu( PLAYER_WORK *w ) ;
static void pl04_chouhatsu0( PLAYER_WORK *w ) ;
static void pl04_chouhatsu1( PLAYER_WORK *w ) ;
static void pl04_screw( PLAYER_WORK *w ) ;
static void pl04_screw0( PLAYER_WORK *w ) ;
static void pl04_screw1( PLAYER_WORK *w ) ;
static void pl04_screw2( PLAYER_WORK *w ) ;
static void pl04_screw3( PLAYER_WORK *w ) ;
static void pl04_screw4( PLAYER_WORK *w ) ;
static void pl04_screw5( PLAYER_WORK *w ) ;
static void pl04_screw6( PLAYER_WORK *w ) ;
static void pl04_banish( PLAYER_WORK *w ) ;
static void pl04_banish0( PLAYER_WORK *w ) ;
static void pl04_banish1( PLAYER_WORK *w ) ;
static void pl04_banish2( PLAYER_WORK *w ) ;
static void pl04_banish_move( PLAYER_WORK *w ) ;
static void pl04_lariat( PLAYER_WORK *w ) ;
static void pl04_lariat0( PLAYER_WORK *w ) ;
static void pl04_lariat1( PLAYER_WORK *w ) ;
static void pl04_lariat2( PLAYER_WORK *w ) ;
static void pl04_qlariat( PLAYER_WORK *w ) ;
static void pl04_qlariat0( PLAYER_WORK *w ) ;
static void pl04_fab( PLAYER_WORK *w ) ;
static void pl04_fab0( PLAYER_WORK *w ) ;
static void pl04_fab1( PLAYER_WORK *w ) ;
static void pl04_fab2( PLAYER_WORK *w ) ;
static void pl04_fab3( PLAYER_WORK *w ) ;
static void pl04_fab4( PLAYER_WORK *w ) ;
static void pl04_fab5( PLAYER_WORK *w ) ;
static void pl04_fab6( PLAYER_WORK *w ) ;
static void pl04_fab7( PLAYER_WORK *w ) ;
static void pl04_fab8( PLAYER_WORK *w ) ;
static void pl04_fab9( PLAYER_WORK *w ) ;
static void pl04_fab10( PLAYER_WORK *w ) ;
static void pl04_powerbomb( PLAYER_WORK *w ) ;
static void pl04_powerbomb0( PLAYER_WORK *w ) ;
static void pl04_powerbomb1( PLAYER_WORK *w ) ;
static void pl04_powerbomb2( PLAYER_WORK *w ) ;
static void pl04_powerbomb3( PLAYER_WORK *w ) ;
static void pl04_powerbomb4( PLAYER_WORK *w ) ;
static void pl04_powerbomb5( PLAYER_WORK *w ) ;
static void pl04_powerbomb6( PLAYER_WORK *w ) ;
static void pl04_powerbomb7( PLAYER_WORK *w ) ;
static void pl04_powerbomb8( PLAYER_WORK *w ) ;
static void pl04_suplex( PLAYER_WORK *w ) ;
static void pl04_suplex0( PLAYER_WORK *w ) ;
static void pl04_suplex1( PLAYER_WORK *w ) ;
static void pl04_suplex2( PLAYER_WORK *w ) ;
static void pl04_suplex3( PLAYER_WORK *w ) ;
static void pl04_suplex4( PLAYER_WORK *w ) ;
static void pl04_suplex5( PLAYER_WORK *w ) ;
static void pl04_suplex6( PLAYER_WORK *w ) ;
static void pl04_suplex7( PLAYER_WORK *w ) ;
static void pl04_suplex8( PLAYER_WORK *w ) ;
static void pl04_russian( PLAYER_WORK *w ) ;
static void pl04_ex( PLAYER_WORK *w ) ;
static void pl04_russian0( PLAYER_WORK *w ) ;
static void pl04_russian1( PLAYER_WORK *w ) ;
static void pl04_russian2( PLAYER_WORK *w ) ;
static void pl04_russian3( PLAYER_WORK *w ) ;
static void pl04_russian4( PLAYER_WORK *w ) ;
static void pl04_russian5( PLAYER_WORK *w ) ;
static void pl04_russian6( PLAYER_WORK *w ) ;
static void pl04_russian7( PLAYER_WORK *w ) ;
static void pl04_russian8( PLAYER_WORK *w ) ;
static void pl04_russian9( PLAYER_WORK *w ) ;
static void pl04_russian10( PLAYER_WORK *w ) ;
static void pl04_russian11( PLAYER_WORK *w ) ;
static void pl04_russian12( PLAYER_WORK *w ) ;
static void pl04_russian13( PLAYER_WORK *w ) ;
static void pl04_russian14( PLAYER_WORK *w ) ;
static void pl04_russian15( PLAYER_WORK *w ) ;
static void pl04_ex0( PLAYER_WORK *w ) ;
static void pl04_ex1( PLAYER_WORK *w ) ;
static void pl04_ex2( PLAYER_WORK *w ) ;
static void pl04_catch0( PLAYER_WORK *w ) ;
static void pl04_catch1( PLAYER_WORK *w ) ;
static void pl04_catch_n0( PLAYER_WORK *w ) ;
static void pl04_catch_n1( PLAYER_WORK *w ) ;
static void pl04_catch_n1_0( PLAYER_WORK *w ) ;
static void pl04_catch_n1_1( PLAYER_WORK *w ) ;
static void pl04_catch_n1_2( PLAYER_WORK *w ) ;
static void pl04_catch_n1_3( PLAYER_WORK *w ) ;
static void pl04_catch_n2( PLAYER_WORK *w ) ;
static void pl04_catch_n2_0( PLAYER_WORK *w ) ;
static void pl04_catch_n2_1( PLAYER_WORK *w ) ;

/****************************************************************/
void pl04_ef_set( PLAYER_WORK *w )
{
	shl04_ef_init( w ) ;
}

/****************************************************************/
void pl04_t3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl04_t3_0,
		pl04_t3_1,
		pl04_t3_2,
		pl04_t3_3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl04_t3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl04_t3_1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl04_t3_2( PLAYER_WORK *w )
{
	static Uint8 no_tbl[] = { 0, 1, 2, 0, 1, 2 } ;

	w->routine_3 ++ ;
	pl_char_set( w, 0, no_tbl[w->win_no] + 44 ) ;
}

static void pl04_t3_3( PLAYER_WORK *w )
{
	pl_act_end( w ) ;
}

/****************************************************************/
/*			The entrance: his own against characters 24 and 35	*/
/****************************************************************/
void pl04_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl04_appear_set,
		pl04_appear_main,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl04_appear_set( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	PL04_LW( w )->move_step = 0 ;
	w->type = 0 ;
	if( em->pl_type == PL_RAIDEN ) w->type = 1 ;
	else if( em->pl_type == PL_EAGLE ) w->type = 2 ;
	else if( Sys->winner == w->pl_index ){
		pl_nml_set( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	pl04_appear_main( w ) ;
}

static void pl04_appear_main( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl04_appear_nml,
		pl04_appear24,
		pl04_appear35,
	} ;

	tbl[w->type]( w ) ;
}

static void pl04_appear_nml( PLAYER_WORK *w )
{
	if( !PL04_LW( w )->move_step ){
		PL04_LW( w )->move_step ++ ;
		pl_char_set( w, 0, 36 ) ;
	}
	else {
		if( Sys->move_stop ) return ;
		pl_char_move( w ) ;
		if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	}
}

/* against character 24: in with a jump */
static void pl04_appear24( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl04_appear24_0,
		pl04_appear24_1,
		pl04_appear24_2,
		pl04_appear24_3,
	} ;

	tbl[PL04_LW( w )->move_step]( w ) ;
}

static void pl04_appear24_0( PLAYER_WORK *w )
{
	PL04_LW( w )->move_step ++ ;
	w->scroll_stop = 1 ;
	w->timer0 = 156 ;
	w->timer1 = 1 ;
	w->xyz.x.w.h += w->pl_index == 0 ? 37 : -37 ;
	pl_char_set( w, 0, 80 ) ;
}

static void pl04_appear24_1( PLAYER_WORK *w )
{
	if( Sys->move_stop ) return ;
	if( -- w->timer0 <= 0 ){
		PL04_LW( w )->move_step ++ ;
		w->jump_flag = 1 ;
		w->rate_x = -0x20000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x48000 ;
		w->rate_gy = -0x8000 ;
		pl_spd_dir_set( w ) ;
		pl_char_set( w, 0, 33 ) ;
	}
	else {
#ifdef CVS2_REV2
		vib_req( w->pl_index, 3 ) ;
#endif
		pl_char_move( w ) ;
		if( w->cg_type == 1 && w->timer1 == 1 ){
			w->timer1 = 0 ;
			w->cg_type = 1 ;
			pl_voice_set( w, 1 ) ;
		}
	}
}

static void pl04_appear24_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		PL04_LW( w )->move_step ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_se55_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 0, 35 ) ;
		w->xyz = pl_start_pos[w->pl_index] ;
	}
	else pl_char_move( w ) ;
}

static void pl04_appear24_3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->scroll_stop = 0 ;
		pl_nml_set( w ) ;
	}
}

/* against character 35: a run in, with a stamp of the floor */
static void pl04_appear35( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl04_appear35_0,
		pl04_appear35_1,
		pl04_appear35_2,
		pl04_appear35_3,
		pl04_appear35_4,
	} ;

	tbl[PL04_LW( w )->move_step]( w ) ;
}

static void pl04_appear35_0( PLAYER_WORK *w )
{
	PL04_LW( w )->move_step ++ ;
	w->scroll_stop = 1 ;
	w->rate_x = 0x18000 ;
	w->rate_gx = 0 ;
	w->timer0 = 22 ;
	w->timer1 = 0 ;
	pl_spd_dir_set( w ) ;
	pl_char_set( w, 0, 81 ) ;
}

static void pl04_appear35_1( PLAYER_WORK *w )
{
#ifdef CVS2_REV2
	PLAYER_WORK *em = w->em_w ;

#endif
	if( Sys->move_stop ) return ;
	else if( w->timer0 <= 0 ){
		switch( w->timer1 ){
		case 0 :
			w->rate_x = -( w->rate_x * 4 ) ;
			w->timer0 = 5 ;
			w->timer1 ++ ;
			ef_at2_set( w, -67, 88 ) ;
#ifdef CVS2_REV2
			vib_req( em->pl_index, 4 ) ;
#endif
			pl_se_set( w, 42 ) ;
			break ;
		case 1 :
			w->rate_x = w->rate_x / -4 ;
			w->timer0 = 20 ;
			w->timer1 ++ ;
			break ;
		case 2 :
			PL04_LW( w )->move_step ++ ;
			pl_char_set( w, 1, 2 ) ;
			w->rate_x = !w->rl_flag ? 0x30000 : -0x30000 ;
			w->timer0 = 7 ;
			ef_at2_set( w, -67, 88 ) ;
#ifdef CVS2_REV2
			vib_req( em->pl_index, 4 ) ;
#endif
			pl_se_set( w, 42 ) ;
			break ;
		}
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_prm ){
			w->timer0 -- ;
			pl_move_x( w ) ;
		}
		if( w->cg_type & 1 ){
			w->cg_type &= 0xfe ;
			shl04_ef_set( w, 0 ) ;
		}
	}
}

static void pl04_appear35_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->timer0 > 0 ){
		w->timer0 -- ;
		pl_move_x( w ) ;
	}
	if( w->cg_end_flag < 0 ){
		PL04_LW( w )->move_step ++ ;
		w->xyz.x.l = pl_start_pos[w->pl_index].x.l ;
		w->scroll_stop = 0 ;
		pl_char_set( w, 2, 0 ) ;
		pl_sound_set( w, 16 ) ;
		w->timer0 = 49 ;
	}
}

static void pl04_appear35_3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer0 < 0 ){
		PL04_LW( w )->move_step ++ ;
		pl_char_set( w, 2, 1 ) ;
	}
}

static void pl04_appear35_4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl04_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl04_atck_p0,
		pl_atck_wait,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl04_atck_k0,
		pl_atck_wait,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl04_atck_cp0,
		pl_atck_wait,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl04_atck_ck0,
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

static void pl04_atck_p0( PLAYER_WORK *w )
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

static void pl04_atck_k0( PLAYER_WORK *w )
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

static void pl04_atck_cp0( PLAYER_WORK *w )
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

/* the crouching kicks; the medium and heavy with the stick back are others */
static void pl04_atck_ck0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		pl_atck_set( w, 15 ) ;
		break ;
	case 1 :
		if( w->atck_sw & KEY_BACK ) pl_atck_set( w, 34 ) ;
		else pl_atck_set( w, 16 ) ;
		break ;
	case 2 :
		if( w->atck_sw & KEY_BACK ) pl_atck_set( w, 35 ) ;
		else pl_atck_set( w, 17 ) ;
		break ;
	}
}

/****************************************************************/
/*			The jumping attacks: down with the light and		*/
/*			medium kick are others								*/
/****************************************************************/
void pl04_jatck( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	if( w->atck_pk == 1 ){
		if( w->atck_sw & KEY_DOWN ){
			switch( w->atck_level ){
			case 0 :
				pl_atck_set( w, 32 ) ;
				return ;
			case 1 :
				pl_atck_set( w, 33 ) ;
				return ;
			default :
				break ;
			}
		}
	}
	if( w->dir == 0 ){
		if( !w->atck_pk ){
			switch( w->atck_level ){
			case 0 :
				pl_atck_set( w, 18 ) ;
				break ;
			case 1 :
				if( w->atck_sw & KEY_UP ) pl_atck_set( w, 36 ) ;
				else pl_atck_set( w, 19 ) ;
				break ;
			case 2 :
				if( w->atck_sw & KEY_UP ) pl_atck_set( w, 30 ) ;
				else pl_atck_set( w, 20 ) ;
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
				if( w->atck_sw & KEY_DOWN ) pl_atck_set( w, 31 ) ;
				else pl_atck_set( w, 26 ) ;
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
void pl04_com_ck( PLAYER_WORK *w )
{
	if( fab_ck( w ) ) return ;
	if( russian_ck( w ) ) return ;
	if( suplex_ck( w ) ) return ;
	if( screw_ck( w ) ) return ;
	if( banish_ck( w ) ) return ;
	if( lariat_ck( w ) ) return ;
	if( qlariat_ck( w ) ) return ;
	if( chouhatsu_ck( w ) ) return ;
	if( pl04_ex_ck( w ) ) return ;
}

int pl04_ex_ck( PLAYER_WORK *w )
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

/* the Final Atomic Buster */
static int fab_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( com_720p( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Atomic Suplex, which out of reach becomes the Flying Powerbomb */
static int suplex_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;

	if( com_360k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Spinning Pile Driver */
static int screw_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( com_360p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Banishing Flat */
static int banish_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( com_623p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Double Lariat, with two punches */
static int lariat_ck( PLAYER_WORK *w )
{
	if( com_pp( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 0 ;
		return 1 ;
	}
	return 0 ;
}

/* the Quick Double Lariat, with two kicks */
static int qlariat_ck( PLAYER_WORK *w )
{
	if( com_kk( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 0 ;
		return 1 ;
	}
	return 0 ;
}

/* the Aerial Russian Slam */
static int russian_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[8] ;

	if( com_236236k( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_k( w, cw ) ;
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
		w->rl_flag = w->rl_waza ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			Whether the special move can be cancelled			*/
/****************************************************************/
int pl04_cancel_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 1 :
	case 0 :
	case 6 :
	case 7 :
		w->atck_flag = 0 ;
	case 2 :
	case 3 :
	case 4 :
		if( !w->jump_flag ) return 1 ;
		break ;
	case 5 :
	case 8 :
		if( !w->jump_flag ){
			w->atck_flag = 0 ;
			return pl_gauge_cancel_ck( w ) ;
		}
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl04_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl04_chouhatsu,
		pl04_screw,
		pl04_banish,
		pl04_lariat,
		pl04_qlariat,
		pl04_fab,
		pl04_powerbomb,
		pl04_suplex,
		pl04_russian,
		pl04_ex,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/* the taunt */
static void pl04_chouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl04_chouhatsu0,
		pl04_chouhatsu1,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl04_chouhatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->stand_flag = 0 ;
	w->atck_flag = 0 ;
	pl_chouhatsu_set( w ) ;
	pl_char_set( w, 2, 0 ) ;
	pl_sound_set( w, 16 ) ;
	w->timer0 = 49 ;
}

static void pl04_chouhatsu1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer0 < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 1 ) ;
	}
}

/* the Spinning Pile Driver: the grab, the jump up, the slam and the jump away */
static void pl04_screw( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl04_screw0,
		pl04_screw1,
		pl04_screw2,
		pl04_screw3,
		pl04_screw4,
		pl04_screw5,
		pl04_screw6,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl04_screw0( PLAYER_WORK *w )
{
	int no ;

	w->atck_flag = 0 ;
	pl_char_set( w, 2, w->atck_level + 2 ) ;
	no = w->atck_level + 74 ;
	if( w->catch_ng_timer ) no += 3 ;
	if( pl_catch_ck( w, no ) == 1 ){
		pl_atck_gauge_add( w, 4 ) ;
		pl_catch_em_set( w ) ;
		pl_catch_voice_set( w ) ;
		pl_sound_set( w, 8 ) ;
		w->routine_3 ++ ;
		pl_char_set( w, 2, 5 ) ;
		pl_catch_move( w ) ;
	}
	else w->routine_3 = 6 ;
}

static void pl04_screw1( PLAYER_WORK *w )
{
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->cg_type = 0 ;
		pl_sound_set( w, 27 ) ;
		pl_jump_se_set( w ) ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0x11000 ;
			w->rate_gx = 0x2000 ;
			w->rate_y = 0x98000 ;
			w->rate_gy = -0x8000 ;
			break ;
		case 1 :
			w->rate_x = 0x12800 ;
			w->rate_gx = 0x1800 ;
			w->rate_y = 0xa0000 ;
			w->rate_gy = -0x6000 ;
			break ;
		case 2 :
			w->rate_x = 0x14000 ;
			w->rate_gx = 0x1000 ;
			w->rate_y = 0xa8000 ;
			w->rate_gy = -0x4000 ;
			break ;
		}
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		pl_catch_move( w ) ;
	}
	else {
		pl_char_move( w ) ;
		pl_catch_move( w ) ;
	}
}

static void pl04_screw2( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		w->rate_gx = 0 ;
		switch( w->atck_level ){
		case 0 :
			w->rate_gy = -0x9000 ;
			break ;
		case 1 :
			w->rate_gy = -0xa800 ;
			break ;
		case 2 :
			w->rate_gy = -0xc000 ;
			break ;
		}
	}
	pl_char_move( w ) ;
	pl_catch_move( w ) ;
}

static void pl04_screw3( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_char_set( w, 2, 6 ) ;
		pl_catch_move( w ) ;
		pl_catch_hit_set( w, w->atck_level + 74 ) ;
		pl_se_set( w, 53 ) ;
		pl_se_set( w, 5 ) ;
		ef_slam_set( w, -32, 0 ) ;
	}
	else {
		pl_char_move( w ) ;
		pl_catch_move( w ) ;
	}
}

static void pl04_screw4( PLAYER_WORK *w )
{
	if( w->cg_type == 0 ) pl_char_move( w ) ;
	else if( w->cg_type == 15 ){
		w->cg_type = 0 ;
		pl_char_move( w ) ;
	}
	else {
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->jump_flag = 1 ;
		pl_catch_set( w, 57 ) ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = -0x38000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0x60000 ;
			w->rate_gy = -0x8000 ;
			break ;
		case 1 :
			w->rate_x = -0x40000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0x70000 ;
			w->rate_gy = -0x8400 ;
			break ;
		case 2 :
			w->rate_x = -0x48000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0x80000 ;
			w->rate_gy = -0x8800 ;
			break ;
		}
		pl_spd_dir_set( w ) ;
	}
	pl_catch_move( w ) ;
}

static void pl04_screw5( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_char_set( w, 2, 7 ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_catch_move( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl04_screw6( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	pl_char_move( w ) ;
}

/* the Banishing Flat */
static void pl04_banish( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl04_banish0,
		pl04_banish1,
		pl04_banish2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl04_banish0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 8 ) ;
}

static void pl04_banish1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->routine_3 ++ ;
		shl04_banish_set( w, 0, 0 ) ;
	}
	pl04_banish_move( w ) ;
}

static void pl04_banish2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 4 ) w->routine_3 ++ ;
	pl04_banish_move( w ) ;
}

/* the step forward by the animation's mark and the strength */
static void pl04_banish_move( PLAYER_WORK *w )
{
	static Sint16 dx_tbl[] = {
		0, -1, -3, -22, -8,
		0, -3, -5, -24, -16,
		0, -7, -9, -28, -24,
	} ;
	Sint16 dx = dx_tbl[w->atck_level * 5 + w->cg_type] ;

	if( w->rl_flag ) dx = -dx ;
	w->xyz.x.w.h += dx ;
	w->cg_type = 0 ;
}

/* the Double Lariat */
static void pl04_lariat( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl04_lariat0,
		pl04_lariat1,
		pl04_lariat2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl04_lariat0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->low_atck_flag = 1 ;
	pl_atck_gauge_add( w, 4 ) ;
	w->rate_x = -0x18000 ;
	pl_char_set( w, 2, 11 ) ;
}

/* the spin starts: the computer picks its way at random */
static void pl04_lariat1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		shl04_ef_set( w, 0 ) ;
		if( w->cpu_flag != 0 ) w->timer0 = random() & 1 ;
	}
	else pl_char_move( w ) ;
}

/* the spin, moved by the stick (or the computer's pick) */
static void pl04_lariat2( PLAYER_WORK *w )
{
	Sint32 dx = 0 ;

	if( !w->cg_type ){
		if( !w->cpu_flag ){
			if( w->pad_sw.now & KEY_LEFT ) dx = w->rate_x ;
			if( w->pad_sw.now & KEY_RIGHT ) dx = -w->rate_x ;
		}
		else if( w->timer0 ) dx = w->rate_x ;
		else dx = -w->rate_x ;
		w->xyz.x.l += dx ;
		pl_char_move( w ) ;
	}
	else w->routine_3 ++ ;
}

/* the Quick Double Lariat */
static void pl04_qlariat( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl04_qlariat0,
		pl04_lariat1,
		pl04_lariat2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl04_qlariat0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->low_atck_flag = 1 ;
	pl_atck_gauge_add( w, 4 ) ;
	w->rate_x = -0x10000 ;
	pl_char_set( w, 2, 12 ) ;
}

/* the Final Atomic Buster: the grab, then slams, more at the higher levels */
static void pl04_fab( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl04_fab0,
		pl04_fab1,
		pl04_fab2,
		pl04_fab3,
		pl04_fab4,
		pl04_fab5,
		pl04_fab6,
		pl04_fab7,
		pl04_fab8,
		pl04_fab9,
		pl04_fab10,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl04_fab0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	pl_spd_clear( w ) ;
	pl_char_set( w, 2, 13 ) ;
	pl_sa_freeze_set( w ) ;
	PL04_LW( w )->fall_se_flag = 0 ;
}

static void pl04_fab1( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -19, 90 ) ;
		if( !w->atck_level ) pl_sound_set( w, 30 ) ;
		else pl_sound_set( w, 29 ) ;
	}
	pl_char_move( w ) ;
}

static void pl04_fab2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ){
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
		if( pl_catch_ck( w, 68 ) == 1 ){
			pl_catch_em_set( w ) ;
			w->routine_3 ++ ;
			pl_char_set( w, 2, 14 ) ;
			pl_catch_voice_set( w ) ;
		}
		else {
			pl_char_set( w, 2, 21 ) ;
			w->routine_3 = 11 ;
		}
	}
}

/* the jumps' speeds and the slams' throws, by the level */
static Sint32 fab_spd_tbl[] = {
	0x98000, -0x8000,
	0xac000, -0x6000,
	0xac000, -0x6000,
} ;
static Uint8 fab_hit_tbl[3][4] = {
	{ 99, 0, 0, 104 },
	{ 100, 102, 0, 105 },
	{ 101, 103, 107, 106 },
} ;

static void pl04_fab3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		if( w->rl_flag ) w->xyz.x.w.h += 88 ;
		else w->xyz.x.w.h += -88 ;
	}
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		pl_catch_hit_set( w, fab_hit_tbl[w->atck_level][0] ) ;
		pl_se_set( w, 52 ) ;
		pl_se_set( w, 5 ) ;
		ef_slam_set( w, -80, 0 ) ;
		if( w->atck_level == 0 ) pl_sound_set( w, 31 ) ;
		else pl_sound_set( w, 30 ) ;
	}
	if( w->cg_end_flag < 0 ){
		w->rate_y = fab_spd_tbl[w->atck_level * 2] ;
		w->rate_gy = fab_spd_tbl[w->atck_level * 2 + 1] ;
		pl_spd_dir_set( w ) ;
		if( w->atck_level == 0 ){
			w->routine_3 = 5 ;
			pl_char_set( w, 2, 16 ) ;
		}
		else {
			w->routine_3 ++ ;
			pl_char_set( w, 2, 15 ) ;
		}
	}
}

static void pl04_fab4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		if( w->rl_flag ) w->xyz.x.w.h += 88 ;
		else w->xyz.x.w.h += -88 ;
	}
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		pl_catch_hit_set( w, fab_hit_tbl[w->atck_level][1] ) ;
		pl_se_set( w, 52 ) ;
		pl_se_set( w, 5 ) ;
		pl_sound_set( w, 31 ) ;
		ef_slam_set( w, -80, 0 ) ;
	}
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 16 ) ;
		w->rate_y = fab_spd_tbl[w->atck_level * 2] ;
		w->rate_gy = fab_spd_tbl[w->atck_level * 2 + 1] ;
		pl_spd_dir_set( w ) ;
		pl_jump_se_set( w ) ;
	}
}

static void pl04_fab5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( w->atck_level != 2 && !PL04_LW( w )->fall_se_flag && w->rate_y < 0 ){
		pl_sound_set( w, 33 ) ;
		PL04_LW( w )->fall_se_flag = 1 ;
	}
	if( pl_land_ck( w ) == 1 ){
		pl_floor_set( w ) ;
		ef_slam_set( w, -32, 0 ) ;
		if( w->atck_level != 2 ){
			w->routine_3 = 8 ;
			pl_char_set( w, 2, 18 ) ;
			pl_catch_hit_set( w, fab_hit_tbl[w->atck_level][3] ) ;
			pl_se_set( w, 53 ) ;
			pl_se_set( w, 5 ) ;
		}
		else {
			w->routine_3 ++ ;
			pl_char_set( w, 2, 17 ) ;
			pl_catch_hit_set( w, fab_hit_tbl[w->atck_level][2] ) ;
			pl_se_set( w, 53 ) ;
			pl_se_set( w, 5 ) ;
			pl_sound_set( w, 32 ) ;
		}
	}
}

static void pl04_fab6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 16 ) ;
		w->rate_y = 0xa8000 ;
		w->rate_gy = -0x4000 ;
		pl_jump_se_set( w ) ;
	}
}

static void pl04_fab7( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( !PL04_LW( w )->fall_se_flag && w->rate_y < 0 ){
		pl_sound_set( w, 33 ) ;
		PL04_LW( w )->fall_se_flag = 1 ;
	}
	if( pl_land_ck( w ) == 1 ){
		pl_floor_set( w ) ;
		w->routine_3 ++ ;
		pl_catch_hit_set( w, fab_hit_tbl[w->atck_level][3] ) ;
		pl_se_set( w, 53 ) ;
		pl_se_set( w, 5 ) ;
		ef_slam_set( w, -32, 0 ) ;
		if( w->atck_level == 2 ){
			quake_set( 1 ) ;
			pl_char_set( w, 2, 20 ) ;
		}
		else pl_char_set( w, 2, 18 ) ;
	}
}

/* the opponent thrown away */
static void pl04_fab8( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_catch_set( w, 98 ) ;
		w->rate_x = 0x48000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x60000 ;
		w->rate_gy = -0x8000 ;
		pl_spd_dir_set( w ) ;
	}
}

static void pl04_fab9( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_char_set( w, 2, 19 ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
}

static void pl04_fab10( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->rl_flag ^= 1 ;
		pl_nml_set( w ) ;
	}
}

/* the Flying Powerbomb: a hop forward to grab, then the jump and the slam */
static void pl04_powerbomb( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl04_powerbomb0,
		pl04_powerbomb1,
		pl04_powerbomb2,
		pl04_powerbomb3,
		pl04_powerbomb4,
		pl04_powerbomb5,
		pl04_powerbomb6,
		pl04_powerbomb7,
		pl04_powerbomb8,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl04_powerbomb0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	pl_char_set( w, 2, w->atck_level + 22 ) ;
}

/* the hop's speeds and how long it reaches, by the level */
static Sint32 hop_spd_tbl[] = {
	0x30000, -0x800,
	0x38000, -0x800,
	0x40000, -0x800,
} ;
static Uint8 hop_time_tbl[] = { 24, 25, 32 } ;

static void pl04_powerbomb1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->rate_x = hop_spd_tbl[w->atck_level * 2] ;
		w->rate_gx = hop_spd_tbl[w->atck_level * 2 + 1] ;
		pl_spd_dir_set( w ) ;
		w->timer0 = hop_time_tbl[w->atck_level] ;
	}
}

static void pl04_powerbomb2( PLAYER_WORK *w )
{
	pl_move_x( w ) ;
	pl_char_move( w ) ;
	if( pl_catch_ck( w, 88 ) == 1 ){
		w->routine_3 ++ ;
		pl_catch_em_set( w ) ;
		pl_catch_voice_set( w ) ;
		pl_sound_set( w, 8 ) ;
		pl_char_set( w, 2, 28 ) ;
	}
	else if( w->timer0 -- == 0 ){
		w->routine_3 = 8 ;
		pl_spd_x_clear( w ) ;
		pl_char_set( w, 2, w->atck_level + 25 ) ;
	}
}

/* the jump's speeds, by the level */
static Sint32 powerbomb_spd_tbl[] = {
	0x38000, 0, 0x80000, -0x6c00,
	0x40000, 0, 0x88000, -0x6e00,
	0x48000, 0, 0x90000, -0x7000,
} ;
static Sint32 powerbomb_fall_tbl[] = { -0x12000, -0x15000, -0x18000 } ;

static void pl04_powerbomb3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_sound_set( w, 29 ) ;
		pl_jump_se_set( w ) ;
		w->rate_x = powerbomb_spd_tbl[w->atck_level * 4] ;
		w->rate_gx = powerbomb_spd_tbl[w->atck_level * 4 + 1] ;
		w->rate_y = powerbomb_spd_tbl[w->atck_level * 4 + 2] ;
		w->rate_gy = powerbomb_spd_tbl[w->atck_level * 4 + 3] ;
		pl_spd_dir_set( w ) ;
	}
}

static void pl04_powerbomb4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move( w ) ;
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		w->rate_gy = powerbomb_fall_tbl[w->atck_level] ;
	}
}

static void pl04_powerbomb5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		pl_floor_set( w ) ;
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 29 ) ;
		pl_catch_hit_set( w, w->atck_level + 89 ) ;
		ef_slam_set( w, -80, 0 ) ;
		pl_se52_set( w ) ;
	}
}

/* the opponent thrown away */
static Sint32 powerbomb_away_tbl[] = {
	-0x38000, 0, 0x80000, -0x8000,
	-0x40000, 0, 0x80000, -0x8000,
	-0x48000, 0, 0x80000, -0x8800,
} ;

static void pl04_powerbomb6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_catch_set( w, 88 ) ;
		w->rate_x = powerbomb_away_tbl[w->atck_level * 4] ;
		w->rate_gx = powerbomb_away_tbl[w->atck_level * 4 + 1] ;
		w->rate_y = powerbomb_away_tbl[w->atck_level * 4 + 2] ;
		w->rate_gy = powerbomb_away_tbl[w->atck_level * 4 + 3] ;
		pl_spd_dir_set( w ) ;
	}
}

static void pl04_powerbomb7( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		pl_floor_set( w ) ;
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 30 ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
}

static void pl04_powerbomb8( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

/* the Atomic Suplex: the grab, a knee, the jump and the slam */
static void pl04_suplex( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl04_suplex0,
		pl04_suplex1,
		pl04_suplex2,
		pl04_suplex3,
		pl04_suplex4,
		pl04_suplex5,
		pl04_suplex6,
		pl04_suplex7,
		pl04_suplex8,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl04_suplex0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 22 ) ;
}

/* out of reach, it becomes the Flying Powerbomb */
static void pl04_suplex1( PLAYER_WORK *w )
{
	int no = 80 ;

	if( w->catch_ng_timer ) no = 81 ;
	if( pl_catch_ck( w, no ) == 1 ){
		w->routine_3 ++ ;
		pl_catch_em_set( w ) ;
		pl_catch_voice_set( w ) ;
		pl_sound_set( w, 8 ) ;
		pl_char_set( w, 2, 31 ) ;
	}
	else {
		w->routine_3 = 0 ;
		w->pl_sp_kind = 6 ;
	}
}

static void pl04_suplex2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		pl_catch_hit_set( w, w->atck_level + 82 ) ;
		pl_se52_set( w ) ;
		ef_slam_set( w, -80, 0 ) ;
	}
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		if( !w->rl_waza ) w->xyz.x.w.h += -96 ;
		else w->xyz.x.w.h += 96 ;
	}
}

/* the jump's speeds, by the level */
static Sint32 suplex_spd_tbl[] = {
	0x24000, 0, 0x90000, -0x8000,
	0x24000, 0, 0xa0000, -0x8000,
	0x24000, 0, 0xb0000, -0x8800,
} ;
static Sint32 suplex_fall_tbl[] = { -0x9000, -0x10800, -0x18000 } ;

static void pl04_suplex3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 3 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_se_set( w ) ;
		pl_sound_set( w, 28 ) ;
		w->rate_x = suplex_spd_tbl[w->atck_level * 4] ;
		w->rate_gx = suplex_spd_tbl[w->atck_level * 4 + 1] ;
		w->rate_y = suplex_spd_tbl[w->atck_level * 4 + 2] ;
		w->rate_gy = suplex_spd_tbl[w->atck_level * 4 + 3] ;
		pl_spd_dir_set( w ) ;
	}
}

static void pl04_suplex4( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		w->rate_gy = suplex_fall_tbl[w->atck_level] ;
		pl_char_set( w, 2, 32 ) ;
	}
}

static void pl04_suplex5( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 33 ) ;
		pl_catch_hit_set( w, w->atck_level + 85 ) ;
		pl_se53_set( w ) ;
		ef_slam_set( w, -48, 0 ) ;
	}
}

/* the opponent thrown away */
static Sint32 suplex_away_tbl[] = {
	0x40000, 0, 0x70000, -0x8000,
	0x44000, 0, 0x70000, -0x8000,
	0x48000, 0, 0x70000, -0x8000,
} ;

static void pl04_suplex6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_catch_set( w, 80 ) ;
		w->rate_x = suplex_away_tbl[w->atck_level * 4] ;
		w->rate_gx = suplex_away_tbl[w->atck_level * 4 + 1] ;
		w->rate_y = suplex_away_tbl[w->atck_level * 4 + 2] ;
		w->rate_gy = suplex_away_tbl[w->atck_level * 4 + 3] ;
		pl_spd_dir_set( w ) ;
	}
}

static void pl04_suplex7( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		pl_floor_set( w ) ;
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 34 ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
}

static void pl04_suplex8( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->rl_flag ^= 1 ;
		pl_nml_set( w ) ;
	}
}

/* the Aerial Russian Slam: a jump to grab in the air, then slams, more at the higher levels */
static void pl04_russian( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl04_russian0,
		pl04_russian1,
		pl04_russian2,
		pl04_russian3,
		pl04_russian4,
		pl04_russian5,
		pl04_russian6,
		pl04_russian7,
		pl04_russian8,
		pl04_russian9,
		pl04_russian10,
		pl04_russian11,
		pl04_russian12,
		pl04_russian13,
		pl04_russian14,
		pl04_russian15,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl04_russian0( PLAYER_WORK *w )
{
	w->atck_flag = 0 ;
	pl_char_set( w, 2, 35 ) ;
	pl_sa_freeze_set( w ) ;
	w->routine_3 ++ ;
}

static void pl04_russian1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm == 1 ){
		w->routine_3 = 15 ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -71, 59 ) ;
	}
}

/* the jump's speeds, by the level */
static Sint32 russian_spd_tbl[] = {
	0x30000, -0x1000, 0x78000, -0x5000,
	0x60000, -0x2000, 0x78000, -0x5000,
	0xa0000, -0x4000, 0x78000, -0x5000,
} ;

/* the jump, once the freeze has ended */
static void pl04_russian15( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->sa_stop_flag == 1 && w->cg_prm == 0 ){
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		w->routine_3 = 2 ;
		w->jump_flag = 1 ;
		pl_sound_set( w, 34 ) ;
		pl_jump_se_set( w ) ;
		ef_hop_set( w ) ;
		w->rate_x = russian_spd_tbl[w->atck_level * 4] ;
		w->rate_gx = russian_spd_tbl[w->atck_level * 4 + 1] ;
		w->rate_y = russian_spd_tbl[w->atck_level * 4 + 2] ;
		w->rate_gy = russian_spd_tbl[w->atck_level * 4 + 3] ;
		pl_spd_dir_set( w ) ;
	}
}

/* the grab in the air: the level decides how many slams follow */
static void pl04_russian2( PLAYER_WORK *w )
{
	int no ;

	pl_jump_move( w ) ;
	if( pl_jcatch_ck( w, 32 ) ){
		pl_catch_em_set( w ) ;
		pl_catch_voice_set( w ) ;
		w->rl_waza = ( w->rl_waza + 1 ) & 1 ;
		w->rl_flag = ( w->rl_waza + 1 ) & 1 ;
		switch( w->atck_level ){
		case 0 :
			w->routine_3 = 5 ;
			no = 36 ;
			break ;
		case 1 :
			w->routine_3 = 7 ;
			no = 39 ;
			break ;
		case 2 :
			w->routine_3 = 12 ;
			pl_sound15_set( w ) ;
			no = 42 ;
			break ;
		default :
			break ;
		}
		pl_char_set( w, 2, no ) ;
		return ;
	}
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 37 ) ;
		w->rate_gx = 0 ;
	}
}

/* missed: the fall */
static void pl04_russian3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_char_set( w, 2, 49 ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
}

static void pl04_russian4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

/* level 1: the opponent thrown off in the air */
static void pl04_russian5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		pl_catch_set( w, 93 ) ;
		pl_sound_set( w, 35 ) ;
	}
}

static void pl04_russian6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 = 3 ;
		w->rl_flag ^= 1 ;
		pl_char_set( w, 2, 37 ) ;
		pl_spd_clear( w ) ;
		w->rate_y = 0 ;
		w->rate_gy = -0x5000 ;
	}
}

/* level 2: down with the opponent, slammed, and thrown away */
static void pl04_russian7( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_spd_clear( w ) ;
		w->rate_y = 0 ;
		w->rate_gy = -0x5000 ;
	}
}

static void pl04_russian8( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_char_set( w, 2, 40 ) ;
		pl_catch_hit_set( w, 94 ) ;
		pl_se_set( w, 52 ) ;
		pl_se_set( w, 5 ) ;
		pl_sound_set( w, 35 ) ;
		ef_slam_set( w, 0, 0 ) ;
	}
}

static void pl04_russian9( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		pl_catch_set( w, 95 ) ;
		w->rate_x = 0x40000 ;
		w->rate_gx = 0x1000 ;
		w->rate_y = 0x48000 ;
		w->rate_gy = -0x5000 ;
		pl_spd_dir_set( w ) ;
	}
}

static void pl04_russian10( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_char_set( w, 2, 41 ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
}

static void pl04_russian11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->rl_flag ^= 1 ;
		w->rl_waza ^= 1 ;
		pl_nml_set( w ) ;
	}
}

/* level 3: slammed, then thrown off from the slam */
static void pl04_russian12( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) w->routine_3 ++ ;
}

static void pl04_russian13( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_char_set( w, 2, 43 ) ;
		pl_catch_hit_set( w, 96 ) ;
		pl_se_set( w, 53 ) ;
		pl_se_set( w, 5 ) ;
		pl_sound_set( w, 35 ) ;
		ef_slam_set( w, -64, 0 ) ;
	}
}

static void pl04_russian14( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 3 ){
		w->cg_type = 0 ;
		w->routine_3 = 3 ;
		pl_catch_set( w, 97 ) ;
		w->rate_x = -0x40000 ;
		w->rate_gx = 0x1000 ;
		w->rate_y = 0x48000 ;
		w->rate_gy = -0x5000 ;
		pl_spd_dir_set( w ) ;
	}
}

/* the EX Banishing Flat */
static void pl04_ex( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl04_ex0,
		pl04_ex1,
		pl04_ex2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl04_ex0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_level = 0 ;
	pl_char_set( w, 2, 48 ) ;
}

static void pl04_ex1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->routine_3 ++ ;
		shl04_banish_set( w, 0, 0 ) ;
	}
	pl04_banish_move( w ) ;
}

static void pl04_ex2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 4 ) w->routine_3 ++ ;
	pl04_banish_move( w ) ;
}

/****************************************************************/
/*			The throws											*/
/****************************************************************/
void pl04_catch( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl04_catch0,
		pl04_catch1,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

/* the throw chosen by the stick: 0 the slam behind, 1 the leap forward, 2 the hold */
static void pl04_catch0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL04_LW( w )->move_step = 0 ;
	pl_sound_set( w, 8 ) ;
	if( !w->catch_pk ){
		w->rl_flag = w->rl_waza ;
		if( w->atck_sw & KEY_FORWARD ){
			w->type = 1 ;
			pl_char_set( w, 2, 44 ) ;
		}
		else {
			w->rl_flag ^= 1 ;
			w->type = 0 ;
			pl_char_set( w, 2, 45 ) ;
		}
	}
	else {
		w->type = 2 ;
		pl_char_set( w, 2, 46 ) ;
		w->timer = 180 ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
	}
}

static void pl04_catch1( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl04_catch_n0,
		pl04_catch_n1,
		pl04_catch_n2,
	} ;

	tbl[w->type]( w ) ;
}

/* the slam behind */
static void pl04_catch_n0( PLAYER_WORK *w )
{
	if( !PL04_LW( w )->move_step ){
		pl_char_move( w ) ;
		if( w->cg_type == 1 ){
			w->cg_type = 0 ;
			PL04_LW( w )->move_step ++ ;
			pl_catch_set( w, 70 ) ;
		}
		if( w->cg_type == 2 ){
			w->cg_type = 0 ;
			pl_catch_hit_set( w, 108 ) ;
			pl_se_set( w, 52 ) ;
			pl_se_set( w, 5 ) ;
			ef_slam_set( w, -128, 0 ) ;
		}
	}
	else pl_sp_end( w ) ;
}

/* the leap forward and the slam */
static void pl04_catch_n1( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl04_catch_n1_0,
		pl04_catch_n1_1,
		pl04_catch_n1_2,
		pl04_catch_n1_3,
		pl_sp_end,
	} ;

	tbl[PL04_LW( w )->move_step]( w ) ;
}

static void pl04_catch_n1_0( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type != 0 ){
		PL04_LW( w )->move_step ++ ;
		w->jump_flag = 1 ;
		w->rate_x = 0x40000 ;
		w->rate_gx = -0x1000 ;
		w->rate_y = 0x48000 ;
		w->rate_gy = -0x5000 ;
		pl_spd_dir_set( w ) ;
		pl_jump_se_set( w ) ;
	}
}

static void pl04_catch_n1_1( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		PL04_LW( w )->move_step ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_char_set( w, 2, 6 ) ;
		pl_catch_hit_set( w, 114 ) ;
		pl_sound_set( w, 9 ) ;
		pl_se_set( w, 52 ) ;
		pl_se_set( w, 5 ) ;
		ef_slam_set( w, -48, 0 ) ;
	}
}

static void pl04_catch_n1_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		PL04_LW( w )->move_step ++ ;
		pl_catch_set( w, 70 ) ;
		pl_jump_se_set( w ) ;
		w->jump_flag = 1 ;
		w->rate_x = -0x30000 ;
		w->rate_gx = 0x1000 ;
		w->rate_y = 0x38000 ;
		w->rate_gy = -0x5000 ;
		pl_spd_dir_set( w ) ;
	}
}

static void pl04_catch_n1_3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		PL04_LW( w )->move_step ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_char_set( w, 2, 7 ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
}

/* the hold: a hit each time, until it ends or the opponent breaks out */
static void pl04_catch_n2( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl04_catch_n2_0,
		pl04_catch_n2_1,
	} ;

	tbl[PL04_LW( w )->move_step]( w ) ;
}

static void pl04_catch_n2_0( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		ef_at_set( w, -68, 89 ) ;
		pl_se_set( w, 20 ) ;
		if( !w->timer0 ){
			w->timer0 = 1 ;
			pl_catch_hold_hit_set( w, 109 ) ;
		}
		else pl_catch_hold_hit_set( w, 110 ) ;
		if( em->vitality <= 0 || w->timer1 != 0 ){
			PL04_LW( w )->move_step ++ ;
			pl_char_set( w, 2, 47 ) ;
		}
	}
	pl_catch_renda_move( w ) ;
	if( pl_catch_escape_ck( w, em ) == 1 ) w->timer1 = 1 ;
}

static void pl04_catch_n2_1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		pl_catch_set( w, 117 ) ;
		pl_se_set( w, 20 ) ;
		ef_at_set( w, -68, 89 ) ;
	}
	if( w->cg_end_flag < 0 ){
		pl_nml_set( w ) ;
		em->muteki_flag = 1 ;
	}
}
