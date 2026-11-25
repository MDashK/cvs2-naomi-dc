/* Vega (character 08): his win poses, entrances, normal attacks, special moves and super combos, each a
   run of steps by routine_3 from the tables the shared player code calls. His claw and mask can be lost. */
#include "player.h"
#include "pl08_def.h"

static void pl08_t3_0( PLAYER_WORK *w ) ;
static void pl08_t3_1( PLAYER_WORK *w ) ;
static void pl08_t3_2( PLAYER_WORK *w ) ;
static void pl08_win_0( PLAYER_WORK *w ) ;
static void pl08_win_3( PLAYER_WORK *w ) ;
static void pl08_win_4( PLAYER_WORK *w ) ;
static void pl08_win3_0( PLAYER_WORK *w ) ;
static void pl08_win3_1( PLAYER_WORK *w ) ;
static void pl08_win3_2( PLAYER_WORK *w ) ;
static void pl08_win3_3( PLAYER_WORK *w ) ;
static void pl08_appear_0( PLAYER_WORK *w ) ;
void pl08_appear_1( PLAYER_WORK *w ) ;
static void pl08_appear1_0( PLAYER_WORK *w ) ;
static void pl08_appear1_1( PLAYER_WORK *w ) ;
static void pl08_appear1_2( PLAYER_WORK *w ) ;
static void pl08_appear1_3( PLAYER_WORK *w ) ;
static void pl08_appear0_0( PLAYER_WORK *w ) ;
static void pl08_appear0_1( PLAYER_WORK *w ) ;
static void pl08_atck_p0( PLAYER_WORK *w ) ;
static void pl08_atck_k0( PLAYER_WORK *w ) ;
static void pl08_atck_k2( PLAYER_WORK *w ) ;
static void pl08_atck_k3( PLAYER_WORK *w ) ;
static void pl08_atck_k5( PLAYER_WORK *w ) ;
static void pl08_atck_k6( PLAYER_WORK *w ) ;
static void pl08_atck_cp0( PLAYER_WORK *w ) ;
static void pl08_atck_ck0( PLAYER_WORK *w ) ;
static void pl08_atck_ck2( PLAYER_WORK *w ) ;
int pl08_ex_ck( PLAYER_WORK *w ) ;
static int bloody_ck( PLAYER_WORK *w ) ;
static int izuna_ck( PLAYER_WORK *w ) ;
static int mirage_ck( PLAYER_WORK *w ) ;
static int barcelona_ck( PLAYER_WORK *w ) ;
static int highclaw_ck( PLAYER_WORK *w ) ;
static int crystal_ck( PLAYER_WORK *w ) ;
static int terror_ck( PLAYER_WORK *w ) ;
static int chouhatsu_ck( PLAYER_WORK *w ) ;
static int backslash_ck( PLAYER_WORK *w ) ;
static int sbackslash_ck( PLAYER_WORK *w ) ;
static void pl08_chouhatsu( PLAYER_WORK *w ) ;
static void pl08_crystal( PLAYER_WORK *w ) ;
static void pl08_barcelona( PLAYER_WORK *w ) ;
static void pl08_drop( PLAYER_WORK *w ) ;
static void pl08_highclaw( PLAYER_WORK *w ) ;
static void pl08_terror( PLAYER_WORK *w ) ;
static void pl08_izuna( PLAYER_WORK *w ) ;
static void pl08_sdrop( PLAYER_WORK *w ) ;
static void pl08_mirage( PLAYER_WORK *w ) ;
static void pl08_bloody( PLAYER_WORK *w ) ;
static void pl08_crystal_sa( PLAYER_WORK *w ) ;
static void pl08_backslash( PLAYER_WORK *w ) ;
static void pl08_sbackslash( PLAYER_WORK *w ) ;
static void pl08_ex( PLAYER_WORK *w ) ;
static void pl08_crouch_end( PLAYER_WORK *w ) ;
static void pl08_izuna_catch( PLAYER_WORK *w ) ;
static void pl08_wall_jump( PLAYER_WORK *w, Sint32 x ) ;
static void pl08_chouhatsu0( PLAYER_WORK *w ) ;
static void pl08_crystal0( PLAYER_WORK *w ) ;
static void pl08_crystal1( PLAYER_WORK *w ) ;
static void pl08_crystal2( PLAYER_WORK *w ) ;
static void pl08_barcelona0( PLAYER_WORK *w ) ;
static void pl08_barcelona1( PLAYER_WORK *w ) ;
static void pl08_wall_l( PLAYER_WORK *w ) ;
static void pl08_wall_r( PLAYER_WORK *w ) ;
static void pl08_barcelona2( PLAYER_WORK *w ) ;
static void pl08_barcelona3( PLAYER_WORK *w ) ;
static void pl08_barcelona4( PLAYER_WORK *w ) ;
static void pl08_barcelona5( PLAYER_WORK *w ) ;
static void pl08_barcelona6( PLAYER_WORK *w ) ;
static void pl08_barcelona7( PLAYER_WORK *w ) ;
static void pl08_barcelona8( PLAYER_WORK *w ) ;
static void pl08_barcelona9( PLAYER_WORK *w ) ;
static void pl08_barcelona_land( PLAYER_WORK *w ) ;
static void pl08_barcelona_catch( PLAYER_WORK *w ) ;
static void pl08_barcelona_claw( PLAYER_WORK *w ) ;
static void pl08_barcelona_steer( PLAYER_WORK *w ) ;
static void pl08_drop0( PLAYER_WORK *w ) ;
static void pl08_drop1( PLAYER_WORK *w ) ;
static void pl08_drop2( PLAYER_WORK *w ) ;
static void pl08_drop3( PLAYER_WORK *w ) ;
static void pl08_drop4( PLAYER_WORK *w ) ;
static void pl08_drop5( PLAYER_WORK *w ) ;
static void pl08_highclaw4( PLAYER_WORK *w ) ;
static void pl08_highclaw5( PLAYER_WORK *w ) ;
static void pl08_highclaw6( PLAYER_WORK *w ) ;
static void pl08_terror0( PLAYER_WORK *w ) ;
static void pl08_terror1( PLAYER_WORK *w ) ;
static void pl08_terror2( PLAYER_WORK *w ) ;
static void pl08_izuna0( PLAYER_WORK *w ) ;
static void pl08_izuna1( PLAYER_WORK *w ) ;
static void pl08_izuna2( PLAYER_WORK *w ) ;
static void pl08_izuna3( PLAYER_WORK *w ) ;
static void pl08_izuna4( PLAYER_WORK *w ) ;
static void pl08_izuna5( PLAYER_WORK *w ) ;
static void pl08_izuna6( PLAYER_WORK *w ) ;
static void pl08_izuna7( PLAYER_WORK *w ) ;
static void pl08_izuna8( PLAYER_WORK *w ) ;
static void pl08_izuna_land( PLAYER_WORK *w ) ;
static void pl08_izuna_claw( PLAYER_WORK *w ) ;
static void pl08_sdrop0( PLAYER_WORK *w ) ;
static void pl08_sdrop1( PLAYER_WORK *w ) ;
static void pl08_sdrop2( PLAYER_WORK *w ) ;
static void pl08_sdrop3( PLAYER_WORK *w ) ;
static void pl08_sdrop4( PLAYER_WORK *w ) ;
static void pl08_sdrop5( PLAYER_WORK *w ) ;
static void pl08_sdrop6( PLAYER_WORK *w ) ;
static void pl08_sdrop7( PLAYER_WORK *w ) ;
static void pl08_sdrop8( PLAYER_WORK *w ) ;
static void pl08_sdrop9( PLAYER_WORK *w ) ;
static void pl08_sdrop10( PLAYER_WORK *w ) ;
static void pl08_sdrop11( PLAYER_WORK *w ) ;
static void pl08_sdrop13( PLAYER_WORK *w ) ;
static void pl08_sdrop14( PLAYER_WORK *w ) ;
static void pl08_mirage0( PLAYER_WORK *w ) ;
static void pl08_mirage1( PLAYER_WORK *w ) ;
static void pl08_mirage2( PLAYER_WORK *w ) ;
static void pl08_mirage3( PLAYER_WORK *w ) ;
static void pl08_mirage4( PLAYER_WORK *w ) ;
static void pl08_bloody0( PLAYER_WORK *w ) ;
static void pl08_bloody1( PLAYER_WORK *w ) ;
static void pl08_bloody2( PLAYER_WORK *w ) ;
static void pl08_bloody3( PLAYER_WORK *w ) ;
static void pl08_bloody4( PLAYER_WORK *w ) ;
static void pl08_bloody5( PLAYER_WORK *w ) ;
static void pl08_bloody6( PLAYER_WORK *w ) ;
static void pl08_crystal_sa0( PLAYER_WORK *w ) ;
static void pl08_crystal_sa1( PLAYER_WORK *w ) ;
static void pl08_crystal_sa2( PLAYER_WORK *w ) ;
static void pl08_crystal_sa3( PLAYER_WORK *w ) ;
static void pl08_crystal_sa4( PLAYER_WORK *w ) ;
static void pl08_crystal_sa5( PLAYER_WORK *w ) ;
static void pl08_crystal_sa6( PLAYER_WORK *w ) ;
static void pl08_crystal_sa7( PLAYER_WORK *w ) ;
static void pl08_backslash0( PLAYER_WORK *w ) ;
static void pl08_backslash1( PLAYER_WORK *w ) ;
static void pl08_backslash2( PLAYER_WORK *w ) ;
static void pl08_backslash3( PLAYER_WORK *w ) ;
static void pl08_backslash4( PLAYER_WORK *w ) ;
static void pl08_backslash5( PLAYER_WORK *w ) ;
static void pl08_sbackslash0( PLAYER_WORK *w ) ;
static void pl08_sbackslash1( PLAYER_WORK *w ) ;
static void pl08_sbackslash2( PLAYER_WORK *w ) ;
static void pl08_ex0( PLAYER_WORK *w ) ;
static void pl08_ex1( PLAYER_WORK *w ) ;
static void pl08_ex2( PLAYER_WORK *w ) ;
static void pl08_catch0( PLAYER_WORK *w ) ;
static void pl08_catch1( PLAYER_WORK *w ) ;
static void pl08_ncatch0( PLAYER_WORK *w ) ;
static void pl08_ncatch0_0( PLAYER_WORK *w ) ;
static void pl08_ncatch0_1( PLAYER_WORK *w ) ;
static void pl08_jcatch0( PLAYER_WORK *w ) ;
static void pl08_jcatch0_0( PLAYER_WORK *w ) ;
static void pl08_jcatch0_1( PLAYER_WORK *w ) ;
static void pl08_jcatch1( PLAYER_WORK *w ) ;
static void pl08_jcatch1_0( PLAYER_WORK *w ) ;
static void pl08_jcatch1_1( PLAYER_WORK *w ) ;
static void pl08_ncatch1( PLAYER_WORK *w ) ;
static void pl08_ncatch1_0( PLAYER_WORK *w ) ;

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl08_t3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl08_t3_0,
		pl08_t3_1,
		pl08_t3_2,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl08_t3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

