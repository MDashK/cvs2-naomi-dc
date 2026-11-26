/* Orochi Iori (character 31): his win pose, entrance, normal attacks, special moves, super combos
   and throw, each a run of steps by routine_3 from the tables the shared player code calls; most
   of them, and most of the effects they set, are Iori's. */
#include "player.h"
#include "pl1f_def.h"

static void pl1f_win0( PLAYER_WORK *w ) ;
static void pl1f_win1( PLAYER_WORK *w ) ;
static void pl1f_win2( PLAYER_WORK *w ) ;
static void pl1f_win3( PLAYER_WORK *w ) ;
static void pl1f_appear0( PLAYER_WORK *w ) ;
static void pl1f_appear1( PLAYER_WORK *w ) ;
static void pl1f_appear2( PLAYER_WORK *w ) ;
static void pl1f_nml_p00( PLAYER_WORK *w ) ;
static void pl1f_nml_p02( PLAYER_WORK *w ) ;
static void pl1f_nml_k00( PLAYER_WORK *w ) ;
static void pl1f_sit_p00( PLAYER_WORK *w ) ;
static void pl1f_sit_k00( PLAYER_WORK *w ) ;
int cmd_gc1f_ck( PLAYER_WORK *w ) ;
static int cmd_yaotome_ck( PLAYER_WORK *w ) ;
static int cmd_reppa_ck( PLAYER_WORK *w ) ;
static int cmd_kototuki_ck( PLAYER_WORK *w ) ;
static int cmd_oniyaki_ck( PLAYER_WORK *w ) ;
static int cmd_yamibarai_ck( PLAYER_WORK *w ) ;
static int cmd_aoihana_ck( PLAYER_WORK *w ) ;
static int cmd_provoke_ck( PLAYER_WORK *w ) ;
static void pl1f_sp0( PLAYER_WORK *w ) ;
static void pl1f_sp00( PLAYER_WORK *w ) ;
static void pl1f_sp01( PLAYER_WORK *w ) ;
static void pl31_oniyaki2( PLAYER_WORK *w ) ;
static void pl1f_sp03( PLAYER_WORK *w ) ;
static void pl31_yamibarai( PLAYER_WORK *w ) ;
static void pl1f_sp10( PLAYER_WORK *w ) ;
static void pl1f_sp11( PLAYER_WORK *w ) ;
static void pl31_chouhatsu( PLAYER_WORK *w ) ;
static void pl1f_sp20( PLAYER_WORK *w ) ;
static void pl31_kuzukaze( PLAYER_WORK *w ) ;
static void pl31_kuzukaze0( PLAYER_WORK *w ) ;
static void pl1f_sp31( PLAYER_WORK *w ) ;
static void pl1f_sp32( PLAYER_WORK *w ) ;
static void pl1f_sp33( PLAYER_WORK *w ) ;
static void pl31_aoibana( PLAYER_WORK *w ) ;
static void pl1f_sp40( PLAYER_WORK *w ) ;
static void pl31_aoibana1( PLAYER_WORK *w ) ;
static void pl1f_sp410( PLAYER_WORK *w ) ;
static void pl1f_sp411( PLAYER_WORK *w ) ;
static void pl1f_sp412( PLAYER_WORK *w ) ;
static void pl31_aoibana2( PLAYER_WORK *w ) ;
static void pl1f_sp420( PLAYER_WORK *w ) ;
static void pl1f_sp421( PLAYER_WORK *w ) ;
static void pl1f_sp422( PLAYER_WORK *w ) ;
static void pl31_aoibana3( PLAYER_WORK *w ) ;
static void pl1f_sp430( PLAYER_WORK *w ) ;
static void pl1f_sp431( PLAYER_WORK *w ) ;
static void pl1f_sp432( PLAYER_WORK *w ) ;
static void rekka1f_rate_set( PLAYER_WORK *w ) ;
static void rekka1f_rate_set2( PLAYER_WORK *w ) ;
static void pl1f_sp5( PLAYER_WORK *w ) ;
static void pl1f_sp50( PLAYER_WORK *w ) ;
static void pl1f_sp51( PLAYER_WORK *w ) ;
static void pl1f_sp52( PLAYER_WORK *w ) ;
static void pl1f_sp54( PLAYER_WORK *w ) ;
static void pl1f_sp56( PLAYER_WORK *w ) ;
static void pl1f_sp57( PLAYER_WORK *w ) ;
static void pl1f_sp6( PLAYER_WORK *w ) ;
static void pl1f_sp60( PLAYER_WORK *w ) ;
static void pl1f_sp61( PLAYER_WORK *w ) ;
static void pl1f_sp62( PLAYER_WORK *w ) ;
static void pl1f_sp63( PLAYER_WORK *w ) ;
static void pl1f_sp64( PLAYER_WORK *w ) ;
static void pl1f_sp65( PLAYER_WORK *w ) ;
static void pl1f_sp66( PLAYER_WORK *w ) ;
static void pl1f_sp67( PLAYER_WORK *w ) ;
static void pl31_sa7( PLAYER_WORK *w ) ;
static void pl1f_sp70( PLAYER_WORK *w ) ;
static void pl1f_sp71( PLAYER_WORK *w ) ;
static void pl1f_sp72( PLAYER_WORK *w ) ;
static void pl1f_sp73( PLAYER_WORK *w ) ;
static void pl1f_sp74( PLAYER_WORK *w ) ;
static void pl1f_sp75( PLAYER_WORK *w ) ;
static void pl31_ex( PLAYER_WORK *w ) ;
static void pl31_ex0( PLAYER_WORK *w ) ;
static void pl1f_nage0( PLAYER_WORK *w ) ;
static void pl1f_nage1( PLAYER_WORK *w ) ;

