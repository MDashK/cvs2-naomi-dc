/* Sakura (character 11): her win poses, entrances, normal attacks, special moves and super combos, each
   a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl0b_def.h"

static void pl0b_win0( PLAYER_WORK *w ) ;
static void pl0b_win1( PLAYER_WORK *w ) ;
static void pl0b_win2( PLAYER_WORK *w ) ;
static void pl11_t3_end( PLAYER_WORK *w ) ;
static void pl0b_win3( PLAYER_WORK *w ) ;
static void win_0000( PLAYER_WORK *w ) ;
static void win_1000( PLAYER_WORK *w ) ;
static void win_2000( PLAYER_WORK *w ) ;
static void pl0b_appear0( PLAYER_WORK *w ) ;
static void pl0b_appear1( PLAYER_WORK *w ) ;
static void pl0b_appear10( PLAYER_WORK *w ) ;
static void pl0b_appear11( PLAYER_WORK *w ) ;
static void pl0b_appear12( PLAYER_WORK *w ) ;
static void pl0b_appear13( PLAYER_WORK *w ) ;
static void pl0b_appear14( PLAYER_WORK *w ) ;
static void pl0b_appear20( PLAYER_WORK *w ) ;
static void pl0b_appear21( PLAYER_WORK *w ) ;
static void pl0b_appear22( PLAYER_WORK *w ) ;
static void pl0b_appear23( PLAYER_WORK *w ) ;
static void pl0b_nml_p00( PLAYER_WORK *w ) ;
static void pl0b_nml_k00( PLAYER_WORK *w ) ;
static void pl0b_nml_k01( PLAYER_WORK *w ) ;
static void pl0b_sit_p00( PLAYER_WORK *w ) ;
static void pl0b_sit_k00( PLAYER_WORK *w ) ;
int cmd_gc0b_ck( PLAYER_WORK *w ) ;
static int com_sp_hadou_ck( PLAYER_WORK *w ) ;
static int com_sp_midare_ck( PLAYER_WORK *w ) ;
static int com_sp_senpu_ck( PLAYER_WORK *w ) ;
static int com_syouryu_ck( PLAYER_WORK *w ) ;
static int com_otosi_ck( PLAYER_WORK *w ) ;
static int com_hadou_ck2( PLAYER_WORK *w ) ;
static int com_senpu_ck( PLAYER_WORK *w ) ;
static int com_senpu_ck2( PLAYER_WORK *w ) ;
static int com_jsenpu_ck( PLAYER_WORK *w ) ;
static int com_ouka_ck( PLAYER_WORK *w ) ;
static int com_provoke( PLAYER_WORK *w ) ;
static void pl0b_sp0( PLAYER_WORK *w ) ;
static void pl0b_sp00( PLAYER_WORK *w ) ;
static void pl0b_sp01( PLAYER_WORK *w ) ;
static void pl0b_sp02( PLAYER_WORK *w ) ;
static void pl0b_sp1( PLAYER_WORK *w ) ;
static void pl0b_sp10( PLAYER_WORK *w ) ;
static void pl0b_sp11( PLAYER_WORK *w ) ;
static void pl0b_sp12( PLAYER_WORK *w ) ;
static void pl0b_sp13( PLAYER_WORK *w ) ;
static void pl11_shunpuu( PLAYER_WORK *w ) ;
static void pl0b_sp20( PLAYER_WORK *w ) ;
static void pl0b_sp21( PLAYER_WORK *w ) ;
static void pl0b_sp22( PLAYER_WORK *w ) ;
static void pl0b_sp23( PLAYER_WORK *w ) ;
static void pl0b_sp3( PLAYER_WORK *w ) ;
static void pl0b_sp30( PLAYER_WORK *w ) ;
static void pl0b_sp4( PLAYER_WORK *w ) ;
static void pl0b_sp40( PLAYER_WORK *w ) ;
static void pl0b_sp41( PLAYER_WORK *w ) ;
static void pl0b_sp5( PLAYER_WORK *w ) ;
static void pl0b_sp50( PLAYER_WORK *w ) ;
static void pl0b_sp51( PLAYER_WORK *w ) ;
static void pl0b_sp52( PLAYER_WORK *w ) ;
static void pl0b_sp53( PLAYER_WORK *w ) ;
static void pl0b_sp6( PLAYER_WORK *w ) ;
static void pl0b_sp60( PLAYER_WORK *w ) ;
static void pl0b_sp61( PLAYER_WORK *w ) ;
static void pl0b_sp62( PLAYER_WORK *w ) ;
static void pl0b_sp63( PLAYER_WORK *w ) ;
static void pl0b_sp64( PLAYER_WORK *w ) ;
static void pl0b_sp65( PLAYER_WORK *w ) ;
static void pl0b_sp7( PLAYER_WORK *w ) ;
static void pl0b_sp70( PLAYER_WORK *w ) ;
static void pl0b_sp71( PLAYER_WORK *w ) ;
static void pl0b_sp72( PLAYER_WORK *w ) ;
static void pl0b_sp73( PLAYER_WORK *w ) ;
static void pl0b_sp74( PLAYER_WORK *w ) ;
static void pl0b_sp8( PLAYER_WORK *w ) ;
static void pl0b_sp80( PLAYER_WORK *w ) ;
static void pl0b_sp81( PLAYER_WORK *w ) ;
static void pl0b_sp82( PLAYER_WORK *w ) ;
static void pl11_sp9( PLAYER_WORK *w ) ;
static void pl0b_sp90( PLAYER_WORK *w ) ;
static void pl0b_sp91( PLAYER_WORK *w ) ;
static void pl0b_sp92( PLAYER_WORK *w ) ;
static void pl0b_spa( PLAYER_WORK *w ) ;
static void pl0b_spa0( PLAYER_WORK *w ) ;
static void pl0b_spa1( PLAYER_WORK *w ) ;
static void pl0b_spa2( PLAYER_WORK *w ) ;
static void pl0b_spa3( PLAYER_WORK *w ) ;
static void pl0b_spb( PLAYER_WORK *w ) ;
static void pl0b_spb0( PLAYER_WORK *w ) ;
static void pl0b_spb1( PLAYER_WORK *w ) ;
static void pl0b_spb2( PLAYER_WORK *w ) ;
static void pl0b_spc( PLAYER_WORK *w ) ;
static void pl0b_spc0( PLAYER_WORK *w ) ;
static void pl0b_spc1( PLAYER_WORK *w ) ;
static void pl0b_spc2( PLAYER_WORK *w ) ;
static void pl0b_spc3( PLAYER_WORK *w ) ;
static void pl0b_spd( PLAYER_WORK *w ) ;
static void pl0b_spd0( PLAYER_WORK *w ) ;
static void pl0b_spd1( PLAYER_WORK *w ) ;
static void pl0b_spd2( PLAYER_WORK *w ) ;
static void pl0b_spd3( PLAYER_WORK *w ) ;
static void pl0b_spe( PLAYER_WORK *w ) ;
static void pl0b_spe0( PLAYER_WORK *w ) ;
static void pl0b_spe1( PLAYER_WORK *w ) ;
static void pl0b_spe2( PLAYER_WORK *w ) ;
static void pl0b_spe3( PLAYER_WORK *w ) ;
static void pl0b_spe4( PLAYER_WORK *w ) ;
static void pl0b_spe5( PLAYER_WORK *w ) ;
static void pl0b_spe6( PLAYER_WORK *w ) ;
static void pl0b_spe7( PLAYER_WORK *w ) ;
static void pl0b_spe8( PLAYER_WORK *w ) ;
static void pl0b_spe9( PLAYER_WORK *w ) ;
static void pl0b_spea( PLAYER_WORK *w ) ;
static void pl0b_spe_land_set( PLAYER_WORK *w ) ;
static int pshl_vs_atck_ck( PLAYER_WORK *w ) ;
static void pl0b_nage00( PLAYER_WORK *w ) ;
static void pl0b_nage01( PLAYER_WORK *w ) ;
static void pl0b_nage02( PLAYER_WORK *w ) ;
static void pl0b_nage03( PLAYER_WORK *w ) ;
static void pl0b_nage04( PLAYER_WORK *w ) ;
static void pl0b_nage05( PLAYER_WORK *w ) ;
static void pl0b_nage06( PLAYER_WORK *w ) ;
static void pl11_catch_h0( PLAYER_WORK *w ) ;
static void pl0b_nage11( PLAYER_WORK *w ) ;
static void pl0b_nage12( PLAYER_WORK *w ) ;
static void pl0b_nage13( PLAYER_WORK *w ) ;

/****************************************************************/
/*			Her effects											*/
/****************************************************************/
void pl0b_init( PLAYER_WORK *w )
{
	efct0b_set( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl0b_win( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0b_win0,
		pl0b_win1,
		pl0b_win2,
		pl0b_win3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl0b_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
	PL0B_LW( w )->win_step = 0 ;
}

static void pl0b_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl0b_win2( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
}

static void pl11_t3_end( PLAYER_WORK *w )
{
	score_wait_wait( w ) ;
}

/* the pose, by the win's kind */
static void pl0b_win3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		win_0000,
		win_1000,
		win_2000,
		win_1000,
		win_1000,
		win_1000,
	} ;

	tbl[w->win_no]( w ) ;
}

