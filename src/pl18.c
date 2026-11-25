/* Terry Bogard (character 18): his win poses, entrances, normal attacks, special moves, super combos
   and throw, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl18_def.h"

static void pl18_t3_0( PLAYER_WORK *w ) ;
static void pl18_t3_1( PLAYER_WORK *w ) ;
static void pl18_t3_2( PLAYER_WORK *w ) ;
static void pl18_t3_end( PLAYER_WORK *w ) ;
static void pl18_appear_0( PLAYER_WORK *w ) ;
static void pl18_appear_1( PLAYER_WORK *w ) ;
static void pl18_appear1_0( PLAYER_WORK *w ) ;
static void pl18_appear1_1( PLAYER_WORK *w ) ;
static void pl18_appear22_0( PLAYER_WORK *w ) ;
static void pl18_appear22_1( PLAYER_WORK *w ) ;
static void pl18_appear23_0( PLAYER_WORK *w ) ;
static void pl18_appear23_1( PLAYER_WORK *w ) ;
static void pl18_appear23_2( PLAYER_WORK *w ) ;
static void pl18_appear23_3( PLAYER_WORK *w ) ;
static void pl18_appear41_0( PLAYER_WORK *w ) ;
static void pl18_appear41_1( PLAYER_WORK *w ) ;
static void pl18_atck_p0( PLAYER_WORK *w ) ;
static void pl18_atck_p2( PLAYER_WORK *w ) ;
static void pl18_atck_k0( PLAYER_WORK *w ) ;
static void pl18_atck_cp0( PLAYER_WORK *w ) ;
static void pl18_atck_cp2( PLAYER_WORK *w ) ;
static void pl18_atck_ck0( PLAYER_WORK *w ) ;
int pl18_ex_ck( PLAYER_WORK *w ) ;
static int tackle_ck( PLAYER_WORK *w ) ;
static int geyser_ck( PLAYER_WORK *w ) ;
static int wolf_ck( PLAYER_WORK *w ) ;
static int dunk_ck( PLAYER_WORK *w ) ;
static int wave_ck( PLAYER_WORK *w ) ;
static int knuckle_ck( PLAYER_WORK *w ) ;
static int crack_ck( PLAYER_WORK *w ) ;
static int chouhatsu_ck( PLAYER_WORK *w ) ;
static void pl18_wave( PLAYER_WORK *w ) ;
static void pl18_wave0( PLAYER_WORK *w ) ;
static void pl18_wave1( PLAYER_WORK *w ) ;
static void pl18_knuckle( PLAYER_WORK *w ) ;
static void pl18_knuckle0( PLAYER_WORK *w ) ;
static void pl18_knuckle1( PLAYER_WORK *w ) ;
static void pl18_knuckle2( PLAYER_WORK *w ) ;
static void pl18_tackle( PLAYER_WORK *w ) ;
static void pl18_tackle0( PLAYER_WORK *w ) ;
static void pl18_tackle1( PLAYER_WORK *w ) ;
static void pl18_tackle2( PLAYER_WORK *w ) ;
static void pl18_tackle3( PLAYER_WORK *w ) ;
static void pl18_crack( PLAYER_WORK *w ) ;
static void pl18_crack0( PLAYER_WORK *w ) ;
static void pl18_crack1( PLAYER_WORK *w ) ;
static void pl18_crack2( PLAYER_WORK *w ) ;
static void pl18_chouhatsu( PLAYER_WORK *w ) ;
static void pl18_chouhatsu0( PLAYER_WORK *w ) ;
static void pl18_geyser( PLAYER_WORK *w ) ;
static void pl18_geyser0( PLAYER_WORK *w ) ;
static void pl18_geyser1( PLAYER_WORK *w ) ;
static void pl18_geyser2( PLAYER_WORK *w ) ;
static void pl18_geyser3( PLAYER_WORK *w ) ;
static void pl18_wolf( PLAYER_WORK *w ) ;
static void pl18_wolf0( PLAYER_WORK *w ) ;
static void pl18_wolf1( PLAYER_WORK *w ) ;
static void pl18_wolf2( PLAYER_WORK *w ) ;
static void pl18_wolf3( PLAYER_WORK *w ) ;
static void pl18_wolf4( PLAYER_WORK *w ) ;
static void pl18_wolf6( PLAYER_WORK *w ) ;
static void pl18_wolf7( PLAYER_WORK *w ) ;
static void pl18_dunk( PLAYER_WORK *w ) ;
static void pl18_dunk0( PLAYER_WORK *w ) ;
static void pl18_dunk1( PLAYER_WORK *w ) ;
static void pl18_dunk2( PLAYER_WORK *w ) ;
static void pl18_dunk3( PLAYER_WORK *w ) ;
static void pl18_dunk4( PLAYER_WORK *w ) ;
static void pl18_wave2( PLAYER_WORK *w ) ;
static void pl18_wave2_0( PLAYER_WORK *w ) ;
static void pl18_wave2_1( PLAYER_WORK *w ) ;
static void pl18_ex( PLAYER_WORK *w ) ;
static void pl18_ex0( PLAYER_WORK *w ) ;
static void pl18_ex1( PLAYER_WORK *w ) ;
static void pl18_ex2( PLAYER_WORK *w ) ;
static void pl18_ex3( PLAYER_WORK *w ) ;
static void pl18_catch0( PLAYER_WORK *w ) ;
static void pl18_catch1( PLAYER_WORK *w ) ;
static void pl18_catch2( PLAYER_WORK *w ) ;
static void pl18_jcatch0( PLAYER_WORK *w ) ;
static void pl18_jcatch1( PLAYER_WORK *w ) ;

void pl18_ef_set( PLAYER_WORK *w )
{
	shl18_ef_init( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl18_t3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl18_t3_0,
		pl18_t3_1,
		pl18_t3_2,
		pl18_t3_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl18_t3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl18_t3_1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by win_no; his own against Rock */
