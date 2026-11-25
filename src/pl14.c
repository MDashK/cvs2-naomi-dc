/* Morrigan (character 14): her win poses, entrances, normal attacks, special moves, supers and
   throws, as the per-fighter tables call them. */
#include "player.h"
#include "pl14_def.h"

static void pl14_t3_0( PLAYER_WORK *w ) ;
static void pl14_t3_1( PLAYER_WORK *w ) ;
static void pl14_t3_2( PLAYER_WORK *w ) ;
static void pl14_t3_end( PLAYER_WORK *w ) ;
static void pl14_t3_3( PLAYER_WORK *w ) ;
static void pl14_appear_0( PLAYER_WORK *w ) ;
static void pl14_appear_1( PLAYER_WORK *w ) ;
static void pl14_appear_2( PLAYER_WORK *w ) ;
static void pl14_atck_p0( PLAYER_WORK *w ) ;
static void pl14_atck_k0( PLAYER_WORK *w ) ;
static void pl14_atck_cp0( PLAYER_WORK *w ) ;
static void pl14_atck_ck0( PLAYER_WORK *w ) ;
static void pl14_dive0( PLAYER_WORK *w ) ;
static void pl14_dive1( PLAYER_WORK *w ) ;
static void pl14_dive2( PLAYER_WORK *w ) ;
static void pl14_dive3( PLAYER_WORK *w ) ;
int pl14_ex_ck( PLAYER_WORK *w ) ;
static int shower_ck( PLAYER_WORK *w ) ;
static int silhouette_ck( PLAYER_WORK *w ) ;
static int vector_ck( PLAYER_WORK *w ) ;
static int sa7_ck( PLAYER_WORK *w ) ;
static int blade_ck( PLAYER_WORK *w ) ;
static int soul_ck( PLAYER_WORK *w ) ;
static int dummy0_ck( PLAYER_WORK *w ) ;
static int illusion_ck( PLAYER_WORK *w ) ;
static int dummy1_ck( PLAYER_WORK *w ) ;
static int chouhatsu_ck( PLAYER_WORK *w ) ;
static void pl14_shower( PLAYER_WORK *w ) ;
static void pl14_shower0( PLAYER_WORK *w ) ;
static void pl14_shower1( PLAYER_WORK *w ) ;
static void pl14_shower2( PLAYER_WORK *w ) ;
static void pl14_shower3( PLAYER_WORK *w ) ;
static void pl14_jshower( PLAYER_WORK *w ) ;
static void pl14_jshower0( PLAYER_WORK *w ) ;
static void pl14_jshower1( PLAYER_WORK *w ) ;
static void pl14_jshower2( PLAYER_WORK *w ) ;
static void pl14_jshower3( PLAYER_WORK *w ) ;
static void pl14_jshower4( PLAYER_WORK *w ) ;
static void pl14_soul( PLAYER_WORK *w ) ;
static void pl14_soul0( PLAYER_WORK *w ) ;
static void pl14_soul1( PLAYER_WORK *w ) ;
static void pl14_jsoul( PLAYER_WORK *w ) ;
static void pl14_jsoul0( PLAYER_WORK *w ) ;
static void pl14_jsoul1( PLAYER_WORK *w ) ;
static void pl14_jsoul2( PLAYER_WORK *w ) ;
static void pl14_blade( PLAYER_WORK *w ) ;
static void pl14_blade0( PLAYER_WORK *w ) ;
static void pl14_blade1( PLAYER_WORK *w ) ;
static void pl14_blade2( PLAYER_WORK *w ) ;
static void pl14_blade3( PLAYER_WORK *w ) ;
static void pl14_blade4( PLAYER_WORK *w ) ;
static void pl14_blade5( PLAYER_WORK *w ) ;
static void pl14_vector( PLAYER_WORK *w ) ;
static void pl14_vector0( PLAYER_WORK *w ) ;
static void pl14_vector1( PLAYER_WORK *w ) ;
static void pl14_vector2( PLAYER_WORK *w ) ;
static void pl14_vector_miss1( PLAYER_WORK *w ) ;
static void pl14_vector3( PLAYER_WORK *w ) ;
static void pl14_vector4( PLAYER_WORK *w ) ;
static void pl14_vector5( PLAYER_WORK *w ) ;
static void pl14_vector6( PLAYER_WORK *w ) ;
static void pl14_vector7( PLAYER_WORK *w ) ;
static void pl14_vector8( PLAYER_WORK *w ) ;
static void pl14_vector9( PLAYER_WORK *w ) ;
static void pl14_vector10( PLAYER_WORK *w ) ;
static void pl14_sdive( PLAYER_WORK *w ) ;
static void pl14_sdive0( PLAYER_WORK *w ) ;
static void pl14_sdive1( PLAYER_WORK *w ) ;
static void pl14_sdive2( PLAYER_WORK *w ) ;
static void pl14_illusion( PLAYER_WORK *w ) ;
static void pl14_illusion0( PLAYER_WORK *w ) ;
static void pl14_illusion1( PLAYER_WORK *w ) ;
static void pl14_illusion2( PLAYER_WORK *w ) ;
static void pl14_illusion3( PLAYER_WORK *w ) ;
static void pl14_illusion4( PLAYER_WORK *w ) ;
static void pl14_illusion5( PLAYER_WORK *w ) ;
static void pl14_illusion6( PLAYER_WORK *w ) ;
static void pl14_sa7( PLAYER_WORK *w ) ;
static void pl14_sa7_0( PLAYER_WORK *w ) ;
static void pl14_sa7_1( PLAYER_WORK *w ) ;
static void pl14_sa7_2( PLAYER_WORK *w ) ;
static void pl14_sa7_3( PLAYER_WORK *w ) ;
static void pl14_sa7_4( PLAYER_WORK *w ) ;
static void pl14_sa7_5( PLAYER_WORK *w ) ;
static void pl14_sa7_6( PLAYER_WORK *w ) ;
static void pl14_sa7_7( PLAYER_WORK *w ) ;
static void pl14_sa7_8( PLAYER_WORK *w ) ;
static void pl14_sa7_9( PLAYER_WORK *w ) ;
static void pl14_chouhatsu( PLAYER_WORK *w ) ;
static void pl14_chouhatsu0( PLAYER_WORK *w ) ;
static void pl14_chouhatsu1( PLAYER_WORK *w ) ;
static void pl14_chouhatsu2( PLAYER_WORK *w ) ;
static void pl14_chouhatsu3( PLAYER_WORK *w ) ;
static void pl14_sp12( PLAYER_WORK *w ) ;
static void pl14_sp12_7( PLAYER_WORK *w ) ;
static void pl14_silhouette( PLAYER_WORK *w ) ;
static void pl14_silhouette_0( PLAYER_WORK *w ) ;
static void pl14_silhouette_1( PLAYER_WORK *w ) ;
static void pl14_silhouette_2( PLAYER_WORK *w ) ;
static void pl14_silhouette_3( PLAYER_WORK *w ) ;
static void pl14_silhouette_4( PLAYER_WORK *w ) ;
static void pl14_silhouette_5( PLAYER_WORK *w ) ;
static void pl14_ex( PLAYER_WORK *w ) ;
static void pl14_ex0( PLAYER_WORK *w ) ;
static void pl14_ex1( PLAYER_WORK *w ) ;
static void pl14_ex2( PLAYER_WORK *w ) ;
static void pl14_ex3( PLAYER_WORK *w ) ;
static void pl14_ex4( PLAYER_WORK *w ) ;
static void pl14_ex5( PLAYER_WORK *w ) ;
static Uint8 pl14_jump_land_ck( PLAYER_WORK *w ) ;
static void pl14_dash0( PLAYER_WORK *w ) ;
static void pl14_dash1( PLAYER_WORK *w ) ;
static void pl14_dash2( PLAYER_WORK *w ) ;
static void pl14_dash3( PLAYER_WORK *w ) ;
static void pl14_dash4( PLAYER_WORK *w ) ;
static void pl14_dash5( PLAYER_WORK *w ) ;
static void pl14_dash_fall( PLAYER_WORK *w ) ;
static void pl14_dash_drop( PLAYER_WORK *w ) ;
static void pl14_dash_land( PLAYER_WORK *w ) ;
static void pl14_catch0( PLAYER_WORK *w ) ;
static void pl14_catch1( PLAYER_WORK *w ) ;
static void pl14_catch2( PLAYER_WORK *w ) ;
static void pl14_bcatch0( PLAYER_WORK *w ) ;
static void pl14_bcatch1( PLAYER_WORK *w ) ;
static void pl14_bcatch2( PLAYER_WORK *w ) ;
static void pl14_bcatch3( PLAYER_WORK *w ) ;
static void pl14_bcatch4( PLAYER_WORK *w ) ;
static void pl14_jcatch0( PLAYER_WORK *w ) ;
static void pl14_jcatch4( PLAYER_WORK *w ) ;
static void pl14_jcatch5( PLAYER_WORK *w ) ;