/* chooses the pose: one by chance, the second only with his mask on, or the one for a fifth */
static void pl08_t3_1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( !Sys->slow_cnt ){
		w->routine_3 ++ ;
		PL08_LW( w )->pose_step = 0 ;
		if( em->pl_sex == 1 ){
			w->type = 4 ;
			return ;
		}
		w->type = random() & 3 ;
		if( w->type == 2 && PL08_LW( w )->mask_flag == 0 ) w->type = 1 ;
		if( w->type == 1 ) shl08_win_ef_set( w ) ;
	}
}

static void pl08_t3_2( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl08_win_0,
		pl08_win_0,
		pl08_win_0,
		pl08_win_3,
		pl08_win_4,
	} ;

	tbl[w->type]( w ) ;
}

static void pl08_win_0( PLAYER_WORK *w )
{
	if( !PL08_LW( w )->pose_step ){
		pl_char_set( w, 0, w->type + 44 ) ;
		PL08_LW( w )->pose_step ++ ;
	}
	else pl_act_end( w ) ;
}

/* the fourth: he leaps at the place the opponent fell */
static void pl08_win_3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl08_win3_0,
		pl08_win3_1,
		pl08_win3_2,
		pl08_win3_3,
	} ;

	tbl[PL08_LW( w )->pose_step]( w ) ;
}

static void pl08_win3_0( PLAYER_WORK *w )
{
	PL08_LW( w )->pose_step ++ ;
	pl_char_set( w, 0, 47 ) ;
}

static void pl08_win3_1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	Sint32 dx ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		PL08_LW( w )->pose_step ++ ;
		dx = em->xyz.x.w.h - w->xyz.x.w.h ;
		dx = dx * 0x8000 ;
		dx = dx / 50 ;
		w->rate_x = dx ;
		w->rate_gx = 0 ;
		w->rate_y = 0x80000 ;
		w->rate_gy = -0x5000 ;
	}
}

static void pl08_win3_2( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( !w->cg_type ) pl_char_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_se_set( w ) ;
		PL08_LW( w )->pose_step ++ ;
	}
}

static void pl08_win3_3( PLAYER_WORK *w )
{
	pl_act_end( w ) ;
}

static void pl08_win_4( PLAYER_WORK *w )
{
	if( !PL08_LW( w )->pose_step ){
		pl_char_set( w, 0, 48 ) ;
		PL08_LW( w )->pose_step ++ ;
	}
	else {
		pl_act_end( w ) ;
		if( w->cg_type ){
			w->cg_type = 0 ;
			shl08_ef_set( w, 0, 0 ) ;
		}
	}
}

/****************************************************************/
/*			His effects											*/
/****************************************************************/
void pl08_ef_set( PLAYER_WORK *w )
{
	PL08_LW( w )->claw_flag = 1 ;
	PL08_LW( w )->mask_flag = 1 ;
	w->blade_flag = 1 ;
	shl08_mask_init( w ) ;
	shl08_ef_init( w ) ;
}

/****************************************************************/
/*			The entrances										*/
/****************************************************************/
void pl08_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl08_appear_0,
		pl08_appear_1,
	} ;

	tbl[w->routine_3]( w ) ;
}

/* chooses the entrance by the opponent */
static void pl08_appear_0( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	w->routine_3 ++ ;
	PL08_LW( w )->pose_step = 0 ;
	if( em->pl_sex == 1 ){
		w->type = 1 ;
		pl08_appear_1( w ) ;
		return ;
	}
	if( em->pl_type == PL_VEGA || em->pl_type == PL_BISON || em->pl_type == PL_BENIMARU || em->pl_type == PL_KYOSUKE ){
		w->type = 2 ;
		pl08_appear_1( w ) ;
		return ;
	}
	if( em->pl_type == PL_ZANGIEF || em->pl_type == PL_DHALSIM || em->pl_type == PL_HONDA || em->pl_type == PL_BLANKA
	 || em->pl_type == PL_BALROG || em->pl_type == PL_YAMAZAKI || em->pl_type == PL_RAIDEN || em->pl_type == PL_CHANG ){
		w->type = 3 ;
		pl08_appear_1( w ) ;
		return ;
	}
	if( w->pl_index == Sys->winner ){
		pl_nml_set( w ) ;
		return ;
	}
	w->type = 0 ;
	pl08_appear_1( w ) ;
}

void pl08_appear_1( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl08_appear1_0,
		pl08_appear1_1,
		pl08_appear1_2,
		pl08_appear1_3,
	} ;

	tbl[w->type]( w ) ;
}

static void pl08_appear1_0( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl08_appear0_0,
		pl08_appear0_1,
		pl_sp_end,
	} ;

	tbl[PL08_LW( w )->pose_step]( w ) ;
}

static void pl08_appear0_0( PLAYER_WORK *w )
{
	PL08_LW( w )->pose_step ++ ;
	pl_char_set( w, 0, 36 ) ;
}

static void pl08_appear0_1( PLAYER_WORK *w )
{
	if( Sys->move_stop ) return ;
	PL08_LW( w )->pose_step ++ ;
	shl08_ef_set( w, 1, 0 ) ;
}

