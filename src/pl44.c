/* Yun (character 44): his win poses, entrances, normal attacks, special moves, super combos and
   throws, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"

static void pl44_t3_0( PLAYER_WORK *w ) ;
static void pl44_t3_1( PLAYER_WORK *w ) ;
static void pl44_t3_2( PLAYER_WORK *w ) ;
static void pl44_t3_3( PLAYER_WORK *w ) ;
static void pl44_t3_4( PLAYER_WORK *w ) ;
static void pl44_appear_0( PLAYER_WORK *w ) ;
static void pl44_appear_1( PLAYER_WORK *w ) ;
static void pl44_appear_end( PLAYER_WORK *w ) ;
static void pl44_appear_a( PLAYER_WORK *w ) ;
static void pl44_appear_b( PLAYER_WORK *w ) ;
static void pl44_appear_c( PLAYER_WORK *w ) ;
static void pl44_appear2_0( PLAYER_WORK *w ) ;
static void pl44_appear2_1( PLAYER_WORK *w ) ;
static void pl44_atck_p0( PLAYER_WORK *w ) ;
static void pl44_atck_p2( PLAYER_WORK *w ) ;
static void pl44_atck_p3( PLAYER_WORK *w ) ;
static void pl44_atck_p4( PLAYER_WORK *w ) ;
static void pl44_atck_p5( PLAYER_WORK *w ) ;
static void pl44_atck_p6( PLAYER_WORK *w ) ;
static void pl44_atck_p7( PLAYER_WORK *w ) ;
static void pl44_atck_k0( PLAYER_WORK *w ) ;
static void pl44_atck_k2( PLAYER_WORK *w ) ;
static void pl44_atck_k3( PLAYER_WORK *w ) ;
static void pl44_atck_k4( PLAYER_WORK *w ) ;
static void pl44_atck_k5( PLAYER_WORK *w ) ;
static void pl44_atck_k6( PLAYER_WORK *w ) ;
static void pl44_atck_cp0( PLAYER_WORK *w ) ;
static void pl44_atck_ck0( PLAYER_WORK *w ) ;
static void pl44_atck_ck2( PLAYER_WORK *w ) ;
static void pl44_atck_j0( PLAYER_WORK *w ) ;
static int sa_sourai_ck( PLAYER_WORK *w ) ;
static int sa_kick_ck( PLAYER_WORK *w ) ;
static int sa_youhou_ck( PLAYER_WORK *w ) ;
static int sa_dive_ck( PLAYER_WORK *w ) ;
static int zenpou_ck( PLAYER_WORK *w ) ;
static int tetsuzan_ck( PLAYER_WORK *w ) ;
static int zesshou_ck( PLAYER_WORK *w ) ;
static int nishou_ck( PLAYER_WORK *w ) ;
static int koboku_ck( PLAYER_WORK *w ) ;
static int chouhatsu_ck( PLAYER_WORK *w ) ;
int pl44_ex_ck( PLAYER_WORK *w ) ;
static void pl44_tetsuzan( PLAYER_WORK *w ) ;
static void pl44_tetsuzan0( PLAYER_WORK *w ) ;
static void pl44_tetsuzan1( PLAYER_WORK *w ) ;
static void pl44_zesshou( PLAYER_WORK *w ) ;
static void pl44_zesshou0( PLAYER_WORK *w ) ;
static void pl44_zesshou1( PLAYER_WORK *w ) ;
static void pl44_zesshou2( PLAYER_WORK *w ) ;
static void pl44_nishou( PLAYER_WORK *w ) ;
static void pl44_nishou0( PLAYER_WORK *w ) ;
static void pl44_nishou1( PLAYER_WORK *w ) ;
static void pl44_nishou2( PLAYER_WORK *w ) ;
static void pl44_nishou3( PLAYER_WORK *w ) ;
static void pl44_nishou4( PLAYER_WORK *w ) ;
static void pl44_nishou5( PLAYER_WORK *w ) ;
static void pl44_nishou6( PLAYER_WORK *w ) ;
static void pl44_koboku( PLAYER_WORK *w ) ;
static void pl44_koboku0( PLAYER_WORK *w ) ;
static void pl44_koboku1( PLAYER_WORK *w ) ;
static void pl44_zenpou( PLAYER_WORK *w ) ;
static void pl44_zenpou0( PLAYER_WORK *w ) ;
static void pl44_zenpou1( PLAYER_WORK *w ) ;
static void pl44_zenpou2( PLAYER_WORK *w ) ;
static void pl44_sa_sourai( PLAYER_WORK *w ) ;
static void pl44_sa_sourai0( PLAYER_WORK *w ) ;
static void pl44_sa_sourai1( PLAYER_WORK *w ) ;
static void pl44_sa_sourai2( PLAYER_WORK *w ) ;
static void pl44_sa_sourai3( PLAYER_WORK *w ) ;
static void pl44_sa_sourai4( PLAYER_WORK *w ) ;
static void pl44_sa_youhou( PLAYER_WORK *w ) ;
static void pl44_sa_youhou0( PLAYER_WORK *w ) ;
static void pl44_sa_youhou1( PLAYER_WORK *w ) ;
static void pl44_sa_youhou2( PLAYER_WORK *w ) ;
static void pl44_sa_youhou3( PLAYER_WORK *w ) ;
static void pl44_chouhatsu( PLAYER_WORK *w ) ;
static void pl44_chouhatsu0( PLAYER_WORK *w ) ;
static void pl44_sa_kick( PLAYER_WORK *w ) ;
static void pl44_sa_kick0( PLAYER_WORK *w ) ;
static void pl44_sa_kick1( PLAYER_WORK *w ) ;
static void pl44_sa_kick2( PLAYER_WORK *w ) ;
static void pl44_sa_kick3( PLAYER_WORK *w ) ;
static void pl44_sa_dive( PLAYER_WORK *w ) ;
static void pl44_sa_dive0( PLAYER_WORK *w ) ;
static void pl44_sa_dive1( PLAYER_WORK *w ) ;
static void pl44_sa_dive2( PLAYER_WORK *w ) ;
static void pl44_sa_dive3( PLAYER_WORK *w ) ;
static void pl44_sa_dive4( PLAYER_WORK *w ) ;
static void pl44_sa_dive5( PLAYER_WORK *w ) ;
static void pl44_sa_dive6( PLAYER_WORK *w ) ;
static void pl44_sa_dive7( PLAYER_WORK *w ) ;
static void pl44_sa_dive8( PLAYER_WORK *w ) ;
static void pl44_sa_dive9( PLAYER_WORK *w ) ;
static void pl44_sa_dive10( PLAYER_WORK *w ) ;
static void pl44_ex( PLAYER_WORK *w ) ;
static void pl44_ex0( PLAYER_WORK *w ) ;
static void pl44_ex1( PLAYER_WORK *w ) ;
static void pl44_ex2( PLAYER_WORK *w ) ;
static void pl44_ex3( PLAYER_WORK *w ) ;
static void pl44_catch0( PLAYER_WORK *w ) ;
static void pl44_catch1( PLAYER_WORK *w ) ;
static void pl44_catch2( PLAYER_WORK *w ) ;
/****************************************************************/
/*			His effects											*/
/****************************************************************/
void pl44_ef_set( PLAYER_WORK *w )
{
	shl44_ef_init( w ) ;
	shl44_ef_set( w, 4, 0 ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl44_t3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl44_t3_0,
		pl44_t3_1,
		pl44_t3_2,
		pl44_t3_3,
		pl44_t3_4,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl44_t3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl44_t3_1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose by the win; the third is an effect of its own, held a while */
static void pl44_t3_2( PLAYER_WORK *w )
{
	static Uint8 win_tbl[] = { 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3 } ;
	int no = win_tbl[w->win_no] ;

	w->routine_3 ++ ;
	w->timer0 = 0 ;
	if( no != 2 ) pl_char_set( w, 0, no + 44 ) ;
	else {
		w->routine_3 ++ ;
		w->timer0 = 35 ;
		shl44_ef_set( w, 1, 0 ) ;
	}
}

static void pl44_t3_3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag == 1 ){
		w->cg_end_flag = 0 ;
		quake_set( 0 ) ;
	}
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		switch( w->win_no ){
		case 0 :
		case 4 :
			pl_voice_set( w, 6 ) ;
			w->timer0 = 30 ;
			break ;
		case 1 :
		case 3 :
		case 5 :
			if( random() & 1 ){
				pl_voice_set( w, 5 ) ;
				w->timer0 = 72 ;
			}
			else {
				pl_voice_set( w, 7 ) ;
				w->timer0 = 54 ;
			}
			break ;
		case 2 :
			break ;
		}
	}
	if( w->timer0 ) w->timer0 -- ;
	if( w->timer0 == 0 && w->cg_end_flag < 0 ) pl_win_end( w ) ;
}

