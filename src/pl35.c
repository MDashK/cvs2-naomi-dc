/* Eagle (character 35): his win poses, entrances, normal attacks, special moves and super combos, each a run
   of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl35_def.h"

static void pl35_t3_0( PLAYER_WORK *w ) ;
static void pl35_t3_1( PLAYER_WORK *w ) ;
static void pl35_t3_2( PLAYER_WORK *w ) ;
static void pl35_t3_3( PLAYER_WORK *w ) ;
static void pl35_t3_4( PLAYER_WORK *w ) ;
static void pl35_appear_0( PLAYER_WORK *w ) ;
static void pl35_appear_1( PLAYER_WORK *w ) ;
static void pl35_appear_2( PLAYER_WORK *w ) ;
static void pl35_appear4_0( PLAYER_WORK *w ) ;
static void pl35_appear4_1( PLAYER_WORK *w ) ;
static void pl35_appear4_2( PLAYER_WORK *w ) ;
static void pl35_appear39_0( PLAYER_WORK *w ) ;
static void pl35_appear39_1( PLAYER_WORK *w ) ;
static void pl35_appear39_2( PLAYER_WORK *w ) ;
static void pl35_atck_p0( PLAYER_WORK *w ) ;
static void pl35_atck_p1( PLAYER_WORK *w ) ;
static void pl35_atck_k0( PLAYER_WORK *w ) ;
static void pl35_atck_k1( PLAYER_WORK *w ) ;
static void pl35_atck_cp0( PLAYER_WORK *w ) ;
static void pl35_atck_cp1( PLAYER_WORK *w ) ;
static void pl35_atck_ck0( PLAYER_WORK *w ) ;
static void pl35_atck_ck1( PLAYER_WORK *w ) ;
static int rush_sa_ck( PLAYER_WORK *w ) ;
static int counter_sa_ck( PLAYER_WORK *w ) ;
static int manchester_ck( PLAYER_WORK *w ) ;
static int repel_ck( PLAYER_WORK *w ) ;
static int spin_ck( PLAYER_WORK *w ) ;
static int hop_ck( PLAYER_WORK *w ) ;
static int dash_ck( PLAYER_WORK *w ) ;
static int chouhatsu_ck( PLAYER_WORK *w ) ;
int pl35_ex_ck( PLAYER_WORK *w ) ;
static void pl35_manchester( PLAYER_WORK *w ) ;
static void pl35_hop( PLAYER_WORK *w ) ;
static void pl35_dash( PLAYER_WORK *w ) ;
static void pl35_repel( PLAYER_WORK *w ) ;
static void pl35_spin( PLAYER_WORK *w ) ;
static void pl35_counter_sa( PLAYER_WORK *w ) ;
static void pl35_rush_sa( PLAYER_WORK *w ) ;
static void pl35_chouhatsu( PLAYER_WORK *w ) ;
static void pl35_ex( PLAYER_WORK *w ) ;
static void pl35_manchester0( PLAYER_WORK *w ) ;
static void pl35_manchester1( PLAYER_WORK *w ) ;
static void pl35_hop0( PLAYER_WORK *w ) ;
static void pl35_hop1( PLAYER_WORK *w ) ;
static void pl35_hop2( PLAYER_WORK *w ) ;
static void pl35_dash0( PLAYER_WORK *w ) ;
static void pl35_dash1( PLAYER_WORK *w ) ;
static void pl35_dash2( PLAYER_WORK *w ) ;
static void pl35_dash3( PLAYER_WORK *w ) ;
static void pl35_repel0( PLAYER_WORK *w ) ;
static void pl35_repel1( PLAYER_WORK *w ) ;
static void pl35_spin0( PLAYER_WORK *w ) ;
static void pl35_spin1( PLAYER_WORK *w ) ;
static void pl35_spin2( PLAYER_WORK *w ) ;
static void pl35_counter_sa0( PLAYER_WORK *w ) ;
static void pl35_counter_sa1( PLAYER_WORK *w ) ;
static void pl35_counter_sa2( PLAYER_WORK *w ) ;
static void pl35_counter_sa3( PLAYER_WORK *w ) ;
static void pl35_counter_sa4( PLAYER_WORK *w ) ;
static void pl35_counter_sa5( PLAYER_WORK *w ) ;
static void pl35_counter_sa7( PLAYER_WORK *w ) ;
static void pl35_rush_sa0( PLAYER_WORK *w ) ;
static void pl35_rush_sa1( PLAYER_WORK *w ) ;
static void pl35_rush_sa2( PLAYER_WORK *w ) ;
static void pl35_rush_sa3( PLAYER_WORK *w ) ;
static void pl35_rush_sa4( PLAYER_WORK *w ) ;
static void pl35_rush_sa5( PLAYER_WORK *w ) ;
static void pl35_rush_sa6( PLAYER_WORK *w ) ;
static void pl35_chouhatsu0( PLAYER_WORK *w ) ;
static void pl35_chouhatsu1( PLAYER_WORK *w ) ;
static void pl35_ex0( PLAYER_WORK *w ) ;
static void pl35_ex1( PLAYER_WORK *w ) ;
static void pl35_catch0( PLAYER_WORK *w ) ;
static void pl35_catch1( PLAYER_WORK *w ) ;
static void pl35_catch2( PLAYER_WORK *w ) ;
static void pl35_catch3( PLAYER_WORK *w ) ;
static void pl35_catch4( PLAYER_WORK *w ) ;
static void pl35_voice_clear( PLAYER_WORK *w ) ;
static void pl35_voice_set( PLAYER_WORK *w ) ;

/****************************************************************/
/*			His effects											*/
/****************************************************************/
void pl35_ef_set( PLAYER_WORK *w )
{
	shl35_ef_init( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl35_t3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl35_t3_0,
		pl35_t3_1,
		pl35_t3_2,
		pl35_t3_3,
		pl35_t3_4,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl35_t3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl35_t3_1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by the win's kind */
static void pl35_t3_2( PLAYER_WORK *w )
{
	static Uint8 win_tbl[16] = {
		0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3,
	} ;

	w->routine_3 ++ ;
	pl_char_set( w, 0, win_tbl[w->win_no] + 44 ) ;
}

/* the pose's end gives how long he holds it */
static void pl35_t3_3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->timer0 = w->cg_type ;
	}
}

