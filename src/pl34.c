/* Joe Higashi (character 34): his win poses, entrances, normal attacks, special moves and super combos, each
   a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl34_def.h"

static void pl34_t3_0( PLAYER_WORK *w ) ;
static void pl34_t3_1( PLAYER_WORK *w ) ;
static void pl34_t3_2( PLAYER_WORK *w ) ;
static void pl34_t3_3( PLAYER_WORK *w ) ;
static void pl34_appear_0( PLAYER_WORK *w ) ;
static void pl34_appear_1( PLAYER_WORK *w ) ;
static void pl34_appear_2( PLAYER_WORK *w ) ;
static void pl34_appear_3( PLAYER_WORK *w ) ;
static void pl34_appear20_0( PLAYER_WORK *w ) ;
static void pl34_appear20_1( PLAYER_WORK *w ) ;
static void pl34_atck_p0( PLAYER_WORK *w ) ;
static void pl34_atck_k0( PLAYER_WORK *w ) ;
static void pl34_atck_k2( PLAYER_WORK *w ) ;
static void pl34_atck_k3( PLAYER_WORK *w ) ;
static void pl34_atck_cp0( PLAYER_WORK *w ) ;
static void pl34_atck_ck0( PLAYER_WORK *w ) ;
static void pl34_atck_ck2( PLAYER_WORK *w ) ;
static int screw_ck( PLAYER_WORK *w ) ;
static int bakuretsu_sa_ck( PLAYER_WORK *w ) ;
static int sa3_ck( PLAYER_WORK *w ) ;
static int tiger_ck( PLAYER_WORK *w ) ;
static int hurricane_ck( PLAYER_WORK *w ) ;
static int slash_ck( PLAYER_WORK *w ) ;
static int kakato_ck( PLAYER_WORK *w ) ;
static int bakuretsu_ck( PLAYER_WORK *w ) ;
static int chouhatsu_ck( PLAYER_WORK *w ) ;
int pl34_ex_ck( PLAYER_WORK *w ) ;
static void pl34_tiger( PLAYER_WORK *w ) ;
static void pl34_hurricane( PLAYER_WORK *w ) ;
static void pl34_slash( PLAYER_WORK *w ) ;
static void pl34_screw( PLAYER_WORK *w ) ;
static void pl34_bakuretsu_sa( PLAYER_WORK *w ) ;
static void pl34_chouhatsu( PLAYER_WORK *w ) ;
static void pl34_bakuretsu( PLAYER_WORK *w ) ;
static void pl34_kakato( PLAYER_WORK *w ) ;
static void pl34_sa3( PLAYER_WORK *w ) ;
static void pl34_ex( PLAYER_WORK *w ) ;
static void pl34_tiger0( PLAYER_WORK *w ) ;
static void pl34_tiger1( PLAYER_WORK *w ) ;
static void pl34_tiger2( PLAYER_WORK *w ) ;
static void pl34_tiger3( PLAYER_WORK *w ) ;
static void pl34_hurricane0( PLAYER_WORK *w ) ;
static void pl34_hurricane1( PLAYER_WORK *w ) ;
static void pl34_slash0( PLAYER_WORK *w ) ;
static void pl34_slash1( PLAYER_WORK *w ) ;
static void pl34_slash2( PLAYER_WORK *w ) ;
static void pl34_slash3( PLAYER_WORK *w ) ;
static void pl34_screw0( PLAYER_WORK *w ) ;
static void pl34_screw1( PLAYER_WORK *w ) ;
static void pl34_screw2( PLAYER_WORK *w ) ;
static void pl34_screw3( PLAYER_WORK *w ) ;
static void pl34_bakuretsu_sa0( PLAYER_WORK *w ) ;
static void pl34_bakuretsu_sa1( PLAYER_WORK *w ) ;
static void pl34_bakuretsu_sa2( PLAYER_WORK *w ) ;
static void pl34_bakuretsu_sa3( PLAYER_WORK *w ) ;
static void pl34_bakuretsu_sa4( PLAYER_WORK *w ) ;
static void pl34_bakuretsu_sa5( PLAYER_WORK *w ) ;
static void pl34_bakuretsu_sa6( PLAYER_WORK *w ) ;
static void pl34_bakuretsu_sa7( PLAYER_WORK *w ) ;
static void pl34_chouhatsu0( PLAYER_WORK *w ) ;
static void pl34_bakuretsu0( PLAYER_WORK *w ) ;
static void pl34_bakuretsu1( PLAYER_WORK *w ) ;
static void pl34_bakuretsu2( PLAYER_WORK *w ) ;
static void pl34_bakuretsu3( PLAYER_WORK *w ) ;
static void pl34_kakato0( PLAYER_WORK *w ) ;
static void pl34_kakato1( PLAYER_WORK *w ) ;
static void pl34_kakato2( PLAYER_WORK *w ) ;
static void pl34_sa3_0( PLAYER_WORK *w ) ;
static void pl34_sa3_1( PLAYER_WORK *w ) ;
static void pl34_sa3_2( PLAYER_WORK *w ) ;
static void pl34_sa3_3( PLAYER_WORK *w ) ;
static void pl34_sa3_4( PLAYER_WORK *w ) ;
static void pl34_ex0( PLAYER_WORK *w ) ;
static void pl34_ex1( PLAYER_WORK *w ) ;
static void pl34_ex2( PLAYER_WORK *w ) ;
static void pl34_ex3( PLAYER_WORK *w ) ;
static void pl34_catch_t0( PLAYER_WORK *w ) ;
static void pl34_catch_t1( PLAYER_WORK *w ) ;
static void pl34_catch_t2( PLAYER_WORK *w ) ;
static void pl34_catch_h0( PLAYER_WORK *w ) ;
static void pl34_catch_h1( PLAYER_WORK *w ) ;
static void pl34_catch_h2( PLAYER_WORK *w ) ;

/****************************************************************/
/*			His effects											*/
/****************************************************************/
void pl34_ef_set( PLAYER_WORK *w )
{
	shl34_ef_init( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl34_t3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl34_t3_0,
		pl34_t3_1,
		pl34_t3_2,
		pl34_t3_3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl34_t3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl34_t3_1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by the win's kind */
static void pl34_t3_2( PLAYER_WORK *w )
{
	static Uint8 win_tbl[16] = {
		0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3,
	} ;

	w->routine_3 ++ ;
	pl_char_set( w, 0, win_tbl[w->win_no] + 44 ) ;
}

static void pl34_t3_3( PLAYER_WORK *w )
{
	pl_act_end( w ) ;
}

/****************************************************************/
/*			The entrance: against Mai, and his own				*/
/****************************************************************/
void pl34_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl34_appear_0,
		pl34_appear_1,
		pl34_appear_2,
		pl34_appear_3,
	} ;
	static void ( *tbl20[] )( PLAYER_WORK *w ) = {
		pl34_appear20_0,
		pl34_appear20_1,
		pl34_appear_1,
		pl34_appear_2,
		pl34_appear_3,
	} ;

	PLAYER_WORK *em = w->em_w ;

	if( em->pl_type == PL_MAI ) tbl20[w->routine_3]( w ) ;
	else tbl[w->routine_3]( w ) ;
}

