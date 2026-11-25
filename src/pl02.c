/* Chun-Li (character 02): her entrance, normal attacks, special moves and super combos, each a run
   of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl02_def.h"

static void pl02_t3_0( PLAYER_WORK *w ) ;
static void pl02_t3_1( PLAYER_WORK *w ) ;
static void pl02_t3_2( PLAYER_WORK *w ) ;
static void pl02_t3_3( PLAYER_WORK *w ) ;
static void pl02_appear_set( PLAYER_WORK *w ) ;
static void pl02_appear_main( PLAYER_WORK *w ) ;
static void pl02_appear_nml( PLAYER_WORK *w ) ;
static void pl02_appear20( PLAYER_WORK *w ) ;
static void pl02_appear23( PLAYER_WORK *w ) ;
static void pl02_appear23_0( PLAYER_WORK *w ) ;
static void pl02_appear23_1( PLAYER_WORK *w ) ;
static void pl02_appear23_2( PLAYER_WORK *w ) ;
static void pl02_appear23_3( PLAYER_WORK *w ) ;
static void pl02_appear23_4( PLAYER_WORK *w ) ;
static void pl02_appear23_5( PLAYER_WORK *w ) ;
static void pl02_appear44( PLAYER_WORK *w ) ;
static void pl02_appear_etc( PLAYER_WORK *w ) ;
static void pl02_atck_p0( PLAYER_WORK *w ) ;
static void pl02_atck_k0( PLAYER_WORK *w ) ;
static void pl02_atck_k2( PLAYER_WORK *w ) ;
static void pl02_atck_k3( PLAYER_WORK *w ) ;
static void pl02_atck_k4( PLAYER_WORK *w ) ;
static void pl02_atck_k5( PLAYER_WORK *w ) ;
static void pl02_atck_cp0( PLAYER_WORK *w ) ;
static void pl02_atck_ck0( PLAYER_WORK *w ) ;
static void pl02_atck_ck2( PLAYER_WORK *w ) ;
static void pl02_atck_ck3( PLAYER_WORK *w ) ;
static void pl02_yousou0( PLAYER_WORK *w ) ;
static void pl02_yousou1( PLAYER_WORK *w ) ;
static void pl02_yousou2( PLAYER_WORK *w ) ;
int pl02_ex_ck( PLAYER_WORK *w ) ;
static int senretsu_ck( PLAYER_WORK *w ) ;
static int kikoushou_ck( PLAYER_WORK *w ) ;
static int bird_ck( PLAYER_WORK *w ) ;
static int kikou_ck( PLAYER_WORK *w ) ;
static int hyaku_ck( PLAYER_WORK *w ) ;
static int chouhatsu_ck( PLAYER_WORK *w ) ;
static void pl02_bird( PLAYER_WORK *w ) ;
static void pl02_bird0( PLAYER_WORK *w ) ;
static void pl02_bird1( PLAYER_WORK *w ) ;
static void pl02_bird2( PLAYER_WORK *w ) ;
static void pl02_bird3( PLAYER_WORK *w ) ;
static void pl02_chouhatsu( PLAYER_WORK *w ) ;
static void pl02_chouhatsu0( PLAYER_WORK *w ) ;
static void pl02_kikou( PLAYER_WORK *w ) ;
static void pl02_kikou0( PLAYER_WORK *w ) ;
static void pl02_kikou1( PLAYER_WORK *w ) ;
static void pl02_senretsu( PLAYER_WORK *w ) ;
static void pl02_senretsu0( PLAYER_WORK *w ) ;
static void pl02_senretsu1( PLAYER_WORK *w ) ;
static void pl02_senretsu2( PLAYER_WORK *w ) ;
static void pl02_senretsu3( PLAYER_WORK *w ) ;
static void pl02_senretsu4( PLAYER_WORK *w ) ;
static void pl02_senretsu5( PLAYER_WORK *w ) ;
static void pl02_senretsu6( PLAYER_WORK *w ) ;
static void pl02_hyaku( PLAYER_WORK *w ) ;
static void pl02_hyaku0( PLAYER_WORK *w ) ;
static void pl02_hyaku1( PLAYER_WORK *w ) ;
static void pl02_hyaku2( PLAYER_WORK *w ) ;
static void pl02_kikoushou( PLAYER_WORK *w ) ;
static void pl02_kikoushou0( PLAYER_WORK *w ) ;
static void pl02_kikoushou1( PLAYER_WORK *w ) ;
static void pl02_kikoushou2( PLAYER_WORK *w ) ;
static void pl02_kikoushou3( PLAYER_WORK *w ) ;
static void pl02_kikoushou4( PLAYER_WORK *w ) ;
static void pl02_kikoushou5( PLAYER_WORK *w ) ;
static void pl02_ex( PLAYER_WORK *w ) ;
static void pl02_ex0( PLAYER_WORK *w ) ;
static void pl02_catch_set( PLAYER_WORK *w ) ;
static void pl02_catch_main( PLAYER_WORK *w ) ;
static void pl02_catch0( PLAYER_WORK *w ) ;
static void pl02_catch0_0( PLAYER_WORK *w ) ;
static void pl02_jcatch( PLAYER_WORK *w ) ;
static void pl02_jcatch0( PLAYER_WORK *w ) ;
static void pl02_jcatch1( PLAYER_WORK *w ) ;
static void pl02_catch1( PLAYER_WORK *w ) ;
static void pl02_catch1_0( PLAYER_WORK *w ) ;

/****************************************************************/
void pl02_ef_set( PLAYER_WORK *w )
{
	shl02_ef_init( w ) ;
}