/* a pose, then another of two for a while */
static void win_0000( PLAYER_WORK *w )
{
	switch( PL0B_LW( w )->win_step ){
	case 0 :
		PL0B_LW( w )->win_step ++ ;
		w->timer0 = 30 ;
		pl_char_set( w, 0, 44 ) ;
		break ;
	case 1 :
		if( w->cg_end_flag < 0 ){
			if( Rnd() & 1 ) pl_char_set( w, 0, 88 ) ;
			else pl_char_set( w, 0, 89 ) ;
		}
		else pl_char_move( w ) ;
		if( !w->timer0 ) pl_win_end( w ) ;
		else w->timer0 -- ;
		break ;
	}
}

static void win_1000( PLAYER_WORK *w )
{
	switch( PL0B_LW( w )->win_step ){
	case 0 :
		PL0B_LW( w )->win_step ++ ;
		pl_char_set( w, 0, w->win_no + 44 ) ;
		break ;
	case 1 :
		pl11_t3_end( w ) ;
		break ;
	}
}

/* with an effect once the pose has reached it */
static void win_2000( PLAYER_WORK *w )
{
	switch( PL0B_LW( w )->win_step ){
	case 0 :
		PL0B_LW( w )->win_step ++ ;
		pl_char_set( w, 0, w->win_no + 44 ) ;
		break ;
	case 1 :
		pl_char_move( w ) ;
		if( w->cg_type ){
			PL0B_LW( w )->win_step ++ ;
			w->cg_type = 0 ;
			efct0b_set2( w ) ;
		}
		break ;
	case 2 :
		pl11_t3_end( w ) ;
		break ;
	}
}

/****************************************************************/
/*			The entrances: her own, and against two others		*/
/****************************************************************/
void pl0b_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0b_appear0,
		pl0b_appear1,
	} ;
	static void ( *tbl28[] )( PLAYER_WORK *w ) = {
		pl0b_appear10,
		pl0b_appear11,
		pl0b_appear12,
		pl0b_appear13,
		pl0b_appear14,
	} ;
	static void ( *tbl38[] )( PLAYER_WORK *w ) = {
		pl0b_appear20,
		pl0b_appear21,
		pl0b_appear22,
		pl0b_appear23,
	} ;
	PLAYER_WORK *em = w->em_w ;

	if( em->pl_type == PL_YURI ) tbl28[w->routine_3]( w ) ;
	else if( em->pl_type == PL_ATHENA ) tbl38[w->routine_3]( w ) ;
	else tbl[w->routine_3]( w ) ;
}