static void pl44_t3_4( PLAYER_WORK *w )
{
	if( w->timer0 ){
		if( -- w->timer0 == 0 ) pl_char_set( w, 0, 46 ) ;
	}
	else pl_act_end( w ) ;
}

/****************************************************************/
/*			The entrances, his own and against Chun-Li			*/
/****************************************************************/
void pl44_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl44_appear_0,
		pl44_appear_1,
		pl44_appear_end,
	} ;
	static void ( *tbl2[] )( PLAYER_WORK *w ) = {
		pl44_appear2_0,
		pl44_appear2_1,
		pl44_appear_end,
	} ;
	PLAYER_WORK *em = w->em_w ;

	if( em->pl_type == PL_CHUN_LI ) tbl2[w->routine_3]( w ) ;
	else tbl[w->routine_3]( w ) ;
}

/* the second side's own entrance, one of three at random */
static void pl44_appear_0( PLAYER_WORK *w )
{
	if( w->pl_index == Sys->winner ){
		pl_nml_set( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	w->timer1 = 0 ;
	w->type = random() % 3 ;
	switch( w->type ){
	case 0 :
		w->timer0 = 0 ;
		pl_char_set( w, 0, 36 ) ;
		break ;
	case 1 :
		w->timer0 = 16 ;
		w->rl_flag ^= 1 ;
		w->scroll_stop = 1 ;
		w->wall_ng_flag = 1 ;
		w->xyz.x.w.h += w->pl_index == 0 ? 356 : -356 ;
		w->xyz.y.w.h = w->ground_y + 80 ;
		w->rate_x = 0xa4000 ;
		w->rate_gx = -0x2000 ;
		w->rate_y = 0x58000 ;
		w->rate_gy = -0x5000 ;
		w->jump_flag = 1 ;
		pl_spd_dir_set( w ) ;
		pl_char_set( w, 0, 81 ) ;
		pl_se_set( w, 84 ) ;
		break ;
	case 2 :
		w->timer0 = 0 ;
		shl44_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 0, 82 ) ;
		break ;
	}
}

static void pl44_appear_1( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl44_appear_a,
		pl44_appear_b,
		pl44_appear_c,
	} ;

	if( Sys->move_stop == 0 ) tbl[w->type]( w ) ;
}

