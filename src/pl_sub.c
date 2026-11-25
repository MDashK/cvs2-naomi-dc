/* The fighter's moves that the grooves allow (the roll, the dodge, the safe fall, the charge and the
   gauge's max), the wall jump, the guard, the walk, the round's end, a fighter set up for a round, and
   the commands read each frame: the custom combo, the max mode, the parry's and Just Defend's windows,
   the guard cancels, and the special moves and super combos set. */
#include "player.h"
#include "pl05_def.h"
#include "pl08_def.h"

extern const Sint8 sp_gauge_time_tbl[16], sp_gauge_pinch_tbl[16] ;	/* the charge's frames for each level, and the same once weak */
extern const Uint8 wall_jump_tbl[] ;	/* 1 for each character that jumps off the walls */
extern Sint8 gp_g_timer[2] ;	/* the frames each side has held back, up to 40 */
extern Sint8 atck_start_flag[2] ;	/* set as each side attacks or throws */
extern struct HIT_DATA *hit_data_p[2] ;	/* the attack that hit each side */
extern const Uint8 pl_spr_x1_tbl[] ;
extern const JUMP_SPD_TBL *const pl_jump_spd_tbl[] ;
extern const Sint32 *const pl_walk_spd_tbl[], *const pl_dash_spd_tbl[], *const pl_roll_spd_tbl[], *const pl_run_spd_tbl[] ;
extern const Uint8 pl_stun_tbl[], pl_sex_tbl[] ;
extern const Sint16 pl_vital_tbl[] ;
extern const Uint8 catch_no_tbl[] ;	/* four a character */
extern void ( *pl_ef_set_tbl[] )( PLAYER_WORK *w ) ;
extern void ( *pl_com_ck_tbl[] )( PLAYER_WORK *w ) ;	/* each character's commands read */

/* the side's setting (Sys->dummy_guard) that never guards; the second version has one more before it */
#ifdef CVS2_REV2
#define NO_GUARD	13
#else
#define NO_GUARD	12
#endif

static void pl_groove_set( PLAYER_WORK *w ) ;
static void pl_cc_set( PLAYER_WORK *w ) ;
static int pl_max_ck( PLAYER_WORK *w ) ;
static void parry_sw_set( PLAYER_WORK *w ) ;
static void jd_sw_set( PLAYER_WORK *w ) ;
static int pl_ex_move_ck( PLAYER_WORK *w ) ;
static void pl_ex_move_set( PLAYER_WORK *w ) ;

/****************************************************************/
/*			A roll, or the dodge in the groove that has it		*/
/****************************************************************/
void pl_roll_set( PLAYER_WORK *w )
{
	if( w->reversal_ok ){
		w->reversal_flag = 1 ;
		w->reversal_ok = 0 ;
	}
	w->catch_ng_timer = 0 ;
	w->muteki_timer = 0 ;
	w->muteki_flag = 0 ;
	w->roll_muteki_timer = 0 ;
	w->stand_flag = 0 ;
	if( w->roll_type == 1 ){
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 10 ;
		w->routine_3 = 0 ;
		w->stand_flag = 0 ;
		w->push_prio_flag = 1 ;
		w->cancel_timer = 0 ;
		w->cancel_flag = 3 ;
		w->sp_cancel_flag = 3 ;
		w->roll_muteki_timer = 27 ;
		w->dir = 1 ;
		pl_sound6_set( w ) ;
		pl_char_set( w, 0, 30 ) ;
		pl_groove_ef_set( w, 2 ) ;
	} else {
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 14 ;
		w->routine_3 = 0 ;
		w->stand_flag = 0 ;
		w->push_prio_flag = 1 ;
		w->cancel_timer = 0 ;
		w->cancel_flag = 0 ;
		w->sp_cancel_flag = 0 ;
		w->timer0 = 3 ;
		w->dir = 1 ;
		pl_se33_set( w ) ;
		pl_char_set( w, 0, 61 ) ;
		pl_groove_ef_set( w, 7 ) ;
	}
}

/****************************************************************/
/*			A safe fall: two punches as it lands, in a groove	*/
/*			that has it; the computer's by its level			*/
/****************************************************************/
int pl_ukemi_ck( PLAYER_WORK *w )
{
	if( w->down_escape_ok == 1 && w->vitality >= 0 && w->xyz.y.w.h < w->ground_y + 16 && w->dizzy_flag == 0
	 && w->ukemi_ng == 0 ){
#ifdef TARGET_DC
		switch( Sys->safe_fall[w->pl_index] ){
		case 0 :
			if( w->cpu_flag == 0 ) return com_pp2( w ) ;
			if( w->timer0 == 1 ){
				if( ( random() & 63 ) < w->cpu_level && ( random() & 1 ) == 0 ) return 1 ;
			}
			break ;
		case 3 :
		case 4 :
			return 0 ;
		case 1 :
			return 1 ;
		case 2 :
			if( random() & 1 ) return 1 ;
			else return 0 ;
			break ;
		case 5 :
			if( w->down_delay_ok == 0 ) return 1 ;
			if( random() & 1 ) return 1 ;
			return 0 ;
		}
#else
		if( w->cpu_flag == 0 ) return com_pp2( w ) ;
		if( w->timer0 == 1 && ( random() & 63 ) < w->cpu_level && ( random() & 1 ) == 0 ) return 1 ;
#endif
	}
	return 0 ;
}

void pl_ukemi_set( PLAYER_WORK *w )
{
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 12 ;
	w->routine_3 = 0 ;
	pl_flag_clear( w ) ;
	w->dm_elem = 0 ;
	w->combo_dm_cnt = 0 ;
	w->hit_stop = 0 ;
	w->hit_stop2 = 0 ;
	w->back_stop = 0 ;
	w->muteki_flag = 1 ;
	w->caught_flag = 0 ;
	w->damage_flag = 0 ;
	w->dizzy_flag = 0 ;
	w->dm_hold_flag = 0 ;
	w->escape_flag = 1 ;
	pl_sound71_set( w ) ;
	guard_mark_set( w ) ;
}

/****************************************************************/
/*			The charge of the groove that charges its gauge		*/
/****************************************************************/
int pl_charge_ck( PLAYER_WORK *w )
{
	if( w->cpu_flag == 0 && w->groove_type == 3 && com_hphk( w ) == 1 && w->jump_flag == 0 && w->max_timer == 0 ){
		return 1 ;
	}
	return 0 ;
}

void pl_charge_set( PLAYER_WORK *w )
{
	if( w->reversal_ok ){
		w->reversal_flag = 1 ;
		w->reversal_ok = 0 ;
	}
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 11 ;
	w->routine_3 = 0 ;
	w->rl_flag = w->rl_waza ;
	w->stand_flag = 0 ;
	w->sp_gauge_lv = 0 ;
	if( w->vitality <= w->pinch_vital ) w->sp_gauge_timer = sp_gauge_pinch_tbl[w->sp_gauge_lv] ;
	else w->sp_gauge_timer = sp_gauge_time_tbl[w->sp_gauge_lv] ;
	pl_se66_set( w ) ;
	pl_sound15_set( w ) ;
	pl_char_set( w, 0, 39 ) ;
	ef_charge_set( w ) ;
}

/* the charge's frame: 1 once the gauge is at its max */
int pl_charge_add( PLAYER_WORK *w )
{
	if( w->groove_type == 3 ){
		pl_gauge_max_ck( w ) ;
		if( w->max_timer == 0 ){
			if( -- w->sp_gauge_timer == 0 ){
			pl_gauge_add( w, 1 ) ;
			w->sp_gauge_lv ++ ;
			if( w->sp_gauge_lv == 16 ) w->sp_gauge_lv = 15 ;
				if( w->vitality <= w->pinch_vital ) w->sp_gauge_timer = sp_gauge_pinch_tbl[w->sp_gauge_lv] ;
				else w->sp_gauge_timer = sp_gauge_time_tbl[w->sp_gauge_lv] ;
			}
			pl_gauge_max_ck( w ) ;
			if( w->max_timer == 0 ) return 0 ;
		}
		return 1 ;
	} else if( w->groove_type == 5 ){
		pl_gauge_max_ck( w ) ;
	}
	return 0 ;
}

/****************************************************************/
/*			The gauge at its max, in the grooves that hold it	*/
/****************************************************************/
void pl_gauge_max_ck( PLAYER_WORK *w )
{
	if( w->groove_type == 3 ){
		if( w->max_timer == 0 ){
			if( w->gauge >= 100 ){
				w->gauge = 100 ;
				w->sp_gauge_timer = 10 ;
				w->max_timer = 1 ;
				if( Sys->play_mode != PLAY_DEMO ) pl_gauge_se_set( w ) ;
			}
		}
	} else if( w->groove_type == 5 ){
		if( w->max_timer == 0 ){
			if( w->gauge >= 72 ){
				w->gauge = 0 ;
				if( w->vitality >= 0 ){
					pl_rage_ef_set( w, 0, 64 ) ;
					pl_sound71_set( w ) ;
					if( Sys->play_mode != PLAY_DEMO ) pl_gauge_se_set( w ) ;
					w->max_timer = 1080 ;
				}
			}
		}
	}
}