void pl1f_init( PLAYER_WORK *w )
{
	w->blade_flag = 1 ;
	shl31_ef_init( w ) ;
}

/****************************************************************/
/*			The win pose										*/
/****************************************************************/
void pl1f_win( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl1f_win0,
		pl1f_win1,
		pl1f_win2,
		pl1f_win3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl1f_win0( PLAYER_WORK *w )
{
	PL1F_LOCAL *lw = PL1F_LW( w ) ;

	w->routine_3 ++ ;
	lw->win_step = 0 ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl1f_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose, by win_no; his laugh, or his words but against Kyo */
static void pl1f_win2( PLAYER_WORK *w )
{
	static Uint8 win_tbl[] = {
		0, 1, 2, 3, 4, 5,
	} ;
	PLAYER_WORK *em = w->em_w ;

	w->routine_3 ++ ;
	if( Rnd() & 1 && em->pl_type != PL_KYO ) pl_sound_set( w, 19 ) ;
	else pl_sound_set( w, 18 ) ;
	pl_char_set( w, 0, win_tbl[w->win_no] + 44 ) ;
}

static void pl1f_win3( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

/****************************************************************/
/*			The entrance										*/
/****************************************************************/
void pl1f_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl1f_appear0,
		pl1f_appear1,
		pl1f_appear2,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl1f_appear0( PLAYER_WORK *w )
{
	if( w->pl_index == Sys->winner ){
		pl_to_normal( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	pl_char_set( w, 0, 36 ) ;
}

static void pl1f_appear1( PLAYER_WORK *w )
{
	if( Sys->move_stop ) return ;
	w->routine_3 ++ ;
	switch( Rnd() & 1 ){
	case 0 :
		pl_speech( w, 0 ) ;
		break ;
	case 1 :
		pl_speech( w, 1 ) ;
		break ;
	}
	pl_char_move( w ) ;
}

static void pl1f_appear2( PLAYER_WORK *w )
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
/*			The normal attacks									*/
/****************************************************************/
void pl1f_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl1f_nml_p00,
		pl_atck_move,
		pl1f_nml_p02,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl1f_nml_k00,
		pl_atck_move,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl1f_sit_p00,
		pl_atck_move,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl1f_sit_k00,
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

/* the punches, near or far; forward and the medium punch, its own */
static void pl1f_nml_p00( PLAYER_WORK *w )
{
#ifdef CVS2_REV2
	PL1F_LOCAL *lw = PL1F_LW( w ) ;
#endif
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_dist < 32 ) no = 0 ;
		else no = 1 ;
		break ;
	case 1 :
		if( w->atck_sw & KEY_FORWARD ) no = 32 ;
#ifdef CVS2_REV2
		else {
			lw->step_no = 0 ;
			if( w->em_dist < 44 ){
				w->routine_3 = 2 ;
				no = 2 ;
			}
			else {
				w->routine_3 = 2 ;
				no = 3 ;
			}
		}
#else
		else if( w->em_dist < 44 ){
			w->routine_3 = 2 ;
			no = 2 ;
		}
		else {
			w->routine_3 = 2 ;
			no = 3 ;
		}
#endif
		break ;
	case 2 :
		if( w->em_dist < 62 ) no = 4 ;
		else no = 5 ;
		break ;
	}
	pl_atck_nml( w, no ) ;
}

/* the medium punch: forward and the heavy punch as it hits gives the next */
static void pl1f_nml_p02( PLAYER_WORK *w )
{
#ifdef CVS2_REV2
	PL1F_LOCAL *lw = PL1F_LW( w ) ;
	Uint16 sw ;

	pl_atck_move( w ) ;
	if( w->att_hit_ok && w->cpu_flag == 0 ){
		if( w->chain_sw ){
			sw = w->chain_sw ;
			w->chain_sw = 0 ;
		}
		else sw = w->pl_sw.on ;
		if( sw & KEY_MP && ( w->pl_sw.now & KEY_LEVER ) == KEY_FORWARD ) lw->step_no = 1 ;
	}
	if( w->cg_type && lw->step_no ){
		w->routine_3 = 1 ;
		pl_atck_nml( w, 33 ) ;
	}
#else
	pl_atck_move( w ) ;
	if( w->att_hit_ok && w->cpu_flag == 0 && ( w->chain_sw & KEY_BUTTON ) == KEY_MP && ( w->atck_sw & KEY_LEVER ) == KEY_FORWARD ){
		w->routine_3 = 1 ;
		pl_atck_nml( w, 33 ) ;
	}
#endif
}

/* the kicks, near or far; forward and the medium kick, its own */
static void pl1f_nml_k00( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_dist < 48 ) no = 6 ;
		else no = 7 ;
		break ;
	case 1 :
		if( w->atck_sw & KEY_FORWARD ) no = 31 ;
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

static void pl1f_sit_p00( PLAYER_WORK *w )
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

static void pl1f_sit_k00( PLAYER_WORK *w )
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
/*			The attacks in the air								*/
/****************************************************************/
void pl1f_jatck_set( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	if( w->atck_level == 0 && w->atck_pk && ( w->atck_sw & KEY_LEVER ) == KEY_BACK ){
		pl_atck_nml( w, 30 ) ;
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

/****************************************************************/
/*			The special moves and super combos					*/
/****************************************************************/
void pl1f_special_ck( PLAYER_WORK *w )
{
	if( cmd_yaotome_ck( w ) ) return ;
	if( cmd_reppa_ck( w ) ) return ;
	if( cmd_kototuki_ck( w ) ) return ;
	if( cmd_oniyaki_ck( w ) ) return ;
	if( cmd_yamibarai_ck( w ) ) return ;
	if( cmd_aoihana_ck( w ) ) return ;
	if( cmd_provoke_ck( w ) ) return ;
	if( cmd_gc1f_ck( w ) ) return ;
}

int cmd_gc1f_ck( PLAYER_WORK *w )
{
	if( w->gc_attack_ok == 1 && cmd_gc_check( w ) == 1 && pl_sp_ok_ck3( w ) == 1 ){
		w->pl_sp_kind = 8 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 1 ;
		pl_gc_set( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* Kin 1211 Shiki Ya Otome */
static int cmd_yaotome_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( cmd_2363214p_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* super combo 7: a dash in flames, and a rise */
static int cmd_reppa_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;

	if( cmd_23623p_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 212 Shiki Kototsuki In */
static int cmd_kototuki_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( cmd_63214k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->atck_flag = 1 ;
		w->rl_flag = w->rl_waza ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 100 Shiki Oniyaki */
static int cmd_oniyaki_ck( PLAYER_WORK *w )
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

/* 108 Shiki Yami Barai, one at a time */
static int cmd_yamibarai_ck( PLAYER_WORK *w )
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

/* 127 Shiki Aoi Hana, and its next blows by the same command */
static int cmd_aoihana_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;
	PL1F_LOCAL *lw = PL1F_LW( w ) ;

	if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 7 && w->pl_sp_kind == 4 ){
		cw->face_flag = 1 ;
		if( cmd_214p_check( w, cw ) == 1 ){
			lw->aoi_next_flag = 1 ;
			lw->aoi_cnt ++ ;
			pl_sp_punch( w, cw ) ;
			pl_com_clr( cw ) ;
			return 1 ;
		}
	}
	else if( cmd_214p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		pl_com_clr( cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the taunt */
static int cmd_provoke_ck( PLAYER_WORK *w )
{
	if( cmd_start_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->atck_flag = 0 ;
		w->rl_flag = w->rl_waza ;
		return 1 ;
	}
	return 0 ;
}

/* whether a move can be cancelled into another */
int em1f_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 2 :
		w->atck_flag = 0 ;
	case 0 :
	case 4 :
	case 5 :
		return 1 ;
	default :
		break ;
	case 1 :
		if( w->shot_out_cnt == 0 ) return 1 ;
		break ;
	case 6 :
	case 7 :
		return em_super_ck( w ) ;
	case 3 :
		break ;
	}
	return 0 ;
}

void pl31_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl1f_sp0,
		pl31_yamibarai,
		pl31_chouhatsu,
		pl31_kuzukaze,
		pl31_aoibana,
		pl1f_sp5,
		pl1f_sp6,
		pl31_sa7,
		pl31_ex,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			100 Shiki Oniyaki									*/
/*==============================================================*/
static void pl1f_sp0( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl1f_sp00,
		pl1f_sp01,
		pl31_oniyaki2,
		pl1f_sp03,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl1f_sp00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x10000 ;
		w->rate_y = 0x50000 ;
		break ;
	case 1 :
		w->rate_x = 0x18000 ;
		w->rate_y = 0x70000 ;
		break ;
	case 2 :
		w->rate_x = 0x20000 ;
		w->rate_y = 0x90000 ;
		break ;
	}
	w->rate_gx = -0x2000 ;
	w->rate_gy = -0x6000 ;
	rate_x_dir( w ) ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level ) ;
}

static void pl1f_sp01( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm != 0 ){
		if( w->rl_flag == 0 ) w->xyz.x.w.h -= 16 ;
		else w->xyz.x.w.h += 16 ;
		w->cg_prm = 0 ;
	}
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
	}
	else if( w->cg_type == 2 ){
		w->cg_type = 1 ;
		pls11_set( w, 0 ) ;
	}
}

static void pl31_oniyaki2( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( !w->rate_x ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl1f_sp03( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	pl_char_move( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->atck_flag = 0 ;
		pl_land_sd( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 3 ) ;
	}
}

/*==============================================================*/
/*			108 Shiki Yami Barai								*/
/*==============================================================*/
static void pl31_yamibarai( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl1f_sp10,
		pl1f_sp11,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl1f_sp10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 6 ) ;
}

static void pl1f_sp11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type != 0 ){
		pshl11_set( w, 0 ) ;
		w->shot_out_cnt ++ ;
		w->routine_3 ++ ;
	}
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl31_chouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl1f_sp20,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl1f_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 2, 9 ) ;
}

/*==============================================================*/
/*			Kuzukaze, a throw (no command calls it)						*/
/*==============================================================*/
static void pl31_kuzukaze( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl31_kuzukaze0,
		pl1f_sp31,
		pl1f_sp32,
		pl1f_sp33,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl31_kuzukaze0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
	pl_char_set( w, 2, 10 ) ;
}

/* the reach: the opponent grabbed, or the miss */
static void pl1f_sp31( PLAYER_WORK *w )
{
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		if( pl_catch_ck( w, 32 ) == 1 ){
			w->routine_3 ++ ;
			super_add( w, 4 ) ;
			pl_char_set( w, 2, 11 ) ;
			pl_catch_sd( w ) ;
			ok_catch( w ) ;
		}
		else w->routine_3 = 4 ;
	}
	else pl_char_move( w ) ;
}

static void pl1f_sp32( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->cg_type ){
		w->routine_3 ++ ;
		catch_out( w, 32 ) ;
		dm_cnt_calc( w, em ) ;
	}
	else pl_char_move( w ) ;
}

static void pl1f_sp33( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->rl_flag ^= 1 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			127 Shiki Aoi Hana: three blows, each asked for		*/
/*==============================================================*/
static void pl31_aoibana( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl1f_sp40,
		pl31_aoibana1,
		pl31_aoibana2,
		pl31_aoibana3,
	} ;

	tbl[w->routine_3]( w ) ;
}

/* the computer's count of blows from em_r_buff2 */
static void pl1f_sp40( PLAYER_WORK *w )
{
	PL1F_LOCAL *lw = PL1F_LW( w ) ;
	Sint32 spd ;

	w->routine_3 ++ ;
	lw->aoi_next_flag = 0 ;
	lw->aoi_cnt = 0 ;
	lw->step_no = 0 ;
	w->rate_y = spd = 0 ;
	w->rate_gy = spd ;
	super_add( w, 4 ) ;
	if( w->cpu_flag ) w->timer = w->em_r_buff2 & 15 ;
	pl_char_set( w, 2, w->atck_level + 12 ) ;
}

/* the first blow */
static void pl31_aoibana1( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl1f_sp410,
		pl1f_sp411,
		pl1f_sp412,
	} ;
	PL1F_LOCAL *lw = PL1F_LW( w ) ;

	tbl[lw->step_no]( w ) ;
}

static void pl1f_sp410( PLAYER_WORK *w )
{
	PL1F_LOCAL *lw = PL1F_LW( w ) ;

	if( w->cg_type ){
		lw->step_no ++ ;
		rekka1f_rate_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl1f_sp411( PLAYER_WORK *w )
{
	PL1F_LOCAL *lw = PL1F_LW( w ) ;

	if( w->cg_type ) pl_rate_add_x( w ) ;
	else lw->step_no ++ ;
	pl_char_move( w ) ;
}

static void pl1f_sp412( PLAYER_WORK *w )
{
	PL1F_LOCAL *lw = PL1F_LW( w ) ;

	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else if( w->cg_prm != 0 ){
		if( w->cpu_flag != 0 ){
			if( w->timer > 0 ) lw->aoi_next_flag = 1 ;
			else lw->aoi_next_flag = 0 ;
		}
		if( lw->aoi_next_flag ){
			w->routine_3 ++ ;
			lw->step_no = 0 ;
			lw->aoi_next_flag = 0 ;
			rekka1f_rate_set( w ) ;
			pl_char_set( w, 2, w->atck_level + 15 ) ;
			return ;
		}
	}
	pl_char_move( w ) ;
}

/* the second blow */
static void pl31_aoibana2( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl1f_sp420,
		pl1f_sp421,
		pl1f_sp422,
	} ;
	PL1F_LOCAL *lw = PL1F_LW( w ) ;

	tbl[lw->step_no]( w ) ;
}

static void pl1f_sp420( PLAYER_WORK *w )
{
	PL1F_LOCAL *lw = PL1F_LW( w ) ;

	if( w->cg_type ){
		lw->step_no ++ ;
		rekka1f_rate_set( w ) ;
#ifdef CVS2_REV2
		w->att_hit_ok = 0 ;
#endif
	}
	pl_char_move( w ) ;
}

static void pl1f_sp421( PLAYER_WORK *w )
{
#ifdef CVS2_REV2
	PLAYER_WORK *em = w->em_w ;
	PL1F_LOCAL *lw = PL1F_LW( w ) ;

	if( w->cg_type ) pl_rate_add_x( w ) ;
	else {
		lw->step_no ++ ;
		if( w->att_hit_ok == 1 ) em->tobi_cnt = 0 ;
	}
#else
	PL1F_LOCAL *lw = PL1F_LW( w ) ;

	if( w->cg_type ) pl_rate_add_x( w ) ;
	else lw->step_no ++ ;
#endif
	pl_char_move( w ) ;
}

static void pl1f_sp422( PLAYER_WORK *w )
{
	PL1F_LOCAL *lw = PL1F_LW( w ) ;

	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else if( w->cg_prm ){
		if( w->cpu_flag == 1 ){
			if( w->timer == 2 ) lw->aoi_next_flag = 1 ;
			else lw->aoi_next_flag = 0 ;
		}
		if( lw->aoi_next_flag ){
			w->routine_3 ++ ;
			lw->step_no = 0 ;
			rekka1f_rate_set( w ) ;
			pl_char_set( w, 2, w->atck_level + 18 ) ;
			return ;
		}
	}
	pl_char_move( w ) ;
}

/* the third blow, from a hop */
static void pl31_aoibana3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl1f_sp430,
		pl1f_sp431,
		pl1f_sp432,
		pl_suki_move,
	} ;
	PL1F_LOCAL *lw = PL1F_LW( w ) ;

	tbl[lw->step_no]( w ) ;
}

