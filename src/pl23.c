/* Ryuji Yamazaki (character 23): his win poses, entrances, normal attacks, special moves, super combos
   and throws, each a run of steps by routine_3 from the tables the shared player code calls. */
#include "player.h"
#include "pl23_def.h"

static void pl23_t3_0( PLAYER_WORK *w ) ;
static void pl23_t3_1( PLAYER_WORK *w ) ;
static void pl23_t3_2( PLAYER_WORK *w ) ;
static void pl23_t3_3( PLAYER_WORK *w ) ;
static void pl23_t3_4( PLAYER_WORK *w ) ;
static void pl23_t3_5( PLAYER_WORK *w ) ;
static void pl23_t3_6( PLAYER_WORK *w ) ;
static void pl23_t3_7( PLAYER_WORK *w ) ;
static void pl23_t3_8( PLAYER_WORK *w ) ;
static void pl23_t3_9( PLAYER_WORK *w ) ;
static void pl23_appear_0( PLAYER_WORK *w ) ;
static void pl23_appear_1( PLAYER_WORK *w ) ;
static void pl23_appear02_0( PLAYER_WORK *w ) ;
static void pl23_appear02_1( PLAYER_WORK *w ) ;
static void pl23_appear02_2( PLAYER_WORK *w ) ;
static void pl23_appear18_0( PLAYER_WORK *w ) ;
static void pl23_appear18_1( PLAYER_WORK *w ) ;
static void pl23_appear18_2( PLAYER_WORK *w ) ;
static void pl23_appear18_3( PLAYER_WORK *w ) ;
static void pl23_appear18_4( PLAYER_WORK *w ) ;
static void pl23_appear36_0( PLAYER_WORK *w ) ;
static void pl23_appear36_1( PLAYER_WORK *w ) ;
static void pl23_appear36_2( PLAYER_WORK *w ) ;
static void pl23_atck_p0( PLAYER_WORK *w ) ;
static void pl23_atck_k0( PLAYER_WORK *w ) ;
static void pl23_atck_cp0( PLAYER_WORK *w ) ;
static void pl23_atck_ck0( PLAYER_WORK *w ) ;
int pl23_ex_ck( PLAYER_WORK *w ) ;
static int sp5_ck( PLAYER_WORK *w ) ;
static int sadomazo_ck( PLAYER_WORK *w ) ;
static int sp3_ck( PLAYER_WORK *w ) ;
static int baigaeshi_ck( PLAYER_WORK *w ) ;
static int sp4_ck( PLAYER_WORK *w ) ;
static int hebi_ck( PLAYER_WORK *w ) ;
static int chouhatsu_ck( PLAYER_WORK *w ) ;
static int sp7_ck( PLAYER_WORK *w ) ;
static int guillotine_ck( PLAYER_WORK *w ) ;
static int drill_ck( PLAYER_WORK *w ) ;
static void pl23_hebi( PLAYER_WORK *w ) ;
static void pl23_hebi0( PLAYER_WORK *w ) ;
static void pl23_hebi1( PLAYER_WORK *w ) ;
static void pl23_hebi2( PLAYER_WORK *w ) ;
static void pl23_chouhatsu( PLAYER_WORK *w ) ;
static void pl23_chouhatsu0( PLAYER_WORK *w ) ;
static void pl23_chouhatsu1( PLAYER_WORK *w ) ;
static void pl23_chouhatsu2( PLAYER_WORK *w ) ;
static void pl23_sadomazo( PLAYER_WORK *w ) ;
static void pl23_sadomazo0( PLAYER_WORK *w ) ;
static void pl23_sadomazo1( PLAYER_WORK *w ) ;
static void pl23_sadomazo3( PLAYER_WORK *w ) ;
static void pl23_sadomazo4( PLAYER_WORK *w ) ;
static void pl23_sp3( PLAYER_WORK *w ) ;
static void pl23_sp3_0( PLAYER_WORK *w ) ;
static void pl23_sp3_1( PLAYER_WORK *w ) ;
static void pl23_sp4( PLAYER_WORK *w ) ;
static void pl23_sp4_0( PLAYER_WORK *w ) ;
static void pl23_sp4_1( PLAYER_WORK *w ) ;
static void pl23_sp5( PLAYER_WORK *w ) ;
static void pl23_sp5_0( PLAYER_WORK *w ) ;
static void pl23_sp5_1( PLAYER_WORK *w ) ;
static void pl23_sp5_2( PLAYER_WORK *w ) ;
static void pl23_sp5_3( PLAYER_WORK *w ) ;
static void pl23_baigaeshi( PLAYER_WORK *w ) ;
static void pl23_baigaeshi0( PLAYER_WORK *w ) ;
static void pl23_baigaeshi1( PLAYER_WORK *w ) ;
static void pl23_baigaeshi2( PLAYER_WORK *w ) ;
static void pl23_sp7( PLAYER_WORK *w ) ;
static void pl23_sp7_0( PLAYER_WORK *w ) ;
static void pl23_sp7_1( PLAYER_WORK *w ) ;
static void pl23_sp8( PLAYER_WORK *w ) ;
static void pl23_sp8_0( PLAYER_WORK *w ) ;
static void pl23_sp8_1( PLAYER_WORK *w ) ;
static void pl23_sp8_2( PLAYER_WORK *w ) ;
static void pl23_sp8_3( PLAYER_WORK *w ) ;
static void pl23_guillotine( PLAYER_WORK *w ) ;
static void pl23_guillotine0( PLAYER_WORK *w ) ;
static void pl23_guillotine1( PLAYER_WORK *w ) ;
static void pl23_guillotine2( PLAYER_WORK *w ) ;
static void pl23_guillotine3( PLAYER_WORK *w ) ;
static void pl23_guillotine4( PLAYER_WORK *w ) ;
static void pl23_guillotine5( PLAYER_WORK *w ) ;
static void pl23_guillotine6( PLAYER_WORK *w ) ;
static void pl23_guillotine7( PLAYER_WORK *w ) ;
static void pl23_guillotine8( PLAYER_WORK *w ) ;
static void pl23_guillotine9( PLAYER_WORK *w ) ;
static void pl23_guillotine11( PLAYER_WORK *w ) ;
static void pl23_cpu_drill( PLAYER_WORK *w ) ;
static void pl23_cpu_drill4( PLAYER_WORK *w ) ;
static void pl23_cpu_drill5( PLAYER_WORK *w ) ;
static void pl23_cpu_drill6( PLAYER_WORK *w ) ;
static void pl23_cpu_drill7( PLAYER_WORK *w ) ;
static void pl23_drill( PLAYER_WORK *w ) ;
static void pl23_drill0( PLAYER_WORK *w ) ;
static void pl23_drill1( PLAYER_WORK *w ) ;
static void pl23_drill2( PLAYER_WORK *w ) ;
static void pl23_drill12( PLAYER_WORK *w ) ;
static void pl23_drill3( PLAYER_WORK *w ) ;
static void pl23_drill4( PLAYER_WORK *w ) ;
static void pl23_drill5( PLAYER_WORK *w ) ;
static void pl23_drill6( PLAYER_WORK *w ) ;
static void pl23_drill7( PLAYER_WORK *w ) ;
static void pl23_drill8( PLAYER_WORK *w ) ;
static void pl23_drill9( PLAYER_WORK *w ) ;
static void pl23_drill_l( PLAYER_WORK *w ) ;
static void pl23_drill_l0( PLAYER_WORK *w ) ;
static void pl23_drill_l1( PLAYER_WORK *w ) ;
static void pl23_drill_m( PLAYER_WORK *w ) ;
static void pl23_drill_m0( PLAYER_WORK *w ) ;
static void pl23_drill_m1( PLAYER_WORK *w ) ;
static void pl23_drill_m2( PLAYER_WORK *w ) ;
static void pl23_drill_h( PLAYER_WORK *w ) ;
static void pl23_drill_h0( PLAYER_WORK *w ) ;
static void pl23_drill_h1( PLAYER_WORK *w ) ;
static void pl23_drill_h2( PLAYER_WORK *w ) ;
static void pl23_drill10( PLAYER_WORK *w ) ;
static void pl23_ex( PLAYER_WORK *w ) ;
static void pl23_ex0( PLAYER_WORK *w ) ;
static void pl23_ex1( PLAYER_WORK *w ) ;
static void pl23_catch0_0( PLAYER_WORK *w ) ;
static void pl23_catch0_1( PLAYER_WORK *w ) ;
static void pl23_catch_end( PLAYER_WORK *w ) ;
static void pl23_catch1_0( PLAYER_WORK *w ) ;
static void pl23_catch1_1( PLAYER_WORK *w ) ;
static void pl23_catch1_2( PLAYER_WORK *w ) ;
static void pl23_jcatch0( PLAYER_WORK *w ) ;
static void pl23_jcatch1( PLAYER_WORK *w ) ;