/* one of three, at random but against Dan, Sagat and Kim */
static void pl34_appear_0( PLAYER_WORK *w )
{
	static Uint8 type_tbl[16] = {
		1, 2, 3, 1, 2, 3, 1, 2, 3, 1, 2, 3, 1, 3, 2, 3,
	} ;

	PLAYER_WORK *em = w->em_w ;

	if( em->pl_type == PL_DAN ) w->sub_type = 0 ;
	else if( em->pl_type == PL_SAGAT || em->pl_type == PL_KING ) w->sub_type = 2 ;
	else {
		if( w->pl_index == Sys->winner ){
			pl_nml_set( w ) ;
			return ;
		}
		w->sub_type = type_tbl[random() & 15] ;
	}
	w->routine_3 ++ ;
	if( w->sub_type > 2 ) pl_char_set( w, 0, 36 ) ;
	else pl_char_set( w, 0, 81 ) ;
}

/* his line, and how long he waits after it */
static void pl34_appear_1( PLAYER_WORK *w )
{
	static Sint8 voice_tbl[3] = { 57, 56, 59 } ;
	static Sint16 time_tbl[3] = { 180, 78, 156 } ;

	if( Sys->move_stop ) return ;
	pl_char_move( w ) ;
	if( w->sub_type > 2 ) w->routine_3 = 3 ;
	else if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->timer0 = time_tbl[w->sub_type] ;
		pl_sound_set( w, voice_tbl[w->sub_type] ) ;
	}
}

