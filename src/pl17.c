/* Iori Yagami (character 17): his win poses, entrances, normal attacks, special moves, super combos
   and throw, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl17_def.h"

static void pl17_t3_0( PLAYER_WORK *w ) ;
static void pl17_t3_1( PLAYER_WORK *w ) ;
static void pl17_t3_2( PLAYER_WORK *w ) ;
static void pl17_t3_2_0( PLAYER_WORK *w ) ;
static void pl17_t3_2_1( PLAYER_WORK *w ) ;
static void pl17_t3_2_2( PLAYER_WORK *w ) ;
static void pl17_t3_2_3( PLAYER_WORK *w ) ;
static void pl17_t3_end( PLAYER_WORK *w ) ;
static void pl17_appear_0( PLAYER_WORK *w ) ;
static void pl17_appear_1( PLAYER_WORK *w ) ;
static void pl17_appear_2( PLAYER_WORK *w ) ;
static void pl17_appear_3( PLAYER_WORK *w ) ;
static void pl17_appear16_0( PLAYER_WORK *w ) ;
static void pl17_appear16_1( PLAYER_WORK *w ) ;
static void pl17_appear16_2( PLAYER_WORK *w ) ;
static void pl17_appear16_3( PLAYER_WORK *w ) ;
static void pl17_appear16_4( PLAYER_WORK *w ) ;
static void pl17_appear10_0( PLAYER_WORK *w ) ;
static void pl17_appear10_1( PLAYER_WORK *w ) ;
static void pl17_appear10_2( PLAYER_WORK *w ) ;
static void pl17_appear10_3( PLAYER_WORK *w ) ;
static void pl17_appear10_4( PLAYER_WORK *w ) ;
static void pl17_appear10_5( PLAYER_WORK *w ) ;
static void pl17_appear10_6( PLAYER_WORK *w ) ;
static void pl17_appear10_7( PLAYER_WORK *w ) ;
static void pl17_appear10_8( PLAYER_WORK *w ) ;
static void pl17_atck_p0( PLAYER_WORK *w ) ;
static void pl17_atck_p2( PLAYER_WORK *w ) ;
static void pl17_atck_k0( PLAYER_WORK *w ) ;
static void pl17_atck_cp0( PLAYER_WORK *w ) ;
static void pl17_atck_ck0( PLAYER_WORK *w ) ;
int pl17_ex_ck( PLAYER_WORK *w ) ;
static int yaotome_ck( PLAYER_WORK *w ) ;
static int saika_ck( PLAYER_WORK *w ) ;
static int kuzukaze_ck( PLAYER_WORK *w ) ;
static int kototsuki_ck( PLAYER_WORK *w ) ;
static int oniyaki_ck( PLAYER_WORK *w ) ;
static int yamibarai_ck( PLAYER_WORK *w ) ;
static int aoibana_ck( PLAYER_WORK *w ) ;
static int chouhatsu_ck( PLAYER_WORK *w ) ;
static void pl17_oniyaki( PLAYER_WORK *w ) ;
static void pl17_oniyaki0( PLAYER_WORK *w ) ;
static void pl17_oniyaki1( PLAYER_WORK *w ) ;
static void pl17_oniyaki2( PLAYER_WORK *w ) ;
static void pl17_oniyaki3( PLAYER_WORK *w ) ;
static void pl17_yamibarai( PLAYER_WORK *w ) ;
static void pl17_yamibarai0( PLAYER_WORK *w ) ;
static void pl17_yamibarai1( PLAYER_WORK *w ) ;
static void pl17_chouhatsu( PLAYER_WORK *w ) ;
static void pl17_chouhatsu0( PLAYER_WORK *w ) ;
static void pl17_chouhatsu1( PLAYER_WORK *w ) ;
static void pl17_chouhatsu2( PLAYER_WORK *w ) ;
static void pl17_kuzukaze( PLAYER_WORK *w ) ;
static void pl17_kuzukaze0( PLAYER_WORK *w ) ;
static void pl17_kuzukaze1( PLAYER_WORK *w ) ;
static void pl17_kuzukaze2( PLAYER_WORK *w ) ;
static void pl17_kuzukaze3( PLAYER_WORK *w ) ;
static void pl17_aoibana( PLAYER_WORK *w ) ;
static void pl17_aoibana0( PLAYER_WORK *w ) ;
static void pl17_aoibana1( PLAYER_WORK *w ) ;
static void pl17_aoibana1_0( PLAYER_WORK *w ) ;
static void pl17_aoibana1_1( PLAYER_WORK *w ) ;
static void pl17_aoibana1_2( PLAYER_WORK *w ) ;
static void pl17_aoibana2( PLAYER_WORK *w ) ;
static void pl17_aoibana2_0( PLAYER_WORK *w ) ;
static void pl17_aoibana2_1( PLAYER_WORK *w ) ;
static void pl17_aoibana2_2( PLAYER_WORK *w ) ;
static void pl17_aoibana3( PLAYER_WORK *w ) ;
static void pl17_aoibana3_0( PLAYER_WORK *w ) ;
static void pl17_aoibana3_1( PLAYER_WORK *w ) ;
static void pl17_aoibana3_2( PLAYER_WORK *w ) ;
static void pl17_aoibana_spd_set( PLAYER_WORK *w ) ;
static void pl17_aoibana_jump_set( PLAYER_WORK *w ) ;
static void pl17_kototsuki( PLAYER_WORK *w ) ;
static void pl17_kototsuki0( PLAYER_WORK *w ) ;
static void pl17_kototsuki1( PLAYER_WORK *w ) ;
static void pl17_kototsuki2( PLAYER_WORK *w ) ;
static void pl17_kototsuki4( PLAYER_WORK *w ) ;
static void pl17_kototsuki6( PLAYER_WORK *w ) ;
static void pl17_kototsuki7( PLAYER_WORK *w ) ;
static void pl17_yaotome( PLAYER_WORK *w ) ;
static void pl17_yaotome0( PLAYER_WORK *w ) ;
static void pl17_yaotome1( PLAYER_WORK *w ) ;
static void pl17_yaotome2( PLAYER_WORK *w ) ;
static void pl17_yaotome3( PLAYER_WORK *w ) ;
static void pl17_yaotome4( PLAYER_WORK *w ) ;
static void pl17_yaotome5( PLAYER_WORK *w ) ;
static void pl17_yaotome6( PLAYER_WORK *w ) ;
static void pl17_yaotome7( PLAYER_WORK *w ) ;
static void pl17_saika( PLAYER_WORK *w ) ;
static void pl17_saika0( PLAYER_WORK *w ) ;
static void pl17_saika1( PLAYER_WORK *w ) ;
static void pl17_saika2( PLAYER_WORK *w ) ;
static void pl17_saika3( PLAYER_WORK *w ) ;
static void pl17_saika4( PLAYER_WORK *w ) ;
static void pl17_ex( PLAYER_WORK *w ) ;
static void pl17_ex0( PLAYER_WORK *w ) ;
static void pl17_ex1( PLAYER_WORK *w ) ;
static void pl17_ex2( PLAYER_WORK *w ) ;
static void pl17_ex3( PLAYER_WORK *w ) ;
static void pl17_catch0( PLAYER_WORK *w ) ;
static void pl17_catch1( PLAYER_WORK *w ) ;

void pl17_ef_set( PLAYER_WORK *w )
{
	w->blade_flag = 1 ;
	shl17_ef_init( w ) ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl17_t3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl17_t3_0,
		pl17_t3_1,
		pl17_t3_2,
		pl17_t3_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl17_t3_0( PLAYER_WORK *w )
{
	PL17_LOCAL *lw = PL17_LW( w ) ;

	w->routine_3 ++ ;
	lw->win_step = 0 ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl17_t3_1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl17_t3_2( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl17_t3_2_0,
		pl17_t3_2_1,
		pl17_t3_2_2,
		pl17_t3_2_3,
	} ;
	PL17_LOCAL *lw = PL17_LW( w ) ;

	tbl[lw->win_step]( w ) ;
}

/* the pose, by win_no; poses 1, 3 and 5 with his words and laugh */
static void pl17_t3_2_0( PLAYER_WORK *w )
{
	static Uint8 tbl[] = { 0, 1, 2, 3, 4, 5 } ;
	PL17_LOCAL *lw = PL17_LW( w ) ;

	switch( w->win_no ){
	case 0 :
	case 2 :
	case 4 :
		w->routine_3 ++ ;
		pl_char_set( w, 0, tbl[w->win_no] + 44 ) ;
		break ;
	case 1 :
	case 3 :
	case 5 :
		lw->win_step ++ ;
		w->timer = pl_voice_set( w, 3 ) ;
		pl_char_set( w, 0, tbl[w->win_no] + 44 ) ;
		break ;
	}
}