static void pl08_appear1_1( PLAYER_WORK *w )
{
	if( !PL08_LW( w )->pose_step ){
		pl_char_move( w ) ;
		if( Sys->move_stop ) return ;
		PL08_LW( w )->pose_step ++ ;
		pl_char_set( w, 0, 80 ) ;
	}
	else pl_sp_end( w ) ;
}

static void pl08_appear1_2( PLAYER_WORK *w )
{
	if( !PL08_LW( w )->pose_step ){
		pl_char_move( w ) ;
		if( Sys->move_stop ) return ;
		PL08_LW( w )->pose_step ++ ;
		pl_char_set( w, 0, 81 ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_type ){
			w->cg_type = 0 ;
			shl08_ef_set( w, 0, 0 ) ;
		}
		if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	}
}

static void pl08_appear1_3( PLAYER_WORK *w )
{
	if( !PL08_LW( w )->pose_step ){
		PL08_LW( w )->pose_step ++ ;
		pl_char_set( w, 0, 82 ) ;
	}
	else if( !Sys->move_stop ) pl_sp_end( w ) ;
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl08_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl08_atck_p0,
		pl_atck_wait,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl08_atck_k0,
		pl_atck_wait,
		pl08_atck_k2,
		pl08_atck_k3,
		pl_sp_end,
		pl08_atck_k5,
		pl08_atck_k6,
		pl_sp_end,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl08_atck_cp0,
		pl_atck_wait,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl08_atck_ck0,
		pl_atck_wait,
		pl08_atck_ck2,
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

/* the punches, near and far; the light ones are others without his claw */
static void pl08_atck_p0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_dist < 32 ){
			no = 0 ;
			if( PL08_LW( w )->claw_flag == 0 ) no = 32 ;
		}
		else {
			no = 1 ;
			if( PL08_LW( w )->claw_flag == 0 ) no = 33 ;
		}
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

/* the kicks, near and far; forward with the middle or heavy, he flips */
static void pl08_atck_k0( PLAYER_WORK *w )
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
			no = 31 ;
		}
		else if( w->em_dist < 48 ) no = 8 ;
		else no = 9 ;
		break ;
	case 2 :
		if( w->atck_sw & KEY_FORWARD ){
			w->routine_3 = 5 ;
			no = 30 ;
		}
		else {
			w->routine_3 = 2 ;
			if( w->em_dist < 52 ) no = 10 ;
			else no = 11 ;
		}
		break ;
	}
	pl_atck_set( w, no ) ;
}

static void pl08_atck_k2( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->jump_flag = 1 ;
		w->rate_x = 0x20000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x60000 ;
		w->rate_gy = -0xa800 ;
		pl_spd_dir_set( w ) ;
	}
	pl_atck_wait( w ) ;
}

static void pl08_atck_k3( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		w->cg_ctr = 1 ;
	}
	if( !w->cg_type ) pl_char_move( w ) ;
}

static void pl08_atck_k5( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->jump_flag = 1 ;
		w->rate_x = 0x50000 ;
		w->rate_gx = -0x1000 ;
		w->rate_y = 0x2e000 ;
		w->rate_gy = -0x5400 ;
		pl_spd_dir_set( w ) ;
		if( !w->rl_flag ) w->xyz.x.w.h -= 24 ;
		else w->xyz.x.w.h += 24 ;
	}
}

static void pl08_atck_k6( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( !w->cg_type ) pl_char_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
}

/* the crouching punches; the light one is another without his claw */
static void pl08_atck_cp0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( !PL08_LW( w )->claw_flag ) pl_atck_set( w, 34 ) ;
		else pl_atck_set( w, 12 ) ;
		break ;
	case 1 :
		pl_atck_set( w, 13 ) ;
		break ;
	case 2 :
		pl_atck_set( w, 14 ) ;
		break ;
	}
}

/* the crouching kicks; the heavy one slides him on */
static void pl08_atck_ck0( PLAYER_WORK *w )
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
		w->rate_x = 0x80000 ;
		w->rate_gx = -0x2000 ;
		pl_atck_set( w, 17 ) ;
		break ;
	}
}

static void pl08_atck_ck2( PLAYER_WORK *w )
{
	pl_atck_wait( w ) ;
	if( w->cg_type && w->rate_x > 0 ) pl_move_x_dir( w ) ;
}

/****************************************************************/
/*			The attacks in the air								*/
/****************************************************************/
void pl08_jatck( PLAYER_WORK *w )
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
void pl08_com_ck( PLAYER_WORK *w )
{
	if( bloody_ck( w ) ) return ;
	if( izuna_ck( w ) ) return ;
	if( mirage_ck( w ) ) return ;
	if( barcelona_ck( w ) ) return ;
	if( highclaw_ck( w ) ) return ;
	if( crystal_ck( w ) ) return ;
	if( terror_ck( w ) ) return ;
	if( chouhatsu_ck( w ) ) return ;
	if( backslash_ck( w ) ) return ;
	if( sbackslash_ck( w ) ) return ;
	if( pl08_ex_ck( w ) ) return ;
}

int pl08_ex_ck( PLAYER_WORK *w )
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

/* the Bloody High Claw, a level 3 only: back held, then forward, back, forward and a punch */
static int bloody_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[9] ;

	if( !w->blade_flag ) return 0 ;
	if( com_tame4646p( w, cw ) == 1 ){
		if( pl_gauge3_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
			pl_sa_set( w ) ;
			w->pl_sp_kind = 9 ;
			w->rl_flag = w->rl_waza ;
			w->atck_flag = 1 ;
			w->atck_level = 2 ;
			pl_sa3_start( w ) ;
			return 1 ;
		}
	}
	return 0 ;
}