static void pl18_t3_2( PLAYER_WORK *w )
{
	static Uint8 tbl[] = { 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3 } ;
	PLAYER_WORK *em = w->em_w ;

	w->routine_3 ++ ;
	if( em->pl_type == PL_ROCK ) pl_char_set( w, 0, 86 ) ;
	else pl_char_set( w, 0, tbl[w->win_no] + 44 ) ;
}

static void pl18_t3_end( PLAYER_WORK *w )
{
	if( w->cg_type == 5 ){
		w->cg_type = 0 ;
		shl18_ef_set( w, 0 ) ;
	}
	pl_act_end( w ) ;
}

/****************************************************************/
/*			The entrances: against Ken, Geese, Yamazaki and Rock	*/
/****************************************************************/
void pl18_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl18_appear_0,
		pl18_appear_1,
	} ;
	static void ( *tbl1[] )( PLAYER_WORK *w ) = {
		pl18_appear1_0,
		pl18_appear1_1,
	} ;
	static void ( *tbl22[] )( PLAYER_WORK *w ) = {
		pl18_appear22_0,
		pl18_appear22_1,
	} ;
	static void ( *tbl23[] )( PLAYER_WORK *w ) = {
		pl18_appear23_0,
		pl18_appear23_1,
		pl18_appear23_2,
		pl18_appear23_3,
	} ;
	static void ( *tbl41[] )( PLAYER_WORK *w ) = {
		pl18_appear41_0,
		pl18_appear41_1,
	} ;
	PLAYER_WORK *em = w->em_w ;

	switch( em->pl_type ){
	case PL_KEN :
		tbl1[w->routine_3]( w ) ;
		break ;
	case PL_GEESE :
		tbl22[w->routine_3]( w ) ;
		break ;
	case PL_YAMAZAKI :
		tbl23[w->routine_3]( w ) ;
		break ;
	case PL_ROCK :
		tbl41[w->routine_3]( w ) ;
		break ;
	default :
		if( w->pl_index == Sys->winner ) pl_nml_set( w ) ;
		else tbl[w->routine_3]( w ) ;
		break ;
	}
}

static void pl18_appear_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 36 ) ;
}

static void pl18_appear_1( PLAYER_WORK *w )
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

/* against Ken */
static void pl18_appear1_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 81 ) ;
	shl18_ef_set( w, 2 ) ;
}

static void pl18_appear1_1( PLAYER_WORK *w )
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
		if( w->cg_type == 1 ){
			w->cg_type = 0 ;
			shl18_ef_set( w, 1 ) ;
		}
	}
}