static void pl17_t3_2_1( PLAYER_WORK *w )
{
	PL17_LOCAL *lw = PL17_LW( w ) ;

	if( -- w->timer == 0 ){
		lw->win_step ++ ;
		w->timer = pl_voice_set( w, 7 ) ;
		pl_char_set( w, 0, 82 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl17_t3_2_2( PLAYER_WORK *w )
{
	PL17_LOCAL *lw = PL17_LW( w ) ;

	if( -- w->timer == 0 ){
		lw->win_step ++ ;
		pl_sound_set( w, 61 ) ;
		w->timer = 136 ;
		pl_char_set( w, 0, 83 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl17_t3_2_3( PLAYER_WORK *w )
{
	if( -- w->timer == 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl17_t3_end( PLAYER_WORK *w )
{
	pl_act_end( w ) ;
}

/****************************************************************/
/*			The entrances: against Kyo and M. Bison his own		*/
/****************************************************************/
void pl17_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl17_appear_0,
		pl17_appear_1,
		pl17_appear_2,
		pl17_appear_3,
	} ;
	static void ( *tbl16[] )( PLAYER_WORK *w ) = {
		pl17_appear16_0,
		pl17_appear16_1,
		pl17_appear16_2,
		pl17_appear16_3,
		pl17_appear16_4,
	} ;
	static void ( *tbl10[] )( PLAYER_WORK *w ) = {
		pl17_appear10_0,
		pl17_appear10_1,
		pl17_appear10_2,
		pl17_appear10_3,
		pl17_appear10_4,
		pl17_appear10_5,
		pl17_appear10_6,
		pl17_appear10_7,
		pl17_appear10_8,
	} ;
	PLAYER_WORK *em = w->em_w ;

	if( em->pl_type == PL_KYO ) tbl16[w->routine_3]( w ) ;
	else if( em->pl_type == PL_BISON ) tbl10[w->routine_3]( w ) ;
	else tbl[w->routine_3]( w ) ;
}

static void pl17_appear_0( PLAYER_WORK *w )
{
	if( w->pl_index == Sys->winner ){
		pl_nml_set( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	pl_char_set( w, 0, 36 ) ;
}

static void pl17_appear_1( PLAYER_WORK *w )
{
	if( Sys->move_stop ) return ;
	w->routine_3 ++ ;
	switch( random() & 1 ){
	case 0 :
		pl_voice_set( w, 0 ) ;
		w->timer0 = 120 ;
		break ;
	case 1 :
		pl_voice_set( w, 1 ) ;
		w->timer0 = 30 ;
		break ;
	}
	pl_char_move( w ) ;
}

static void pl17_appear_2( PLAYER_WORK *w )
{
	if( -- w->timer0 == 0 ) w->routine_3 ++ ;
	if( w->cg_type == 0 ) pl_char_move( w ) ;
}

static void pl17_appear_3( PLAYER_WORK *w )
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

/* against Kyo: he waits for Kyo's step 3 */
static void pl17_appear16_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 80 ) ;
}

static void pl17_appear16_1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( Sys->move_stop ) return ;
	if( em->routine_3 == 3 ) w->routine_3 ++ ;
}

static void pl17_appear16_2( PLAYER_WORK *w )
{
	if( w->cg_prm == -1 ){
		w->routine_3 ++ ;
		w->timer = pl_voice_set( w, 2 ) ;
	}
	else if( w->cg_prm == 2 ){
		w->cg_prm = 0 ;
		shl17_ef_set( w, 2 ) ;
	}
	else if( w->cg_prm == 1 ){
		w->cg_prm = 0 ;
		shl17_ef_set( w, 1 ) ;
	}
	pl_char_move( w ) ;
}

static void pl17_appear16_3( PLAYER_WORK *w )
{
	if( -- w->timer <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 81 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl17_appear16_4( PLAYER_WORK *w )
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

/* against M. Bison: in from the side, a Yami Barai at him, and a jump back to his place */
static void pl17_appear10_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->scroll_stop = 1 ;
	pl_char_set( w, 0, 84 ) ;
	if( !w->pl_index ) w->xyz.x.l = pl_start_pos[w->pl_index].x.l + 0x800000 ;
	else w->xyz.x.l = pl_start_pos[w->pl_index].x.l - 0x800000 ;
}

static void pl17_appear10_1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( Sys->move_stop ) return ;
	if( em->timer1 ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 85 ) ;
	}
}

static void pl17_appear10_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->rl_flag ^= 1 ;
		pl_char_set( w, 2, 6 ) ;
	}
}

static void pl17_appear10_3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		shl17_shot_set( w, 0 ) ;
		w->shot_out_cnt ++ ;
	}
}

