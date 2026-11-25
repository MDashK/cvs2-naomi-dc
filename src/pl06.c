/* E. Honda (character 06): his win pose, entrance, normal attacks, special moves and super combos, each a
   run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl06_def.h"

static void pl06_t3_0( PLAYER_WORK *w ) ;
static void pl06_t3_1( PLAYER_WORK *w ) ;
static void pl06_t3_2( PLAYER_WORK *w ) ;
static void pl06_t3_3( PLAYER_WORK *w ) ;
static void pl06_appear_0( PLAYER_WORK *w ) ;
static void pl06_appear_1( PLAYER_WORK *w ) ;
static void pl06_atck_p0( PLAYER_WORK *w ) ;
static void pl06_atck_k0( PLAYER_WORK *w ) ;
static void pl06_atck_cp0( PLAYER_WORK *w ) ;
static void pl06_atck_ck0( PLAYER_WORK *w ) ;
static void pl06_jatck_press( PLAYER_WORK *w ) ;
int pl06_ex_ck( PLAYER_WORK *w ) ;
static int orochi_ck( PLAYER_WORK *w ) ;
static int onimusou_ck( PLAYER_WORK *w ) ;
static int oicho_ck( PLAYER_WORK *w ) ;
static int zutsuki_ck( PLAYER_WORK *w ) ;
static int hyakkan_ck( PLAYER_WORK *w ) ;
static int harite_ck( PLAYER_WORK *w ) ;
static int chouhatsu_ck( PLAYER_WORK *w ) ;
static void pl06_zutsuki( PLAYER_WORK *w ) ;
static void pl06_hyakkan( PLAYER_WORK *w ) ;
static void pl06_chouhatsu( PLAYER_WORK *w ) ;
static void pl06_harite( PLAYER_WORK *w ) ;
static void pl06_onimusou( PLAYER_WORK *w ) ;
static void pl06_oicho( PLAYER_WORK *w ) ;
static void pl06_orochi( PLAYER_WORK *w ) ;
static void pl06_ex( PLAYER_WORK *w ) ;
static void pl06_zutsuki0( PLAYER_WORK *w ) ;
static void pl06_zutsuki1( PLAYER_WORK *w ) ;
static void pl06_zutsuki2( PLAYER_WORK *w ) ;
static void pl06_zutsuki3( PLAYER_WORK *w ) ;
static void pl06_zutsuki4( PLAYER_WORK *w ) ;
static void pl06_zutsuki5( PLAYER_WORK *w ) ;
static void pl06_hyakkan0( PLAYER_WORK *w ) ;
static void pl06_hyakkan1( PLAYER_WORK *w ) ;
static void pl06_hyakkan2( PLAYER_WORK *w ) ;
static void pl06_hyakkan3( PLAYER_WORK *w ) ;
static void pl06_hyakkan4( PLAYER_WORK *w ) ;
static void pl06_chouhatsu0( PLAYER_WORK *w ) ;
static void pl06_chouhatsu1( PLAYER_WORK *w ) ;
static void pl06_harite0( PLAYER_WORK *w ) ;
static void pl06_harite1( PLAYER_WORK *w ) ;
static void pl06_harite2( PLAYER_WORK *w ) ;
static void pl06_harite3( PLAYER_WORK *w ) ;
static void pl06_onimusou0( PLAYER_WORK *w ) ;
static void pl06_onimusou1( PLAYER_WORK *w ) ;
static void pl06_onimusou2( PLAYER_WORK *w ) ;
static void pl06_onimusou3( PLAYER_WORK *w ) ;
static void pl06_onimusou4( PLAYER_WORK *w ) ;
static void pl06_onimusou5( PLAYER_WORK *w ) ;
static void pl06_onimusou6( PLAYER_WORK *w ) ;
static void pl06_onimusou7( PLAYER_WORK *w ) ;
static void pl06_onimusou8( PLAYER_WORK *w ) ;
static void pl06_onimusou9( PLAYER_WORK *w ) ;
static void pl06_onimusou10( PLAYER_WORK *w ) ;
static void pl06_onimusou11( PLAYER_WORK *w ) ;
static void pl06_onimusou12( PLAYER_WORK *w ) ;
static void pl06_oicho0( PLAYER_WORK *w ) ;
static void pl06_oicho1( PLAYER_WORK *w ) ;
static void pl06_oicho3( PLAYER_WORK *w ) ;
static void pl06_oicho4( PLAYER_WORK *w ) ;
static void pl06_oicho5( PLAYER_WORK *w ) ;
static void pl06_oicho6( PLAYER_WORK *w ) ;
static void pl06_orochi0( PLAYER_WORK *w ) ;
static void pl06_orochi1( PLAYER_WORK *w ) ;
static void pl06_orochi2( PLAYER_WORK *w ) ;
static void pl06_orochi3( PLAYER_WORK *w ) ;
static void pl06_orochi5( PLAYER_WORK *w ) ;
static void pl06_orochi6( PLAYER_WORK *w ) ;
static void pl06_orochi7( PLAYER_WORK *w ) ;
static void pl06_orochi8( PLAYER_WORK *w ) ;
static void pl06_orochi9( PLAYER_WORK *w ) ;
static void pl06_orochi10( PLAYER_WORK *w ) ;
static void pl06_ex0( PLAYER_WORK *w ) ;
static void pl06_catch0( PLAYER_WORK *w ) ;
static void pl06_catch1( PLAYER_WORK *w ) ;
static void pl06_catch_n0( PLAYER_WORK *w, PL06_LOCAL *lw ) ;
static void pl06_catch_n1( PLAYER_WORK *w, PL06_LOCAL *lw ) ;
static void pl06_catch_n1_0( PLAYER_WORK *w, PL06_LOCAL *lw ) ;
static void pl06_catch_n1_1( PLAYER_WORK *w, PL06_LOCAL *lw ) ;

/****************************************************************/
/*			His effects											*/
/****************************************************************/
void pl06_ef_set( PLAYER_WORK *w )
{
	shl06_ef_init( w ) ;
}