/* the Rolling Izuna Drop: down-back held, down-forward, down-back, up and a kick */
static int izuna_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( com_tame1318k( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Scarlet Mirage: back held, then forward, back, forward and a kick */
static int mirage_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[8] ;

	if( com_tame4646k( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Flying Barcelona Attack: down held, then up and a kick */
static int barcelona_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( com_tame28k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Sky High Claw: down held, then up and a punch */
static int highclaw_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( com_tame28p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Rolling Crystal Flash: back held, then forward and a punch */
static int crystal_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( com_tame46p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the Scarlet Terror: down-back held, then forward and a kick */
static int terror_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( com_tame16k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int chouhatsu_ck( PLAYER_WORK *w )
{
	if( com_start( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->atck_flag = 0 ;
		w->rl_flag = w->rl_waza ;
		return 1 ;
	}
	return 0 ;
}

/* the Back Slash, two punches together */
static int backslash_ck( PLAYER_WORK *w )
{
	if( com_pp( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 11 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 0 ;
		return 1 ;
	}
	return 0 ;
}

/* the Short Back Slash, two kicks together */
static int sbackslash_ck( PLAYER_WORK *w )
{
	if( com_kk( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 12 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 0 ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			Which moves can be cancelled into a super combo		*/
/****************************************************************/
int pl08_cancel_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 0 :
	case 2 :
	case 3 :
	case 4 :
	case 11 :
	case 12 :
		w->atck_flag = 0 ;
	case 1 :
	case 5 :
		return 1 ;
	case 10 :
		break ;
	case 13 :
		w->pl_sp_kind = 7 ;
	case 6 :
	case 7 :
		w->atck_flag = 0 ;
	case 8 :
		if( w->jump_flag == 0 ) return pl_gauge_cancel_ck( w ) ;
		break ;
	case 9 :
#ifdef CVS2_REV2
		if( w->jump_flag == 0 && w->blade_flag ) return pl_gauge3_cancel_ck( w ) ;
#else
		if( w->jump_flag == 0 ) return pl_gauge3_cancel_ck( w ) ;
#endif
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl08_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl08_chouhatsu,
		pl08_crystal,
		pl08_barcelona,
		pl08_drop,
		pl08_highclaw,
		pl08_terror,
		pl08_izuna,
		pl08_sdrop,
		pl08_mirage,
		pl08_bloody,
		pl08_crystal_sa,
		pl08_backslash,
		pl08_sbackslash,
		pl08_barcelona,
		pl08_ex,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/* the taunt */
static void pl08_chouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl08_chouhatsu0,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl08_chouhatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
	pl_chouhatsu_set( w ) ;
	pl_char_set( w, 2, 0 ) ;
}

/* the Rolling Crystal Flash: he rolls forward in hops, more by the punch's strength */
static void pl08_crystal( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl08_crystal0,
		pl08_crystal1,
		pl08_crystal2,
		pl08_crouch_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl08_crystal0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->stand_flag = 0 ;
	w->timer1 = w->atck_level ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 1 ) ;
}

static void pl08_crystal1( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = 0x50000 ;
		w->rate_y = 0x80000 ;
		w->rate_gx = 0 ;
		w->rate_gy = -0x10000 ;
		pl_spd_dir_set( w ) ;
	}
	pl_char_move( w ) ;
}

/* a hop lands: another, till the count is out */
static void pl08_crystal2( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		pl_jump_move( w ) ;
		if( pl_land_ck( w ) != 1 ){
			pl_char_move( w ) ;
			return ;
		}
	}
	w->routine_3 = 1 ;
	if( -- w->timer1 < 0 ) w->routine_3 = 3 ;
	pl_floor_set( w ) ;
	w->jump_flag = 0 ;
	pl_land_se_set( w ) ;
	pl_land_ef_set( w, 0, 0 ) ;
	pl_char_move( w ) ;
}

/* the Flying Barcelona Attack: he leaps to a wall, then off it at the opponent, to claw or catch him */
static void pl08_barcelona( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl08_barcelona0,
		pl08_barcelona1,
		pl08_barcelona2,
		pl08_barcelona3,
		pl08_barcelona4,
		pl08_barcelona5,
		pl08_barcelona6,
		pl08_barcelona7,
		pl08_barcelona8,
		pl08_barcelona9,
	} ;

	tbl[w->routine_3]( w ) ;
}

/* also the Sky High Claw's */
static void pl08_barcelona0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->yoke_ng_flag = 1 ;
	if( w->pl_sp_kind == 2 ) pl_char_set( w, 2, 4 ) ;
	else pl_char_set( w, 2, 6 ) ;
}

/* the leap, to the wall the stick leans to, or else the nearer */
static void pl08_barcelona1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_se_set( w, 59 ) ;
		if( !w->cpu_flag && ( w->pad_sw.now & ( KEY_LEFT | KEY_RIGHT ) ) ){
			if( w->pad_sw.now & KEY_LEFT ) pl08_wall_r( w ) ;
			else pl08_wall_l( w ) ;
		}
		else if( w->xyz.x.w.h > scr_work.center_x.w.h ) pl08_wall_l( w ) ;
		else pl08_wall_r( w ) ;
	}
}

static void pl08_wall_l( PLAYER_WORK *w )
{
	Sint32 x = scr_work.center_x.l + 0x3400000 ;

	pl08_wall_jump( w, x ) ;
}

static void pl08_wall_r( PLAYER_WORK *w )
{
	Sint32 x = scr_work.center_x.l + 0x1c00000 ;

	pl08_wall_jump( w, x ) ;
}

/* the speeds to reach a wall at x */
static void pl08_wall_jump( PLAYER_WORK *w, Sint32 x )
{
	x -= w->xyz.x.l + 0x2800000 ;
	w->rate_x = x / 256 * 12 ;
	w->rate_gx = 0 ;
	w->rate_y = 0x4e666 ;
	w->rate_gy = -0x3000 ;
	if( w->rate_x < 0 ) w->rl_flag = 0 ;
	else w->rl_flag = 1 ;
}

/* in the air: down on the floor, or onto the wall it meets */
static void pl08_barcelona2( PLAYER_WORK *w )
{
	int side ;

	pl_jump_move( w ) ;
	if( w->rate_y < 0 && pl_land_ck( w ) == 1 ){
		pl_land_ef_set( w, 0, 0 ) ;
		pl_land_se_set( w ) ;
		pl_crouch_set( w ) ;
		return ;
	}
	if( pl_land_y_ck( w, -24 ) != 1 ){
		side = w->rate_x < 0 ? 1 : 2 ;
		if( w->kabe_flag == side ){
			w->routine_3 ++ ;
			w->timer = 4 ;
			w->scroll_stop = 1 ;
			pl_char_set( w, 2, 7 ) ;
		}
	}
	pl_char_move( w ) ;
}

/* on the wall */
static void pl08_barcelona3( PLAYER_WORK *w )
{
	if( w->rl_flag ) w->xyz.x.w.h = scr_work.center_x.w.h + 160 ;
	else w->xyz.x.w.h = scr_work.center_x.w.h - 160 ;
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->scroll_stop = 0 ;
		pl_se_set( w, 61 ) ;
	}
}

/* off the wall, at the opponent */
static void pl08_barcelona4( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	Sint16 dx, dy ;

	w->routine_3 ++ ;
	w->atck_flag = 1 ;
	pl_atck_gauge_add( w, 4 ) ;
	dx = ( em->xyz.x.w.h - w->xyz.x.w.h ) * 4 ;
	w->rate_x = ( dx << 16 ) / 256 ;
	dy = ( em->xyz.y.w.h - w->xyz.y.w.h ) * 6 ;
	w->rate_y = ( dy << 16 ) / 256 + 0x8c000 ;
	w->rate_gx = 0 ;
	w->rate_gy = -0x7000 ;
	w->xyz.y.w.h += 19 ;
	if( w->rate_x < 0 ) w->rl_flag = 0 ;
	else w->rl_flag = 1 ;
	pl_char_set( w, 2, 5 ) ;
}

/* falling at him: a punch claws, or catches him with the stick held; the computer's by its distance */
static void pl08_barcelona5( PLAYER_WORK *w )
{
	if( w->rate_y < 0 ){
		if( !w->cpu_flag ){
			if( w->pl_sw.on & KEY_PUNCH ){
				w->routine_3 ++ ;
				if( ( w->atck_sw & ( KEY_DOWN | KEY_FORWARD | KEY_BACK ) ) && pl_jcatch2_ck( w, 46 ) == 1 ){
					pl08_barcelona_catch( w ) ;
					return ;
				}
				pl08_barcelona_claw( w ) ;
				return ;
			}
		}
		else if( pl_jcatch2_ck( w, 46 ) == 1 ){
			pl08_barcelona_catch( w ) ;
			return ;
		}
		else if( pl_land_y_ck( w, -40 ) == 1 ){
			w->routine_3 ++ ;
			pl08_barcelona_claw( w ) ;
			return ;
		}
	}
	pl08_barcelona_steer( w ) ;
	pl_jump_move( w ) ;
	if( pl_land_y_ck( w, 32 ) == 1 ) pl08_barcelona_land( w ) ;
	else pl_char_move( w ) ;
}

static void pl08_barcelona6( PLAYER_WORK *w )
{
	pl08_barcelona_steer( w ) ;
	pl_jump_move( w ) ;
	if( pl_land_y_ck( w, 32 ) == 1 ) pl08_barcelona_land( w ) ;
	else pl_char_move( w ) ;
}

static void pl08_barcelona7( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
	}
	pl_char_move( w ) ;
}

static void pl08_barcelona8( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( w->rate_y < 0 && pl_land_y_ck( w, 32 ) == 1 ){
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		w->stand_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		w->routine_3 ++ ;
		pl_char_set( w, 2, 61 ) ;
	}
	pl_char_move( w ) ;
}

static void pl08_barcelona9( PLAYER_WORK *w )
{
	pl_sp_end( w ) ;
}

/* down without a hit: he flips back off the floor */
static void pl08_barcelona_land( PLAYER_WORK *w )
{
	w->routine_3 = 7 ;
	pl_floor_set( w ) ;
	w->jump_flag = 0 ;
	w->rate_x = -0x30000 ;
	w->rate_y = 0xc0000 ;
	w->rate_gx = 0 ;
	w->rate_gy = -0x1c000 ;
	w->rl_flag = 1 ;
	if( !w->rl_waza ){
		w->rl_flag = 0 ;
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
	pl_char_set( w, 2, 11 ) ;
	pl_land_se_set( w ) ;
	pl_land_ef_set( w, 0, 0 ) ;
}

/* the catch: the Izuna Drop, or the super's from its own Barcelona */
static void pl08_barcelona_catch( PLAYER_WORK *w )
{
	if( w->pl_sp_kind == 13 ){
		pl08_izuna_catch( w ) ;
		w->routine_3 = 13 ;
	}
	else {
		pl_sp_set( w ) ;
		w->pl_sp_kind = 3 ;
		pl_catch_em_set( w ) ;
		pl_catch_voice_set( w ) ;
	}
}

static void pl08_barcelona_claw( PLAYER_WORK *w )
{
	w->routine_3 = 6 ;
	pl_char_set( w, 2, w->atck_level + 8 ) ;
}

/* steered in x: the player's by the stick, the computer's at the opponent */
static void pl08_barcelona_steer( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->cpu_flag ){
		if( em->xyz.x.w.h - w->xyz.x.w.h > 8 ) w->xyz.x.w.h += 4 ;
		else if( em->xyz.x.w.h - w->xyz.x.w.h < 8 ) w->xyz.x.w.h -= 4 ;
	}
	else if( w->pad_sw.now & ( KEY_LEFT | KEY_RIGHT ) ){
		if( w->pad_sw.now & KEY_LEFT ) w->xyz.x.w.h -= 4 ;
		else w->xyz.x.w.h += 4 ;
	}
}

/* the Izuna Drop: the one caught in the air is carried up and slammed down */
static void pl08_drop( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl08_drop0,
		pl08_drop1,
		pl08_drop2,
		pl08_drop3,
		pl08_drop4,
		pl08_drop5,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

/* faces the way the stick leans, or else the middle; caught low, he hops first */
static void pl08_drop0( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	w->rl_flag = 0 ;
	if( !w->cpu_flag && ( w->pad_sw.now & ( KEY_LEFT | KEY_RIGHT ) ) ){
		if( w->pad_sw.now & KEY_LEFT ) w->rl_flag = 1 ;
	}
	else if( w->xyz.x.w.h > scr_work.center_x.w.h ) w->rl_flag = 1 ;
	if( pl_land_y_ck( w, -24 ) == 1 ){
		pl_floor_set( w ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		w->routine_3 = 1 ;
		w->rate_x = -0x1000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x60000 ;
		w->rate_gy = -0x8000 ;
		w->timer1 = 8 ;
	}
	pl_char_set( w, 2, 12 ) ;
}

static void pl08_drop1( PLAYER_WORK *w )
{
	if( -- w->timer1 == 0 ) w->routine_3 ++ ;
}

static void pl08_drop2( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( w->rate_y < 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl08_drop3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	w->rate_x = 0 ;
	w->rate_gx = 0 ;
	w->rate_y = 0 ;
	w->rate_gy = -0x8000 ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->xyz.y.w.h += 72 ;
	}
}

/* down: the slam */
static void pl08_drop4( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		em->down_flag = 1 ;
		pl_catch_hit_set( w, w->atck_level + 92 ) ;
		pl_se52_set( w ) ;
		pl_se5_set( em ) ;
		ef_slam_set( w, 48, 0 ) ;
	}
}

static void pl08_drop5( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( !w->cg_type ){
		w->routine_3 ++ ;
		em->down_flag = 1 ;
		pl_catch_set( w, 46 ) ;
	}
	pl_char_move( w ) ;
}

/* the Sky High Claw: he leaps to a wall as the Barcelona does, then dives off it, clawing */
static void pl08_highclaw( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl08_barcelona0,
		pl08_barcelona1,
		pl08_barcelona2,
		pl08_barcelona3,
		pl08_highclaw4,
		pl08_highclaw5,
		pl08_highclaw6,
		pl08_crouch_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

/* off the wall, by the punch's strength: its four speeds, and the height he dives to */
static void pl08_highclaw4( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[3 * 4] = {
		0x100000, 0x5800, -0x20000, 0x1000,
		0x100000, 0x5800, -0x40000, 0x2100,
		0x100000, 0x5800, -0x60000, 0x3200,
	} ;

	w->routine_3 ++ ;
	w->rl_flag ^= 1 ;
	PL08_LW( w )->swipe_flag = 0 ;
	w->atck_flag = 1 ;
	w->rate_x = spd_tbl[w->atck_level * 4] ;
	w->rate_gx = spd_tbl[w->atck_level * 4 + 1] ;
	w->rate_y = spd_tbl[w->atck_level * 4 + 2] ;
	w->rate_gy = spd_tbl[w->atck_level * 4 + 3] ;
	pl_spd_dir_set( w ) ;
	switch( w->atck_level ){
	case 0 :
		PL08_LW( w )->dive_y = 56 ;
		break ;
	case 1 :
		PL08_LW( w )->dive_y = 24 ;
		break ;
	case 2 :
		PL08_LW( w )->dive_y = 8 ;
		break ;
	}
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, 13 ) ;
}

/* the dive: level at its height; a punch swipes; it ends on a hit, at the far wall or slowed */
static void pl08_highclaw5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( PL08_LW( w )->dive_y > w->xyz.y.w.h ) pl_spd_y_clear( w ) ;
	if( PL08_LW( w )->swipe_flag == 0 ){
		if( w->cpu_flag || ( w->pl_sw.on & KEY_PUNCH ) ) PL08_LW( w )->swipe_flag = 1 ;
		if( PL08_LW( w )->swipe_flag ) pl_char_set( w, 2, w->atck_level + 14 ) ;
	}
	pl_move( w ) ;
	if( w->att_hit_ok ){
		w->routine_3 ++ ;
		w->rate_x = 0x10000 ;
		w->rate_gx = +0 ;	/* +0 in a register of its own */
		w->rate_y = 0x60000 ;
		w->rate_gy = -0x4800 ;
		if( w->rl_flag ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		pl_char_set( w, 2, 17 ) ;
		return ;
	}
	if( w->push_flag || w->kabe_flag == w->rl_flag + 1 ){
		w->routine_3 ++ ;
		w->rate_x = +0 ;
		w->rate_gx = +0 ;
		w->rate_y = +0 ;
		w->rate_gy = -0x4800 ;
		pl_char_set( w, 2, 18 ) ;
	}
	else if( w->rate_x < 0x50000 && w->rate_x > -0x50000 ){
		w->routine_3 ++ ;
		w->rate_x = -0x30000 ;
		w->rate_gx = +0 ;
		w->rate_y = +0 ;
		w->rate_gy = -0x4800 ;
		if( w->rl_flag ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		pl_char_set( w, 2, 17 ) ;
	}
}

static void pl08_highclaw6( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( w->rate_y < 0 && pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_char_set( w, 2, 19 ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
	pl_char_move( w ) ;
}

/* the Scarlet Terror: a flipping kick up and back, by the kick's strength */
static void pl08_terror( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl08_terror0,
		pl08_terror1,
		pl08_terror2,
		pl08_crouch_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl08_terror0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->stand_flag = 0 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 20 ) ;
}

/* off the floor, with four speeds by the kick's strength */
static void pl08_terror1( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[3 * 4] = {
		-0x20000, 0x800, 0x60000, -0x6000,
		-0x30000, 0xe00, 0x70000, -0x7000,
		-0x40000, 0x1400, 0x80000, -0x8000,
	} ;

	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = spd_tbl[w->atck_level * 4] ;
		w->rate_gx = spd_tbl[w->atck_level * 4 + 1] ;
		w->rate_y = spd_tbl[w->atck_level * 4 + 2] ;
		w->rate_gy = spd_tbl[w->atck_level * 4 + 3] ;
		if( w->rl_flag ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

static void pl08_terror2( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( w->rate_y < 0 && pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, w->atck_level + 23 ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
	pl_char_move( w ) ;
}

/* the Rolling Izuna Drop: the Barcelona's leap and fall as a super combo, its catch the super's */
static void pl08_izuna( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl08_izuna0,
		pl08_izuna1,
		pl08_izuna2,
		pl08_izuna3,
		pl08_izuna4,
		pl08_izuna5,
		pl08_izuna6,
		pl08_izuna7,
		pl08_izuna8,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl08_izuna0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->yoke_ng_flag = 1 ;
	pl_char_set( w, 2, 4 ) ;
}

static void pl08_izuna1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_se_set( w, 59 ) ;
		if( !w->cpu_flag && ( w->pad_sw.now & ( KEY_LEFT | KEY_RIGHT ) ) ){
			if( w->pad_sw.now & KEY_LEFT ) pl08_wall_r( w ) ;
			else pl08_wall_l( w ) ;
		}
		else if( w->xyz.x.w.h > scr_work.center_x.w.h ) pl08_wall_l( w ) ;
		else pl08_wall_r( w ) ;
	}
}

static void pl08_izuna2( PLAYER_WORK *w )
{
	int side ;

	pl_jump_move( w ) ;
	if( w->rate_y < 0 && pl_land_ck( w ) == 1 ){
		pl_land_se_set( w ) ;
		pl_crouch_set( w ) ;
		return ;
	}
	if( pl_land_y_ck( w, -24 ) != 1 ){
		side = w->rate_x < 0 ? 1 : 2 ;
		if( w->kabe_flag == side ){
			w->routine_3 ++ ;
			w->timer = 4 ;
			w->scroll_stop = 1 ;
			pl_char_set( w, 2, 26 ) ;
		}
	}
	pl_char_move( w ) ;
}

/* on the wall: the super's flash */
static void pl08_izuna3( PLAYER_WORK *w )
{
	if( w->rl_flag ) w->xyz.x.l = scr_work.center_x.l + 0xa00000 ;
	else w->xyz.x.l = scr_work.center_x.l - 0xa00000 ;
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 35, 96 ) ;
		pl_sa_freeze_set( w ) ;
		pl_sound_set( w, 18 ) ;
	}
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->scroll_stop = 0 ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
		pl_se_set( w, 61 ) ;
	}
}

static void pl08_izuna4( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	Sint32 dx, dy ;

	w->routine_3 ++ ;
	dx = ( em->xyz.x.l - w->xyz.x.l ) * 4 ;
	w->rate_x = dx / 256 ;
	dy = ( em->xyz.y.l - w->xyz.y.l ) * 6 ;
	w->rate_y = dy / 256 + 0x8c000 ;
	w->rate_gx = 0 ;
	w->rate_gy = -0x7000 ;
	w->xyz.y.w.h += 19 ;
	if( w->rate_x < 0 ) w->rl_flag = 0 ;
	else w->rl_flag = 1 ;
	pl_char_set( w, 2, 5 ) ;
}

static void pl08_izuna5( PLAYER_WORK *w )
{
	if( w->rate_y < 0 ){
		if( !w->cpu_flag ){
			if( w->pl_sw.on & KEY_PUNCH ){
				w->routine_3 ++ ;
				if( ( w->atck_sw & ( KEY_DOWN | KEY_FORWARD | KEY_BACK ) ) && pl_jcatch2_ck( w, 46 ) == 1 ){
					pl08_izuna_catch( w ) ;
					return ;
				}
				pl08_izuna_claw( w ) ;
				return ;
			}
		}
		else if( pl_jcatch2_ck( w, 46 ) == 1 ){
			pl08_izuna_catch( w ) ;
			return ;
		}
		else if( pl_land_y_ck( w, -40 ) == 1 ){
			w->routine_3 ++ ;
			pl08_izuna_claw( w ) ;
			return ;
		}
	}
	pl08_barcelona_steer( w ) ;
	pl_jump_move( w ) ;
	if( pl_land_y_ck( w, 32 ) == 1 ) pl08_izuna_land( w ) ;
	else pl_char_move( w ) ;
}

static void pl08_izuna6( PLAYER_WORK *w )
{
	pl08_barcelona_steer( w ) ;
	pl_jump_move( w ) ;
	if( pl_land_y_ck( w, 32 ) == 1 ) pl08_izuna_land( w ) ;
	else pl_char_move( w ) ;
}

static void pl08_izuna7( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
	}
	pl_char_move( w ) ;
}

static void pl08_izuna8( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( w->rate_y < 0 && pl_land_y_ck( w, 32 ) == 1 ){
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		w->stand_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_nml_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl08_izuna_land( PLAYER_WORK *w )
{
	w->routine_3 = 7 ;
	pl_floor_set( w ) ;
	w->jump_flag = 0 ;
	w->rate_x = -0x30000 ;
	w->rate_y = 0xc0000 ;
	w->rate_gx = 0 ;
	w->rate_gy = -0x1c000 ;
	w->rl_flag = 1 ;
	if( !w->rl_waza ){
		w->rl_flag = 0 ;
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
	pl_char_set( w, 2, 11 ) ;
	pl_land_se_set( w ) ;
}

/* the catch: the super's own throw */
static void pl08_izuna_catch( PLAYER_WORK *w )
{
	pl_sa_set( w ) ;
	w->pl_sp_kind = 7 ;
	pl_catch_em_set( w ) ;
	pl_catch_voice_set( w ) ;
	pl_sound_set( w, 19 ) ;
}

static void pl08_izuna_claw( PLAYER_WORK *w )
{
	w->routine_3 = 6 ;
	w->atck_flag = 1 ;
	pl_char_set( w, 2, w->atck_level + 29 ) ;
}

/* the Rolling Izuna Drop's throw: carried up and slammed down, more times by the kick's strength */
static void pl08_sdrop( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl08_sdrop0,
		pl08_sdrop1,
		pl08_sdrop2,
		pl08_sdrop3,
		pl08_sdrop4,
		pl08_sdrop5,
		pl08_sdrop6,
		pl08_sdrop7,
		pl08_sdrop8,
		pl08_sdrop9,
		pl08_sdrop10,
		pl08_sdrop11,
		pl_sp_end,
		pl08_sdrop13,
		pl08_sdrop14,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

/* each slam's hit, by the kick's strength */
static Uint8 izuna_hit_tbl[3][4] = {
	{ 57, 0, 0, 58 },
	{ 59, 59, 0, 60 },
	{ 61, 61, 61, 62 },
} ;

static void pl08_sdrop0( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	w->rl_flag = 0 ;
	if( !w->cpu_flag && ( w->pad_sw.now & ( KEY_LEFT | KEY_RIGHT ) ) ){
		if( w->pad_sw.now & KEY_LEFT ) w->rl_flag = 1 ;
	}
	else if( w->xyz.x.w.h > scr_work.center_x.w.h ) w->rl_flag = 1 ;
	if( pl_land_y_ck( w, -24 ) == 1 ){
		pl_floor_set( w ) ;
		w->routine_3 = 1 ;
		w->rate_x = -0x1000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x60000 ;
		w->rate_gy = -0x8000 ;
		w->timer1 = 8 ;
	}
	pl_char_set( w, 2, 27 ) ;
}

static void pl08_sdrop1( PLAYER_WORK *w )
{
	if( -- w->timer1 == 0 ) w->routine_3 ++ ;
}

static void pl08_sdrop2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( w->rate_y < 0 ) w->routine_3 ++ ;
}

static void pl08_sdrop3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->xyz.y.w.h += 72 ;
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
		w->rate_y = 0 ;
		w->rate_gy = -0x8000 ;
	}
}

/* the first slam; the light kick's goes on to the last */
static void pl08_sdrop4( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		pl_catch_hit_set( w, izuna_hit_tbl[w->atck_level][0] ) ;
		pl_se52_set( w ) ;
		pl_se5_set( em ) ;
		pl_catch_move( w ) ;
		ef_slam_set( w, 48, 0 ) ;
	}
}

static void pl08_sdrop5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		if( !w->atck_level ) w->routine_3 = 8 ;
		else pl_char_set( w, 2, 27 ) ;
	}
}

static void pl08_sdrop6( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( w->cg_type < 0 ){
		w->cg_type = 0 ;
		pl_catch_hit_set( w, izuna_hit_tbl[w->atck_level][1] ) ;
		pl_se52_set( w ) ;
		pl_se5_set( em ) ;
		ef_slam_set( w, 48, 0 ) ;
	}
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		if( w->atck_level == 1 ) w->routine_3 = 8 ;
		else pl_char_set( w, 2, 27 ) ;
	}
}