static void pl17_appear10_4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->rl_flag ^= 1 ;
		pl_char_set( w, 0, 10 ) ;
	}
}

static void pl17_appear10_5( PLAYER_WORK *w )
{
	int x ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 33 ) ;
		x = pl_start_pos[w->pl_index].x.l - w->xyz.x.l ;	/* the way back to his place */
		x = x / 20 * 15 / 16 ;
		w->rate_x = x ;
		w->rate_gx = 0 ;
		w->rate_y = 0x3e000 ;
		w->rate_gy = -0x6000 ;
	}
}

static void pl17_appear10_6( PLAYER_WORK *w )
{
	if( !w->cg_type ) pl_move( w ) ;
	pl_char_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		pl_floor_set( w ) ;
		w->xyz.x.l = pl_start_pos[w->pl_index].x.l ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		w->routine_3 ++ ;
		pl_char_set( w, 0, 35 ) ;
		w->scroll_stop = 0 ;
	}
}

static void pl17_appear10_7( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 0 ) ;
		w->timer0 = pl_voice_set( w, 1 ) ;
	}
}

static void pl17_appear10_8( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->timer0 -- ) pl_nml_set( w ) ;
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl17_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl17_atck_p0,
		pl_atck_wait,
		pl17_atck_p2,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl17_atck_k0,
		pl_atck_wait,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl17_atck_cp0,
		pl_atck_wait,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl17_atck_ck0,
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