/****************************************************************/
void pl02_t3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl02_t3_0,
		pl02_t3_1,
		pl02_t3_2,
		pl02_t3_3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl02_t3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl02_t3_1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl02_t3_2( PLAYER_WORK *w )
{
	static Uint8 no_tbl[] = { 0, 1, 2, 3, 4, 4 } ;

	w->routine_3 ++ ;
	if( Sys->finish_type == 1 ){
		w->win_no = 5 ;
		pl_char_set( w, 0, 49 ) ;
	}
	else pl_char_set( w, 0, no_tbl[w->win_no] + 44 ) ;
}

static void pl02_t3_3( PLAYER_WORK *w )
{
	pl_act_end( w ) ;
}

/****************************************************************/
/*			The entrance: by the opponent, her own against		*/
/*			characters 20, 23 and 44 and one for thirteen more	*/
/****************************************************************/
void pl02_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl02_appear_set,
		pl02_appear_main,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl02_appear_set( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	w->routine_3 ++ ;
	PL02_LW( w )->move_step = 0 ;
	switch( em->pl_type ){
	case PL_MAI :
		w->type = 1 ;
		break ;
	case PL_YAMAZAKI :
		w->type = 2 ;
		break ;
	case PL_YUN :
		w->type = 3 ;
		break ;
	case PL_VEGA :
	case PL_BISON :
	case PL_AKUMA :
	case PL_IORI :
	case PL_GEESE :
	case PL_RAIDEN :
	case PL_RUGAL :
	case PL_VICE :
	case PL_OROCHI_IORI :
	case PL_BALROG :
	case PL_SHIN_GOUKI :
	case PL_GOD_RUGAL :
	case PL_ROLENTO :
		w->type = 4 ;
		break ;
	default :
		w->type = 0 ;
		break ;
	}
	if( w->pl_index == Sys->winner && w->type == 0 ) pl_nml_set( w ) ;
	else pl02_appear_main( w ) ;
}

static void pl02_appear_main( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl02_appear_nml,
		pl02_appear20,
		pl02_appear23,
		pl02_appear44,
		pl02_appear_etc,
	} ;

	tbl[w->type]( w ) ;
}

static void pl02_appear_nml( PLAYER_WORK *w )
{
	if( !PL02_LW( w )->move_step ){
		PL02_LW( w )->move_step ++ ;
		if( ( random() & 1 ) == 0 ) pl_char_set( w, 0, 36 ) ;
		else pl_char_set( w, 0, 90 ) ;
	}
	else {
		if( Sys->move_stop ) return ;
		pl_char_move( w ) ;
		if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	}
}