void pl14_cpu_sp_atck( PLAYER_WORK *w ) ;


/****************************************************************/
/*			Her effects: the bats								*/
/****************************************************************/
void pl14_ef_set( PLAYER_WORK *w )
{
	Uint8 i ;

	w->blade_flag = 1 ;
	for( i = 0 ; i < 4 ; i ++ ) shl14_ef_set( w, i ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl14_t3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl14_t3_0,
		pl14_t3_1,
		pl14_t3_2,
		pl14_t3_3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl14_t3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl14_t3_1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by win_no, and her bats */
static void pl14_t3_2( PLAYER_WORK *w )
{
	static Uint8 tbl[] = { 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3 } ;
	Uint8 i ;

	w->routine_3 ++ ;
	pl_char_set( w, 0, tbl[w->win_no] + 44 ) ;
	w->rate_x = w->rate_gx = 0 ;
	w->rate_y = w->rate_gy = 0 ;
	PL14_LW( w )->win_step = 0 ;
	for( i = 4 ; i < 8 ; i ++ ) shl14_ef_set( w, i ) ;
}

static void pl14_t3_end( PLAYER_WORK *w )
{
	pl_act_end( w ) ;
}

/* pose 3 flies up, then hangs there */
static void pl14_t3_3( PLAYER_WORK *w )
{
	if( w->win_no == 3 ){
		switch( PL14_LW( w )->win_step ){
		case 0 :
			if( w->cg_end_flag ){
				PL14_LW( w )->win_step ++ ;
				w->timer1 = 48 ;
				w->rate_x = w->rate_gx = 0 ;
				w->rate_y = 0x14000 ;
				w->rate_gy = -0x600 ;
			}
			pl_jump_move( w ) ;
			if( 0 ) ;	/* left out of the build */
			break ;
		case 1 :
			w->timer1 -- ;
			if( w->timer1 <= 0 ) PL14_LW( w )->win_step ++ ;
			pl_jump_move( w ) ;
			break ;
		case 2 :
			break ;
		default :
			goto end ;
		}
	}
	pl14_t3_end( w ) ;
	return ;
end :
	;
}

/****************************************************************/
/*			The entrance										*/
/****************************************************************/
void pl14_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl14_appear_0,
		pl14_appear_1,
		pl14_appear_2,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl14_appear_0( PLAYER_WORK *w )
{
	Uint8 i ;

	if( w->pl_index == Sys->winner ){
		pl_nml_set( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	for( i = 4 ; i < 8 ; i ++ ) shl14_ef_set( w, i ) ;
	pl_char_set( w, 0, 36 ) ;
	w->timer0 = 30 ;
}

static void pl14_appear_1( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->disp_flag = 1 ;
	pl14_appear_2( w ) ;
}

/* a word as the frames ask */
static void pl14_appear_2( PLAYER_WORK *w )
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
	else {
		pl_char_move( w ) ;
		if( w->cg_type ){
			w->cg_type = 0 ;
			if( random() & 1 ) pl_voice_set( w, 0 ) ;
			else pl_voice_set( w, 1 ) ;
		}
	}
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl14_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl14_atck_p0,
		pl_atck_wait,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl14_atck_k0,
		pl_atck_wait,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl14_atck_cp0,
		pl_atck_wait,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl14_atck_ck0,
		pl_atck_wait,
	} ;
	static void ( *j_tbl[] )( PLAYER_WORK *w ) = {
		pl14_dive0,
		pl14_dive1,
		pl14_dive2,
		pl14_dive3,
	} ;

	switch( w->atck_type ){
	case 0 :
		w->stand_flag = 0 ;
		if( !w->atck_pk ) p_tbl[w->routine_3]( w ) ;
		else k_tbl[w->routine_3]( w ) ;
		break ;
	case 1 :
		w->stand_flag = 1 ;
		if( !w->atck_pk ) cp_tbl[w->routine_3]( w ) ;
		else ck_tbl[w->routine_3]( w ) ;
		break ;
	case 2 :
		j_tbl[w->routine_3]( w ) ;
		break ;
	}
}

/* the punches, near or far */
static void pl14_atck_p0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_dist < 36 ) no = 0 ;
		else no = 1 ;
		break ;
	case 1 :
		if( w->em_dist < 44 ) no = 2 ;
		else no = 3 ;
		break ;
	case 2 :
		if( w->em_dist < 56 ) no = 4 ;
		else no = 5 ;
		break ;
	}
	pl_atck_set( w, no ) ;
}

/* the kicks, near or far */
static void pl14_atck_k0( PLAYER_WORK *w )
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
		if( w->em_dist < 54 ) no = 10 ;
		else no = 11 ;
		break ;
	}
	pl_atck_set( w, no ) ;
}

static void pl14_atck_cp0( PLAYER_WORK *w )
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

static void pl14_atck_ck0( PLAYER_WORK *w )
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

/* a kick down from the air: her speeds halved, and down faster */
static void pl14_dive0( PLAYER_WORK *w )
{
	Sint32 spd ;

	w->routine_3 ++ ;
	w->low_atck_flag = 1 ;
	PL14_LW( w )->kick_hit_cnt = 0 ;
	w->rate_gy = -0x6800 ;
	w->rate_y /= 2 ;
	w->rate_x /= 2 ;
	spd = -0x10000 ;
	if( w->rate_x >= 0 ){
		if( w->rate_x || !w->rl_flag ) spd = 0x10000 ;
	}
	w->rate_x += spd ;
}

/* landing; three hits bounce her up */
static void pl14_dive1( PLAYER_WORK *w )
{
	if( pl14_jump_land_ck( w ) ){
		w->routine_3 = 3 ;
		w->stand_flag = 0 ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		w->atck_flag = 0 ;
		w->chain_sw = 0 ;
		w->chained_flag = 0 ;
		com_clear( &w->sys_com_w[2] ) ;
		pl_flag_clear( w ) ;
		if( w->sjump_flag == -1 ){
			w->sjump_flag = 0 ;
			w->timer = 7 ;
		}
		else {
			w->sjump_flag = 0 ;
			w->timer = 0 ;
		}
		w->atck_flag = 0 ;
		pl_char_set( w, 2, 42 ) ;
	}
	else if( w->att_hit_ok ){
		w->att_hit_ok = 0 ;
		PL14_LW( w )->kick_hit_cnt ++ ;
		if( PL14_LW( w )->kick_hit_cnt >= 3 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, 41 ) ;
		}
	}
	else pl_char_move( w ) ;
}

static void pl14_dive2( PLAYER_WORK *w )
{
	if( pl14_jump_land_ck( w ) ){
		w->routine_3 = 3 ;
		w->stand_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_se_set( w ) ;
		w->jump_flag = 0 ;
		w->atck_flag = 0 ;
		w->chain_sw = 0 ;
		w->chained_flag = 0 ;
		com_clear( &w->sys_com_w[2] ) ;
		pl_flag_clear( w ) ;
		if( w->sjump_flag == -1 ){
			w->sjump_flag = 0 ;
			w->timer = 7 ;
		}
		else {
			w->sjump_flag = 0 ;
			w->timer = 0 ;
		}
		w->atck_flag = 0 ;
		pl_char_set( w, 2, 42 ) ;
	}
	else pl_char_move( w ) ;
}