/* the punches, near or far; forward and the medium punch, its own, and the medium punch's next */
static void pl17_atck_p0( PLAYER_WORK *w )
{
	PL17_LOCAL *lw = PL17_LW( w ) ;
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_dist < 32 ) no = 0 ;
		else no = 1 ;
		break ;
	case 1 :
		if( w->atck_sw & KEY_FORWARD ) no = 32 ;
		else {
			lw->move_step = 0 ;
			if( w->em_dist < 44 ){
				w->routine_3 = 2 ;
				no = 2 ;
			}
			else {
				w->routine_3 = 2 ;
				no = 3 ;
			}
		}
		break ;
	case 2 :
		if( w->em_dist < 66 ) no = 4 ;
		else no = 5 ;
		break ;
	}
	pl_atck_set( w, no ) ;
}

/* the medium punch: forward and the heavy punch once it hits gives the next */
static void pl17_atck_p2( PLAYER_WORK *w )
{
	PL17_LOCAL *lw = PL17_LW( w ) ;
	Uint16 sw ;

	pl_atck_wait( w ) ;
	if( w->att_hit_ok && w->cpu_flag == 0 ){
		if( w->chain_sw ){
			sw = w->chain_sw ;
			w->chain_sw = 0 ;
		}
		else sw = w->pl_sw.on ;
		if( sw & KEY_MP && ( w->pl_sw.now & KEY_LEVER ) == KEY_FORWARD ) lw->move_step = 1 ;
	}
	if( w->cg_type && lw->move_step ){
		w->routine_3 = 1 ;
		pl_atck_set( w, 33 ) ;
	}
}

/* the kicks, near or far; forward and the medium kick, its own */
static void pl17_atck_k0( PLAYER_WORK *w )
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
	pl_atck_set( w, no ) ;
}

static void pl17_atck_cp0( PLAYER_WORK *w )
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