static void pl02_appear20( PLAYER_WORK *w )
{
	if( PL02_LW( w )->move_step ){
		if( Sys->move_stop ) return ;
		pl_char_move( w ) ;
	}
	switch( PL02_LW( w )->move_step ){
	case 0 :
		PL02_LW( w )->move_step ++ ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		pl_char_set( w, 0, 80 ) ;
		break ;
	case 1 :
	case 3 :
		if( w->cg_type ){
			PL02_LW( w )->move_step ++ ;
			w->timer0 = pl_voice_set( w, w->cg_type ) ;
		}
		break ;
	case 2 :
	case 4 :
		if( -- w->timer0 == 0 ){
			PL02_LW( w )->move_step ++ ;
			w->timer1 ++ ;
			pl_char_set( w, 0, w->timer1 + 80 ) ;
		}
		break ;
	case 5 :
		if( w->cg_end_flag < 0 ){
			w->timer1 = 0 ;
			pl_nml_set( w ) ;
		}
		break ;
	}
}

static void pl02_appear23( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl02_appear23_0,
		pl02_appear23_1,
		pl02_appear23_2,
		pl02_appear23_3,
		pl02_appear23_4,
		pl02_appear23_5,
	} ;

	tbl[PL02_LW( w )->move_step]( w ) ;
}

static void pl02_appear23_0( PLAYER_WORK *w )
{
	PL02_LW( w )->move_step ++ ;
	pl_char_set( w, 0, 83 ) ;
	PL02_LW( w )->prop_kick_flag = 0 ;
	w->timer0 = 1 ;
	w->timer1 = 0 ;
}

static void pl02_appear23_1( PLAYER_WORK *w )
{
	if( Sys->move_stop ) return ;
	if( w->timer0 -- == 0 ){
		PL02_LW( w )->move_step ++ ;
		shl02_ef_set( w, 0, 0 ) ;
		pl_sound_set( w, 33 ) ;
		w->timer0 = 89 ;
	}
}

static void pl02_appear23_2( PLAYER_WORK *w )
{
	if( w->timer0 -- == 0 ){
		PL02_LW( w )->move_step ++ ;
		pl_sound_set( w, 34 ) ;
		w->timer0 = 134 ;
		w->timer0 -= 15 ;
	}
}

static void pl02_appear23_3( PLAYER_WORK *w )
{
	if( w->timer0 == 55 ) w->timer1 = 1 ;
	if( w->timer0 -- == 0 ){
		PL02_LW( w )->move_step ++ ;
		PL02_LW( w )->prop_kick_flag = 1 ;
		pl_sound_set( w, 35 ) ;
		w->timer0 = -1 ;
	}
}

static void pl02_appear23_4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->timer0 < 0 ){
		if( w->cg_type != 0 ){
			w->cg_type = 0 ;
			w->timer0 = pl_voice_set( w, 5 ) ;
		}
	}
	else if( -- w->timer0 == 0 ){
		PL02_LW( w )->move_step ++ ;
		pl_char_set( w, 0, 84 ) ;
	}
}

static void pl02_appear23_5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

static void pl02_appear44( PLAYER_WORK *w )
{
	if( PL02_LW( w )->move_step ){
		if( Sys->move_stop ) return ;
		pl_char_move( w ) ;
	}
	switch( PL02_LW( w )->move_step ){
	case 0 :
		PL02_LW( w )->move_step ++ ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		pl_char_set( w, 0, 85 ) ;
		break ;
	case 1 :
	case 3 :
		if( w->cg_type ){
			PL02_LW( w )->move_step ++ ;
			w->timer0 = pl_voice_set( w, w->cg_type ) ;
		}
		break ;
	case 2 :
	case 4 :
		if( -- w->timer0 == 0 ){
			PL02_LW( w )->move_step ++ ;
			w->timer1 ++ ;
			pl_char_set( w, 0, w->timer1 + 85 ) ;
		}
		break ;
	case 5 :
		if( w->cg_end_flag < 0 ){
			w->timer1 = 0 ;
			pl_nml_set( w ) ;
		}
		break ;
	}
}