static void pl1f_sp430( PLAYER_WORK *w )
{
	PL1F_LOCAL *lw = PL1F_LW( w ) ;

	lw->step_no ++ ;
	rekka1f_rate_set2( w ) ;
	ef_jmp_set( w ) ;
	pl_char_move( w ) ;
}

static void pl1f_sp431( PLAYER_WORK *w )
{
	PL1F_LOCAL *lw = PL1F_LW( w ) ;

	pl_jump_sub( w ) ;
	if( w->rate_y < 0 ){
		lw->step_no ++ ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
	else if( w->cg_type == 0 ) pl_char_move( w ) ;
}

static void pl1f_sp432( PLAYER_WORK *w )
{
	PL1F_LOCAL *lw = PL1F_LW( w ) ;

	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		lw->step_no ++ ;
		pl_char_set( w, 2, w->atck_level + 21 ) ;
	}
	else pl_char_move( w ) ;
}

/* the first two blows' step forward, by the button's strength */
static void rekka1f_rate_set( PLAYER_WORK *w )
{
	static const Sint32 spd_tbl[] = {
		0x60000, -0x3000,
		0x78000, -0x3c00,
		0x90000, -0x4800,
	} ;

	w->rate_x = spd_tbl[w->atck_level * 2] ;
	w->rate_gx = spd_tbl[w->atck_level * 2 + 1] ;
	rate_x_dir( w ) ;
}

