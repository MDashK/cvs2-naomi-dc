/* Athena (character 38): her win poses, entrance, normal attacks, special moves and super combos, each a run
   of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl38_def.h"

static void pl38_t3_0( PLAYER_WORK *w ) ;
static void pl38_t3_1( PLAYER_WORK *w ) ;
static void pl38_t3_2( PLAYER_WORK *w ) ;
static void pl38_t3_3( PLAYER_WORK *w ) ;
static void pl38_appear_0( PLAYER_WORK *w ) ;
static void pl38_appear_1( PLAYER_WORK *w ) ;
static void pl38_appear_2( PLAYER_WORK *w ) ;
static void pl38_atck_p0( PLAYER_WORK *w ) ;
static void pl38_atck_p1( PLAYER_WORK *w ) ;
static void pl38_atck_p2( PLAYER_WORK *w ) ;
static void pl38_atck_k0( PLAYER_WORK *w ) ;
static void pl38_atck_k1( PLAYER_WORK *w ) ;
static void pl38_atck_k2( PLAYER_WORK *w ) ;
static void pl38_atck_cp0( PLAYER_WORK *w ) ;
static void pl38_atck_cp1( PLAYER_WORK *w ) ;
static void pl38_atck_ck0( PLAYER_WORK *w ) ;
static void pl38_atck_ck1( PLAYER_WORK *w ) ;
static void pl38_atck_j0( PLAYER_WORK *w ) ;
static void pl38_atck_j1( PLAYER_WORK *w ) ;
static int sa_bit_ck( PLAYER_WORK *w ) ;
static int sa_arrow_ck( PLAYER_WORK *w ) ;
static int bit_shoot_ck( PLAYER_WORK *w ) ;
static int sword_ck( PLAYER_WORK *w ) ;
static int teleport_ck( PLAYER_WORK *w ) ;
static int reflector_ck( PLAYER_WORK *w ) ;
static int ball_ck( PLAYER_WORK *w ) ;
static int throw_ck( PLAYER_WORK *w ) ;
static int arrow_ck( PLAYER_WORK *w ) ;
static int chouhatsu_ck( PLAYER_WORK *w ) ;
int pl38_ex_ck( PLAYER_WORK *w ) ;
static void pl38_ball( PLAYER_WORK *w ) ;
static void pl38_sword( PLAYER_WORK *w ) ;
static void pl38_reflector( PLAYER_WORK *w ) ;
static void pl38_arrow( PLAYER_WORK *w ) ;
static void pl38_throw( PLAYER_WORK *w ) ;
static void pl38_teleport( PLAYER_WORK *w ) ;
static void pl38_sa_bit( PLAYER_WORK *w ) ;
static void pl38_bit_shoot( PLAYER_WORK *w ) ;
static void pl38_sa_arrow( PLAYER_WORK *w ) ;
static void pl38_chouhatsu( PLAYER_WORK *w ) ;
static void pl38_ex( PLAYER_WORK *w ) ;
static void pl38_ball0( PLAYER_WORK *w ) ;
static void pl38_ball1( PLAYER_WORK *w ) ;
static void pl38_sword0( PLAYER_WORK *w ) ;
static void pl38_sword1( PLAYER_WORK *w ) ;
static void pl38_sword2( PLAYER_WORK *w ) ;
static void pl38_sword3( PLAYER_WORK *w ) ;
static void pl38_sword4( PLAYER_WORK *w ) ;
static void pl38_reflector0( PLAYER_WORK *w ) ;
static void pl38_reflector1( PLAYER_WORK *w ) ;
static void pl38_reflector2( PLAYER_WORK *w ) ;
static void pl38_reflector3( PLAYER_WORK *w ) ;
static void pl38_reflector4( PLAYER_WORK *w ) ;
static void pl38_arrow0( PLAYER_WORK *w ) ;
static void pl38_arrow1( PLAYER_WORK *w ) ;
static void pl38_arrow2( PLAYER_WORK *w ) ;
static void pl38_arrow3( PLAYER_WORK *w ) ;
static void pl38_throw0( PLAYER_WORK *w ) ;
static void pl38_throw1( PLAYER_WORK *w ) ;
static void pl38_throw2( PLAYER_WORK *w ) ;
static void pl38_throw3( PLAYER_WORK *w ) ;
static void pl38_teleport0( PLAYER_WORK *w ) ;
static void pl38_teleport1( PLAYER_WORK *w ) ;
static void pl38_teleport2( PLAYER_WORK *w ) ;
static void pl38_sa_bit0( PLAYER_WORK *w ) ;
static void pl38_sa_bit1( PLAYER_WORK *w ) ;
static void pl38_sa_bit2( PLAYER_WORK *w ) ;
static void pl38_sa_bit3( PLAYER_WORK *w ) ;
static void pl38_sa_bit4( PLAYER_WORK *w ) ;
static void pl38_sa_bit5( PLAYER_WORK *w ) ;
static void pl38_bit_shoot0( PLAYER_WORK *w ) ;
static void pl38_bit_shoot1( PLAYER_WORK *w ) ;
static void pl38_bit_shoot2( PLAYER_WORK *w ) ;
static void pl38_bit_shoot3( PLAYER_WORK *w ) ;
static void pl38_bit_shoot4( PLAYER_WORK *w ) ;
static void pl38_bit_shoot5( PLAYER_WORK *w ) ;
static void pl38_sa_arrow0( PLAYER_WORK *w ) ;
static void pl38_sa_arrow1( PLAYER_WORK *w ) ;
static void pl38_sa_arrow2( PLAYER_WORK *w ) ;
static void pl38_sa_arrow3( PLAYER_WORK *w ) ;
static void pl38_sa_arrow4( PLAYER_WORK *w ) ;
static void pl38_sa_arrow5( PLAYER_WORK *w ) ;
static void pl38_chouhatsu0( PLAYER_WORK *w ) ;
static void pl38_ex0( PLAYER_WORK *w ) ;
static void pl38_ex1( PLAYER_WORK *w ) ;
static void pl38_ex2( PLAYER_WORK *w ) ;
static void pl38_ex3( PLAYER_WORK *w ) ;
static void pl38_ex4( PLAYER_WORK *w ) ;
static void pl38_catch_f0( PLAYER_WORK *w ) ;
static void pl38_catch_f1( PLAYER_WORK *w ) ;
static void pl38_catch_f2( PLAYER_WORK *w ) ;
static void pl38_catch_j0( PLAYER_WORK *w ) ;
static void pl38_catch_j1( PLAYER_WORK *w ) ;
static void pl38_catch_j2( PLAYER_WORK *w ) ;
static void pl38_catch_j3( PLAYER_WORK *w ) ;

/****************************************************************/
/*			Her effects											*/
/****************************************************************/
void pl38_ef_set( PLAYER_WORK *w )
{
	PL38_LOCAL *lw = PL38_LW( w ) ;

	lw->ball1_w = 0 ;
	lw->ball2_w = 0 ;
	shl38_ef_init( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl38_t3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl38_t3_0,
		pl38_t3_1,
		pl38_t3_2,
		pl38_t3_3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl38_t3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl38_t3_1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose by the win */
static void pl38_t3_2( PLAYER_WORK *w )
{
	static Uint8 pose_tbl[] = { 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3 } ;

	w->routine_3 ++ ;
	pl_char_set( w, 0, pose_tbl[w->win_no] + 44 ) ;
}

static void pl38_t3_3( PLAYER_WORK *w )
{
	pl_act_end( w ) ;
}

/****************************************************************/
/*			The entrance, her own against Sakura				*/
/****************************************************************/
void pl38_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl38_appear_0,
		pl38_appear_1,
		pl38_appear_2,
	} ;
	PLAYER_WORK *em = w->em_w ;

	tbl[w->routine_3]( w ) ;
}