/* the Drill's animations, by its strength and level, a frame of blows each: 0 ends it */
static const Sint32 drill_tbl[3][4][13] = {
	{
		{ 60, 61, 62, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
		{ 63, 64, 65, 66, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
		{ 67, 68, 68, 68, 68, 68, 69, 0, 0, 0, 0, 0, 0 },
		{ 70, 71, 72, 70, 71, 73, 0, 0, 0, 0, 0, 0, 0 },
	},
	{
		{ 74, 75, 76, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
		{ 77, 78, 79, 80, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
		{ 81, 82, 82, 82, 82, 82, 83, 0, 0, 0, 0, 0, 0 },
		{ 108, 109, 110, 108, 109, 110, 108, 109, 111, 0, 0, 0, 0 },
	},
	{
		{ 84, 85, 86, 96, 87, 88, 89, 0, 0, 0, 0, 0, 0 },
		{ 90, 91, 91, 91, 91, 91, 91, 92, 0, 0, 0, 0, 0 },
		{ 93, 93, 93, 93, 93, 94, 95, 0, 0, 0, 0, 0, 0 },
		{ 108, 109, 110, 108, 109, 110, 97, 98, 99, 97, 98, 100, 0 },
	},
} ;

/* whether the Drill's blows start with his voice, by its strength and level */
static const Sint32 drill_voice_tbl[3][4] = {
	{ 1, 0, 1, 0 },
	{ 0, 1, 0, 0 },
	{ 1, 1, 1, 0 },
} ;

/* the win poses, by the win's kind */
static const Uint8 win_tbl[16] = {
	0, 1, 2, 3, 0, 5, 0, 1, 2, 3, 0, 5, 0, 1, 2, 3,
} ;

/****************************************************************/
/*			His effects											*/
/****************************************************************/
void pl23_ef_set( PLAYER_WORK *w )
{
	shl23_ef_init( w ) ;
	w->blade_flag = 1 ;
}

/****************************************************************/
/*			The win poses										*/
/****************************************************************/
void pl23_t3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl23_t3_0,
		pl23_t3_1,
		pl23_t3_2,
		pl23_t3_3,
		pl23_t3_4,
		pl23_t3_5,
		pl23_t3_6,
		pl23_t3_7,
		pl23_t3_8,
		pl23_t3_9,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl23_t3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl23_t3_1( PLAYER_WORK *w )
{
	if( !Sys->slow_cnt ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

/* the pose; against Yuri, one of his own, and two poses go on to hold the loser */
static void pl23_t3_2( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	w->routine_3 ++ ;
	pl_step_move( w ) ;
	if( em->pl_type == PL_YURI && !Sys->time_over && em->dam_type != 34 ){
		pl_char_set( w, 0, 48 ) ;
	}
	else {
		pl_char_set( w, 0, win_tbl[w->win_no] + 44 ) ;
		if( win_tbl[w->win_no] == 2 || win_tbl[w->win_no] == 5 ){
			if( !Sys->time_over ){
				w->routine_3 = 6 ;
				pl_char_set( w, 0, win_tbl[w->win_no] + 44 ) ;
			}
			else pl_char_set( w, 0, 44 ) ;
		}
	}
}

/* his words, and their time */
static void pl23_t3_3( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->timer = pl_voice_set( w, w->cg_type ) ;
		w->cg_type = 0 ;
		if( win_tbl[w->win_no] == 1 ) shl23_ef_set( w, 1 ) ;
	}
	pl_char_move( w ) ;
}

static void pl23_t3_4( PLAYER_WORK *w )
{
	if( -- w->timer == 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl23_t3_5( PLAYER_WORK *w )
{
	pl_act_end( w ) ;
	pl_step_move( w ) ;
}

/* the loser held */
static void pl23_t3_6( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->routine_3 ++ ;
		w->cg_prm = 0 ;
		pl_catch_em_set( w ) ;
		pl_catch_move( w ) ;
	}
	pl_char_move( w ) ;
}

static void pl23_t3_7( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->timer = pl_voice_set( w, w->cg_type ) ;
		w->cg_type = 0 ;
	}
	pl_char_move( w ) ;
	pl_catch_move( w ) ;
}

static void pl23_t3_8( PLAYER_WORK *w )
{
	if( -- w->timer == 0 ) w->routine_3 ++ ;
	pl_char_move( w ) ;
	pl_catch_move( w ) ;
}

static void pl23_t3_9( PLAYER_WORK *w )
{
	pl_act_end( w ) ;
	pl_step_move( w ) ;
	pl_catch_move( w ) ;
}

/****************************************************************/
/*			The entrance: his own, and others' against some		*/
/****************************************************************/
void pl23_appear( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl23_appear_0,
		pl23_appear_1,
	} ;
	static void ( *tbl02[] )( PLAYER_WORK *w ) = {
		pl23_appear02_0,
		pl23_appear02_1,
		pl23_appear02_2,
		pl_sp_end,
	} ;
	static void ( *tbl18[] )( PLAYER_WORK *w ) = {
		pl23_appear18_0,
		pl23_appear18_1,
		pl23_appear18_2,
		pl23_appear18_3,
		pl23_appear18_4,
	} ;
	static void ( *tbl36[] )( PLAYER_WORK *w ) = {
		pl23_appear36_0,
		pl23_appear36_1,
		pl23_appear36_2,
		pl23_appear_1,
	} ;
	PLAYER_WORK *em = w->em_w ;

	if( em->pl_type == PL_CHUN_LI ){
		tbl02[w->routine_3]( w ) ;
		return ;
	}
	if( em->pl_type == PL_TERRY ){
		tbl18[w->routine_3]( w ) ;
		return ;
	}
	if( em->pl_type == PL_MAKI ){
		tbl36[w->routine_3]( w ) ;
		return ;
	}
	tbl[w->routine_3]( w ) ;
}

static void pl23_appear_0( PLAYER_WORK *w )
{
	if( w->pl_index == Sys->winner ){
		pl_nml_set( w ) ;
		return ;
	}
	w->routine_3 ++ ;
	pl_char_set( w, 0, 36 ) ;
}

/* the fight starts once the animation ends */
static void pl23_appear_1( PLAYER_WORK *w )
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

/* against Chun-Li: he waits for hers */
static void pl23_appear02_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 0 ) ;
}

static void pl23_appear02_1( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( Sys->move_stop == 0 ){
		if( em->timer1 ){
			w->routine_3 ++ ;
			w->timer0 = 43 ;
			pl_char_set( w, 2, 0 ) ;
		}
	}
}

static void pl23_appear02_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->timer0 -- == 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 3 ) ;
	}
}