static void pl02_appear_etc( PLAYER_WORK *w )
{
	if( PL02_LW( w )->move_step ){
		if( Sys->move_stop ) return ;
		pl_char_move( w ) ;
	}
	switch( PL02_LW( w )->move_step ){
	case 0 :
		PL02_LW( w )->move_step ++ ;
		w->timer0 = 0 ;
		pl_char_set( w, 0, 88 ) ;
		break ;
	case 1 :
		if( w->cg_type ){
			PL02_LW( w )->move_step ++ ;
			w->timer0 = pl_voice_set( w, 6 ) ;
		}
		break ;
	case 2 :
		if( -- w->timer0 == 0 ){
			PL02_LW( w )->move_step ++ ;
			pl_char_set( w, 0, 89 ) ;
		}
		break ;
	case 3 :
		if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
		break ;
	}
}

/****************************************************************/
/*			The normal attacks: standing, crouching, and the	*/
/*			stomp's steps (1fc 2)								*/
/****************************************************************/
void pl02_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl02_atck_p0,
		pl_atck_wait,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl02_atck_k0,
		pl_atck_wait,
		pl02_atck_k2,
		pl02_atck_k3,
		pl02_atck_k4,
		pl02_atck_k5,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl02_atck_cp0,
		pl_atck_wait,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl02_atck_ck0,
		pl_atck_wait,
		pl02_atck_ck2,
		pl02_atck_ck3,
	} ;
	static void ( *j_tbl[] )( PLAYER_WORK *w ) = {
		pl02_yousou0,
		pl02_yousou1,
		pl02_yousou2,
	} ;

	if( w->atck_type == 0 ){
		w->stand_flag = 0 ;
		if( !w->atck_pk ) p_tbl[w->routine_3]( w ) ;
		else k_tbl[w->routine_3]( w ) ;
	}
	else if( w->atck_type == 1 ){
		w->stand_flag = 1 ;
		if( !w->atck_pk ) cp_tbl[w->routine_3]( w ) ;
		else ck_tbl[w->routine_3]( w ) ;
	}
	else if( w->atck_type == 2 ) j_tbl[w->routine_3]( w ) ;
}

/* the punches, near and far */
static void pl02_atck_p0( PLAYER_WORK *w )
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
		if( w->em_dist < 64 ) no = 4 ;
		else no = 5 ;
		break ;
	}
	pl_atck_set( w, no ) ;
}

/* the kicks, near and far; forward with the medium, and forward with the heavy, which moves */
static void pl02_atck_k0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_dist < 48 ) no = 6 ;
		else {
			w->routine_3 = 2 ;
			w->timer0 = 0 ;
			no = 7 ;
		}
		break ;
	case 1 :
		if( w->atck_sw & KEY_FORWARD ) no = 30 ;
		else if( w->em_dist < 52 ) no = 8 ;
		else no = 9 ;
		break ;
	case 2 :
		if( w->em_dist < 52 ){
			w->routine_3 = 5 ;
			no = 10 ;
		}
		else if( w->atck_sw & KEY_FORWARD ){
			w->routine_3 = 4 ;
			w->rate_x = 0x60000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0 ;
			w->rate_gy = 0 ;
			pl_spd_dir_set( w ) ;
			no = 38 ;
		}
		else no = 11 ;
		break ;
	}
	pl_atck_set( w, no ) ;
}

/* the far light kick, again while the button is pressed */
static void pl02_atck_k2( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
	if( !w->cpu_flag ){
		if( w->chain_sw & KEY_LK ) w->timer0 = 1 ;
		if( w->cg_type ){
			if( w->timer0 ){
				w->timer0 = 0 ;
				w->routine_3 ++ ;
				pl_atck_set( w, 35 ) ;
			}
			else w->routine_3 = 1 ;
		}
	}
}

static void pl02_atck_k3( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
	if( !w->cpu_flag ){
		if( w->chain_sw & KEY_LK ) w->timer0 = 1 ;
		if( w->cg_type ){
			w->routine_3 = 1 ;
			if( w->timer0 != 0 ) pl_atck_set( w, 36 ) ;
		}
	}
}

static void pl02_atck_k4( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		pl_move_x( w ) ;
	}
}

/* the near heavy kick: on a hit, into a jump */
static void pl02_atck_k5( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_atck_wait( w ) ;
	if( w->att_hit_ok ){
		if( w->sjump_flag == +1 ){	/* -1 a short hop, 0 a jump, +1 a super jump */
			em->tobi_cnt = 0 ;
			w->jump_flag = 1 ;
			pl_hit_jump_set( w ) ;
		}
	}
}

