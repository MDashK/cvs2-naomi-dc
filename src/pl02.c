/* Chun-Li (character 02): her entrance, normal attacks, special moves and super combos, each a run
   of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl02_def.h"

static void pl02_win0( PLAYER_WORK *w ) ;
static void pl02_win1( PLAYER_WORK *w ) ;
static void pl02_win2( PLAYER_WORK *w ) ;
static void pl02_win3( PLAYER_WORK *w ) ;
static void pl02_app_int( PLAYER_WORK *w ) ;
static void pl02_app_mov( PLAYER_WORK *w ) ;
static void type00_app( PLAYER_WORK *w ) ;
static void type01_app( PLAYER_WORK *w ) ;
static void type02_app( PLAYER_WORK *w ) ;
static void ty02_app00( PLAYER_WORK *w ) ;
static void ty02_app01( PLAYER_WORK *w ) ;
static void ty02_app02( PLAYER_WORK *w ) ;
static void ty02_app03( PLAYER_WORK *w ) ;
static void ty02_app04( PLAYER_WORK *w ) ;
static void ty02_app05( PLAYER_WORK *w ) ;
static void type03_app( PLAYER_WORK *w ) ;
static void type04_app( PLAYER_WORK *w ) ;
static void pl02_nml_p00( PLAYER_WORK *w ) ;
static void pl02_nml_k00( PLAYER_WORK *w ) ;
static void pl02_nml_k02( PLAYER_WORK *w ) ;
static void pl02_nml_k03( PLAYER_WORK *w ) ;
static void pl02_nml_k04( PLAYER_WORK *w ) ;
static void pl02_nml_k05( PLAYER_WORK *w ) ;
static void pl02_sit_p00( PLAYER_WORK *w ) ;
static void pl02_sit_k00( PLAYER_WORK *w ) ;
static void pl02_sit_k02( PLAYER_WORK *w ) ;
static void pl02_sit_k03( PLAYER_WORK *w ) ;
static void pl02_jatck00( PLAYER_WORK *w ) ;
static void pl02_jatck01( PLAYER_WORK *w ) ;
static void pl02_jatck02( PLAYER_WORK *w ) ;
int cmd_gc02_ck( PLAYER_WORK *w ) ;
static int com_houyoku( PLAYER_WORK *w ) ;
static int com_kikous( PLAYER_WORK *w ) ;
static int com_spin_k( PLAYER_WORK *w ) ;
static int com_kikou( PLAYER_WORK *w ) ;
static int com_hyaku( PLAYER_WORK *w ) ;
static int com_provoke( PLAYER_WORK *w ) ;
static void pl02_bird( PLAYER_WORK *w ) ;
static void pl02_sp00( PLAYER_WORK *w ) ;
static void pl02_sp01( PLAYER_WORK *w ) ;
static void pl02_sp02( PLAYER_WORK *w ) ;
static void pl02_sp03( PLAYER_WORK *w ) ;
static void pl02_chouhatsu( PLAYER_WORK *w ) ;
static void pl02_sp10( PLAYER_WORK *w ) ;
static void pl02_sp2( PLAYER_WORK *w ) ;
static void pl02_sp20( PLAYER_WORK *w ) ;
static void pl02_sp21( PLAYER_WORK *w ) ;
static void pl02_sp3( PLAYER_WORK *w ) ;
static void pl02_sp30( PLAYER_WORK *w ) ;
static void pl02_sp31( PLAYER_WORK *w ) ;
static void pl02_sp32( PLAYER_WORK *w ) ;
static void pl02_sp33( PLAYER_WORK *w ) ;
static void pl02_sp34( PLAYER_WORK *w ) ;
static void pl02_sp35( PLAYER_WORK *w ) ;
static void pl02_sp36( PLAYER_WORK *w ) ;
static void pl02_hyaku( PLAYER_WORK *w ) ;
static void pl02_sp40( PLAYER_WORK *w ) ;
static void pl02_sp41( PLAYER_WORK *w ) ;
static void pl02_sp42( PLAYER_WORK *w ) ;
static void pl02_sp5( PLAYER_WORK *w ) ;
static void pl02_sp50( PLAYER_WORK *w ) ;
static void pl02_sp51( PLAYER_WORK *w ) ;
static void pl02_sp52( PLAYER_WORK *w ) ;
static void pl02_sp53( PLAYER_WORK *w ) ;
static void pl02_sp54( PLAYER_WORK *w ) ;
static void pl02_sp55( PLAYER_WORK *w ) ;
static void pl02_sp6( PLAYER_WORK *w ) ;
static void pl02_sp60( PLAYER_WORK *w ) ;
static void pl02_nage_int( PLAYER_WORK *w ) ;
static void pl02_nage_mov( PLAYER_WORK *w ) ;
static void nage_koshu( PLAYER_WORK *w ) ;
static void koshu_mv00( PLAYER_WORK *w ) ;
static void nage_ryusei( PLAYER_WORK *w ) ;
static void ryusei_mv00( PLAYER_WORK *w ) ;
static void ryusei_mv01( PLAYER_WORK *w ) ;
static void nage_gyaku( PLAYER_WORK *w ) ;
static void gyaku_mv00( PLAYER_WORK *w ) ;

/****************************************************************/
void pl02_init( PLAYER_WORK *w )
{
	efct02_set( w ) ;
}