static void pl34_appear_2( PLAYER_WORK *w )
{
	if( -- w->timer0 <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 82 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl34_appear_3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_0 = PL_FIGHT ;
		w->routine_1 = 0 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
		w->entrance_flag = 0 ;
		pl_char_set( w, 0, 0 ) ;
		w->sub_type = 0 ;
	}
	else pl_char_move( w ) ;
}

static void pl34_appear20_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 80 ) ;
}

static void pl34_appear20_1( PLAYER_WORK *w )
{
	int no ;

	if( Sys->move_stop ) return ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 = 4 ;
		pl_char_set( w, 0, 36 ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_type ){
			no = ( w->cg_type == 1 ) ? 0 : 0x80 ;
			shl34_ef_set( w, 3, no ++ ) ;
			shl34_ef_set( w, 3, no ) ;
			w->cg_type = 0 ;
		}
	}
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl34_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl34_atck_p0,
		pl_atck_wait,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl34_atck_k0,
		pl_atck_wait,
		pl34_atck_k2,
		pl34_atck_k3,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl34_atck_cp0,
		pl_atck_wait,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl34_atck_ck0,
		pl_atck_wait,
		pl34_atck_ck2,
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
static void pl34_atck_p0( PLAYER_WORK *w )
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

/* the kicks, near and far; the medium and the far heavy go on to a second */
static void pl34_atck_k0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_dist < 48 ) no = 6 ;
		else no = 7 ;
		break ;
	case 1 :
		w->routine_3 = 3 ;
		if( w->em_dist < 48 ) no = 8 ;
		else no = 9 ;
		break ;
	case 2 :
		if( w->em_dist < 56 ) no = 10 ;
		else {
			w->routine_3 = 2 ;
			no = 11 ;
		}
		break ;
	}
	pl_atck_set( w, no ) ;
}

/* the second kick, once the first has hit */
static void pl34_atck_k2( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
	if( w->cg_type && w->att_hit_ok ){
		pl_char_set( w, 3, 30 ) ;
		w->cg_type = 0 ;
	}
}

static void pl34_atck_k3( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
	if( w->cg_type && w->att_hit_ok ){
		pl_char_set( w, 3, 31 ) ;
		w->cg_type = 0 ;
	}
}

/* the crouching punches */
static void pl34_atck_cp0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->atck_level == 0 ) pl_atck_set( w, 12 ) ;
	else if( w->atck_level == 1 ) pl_atck_set( w, 13 ) ;
	else pl_atck_set( w, 14 ) ;
}

/* the crouching kicks: the heavy slides */
static void pl34_atck_ck0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->atck_level == 0 ) pl_atck_set( w, 15 ) ;
	else if( w->atck_level == 1 ) pl_atck_set( w, 16 ) ;
	else {
		pl_atck_set( w, 17 ) ;
		w->routine_3 = 2 ;
		w->rate_x = 0x80000 ;
		w->rate_gx = -0x6000 ;
		ef_dir_set( w, w->rl_flag ) ;
	}
}

static void pl34_atck_ck2( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
	if( w->cg_type && w->rate_x > 0 ) pl_move_x_dir( w ) ;
}

/****************************************************************/
/*			The attacks in the air								*/
/****************************************************************/
void pl34_jatck( PLAYER_WORK *w )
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
void pl34_com_ck( PLAYER_WORK *w )
{
	if( screw_ck( w ) ) return ;
	if( bakuretsu_sa_ck( w ) ) return ;
	if( sa3_ck( w ) ) return ;
	if( tiger_ck( w ) ) return ;
	if( hurricane_ck( w ) ) return ;
	if( slash_ck( w ) ) return ;
	if( kakato_ck( w ) ) return ;
	if( bakuretsu_ck( w ) ) return ;
	if( chouhatsu_ck( w ) ) return ;
	if( pl34_ex_ck( w ) ) return ;
}