static void pl08_sdrop7( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( w->cg_type < 0 ){
		w->cg_type = 0 ;
		pl_catch_hit_set( w, izuna_hit_tbl[w->atck_level][2] ) ;
		pl_se52_set( w ) ;
		pl_catch_move( w ) ;
		pl_se5_set( em ) ;
		ef_slam_set( w, 48, 0 ) ;
	}
	if( w->cg_end_flag < 0 ) w->routine_3 ++ ;
}

/* up again for the last */
static void pl08_sdrop8( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 28 ) ;
	w->rate_x = 0x10000 ;
	w->rate_gx = 0 ;
	w->rate_y = 0xa0000 ;
	w->rate_gy = -0x6800 ;
	if( w->rl_flag ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
	pl_se_set( w, 61 ) ;
}

static void pl08_sdrop9( PLAYER_WORK *w )
{
	if( !w->cg_type ) pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
	}
}

static void pl08_sdrop10( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pl_catch_hit_set( w, izuna_hit_tbl[w->atck_level][3] ) ;
		pl_se53_set( w ) ;
		pl_catch_move( w ) ;
		pl_se5_set( em ) ;
		ef_slam_set( w, 48, 0 ) ;
	}
}

static void pl08_sdrop11( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		em->down_flag = 1 ;
		pl_catch_set( w, 63 ) ;
	}
}