static void pl38_appear_0( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->pl_index == Sys->winner && em->pl_type != PL_SAKURA ){
		pl_nml_set( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	if( em->pl_type == PL_SAKURA ) pl_char_set( w, 0, 80 ) ;
	else pl_char_set( w, 0, 36 ) ;
}

static void pl38_appear_1( PLAYER_WORK *w )
{
	if( !Sys->move_stop ){
		w->routine_3 ++ ;
		pl_char_move( w ) ;
	}
}

static void pl38_appear_2( PLAYER_WORK *w )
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
	if( w->cg_prm == 1 ){
		w->cg_prm = 0 ;
		shl38_ef_set( w, 10, 60 ) ;
	}
	if( w->cg_prm == 2 ){
		w->cg_prm = 0 ;
		shl38_ef_set( w, 10, 61 ) ;
	}
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl38_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl38_atck_p0,
		pl38_atck_p1,
		pl38_atck_p2,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl38_atck_k0,
		pl38_atck_k1,
		pl38_atck_k2,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl38_atck_cp0,
		pl38_atck_cp1,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl38_atck_ck0,
		pl38_atck_ck1,
	} ;
	static void ( *j_tbl[] )( PLAYER_WORK *w ) = {
		pl38_atck_j0,
		pl38_atck_j1,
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

/* the punches, near and far; the near medium one goes on to a kick */
static void pl38_atck_p0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_dist < 32 ) no = 0 ;
		else no = 1 ;
		break ;
	case 1 :
		if( w->em_dist < 44 ){
			w->routine_3 = 2 ;
			no = 2 ;
		}
		else no = 3 ;
		break ;
	case 2 :
		if( w->em_dist < 54 ) no = 4 ;
		else no = 5 ;
		break ;
	}
	pl_atck_set( w, no ) ;
}

static void pl38_atck_p1( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
}

/* the near medium punch: forward and a kick once it hits */
static void pl38_atck_p2( PLAYER_WORK *w )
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
		if( sw & KEY_MK && w->cg_prm && ( w->pl_sw.now & KEY_LEVER ) == KEY_FORWARD ){
			w->routine_3 = 2 ;
			w->att_hit_ok = 0 ;
			w->atck_pk = 1 ;
			pl_char_set( w, 3, 30 ) ;
		}
	}
}

