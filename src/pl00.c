/* Ryu (character 00): his entrance, normal attacks, special moves and super combos, each a run of
   steps by routine_3 from the tables the shared player code calls. */
#include "player.h"

static void pl00_win0( PLAYER_WORK *w ) ;
static void pl00_win1( PLAYER_WORK *w ) ;
static void pl00_win2( PLAYER_WORK *w ) ;
static void pl00_win3( PLAYER_WORK *w ) ;
static void pl00_appear0( PLAYER_WORK *w ) ;
static void pl00_appear1( PLAYER_WORK *w ) ;
static void pl00_appear2( PLAYER_WORK *w ) ;
static void vs01_appear0( PLAYER_WORK *w ) ;
static void vs01_appear1( PLAYER_WORK *w ) ;
static void vs09_appear0( PLAYER_WORK *w ) ;
static void vs09_appear1( PLAYER_WORK *w ) ;
static void vs10_appear0( PLAYER_WORK *w ) ;
static void vs10_appear1( PLAYER_WORK *w ) ;
static void pl00_appear19_0( PLAYER_WORK *w ) ;
static void vs13_appear1( PLAYER_WORK *w ) ;
static void vs13_appear2( PLAYER_WORK *w ) ;
static void vs13_appear3( PLAYER_WORK *w ) ;
static void vs13_appear4( PLAYER_WORK *w ) ;
static void pl00_nml_p00( PLAYER_WORK *w ) ;
static void pl00_nml_p02( PLAYER_WORK *w ) ;
static void pl00_nml_p03( PLAYER_WORK *w ) ;
static void pl00_nml_k00( PLAYER_WORK *w ) ;
static void pl00_nml_k02( PLAYER_WORK *w ) ;
static void pl00_nml_k03( PLAYER_WORK *w ) ;
static void pl00_sit_p00( PLAYER_WORK *w ) ;
static void pl00_sit_k00( PLAYER_WORK *w ) ;
static int cmd_sp_senpu_ck( PLAYER_WORK *w ) ;
static int cmd_sp_syoryu_ck( PLAYER_WORK *w ) ;
static int cmd_sp_hadou_ck( PLAYER_WORK *w ) ;
static int cmd_syoryu_ck( PLAYER_WORK *w ) ;
static int cmd_fire_hadou_ck( PLAYER_WORK *w ) ;
static int cmd_hadou_ck( PLAYER_WORK *w ) ;
static int cmd_senpu_ck( PLAYER_WORK *w ) ;
static int cmd_provoke_ck( PLAYER_WORK *w ) ;
int cmd_gc00_ck( PLAYER_WORK *w ) ;
static void pl00_sp0( PLAYER_WORK *w ) ;
static void pl00_sp00( PLAYER_WORK *w ) ;
static void pl00_sp01( PLAYER_WORK *w ) ;
static void pl00_sp02( PLAYER_WORK *w ) ;
static void pl00_sp03( PLAYER_WORK *w ) ;
static void pl00_sp1( PLAYER_WORK *w ) ;
static void pl00_sp10( PLAYER_WORK *w ) ;
static void pl00_sp11( PLAYER_WORK *w ) ;
static void pl00_tatsu( PLAYER_WORK *w ) ;
static void pl00_sp20( PLAYER_WORK *w ) ;
static void pl00_sp21( PLAYER_WORK *w ) ;
static void pl00_sp22( PLAYER_WORK *w ) ;
static void pl00_sp23( PLAYER_WORK *w ) ;
static void pl00_sp3( PLAYER_WORK *w ) ;
static void pl00_sp30( PLAYER_WORK *w ) ;
static void pl00_sp31( PLAYER_WORK *w ) ;
static void pl00_sp32( PLAYER_WORK *w ) ;
static void pl00_sp33( PLAYER_WORK *w ) ;
static void pl00_sp3_e( PLAYER_WORK *w ) ;
static void pl00_sp4( PLAYER_WORK *w ) ;
static void pl00_sp40( PLAYER_WORK *w ) ;
static void pl00_sp41( PLAYER_WORK *w ) ;
static void pl00_sp42( PLAYER_WORK *w ) ;
static void pl00_sp43( PLAYER_WORK *w ) ;
static void pl00_shinkuu_tatsu( PLAYER_WORK *w ) ;
static void pl00_sp50( PLAYER_WORK *w ) ;
static void pl00_sp51( PLAYER_WORK *w ) ;
static void pl00_sp52( PLAYER_WORK *w ) ;
static void pl00_sp53( PLAYER_WORK *w ) ;
static void pl00_sp54( PLAYER_WORK *w ) ;
static void pl00_sp55( PLAYER_WORK *w ) ;
static void pl00_sp6( PLAYER_WORK *w ) ;
static void pl00_sp60( PLAYER_WORK *w ) ;
static void pl00_sp7( PLAYER_WORK *w ) ;
static void pl00_sp70( PLAYER_WORK *w ) ;
static void pl00_sp71( PLAYER_WORK *w ) ;
static void pl00_sp72( PLAYER_WORK *w ) ;
static void pl00_sp73( PLAYER_WORK *w ) ;
static void pl00_sp8( PLAYER_WORK *w ) ;
static void pl00_sp80( PLAYER_WORK *w ) ;
static void pl00_spa( PLAYER_WORK *w ) ;
static void pl00_spa0( PLAYER_WORK *w ) ;
static void pl00_spa1( PLAYER_WORK *w ) ;
static void pl00_spa2( PLAYER_WORK *w ) ;
static void pl00_spa3( PLAYER_WORK *w ) ;
static void pl00_spa4( PLAYER_WORK *w ) ;
static void pl00_spa6( PLAYER_WORK *w ) ;
static void pl00_spa7( PLAYER_WORK *w ) ;
static void pl00_nage0( PLAYER_WORK *w ) ;
static void pl00_nage1( PLAYER_WORK *w ) ;
static void pl00_nage2( PLAYER_WORK *w ) ;