/* against Geese */
static void pl18_appear22_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 80 ) ;
}

static void pl18_appear22_1( PLAYER_WORK *w )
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

/* against Yamazaki: he waits for Yamazaki's step */
static void pl18_appear23_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 82 ) ;
}

static void pl18_appear23_1( PLAYER_WORK *w )
{
	if( Sys->move_stop ) return ;
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 83 ) ;
	}
}

static void pl18_appear23_2( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( em->cg_type == 2 ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 84 ) ;
	}
}

static void pl18_appear23_3( PLAYER_WORK *w )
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

/* against Rock */
static void pl18_appear41_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 85 ) ;
}

static void pl18_appear41_1( PLAYER_WORK *w )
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
void pl18_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl18_atck_p0,
		pl_atck_wait,
		pl18_atck_p2,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl18_atck_k0,
		pl_atck_wait,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl18_atck_cp0,
		pl_atck_wait,
		pl18_atck_cp2,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl18_atck_ck0,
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

/* the punches, near or far; the heavy punch near, its own */
static void pl18_atck_p0( PLAYER_WORK *w )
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
		if( w->em_dist < 58 ){
			w->routine_3 = 2 ;
			no = 4 ;
		}
		else no = 5 ;
		break ;
	}
	pl_atck_set( w, no ) ;
}

/* the heavy punch near: the heavy kick with down forward goes on to the crouching heavy punch */
static void pl18_atck_p2( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
	if( w->att_hit_ok && w->cpu_flag == 0 && ( w->chain_sw & KEY_PUNCH ) == KEY_HP && ( w->pl_sw.now & KEY_LEVER ) == ( KEY_DOWN | KEY_FORWARD ) ){
		w->stand_flag = 0 ;
		w->atck_type = 1 ;
		w->atck_pk = 0 ;
		w->atck_level = 2 ;
		w->routine_3 = 2 ;
		pl_atck_set( w, 30 ) ;
	}
}

/* the kicks, near or far */
static void pl18_atck_k0( PLAYER_WORK *w )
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

/* crouching; forward and the heavy punch, the standing one's next */
static void pl18_atck_cp0( PLAYER_WORK *w )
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
		if( w->atck_sw & KEY_FORWARD ){
			w->stand_flag = 0 ;
			w->routine_3 = 2 ;
			pl_atck_set( w, 30 ) ;
		}
		else pl_atck_set( w, 14 ) ;
		break ;
	}
}

static void pl18_atck_cp2( PLAYER_WORK *w )
{
	w->stand_flag = 0 ;
	pl_atck_wait( w ) ;
}

static void pl18_atck_ck0( PLAYER_WORK *w )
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
void pl18_jatck( PLAYER_WORK *w )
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
void pl18_com_ck( PLAYER_WORK *w )
{
	if( tackle_ck( w ) ) return ;
	if( geyser_ck( w ) ) return ;
	if( wolf_ck( w ) ) return ;
	if( wave_ck( w ) ) return ;
	if( dunk_ck( w ) ) return ;
	if( knuckle_ck( w ) ) return ;
	if( crack_ck( w ) ) return ;
	if( chouhatsu_ck( w ) ) return ;
	if( pl18_ex_ck( w ) ) return ;
}

int pl18_ex_ck( PLAYER_WORK *w )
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