/* the kicks, near and far; forward and the medium one is her slide */
static void pl38_atck_k0( PLAYER_WORK *w )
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
			no = 30 ;
		}
		else if( w->em_dist < 48 ) no = 8 ;
		else no = 9 ;
		break ;
	case 2 :
		if( w->em_dist < 52 ) no = 10 ;
		else no = 11 ;
		break ;
	}
	pl_atck_set( w, no ) ;
}

static void pl38_atck_k1( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
}

/* the slide, by the frame's speed */
static void pl38_atck_k2( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[] = { 0, 0x180000, 0x80000 } ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		w->rate_x = spd_tbl[w->cg_prm] ;
		w->cg_prm = 0 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
		pl_move_x( w ) ;
	}
}

/* the crouching punches */
static void pl38_atck_cp0( PLAYER_WORK *w )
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

static void pl38_atck_cp1( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
}

/* the crouching kicks */
static void pl38_atck_ck0( PLAYER_WORK *w )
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

static void pl38_atck_ck1( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
}

/* the medium kick down from a jump: back up off the one it hits */
static void pl38_atck_j0( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( w->att_hit_ok ){
		w->att_hit_ok = 0 ;
		w->routine_3 = 1 ;
		w->timer0 = 8 ;
		w->dir = -1 ;
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
		w->rate_y = 0x80000 ;
		pl_char_set( w, 3, 32 ) ;
	}
	else if( pl_land_ck( w ) == 1 ){
		pl_land_set( w ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
}

static void pl38_atck_j1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( --w->timer0 == 0 ){
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = 0 ;
		w->routine_2 = 3 ;
		w->routine_3 = 1 ;
	}
}

/****************************************************************/
/*			The attacks in the air								*/
/****************************************************************/
void pl38_jatck( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	if( w->atck_pk && w->dir > 0 && w->atck_level == 1 && ( w->atck_sw & KEY_DOWN ) == KEY_DOWN && w->ground_y + 32 < w->xyz.y.w.h ){
		w->atck_type = 2 ;
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = 0 ;
		w->routine_2 = 5 ;
		w->routine_3 = 0 ;
		pl_atck_set( w, 31 ) ;
		return ;
	}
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
void pl38_com_ck( PLAYER_WORK *w )
{
	if( sa_bit_ck( w ) ) return ;
	if( sa_arrow_ck( w ) ) return ;
	if( bit_shoot_ck( w ) ) return ;
	if( sword_ck( w ) ) return ;
	if( teleport_ck( w ) ) return ;
	if( reflector_ck( w ) ) return ;
	if( ball_ck( w ) ) return ;
	if( throw_ck( w ) ) return ;
	if( arrow_ck( w ) ) return ;
	if( chouhatsu_ck( w ) ) return ;
	if( pl38_ex_ck( w ) ) return ;
}

/* the super combo of balls, on the ground or in the air */
static int sa_bit_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( com_6321463214p( w, cw ) == 1 && pl_gauge_ck( w ) == 1 ){
		if( w->jump_flag == 0 ){
			if( pl_sa_ok_ck( w ) == 1 ){
				pl_sa_set( w ) ;
				w->pl_sp_kind = 6 ;
				w->rl_flag = w->rl_waza ;
			}
			else return 0 ;
		}
		else {
			if( pl_jsa_ok_ck( w ) != 1 ) return 0 ;
			else {
				pl_sa_set( w ) ;
				w->pl_sp_kind = 6 ;
			}
		}
		w->atck_flag = 1 ;
		pl_sa_start_p( w, cw ) ;
		com_clear( &w->com_w[7] ) ;
		return 1 ;
	}
	return 0 ;
}

/* the super combo of arrows, in the air */
static int sa_arrow_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[8] ;

	if( com_236236k2( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_jsa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->atck_flag = 1 ;
		pl_sa_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the balls shot off, while they circle her: by the punch, which way */
static int bit_shoot_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;

	if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 8 && w->timer == 1 && w->pl_sp_kind == 6
	 && w->routine_3 == 3 && com_214p( w, cw ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->rl_flag = w->rl_waza ;
		if( w->pl_sw.chg & KEY_HP ) w->timer1 = 2 ;
		else if( w->pl_sw.chg & KEY_MP ) w->timer1 = 1 ;
		else w->timer1 = 0 ;
		return 1 ;
	}
	return 0 ;
}

/* the Psycho Sword, on the ground or in the air */
static int sword_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( com_623p( w, cw ) == 1 ){
		if( w->jump_flag == 0 ){
			if( pl_sp_ok_ck( w ) == 1 ){
				pl_sp_set( w ) ;
				w->pl_sp_kind = 1 ;
				w->rl_flag = w->rl_waza ;
			}
			else return 0 ;
		}
		else if( pl_jsp_ok_ck( w ) == 1 ){
			pl_sp_set( w ) ;
			w->pl_sp_kind = 1 ;
		}
		else return 0 ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int teleport_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( com_236k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int reflector_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( com_63214k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Psycho Ball */
static int ball_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( com_214p( w, cw ) == 1 && !w->shot_out_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int throw_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( com_41236p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Phoenix Arrow, in the air */
static int arrow_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( com_214k( w, cw ) == 1 && pl_jsp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 3 ;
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
		w->pl_sp_kind = 9 ;
		w->atck_flag = 0 ;
		w->rl_flag = w->rl_waza ;
		return 1 ;
	}
	return 0 ;
}

int pl38_ex_ck( PLAYER_WORK *w )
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

/****************************************************************/
/*			Whether the special move can be cancelled			*/
/****************************************************************/
int pl38_cancel_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 9 :
	case 5 :
		w->atck_flag = 0 ;
		return 1 ;
	case 2 :
		return 1 ;
	case 1 :
		return 1 ;
	case 4 :
		return 1 ;
	case 3 :
		if( w->jump_flag ) return 1 ;
		break ;
	case 0 :
		if( !w->shot_out_cnt ) return 1 ;
		break ;
	default :
		break ;
	case 6 :
		return pl_gauge_cancel_ck( w ) ;
	case 8 :
		if( w->jump_flag ) return pl_gauge_cancel_ck( w ) ;
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl38_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl38_ball,
		pl38_sword,
		pl38_reflector,
		pl38_arrow,
		pl38_throw,
		pl38_teleport,
		pl38_sa_bit,
		pl38_bit_shoot,
		pl38_sa_arrow,
		pl38_chouhatsu,
		pl38_ex,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Psycho Ball											*/
/*==============================================================*/
static void pl38_ball( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl38_ball0,
		pl38_ball1,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl38_ball0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 6 ) ;
}

static void pl38_ball1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		shl38_shot_set( w, 0 ) ;
		shl38_ef_set( w, 11, 0 ) ;
	}
}

/*==============================================================*/
/*			Psycho Sword										*/
/*==============================================================*/
static void pl38_sword( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl38_sword0,
		pl38_sword1,
		pl38_sword2,
		pl38_sword3,
		pl38_sword4,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

/* a step forward on the ground for the medium and heavy ones */
static void pl38_sword0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	if( w->jump_flag == 0 ){
		pl_char_set( w, 2, w->atck_level + 9 ) ;
		if( w->cg_prm ){
			w->cg_prm = 0 ;
			if( w->atck_level == 1 ){
				if( w->rl_flag ) w->xyz.x.w.h += 4 ;
				else w->xyz.x.w.h -= 4 ;
			}
			else {
				if( w->rl_flag ) w->xyz.x.w.h += 6 ;
				else w->xyz.x.w.h -= 6 ;
			}
		}
	}
	else pl_char_set( w, 2, w->atck_level + 66 ) ;
}

/* up, hitting as many times as the button's strength */
static void pl38_sword1( PLAYER_WORK *w )
{
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		switch( w->atck_level ){
		case 0 :
			w->rate_x = -0x40000 ;
			w->rate_y = 0x50000 ;
			w->timer0 = 2 ;
			break ;
		case 1 :
			w->rate_x = -0x40000 ;
			w->rate_y = 0x60000 ;
			w->timer0 = 5 ;
			break ;
		case 2 :
			w->rate_x = -0x40000 ;
			w->rate_y = 0x70000 ;
			w->timer0 = 7 ;
			break ;
		}
		w->rate_gx = 0x8000 ;
		w->rate_gy = -0x6000 ;
		if( w->rl_flag != 0 ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		if( !w->jump_flag ){
			w->jump_flag = 1 ;
			pl_jump_se_set( w ) ;
		}
	}
	pl_char_move( w ) ;
	if( w->cg_prm && !w->jump_flag ){
		w->cg_prm = 0 ;
		if( w->atck_level == 1 ){
			if( w->rl_flag ) w->xyz.x.w.h += 4 ;
			else w->xyz.x.w.h -= 4 ;
		}
		else {
			if( w->rl_flag ) w->xyz.x.w.h += 6 ;
			else w->xyz.x.w.h -= 6 ;
		}
	}
}

static void pl38_sword2( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( w->rate_x == 0 ) w->routine_3 ++ ;
	if( w->att_hit_ok ){
		w->att_hit_ok = 0 ;
		w->shot_hit_ok = 1 ;
		if( --w->timer0 == 0 ) w->hit_end_flag = 1 ;
	}
	pl_char_move( w ) ;
}

static void pl38_sword3( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	pl_char_move( w ) ;
	if( w->att_hit_ok ){
		w->att_hit_ok = 0 ;
		w->shot_hit_ok = 1 ;
		if( --w->timer0 == 0 ) w->hit_end_flag = 1 ;
	}
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		shl38_ef_set( w, 7, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 12 ) ;
	}
}

static void pl38_sword4( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->atck_flag = 0 ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 15 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Psycho Reflector									*/
/*==============================================================*/
static void pl38_reflector( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl38_reflector0,
		pl38_reflector1,
		pl38_reflector2,
		pl38_reflector3,
		pl38_reflector4,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl38_reflector0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 18 ) ;
}

/* the medium and heavy ones hop forward first */
static void pl38_reflector1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		shl38_ef_set( w, 1, 0 ) ;
	}
	if( w->atck_level == 0 ) w->routine_3 = 3 ;
	else if( w->cg_prm == 3 ){
		w->routine_3 ++ ;
		w->rate_y = 0x40000 ;
		w->rate_gy = -0x8000 ;
		w->rate_gx = 0 ;
		w->jump_flag = 1 ;
		if( w->atck_level == 1 ) w->rate_x = 0x18000 ;
		else w->rate_x = 0x30000 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
	}
}