/* against Terry */
static void pl23_appear18_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 0, 81 ) ;
}

static void pl23_appear18_1( PLAYER_WORK *w )
{
	if( Sys->move_stop == 0 ){
		pl_char_move( w ) ;
		if( w->cg_type ){
			w->routine_3 ++ ;
			w->cg_type = 0 ;
			shl23_ef_set( w, 5 ) ;
		}
	}
}

static void pl23_appear18_2( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->timer = pl_voice_set( w, w->cg_type ) ;
		w->cg_type = 0 ;
	}
	w->timer -- ;
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 83 ) ;
		w->timer += 10 ;
	}
}

static void pl23_appear18_3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 0, 82 ) ;
	}
}

static void pl23_appear18_4( PLAYER_WORK *w )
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

/* against Maki */
static void pl23_appear36_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->timer0 = 168 ;
	pl_char_set( w, 0, 4 ) ;
}

static void pl23_appear36_1( PLAYER_WORK *w )
{
	if( Sys->move_stop ) return ;
	if( -- w->timer0 <= 0 ) w->routine_3 ++ ;
}

static void pl23_appear36_2( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 7 ) ;
	}
	else pl_char_move( w ) ;
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl23_atck( PLAYER_WORK *w )
{
	static void ( *p_tbl[] )( PLAYER_WORK *w ) = {
		pl23_atck_p0,
		pl_atck_wait,
	} ;
	static void ( *k_tbl[] )( PLAYER_WORK *w ) = {
		pl23_atck_k0,
		pl_atck_wait,
	} ;
	static void ( *cp_tbl[] )( PLAYER_WORK *w ) = {
		pl23_atck_cp0,
		pl_atck_wait,
	} ;
	static void ( *ck_tbl[] )( PLAYER_WORK *w ) = {
		pl23_atck_ck0,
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

/* the punches, near and far; the middle one with forward held is another */
static void pl23_atck_p0( PLAYER_WORK *w )
{
	int no ;

	w->routine_3 ++ ;
	switch( w->atck_level ){
	case 0 :
		if( w->em_dist < 32 ) no = 0 ;
		else no = 1 ;
		break ;
	case 1 :
		if( w->atck_sw & KEY_FORWARD ) no = 30 ;
		else if( w->em_dist < 48 ) no = 2 ;
		else no = 3 ;
		break ;
	case 2 :
		if( w->em_dist < 58 ) no = 4 ;
		else no = 5 ;
		break ;
	}
	pl_atck_set( w, no ) ;
}

/* the kicks, near and far */
static void pl23_atck_k0( PLAYER_WORK *w )
{
	int no ;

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
		if( w->em_dist < 52 ) no = 10 ;
		else no = 11 ;
		break ;
	}
	pl_atck_set( w, no ) ;
}

/* the crouching punches */
static void pl23_atck_cp0( PLAYER_WORK *w )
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

/* the crouching kicks */
static void pl23_atck_ck0( PLAYER_WORK *w )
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
void pl23_jatck( PLAYER_WORK *w )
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
void pl23_com_ck( PLAYER_WORK *w )
{
	if( drill_ck( w ) ) return ;
	if( guillotine_ck( w ) ) return ;
	if( sp5_ck( w ) ) return ;
	if( sp7_ck( w ) ) return ;
	if( sp3_ck( w ) ) return ;
	if( sadomazo_ck( w ) ) return ;
	if( sp4_ck( w ) ) return ;
	if( baigaeshi_ck( w ) ) return ;
	if( hebi_ck( w ) ) return ;
	if( chouhatsu_ck( w ) ) return ;
	if( pl23_ex_ck( w ) ) return ;
}

int pl23_ex_ck( PLAYER_WORK *w )
{
	if( w->gc_attack_ok == 1 && com_6mpmk( w ) == 1 && pl_ex_ok_ck( w ) == 1 ){
		w->pl_sp_kind = 11 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = 1 ;
		pl_ex_set( w ) ;
		return 1 ;
	}
	return 0 ;
}

static int sp5_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[5] ;

	if( com_632146p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 5 ;
		w->rl_flag = w->rl_waza ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int sadomazo_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[2] ;

	if( com_41236k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 2 ;
		w->rl_flag = w->rl_waza ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int sp3_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[3] ;

	if( com_623p( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 3 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int baigaeshi_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[6] ;

	if( com_236p( w, cw ) != 1 || w->shot_out_cnt ) return 0 ;
	if( pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 6 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int sp4_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[4] ;

	if( com_214k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 4 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* Hebi Tsukai; or during the kick of 214k, the snake from it */
static int hebi_ck( PLAYER_WORK *w )
{
	PL23_LOCAL *lw = PL23_LW( w ) ;
	COM_WORK *cw = &w->com_w[0] ;
	Uint8 str ;

	if( com_214p( w, cw ) == 1 ){
		if( pl_sp_ok_ck( w ) == 1 ){
			pl_sp_set( w ) ;
			w->pl_sp_kind = 0 ;
			w->rl_flag = w->rl_waza ;
			w->atck_flag = 1 ;
			pl_sp_start_p( w, cw ) ;
			return 1 ;
		}
		if( w->routine_0 == PL_FIGHT && w->routine_1 == 0 && w->routine_2 == 7 && w->pl_sp_kind == 4 ){
			str = w->atck_level ;
			pl_sp_start_p( w, cw ) ;
			lw->hebi_flag = 1 ;
			lw->hebi_level = w->atck_level ;
			w->atck_level = str ;
		}
	}
	return 0 ;
}

static int chouhatsu_ck( PLAYER_WORK *w )
{
	if( com_start( w ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->atck_flag = 0 ;
		w->rl_flag = w->rl_waza ;
		return 1 ;
	}
	return 0 ;
}

static int sp7_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[7] ;

	if( com_623k( w, cw ) == 1 && pl_sp_ok_ck( w ) == 1 ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 7 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_start_k( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int guillotine_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[9] ;

	if( com_236236p( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 9 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

static int drill_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[10] ;

	if( com_6321463214p2( w, cw ) == 1 && pl_gauge_ck( w ) == 1 && pl_sa_ok_ck( w ) == 1 ){
		pl_sa_set( w ) ;
		w->pl_sp_kind = 10 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sa_start_p( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}

/* whether a move can be cancelled into another */
int pl23_cancel_ck( PLAYER_WORK *w )
{
	switch( w->pl_sp_kind ){
	case 1 :
	case 2 :
		w->atck_flag = 0 ;
	case 4 :
	case 3 :
	case 7 :
	case 5 :
	case 0 :
	case 8 :
	case 6 :
		return 1 ;
	case 10 :
		w->atck_flag = 0 ;
	case 9 :
		return pl_gauge_cancel_ck( w ) ;
	}
	return 0 ;
}

/****************************************************************/
/*			The special moves and super combos					*/
/****************************************************************/
/* the computer's: its Drill another */
void pl23_cpu_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl23_hebi,
		pl23_chouhatsu,
		pl23_sadomazo,
		pl23_sp3,
		pl23_sp4,
		pl23_sp5,
		pl23_baigaeshi,
		pl23_sp7,
		pl23_sp8,
		pl23_guillotine,
		pl23_cpu_drill,
		pl23_ex,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

void pl23_sp_atck( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl23_hebi,
		pl23_chouhatsu,
		pl23_sadomazo,
		pl23_sp3,
		pl23_sp4,
		pl23_sp5,
		pl23_baigaeshi,
		pl23_sp7,
		pl23_sp8,
		pl23_guillotine,
		pl23_drill,
		pl23_ex,
	} ;

	tbl[w->pl_sp_kind]( w ) ;
}

/*==============================================================*/
/*			Hebi Tsukai: held while its button is				*/
/*==============================================================*/
static void pl23_hebi( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl23_hebi0,
		pl23_hebi1,
		pl23_hebi2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl23_hebi0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 1 ;
	w->yoke_ng_flag = 1 ;
	w->low_atck_flag = 1 ;
	w->timer0 = 480 ;
	w->timer1 = 0 ;
	pl_char_set( w, 2, 0 ) ;
}

/* held: a kick feints, letting go or the time throws it; his words as it is held */
static void pl23_hebi1( PLAYER_WORK *w )
{
	Uint16 sw = w->atck_sw ;

	pl_char_move( w ) ;
	if( w->cg_type ) return ;
	if( ( w->pl_sw.on & KEY_KICK ) && !w->cpu_flag ){
		w->routine_3 = 3 ;
		pl_char_set( w, 2, w->atck_level + 4 ) ;
	}
	else {
		w->yoke_ng_flag = 0 ;
		w->atck_flag = 1 ;
		switch( w->atck_level ){
		case 0 :
			if( !( sw & KEY_LP ) ) w->routine_3 = 2 ;
			break ;
		case 1 :
			if( !( sw & KEY_MP ) ) w->routine_3 = 2 ;
			break ;
		case 2 :
			if( !( sw & KEY_HP ) ) w->routine_3 = 2 ;
			break ;
		}
		if( -- w->timer0 <= 0 ) w->routine_3 = 2 ;
		w->timer1 ++ ;
		if( w->timer1 == 12 ) pl_sound_set( w, 25 ) ;
		if( w->timer1 == 120 ) pl_sound_set( w, 26 ) ;
		if( w->timer1 == 240 ) pl_sound_set( w, 27 ) ;
	}
}

static void pl23_hebi2( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, w->atck_level + 1 ) ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_sound_set( w, 43 ) ;
}

/*==============================================================*/
/*			The taunt: held while start is						*/
/*==============================================================*/
static void pl23_chouhatsu( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl23_chouhatsu0,
		pl23_chouhatsu1,
		pl23_chouhatsu2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl23_chouhatsu0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
	pl_chouhatsu_set( w ) ;
	if( ( w->atck_sw & KEY_FORWARD ) || w->cpu_flag ){
		w->routine_3 = 3 ;
		pl_char_set( w, 2, 7 ) ;
	}
	else pl_char_set( w, 2, 8 ) ;
}

static void pl23_chouhatsu1( PLAYER_WORK *w )
{
	if( Sys->fight_stop || Sys->time_over || Sys->join_flag || !( w->atck_sw & KEY_START ) ) w->routine_3 ++ ;
	else pl_char_move( w ) ;
}

static void pl23_chouhatsu2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 9 ) ;
	}
}
/*==============================================================*/
/*			Sadomazo: an attack caught, and struck back			*/
/*==============================================================*/
static void pl23_sadomazo( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl23_sadomazo0,
		pl23_sadomazo1,
		pl_sp_end,
		pl23_sadomazo3,
		pl23_sadomazo4,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl23_sadomazo0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
	w->timer = w->atck_level + 3 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 10 ) ;
}

/* the stance, held a while */
static void pl23_sadomazo1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 && -- w->timer == 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 13 ) ;
	}
	pl_char_move( w ) ;
}

/* the blow back, from pl23_sadomazo_hit */
static void pl23_sadomazo3( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, w->atck_level + 16 ) ;
}

static void pl23_sadomazo4( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->cg_end_flag < 0 ){
		if( w->att_hit_ok == 1 ) em->tobi_cnt = 0 ;
		pl_nml_set( w ) ;
	}
	else pl_char_move( w ) ;
}

/* an attack caught by the Sadomazo (from hit.c) */
void pl23_sadomazo_hit( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_sp_set( w ) ;
	w->routine_3 = 3 ;
	w->pl_sp_kind = 2 ;
	w->atck_flag = 1 ;
	w->hit_stop2 = 16 ;
	em->hit_stop2 = 32 ;
	ef_atemi_set( w, -72, 80 ) ;
}

/*==============================================================*/
/*			Special move 3: a punch, stepping in				*/
/*==============================================================*/
static void pl23_sp3( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl23_sp3_0,
		pl23_sp3_1,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl23_sp3_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->stand_flag = 0 ;
	w->rate_x = w->rl_flag ? 0x38000 : -0x38000 ;
	w->rate_gx = 0 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 19 ) ;
	ef_dir_set( w, w->rl_flag ) ;
}

static void pl23_sp3_1( PLAYER_WORK *w )
{
	if( w->cg_type ) pl_move_x( w ) ;
	if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
/*			Special move 4: a kick, which Hebi Tsukai can follow	*/
/*==============================================================*/
static void pl23_sp4( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl23_sp4_0,
		pl23_sp4_1,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl23_sp4_0( PLAYER_WORK *w )
{
	PL23_LOCAL *lw = PL23_LW( w ) ;

	w->routine_3 ++ ;
	w->stand_flag = 0 ;
	lw->hebi_flag = 0 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 22 ) ;
}

/* once it hits, the snake asked for during it comes out */
static void pl23_sp4_1( PLAYER_WORK *w )
{
	PL23_LOCAL *lw = PL23_LW( w ) ;

	if( w->cg_end_flag < 0 ){
		pl_nml_set( w ) ;
		return ;
	}
	else pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		shl23_ef_set( w, 0 ) ;
		pl_sound_set( w, 42 ) ;
	}
	if( w->cg_prm && w->att_hit_ok && lw->hebi_flag ){
		pl_sp_set( w ) ;
		w->pl_sp_kind = 0 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		w->atck_level = lw->hebi_level ;
	}
}

/*==============================================================*/
/*			Special move 5: a throw, struck again and again		*/
/*==============================================================*/
static void pl23_sp5( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl23_sp5_0,
		pl23_sp5_1,
		pl23_sp5_2,
		pl23_sp5_3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl23_sp5_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->atck_flag = 0 ;
	w->stand_flag = 0 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 25 ) ;
}