/* the Screw Upper */
static int screw_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( com_236236p( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && !w->shot_out_cnt && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the punches and Tiger Kick of his second super combo */
static int bakuretsu_sa_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( com_236321p( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* his level 3 super combo */
static int sa3_ck( PLAYER_WORK *w )
{
	if( com_214214p( w, &w->com_w[8] ) == 1 && pl_gauge3_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 2 ;
		pl_sa3_start( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Tiger Kick */
static int tiger_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( com_623k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Hurricane Upper */
static int hurricane_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( com_41236p( w, cw ) == 1 && !w->shot_out_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Slash Kick */
static int slash_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( com_16k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Ougon no Kakato */
static int kakato_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;

	if( com_214k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Bakuretsu Ken */
static int bakuretsu_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( com_renda_p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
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
		w->pl_sp_kind = 5 ;
		w->atck_flag = 0 ;
		w->rl_flag = w->rl_waza ;
		return 1 ;
	}
	return 0 ;
}

int pl34_ex_ck( PLAYER_WORK *w )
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
int pl34_cancel_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 5 :
		w->atck_flag = 0 ;
	case 0 :
	case 2 :
		return 1 ;
		break ;
	case 1 :
		if( !w->shot_out_cnt ) return 1 ;
		break ;
	case 3 :
		if( !w->shot_out_cnt ) return pl_gauge_cancel_ck( w ) ;
		break ;
	case 4 :
		return pl_gauge_cancel_ck( w ) ;
		break ;
	case 8 :
		if( !w->shot_out_cnt ) return pl_gauge3_cancel_ck( w ) ;
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl34_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl34_tiger,
		pl34_hurricane,
		pl34_slash,
		pl34_screw,
		pl34_bakuretsu_sa,
		pl34_chouhatsu,
		pl34_bakuretsu,
		pl34_kakato,
		pl34_sa3,
		pl34_ex,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Tiger Kick											*/
/*==============================================================*/
static void pl34_tiger( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl34_tiger0,
		pl34_tiger1,
		pl34_tiger2,
		pl34_tiger3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl34_tiger0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->atck_level == 0 ){
		w->rate_x = 0x40000 ;
		w->rate_y = 0x50000 ;
	}
	else if( w->atck_level == 1 ){
		w->rate_x = 0x60000 ;
		w->rate_y = 0x70000 ;
	}
	else {
		w->rate_x = 0x80000 ;
		w->rate_y = 0x90000 ;
	}
	w->rate_gx = -0x8000 ;
	w->rate_gy = -0x6000 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 5 ) ;
}

static void pl34_tiger1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_se_set( w ) ;
		ef_hop_set( w ) ;
	}
}

/* up till x's speed runs out */
static void pl34_tiger2( PLAYER_WORK *w )
{
	pl_move_dir( w ) ;
	if( w->rate_x <= 0 ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
	}
	if( w->cg_type == 0 ) pl_char_move( w ) ;
}

static void pl34_tiger3( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->atck_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
	else if( w->cg_type == 0 && w->rate_y < 0 ) pl_char_move( w ) ;
}

/*==============================================================*/
/*			Hurricane Upper										*/
/*==============================================================*/
static void pl34_hurricane( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl34_hurricane0,
		pl34_hurricane1,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl34_hurricane0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 2 ) ;
}

static void pl34_hurricane1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		if( w->cg_type == 2 ){
			w->cg_type = 0 ;
			shl34_shot_set( w, 7 ) ;
		}
		else {
			w->cg_type = 0 ;
			shl34_shot_set( w, 0 ) ;
		}
		w->shot_out_cnt ++ ;
	}
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

/*==============================================================*/
/*			Slash Kick											*/
/*==============================================================*/
static void pl34_slash( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl34_slash0,
		pl34_slash1,
		pl34_slash2,
		pl34_slash3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl34_slash0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->jump_flag = 1 ;
	w->low_atck_flag = 1 ;
	ef_hop_set( w ) ;
	if( w->atck_level == 0 ){
		w->rate_x = 0x70000 ;
		w->rate_y = 0xa000 ;
	}
	else if( w->atck_level == 1 ){
		w->rate_x = 0x80000 ;
		w->rate_y = 0xb000 ;
	}
	else {
		w->rate_x = 0x90000 ;
		w->rate_y = 0x10000 ;
	}
	w->rate_gx = 0 ;
	w->rate_gy = -0x1000 ;
	pl_spd_dir_set( w ) ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 8 ) ;
}

static void pl34_slash1( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
	}
	pl_char_move( w ) ;
}

/* in flight till he is near the opponent */
static void pl34_slash2( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	Sint16 x ;

	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 = 4 ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 15 ) ;
		return ;
	}
	x = ( w->xyz.x.w.h - em->xyz.x.w.h < 0 ) ? em->xyz.x.w.h - w->xyz.x.w.h : w->xyz.x.w.h - em->xyz.x.w.h ;
	if( x < 112 ){
		w->routine_3 ++ ;
		pl_char_move( w ) ;
	}
}