static void pl38_reflector2( PLAYER_WORK *w )
{
	if( w->cg_prm != 4 ) pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_floor_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_move( w ) ;
	}
}

static void pl38_reflector3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		shl38_ef_set( w, 0, 0 ) ;
		shl38_ef_set( w, 2, 0 ) ;
		shl38_shot_set( w, 1 ) ;
	}
}

/* held while the reflector is out */
static void pl38_reflector4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->ef_w == 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 63 ) ;
	}
}

/*==============================================================*/
/*			Phoenix Arrow										*/
/*==============================================================*/
static void pl38_arrow( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl38_arrow0,
		pl38_arrow1,
		pl38_arrow2,
		pl38_arrow3,
	} ;

	tbl[w->routine_3]( w ) ;
}

/* down at a slant, hitting as many times as the button's strength */
static void pl38_arrow0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = -0x30000 ;
		w->rate_y = -0x50000 ;
#ifdef CVS2_REV2
		w->timer0 = 2 ;
#else
		w->timer0 = 3 ;
#endif
		break ;
	case 1 :
		w->rate_x = -0x50000 ;
		w->rate_y = -0x50000 ;
#ifdef CVS2_REV2
		w->timer0 = 3 ;
#else
		w->timer0 = 4 ;
#endif
		break ;
	case 2 :
		w->rate_x = -0x70000 ;
		w->rate_y = -0x50000 ;