/* the fight starts */
#define FIGHT_SET( w )	( ( w )->routine_0 = PL_FIGHT, ( w )->routine_1 = 0, ( w )->routine_2 = 0, \
	( w )->routine_3 = 0, ( w )->entrance_flag = 0, pl_char_set( w, 0, 0 ) )

/****************************************************************/
void pl00_init( PLAYER_WORK *w )
{
}

/****************************************************************/
void pl00_win( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl00_win0,
		pl00_win1,
		pl00_win2,
		pl00_win3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl00_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl00_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl00_win2( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, w->win_no + 44 ) ;
}

static void pl00_win3( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

/****************************************************************/
/*			The entrance: against Ken, Sagat, Kyo and Ryo his own	*/
/****************************************************************/
void pl00_appear( PLAYER_WORK *w )
{
	static void ( *appear_tbl[] )( PLAYER_WORK *w ) = {
		pl00_appear0,
		pl00_appear1,
		pl00_appear2,
	} ;
	static void ( *appear01_tbl[] )( PLAYER_WORK *w ) = {
		vs01_appear0,
		vs01_appear1,
	} ;
	static void ( *appear09_tbl[] )( PLAYER_WORK *w ) = {
		vs09_appear0,
		vs09_appear1,
	} ;
	static void ( *appear16_tbl[] )( PLAYER_WORK *w ) = {
		vs10_appear0,
		vs10_appear1,
	} ;
	static void ( *appear19_tbl[] )( PLAYER_WORK *w ) = {
		pl00_appear19_0,
		vs13_appear1,
		vs13_appear2,
		vs13_appear3,
		vs13_appear4,
	} ;

	PLAYER_WORK *em = w->em_w ;

	if( em->pl_type == PL_KEN ) appear01_tbl[w->routine_3]( w ) ;
	else if( em->pl_type == PL_SAGAT ) appear09_tbl[w->routine_3]( w ) ;
	else if( em->pl_type == PL_KYO ) appear16_tbl[w->routine_3]( w ) ;
	else if( em->pl_type == PL_RYO ) appear19_tbl[w->routine_3]( w ) ;
	else appear_tbl[w->routine_3]( w ) ;
}

static void pl00_appear0( PLAYER_WORK *w )
{
	if( w->pl_index == Sys->winner ){
		pl_to_normal( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	pl_char_set( w, 0, 36 ) ;
}

static void pl00_appear1( PLAYER_WORK *w )
{
	if( Sys->move_stop ) return ;
	w->routine_3 ++ ;
	switch( Rnd() & 1 ){
	case 0 :
		pl_speech( w, 1 ) ;
		break ;
	case 1 :
		pl_speech( w, 2 ) ;
		break ;
	}
	pl_char_move( w ) ;
}

static void pl00_appear2( PLAYER_WORK *w )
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

static void vs01_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 81 ) ;
}

static void vs01_appear1( PLAYER_WORK *w )
{
	if( Sys->move_stop == 0 ){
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
}

static void vs09_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 82 ) ;
}