static void pl34_slash3( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 15 ) ;
	}
	if( !w->cg_type ) pl_char_move( w ) ;
}

/*==============================================================*/
/*			Screw Upper											*/
/*==============================================================*/
static void pl34_screw( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl34_screw0,
		pl34_screw1,
		pl34_screw2,
		pl34_screw3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl34_screw0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 11 ) ;
}

static void pl34_screw1( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 0, 58 ) ;
	}
	pl_char_move( w ) ;
}

static void pl34_screw2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_shot_set( w ) ;
	}
}

/* the tornados, by the level */
static void pl34_screw3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else if( !w->cg_end_flag && w->cg_type ){
		if( w->cg_type == 1 ){
			w->cg_type = 0 ;
			shl34_shot_set( w, w->atck_level + 1 ) ;
		}
		else {
			w->cg_type = 0 ;
			shl34_shot_set( w, w->atck_level + 4 ) ;
		}
		w->shot_out_cnt ++ ;
	}
}

/*==============================================================*/
/*			The punches and Tiger Kick of his second super		*/
/*==============================================================*/
static void pl34_bakuretsu_sa( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl34_bakuretsu_sa0,
		pl34_bakuretsu_sa1,
		pl34_bakuretsu_sa2,
		pl34_bakuretsu_sa3,
		pl34_bakuretsu_sa4,
		pl34_bakuretsu_sa5,
		pl34_bakuretsu_sa6,
		pl34_bakuretsu_sa7,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl34_bakuretsu_sa0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 34 ) ;
}

static void pl34_bakuretsu_sa1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -48, 48 ) ;
	}
}

static void pl34_bakuretsu_sa2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
		w->timer0 = w->atck_level + 1 ;
		w->rate_x = ( !w->rl_flag ) ? -0x28000 : 0x28000 ;
		w->rate_gx = 0 ;
	}
}

/* the punches, one run for each level */
static void pl34_bakuretsu_sa3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		if( -- w->timer0 == 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, w->atck_level + 37 ) ;
		}
	}
	else pl_move_x( w ) ;
}

static void pl34_bakuretsu_sa4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm != 0 ){
		if( w->rl_flag == 0 ) w->xyz.x.w.h -= w->cg_prm ;
		else w->xyz.x.w.h += w->cg_prm ;
	}
	if( w->cg_type ){
		if( w->cg_type == 2 ) shl34_shot_set( w, 9 ) ;
		else shl34_shot_set( w, 8 ) ;
		w->cg_type = 0 ;
		w->shot_out_cnt ++ ;
	}
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		if( w->atck_level == 0 ){
			w->rate_x = 0x50000 ;
			w->rate_y = 0x60000 ;
		}
		else if( w->atck_level == 1 ){
			w->rate_x = 0x68000 ;
			w->rate_y = 0x78000 ;
		}
		else {
			w->rate_x = 0x80000 ;
			w->rate_y = 0x90000 ;
		}
		w->rate_gx = -0x8000 ;
		w->rate_gy = -0x6000 ;
		pl_char_set( w, 2, w->atck_level + 43 ) ;
	}
}

static void pl34_bakuretsu_sa5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		pl_jump_se_set( w ) ;
		ef_hop_set( w ) ;
	}
}

static void pl34_bakuretsu_sa6( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	pl_move_dir( w ) ;
	if( w->rate_x <= 0 ){
		w->routine_3 ++ ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		pl_char_set( w, 2, w->atck_level + 46 ) ;
		em->tobi_cnt = 0 ;
	}
}

static void pl34_bakuretsu_sa7( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move_dir( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		shl34_ef_set( w, 4, 0 ) ;
	}
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->atck_flag = 0 ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 53 ) ;
	}
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl34_chouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl34_chouhatsu0,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl34_chouhatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
	pl_chouhatsu_set( w ) ;
	pl_char_set( w, 2, 14 ) ;
}