/* the third blow's hop */
static void rekka1f_rate_set2( PLAYER_WORK *w )
{
	w->jump_flag = 1 ;
	switch( w->atck_level ){
	case 0 :
		w->rate_x = 0x58000 ;
		w->rate_y = 0x40000 ;
		w->rate_gx = 0 ;
		w->rate_gy = -0x6000 ;
		break ;
	case 1 :
		w->rate_x = 0x64000 ;
		w->rate_y = 0x40000 ;
		w->rate_gx = 0 ;
		w->rate_gy = -0x6000 ;
		break ;
	case 2 :
		w->rate_x = 0x70000 ;
		w->rate_y = 0x40000 ;
		w->rate_gx = 0 ;
		w->rate_gy = -0x6000 ;
		break ;
	}
	rate_x_dir( w ) ;
}

/*==============================================================*/
/*			212 Shiki Kototsuki In								*/
/*==============================================================*/
static void pl1f_sp5( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl1f_sp50,
		pl1f_sp51,
		pl1f_sp52,
		pl_suki_move,
		pl1f_sp54,
		pl_suki_move,
		pl1f_sp56,
		pl1f_sp57,
	} ;

	tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

/* the run, its length by the button's strength */
static void pl1f_sp50( PLAYER_WORK *w )
{
	static const Sint16 time_tbl[] = { 32, 48, 64 } ;

	w->routine_3 ++ ;
	w->timer0 = time_tbl[w->atck_level] ;
	w->rate_x = 0x60000 ;
	w->rate_gx = 0 ;
	rate_x_dir( w ) ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 24 ) ;
}

