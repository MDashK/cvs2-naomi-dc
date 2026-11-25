/* Sagat (character 09): his win poses, entrance, normal attacks, special moves and super combos, each a
   run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl09_def.h"

static void pl09_t3_0( PLAYER_WORK *w ) ;
static void pl09_t3_1( PLAYER_WORK *w ) ;
static void pl09_t3_2( PLAYER_WORK *w ) ;
static void pl09_t3_3( PLAYER_WORK *w ) ;
static void pl09_t3_4( PLAYER_WORK *w ) ;
static void pl09_appear_0( PLAYER_WORK *w ) ;
static void pl09_appear_1( PLAYER_WORK *w ) ;
static void pl09_atck_p0( PLAYER_WORK *w ) ;
static void pl09_atck_k0( PLAYER_WORK *w ) ;
static void pl09_atck_k2( PLAYER_WORK *w ) ;
static void pl09_atck_cp0( PLAYER_WORK *w ) ;
static void pl09_atck_ck0( PLAYER_WORK *w ) ;
int pl09_ex_ck( PLAYER_WORK *w ) ;
static int cannon_ck( PLAYER_WORK *w ) ;
static int raid_ck( PLAYER_WORK *w ) ;
static int genocide_ck( PLAYER_WORK *w ) ;
static int gcannon_ck( PLAYER_WORK *w ) ;
static int upper_ck( PLAYER_WORK *w ) ;
static int knee_ck( PLAYER_WORK *w ) ;
static int shot_ck( PLAYER_WORK *w ) ;
static int gshot_ck( PLAYER_WORK *w ) ;
static int chouhatsu_ck( PLAYER_WORK *w ) ;
static Sint8 pl09_move_land_ck( PLAYER_WORK *w ) ;
static void pl09_upper( PLAYER_WORK *w ) ;
static void pl09_shot( PLAYER_WORK *w ) ;
static void pl09_knee( PLAYER_WORK *w ) ;
static void pl09_chouhatsu( PLAYER_WORK *w ) ;
static void pl09_genocide( PLAYER_WORK *w ) ;
static void pl09_raid( PLAYER_WORK *w ) ;
static void pl09_cannon( PLAYER_WORK *w ) ;
static void pl09_ex( PLAYER_WORK *w ) ;
static void pl09_catch_h2( PLAYER_WORK *w ) ;
static void pl09_upper0( PLAYER_WORK *w ) ;
static void pl09_upper1( PLAYER_WORK *w ) ;
static void pl09_upper2( PLAYER_WORK *w ) ;
static void pl09_upper3( PLAYER_WORK *w ) ;
static void pl09_upper4( PLAYER_WORK *w ) ;
static void pl09_crouch_end( PLAYER_WORK *w ) ;
static void pl09_shot0( PLAYER_WORK *w ) ;
static void pl09_shot1( PLAYER_WORK *w ) ;
static void pl09_shot2( PLAYER_WORK *w ) ;
static void pl09_knee0( PLAYER_WORK *w ) ;
static void pl09_knee1( PLAYER_WORK *w ) ;
static void pl09_knee2( PLAYER_WORK *w ) ;
static void pl09_knee3( PLAYER_WORK *w ) ;
static void pl09_knee4( PLAYER_WORK *w ) ;
static void pl09_chouhatsu0( PLAYER_WORK *w ) ;
static void pl09_genocide0( PLAYER_WORK *w ) ;
static void pl09_genocide1( PLAYER_WORK *w ) ;
static void pl09_genocide2( PLAYER_WORK *w ) ;
static void pl09_genocide3( PLAYER_WORK *w ) ;
static void pl09_genocide4( PLAYER_WORK *w ) ;
static void pl09_genocide5( PLAYER_WORK *w ) ;
static void pl09_genocide6( PLAYER_WORK *w ) ;
static void pl09_genocide7( PLAYER_WORK *w ) ;
static void pl09_genocide8( PLAYER_WORK *w ) ;
static void pl09_genocide9( PLAYER_WORK *w ) ;
static void pl09_raid0( PLAYER_WORK *w ) ;
static void pl09_raid1( PLAYER_WORK *w ) ;
static void pl09_raid2( PLAYER_WORK *w ) ;
static void pl09_raid3( PLAYER_WORK *w ) ;
static void pl09_raid4( PLAYER_WORK *w ) ;
static void pl09_raid5( PLAYER_WORK *w ) ;
static void pl09_raid6( PLAYER_WORK *w ) ;
static void pl09_cannon0( PLAYER_WORK *w ) ;
static void pl09_cannon1( PLAYER_WORK *w ) ;
static void pl09_cannon2( PLAYER_WORK *w ) ;
static void pl09_cannon3( PLAYER_WORK *w ) ;
static void pl09_ex0( PLAYER_WORK *w ) ;
static void pl09_ex1( PLAYER_WORK *w ) ;
static void pl09_ex2( PLAYER_WORK *w ) ;
static void pl09_ex3( PLAYER_WORK *w ) ;
static void pl09_ex4( PLAYER_WORK *w ) ;
static void pl09_ex5( PLAYER_WORK *w ) ;
static void pl09_catch_t0( PLAYER_WORK *w ) ;
static void pl09_catch_t1( PLAYER_WORK *w ) ;
static void pl09_catch_h0( PLAYER_WORK *w ) ;
static void pl09_catch_h1( PLAYER_WORK *w ) ;
static void pl09_catch_h3( PLAYER_WORK *w ) ;

/* the fight starts */
#define FIGHT_SET( w )	( ( w )->routine_0 = PL_FIGHT, ( w )->routine_1 = 0, ( w )->routine_2 = 0, \
	( w )->routine_3 = 0, ( w )->entrance_flag = 0, pl_char_set( w, 0, 0 ) )