static void pl44_appear_end( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = 0 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
		w->entrance_flag = 0 ;
		w->type = 0 ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		pl_char_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}

/* the first: a voice at random as the frames' mark comes, then the end */
static void pl44_appear_a( PLAYER_WORK *w )
{
	int voice_tbl[3] = { 0, 1, 2 } ;

	if( !w->timer1 ){
		pl_char_move( w ) ;
		if( w->cg_type == 1 ){
			w->timer1 ++ ;
			w->timer0 = pl_voice_set( w, voice_tbl[( random() + Sys->round_no ) % 3] ) ;
		}
	}
	else if( -- w->timer0 == 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 80 ) ;
	}
	else pl_char_move( w ) ;
}

/* the second: he leaps in from behind and lands at his place */
static void pl44_appear_b( PLAYER_WORK *w )
{
	if( !w->timer1 ){
		if( w->timer0 > 0 ){
			w->timer0 -- ;
			return ;
		}
		pl_move( w ) ;
		if( pl_land_ck( w ) == 1 ){
			w->timer1 ++ ;
			w->timer0 = 0 ;
			pl_floor_set( w ) ;
			w->jump_flag = 0 ;
			w->xyz.x.l = pl_start_pos[w->pl_index].x.l ;
			w->xyz.x.w.h += w->pl_index == 0 ? 24 : -24 ;
			w->cg_ctr = 1 ;
			pl_char_move( w ) ;
		}
		else {
			pl_char_move( w ) ;
			if( w->cg_type == 2 ){
				w->cg_type = 0 ;
				shl44_ef_set( w, 3, 0 ) ;
			}
		}
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_end_flag < 0 ){
			w->rl_flag ^= 1 ;
			w->scroll_stop = 0 ;
			w->wall_ng_flag = 0 ;
			w->xyz.x.l = pl_start_pos[w->pl_index].x.l ;
			pl44_appear_end( w ) ;
		}
	}
}

/* the third: his effect's entrance, a voice, then the end */
static void pl44_appear_c( PLAYER_WORK *w )
{
	if( !w->timer1 ){
		pl_char_move( w ) ;
		if( w->cg_type == 1 ){
			w->timer1 ++ ;
			w->timer0 = pl_voice_set( w, 1 ) ;
		}
	}
	else if( -- w->timer0 == 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 83 ) ;
	}
	else pl_char_move( w ) ;
}

/* against Chun-Li: he drops in once she is ready */
static void pl44_appear2_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = w->rate_gx = w->timer0 = 0 ;
	w->rate_y = 0x40000 ;
	w->rate_gy = -0x4000 ;
	pl_char_set( w, 0, 84 ) ;
}

static void pl44_appear2_1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( !Sys->move_stop && em->timer1 > 0 ){
		if( w->timer0 && -- w->timer0 == 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 0, 85 ) ;
			return ;
		}
		if( !w->cg_prm ){
			pl_jump_move( w ) ;
			pl_char_move( w ) ;
		}
		else {
			pl_floor_set( w ) ;
			pl_char_move( w ) ;
		}
		if( w->cg_type == 1 ){
			w->cg_type = 0 ;
			w->timer0 = pl_voice_set( w, 0 ) ;
		}
	}
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl44_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl44_atck_p0,
		pl_atck_wait,
		pl44_atck_p2,
		pl44_atck_p3,
		pl44_atck_p4,
		pl44_atck_p5,
		pl44_atck_p6,
		pl44_atck_p7,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl44_atck_k0,
		pl_atck_wait,
		pl44_atck_k2,
		pl44_atck_k3,
		pl44_atck_k4,
		pl44_atck_k5,
		pl44_atck_k6,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl44_atck_cp0,
		pl_atck_wait,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl44_atck_ck0,
		pl_atck_wait,
		pl44_atck_ck2,
	} ;
	static void ( *j_tbl[] )( PLAYER_WORK *w ) = {
		pl44_atck_j0,
		pl_atck_wait,
	} ;

	if( !w->atck_type ){
		w->stand_flag = 0 ;
		if( !w->atck_pk ) p_tbl[w->routine_3]( w ) ;
		else k_tbl[w->routine_3]( w ) ;
	}
	else if( w->atck_type == 1 ){
		w->stand_flag = 1 ;
		if( !w->atck_pk ) cp_tbl[w->routine_3]( w ) ;
		else ck_tbl[w->routine_3]( w ) ;
	}
	else {
		w->stand_flag = 0 ;
		j_tbl[w->routine_3]( w ) ;
	}
}

/* the punches, near and far; the light and medium ones run on to the chains below */
static void pl44_atck_p0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_dist < 32 ){
			w->routine_3 = 5 ;
			no = 0 ;
		}
		else {
			w->routine_3 = 5 ;
			no = 1 ;
		}
		break ;
	case 1 :
		w->routine_3 = 2 ;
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