static void pl17_atck_ck0( PLAYER_WORK *w )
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
void pl17_jatck( PLAYER_WORK *w )
{
	w->routine_3 = 3 ;
	if( w->atck_level == 0 && w->atck_pk && ( w->atck_sw & KEY_LEVER ) == KEY_BACK ){
		pl_atck_set( w, 30 ) ;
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

/****************************************************************/
/*			The commands										*/
/****************************************************************/
void pl17_com_ck( PLAYER_WORK *w )
{
	if( yaotome_ck( w ) ) return ;
	if( saika_ck( w ) ) return ;
	if( kuzukaze_ck( w ) ) return ;
	if( kototsuki_ck( w ) ) return ;
	if( oniyaki_ck( w ) ) return ;
	if( yamibarai_ck( w ) ) return ;
	if( aoibana_ck( w ) ) return ;
	if( chouhatsu_ck( w ) ) return ;
	if( pl17_ex_ck( w ) ) return ;
}

int pl17_ex_ck( PLAYER_WORK *w )
{
	if( w->gc_attack_ok == 1 && com_6mpmk( w ) == 1 && pl_ex_ok_ck( w ) == 1 ){
		w->pl_sp_kind = 8 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 1 ;
		pl_ex_set( w ) ;
		return 1 ;
	}
	return 0 ;
}

/* Kin 1211 Shiki Ya Otome */
static int yaotome_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( com_236321p( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Ura 316 Shiki Saika */
static int saika_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;

	if( com_214123p( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && !w->shot_out_cnt && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Kuzukaze */
static int kuzukaze_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( com_632146p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->rl_flag = w->rl_waza ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 212 Shiki Kototsuki In */
static int kototsuki_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( com_63214k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->atck_flag = 1 ;
		w->rl_flag = w->rl_waza ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* 100 Shiki Oniyaki */
static int oniyaki_ck( PLAYER_WORK *w )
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

/* 108 Shiki Yami Barai, one at a time */
static int yamibarai_ck( PLAYER_WORK *w )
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

/* 127 Shiki Aoi Hana, and its next blows by the same command */
static int aoibana_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;
	PL17_LOCAL *lw = PL17_LW( w ) ;

	if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 7 && w->pl_sp_kind == 4 ){
		cw->face_flag = 1 ;
		if( com_214p( w, cw ) == 1 ){
			lw->next_flag = 1 ;
			lw->hana_cnt ++ ;
			pl_sp_start_p( w, cw ) ;
			com_clear( cw ) ;
			return 1 ;
		}
	}
	else if( com_214p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		com_clear( cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* the taunt */
static int chouhatsu_ck( PLAYER_WORK *w )
{
	if( com_start( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->atck_flag = 0 ;
		w->rl_flag = w->rl_waza ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			Whether the special move can be cancelled			*/
/****************************************************************/
int pl17_cancel_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 2 :
	case 3 :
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
	case 7 :
		if( w->shot_out_cnt ) break ;
	case 6 :
		return pl_gauge_cancel_ck( w ) ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves									*/
/****************************************************************/
void pl17_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl17_oniyaki,
		pl17_yamibarai,
		pl17_chouhatsu,
		pl17_kuzukaze,
		pl17_aoibana,
		pl17_kototsuki,
		pl17_yaotome,
		pl17_saika,
		pl17_ex,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			100 Shiki Oniyaki									*/
/*==============================================================*/
static void pl17_oniyaki( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl17_oniyaki0,
		pl17_oniyaki1,
		pl17_oniyaki2,
		pl17_oniyaki3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl17_oniyaki0( PLAYER_WORK *w )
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
	pl_spd_dir_set( w ) ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level ) ;
}

static void pl17_oniyaki1( PLAYER_WORK *w )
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
		pl_jump_se_set( w ) ;
		ef_hop_set( w ) ;
	}
	else if( w->cg_type == 2 ){
		w->cg_type = 1 ;
		shl17_ef_set( w, 0 ) ;
	}
}

static void pl17_oniyaki2( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( !w->rate_x ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl17_oniyaki3( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	pl_char_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->atck_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, w->atck_level + 3 ) ;
	}
}

/*==============================================================*/
/*			108 Shiki Yami Barai								*/
/*==============================================================*/
static void pl17_yamibarai( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl17_yamibarai0,
		pl17_yamibarai1,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl17_yamibarai0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 6 ) ;
}

static void pl17_yamibarai1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type != 0 ){
		shl17_shot_set( w, 0 ) ;
		w->shot_out_cnt ++ ;
		w->routine_3 ++ ;
	}
}

/*==============================================================*/
/*			The taunt											*/
/*==============================================================*/
static void pl17_chouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl17_chouhatsu0,
		pl17_chouhatsu1,
		pl17_chouhatsu2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl17_chouhatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
	pl_chouhatsu_set( w ) ;
	pl_char_set( w, 2, 9 ) ;
}

static void pl17_chouhatsu1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( !( random() & 1 ) ){
			pl_sound_set( w, 16 ) ;
			w->timer = 99 ;
		}
		else {
			pl_sound_set( w, 17 ) ;
			w->timer = 104 ;
		}
	}
}

static void pl17_chouhatsu2( PLAYER_WORK *w )
{
	if( -- w->timer == 0 ){
		w->routine_3 ++ ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
}

/*==============================================================*/
/*			Kuzukaze: the throw by 632146						*/
/*==============================================================*/
static void pl17_kuzukaze( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl17_kuzukaze0,
		pl17_kuzukaze1,
		pl17_kuzukaze2,
		pl17_kuzukaze3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl17_kuzukaze0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
	pl_char_set( w, 2, 10 ) ;
}

/* the reach: the opponent grabbed, or the miss */
static void pl17_kuzukaze1( PLAYER_WORK *w )
{
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		if( pl_catch_ck( w, 32 ) == 1 ){
			w->routine_3 ++ ;
			pl_atck_gauge_add( w, 4 ) ;
			pl_char_set( w, 2, 11 ) ;
			pl_catch_voice_set( w ) ;
			pl_catch_em_set( w ) ;
		}
		else w->routine_3 = 4 ;
	}
	else pl_char_move( w ) ;
}

static void pl17_kuzukaze2( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->cg_type ){
		w->routine_3 ++ ;
		pl_catch_set( w, 32 ) ;
		combo_add( w, em ) ;
	}
	else pl_char_move( w ) ;
}

static void pl17_kuzukaze3( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->rl_flag ^= 1 ;
		pl_nml_set( w ) ;
	}
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			127 Shiki Aoi Hana: three blows, each asked for		*/
/*==============================================================*/
static void pl17_aoibana( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl17_aoibana0,
		pl17_aoibana1,
		pl17_aoibana2,
		pl17_aoibana3,
	} ;

	tbl[w->routine_3]( w ) ;
}

/* the computer's count of blows from em_r_buff2 */
static void pl17_aoibana0( PLAYER_WORK *w )
{
	PL17_LOCAL *lw = PL17_LW( w ) ;
	Sint32 spd ;

	w->routine_3 ++ ;
	lw->next_flag = 0 ;
	lw->hana_cnt = 0 ;
	lw->move_step = 0 ;
	w->rate_y = spd = 0 ;
	w->rate_gy = spd ;
	pl_atck_gauge_add( w, 4 ) ;
	if( w->cpu_flag ) w->timer = w->em_r_buff2 & 15 ;
	pl_char_set( w, 2, w->atck_level + 12 ) ;
}

/* the first blow */
static void pl17_aoibana1( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl17_aoibana1_0,
		pl17_aoibana1_1,
		pl17_aoibana1_2,
	} ;
	PL17_LOCAL *lw = PL17_LW( w ) ;

	tbl[lw->move_step]( w ) ;
}