static void pl0b_appear0( PLAYER_WORK *w )
{
	if( w->pl_index == Sys->winner ){
		pl_to_normal( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	pl_char_set( w, 0, 36 ) ;
}

static void pl0b_appear1( PLAYER_WORK *w )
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

static void pl0b_appear10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL0B_LW( w )->entry_timer = 42 ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl0b_appear11( PLAYER_WORK *w )
{
	if( !Sys->move_stop ){
		PL0B_LW( w )->entry_timer -- ;
	if( PL0B_LW( w )->entry_timer <= 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 0, 84 ) ;
			PL0B_LW( w )->entry_timer = 40 ;
		}
	}
	pl_char_move( w ) ;
}

static void pl0b_appear12( PLAYER_WORK *w )
{
	PL0B_LW( w )->entry_timer -- ;
	if( PL0B_LW( w )->entry_timer <= 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl0b_appear13( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 85 ) ;
	}
	pl_char_move( w ) ;
}

static void pl0b_appear14( PLAYER_WORK *w )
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

static void pl0b_appear20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl0b_appear21( PLAYER_WORK *w )
{
	if( !Sys->move_stop ){
		w->routine_3 ++ ;
		PL0B_LW( w )->entry_timer = 56 ;
		pl_char_set( w, 0, 84 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl0b_appear22( PLAYER_WORK *w )
{
	PL0B_LW( w )->entry_timer -- ;
	if( PL0B_LW( w )->entry_timer <= 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl0b_appear23( PLAYER_WORK *w )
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
void pl0b_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl0b_nml_p00,
		pl_atck_move,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl0b_nml_k00,
		pl0b_nml_k01,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl0b_sit_p00,
		pl_atck_move,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl0b_sit_k00,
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

/* the punches, near or far */
static void pl0b_nml_p00( PLAYER_WORK *w )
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
		if( w->em_dist < 68 ) no = 4 ;
		else no = 5 ;
		break ;
	}
	pl_atck_nml( w, no ) ;
}

/* the kicks, near or far, and the medium forward */
static void pl0b_nml_k00( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_dist < 48 ) no = 6 ;
		else no = 7 ;
		break ;
	case 1 :
		if( w->atck_sw & KEY_FORWARD ) no = 30 ;
		else if( w->em_dist < 48 ) no = 8 ;
		else no = 9 ;
		break ;
	case 2 :
		if( w->em_dist < 54 ) no = 10 ;
		else no = 11 ;
		break ;
	}
	pl_atck_nml( w, no ) ;
}

/* stepped forward as the kick's frame says */
static void pl0b_nml_k01( PLAYER_WORK *w )
{
	if( w->cg_type ){
		if( w->rl_flag ) w->xyz.x.w.h += 2 ;
		else w->xyz.x.w.h -= 2 ;
	}
	pl_atck_move( w ) ;
}

static void pl0b_sit_p00( PLAYER_WORK *w )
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

static void pl0b_sit_k00( PLAYER_WORK *w )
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
void pl0b_jatck_set( PLAYER_WORK *w )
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
/*			Whether a move can be cancelled						*/
/****************************************************************/
int em0b_special_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 5 :
		if( w->shot_out_cnt ) break ;
		return em_super_ck( w ) ;
	case 7 :
	case 6 :
		return em_super_ck( w ) ;
		break ;
	case 0 :
		if( !w->shot_out_cnt ){
			w->pl_sp_kind = 10 ;
			return 1 ;
		}
		break ;
	case 4 :
		if( w->jump_flag ) return 1 ;
		break ;
	case 11 :
		if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 7 && w->pl_sp_kind == 2 ) return 1 ;
		break ;
	case 1 :
	case 2 :
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			The commands										*/
/****************************************************************/
void pl0b_special_ck( PLAYER_WORK *w )
{
	if( com_sp_hadou_ck( w ) ) return ;
	if( com_sp_midare_ck( w ) ) return ;
	if( com_sp_senpu_ck( w ) ) return ;
	if( com_syouryu_ck( w ) ) return ;
	if( com_hadou_ck2( w ) ) return ;
	if( com_otosi_ck( w ) ) return ;
	if( com_senpu_ck( w ) ) return ;
	if( com_senpu_ck2( w ) ) return ;
	if( com_jsenpu_ck( w ) ) return ;
	if( com_ouka_ck( w ) ) return ;
	if( com_provoke( w ) ) return ;
	if( cmd_gc0b_ck( w ) ) return ;
}

int cmd_gc0b_ck( PLAYER_WORK *w )
{
	if( w->gc_attack_ok == 1 && cmd_gc_check( w ) == 1 && pl_sp_ok_ck3( w ) == 1 ){
		w->pl_sp_kind = 13 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 1 ;
		pl_gc_set( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* Shinkuu Hadouken */
static int com_sp_hadou_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( cmd_236236p_check( w, cw ) == 1 && super_ck( w ) == 1 && !w->shot_out_cnt && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Midare Zakura */
static int com_sp_midare_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( cmd_236236k_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Haru Ichiban */
static int com_sp_senpu_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;

	if( cmd_214214k_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Shouoken */
static int com_syouryu_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( cmd_623p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Sakura Otoshi */
static int com_otosi_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[14] ;

	if( com_623k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 14 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Hadouken */
static int com_hadou_ck2( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[10] ;

	if( cmd_236p_check( w, cw ) == 1 && !w->shot_out_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 10 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Shunpuukyaku */
static int com_senpu_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( cmd_214k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the command again during the Shunpuukyaku, once she is up: its kick kept */
static int com_senpu_ck2( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[11] ;

	if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 7 && w->pl_sp_kind == 2 ){
		cw->face_flag = 1 ;
		if( cmd_214k_check( w, cw ) == 1 && w->jump_flag ){
			PL0B_LW( w )->shunpuu2_flag = 1 ;
			PL0B_LW( w )->shunpuu2_level = 0 ;
			if( w->pl_sw.chg & KEY_HK ) PL0B_LW( w )->shunpuu2_level = 2 ;
			else if( w->pl_sw.chg & KEY_MK ) PL0B_LW( w )->shunpuu2_level = 1 ;
			pl_com_clr( cw ) ;
		}
	}
	return 0 ;
}

/* Shunpuukyaku in the air */
static int com_jsenpu_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( cmd_214k_check( w, cw ) == 1 && w->jump_flag && pl_sp_ok_ck2( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* a kick down from the air, high enough */
static int com_ouka_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[12] ;
	int y ;

	if( cmd_236k_check( w, cw ) == 1 && w->jump_flag ){
		y = 64 ;
		if( w->rate_y < 0 ) y = 88 ;
		if( w->xyz.y.w.h + w->ground_y > y ){
			if( pl_sp_ok_ck2( w ) == 1 ){
				pl_special_set( w ) ;
				w->pl_sp_kind = 12 ;
				w->atck_flag = 1 ;
				pl_sp_kick( w, cw ) ;
				return 1 ;
			}
		}
	}
	return 0 ;
}

/* the taunt */
static int com_provoke( PLAYER_WORK *w )
{
	if( cmd_start_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->atck_flag = 1 ;
		w->rl_flag = w->rl_waza ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl11_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0b_sp0,
		pl0b_sp1,
		pl11_shunpuu,
		pl0b_sp3,
		pl0b_sp4,
		pl0b_sp5,
		pl0b_sp6,
		pl0b_sp7,
		pl0b_sp8,
		pl11_sp9,
		pl0b_spa,
		pl0b_spb,
		pl0b_spc,
		pl0b_spd,
		pl0b_spe,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/* the computer's, the same */
void pl11_cpu_sp_atck( PLAYER_WORK *w )
{
	pl11_sp_atck( w ) ;
}

/*==============================================================*/
/*			A Hadouken held to grow								*/
/*==============================================================*/
static void pl0b_sp0( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0b_sp00,
		pl0b_sp01,
		pl0b_sp02,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl0b_sp00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	PL0B_LW( w )->hadou_btn_flag = 0 ;
	PL0B_LW( w )->hadou_level = 0 ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, 14 ) ;
}

/* its button pressed again while the pose runs makes it one step bigger, up to two */
static void pl0b_sp01( PLAYER_WORK *w )
{
	static Uint16 sw_tbl[] = { 0x100, 0x200, 0x400 } ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		if( PL0B_LW( w )->hadou_btn_flag ){
			PL0B_LW( w )->hadou_btn_flag = 0 ;
			if( PL0B_LW( w )->hadou_level != 2 ){
				PL0B_LW( w )->hadou_level ++ ;
				pl_char_set( w, 2, PL0B_LW( w )->hadou_level + 15 ) ;
				return ;
			}
		}
		w->routine_3 ++ ;
		w->yoke_flag = 1 ;
		w->atck_level = PL0B_LW( w )->hadou_level ;
		pl_char_set( w, 2, w->atck_level + 18 ) ;
	}
	else if( sw_tbl[w->atck_level] & w->rl_sw.on ) PL0B_LW( w )->hadou_btn_flag = 1 ;
}

static void pl0b_sp02( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pl_sound_set( w, 40 ) ;
		w->shot_out_cnt ++ ;
		pshl0b_set( w, 0 ) ;
	}
}

/*==============================================================*/
/*			Shouoken											*/
/*==============================================================*/
static void pl0b_sp1( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0b_sp10,
		pl0b_sp11,
		pl0b_sp12,
		pl0b_sp13,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl0b_sp10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	w->rate_x = 0x60000 ;
	w->rate_gx = 0 ;
	w->rate_gy = -0x6000 ;
	rate_x_dir( w ) ;
	pl_char_set( w, 2, w->atck_level + 10 ) ;
}

/* the run, then up by the button's strength */
static void pl0b_sp11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type < 0 ) pl_rate_add_x( w ) ;
	else if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
		w->rate_x = 0x18000 ;
		w->rate_gx = 0 ;
		w->rate_gy = -0x6000 ;
		switch( w->atck_level ){
		case 0:
			w->rate_y = 0x50000 ;
			break ;
		case 1:
			w->rate_y = 0x60000 ;
			break ;
		case 2:
			w->rate_y = 0x78000 ;
			break ;
		}
		rate_x_dir( w ) ;
	}
}

static void pl0b_sp12( PLAYER_WORK *w )
{
	if( w->rate_y < 0 ) w->rate_gy = -0x5000 ;
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 13 ) ;
	}
	else {
		pl_rate_add_x( w ) ;
		pl_char_move( w ) ;
	}
}

static void pl0b_sp13( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Shunpuukyaku										*/
/*==============================================================*/
static void pl11_shunpuu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0b_sp20,
		pl0b_sp21,
		pl0b_sp22,
		pl0b_sp23,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl0b_sp20( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->stand_flag = 0 ;
	super_add( w, 4 ) ;
	PL0B_LW( w )->shunpuu2_flag = 0 ;
	pl_char_set( w, 2, w->atck_level + 85 ) ;
}

static void pl0b_sp21( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->rate_x = 0x38000 ;
		w->rate_gx = 0 ;
		w->rate_gy = -0x6000 ;
		switch( w->atck_level ){
		case 0:
			w->rate_y = 0x30000 ;
			break ;
		case 1:
			w->rate_y = 0x48000 ;
			break ;
		case 2:
			w->rate_y = 0x60000 ;
			break ;
		}
		rate_x_dir( w ) ;
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
	}
}

/* down: a second one if its command came in the air */
static void pl0b_sp22( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		if( PL0B_LW( w )->shunpuu2_flag ){
			pl_special_set( w ) ;
			w->pl_sp_kind = 11 ;
			w->atck_level = PL0B_LW( w )->shunpuu2_level ;
		}
		else pl_char_set( w, 2, 24 ) ;
	}
	else {
		pl_rate_add_x( w ) ;
		pl_char_move( w ) ;
	}
}

/* the end of a move: back to standing once its frames are done */
static void pl0b_sp23( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl0b_sp3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0b_sp30,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl0b_sp30( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	pl_char_set( w, 2, 9 ) ;
}

/*==============================================================*/
/*			Shunpuukyaku in the air								*/
/*==============================================================*/
static void pl0b_sp4( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0b_sp40,
		pl0b_sp41,
		pl0b_sp23,
	} ;

	tbl[w->routine_3]( w ) ;
}

/* a push on the way she was going, by the button's strength */
static void pl0b_sp40( PLAYER_WORK *w )
{
	Sint32 spd ;

	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	w->stand_flag = 0 ;
	if( w->rate_y >= 0 && w->xyz.y.w.h - w->ground_y > 40 ) w->rate_gy = -0x2800 ;
	switch( w->atck_level ){
	case 0:
		spd = 0xc000 ;
		break ;
	case 1:
		spd = 0x14000 ;
		break ;
	case 2:
		spd = 0x1c000 ;
		break ;
	}
	if( w->dir < 0 ) w->rate_x /= 2 ;
	if( w->rl_flag ){
		if( w->rate_x < 0 ) spd = -spd ;
	}
	else if( w->rate_x <= 0 ) spd = -spd ;
	w->rate_x += spd ;
	w->rate_gx = 0 ;
	pl_char_set( w, 2, 47 ) ;
}

static void pl0b_sp41( PLAYER_WORK *w )
{
	pl_rate_add_x( w ) ;
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 48 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Shinkuu Hadouken									*/
/*==============================================================*/
static void pl0b_sp5( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0b_sp50,
		pl0b_sp51,
		pl0b_sp52,
		pl0b_sp53,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl0b_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 28 ) ;
}

static void pl0b_sp51( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->timer0 = 50 ;
		w->sa_stop_flag = 1 ;
		pl_spcom_ef( w, 16, 58 ) ;
	}
	pl_char_move( w ) ;
}

static void pl0b_sp52( PLAYER_WORK *w )
{
	w->timer0 -- ;
	if( w->timer0 <= 0 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		shl_super_time_set( w ) ;
		pl_char_set( w, 2, 29 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl0b_sp53( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pshl0b_set( w, w->atck_level + 1 ) ;
		w->shot_out_cnt ++ ;
	}
}

/*==============================================================*/
/*			Midare Zakura										*/
/*==============================================================*/
static void pl0b_sp6( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0b_sp60,
		pl0b_sp61,
		pl0b_sp62,
		pl0b_sp63,
		pl0b_sp64,
		pl0b_sp65,
		pl0b_sp23,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl0b_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0x80000 ;
	w->rate_gx = -0x8000 ;
	rate_x_dir( w ) ;
	combo_calc( w ) ;
	pl_char_set( w, 2, w->atck_level + 30 ) ;
}

static void pl0b_sp61( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_spcom_ef( w, 15, 68 ) ;
		ef_smoke_attack_set( w, 16 ) ;
	}
	pl_char_move( w ) ;
}

/* the dash in, till she slows to a stop */
static void pl0b_sp62( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[][2] = {
		{ 0x80000, 0x80000 },
		{ 0x90000, 0x90000 },
		{ 0xa0000, 0xa0000 },
	} ;
	Sint32 spd ;

	pl_char_move( w ) ;
	if( w->cg_type < 0 ){
		w->routine_3 ++ ;
		w->rate_gx = -0x8000 ;
		w->rate_gy = -0x6000 ;
		w->rate_x = spd_tbl[w->atck_level][0] ;
		w->rate_y = spd_tbl[w->atck_level][1] ;
		rate_x_dir( w ) ;
		return ;
	}
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		w->rate_x = 0x80000 ;
		w->rate_gx = -0x8000 ;
		rate_x_dir( w ) ;
	}
	if( !w->cg_type ){
		if( w->sa_stop_flag ){
			w->sa_stop_flag = 0 ;
			super_time_set( w ) ;
		}
		pl_rate_add_x( w ) ;
		if( w->rl_flag ) spd = w->rate_x ;
		else spd = -w->rate_x ;
		if( spd < 0 ){
			w->rate_gx = 0 ;
			w->rate_x = 0 ;
		}
	}
}

static void pl0b_sp63( PLAYER_WORK *w )
{
	Sint32 spd ;

	if( w->rl_flag ) spd = w->rate_x ;
	else spd = -w->rate_x ;
	if( spd < 0 ){
		w->routine_3 ++ ;
		w->rate_x = w->rate_gx = 0 ;
	}
	else {
		if( !w->cg_type ){
			w->jump_flag = 1 ;
			pl_rate_add_y( w ) ;
		}
		pl_rate_add_x( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl0b_sp64( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( w->rate_y < 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl0b_sp65( PLAYER_WORK *w )
{
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->atck_flag = 0 ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_move( w ) ;
	}
	else if( !w->cg_type ) pl_char_move( w ) ;
}

/*==============================================================*/
/*			Haru Ichiban										*/
/*==============================================================*/
static void pl0b_sp7( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0b_sp70,
		pl0b_sp71,
		pl0b_sp72,
		pl0b_sp73,
		pl0b_sp74,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl0b_sp70( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->stand_flag = 1 ;
	w->low_atck_flag = 1 ;
	combo_calc( w ) ;
	pl_char_set( w, 2, w->atck_level + 33 ) ;
}

static void pl0b_sp71( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_spcom_ef( w, -32, 28 ) ;
	}
}

static void pl0b_sp72( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		super_time_set( w ) ;
		w->rate_x = 0x30000 ;
		w->rate_gx = 0 ;
		ef_smoke_attack_set( w, 16 ) ;
	}
}

static void pl0b_sp73( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->rate_gx = -0x4000 ;
	}
	if( w->rate_x >= 0 ) pl_rate_dir_x( w ) ;
}

/* the slides, each frame's step in cg_prm */
static void pl0b_sp74( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		if( w->rl_flag ) w->xyz.x.w.h += w->cg_prm ;
		else w->xyz.x.w.h -= w->cg_prm ;
		w->cg_prm = 0 ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else if( w->rate_x >= 0 ) pl_rate_dir_x( w ) ;
}

/*==============================================================*/
/*			Special move 8: a hop forward						*/
/*==============================================================*/
static void pl0b_sp8( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0b_sp80,
		pl0b_sp81,
		pl0b_sp82,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl0b_sp80( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	switch( w->atck_level ){
	case 0:
		w->rate_x = 0x48000 ;
		break ;
	case 1:
		w->rate_x = 0x60000 ;
		break ;
	case 2:
		w->rate_x = 0x78000 ;
		break ;
	}
	w->rate_gx = 0 ;
	w->rate_y = -0x50000 ;
	w->rate_gy = 0 ;
	rate_x_dir( w ) ;
	pl_rate_add( w ) ;
	pl_char_set( w, 2, w->atck_level + 82 ) ;
}

static void pl0b_sp81( PLAYER_WORK *w )
{
	if( w->att_hit_ok < 0 ){
		w->routine_3 ++ ;
		w->rate_x = -0x8000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x80000 ;
		w->rate_gy = -0x8000 ;
		rate_x_dir( w ) ;
		pl_char_set( w, 2, 76 ) ;
	}
	else {
		if( w->cg_type != 0 ){
			pl_rate_add( w ) ;
			if( land_pos_ck( w ) == 1 ){
				w->routine_3 += 2 ;
				land_pos_set( w ) ;
				w->jump_flag = 0 ;
				pl_land_sd( w ) ;
				pl_char_set( w, 0, 17 ) ;
			}
		}
		pl_char_move( w ) ;
	}
}

static void pl0b_sp82( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		pl_char_set( w, 0, 17 ) ;
	}
}

/*==============================================================*/
/*			Special move 9: a step forward						*/
/*==============================================================*/
static void pl11_sp9( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0b_sp90,
		pl0b_sp91,
		pl0b_sp92,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl0b_sp90( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	w->rate_x = 0x60000 ;
	w->rate_gx = 0 ;
	w->rate_gy = 0 ;
	w->rate_y = 0 ;
	rate_x_dir( w ) ;
	pl_char_set( w, 2, w->atck_level + 74 ) ;
	ef_smoke_attack_set( w, 16 ) ;
}

static void pl0b_sp91( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type < 0 ) pl_rate_add_x( w ) ;
	else if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->rate_x = 0x18000 ;
		w->rate_gx = 0 ;
		rate_x_dir( w ) ;
	}
}

static void pl0b_sp92( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else pl_rate_add_x( w ) ;
}

/*==============================================================*/
/*			Hadouken											*/
/*==============================================================*/
static void pl0b_spa( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0b_spa0,
		pl0b_spa1,
		pl0b_spa2,
		pl0b_spa3,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl0b_spa0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, 14 ) ;
}

static void pl0b_spa1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->yoke_flag = 1 ;
		pl_char_set( w, 2, w->atck_level + 60 ) ;
	}
}

static void pl0b_spa2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pl_sound_set( w, 40 ) ;
		w->shot_out_cnt ++ ;
		PL0B_LW( w )->shot_end_flag = 0 ;
		pshl0b_set( w, 4 ) ;
	}
}