#ifdef CVS2_REV2
		w->timer0 = 3 ;
#else
		w->timer0 = 4 ;
#endif
		break ;
	}
	w->rate_gx = 0 ;
	w->rate_gy = 0 ;
	if( w->rl_flag != 0 ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
	shl38_ef_set( w, 6, 0 ) ;
	shl38_ef_set( w, 6, 1 ) ;
	pl_char_set( w, 2, w->atck_level + 21 ) ;
}

static void pl38_arrow1( PLAYER_WORK *w )
{
	if( w->cg_type == 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl38_arrow2( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		w->rate_x = 0x10000 ;
		w->rate_gx = -0x1000 ;
		pl_floor_set( w ) ;
		w->hit_end_flag = 0 ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 24 ) ;
		if( w->atck_level == 2 ) w->rl_flag = w->rl_waza ;
	}
#ifdef CVS2_REV2
	else {
		if( w->att_hit_ok ){
			if( !w->timer0 ) w->hit_end_flag = 1 ;
			else {
				w->timer0 -- ;
				w->att_hit_ok = 0 ;
			}
		}
		pl_char_move( w ) ;
	}
#else
	if( w->att_hit_ok ){
		w->att_hit_ok = 0 ;
		if( --w->timer0 == 0 ) w->hit_end_flag = 1 ;
	}
	pl_char_move( w ) ;
#endif
}

static void pl38_arrow3( PLAYER_WORK *w )
{
	if( w->cg_type ) pl_move_x_dir( w ) ;
	if( w->cg_end_flag < 0 ) pl_crouch_set( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The throw by command								*/
/*==============================================================*/
static void pl38_throw( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl38_throw0,
		pl38_throw1,
		pl38_throw2,
		pl38_throw3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl38_throw0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 58 ) ;
}

static void pl38_throw1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( w->cg_type && pl_catch_ck( w, 44 ) == 1 ){
		w->routine_3 ++ ;
		pl_atck_gauge_add( w, 4 ) ;
		shl38_ef_set( w, 8, 55 ) ;
		pl_char_set( w, 2, 59 ) ;
		pl_catch_em_set( w ) ;
		pl_sound54_set( em ) ;
		pl_se22_set( em ) ;
		pl_catch_move( w ) ;
		return ;
	}
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

static void pl38_throw2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pl_catch_set( w, 44 ) ;
	}
	pl_catch_move( w ) ;
}

static void pl38_throw3( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		em->tobi_cnt = 0 ;
		pl_nml_set( w ) ;
	}
}

/*==============================================================*/
/*			Psychic Teleport									*/
/*==============================================================*/
static void pl38_teleport( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl38_teleport0,
		pl38_teleport1,
		pl38_teleport2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl38_teleport0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->orig_cancel_ng = 1 ;
	pl_char_set( w, 2, 55 ) ;
}

/* gone: as far as the button's strength */
static void pl38_teleport1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->rate_x = 0xa0000 ;
		w->rate_gx = 0 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
		w->roll_muteki_timer = 127 ;
		switch( w->atck_level ){
		case 0 :
			w->timer0 = 12 ;
			break ;
		case 1 :
			w->timer0 = 24 ;
			break ;
		case 2 :
			w->timer0 = 36 ;
			break ;
		}
		shl38_ef_set( w, 3, 0 ) ;
		w->atck_flag = 0 ;
		pl_char_set( w, 2, 56 ) ;
	}
	pl_char_move( w ) ;
}