/* the landing, held a while after a hit */
static void pl14_dive3( PLAYER_WORK *w )
{
	if( w->timer ) w->timer -- ;
	else if( w->cg_end_flag < 0 ){
		if( pl_crouch_ck( w ) == 1 ) pl_crouch_set( w ) ;
		else pl_nml_set( w ) ;
	}
	else pl_char_move( w ) ;
}

/****************************************************************/
/*			The attacks in the air								*/
/****************************************************************/
void pl14_jatck( PLAYER_WORK *w )
{
	if( w->cpu_flag && w->em_r_buff2 & 0x800 ){
		switch( ( Uint8 )w->em_r_buff2 ){
		case 32 :
			w->pl_sp_kind = 2 ;
			w->routine_0 = 1 ;
			w->routine_1 = 0 ;
			w->routine_2 = 7 ;
			w->routine_3 = 0 ;
			pl14_cpu_sp_atck( w ) ;
			return ;
		}
	}
	w->routine_3 = 3 ;
	if( w->atck_level == 2 && w->atck_pk && w->atck_sw & KEY_DOWN && w->ground_y + 32 < w->xyz.y.w.h ){
		pl_atck_set( w, 30 ) ;
		w->atck_type = 2 ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 5 ;
		w->routine_3 = 0 ;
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
void pl14_com_ck( PLAYER_WORK *w )
{
	if( illusion_ck( w ) ) return ;
	if( dummy0_ck( w ) ) return ;
	if( shower_ck( w ) ) return ;
	if( silhouette_ck( w ) ) return ;
	if( sa7_ck( w ) ) return ;
	if( vector_ck( w ) ) return ;
	if( blade_ck( w ) ) return ;
	if( soul_ck( w ) ) return ;
	if( dummy1_ck( w ) ) return ;
	if( chouhatsu_ck( w ) ) return ;
	if( pl14_ex_ck( w ) ) return ;
}

int pl14_ex_ck( PLAYER_WORK *w )
{
	if( w->gc_attack_ok == 1 && com_6mpmk( w ) == 1 && pl_ex_ok_ck( w ) == 1 ){
		w->pl_sp_kind = 14 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 1 ;
		pl_ex_set( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Finishing Shower, on the ground or in the air */
static int shower_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( com_236236p2( w, cw ) == 1 && !w->shot_out_cnt ){
		if( w->jump_flag ){
			if( pl_gauge_ck( w ) == 1 && pl_jsa_ok_ck( w ) == 1 ){
				if( w->routine_2 == 16 ) w->rl_flag = w->rl_waza ;
				pl_sa_set( w ) ;
				w->pl_sp_kind = 9 ;
				w->atck_flag = 1 ;
				pl_sa_start_p( w, cw ) ;
				return 1 ;
			}
		}
		else if( pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
			pl_sa_set( w ) ;
			w->pl_sp_kind = 0 ;
			w->rl_flag = w->rl_waza ;
			w->atck_flag = 1 ;
			pl_sa_start_p( w, cw ) ;
			return 1 ;
		}
	}
	return 0 ;
}

static int silhouette_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[13] ;

	if( com_236236k( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 13 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int vector_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( com_63214p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int sa7_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;

	if( com_63214k( w, cw ) == 1 && pl_gauge_ck( w ) == 1 ){
		if( w->jump_flag ){
			if( pl_jsa_ok_ck( w ) == 1 ){
				if( w->routine_2 == 16 ) w->rl_flag = w->rl_waza ;
				pl_sa_set( w ) ;
				w->pl_sp_kind = 7 ;
				w->atck_flag = 1 ;
				pl_sa_start_k( w, cw ) ;
				return 1 ;
			}
		}
		else if( pl_sa_ok_ck( w ) == 1 ){
			pl_sa_set( w ) ;
			w->pl_sp_kind = 7 ;
			w->rl_flag = w->rl_waza ;
			w->atck_flag = 1 ;
			pl_sa_start_k( w, cw ) ;
			return 1 ;
		}
	}
	return 0 ;
}

/* the Shadow Blade */
static int blade_ck( PLAYER_WORK *w )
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

/* the Soul Fist, on the ground or in the air */
static int soul_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( com_236p( w, cw ) == 1 && !w->shot_out_cnt ){
		if( w->jump_flag ){
			if( pl_jsp_ok_ck( w ) == 1 ){
				if( w->routine_2 == 16 ) w->rl_flag = w->rl_waza ;
				pl_sp_set( w ) ;
				w->pl_sp_kind = 2 ;
				w->atck_flag = 1 ;
				pl_sp_start_p( w, cw ) ;
				return 1 ;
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

/* no command here: a check turned off */
static int dummy0_ck( PLAYER_WORK *w )
{
	if( 1 ) return 0 ;
	return 1 ;
}

/* the Darkness Illusion, on the ground or in the air */
static int illusion_ck( PLAYER_WORK *w )
{
	if( com_shungoku( w, &w->com_w[6] ) == 1 && pl_gauge3_ck( w ) == 1 ){
		if( !w->jump_flag ){
			if( pl_shungoku_ok_ck( w ) == 1 ){
				pl_sa_set( w ) ;
				w->pl_sp_kind = 6 ;
				w->atck_flag = 1 ;
				w->atck_level = 2 ;
				w->rl_flag = w->rl_waza ;
				pl_sa3_start( w ) ;
				return 1 ;
			}
		}
		else if( pl_jshungoku_ok_ck( w ) == 1 ){
			if( w->routine_2 == 16 ) w->rl_flag = w->rl_waza ;
			pl_sa_set( w ) ;
			w->pl_sp_kind = 6 ;
			w->atck_flag = 1 ;
			w->atck_level = 2 ;
			pl_sa3_start( w ) ;
			return 1 ;
		}
	}
	return 0 ;
}

/* no command here: a check turned off */
static int dummy1_ck( PLAYER_WORK *w )
{
	if( 1 ) return 0 ;
	return 1 ;
}

static int chouhatsu_ck( PLAYER_WORK *w )
{
	if( com_start( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 10 ;
		w->atck_flag = 0 ;
		w->rl_flag = w->rl_waza ;
		return 1 ;
	}
	return 0 ;
}

/* a special move, cancelling a normal one */
int pl14_cancel_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 4 :
		if( pl_catch_ck( w, 23 ) == 1 ) return 1 ;
		break ;
	case 7 :
		if( pl_gauge_cancel_ck( w ) ){
			w->pl_sp_kind = 12 ;
			return 1 ;
		}
		break ;
	case 10 :
		w->atck_flag = 0 ;
	case 3 :
		return 1 ;
	default :
		break ;
	case 1 :
		if( !w->shot_out_cnt ) return 1 ;
		break ;
	case 6 :
		if( pl_gauge3_cancel_ck( w ) == 1 ) return 1 ;
		break ;
	case 5 :
		if( w->jump_flag && w->xyz.y.w.h - w->ground_y >= 24 ) return 1 ;
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl14_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl14_shower,
		pl14_soul,
		pl14_jsoul,
		pl14_blade,
		pl14_vector,
		pl14_sdive,
		pl14_illusion,
		pl14_sa7,
		pl14_blade,
		pl14_jshower,
		pl14_chouhatsu,
		pl14_blade,
		pl14_sp12,
		pl14_silhouette,
		pl14_ex,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

void pl14_cpu_sp_atck( PLAYER_WORK *w )
{
	pl14_sp_atck( w ) ;
}

/*==============================================================*/
/*			The Finishing Shower								*/
/*==============================================================*/
static void pl14_shower( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl14_shower0,
		pl14_shower1,
		pl14_shower2,
		pl14_shower3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl14_shower0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 51 ) ;
}

static void pl14_shower1( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 42, 78 ) ;
	}
	pl_char_move( w ) ;
}

static void pl14_shower2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_shot_set( w ) ;
	}
}

/* its shots */
static void pl14_shower3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( shl14_shower_set( w ) ) w->shot_out_cnt ++ ;
	}
}

/* in the air: her speeds cut to an eighth */
static void pl14_jshower( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl14_jshower0,
		pl14_jshower1,
		pl14_jshower2,
		pl14_jshower3,
		pl14_jshower4,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl14_jshower0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x /= 8 ;
	w->rate_gx /= 8 ;
	w->rate_y /= 8 ;
	w->rate_gy /= 8 ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 54 ) ;
}

static void pl14_jshower1( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 9, 105 ) ;
	}
	pl_char_move( w ) ;
}