/* the grab: it ends the move if it misses */
static void pl23_sp5_1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 = 4 ;
		if( pl_catch_ck( w, w->atck_level + 21 ) == 1 ){
			pl_catch_em_set( w ) ;
			w->routine_3 = 2 ;
			pl_catch_voice_set( w ) ;
			pl_char_set( w, 2, w->atck_level + 28 ) ;
			pl_se_set( w, 43 ) ;
		}
	}
}

static void pl23_sp5_2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->timer0 = 5 ;
		w->timer1 = 1 ;
		pl_catch_set( w, w->atck_level + 140 ) ;
		pl_se_set( w, 6 ) ;
		ef_blow_set( w, -59, 77 ) ;
		quake_set( 1 ) ;
	}
}

/* the blows, each a frame, around the one held */
static void pl23_sp5_3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer1 <= 0 ){
		w->timer1 = 1 ;
		switch( random() & 3 ){
		case 0 :
			ef_blow_set( w, ( random() & 15 ) - 59, ( random() & 15 ) + 77 ) ;
			break ;
		case 1 :
			ef_blow_set( w, ( random() & 15 ) - 59, 77 - ( random() & 15 ) ) ;
			break ;
		case 2 :
			ef_blow_set( w, -59 - ( random() & 15 ), ( random() & 15 ) + 77 ) ;
			break ;
		case 3 :
			ef_blow_set( w, -59 - ( random() & 15 ), 77 - ( random() & 15 ) ) ;
			break ;
		}
		if( -- w->timer0 <= 0 ) w->routine_3 ++ ;
	}
}