/* the medium punch, on to the heavy one with no direction */
static void pl44_atck_p2( PLAYER_WORK *w )
{
	Uint16 sw ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else if( !w->cpu_flag && w->att_hit_ok ){
		if( w->chain_sw ){
			sw = w->chain_sw ;
			w->chain_sw = 0 ;
		}
		else sw = w->pl_sw.on ;
		if( sw & KEY_HP && !( w->pl_sw.now & KEY_LEVER ) ){
			w->routine_3 ++ ;
			w->att_hit_ok = 0 ;
			pl_char_set( w, 3, 33 ) ;
		}
	}
}

/* and on again with the heavy punch and back, stepping in */
static void pl44_atck_p3( PLAYER_WORK *w )
{
	Uint16 sw ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else if( !w->cpu_flag && w->att_hit_ok ){
		if( w->chain_sw ){
			sw = w->chain_sw ;
			w->chain_sw = 0 ;
		}
		else sw = w->pl_sw.on ;
		if( sw & KEY_HP && ( w->pl_sw.now & KEY_LEVER ) == KEY_BACK ){
			w->routine_3 = 7 ;
			w->att_hit_ok = 0 ;
			w->rate_x = 0x1c0000 ;
			w->rate_gx = 0 ;
			pl_move_x_dir( w ) ;
			shl44_ef_set( w, 2, 0 ) ;
			pl_char_set( w, 3, 34 ) ;
		}
	}
}

static void pl44_atck_p4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

/* the light punch: on with the light kick, or again with a light button */
static void pl44_atck_p5( PLAYER_WORK *w )
{
	Uint16 sw ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else if( !w->cpu_flag ){
		if( w->att_hit_ok ){
			if( w->chain_sw ){
				sw = w->chain_sw ;
				w->chain_sw = 0 ;
			}
			else sw = w->pl_sw.on ;
			if( sw & KEY_LK && !( w->pl_sw.now & KEY_LEVER ) ){
				w->routine_3 ++ ;
				w->att_hit_ok = 0 ;
				pl_char_set( w, 3, 6 ) ;
				return ;
			}
		}
		if( w->cg_type < 0 && pl_atck_ck( w ) == 1 ) w->routine_3 = 0 ;
	}
}

/* and on with the medium punch */
static void pl44_atck_p6( PLAYER_WORK *w )
{
	Uint16 sw ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else if( !w->cpu_flag && w->att_hit_ok ){
		if( w->chain_sw ){
			sw = w->chain_sw ;
			w->chain_sw = 0 ;
		}
		else sw = w->pl_sw.on ;
		if( sw & KEY_MP && !( w->pl_sw.now & KEY_LEVER ) ){
			w->routine_3 = 4 ;
			w->att_hit_ok = 0 ;
			pl_atck_set( w, 35 ) ;
		}
	}
}

static void pl44_atck_p7( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		pl_nml_set( w ) ;
		return ;
	}
	if( w->att_hit_ok ){
		w->att_hit_ok = 0 ;
		w->sp_cancel_flag = 6 ;
	}
}

/* the kicks, near and far; the medium one held forward is a hop */
static void pl44_atck_k0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_dist < 48 ) no = 6 ;
		else no = 7 ;
		break ;
	case 1 :
		if( w->atck_sw & KEY_FORWARD ){
			w->routine_3 = 2 ;
			w->rate_y = 0x40000 ;
			w->rate_gy = -0x8000 ;
			no = 30 ;
		}
		else if( w->em_dist < 48 ){
			w->routine_3 = 6 ;
			w->sjump_flag = 0 ;
			no = 8 ;
		}
		else {
			w->routine_3 = 6 ;
			w->sjump_flag = 0 ;
			no = 9 ;
			break ;
		}
		break ;
	case 2 :
		if( w->em_dist < 48 ){
			w->routine_3 = 4 ;
			no = 10 ;
		}
		else {
			w->routine_3 = 3 ;
			no = 11 ;
		}
		break ;
	}
	pl_atck_set( w, no ) ;
}

static void pl44_atck_k2( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[] = { 0, 0xa0000, 0x60000, 0x80000 } ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		w->rate_x = spd_tbl[w->cg_prm] ;
		w->cg_prm = 0 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
		pl_move_x( w ) ;
		if( w->cg_type ){
			w->jump_flag = 0 ;
			w->xyz.y.w.h = w->ground_y ;
			w->xyz.y.w.l = 0 ;
		}
		else {
			w->jump_flag = 1 ;
			pl_move_y( w ) ;
		}
	}
}

static void pl44_atck_k3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else if( w->cg_prm ){
		w->rate_x = 0x100000 ;
		w->cg_prm = 0 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
		pl_move_x( w ) ;
	}
}

/* the near heavy kick: up and over */
static void pl44_atck_k4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = 0x10000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x38000 ;
		w->rate_gy = -0x6000 ;
		if( !w->rl_flag ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

static void pl44_atck_k5( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 = 1 ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->atck_flag = 0 ;
		pl_land_ef_set( w, 0, 0 ) ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
	else if( !w->cg_type ) pl_char_move( w ) ;
}

/* the medium kick: a jump on from a hit */
static void pl44_atck_k6( PLAYER_WORK *w )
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

/* the crouching punches */
static void pl44_atck_cp0( PLAYER_WORK *w )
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

/* the crouching kicks; the heavy one slides */
static void pl44_atck_ck0( PLAYER_WORK *w )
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
		w->routine_3 = 2 ;
		w->rate_x = 0x30000 ;
		w->rate_gx = 0 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
		pl_atck_set( w, 17 ) ;
		break ;
	}
}