static void vs09_appear1( PLAYER_WORK *w )
{
	if( Sys->move_stop == 0 ){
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
}

static void vs10_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 80 ) ;
}

static void vs10_appear1( PLAYER_WORK *w )
{
	if( Sys->move_stop == 0 ){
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
}

static void pl00_appear19_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer = 10 ;
	w->scroll_stop = 1 ;
	if( w->pl_index == 0 ) w->xyz.x.w.h = -18 ;
	else w->xyz.x.w.h = 18 ;
}

static void vs13_appear1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( Sys->move_stop == 0 ){
		if( w->timer -- < 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 0, 16 ) ;
		}
	}
}

static void vs13_appear2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = -0x20000 ;
		w->rate_y = 0x74000 ;
		w->rate_gx = 0x500 ;
		w->rate_gy = -0x5000 ;
		rate_x_dir( w ) ;
		pl_char_set( w, 0, 20 ) ;
		pl_jump_sd( w ) ;
	}
	else pl_char_move( w ) ;
}

static void vs13_appear3( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		w->scroll_stop = 0 ;
#ifdef CVS2_REV2
		w->xyz = pl_start_pos[w->pl_index] ;
#else
		w->xyz.x.l = pl_start_pos[w->pl_index].x.l ;
		w->xyz.y.l = pl_start_pos[w->pl_index].y.l ;
		w->xyz.z.l = pl_start_pos[w->pl_index].z.l ;
#endif
		pl_char_set( w, 0, 17 ) ;
		pl_land_sd( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
	else pl_char_move( w ) ;
}

static void vs13_appear4( PLAYER_WORK *w )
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

/****************************************************************/
/*			The normal attacks, standing and crouching			*/
/****************************************************************/
void pl00_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl00_nml_p00,
		pl_atck_move,
		pl00_nml_p02,
		pl00_nml_p03,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl00_nml_k00,
		pl_atck_move,
		pl00_nml_k02,
		pl00_nml_k03,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl00_sit_p00,
		pl_atck_move,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl00_sit_k00,
		pl_atck_move,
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

/* the punches: near and far, and forward with the medium and heavy */
static void pl00_nml_p00( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_dist < 32 ) no = 0 ;
		else no = 1 ;
		break ;
	case 1 :
		if( w->atck_sw & KEY_FORWARD ){
			w->routine_3 = 2 ;
			no = 30 ;
		}
		else if( w->em_dist < 46 ) no = 2 ;
		else no = 3 ;
		break ;
	case 2 :
		if( w->atck_sw & KEY_FORWARD ){
			w->routine_3 = 3 ;
			no = 33 ;
			w->rate_x = 0xa0000 ;
			w->rate_gx = -0xc000 ;
			rate_x_dir( w ) ;
		}
		else if( w->em_dist < 58 ) no = 4 ;
		else no = 5 ;
		break ;
	}
	pl_atck_nml( w, no ) ;
}

static void pl00_nml_p02( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		if( w->cg_prm != 0 ){
			w->rate_x = 0x20000 ;
			w->rate_gx = 0 ;
			rate_x_dir( w ) ;
			pl_rate_add_x( w ) ;
		}
		pl_char_move( w ) ;
	}
}

