/* The fighters' frame: who faces where, their stick and buttons read, the order they move in, a
   fighter's start, its move by routine, its guard, and the commands' works cleared. */
#include "player.h"
#include "pl45_def.h"

extern void *memset( void *s, int c, unsigned long n ) ;

#define KEY_LR	( KEY_LEFT | KEY_RIGHT )	/* the stick's two sides, swapped for a fighter facing right */

Uint8 reversal_timer[2] ;	/* the frames each side's REVERSAL! is shown */
static Sint16 vital_rec_timer[2] ;	/* the frames before each side's life comes back, on the Dreamcast */
static Sint8 vital_rec_flag[2] ;	/* and set while it does */
Sint16 catch_rl, catch_x, catch_em_x ;	/* a throw's way, and the two places, kept for an escape */
Sint8 atck_start_flag[2] ;	/* set as each side attacks or throws */
Sint8 gp_penalty[2], gp_hp_max[2], gp_hp_min[2] ;	/* the groove's penalty and life limits */
static Sint16 unk_0C25C8F2[2], unk_0C25C8F6[2], unk_0C25C8FA[2], unk_0C25C8FE[2] ;	/* the round's time at the start */
Sint8 gp_g_timer[2] ;	/* the frames each side has held back, up to 40 */
extern const Sint8 *pl_guard_rec_tbl[] ;	/* each character's guard levels */
extern void ( *pl_com_clear_tbl[] )( PLAYER_WORK *w ) ;	/* each character's commands cleared */

static void pl_move_order( void ) ;
static void pl_sw_set( PLAYER_WORK *w ) ;
static void set_rl_waza( PLAYER_WORK *w, PLAYER_WORK *em ) ;
static void player_move( PLAYER_WORK *w ) ;
static void pl_init( PLAYER_WORK *w ) ;
static void pl_main_move( PLAYER_WORK *w ) ;
static void pl_nml_ck( PLAYER_WORK *w ) ;

/****************************************************************/
/*			The two fighters' frame: their facing, their		*/
/*			switches, their moves and which is drawn in front	*/
/****************************************************************/
void move_player_work( void )
{
	set_rl_waza( &pl_work[0], &pl_work[1] ) ;
	set_rl_waza( &pl_work[1], &pl_work[0] ) ;
	pl_work[0].jump_flag_old = pl_work[0].jump_flag ;
	pl_work[1].jump_flag_old = pl_work[1].jump_flag ;
	pl_work[1].reversal_flag = pl_work[0].reversal_flag = 0 ;
	if( Sys->pl_stop == 0 ){
		pl_sw_set( &pl_work[0] ) ;
		pl_sw_set( &pl_work[1] ) ;
		pl_move_order() ;
	}
	if( pl_work[0].prio_flag != 0 || pl_work[1].prio_flag != 0 ){
		pl_work[0].prio_point = 0 ;
		pl_work[1].prio_point = 0 ;
		if( pl_work[0].prio_flag != 0 ){
			if( pl_work[0].prio_flag < 0 ){
				if( pl_work[1].prio_flag < 0 ) pl_work[1].prio_point += 8 ;
				else pl_work[0].prio_point += 8 ;
			}
			else pl_work[1].prio_point += 8 ;
		} else if( pl_work[1].prio_flag < 0 ) pl_work[1].prio_point += 8 ;
		else pl_work[0].prio_point += 8 ;
		if( pl_work[0].prio_point < pl_work[1].prio_point ){
			pl_work[0].prio = 3 ;
			pl_work[1].prio = 4 ;
		} else {
			pl_work[0].prio = 4 ;
			pl_work[1].prio = 3 ;
		}
	} else {
		pl_prio_set( &pl_work[0] ) ;
		pl_prio_set( &pl_work[1] ) ;
		if( pl_work[0].catch_flag == 0 && pl_work[1].catch_flag == 0 ){
			if( pl_work[0].prio_point < pl_work[1].prio_point ){
				pl_work[0].prio = 3 ;
				pl_work[1].prio = 4 ;
			} else {
				pl_work[0].prio = 4 ;
				pl_work[1].prio = 3 ;
			}
		} else {
			if( pl_work[0].catch_flag == 1 ){
				if( pl_work[1].catch_front_flag == 0 ){
					pl_work[0].prio = 4 ;
					pl_work[1].prio = 3 ;
				} else {
					pl_work[0].prio = 3 ;
					pl_work[1].prio = 4 ;
				}
			} else if( pl_work[0].catch_front_flag == 0 ){
				pl_work[1].prio = 4 ;
				pl_work[0].prio = 3 ;
			} else {
				pl_work[1].prio = 3 ;
				pl_work[0].prio = 4 ;
			}
		}
	}
}