/* Rising Tackle */
static int tackle_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( com_tame28p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Power Geyser */
static int geyser_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( com_2141236p( w, cw ) == 1 && !w->shot_out_cnt && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Buster Wolf */
static int wolf_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( com_236236k2( w, cw ) == 1 && !w->shot_out_cnt && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Power Dunk */
static int dunk_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;

	if( com_623k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Power Wave, one at a time */
static int wave_ck( PLAYER_WORK *w )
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

/* Burn Knuckle */
static int knuckle_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( com_214p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Crack Shoot */
static int crack_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( com_214k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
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
		w->pl_sp_kind = 4 ;
		w->atck_flag = 0 ;
		w->rl_flag = w->rl_waza ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			Whether the special move can be cancelled			*/
/****************************************************************/
int pl18_cancel_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 4 :
		w->atck_flag = 0 ;
	case 3 :
	case 1 :
	case 2 :
	case 7 :
		return 1 ;
	default :
		break ;
	case 0 :
		if( w->shot_out_cnt == 0 ) return 1 ;
		break ;
	case 5 :
	case 6 :
		if( w->shot_out_cnt == 0 ) return pl_gauge_cancel_ck( w ) ;
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl18_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl18_wave,
		pl18_knuckle,
		pl18_tackle,
		pl18_crack,
		pl18_chouhatsu,
		pl18_geyser,
		pl18_wolf,
		pl18_dunk,
		pl18_wave2,
		pl18_ex,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Power Wave											*/
/*==============================================================*/
static void pl18_wave( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl18_wave0,
		pl18_wave1,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl18_wave0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 2 ) ;
}

static void pl18_wave1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		shl18_shot_set( w, w->atck_level + 6 ) ;
	}
}

/*==============================================================*/
/*			Burn Knuckle										*/
/*==============================================================*/
static void pl18_knuckle( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl18_knuckle0,
		pl18_knuckle1,
		pl18_knuckle2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl18_knuckle0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0xc0000 ;
		w->rate_y = 0x5000 ;
		break ;
	case 1 :
		w->rate_x = 0xc0000 ;
		w->rate_y = 0x7800 ;
		break ;
	case 2 :
		w->rate_x = 0xc0000 ;
		w->rate_y = 0xa000 ;
		break ;
	}
	w->rate_gx = 0 ;
	w->rate_gy = -0x1000 ;
	pl_spd_dir_set( w ) ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 5 ) ;
}

static void pl18_knuckle1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		shl18_ef_set( w, 3 ) ;
	}
}

static void pl18_knuckle2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->atck_flag = 0 ;
		pl_char_set( w, 2, w->atck_level + 8 ) ;
	}
}

/*==============================================================*/
/*			Rising Tackle										*/
/*==============================================================*/
static void pl18_tackle( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl18_tackle0,
		pl18_tackle1,
		pl18_tackle2,
		pl18_tackle3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl18_tackle0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0 ;
		w->rate_y = 0x50000 ;
		break ;
	case 1 :
		w->rate_x = 0x8000 ;
		w->rate_y = 0x70000 ;
		break ;
	case 2 :
		w->rate_x = 0x10000 ;
		w->rate_y = 0x90000 ;
		break ;
	}
	w->rate_gx = 0 ;
	w->rate_gy = -0x6000 ;
	pl_spd_dir_set( w ) ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 11 ) ;
}

static void pl18_tackle1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm != 0 ){
		if( w->rl_flag == 0 ) w->xyz.x.w.h -= w->cg_prm ;
		else w->xyz.x.w.h += w->cg_prm ;
		w->cg_prm = 0 ;
	}
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		ef_hop_set( w ) ;
	}
}

static void pl18_tackle2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm != 0 ){
		if( w->rl_flag == 0 ) w->xyz.x.w.h -= w->cg_prm ;
		else w->xyz.x.w.h += w->cg_prm ;
		w->cg_prm = 0 ;
	}
	pl_move( w ) ;
	if( w->rate_y <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 14 ) ;
	}
}

static void pl18_tackle3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->atck_flag = 0 ;
		pl_char_set( w, 2, 15 ) ;
	}
}

/*==============================================================*/
/*			Crack Shoot											*/
/*==============================================================*/
static void pl18_crack( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl18_crack0,
		pl18_crack1,
		pl18_crack2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl18_crack0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x40000 ;
		w->rate_y = 0x60000 ;
		break ;
	case 1 :
		w->rate_x = 0x40000 ;
		w->rate_y = 0x70000 ;
		break ;
	case 2 :
		w->rate_x = 0x40000 ;
		w->rate_y = 0x80000 ;
		break ;
	}
	w->rate_gx = 0 ;
	w->rate_gy = -0x8000 ;
	pl_spd_dir_set( w ) ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 16 ) ;
}

static void pl18_crack1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
	}
}

static void pl18_crack2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->atck_flag = 0 ;
		pl_char_set( w, 2, 19 ) ;
	}
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl18_chouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl18_chouhatsu0,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl18_chouhatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
	pl_chouhatsu_set( w ) ;
	pl_char_set( w, 2, 20 ) ;
}