static void pl17_aoibana1_0( PLAYER_WORK *w )
{
	PL17_LOCAL *lw = PL17_LW( w ) ;

	if( w->cg_type ){
		lw->move_step ++ ;
		pl17_aoibana_spd_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl17_aoibana1_1( PLAYER_WORK *w )
{
	PL17_LOCAL *lw = PL17_LW( w ) ;

	if( w->cg_type ) pl_move_x( w ) ;
	else lw->move_step ++ ;
	pl_char_move( w ) ;
}

static void pl17_aoibana1_2( PLAYER_WORK *w )
{
	PL17_LOCAL *lw = PL17_LW( w ) ;

	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else if( w->cg_prm != 0 ){
		if( w->cpu_flag != 0 ){
			if( w->timer > 0 ) lw->next_flag = 1 ;
			else lw->next_flag = 0 ;
		}
		if( lw->next_flag ){
			w->routine_3 ++ ;
			lw->move_step = 0 ;
			lw->next_flag = 0 ;
			pl17_aoibana_spd_set( w ) ;
			pl_char_set( w, 2, w->atck_level + 15 ) ;
			return ;
		}
	}
	pl_char_move( w ) ;
}

/* the second blow */
static void pl17_aoibana2( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl17_aoibana2_0,
		pl17_aoibana2_1,
		pl17_aoibana2_2,
	} ;
	PL17_LOCAL *lw = PL17_LW( w ) ;

	tbl[lw->move_step]( w ) ;
}

static void pl17_aoibana2_0( PLAYER_WORK *w )
{
	PL17_LOCAL *lw = PL17_LW( w ) ;

	if( w->cg_type ){
		lw->move_step ++ ;
		pl17_aoibana_spd_set( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl17_aoibana2_1( PLAYER_WORK *w )
{
	PL17_LOCAL *lw = PL17_LW( w ) ;

	if( w->cg_type ) pl_move_x( w ) ;
	else lw->move_step ++ ;
	pl_char_move( w ) ;
}

static void pl17_aoibana2_2( PLAYER_WORK *w )
{
	PL17_LOCAL *lw = PL17_LW( w ) ;

	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else if( w->cg_prm ){
		if( w->cpu_flag == 1 ){
			if( w->timer == 2 ) lw->next_flag = 1 ;
			else lw->next_flag = 0 ;
		}
		if( lw->next_flag ){
			w->routine_3 ++ ;
			lw->move_step = 0 ;
			pl17_aoibana_spd_set( w ) ;
			pl_char_set( w, 2, w->atck_level + 18 ) ;
			return ;
		}
	}
	pl_char_move( w ) ;
}

/* the third blow, from a hop */
static void pl17_aoibana3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl17_aoibana3_0,
		pl17_aoibana3_1,
		pl17_aoibana3_2,
		pl_sp_end,
	} ;
	PL17_LOCAL *lw = PL17_LW( w ) ;

	tbl[lw->move_step]( w ) ;
}

static void pl17_aoibana3_0( PLAYER_WORK *w )
{
	PL17_LOCAL *lw = PL17_LW( w ) ;

	lw->move_step ++ ;
	pl17_aoibana_jump_set( w ) ;
	ef_hop_set( w ) ;
	pl_char_move( w ) ;
}

static void pl17_aoibana3_1( PLAYER_WORK *w )
{
	PL17_LOCAL *lw = PL17_LW( w ) ;

	pl_jump_move( w ) ;
	if( w->rate_y < 0 ){
		lw->move_step ++ ;
		w->cg_ctr = 1 ;
		pl_char_move( w ) ;
	}
	else if( w->cg_type == 0 ) pl_char_move( w ) ;
}

static void pl17_aoibana3_2( PLAYER_WORK *w )
{
	PL17_LOCAL *lw = PL17_LW( w ) ;

	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		lw->move_step ++ ;
		pl_char_set( w, 2, w->atck_level + 21 ) ;
	}
	else pl_char_move( w ) ;
}

/* the first two blows' step forward, by the button's strength */
static void pl17_aoibana_spd_set( PLAYER_WORK *w )
{
	static const Sint32 spd_tbl[] = {
		0x60000, -0x3000,
		0x78000, -0x3c00,
		0x90000, -0x4800,
	} ;

	w->rate_x = spd_tbl[w->atck_level * 2] ;
	w->rate_gx = spd_tbl[w->atck_level * 2 + 1] ;
	pl_spd_dir_set( w ) ;
}

/* the third blow's hop */
static void pl17_aoibana_jump_set( PLAYER_WORK *w )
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
	pl_spd_dir_set( w ) ;
}