/****************************************************************/
/*			The win pose										*/
/****************************************************************/
void pl06_t3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl06_t3_0,
		pl06_t3_1,
		pl06_t3_2,
		pl06_t3_3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl06_t3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl06_t3_1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl06_t3_2( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, w->win_no + 44 ) ;
}

static void pl06_t3_3( PLAYER_WORK *w )
{
	pl_act_end( w ) ;
}

/****************************************************************/
/*			The entrance										*/
/****************************************************************/
void pl06_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl06_appear_0,
		pl06_appear_1,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl06_appear_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->pl_index == Sys->winner ){
		pl_nml_set( w ) ;
		return ;
	}
	pl_char_set( w, 0, 36 ) ;
}

static void pl06_appear_1( PLAYER_WORK *w )
{
	if( Sys->move_stop ) return ;
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		if( random() & 1 ) pl_sound16_set( w ) ;
		else pl_sound17_set( w ) ;
	}
	if( w->cg_type ){
		w->cg_type = 0 ;
		shl06_ef_set( w, 0, 0 ) ;
	}
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl06_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl06_atck_p0,
		pl_atck_wait,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl06_atck_k0,
		pl_atck_wait,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl06_atck_cp0,
		pl_atck_wait,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl06_atck_ck0,
		pl_atck_wait,
	} ;
	static void ( *j_tbl[] )( PLAYER_WORK *w ) = {
		pl06_jatck_press,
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
static void pl06_atck_p0( PLAYER_WORK *w )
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

/* the kicks, near and far, and forward with the heavy */
static void pl06_atck_k0( PLAYER_WORK *w )
{
	int no ;
	int flag = 0 ;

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
		if( w->atck_sw & KEY_FORWARD ){
			no = 30 ;
			flag = 1 ;
		}
		else if( w->em_dist < 52 ) no = 10 ;
		else no = 11 ;
		break ;
	}
	pl_atck_set( w, no ) ;
	w->low_atck_flag = flag ;
}

static void pl06_atck_cp0( PLAYER_WORK *w )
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