/****************************************************************/
/*			His effects											*/
/****************************************************************/
void pl09_ef_set( PLAYER_WORK *w )
{
	shl09_ef_init( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl09_t3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl09_t3_0,
		pl09_t3_1,
		pl09_t3_2,
		pl09_t3_3,
		pl09_t3_4,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl09_t3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl09_t3_1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by the win's kind */
static void pl09_t3_2( PLAYER_WORK *w )
{
	static Uint8 win_tbl[16] = {
		0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3,
	} ;

	w->routine_3 ++ ;
	pl_char_set( w, 0, win_tbl[w->win_no] + 44 ) ;
}

/* his voice, and how long the pose waits after it */
static void pl09_t3_3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( w->cg_type == 1 ) w->timer = pl_voice_set( w, 2 ) ;
		else {
			w->timer = pl_voice_set( w, 1 ) ;
			w->timer += 20 ;
		}
	}
}

static void pl09_t3_4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->timer == 0 ) pl_win_end( w ) ;
	else w->timer -- ;
}

/****************************************************************/
/*			The entrance: against Ryu, and two others, his own	*/
/****************************************************************/
void pl09_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl09_appear_0,
		pl09_appear_1,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl09_appear_0( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	w->routine_3 ++ ;
	switch( em->pl_type ){
	case PL_RYU :
		pl_char_set( w, 0, 81 ) ;
		break ;
	case PL_KING :
	case PL_JOE :
		pl_char_set( w, 0, 80 ) ;
		break ;
	default :
		if( w->pl_index == Sys->winner ){
			pl_nml_set( w ) ;
			return ;
		}
		pl_char_set( w, 0, 36 ) ;
		break ;
	}
}

static void pl09_appear_1( PLAYER_WORK *w )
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
void pl09_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl09_atck_p0,
		pl_atck_wait,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl09_atck_k0,
		pl_atck_wait,
		pl09_atck_k2,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl09_atck_cp0,
		pl_atck_wait,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl09_atck_ck0,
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
static void pl09_atck_p0( PLAYER_WORK *w )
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

/* the kicks, near and far */
static void pl09_atck_k0( PLAYER_WORK *w )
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

/* a kick that goes on to a second while its button is held */
static void pl09_atck_k2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		if( !w->cpu_flag && ( w->rl_sw.on & KEY_MK ) ) w->dir = 1 ;
	}
	else {
		w->routine_3 = 1 ;
		if( w->dir ) pl_char_set( w, 3, 30 ) ;
	}
}

/* the crouching punches */
static void pl09_atck_cp0( PLAYER_WORK *w )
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