/*==============================================================*/
/*	The two fighters moved: the one whose catch_flag is above 0	*/
/*	first, else in an order at random; one below 0 moves twice	*/
/*==============================================================*/
static void pl_move_order( void )
{
	if( pl_work[0].catch_flag != 0 || pl_work[1].catch_flag != 0 ){
		if( pl_work[0].catch_flag > 0 ){
			player_move( &pl_work[0] ) ;
			player_move( &pl_work[1] ) ;
		} else {
			player_move( &pl_work[1] ) ;
			player_move( &pl_work[0] ) ;
		}
	} else if( !( random() & 1 ) ){
		player_move( &pl_work[0] ) ;
		player_move( &pl_work[1] ) ;
		if( pl_work[0].catch_flag < 0 ) player_move( &pl_work[0] ) ;
	} else {
		player_move( &pl_work[1] ) ;
		player_move( &pl_work[0] ) ;
		if( pl_work[1].catch_flag < 0 ) player_move( &pl_work[1] ) ;
	}
}

/*==============================================================*/
/*	The stick and buttons read for this frame: as they are,		*/
/*	back and forward by the facing, and by rl_waza			*/
/*==============================================================*/
static void pl_sw_set( PLAYER_WORK *w )
{
	Uint16 lr ;

	if( !w->cpu_flag ){
		w->pad_sw.old = w->pad_sw.now ;
		w->pad_sw.old_on = w->pad_sw.on ;
		w->pad_sw.now = w->play_sw->now ;
		w->pad_sw.on = ~w->pad_sw.old & w->pad_sw.now ;
		w->pad_sw.off = ~w->pad_sw.now & w->pad_sw.old ;
		w->pad_sw.chg = w->pad_sw.now ^ w->pad_sw.old ;
		w->pl_sw.old = w->pl_sw.now ;
		w->pl_sw.old_on = w->pl_sw.on ;
		w->pl_sw.now = w->pad_sw.now ;
		w->pl_sw.on = w->pad_sw.on ;
		w->pl_sw.off = w->pad_sw.off ;
		if( w->rl_flag ){
			if( ( lr = w->pl_sw.now & KEY_LR ) && lr != KEY_LR ) w->pl_sw.now ^= KEY_LR ;
			if( ( lr = w->pl_sw.on & KEY_LR ) && lr != KEY_LR ) w->pl_sw.on ^= KEY_LR ;
			if( ( lr = w->pl_sw.off & KEY_LR ) && lr != KEY_LR ) w->pl_sw.off ^= KEY_LR ;
		}
		w->pl_sw.chg = w->pl_sw.now ^ w->pl_sw.old ;
		w->atck_sw = w->pl_sw.now ;
		w->rl_sw.old = w->rl_sw.now ;
		w->rl_sw.old_on = w->rl_sw.on ;
		w->rl_sw.now = w->pad_sw.now ;
		w->rl_sw.on = w->pad_sw.on ;
		w->rl_sw.off = w->pad_sw.off ;
		if( w->rl_waza ){
			if( ( lr = w->rl_sw.now & KEY_LR ) && lr != KEY_LR ) w->rl_sw.now ^= KEY_LR ;
			if( ( lr = w->rl_sw.on & KEY_LR ) && lr != KEY_LR ) w->rl_sw.on ^= KEY_LR ;
			if( ( lr = w->rl_sw.off & KEY_LR ) && lr != KEY_LR ) w->rl_sw.off ^= KEY_LR ;
		}
		w->rl_sw.chg = w->rl_sw.now ^ w->rl_sw.old ;
		if( pl_finish_ck( w ) != 1 ) return ;
		w->atck_sw = 0 ;
		if( w->routine_1 == 4 && w->routine_1 == 6 ) return ;	/* never both: the switches are always cleared */
	}
	memset( &w->pl_sw, 0, sizeof( PL_SW ) * 3 ) ;
}