static void pl06_atck_ck0( PLAYER_WORK *w )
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
void pl06_jatck( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	if( w->dir == 0 && !w->atck_pk && w->atck_level == 2 ){
		w->atck_type = 2 ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 5 ;
		w->routine_3 = 0 ;
		pl_atck_set( w, 20 ) ;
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

/* the heavy punch straight up, pressing down: the stick steers him */
static void pl06_jatck_press( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		if( w->atck_sw & KEY_FORWARD ){
			switch( w->sjump_flag ){
			case -1 :
				w->rate_x = -0x10000 ;
				break ;
			case 0 :
				w->rate_x = -0x18000 ;
				break ;
			case 1 :
				w->rate_x = -0x28000 ;
				break ;
			}
			if( w->rl_flag ) w->rate_x = -w->rate_x ;
		}
		else if( w->atck_sw & KEY_BACK ){
			switch( w->sjump_flag ){
			case -1 :
				w->rate_x = 0x10000 ;
				break ;
			case 0 :
				w->rate_x = 0x18000 ;
				break ;
			case 1 :
				w->rate_x = 0x28000 ;
				break ;
			}
			if( w->rl_flag ) w->rate_x = -w->rate_x ;
		}
		else w->rate_x = 0 ;
	}
	else w->rate_x = 0 ;
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		pl_land_set( w ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
}

/****************************************************************/
/*			The commands, the strongest first					*/
/****************************************************************/
void pl06_com_ck( PLAYER_WORK *w )
{
	if( onimusou_ck( w ) ) return ;
	if( orochi_ck( w ) ) return ;
	if( oicho_ck( w ) ) return ;
	if( zutsuki_ck( w ) ) return ;
	if( hyakkan_ck( w ) ) return ;
	if( harite_ck( w ) ) return ;
	if( chouhatsu_ck( w ) ) return ;
	if( pl06_ex_ck( w ) ) return ;
}

int pl06_ex_ck( PLAYER_WORK *w )
{
	if( w->gc_attack_ok == 1 && com_6mpmk( w ) == 1 && pl_ex_ok_ck( w ) == 1 ){
		w->pl_sp_kind = 7 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 1 ;
		pl_ex_set( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* the 720 with a punch, at level 3 only */
static int orochi_ck( PLAYER_WORK *w )
{
	if( com_720p( w, &w->com_w[6] ) == 1 && pl_gauge3_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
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

/* the Oni-Musou: back held, then forward, back, forward and a punch */
static int onimusou_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( com_tame4646p( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Oicho Throw */
static int oicho_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( com_360p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Super Zutsuki, the headbutt */
static int zutsuki_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( com_tame46p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Super Hyakkan Otoshi, the leap and drop */
static int hyakkan_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( com_tame28k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Hyakuretsu Harite, the slaps by a punch pressed fast */
static int harite_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( com_renda_p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int chouhatsu_ck( PLAYER_WORK *w )
{
	if( com_start( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->rl_flag = w->rl_waza ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			Which moves can be cancelled into a super combo		*/
/****************************************************************/
int pl06_cancel_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 2 :
	case 5 :
		w->atck_flag = 0 ;
	case 0 :
	case 1 :
	case 3 :
		if( !w->jump_flag ) return 1 ;
		break ;
	case 4 :
		if( w->jump_flag == 0 ) return pl_gauge_cancel_ck( w ) ;
		break ;
	case 6 :
		if( !w->jump_flag ){
			w->atck_flag = 0 ;
			return pl_gauge3_cancel_ck( w ) ;
		}
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl06_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl06_zutsuki,
		pl06_hyakkan,
		pl06_chouhatsu,
		pl06_harite,
		pl06_onimusou,
		pl06_oicho,
		pl06_orochi,
		pl06_ex,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/* the Super Zutsuki: he flies forward head first */
static void pl06_zutsuki( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl06_zutsuki0,
		pl06_zutsuki1,
		pl06_zutsuki2,
		pl06_zutsuki3,
		pl06_zutsuki4,
		pl06_zutsuki5,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl06_zutsuki0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x60000 ;
		break ;
	case 1 :
		w->rate_x = 0x80000 ;
		break ;
	case 2 :
		w->rate_x = 0xa0000 ;
		break ;
	}
	w->rate_gx = 0 ;
	pl_spd_dir_set( w ) ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 8 ) ;
}

static void pl06_zutsuki1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->att_hit_ok ) w->routine_3 = 4 ;
	else if( w->cg_type ){
		w->routine_3 ++ ;
		w->timer0 = 10 ;
		w->jump_flag = 1 ;
		pl_se_set( w, 58 ) ;
	}
}

static void pl06_zutsuki2( PLAYER_WORK *w )
{
	pl_move_x( w ) ;
	if( w->kabe_flag - w->rl_flag == 1 ){
		w->routine_3 = 5 ;
		w->rate_x = 0 ;
	}
	else if( w->att_hit_ok ) w->routine_3 = 4 ;
	else if( w->timer0 -- ){
		w->routine_3 ++ ;
		w->att_hit_ok = 0 ;
		switch( w->atck_level ){
		case 0 :
			w->timer0 = 9 ;
			break ;
		case 1 :
			w->timer0 = 12 ;
			break ;
		case 2 :
			w->timer0 = 40 ;
			break ;
		}
	}
}

static void pl06_zutsuki3( PLAYER_WORK *w )
{
	pl_move_x( w ) ;
	if( w->att_hit_ok ){
		w->routine_3 = 4 ;
		return ;
	}
	if( w->kabe_flag - w->rl_flag == 1 ) goto next ;
	if( w->push_flag ){
		w->routine_3 = 6 ;
		return ;
	}
	if( w->timer0 -- ) return ;
next :
	w->routine_3 = 5 ;
	w->rate_x = 0 ;
}

/* knocked back off a hit */
static void pl06_zutsuki4( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = -0x40000 ;
	w->rate_gx = 0x2000 ;
	pl_spd_dir_set( w ) ;
}

static void pl06_zutsuki5( PLAYER_WORK *w )
{
	pl_move_x( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->jump_flag = 0 ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
}

/* the Super Hyakkan Otoshi: he leaps up and drops on the opponent */
static void pl06_hyakkan( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl06_hyakkan0,
		pl06_hyakkan1,
		pl06_hyakkan2,
		pl06_hyakkan3,
		pl06_hyakkan4,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl06_hyakkan0( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[] = {
		0xa0000, -0xa000, 0x40000, -0x1000,
		0xc0000, -0xc000, 0x50000, -0x1000,
		0x128000, -0x11000, 0x5c000, -0x1000,
	} ;

	w->routine_3 ++ ;
	w->rate_x = spd_tbl[w->atck_level * 4] ;
	w->rate_gx = spd_tbl[w->atck_level * 4 + 1] ;
	w->rate_y = spd_tbl[w->atck_level * 4 + 2] ;
	w->rate_gy = spd_tbl[w->atck_level * 4 + 3] ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 41 ) ;
}

static void pl06_hyakkan1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_se_set( w, 58 ) ;
	}
}

/* up while it moves forward, then the drop */
static void pl06_hyakkan2( PLAYER_WORK *w )
{
	pl_move_dir( w ) ;
	if( w->rate_x > 0 ){
		if( !w->cg_type ) pl_char_move( w ) ;
	}
	else {
		w->routine_3 ++ ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		w->rate_y = -0x40000 ;
		w->rate_gy = -0x4c00 ;
		pl_char_move( w ) ;
	}
}

static void pl06_hyakkan3( PLAYER_WORK *w )
{
	if( w->cg_type >= 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl06_hyakkan4( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 46 ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
	if( !w->cg_type ) pl_char_move( w ) ;
}

/* the taunt */
static void pl06_chouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl06_chouhatsu0,
		pl06_chouhatsu1,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl06_chouhatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->stand_flag = 0 ;
	w->atck_flag = 0 ;
	pl_char_set( w, 2, 14 ) ;
	pl_chouhatsu_set( w ) ;
	if( random() & 1 ) pl_sound16_set( w ) ;
	else pl_sound17_set( w ) ;
}

static void pl06_chouhatsu1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		shl06_ef_set( w, 0, 0 ) ;
	}
}

/* the Hyakuretsu Harite: the slaps go on while the punches are pressed */
static void pl06_harite( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl06_harite0,
		pl06_harite1,
		pl06_harite2,
		pl06_harite3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl06_harite0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 16 ) ;
}

static void pl06_harite1( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[] = {
		0, 0,
		0x84000, -0x8000,
		0xb0000, -0xb000,
	} ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->rate_x = spd_tbl[w->atck_level * 2] ;
		w->rate_gx = spd_tbl[w->atck_level * 2 + 1] ;
		PL06_LW( w )->punch_on = 0 ;
		PL06_LW( w )->keep_flag = 0 ;
		switch( w->atck_level ){
		case 0 :
			w->timer0 = 16 ;
			PL06_LW( w )->slap_btn = 0x100 ;
			break ;
		case 1 :
			w->timer0 = 14 ;
			PL06_LW( w )->slap_btn = 0x200 ;
			break ;
		case 2 :
			w->timer0 = 12 ;
			PL06_LW( w )->slap_btn = 0x400 ;
			break ;
		}
	}
}

/* the slaps: each punch pressed keeps them going, at its own strength */
static void pl06_harite2( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->rate_x > 0 ) pl_move_x_dir( w ) ;
	else pl_spd_x_clear( w ) ;
	pl_char_move( w ) ;
	if( !w->cpu_flag ) PL06_LW( w )->punch_on = w->rl_sw.on & KEY_PUNCH ;
	if( em->vitality < 0 || w->cpu_flag != 0 || Sys->fight_stop != 0 || Sys->time_over != 0 || Sys->join_flag != 0 ) PL06_LW( w )->punch_on = 0 ;
	if( w->cpu_flag ){
		if( w->cg_end_flag < 0 ){
			w->routine_3 ++ ;
			switch( PL06_LW( w )->slap_btn ){
			case 0x100 :
				pl_char_set( w, 2, 22 ) ;
				break ;
			case 0x200 :
				pl_char_set( w, 2, 23 ) ;
				break ;
			case 0x400 :
				pl_char_set( w, 2, 24 ) ;
				break ;
			}
		}
	}
	else {
		if( !PL06_LW( w )->punch_on ){
			if( -- w->timer0 <= 0 ){
				w->routine_3 ++ ;
				switch( PL06_LW( w )->slap_btn ){
				case 0x100 :
					pl_char_set( w, 2, 22 ) ;
					break ;
				case 0x200 :
					pl_char_set( w, 2, 23 ) ;
					break ;
				case 0x400 :
					pl_char_set( w, 2, 24 ) ;
					break ;
				}
			}
		}
		else {
			w->yoke_ng_flag = 1 ;
			PL06_LW( w )->keep_flag = 1 ;
			if( ( PL06_LW( w )->punch_on & 0x100 ) == 0x100 ){
				w->timer0 = 16 ;
				PL06_LW( w )->slap_btn = 0x100 ;
			}
			if( ( PL06_LW( w )->punch_on & 0x200 ) == 0x200 ){
				w->timer0 = 14 ;
				PL06_LW( w )->slap_btn = 0x200 ;
			}
			if( ( PL06_LW( w )->punch_on & 0x400 ) == 0x400 ){
				w->timer0 = 12 ;
				PL06_LW( w )->slap_btn = 0x400 ;
			}
		}
		if( w->cg_end_flag < 0 && PL06_LW( w )->keep_flag ){
			PL06_LW( w )->keep_flag = 0 ;
			switch( PL06_LW( w )->slap_btn ){
			case 0x100 :
				pl_char_set( w, 2, 19 ) ;
				break ;
			case 0x200 :
				pl_char_set( w, 2, 20 ) ;
				break ;
			case 0x400 :
				pl_char_set( w, 2, 21 ) ;
				break ;
			}
		}
	}
}

static void pl06_harite3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_crouch_set( w ) ;
}

/* the Oni-Musou: a rush of headbutts and slaps */
static void pl06_onimusou( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl06_onimusou0,
		pl06_onimusou1,
		pl06_onimusou2,
		pl06_onimusou3,
		pl06_onimusou4,
		pl06_onimusou5,
		pl06_onimusou6,
		pl06_onimusou7,
		pl06_onimusou8,
		pl06_onimusou9,
		pl06_onimusou10,
		pl06_onimusou11,
		pl06_onimusou12,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl06_onimusou0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_spd_clear( w ) ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x80000 ;
		break ;
	case 1 :
		w->rate_x = 0xa0000 ;
		break ;
	case 2 :
		w->rate_x = 0xa0000 ;
		break ;
	}
	w->rate_gx = 0 ;
	pl_spd_dir_set( w ) ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 33 ) ;
	pl_sound_set( w, 28 ) ;
}

static void pl06_onimusou1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 13, 90 ) ;
	}
	pl_char_move( w ) ;
}

static void pl06_onimusou2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
		pl_sound_set( w, 29 ) ;
	}
}