/*==============================================================*/
/*			Power Geyser										*/
/*==============================================================*/
static void pl18_geyser( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl18_geyser0,
		pl18_geyser1,
		pl18_geyser2,
		pl18_geyser3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl18_geyser0( PLAYER_WORK *w )
{
	PL18_LOCAL *lw = PL18_LW( w ) ;

	w->routine_3 ++ ;
	pl_sa_freeze_set( w ) ;
	lw->geyser_cnt = 0 ;
	pl_char_set( w, 2, w->atck_level + 21 ) ;
}

static void pl18_geyser1( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 0, 112 ) ;
	}
	pl_char_move( w ) ;
}

static void pl18_geyser2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

/* a blast at each of cg_type; the first one nearer */
static void pl18_geyser3( PLAYER_WORK *w )
{
	PL18_LOCAL *lw = PL18_LW( w ) ;

	pl_char_move( w ) ;
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		shl18_shot_set( w, w->atck_level ) ;
		if( lw->geyser_cnt == 1 ) ef_blow_set( w, -16, 0 ) ;
		else ef_blow_set( w, -80, 0 ) ;
		quake_set( 1 ) ;
		lw->geyser_cnt ++ ;
	}
	if( w->cg_end_flag < 0 ) w->routine_3 ++ ;
}

/*==============================================================*/
/*			Buster Wolf											*/
/*==============================================================*/
static void pl18_wolf( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl18_wolf0,
		pl18_wolf1,
		pl18_wolf2,
		pl18_wolf3,
		pl18_wolf4,
		pl_sp_end,
		pl18_wolf6,
		pl18_wolf7,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl18_wolf0( PLAYER_WORK *w )
{
	PL18_LOCAL *lw = PL18_LW( w ) ;

	w->routine_3 ++ ;
	pl_sa_freeze_set( w ) ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0xc0000 ;
		w->rate_y = 0x5000 ;
		break ;
	case 1 :
		w->rate_x = 0xc0000 ;
		w->rate_y = 0x8000 ;
		break ;
	case 2 :
		w->rate_x = 0xc0000 ;
		w->rate_y = 0xa000 ;
		break ;
	}
	w->rate_gx = 0 ;
	w->rate_gy = -0x1000 ;
	pl_spd_dir_set( w ) ;
	lw->wolf_cnt = 0 ;
	pl_char_set( w, 2, w->atck_level + 24 ) ;
}

static void pl18_wolf1( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 0, 52 ) ;
	}
	pl_char_move( w ) ;
}

static void pl18_wolf2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

static void pl18_wolf3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		shl18_ef_set( w, 5 ) ;
	}
}

/* the dash: on a hit he stops for the blast (step 6), else lands */
static void pl18_wolf4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( w->att_hit_ok ){
		w->routine_3 = 6 ;
		w->att_hit_ok = 0 ;
		w->jump_flag = 0 ;
		w->rate_x = 0x20000 ;
		w->rate_gx = -0x1000 ;
		w->rate_y = 0 ;
		w->rate_gy = 0 ;
		pl_spd_dir_set( w ) ;
		pl_floor_set( w ) ;
		quake_set( 2 ) ;
		pl_char_set( w, 2, w->atck_level + 27 ) ;
	}
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->atck_flag = 0 ;
		pl_char_set( w, 2, w->atck_level + 30 ) ;
	}
}

static void pl18_wolf6( PLAYER_WORK *w )
{
	PL18_LOCAL *lw = PL18_LW( w ) ;

	pl_jump_move( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		quake_set( 1 ) ;
		lw->wolf_cnt ++ ;
	}
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 33 ) ;
	}
}

static void pl18_wolf7( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->cg_end_flag < 0 ){
		if( w->att_hit_ok ) em->tobi_cnt = 0 ;
		pl_nml_set( w ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Power Dunk											*/
/*==============================================================*/
static void pl18_dunk( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl18_dunk0,
		pl18_dunk1,
		pl18_dunk2,
		pl18_dunk3,
		pl18_dunk4,
		pl_sp_end,
	} ;
	PL18_LOCAL *lw = PL18_LW( w ) ;

	tbl[w->routine_3]( w ) ;
}

static void pl18_dunk0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 36 ) ;
}