/* the crouching kicks */
static void pl09_atck_ck0( PLAYER_WORK *w )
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
void pl09_jatck( PLAYER_WORK *w )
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
/*			The commands, the strongest first					*/
/****************************************************************/
void pl09_com_ck( PLAYER_WORK *w )
{
	if( cannon_ck( w ) ) return ;
	if( genocide_ck( w ) ) return ;
	if( gcannon_ck( w ) ) return ;
	if( raid_ck( w ) ) return ;
	if( upper_ck( w ) ) return ;
	if( knee_ck( w ) ) return ;
	if( shot_ck( w ) ) return ;
	if( gshot_ck( w ) ) return ;
	if( chouhatsu_ck( w ) ) return ;
	if( pl09_ex_ck( w ) ) return ;
}

int pl09_ex_ck( PLAYER_WORK *w )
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

/* the Tiger Cannon */
static int cannon_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;

	if( com_236236p( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && !w->shot_out_cnt && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Tiger Raid */
static int raid_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( com_214214k( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Tiger Genocide */
static int genocide_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( com_236236k2( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Tiger Cannon low */
static int gcannon_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[8] ;

	if( com_214214p( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && !w->shot_out_cnt && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Tiger Uppercut */
static int upper_ck( PLAYER_WORK *w )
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

/* the Tiger Knee */
static int knee_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( com_623k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Tiger Shot */
static int shot_ck( PLAYER_WORK *w )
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

/* the Ground Tiger Shot */
static int gshot_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( com_236k( w, cw ) == 1 && !w->shot_out_cnt && pl_sp_ok_ck( w ) == 1 ){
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
int pl09_cancel_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 4 :
		w->atck_flag = 0 ;
	case 0 :
	case 3 :
		if( w->jump_flag == 0 ) return 1 ;
		break ;
	case 1 :
	case 2 :
		if( w->jump_flag == 0 && !w->shot_out_cnt ) return 1 ;
		else break ;
	case 8 :
	case 7 :
		if( w->jump_flag == 0 && !w->shot_out_cnt ) return pl_gauge_cancel_ck( w ) ;
		break ;
	case 5 :
	case 6 :
		if( w->jump_flag == 0 ) return pl_gauge_cancel_ck( w ) ;
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl09_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl09_upper,
		pl09_shot,
		pl09_shot,
		pl09_knee,
		pl09_chouhatsu,
		pl09_genocide,
		pl09_raid,
		pl09_cannon,
		pl09_cannon,
		pl09_ex,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/* the computer's are the same */
void pl09_cpu_sp_atck( PLAYER_WORK *w )
{
	pl09_sp_atck( w ) ;
}

/* moved by its speeds; whether it has landed */
static Sint8 pl09_move_land_ck( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ) return 1 ;
	return 0 ;
}

/*==============================================================*/
/*			Tiger Uppercut										*/
/*==============================================================*/
static void pl09_upper( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl09_upper0,
		pl09_upper1,
		pl09_upper2,
		pl09_upper3,
		pl09_upper4,
		pl09_crouch_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl09_upper0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x40000 ;
		w->rate_y = 0x60000 ;
		break ;
	case 1 :
		w->rate_x = 0x60000 ;
		w->rate_y = 0x78000 ;
		break ;
	case 2 :
		w->rate_x = 0x80000 ;
		w->rate_y = 0x90000 ;
		break ;
	}
	w->rate_gx = -0x8000 ;
	w->rate_gy = -0x6000 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level ) ;
}

/* a step forward into it */
static void pl09_upper1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( w->rl_flag ) w->xyz.x.w.h += 10 ;
		else w->xyz.x.w.h -= 10 ;
	}
}

static void pl09_upper2( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_se_set( w ) ;
		ef_hop_set( w ) ;
	}
	pl_char_move( w ) ;
}

/* up till x's speed turns, then straight */
static void pl09_upper3( PLAYER_WORK *w )
{
	if( w->rate_x < 0 ){
		w->routine_3 ++ ;
		w->rate_x = w->rate_gx = 0 ;
	}
	else {
		if( w->rate_y < 0 ) w->rate_gy = -0x6000 ;
		pl_move_dir( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl09_upper4( PLAYER_WORK *w )
{
	if( w->rate_y < 0 ) w->rate_gy = -0x6000 ;
	pl_move_dir( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		w->atck_flag = 0 ;
		pl_char_set( w, 2, w->atck_level + 3 ) ;
	}
	else pl_char_move( w ) ;
}

/* the end of a move landing crouched */
static void pl09_crouch_end( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_crouch_set( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Tiger Shot, and Ground Tiger Shot					*/
/*==============================================================*/
static void pl09_shot( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl09_shot0,
		pl09_shot1,
		pl09_shot2,
	} ;

	if( w->pl_sp_kind == 1 ) w->stand_flag = 0 ;
	else w->stand_flag = 1 ;
	tbl[w->routine_3]( w ) ;
}

static void pl09_shot0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->pl_sp_kind == 2 ){
		pl_atck_gauge_add( w, 4 ) ;
		pl_char_set( w, 2, w->atck_level + 9 ) ;
	}
	else {
		w->low_atck_flag = 1 ;
		pl_atck_gauge_add( w, 4 ) ;
		pl_char_set( w, 2, w->atck_level + 6 ) ;
	}
}

static void pl09_shot1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		if( w->pl_sp_kind == 1 ) shl09_shot_set( w, 0 ) ;
		else shl09_shot_set( w, 1 ) ;
		w->shot_out_cnt ++ ;
	}
}

/* the Ground Tiger Shot's ends crouched */
static void pl09_shot2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( w->pl_sp_kind == 1 ) pl_nml_set( w ) ;
		else pl_crouch_set( w ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Tiger Knee											*/
/*==============================================================*/
static void pl09_knee( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl09_knee0,
		pl09_knee1,
		pl09_knee2,
		pl09_knee3,
		pl09_knee4,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl09_knee0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->low_atck_flag = 1 ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x90000 ;
		w->rate_y = 0xb0000 ;
		break ;
	case 1 :
		w->rate_x = 0x88000 ;
		w->rate_y = 0xc0000 ;
		break ;
	case 2 :
		w->rate_x = 0x80000 ;
		w->rate_y = 0xd0000 ;
		break ;
	}
	w->rate_gx = 0 ;
	w->rate_gy = -0x1a000 ;
	if( !w->rl_flag ) w->rate_x = -w->rate_x ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 12 ) ;
}

static void pl09_knee1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_se_set( w ) ;
		ef_hop_set( w ) ;
		if( w->rl_flag ) w->xyz.x.w.h += 40 ;
		else w->xyz.x.w.h -= 40 ;
	}
}

/* at the top, a slow drift down */
static void pl09_knee2( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		if( w->rl_flag ) w->rate_x = 0x10000 ;
		else w->rate_x = -0x10000 ;
		w->rate_gx = w->rate_y = 0 ;
		w->rate_gy = -0x6000 ;
		pl_char_set( w, 2, w->atck_level + 15 ) ;
	}
	pl_char_move( w ) ;
}