static void pl02_atck_cp0( PLAYER_WORK *w )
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

/* the crouching kicks, and forward with the heavy, a flip */
static void pl02_atck_ck0( PLAYER_WORK *w )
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
		if( w->atck_sw & KEY_FORWARD ){
			w->routine_3 = 2 ;
			w->jump_flag = 1 ;
			w->stand_flag = 0 ;
			w->rate_x = 0x20000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0xa0000 ;
			w->rate_gy = -0x8000 ;
			pl_spd_dir_set( w ) ;
			pl_atck_set( w, 31 ) ;
		}
		else pl_atck_set( w, 17 ) ;
		break ;
	}
}

static void pl02_atck_ck2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		w->stand_flag = 0 ;
		w->routine_3 ++ ;
		w->rl_flag ^= 1 ;
		pl_char_set( w, 3, 34 ) ;
		pl_land_se_set( w ) ;
	}
}

static void pl02_atck_ck3( PLAYER_WORK *w )
{
	w->stand_flag = 0 ;
	pl_sp_end( w ) ;
}

/****************************************************************/
/*			The jumping attacks, and the stomp (down with the	*/
/*			medium kick) and the heavy punch after it			*/
/****************************************************************/
void pl02_jatck( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	if( w->atck_level == 1 && w->atck_pk && ( w->atck_sw & KEY_LEVER ) == KEY_DOWN ){
		w->atck_type = 2 ;
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = 0 ;
		w->routine_2 = 5 ;
		w->routine_3 = 0 ;
		pl_atck_set( w, 32 ) ;
		return ;
	}
	if( w->atck_level == 2 && w->dir != 0 && !w->atck_pk ){
		w->atck_type = 2 ;
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = 0 ;
		w->routine_2 = 5 ;
		w->routine_3 = 1 ;
		w->timer0 = 0 ;
		pl_atck_set( w, 26 ) ;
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

/* the stomp: on a hit, a bounce back up, away from the corner */
static void pl02_yousou0( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( w->att_hit_ok ){
		w->rate_x = -0x40000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x60000 ;
		w->rate_gy = -0x6000 ;
		if( w->rl_flag ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		if( em->kabe_flag || w->kabe_flag ){
			if( w->rate_x < 0 ){
				w->rate_x = -w->rate_x ;
				w->rate_gx = -w->rate_gx ;
			}
			if( w->xyz.x.w.h > 0 ){
				w->rate_x = -w->rate_x ;
				w->rate_gx = -w->rate_gx ;
			}
		}
		w->dir = 1 ;
		if( w->rl_flag ){
			if( w->rate_x < 0 ) w->dir = -1 ;
		}
		else if( w->rate_x > 0 ) w->dir = -1 ;
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = 0 ;
		w->routine_2 = 3 ;
		w->routine_3 = 1 ;
	}
	if( pl_land_ck( w ) == 1 ){
		pl_land_set( w ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
}

/* the heavy punch after it, once the button is pressed */
static void pl02_yousou1( PLAYER_WORK *w )
{
	pl_move( w ) ;
	pl_char_move( w ) ;
	if( w->cpu_flag == 0 && w->cg_type != 0 ){
		if( w->pl_sw.on & KEY_HP || w->chain_sw & KEY_HP ){
			w->routine_3 ++ ;
			pl_atck_set( w, 33 ) ;
			return ;
		}
	}
	if( pl_land_ck( w ) == 1 ){
		pl_land_set( w ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
}

static void pl02_yousou2( PLAYER_WORK *w )
{
	pl_move( w ) ;
	pl_char_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		pl_land_set( w ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
}

/****************************************************************/
/*			The commands										*/
/****************************************************************/
void pl02_com_ck( PLAYER_WORK *w )
{
	if( senretsu_ck( w ) ) return ;
	if( kikoushou_ck( w ) ) return ;
	if( kikou_ck( w ) ) return ;
	if( bird_ck( w ) ) return ;
	if( hyaku_ck( w ) ) return ;
	if( chouhatsu_ck( w ) ) return ;
	if( pl02_ex_ck( w ) ) return ;
}

int pl02_ex_ck( PLAYER_WORK *w )
{
	if( w->gc_attack_ok == 1 && com_6mpmk( w ) == 1 && pl_ex_ok_ck( w ) == 1 ){
		w->pl_sp_kind = 6 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 1 ;
		pl_ex_set( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* Senretsukyaku */
static int senretsu_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( com_236236k2( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Kikoushou */
static int kikoushou_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( com_236236p( w, cw ) == 1 && !w->shot_out_cnt && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Spinning Bird Kick, from down held */
static int bird_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( com_tame28k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Kikouken */
static int kikou_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( com_41236p( w, cw ) == 1 && !w->shot_out_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Hyakuretsukyaku, from the kicks pressed fast */
static int hyaku_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( com_renda_k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 4 ;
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
		w->pl_sp_kind = 1 ;
		w->rl_flag = w->rl_waza ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			Whether the special move can be cancelled			*/
/****************************************************************/
int pl02_cancel_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 1 :
		w->atck_flag = 0 ;
	case 0 :
	case 4 :
		if( !w->jump_flag ) return 1 ;
		break ;
	case 2 :
		if( w->jump_flag == 0 && !w->shot_out_cnt ) return 1 ;
		else break ;
	case 5 :
		if( w->jump_flag == 0 && !w->shot_out_cnt ) return pl_gauge_cancel_ck( w ) ;
		break ;
	case 3 :
		if( w->jump_flag == 0 ) return pl_gauge_cancel_ck( w ) ;
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl02_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl02_bird,
		pl02_chouhatsu,
		pl02_kikou,
		pl02_senretsu,
		pl02_hyaku,
		pl02_kikoushou,
		pl02_ex,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/* the Spinning Bird Kick: up, across while the level's time runs, and down */
static void pl02_bird( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl02_bird0,
		pl02_bird1,
		pl02_bird2,
		pl02_bird3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl02_bird0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->low_atck_flag = 1 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 4 ) ;
	pl_step_move( w ) ;
}

static void pl02_bird1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_step_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->timer0 = w->atck_level + 1 ;
		w->rate_x = 0x38000 ;
		w->rate_gx = 0 ;
		pl_char_set( w, 2, w->atck_level + 7 ) ;
	}
}

static void pl02_bird2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move_x_dir( w ) ;
	if( w->cg_end_flag < 0 && -- w->timer0 <= 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_char_set( w, 2, w->atck_level + 10 ) ;
		pl_step_move( w ) ;
		w->rate_x = 0x20000 ;
	}
}

static void pl02_bird3( PLAYER_WORK *w )
{
	pl_move_x_dir( w ) ;
	if( w->cg_type ){
		w->jump_flag = 0 ;
		w->cg_type = 0 ;
	}
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		pl_char_move( w ) ;
		pl_step_move( w ) ;
	}
}

/* the taunt */
static void pl02_chouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl02_chouhatsu0,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl02_chouhatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	pl_chouhatsu_set( w ) ;
	pl_char_set( w, 2, 16 ) ;
}

/* Kikouken */
static void pl02_kikou( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl02_kikou0,
		pl02_kikou1,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl02_kikou0( PLAYER_WORK *w )
{
	pl_atck_gauge_add( w, 4 ) ;
	w->routine_3 ++ ;
	pl_char_set( w, 2, w->atck_level + 13 ) ;
}

static void pl02_kikou1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		shl02_kikou_set( w, 0, 0 ) ;
	}
}

/* Senretsukyaku: the kicks, then a dash forward until it hits */
static void pl02_senretsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl02_senretsu0,
		pl02_senretsu1,
		pl02_senretsu2,
		pl02_senretsu3,
		pl02_senretsu4,
		pl02_senretsu5,
		pl02_senretsu6,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl02_senretsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, w->atck_level + 34 ) ;
	pl_sa_freeze_set( w ) ;
}

static void pl02_senretsu1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -41, 14 ) ;
	}
}

static void pl02_senretsu2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

static void pl02_senretsu3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_step_move( w ) ;
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->timer0 = w->atck_level + 4 ;
		w->rate_x = 0xc0000 ;
		w->rate_gx = 0 ;
		pl_spd_dir_set( w ) ;
	}
}

static void pl02_senretsu4( PLAYER_WORK *w )
{
	pl_move_x( w ) ;
	if( -- w->timer0 <= 0 || w->push_flag ){
		w->routine_3 ++ ;
		pl_char_move( w ) ;
	}
}

static void pl02_senretsu5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_step_move( w ) ;
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		w->att_hit_ok = 0 ;
		w->sjump_flag = 0 ;
		com_clear( &w->sys_com_w[2] ) ;
	}
}

/* the last kick: on a hit, into a jump */
static void pl02_senretsu6( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	pl_step_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	if( w->att_hit_ok == 1 ){
		if( w->sjump_flag == +1 ){	/* -1 a short hop, 0 a jump, +1 a super jump */
			em->tobi_cnt = 0 ;
			w->jump_flag = 1 ;
			pl_hit_jump_set( w ) ;
		}
	}
}

/* Hyakuretsukyaku: it goes on while the kicks are pressed, at the speed of the last kick pressed */
static void pl02_hyaku( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl02_hyaku0,
		pl02_hyaku1,
		pl02_hyaku2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl02_hyaku0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 17 ) ;
}