/*==============================================================*/
/*	rl_waza: 1 when em is on w's left, kept while they are		*/
/*	within 8 of each other										*/
/*==============================================================*/
static void set_rl_waza( PLAYER_WORK *w, PLAYER_WORK *em )
{
	Sint16 dx ;
	Uint8 rl ;

	dx = w->xyz.x.w.h - em->xyz.x.w.h ;
	if( dx < 0 ){
		rl = 1 ;
		dx = -dx ;
	} else {
		rl = 0 ;
	}
	dx += 8 ;
	if( dx > 16 ) w->rl_waza = rl ;
}

/*==============================================================*/
/*	A fighter's move for the frame: its start the first time	*/
/*==============================================================*/
static void player_move( PLAYER_WORK *w )
{
	if( w->routine_0 == 0 ){
		pl_init( w ) ;
		w->disp_flag = 1 ;
		w->rl_flag = w->pl_index ^ 1 ;
	} else {
		pl_main_move( w ) ;
	}
}

/*==============================================================*/
/*	A fighter's start: on the floor at its side's place, with	*/
/*	its vitality, standing										*/
/*==============================================================*/
static void pl_init( PLAYER_WORK *w )
{
	pl_floor_set( w ) ;
	pl_flag_clear( w ) ;
	w->be_flag = 1 ;
	w->routine_0 ++ ;
	w->routine_1 = 7 ;
	w->routine_2 = 0 ;
	w->routine_3 = 0 ;
	pl_round_init( w ) ;
	cpu_level_pick() ;
#ifdef CVS2_REV2
	w->xyz = pl_start_pos[w->pl_index] ;
#else
	w->xyz.x.l = pl_start_pos[w->pl_index].x.l ;
	w->xyz.y.l = pl_start_pos[w->pl_index].y.l ;
	w->xyz.z.l = pl_start_pos[w->pl_index].z.l ;
#endif
	w->ground_y = w->xyz.y.w.h ;
	atck_start_flag[w->pl_index] = 0 ;
	gp_g_timer[w->pl_index] = 0 ;
	gp_penalty[w->pl_index] = 0 ;
	gp_hp_max[w->pl_index] = 0 ;
	gp_hp_min[w->pl_index] = 0 ;
	unk_0C25C8FE[w->pl_index] = Sys->round_time ;
	unk_0C25C8F2[w->pl_index] = Sys->round_time ;
	unk_0C25C8F6[w->pl_index] = Sys->round_time ;
	unk_0C25C8FA[w->pl_index] = Sys->round_time ;
	w->dizzy_flag = 0 ;
	w->combo_dm_cnt = 0 ;
	w->win_flag = 0 ;
	if( Sys->winner == w->pl_index ){
		w->vitality = w->vital_next ;
		w->vital_old = w->vital_next ;
	} else {
		w->vitality = w->vital_max ;
		w->vital_old = w->vital_max ;
	}
#ifdef CVS2_REV2
	if( Sys->battle_type == BATTLE_SINGLE ){
		w->vitality = w->vital_max ;
		w->vital_old = w->vital_max ;
	}
#ifdef TARGET_DC
	if( Sys->home_mode == HOME_SURVIVAL ){	/* survival */
		if( w->game_flag & 16 ){
			w->vitality = w->vital_next ;
			w->vital_old = w->vital_next ;
		} else {
			w->vitality = w->vital_max ;
			w->vital_old = w->vital_max ;
		}
	}
	if( Sys->home_mode == HOME_VERSUS || Sys->home_mode == HOME_REPLAY ){	/* versus and replays: the vitality by the handicap */
		if( Sys->winner != w->pl_index || Sys->round_win_max ){
			w->vital_old = w->vitality = w->vital_max / 8 * Sys->handicap[w->pl_index] ;
			w->hdcp_vital_max = w->vitality ;
		}
	}
#endif
#else
	if( Sys->round_win_max ){
		w->vitality = w->vital_max ;
		w->vital_old = w->vital_max ;
	}
#endif
	pl_char_set( w, 0, 0 ) ;
	if( Sys->no_appear ) pl_nml_set( w ) ;
}