static void pl06_onimusou3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		shl06_musou_set( w ) ;
		switch( w->atck_level ){
		case 0 :
			PL06_LW( w )->move_timer = 20 ;
			break ;
		case 1 :
			PL06_LW( w )->move_timer = 40 ;
			break ;
		case 2 :
			PL06_LW( w )->move_timer = 40 ;
			break ;
		}
	}
}

/* the headbutt's flight: on till it hits, reaches the opponent, or its time is up */
static void pl06_onimusou4( PLAYER_WORK *w )
{
	pl_move_x( w ) ;
	if( !w->att_hit_ok ){
		if( w->kabe_flag - w->rl_flag == 1 ) goto next ;
		if( !w->push_flag ){
			PL06_LW( w )->move_timer -- ;
			if( PL06_LW( w )->move_timer ) return ;
		}
next :
		w->routine_3 ++ ;
	}
	else {
		w->routine_3 ++ ;
		w->att_hit_ok = 0 ;
	}
}

static void pl06_onimusou5( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[] = { -0x80000, -0x90000, -0xa0000 } ;

	pl_char_move( w ) ;
	if( w->cg_type == 1 ) pl_move_x( w ) ;
	else {
		if( w->cg_type == 2 ){
			w->cg_type = 0 ;
			if( w->rl_flag ) w->xyz.x.w.h += 16 ;
			else w->xyz.x.w.h -= 16 ;
		}
		if( w->cg_end_flag < 0 ){
			w->routine_3 ++ ;
			w->att_hit_ok = 0 ;
			w->rate_x = spd_tbl[w->atck_level] ;
			if( w->rl_flag ) w->rate_x = -w->rate_x ;
			pl_char_set( w, 2, w->atck_level + 36 ) ;
		}
	}
}