/*==============================================================*/
/*			Baigaeshi: a shot turned back						*/
/*==============================================================*/
static void pl23_baigaeshi( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl23_baigaeshi0,
		pl23_baigaeshi1,
		pl23_baigaeshi2,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl23_baigaeshi0( PLAYER_WORK *w )
{
	PL23_LOCAL *lw = PL23_LW( w ) ;

	lw->catch_shot_flag = 0 ;
	w->routine_3 ++ ;
	w->stand_flag = 0 ;
	w->timer0 = 0 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 31 ) ;
}

/* a shot met: the heavier ones go on to a blow, the light one gives gauge by the groove */
static void pl23_baigaeshi1( PLAYER_WORK *w )
{
	PL23_LOCAL *lw = PL23_LW( w ) ;

	pl_char_move( w ) ;
	if( lw->catch_shot_flag && !w->timer0 ){
		w->timer0 ++ ;
		pl_se_set( w, 42 ) ;
	}
	if( w->cg_type == 1 ){
		if( !lw->catch_shot_flag ) return ;
		if( w->atck_level ){
			w->routine_3 ++ ;
			w->atck_flag = 1 ;
			pl_char_set( w, 2, w->atck_level + 34 ) ;
			return ;
		}
		w->routine_3 = 3 ;
		switch( w->groove_type ){
		case 0 :
			pl_gauge_add( w, 11 ) ;
			break ;
		case 1 :
			pl_gauge_add( w, 10 ) ;
			break ;
		case 2 :
			pl_gauge_add( w, 13 ) ;
			break ;
		case 3 :
			pl_gauge_add( w, 7 ) ;
			break ;
		case 4 :
			pl_gauge_add( w, 14 ) ;
			break ;
		case 5 :
			pl_gauge_add( w, 5 ) ;
			break ;
		case -1 :
			break ;
		}
		pl_gauge_max_ck( w ) ;
	}
	else if( w->cg_end_flag < 0 ) pl_nml_set( w ) ;
}

/* the blow, with its shot */
static void pl23_baigaeshi2( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_type = 0 ;
		shl23_shot_set( w, w->atck_level ) ;
		w->routine_3 ++ ;
	}
	else pl_char_move( w ) ;
}

/* a shot met by the Baigaeshi (from hit.c): it is lost */
void pl23_baigaeshi_hit( PLAYER_WORK *w, PLAYER_WORK *sw )
{
	PL23_LOCAL *lw = PL23_LW( w ) ;

	lw->catch_shot_flag = 1 ;
	if( sw->shot_one_hit || sw->shot_take_end ){
		sw->vitality = -1 ;
		sw->routine_0 = 2 ;
		sw->routine_1 = 0 ;
		sw->shot_one_hit = 0 ;
		sw->shot_take_end = 0 ;
	}
}

/*==============================================================*/
/*			Special move 7: a kick down to the ground			*/
/*==============================================================*/
static void pl23_sp7( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl23_sp7_0,
		pl23_sp7_1,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl23_sp7_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->stand_flag = 0 ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 37 ) ;
}

static void pl23_sp7_1( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		pl_sound_set( w, 13 ) ;
		pl_sound_set( w, 42 ) ;
	}
	if( w->cg_end_flag < 0 ){
		pl_nml_set( w ) ;
		return ;
	}
	else pl_char_move( w ) ;
	if( w->cg_type != 0 ){
		w->cg_type = 0 ;
		shl23_ef_set( w, 2 ) ;
		quake_set( 1 ) ;
	}
}

/*==============================================================*/
/*			Special move 8: a charge held, then a grab			*/
/*==============================================================*/
static void pl23_sp8( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl23_sp8_0,
		pl23_sp8_1,
		pl23_sp8_2,
		pl23_sp8_3,
		pl_sp_end,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl23_sp8_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->stand_flag = 0 ;
	w->timer0 = 0 ;
	w->rate_x = w->rl_flag ? 0x70000 : -0x70000 ;
	w->rate_gx = 0x60000 ;
	w->rate_gx = w->rate_gx / 480 ;
	w->rate_gx = w->rl_flag ? w->rate_gx : -w->rate_gx ;
	pl_atck_gauge_add( w, 4 ) ;
	pl_char_set( w, 2, w->atck_level + 38 ) ;
}

/* held while its button is, up to 480 frames */
static void pl23_sp8_1( PLAYER_WORK *w )
{
	Uint16 sw = w->atck_sw ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->rate_x += w->rate_gx ;
		if( ++ w->timer0 >= 480 ){
			w->routine_3 = 2 ;
			pl_se_set( w, 80 ) ;
			pl_char_set( w, 2, w->atck_level + 47 ) ;
			ef_dir_set( w, w->rl_flag ) ;
			return ;
		}
		switch( w->atck_level ){
		case 0 :
			if( !( sw & KEY_LP ) ){
				w->routine_3 ++ ;
				pl_se_set( w, 80 ) ;
				pl_char_set( w, 2, w->atck_level + 47 ) ;
				ef_dir_set( w, w->rl_flag ) ;
			}
			break ;
		case 1 :
			if( !( sw & KEY_HP ) ){
				w->routine_3 ++ ;
				pl_se_set( w, 80 ) ;
				pl_char_set( w, 2, w->atck_level + 47 ) ;
				ef_dir_set( w, w->rl_flag ) ;
			}
			break ;
		}
	}
}