/* caught by its own Barcelona: the super's flash first, then the step it goes on to */
static void pl08_sdrop13( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->type = 3 ;
	w->rl_flag = 0 ;
	w->timer0 = 50 ;
	if( !w->cpu_flag && ( w->pad_sw.now & ( KEY_LEFT | KEY_RIGHT ) ) ){
		if( w->pad_sw.now & KEY_LEFT ) w->rl_flag = 1 ;
	}
	else if( w->xyz.x.w.h > scr_work.center_x.w.h ) w->rl_flag = 1 ;
	if( pl_land_y_ck( w, -24 ) == 1 ){
		pl_floor_set( w ) ;
		w->type = 1 ;
		w->rate_x = -0x1000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x60000 ;
		w->rate_gy = -0x8000 ;
		w->timer1 = 8 ;
	}
	pl_char_set( w, 2, 27 ) ;
	pl_catch_move( w ) ;
	w->sa_stop_flag = 1 ;
	pl_sa_ef_set( w, -37, 114 ) ;
	pl_sa_freeze_set( w ) ;
	pl_sound_set( w, 18 ) ;
}

static void pl08_sdrop14( PLAYER_WORK *w )
{
	if( -- w->timer0 < 0 ){
		w->routine_3 = w->type ;
		w->sa_stop_flag = 0 ;
		pl_se_set( w, 61 ) ;
	}
}