static void pl06_onimusou6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		PL06_LW( w )->move_timer = 8 ;
		shl06_musou_set( w ) ;
	}
}

static void pl06_onimusou7( PLAYER_WORK *w )
{
	pl_move_x( w ) ;
	if( w->att_hit_ok || w->kabe_flag - w->rl_flag == 1 ) goto next ;
	if( !w->push_flag ){
		PL06_LW( w )->move_timer -- ;
		if( PL06_LW( w )->move_timer ) return ;
	}
next :
	w->routine_3 ++ ;
}

/* at level 1 it ends here; the others go on to the last headbutt */
static void pl06_onimusou8( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ) pl_move_x( w ) ;
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		if( w->rl_flag ) w->xyz.x.w.h += 16 ;
		else w->xyz.x.w.h -= 16 ;
	}
	if( w->cg_end_flag < 0 ){
		switch( w->atck_level ){
		case 0 :
			pl_crouch_set( w ) ;
			break ;
		case 1 :
			w->routine_3 ++ ;
			w->routine_3 ++ ;
			w->att_hit_ok = 0 ;
			w->rate_x = 0x90000 ;
			w->rate_gx = 0 ;
			pl_char_set( w, 2, 39 ) ;
			return ;
		default :
			w->routine_3 ++ ;
			w->att_hit_ok = 0 ;
			w->rate_x = 0xa0000 ;
			w->rate_gx = -0x8000 ;
			pl_char_set( w, 2, 40 ) ;
			break ;
		}
	}
}