/* the max's frame: the gauge or its time runs down */
void pl_gauge_max_move( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( !Sys->round_over && w->max_timer != 0 ){
		if( !w->sa_stop_flag && !em->sa_stop_flag ){
			if( w->groove_type == 3 ){
				if( -- w->sp_gauge_timer == 0 ){
					w->sp_gauge_timer = 10 ;
#ifdef TARGET_DC
					if( Sys->gauge_mode[w->pl_index] != 3 )
#endif
					pl_gauge_add( w, -1 ) ;
					if( w->gauge == 0 ){
						w->max_timer = 0 ;
						w->gauge_fill_cnt = 0 ;
					}
				}
			} else if( w->groove_type == 4 || w->groove_type == 5 ){
				if( w->max_timer ){
#ifdef TARGET_DC
					if( Sys->gauge_mode[w->pl_index] != 3 )
#endif
					w->max_timer -- ;
					if( w->max_timer == 0 && w->groove_type == 5 ) w->gauge = 0 ;
				}
			}
		}
	}
}

/****************************************************************/
/*			A jump off the wall it is against					*/
/****************************************************************/
int pl_wall_jump_ck( PLAYER_WORK *w )
{
	if( wall_jump_tbl[w->pl_type] == 1 && w->xyz.y.w.h > w->ground_y + 32 && w->dir
	 && ( w->pl_sw.now & KEY_UP ) && w->kabe_flag ){
		if( w->rate_x > 0 ){
			if( w->kabe_flag == 2 && ( w->pad_sw.now & KEY_LEFT ) ) return 1 ;
		} else if( w->rate_x < 0 ){
			if( w->kabe_flag == 1 && ( w->pad_sw.now & KEY_RIGHT ) ) return 1 ;
		}
	}
	return 0 ;
}

void pl_wall_jump_set( PLAYER_WORK *w )
{
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 3 ;
	w->routine_3 = 5 ;
	w->dir = 1 ;
	if( w->kabe_flag == 1 ) w->rl_flag = 0 ;
	else w->rl_flag = 1 ;
	pl_char_set( w, 0, 60 ) ;
}

/****************************************************************/
/*			A guard against an attack that is out, while		*/
/*			held back											*/
/****************************************************************/
int pl_guard_ck( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	PLAYER_WORK *ew ;

	if( w->guard_break_timer || w->orig_combo_timer || Sys->dummy_guard[w->pl_index] == NO_GUARD ) return 0 ;
	if( w->cpu_flag ) return 0 ;
	if( w->rl_sw.now & KEY_BACK ){
		if( gp_g_timer[w->pl_index] < 40 ) gp_g_timer[w->pl_index] ++ ;
		if( w->jump_flag == 0 ){
			ew = shot_top[0] ;
			if( ew ){
				do {
					if( ew->disp_flag && ew->be_flag == 1 && ew->hit_end_flag == 0 && ew->master_id != w->master_id
					 && ew->cg_adrs->atck_no != 0 ) return 1 ;
				} while( ( ew = ew->behind_w ) ) ;
			}
			if( em->atck_flag != 0 && em->frame_act->yoke_no >= 0 ) return 1 ;
		}
	} else gp_g_timer[w->pl_index] = 0 ;
	return 0 ;
}

/* the same */
int pl_guard_ck2( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	PLAYER_WORK *ew ;

	if( w->guard_break_timer || w->orig_combo_timer || Sys->dummy_guard[w->pl_index] == NO_GUARD ) return 0 ;
	if( w->cpu_flag ) return 0 ;
	if( w->rl_sw.now & KEY_BACK ){
		if( gp_g_timer[w->pl_index] < 40 ) gp_g_timer[w->pl_index] ++ ;
		if( w->jump_flag == 0 ){
			ew = shot_top[0] ;
			if( ew ){
				do {
					if( ew->disp_flag && ew->be_flag == 1 && ew->hit_end_flag == 0 && ew->master_id != w->master_id
					 && ew->cg_adrs->atck_no != 0 ) return 1 ;
				} while( ( ew = ew->behind_w ) ) ;
			}
			if( em->atck_flag != 0 && em->frame_act->yoke_no >= 0 ) return 1 ;
		}
	} else gp_g_timer[w->pl_index] = 0 ;
	return 0 ;
}

void pl_guard_set( PLAYER_WORK *w )
{
	atck_start_flag[w->pl_index] = 1 ;
	if( w->jump_flag == 0 ){
		w->rl_flag = w->rl_waza ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 6 ;
		if( ( w->pl_sw.now & KEY_DOWN ) == 0 ){
			w->stand_flag = 0 ;
			w->routine_3 = 0 ;
			pl_char_set( w, 0, 21 ) ;
		} else {
			w->stand_flag = 1 ;
			w->routine_3 = 2 ;
			pl_char_set( w, 0, 24 ) ;
		}
	} else {
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 3 ;
		w->routine_3 = 4 ;
		pl_char_set( w, 0, 27 ) ;
	}
}

/****************************************************************/
/*			The walk											*/
/****************************************************************/
int pl_walk_ck( PLAYER_WORK *w )
{
	if( w->cpu_flag == 0 && ( w->pl_sw.now & ( KEY_UP | KEY_DOWN ) ) == 0 && ( w->pl_sw.now & ( KEY_FORWARD | KEY_BACK ) ) ) return 1 ;
	return 0 ;
}

void pl_walk_set( PLAYER_WORK *w )
{
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 2 ;
	w->routine_3 = 1 ;
	w->stand_flag = 0 ;
	if( w->rl_sw.now & KEY_FORWARD ){
		w->dir = 0 ;
		pl_char_set( w, 0, 2 ) ;
	} else {
		w->dir = 1 ;
		pl_char_set( w, 0, 3 ) ;
	}
	pl_walk_spd_set( w ) ;
}

/* the walk's speed, forward or back */
void pl_walk_spd_set( PLAYER_WORK *w )
{
	if( w->dir == 0 ) w->rate_x = w->walk_spd_tbl[0] ;
	else w->rate_x = w->walk_spd_tbl[1] ;
	if( w->rl_flag != 0 ) w->rate_x = -w->rate_x ;
}

/* a walk while crouching, which no fighter makes */
int pl_crouch_walk_ck( PLAYER_WORK *w )
{
	return 0 ;
}

void pl_crouch_walk_set( PLAYER_WORK *w )
{
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 2 ;
	w->routine_3 = 3 ;
	w->stand_flag = 1 ;
	w->dir = 0 ;
	pl_walk_spd_set( w ) ;
	w->rate_x = w->rate_x / 3 ;
	pl_char_set( w, 0, 41 ) ;
}

/****************************************************************/
/*			The round's end: the opponent beaten, or the		*/
/*			system's end										*/
/****************************************************************/
int pl_finish_ck( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( ( em->routine_0 == 1 && em->routine_1 == 6 && em->routine_2 == 1 ) || Sys->time_over ) return 1 ;
	return 0 ;
}

void pl_finish_set( PLAYER_WORK *w )
{
	if( w->orig_combo_timer ){
		w->orig_combo_timer = 0 ;
		w->gauge = 0 ;
	}
	if( !( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 0 && w->routine_3 == 1 ) ){
		pl_char_set( w, 0, 0 ) ;
	}
	if( w->win_flag == 1 ){
		w->routine_0 = 1 ;
		w->routine_1 = 4 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
		w->muteki_flag = 1 ;
		w->rl_flag = w->rl_waza ;
		w->win_no = random() % 6 ;
	} else {
		w->routine_0 = 1 ;
		w->routine_1 = 5 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
		w->muteki_flag = 1 ;
		w->rl_flag = w->rl_waza ;
	}
}

/* standing still while the system's unk_32 is set */
int pl_stop_ck( PLAYER_WORK *w )
{
	if( Sys->join_flag ){
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 0 ;
		w->routine_3 = 3 ;
		w->muteki_flag = 1 ;
		pl_char_set( w, 0, 42 ) ;
		return 1 ;
	}
	return 0 ;
}

/* the round over by the system: the side it names wins */
void pl_judge_set( PLAYER_WORK *w )
{
	if( Sys->winner == w->pl_index ){
		w->routine_0 = 1 ;
		w->routine_1 = 4 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
	} else {
		w->routine_0 = 1 ;
		w->routine_1 = 5 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
	}
	if( w->cpu_flag == 0 ) w->judge_flag |= 1 ;
	w->muteki_flag = 1 ;
	w->rl_flag = w->rl_waza ;
	pl_char_set( w, 0, 0 ) ;
}