/*==============================================================*/
/*			212 Shiki Kototsuki In								*/
/*==============================================================*/
static void pl17_kototsuki( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl17_kototsuki0,
		pl17_kototsuki1,
		pl17_kototsuki2,
		pl_sp_end,
		pl17_kototsuki4,
		pl_sp_end,
		pl17_kototsuki6,
		pl17_kototsuki7,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

/* the run, its length by the button's strength */
static void pl17_kototsuki0( PLAYER_WORK *w )
{
	static const Sint16 time_tbl[] = { 32, 48, 64 } ;

	w->routine_3 ++ ;
	w->timer0 = time_tbl[w->atck_level] ;
	w->rate_x = 0x60000 ;
	w->rate_gx = 0 ;
	pl_spd_dir_set( w ) ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 24 ) ;
}

static void pl17_kototsuki1( PLAYER_WORK *w )
{
	if( !w->cg_type ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* running: the blow once near the opponent, or the stop once the time is out */
static void pl17_kototsuki2( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	Sint16 x ;

	pl_char_move( w ) ;
	pl_move_x( w ) ;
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
static void pl17_kototsuki4( PLAYER_WORK *w )
{
	if( w->att_hit_ok != 0 ){
		if( w->att_hit_ok < 0 ){
			w->routine_3 = 5 ;
			pl_char_set( w, 2, w->atck_level + 33 ) ;
		}
		else {
			w->routine_3 = 6 ;
			pl_char_set( w, 2, w->atck_level + 36 ) ;
			pl_catch_em_set( w ) ;
		}
	}
	else if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else pl_char_move( w ) ;
}

static void pl17_kototsuki6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->cg_type = 0 ;
		quake_set( 1 ) ;
		shl17_fire_set( w, 0, -82, 7 ) ;
		ef_slam_set( w, -85, 0 ) ;
		pl_catch_set( w, w->atck_level + 80 ) ;
	}
}

static void pl17_kototsuki7( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else {
		pl_char_move( w ) ;
		if( w->cg_type == 1 ){
			w->cg_type = 0 ;
			shl17_fire_set( w, 0, -111, 25 ) ;
		}
		if( w->cg_type == 2 ){
			w->cg_type = 0 ;
			shl17_fire_set( w, 0, -47, 41 ) ;
		}
	}
}

/*==============================================================*/
/*			Kin 1211 Shiki Ya Otome								*/
/*==============================================================*/
static void pl17_yaotome( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl17_yaotome0,
		pl17_yaotome1,
		pl17_yaotome2,
		pl17_yaotome3,
		pl17_yaotome4,
		pl17_yaotome5,
		pl17_yaotome6,
		pl17_yaotome7,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl17_yaotome0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->dir = w->rl_flag ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 39 ) ;
}

static void pl17_yaotome1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		if( w->rl_flag == 0 ) w->rate_x = -0x70000 ;
		else w->rate_x = 0x70000 ;
		w->rate_gx = 0 ;
		pl_sa_ef_set( w, 0, 108 ) ;
	}
}

/* the dash, its length by the button's strength */
static void pl17_yaotome2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
		pl_char_set( w, 2, w->atck_level + 40 ) ;
		w->timer0 = ( w->atck_level + 1 ) * 16 ;
	}
}

/* dashing: the hit that starts the blows, the guard, or the run out */
static void pl17_yaotome3( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( !w->cg_type ) pl_char_move( w ) ;
	pl_move_x( w ) ;
	if( w->att_hit_ok != 0 ){
		if( w->att_hit_ok == 1 ){
			w->routine_3 ++ ;
			pl_catch_em_set( w ) ;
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
static void pl17_yaotome4( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		pl_catch_set( w, 45 ) ;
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
static void pl17_yaotome5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->catch_flag == 0 && w->cg_type == 2 ){
		w->cg_type = 0 ;
		pl_catch_em_set( w ) ;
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
		ef_slam_set( w, -85, 0 ) ;
		shl17_fire_set( w, 0, -79, 9 ) ;
		pl_catch_hit_set( w, 57 ) ;
	}
	if( w->atck_level == 2 && w->cg_type < 0 ){
		w->cg_type = 0 ;
		w->scroll_stop = 0 ;
		quake_set( 0 ) ;
		ef_slam_set( w, 24, 0 ) ;
		shl17_fire_set( w, 1, 28, 14 ) ;
		pl_catch_hit_set( w, 56 ) ;
	}
	if( w->cg_type == 1 ){
		w->routine_3 = 7 ;
		w->cg_type = 0 ;
		quake_set( 1 ) ;
		w->muteki_flag = 0 ;
		switch( w->atck_level ){
		case 0 :
			shl17_fire_set( w, 0, -30, 75 ) ;
			pl_catch_set( w, 42 ) ;
			break ;
		case 1 :
			ef_slam_set( w, -85, 0 ) ;
			shl17_fire_set( w, 0, -79, 9 ) ;
			pl_catch_set( w, 54 ) ;
			break ;
		case 2 :
			ef_slam_set( w, 24, 0 ) ;
			shl17_fire_set( w, 1, 28, 14 ) ;
			pl_catch_set( w, 55 ) ;
			break ;
		}
	}
}

/* the run out after a miss */
static void pl17_yaotome6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else if( w->cg_type == 0 ) pl_move_x( w ) ;
}

static void pl17_yaotome7( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 1 ){
		w->cg_type = 0 ;
		switch( w->atck_level ){
		case 0 :
			shl17_fire_set( w, 0, -62, 91 ) ;
			break ;
		case 1 :
			shl17_fire_set( w, 0, -111, 25 ) ;
			break ;
		case 2 :
			shl17_fire_set( w, 1, 4, 46 ) ;
			break ;
		}
	}
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		switch( w->atck_level ){
		case 0 :
			shl17_fire_set( w, 0, 2, 107 ) ;
			break ;
		case 1 :
			shl17_fire_set( w, 0, -47, 41 ) ;
			break ;
		case 2 :
			shl17_fire_set( w, 1, 60, 30 ) ;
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
		pl_nml_set( w ) ;
	}
}