static void pl09_knee3( PLAYER_WORK *w )
{
	if( pl09_move_land_ck( w ) ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_move( w ) ;
	}
	else if( !w->cg_type ) pl_char_move( w ) ;
}

static void pl09_knee4( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_crouch_set( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl09_chouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl09_chouhatsu0,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl09_chouhatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
	pl_chouhatsu_set( w ) ;
	pl_char_set( w, 2, 18 ) ;
}

/*==============================================================*/
/*			Tiger Genocide: the Tiger Knee and Tiger Uppercut	*/
/*==============================================================*/
static void pl09_genocide( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl09_genocide0,
		pl09_genocide1,
		pl09_genocide2,
		pl09_genocide3,
		pl09_genocide4,
		pl09_genocide5,
		pl09_genocide6,
		pl09_genocide7,
		pl09_genocide8,
		pl09_genocide9,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl09_genocide0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0x80000 ;
	w->rate_gx = 0 ;
	w->rate_y = 0x20000 ;
	w->rate_gy = -0x3000 ;
	pl_spd_dir_set( w ) ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 19 ) ;
}

static void pl09_genocide1( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -40, 98 ) ;
	}
	pl_char_move( w ) ;
}

static void pl09_genocide2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

/* the knee */
static void pl09_genocide3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_se_set( w ) ;
		ef_hop_set( w ) ;
		if( w->rl_flag ) w->xyz.x.w.h += 40 ;
		else w->xyz.x.w.h -= 40 ;
	}
}