static void pl35_t3_4( PLAYER_WORK *w )
{
	if( w->timer0 == 0 ){
		pl_act_end( w ) ;
		return ;
	}
	w->timer0 -- ;
	pl_char_move( w ) ;
}

/****************************************************************/
/*			The entrance: against Zangief, Chang, and his own	*/
/****************************************************************/
void pl35_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl35_appear_0,
		pl35_appear_1,
		pl35_appear_2,
	} ;
	static void ( *tbl4[] )( PLAYER_WORK *w ) = {
		pl35_appear4_0,
		pl35_appear4_1,
		pl35_appear4_2,
		pl35_chouhatsu1,
		pl35_appear_2,
	} ;
	static void ( *tbl39[] )( PLAYER_WORK *w ) = {
		pl35_appear39_0,
		pl35_appear39_1,
		pl35_appear39_2,
		pl35_chouhatsu1,
		pl35_appear_2,
	} ;

	PLAYER_WORK *em = w->em_w ;

	if( em->pl_type == PL_ZANGIEF ) tbl4[w->routine_3]( w ) ;
	else if( em->pl_type == PL_CHANG ) tbl39[w->routine_3]( w ) ;
	else tbl[w->routine_3]( w ) ;
}

static void pl35_appear_0( PLAYER_WORK *w )
{
	if( w->pl_index == Sys->winner ){
		pl_nml_set( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	pl_char_set( w, 0, 36 ) ;
}

static void pl35_appear_1( PLAYER_WORK *w )
{
	if( Sys->move_stop ) return ;
	w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl35_appear_2( PLAYER_WORK *w )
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

/* against Zangief: he walks in from off the screen, sweeping his stick */
static void pl35_appear4_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->scroll_stop = 1 ;
	w->rate_x = 0x18000 ;
	w->rate_gx = 0 ;
	w->timer0 = 22 ;
	w->timer1 = 0 ;
	pl_spd_dir_set( w ) ;
	pl_char_set( w, 2, 0 ) ;
}

static void pl35_appear4_1( PLAYER_WORK *w )
{
#ifdef CVS2_REV2
	PLAYER_WORK *em = w->em_w ;

#endif
	if( Sys->move_stop ) return ;
	if( w->timer0 <= 0 ){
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
			w->routine_3 ++ ;
			pl_char_set( w, 1, 2 ) ;
			w->rate_x = ( !w->rl_flag ) ? 0x30000 : -0x30000 ;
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
	}
}

static void pl35_appear4_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->timer0 > 0 ){
		w->timer0 -- ;
		pl_move_x( w ) ;
	}
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->xyz.x.l = pl_start_pos[w->pl_index].x.l ;
		w->scroll_stop = 0 ;
		w->timer0 = 102 ;
		pl_char_set( w, 2, 24 ) ;
	}
}