static void pl14_jshower2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_shot_set( w ) ;
	}
}

/* its shots, and she is thrown back up by them */
static void pl14_jshower3( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		if( shl14_jshower_set( w ) ) w->shot_out_cnt ++ ;
		if( w->rl_flag ){
			w->rate_x = -0x10000 ;
			w->rate_gx = 0x400 ;
		}
		else {
			w->rate_x = 0x10000 ;
			w->rate_gx = -0x400 ;
		}
		w->rate_y = 0x38000 ;
		w->rate_gy = -0x3000 ;
	}
	else {
		pl_char_move( w ) ;
		pl_jump_move( w ) ;
		if( pl_land_ck( w ) == 1 ){
			pl_floor_set( w ) ;
			pl_spd_clear( w ) ;
		}
	}
}

static void pl14_jshower4( PLAYER_WORK *w )
{
	if( pl14_jump_land_ck( w ) ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 58 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The Soul Fist										*/
/*==============================================================*/
static void pl14_soul( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl14_soul0,
		pl14_soul1,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl14_soul0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 3 ) ;
}

static void pl14_soul1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( shl14_soul_set( w ) ) w->shot_out_cnt ++ ;
	}
}

/* in the air: her speeds cut to an eighth */
static void pl14_jsoul( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl14_jsoul0,
		pl14_jsoul1,
		pl14_jsoul2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl14_jsoul0( PLAYER_WORK *w )
{
	int no = w->atck_level + 6 ;

	w->routine_3 ++ ;
	w->rate_x /= 8 ;
	w->rate_gx /= 8 ;
	w->rate_y /= 8 ;
	w->rate_gy /= 8 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, no ) ;
}

/* its shot, and she is thrown back up by it */
static void pl14_jsoul1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		if( shl14_jsoul_set( w ) ) w->shot_out_cnt ++ ;
		if( w->rl_flag ){
			w->rate_x = -0x10000 ;
			w->rate_gx = 0x400 ;
		}
		else {
			w->rate_x = 0x10000 ;
			w->rate_gx = -0x400 ;
		}
		w->rate_y = 0x38000 ;
		w->rate_gy = -0x3000 ;
	}
	else {
		pl_char_move( w ) ;
		pl_jump_move( w ) ;
		if( pl_land_ck( w ) == 1 ){
			pl_floor_set( w ) ;
			pl_spd_clear( w ) ;
		}
	}
}

static void pl14_jsoul2( PLAYER_WORK *w )
{
	if( pl14_jump_land_ck( w ) ) w->routine_3 = 3 ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The Shadow Blade									*/
/*==============================================================*/
static void pl14_blade( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl14_blade0,
		pl14_blade1,
		pl14_blade2,
		pl14_blade3,
		pl14_blade4,
		pl14_blade5,
	} ;

	tbl[w->routine_3]( w ) ;
}

/* her speeds by the button */
static void pl14_blade0( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[][4] = {
		{ 0x48000, -0x6800, 0x50000, -0x5800 },
		{ 0x7c000, -0x6c00, 0x78000, -0x6400 },
		{ 0xb0000, -0x7000, 0xa0000, -0x7000 },
	} ;
	Sint32 *spd ;

	w->routine_3 ++ ;
	spd = spd_tbl[w->atck_level] ;
	w->rate_x = *spd++ ;
	w->rate_gx = *spd++ ;
	w->rate_y = *spd++ ;
	w->rate_gy = *spd ;
	if( !w->rl_flag ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 9 ) ;
	pl_se_set( w, 61 ) ;
}

/* off the ground as the frames ask */
static void pl14_blade1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		if( w->cg_type < 0 ){
			w->routine_3 ++ ;
			w->jump_flag = 1 ;
			ef_hop_set( w ) ;
			if( w->rl_flag ) w->xyz.x.w.h += 29 ;
			else w->xyz.x.w.h -= 29 ;
		}
		else w->cg_type = 0 ;
	}
}

static void pl14_blade2( PLAYER_WORK *w )
{
	if( !w->cg_type ) w->routine_3 ++ ;
	pl_jump_move( w ) ;
	if( w->rate_y <= 0 ){
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
	}
	pl_char_move( w ) ;
}

static void pl14_blade3( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( w->rate_y <= 0 ){
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
	}
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->rate_x /= 64 ;
		w->rate_gx = -w->rate_x ;
		pl_char_set( w, 2, w->atck_level + 12 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl14_blade4( PLAYER_WORK *w )
{
	if( pl14_jump_land_ck( w ) ){
		w->routine_3 ++ ;
		w->timer0 = 6 ;
		w->atck_flag = 0 ;
	}
	else {
		pl_char_move( w ) ;
		if( w->rate_y <= 0 ){
			w->rate_x = 0 ;
			w->rate_gx = 0 ;
		}
	}
}

static void pl14_blade5( PLAYER_WORK *w )
{
	w->timer0 -- ;
	if( !w->timer0 ) pl_nml_set( w ) ;
}

/*==============================================================*/
/*			The Vector Drain									*/
/*==============================================================*/
static void pl14_vector( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl14_vector0,
		pl14_vector1,
		pl14_vector2,
		pl14_vector3,
		pl14_vector4,
		pl14_vector5,
		pl14_vector6,
		pl14_vector7,
		pl14_vector8,
		pl14_vector9,
		pl14_vector10,
		pl_sp_end,
		pl14_vector_miss1,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl14_vector0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	pl_char_set( w, 0, 54 ) ;
}

/* the reach: a catch, or a miss */
static void pl14_vector1( PLAYER_WORK *w )
{
	if( w->cg_end_flag >= 0 ) pl_char_move( w ) ;
	else if( pl_catch_ck( w, 23 ) == 1 ){
		w->routine_3 = 3 ;
		pl_atck_gauge_add( w, 4 ) ;
		pl_catch_em_set( w ) ;
		pl_catch_voice_set( w ) ;
	}
	else {
		w->routine_3 ++ ;
		pl_char_set( w, 0, 56 ) ;
		pl_sound14_set( w ) ;
	}
}

static void pl14_vector2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 = 12 ;
		w->timer0 = 10 ;
	}
	else pl_char_move( w ) ;
}

static void pl14_vector_miss1( PLAYER_WORK *w )
{
	w->timer0 -- ;
	if( w->timer0 <= 0 ) pl_nml_set( w ) ;
}

static void pl14_vector3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		shl14_ef3_set( w, 6, 0 ) ;
		pl_char_set( w, 2, 15 ) ;
	}
	else pl_char_move( w ) ;
}

/* up with the opponent */
static void pl14_vector4( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		if( w->rl_flag ){
			w->rate_x = 0x40000 ;
			w->rate_gx = -0x1000 ;
		}
		else {
			w->rate_x = -0x40000 ;
			w->rate_gx = 0x1000 ;
		}
		w->rate_y = 0x34000 ;
		w->rate_gy = -0x1000 ;
		pl_jump_move( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl14_vector5( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		if( w->rl_flag ) w->rate_x = 0x8000 ;
		else w->rate_x = -0x8000 ;
		w->rate_y = 0x4000 ;
		w->rate_gx = w->rate_gy = 0 ;
	}
	pl_jump_move( w ) ;
	pl_char_move( w ) ;
}

static void pl14_vector6( PLAYER_WORK *w )
{
	if( w->cg_type < 0 ){
		w->routine_3 ++ ;
		if( w->rl_flag ) w->rate_gx = -0x4000 ;
		else w->rate_gx = 0x4000 ;
		w->rate_x = 0 ;
		w->rate_y = 0x1f000 ;
		w->rate_gy = -0x1000 ;
		pl_sound_set( w, 27 ) ;
	}
	pl_jump_move( w ) ;
	pl_char_move( w ) ;
}

static void pl14_vector7( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->rate_x = w->rate_gx = 0 ;
		w->rate_y = -0x28000 ;
		w->rate_gy = -0x4000 ;
	}
	pl_jump_move( w ) ;
	pl_char_move( w ) ;
}