static void pl44_atck_ck2( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[] = { 0, 0xa0000, 0x20000 } ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_crouch_set( w ) ;
	else {
		w->rate_x = spd_tbl[w->cg_prm] ;
		w->cg_prm = 0 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
		pl_move_x( w ) ;
	}
}

/* in the air: the dive kick to its landing, and the light punch on to the heavy one forward */
static void pl44_atck_j0( PLAYER_WORK *w )
{
	Uint16 sw ;

	if( w->atck_pk ){
		pl_char_move( w ) ;
		if( !w->cg_prm ) pl_move( w ) ;
		if( pl_land_ck( w ) == 1 ){
			w->routine_3 ++ ;
			w->stand_flag = 0 ;
			pl_floor_set( w ) ;
			w->jump_flag = 0 ;
			w->atck_flag = 0 ;
			w->chain_sw = 0 ;
			w->chained_flag = 0 ;
			com_clear( &w->sys_com_w[2] ) ;
			pl_flag_clear( w ) ;
			/* sjump_flag and rate_gx are cleared with a zero of their own (+0) */
			if( w->sjump_flag == -1 ){
				w->sjump_flag = +0 ;
				w->timer = 7 ;
			}
			else {
				w->sjump_flag = +0 ;
				w->timer = 0 ;
			}
			w->atck_flag = 0 ;
			w->rate_x = 0x100000 ;
			w->rate_gx = +0 ;
			pl_move_x_dir( w ) ;
			pl_atck_set( w, 32 ) ;
			pl_land_se_set( w ) ;
			pl_land_ef_set( w, 0, 0 ) ;
		}
	}
	else {
		if( !w->atck_level && w->att_hit_ok ){
			if( w->chain_sw ) sw = w->chain_sw ;
			else sw = w->pl_sw.on ;
			if( sw & KEY_HP && w->cg_prm && ( w->pl_sw.now & KEY_LEVER ) == KEY_FORWARD ){
				w->atck_level = 2 ;
				w->att_hit_ok = 0 ;
				pl_atck_set( w, 36 ) ;
				return ;
			}
		}
		pl_char_move( w ) ;
		pl_jump_move( w ) ;
		if( pl_land_ck( w ) == 1 ){
			pl_land_set( w ) ;
			pl_land_se_set( w ) ;
			pl_land_ef_set( w, 0, 0 ) ;
		}
	}
}