static void pl09_genocide4( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		w->rate_x = 0 ;
		w->rate_gy = -0x8000 ;
		pl_char_set( w, 2, w->atck_level + 22 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl09_genocide5( PLAYER_WORK *w )
{
	if( pl09_move_land_ck( w ) ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 25 ) ;
	}
	else if( w->cg_type == 4 ) pl_char_move( w ) ;
}

/* the uppercut, by the kick's strength; the fourth row the heavy's second */
static void pl09_genocide6( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[4][4] = {
		{ 0x70000, 0x70000, -0x8000, -0x6000 },
		{ 0xc0000, 0x90000, -0x8000, -0x6000 },
		{ 0x50000, 0x50000, -0x8000, -0x8000 },
		{ 0xc0000, 0x90000, -0x8000, -0x6000 },
	} ;

	if( w->cg_type == 6 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_se_set( w ) ;
		ef_hop_set( w ) ;
		w->rate_x = spd_tbl[w->atck_level][0] ;
		w->rate_y = spd_tbl[w->atck_level][1] ;
		w->rate_gx = spd_tbl[w->atck_level][2] ;
		w->rate_gy = spd_tbl[w->atck_level][3] ;
	}
	pl_char_move( w ) ;
}

static void pl09_genocide7( PLAYER_WORK *w )
{
	if( w->rate_x < 0 ){
		w->routine_3 ++ ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
	}
	else pl_move_dir( w ) ;
	pl_char_move( w ) ;
}

/* the heavy's goes up a second time */
static void pl09_genocide8( PLAYER_WORK *w )
{
	if( pl09_move_land_ck( w ) ){
		if( w->atck_level == 2 ){
			w->routine_3 = 6 ;
			w->atck_level = 3 ;
			pl_char_set( w, 2, 28 ) ;
		}
		else {
			w->routine_3 ++ ;
			if( w->atck_level == 3 ) w->atck_level = 2 ;
			pl_floor_set( w ) ;
			w->jump_flag = 0 ;
			pl_land_se_set( w ) ;
			pl_land_ef_set( w, 0, 0 ) ;
			pl_char_set( w, 2, w->atck_level + 29 ) ;
		}
	}
	else pl_char_move( w ) ;
}

static void pl09_genocide9( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_crouch_set( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Tiger Raid: a run in, and a string of kicks			*/
/*==============================================================*/
static void pl09_raid( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl09_raid0,
		pl09_raid1,
		pl09_raid2,
		pl09_raid3,
		pl09_raid4,
		pl09_raid5,
		pl09_raid6,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl09_raid0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->low_atck_flag = 1 ;
	w->rate_x = 0x20000 ;
	w->rate_gx = 0 ;
	w->rate_gy = 0 ;
	w->rate_y = 0 ;
	pl_spd_dir_set( w ) ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 32 ) ;
}

static void pl09_raid1( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -40, 97 ) ;
	}
	pl_char_move( w ) ;
}

static void pl09_raid2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

static void pl09_raid3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 3 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_se_set( w ) ;
		ef_follow_set( w, 16 ) ;
		if( w->rl_flag ) w->rate_x = 0xa0000 ;
		else w->rate_x = -0xa0000 ;
	}
	else pl_move_x( w ) ;
}

static void pl09_raid4( PLAYER_WORK *w )
{
	pl_move_x( w ) ;
	if( w->cg_type == 22 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl09_raid5( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 35 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl09_raid6( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_crouch_set( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Tiger Cannon, high and low							*/
/*==============================================================*/
static void pl09_cannon( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl09_cannon0,
		pl09_cannon1,
		pl09_cannon2,
		pl09_cannon3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl09_cannon0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->low_atck_flag = 1 ;
	pl_sa_freeze_set( w ) ;
	if( w->pl_sp_kind == 8 ) pl_char_set( w, 2, 39 ) ;
	else pl_char_set( w, 2, 38 ) ;
}

static void pl09_cannon1( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		if( w->pl_sp_kind == 8 ) pl_sa_ef_set( w, 40, 52 ) ;
		else pl_sa_ef_set( w, 24, 72 ) ;
	}
	pl_char_move( w ) ;
}

static void pl09_cannon2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_shot_set( w ) ;
	}
}

static void pl09_cannon3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		pl_nml_set( w ) ;
		return ;
	}
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		if( w->pl_sp_kind == 8 ) shl09_shot_set( w, w->atck_level + 5 ) ;
		else shl09_shot_set( w, w->atck_level + 2 ) ;
		w->shot_out_cnt ++ ;
	}
}