/****************************************************************/
void pl02_win( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl02_win0,
		pl02_win1,
		pl02_win2,
		pl02_win3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl02_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl02_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl02_win2( PLAYER_WORK *w )
{
	static Uint8 no_tbl[] = { 0, 1, 2, 3, 4, 4 } ;

	w->routine_3 ++ ;
	if( Sys->finish_type == 1 ){
		w->win_no = 5 ;
		pl_char_set( w, 0, 49 ) ;
	}
	else pl_char_set( w, 0, no_tbl[w->win_no] + 44 ) ;
}

static void pl02_win3( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

/****************************************************************/
/*			The entrance: by the opponent, her own against		*/
/*			characters 20, 23 and 44 and one for thirteen more	*/
/****************************************************************/
void pl02_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl02_app_int,
		pl02_app_mov,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl02_app_int( PLAYER_WORK *w )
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
	if( w->pl_index == Sys->winner && w->type == 0 ) pl_to_normal( w ) ;
	else pl02_app_mov( w ) ;
}

static void pl02_app_mov( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		type00_app,
		type01_app,
		type02_app,
		type03_app,
		type04_app,
	} ;

	tbl[w->type]( w ) ;
}

static void type00_app( PLAYER_WORK *w )
{
	if( !PL02_LW( w )->move_step ){
		PL02_LW( w )->move_step ++ ;
		if( ( Rnd() & 1 ) == 0 ) pl_char_set( w, 0, 36 ) ;
		else pl_char_set( w, 0, 90 ) ;
	}
	else {
		if( Sys->move_stop ) return ;
		pl_char_move( w ) ;
		if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	}
}

static void type01_app( PLAYER_WORK *w )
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
			w->timer0 = pl_speech( w, w->cg_type ) ;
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
			pl_to_normal( w ) ;
		}
		break ;
	}
}

static void type02_app( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		ty02_app00,
		ty02_app01,
		ty02_app02,
		ty02_app03,
		ty02_app04,
		ty02_app05,
	} ;

	tbl[PL02_LW( w )->move_step]( w ) ;
}

static void ty02_app00( PLAYER_WORK *w )
{
	PL02_LW( w )->move_step ++ ;
	pl_char_set( w, 0, 83 ) ;
	PL02_LW( w )->prop_kick_flag = 0 ;
	w->timer0 = 1 ;
	w->timer1 = 0 ;
}

static void ty02_app01( PLAYER_WORK *w )
{
	if( Sys->move_stop ) return ;
	if( w->timer0 -- == 0 ){
		PL02_LW( w )->move_step ++ ;
		pls02_set( w, 0, 0 ) ;
		pl_sound_set( w, 33 ) ;
		w->timer0 = 89 ;
	}
}