static void pl06_onimusou9( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->rate_x > 0 ) pl_move_x_dir( w ) ;
	else pl_spd_x_clear( w ) ;
	if( w->cg_end_flag < 0 ) pl_crouch_set( w ) ;
}

static void pl06_onimusou10( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		PL06_LW( w )->move_timer = 8 ;
		shl06_musou_set( w ) ;
	}
}

static void pl06_onimusou11( PLAYER_WORK *w )
{
	pl_move_x_dir( w ) ;
	if( w->att_hit_ok || w->kabe_flag - w->rl_flag == 1 ) goto next ;
	if( !w->push_flag ){
		PL06_LW( w )->move_timer -- ;
		if( PL06_LW( w )->move_timer ) return ;
	}
next :
	w->routine_3 ++ ;
}

static void pl06_onimusou12( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		if( w->rl_flag ) w->xyz.x.w.h += 16 ;
		else w->xyz.x.w.h -= 16 ;
	}
	if( w->cg_end_flag < 0 ) pl_crouch_set( w ) ;
}

/* the Oicho Throw: a grab, then he carries the opponent up and slams it down */
static void pl06_oicho( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl06_oicho0,
		pl06_oicho1,
		pl_sp_end,
		pl06_oicho3,
		pl06_oicho4,
		pl06_oicho5,
		pl06_oicho6,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl06_oicho0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	pl_char_set( w, 2, 3 ) ;
}

/* the grab: on to the throw if it holds, or the miss */
static void pl06_oicho1( PLAYER_WORK *w )
{
	if( w->cg_end_flag >= 0 ) pl_char_move( w ) ;
	else {
		if( pl_catch_ck( w, w->atck_level + 85 ) == 1 ){
			pl_atck_gauge_add( w, 4 ) ;
			pl_catch_em_set( w ) ;
			pl_catch_voice_set( w ) ;
			w->routine_3 = 3 ;
			pl_char_set( w, 2, 7 ) ;
			pl_catch_move( w ) ;
		}
		else {
			w->routine_3 ++ ;
			pl_char_set( w, 2, 4 ) ;
		}
	}
}