/****************************************************************/
/*			Back to standing, crouching or falling				*/
/****************************************************************/
void pl_nml_set( PLAYER_WORK *w )
{
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 0 ;
	w->routine_3 = 0 ;
	pl_floor_set( w ) ;
	pl_flag_clear( w ) ;
	w->stand_flag = 0 ;
	pl_char_set( w, 0, 0 ) ;
}

void pl_crouch_set( PLAYER_WORK *w )
{
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 0 ;
	w->routine_3 = 2 ;
	pl_floor_set( w ) ;
	pl_flag_clear( w ) ;
	w->stand_flag = 1 ;
	pl_char_set( w, 0, 1 ) ;
}

void pl_jump_fall_set( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 3 ;
	w->routine_3 = 3 ;
	w->back_stop = 0 ;
	w->dash_req_f = 0 ;
	w->dash_req_b = 0 ;
	w->sjump_flag = +0 ;	/* a plain jump */
	w->down_flag = 0 ;
	w->sa_stop_flag = 0 ;
	w->unk_19d = 0 ;
	w->shot_hit_ok = 0 ;
	w->att_hit_ok = 0 ;
	w->back_flag = 0 ;
	w->cancel_flag = 0 ;
	w->sp_cancel_flag = 0 ;
	w->cancel_timer = 0 ;
	w->yoke_ng_flag = 0 ;
	w->chain_flag = 0 ;
	w->back_stop = 0 ;
	w->muteki_flag = 0 ;
	w->muteki_timer = 0 ;
	w->roll_muteki_timer = 0 ;
	w->scroll_stop = 0 ;
	w->damage_flag = 0 ;
	w->hit_end_flag = 0 ;
	w->kabe_push_ng = 0 ;
	w->wall_ng_flag = 0 ;
	w->caught_flag = 0 ;
	w->quake_x = 0 ;
	w->low_atck_flag = 0 ;
	w->bound_flag = 0 ;
	w->entrance_flag = 0 ;
	w->atck_flag = 0 ;
	w->chained_flag = 0 ;
	w->chain_sw = 0 ;
	w->tobi_cnt = 0 ;
	w->escape_ng = 0 ;
	w->ukemi_ng = 0 ;
	w->catch_flag = 0 ;
	w->guard_break_timer = 0 ;
	w->guard_break_flag = 0 ;
	w->dm_hold_flag = 0 ;
	w->reversal_ok = 0 ;
	w->atemi_ng = 0 ;
	w->chouhatsu_flag = 0 ;
	w->orig_cancel_ng = 0 ;
	w->hit_jump_flag = 0 ;
	if( em->catch_flag ){
		em->catch_flag = 0 ;
		pl_jump_fall_set( em ) ;
		em->dir = 0 ;
		em->rate_x = +0 ;
		em->rate_gx = +0 ;
		em->rate_y = +0 ;
		em->rate_gy = -0x5000 ;
	}
	w->stand_flag = 0 ;
	pl_char_set( w, 0, 51 ) ;
}

/****************************************************************/
/*			A move's flags cleared; one holding the opponent	*/
/*			lets it go											*/
/****************************************************************/
void pl_flag_clear( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	w->dash_req_f = 0 ;
	w->dash_req_b = 0 ;
	w->sjump_flag = 0 ;
	w->jump_flag = 0 ;
	w->down_flag = 0 ;
	w->sa_stop_flag = 0 ;
	w->unk_19d = 0 ;
	w->att_hit_ok = 0 ;
	w->shot_hit_ok = 0 ;
	w->back_flag = 0 ;
	w->back_stop = 0 ;
	w->cancel_flag = 0 ;
	w->sp_cancel_flag = 0 ;
	w->cancel_timer = 0 ;
	w->yoke_ng_flag = 0 ;
	w->chain_flag = 0 ;
	w->back_stop = 0 ;
	w->muteki_flag = 0 ;
	w->muteki_timer = 0 ;
	w->roll_muteki_timer = 0 ;
	w->scroll_stop = 0 ;
	w->damage_flag = 0 ;
	w->hit_end_flag = 0 ;
	w->kabe_push_ng = 0 ;
	w->wall_ng_flag = 0 ;
	w->caught_flag = 0 ;
	w->quake_x = 0 ;
	w->yoke_flag = 0 ;
	w->low_atck_flag = 0 ;
	w->bound_flag = 0 ;
	w->entrance_flag = 0 ;
	w->atck_flag = 0 ;
	w->chained_flag = 0 ;
	w->tobi_cnt = 0 ;
	w->ukemi_ng = 0 ;
	w->escape_ng = 0 ;
	w->catch_flag = 0 ;
	w->guard_break_timer = 0 ;
	w->guard_break_flag = 0 ;
	w->all_hit_ok = 0 ;
	w->catch_set_flag = 0 ;
	w->dm_elem = 0 ;
	w->dm_hold_flag = 0 ;
	w->no_stun_flag = 0 ;
	w->reversal_ok = 0 ;
	w->prio_flag = 0 ;
	w->dm_rl_keep = 0 ;
	w->chain_sw = 0 ;
	w->sa_cancel_flag = 0 ;
	w->atemi_ng = 0 ;
	w->chouhatsu_flag = 0 ;
	w->orig_cancel_ng = 0 ;
	w->hit_jump_flag = 0 ;
	if( em->catch_flag ){
		em->catch_flag = 0 ;
		pl_nml_set( em ) ;
		pl_floor_set( em ) ;
	}
	if( w->pl_type == PL_VEGA ){
		PL08_LW( w )->claw_hit_flag = 0 ;
		PL08_LW( w )->mask_hit_flag = 0 ;
	}
	if( w->pl_type == PL_DHALSIM ) PL05_LW( w )->air_move_flag = 0 ;
}