/*==============================================================*/
/*	The guard at its start: full, less in the grooves that		*/
/*	parry or Just Defend										*/
/*==============================================================*/
void pl_guard_init( PLAYER_WORK *w )
{
	w->guard_rec_wait = 0 ;
	w->guard_max = 48 ;
	if( w->blocking_ok == 1 ) w->guard_max = w->guard_max * 80 / 100 ;
	if( w->just_defence_ok == 1 ) w->guard_max = w->guard_max * 90 / 100 ;
	w->guard_point = w->guard_max ;
	w->guard_rec_timer = 0 ;
}

/*==============================================================*/
/*	The guard's level shown, 31 while it is over half			*/
/*==============================================================*/
void pl_guard_lv_set( PLAYER_WORK *w )
{
	const Sint8 *tbl ;

	if( w->blocking_ok ) goto max ;
	if( !w->just_defence_ok && w->guard_point < w->guard_max / 2 ){
		tbl = pl_guard_rec_tbl[w->pl_type] ;
		w->guard_rec_timer = tbl[w->guard_point] ;
	} else {
	max :
		w->guard_rec_timer = 31 ;
	}
}

/*==============================================================*/
/*	Every command's work cleared, then the character's own		*/
/*==============================================================*/
void pl_sa3_start( PLAYER_WORK *w )
{
	int i ;

	for( i = 0 ; i < 12 ; i ++ ) com_clear( &w->sys_com_w[i] ) ;
	pl_com_clear_tbl[w->pl_type]( w ) ;
}

/*==============================================================*/
/*	The special moves' command works cleared					*/
/*==============================================================*/
void com_clear_all( PLAYER_WORK *w )
{
	int i ;

	for( i = 0 ; i < 24 ; i ++ ) com_clear( &w->com_w[i] ) ;
}

/*==============================================================*/
void com_clear( COM_WORK *cw )
{
	cw->step = 0 ;
	cw->cnt = 0 ;
	cw->sw = 0 ;
	cw->dir = 0 ;
	cw->timer = 0 ;
	cw->face_flag = 0 ;
	cw->ok_flag = 0 ;
}

/*==============================================================*/
/*	A fighter's move by its routine_1, and its KO's sound		*/
/*==============================================================*/
void pl_act_move( PLAYER_WORK *w )
{
	static void ( *pl_jmp[] )( PLAYER_WORK *w ) = {
		pl_nml, pl_dm, pl_catch, pl_caught, pl_win, pl_timeover, pl_ko, pl_start,
	} ;
	PLAYER_WORK *em = w->em_w ;
	PL45_LOCAL *elw = PL45_LW( em ) ;

	if( ( w->sa_stop_flag | em->sa_stop_flag ) == 0 ){
		if( w->cpu_flag != 0 ){
			if( cpu_answer_ck( w ) == 1 ) cpu_answer_set( w ) ;
		} else {
			pl_com_ck( w ) ;
		}
		pl_timer_dec( w ) ;
		pl_jmp[w->routine_1]( w ) ;
	} else if( w->sa_stop_flag != 0 ){
		if( w->cpu_flag != 0 ){
			if( cpu_answer_ck( w ) == 1 ) cpu_answer_set( w ) ;
		} else {
			pl_com_ck( w ) ;
		}
		pl_timer_dec( w ) ;
		pl_jmp[w->routine_1]( w ) ;
	}
	pl_act_after( w ) ;
	if( w->ko_flag == 2 ){
		w->ko_flag = 3 ;
		w->ko_timer = 3 ;
		dm_slow_set( w, 0 ) ;
	}
	if( w->ko_flag == 3 && -- w->ko_timer == 0 ){
		w->ko_flag = 4 ;
		if( w->dam_type != 34 ){
			if( em->pl_type != PL_SHIN_GOUKI || !elw->ko_mute_flag ) pl_sound_set( w, 0 ) ;
		} else pl_sound_set( w, 23 ) ;
	}
	pl_em_dm_atck_clear( w ) ;
	pl_dummy3( w ) ;
	pl_dummy2( w ) ;
}