/*==============================================================*/
/*			Ura 316 Shiki Saika									*/
/*==============================================================*/
static void pl17_saika( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl17_saika0,
		pl17_saika1,
		pl17_saika2,
		pl17_saika3,
		pl17_saika4,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl17_saika0( PLAYER_WORK *w )
{
	PL17_LOCAL *lw = PL17_LW( w ) ;
	PLAYER_WORK *em = w->em_w ;

	switch( w->atck_level ){
	case 0 :
		em->catch_hit_no = 58 ;
		break ;
	case 1 :
		em->catch_hit_no = 59 ;
		break ;
	case 2 :
		em->catch_hit_no = 60 ;
		break ;
	}
	w->routine_3 ++ ;
	lw->flame_hold_flag = 0 ;
	lw->saika_flag = 1 ;
	pl_sa_freeze_set( w ) ;
	pl_char_set( w, 2, 53 ) ;
}

static void pl17_saika1( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 1 ;
		w->timer0 = 50 ;
		shl17_ef_set( w, 3 ) ;
		pl_sa_ef_set( w, 29, 79 ) ;
	}
	pl_char_move( w ) ;
}

static void pl17_saika2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer0 <= 0 ){
		w->routine_3 ++ ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
		w->timer0 = 60 ;
		pl_char_set( w, 2, w->atck_level + 54 ) ;
	}
}

/* held while the punches are, for at most 60 frames */
static void pl17_saika3( PLAYER_WORK *w )
{
	if( !( w->atck_sw & KEY_PUNCH ) || -- w->timer0 == 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 57 ) ;
	}
	else pl_char_move( w ) ;
}

static void pl17_saika4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else if( w->cg_end_flag == 0 && w->cg_type != 0 ){
		w->cg_type = 0 ;
		shl17_shot_set( w, 1 ) ;
		if( w->atck_level == 0 ) w->shot_out_cnt ++ ;
	}
}

/*==============================================================*/
/*			The EX move: a lesser Oniyaki						*/
/*==============================================================*/
static void pl17_ex( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl17_ex0,
		pl17_ex1,
		pl17_ex2,
		pl17_ex3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl17_ex0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rate_x = 0x18000 ;
	w->rate_y = 0x70000 ;
	w->rate_gx = -0x2000 ;
	w->rate_gy = -0x6000 ;
	pl_spd_dir_set( w ) ;
	pl_char_set( w, 2, 62 ) ;
}

static void pl17_ex1( PLAYER_WORK *w )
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
		pl_jump_se_set( w ) ;
		ef_hop_set( w ) ;
	}
	else if( w->cg_type == 2 ){
		w->cg_type = 1 ;
		shl17_ef_set( w, 0 ) ;
	}
}

static void pl17_ex2( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( !w->rate_x ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl17_ex3( PLAYER_WORK *w )
{
	pl_move_y( w ) ;
	pl_char_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->routine_3 ++ ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->atck_flag = 0 ;
		pl_land_se_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_char_set( w, 2, 63 ) ;
	}
}

/****************************************************************/
/*			The throw											*/
/****************************************************************/
void pl17_catch( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl17_catch0,
		pl17_catch1,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
	if( w->cg_type == 2 ) pl_catch_pos_set( w ) ;
	else pl_catch_move( w ) ;
}

/* by catch_pk: 1 the kick's, a leap back */
static void pl17_catch0( PLAYER_WORK *w )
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

static void pl17_catch1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		if( !w->catch_pk ) pl_catch_set( w, 43 ) ;
		else pl_catch_set( w, 44 ) ;
		ef_at_em_set( em, -30, 67 ) ;
	}
	else {
		if( w->cg_type == 2 ) pl_jump_move( w ) ;
		pl_char_move( w ) ;
	}
}