/* the rush: the grab if it hits */
static void pl23_sp8_2( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->cg_type ){
		w->xyz.x.l += w->rate_x ;
		if( w->att_hit_ok == 1 ){
			pl_catch_em_set( w ) ;
			w->routine_3 = 3 ;
			pl_char_set( w, 2, w->atck_level + 40 ) ;
			shl23_ef_set( w, 3 ) ;
			pl_sound_set( w, 128 ) ;
			pl_se1_set( em ) ;
		}
		else if( w->att_hit_ok < 0 ){
			w->routine_3 = 4 ;
			pl_char_set( w, 2, w->atck_level + 42 ) ;
			shl23_ef_set( w, 4 ) ;
			ef_spark2_set( w, -72, 73 ) ;
		}
	}
	else {
		w->routine_3 = 4 ;
		pl_char_set( w, 2, w->atck_level + 42 ) ;
		shl23_ef_set( w, 4 ) ;
		return ;
	}
	pl_char_move( w ) ;
}

static void pl23_sp8_3( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		pl_catch_set( w, 96 ) ;
	}
}

/*==============================================================*/
/*			Guillotine: a leap and a grab in the air			*/
/*==============================================================*/
static void pl23_guillotine( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl23_guillotine0,
		pl23_guillotine1,
		pl23_guillotine2,
		pl23_guillotine3,
		pl23_guillotine4,
		pl23_guillotine5,
		pl23_guillotine6,
		pl23_guillotine7,
		pl23_guillotine8,
		pl23_guillotine9,
		pl_sp_end,
		pl23_guillotine11,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl23_guillotine0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->stand_flag = 0 ;
	pl_char_set( w, 2, w->atck_level + 40 ) ;
}

static void pl23_guillotine1( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->stand_flag = 0 ;
		pl_sa_freeze_set( w ) ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, 19, 49 ) ;
	}
	pl_char_move( w ) ;
}

/* the leap */
static void pl23_guillotine2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
	}
	if( w->cg_type ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		w->cg_type = 0 ;
		w->rate_x = w->rl_flag ? 0x58000 : -0x58000 ;
		w->rate_gx = 0 ;
		w->rate_y = 0x55555 ;
		w->rate_gy = -0x4bda ;
		ef_hop_set( w ) ;
	}
}

/* in the air: the grab, or the landing */
static void pl23_guillotine3( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_move( w ) ;
	if( w->cg_type && w->att_hit_ok == 1 && pl_jcatch4_ck( w, 136 ) == 1 ){
		w->routine_3 ++ ;
		pl_catch_em_set( w ) ;
		w->scroll_stop = 0 ;
		em->down_flag = 0 ;
		em->stand_flag = 0 ;
		w->muteki_flag = 1 ;
		pl_catch_voice_set( w ) ;
		em->jump_flag = 0 ;
		pl23_guillotine4( w ) ;
		return ;
	}
	if( w->cg_end_flag < 0 || pl_land_ck( w ) == 1 ){
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->routine_3 = 11 ;
		pl_char_set( w, 2, 43 ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_se_set( w, 64 ) ;
	}
	pl_char_move( w ) ;
}

/* down with the one held, the heavy one further */
static void pl23_guillotine4( PLAYER_WORK *w )
{
	static Sint16 time_tbl[] = { 40, 60, 60 } ;
	Sint32 spd_tbl[3][2] = {
		{ 0x34000, 0 },
		{ 0x34000, 0 },
		{ 0x34000, 0 },
	} ;

	pl_char_move( w ) ;
	pl_move( w ) ;
	if( w->cg_end_flag < 0 || pl_land_ck( w ) == 1 ){
		w->routine_3 = ( w->atck_level == 2 ) ? 7 : 5 ;
		w->timer0 = time_tbl[w->atck_level] ;
		pl_char_set( w, 2, w->atck_level + 44 ) ;
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->rate_x = w->rl_flag ? spd_tbl[w->atck_level][0] : -spd_tbl[w->atck_level][0] ;
		w->rate_gx = w->rl_flag ? spd_tbl[w->atck_level][1] : -spd_tbl[w->atck_level][1] ;
		pl_sound_set( w, 37 ) ;
		pl_se_set( w, 52 ) ;
	}
}

/* dragged along the ground */
static void pl23_guillotine5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_move_x( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		pl_catch_hit_set( w, w->atck_level + 57 ) ;
		ef_at4_set( w, -43, 0 ) ;
	}
	if( -- w->timer0 <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 47 ) ;
	}
}

static void pl23_guillotine6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( !w->cg_type ){
		w->routine_3 = 10 ;
		pl_catch_set( w, w->atck_level + 117 ) ;
	}
}

static void pl23_guillotine7( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		pl_catch_hit_set( w, w->atck_level + 57 ) ;
		ef_at4_set( w, -43, 0 ) ;
	}
	pl_move_x( w ) ;
	if( -- w->timer0 <= 0 ){
		w->routine_3 ++ ;
		w->timer0 = 5 ;
		w->rate_gx = w->rl_flag ? -( w->rate_x / w->timer0 ) : w->rate_x / w->timer0 ;
	}
}

/* slowed to a stop, then the one held thrown */
static void pl23_guillotine8( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	pl_move_x( w ) ;
	if( -- w->timer0 <= 0 ){
		w->routine_3 ++ ;
		em->jump_flag = 0 ;
		em->down_flag = 0 ;
		em->stand_flag = 0 ;
		w->muteki_flag = 1 ;
		w->all_hit_ok = 1 ;
		pl_char_set( w, 2, w->atck_level + 48 ) ;
		pl_catch_move( w ) ;
		pl_catch_set( w, 112 ) ;
	}
}

static void pl23_guillotine9( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 51 ) ;
	}
}

/* landed with no one held */
static void pl23_guillotine11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ) w->routine_3 = 10 ;
}

/*==============================================================*/
/*			Drill: a grab, then blows by its level				*/
/*==============================================================*/
static void pl23_cpu_drill( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl23_drill0,
		pl23_drill1,
		pl23_drill2,
		pl23_drill3,
		pl23_cpu_drill4,
		pl23_cpu_drill5,
		pl23_cpu_drill6,
		pl23_cpu_drill7,
		pl23_drill8,
		pl23_drill9,
		pl23_drill10,
		pl_sp_end,
		pl23_drill12,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

/* the computer's: the level by chance */
static void pl23_cpu_drill4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		pl_catch_set( w, 94 ) ;
	}
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 56 ) ;
		pl_sound_set( w, 39 ) ;
		switch( random() & 3 ){
		case 0 :
			w->type = 0 ;
			w->timer1 = 100 ;
			w->routine_3 = 8 ;
			break ;
		case 1 :
			w->type = 1 ;
			w->timer1 = 50 ;
			break ;
		case 2 :
			w->type = 2 ;
			w->timer1 = 33 ;
			break ;
		case 3 :
			w->type = 3 ;
			w->timer1 = 25 ;
			break ;
		}
	}
}

static void pl23_cpu_drill5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer1 <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 57 ) ;
		switch( w->type ){
		case 0 :
		case 1 :
			w->routine_3 = 8 ;
			w->timer1 = 50 ;
			break ;
		case 2 :
			w->timer1 = 33 ;
			break ;
		case 3 :
			w->timer1 = 25 ;
			break ;
		}
	}
}