/* held till the shot is done */
static void pl0b_spa3( PLAYER_WORK *w )
{
	if( PL0B_LW( w )->shot_end_flag ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 63 ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The second Shunpuukyaku, from the first's landing	*/
/*==============================================================*/
static void pl0b_spb( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0b_spb0,
		pl0b_spb1,
		pl0b_spb2,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl0b_spb0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 66 ) ;
	w->low_atck_flag = 1 ;
}

static void pl0b_spb1( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 = 3 ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
	}
	else {
		pl_char_move( w ) ;
		if( w->cg_end_flag < 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 0, 51 ) ;
		}
	}
}

static void pl0b_spb2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		land_pos_set( w ) ;
		if( w->atck_level ) pl_to_sit( w ) ;
		else pl_to_normal( w ) ;
	}
}

/*==============================================================*/
/*			A kick down from the air							*/
/*==============================================================*/
static void pl0b_spc( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0b_spc0,
		pl0b_spc1,
		pl0b_spc2,
		pl0b_spc3,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl0b_spc0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	switch( w->atck_level ){
	case 0:
		w->rate_x = 0x34000 ;
		break ;
	case 1:
		w->rate_x = 0x42000 ;
		break ;
	case 2:
		w->rate_x = 0x50000 ;
		break ;
	}
	w->rate_gx = 0 ;
	w->rate_y = -0x30000 ;
	w->rate_gy = -0x6000 ;
	PL0B_LW( w )->kick_hit_cnt = 0 ;
	pl_char_set( w, 2, w->atck_level + 82 ) ;
}