/*==============================================================*/
/*			The EX move: an uppercut							*/
/*==============================================================*/
static void pl09_ex( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl09_ex0,
		pl09_ex1,
		pl09_ex2,
		pl09_ex3,
		pl09_ex4,
		pl09_ex5,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl09_ex0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0x60000 ;
	w->rate_y = 0x78000 ;
	w->rate_gx = -0x8000 ;
	w->rate_gy = -0x6000 ;
	pl_char_set( w, 2, 43 ) ;
}

static void pl09_ex1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( w->rl_flag ) w->xyz.x.w.h += 10 ;
		else w->xyz.x.w.h -= 10 ;
	}
}

static void pl09_ex2( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_se_set( w ) ;
		ef_hop_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl09_ex3( PLAYER_WORK *w )
{
	if( w->rate_x < 0 ){
		w->routine_3 ++ ;
		w->rate_x = w->rate_gx = 0 ;
	}
	else {
		if( w->rate_y < 0 ) w->rate_gy = -0x6000 ;
		pl_move_dir( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl09_ex4( PLAYER_WORK *w )
{
	if( w->rate_y < 0 ) w->rate_gy = -0x6000 ;
	pl_move_dir( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_floor_set( w ) ;
		w->atck_flag = 0 ;
		pl_char_set( w, 2, 44 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl09_ex5( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_crouch_set( w ) ;
	else pl_char_move( w ) ;
}

/****************************************************************/
/*			The throws: one thrown, and a hold he knees			*/
/****************************************************************/
void pl09_catch( PLAYER_WORK *w )
{
	static void ( *t_tbl[] )( PLAYER_WORK *w ) = {
		pl09_catch_t0,
		pl09_catch_t1,
		pl_sp_end,
	} ;
	static void ( *h_tbl[] )( PLAYER_WORK *w ) = {
		pl09_catch_h0,
		pl09_catch_h1,
		pl09_catch_h2,
		pl09_catch_h3,
		pl_sp_end,
	} ;

	if( w->catch_pk ) h_tbl[w->routine_3]( w ) ;
	else t_tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

/* the computer's are the same */
void pl09_cpu_catch( PLAYER_WORK *w )
{
	pl09_catch( w ) ;
}

static void pl09_catch_t0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 40 ) ;
}

static void pl09_catch_t1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		pl_catch_set( w, 135 ) ;
	}
}

static void pl09_catch_h0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer = 100 ;
	PL09_LW( w )->hit1_flag = 0 ;
	pl_char_set( w, 2, 41 ) ;
}

static void pl09_catch_h1( PLAYER_WORK *w )
{
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		PL09_LW( w )->escape_flag = 0 ;
		pl09_catch_h2( w ) ;
	}
	else pl_char_move( w ) ;
}

/* the knees, sped by the buttons, till he lets go or the one held breaks out */
static void pl09_catch_h2( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	int no ;

	if( PL09_LW( w )->hit1_flag ) no = 133 ;
	else {
		no = 132 ;
		PL09_LW( w )->hit1_flag ++ ;
	}
	pl_char_move( w ) ;
	if( w->cg_type == 3 ){
		if( em->vitality <= 0 || PL09_LW( w )->escape_flag ){
			w->routine_3 ++ ;
			w->cg_type = 0 ;
			pl_char_set( w, 2, 42 ) ;
		}
	}
	else if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		pl_catch_hold_hit_set( w, no ) ;
		ef_at_set( w, -80, 80 ) ;
	}
	pl_catch_renda_move( w ) ;
	if( pl_catch_escape_ck( w, em ) == 1 ) PL09_LW( w )->escape_flag = 1 ;
}

static void pl09_catch_h3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		pl_catch_set( w, 131 ) ;
		ef_at_set( w, -80, 80 ) ;
	}
}