static void pl00_nml_p03( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		if( w->cg_prm != 0 ) pl_rate_add_x( w ) ;
		pl_char_move( w ) ;
	}
}

/* the kicks: near and far, and the medium forward a hop */
static void pl00_nml_k00( PLAYER_WORK *w )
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
			w->rate_x = 0x36000 ;
			w->rate_y = 0x40000 ;
			w->rate_gx = 0 ;
			w->rate_gy = -0x6000 ;
			ef_jmp_set( w ) ;
			rate_x_dir( w ) ;
			no = 31 ;
		}
		else if( w->em_dist < 48 ) no = 8 ;
		else no = 9 ;
		break ;
	case 2 :
		if( w->em_dist < 52 ) no = 10 ;
		else no = 11 ;
		break ;
	}
	pl_atck_nml( w, no ) ;
}

static void pl00_nml_k02( PLAYER_WORK *w )
{
	if( w->cg_type == 1 ) pl_char_move( w ) ;
	else {
		w->jump_flag = 1 ;
		pl_jump_sub( w ) ;
		if( !land_pos_ck( w ) ) pl_char_move( w ) ;
		else {
			w->routine_3 ++ ;
			land_pos_set( w ) ;
			w->jump_flag = 0 ;
			pl_land_ef_set( w, 0, 0 ) ;
			w->atck_flag = 0 ;
			pl_char_set( w, 3, 32 ) ;
		}
	}
}

static void pl00_nml_k03( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else pl_char_move( w ) ;
}

static void pl00_sit_p00( PLAYER_WORK *w )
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

static void pl00_sit_k00( PLAYER_WORK *w )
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
		pl_atck_nml( w, 17 ) ;
		break ;
	}
}