/* down on the opponent */
static void pl14_vector8( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( w->xyz.y.w.h <= w->ground_y - 32 ){
		w->routine_3 ++ ;
		w->xyz.y.w.h = w->ground_y - 32 ;
		ef_slam_set( w, 0, 32 ) ;
		ef_land_shake_set( w, 0, 32 ) ;
		w->cg_ctr = 1 ;
		pl_catch_hit_set( w, 65 ) ;
		pl_char_set( w, 2, 16 ) ;
		PL14_LW( w )->move_timer = 14 ;
		pl_se_set( w, 52 ) ;
		pl_se_set( w->em_w, 5 ) ;
	}
	else pl_char_move( w ) ;
}

/* off the opponent */
static void pl14_vector9( PLAYER_WORK *w )
{
	PLAYER_WORK *em ;

	PL14_LW( w )->move_timer -- ;
	if( !PL14_LW( w )->move_timer ){
		em = w->em_w ;
		w->routine_3 ++ ;
		pl_catch_set( w, 66 ) ;
		pl_floor_set( w ) ;
		pl_floor_set( em ) ;
		pl_char_set( w, 2, 17 ) ;
		if( w->rl_flag ) w->rate_x = -0x28000 ;
		else w->rate_x = 0x28000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x5f000 ;
		w->rate_gy = -0x5000 ;
	}
}

static void pl14_vector10( PLAYER_WORK *w )
{
	if( pl14_jump_land_ck( w ) ){
		w->routine_3 ++ ;
		w->atck_flag = 0 ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			The kick down from the air, as a special move		*/
/*==============================================================*/
static void pl14_sdive( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl14_sdive0,
		pl14_sdive1,
		pl14_sdive2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl14_sdive0( PLAYER_WORK *w )
{
	Sint32 spd = -0x10000 ;

	w->routine_3 ++ ;
	w->low_atck_flag = 1 ;
	PL14_LW( w )->kick_hit_cnt = 0 ;
	w->rate_gy = -0x6800 ;
	w->rate_y /= 2 ;
	w->rate_x /= 2 ;
	if( w->rate_x >= 0 ){
		if( w->rate_x || !w->rl_flag ) spd = 0x10000 ;
	}
	w->rate_x += spd ;
	pl_char_set( w, 2, 40 ) ;
}

static void pl14_sdive1( PLAYER_WORK *w )
{
	if( pl14_jump_land_ck( w ) ){
		w->routine_3 = 3 ;
		w->atck_flag = 0 ;
		pl_char_set( w, 2, 42 ) ;
	}
	else if( w->att_hit_ok ){
		w->att_hit_ok = 0 ;
		PL14_LW( w )->kick_hit_cnt ++ ;
		if( PL14_LW( w )->kick_hit_cnt >= 3 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, 41 ) ;
		}
	}
	else pl_char_move( w ) ;
}

static void pl14_sdive2( PLAYER_WORK *w )
{
	if( pl14_jump_land_ck( w ) ){
		w->routine_3 ++ ;
		w->atck_flag = 0 ;
		pl_char_set( w, 2, 42 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The Darkness Illusion								*/
/*==============================================================*/
static void pl14_illusion( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl14_illusion0,
		pl14_illusion1,
		pl14_illusion2,
		pl14_illusion3,
		pl14_illusion4,
		pl14_illusion5,
		pl14_illusion6,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl14_illusion0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_level = 2 ;
	w->att_hit_ok = 0 ;
	if( w->jump_flag ) PL14_LW( w )->illusion_char = 34 ;
	else PL14_LW( w )->illusion_char = 29 ;
	w->jump_flag = 1 ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, PL14_LW( w )->illusion_char ) ;
}

/* the dash */
static void pl14_illusion1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -24, 72 ) ;
		if( w->rl_flag ) w->rate_x = 0x70000 ;
		else w->rate_x = -0x70000 ;
		w->rate_gx = w->rate_y = w->rate_gy = 0 ;
		PL14_LW( w )->move_timer = 48 ;
	}
	pl_char_move( w ) ;
}

static void pl14_illusion2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

/* a catch: up to the opponent and its hits; or a miss */
static void pl14_illusion3( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	Sint8 no = 34 ;

	if( w->att_hit_ok ){
		pl_sound53_set( w ) ;
		if( w->att_hit_ok == -1 ){
			w->routine_3 = 6 ;
			w->rate_gx = 0 ;
			if( w->rl_flag ) w->rate_x = -0x18000 ;
			else w->rate_x = 0x18000 ;
			w->rate_y = 0x70000 ;
			w->rate_gy = -0x5000 ;
			pl_char_set( w, 2, PL14_LW( w )->illusion_char + 3 ) ;
		}
		else {
			w->routine_3 ++ ;
			w->hit_stop = 60 ;
			em->hit_stop = 60 ;
			w->muteki_flag = 1 ;
			w->rl_flag = w->rl_waza ;
			w->kabe_flag = 0 ;
			PL14_LW( w )->move_timer = 10 ;
			if( w->rl_flag ) PL14_LW( w )->hold_x = 0x400000 ;
			else PL14_LW( w )->hold_x = -0x400000 ;
			w->xyz.x.l = em->xyz.x.l - PL14_LW( w )->hold_x ;
			w->xyz.y.l = em->xyz.y.l ;
			if( em->ground_y == em->xyz.y.w.h && PL14_LW( w )->illusion_char == 29 ) no = 29 ;
			PL14_LW( w )->illusion_char = no ;
			pl_char_set( w, 2, PL14_LW( w )->illusion_char + 1 ) ;
			PL14_LW( w )->hold_flag = 1 ;
			shl14_illusion_set( w ) ;
		}
	}
	else {
		PL14_LW( w )->move_timer -- ;
		if( PL14_LW( w )->move_timer <= 0 ){
			w->routine_3 = 6 ;
			pl_sound53_set( w ) ;
			if( pl_land_ck( w ) == 1 ){
				w->routine_3 = 7 ;
				pl_land_se_set( w ) ;
				w->jump_flag = 0 ;
				pl_land_ef_set( w, 0, 0 ) ;
				pl_floor_set( w ) ;
				pl_char_set( w, 0, 17 ) ;
			}
			else {
				w->rate_x = w->rate_gx = w->rate_y = 0 ;
				w->rate_gy = -0x5000 ;
				pl_char_set( w, 2, PL14_LW( w )->illusion_char + 4 ) ;
			}
		}
		else {
			pl_jump_move( w ) ;
			pl_char_move( w ) ;
		}
	}
}

/* the hits, the opponent held before her */
static void pl14_illusion4( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	PL14_LW( w )->move_timer -- ;
	if( PL14_LW( w )->move_timer <= 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, PL14_LW( w )->illusion_char + 2 ) ;
	}
	w->xyz.x.l = em->xyz.x.l - PL14_LW( w )->hold_x ;
	em->xyz.y.l = w->xyz.y.l ;
	pl_char_move( w ) ;
}

/* away off the opponent */
static void pl14_illusion5( PLAYER_WORK *w )
{
	Sint8 turn ;

	pl_char_move( w ) ;
	if( w->cg_type < 0 ){
		w->routine_3 ++ ;
		PL14_LW( w )->hold_flag = 0 ;
		w->jump_flag = 1 ;
		if( PL14_LW( w )->illusion_char == 29 ){
			w->rate_x = 0x42000 ;
			w->rate_gx = -0x500 ;
			w->rate_y = 0x78000 ;
			shl14_ef2_set( w, w, 0 ) ;
		}
		else {
			w->rate_x = -0x38000 ;
			w->rate_gx = 0x500 ;
			w->rate_y = 0x78000 ;
			shl14_ef2_set( w, w, 1 ) ;
		}
		w->rate_gy = -0x5800 ;
		if( w->rl_flag ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
	turn = w->cg_type ;
	turn &= 3 ;
	if( turn ){
		w->cg_type &= 0x8c ;
		w->rl_flag ^= turn ;
	}
}

static void pl14_illusion6( PLAYER_WORK *w )
{
	if( pl14_jump_land_ck( w ) ) w->routine_3 ++ ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The super combo by 63214 and a kick: off the screen and back, kicking	*/
/*==============================================================*/
static void pl14_sa7( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl14_sa7_0,
		pl14_sa7_1,
		pl14_sa7_2,
		pl14_sa7_3,
		pl14_sa7_4,
		pl14_sa7_5,
		pl14_sa7_6,
		pl14_sa7_7,
		pl14_sa7_8,
		pl14_sa7_9,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl14_sa7_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	w->dir = 0 ;
	w->timer1 = 0 ;
	w->xyz.y.w.h += 32 ;
	w->scroll_stop = 1 ;
	w->orig_cancel_ng = 1 ;
	pl_char_set( w, 2, 18 ) ;
	w->jump_flag = 1 ;
	pl_sa_freeze_set( w ) ;
}

static void pl14_sa7_1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -16, 58 ) ;
	}
}

