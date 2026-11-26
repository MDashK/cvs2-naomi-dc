/* Yun (character 44): his win poses, entrances, normal attacks, special moves, super combos and
   throws, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"

static void pl2c_win0( PLAYER_WORK *w ) ;
static void pl2c_win1( PLAYER_WORK *w ) ;
static void pl2c_win2( PLAYER_WORK *w ) ;
static void pl2c_win3( PLAYER_WORK *w ) ;
static void pl2c_win4( PLAYER_WORK *w ) ;
static void pl2c_appear0( PLAYER_WORK *w ) ;
static void pl2c_appear1( PLAYER_WORK *w ) ;
static void pl2c_appear2( PLAYER_WORK *w ) ;
static void pl2c_appear00( PLAYER_WORK *w ) ;
static void pl2c_appear10( PLAYER_WORK *w ) ;
static void pl2c_appear20( PLAYER_WORK *w ) ;
static void vs02_appear0( PLAYER_WORK *w ) ;
static void vs02_appear1( PLAYER_WORK *w ) ;
static void pl2c_nml_p00( PLAYER_WORK *w ) ;
static void pl2c_nml_p02( PLAYER_WORK *w ) ;
static void pl2c_nml_p03( PLAYER_WORK *w ) ;
static void pl2c_nml_p04( PLAYER_WORK *w ) ;
static void pl2c_nml_p05( PLAYER_WORK *w ) ;
static void pl2c_nml_p06( PLAYER_WORK *w ) ;
static void pl2c_nml_p07( PLAYER_WORK *w ) ;
static void pl2c_nml_k00( PLAYER_WORK *w ) ;
static void pl2c_nml_k02( PLAYER_WORK *w ) ;
static void pl2c_nml_k03( PLAYER_WORK *w ) ;
static void pl44_atck_k4( PLAYER_WORK *w ) ;
static void pl2c_nml_k05( PLAYER_WORK *w ) ;
static void pl2c_nml_k06( PLAYER_WORK *w ) ;
static void pl2c_sit_p00( PLAYER_WORK *w ) ;
static void pl2c_sit_k00( PLAYER_WORK *w ) ;
static void pl2c_sit_k02( PLAYER_WORK *w ) ;
static void pl2c_jatck00( PLAYER_WORK *w ) ;
static int cmd_sp_ren_ck( PLAYER_WORK *w ) ;
static int cmd_sp_maha_ck( PLAYER_WORK *w ) ;
static int cmd_sp_you_ck( PLAYER_WORK *w ) ;
static int cmd_sp_ranbu_ck( PLAYER_WORK *w ) ;
static int cmd_tensin_ck( PLAYER_WORK *w ) ;
static int cmd_tetu_ck( PLAYER_WORK *w ) ;
static int cmd_zetu_ck( PLAYER_WORK *w ) ;
static int cmd_kyuu_ck( PLAYER_WORK *w ) ;
static int cmd_tora_ck( PLAYER_WORK *w ) ;
static int cmd_provoke_ck( PLAYER_WORK *w ) ;
int cmd_gc2c_ck( PLAYER_WORK *w ) ;
static void pl2c_sp0( PLAYER_WORK *w ) ;
static void pl2c_sp00( PLAYER_WORK *w ) ;
static void pl2c_sp01( PLAYER_WORK *w ) ;
static void pl2c_sp1( PLAYER_WORK *w ) ;
static void pl2c_sp10( PLAYER_WORK *w ) ;
static void pl2c_sp11( PLAYER_WORK *w ) ;
static void pl2c_sp12( PLAYER_WORK *w ) ;
static void pl44_nishou( PLAYER_WORK *w ) ;
static void pl2c_sp20( PLAYER_WORK *w ) ;
static void pl2c_sp21( PLAYER_WORK *w ) ;
static void pl2c_sp22( PLAYER_WORK *w ) ;
static void pl2c_sp23( PLAYER_WORK *w ) ;
static void pl2c_sp24( PLAYER_WORK *w ) ;
static void pl2c_sp25( PLAYER_WORK *w ) ;
static void pl2c_sp26( PLAYER_WORK *w ) ;
static void pl2c_sp3( PLAYER_WORK *w ) ;
static void pl2c_sp30( PLAYER_WORK *w ) ;
static void pl2c_sp31( PLAYER_WORK *w ) ;
static void pl2c_sp4( PLAYER_WORK *w ) ;
static void pl2c_sp40( PLAYER_WORK *w ) ;
static void pl2c_sp41( PLAYER_WORK *w ) ;
static void pl2c_sp42( PLAYER_WORK *w ) ;
static void pl2c_sp5( PLAYER_WORK *w ) ;
static void pl2c_sp50( PLAYER_WORK *w ) ;
static void pl2c_sp51( PLAYER_WORK *w ) ;
static void pl2c_sp52( PLAYER_WORK *w ) ;
static void pl2c_sp53( PLAYER_WORK *w ) ;
static void pl2c_sp54( PLAYER_WORK *w ) ;
static void pl2c_sp6( PLAYER_WORK *w ) ;
static void pl2c_sp60( PLAYER_WORK *w ) ;
static void pl2c_sp61( PLAYER_WORK *w ) ;
static void pl2c_sp62( PLAYER_WORK *w ) ;
static void pl2c_sp63( PLAYER_WORK *w ) ;
static void pl44_chouhatsu( PLAYER_WORK *w ) ;
static void pl2c_sp70( PLAYER_WORK *w ) ;
static void pl2c_sp8( PLAYER_WORK *w ) ;
static void pl2c_sp80( PLAYER_WORK *w ) ;
static void pl2c_sp81( PLAYER_WORK *w ) ;
static void pl2c_sp82( PLAYER_WORK *w ) ;
static void pl2c_sp83( PLAYER_WORK *w ) ;
static void pl2c_sp9( PLAYER_WORK *w ) ;
static void pl2c_sp90( PLAYER_WORK *w ) ;
static void pl2c_sp91( PLAYER_WORK *w ) ;
static void pl2c_sp92( PLAYER_WORK *w ) ;
static void pl2c_sp93( PLAYER_WORK *w ) ;
static void pl2c_sp94( PLAYER_WORK *w ) ;
static void pl2c_sp95( PLAYER_WORK *w ) ;
static void pl2c_sp96( PLAYER_WORK *w ) ;
static void pl2c_sp97( PLAYER_WORK *w ) ;
static void pl2c_sp98( PLAYER_WORK *w ) ;
static void pl2c_sp99( PLAYER_WORK *w ) ;
static void pl2c_sp9a( PLAYER_WORK *w ) ;
static void pl2c_spa( PLAYER_WORK *w ) ;
static void pl2c_spa0( PLAYER_WORK *w ) ;
static void pl2c_spa1( PLAYER_WORK *w ) ;
static void pl2c_spa2( PLAYER_WORK *w ) ;
static void pl2c_spa3( PLAYER_WORK *w ) ;
static void pl2c_nage0( PLAYER_WORK *w ) ;
static void pl2c_nage1( PLAYER_WORK *w ) ;
static void pl2c_nage2( PLAYER_WORK *w ) ;
/****************************************************************/
/*			His effects											*/
/****************************************************************/
void pl2c_init( PLAYER_WORK *w )
{
	shl44_ef_init( w ) ;
	pls2c_set( w, 4, 0 ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl2c_win( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl2c_win0,
		pl2c_win1,
		pl2c_win2,
		pl2c_win3,
		pl2c_win4,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl2c_win0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl2c_win1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose by the win; the third is an effect of its own, held a while */
static void pl2c_win2( PLAYER_WORK *w )
{
	static Uint8 win_tbl[] = { 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3 } ;
	int no = win_tbl[w->win_no] ;

	w->routine_3 ++ ;
	w->timer0 = 0 ;
	if( no != 2 ) pl_char_set( w, 0, no + 44 ) ;
	else {
		w->routine_3 ++ ;
		w->timer0 = 35 ;
		pls2c_set( w, 1, 0 ) ;
	}
}

static void pl2c_win3( PLAYER_WORK *w )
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
			pl_speech( w, 6 ) ;
			w->timer0 = 30 ;
			break ;
		case 1 :
		case 3 :
		case 5 :
			if( Rnd() & 1 ){
				pl_speech( w, 5 ) ;
				w->timer0 = 72 ;
			}
			else {
				pl_speech( w, 7 ) ;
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

static void pl2c_win4( PLAYER_WORK *w )
{
	if( w->timer0 ){
		if( -- w->timer0 == 0 ) pl_char_set( w, 0, 46 ) ;
	}
	else score_wait_wait( w ) ;
}

/****************************************************************/
/*			The entrances, his own and against Chun-Li			*/
/****************************************************************/
void pl2c_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl2c_appear0,
		pl2c_appear1,
		pl2c_appear2,
	} ;
	static void ( *tbl2[] )( PLAYER_WORK *w ) = {
		vs02_appear0,
		vs02_appear1,
		pl2c_appear2,
	} ;
	PLAYER_WORK *em = w->em_w ;

	if( em->pl_type == PL_CHUN_LI ) tbl2[w->routine_3]( w ) ;
	else tbl[w->routine_3]( w ) ;
}

/* the second side's own entrance, one of three at random */
static void pl2c_appear0( PLAYER_WORK *w )
{
	if( w->pl_index == Sys->winner ){
		pl_to_normal( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	w->timer1 = 0 ;
	w->type = Rnd() % 3 ;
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
		rate_x_dir( w ) ;
		pl_char_set( w, 0, 81 ) ;
		CpSnd_cm_vo_Req( w, 84 ) ;
		break ;
	case 2 :
		w->timer0 = 0 ;
		pls2c_set( w, 0, 0 ) ;
		pl_char_set( w, 0, 82 ) ;
		break ;
	}
}

static void pl2c_appear1( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl2c_appear00,
		pl2c_appear10,
		pl2c_appear20,
	} ;

	if( Sys->move_stop == 0 ) tbl[w->type]( w ) ;
}

static void pl2c_appear2( PLAYER_WORK *w )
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
static void pl2c_appear00( PLAYER_WORK *w )
{
	int voice_tbl[3] = { 0, 1, 2 } ;

	if( !w->timer1 ){
		pl_char_move( w ) ;
		if( w->cg_type == 1 ){
			w->timer1 ++ ;
			w->timer0 = pl_speech( w, voice_tbl[( Rnd() + Sys->round_no ) % 3] ) ;
		}
	}
	else if( -- w->timer0 == 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 80 ) ;
	}
	else pl_char_move( w ) ;
}

/* the second: he leaps in from behind and lands at his place */
static void pl2c_appear10( PLAYER_WORK *w )
{
	if( !w->timer1 ){
		if( w->timer0 > 0 ){
			w->timer0 -- ;
			return ;
		}
		pl_rate_add( w ) ;
		if( land_pos_ck( w ) == 1 ){
			w->timer1 ++ ;
			w->timer0 = 0 ;
			land_pos_set( w ) ;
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
				pls2c_set( w, 3, 0 ) ;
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
			pl2c_appear2( w ) ;
		}
	}
}

/* the third: his effect's entrance, a voice, then the end */
static void pl2c_appear20( PLAYER_WORK *w )
{
	if( !w->timer1 ){
		pl_char_move( w ) ;
		if( w->cg_type == 1 ){
			w->timer1 ++ ;
			w->timer0 = pl_speech( w, 1 ) ;
		}
	}
	else if( -- w->timer0 == 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 83 ) ;
	}
	else pl_char_move( w ) ;
}