/* down; from the second hit on (att_hit_ok) it no longer hits */
static void pl0b_spc1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		pl_rate_dir( w ) ;
		if( land_pos_ck( w ) == 1 ){
			w->routine_3 += 2 ;
			w->jump_flag = 0 ;
			land_pos_set( w ) ;
			pl_land_sd( w ) ;
			if( w->att_hit_ok ) pl_char_set( w, 2, 77 ) ;
			else pl_char_set( w, 2, 78 ) ;
		}
		else if( w->att_hit_ok ){
			w->att_hit_ok = 0 ;
			PL0B_LW( w )->kick_hit_cnt ++ ;
			if( PL0B_LW( w )->kick_hit_cnt >= 2 ) w->hit_end_flag = 1 ;
		}
	}
}

static void pl0b_spc2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_dir( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 = 4 ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		pl_char_set( w, 0, 17 ) ;
	}
}

static void pl0b_spc3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			The EX move											*/
/*==============================================================*/
static void pl0b_spd( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0b_spd0,
		pl0b_spd1,
		pl0b_spd2,
		pl0b_spd3,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl0b_spd0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0x60000 ;
	w->rate_gx = 0 ;
	w->rate_gy = -0x6000 ;
	rate_x_dir( w ) ;
	pl_char_set( w, 2, 0 ) ;
}