static void pl14_sa7_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

/* across to a place by the screen's side, in eight frames */
static void pl14_sa7_3( PLAYER_WORK *w )
{
	Sint32 x ;
	Sint16 y ;

	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->timer0 = 8 ;
		w->wall_ng_flag = 1 ;
		x = scr_work.center_x.l ;
		if( w->rl_flag ) x += -0x800000 ;
		else x += 0x800000 ;
		x -= w->xyz.x.l ;
		x /= 8 ;
		w->rate_x = x ;
		w->rate_gx = w->rate_gy = 0 ;
		y = w->ground_y + 32 ;
		y -= w->xyz.y.w.h ;
		y /= 8 ;
		w->rate_y = y << 16 ;
	}
	pl_char_move( w ) ;
}

/* back from the far side */
static void pl14_sa7_4( PLAYER_WORK *w )
{
	w->timer0 -- ;
	if( w->timer0 <= 0 ){
		w->routine_3 ++ ;
		if( shl14_ef3_set( w, 0, 0 ) ) ;
		w->timer0 = 8 ;
		w->kabe_flag = 0 ;
		if( w->rl_flag ) w->rate_x = 0x100000 ;
		else w->rate_x = -0x100000 ;
		w->rate_y = 0 ;
		pl_sound_set( w, 40 ) ;
		pl_sound_set( w, 26 ) ;
	}
	pl_jump_move( w ) ;
	pl_char_move( w ) ;
}