/* against Chun-Li: he drops in once she is ready */
static void vs02_appear0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = w->rate_gx = w->timer0 = 0 ;
	w->rate_y = 0x40000 ;
	w->rate_gy = -0x4000 ;
	pl_char_set( w, 0, 84 ) ;
}

static void vs02_appear1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( !Sys->move_stop && em->timer1 > 0 ){
		if( w->timer0 && -- w->timer0 == 0 ){
			w->routine_3 ++ ;
			pl_char_set( w, 0, 85 ) ;
			return ;
		}
		if( !w->cg_prm ){
			pl_jump_sub( w ) ;
			pl_char_move( w ) ;
		}
		else {
			land_pos_set( w ) ;
			pl_char_move( w ) ;
		}
		if( w->cg_type == 1 ){
			w->cg_type = 0 ;
			w->timer0 = pl_speech( w, 0 ) ;
		}
	}
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl2c_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl2c_nml_p00,
		pl_atck_move,
		pl2c_nml_p02,
		pl2c_nml_p03,
		pl2c_nml_p04,
		pl2c_nml_p05,
		pl2c_nml_p06,
		pl2c_nml_p07,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl2c_nml_k00,
		pl_atck_move,
		pl2c_nml_k02,
		pl2c_nml_k03,
		pl44_atck_k4,
		pl2c_nml_k05,
		pl2c_nml_k06,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl2c_sit_p00,
		pl_atck_move,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl2c_sit_k00,
		pl_atck_move,
		pl2c_sit_k02,
	} ;
	static void ( *j_tbl[] )( PLAYER_WORK *w ) = {
		pl2c_jatck00,
		pl_atck_move,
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
static void pl2c_nml_p00( PLAYER_WORK *w )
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
	pl_atck_nml( w, no ) ;
}