/* against Chang */
static void pl35_appear39_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer0 = 48 ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl35_appear39_1( PLAYER_WORK *w )
{
	if( Sys->move_stop ) return ;
	if( -- w->timer0 <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 17 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl35_appear39_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		switch( w->cg_type ){
		case 1 :
			pl_se_set( w, 42 ) ;
			break ;
		case 2 :
			pl_sound_set( w, 42 ) ;
			break ;
		case 3 :
			pl_sound_set( w, 28 ) ;
			break ;
		}
		w->cg_type = 0 ;
	}
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->timer0 = 102 ;
		pl_char_set( w, 2, 24 ) ;
	}
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl35_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl35_atck_p0,
		pl35_atck_p1,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl35_atck_k0,
		pl35_atck_k1,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl35_atck_cp0,
		pl35_atck_cp1,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl35_atck_ck0,
		pl35_atck_ck1,
	} ;

	if( w->routine_3 == 0 ) pl35_voice_clear( w ) ;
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
	pl35_voice_set( w ) ;
}

/* the punches, near and far */
static void pl35_atck_p0( PLAYER_WORK *w )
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
		if( w->em_dist < 66 ) no = 4 ;
		else no = 5 ;
		break ;
	}
	pl_atck_set( w, no ) ;
}

static void pl35_atck_p1( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
}

/* the kicks, near and far */
static void pl35_atck_k0( PLAYER_WORK *w )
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
		if( w->em_dist < 70 ) no = 10 ;
		else no = 11 ;
		break ;
	}
	pl_atck_set( w, no ) ;
}

static void pl35_atck_k1( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
}

/* the crouching punches */
static void pl35_atck_cp0( PLAYER_WORK *w )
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

static void pl35_atck_cp1( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
}

/* the crouching kicks */
static void pl35_atck_ck0( PLAYER_WORK *w )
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

static void pl35_atck_ck1( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
}