/* the Scarlet Mirage: a super combo of flipping kicks, up and back */
static void pl08_mirage( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl08_mirage0,
		pl08_mirage1,
		pl08_mirage2,
		pl08_mirage3,
		pl08_mirage4,
		pl08_crouch_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl08_mirage0( PLAYER_WORK *w )
{
	static Uint8 unk_tbl[] = { 4, 13, 27 } ;	/* not used */

	w->routine_3 ++ ;
	w->stand_flag = 0 ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, w->atck_level + 32 ) ;
}

static void pl08_mirage1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 12, 55 ) ;
	}
}

/* the run in, by the kick's strength */
static void pl08_mirage2( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[3 * 2] = {
		-0x20000, 0x800,
		-0x30000, 0xc00,
		-0x40000, 0x1400,
	} ;

	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
		w->rate_x = spd_tbl[w->atck_level * 2] ;
		w->rate_gx = spd_tbl[w->atck_level * 2 + 1] ;
		if( w->rl_flag ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

/* off the floor, with four speeds by the kick's strength */
static void pl08_mirage3( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[3 * 4] = {
		-0x20000, 0x800, 0x60000, -0x6000,
		-0x30000, 0xc00, 0x70000, -0x7000,
		-0x40000, 0x1400, 0x80000, -0x8000,
	} ;

	pl_move_x( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = spd_tbl[w->atck_level * 4] ;
		w->rate_gx = spd_tbl[w->atck_level * 4 + 1] ;
		w->rate_y = spd_tbl[w->atck_level * 4 + 2] ;
		w->rate_gy = spd_tbl[w->atck_level * 4 + 3] ;
		if( w->rl_flag ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

static void pl08_mirage4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, w->atck_level + 35 ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
}

/* the Bloody High Claw: a claw that catches, and a throw that ends it */
static void pl08_bloody( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl08_bloody0,
		pl08_bloody1,
		pl08_bloody2,
		pl08_bloody3,
		pl08_bloody4,
		pl08_bloody5,
		pl08_bloody6,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl08_bloody0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->stand_flag = 0 ;
	w->atck_level = 2 ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 38 ) ;
}

static void pl08_bloody1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 13, 66 ) ;
	}
}

static void pl08_bloody2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

/* the claw: on a hit it holds him */
static void pl08_bloody3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->att_hit_ok > 0 ){
		w->routine_3 ++ ;
		pl_catch_em_set( w ) ;
		pl_char_set( w, 2, 39 ) ;
		pl_catch_move( w ) ;
		return ;
	}
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

static void pl08_bloody4( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		pl_catch_set( w, 97 ) ;
		em->muteki_keep_flag = 0 ;
	}
	else pl_catch_move( w ) ;
}

static void pl08_bloody5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		if( !w->rl_flag ) w->xyz.x.w.h += 28 ;
		else w->xyz.x.w.h -= 28 ;
	}
}

static void pl08_bloody6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		pl_spd_clear( w ) ;
		pl_nml_set( w ) ;
	}
}

/* the Rolling Crystal Flash as a super combo, which none of his commands sets: hops by the strength */
static void pl08_crystal_sa( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl08_crystal_sa0,
		pl08_crystal_sa1,
		pl08_crystal_sa2,
		pl08_crystal_sa3,
		pl08_crystal_sa4,
		pl08_crystal_sa5,
		pl08_crystal_sa6,
		pl08_crystal_sa7,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl08_crystal_sa0( PLAYER_WORK *w )
{
	static Uint8 hop_tbl[] = { 1, 2, 3 } ;

	w->routine_3 ++ ;
	w->stand_flag = 0 ;
	w->timer1 = hop_tbl[w->atck_level] ;
	pl_char_set( w, 2, w->atck_level + 40 ) ;
	pl_sa_freeze_set( w ) ;
}

static void pl08_crystal_sa1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 14, 61 ) ;
	}
	pl_char_move( w ) ;
}

static void pl08_crystal_sa2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
}

static void pl08_crystal_sa3( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = 0x50000 ;
		w->rate_y = 0x80000 ;
		w->rate_gx = 0 ;
		w->rate_gy = -0x10000 ;
		if( w->rl_flag == 0 ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
	pl_char_move( w ) ;
}

static void pl08_crystal_sa4( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		pl_jump_move( w ) ;
		if( !pl_land_ck( w ) ){
			pl_char_move( w ) ;
			return ;
		}
	}
	w->routine_3 = 3 ;
	if( -- w->timer1 < 0 ) w->routine_3 = 5 ;
	pl_floor_set( w ) ;
	w->jump_flag = 0 ;
	pl_land_se_set( w ) ;
	pl_land_ef_set( w, 0, 0 ) ;
	pl_char_move( w ) ;
}

/* the hops out: past the heavy's strength, a flip back to finish */
static void pl08_crystal_sa5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		if( w->atck_level <= 2 ) pl_nml_set( w ) ;
		else {
			w->routine_3 ++ ;
			pl_char_set( w, 2, 43 ) ;
			w->rate_x = -0x30000 ;
			w->rate_gx = 0x100 ;
			w->rate_y = 0xe0000 ;
			w->rate_gy = -0x10000 ;
			if( w->rl_flag ){
				w->rate_x = -w->rate_x ;
				w->rate_gx = -w->rate_gx ;
			}
		}
	}
}