/****************************************************************/
/*			A fighter set up for a round: its data, its			*/
/*			groove, its gauge and its vitality					*/
/****************************************************************/
void pl_round_init( PLAYER_WORK *w )
{
	PL_DATA_HEAD *hd ;
	Sint32 *box ;
	HIT_ST *st ;
	Sint32 *tbl ;

	w->groove_no = w->groove ;
	w->dm_rate = w->load_dm_rate ;
	hd = ( PL_DATA_HEAD * )w->pl_adrs->data_adrs ;
	box = ( Sint32 * )( w->pl_adrs->data_adrs + hd->box_tbl ) ;
	w->body_box_tbl0 = ( void * )( box[0] + w->pl_adrs->data_adrs ) ;
	w->body_box_tbl1 = ( void * )( box[1] + w->pl_adrs->data_adrs ) ;
	w->body_box_tbl2 = ( void * )( box[2] + w->pl_adrs->data_adrs ) ;
	w->push_box_tbl = ( void * )( box[3] + w->pl_adrs->data_adrs ) ;
	w->hit_data_tbl = ( void * )( box[4] + w->pl_adrs->data_adrs ) ;
	w->frame_box_tbl = ( FRAME_BOX * )( hd->frame_box_tbl + w->pl_adrs->data_adrs ) ;
	w->frame_box = ( FRAME_BOX * )( hd->frame_box_tbl + w->pl_adrs->data_adrs ) ;
	tbl = ( Sint32 * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( *tbl + w->pl_adrs->char_adrs ) ;
	w->char_grp_tbl = tbl ;
	w->spr_x1_flag = pl_spr_x1_tbl[w->pl_type] ;
	w->scale.x = w->scale.y = w->scale.z = 1.0f ;
	w->jump_spd_tbl = pl_jump_spd_tbl[w->pl_type] ;
	w->walk_spd_tbl = pl_walk_spd_tbl[w->pl_type] ;
	w->dash_spd_tbl = pl_dash_spd_tbl[w->pl_type] ;
	w->roll_spd_tbl = pl_roll_spd_tbl[w->pl_type] ;
	w->run_spd_tbl = pl_run_spd_tbl[w->pl_type] ;
	w->frame_act_tbl = ( FRAME_ACT * )( hd->frame_act_tbl + w->pl_adrs->data_adrs ) ;
	w->frame_act = ( FRAME_ACT * )( hd->frame_act_tbl + w->pl_adrs->data_adrs ) ;
	w->hit_data_adrs = 0 ;
	hit_data_p[w->pl_index] = w->hit_data_tbl ;
	w->em_mode = 0 ;
	w->em_r_no_0 = 0 ;
	w->em_r_no_1 = 0 ;
	w->em_r_no_2 = 0 ;
	w->em_r_no_3 = 0 ;
	if( w->pl_index == 0 ) st = &hit_st0 ;
	else st = &hit_st1 ;
	st->routine_1 = 0 ;
	st->routine_2 = 0 ;
	st->routine_3 = 0 ;
	st->atck_level = 0 ;
	st->atck_no = 0 ;
	st->guard_flag = 0 ;
	w->em_taiki = ( Uint16 * )w->pl_adrs->cpu_taiki_adrs ;
	w->em_atck = ( Uint16 * )w->pl_adrs->cpu_atck_adrs ;
	w->em_yoke = ( Uint16 * )w->pl_adrs->cpu_yoke_adrs ;
	w->em_eye = ( Uint16 * )w->pl_adrs->cpu_answer_adrs ;
	pl_floor_set( w ) ;
	pl_flag_clear( w ) ;
	w->blade_flag = 0 ;
	w->ko_flag = 0 ;
	w->ko_timer = 0 ;
	w->stand_flag = 0 ;
	w->catch_ang = 0 ;
	w->char_side = w->pl_index ;
	w->master_id = w->pl_index ;
	w->rl_waza = w->pl_index ^ 1 ;
	w->rl_flag = w->rl_waza ;
	w->col_flag = 1 ;
	w->atck_type = 0 ;
	w->atck_level = 0 ;
	w->atck_pk = 0 ;
	w->atck_sw = 0 ;
	w->char_index = 0 ;
	w->now_koc = 0 ;
	w->guard_gauge_mode_old = 0 ;
	w->disp_ang = 0 ;
	w->obj_flag = OBJ_POS | OBJ_ROT_Z ;
	w->col.a = w->col.r = w->col.g = w->col.b = 1.0f ;
	pl_sa3_start( w ) ;
	w->dash_req_f = 0 ;
	w->dash_req_b = 0 ;
	w->sjump_flag = 0 ;
	pl_groove_set( w ) ;
	switch( w->groove_type ){
	case 0 :
	case 1 :
	case 2 :
	case 4 :
		w->gauge = w->gauge_keep ;
		break ;
	case 3 :
		if( Sys->winner != w->pl_index ) w->gauge = 0 ;
		else w->gauge = w->gauge_keep ;
		break ;
	case 5 :
#ifdef TARGET_DC
		if( Sys->winner != w->pl_index ){
			if( Sys->battle_type & 1 ) w->gauge = w->gauge_keep ;
			else if( Sys->home_mode == HOME_SURVIVAL ) w->gauge = w->gauge_keep ;
			else w->gauge = 0 ;
		} else w->gauge = w->gauge_keep ;
#else
		if( Sys->winner != w->pl_index ){
			if( Sys->battle_type & 1 ) w->gauge = w->gauge_keep ;
			else w->gauge = 0 ;
		} else w->gauge = w->gauge_keep ;
#endif
		break ;
	case -1 :
		w->gauge = 0 ;
		break ;
	}
	w->max_timer = 0 ;
#ifdef TARGET_DC
	if( Sys->gauge_mode[w->pl_index] == 1 ){
		switch( w->groove_type ){
		case 0 :
			pl_gauge_add( w, 168 ) ;
			break ;
		case 1 :
			pl_gauge_add( w, 144 ) ;
			break ;
		case 2 :
			pl_gauge_add( w, 192 ) ;
			break ;
		case 3 :
			if( w->gauge != 100 ){
				pl_gauge_add( w, 100 ) ;
				pl_gauge_max_ck( w ) ;
			}
			break ;
		case 4 :
			if( w->max_timer ){
				if( w->gauge < 216 ){
					w->gauge = 216 ;
					pl_gauge_se_set( w ) ;
					pl_gauge_se2_set( w ) ;
				}
			}
			else pl_gauge_add( w, 216 ) ;
			break ;
		case 5 :
			if( w->gauge != 72 ){
				pl_gauge_add( w, 72 ) ;
				pl_gauge_max_ck( w ) ;
			}
			break ;
		case -1 :
			break ;
		}
	}
#endif
	w->dm_elem = 0 ;
	w->elem_disp = 0 ;
	w->reversal_ok = 0 ;
	w->reversal_flag = 0 ;
	if( Sys->play_mode == PLAY_DEMO ){
		switch( w->groove_type ){
		case 0 :
			pl_gauge_add( w, 168 ) ;
			break ;
		case 1 :
			pl_gauge_add( w, 144 ) ;
			break ;
		case 2 :
			pl_gauge_add( w, 192 ) ;
			break ;
		case 3 :
			if( w->gauge != 100 ){
				pl_gauge_add( w, 100 ) ;
				pl_gauge_max_ck( w ) ;
			}
			break ;
		case 4 :
#ifdef CVS2_REV2
			if( w->max_timer ){
				if( w->gauge < 216 ){
					w->gauge = 216 ;
					pl_gauge_se_set( w ) ;
					pl_gauge_se2_set( w ) ;
				}
			}
			else pl_gauge_add( w, 216 ) ;
#else
			pl_gauge_add( w, 216 ) ;
#endif
			break ;
		case 5 :
			if( w->gauge != 72 ){
				pl_gauge_add( w, 72 ) ;
				pl_gauge_max_ck( w ) ;
			}
			break ;
		case -1 :
			break ;
		}
	}
	pl_guard_init( w ) ;
	w->entrance_flag = 1 ;
	w->stun_max = pl_stun_tbl[w->pl_type] ;
	w->pl_sex = pl_sex_tbl[w->pl_type] ;
	w->vital_max = pl_vital_tbl[w->pl_type] ;
	if( w->cpu_flag == 0 ){
#ifdef CVS2_REV2
		if( w->pl_type == PL_SHIN_GOUKI ) w->vital_max = w->vital_max * 50 / 100 ;
		if( w->pl_type == PL_GOD_RUGAL ) w->vital_max = w->vital_max * 60 / 100 ;
#else
		if( w->pl_type == PL_SHIN_GOUKI || w->pl_type == PL_GOD_RUGAL ) w->vital_max = w->vital_max * 80 / 100 ;
#endif
		if( w->pl_type == PL_EVIL_RYU || w->pl_type == PL_OROCHI_IORI ) w->vital_max = w->vital_max * 80 / 100 ;
	}
	switch( w->dm_rate ){
	case 0 :
		w->vital_max = w->vital_max * 80 / 100 ;
		break ;
	case 1 :
		if( Sys->battle_type == BATTLE_3ON3 ) w->vital_max = w->vital_max * 80 / 100 ;
		break ;
	case 2 :
		w->vital_max = w->vital_max * 117 / 100 ;
		break ;
	case 3 :
		w->vital_max = w->vital_max * 140 / 100 ;
		break ;
	}
	w->pinch_vital = w->vital_max * 30 / 100 ;
	if( Sys->play_mode == PLAY_DEMO ) w->vitality = w->pinch_vital ;
	w->chained_flag = 0 ;
	w->catch_no_f = catch_no_tbl[w->pl_type * 4] ;
	w->catch_no_b = catch_no_tbl[w->pl_type * 4 + 1] ;
	w->jcatch_no_f = catch_no_tbl[w->pl_type * 4 + 2] ;
	w->jcatch_no_b = catch_no_tbl[w->pl_type * 4 + 3] ;
	w->hit_pos_cnt = 0 ;
	w->shot_out_cnt = 0 ;
	pl_ef_set_tbl[w->pl_type]( w ) ;
}

/****************************************************************/
/*			What the groove allows; an edited groove's by its	*/
/*			bits												*/
/****************************************************************/
static void pl_groove_set( PLAYER_WORK *w )
{
	switch( w->groove_no ){
	case 0 :
		w->groove_type = 0 ;
		break ;
	case 1 :
		w->groove_type = 1 ;
		break ;
	case 2 :
		w->groove_type = 2 ;
		break ;
	case 3 :
		w->groove_type = 3 ;
		break ;
	case 4 :
		w->groove_type = 4 ;
		break ;
	case 5 :
		w->groove_type = 5 ;
		break ;
	case 6 :
	case 7 :
#ifdef CVS2_REV2
		if( Sys->ed_gauge[w->pl_index][w->groove_no - 6] == 6 ) w->groove_type = -1 ;
		else w->groove_type = Sys->ed_gauge[w->pl_index][w->groove_no - 6] ;
#else
		if( Sys->ed_gauge[w->groove_no - 6] == 6 ) w->groove_type = -1 ;
		else w->groove_type = Sys->ed_gauge[w->groove_no - 6] ;
#endif
		break ;
	}
	switch( w->groove_no ){
	case 0 :
	case 1 :
	case 2 :
		w->dash_type = 1 ;
		break ;
	case 3 :
	case 4 :
	case 5 :
		w->dash_type = -1 ;
		break ;
	case 6 :
	case 7 :
#ifdef CVS2_REV2
		if( Sys->ed_ability[w->pl_index][w->groove_no - 6] & 0x40 ) w->dash_type = 1 ;
		else if( Sys->ed_ability[w->pl_index][w->groove_no - 6] & 0x80 ) w->dash_type = -1 ;
#else
		if( Sys->ed_ability[w->groove_no - 6] & 0x40 ) w->dash_type = 1 ;
		else if( Sys->ed_ability[w->groove_no - 6] & 0x80 ) w->dash_type = -1 ;
#endif
		else w->dash_type = 0 ;
		break ;
	}
	switch( w->groove_no ){
	case 0 :
	case 1 :
		w->small_jump_ok = 0 ;
		break ;
	case 2 :
	case 3 :
	case 4 :
	case 5 :
		w->small_jump_ok = 1 ;
		break ;
	case 6 :
	case 7 :
#ifdef CVS2_REV2
		if( Sys->ed_ability[w->pl_index][w->groove_no - 6] & 0x2000 ) w->small_jump_ok = 1 ;
#else
		if( Sys->ed_ability[w->groove_no - 6] & 0x2000 ) w->small_jump_ok = 1 ;
#endif
		else w->small_jump_ok = 0 ;
		break ;
	}
	switch( w->groove_no ){
	case 0 :
		w->air_guard_ok = 1 ;
		break ;
	case 1 :
	case 2 :
	case 3 :
	case 4 :
	case 5 :
		w->air_guard_ok = 0 ;
		break ;
	case 6 :
	case 7 :
#ifdef CVS2_REV2
		if( Sys->ed_ability[w->pl_index][w->groove_no - 6] & 0x1000 ) w->air_guard_ok = 1 ;
#else
		if( Sys->ed_ability[w->groove_no - 6] & 0x1000 ) w->air_guard_ok = 1 ;
#endif
		else w->air_guard_ok = 0 ;
		break ;
	}
	switch( w->groove_no ){
	case 0 :
		w->down_escape_ok = 0 ;
		break ;
	case 1 :
		w->down_escape_ok = 1 ;
		break ;
	case 2 :
	case 3 :
		w->down_escape_ok = 0 ;
		break ;
	case 4 :
	case 5 :
		w->down_escape_ok = 1 ;
		break ;
	case 6 :
	case 7 :
#ifdef CVS2_REV2
		if( Sys->ed_ability[w->pl_index][w->groove_no - 6] & 0x8000 ) w->down_escape_ok = 1 ;
#else
		if( Sys->ed_ability[w->groove_no - 6] & 0x8000 ) w->down_escape_ok = 1 ;
#endif
		else w->down_escape_ok = 0 ;
		break ;
	}
	switch( w->groove_no ){
	case 0 :
		w->down_delay_ok = 1 ;
		break ;
	case 1 :
		w->down_delay_ok = 0 ;
		break ;
	case 2 :
	case 3 :
		w->down_delay_ok = 1 ;
		break ;
	case 4 :
	case 5 :
		w->down_delay_ok = 0 ;
		break ;
	case 6 :
	case 7 :
#ifdef CVS2_REV2
		if( Sys->ed_ability[w->pl_index][w->groove_no - 6] & 0x4000 ) w->down_delay_ok = 1 ;
#else
		if( Sys->ed_ability[w->groove_no - 6] & 0x4000 ) w->down_delay_ok = 1 ;
#endif
		else w->down_delay_ok = 0 ;
		break ;
	}
	switch( w->groove_no ){
	case 0 :
	case 1 :
		w->roll_type = 1 ;
		break ;
	case 2 :
		w->roll_type = 0 ;
		break ;
	case 3 :
		w->roll_type = -1 ;
		break ;
	case 4 :
		w->roll_type = 1 ;
		break ;
	case 5 :
		w->roll_type = 0 ;
		break ;
	case 6 :
	case 7 :
#ifdef CVS2_REV2
		if( Sys->ed_ability[w->pl_index][w->groove_no - 6] & 0x100 ) w->roll_type = 1 ;
		else if( Sys->ed_ability[w->pl_index][w->groove_no - 6] & 0x200 ) w->roll_type = -1 ;
#else
		if( Sys->ed_ability[w->groove_no - 6] & 0x100 ) w->roll_type = 1 ;
		else if( Sys->ed_ability[w->groove_no - 6] & 0x200 ) w->roll_type = -1 ;
#endif
		else w->roll_type = 0 ;
		break ;
	}
	switch( w->groove_no ){
	case 0 :
	case 1 :
	case 2 :
	case 3 :
	case 4 :
	case 5 :
		w->chain_combo_ok = 0 ;
		break ;
	case 6 :
	case 7 :
#ifdef CVS2_REV2
		if( Sys->ed_ability[w->pl_index][w->groove_no - 6] & 4 ) w->chain_combo_ok = 1 ;
#else
		if( Sys->ed_ability[w->groove_no - 6] & 4 ) w->chain_combo_ok = 1 ;
#endif
		else w->chain_combo_ok = 0 ;
		break ;
	}
	if( w->pl_type == PL_MORRIGAN ){
		switch( w->groove_no ){
		case 0 :
		case 1 :
		case 2 :
		case 3 :
		case 4 :
		case 5 :
			w->chain_combo_ok = 1 ;
			break ;
		case 6 :
		case 7 :
			break ;
		}
	}
	switch( w->groove_no ){
	case 0 :
	case 1 :
	case 2 :
	case 3 :
	case 4 :
	case 5 :
		w->air_chain_ok = 0 ;
		break ;
	case 6 :
	case 7 :
#ifdef CVS2_REV2
		if( Sys->ed_ability[w->pl_index][w->groove_no - 6] & 8 ) w->air_chain_ok = 1 ;
#else
		if( Sys->ed_ability[w->groove_no - 6] & 8 ) w->air_chain_ok = 1 ;
#endif
		else w->air_chain_ok = 0 ;
		break ;
	}
	switch( w->groove_no ){
	case 0 :
	case 1 :
		w->blocking_ok = 0 ;
		break ;
	case 2 :
		w->blocking_ok = 1 ;
		break ;
	case 3 :
	case 4 :
	case 5 :
		w->blocking_ok = 0 ;
		break ;
	case 6 :
	case 7 :
#ifdef CVS2_REV2
		if( Sys->ed_ability[w->pl_index][w->groove_no - 6] & 1 ) w->blocking_ok = 1 ;
#else
		if( Sys->ed_ability[w->groove_no - 6] & 1 ) w->blocking_ok = 1 ;
#endif
		else w->blocking_ok = 0 ;
		break ;
	}
	switch( w->groove_no ){
	case 0 :
	case 1 :
	case 2 :
	case 3 :
	case 4 :
		w->just_defence_ok = 0 ;
		break ;
	case 5 :
		w->just_defence_ok = 1 ;
		break ;
	case 6 :
	case 7 :
#ifdef CVS2_REV2
		if( Sys->ed_ability[w->pl_index][w->groove_no - 6] & 2 ) w->just_defence_ok = 1 ;
#else
		if( Sys->ed_ability[w->groove_no - 6] & 2 ) w->just_defence_ok = 1 ;
#endif
		else w->just_defence_ok = 0 ;
		break ;
	}
	switch( w->groove_no ){
	case 0 :
	case 1 :
	case 2 :
	case 3 :
	case 4 :
	case 5 :
		w->all_cancel_ok = 0 ;
		break ;
	case 6 :
	case 7 :
#ifdef CVS2_REV2
		if( Sys->ed_ability[w->pl_index][w->groove_no - 6] & 0x20 ) w->all_cancel_ok = 1 ;
#else
		if( Sys->ed_ability[w->groove_no - 6] & 0x20 ) w->all_cancel_ok = 1 ;
#endif
		else w->all_cancel_ok = 0 ;
		break ;
	}
	switch( w->groove_no ){
	case 0 :
	case 1 :
	case 2 :
	case 3 :
	case 4 :
	case 5 :
		w->super_cancel_ok = 0 ;
		break ;
	case 6 :
	case 7 :
#ifdef CVS2_REV2
		if( 0 ) ;	/* left out of the build */
		if( Sys->ed_ability[w->pl_index][w->groove_no - 6] & 0x10 ) w->super_cancel_ok = 1 ;
#else
		if( Sys->ed_ability[w->groove_no - 6] & 0x10 ) w->super_cancel_ok = 1 ;
#endif
		else w->super_cancel_ok = 0 ;
		break ;
	}
	switch( w->groove_no ){
	case 0 :
	case 1 :
		w->gc_attack_ok = 1 ;
		break ;
	case 2 :
		w->gc_attack_ok = 0 ;
		break ;
	case 3 :
	case 4 :
		w->gc_attack_ok = 1 ;
		break ;
	case 5 :
		w->gc_attack_ok = 0 ;
		break ;
	case 6 :
	case 7 :
#ifdef CVS2_REV2
		if( Sys->ed_ability[w->pl_index][w->groove_no - 6] & 0x400 ) w->gc_attack_ok = 1 ;
#else
		if( Sys->ed_ability[w->groove_no - 6] & 0x400 ) w->gc_attack_ok = 1 ;
#endif
		else w->gc_attack_ok = 0 ;
		break ;
	}
	switch( w->groove_no ){
	case 0 :
	case 1 :
	case 2 :
	case 3 :
		w->gc_roll_ok = 0 ;
		break ;
	case 4 :
		w->gc_roll_ok = 1 ;
		break ;
	case 5 :
		w->gc_roll_ok = 0 ;
		break ;
	case 6 :
	case 7 :
#ifdef CVS2_REV2
		if( Sys->ed_ability[w->pl_index][w->groove_no - 6] & 0x800 ) w->gc_roll_ok = 1 ;
#else
		if( Sys->ed_ability[w->groove_no - 6] & 0x800 ) w->gc_roll_ok = 1 ;
#endif
		else w->gc_roll_ok = 0 ;
		break ;
	}
}

/****************************************************************/
/*			The walk's frame: turned back by the stick			*/
/****************************************************************/
void pl_walk_move( PLAYER_WORK *w )
{
	if( w->dir == 0 ){
		if( w->rl_sw.now & KEY_BACK ) pl_walk_set( w ) ;
	} else if( w->rl_sw.now & KEY_FORWARD ) pl_walk_set( w ) ;
	w->xyz.x.l += w->rate_x ;
}

int pl_jump_move( PLAYER_WORK *w )
{
	pl_move( w ) ;
	return pl_land_ck( w ) ;
}

/****************************************************************/
/*			The commands read, and the groove's moves they		*/
/*			start												*/
/****************************************************************/
void pl_com_ck( PLAYER_WORK *w )
{
	if( w->cpu_flag == 0 ){
		pl_com_ck_tbl[w->pl_type]( w ) ;
		pl_com_dummy( w ) ;
		if( pl_sa_freeze_ck() == 0 && w->hit_stop == 0 && w->hit_stop2 == 0 ){
			if( pl_cc_ck( w ) == 1 ){
				pl_cc_set( w ) ;
				return ;
			}
			if( pl_max_ck( w ) == 1 ){
				pl_max_set( w ) ;
				return ;
			}
			parry_sw_set( w ) ;
			jd_sw_set( w ) ;
		}
		if( pl_ex_move_ck( w ) == 1 ){
			pl_ex_move_set( w ) ;
			return ;
		}
		if( com_66( w ) == 1 ) w->dash_req_f = 1 ;
		else w->dash_req_f = 0 ;
		if( com_44( w ) == 1 ) w->dash_req_b = 1 ;
		else w->dash_req_b = 0 ;
		if( com_28( w ) == 1 ){
			com_clear( &w->sys_com_w[2] ) ;
			if( w->routine_1 || w->routine_2 != 3 ) w->sjump_flag = 1 ;
		}
	}
}

void pl_com_dummy( PLAYER_WORK *w )
{
}

/****************************************************************/
/*			The custom combo, in the groove that has it			*/
/****************************************************************/
int pl_cc_ck( PLAYER_WORK *w )
{
	if( w->groove_type == 1 ){
		if( w->cpu_flag == 0 ){
			if( com_hphk( w ) == 1 ){
				if( w->gauge == 144 ) return pl_cc_ok_ck( w ) ;
			}
		}
	}
	return 0 ;
}

static void pl_cc_set( PLAYER_WORK *w )
{
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 15 ;
	w->routine_3 = 0 ;
	w->stand_flag = 0 ;
	w->push_prio_flag = 1 ;
	w->atck_flag = 1 ;
}

/****************************************************************/
/*			The max mode, in the groove that has it				*/
/****************************************************************/
static int pl_max_ck( PLAYER_WORK *w )
{
	if( w->groove_type == 4 ){
		if( w->cpu_flag == 0 ){
			if( w->max_timer == 0 ){
				if( com_hphk( w ) == 1 ){
					if( w->gauge >= 72 ) return pl_max_ok_ck( w ) ;
				}
			}
		}
	}
	return 0 ;
}

void pl_max_set( PLAYER_WORK *w )
{
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 17 ;
	w->routine_3 = 0 ;
	w->stand_flag = 0 ;
	w->push_prio_flag = 1 ;
	w->dir = 1 ;
	pl_char_set( w, 0, 69 ) ;
}

/****************************************************************/
/*			The parry's windows: the stick tapped forward,		*/
/*			down, or forward in the air							*/
/****************************************************************/
static void parry_sw_set( PLAYER_WORK *w )
{
	if( w->blocking_ok != 0 ){
		if( ( w->rl_sw.chg & KEY_BUTTON ) == 0 ){
			if( w->block_nml_ng == 0 ){
				if( w->block_nml == 0 ){
					if( ( w->rl_sw.on & ( KEY_LEVER | KEY_BUTTON ) ) == KEY_FORWARD && ( w->rl_sw.old & ( KEY_LEVER | KEY_BUTTON ) ) == 0 ){
						w->block_nml = 6 ;
						w->block_nml_ng = 24 ;
					}
				}
			} else if( w->block_nml ){
				if( ( w->rl_sw.on & ( KEY_LEVER | KEY_BUTTON ) ) == KEY_FORWARD || ( w->rl_sw.now & KEY_BACK ) ) w->block_nml = 0 ;
				else if( ( w->rl_sw.off & ( KEY_LEVER | KEY_BUTTON ) ) == KEY_FORWARD && ( w->rl_sw.now & ( KEY_LEVER | KEY_BUTTON ) ) == 0 ) w->block_nml += 5 ;
				if( w->rl_sw.now & KEY_LEVER ){
					if( ( w->rl_sw.now & KEY_LEVER ) != KEY_FORWARD ) w->block_nml = 0 ;
				}
			}
			if( w->block_sit_ng == 0 ){
				if( w->block_sit == 0 ){
					if( ( w->rl_sw.on & ( KEY_LEVER | KEY_BUTTON ) ) == KEY_DOWN && ( w->rl_sw.old & ( KEY_LEVER | KEY_BUTTON ) ) == 0 ){
						w->block_sit = 6 ;
						w->block_sit_ng = 24 ;
					}
				}
			} else if( w->block_sit ){
				if( ( w->rl_sw.on & ( KEY_LEVER | KEY_BUTTON ) ) == KEY_DOWN || ( w->rl_sw.now & KEY_BACK ) ) w->block_sit = 0 ;
				else if( ( w->rl_sw.off & ( KEY_LEVER | KEY_BUTTON ) ) == KEY_DOWN && ( w->rl_sw.now & ( KEY_LEVER | KEY_BUTTON ) ) == 0 ) w->block_sit += 5 ;
				if( w->rl_sw.now & KEY_LEVER ){
					if( ( w->rl_sw.now & KEY_LEVER ) != KEY_DOWN ) w->block_sit = 0 ;
				}
			}
			if( w->block_jmp_ng == 0 ){
				if( w->block_jmp == 0 ){
					if( ( w->rl_sw.on & ( KEY_LEVER | KEY_BUTTON ) ) == KEY_FORWARD && ( w->rl_sw.old & ( KEY_LEVER | KEY_BUTTON ) ) == 0 ){
						w->block_jmp = 6 ;
						w->block_jmp_ng = 24 ;
					}
				}
			} else if( w->block_jmp ){
				if( ( w->rl_sw.on & ( KEY_LEVER | KEY_BUTTON ) ) == KEY_FORWARD || ( w->rl_sw.now & KEY_BACK ) ) w->block_jmp = 0 ;
				else if( ( w->rl_sw.off & ( KEY_LEVER | KEY_BUTTON ) ) == KEY_FORWARD && ( w->rl_sw.now & ( KEY_LEVER | KEY_BUTTON ) ) == 0 ) w->block_jmp += 3 ;
				if( w->rl_sw.now & KEY_LEVER ){
					if( ( w->rl_sw.now & KEY_LEVER ) == KEY_FORWARD ) return ;
					w->block_jmp = 0 ;
				}
			}
			return ;
		}
	}
	w->block_nml = 0 ;
	w->block_sit = 0 ;
	w->block_jmp = 0 ;
}

/****************************************************************/
/*			Just Defend's windows: the stick tapped back or		*/
/*			down and back										*/
/****************************************************************/
static void jd_sw_set( PLAYER_WORK *w )
{
	if( w->just_defence_ok == 0 ) goto clear ;
	if( ( w->rl_sw.chg & KEY_BUTTON ) == 0 ){
		if( w->jd_nml == 0 ){
			if( w->jd_nml_ng == 0 ){
				if( ( w->rl_sw.on & ( KEY_LEVER | KEY_BUTTON ) ) == KEY_BACK && ( w->rl_sw.old & ( KEY_LEVER | KEY_BUTTON ) ) == 0 ) w->jd_nml = 8 ;
			}
		} else if( ( w->rl_sw.now & ( KEY_LEVER | KEY_BUTTON ) ) == ( KEY_DOWN | KEY_BACK ) ){
			w->jd_sit = w->jd_nml ;
			w->jd_nml = 0 ;
		}
		if( w->jd_sit == 0 ){
			if( w->jd_sit_ng == 0 ){
				if( ( w->rl_sw.on & ( KEY_LEVER | KEY_BUTTON ) ) == ( KEY_DOWN | KEY_BACK ) && ( w->rl_sw.old & ( KEY_LEVER | KEY_BUTTON ) ) == 0 ) w->jd_sit = 8 ;
			}
		} else if( ( w->rl_sw.now & ( KEY_LEVER | KEY_BUTTON ) ) == KEY_BACK ){
			w->jd_nml = w->jd_sit ;
			w->jd_sit = 0 ;
		}
		if( w->jd_jmp == 0 && w->jd_jmp_ng == 0 ){
			if( ( w->rl_sw.on & ( KEY_LEVER | KEY_BUTTON ) ) == KEY_BACK || ( w->rl_sw.on & ( KEY_LEVER | KEY_BUTTON ) ) == ( KEY_DOWN | KEY_BACK ) ){
				if( ( w->rl_sw.old & ( KEY_LEVER | KEY_BUTTON ) ) == 0 ) w->jd_jmp = 8 ;
			}
		}
		if( w->rl_sw.off & KEY_BACK ){
			w->jd_nml = 0 ;
			w->jd_sit = 0 ;
			w->jd_jmp = 0 ;
			w->jd_nml_ng = 8 ;
			w->jd_sit_ng = 8 ;
			w->jd_jmp_ng = 8 ;
		}
	} else {
	clear :
		w->jd_nml = 0 ;
		w->jd_sit = 0 ;
		w->jd_jmp = 0 ;
	}
}

/****************************************************************/
/*			A special move, a super combo, and a guard cancel	*/
/*			set													*/
/****************************************************************/
void pl_sp_set( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	atck_start_flag[w->pl_index] = 1 ;
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 7 ;
	w->routine_3 = 0 ;
	w->reversal_ok = 0 ;
	w->atemi_ng = 0 ;
	w->catch_ng_timer = 0 ;
	w->hit_end_flag = 0 ;
	w->obj_flag = 0 ;
	w->col.a = 1.0f ;
	w->att_hit_ok = 0 ;
	w->shot_hit_ok = 0 ;
	w->chain_sw = 0 ;
	w->stand_flag = 0 ;
	w->atck_flag = 1 ;
	w->wall_ng_flag = 0 ;
	if( w->sa_cancel_flag ){
		em->tobi_cnt = 0 ;
		pl_sound54_set( w ) ;
		pl_sound53_set( w ) ;
	}
	if( w->pl_type == PL_BLANKA ) pl_sound53_set( w ) ;
	cpu_level_sp( w ) ;
}

void pl_sa_set( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	atck_start_flag[w->pl_index] = 1 ;
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 8 ;
	w->routine_3 = 0 ;
	w->reversal_ok = 0 ;
	w->atemi_ng = 0 ;
	w->catch_ng_timer = 0 ;
	w->hit_end_flag = 0 ;
	w->orig_cancel_ng = 1 ;
	w->obj_flag = 0 ;
	w->col.a = 1.0f ;
	w->att_hit_ok = 0 ;
	w->shot_hit_ok = 0 ;
	w->chain_sw = 0 ;
	w->stand_flag = 0 ;
	w->atck_flag = 1 ;
	w->wall_ng_flag = 0 ;
	if( w->sa_cancel_flag ){
		em->tobi_cnt = 0 ;
		pl_sound54_set( w ) ;
		pl_sound53_set( w ) ;
	}
	if( w->pl_type == PL_BLANKA ) pl_sound53_set( w ) ;
	cpu_level_sa( w ) ;
}

/* the guard cancel's attack */
void pl_ex_set( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	atck_start_flag[w->pl_index] = 1 ;
	w->gc_bonus = 1 ;
#ifdef TARGET_DC
	switch( Sys->guard_gauge_mode[w->pl_index] ){
	case 0 :
		w->guard_point -= 15 ;
		if( w->guard_point < 0 ) w->guard_point = 0 ;
		break ;
	case 1 :
		w->guard_point = 0 ;
		break ;
	case 2 :
	case 3 :
		break ;
	}
#else
	w->guard_point -= 15 ;
	if( w->guard_point < 0 ) w->guard_point = 0 ;
#endif
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 7 ;
	w->routine_3 = 0 ;
	w->muteki_timer = 18 ;
	w->reversal_ok = 0 ;
	w->atemi_ng = 0 ;
	w->catch_ng_timer = 0 ;
	w->hit_end_flag = 0 ;
	w->att_hit_ok = 0 ;
	w->shot_hit_ok = 0 ;
	w->stand_flag = 0 ;
	w->chain_sw = 0 ;
	w->atck_flag = 1 ;
	w->wall_ng_flag = 0 ;
	cpu_level_ex( w ) ;
	w->hit_stop2 = 16 ;
	em->hit_stop2 = 8 ;
	pl_ex_gauge_sub( w ) ;
	ef_hit_mark_set( w ) ;
}

/* the guard cancel's move, in the groove that has it */
static int pl_ex_move_ck( PLAYER_WORK *w )
{
	if( w->gc_roll_ok == 1 && com_lplk2( w ) == 1 && pl_ex_ok_ck( w ) == 1 ) return 1 ;
	return 0 ;
}

static void pl_ex_move_set( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	atck_start_flag[w->pl_index] = 1 ;
	w->gc_bonus = 1 ;
#ifdef TARGET_DC
	switch( Sys->guard_gauge_mode[w->pl_index] ){
	case 0 :
		w->guard_point -= 10 ;
		if( w->guard_point < 0 ) w->guard_point = 0 ;
		break ;
	case 1 :
		w->guard_point = 0 ;
		break ;
	case 2 :
	case 3 :
		break ;
	}
#else
	w->guard_point -= 10 ;
	if( w->guard_point < 0 ) w->guard_point = 0 ;
#endif
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 19 ;
	w->routine_3 = 0 ;
	if( w->cpu_flag == 0 ){
#ifdef TARGET_DC
		w->dir = 0 ;
		switch( Sys->dummy_guard[w->pl_index] ){
		case 0 :
		case 1 :
		case 2 :
		case 3 :
		case 4 :
		case 5 :
		case 6 :
		case 7 :
		case 8 :
		case 9 :
		case 13 :
			break ;
		case 10 :
			w->dir = 1 ;
			break ;
		case 11 :
			w->dir = -1 ;
			break ;
		case 12 :
			if( random() & 1 ) w->dir = -1 ;
			else w->dir = 1 ;
			break ;
		}
		if( w->dir == 0 ){
			if( w->rl_sw.now & KEY_BACK ) w->dir = -1 ;
			else w->dir = 1 ;
		}
#else
		if( w->rl_sw.now & KEY_BACK ) w->dir = -1 ;
		else w->dir = 1 ;
#endif
	} else if( random() & 1 ) w->dir = -1 ;
	else w->dir = 1 ;
	w->stand_flag = 0 ;
	w->push_prio_flag = 1 ;
	w->cancel_timer = 0 ;
	w->cancel_flag = 0 ;
	w->sp_cancel_flag = 0 ;
	w->roll_muteki_timer = 27 ;
	w->hit_stop2 = 16 ;
	em->hit_stop2 = 16 ;
	pl_ex_gauge_sub( w ) ;
	ef_hit_mark_set( w ) ;
}

/****************************************************************/
/*			Kept within the screen's edges, 160 each side of	*/
/*			its middle, and the opponent pushed back with it	*/
/****************************************************************/
void pl_scr_end_set( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	Sint16 x ;
	Sint16 d ;

	if( w->wall_ng_flag ) return ;
	sub_dummy( w ) ;
	w->kabe_flag = 0 ;
	x = scr_work.center_x.w.h ;
	if( w->xyz.x.w.h <= x - 160 ){
		d = w->xyz.x.w.h - x + 160 ;
		if( w->catch_flag > 0 ) em->xyz.x.w.h -= d ;
		w->xyz.x.w.h -= d ;
		w->kabe_flag = 1 ;
	} else if( w->xyz.x.w.h >= x + 160 ){
		d = w->xyz.x.w.h - x - 160 ;
		if( w->catch_flag > 0 ) em->xyz.x.w.h -= d ;
		w->xyz.x.w.h -= d ;
		w->kabe_flag = 2 ;
	} else return ;
	if( w->routine_0 == 1 ){
		if( ( w->routine_1 == 1 || ( w->routine_1 == 0 && w->routine_2 == 18 ) ) && w->shot_hit_ok == 0
		 && ( w->jump_flag == 0 || w->bound_flag != 0 ) && ( w->kabe_push_ng == 0 || em->kabe_push_ng == 0 )
		 && ( !em->kabe_flag || w->kabe_flag == em->kabe_flag ) ) em->xyz.x.w.h -= d ;
	}
}

/* both fighters kept within the screen's edges together */
void pl_scr_end_set2( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	PLAYER_WORK *l ;
	PLAYER_WORK *r ;
	Sint16 d ;

	if( w->xyz.x.w.h < em->xyz.x.w.h ){
		l = w ;
		r = em ;
	} else {
		l = em ;
		r = w ;
	}
	if( w->wall_ng_flag != 0 ) return ;
	l->kabe_flag = 0 ;
	r->kabe_flag = 0 ;
	if( l->xyz.x.w.h <= scr_work.center_x.w.h - 160 ){
		d = l->xyz.x.w.h - scr_work.center_x.w.h + 160 ;
		w->xyz.x.w.h -= d ;
		em->xyz.x.w.h -= d ;
		l->kabe_flag = 1 ;
	}
	if( r->xyz.x.w.h >= scr_work.center_x.w.h + 160 ){
		d = r->xyz.x.w.h - scr_work.center_x.w.h - 160 ;
		w->xyz.x.w.h -= d ;
		em->xyz.x.w.h -= d ;
		r->kabe_flag = 2 ;
	}
}

void pl_dummy2( PLAYER_WORK *w )
{
}

void pl_dummy3( PLAYER_WORK *w )
{
}

/****************************************************************/
/*			The fighter's drawing priority (prio_point): by what	*/
/*			it is doing, then by its character, and the second	*/
/*			side's after the first's							*/
/****************************************************************/
void pl_prio_set( PLAYER_WORK *w )
{
	if( w->catch_set_flag ) return ;
	switch( w->routine_1 ){
	case 0 :
		switch( w->routine_2 ){
		case 0 :
		case 1 :
		case 2 :
		case 3 :
		case 4 :
		case 9 :
		case 16 :
			if( w->jump_flag == 0 ){
				if( w->stand_flag == 0 ) w->prio_point = 0xd000 ;
				else w->prio_point = 0xc000 ;
			} else w->prio_point = 0xb000 ;
			break ;
		case 5 :
			if( w->jump_flag == 0 ){
				if( w->stand_flag == 0 ) w->prio_point = 0xa000 ;
				else w->prio_point = 0x9000 ;
			} else w->prio_point = 0x8000 ;
			break ;
		case 6 :
		case 18 :
		case 19 :
			w->prio_point = 0xe000 ;
			break ;
		case 13 :
			w->prio_point = 0x1000 ;
			break ;
		case 10 :
		case 12 :
			w->prio_point = 0 ;
			break ;
		case 8 :
		case 15 :
		case 17 :
			if( w->jump_flag == 0 ){
				if( w->stand_flag == 0 ) w->prio_point = 0x4000 ;
				else w->prio_point = 0x3000 ;
			} else w->prio_point = 0x2000 ;
			break ;
		case 14 :
			if( w->routine_3 != 4 ) w->prio_point = 0xf000 ;
			else if( w->jump_flag == 0 ){
				if( w->stand_flag == 0 ) w->prio_point = 0xa000 ;
				else w->prio_point = 0x9000 ;
			} else w->prio_point = 0x8000 ;
			break ;
		case 7 :
		case 11 :
			if( w->jump_flag == 0 ){
				if( w->stand_flag == 0 ) w->prio_point = 0x7000 ;
				else w->prio_point = 0x6000 ;
			} else w->prio_point = 0x5000 ;
			break ;
		}
		break ;
	case 4 :
	case 7 :
		if( w->jump_flag == 0 ){
			if( w->stand_flag == 0 ) w->prio_point = 0xd000 ;
			else w->prio_point = 0xc000 ;
		} else w->prio_point = 0xb000 ;
		break ;
	case 5 :
	case 1 :
	case 6 :
		w->prio_point = 0xe000 ;
		break ;
	case 2 :
	case 3 :
		break ;
	}
	switch( w->pl_type ){
	case PL_NAKORURU : break ;
	case PL_YURI : w->prio_point += 0x010 ; break ;
	case PL_ATHENA : w->prio_point += 0x020 ; break ;
	case PL_MAI : w->prio_point += 0x030 ; break ;
	case PL_CAMMY : w->prio_point += 0x040 ; break ;
	case PL_SAKURA : w->prio_point += 0x050 ; break ;
	case PL_HIBIKI : w->prio_point += 0x060 ; break ;
	case PL_CHUN_LI : w->prio_point += 0x070 ; break ;
	case PL_MORRIGAN : w->prio_point += 0x080 ; break ;
	case PL_MAKI : w->prio_point += 0x090 ; break ;
	case PL_YUN : w->prio_point += 0x0a0 ; break ;
	case PL_DAN : w->prio_point += 0x0b0 ; break ;
	case PL_ROLENTO : w->prio_point += 0x0c0 ; break ;
	case PL_KING : w->prio_point += 0x0d0 ; break ;
	case PL_VICE : w->prio_point += 0x0e0 ; break ;
	case PL_OROCHI_IORI : w->prio_point += 0x0f0 ; break ;
	case PL_EVIL_RYU : w->prio_point += 0x100 ; break ;
	case PL_JOE : w->prio_point += 0x110 ; break ;
	case PL_SHIN_GOUKI : w->prio_point += 0x120 ; break ;
	case PL_AKUMA : w->prio_point += 0x130 ; break ;
	case PL_KYO : w->prio_point += 0x140 ; break ;
	case PL_KEN : w->prio_point += 0x150 ; break ;
	case PL_RYU : w->prio_point += 0x160 ; break ;
	case PL_IORI : w->prio_point += 0x170 ; break ;
	case PL_GUILE : w->prio_point += 0x180 ; break ;
	case PL_ROCK : w->prio_point += 0x190 ; break ;
	case PL_HAOHMARU : w->prio_point += 0x1a0 ; break ;
	case PL_BENIMARU : w->prio_point += 0x1b0 ; break ;
	case PL_RYO : w->prio_point += 0x1c0 ; break ;
	case PL_KIM : w->prio_point += 0x1d0 ; break ;
	case PL_TERRY : w->prio_point += 0x1e0 ; break ;
	case PL_BALROG : w->prio_point += 0x1f0 ; break ;
	case PL_KYOSUKE : w->prio_point += 0x200 ; break ;
	case PL_DHALSIM : w->prio_point += 0x210 ; break ;
	case PL_BISON : w->prio_point += 0x220 ; break ;
	case PL_VEGA : w->prio_point += 0x230 ; break ;
	case PL_TODOH : w->prio_point += 0x240 ; break ;
	case PL_EAGLE : w->prio_point += 0x250 ; break ;
	case PL_BLANKA : w->prio_point += 0x260 ; break ;
	case PL_GEESE : w->prio_point += 0x270 ; break ;
	case PL_HONDA : w->prio_point += 0x280 ; break ;
	case PL_YAMAZAKI : w->prio_point += 0x290 ; break ;
	case PL_GOD_RUGAL : w->prio_point += 0x2a0 ; break ;
	case PL_RUGAL : w->prio_point += 0x2b0 ; break ;
	case PL_SAGAT : w->prio_point += 0x2c0 ; break ;
	case PL_ZANGIEF : w->prio_point += 0x2d0 ; break ;
	case PL_RAIDEN : w->prio_point += 0x2e0 ; break ;
	case PL_CHANG : w->prio_point += 0x2f0 ; break ;
	default : w->prio_point += 0x100 ; break ;
	}
	if( w->pl_index != 0 ) w->prio_point += 8 ;
}

/****************************************************************/
/*			An attack started while the last one's hit holds	*/
/*			the fighters, on the floor and in the air			*/
/****************************************************************/
void pl_atck_cancel_ck( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->cpu_flag == 0 && w->orig_combo_timer > 1 && w->orig_cancel_ng == 0 && ( w->att_hit_ok || w->shot_hit_ok ) && w->routine_2 != 9
	 && w->jump_flag == 0 && pl_sa_freeze_ck() == 0 && w->col.a == 1.0f && w->catch_flag == 0 && em->catch_flag == 0
	 && pl_nml_atck_ck( w ) == 1 ){
		if( w->shot_hit_ok != 0 ) w->chain_sw = w->pl_sw.on ;
		if( w->jump_flag == 0 ) pl_nml_atck_set( w ) ;
	}
}

void pl_jump_atck_cancel_ck( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->cpu_flag == 0 && w->orig_combo_timer > 1 && w->orig_cancel_ng == 0 && ( w->att_hit_ok || w->shot_hit_ok )
	 && pl_sa_freeze_ck() == 0 && w->col.a == 1.0f && w->catch_flag == 0 && em->catch_flag == 0 && pl_nml_atck_ck( w ) == 1 ){
		if( w->shot_hit_ok != 0 ) w->chain_sw = w->pl_sw.on ;
		pl_jump_atck_set( w ) ;
	}
}