/****************************************************************/
/*			The attacks in the air								*/
/****************************************************************/
void pl35_jatck( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	pl35_voice_clear( w ) ;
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
/*			The commands, the strongest first					*/
/****************************************************************/
void pl35_com_ck( PLAYER_WORK *w )
{
	if( rush_sa_ck( w ) ) return ;
	if( counter_sa_ck( w ) ) return ;
	if( repel_ck( w ) ) return ;
	if( spin_ck( w ) ) return ;
	if( manchester_ck( w ) ) return ;
	if( hop_ck( w ) ) return ;
	if( dash_ck( w ) ) return ;
	if( chouhatsu_ck( w ) ) return ;
	if( pl35_ex_ck( w ) ) return ;
}

/* the super combo of blows that ends in a strike from above */
static int rush_sa_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( com_236236p2( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the super combo that catches an attack */
static int counter_sa_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( com_214214p( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Manchester Black */
static int manchester_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( com_214p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the swing that knocks shots back */
static int repel_ck( PLAYER_WORK *w )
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

/* the spinning sticks, kept going while the punch is held */
static int spin_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( com_236p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the hop and blow from above */
static int hop_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( com_214k( w, cw ) == 1 && !w->shot_out_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the rush forward */
static int dash_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( com_41236k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 2 ;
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
		w->pl_sp_kind = 7 ;
		w->atck_flag = 0 ;
		w->rl_flag = w->rl_waza ;
		return 1 ;
	}
	return 0 ;
}

int pl35_ex_ck( PLAYER_WORK *w )
{
	if( w->gc_attack_ok == 1 && com_6mpmk( w ) == 1 && pl_ex_ok_ck( w ) == 1 ){
		w->pl_sp_kind = 8 ;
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
int pl35_cancel_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 7 :
		w->atck_flag = 0 ;
	case 0 :
	case 2 :
	case 1 :
	case 3 :
	case 4 :
		return 1 ;
	default :
		break ;
	case 5 :
	case 6 :
		return pl_gauge_cancel_ck( w ) ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl35_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl35_manchester,
		pl35_hop,
		pl35_dash,
		pl35_repel,
		pl35_spin,
		pl35_counter_sa,
		pl35_rush_sa,
		pl35_chouhatsu,
		pl35_ex,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Manchester Black									*/
/*==============================================================*/
static void pl35_manchester( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl35_manchester0,
		pl35_manchester1,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl35_manchester0( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	w->routine_3 ++ ;
	w->timer0 = w->atck_level + 1 ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0 ;
		break ;
	case 1 :
		w->rate_x = 0x10000 ;
		break ;
	case 2 :
		w->rate_x = 0x18000 ;
		break ;
	}
	w->rate_gx = 0 ;
	if( em->cpu_level >= 18 ) w->low_atck_flag = 1 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level ) ;
	pl35_voice_clear( w ) ;
}

/* a blow for each strength, then the last */
static void pl35_manchester1( PLAYER_WORK *w )
{
	if( w->cg_prm ) pl_move_x_dir( w ) ;
	pl_char_move( w ) ;
	pl35_voice_set( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		if( -- w->timer0 == 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, w->atck_level + 3 ) ;
		}
	}
}

/*==============================================================*/
/*			The hop												*/
/*==============================================================*/
static void pl35_hop( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl35_hop0,
		pl35_hop1,
		pl35_hop2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl35_hop0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 6 ) ;
}

static void pl35_hop1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ) return ;
	w->routine_3 ++ ;
	w->jump_flag = 1 ;
	ef_hop_set( w ) ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x3c000 ;
		w->rate_y = 0x60000 ;
		w->rate_gy = -0x7000 ;
		break ;
	case 1 :
		w->rate_x = 0x4c000 ;
		w->rate_y = 0x68000 ;
		w->rate_gy = -0x7000 ;
		break ;
	case 2 :
		w->rate_x = 0x60000 ;
		w->rate_y = 0x80000 ;
		w->rate_gy = -0x8000 ;
		break ;
	}
	w->rate_gx = 0 ;
	if( !w->rl_flag ) w->rate_x = -w->rate_x ;
	pl_se_set( w, 60 ) ;
	pl_sound_set( w, 27 ) ;
}

static void pl35_hop2( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 9 ) ;
		pl_sound_set( w, 42 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The rush											*/
/*==============================================================*/
static void pl35_dash( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl35_dash0,
		pl35_dash1,
		pl35_dash2,
		pl35_dash3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl35_dash0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x60000 ;
		break ;
	case 1 :
		w->rate_x = 0xc0000 ;
		break ;
	case 2 :
		w->rate_x = 0xc0000 ;
		break ;
	}
	w->rate_gx = 0 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 12 ) ;
}

static void pl35_dash1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		pl_se_set( w, 62 ) ;
		pl_sound_set( w, 12 ) ;
		pl_sound_set( w, 40 ) ;
	}
}