static void pl06_oicho3( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	pl_catch_move( w ) ;
	if( w->cg_type < 0 ){
		w->cg_type = 0 ;
		pl_catch_hit_set( w, w->atck_level + 97 ) ;
		pl_se_set( w, 50 ) ;
		pl_se52_set( w ) ;
		ef_slam_set( w, -80, 0 ) ;
		em->rate_x = 0x40000 ;
		em->rate_gx = -0x6000 ;
		em->rate_y = 0x20000 ;
		em->rate_gy = -0xc000 ;
		pl_spd_dir_set( em ) ;
	}
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->rate_x = 0x20000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x80000 ;
		w->rate_gy = -0x8000 ;
		pl_spd_dir_set( w ) ;
	}
}

static void pl06_oicho4( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	pl_move( w ) ;
	pl_move( em ) ;
	if( em->rate_y < 0 && pl_land_ck( em ) == 1 ) pl_spd_clear( em ) ;
	if( w->rate_y < 0 && w->ground_y + 8 >= w->xyz.y.w.h ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->xyz.y.w.h += 8 ;
		pl_char_set( w, 2, 45 ) ;
		pl_catch_hit_set( w, w->atck_level + 137 ) ;
		pl_se53_set( w ) ;
		ef_slam_set( w, -80, 0 ) ;
	}
}

static void pl06_oicho5( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		em->lying_flag = 1 ;
		w->cg_type = 0 ;
		if( w->rl_flag ) w->xyz.x.w.h += 80 ;
		else w->xyz.x.w.h -= 80 ;
		w->rate_x = 0x20000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x80000 ;
		w->rate_gy = -0x8000 ;
		pl_spd_dir_set( w ) ;
		pl_catch_set( w, w->atck_level + 85 ) ;
	}
}

static void pl06_oicho6( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_se_set( w ) ;
		pl_nml_set( w ) ;
	}
	else pl_char_move( w ) ;
}

/* the 720's super, a grab and a fall onto the opponent; its voices are one of three chosen at its start */
static void pl06_orochi( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl06_orochi0,
		pl06_orochi1,
		pl06_orochi2,
		pl06_orochi3,
		pl_sp_end,
		pl06_orochi5,
		pl06_orochi6,
		pl06_orochi7,
		pl06_orochi8,
		pl06_orochi9,
		pl06_orochi10,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl06_orochi0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->atck_level = 2 ;
	w->timer1 = random() & 3 ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 29 ) ;
	pl_sound_set( w, 27 ) ;
}

static void pl06_orochi1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -71, 66 ) ;
	}
}

static void pl06_orochi2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
		pl_char_set( w, 2, 3 ) ;
	}
}

static void pl06_orochi3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		if( pl_catch_ck( w, 70 ) == 1 ){
			pl_catch_em_set( w ) ;
			pl_catch_voice_set( w ) ;
			w->routine_3 = 5 ;
			pl_char_set( w, 2, 30 ) ;
			pl_catch_move( w ) ;
		}
		else {
			w->routine_3 ++ ;
			pl_char_set( w, 2, 4 ) ;
		}
	}
}

static void pl06_orochi5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_catch_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		pl_catch_hit_set( w, 71 ) ;
		switch( w->timer1 ){
		case 0 :
			pl_sound_set( w, 30 ) ;
			break ;
		case 1 :
			pl_sound_set( w, 31 ) ;
			break ;
		default :
			pl_sound_set( w, 33 ) ;
			break ;
		}
		pl_se52_set( w ) ;
		ef_slam_set( w, -80, 0 ) ;
	}
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = 0x10000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x40000 ;
		w->rate_gy = -0x4000 ;
		pl_spd_dir_set( w ) ;
	}
}

static void pl06_orochi6( PLAYER_WORK *w )
{
	pl_move( w ) ;
	pl_catch_move( w ) ;
	if( !w->cg_prm ) pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_prm = 0 ;
		if( w->rl_flag ){
			/* nothing here for either side */
		}
	}
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_catch_hit_set( w, 125 ) ;
		pl_se52_set( w ) ;
		ef_slam_set( w, -80, 0 ) ;
		switch( w->timer1 ){
		case 0 :
			pl_sound_set( w, 25 ) ;
			break ;
		case 1 :
			break ;
		default :
			pl_sound_set( w, 34 ) ;
			break ;
		}
	}
}