static void ty02_app02( PLAYER_WORK *w )
{
	if( w->timer0 -- == 0 ){
		PL02_LW( w )->move_step ++ ;
		pl_sound_set( w, 34 ) ;
		w->timer0 = 134 ;
		w->timer0 -= 15 ;
	}
}

static void ty02_app03( PLAYER_WORK *w )
{
	if( w->timer0 == 55 ) w->timer1 = 1 ;
	if( w->timer0 -- == 0 ){
		PL02_LW( w )->move_step ++ ;
		PL02_LW( w )->prop_kick_flag = 1 ;
		pl_sound_set( w, 35 ) ;
		w->timer0 = -1 ;
	}
}

static void ty02_app04( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->timer0 < 0 ){
		if( w->cg_type != 0 ){
			w->cg_type = 0 ;
			w->timer0 = pl_speech( w, 5 ) ;
		}
	}
	else if( -- w->timer0 == 0 ){
		PL02_LW( w )->move_step ++ ;
		pl_char_set( w, 0, 84 ) ;
	}
}

static void ty02_app05( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

static void type03_app( PLAYER_WORK *w )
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
			w->timer0 = pl_speech( w, w->cg_type ) ;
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
			pl_to_normal( w ) ;
		}
		break ;
	}
}

static void type04_app( PLAYER_WORK *w )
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
			w->timer0 = pl_speech( w, 6 ) ;
		}
		break ;
	case 2 :
		if( -- w->timer0 == 0 ){
			PL02_LW( w )->move_step ++ ;
			pl_char_set( w, 0, 89 ) ;
		}
		break ;
	case 3 :
		if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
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
		pl02_nml_p00,
		pl_atck_move,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl02_nml_k00,
		pl_atck_move,
		pl02_nml_k02,
		pl02_nml_k03,
		pl02_nml_k04,
		pl02_nml_k05,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl02_sit_p00,
		pl_atck_move,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl02_sit_k00,
		pl_atck_move,
		pl02_sit_k02,
		pl02_sit_k03,
	} ;
	static void ( *j_tbl[] )( PLAYER_WORK *w ) = {
		pl02_jatck00,
		pl02_jatck01,
		pl02_jatck02,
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
static void pl02_nml_p00( PLAYER_WORK *w )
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
	pl_atck_nml( w, no ) ;
}

/* the kicks, near and far; forward with the medium, and forward with the heavy, which moves */
static void pl02_nml_k00( PLAYER_WORK *w )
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
			rate_x_dir( w ) ;
			no = 38 ;
		}
		else no = 11 ;
		break ;
	}
	pl_atck_nml( w, no ) ;
}

/* the far light kick, again while the button is pressed */
static void pl02_nml_k02( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
	if( !w->cpu_flag ){
		if( w->chain_sw & KEY_LK ) w->timer0 = 1 ;
		if( w->cg_type ){
			if( w->timer0 ){
				w->timer0 = 0 ;
				w->routine_3 ++ ;
				pl_atck_nml( w, 35 ) ;
			}
			else w->routine_3 = 1 ;
		}
	}
}

static void pl02_nml_k03( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
	if( !w->cpu_flag ){
		if( w->chain_sw & KEY_LK ) w->timer0 = 1 ;
		if( w->cg_type ){
			w->routine_3 = 1 ;
			if( w->timer0 != 0 ) pl_atck_nml( w, 36 ) ;
		}
	}
}

static void pl02_nml_k04( PLAYER_WORK *w )
{
	pl_atck_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		pl_rate_add_x( w ) ;
	}
}

/* the near heavy kick: on a hit, into a jump */
static void pl02_nml_k05( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_atck_move( w ) ;
	if( w->att_hit_ok ){
		if( w->sjump_flag == +1 ){	/* -1 a short hop, 0 a jump, +1 a super jump */
			em->tobi_cnt = 0 ;
			w->jump_flag = 1 ;
			pl_jump_set( w ) ;
		}
	}
}