static void pl02_hyaku1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		PL02_LW( w )->keep_flag = 0 ;
		switch( w->atck_level ){
		case 0 :
			w->timer0 = 16 ;
			PL02_LW( w )->kick_btn = 16 ;
			break ;
		case 1 :
			w->timer0 = 12 ;
			PL02_LW( w )->kick_btn = 32 ;
			break ;
		case 2 :
			w->timer0 = 8 ;
			PL02_LW( w )->kick_btn = 64 ;
			break ;
		}
	}
}

static void pl02_hyaku2( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( !w->cpu_flag ) PL02_LW( w )->kick_on = w->rl_sw.on & KEY_KICK ;
	if( em->vitality < 0 || w->cpu_flag != 0 || Sys->fight_stop != 0 || Sys->time_over != 0 || Sys->join_flag != 0 ) PL02_LW( w )->kick_on = 0 ;
	if( w->cpu_flag ){
		if( w->cg_end_flag < 0 ){
			w->routine_3 ++ ;
			switch( PL02_LW( w )->kick_btn ){
			case 16 :
				pl_char_set( w, 2, 23 ) ;
				break ;
			case 32 :
				pl_char_set( w, 2, 24 ) ;
				break ;
			case 64 :
				pl_char_set( w, 2, 25 ) ;
				break ;
			}
		}
	}
	else {
		if( PL02_LW( w )->kick_on == 0 ){
			if( -- w->timer0 <= 0 ){
				w->routine_3 ++ ;
				switch( PL02_LW( w )->kick_btn ){
				case 16 :
					pl_char_set( w, 2, 23 ) ;
					break ;
				case 32 :
					pl_char_set( w, 2, 24 ) ;
					break ;
				case 64 :
					pl_char_set( w, 2, 25 ) ;
					break ;
				}
			}
		}
		else {
			w->yoke_ng_flag = 1 ;
			PL02_LW( w )->keep_flag = 1 ;
			if( ( PL02_LW( w )->kick_on & 16 ) == 16 ){
				w->timer0 = 16 ;
				PL02_LW( w )->kick_btn = 16 ;
			}
			if( ( PL02_LW( w )->kick_on & 32 ) == 32 ){
				w->timer0 = 14 ;
				PL02_LW( w )->kick_btn = 32 ;
			}
			if( ( PL02_LW( w )->kick_on & 64 ) == 64 ){
				w->timer0 = 12 ;
				PL02_LW( w )->kick_btn = 64 ;
			}
		}
		if( w->cg_end_flag < 0 && PL02_LW( w )->keep_flag ){
			PL02_LW( w )->keep_flag = 0 ;
			switch( PL02_LW( w )->kick_btn ){
			case 16 :
				pl_char_set( w, 2, 20 ) ;
				break ;
			case 32 :
				pl_char_set( w, 2, 21 ) ;
				break ;
			case 64 :
				pl_char_set( w, 2, 22 ) ;
				break ;
			}
		}
	}
}