/* the medium punch, on to the heavy one with no direction */
static void pl2c_nml_p02( PLAYER_WORK *w )
{
	Uint16 sw ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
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
static void pl2c_nml_p03( PLAYER_WORK *w )
{
	Uint16 sw ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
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
			pl_rate_dir_x( w ) ;
			pls2c_set( w, 2, 0 ) ;
			pl_char_set( w, 3, 34 ) ;
		}
	}
}

static void pl2c_nml_p04( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/* the light punch: on with the light kick, or again with a light button */
static void pl2c_nml_p05( PLAYER_WORK *w )
{
	Uint16 sw ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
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
		if( w->cg_type < 0 && pl_rensya( w ) == 1 ) w->routine_3 = 0 ;
	}
}

/* and on with the medium punch */
static void pl2c_nml_p06( PLAYER_WORK *w )
{
	Uint16 sw ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else if( !w->cpu_flag && w->att_hit_ok ){
		if( w->chain_sw ){
			sw = w->chain_sw ;
			w->chain_sw = 0 ;
		}
		else sw = w->pl_sw.on ;
		if( sw & KEY_MP && !( w->pl_sw.now & KEY_LEVER ) ){
			w->routine_3 = 4 ;
			w->att_hit_ok = 0 ;
			pl_atck_nml( w, 35 ) ;
		}
	}
}