/*==============================================================*/
/*			Bakuretsu Ken: kept going by the punches pressed	*/
/*==============================================================*/
static void pl34_bakuretsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl34_bakuretsu0,
		pl34_bakuretsu1,
		pl34_bakuretsu2,
		pl34_bakuretsu3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl34_bakuretsu0( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[] = {
		0, 0,
		0x54000, -0x6000,
		0x84000, -0x8000,
	} ;

	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	w->rate_x = spd_tbl[w->atck_level * 2] ;
	w->rate_gx = spd_tbl[w->atck_level * 2 + 1] ;
	pl_char_set( w, 2, w->atck_level + 25 ) ;
}

static void pl34_bakuretsu1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ) return ;
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->timer0 = 16 ;
		PL34_LW( w )->bakuretsu_btn = 0x100 ;
		break ;
	case 1 :
		w->timer0 = 14 ;
		PL34_LW( w )->bakuretsu_btn = 0x200 ;
		break ;
	case 2 :
		w->timer0 = 12 ;
		PL34_LW( w )->bakuretsu_btn = 0x400 ;
		break ;
	}
	PL34_LW( w )->keep_flag = 0 ;
	PL34_LW( w )->keep_cnt = 6 ;
}

/* the punches: each one pressed keeps it going, at its own speed */
static void pl34_bakuretsu2( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( w->rate_x > 0 ) pl_move_x_dir( w ) ;
	else pl_spd_x_clear( w ) ;
	if( w->cpu_flag ){
		if( ( random() & 31 ) < w->cpu_level ) PL34_LW( w )->punch_on = 0x400 ;
		else PL34_LW( w )->punch_on = 0 ;
	}
	else PL34_LW( w )->punch_on = w->rl_sw.on & KEY_PUNCH ;
	if( em->vitality < 0 ) PL34_LW( w )->punch_on = 0 ;
	if( !PL34_LW( w )->punch_on ){
		if( w->timer0 -- == 0 ){
			w->routine_3 ++ ;
			switch( PL34_LW( w )->bakuretsu_btn ){
			case 0x100 :
				pl_char_set( w, 2, 31 ) ;
				break ;
			case 0x200 :
				pl_char_set( w, 2, 32 ) ;
				break ;
			case 0x400 :
				pl_char_set( w, 2, 33 ) ;
				break ;
			}
		}
	}
	else if( PL34_LW( w )->keep_cnt ){
		switch( PL34_LW( w )->punch_on ){
		case 0x100 :
			w->timer0 = 16 ;
			break ;
		case 0x200 :
			w->timer0 = 14 ;
			break ;
		case 0x400 :
			w->timer0 = 12 ;
			break ;
		}
		PL34_LW( w )->keep_flag = 1 ;
		PL34_LW( w )->bakuretsu_btn = PL34_LW( w )->punch_on ;
	}
	if( w->cg_end_flag < 0 && PL34_LW( w )->keep_flag ){
		PL34_LW( w )->keep_flag = 0 ;
		if( PL34_LW( w )->keep_cnt ) PL34_LW( w )->keep_cnt -- ;
		switch( PL34_LW( w )->bakuretsu_btn ){
		case 0x100 :
			pl_char_set( w, 2, 28 ) ;
			break ;
		case 0x200 :
			pl_char_set( w, 2, 29 ) ;
			break ;
		case 0x400 :
			pl_char_set( w, 2, 30 ) ;
			break ;
		}
	}
}

static void pl34_bakuretsu3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Ougon no Kakato										*/
/*==============================================================*/
static void pl34_kakato( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl34_kakato0,
		pl34_kakato1,
		pl34_kakato2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl34_kakato0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 19 ) ;
}

static void pl34_kakato1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ) return ;
	w->routine_3 ++ ;
	w->cg_type = 0 ;
	w->jump_flag = 1 ;
	ef_hop_set( w ) ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x40000 ;
		w->rate_y = 0x6c000 ;
		w->rate_gy = -0x7000 ;
		break ;
	case 1 :
		w->rate_x = 0x50000 ;
		w->rate_y = 0x70000 ;
		w->rate_gy = -0x8000 ;
		break ;
	case 2 :
		w->rate_x = 0x60000 ;
		w->rate_y = 0x78000 ;
		w->rate_gy = -0x8000 ;
		break ;
	}
	w->rate_gx = 0 ;
	if( !w->rl_flag ) w->rate_x = -w->rate_x ;
}

static void pl34_kakato2( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 22 ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 2 ){
			w->cg_type = 0 ;
			shl34_ef_set( w, 4, 0 ) ;
		}
	}
}