/****************************************************************/
/*			The attacks in the air								*/
/****************************************************************/
void pl44_jatck( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	if( w->atck_pk && w->dir >= 0 && ( w->atck_sw & ( KEY_DOWN | KEY_FORWARD ) ) == ( KEY_DOWN | KEY_FORWARD ) && w->ground_y + 64 < w->xyz.y.w.h ){
		w->atck_type = 2 ;
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = 0 ;
		w->routine_2 = 5 ;
		w->routine_3 = 0 ;
		w->rate_gx = 0 ;
		w->rate_y = -0x20000 ;
		w->rate_gy = -0x4000 ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0x20000 ;
			break ;
		case 1 :
			w->rate_x = 0x40000 ;
			break ;
		case 2 :
			w->rate_x = 0x60000 ;
			break ;
		}
		pl_spd_dir_set( w ) ;
		pl_atck_set( w, 31 ) ;
		return ;
	}
	if( !w->dir ){
		if( !w->atck_pk ){
			switch( w->atck_level ){
			case 0 :
				w->atck_type = 2 ;
				w->routine_0 = PL_FIGHT ;
				w->routine_1 = 0 ;
				w->routine_2 = 5 ;
				w->routine_3 = 0 ;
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
	else if( !w->atck_pk ){
		switch( w->atck_level ){
		case 0 :
			w->atck_type = 2 ;
			w->routine_0 = PL_FIGHT ;
			w->routine_1 = 0 ;
			w->routine_2 = 5 ;
			w->routine_3 = 0 ;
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

/****************************************************************/
/*			The commands										*/
/****************************************************************/
void pl44_com_ck( PLAYER_WORK *w )
{
	if( sa_sourai_ck( w ) ) return ;
	if( sa_kick_ck( w ) ) return ;
	if( sa_youhou_ck( w ) ) return ;
	if( sa_dive_ck( w ) ) return ;
	if( zenpou_ck( w ) ) return ;
	if( tetsuzan_ck( w ) ) return ;
	if( zesshou_ck( w ) ) return ;
	if( nishou_ck( w ) ) return ;
	if( koboku_ck( w ) ) return ;
	if( chouhatsu_ck( w ) ) return ;
	if( pl44_ex_ck( w ) ) return ;
}

/* 236236p */
static int sa_sourai_ck( PLAYER_WORK *w )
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

/* 236236k, while no shot of his is out */
static int sa_kick_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[8] ;

	if( com_236236k2( w, cw ) == 1 && !w->shot_out_cnt && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 214214p, level 3 */
static int sa_youhou_ck( PLAYER_WORK *w )
{
	if( com_214214p( w, &w->com_w[6] ) == 1 && pl_gauge3_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 2 ;
		pl_sa3_start( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* 214214k, level 3, in the air too: the way it dives by the kick */
static int sa_dive_ck( PLAYER_WORK *w )
{
	if( com_214214k( w, &w->com_w[9] ) == 1 && !w->shot_out_cnt && pl_gauge3_ck( w ) == 1 && pl_jsa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 9 ;
		w->atck_flag = 1 ;
		w->atck_level = 2 ;
		pl_sa3_start( w ) ;
		w->dir = 0 ;
		if( w->rl_sw.chg & KEY_MK ) w->dir = 1 ;
		if( w->rl_sw.chg & KEY_HK ) w->dir = 2 ;
		return 1 ;
	}
	return 0 ;
}

/* 63214k */
static int zenpou_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( com_63214k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 623p */
static int tetsuzan_ck( PLAYER_WORK *w )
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

/* 236p */
static int zesshou_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( com_236p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 236k */
static int nishou_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( com_236k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 214p; with two punches at once, its other form */
static int koboku_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( com_214p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->timer0 = 1 ;
		if( !com_pp2( w ) ) w->timer0 = 0 ;
		pl_sp_start_p( w, cw ) ;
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

/* forward with the medium punch and kick */
int pl44_ex_ck( PLAYER_WORK *w )
{
	if( w->gc_attack_ok == 1 && com_6mpmk( w ) == 1 && pl_ex_ok_ck( w ) == 1 ){
		w->pl_sp_kind = 10 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 1 ;
		pl_ex_set( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* 1 when a move may be cancelled */
int pl44_cancel_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 7 :
	case 4 :
		w->atck_flag = 0 ;
		return 1 ;
	case 3 :
		w->timer0 = 0 ;
	case 1 :
	case 0 :
	case 2 :
		return 1 ;
		break ;
	case 5 :
		return pl_gauge_cancel_ck( w ) ;
		break ;
	case 6 :
		return pl_gauge3_cancel_ck( w ) ;
	case 9 :
		w->dir = 0 ;
	case 8 :
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves and super combos					*/
/****************************************************************/
void pl44_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl44_tetsuzan,
		pl44_zesshou,
		pl44_nishou,
		pl44_koboku,
		pl44_zenpou,
		pl44_sa_sourai,
		pl44_sa_youhou,
		pl44_chouhatsu,
		pl44_sa_kick,
		pl44_sa_dive,
		pl44_ex,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			The shoulder, 623p									*/
/*==============================================================*/
static void pl44_tetsuzan( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl44_tetsuzan0,
		pl44_tetsuzan1,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl44_tetsuzan0( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	w->routine_3 ++ ;
	w->rate_gx = 0 ;
	em->juggle_timer = 0 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 15 ) ;
}

/* in by the frames' marks, the second by the strength */
static void pl44_tetsuzan1( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[] = { 0, 0x100000, 0x2b0000, 0xc0000, 0xb0000, 0x180000, 0, 0 } ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		if( w->cg_prm == 2 ){
			switch( w->atck_level ){
			case 0 :
				w->rate_x = 0x100000 ;
				break ;
			case 1 :
				w->rate_x = 0x2b0000 ;
				break ;
			case 2 :
				w->rate_x = 0x240000 ;
				break ;
			}
		}
		else w->rate_x = spd_tbl[w->cg_prm] ;
		w->cg_prm = 0 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
		pl_move_x( w ) ;
	}
}

/*==============================================================*/
/*			The palm, 236p										*/
/*==============================================================*/
static void pl44_zesshou( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl44_zesshou0,
		pl44_zesshou1,
		pl44_zesshou2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl44_zesshou0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_gx = 0 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 3 ) ;
}

/* a step in, then a hop as the frames' mark ends */
static void pl44_zesshou1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		if( w->cg_prm == 1 ) w->rate_x = 0x60000 ;
		else w->rate_x = 0x1a0000 ;
		w->cg_prm = 0 ;
		pl_move_x_dir( w ) ;
	}
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_gx = 0 ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0x50000 ;
			w->rate_y = 0x20000 ;
			w->rate_gy = -0x3000 ;
			break ;
		case 1 :
			w->rate_x = 0x70000 ;
			w->rate_y = 0x20000 ;
			w->rate_gy = -0x2800 ;
			break ;
		case 2 :
			w->rate_x = 0x90000 ;
			w->rate_y = 0x20000 ;
			w->rate_gy = -0x2400 ;
			break ;
		}
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
	}
}

static void pl44_zesshou2( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->atck_flag = 0 ;
		pl_land_ef_set( w, 0, 0 ) ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
	else if( !w->cg_type ) pl_char_move( w ) ;
}

/*==============================================================*/
/*			The two kicks up, 236k								*/
/*==============================================================*/
static void pl44_nishou( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl44_nishou0,
		pl44_nishou1,
		pl44_nishou2,
		pl44_nishou3,
		pl44_nishou4,
		pl44_nishou5,
		pl44_nishou6,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

/* the light one is a single kick, from its fourth step */
static void pl44_nishou0( PLAYER_WORK *w )
{
	switch( w->atck_level ){
	case 0 :
		w->routine_3 = 4 ;
		break ;
	case 1 :
		w->routine_3 ++ ;
		break ;
	case 2 :
		w->routine_3 ++ ;
		break ;
	}
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 6 ) ;
}

static void pl44_nishou1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = 0x200000 ;
		w->rate_gx = 0 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
		pl_move_x( w ) ;
		w->rate_gy = -0x6000 ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = 0 ;
			w->rate_y = 0x50000 ;
			break ;
		case 1 :
			w->rate_x = 0x10000 ;
			w->rate_y = 0x70000 ;
			break ;
		case 2 :
			w->rate_x = 0x20000 ;
			w->rate_y = 0x90000 ;
			break ;
		}
		if( !w->rl_flag ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

static void pl44_nishou2( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 9 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl44_nishou3( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 = 7 ;
		w->jump_flag = 0 ;
		w->scroll_stop = 0 ;
		pl_floor_set( w ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 12 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl44_nishou4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->rate_x = 0x200000 ;
		w->rate_gx = 0 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
		pl_move_x( w ) ;
		w->jump_flag = 1 ;
		w->rate_x = 0 ;
		w->rate_y = 0x50000 ;
		w->rate_gy = -0x8000 ;
	}
}

static void pl44_nishou5( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 9 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl44_nishou6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_crouch_set( w ) ;
}

/*==============================================================*/
/*			The stamping palm, 214p								*/
/*==============================================================*/
static void pl44_koboku( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl44_koboku0,
		pl44_koboku1,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl44_koboku0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	shl44_ef_set( w, 2, 0 ) ;
	shl44_shot_set( w, 2 ) ;
	if( !w->timer0 ){
		pl_atck_gauge_add( w, 4 ) ;
		pl_char_set( w, 2, w->atck_level + 18 ) ;
	}
	else pl_char_set( w, 2, 21 ) ;
}

static void pl44_koboku1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag == 1 ){
		w->cg_end_flag = 0 ;
		quake_set( 0 ) ;
	}
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

/*==============================================================*/
/*			The throw, 63214k									*/
/*==============================================================*/
static void pl44_zenpou( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl44_zenpou0,
		pl44_zenpou1,
		pl44_zenpou2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl44_zenpou0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 29 ) ;
}

/* the grab as the frames' mark comes; a miss goes to its own end */
static void pl44_zenpou1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->atck_flag = 0 ;
		w->cg_type = 0 ;
		if( pl_catch_ck( w, 47 ) == 1 ){
			w->routine_3 ++ ;
			pl_atck_gauge_add( w, 4 ) ;
			pl_catch_em_set( w ) ;
			pl_catch_voice_set( w ) ;
			pl_sound_set( w, 8 ) ;
			pl_catch_pos_set( w ) ;
		}
		else {
			w->routine_3 = 3 ;
			pl_char_set( w, 2, 30 ) ;
		}
	}
}

static void pl44_zenpou2( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->cg_type ){
		w->routine_3 ++ ;
		w->dm_rl_keep = 1 ;
		pl_catch_set( w, 47 ) ;
		combo_add( w, em ) ;
		w->rl_flag = w->rl_flag ^ 1 ;
		pl_char_move( w ) ;
	}
	else {
		pl_char_move( w ) ;
		pl_catch_pos_set( w ) ;
	}
}

/*==============================================================*/
/*			The rush, 236236p									*/
/*==============================================================*/
static void pl44_sa_sourai( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl44_sa_sourai0,
		pl44_sa_sourai1,
		pl44_sa_sourai2,
		pl44_sa_sourai3,
		pl44_sa_sourai4,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl44_sa_sourai0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 22 ) ;
}

static void pl44_sa_sourai1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -20, 68 ) ;
	}
	pl_char_move( w ) ;
}

static void pl44_sa_sourai2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
		w->rate_x = 0x140000 ;
		w->rate_gx = 0 ;
	}
}