static void pl14_sa7_5( PLAYER_WORK *w )
{
	w->timer0 -- ;
	if( w->timer0 <= 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* on until she is far enough from the screen's middle */
static void pl14_sa7_6( PLAYER_WORK *w )
{
	Sint32 len ;

	pl_jump_move( w ) ;
	len = w->xyz.x.l - scr_work.center_x.l ;
	if( len < 0 ) len = -len ;
	if( len > 0xa00000 ){
		w->dir = 1 ;
		if( len > 0x1800000 ){
			w->routine_3 ++ ;
			w->dir = 0 ;
			w->timer0 = 4 ;
		}
	}
	pl_char_move( w ) ;
}

/* in again from the screen's side, high or low as the stick asks */
static void pl14_sa7_7( PLAYER_WORK *w )
{
	w->timer0 -- ;
	if( w->timer0 <= 0 ){
		w->routine_3 ++ ;
		w->timer0 = 12 ;
		w->rate_y = w->rate_gy = 0 ;
		pl_floor_set( w ) ;
		if( !w->cpu_flag && w->atck_sw & ( KEY_UP | KEY_DOWN ) ){
			if( w->atck_sw & KEY_UP ){
				if( 1 ) w->xyz.y.w.h += 128 ;
				else w->xyz.y.w.h += 128 ;	/* never run */
				w->rate_gy = -0x800 ;
			}
			else {
				w->xyz.y.w.h += 33 ;
				w->rate_gy = -0xd80 ;
			}
		}
		else {
			w->xyz.y.w.h += 80 ;
			w->rate_gy = -0x800 ;
		}
		w->rl_flag ^= 1 ;
		if( w->rl_flag ){
			w->rate_x = 0x80000 ;
			w->rate_gx = -0x1000 ;
		}
		else {
			w->rate_x = -0x80000 ;
			w->rate_gx = 0x1000 ;
		}
		pl_jump_move( w ) ;
		pl_char_set( w, 2, 57 ) ;
	}
	pl_char_move( w ) ;
}

/* a kick if one is pressed, else on to the floor */
static void pl14_sa7_8( PLAYER_WORK *w )
{
	if( w->timer0 ){
		w->timer0 -- ;
		if( w->timer0 <= 0 ){
			w->low_atck_flag = 1 ;
			w->att_hit_ok = 0 ;
			w->orig_cancel_ng = 0 ;
			w->dir = 1 ;
		}
	}
	if( !w->cpu_flag && !( w->rl_sw.on & KEY_KICK ) ){
		if( pl14_jump_land_ck( w ) ){
			w->routine_3 = 10 ;
			w->scroll_stop = 0 ;
			pl_sound53_set( w ) ;
		}
		else pl_char_move( w ) ;
		if( w->dir ) w->muteki_flag = 0 ;
	}
	else {
		w->routine_3 ++ ;
		w->att_hit_ok = 0 ;
		w->dir = 1 ;
		pl_char_set( w, 2, w->atck_level + 24 ) ;
		if( w->dir ) w->muteki_flag = 0 ;
	}
}

static void pl14_sa7_9( PLAYER_WORK *w )
{
	if( pl14_jump_land_ck( w ) ){
		w->routine_3 ++ ;
		w->atck_flag = 0 ;
		pl_sound53_set( w ) ;
		w->scroll_stop = 0 ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl14_chouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl14_chouhatsu0,
		pl14_chouhatsu1,
		pl14_chouhatsu2,
		pl14_chouhatsu3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl14_chouhatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
	pl_chouhatsu_set( w ) ;
	pl_char_set( w, 2, 27 ) ;
	pl_sound_set( w, 17 ) ;
}

/* up, slowly */
static void pl14_chouhatsu1( PLAYER_WORK *w )
{
	if( w->cg_end_flag ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->timer0 = 72 ;
		w->rate_x = w->rate_gx = 0 ;
		w->rate_y = 0x14000 ;
		w->rate_gy = -0x600 ;
	}
	pl_char_move( w ) ;
}

static void pl14_chouhatsu2( PLAYER_WORK *w )
{
	w->timer0 -- ;
	if( w->timer0 <= 0 ){
		w->routine_3 ++ ;
		w->rate_y = 0 ;
		w->rate_gy = -0x6800 ;
		pl_char_set( w, 2, 28 ) ;
	}
	pl_jump_move( w ) ;
	pl_char_move( w ) ;
}

static void pl14_chouhatsu3( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_floor_set( w ) ;
		pl_nml_set( w ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The same super combo, from a cancel					*/
/*==============================================================*/
static void pl14_sp12( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl14_sa7_0,
		pl14_sa7_1,
		pl14_sa7_2,
		pl14_sa7_3,
		pl14_sa7_4,
		pl14_sa7_5,
		pl14_sa7_6,
		pl14_sp12_7,
		pl14_sa7_8,
		pl14_sa7_9,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

/* in again from the screen's side, higher for the strong kicks; a kick if one is pressed */
static void pl14_sp12_7( PLAYER_WORK *w )
{
	w->timer0 -- ;
	if( w->timer0 <= 0 ){
		w->routine_3 ++ ;
		w->timer0 = 12 ;
		w->rate_y = w->rate_gy = 0 ;
		pl_floor_set( w ) ;
		if( w->atck_level ){
			w->xyz.y.w.h += 48 ;
			w->rate_gy = -0xd80 ;
		}
		else {
			w->xyz.y.w.h += 24 ;
			w->rate_gy = -0x800 ;
		}
		w->rl_flag ^= 1 ;
		if( w->rl_flag ){
			w->rate_x = 0x80000 ;
			w->rate_gx = -0x1000 ;
		}
		else {
			w->rate_x = -0x80000 ;
			w->rate_gx = 0x1000 ;
		}
		pl_jump_move( w ) ;
		if( !w->dir && !w->cpu_flag && w->rl_sw.on & KEY_KICK ){
			w->dir = 1 ;
			pl_char_set( w, 2, w->atck_level + 24 ) ;
		}
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			The Silhouette Blade: the Shadow Blade as a super combo			*/
/*==============================================================*/
static void pl14_silhouette( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl14_silhouette_0,
		pl14_silhouette_1,
		pl14_silhouette_2,
		pl14_silhouette_3,
		pl14_silhouette_4,
		pl14_silhouette_5,
		pl14_blade4,
		pl14_blade5,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl14_silhouette_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x70000 ;
		w->rate_gx = -0x5000 ;
		break ;
	case 1 :
		w->rate_x = 0x90000 ;
		w->rate_gx = -0x6000 ;
		break ;
	case 2 :
		w->rate_x = 0xb0000 ;
		w->rate_gx = -0x7000 ;
		break ;
	}
	w->rate_y = 0xa0000 ;
	w->rate_gy = -0x7000 ;
	if( !w->rl_flag ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 44 ) ;
	pl_se_set( w, 61 ) ;
}

static void pl14_silhouette_1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -24, 72 ) ;
	}
}

static void pl14_silhouette_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

static void pl14_silhouette_3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		if( w->cg_type < 0 ){
			w->routine_3 ++ ;
			w->jump_flag = 1 ;
			ef_hop_set( w ) ;
		}
		else w->cg_type = 0 ;
	}
}

static void pl14_silhouette_4( PLAYER_WORK *w )
{
	if( !w->cg_type ) w->routine_3 ++ ;
	pl_jump_move( w ) ;
	pl_char_move( w ) ;
}

static void pl14_silhouette_5( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->rate_x /= 64 ;
		w->rate_gx = -w->rate_x ;
		pl_char_set( w, 2, 12 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The EX move: a Shadow Blade							*/
/*==============================================================*/
static void pl14_ex( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl14_ex0,
		pl14_ex1,
		pl14_ex2,
		pl14_ex3,
		pl14_ex4,
		pl14_ex5,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl14_ex0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0x7c000 ;
	w->rate_gx = -0x6c00 ;
	w->rate_y = 0x78000 ;
	w->rate_gy = -0x6400 ;
	if( !w->rl_flag ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
	pl_char_set( w, 2, 49 ) ;
	pl_se_set( w, 61 ) ;
}

static void pl14_ex1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		if( w->cg_type < 0 ){
			w->routine_3 ++ ;
			w->jump_flag = 1 ;
			ef_hop_set( w ) ;
			if( w->rl_flag ) w->xyz.x.w.h += 29 ;
			else w->xyz.x.w.h -= 29 ;
		}
		else w->cg_type = 0 ;
	}
}

static void pl14_ex2( PLAYER_WORK *w )
{
	if( !w->cg_type ) w->routine_3 ++ ;
	pl_jump_move( w ) ;
	if( w->rate_y <= 0 ){
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
	}
	pl_char_move( w ) ;
}

static void pl14_ex3( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( w->rate_y <= 0 ){
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
	}
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->rate_x /= 64 ;
		w->rate_gx = -w->rate_x ;
		pl_char_set( w, 2, 50 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl14_ex4( PLAYER_WORK *w )
{
	if( pl14_jump_land_ck( w ) ){
		w->routine_3 ++ ;
		w->timer0 = 6 ;
		w->atck_flag = 0 ;
	}
	else {
		pl_char_move( w ) ;
		if( w->rate_y <= 0 ){
			w->rate_x = 0 ;
			w->rate_gx = 0 ;
		}
	}
}

static void pl14_ex5( PLAYER_WORK *w )
{
	w->timer0 -- ;
	if( !w->timer0 ) pl_nml_set( w ) ;
}

/* her fall: 1 once she lands */
static Uint8 pl14_jump_land_ck( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_floor_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 0, 17 ) ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			Her dash: a flight forward, held by the stick		*/
/****************************************************************/
void pl14_dash( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl14_dash0,
		pl14_dash1,
		pl14_dash2,
		pl14_dash3,
		pl14_dash4,
		pl14_dash5,
	} ;

	tbl[w->routine_3]( w ) ;
}

/* off the floor */
static void pl14_dash0( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type != 0 ) return ;
	w->stand_flag = 0 ;
	w->jump_flag = 1 ;
	w->routine_3 ++ ;
	w->rate_x = *w->run_spd_tbl ;
	w->rate_gx = 0 ;
	w->rate_y = 0x20000 ;
	w->rate_gy = -0x5000 ;
	w->timer0 = 12 ;
	w->timer1 = 127 ;
	pl_spd_dir_set( w ) ;
	pl_char_set( w, 0, 37 ) ;
}

/* the flight, as long as the stick holds it; up to the forward and up */
static void pl14_dash1( PLAYER_WORK *w )
{
	Sint32 spd ;

	pl_move_x( w ) ;
	w->xyz.y.l += w->rate_y ;
	if( w->xyz.y.w.h > ( Sint16 )( w->ground_y + 128 ) ){
		w->xyz.y.w.h = w->ground_y + 128 ;
		w->timer1 = 0 ;
	}
	pl_char_move( w ) ;
	if( w->timer0 == 0 ){
		if( w->cpu_flag == 0 ){
			spd = 0 ;
			if( pl_catch_req_ck( w ) == 1 ){
				pl_sound53_set( w ) ;
				w->rl_flag = w->rl_waza ;
				w->rate_gy = -0x5000 ;
				if( w->rate_y > 0 ) w->rate_y = spd ;
				pl_catch_start( w ) ;
			}
			else if( pl_nml_atck_ck( w ) == 1 ){
				pl_sound53_set( w ) ;
				w->rl_flag = w->rl_waza ;
				w->rate_x = w->rate_x / 2 ;
				w->rate_gy = -0x5000 ;
				if( w->rate_y > 0 ) w->rate_y = spd ;
				pl_jump_atck_set( w ) ;
			}
			else if( !( w->pl_sw.now & ( KEY_UP | KEY_FORWARD ) ) || -- w->timer1 <= 0 ){
				pl14_dash_drop( w ) ;
				pl_char_set( w, 0, 51 ) ;
			}
			else if( w->pl_sw.now & KEY_UP ){
				w->routine_3 ++ ;
				w->rate_x = w->rate_x / 2 ;
				w->rate_y = 0x58000 ;
				pl_char_set( w, 0, 32 ) ;
			}
		}
	}
	else w->timer0 -- ;
}

/* up */
static void pl14_dash2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move_x( w ) ;
	w->xyz.y.l += w->rate_y ;
	if( w->xyz.y.w.h > ( Sint16 )( w->ground_y + 128 ) ){
		w->xyz.y.w.h = w->ground_y + 128 ;
		w->timer1 = 0 ;
	}
	if( pl_land_ck( w ) == 1 && w->rate_y < 0 ){
		w->atck_flag = 0 ;
		w->chain_sw = 0 ;
		w->chained_flag = 0 ;
		pl14_dash_land( w ) ;
	}
	if( w->timer1 ) w->timer1 -- ;
	if( w->cpu_flag ) return ;
	if( pl_catch_req_ck( w ) == 1 ){
		pl_sound53_set( w ) ;
		w->rl_flag = w->rl_waza ;
		w->rate_gy = -0x5000 ;
		if( w->rate_y > 0 ) w->rate_y = +0 ;	/* +0 in a register of its own */
		pl_catch_start( w ) ;
	}
	else if( pl_nml_atck_ck( w ) == 1 ){
		pl_sound53_set( w ) ;
		w->rl_flag = w->rl_waza ;
		w->rate_gy = -0x5000 ;
		if( w->rate_y > 0 ) w->rate_y = +0 ;	/* +0 in a register of its own */
		w->rate_x /= 2 ;
		pl_jump_atck_set( w ) ;
	}
	else if( !( w->pl_sw.now & ( KEY_UP | KEY_FORWARD ) ) || w->timer1 <= 0 ) pl14_dash_fall( w ) ;
}

/* the fall */
static void pl14_dash3( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( w->xyz.y.w.h > ( Sint16 )( w->ground_y + 128 ) ){
		w->xyz.y.w.h = w->ground_y + 128 ;
		w->timer1 = 0 ;
	}
	if( pl_land_ck( w ) == 1 && w->rate_y < 0 ){
		pl_sound53_set( w ) ;
		w->atck_flag = 0 ;
		w->chain_sw = 0 ;
		w->chained_flag = 0 ;
		pl14_dash_land( w ) ;
	}
	pl_char_move( w ) ;
	if( w->timer0 == 0 ){
		if( w->cpu_flag == 0 ){
			if( pl_catch_req_ck( w ) == 1 ){
				pl_sound53_set( w ) ;
				w->rl_flag = w->rl_waza ;
				if( w->rate_y > 0 ) w->rate_y = +0 ;	/* +0 in a register of its own */
				w->rate_gy = -0x5000 ;
				pl_catch_start( w ) ;
			}
			else if( pl_nml_atck_ck( w ) == 1 ){
				pl_sound53_set( w ) ;
				w->rl_flag = w->rl_waza ;
				if( w->rate_y > 0 ) w->rate_y = +0 ;	/* +0 in a register of its own */
				w->rate_gy = -0x5000 ;
				pl_jump_atck_set( w ) ;
			}
		}
	}
	else w->timer0 -- ;
}

static void pl14_dash4( PLAYER_WORK *w )
{
	pl14_dash3( w ) ;
}

/* landed */
static void pl14_dash5( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( pl_crouch_ck( w ) == 1 ) pl_crouch_set( w ) ;
		else pl_nml_set( w ) ;
	}
	pl_char_move( w ) ;
}

/* on to the fall */
static void pl14_dash_fall( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	pl_sound53_set( w ) ;
	if( w->rate_y > 0 ) w->rate_y = 0 ;
	w->rate_gy = -0x5000 ;
	pl_char_set( w, 0, 51 ) ;
}

/* the stick let go: down, at half the speed */
static void pl14_dash_drop( PLAYER_WORK *w )
{
	w->routine_3 = 4 ;
	pl_sound53_set( w ) ;
	if( w->rate_x < 0 ){
		w->rate_x = -w->rate_x ;
		w->rate_x = w->rate_x / 2 ;
		w->rate_x = -w->rate_x ;
	}
	else w->rate_x = w->rate_x / 2 ;
	if( w->rate_y > 0 ) w->rate_y = 0 ;
	w->rate_gy = -0x5000 ;
}

static void pl14_dash_land( PLAYER_WORK *w )
{
	w->routine_3 = 5 ;
	w->jump_flag = 0 ;
	pl_land_se_set( w ) ;
	pl_land_ef_set( w, 0, 0 ) ;
	pl_floor_set( w ) ;
	pl_char_set( w, 0, 38 ) ;
}

/****************************************************************/
/*			The throws											*/
/****************************************************************/
void pl14_catch( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl14_catch0,
		pl14_catch1,
		pl14_catch2,
		pl_sp_end,
	} ;
	static void ( *b_tbl[] )( PLAYER_WORK *w ) = {
		pl14_bcatch0,
		pl14_bcatch1,
		pl14_bcatch2,
		pl14_bcatch3,
		pl14_bcatch4,
		pl_sp_end,
	} ;
	static void ( *j_tbl[] )( PLAYER_WORK *w ) = {
		pl14_jcatch0,
		pl14_vector5,
		pl14_vector6,
		pl14_vector7,
		pl14_jcatch4,
		pl14_jcatch5,
		pl14_vector10,
		pl_sp_end,
	} ;

	if( w->atck_type ){
		j_tbl[w->routine_3]( w ) ;
		pl_catch_move( w ) ;
	}
	else if( w->catch_pk ) b_tbl[w->routine_3]( w ) ;
	else {
		tbl[w->routine_3]( w ) ;
		pl_catch_move( w ) ;
	}
}