static void pl23_cpu_drill6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer1 <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 58 ) ;
		switch( w->type ){
		case 0 :
		case 1 :
		case 2 :
			w->routine_3 = 8 ;
			w->timer1 = 33 ;
			break ;
		case 3 :
			w->timer1 = 25 ;
			break ;
		}
	}
}

static void pl23_cpu_drill7( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer1 <= 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, 59 ) ;
		switch( w->type ){
		case 0 :
		case 1 :
		case 2 :
		case 3 :
			w->timer1 = 25 ;
			break ;
		}
	}
}

/* the level by the buttons pressed */
static void pl23_drill( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl23_drill0,
		pl23_drill1,
		pl23_drill2,
		pl23_drill3,
		pl23_drill4,
		pl23_drill5,
		pl23_drill6,
		pl23_drill7,
		pl23_drill8,
		pl23_drill9,
		pl23_drill10,
		pl_sp_end,
		pl23_drill12,
	} ;

	tbl[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl23_drill0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->stand_flag = 0 ;
	w->atck_flag = 0 ;
	pl_char_set( w, 2, 54 ) ;
}

static void pl23_drill1( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->routine_3 ++ ;
		w->stand_flag = 0 ;
		pl_sa_freeze_set( w ) ;
		w->sa_stop_flag = 1 ;
		pl_sa_ef_set( w, -54, 109 ) ;
	}
}

static void pl23_drill2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		w->sa_stop_flag = 0 ;
		pl_sa_atck_set( w ) ;
		w->routine_3 = 12 ;
	}
}

/* the grab: it ends the move if it misses */
static void pl23_drill12( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_char_move( w ) ;
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		if( pl_catch_ck( w, 93 ) == 1 ){
			pl_catch_em_set( w ) ;
			w->routine_3 = 3 ;
			em->jump_flag = 0 ;
			em->down_flag = 0 ;
			em->stand_flag = 0 ;
			w->muteki_flag = 1 ;
		}
		else {
			w->routine_3 = 11 ;
			pl_sound_set( w, 14 ) ;
			pl_char_set( w, 2, 55 ) ;
		}
	}
}

static void pl23_drill3( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_move( w ) ;
}

static void pl23_drill4( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		pl_catch_set( w, 94 ) ;
	}
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		w->timer0 = 0 ;
		w->timer1 = 100 ;
		w->type = 0 ;
		pl_char_set( w, 2, 56 ) ;
		pl_sound_set( w, 39 ) ;
	}
}

static void pl23_drill5( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->pl_sw.chg & KEY_BUTTON ) w->timer0 ++ ;
	if( -- w->timer1 <= 0 ){
		w->routine_3 = 8 ;
		return ;
	}
	if( w->timer0 >= 10 ){
		w->routine_3 ++ ;
		w->type = 1 ;
		pl_char_set( w, 2, 57 ) ;
	}
}

static void pl23_drill6( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->pl_sw.chg & KEY_BUTTON ) w->timer0 ++ ;
	if( -- w->timer1 <= 0 ){
		w->routine_3 = 8 ;
		return ;
	}
	if( w->timer0 >= 20 ){
		w->routine_3 ++ ;
		w->type = 2 ;
		pl_char_set( w, 2, 58 ) ;
	}
}

static void pl23_drill7( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->pl_sw.chg & KEY_BUTTON ) w->timer0 ++ ;
	if( -- w->timer1 <= 0 ){
		w->routine_3 = 8 ;
		return ;
	}
	if( w->timer0 >= 35 ){
		w->routine_3 ++ ;
		w->type = 3 ;
		pl_char_set( w, 2, 59 ) ;
	}
}

static void pl23_drill8( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( -- w->timer1 <= 0 ){
		w->routine_3 = 9 ;
		w->timer0 = 0 ;
		w->sub_type = 0 ;
		w->all_hit_ok = 1 ;
		if( drill_voice_tbl[w->atck_level][w->type] ) pl_sound_set( w, 18 ) ;
	}
}

/* the blows, by the button's strength */
static void pl23_drill9( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl23_drill_l,
		pl23_drill_m,
		pl23_drill_h,
	} ;

	tbl[w->atck_level]( w ) ;
}

static void pl23_drill_l( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl23_drill_l0,
		pl23_drill_l1,
	} ;

	tbl[w->sub_type]( w ) ;
}

static void pl23_drill_l0( PLAYER_WORK *w )
{
	int no = drill_tbl[w->atck_level][w->type][w->timer0] ;

	if( w->cg_end_flag < 0 ){
		if( !no ){
			w->routine_3 ++ ;
			pl23_drill10( w ) ;
			return ;
		}
		w->timer0 ++ ;
		pl_char_set( w, 2, no ) ;
		if( no == 67 ){
			w->sub_type = 1 ;
			pl_catch_em_set( w ) ;
			pl_catch_voice_set( w ) ;
		}
	}
	pl_char_move( w ) ;
}

static void pl23_drill_l1( PLAYER_WORK *w )
{
	int no = drill_tbl[w->atck_level][w->type][w->timer0] ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		pl_se_set( w, 6 ) ;
		ef_at4_set( w, -59, 80 ) ;
		quake_set( 1 ) ;
		pl_catch_hit_set( w, 68 ) ;
	}
	if( w->cg_end_flag < 0 ){
		if( !no ){
			w->routine_3 ++ ;
			pl23_drill10( w ) ;
			return ;
		}
		w->timer0 ++ ;
		pl_char_set( w, 2, no ) ;
		if( no != 68 ){
			w->sub_type = 0 ;
			pl_catch_set( w, 97 ) ;
			return ;
		}
	}
	pl_catch_move( w ) ;
}

static void pl23_drill_m( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl23_drill_m0,
		pl23_drill_m1,
		pl23_drill_m2,
	} ;

	tbl[w->sub_type]( w ) ;
}

static void pl23_drill_m0( PLAYER_WORK *w )
{
	int no = drill_tbl[w->atck_level][w->type][w->timer0] ;

	if( w->cg_end_flag < 0 ){
		if( !no ){
			w->routine_3 ++ ;
			pl23_drill10( w ) ;
			return ;
		}
		w->timer0 ++ ;
		pl_char_set( w, 2, no ) ;
		if( no == 79 ){
			w->sub_type = 1 ;
			w->jump_flag = 1 ;
			w->rate_x = w->rl_flag ? 0x48000 : -0x48000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0x50000 ;
			w->rate_gy = -0x4800 ;
			ef_hop_set( w ) ;
		}
		if( no == 81 ){
			w->sub_type = 2 ;
			pl_catch_em_set( w ) ;
			pl_catch_voice_set( w ) ;
		}
	}
	pl_char_move( w ) ;
}

static void pl23_drill_m1( PLAYER_WORK *w )
{
	int no = drill_tbl[w->atck_level][w->type][w->timer0] ;

	pl_char_move( w ) ;
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_se_set( w, 64 ) ;
	}
	if( w->cg_end_flag < 0 ){
		if( !no ){
			w->routine_3 ++ ;
			pl23_drill10( w ) ;
			return ;
		}
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		w->sub_type = 0 ;
		w->timer0 ++ ;
		pl_char_set( w, 2, no ) ;
	}
}