static void pl0b_spd1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type < 0 ) pl_rate_add_x( w ) ;
	else if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
		w->rate_x = 0x18000 ;
		w->rate_gx = 0 ;
		w->rate_gy = -0x6000 ;
		w->rate_y = 0x50000 ;
		rate_x_dir( w ) ;
	}
}

static void pl0b_spd2( PLAYER_WORK *w )
{
	if( w->rate_y < 0 ) w->rate_gy = -0x5000 ;
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 1 ) ;
	}
	else {
		pl_rate_add_x( w ) ;
		pl_char_move( w ) ;
	}
}

static void pl0b_spd3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Sakura Otoshi										*/
/*==============================================================*/
static void pl0b_spe( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl0b_spe0,
		pl0b_spe1,
		pl0b_spe2,
		pl0b_spe3,
		pl0b_spe4,
		pl0b_spe5,
		pl0b_spe6,
		pl0b_spe7,
		pl0b_spe8,
		pl0b_spe9,
		pl0b_spea,
	} ;

	tbl[w->routine_3]( w ) ;
}

/* timer0: the frames before a kick can end the jump; timer1: the punches left */
static void pl0b_spe0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	super_add( w, 4 ) ;
	w->timer0 = 10 ;
	w->timer1 = 3 ;
	PL0B_LW( w )->otoshi_punch_flag = 0 ;
	pl_char_set( w, 2, 36 ) ;
}