/* back once the time is up, or at the screen's side past the opponent */
static void pl38_teleport2( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_move_x( w ) ;
	pl_char_move( w ) ;
	if( ( w->timer0 & 7 ) == 0 ) shl38_ef_set( w, 9, 56 ) ;
	if( w->kabe_flag ){
		if( w->kabe_flag == w->rl_flag + 1 ){
			w->routine_3 ++ ;
			w->push_prio_flag = 1 ;
			w->roll_muteki_timer = 0 ;
			if( w->rl_flag ) em->xyz.x.w.h -- ;
			else em->xyz.x.w.h ++ ;
			pl_char_set( w, 2, 57 ) ;
			return ;
		}
	}
	if( --w->timer0 ) return ;
	w->routine_3 ++ ;
	w->push_prio_flag = 1 ;
	w->roll_muteki_timer = 0 ;
	pl_char_set( w, 2, 57 ) ;
}

/*==============================================================*/
/*			The super combo of balls							*/
/*==============================================================*/
/* paused while either ball is held by a hit */
static void pl38_sa_bit( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl38_sa_bit0,
		pl38_sa_bit1,
		pl38_sa_bit2,
		pl38_sa_bit3,
		pl38_sa_bit4,
		pl38_sa_bit5,
		pl_sp_end,
	} ;
	PL38_LOCAL *lw = PL38_LW( w ) ;

	if( lw->ball1_w ){
		if( lw->ball1_w->hit_stop2 != 0 ) return ;
	}
	if( lw->ball2_w ){
		if( lw->ball2_w->hit_stop2 != 0 ) return ;
	}
	tbl[w->routine_3]( w ) ;
}

static void pl38_sa_bit0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer = 0 ;
	pl_sa_freeze_set( w ) ;
	if( w->jump_flag == 0 ){
		if( w->atck_level != 2 ) pl_char_set( w, 2, 27 ) ;
		else pl_char_set( w, 2, 31 ) ;
	}
	else {
#ifdef CVS2_REV2
		if( w->ground_y > w->xyz.y.w.h ){
			w->xyz.y.w.h = w->ground_y ;
			w->xyz.y.w.l = 0 ;
		}
#endif
		if( w->atck_level != 2 ) pl_char_set( w, 2, 35 ) ;
		else pl_char_set( w, 2, 40 ) ;
	}
}

static void pl38_sa_bit1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		if( !w->jump_flag ) pl_sa_ef_set( w, 0, 80 ) ;
		else pl_sa_ef_set( w, 4, 88 ) ;
	}
	pl_char_move( w ) ;
}

/* the two balls out, circling her for a time by the level */
static void pl38_sa_bit2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		w->timer0 = ( w->atck_level + 4 ) * 32 ;
		w->timer = 1 ;
		pl_sa_atck_set( w ) ;
		w->dir = 0 ;
		w->timer1 = 0 ;
		if( w->atck_level == 2 ) shl38_ef_set( w, 4, 0 ) ;
		shl38_shot_set( w, 2 ) ;
		shl38_shot_set( w, 3 ) ;
	}
}

/* until the time is up, or two punches end it early above level 1 */
static void pl38_sa_bit3( PLAYER_WORK *w )
{
	if( w->atck_level ){
		if( ( w->pl_sw.on & ( KEY_LP | KEY_MP ) ) == ( KEY_LP | KEY_MP ) || ( w->pl_sw.on & ( KEY_MP | KEY_HP ) ) == ( KEY_MP | KEY_HP ) || ( w->pl_sw.on & ( KEY_LP | KEY_HP ) ) == ( KEY_LP | KEY_HP ) ) w->timer0 = 1 ;
	}
	if( --w->timer0 == 0 ){
		if( w->jump_flag == 0 ){
			w->routine_3 = 6 ;
			if( w->atck_level != 2 ) pl_char_set( w, 2, 29 ) ;
			else pl_char_set( w, 2, 33 ) ;
		}
		else {
			w->routine_3 ++ ;
			if( w->atck_level != 2 ) pl_char_set( w, 2, 37 ) ;
			else pl_char_set( w, 2, 42 ) ;
		}
		pl_sound_set( w, 53 ) ;
		return ;
	}
	if( w->timer0 < 32 ) w->timer = 0 ;
	w->timer1 += 0x800 ;
	pl_char_move( w ) ;
}

static void pl38_sa_bit4( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		w->rate_y = 0 ;
		w->rate_gy = -0x6000 ;
	}
	pl_char_move( w ) ;
}