static void pl2c_nml_p07( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		pl_to_normal( w ) ;
		return ;
	}
	if( w->att_hit_ok ){
		w->att_hit_ok = 0 ;
		w->sp_cancel_flag = 6 ;
	}
}

/* the kicks, near and far; the medium one held forward is a hop */
static void pl2c_nml_k00( PLAYER_WORK *w )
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
	pl_atck_nml( w, no ) ;
}

static void pl2c_nml_k02( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[] = { 0, 0xa0000, 0x60000, 0x80000 } ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else {
		w->rate_x = spd_tbl[w->cg_prm] ;
		w->cg_prm = 0 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
		pl_rate_add_x( w ) ;
		if( w->cg_type ){
			w->jump_flag = 0 ;
			w->xyz.y.w.h = w->ground_y ;
			w->xyz.y.w.l = 0 ;
		}
		else {
			w->jump_flag = 1 ;
			pl_rate_add_y( w ) ;
		}
	}
}

static void pl2c_nml_k03( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else if( w->cg_prm ){
		w->rate_x = 0x100000 ;
		w->cg_prm = 0 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
		pl_rate_add_x( w ) ;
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

static void pl2c_nml_k05( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 = 1 ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		w->atck_flag = 0 ;
		pl_land_ef_set( w, 0, 0 ) ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
	else if( !w->cg_type ) pl_char_move( w ) ;
}

/* the medium kick: a jump on from a hit */
static void pl2c_nml_k06( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_atck_move( w ) ;
	if( w->att_hit_ok ){
		if( w->sjump_flag == +1 ){	/* -1 a short hop, 0 a jump, +1 a super jump */
			em->tobi_cnt = 0 ;
			w->jump_flag = 1 ;
			pl_jump_set( w ) ;
		}
	}
}

/* the crouching punches */
static void pl2c_sit_p00( PLAYER_WORK *w )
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

/* the crouching kicks; the heavy one slides */
static void pl2c_sit_k00( PLAYER_WORK *w )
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
		w->routine_3 = 2 ;
		w->rate_x = 0x30000 ;
		w->rate_gx = 0 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
		pl_atck_nml( w, 17 ) ;
		break ;
	}
}

static void pl2c_sit_k02( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[] = { 0, 0xa0000, 0x20000 } ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
	else {
		w->rate_x = spd_tbl[w->cg_prm] ;
		w->cg_prm = 0 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
		pl_rate_add_x( w ) ;
	}
}