/****************************************************************/
/*			The normal attacks in a jump						*/
/****************************************************************/
void pl00_jatck_set( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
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

/****************************************************************/
/*			The commands										*/
/****************************************************************/
void pl00_special_ck( PLAYER_WORK *w )
{
	if( cmd_sp_senpu_ck( w ) ) return ;
	if( cmd_sp_syoryu_ck( w ) ) return ;
	if( cmd_sp_hadou_ck( w ) ) return ;
	if( cmd_syoryu_ck( w ) ) return ;
	if( cmd_fire_hadou_ck( w ) ) return ;
	if( cmd_hadou_ck( w ) ) return ;
	if( cmd_senpu_ck( w ) ) return ;
	if( cmd_provoke_ck( w ) ) return ;
	if( cmd_gc00_ck( w ) ) return ;
}

int cmd_gc00_ck( PLAYER_WORK *w )
{
	if( w->gc_attack_ok == 1 && cmd_gc_check( w ) == 1 && pl_sp_ok_ck3( w ) == 1 ){
		w->pl_sp_kind = 7 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 1 ;
		pl_gc_set( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* Shinkuu Tatsumaki Senpuukyaku */
static int cmd_sp_senpu_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( cmd_214214k_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Shin Shoryuken, level 3 only */
static int cmd_sp_syoryu_ck( PLAYER_WORK *w )
{
	if( cmd_23623k_check( w, &w->com_w[10] ) == 1 && super3_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 10 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 2 ;
		pl_com_all_clr( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* Shinkuu Hadouken */
static int cmd_sp_hadou_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( cmd_236236p_check( w, cw ) == 1 && super_ck( w ) == 1 && !w->shot_out_cnt && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Shoryuken */
static int cmd_syoryu_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[0] ;

	if( cmd_623p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Shakunetsu Hadouken */
static int cmd_fire_hadou_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[9] ;

	if( cmd_41236p_check( w, cw ) == 1 && !w->shot_out_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 9 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Hadouken */
static int cmd_hadou_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( cmd_236p_check( w, cw ) == 1 && !w->shot_out_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Tatsumaki Senpuukyaku, on the ground or in the air */
static int cmd_senpu_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( cmd_214k_check( w, cw ) == 1 ){
		if( !w->jump_flag ){
			if( pl_sp_ok_ck( w ) == 1 ){
				pl_special_set( w ) ;
				w->pl_sp_kind = 2 ;
				w->rl_flag = w->rl_waza ;
				w->atck_flag = 1 ;
				pl_sp_kick( w, cw ) ;
				return 1 ;
			}
		}
		else if( pl_sp_ok_ck2( w ) == 1 ){
			pl_special_set( w ) ;
			w->pl_sp_kind = 3 ;
			w->atck_flag = 1 ;
			pl_sp_kick( w, cw ) ;
			return 1 ;
		}
	}
	return 0 ;
}

/* the taunt */
static int cmd_provoke_ck( PLAYER_WORK *w )
{
	if( cmd_start_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->atck_flag = 0 ;
		w->rl_flag = w->rl_waza ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			Whether the special move can be cancelled			*/
/****************************************************************/
int em00_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 6 :
		w->atck_flag = 0 ;
	case 0 :
	case 2 :
		if( w->jump_flag == 0 ) return 1 ;
		break ;
	case 1 :
	case 9 :
		if( w->jump_flag == 0 && !w->shot_out_cnt ) return 1 ;
		else break ;
	case 8 :
		break ;
	case 3 :
		if( w->jump_flag ) return 1 ;
		else break ;
	case 4 :
		if( w->jump_flag == 0 && !w->shot_out_cnt ) return em_super_ck( w ) ;
		break ;
	case 5 :
		if( w->jump_flag == 0 ) return em_super_ck( w ) ;
		break ;
	case 10 :
		if( w->jump_flag == 0 ) return pl_gauge3_cancel_ck( w ) ;
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl00_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl00_sp0,
		pl00_sp1,
		pl00_tatsu,
		pl00_sp3,
		pl00_sp4,
		pl00_shinkuu_tatsu,
		pl00_sp6,
		pl00_sp7,
		pl00_sp8,
		pl00_sp1,
		pl00_spa,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Shoryuken											*/
/*==============================================================*/
static void pl00_sp0( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl00_sp00,
		pl00_sp01,
		pl00_sp02,
		pl00_sp03,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl00_sp00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x40000 ;
		w->rate_y = 0x50000 ;
		break ;
	case 1 :
		w->rate_x = 0x60000 ;
		w->rate_y = 0x70000 ;
		break ;
	case 2 :
		w->rate_x = 0x80000 ;
		w->rate_y = 0x90000 ;
		break ;
	}
	w->rate_gx = -0x8000 ;
	w->rate_gy = -0x6000 ;
	rate_x_dir( w ) ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level ) ;
}

static void pl00_sp01( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl00_sp02( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( !w->rate_x ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl00_sp03( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->atck_flag = 0 ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 3 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Hadouken, and Shakunetsu Hadouken					*/
/*==============================================================*/
static void pl00_sp1( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl00_sp10,
		pl00_sp11,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl00_sp10( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	if( w->pl_sp_kind == 1 ) no = 6 ;
	else no = 9 ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + no ) ;
}

static void pl00_sp11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( w->pl_sp_kind == 1 ) pshl00_set( w, 0 ) ;
		else pshl00_set( w, 1 ) ;
		w->shot_out_cnt ++ ;
	}
}

/*==============================================================*/
/*			Tatsumaki Senpuukyaku								*/
/*==============================================================*/
static void pl00_tatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl00_sp20,
		pl00_sp21,
		pl00_sp22,
		pl00_sp23,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl00_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->jump_flag = 1 ;
	w->low_atck_flag = 1 ;
	ef_jmp_set( w ) ;
	w->rate_y = 0x40000 ;
	w->rate_gx = 0 ;
	w->rate_gy = -0x6000 ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x28000 ;
		w->timer0 = 0 ;
		break ;
	case 1 :
		w->rate_x = 0x32000 ;
		w->timer0 = 2 ;
		break ;
	case 2 :
		w->rate_x = 0x3c000 ;
		w->timer0 = 3 ;
		break ;
	}
	rate_x_dir( w ) ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, 12 ) ;
}

static void pl00_sp21( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( w->rate_y <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 13 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl00_sp22( PLAYER_WORK *w )
{
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		if( -- w->timer0 < 0 ){
			w->routine_3 ++ ;
			w->rate_y = -0x2000 ;
			w->rate_gy = -0x6000 ;
			pl_char_set( w, 2, 16 ) ;
			return ;
		}
	}
	pl_rate_add_x( w ) ;
	pl_char_move( w ) ;
}

static void pl00_sp23( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 0, 17 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Tatsumaki Senpuukyaku in the air					*/
/*==============================================================*/
static void pl00_sp3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl00_sp30,
		pl00_sp31,
		pl00_sp32,
		pl00_sp33,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl00_sp30( PLAYER_WORK *w )
{
	Sint32 spd, acc ;	/* the speed it adds, and its change */

	spd = acc = 0 ;
	w->routine_3 ++ ;
	w->low_atck_flag = 1 ;
	if( w->rate_y >= 0 && w->xyz.y.w.h - w->ground_y > 40 ) w->rate_gy = -0x2000 ;
	if( w->rate_y >= 0 ){
		switch( w->atck_level ){
		case 0 :
			spd = 0x10000 ;
			break ;
		case 1 :
			spd = 0x18000 ;
			break ;
		case 2 :
			spd = 0x20000 ;
			break ;
		}
	}
	if( !w->rate_x ){
		if( w->rl_flag == 0 ) spd = -spd ;
	}
	else if( w->rate_x < 0 ) spd = -spd ;
	w->rate_x += spd ;
	w->rate_gx = acc ;
	super_add( w, 4 ) ;
	w->timer0 = 2 ;
	pl_char_set( w, 2, w->atck_level + 17 ) ;
}

static void pl00_sp31( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ) pl00_sp3_e( w ) ;
	else {
		if( w->cg_type != 0 ){
			w->cg_type = 0 ;
			if( -- w->timer0 == 0 ){
				w->routine_3 ++ ;
				pl_char_set( w, 2, 16 ) ;
				return ;
			}
		}
		pl_char_move( w ) ;
	}
}

static void pl00_sp32( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ) pl00_sp3_e( w ) ;
	else if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->rate_gy = -0x5000 ;
		pl_char_set( w, 0, 51 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl00_sp33( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ) pl00_sp3_e( w ) ;
	else pl_char_move( w ) ;
}

static void pl00_sp3_e( PLAYER_WORK *w )
{
	w->routine_3 = 4 ;
	land_pos_set( w ) ;
	pl_land_sd( w ) ;
	pl_land_ef_set( w, 0, 0 ) ;
	w->jump_flag = 0 ;
	w->atck_flag = 0 ;
	pl_char_set( w, 2, 20 ) ;
}

/*==============================================================*/
/*			Shinkuu Hadouken									*/
/*==============================================================*/
static void pl00_sp4( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl00_sp40,
		pl00_sp41,
		pl00_sp42,
		pl00_sp43,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl00_sp40( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 29 ) ;
}

static void pl00_sp41( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_spcom_ef( w, 13, 70 ) ;
	}
	pl_char_move( w ) ;
}

static void pl00_sp42( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		shl_super_time_set( w ) ;
	}
}

static void pl00_sp43( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else if( w->cg_end_flag == 0 && w->cg_type != 0 ){
		w->cg_type = 0 ;
		pshl00_set( w, w->atck_level + 2 ) ;
		w->shot_out_cnt ++ ;
	}
}

/*==============================================================*/
/*			Shinkuu Tatsumaki Senpuukyaku						*/
/*==============================================================*/
static void pl00_shinkuu_tatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl00_sp50,
		pl00_sp51,
		pl00_sp52,
		pl00_sp53,
		pl00_sp54,
		pl00_sp55,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl00_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0 ;
	w->rate_gx = 0 ;
	w->rate_y = 0x40000 ;
	w->rate_gy = -0x6000 ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 21 ) ;
}

static void pl00_sp51( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_spcom_ef( w, 40, 29 ) ;
	}
	pl_char_move( w ) ;
}

static void pl00_sp52( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		super_time_set( w ) ;
	}
}

static void pl00_sp53( PLAYER_WORK *w )
{
	if( w->cg_type == 0 ){
		if( !w->jump_flag ){
			shl00_ef_set( w, 0 ) ;
			ef_jmp_set( w ) ;
		}
		w->jump_flag = 1 ;
		pl_rate_add_y( w ) ;
		if( w->rate_y < 0 ){
			w->routine_3 ++ ;
			w->timer = w->atck_level * 2 + 1 ;
			pl_char_set( w, 2, w->atck_level + 22 ) ;
		}
	}
	pl_char_move( w ) ;
}

static void pl00_sp54( PLAYER_WORK *w )
{
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		if( -- w->timer == 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, w->atck_level + 25 ) ;
			return ;
		}
	}
	w->xyz.y.l += 0x2000 ;
	pl_char_move( w ) ;
}

static void pl00_sp55( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->routine_3 ++ ;
		pl_char_set( w, 2, 28 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl00_sp6( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl00_sp60,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl00_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	if( ( Rnd() & 1 ) == 0 ) pl_sound_set( w, 16 ) ;
	else pl_sound_set( w, 17 ) ;
	pl_char_set( w, 2, 30 ) ;
}

/*==============================================================*/
/*			Move 7												*/
/*==============================================================*/
static void pl00_sp7( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl00_sp70,
		pl00_sp71,
		pl00_sp72,
		pl00_sp73,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl00_sp70( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0x60000 ;
	w->rate_y = 0x70000 ;
	w->rate_gx = -0x8000 ;
	w->rate_gy = -0x6000 ;
	rate_x_dir( w ) ;
	pl_char_set( w, 2, 38 ) ;
}

static void pl00_sp71( PLAYER_WORK *w )
{
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl00_sp72( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( !w->rate_x ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl00_sp73( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->atck_flag = 0 ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 39 ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*			Move 8												*/
/*==============================================================*/
static void pl00_sp8( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl00_sp80,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl00_sp80( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
	pl_char_set( w, 2, 31 ) ;
}

/*==============================================================*/
/*			Shin Shoryuken										*/
/*==============================================================*/
static void pl00_spa( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl00_spa0,
		pl00_spa1,
		pl00_spa2,
		pl00_spa3,
		pl00_spa4,
		pl_suki_move,
		pl00_spa6,
		pl00_spa7,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl00_spa0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_level = 2 ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 32 ) ;
}

static void pl00_spa1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_spcom_ef( w, 28, 56 ) ;
	}
}

static void pl00_spa2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		w->rate_x = -0x80000 ;
		w->rate_gx = 0x8000 ;
		w->rate_y = 0xa0000 ;
		w->rate_gy = -0x6000 ;
		if( w->rl_flag != 0 ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
		super_time_set( w ) ;
	}
}

static void pl00_spa3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		if( w->att_hit_ok != 1 ){
			w->routine_3 = 6 ;
			w->jump_flag = 1 ;
			pl_char_set( w, 2, 34 ) ;
		}
	}
	else if( w->cg_prm == 1 ){
		w->cg_prm = 0 ;
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
	}
	else if( w->cg_prm == 2 ){
		w->cg_prm = 0 ;
		w->att_hit_ok = 0 ;
	}
}

static void pl00_spa4( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( !w->rate_x ){
		w->rate_x = 0 ;
		w->rate_gx = 0 ;
	}
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, 33 ) ;
	}
	pl_char_move( w ) ;
}

static void pl00_spa6( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( !w->rate_x ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl00_spa7( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->atck_flag = 0 ;
		pl_char_set( w, 2, 35 ) ;
	}
	pl_char_move( w ) ;
}

/****************************************************************/
/*			The throw											*/
/****************************************************************/
void pl00_nage( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl00_nage0,
		pl00_nage1,
		pl00_nage2,
	} ;

	tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl00_nage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag ^= 1 ;
	if( w->catch_pk == 0 ) pl_char_set( w, 2, 36 ) ;
	else pl_char_set( w, 2, 37 ) ;
}

static void pl00_nage1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( !w->catch_pk ) catch_out( w, 62 ) ;
		else catch_out( w, 63 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl00_nage2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->rl_flag ^= 1 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}