static void pl38_sa_bit5( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->atck_flag = 0 ;
		pl_land_ef_set( w, 0, 0 ) ;
		if( w->atck_level != 2 ) pl_char_set( w, 2, 39 ) ;
		else pl_char_set( w, 2, 44 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			The balls shot off									*/
/*==============================================================*/
static void pl38_bit_shoot( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl38_bit_shoot0,
		pl38_bit_shoot1,
		pl38_bit_shoot2,
		pl38_bit_shoot3,
		pl38_bit_shoot4,
		pl38_bit_shoot5,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl38_bit_shoot0( PLAYER_WORK *w )
{
	w->dir = 1 ;
	w->timer = 90 ;
	if( w->jump_flag == 0 ){
		w->routine_3 = 4 ;
		if( w->atck_level != 2 ) pl_char_set( w, 2, 28 ) ;
		else pl_char_set( w, 2, 32 ) ;
	}
	else {
		w->routine_3 ++ ;
		if( w->atck_level != 2 ) pl_char_set( w, 2, 36 ) ;
		else pl_char_set( w, 2, 41 ) ;
	}
}

/* in the air: the shot, then held while a button is */
static void pl38_bit_shoot1( PLAYER_WORK *w )
{
	int no ;

	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 119 ;
		shl38_shot_set( w, 4 ) ;
		w->timer0 = 50 ;
		w->sa_stop_flag = 1 ;
		pl_sa_flash_set( w, 4, 110 ) ;
	}
	if( w->sa_stop_flag == 1 ){
		if( --w->timer0 == 0 ) w->sa_stop_flag = 0 ;
		return ;
	}
	if( !w->cpu_flag ){
		if( ( w->cg_end_flag >= 0 || w->pl_sw.now & KEY_PUNCH ) && --w->timer ) return ;
	}
	else if( w->cg_end_flag >= 0 ) return ;
	w->routine_3 ++ ;
	no = w->atck_level != 2 ? 38 : 43 ;
	pl_char_set( w, 2, no ) ;
}

static void pl38_bit_shoot2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		w->rate_y = 0 ;
		w->rate_gy = -0x6000 ;
	}
}

static void pl38_bit_shoot3( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 = 5 ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->atck_flag = 0 ;
		pl_land_ef_set( w, 0, 0 ) ;
		if( w->atck_level != 2 ) pl_char_set( w, 2, 39 ) ;
		else pl_char_set( w, 2, 44 ) ;
	}
	pl_char_move( w ) ;
}

/* on the ground: the shot, then held while a button is */
static void pl38_bit_shoot4( PLAYER_WORK *w )
{
	int no ;

	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 119 ;
		shl38_shot_set( w, 4 ) ;
		w->timer0 = 50 ;
		w->sa_stop_flag = 1 ;
		pl_sa_flash_set( w, -4, 110 ) ;
	}
	if( w->sa_stop_flag == 1 ){
		if( --w->timer0 == 0 ) w->sa_stop_flag = 0 ;
		return ;
	}
	if( !w->cpu_flag ){
		if( ( w->cg_end_flag >= 0 || w->pl_sw.now & KEY_PUNCH ) && --w->timer ) return ;
	}
	else if( w->cg_end_flag >= 0 ) return ;
	w->routine_3 ++ ;
	no = w->atck_level != 2 ? 30 : 34 ;
	pl_char_set( w, 2, no ) ;
}

static void pl38_bit_shoot5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

/*==============================================================*/
/*			The super combo of arrows							*/
/*==============================================================*/
static void pl38_sa_arrow( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl38_sa_arrow0,
		pl38_sa_arrow1,
		pl38_sa_arrow2,
		pl38_sa_arrow3,
		pl38_sa_arrow4,
		pl38_sa_arrow5,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl38_sa_arrow0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 45 ) ;
}

static void pl38_sa_arrow1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 16, 64 ) ;
	}
	pl_char_move( w ) ;
}

/* down at a slant from where she started, as many times as the level's */
static void pl38_sa_arrow2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		w->scroll_stop = 1 ;
		pl_sa_atck_set( w ) ;
		w->timer0 = w->atck_level + 3 ;
		w->timer1 = 6 ;
		w->att_hit_ok = 0 ;
		w->rate_x = -0x80000 ;
		w->rate_y = -0x40000 ;
		w->rate_gx = w->xyz.x.l ;
		w->rate_gy = w->xyz.y.l ;
		shl38_ef_set( w, 6, 0 ) ;
		shl38_ef_set( w, 6, 1 ) ;
		if( w->rl_flag != 0 ) w->rate_x = -w->rate_x ;
		pl_char_set( w, 2, w->atck_level + 46 ) ;
	}
}

static void pl38_sa_arrow3( PLAYER_WORK *w )
{
	if( !w->timer1 ) pl_char_move( w ) ;
	else w->timer1 -- ;
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		w->hit_end_flag = 0 ;
		w->timer1 = 5 ;
		if( w->timer0 == w->atck_level + 3 ) pl_sound_set( w, 31 ) ;
		else if( w->timer0 - 1 == 0 ) pl_sound_set( w, 32 ) ;	/* the last one */
	}
}