static void pl35_dash2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move_x_dir( w ) ;
	if( w->cg_type == 1 ) w->routine_3 ++ ;
}

static void pl35_dash3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	switch( w->cg_type ){
	case 2 :
		pl_sound_set( w, 25 ) ;
	case 3 :
		pl_sound_set( w, 40 ) ;
		break ;
	case 4 :
		w->routine_3 ++ ;
		pl_sound_set( w, 25 ) ;
		pl_sound_set( w, 42 ) ;
		break ;
	}
	w->cg_type = 0 ;
}

/*==============================================================*/
/*			The swing that knocks shots back					*/
/*==============================================================*/
static void pl35_repel( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl35_repel0,
		pl35_repel1,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl35_repel0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->stand_flag = 0 ;
	PL35_LW( w )->f.cry_flag = 0 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 15 ) ;
}

static void pl35_repel1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		pl_sound_set( w, 42 ) ;
	}
	if( w->cg_type == 3 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		if( PL35_LW( w )->f.cry_flag == 1 ){
			pl_sound_set( w, 28 ) ;
			PL35_LW( w )->f.cry_flag = 0 ;
		}
	}
}

/* a shot met by the swing (from hit.c): it goes back, and loses its hit */
void pl35_repel_hit( PLAYER_WORK *w, PLAYER_WORK *sw )
{
	w->atck_flag = 1 ;
	PL35_LW( w )->f.cry_flag = 1 ;
	pl_se_set( w, 42 ) ;
	shl35_repel_set( w, sw ) ;
	if( sw->shot_one_hit != 0 || sw->shot_take_end != 0 ){
		sw->vitality = -1 ;
		sw->routine_0 = 2 ;
		sw->routine_1 = 0 ;
		sw->shot_one_hit = 0 ;
		sw->shot_take_end = 0 ;
	}
}

/*==============================================================*/
/*			The spinning sticks									*/
/*==============================================================*/
static void pl35_spin( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl35_spin0,
		pl35_spin1,
		pl35_spin2,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl35_spin0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer0 = 16 ;
	w->timer1 = 60 ;
	pl_atck_gauge_add( w, 4 ) ;
	PL35_LW( w )->f.cry_flag = 0 ;
	PL35_LW( w )->f.counter_flag = 0 ;
	pl_char_set( w, 2, w->atck_level + 18 ) ;
}

/* 16 frames at least, and up to 60 more while its punch is held */
static void pl35_spin1( PLAYER_WORK *w )
{
	static Uint16 sw_tbl[3] = { 0x100, 0x200, 0x400 } ;

	pl_char_move( w ) ;
	if( PL35_LW( w )->f.cry_flag == 0 && w->cg_type == 1 ){
		w->cg_type = 0 ;
		PL35_LW( w )->f.cry_flag = 1 ;
		pl_sound_set( w, 43 ) ;
		pl_sound_set( w, 6 ) ;
	}
	if( ( w->atck_sw & sw_tbl[w->atck_level] ) == 0 ) w->timer1 = 0 ;
	if( w->timer0 ) w->timer0 -- ;
	else if( w->timer1 ) w->timer1 -- ;
	if( ( w->timer0 | w->timer1 ) == 0 ){
		w->routine_3 ++ ;
		w->timer0 = w->timer1 = 0 ;
		pl_sound_set( w, 44 ) ;
		pl_char_set( w, 2, w->atck_level + 21 ) ;
	}
}

static void pl35_spin2( PLAYER_WORK *w )
{
	pl_sp_end( w ) ;
	if( w->cg_type == 1 ){
		pl_sound_set( w, 42 ) ;
		if( !PL35_LW( w )->f.counter_flag ) pl_sound_set( w, 10 ) ;
		w->cg_type = 0 ;
		PL35_LW( w )->f.cry_flag = 0 ;
		PL35_LW( w )->f.counter_flag = 0 ;
	}
}