/* Kikoushou */
static void pl02_kikoushou( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl02_kikoushou0,
		pl02_kikoushou1,
		pl02_kikoushou2,
		pl02_kikoushou3,
		pl02_kikoushou4,
		pl02_kikoushou5,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl02_kikoushou0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atemi_ng = 1 ;
	w->kabe_push_ng = 1 ;
	pl_char_set( w, 2, 26 ) ;
	pl_sa_freeze_set( w ) ;
}

static void pl02_kikoushou1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 32, 104 ) ;
	}
}

static void pl02_kikoushou2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		pl_sa_atck_set( w ) ;
		w->sa_stop_flag = 0 ;
	}
}

static void pl02_kikoushou3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		shl02_kikou_set( w, 1, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 27 ) ;
	}
}

static void pl02_kikoushou4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		shl02_kikou_set( w, 1, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 30 ) ;
	}
	else if( w->cg_prm ){
		w->cg_prm = 0 ;
		shl02_kikou_set( w, 1, 0 ) ;
	}
}

static void pl02_kikoushou5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 33 ) ;
	}
	else if( w->cg_prm ){
		w->cg_prm = 0 ;
		shl02_kikou_set( w, 1, 0 ) ;
	}
}

/* the move with the medium punch and kick */
static void pl02_ex( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl02_ex0,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl02_ex0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 37 ) ;
}