static void pl14_catch0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 0 ) ;
}

/* slammed down */
static void pl14_catch1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		pl_catch_hit_set( w, 67 ) ;
		w->cg_ctr = 2 ;
		w->timer1 = 14 ;
		w->scroll_stop = 0 ;
		quake_set( 0 ) ;
		ef_slam_set( w, -48, 0 ) ;
		pl_se_set( w->em_w, 5 ) ;
	}
	pl_char_move( w ) ;
}

static void pl14_catch2( PLAYER_WORK *w )
{
	w->timer1 -- ;
	if( w->timer1 <= 0 ){
		w->routine_3 ++ ;
		pl_catch_set( w, 21 ) ;
		pl_floor_set( w->em_w ) ;
	}
}

/* thrown the other way, into the screen's side */
static void pl14_bcatch0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 1 ) ;
}

static void pl14_bcatch1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		if( w->cg_type < 0 ){
			w->routine_3 ++ ;
			em->jump_flag = 1 ;
			em->rate_gy = 0 ;
			em->rate_y = 0 ;
			if( w->rl_flag ){
				em->rate_x = 0x20000 ;
				em->rate_gx = 0x10000 ;
				em->xyz.x.w.h = w->xyz.x.w.h + 96 ;
			}
			else {
				em->rate_x = -0x20000 ;
				em->rate_gx = -0x10000 ;
				em->xyz.x.w.h = w->xyz.x.w.h - 96 ;
			}
		}
		else {
			w->cg_type = 0 ;
			shl14_ef3_set( w, 8, 0 ) ;
		}
	}
	pl_catch_move( w ) ;
}

/* until the opponent meets the screen's side */
static void pl14_bcatch2( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	pl_jump_move( em ) ;
	if( !w->rl_flag ){
		if( em->kabe_flag == 1 ) goto hit ;
		return ;
	}
	if( em->kabe_flag != 2 ) return ;
hit :
	w->routine_3 ++ ;
	w->scroll_stop = 1 ;
	w->timer1 = 10 ;
	pl_se_set( w, 52 ) ;
	pl_se_set( w->em_w, 5 ) ;
	pl_catch_set( w, 22 ) ;
}

static void pl14_bcatch3( PLAYER_WORK *w )
{
	if( w->timer1 ){
		w->timer1 -- ;
		if( w->timer1 <= 0 ){
			w->routine_3 ++ ;
			w->timer1 = 32 ;
			w->scroll_stop = 0 ;
		}
	}
	pl_char_move( w ) ;
}

static void pl14_bcatch4( PLAYER_WORK *w )
{
	w->timer1 -- ;
	if( w->timer1 <= 0 ){
		w->routine_3 ++ ;
		w->dir = 1 ;
		pl_char_set( w, 2, 39 ) ;
	}
}

/* in the air: up with the opponent, as the Vector Drain */
static void pl14_jcatch0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_sound_set( w, 40 ) ;
	pl_char_set( w, 2, 43 ) ;
	if( w->rl_flag ){
		w->rate_x = 0x40000 ;
		w->rate_gx = -0x1000 ;
	}
	else {
		w->rate_x = -0x40000 ;
		w->rate_gx = 0x1000 ;
	}
	w->rate_y = 0x20000 ;
	w->rate_gy = -0x1000 ;
	pl_jump_move( w ) ;
}

/* down on the opponent */
static void pl14_jcatch4( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( w->xyz.y.w.h <= w->ground_y - 32 ){
		w->routine_3 ++ ;
		ef_slam_set( w, 0, 32 ) ;
		ef_land_shake_set( w, 0, 32 ) ;
		w->cg_ctr = 1 ;
		pl_catch_hit_set( w, 104 ) ;
		pl_char_set( w, 2, 16 ) ;
		PL14_LW( w )->move_timer = 14 ;
		pl_se_set( w, 52 ) ;
		pl_se_set( w->em_w, 5 ) ;
	}
	else pl_char_move( w ) ;
}

/* off the opponent */
static void pl14_jcatch5( PLAYER_WORK *w )
{
	PLAYER_WORK *em ;

	PL14_LW( w )->move_timer -- ;
	if( !PL14_LW( w )->move_timer ){
		em = w->em_w ;
		w->routine_3 ++ ;
		pl_catch_set( w, 74 ) ;
		pl_floor_set( w ) ;
		pl_floor_set( em ) ;
		pl_char_set( w, 2, 17 ) ;
		if( w->rl_flag ) w->rate_x = -0x28000 ;
		else w->rate_x = 0x28000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x5f000 ;
		w->rate_gy = -0x5000 ;
#ifndef CVS2_REV2
		ef_slam_set( w, 0, 0 ) ;
#endif
	}
}