static void pl1f_sp51( PLAYER_WORK *w )
{
	if( !w->cg_type ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* running: the blow once near the opponent, or the stop once the time is out */
static void pl1f_sp52( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	Sint16 x ;

	pl_char_move( w ) ;
	pl_rate_add_x( w ) ;
	x = ( w->xyz.x.w.h - em->xyz.x.w.h < 0 ) ? em->xyz.x.w.h - w->xyz.x.w.h : w->xyz.x.w.h - em->xyz.x.w.h ;
	if( x < 64 ){
		w->routine_3 = 4 ;
		pl_char_set( w, 2, w->atck_level + 30 ) ;
	}
	else if( -- w->timer0 < 0 ){
		w->routine_3 = 3 ;
		pl_char_set( w, 2, w->atck_level + 27 ) ;
	}
}

/* the blow: guarded, or a hit that catches */
static void pl1f_sp54( PLAYER_WORK *w )
{
	if( w->att_hit_ok != 0 ){
		if( w->att_hit_ok < 0 ){
			w->routine_3 = 5 ;
			pl_char_set( w, 2, w->atck_level + 33 ) ;
		}
		else {
			w->routine_3 = 6 ;
			pl_char_set( w, 2, w->atck_level + 36 ) ;
			ok_catch( w ) ;
		}
	}
	else if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else pl_char_move( w ) ;
}

static void pl1f_sp56( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		quake_set( 1 ) ;
		exp11_set( w, 0, -82, 7 ) ;
		ef_sp_gr_hit_set( w, -85, 0 ) ;
		catch_out( w, w->atck_level + 79 ) ;
	}
}

static void pl1f_sp57( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 1 ){
			w->cg_type = 0 ;
			exp11_set( w, 0, -111, 25 ) ;
		}
		if( w->cg_type == 2 ){
			w->cg_type = 0 ;
			exp11_set( w, 0, -47, 41 ) ;
		}
	}
}