/* turning the one hit; once down, up to the start again until the last */
static void pl38_sa_arrow4( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	w->xyz.x.l += w->rate_x ;
	w->xyz.y.l += w->rate_y ;
	if( w->att_hit_ok ){
		w->dm_rl_keep = 1 ;
		em->rl_flag = w->rl_flag ^ 1 ;
		w->att_hit_ok = 0 ;
		if( --w->timer1 == 0 ) w->hit_end_flag = 1 ;
	}
	if( pl_land_ck( w ) == 1 ){
		if( --w->timer0 == 0 ){
			w->routine_3 ++ ;
			w->jump_flag = 0 ;
			w->scroll_stop = 0 ;
			w->rate_x = 0x10000 ;
			w->rate_gx = -0x1000 ;
			pl_floor_set( w ) ;
			w->hit_end_flag = 0 ;
			pl_land_ef_set( w, 0, 0 ) ;
			pl_char_set( w, 2, w->atck_level + 49 ) ;
		}
		else {
			w->routine_3 = 3 ;
			shl38_ef_set( w, 5, 0 ) ;
			w->timer1 = w->timer0 ;
			w->xyz.x.l = w->rate_gx ;
			w->xyz.y.l = w->rate_gy ;
			if( w->timer0 == 1 ) pl_char_set( w, 2, w->atck_level + 52 ) ;
			else pl_char_set( w, 2, w->atck_level + 46 ) ;
			shl38_ef_set( w, 9, 59 ) ;
		}
	}
	pl_char_move( w ) ;
}

static void pl38_sa_arrow5( PLAYER_WORK *w )
{
	if( w->cg_type ) pl_move_x_dir( w ) ;
	if( w->cg_end_flag < 0 ) pl_crouch_set( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl38_chouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl38_chouhatsu0,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl38_chouhatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
	pl_chouhatsu_set( w ) ;
	pl_char_set( w, 2, 0 ) ;
}

/*==============================================================*/
/*			The EX move: a light sword							*/
/*==============================================================*/
static void pl38_ex( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl38_ex0,
		pl38_ex1,
		pl38_ex2,
		pl38_ex3,
		pl38_ex4,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl38_ex0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = -0x40000 ;
	w->rate_y = 0x50000 ;
	w->timer0 = 3 ;
	w->rate_gx = 0x8000 ;
	w->rate_gy = -0x6000 ;
	if( w->rl_flag != 0 ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
	pl_char_set( w, 2, 60 ) ;
}

static void pl38_ex1( PLAYER_WORK *w )
{
	if( w->cg_type == 0 ){
		w->routine_3 ++ ;
		if( !w->jump_flag ){
			w->jump_flag = 1 ;
			pl_jump_se_set( w ) ;
		}
	}
	pl_char_move( w ) ;
}

static void pl38_ex2( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( w->rate_x == 0 ) w->routine_3 ++ ;
	if( w->att_hit_ok ){
		w->att_hit_ok = 0 ;
		if( --w->timer0 == 0 ) w->hit_end_flag = 1 ;
	}
	pl_char_move( w ) ;
}

static void pl38_ex3( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	pl_char_move( w ) ;
	if( w->att_hit_ok ){
		w->att_hit_ok = 0 ;
		if( --w->timer0 == 0 ) w->hit_end_flag = 1 ;
	}
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		shl38_ef_set( w, 7, 0 ) ;
		pl_char_set( w, 2, 61 ) ;
	}
}

static void pl38_ex4( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->atck_flag = 0 ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 62 ) ;
	}
	pl_char_move( w ) ;
}

/****************************************************************/
/*			The throws											*/
/****************************************************************/
void pl38_catch( PLAYER_WORK *w )
{
	static void ( *f_tbl[] )( PLAYER_WORK *w ) = {
		pl38_catch_f0,
		pl38_catch_f1,
		pl38_catch_f2,
	} ;
	static void ( *j_tbl[] )( PLAYER_WORK *w ) = {
		pl38_catch_j0,
		pl38_catch_j1,
		pl38_catch_j2,
		pl38_catch_j3,
	} ;

	if( !w->atck_type ) f_tbl[w->routine_3]( w ) ;
	else j_tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

/* on the ground: back over her head, or forward */
static void pl38_catch_f0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->scroll_stop = 1 ;
	if( w->catch_pk == 0 ){
		w->rl_flag ^= 1 ;
		pl_char_set( w, 2, 1 ) ;
	}
	else {
		shl38_ef_set( w, 13, 54 ) ;
		pl_char_set( w, 2, 2 ) ;
	}
}

static void pl38_catch_f1( PLAYER_WORK *w )
{
	int no ;

	if( w->cg_type ){
		w->routine_3 ++ ;
		w->scroll_stop = 0 ;
		if( !w->catch_pk ) no = 32 ;
		else no = 33 ;
		pl_catch_set( w, no ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_end_flag == 1 ){
			w->cg_end_flag = 0 ;
			shl38_ef_set( w, 12, 0 ) ;
		}
	}
}

static void pl38_catch_f2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( w->catch_pk == 0 ) w->rl_flag ^= 1 ;
		pl_nml_set( w ) ;
	}
	else pl_char_move( w ) ;
}

/* in the air */
static void pl38_catch_j0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->scroll_stop = 1 ;
	pl_char_set( w, 2, 3 ) ;
}

static void pl38_catch_j1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->scroll_stop = 0 ;
		pl_catch_set( w, 31 ) ;
		w->rate_x = -0x40000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x60000 ;
		w->rate_gy = -0x6000 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
	}
}

static void pl38_catch_j2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 4 ) ;
	}
}

static void pl38_catch_j3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}