static void pl0b_spe1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->jump_flag = 1 ;
		pl_jump_sd( w ) ;
		ef_jmp_set( w ) ;
		w->rate_gx = 0 ;
		w->rate_gy = -0x6000 ;
		switch( w->atck_level ){
		case 0:
			w->rate_x = 0x18000 ;
			w->rate_y = 0x60000 ;
			break ;
		case 1:
			w->rate_x = 0x20000 ;
			w->rate_y = 0x70000 ;
			break ;
		case 2:
			w->rate_x = 0x28000 ;
			w->rate_y = 0x80000 ;
			break ;
		}
		rate_x_dir( w ) ;
	}
}

/* up: a punch hits down, a kick drops her */
static void pl0b_spe2( PLAYER_WORK *w )
{
	if( w->timer1 ){
		if( w->rl_sw.on & KEY_PUNCH ){
			PL0B_LW( w )->otoshi_punch_flag = 1 ;
			w->timer1 -- ;
			w->routine_3 = 4 ;
		}
		else if( w->timer0 == 0 ){
			if( !PL0B_LW( w )->otoshi_punch_flag && w->rl_sw.on & KEY_KICK ){
				w->routine_3 = 9 ;
				w->rate_x = 0 ;
				w->rate_gx = 0 ;
				w->rate_y = 0 ;
				w->rate_gy = -0x5000 ;
				pl_sound_set( w, 7 ) ;
				pl_char_set( w, 0, 51 ) ;
			}
		}
		else w->timer0 -- ;
	}
	if( w->rate_y < 0 ) w->rate_gy = -0x5000 ;
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		pl0b_spe_land_set( w ) ;
	}
	else pl_rate_add_x( w ) ;
}

static void pl0b_spe3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/* a punch: on a hit, or a shot met, she bounces up */
static void pl0b_spe4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->att_hit_ok || pshl_vs_atck_ck( w ) == 1 ){
		w->routine_3 = 8 ;
		w->rate_y = 0x58000 ;
	}
	if( w->rate_y < 0 ) w->rate_gy = -0x5000 ;
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		pl0b_spe_land_set( w ) ;
	}
	else {
		pl_rate_add_x( w ) ;
		pl_char_move( w ) ;
	}
}

static void pl0b_spe5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->rate_y < 0 ) w->rate_gy = -0x5000 ;
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		pl0b_spe_land_set( w ) ;
	}
	else pl_rate_add_x( w ) ;
}

/* landed facing away: the slide back */
static void pl0b_spe6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		pl_rate_add_x( w ) ;
		if( w->rate_x * w->rate_gx > 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 2, 42 ) ;
		}
	}
}

static void pl0b_spe7( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->rl_flag = w->rl_waza ;
		pl_to_normal( w ) ;
	}
}