/*==============================================================*/
/*			Kin 1211 Shiki Ya Otome								*/
/*==============================================================*/
static void pl1f_sp6( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl1f_sp60,
		pl1f_sp61,
		pl1f_sp62,
		pl1f_sp63,
		pl1f_sp64,
		pl1f_sp65,
		pl1f_sp66,
		pl1f_sp67,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl1f_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->dir = w->rl_flag ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 39 ) ;
}

static void pl1f_sp61( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		if( w->rl_flag == 0 ) w->rate_x = -0x70000 ;
		else w->rate_x = 0x70000 ;
		w->rate_gx = 0 ;
		pl_spcom_ef( w, 0, 108 ) ;
	}
}

/* the dash, its length by the button's strength */
static void pl1f_sp62( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		super_time_set( w ) ;
		pl_char_set( w, 2, w->atck_level + 40 ) ;
		w->timer0 = ( w->atck_level + 1 ) * 16 ;
	}
}

/* dashing: the hit that starts the blows, the guard, or the run out */
static void pl1f_sp63( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( !w->cg_type ) pl_char_move( w ) ;
	pl_rate_add_x( w ) ;
	if( w->att_hit_ok != 0 ){
		if( w->att_hit_ok == 1 ){
			w->routine_3 ++ ;
			ok_catch( w ) ;
			em->jump_flag = 0 ;
			em->down_flag = 0 ;
			em->stand_flag = 0 ;
			w->muteki_flag = 1 ;
			pl_char_set( w, 2, w->atck_level + 44 ) ;
		}
		else {
			w->routine_3 = 6 ;
			pl_char_set( w, 2, 43 ) ;
		}
	}
	else if( -- w->timer0 == 0 ){
		w->routine_3 = 6 ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
		if( w->rl_flag == 0 ) w->rate_x = -0x30000 ;
		else w->rate_x = 0x30000 ;
		w->rate_gx = 0 ;
	}
}