static void pl18_dunk1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = 0x40000 ;
		w->rate_gx = 0 ;
		switch( w->atck_level ){
		case 0 :
			w->rate_y = 0x60000 ;
			w->rate_gy = -0x4000 ;
			break ;
		case 1 :
			w->rate_y = 0x6c000 ;
			w->rate_gy = -0x4000 ;
			break ;
		case 2 :
			w->rate_y = 0x78000 ;
			w->rate_gy = -0x4000 ;
			break ;
		}
		pl_spd_dir_set( w ) ;
	}
}

static void pl18_dunk2( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( w->rate_y < 0x5a000 ){
		w->routine_3 ++ ;
		w->att_hit_ok = 0 ;
		pl_char_set( w, 2, w->atck_level + 39 ) ;
	}
	pl_char_move( w ) ;
}

static void pl18_dunk3( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( w->rate_y < 0x24000 ){
		w->routine_3 ++ ;
		w->rate_x = 0x50000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x18000 ;
		w->rate_gy = -0x8000 ;
		pl_spd_dir_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl18_dunk4( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->atck_flag = 0 ;
		pl_char_set( w, 2, w->atck_level + 42 ) ;
	}
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		shl18_ef_set( w, 4 ) ;
	}
}

/*==============================================================*/
/*			A Power Wave no command here sets					*/
/*==============================================================*/
static void pl18_wave2( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl18_wave2_0,
		pl18_wave2_1,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl18_wave2_0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	if( w->atck_level == 0 ) no = 2 ;
	else no = 3 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, no ) ;
}

static void pl18_wave2_1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		shl18_shot_set( w, w->atck_level + 6 ) ;
	}
}

/*==============================================================*/
/*			The EX move											*/
/*==============================================================*/
static void pl18_ex( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl18_ex0,
		pl18_ex1,
		pl18_ex2,
		pl18_ex3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl18_ex0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0 ;
	w->rate_y = 0x50000 ;
	w->rate_gx = 0 ;
	w->rate_gy = -0x6000 ;
	pl_spd_dir_set( w ) ;
	pl_char_set( w, 2, 45 ) ;
}

static void pl18_ex1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm != 0 ){
		if( w->rl_flag == 0 ) w->xyz.x.w.h -= w->cg_prm ;
		else w->xyz.x.w.h += w->cg_prm ;
		w->cg_prm = 0 ;
	}
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
	}
}

static void pl18_ex2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm != 0 ){
		if( w->rl_flag == 0 ) w->xyz.x.w.h -= w->cg_prm ;
		else w->xyz.x.w.h += w->cg_prm ;
		w->cg_prm = 0 ;
	}
	pl_move( w ) ;
	if( w->rate_y <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 14 ) ;
	}
}

static void pl18_ex3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->atck_flag = 0 ;
		pl_char_set( w, 2, 15 ) ;
	}
}

/****************************************************************/
/*			The throws: forward or back, and in the air			*/
/****************************************************************/
void pl18_catch( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl18_catch0,
		pl18_catch1,
		pl18_catch2,
	} ;
	static void ( *jtbl[] )( PLAYER_WORK *w ) = {
		pl18_jcatch0,
		pl18_jcatch1,
	} ;

	if( w->catch_pk != 2 ) tbl[w->routine_3]( w ) ;
	else jtbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl18_catch0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->catch_pk == 0 ) pl_char_set( w, 2, 0 ) ;
	else {
		w->rl_flag = ( w->rl_flag + 1 ) & 1 ;
		w->rl_waza = ( w->rl_waza + 1 ) & 1 ;
		pl_char_set( w, 2, 1 ) ;
	}
}

static void pl18_catch1( PLAYER_WORK *w )
{
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		if( w->catch_pk == 0 ){
			ef_at_set( w, -53, 72 ) ;
			pl_catch_set( w, 35 ) ;
		}
		else pl_catch_set( w, 36 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl18_catch2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( w->catch_pk ){
			w->rl_flag = ( w->rl_flag + 1 ) & 1 ;
			w->rl_waza = ( w->rl_waza + 1 ) & 1 ;
		}
		pl_nml_set( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl18_jcatch0( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		pl_catch_set( w, 4 ) ;
	}
	pl_char_move( w ) ;
}

static void pl18_jcatch1( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_nml_set( w ) ;
	}
	else pl_char_move( w ) ;
}