/* an attack caught by the counter super combo (from hit.c) */
void pl35_counter_hit( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	PL35_LW( w )->f.counter_flag = 1 ;
	w->att_hit_ok = -1 ;
	w->hit_stop = 12 ;
	em->hit_stop2 = 22 ;
	ef_hit_mark_set( w ) ;
	pl_sound_set( w, 26 ) ;
	pl_se76_set( w ) ;
}

/*==============================================================*/
/*			The counter super combo								*/
/*==============================================================*/
static void pl35_counter_sa( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl35_counter_sa0,
		pl35_counter_sa1,
		pl35_counter_sa2,
		pl35_counter_sa3,
		pl35_counter_sa4,
		pl35_counter_sa5,
		pl_sp_end,
		pl35_counter_sa7,
	} ;

	tbl[w->routine_3]( w ) ;
	pl35_voice_set( w ) ;
}

static void pl35_counter_sa0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer0 = w->atck_level + 3 ;
	pl35_voice_clear( w ) ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 28 ) ;
}

static void pl35_counter_sa1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -40, 96 ) ;
	}
}

static void pl35_counter_sa2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

/* the guard held for a count of swings */
static void pl35_counter_sa3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		shl35_ef_set( w ) ;
	}
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		if( -- w->timer0 == 0 ){
			w->att_hit_ok = 0 ;
			w->routine_3 = ( w->atck_level == 2 ) ? 4 : 6 ;
			pl_char_set( w, 2, w->atck_level + 31 ) ;
		}
	}
}

static void pl35_counter_sa4( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		if( w->att_hit_ok == 1 ){
			w->routine_3 ++ ;
			em->tobi_cnt = 0 ;
			pl_catch_em_set( w ) ;
			pl_char_set( w, 2, 34 ) ;
			pl_catch_move( w ) ;
			pl_sound_set( w, 25 ) ;
		}
		else w->routine_3 = 6 ;
	}
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		w->att_hit_ok = 0 ;
	}
	pl_char_move( w ) ;
}

static void pl35_counter_sa5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->routine_3 ++ ;
		w->att_hit_ok = 0 ;
		pl_catch_set( w, 56 ) ;
	}
	else pl_catch_move( w ) ;
}

static void pl35_counter_sa7( PLAYER_WORK *w )
{
	pl_sp_end( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		ef_at4_set( w, 8, 190 ) ;
	}
}

/*==============================================================*/
/*			The super combo of blows							*/
/*==============================================================*/
static void pl35_rush_sa( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl35_rush_sa0,
		pl35_rush_sa1,
		pl35_rush_sa2,
		pl35_rush_sa3,
		pl35_rush_sa4,
		pl35_rush_sa5,
		pl35_rush_sa6,
	} ;
	static Sint32 spd_tbl[3] = { 0x40000, 0x60000, 0x80000 } ;	/* unused */

	tbl[w->routine_3]( w ) ;
}

static void pl35_rush_sa0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 35 ) ;
	pl35_voice_clear( w ) ;
}

static void pl35_rush_sa1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm == 1 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 12, 68 ) ;
	}
}

static void pl35_rush_sa2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

/* the blows, each stepping him on */
static void pl35_rush_sa3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl35_voice_set( w ) ;
	if( w->cg_type != 0 ){
		if( w->rl_flag == 0 ) w->xyz.x.w.h -= w->cg_type ;
		else w->xyz.x.w.h += w->cg_type ;
		w->cg_type = 0 ;
	}
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 38 ) ;
	}
}

static void pl35_rush_sa4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm == 1 ){
		w->routine_3 ++ ;
		w->cg_prm = 0 ;
		w->rate_x = 0x120000 ;
		w->rate_gx = 0 ;
	}
}

static void pl35_rush_sa5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move_x_dir( w ) ;
	if( w->cg_prm == 1 ){
		w->routine_3 ++ ;
		w->cg_prm = 0 ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
	}
}