/* in the air: the dive kick to its landing, and the light punch on to the heavy one forward */
static void pl2c_jatck00( PLAYER_WORK *w )
{
	Uint16 sw ;

	if( w->atck_pk ){
		pl_char_move( w ) ;
		if( !w->cg_prm ) pl_rate_add( w ) ;
		if( land_pos_ck( w ) == 1 ){
			w->routine_3 ++ ;
			w->stand_flag = 0 ;
			land_pos_set( w ) ;
			w->jump_flag = 0 ;
			w->atck_flag = 0 ;
			w->chain_sw = 0 ;
			w->chained_flag = 0 ;
			pl_com_clr( &w->sys_com_w[2] ) ;
			pl_to_clr( w ) ;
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
			pl_rate_dir_x( w ) ;
			pl_atck_nml( w, 32 ) ;
			pl_land_sd( w ) ;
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
				pl_atck_nml( w, 36 ) ;
				return ;
			}
		}
		pl_char_move( w ) ;
		pl_jump_sub( w ) ;
		if( land_pos_ck( w ) == 1 ){
			pl_land_set( w ) ;
			pl_land_sd( w ) ;
			pl_land_ef_set( w, 0, 0 ) ;
		}
	}
}

/****************************************************************/
/*			The attacks in the air								*/
/****************************************************************/
void pl2c_jatck_set( PLAYER_WORK *w )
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
		rate_x_dir( w ) ;
		pl_atck_nml( w, 31 ) ;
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
	else if( !w->atck_pk ){
		switch( w->atck_level ){
		case 0 :
			w->atck_type = 2 ;
			w->routine_0 = PL_FIGHT ;
			w->routine_1 = 0 ;
			w->routine_2 = 5 ;
			w->routine_3 = 0 ;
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

/****************************************************************/
/*			The commands										*/
/****************************************************************/
void pl2c_special_ck( PLAYER_WORK *w )
{
	if( cmd_sp_ren_ck( w ) ) return ;
	if( cmd_sp_maha_ck( w ) ) return ;
	if( cmd_sp_you_ck( w ) ) return ;
	if( cmd_sp_ranbu_ck( w ) ) return ;
	if( cmd_tensin_ck( w ) ) return ;
	if( cmd_tetu_ck( w ) ) return ;
	if( cmd_zetu_ck( w ) ) return ;
	if( cmd_kyuu_ck( w ) ) return ;
	if( cmd_tora_ck( w ) ) return ;
	if( cmd_provoke_ck( w ) ) return ;
	if( cmd_gc2c_ck( w ) ) return ;
}

/* 236236p */
static int cmd_sp_ren_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( cmd_236236p_check( w, cw ) == 1 && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		combo_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 236236k, while no shot of his is out */
static int cmd_sp_maha_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[8] ;

	if( cmd_236236k_check( w, cw ) == 1 && !w->shot_out_cnt && super_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 8 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		combo_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 214214p, level 3 */
static int cmd_sp_you_ck( PLAYER_WORK *w )
{
	if( cmd_214214p_check( w, &w->com_w[6] ) == 1 && super3_ck( w ) == 1 && super_ok_ck( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 2 ;
		pl_com_all_clr( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* 214214k, level 3, in the air too: the way it dives by the kick */
static int cmd_sp_ranbu_ck( PLAYER_WORK *w )
{
	if( cmd_214214k_check( w, &w->com_w[9] ) == 1 && !w->shot_out_cnt && super3_ck( w ) == 1 && super_ok_ck2( w ) == 1 ){
		pl_super_set( w ) ;
		w->pl_sp_kind = 9 ;
		w->atck_flag = 1 ;
		w->atck_level = 2 ;
		pl_com_all_clr( w ) ;
		w->dir = 0 ;
		if( w->rl_sw.chg & KEY_MK ) w->dir = 1 ;
		if( w->rl_sw.chg & KEY_HK ) w->dir = 2 ;
		return 1 ;
	}
	return 0 ;
}

/* 63214k */
static int cmd_tensin_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( cmd_63214k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 623p */
static int cmd_tetu_ck( PLAYER_WORK *w )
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

/* 236p */
static int cmd_zetu_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( cmd_236p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 236k */
static int cmd_kyuu_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( cmd_236k_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_kick( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 214p; with two punches at once, its other form */
static int cmd_tora_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( cmd_214p_check( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->timer0 = 1 ;
		if( !cmd_PP_check( w ) ) w->timer0 = 0 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the taunt */
static int cmd_provoke_ck( PLAYER_WORK *w )
{
	if( cmd_start_check( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->atck_flag = 0 ;
		w->rl_flag = w->rl_waza ;
		return 1 ;
	}
	return 0 ;
}

/* forward with the medium punch and kick */
int cmd_gc2c_ck( PLAYER_WORK *w )
{
	if( w->gc_attack_ok == 1 && cmd_gc_check( w ) == 1 && pl_sp_ok_ck3( w ) == 1 ){
		w->pl_sp_kind = 10 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 1 ;
		pl_gc_set( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* 1 when a move may be cancelled */
int em2c_special_ck( PLAYER_WORK *w )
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
		return em_super_ck( w ) ;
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
		pl2c_sp0,
		pl2c_sp1,
		pl44_nishou,
		pl2c_sp3,
		pl2c_sp4,
		pl2c_sp5,
		pl2c_sp6,
		pl44_chouhatsu,
		pl2c_sp8,
		pl2c_sp9,
		pl2c_spa,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			The shoulder, 623p									*/
/*==============================================================*/
static void pl2c_sp0( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl2c_sp00,
		pl2c_sp01,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl2c_sp00( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	w->routine_3 ++ ;
	w->rate_gx = 0 ;
	em->juggle_timer = 0 ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 15 ) ;
}

/* in by the frames' marks, the second by the strength */
static void pl2c_sp01( PLAYER_WORK *w )
{
	static Sint32 spd_tbl[] = { 0, 0x100000, 0x2b0000, 0xc0000, 0xb0000, 0x180000, 0, 0 } ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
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
		pl_rate_add_x( w ) ;
	}
}

/*==============================================================*/
/*			The palm, 236p										*/
/*==============================================================*/
static void pl2c_sp1( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl2c_sp10,
		pl2c_sp11,
		pl2c_sp12,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl2c_sp10( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_gx = 0 ;
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 3 ) ;
}

/* a step in, then a hop as the frames' mark ends */
static void pl2c_sp11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		if( w->cg_prm == 1 ) w->rate_x = 0x60000 ;
		else w->rate_x = 0x1a0000 ;
		w->cg_prm = 0 ;
		pl_rate_dir_x( w ) ;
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

static void pl2c_sp12( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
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
		pl2c_sp20,
		pl2c_sp21,
		pl2c_sp22,
		pl2c_sp23,
		pl2c_sp24,
		pl2c_sp25,
		pl2c_sp26,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

/* the light one is a single kick, from its fourth step */
static void pl2c_sp20( PLAYER_WORK *w )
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
	super_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 6 ) ;
}

static void pl2c_sp21( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = 0x200000 ;
		w->rate_gx = 0 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
		pl_rate_add_x( w ) ;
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

static void pl2c_sp22( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 9 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl2c_sp23( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 = 7 ;
		w->jump_flag = 0 ;
		w->scroll_stop = 0 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 12 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl2c_sp24( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->rate_x = 0x200000 ;
		w->rate_gx = 0 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
		pl_rate_add_x( w ) ;
		w->jump_flag = 1 ;
		w->rate_x = 0 ;
		w->rate_y = 0x50000 ;
		w->rate_gy = -0x8000 ;
	}
}

static void pl2c_sp25( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 9 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl2c_sp26( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_sit( w ) ;
}

/*==============================================================*/
/*			The stamping palm, 214p								*/
/*==============================================================*/
static void pl2c_sp3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl2c_sp30,
		pl2c_sp31,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl2c_sp30( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pls2c_set( w, 2, 0 ) ;
	pshl2c_set( w, 2 ) ;
	if( !w->timer0 ){
		super_add( w, 4 ) ;
		pl_char_set( w, 2, w->atck_level + 18 ) ;
	}
	else pl_char_set( w, 2, 21 ) ;
}

static void pl2c_sp31( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag == 1 ){
		w->cg_end_flag = 0 ;
		quake_set( 0 ) ;
	}
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/*==============================================================*/
/*			The throw, 63214k									*/
/*==============================================================*/
static void pl2c_sp4( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl2c_sp40,
		pl2c_sp41,
		pl2c_sp42,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl2c_sp40( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 29 ) ;
}

/* the grab as the frames' mark comes; a miss goes to its own end */
static void pl2c_sp41( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->atck_flag = 0 ;
		w->cg_type = 0 ;
		if( pl_catch_ck( w, 47 ) == 1 ){
			w->routine_3 ++ ;
			super_add( w, 4 ) ;
			ok_catch( w ) ;
			pl_catch_sd( w ) ;
			pl_sound_set( w, 8 ) ;
			catch_hosei1( w ) ;
		}
		else {
			w->routine_3 = 3 ;
			pl_char_set( w, 2, 30 ) ;
		}
	}
}

static void pl2c_sp42( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->cg_type ){
		w->routine_3 ++ ;
		w->dm_rl_keep = 1 ;
		catch_out( w, 47 ) ;
		dm_cnt_calc( w, em ) ;
		w->rl_flag = w->rl_flag ^ 1 ;
		pl_char_move( w ) ;
	}
	else {
		pl_char_move( w ) ;
		catch_hosei1( w ) ;
	}
}

/*==============================================================*/
/*			The rush, 236236p									*/
/*==============================================================*/
static void pl2c_sp5( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl2c_sp50,
		pl2c_sp51,
		pl2c_sp52,
		pl2c_sp53,
		pl2c_sp54,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl2c_sp50( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 2, w->atck_level + 22 ) ;
}

static void pl2c_sp51( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_spcom_ef( w, -20, 68 ) ;
	}
	pl_char_move( w ) ;
}

static void pl2c_sp52( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		super_time_set( w ) ;
		w->rate_x = 0x140000 ;
		w->rate_gx = 0 ;
	}
}

/* the blows, stepping by the frames' marks, then up */
static void pl2c_sp53( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		pl_to_normal( w ) ;
		return ;
	}
	if( w->cg_prm == 1 ){
		w->cg_prm = 0 ;
		pl_rate_dir_x( w ) ;
	}
	else if( w->cg_prm == 2 ){
		w->cg_prm = 0 ;
		w->rate_x = -0x290000 ;
		w->rate_gx = 0 ;
		pl_rate_dir_x( w ) ;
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

static void pl2c_sp54( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, w->atck_level + 25 ) ;
		pl_land_sd( w ) ;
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
static void pl2c_sp6( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl2c_sp60,
		pl2c_sp61,
		pl2c_sp62,
		pl2c_sp63,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl2c_sp60( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_level = 2 ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 28 ) ;
}

static void pl2c_sp61( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_spcom_ef( w, -16, 72 ) ;
	}
	pl_char_move( w ) ;
}

static void pl2c_sp62( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		super_time_set( w ) ;
		w->rate_x = 0x140000 ;
		w->rate_gx = 0 ;
	}
}

static void pl2c_sp63( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		em->tobi_cnt = 0 ;
		pl_to_normal( w ) ;
	}
	else if( w->cg_type ){
		w->cg_type = 0 ;
		pl_rate_dir_x( w ) ;
	}
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl44_chouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl2c_sp70,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl2c_sp70( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
	provoke_gauge_up( w ) ;
	if( ( Rnd() & 1 ) == 0 ) pl_sound_set( w, 16 ) ;
	else pl_sound_set( w, 17 ) ;
	pl_char_set( w, 2, 0 ) ;
}

/*==============================================================*/
/*			The kick super, 236236k: his shot does the work		*/
/*==============================================================*/
static void pl2c_sp8( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl2c_sp80,
		pl2c_sp81,
		pl2c_sp82,
		pl2c_sp83,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl2c_sp80( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 31 ) ;
}

static void pl2c_sp81( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_spcom_ef( w, 32, 96 ) ;
		pl_sound_set( w, 32 ) ;
	}
	pl_char_move( w ) ;
}

static void pl2c_sp82( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		super_time_set( w ) ;
		pshl2c_set( w, 0 ) ;
	}
}

/* till the shot is gone */
static void pl2c_sp83( PLAYER_WORK *w )
{
	if( !w->shot_w ) w->routine_3 ++ ;
}

/*==============================================================*/
/*			The level 3 dive, 214214k: a throw if it hits		*/
/*==============================================================*/
static void pl2c_sp9( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl2c_sp90,
		pl2c_sp91,
		pl2c_sp92,
		pl2c_sp93,
		pl2c_sp94,
		pl2c_sp95,
		pl2c_sp96,
		pl2c_sp97,
		pl2c_sp98,
		pl2c_sp99,
		pl2c_sp9a,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl2c_sp90( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_level = 2 ;
	combo_calc( w ) ;
	pl_char_set( w, 2, 32 ) ;
}

static void pl2c_sp91( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		pl_spcom_ef( w, -20, 44 ) ;
	}
	pl_char_move( w ) ;
}

static void pl2c_sp92( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		super_time_set( w ) ;
		w->rate_gx = 0 ;
		w->rate_y = 0 ;
		w->rate_gy = -0x8000 ;
		w->rate_x = 0x40000 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
		pl_sound_set( w, 11 ) ;
	}
}

/* down till it hits, bounces off or lands */
static void pl2c_sp93( PLAYER_WORK *w )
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
		ok_catch( w ) ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		em->jump_flag = 0 ;
		em->down_flag = 0 ;
		em->stand_flag = 0 ;
		pshl2c_set( w, 1 ) ;
		pls2c_set( w, 5, 0 ) ;
		pl_sound_set( w, 31 ) ;
		pl_char_set( w, 2, 35 ) ;
		catch_hosei0( w ) ;
		return ;
	}
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		w->routine_3 = 5 ;
		pl_char_set( w, 2, 34 ) ;
	}
}

static void pl2c_sp94( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_char_set( w, 2, 34 ) ;
		pl_land_sd( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
}

static void pl2c_sp95( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
}

/* the throw: once his shot is down */
static void pl2c_sp96( PLAYER_WORK *w )
{
	if( w->shot_w->xyz.y.w.h == w->ground_y ) w->routine_3 ++ ;
}

static void pl2c_sp97( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag == 1 ){
		w->cg_end_flag = 0 ;
		catch_out( w, 75 ) ;
	}
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		w->rate_x = -0x30000 ;
		w->rate_gx = 0 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
	}
}

static void pl2c_sp98( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ) pl_rate_add_x( w ) ;
	else w->routine_3 ++ ;
}

static void pl2c_sp99( PLAYER_WORK *w )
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

static void pl2c_sp9a( PLAYER_WORK *w )
{
	if( w->cg_type ) pl_char_move( w ) ;
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
	}
}

/*==============================================================*/
/*			The EX move, forward with the medium punch and kick	*/
/*==============================================================*/
static void pl2c_spa( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl2c_spa0,
		pl2c_spa1,
		pl2c_spa2,
		pl2c_spa3,
		pl_suki_move,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl2c_spa0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 36 ) ;
}

static void pl2c_spa1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->rate_x = 0x200000 ;
		w->rate_gx = 0 ;
		if( !w->rl_flag ) w->rate_x = -w->rate_x ;
		pl_rate_add_x( w ) ;
		w->rate_gy = -0x6000 ;
		w->rate_x = 0x10000 ;
		w->rate_y = 0x70000 ;
		if( !w->rl_flag ){
			w->rate_x = -w->rate_x ;
			w->rate_gx = -w->rate_gx ;
		}
	}
}

static void pl2c_spa2( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( w->rate_y < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 37 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl2c_spa3( PLAYER_WORK *w )
{
	pl_jump_sub( w ) ;
	if( land_pos_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		land_pos_set( w ) ;
		pl_land_sd( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 38 ) ;
	}
	else pl_char_move( w ) ;
}

/****************************************************************/
/*			The throws											*/
/****************************************************************/
void pl2c_nage( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl2c_nage0,
		pl2c_nage1,
		pl2c_nage2,
	} ;

	tbl[w->routine_3]( w ) ;
	catch_hosei0( w ) ;
}

static void pl2c_nage0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	if( !w->catch_pk ) pl_char_set( w, 2, 2 ) ;
	else {
		w->rl_flag ^= 1 ;
		pl_char_set( w, 2, 1 ) ;
	}
}

static void pl2c_nage1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->cg_type ){
		w->routine_3 ++ ;
		if( !w->catch_pk ){
			catch_out( w, 49 ) ;
			em->muteki_keep_flag = 0 ;
		}
		else catch_out( w, 48 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl2c_nage2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else pl_char_move( w ) ;
}

/* places, x and y; nothing reads them */
static const Sint16 unused_pos_tbl[28][2] = {
	{ -16, 91 }, { -6, 75 }, { -17, 111 }, { -11, 92 }, { -46, 97 }, { -61, 89 }, { -13, 77 },
	{ -24, 67 }, { -10, 57 }, { -46, 59 }, { -62, 51 }, { -3, 88 }, { -52, 83 }, { -50, 116 },
	{ -8, 112 }, { -6, 75 }, { -9, 133 }, { 23, 94 }, { -7, 82 }, { -38, 80 }, { 9, 57 },
	{ -16, 6 }, { 22, 54 }, { -6, 42 }, { -39, 40 }, { 8, 91 }, { 6, 86 }, { -30, 111 },
} ;