/* the blows, stepping by the frames' marks, then up */
static void pl44_sa_sourai3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		pl_nml_set( w ) ;
		return ;
	}
	if( w->cg_prm == 1 ){
		w->cg_prm = 0 ;
		pl_move_x_dir( w ) ;
	}
	else if( w->cg_prm == 2 ){
		w->cg_prm = 0 ;
		w->rate_x = -0x290000 ;
		w->rate_gx = 0 ;
		pl_move_x_dir( w ) ;
	}
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = 0x60000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x60000 ;
		w->rate_gy = -0x4000 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
	}
}

static void pl44_sa_sourai4( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_char_set( w, 2, w->atck_level + 25 ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
	else {
		if( w->cg_end_flag < 0 ){
			w->rate_x = 0x40000 ;
			w->rate_gx = 0 ;
			if( !w->rl_flag ) w->rate_x = -w->rate_x ;
		}
		pl_char_move( w ) ;
	}
}

/*==============================================================*/
/*			The level 3 palms, 214214p							*/
/*==============================================================*/
static void pl44_sa_youhou( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl44_sa_youhou0,
		pl44_sa_youhou1,
		pl44_sa_youhou2,
		pl44_sa_youhou3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl44_sa_youhou0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_level = 2 ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 28 ) ;
}

static void pl44_sa_youhou1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -16, 72 ) ;
	}
	pl_char_move( w ) ;
}

static void pl44_sa_youhou2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
		w->rate_x = 0x140000 ;
		w->rate_gx = 0 ;
	}
}

static void pl44_sa_youhou3( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		em->tobi_cnt = 0 ;
		pl_nml_set( w ) ;
	}
	else if( w->cg_type ){
		w->cg_type = 0 ;
		pl_move_x_dir( w ) ;
	}
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl44_chouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl44_chouhatsu0,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl44_chouhatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
	pl_chouhatsu_set( w ) ;
	if( ( random() & 1 ) == 0 ) pl_sound_set( w, 16 ) ;
	else pl_sound_set( w, 17 ) ;
	pl_char_set( w, 2, 0 ) ;
}

/*==============================================================*/
/*			The kick super, 236236k: his shot does the work		*/
/*==============================================================*/
static void pl44_sa_kick( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl44_sa_kick0,
		pl44_sa_kick1,
		pl44_sa_kick2,
		pl44_sa_kick3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl44_sa_kick0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 31 ) ;
}