static void pl35_rush_sa6( PLAYER_WORK *w )
{
	pl_sp_end( w ) ;
	if( w->cg_type != 0 ){
		if( w->rl_flag == 0 ) w->xyz.x.w.h -= w->cg_type ;
		else w->xyz.x.w.h += w->cg_type ;
		w->cg_type = 0 ;
	}
	pl35_voice_set( w ) ;
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl35_chouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl35_chouhatsu0,
		pl35_chouhatsu1,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl35_chouhatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
	w->timer0 = 102 ;
	pl_chouhatsu_set( w ) ;
	pl_char_set( w, 2, 24 ) ;
}

/* the pose held, then its end (also the entrances') */
static void pl35_chouhatsu1( PLAYER_WORK *w )
{
	if( -- w->timer0 == 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 25 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The EX move											*/
/*==============================================================*/
static void pl35_ex( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl35_ex0,
		pl35_ex1,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl35_ex0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 41 ) ;
	pl35_voice_clear( w ) ;
}

static void pl35_ex1( PLAYER_WORK *w )
{
	pl_sp_end( w ) ;
	pl35_voice_set( w ) ;
}

/****************************************************************/
/*			The throw											*/
/****************************************************************/
void pl35_catch( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl35_catch0,
		pl35_catch1,
		pl35_catch2,
		pl35_catch3,
		pl35_catch4,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl35_catch0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( !w->catch_pk ) pl_char_set( w, 2, 26 ) ;
	else pl_char_set( w, 2, 27 ) ;
}

static void pl35_catch1( PLAYER_WORK *w )
{
#ifdef CVS2_REV2
	PLAYER_WORK *em = w->em_w ;
#endif
	int no ;

	if( w->cg_type == 1 ){
		if( !w->catch_pk ){
			w->routine_3 += 2 ;
			w->prio_flag = -1 ;
			no = 52 ;
		}
		else {
			no = 53 ;
			w->routine_3 ++ ;
		}
		pl_catch_set( w, no ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_type & 0x10 ){
			switch( w->cg_type ){
			case 16 :
				pl_se_set( w, 50 ) ;
				ef_land_shake_set( w, -32, 0 ) ;
#ifdef CVS2_REV2
				vib_req( em->pl_index, 3 ) ;
#endif
				break ;
			case 17 :
				pl_sound_set( w, 42 ) ;
				pl_sound_set( w, 8 ) ;
				break ;
			case 18 :
				pl_se_set( w, 6 ) ;
				ef_at_set( w, -32, 16 ) ;
				pl_catch_hit_set( w, 82 ) ;
#ifdef CVS2_REV2
				ef_slam_set( w, -32, 0 ) ;
#endif
				break ;
			case 19 :
				ef_at_set( w, -16, 64 ) ;
				break ;
			}
			w->cg_type = 0 ;
		}
	}
}

static void pl35_catch2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else pl_char_move( w ) ;
}

static void pl35_catch3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 43 ) ;
	}
}

static void pl35_catch4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm != 0 ){
		if( w->rl_flag == 0 ) w->xyz.x.w.h -= w->cg_prm ;
		else w->xyz.x.w.h += w->cg_prm ;
		w->cg_prm = 0 ;
	}
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

/****************************************************************/
/*			His voices, by the frames of his moves				*/
/****************************************************************/
static void pl35_voice_clear( PLAYER_WORK *w )
{
	PL35_LOCAL *lw = PL35_LW( w ) ;

	lw->cg = 0 ;
}

/* a frame's voice, once as the frame comes */
static void pl35_voice_set( PLAYER_WORK *w )
{
	PL35_LOCAL *lw = PL35_LW( w ) ;

	if( w->cg_adrs->own_prm != 0 ){
		if( w->cg_adrs != lw->cg ){
			lw->cg = w->cg_adrs ;
			pl_sound_set( w, w->cg_adrs->own_prm ) ;
		}
	}
	else lw->cg = 0 ;
}