/*==============================================================*/
/*			His level 3 super combo								*/
/*==============================================================*/
static void pl34_sa3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl34_sa3_0,
		pl34_sa3_1,
		pl34_sa3_2,
		pl34_sa3_3,
		pl34_sa3_4,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl34_sa3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_level = 2 ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 49 ) ;
}

static void pl34_sa3_1( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 0, 58 ) ;
	}
	pl_char_move( w ) ;
}

static void pl34_sa3_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_shot_set( w ) ;
		w->muteki_timer += 4 ;
	}
}

static void pl34_sa3_3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->timer0 = 88 ;
		if( shl34_shot_set( w, 11 ) ) w->shot_out_cnt ++ ;
	}
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		shl34_ef2_set( w, 0 ) ;
	}
}

/* waits on the shot while it stops at a hit */
static void pl34_sa3_4( PLAYER_WORK *w )
{
	PLAYER_WORK *sw = w->shot_w ;

	if( sw == 0 || sw->hit_stop2 == 0 ){
		pl_char_move( w ) ;
#ifdef CVS2_REV2
		if( -- w->timer0 <= 0 && !w->shot_w ){
#else
		if( -- w->timer0 <= 0 ){
#endif
			w->routine_3 ++ ;
			pl_char_set( w, 2, 50 ) ;
		}
	}
}

/*==============================================================*/
/*			The EX move: a Tiger Kick							*/
/*==============================================================*/
static void pl34_ex( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl34_ex0,
		pl34_ex1,
		pl34_ex2,
		pl34_ex3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl34_ex0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
#ifndef CVS2_REV2
	w->jump_flag = 1 ;
#endif
	w->rate_x = 0x60000 ;
	w->rate_y = 0x70000 ;
	w->rate_gx = -0x8000 ;
	w->rate_gy = -0x6000 ;
	pl_char_set( w, 2, 51 ) ;
}

static void pl34_ex1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
#ifdef CVS2_REV2
		w->jump_flag = 1 ;
#endif
		pl_jump_se_set( w ) ;
		ef_hop_set( w ) ;
	}
}

static void pl34_ex2( PLAYER_WORK *w )
{
	pl_move_dir( w ) ;
	if( w->rate_x <= 0 ){
		w->routine_3 ++ ;
		pl_char_move( w ) ;
	}
}

static void pl34_ex3( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->atck_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
}

/****************************************************************/
/*			The throws: one thrown, and a hold he knees			*/
/****************************************************************/
void pl34_catch( PLAYER_WORK *w )
{
	static void ( *t_tbl[] )( PLAYER_WORK *w ) = {
		pl34_catch_t0,
		pl34_catch_t1,
		pl34_catch_t2,
	} ;
	static void ( *h_tbl[] )( PLAYER_WORK *w ) = {
		pl34_catch_h0,
		pl34_catch_h1,
		pl34_catch_h2,
		pl_sp_end,
	} ;

	if( !w->catch_pk ) t_tbl[w->routine_3]( w ) ;
	else h_tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl34_catch_t0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag ^= 1 ;
	pl_char_set( w, 2, 0 ) ;
}

static void pl34_catch_t1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		pl_catch_set( w, 21 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl34_catch_t2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->rl_flag ^= 1 ;
		pl_nml_set( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl34_catch_h0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer = 180 ;
	w->timer0 = 0 ;
	w->timer1 = 0 ;
	pl_char_set( w, 2, 1 ) ;
	pl34_catch_h1( w ) ;
}

/* the knees, sped by the buttons, till he lets go or the one held breaks out */
static void pl34_catch_h1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		ef_at_set( w, -80, 64 ) ;
		if( !w->timer0 ){
			w->timer0 ++ ;
			pl_catch_hold_hit_set( w, 33 ) ;
		}
		else pl_catch_hold_hit_set( w, 34 ) ;
		if( em->vitality <= 0 || w->timer1 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, 18 ) ;
			return ;
		}
	}
	pl_catch_renda_move( w ) ;
	if( w->timer0 != 0 && pl_catch_escape_ck( w, em ) == 1 ) w->timer1 = 1 ;
}

static void pl34_catch_h2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		pl_catch_set( w, 22 ) ;
		ef_at_set( w, -103, 70 ) ;
	}
	if( w->cg_end_flag < 0 ){
		w->xyz.x.w.h += ( w->rl_flag == 0 ) ? -32 : 32 ;
		pl_nml_set( w ) ;
	}
}