/* in the air: x moves only till its speed turns */
static void pl08_crystal_sa6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		if( w->rate_x * w->rate_gx < 0 ) pl_move_x( w ) ;
		pl_move_y( w ) ;
		if( pl_land_ck( w ) == 1 ){
			pl_floor_set( w ) ;
			w->routine_3 ++ ;
			pl_char_set( w, 2, 44 ) ;
			w->rate_x = 0x40000 ;
			w->rate_gx = -0x100 ;
			w->rate_y = 0x50000 ;
			w->rate_gy = -0x5000 ;
			if( w->rl_flag ){
				w->rate_x = -w->rate_x ;
				w->rate_gx = -w->rate_gx ;
			}
		}
	}
}

static void pl08_crystal_sa7( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		if( w->rate_x * w->rate_gx < 0 ) pl_move_x( w ) ;
		pl_move_y( w ) ;
		if( pl_land_ck( w ) == 1 ){
			pl_floor_set( w ) ;
			pl_nml_set( w ) ;
		}
	}
}

/* the Back Slash: a back flip, and a second if the motion asks for it */
static void pl08_backslash( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl08_backslash0,
		pl08_backslash1,
		pl08_backslash2,
		pl08_backslash3,
		pl08_backslash4,
		pl08_backslash5,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl08_backslash0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->stand_flag = 0 ;
	w->atck_flag = 0 ;
	pl_char_set( w, 2, 45 ) ;
	w->rate_x = 0x30000 ;
	w->rate_gx = 0 ;
	w->rate_y = 0xa0000 ;
	w->rate_gy = -0xa000 ;
	if( w->rl_flag ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
}

static void pl08_backslash1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_se_set( w ) ;
		ef_hop_set( w ) ;
	}
}

static void pl08_backslash2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ) w->routine_3 ++ ;
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		pl_floor_set( w ) ;
		w->routine_3 = 3 ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
}

static void pl08_backslash3( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		pl_floor_set( w ) ;
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
}

static void pl08_backslash4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->rate_y = 0x50000 ;
		w->jump_flag = 1 ;
		pl_jump_se_set( w ) ;
		ef_hop_set( w ) ;
	}
}

static void pl08_backslash5( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
	else if( !w->cg_type ) pl_char_move( w ) ;
}

/* the Short Back Slash: one low flip back */
static void pl08_sbackslash( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl08_sbackslash0,
		pl08_sbackslash1,
		pl08_sbackslash2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl08_sbackslash0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->stand_flag = 0 ;
	w->atck_flag = 0 ;
	pl_char_set( w, 2, 46 ) ;
	w->rate_x = 0x1c000 ;
	w->rate_gx = 0 ;
	w->rate_y = 0x8c000 ;
	w->rate_gy = -0xa000 ;
	if( w->rl_flag ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
}

static void pl08_sbackslash1( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_se_set( w ) ;
		ef_hop_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl08_sbackslash2( PLAYER_WORK *w )
{
	if( !w->cg_type ) pl_char_move( w ) ;
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		pl_floor_set( w ) ;
		w->routine_3 ++ ;
		pl_spd_clear( w ) ;
		w->jump_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 47 ) ;
	}
}

/* the EX move: a hop back */
static void pl08_ex( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl08_ex0,
		pl08_ex1,
		pl08_ex2,
		pl08_crouch_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl08_ex0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->stand_flag = 0 ;
	pl_char_set( w, 2, 52 ) ;
}

static void pl08_ex1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = -0x30000 ;
		w->rate_gx = 0xe00 ;
		w->rate_y = 0x70000 ;
		w->rate_gy = -0x7000 ;
		if( w->rl_flag ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

static void pl08_ex2( PLAYER_WORK *w )
{
	pl_move( w ) ;
	if( w->rate_y < 0 && pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_char_set( w, 2, 53 ) ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
	pl_char_move( w ) ;
}

/****************************************************************/
/*			The throws: two on the ground, and two in the air	*/
/****************************************************************/
void pl08_catch( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl08_catch0,
		pl08_catch1,
	} ;

	tbl[w->routine_3]( w ) ;
	if( !w->catch_pk || w->cg_prm != 2 ) pl_catch_move( w ) ;
	else pl_catch_pos_set( w ) ;
}

/* which throw, by where he is and its way */
static void pl08_catch0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL08_LW( w )->pose_step = 0 ;
	if( !w->atck_type ){
		if( !w->catch_pk ){
			w->type = 0 ;
			pl_char_set( w, 2, 48 ) ;
			w->rl_flag = ( w->rl_flag + 1 ) & 1 ;
			w->rl_waza = ( w->rl_waza + 1 ) & 1 ;
		}
		else {
			w->type = 3 ;
			pl_char_set( w, 2, 49 ) ;
		}
	}
	else {
		if( !w->catch_pk ){
			w->type = 1 ;
			pl_char_set( w, 2, 50 ) ;
		}
		else {
			w->type = 2 ;
			pl_char_set( w, 2, 51 ) ;
		}
	}
}

static void pl08_catch1( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl08_ncatch0,
		pl08_jcatch0,
		pl08_jcatch1,
		pl08_ncatch1,
	} ;

	tbl[w->type]( w ) ;
}

/* the throw on the ground that turns him around */
static void pl08_ncatch0( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl08_ncatch0_0,
		pl08_ncatch0_1,
	} ;

	tbl[PL08_LW( w )->pose_step]( w ) ;
}

static void pl08_ncatch0_0( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( w->cg_type & 4 ){
		w->cg_type &= 0xfb ;
		pl_catch_hit_set( w, 95 ) ;
		pl_se51_set( w ) ;
		pl_se5_set( em ) ;
		ef_slam_set( w, 64, 0 ) ;
	}
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		PL08_LW( w )->pose_step ++ ;
		pl_catch_set( w, 45 ) ;
	}
}

static void pl08_ncatch0_1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		pl_nml_set( w ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 2 ){
			w->cg_type = 0 ;
			w->rl_flag = ( w->rl_flag + 1 ) & 1 ;
			w->rl_waza = ( w->rl_waza + 1 ) & 1 ;
		}
	}
}

/* the throw in the air */
static void pl08_jcatch0( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl08_jcatch0_0,
		pl08_jcatch0_1,
	} ;

	tbl[PL08_LW( w )->pose_step]( w ) ;
}

static void pl08_jcatch0_0( PLAYER_WORK *w )
{
	if( w->cg_type == 1 ){
		PL08_LW( w )->pose_step ++ ;
		pl_catch_set( w, 47 ) ;
	}
	pl_char_move( w ) ;
}

static void pl08_jcatch0_1( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_land_se_set( w ) ;
		pl_nml_set( w ) ;
	}
	else pl_char_move( w ) ;
}

/* the other throw in the air */
static void pl08_jcatch1( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl08_jcatch1_0,
		pl08_jcatch1_1,
	} ;

	tbl[PL08_LW( w )->pose_step]( w ) ;
}

static void pl08_jcatch1_0( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->cg_type ){
		PL08_LW( w )->pose_step ++ ;
		pl_catch_set( w, 64 ) ;
		em->muteki_flag = 1 ;
	}
	pl_char_move( w ) ;
}

static void pl08_jcatch1_1( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_land_se_set( w ) ;
		pl_nml_set( w ) ;
	}
	else pl_char_move( w ) ;
}

/* the other throw on the ground */
static void pl08_ncatch1( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl08_ncatch1_0,
	} ;

	tbl[PL08_LW( w )->pose_step]( w ) ;
}

static void pl08_ncatch1_0( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type & 1 ){
		w->cg_type &= 0xfe ;
		pl_catch_set( w, 139 ) ;
#ifdef CVS2_REV2
		ef_slam_set( w, -80, 0 ) ;
#endif
	}
	if( w->cg_type & 2 ){
		w->cg_type &= 0xfd ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_land_se_set( w ) ;
	}
	if( w->cg_type & 4 ){
		w->cg_type &= 0xfb ;
		pl_floor_set( w ) ;
	}
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

/* the end of a move landing crouched */
static void pl08_crouch_end( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_crouch_set( w ) ;
	else pl_char_move( w ) ;
}