/* the blows; the end once the opponent is beaten */
static void pl1f_sp64( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		catch_out( w, 45 ) ;
	}
	if( w->cg_end_flag < 0 ){
		if( em->vitality < 0 ){
			w->routine_3 = 8 ;
			pl_char_set( w, 2, w->atck_level + 47 ) ;
		}
		else {
			w->routine_3 ++ ;
			pl_char_set( w, 2, w->atck_level + 50 ) ;
		}
	}
}

/* the last blow, the claw and its fire */
static void pl1f_sp65( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->catch_flag == 0 && w->cg_type == 2 ){
		w->cg_type = 0 ;
		ok_catch( w ) ;
	}
	if( w->cg_prm != 0 ){
		if( w->rl_flag != 0 ) w->xyz.x.w.h += w->cg_prm ;
		else w->xyz.x.w.h -= w->cg_prm ;
		w->cg_prm = 0 ;
	}
	if( w->atck_level == 1 && w->cg_type < 0 ){
		w->cg_type = 0 ;
		w->scroll_stop = 0 ;
		quake_set( 0 ) ;
		ef_sp_gr_hit_set( w, -85, 0 ) ;
		exp11_set( w, 0, -79, 9 ) ;
		catch_dm_calc( w, 57 ) ;
	}
	if( w->atck_level == 2 && w->cg_type < 0 ){
		w->cg_type = 0 ;
		w->scroll_stop = 0 ;
		quake_set( 0 ) ;
		ef_sp_gr_hit_set( w, 24, 0 ) ;
		exp11_set( w, 1, 28, 14 ) ;
		catch_dm_calc( w, 56 ) ;
	}
	if( w->cg_type == 1 ){
		w->routine_3 = 7 ;
		w->cg_type = 0 ;
		quake_set( 1 ) ;
		w->muteki_flag = 0 ;
		switch( w->atck_level ){
		case 0 :
			exp11_set( w, 0, -30, 75 ) ;
			catch_out( w, 42 ) ;
			break ;
		case 1 :
			ef_sp_gr_hit_set( w, -85, 0 ) ;
			exp11_set( w, 0, -79, 9 ) ;
			catch_out( w, 54 ) ;
			break ;
		case 2 :
			ef_sp_gr_hit_set( w, 24, 0 ) ;
			exp11_set( w, 1, 28, 14 ) ;
			catch_out( w, 55 ) ;
			break ;
		}
	}
}

/* the run out after a miss */
static void pl1f_sp66( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else if( w->cg_type == 0 ) pl_rate_add_x( w ) ;
}

static void pl1f_sp67( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		switch( w->atck_level ){
		case 0 :
			exp11_set( w, 0, -62, 91 ) ;
			break ;
		case 1 :
			exp11_set( w, 0, -111, 25 ) ;
			break ;
		case 2 :
			exp11_set( w, 1, 4, 46 ) ;
			break ;
		}
	}
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		switch( w->atck_level ){
		case 0 :
			exp11_set( w, 0, 2, 107 ) ;
			break ;
		case 1 :
			exp11_set( w, 0, -47, 41 ) ;
			break ;
		case 2 :
			exp11_set( w, 1, 60, 30 ) ;
			break ;
		}
	}
	if( w->cg_prm != 0 ){
		if( w->rl_flag != 0 ) w->xyz.x.w.h += w->cg_prm ;
		else w->xyz.x.w.h -= w->cg_prm ;
		w->cg_prm = 0 ;
	}
	if( w->cg_end_flag < 0 ){
		if( w->atck_level == 2 ) w->rl_flag ^= 1 ;
		pl_to_normal( w ) ;
	}
}