static void pl23_drill_m2( PLAYER_WORK *w )
{
	int no = drill_tbl[w->atck_level][w->type][w->timer0] ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		pl_se_set( w, 81 ) ;
		ef_blow_set( w, -59, 0 ) ;
		quake_set( 1 ) ;
		pl_catch_hit_set( w, 126 ) ;
	}
	if( w->cg_end_flag < 0 ){
		if( !no ){
			w->routine_3 ++ ;
			pl23_drill10( w ) ;
			return ;
		}
		w->timer0 ++ ;
		pl_char_set( w, 2, no ) ;
		if( no != 82 ){
			PLAYER_WORK *em = w->em_w ;

			w->sub_type = 0 ;
			pl_catch_set( w, 128 ) ;
			pl_floor_set( em ) ;
			em->rl_flag = w->rl_flag ^ 1 ;
			return ;
		}
	}
	pl_catch_move( w ) ;
}

static void pl23_drill_h( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl23_drill_h0,
		pl23_drill_h1,
		pl23_drill_h2,
	} ;

	tbl[w->sub_type]( w ) ;
}

static void pl23_drill_h0( PLAYER_WORK *w )
{
	int no = drill_tbl[w->atck_level][w->type][w->timer0] ;

	if( w->cg_end_flag < 0 ){
		if( !no ){
			w->routine_3 ++ ;
			pl23_drill10( w ) ;
			return ;
		}
		w->timer0 ++ ;
		pl_char_set( w, 2, no ) ;
		if( no == 86 ){
			w->sub_type = 1 ;
			w->jump_flag = 1 ;
			w->rate_x = w->rl_flag ? 0x48000 : -0x48000 ;
			w->rate_gx = 0 ;
			w->rate_y = 0x30000 ;
			w->rate_gy = -0x4800 ;
			ef_hop_set( w ) ;
		}
		if( no == 90 ){
			w->sub_type = 2 ;
			pl_catch_em_set( w ) ;
			pl_catch_voice_set( w ) ;
		}
		if( w->timer0 == 1 && no == 93 ){
			pl_catch_em_set( w ) ;
			pl_catch_move( w ) ;
			pl_catch_set( w, 131 ) ;
		}
	}
	pl_char_move( w ) ;
}

static void pl23_drill_h1( PLAYER_WORK *w )
{
	int no = drill_tbl[w->atck_level][w->type][w->timer0] ;

	pl_char_move( w ) ;
	pl_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
	}
	if( w->cg_end_flag < 0 ){
		if( !no ){
			w->routine_3 ++ ;
			pl23_drill10( w ) ;
			return ;
		}
		w->jump_flag = 0 ;
		pl_floor_set( w ) ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_se_set( w, 64 ) ;
		w->sub_type = 0 ;
		w->timer0 ++ ;
		pl_char_set( w, 2, no ) ;
	}
}

static void pl23_drill_h2( PLAYER_WORK *w )
{
	int no = drill_tbl[w->atck_level][w->type][w->timer0] ;

	pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		pl_se_set( w, 6 ) ;
		pl_se_set( w, 81 ) ;
		ef_blow_set( w, -59, 77 ) ;
		quake_set( 1 ) ;
		pl_catch_hit_set( w, 125 ) ;
	}
	if( w->cg_end_flag < 0 ){
		if( !no ){
			w->routine_3 ++ ;
			pl23_drill10( w ) ;
			return ;
		}
		w->timer0 ++ ;
		pl_char_set( w, 2, no ) ;
		if( no != 91 ){
			w->sub_type = 0 ;
			pl_catch_set( w, 97 ) ;
			return ;
		}
	}
	pl_catch_move( w ) ;
}

/* the last pose */
static void pl23_drill10( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		w->routine_3 ++ ;
		pl_char_set( w, 2, w->atck_level + 101 ) ;
	}
}

/*==============================================================*/
/*			The EX move											*/
/*==============================================================*/
static void pl23_ex( PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *w ) = {
		pl23_ex0,
		pl23_ex1,
	} ;

	tbl[w->routine_3]( w ) ;
}

static void pl23_ex0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->stand_flag = 0 ;
	pl_char_set( w, 2, 107 ) ;
}

static void pl23_ex1( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		pl_nml_set( w ) ;
		return ;
	}
	else pl_char_move( w ) ;
	if( w->cg_type ){
		w->cg_type = 0 ;
		shl23_ef_set( w, 0 ) ;
		pl_sound_set( w, 42 ) ;
	}
}

/****************************************************************/
/*			The throws: forward, back, and in the air			*/
/****************************************************************/
void pl23_catch( PLAYER_WORK *w )
{
	static void ( *tbl0[] )( PLAYER_WORK *w ) = {
		pl23_catch0_0,
		pl23_catch0_1,
		pl23_catch_end,
	} ;
	static void ( *tbl1[] )( PLAYER_WORK *w ) = {
		pl23_catch1_0,
		pl23_catch1_1,
		pl23_catch1_2,
	} ;
	static void ( *jtbl[] )( PLAYER_WORK *w ) = {
		pl23_jcatch0,
		pl23_jcatch1,
	} ;

	if( w->atck_type ){
		if( !w->catch_pk ) jtbl[w->routine_3]( w ) ;
	}
	else if( !w->catch_pk ) tbl0[w->routine_3]( w ) ;
	else tbl1[w->routine_3]( w ) ;
	pl_catch_move( w ) ;
}

static void pl23_catch0_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	pl_char_set( w, 2, 104 ) ;
}

static void pl23_catch0_1( PLAYER_WORK *w )
{
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		pl_catch_set( w, 91 ) ;
		ef_slam_set( w, -80, 0 ) ;
		quake_set( 1 ) ;
	}
	else if( w->cg_type == 2 ){
		w->cg_type = 0 ;
		pl_char_set( w, 2, 105 ) ;
	}
	pl_char_move( w ) ;
}

static void pl23_catch_end( PLAYER_WORK *w )
{
	pl_sp_end( w ) ;
}

static void pl23_catch1_0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->rl_flag ^= 1 ;
	pl_char_set( w, 2, 106 ) ;
}

static void pl23_catch1_1( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		pl_sound_set( w, 8 ) ;
	}
	if( w->cg_type == 1 ){
		w->routine_3 ++ ;
		w->prio_flag = -1 ;
		pl_catch_set( w, 92 ) ;
	}
	pl_char_move( w ) ;
}

static void pl23_catch1_2( PLAYER_WORK *w )
{
	if( w->cg_prm ){
		w->cg_prm = 0 ;
		pl_se_set( w, 6 ) ;
	}
	if( w->cg_end_flag < 0 ){
		w->rl_flag ^= 1 ;
		pl_nml_set( w ) ;
	}
	else pl_char_move( w ) ;
}

static void pl23_jcatch0( PLAYER_WORK *w )
{
	if( w->cg_type ){
		w->routine_3 ++ ;
		pl_catch_set( w, 4 ) ;
	}
	pl_char_move( w ) ;
}

static void pl23_jcatch1( PLAYER_WORK *w )
{
	pl_jump_move( w ) ;
	if( pl_land_ck( w ) == 1 ){
		pl_floor_set( w ) ;
		w->jump_flag = 0 ;
		pl_land_ef_set( w, 0, 0 ) ;
		pl_nml_set( w ) ;
	}
	else pl_char_move( w ) ;
}