static void pl06_orochi7( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	pl_catch_move( w ) ;
	if( w->cg_type == 4 ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = 0x20000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0xc0000 ;
		w->rate_gy = -0xc000 ;
		pl_spd_dir_set( w ) ;
		em->rate_x = 0x40000 ;
		em->rate_gx = -0x6000 ;
		em->rate_y = 0x20000 ;
		em->rate_gy = -0xc000 ;
		if( w->rl_flag ){
			em->rate_x = -em->rate_x ;
			em->rate_gx = -em->rate_gx ;
		}
	}
}

static void pl06_orochi8( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_move( w ) ;
	pl_move( em ) ;
	pl_char_move( w ) ;
	if( em->xyz.y.w.h < em->ground_y + 40 ) pl_spd_clear( em ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->xyz.y.w.h += 8 ;
		pl_char_set( w, 2, 45 ) ;
		pl_catch_hit_set( w, 72 ) ;
		switch( w->timer1 ){
		case 0 :
			pl_sound_set( w, 26 ) ;
			break ;
		case 1 :
			pl_sound_set( w, 32 ) ;
			break ;
		default :
			break ;
		}
		pl_se5_set( em ) ;
		pl_se53_set( w ) ;
		ef_slam_set( w, -64, 0 ) ;
	}
}

static void pl06_orochi9( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		em->lying_flag = 1 ;
		pl_catch_set( w, 70 ) ;
		if( !w->rl_flag ) w->xyz.x.w.h -= 80 ;
		else w->xyz.x.w.h += 80 ;
		w->rate_x = -0x20000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x80000 ;
		w->rate_gy = -0x8000 ;
		if( w->rl_flag ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

static void pl06_orochi10( PLAYER_WORK *w )
{
	pl_move( w ) ;
	pl_char_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_se_set( w ) ;
		pl_nml_set( w ) ;
	}
}

/* the EX move */
static void pl06_ex( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl06_ex0,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl06_ex0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 31 ) ;
}

/****************************************************************/
/*			The throws											*/
/****************************************************************/
void pl06_catch( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl06_catch0,
		pl06_catch1,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

/* the throw chosen: 0 the throw behind, 1 the hold */
static void pl06_catch0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL06_LW( w )->throw_step = 0 ;
	if( !w->catch_pk ){
		w->rl_flag ^= 1 ;
		w->rl_waza ^= 1 ;
		w->type = 0 ;
		pl_char_set( w, 2, 0 ) ;
	}
	else {
		w->type = 1 ;
		pl_char_set( w, 2, 1 ) ;
		w->timer = 180 ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
	}
}

/* the throw's steps, passed his own work */
static void pl06_catch1( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w, PL06_LOCAL *lw ) = {
		pl06_catch_n0,
		pl06_catch_n1,
	} ;

	tbl[w->type]( w, PL06_LW( w ) ) ;
}

/* the throw behind */
static void pl06_catch_n0( PLAYER_WORK *w, PL06_LOCAL *lw )
{
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		PL06_LW( w )->throw_step ++ ;
		pl_catch_set( w, 76 ) ;
	}
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		w->rl_flag ^= 1 ;
		w->rl_waza ^= 1 ;
	}
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

/* the hold: the slaps till it breaks free, then the throw */
static void pl06_catch_n1( PLAYER_WORK *w, PL06_LOCAL *lw )
{
	static void ( *tbl[] )( PLAYER_WORK *w, PL06_LOCAL *lw ) = {
		pl06_catch_n1_0,
		pl06_catch_n1_1,
	} ;

	tbl[PL06_LW( w )->throw_step]( w, PL06_LW( w ) ) ;
}

static void pl06_catch_n1_0( PLAYER_WORK *w, PL06_LOCAL *lw )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		pl_se19_set( em ) ;
		if( !w->timer0 ){
			w->timer0 = 1 ;
			pl_catch_hold_hit_set( w, 89 ) ;
			ef_at_set( w, -40, 88 ) ;
		}
		else {
			pl_catch_hold_hit_set( w, 94 ) ;
			ef_at_set( w, -40, 88 ) ;
		}
		if( em->vitality <= 0 || w->timer1 != 0 ){
			PL06_LW( w )->throw_step ++ ;
			pl_char_set( w, 2, 2 ) ;
			return ;
		}
	}
	pl_catch_renda_move( w ) ;
	if( pl_catch_escape_ck( w, em ) == 1 ) w->timer1 = 1 ;
}

static void pl06_catch_n1_1( PLAYER_WORK *w, PL06_LOCAL *lw )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		pl_se19_set( em ) ;
		pl_catch_set( w, 133 ) ;
		ef_at_set( w, -40, 88 ) ;
	}
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}