/****************************************************************/
/*			The throws: forward, back, and in the air			*/
/****************************************************************/
void pl02_catch( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl02_catch_set,
		pl02_catch_main,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl02_catch_set( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL02_LW( w )->move_step = 0 ;
	if( !w->atck_type ){
		if( w->catch_pk == 0 ){
			w->type = 0 ;
			pl_char_set( w, 2, 0 ) ;
		}
		else {
			w->type = 2 ;
			pl_char_set( w, 2, 3 ) ;
		}
	}
	else {
		w->type = 1 ;
		pl_char_set( w, 2, 1 ) ;
		if( w->atck_sw & KEY_BACK ) w->rl_flag ^= 1 ;
	}
}

static void pl02_catch_main( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl02_catch0,
		pl02_jcatch,
		pl02_catch1,
	} ;

	tbl[w->type]( w ) ;
}

static void pl02_catch0( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl02_catch0_0,
	} ;

	tbl[PL02_LW( w )->move_step]( w ) ;
}

static void pl02_catch0_0( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		if( !w->rl_flag ) w->xyz.x.w.h += w->cg_prm ;
		else w->xyz.x.w.h -= w->cg_prm ;
		w->cg_prm = 0 ;
	}
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->prio_flag = 1 ;
		pl_catch_set( w, 81 ) ;
	}
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

static void pl02_jcatch( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl02_jcatch0,
		pl02_jcatch1,
	} ;

	tbl[PL02_LW( w )->move_step]( w ) ;
}

static void pl02_jcatch0( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ) pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		pl_floor_set( w ) ;
		if( w->cg_end_flag < 0 ){
			PL02_LW( w )->move_step ++ ;
			w->jump_flag = 0 ;
			pl_land_ef_set( w, 0, 0 ) ;
			pl_land_se_set( w ) ;
			pl_char_set( w, 2, 2 ) ;
		}
	}
}

static void pl02_jcatch1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->catch_flag != 0 ) pl_catch_set( w, 83 ) ;
	if( w->cg_prm ){
		if( !w->rl_flag ) w->xyz.x.w.h += w->cg_prm ;
		else w->xyz.x.w.h -= w->cg_prm ;
		w->cg_prm = 0 ;
	}
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

static void pl02_catch1( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl02_catch1_0,
	} ;

	tbl[PL02_LW( w )->move_step]( w ) ;
	pl_catch_move( w ) ;
}

static void pl02_catch1_0( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->cg_type ){
		w->cg_type = 0 ;
		pl_catch_set( w, 82 ) ;
		em->muteki_keep_flag = 0 ;
	}
	pl_char_move( w ) ;
	pl_step_move( w ) ;
	if( w->cg_end_flag < 0 ){
		pl_nml_set( w ) ;
		em->muteki_flag = 1 ;
	}
}