static void pl44_sa_kick1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 32, 96 ) ;
		pl_sound_set( w, 32 ) ;
	}
	pl_char_move( w ) ;
}

static void pl44_sa_kick2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
		shl44_shot_set( w, 0 ) ;
	}
}

/* till the shot is gone */
static void pl44_sa_kick3( PLAYER_WORK *w )
{
	if( !w->shot_w ) w->routine_3 ++ ;
}

/*==============================================================*/
/*			The level 3 dive, 214214k: a throw if it hits		*/
/*==============================================================*/
static void pl44_sa_dive( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl44_sa_dive0,
		pl44_sa_dive1,
		pl44_sa_dive2,
		pl44_sa_dive3,
		pl44_sa_dive4,
		pl44_sa_dive5,
		pl44_sa_dive6,
		pl44_sa_dive7,
		pl44_sa_dive8,
		pl44_sa_dive9,
		pl44_sa_dive10,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl44_sa_dive0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_level = 2 ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 32 ) ;
}

static void pl44_sa_dive1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -20, 44 ) ;
	}
	pl_char_move( w ) ;
}

static void pl44_sa_dive2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
		w->rate_gx = 0 ;
		w->rate_y = 0 ;
		w->rate_gy = -0x8000 ;
		w->rate_x = 0x40000 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
		pl_sound_set( w, 11 ) ;
	}
}

/* down till it hits, bounces off or lands */
static void pl44_sa_dive3( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( w->att_hit_ok < 0 ){
		w->routine_3 ++ ;
		w->rate_x = -0x30000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x60000 ;
		w->rate_gy = -0x6000 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
		pl_char_set( w, 2, 33 ) ;
		return ;
	}
	if( w->att_hit_ok == 1 ){
		w->routine_3 = 6 ;
		pl_catch_em_set( w ) ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		em->jump_flag = 0 ;
		em->down_flag = 0 ;
		em->stand_flag = 0 ;
		shl44_shot_set( w, 1 ) ;
		shl44_ef_set( w, 5, 0 ) ;
		pl_sound_set( w, 31 ) ;
		pl_char_set( w, 2, 35 ) ;
		pl_catch_move( w ) ;
		return ;
	}
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		w->routine_3 = 5 ;
		pl_char_set( w, 2, 34 ) ;
	}
}

static void pl44_sa_dive4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_char_set( w, 2, 34 ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
}

static void pl44_sa_dive5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

/* the throw: once his shot is down */
static void pl44_sa_dive6( PLAYER_WORK *w )
{
	if( w->shot_w->xyz.y.w.h == w->ground_y ) w->routine_3 ++ ;
}

static void pl44_sa_dive7( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag == 1 ){
		w->cg_end_flag = 0 ;
		pl_catch_set( w, 75 ) ;
	}
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		w->rate_x = -0x30000 ;
		w->rate_gx = 0 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
	}
}

static void pl44_sa_dive8( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ) pl_move_x( w ) ;
	else w->routine_3 ++ ;
}

static void pl44_sa_dive9( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = 0x80000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x80000 ;
		w->rate_gy = -0x6000 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
	}
}

static void pl44_sa_dive10( PLAYER_WORK *w )
{
	if( w->cg_type ) pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
}

/*==============================================================*/
/*			The EX move, forward with the medium punch and kick	*/
/*==============================================================*/
static void pl44_ex( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl44_ex0,
		pl44_ex1,
		pl44_ex2,
		pl44_ex3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl44_ex0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 36 ) ;
}

static void pl44_ex1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = 0x200000 ;
		w->rate_gx = 0 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
		pl_move_x( w ) ;
		w->rate_gy = -0x6000 ;
		w->rate_x = 0x10000 ;
		w->rate_y = 0x70000 ;
		if( !w->rl_flag ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

static void pl44_ex2( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 37 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl44_ex3( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 38 ) ;
	}
	else pl_char_move( w ) ;
}

/****************************************************************/
/*			The throws											*/
/****************************************************************/
void pl44_catch( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl44_catch0,
		pl44_catch1,
		pl44_catch2,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl44_catch0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( !w->catch_pk ) pl_char_set( w, 2, 2 ) ;
	else {
		w->rl_flag ^= 1 ;
		pl_char_set( w, 2, 1 ) ;
	}
}

static void pl44_catch1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->cg_type ){
		w->routine_3 ++ ;
		if( !w->catch_pk ){
			pl_catch_set( w, 49 ) ;
			em->muteki_keep_flag = 0 ;
		}
		else pl_catch_set( w, 48 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl44_catch2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else pl_char_move( w ) ;
}

/* places, x and y; nothing reads them */
static const Sint16 unused_pos_tbl[28][2] = {
	{ -16, 91 }, { -6, 75 }, { -17, 111 }, { -11, 92 }, { -46, 97 }, { -61, 89 }, { -13, 77 },
	{ -24, 67 }, { -10, 57 }, { -46, 59 }, { -62, 51 }, { -3, 88 }, { -52, 83 }, { -50, 116 },
	{ -8, 112 }, { -6, 75 }, { -9, 133 }, { 23, 94 }, { -7, 82 }, { -38, 80 }, { 9, 57 },
	{ -16, 6 }, { 22, 54 }, { -6, 42 }, { -39, 40 }, { 8, 91 }, { 6, 86 }, { -30, 111 },
} ;