static void pl0b_spe8( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->rate_y < 0 ) w->rate_gy = -0x5000 ;
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		pl0b_spe_land_set( w ) ;
	}
	else {
		pl_rate_add_x( w ) ;
		if( w->timer1 ){
			w->routine_3 = 2 ;
			w->att_hit_ok = 0 ;
			pl_char_set( w, 2, 46 - w->timer1 ) ;
		}
	}
}

static void pl0b_spe9( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add_y( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->timer0 = 5 ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 0, 17 ) ;
	}
}

static void pl0b_spea( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( --w->timer0 <= 0 ) pl_to_normal( w ) ;
}

/* the landing: after a punch, the pose; else she turns and slides */
static void pl0b_spe_land_set( PLAYER_WORK *w )
{
	land_pos_set( w ) ;
	w->jump_flag = 0 ;
	pl_land_sd( w ) ;
	pl_land_ef_set( w, 0, 0 ) ;
	if( PL0B_LW( w )->otoshi_punch_flag ){
		w->routine_3 = 3 ;
		pl_char_set( w, 2, 39 ) ;
	}
	else {
		w->routine_3 = 6 ;
		w->rl_flag ^= 1 ;
		w->rate_x = -0x20000 ;
		w->rate_gx = 0x2000 ;
		rate_x_dir( w ) ;
		pl_char_set( w, 2, 40 ) ;
	}
}

/* her attack against the shots out: 1 when it meets one */
static int pshl_vs_atck_ck( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	HIT_BOX *box ;

	if( w->cg_adrs->atck_no ){
		box = &w->hit_data_tbl[w->cg_adrs->atck_no].box ;
		ew = shot_top[0] ;
		if( ew ){
			do {
				if( ew->disp_flag && !ew->muteki_flag && ew->be_flag == 1 && ew->routine_0 == 1 && ew->frame_box->body_box0 ){
					if( hit_range_ck( w, ew, box, &ew->body_box_tbl0[ew->frame_box->body_box0] ) == 1 ) return 1 ;
				}
			} while( ( ew = ew->behind_w ) ) ;
		}
	}
	return 0 ;
}

/****************************************************************/
/*			The throws											*/
/****************************************************************/
void pl0b_nage( PLAYER_WORK *w )
{
	static void ( *t_tbl[] )( PLAYER_WORK *w ) = {
		pl0b_nage00,
		pl0b_nage01,
		pl0b_nage02,
		pl0b_nage03,
		pl0b_nage04,
		pl0b_nage05,
		pl0b_nage06,
		pl_suki_move,
	} ;
	static void ( *h_tbl[] )( PLAYER_WORK *w ) = {
		pl11_catch_h0,
		pl0b_nage11,
		pl0b_nage12,
		pl0b_nage13,
		pl_suki_move,
	} ;

	if( w->catch_pk ) h_tbl[w->routine_3]( w ) ;
	else t_tbl[w->routine_3]( w ) ;
	catch_hosei1( w ) ;
}

/* timer0: set once the first hit is in; timer1: set once the one held breaks out */
static void pl0b_nage00( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer = 180 ;
	w->timer0 = 0 ;
	w->timer1 = 0 ;
	w->rl_flag = ( w->rl_flag + 1 ) & 1 ;
	w->rl_waza = ( w->rl_waza + 1 ) & 1 ;
	PL0B_LW( w )->unk_3cd = 0 ;
	pl_char_set( w, 2, 2 ) ;
}

/* the hits on the one held, sped by the buttons */
static void pl0b_nage01( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_furi_check( w ) ;
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		if( !w->timer0 ){
			w->timer0 ++ ;
			catch_dm_calc3( w, 3 ) ;
		}
		else catch_dm_calc3( w, 2 ) ;
		if( em->vitality <= 0 || w->timer1 ){
			w->routine_3 ++ ;
			w->jump_flag = 1 ;
			pl_char_set( w, 2, 3 ) ;
			return ;
		}
	}
	if( w->timer0 && pl_nige_check( w, em ) == 1 ) w->timer1 = 1 ;
}

static void pl0b_nage02( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 4 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl0b_nage03( PLAYER_WORK *w )
{
	PLAYER_WORK *em ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		em = w->em_w ;
		w->routine_3 ++ ;
		w->rate_x = w->rate_gx = w->rate_y = 0 ;
		w->rate_gy = -0x6000 ;
		catch_out( w, 1 ) ;
#ifdef CVS2_REV2
		Vib_req( w->pl_index, 3 ) ;
#endif
		ef_phit_set( w, 28, 70 ) ;
		if( em->down_flag ) em->caught_flag = 0 ;
	}
}

static void pl0b_nage04( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 5 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl0b_nage05( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->rl_flag ^= 1 ;
		pl_to_normal( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl0b_nage06( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	if( w->rate_y < 0 && land_pos_ck( w ) == 1 ){
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_to_normal( w ) ;
		pl_land_sd( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		return ;
	}
	pl_char_move( w ) ;
	pl_char_move( w ) ;
}

static void pl11_catch_h0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 6 ) ;
}

/* in the air: up and over */
static void pl0b_nage11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		w->jump_flag = 1 ;
		ef_phit_set( w, -72, 48 ) ;
		w->rate_gx = 0 ;
		w->rate_y = 0x40000 ;
		w->rate_gy = -0x6000 ;
		if( !w->rl_flag ) w->rate_x = 0x36000 ;
		else w->rate_x = -0x36000 ;
		catch_out( w, 5 ) ;
	}
}

static void pl0b_nage12( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	pl_char_move( w ) ;
	if( w->rate_y < 0 && w->xyz.y.w.h <= w->ground_y + 80 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 7 ) ;
	}
}

static void pl0b_nage13( PLAYER_WORK *w )
{
	pl_rate_add( w ) ;
	pl_char_move( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		land_pos_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_sd( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 8 ) ;
	}
}