/*==============================================================*/
/*			Super combo 7: a dash in flames, and a rise		*/
/*==============================================================*/
static void pl31_sa7( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl1f_sp70,
		pl1f_sp71,
		pl1f_sp72,
		pl1f_sp73,
		pl1f_sp74,
		pl1f_sp75,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl1f_sp70( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0x80000 ;
	w->rate_gx = -0x8000 ;
	combo_calc( w ) ;
	pl_char_set( w, 2, w->atck_level + 62 ) ;
}

static void pl1f_sp71( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_spcom_ef( w, -16, 41 ) ;
	}
	pl_char_move( w ) ;
}

/* the dash, slowing; at its end the rise, its speeds by the strength */
static void pl1f_sp72( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[] = {
		0x80000, 0x80000,
		0xc0000, 0xa0000,
		0xc0000, 0xa0000,
	} ;

	pl_char_move( w ) ;
	if( w->cg_prm == 2 ){
		w->cg_prm = 0 ;
		pls1f_set( w, 4 ) ;
	}
	if( w->cg_type < 0 ){
		w->routine_3 ++ ;
		w->rate_gx = -0x8000 ;
		w->rate_gy = -0x6000 ;
		w->rate_x = spd_tbl[w->atck_level * 2] ;
		w->rate_y = spd_tbl[w->atck_level * 2 + 1] ;
		return ;
	}
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		w->rate_x = 0x80000 ;
		w->rate_gx = -0x8000 ;
	}
	if( w->cg_type == 0 ){
		if( w->sa_stop_flag ){
			w->sa_stop_flag = 0 ;
			super_time_set( w ) ;
			ef_smoke_attack_set( w, 16 ) ;
		}
		if( !w->rl_flag ) w->xyz.x.l -= w->rate_x ;
		else w->xyz.x.l += w->rate_x ;
		w->rate_x += w->rate_gx ;
		if( w->rate_x < 0 ){
			w->rate_x = 0 ;
			w->rate_gx = 0 ;
		}
	}
}

/* the rise */
static void pl1f_sp73( PLAYER_WORK *w )
{
	if( w->rate_x < 0 ) w->routine_3 ++ ;
	else {
		if( w->cg_type == 0 ){
			if( w->jump_flag == 0 ){
				w->jump_flag = 1 ;
				ef_jmp_set( w ) ;
			}
			pl_rate_add_y( w ) ;
		}
		if( !w->rl_flag ) w->xyz.x.l -= w->rate_x ;
		else w->xyz.x.l += w->rate_x ;
		w->rate_x += w->rate_gx ;
	}
	pl_char_move( w ) ;
	if( w->cg_prm == 2 ){
		w->cg_prm = 0 ;
		pls1f_set( w, 4 ) ;
	}
}

static void pl1f_sp74( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( w->rate_y < 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl1f_sp75( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_land_ef_set( w, 0, 0 ) ;
		land_pos_set( w ) ;
		w->atck_flag = 0 ;
		pl_char_set( w, 2, w->atck_level + 65 ) ;
	}
	else if( !w->cg_type ) pl_char_move( w ) ;
}

/*==============================================================*/
/*			The EX move: a pose									*/
/*==============================================================*/
static void pl31_ex( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl31_ex0,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl31_ex0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 68 ) ;
}

/****************************************************************/
/*			The throw											*/
/****************************************************************/
void pl1f_nage( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl1f_nage0,
		pl1f_nage1,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
	if( w->cg_type == 2 ) catch_hosei1( w ) ;
	else catch_hosei0( w ) ;
}

/* by catch_pk: 1 the kick's, a leap back */
static void pl1f_nage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( w->catch_pk != 0 ){
		w->rate_x = -0x40000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0 ;
		w->rate_gy = 0 ;
		if( w->rl_flag != 0 ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
	pl_char_set( w, 2, 60 ) ;
}

static void pl1f_nage1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		if( !w->catch_pk ) catch_out( w, 43 ) ;
		else catch_out( w, 44 ) ;
		ef_phit_blade_set( em, -30, 67 ) ;
	}
	else {
		if( w->cg_type == 2 ) pl_jump_sub( w ) ;
		pl_char_move( w ) ;
	}
}