static void pl02_sit_p00( PLAYER_WORK *w )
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

/* the crouching kicks, and forward with the heavy, a flip */
static void pl02_sit_k00( PLAYER_WORK *w )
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
		if( w->atck_sw & KEY_FORWARD ){
			w->routine_3 = 2 ;
			w->jump_flag = 1 ;
			w->stand_flag = 0 ;
			w->rate_x = 0x20000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0xa0000 ;
			w->rate_gy = -0x8000 ;
			rate_x_dir( w ) ;
			pl_atck_nml( w, 31 ) ;
		}
		else pl_atck_nml( w, 17 ) ;
		break ;
	}
}

static void pl02_sit_k02( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		w->stand_flag = 0 ;
		w->routine_3 ++ ;
		w->rl_flag ^= 1 ;
		pl_char_set( w, 3, 34 ) ;
		pl_land_sd( w ) ;
	}
}

static void pl02_sit_k03( PLAYER_WORK *w )
{
	w->stand_flag = 0 ;
	pl_suki_move( w ) ;
}

/****************************************************************/
/*			The jumping attacks, and the stomp (down with the	*/
/*			medium kick) and the heavy punch after it			*/
/****************************************************************/
void pl02_jatck_set( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	if( w->atck_level == 1 && w->atck_pk && ( w->atck_sw & KEY_LEVER ) == KEY_DOWN ){
		w->atck_type = 2 ;
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = 0 ;
		w->routine_2 = 5 ;
		w->routine_3 = 0 ;
		pl_atck_nml( w, 32 ) ;
		return ;
	}
	if( w->atck_level == 2 && w->dir != 0 && !w->atck_pk ){
		w->atck_type = 2 ;
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = 0 ;
		w->routine_2 = 5 ;
		w->routine_3 = 1 ;
		w->timer0 = 0 ;
		pl_atck_nml( w, 26 ) ;
		return ;
	}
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

/* the stomp: on a hit, a bounce back up, away from the corner */
static void pl02_jatck00( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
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
	if( land_pos_ck( w ) == 1 ){
		pl_land_set( w ) ;
		pl_land_sd( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
}

/* the heavy punch after it, once the button is pressed */
static void pl02_jatck01( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	pl_char_move( w ) ;
	if( w->cpu_flag == 0 && w->cg_type != 0 ){
		if( w->pl_sw.on & KEY_HP || w->chain_sw & KEY_HP ){
			w->routine_3 ++ ;
			pl_atck_nml( w, 33 ) ;
			return ;
		}
	}
	if( land_pos_ck( w ) == 1 ){
		pl_land_set( w ) ;
		pl_land_sd( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
}

static void pl02_jatck02( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	pl_char_move( w ) ;
	if( land_pos_ck( w ) == 1 ){
		pl_land_set( w ) ;
		pl_land_sd( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
}

/****************************************************************/
/*			The commands										*/
/****************************************************************/
void pl02_special_ck( PLAYER_WORK *w )
{
	if( com_houyoku( w ) ) return ;
	if( com_kikous( w ) ) return ;
	if( com_kikou( w ) ) return ;
	if( com_spin_k( w ) ) return ;
	if( com_hyaku( w ) ) return ;
	if( com_provoke( w ) ) return ;
	if( cmd_gc02_ck( w ) ) return ;
}

int cmd_gc02_ck( PLAYER_WORK *w )
{
	if( w->gc_attack_ok == 1 && cmd_gc_check( w ) == 1 && pl_sp_ok_ck3( w ) == 1 ){
		w->pl_sp_kind = 6 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 1 ;
		pl_gc_set( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* Senretsukyaku */
static int com_houyoku( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( cmd_236236k_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Kikoushou */
static int com_kikous( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( cmd_236236p_check( w, cw ) == 1 && !w->shot_out_cnt && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Spinning Bird Kick, from down held */
static int com_spin_k( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( chg_28k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Kikouken */
static int com_kikou( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( cmd_41236p_check( w, cw ) == 1 && !w->shot_out_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Hyakuretsukyaku, from the kicks pressed fast */
static int com_hyaku( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( rapid_k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the taunt */
static int com_provoke( PLAYER_WORK *w )
{
	if( cmd_start_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->rl_flag = w->rl_waza ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			Whether the special move can be cancelled			*/
/****************************************************************/
int em02_special_ck( PLAYER_WORK *w )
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
		if( w->jump_flag == 0 && !w->shot_out_cnt ) return em_super_ck( w ) ;
		break ;
	case 3 :
		if( w->jump_flag == 0 ) return em_super_ck( w ) ;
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
		pl02_sp2,
		pl02_sp3,
		pl02_hyaku,
		pl02_sp5,
		pl02_sp6,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/* the Spinning Bird Kick: up, across while the level's time runs, and down */
static void pl02_bird( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl02_sp00,
		pl02_sp01,
		pl02_sp02,
		pl02_sp03,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl02_sp00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->low_atck_flag = 1 ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 4 ) ;
	pl_at_mv_x( w ) ;
}

static void pl02_sp01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_at_mv_x( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->timer0 = w->atck_level + 1 ;
		w->rate_x = 0x38000 ;
		w->rate_gx = 0 ;
		pl_char_set( w, 2, w->atck_level + 7 ) ;
	}
}

static void pl02_sp02( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_dir_x( w ) ;
	if( w->cg_end_flag < 0 && -- w->timer0 <= 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, w->atck_level + 10 ) ;
		pl_at_mv_x( w ) ;
		w->rate_x = 0x20000 ;
	}
}

static void pl02_sp03( PLAYER_WORK *w )
{
	pl_rate_dir_x( w ) ;
	if( w->cg_type ){
		w->jump_flag = 0 ;
		w->cg_type = 0 ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		pl_char_move( w ) ;
		pl_at_mv_x( w ) ;
	}
}

/* the taunt */
static void pl02_chouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl02_sp10,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl02_sp10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 2, 16 ) ;
}

/* Kikouken */
static void pl02_sp2( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl02_sp20,
		pl02_sp21,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl02_sp20( PLAYER_WORK *w )
{
	super_add( w, 4 ) ;
	w->routine_3 ++ ;
	pl_char_set( w, 2, w->atck_level + 13 ) ;
}

static void pl02_sp21( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pshl02_set( w, 0, 0 ) ;
	}
}

/* Senretsukyaku: the kicks, then a dash forward until it hits */
static void pl02_sp3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl02_sp30,
		pl02_sp31,
		pl02_sp32,
		pl02_sp33,
		pl02_sp34,
		pl02_sp35,
		pl02_sp36,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl02_sp30( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, w->atck_level + 34 ) ;
	combo_calc( w ) ;
}

static void pl02_sp31( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_spcom_ef( w, -41, 14 ) ;
	}
}

static void pl02_sp32( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		super_time_set( w ) ;
	}
}

static void pl02_sp33( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_at_mv_x( w ) ;
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->timer0 = w->atck_level + 4 ;
		w->rate_x = 0xc0000 ;
		w->rate_gx = 0 ;
		rate_x_dir( w ) ;
	}
}

static void pl02_sp34( PLAYER_WORK *w )
{
	pl_rate_add_x( w ) ;
	if( -- w->timer0 <= 0 || w->push_flag ){
		w->routine_3 ++ ;
		pl_char_move( w ) ;
	}
}

static void pl02_sp35( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_at_mv_x( w ) ;
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		w->att_hit_ok = 0 ;
		w->sjump_flag = 0 ;
		pl_com_clr( &w->sys_com_w[2] ) ;
	}
}

/* the last kick: on a hit, into a jump */
static void pl02_sp36( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	pl_at_mv_x( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	if( w->att_hit_ok == 1 ){
		if( w->sjump_flag == +1 ){	/* -1 a short hop, 0 a jump, +1 a super jump */
			em->tobi_cnt = 0 ;
			w->jump_flag = 1 ;
			pl_jump_set( w ) ;
		}
	}
}

/* Hyakuretsukyaku: it goes on while the kicks are pressed, at the speed of the last kick pressed */
static void pl02_hyaku( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl02_sp40,
		pl02_sp41,
		pl02_sp42,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl02_sp40( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 17 ) ;
}

static void pl02_sp41( PLAYER_WORK *w )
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

static void pl02_sp42( PLAYER_WORK *w )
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
static void pl02_sp5( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl02_sp50,
		pl02_sp51,
		pl02_sp52,
		pl02_sp53,
		pl02_sp54,
		pl02_sp55,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl02_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atemi_ng = 1 ;
	w->kabe_push_ng = 1 ;
	pl_char_set( w, 2, 26 ) ;
	combo_calc( w ) ;
}

static void pl02_sp51( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_spcom_ef( w, 32, 104 ) ;
	}
}

static void pl02_sp52( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		super_time_set( w ) ;
		w->sa_stop_flag = 0 ;
	}
}

static void pl02_sp53( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pshl02_set( w, 1, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 27 ) ;
	}
}

static void pl02_sp54( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pshl02_set( w, 1, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 30 ) ;
	}
	else if( w->cg_prm ){
		w->cg_prm = 0 ;
		pshl02_set( w, 1, 0 ) ;
	}
}

static void pl02_sp55( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 33 ) ;
	}
	else if( w->cg_prm ){
		w->cg_prm = 0 ;
		pshl02_set( w, 1, 0 ) ;
	}
}

/* the move with the medium punch and kick */
static void pl02_sp6( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl02_sp60,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl02_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 37 ) ;
}

/****************************************************************/
/*			The throws: forward, back, and in the air			*/
/****************************************************************/
void pl02_nage( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl02_nage_int,
		pl02_nage_mov,
	} ;

	tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl02_nage_int( PLAYER_WORK *w )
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

static void pl02_nage_mov( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		nage_koshu,
		nage_ryusei,
		nage_gyaku,
	} ;

	tbl[w->type]( w ) ;
}

static void nage_koshu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		koshu_mv00,
	} ;

	tbl[PL02_LW( w )->move_step]( w ) ;
}

static void koshu_mv00( PLAYER_WORK *w )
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
		catch_out( w, 81 ) ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

static void nage_ryusei( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		ryusei_mv00,
		ryusei_mv01,
	} ;

	tbl[PL02_LW( w )->move_step]( w ) ;
}

static void ryusei_mv00( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ) pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		land_pos_set( w ) ;
		if( w->cg_end_flag < 0 ){
			PL02_LW( w )->move_step ++ ;
			w->jump_flag = 0 ;
			pl_land_ef_set( w, 0, 0 ) ;
			pl_land_sd( w ) ;
			pl_char_set( w, 2, 2 ) ;
		}
	}
}

static void ryusei_mv01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->catch_flag != 0 ) catch_out( w, 83 ) ;
	if( w->cg_prm ){
		if( !w->rl_flag ) w->xyz.x.w.h += w->cg_prm ;
		else w->xyz.x.w.h -= w->cg_prm ;
		w->cg_prm = 0 ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

static void nage_gyaku( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		gyaku_mv00,
	} ;

	tbl[PL02_LW( w )->move_step]( w ) ;
	catch_hosei0( w ) ;
}

static void gyaku_mv00( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->cg_type ){
		w->cg_type = 0 ;
		catch_out( w, 82 ) ;
		em->muteki_keep_flag = 0 ;
	}
	pl_char_move( w ) ;
	pl_at_mv_x( w ) ;
	if( w->cg_end_flag < 0 ){
		pl_to_normal( w ) ;
		em->muteki_flag = 1 ;
	}
}