/*==============================================================*/
/*	A fighter's move in the fight								*/
/*==============================================================*/
static void pl_main_move( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	pl_em_len_set( w ) ;
	if( ( ( w->sa_stop_flag == 0 ) | ( em->sa_stop_flag == 0 ) ) && w->routine_2 != 8 ) pl_gauge_max_move( w ) ;
	pl_nml_ck( w ) ;
#ifdef TARGET_DC
	switch( Sys->guard_gauge_mode[w->pl_index] ){
	case 0:
		if( w->guard_gauge_mode_old != Sys->guard_gauge_mode[w->pl_index] ){
			if( w->guard_gauge_mode_old == 1 ){
				pl_guard_init( w ) ;
				break ;
			}
		}
		break ;
	case 2:
	case 3:
		break ;
	case 1:
		if( w->guard_point > 0 ) w->guard_point = 0 ;
		break ;
	}
	if( w->guard_gauge_mode_old != Sys->guard_gauge_mode[w->pl_index] ){
		pl_guard_lv_set( w ) ;
		w->guard_gauge_mode_old = Sys->guard_gauge_mode[w->pl_index] ;
	}
#endif
	pl_act_move( w ) ;
}

/*==============================================================*/
void pl_dummy( PLAYER_WORK *w )
{
#ifdef TARGET_DC
	if( Sys->vital_mode[w->pl_index] == 2 || Sys->vital_mode[w->pl_index] == 1 ){
		vital_rec_timer[w->master_id] = 60 ;
		vital_rec_flag[w->pl_index] = 0 ;
	}
#endif
}

/*==============================================================*/
static void pl_nml_ck( PLAYER_WORK *w )
{
#ifdef TARGET_DC
	if( w->routine_1 != 0 ) return ;
	if( pl_sa_freeze_ck() == 1 ) return ;
	switch( Sys->vital_mode[w->pl_index] ){
	case 2:
		w->vitality = w->vitality ;	/* left out of the build */
		break ;
	default:
		break ;
	case 1:
		if( w->vitality > w->pinch_vital ){
			w->vitality = w->pinch_vital ;
			vital_rec_flag[w->pl_index] = 0 ;
		} else if( vital_rec_flag[w->pl_index] ){
			w->vitality += 200 ;
			if( w->vitality > w->pinch_vital ){
				w->vitality = w->pinch_vital ;
				vital_rec_flag[w->pl_index] = 0 ;
			}
		}
		break ;
	case 0:
	case 3:
		return ;
	}
	if( vital_rec_flag[w->pl_index] ){
		if( Sys->home_mode == HOME_VERSUS || Sys->home_mode == HOME_REPLAY ){
			if( w->vitality == w->hdcp_vital_max ){
				vital_rec_flag[w->pl_index] = 0 ;
			} else {
				w->vitality += 200 ;
				if( w->vitality > w->hdcp_vital_max ) w->vitality = w->hdcp_vital_max ;
			}
		} else {
			if( w->vitality == w->vital_max ){
				vital_rec_flag[w->pl_index] = 0 ;
			} else {
				w->vitality += 200 ;
				if( w->vitality > w->vital_max ) w->vitality = w->vital_max ;
			}
		}
	} else if( vital_rec_timer[w->pl_index] ){
		if( -- vital_rec_timer[w->pl_index] == 0 ) vital_rec_flag[w->pl_index] = 1 ;
	} else {
		vital_rec_flag[w->pl_index] = 1 ;
	}
#else
	if( w->routine_1 == 0 ){
		if( pl_sa_freeze_ck() == 1 ){
			w->routine_1 ;	/* a statement that does nothing */
		}
	}
	return ;
#endif
}
