/* The home game's character select, each side's steps: the groove, the characters, their ratios,
   the stage and the handicap, and the cursor moves for them. */
#include "dc.h"
#include "scr.h"
#include "player.h"

extern Sint8 net_my_side ;	/* in a network game, the side that is this console's */
extern Sint32 sel_cur_pos[2][2] ;	/* select.c: each side's cursor's place, x then y */

extern int groove_snk_ck( int side, int groove ) ;	/* 1 for the S, N and K grooves, and for a side's edited one like them */
extern void load_req_player_face_once( PLAYER_WORK *w, int no ) ;
extern void net_col_copy( Sint32 side ) ;
extern void net_col_set( int side, int no, int col ) ;
extern void sel_move_se( int side, int no ) ;
extern int groove_net_ck( EDIT_GROOVE *p ) ;
extern void sel_order_move( PLAYER_WORK *w ) ;
extern void sel_handicap_move( PLAYER_WORK *w ) ;
extern void sel_stage_move( PLAYER_WORK *w ) ;
extern void scene_file_req( int no ) ;
extern int sel_cursor_find( Sint8 side, Sint8 no ) ;

extern Uint16 net_game_cnt ;

void sel_side_0( PLAYER_WORK *w ) ;
void sel_side_1( PLAYER_WORK *w ) ;
void sel_side_2( PLAYER_WORK *w ) ;
void sel_side_3( PLAYER_WORK *w ) ;
void sel_side_4( PLAYER_WORK *w ) ;
void sel_side_5( PLAYER_WORK *w ) ;
void sel_side_6( PLAYER_WORK *w ) ;
void sel_side_7( PLAYER_WORK *w ) ;
void sel_side_8( PLAYER_WORK *w ) ;
static int sel_team_end( PLAYER_WORK *w ) ;
static void sel_char_move( PLAYER_WORK *w ) ;
static void sel_mask_set( PLAYER_WORK *w, Uint32 *mask ) ;
static void sel_random_roll( PLAYER_WORK *w ) ;
static Sint8 sel_random_char( PLAYER_WORK *w, Sint8 no, Sint8 old, Sint8 same ) ;
static void sel_color_set( PLAYER_WORK *w, Uint16 key ) ;
static Sint8 sel_color_free( PLAYER_WORK *w, Sint8 col ) ;
static void sel_cursor_next( PLAYER_WORK *w ) ;
static void sel_groove_move( PLAYER_WORK *w ) ;
static void sel_groove_list( Sint8 *list, Sint8 *n, Sint8 side ) ;
static int sel_groove_one( PLAYER_WORK *w ) ;

/*==============================================================*/
/*	The groove															*/
/*==============================================================*/
void sel_side_0( PLAYER_WORK *w )
{
	Uint16 key ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->rate_y = 0 ;
		sel_w.groove_cur[w->pl_index] = 0 ;
		sel_w.cur_state[w->pl_index] = 0 ;
		sel_w.side_timer[w->pl_index] = 4 ;
		if( sel_groove_one( w ) ) goto decide ;
		sel_w.random_char[w->pl_index] = 0 ;
	case 1 :
		key = w->side_sw->on ;
		if( !sel_w.timer ) key = KEY_BUTTON ;
		if( key & KEY_BUTTON ){
	decide :
			menu_se_decide_side( w->pl_index ) ;
			w->routine_0 ++ ;
			w->timer0 = 32 ;
			sel_w.cur_state[w->pl_index] = 1 ;
			return ;
		}
		sel_groove_move( w ) ;
		break ;
	case 2 :
		if( -- w->timer0 <= 0 ) w->routine_0 ++ ;
		break ;
	case 3 :
		w->snk_groove = groove_snk_ck( w->pl_index, w->groove ) ;
		sel_w.side_step[w->pl_index] ++ ;
		w->routine_0 = 0 ;
		w->timer0 = 0 ;
		sel_w.groove_cur[w->pl_index] = 0 ;
		break ;
	}
}

/*==============================================================*/
/*	The characters														*/
/*==============================================================*/
void sel_side_1( PLAYER_WORK *w )
{
	SEL_WORK *sw = &sel_w ;
	Uint16 key ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->rate_y = 1 ;
		sw->cur_state[w->pl_index] = 0 ;
		sw->random_char[w->pl_index] = 0 ;
		sw->side_timer[w->pl_index] = 1 ;
		sel_random_roll( w ) ;
	case 1 :
		key = w->side_sw->on & ( KEY_BUTTON | KEY_START ) ;
		if( sel_w.timer == 0 ){
			if( w->team_cnt && Sys->member_num == 0 ){
				sw->cur[w->pl_index][1] = 6 ;
				sw->cur[w->pl_index][0] = 5 ;
				sw->char_no[w->pl_index] = SEL_DC_END ;
				w->pl_type = SEL_DC_END ;
			}
			key = KEY_LP ;
		} else {
			sel_char_move( w ) ;
			sel_random_roll( w ) ;
		}
		if( !key ) break ;
		menu_se_decide_side( w->pl_index ) ;
		if( w->pl_type != SEL_DC_END ){
			w->team_pl_type[w->team_cnt] = w->pl_type ;
			if( w->rate_gx ) w->team_pl_type[w->team_cnt] = sel_w.random_char[w->pl_index] ;
			w->team_pl_type[w->team_cnt + 1] = -1 ;
			w->team_order[w->team_cnt] = w->team_cnt ;
			w->team_order[w->team_cnt + 1] = -1 ;
			sel_color_set( w, key ) ;
			sw->side_timer[w->pl_index] = 1 ;
			sel_random_roll( w ) ;
			if( w->pl_type != SEL_DC_END || Sys->member_num || !w->team_cnt ) w->team_cnt ++ ;
		} else {
			w->team_pl_type[w->team_cnt] = -1 ;
			w->team_pl_type[w->team_cnt + 1] = -1 ;
			w->team_order[w->team_cnt] = w->team_cnt ;
			w->team_order[w->team_cnt + 1] = -1 ;
		}
		if( sel_team_end( w ) ){
			w->routine_0 += 2 ;
			w->timer0 = 32 ;
			sw->cur_state[w->pl_index] = 1 ;
			w->pl_type = -1 ;
			if( Sys->home_mode != HOME_COLOR_EDIT && Sys->low_mem ) load_req_player_face_once( w, w->team_cnt - 1 ) ;
			net_col_copy( w->pl_index ) ;
			return ;
		}
		sel_cursor_next( w ) ;
		if( sw->timer ){
			w->routine_0 ++ ;
			sw->cur_state[w->pl_index] = 1 ;
			w->timer0 = 8 ;
		}
		if( Sys->home_mode != HOME_COLOR_EDIT && Sys->low_mem ) load_req_player_face_once( w, w->team_cnt - 1 ) ;
		break ;
	case 2 :
		if( -- w->timer0 <= 0 ){
			w->routine_0 -- ;
			w->timer0 = 0 ;
			sw->cur_state[w->pl_index] = 0 ;
		}
		break ;
	case 3 :
		if( -- w->timer0 <= 0 ) w->routine_0 ++ ;
		break ;
	case 4 :
		w->routine_0 = 0 ;
		w->timer0 = 0 ;
		sw->side_step[w->pl_index] ++ ;
		break ;
	}
}

/*==============================================================*/
/*	The ratios, in the order chosen										*/
/*==============================================================*/
void sel_side_2( PLAYER_WORK *w )
{
	Sint16 i ;
	Uint16 key ;

	switch( w->routine_0 ){
	case 0 :
		if( Sys->member_num ){
			for( i = 0 ; i < Sys->member_num ; i ++ ){
				if( !Sys->member_ratio ) w->team_ratio[i] = 1 ;
				else w->team_ratio[i] = Sys->member_ratio - 1 ;
			}
			w->team_ratio[i] = -1 ;
			sel_w.side_step[w->pl_index] ++ ;
			return ;
		}
		w->routine_0 ++ ;
		w->rate_y = 2 ;
		sel_w.cur_state[w->pl_index] = 0 ;
	case 1 :
		key = w->side_sw->on ;
		if( !sel_w.timer ) key = KEY_BUTTON ;
		if( w->team_cnt == 1 ) key = KEY_BUTTON ;
		if( key & ( KEY_BUTTON | KEY_START ) ){
			menu_se_decide_side( w->pl_index ) ;
			w->routine_0 ++ ;
			w->timer0 = 32 ;
			sel_w.cur_state[w->pl_index] = 1 ;
			return ;
		}
		sel_order_move( w ) ;
		return ;
	case 2 :
		if( -- w->timer0 <= 0 ) w->routine_0 ++ ;
		return ;
	case 3 :
		w->routine_0 = 0 ;
		w->timer0 = 0 ;
		for( i = 0 ; i < 3 ; i ++ ) w->team_ratio[i] = sel_ratio_tbl[w->team_cnt - 1][sel_w.ratio_sel[w->pl_index]][i] ;
		sel_w.side_step[w->pl_index] ++ ;
		break ;
	}
}

/*==============================================================*/
/*	The order of the members												*/
/*==============================================================*/
void sel_side_3( PLAYER_WORK *w )
{
	Uint16 key ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->rate_y = 4 ;
		sel_w.ratio_sel[w->pl_index] = 1 ;
		sel_w.cur_state[w->pl_index] = 0 ;
	case 1 :
		key = w->side_sw->on ;
		if( key & ( KEY_BUTTON | KEY_START ) ){
			menu_se_decide_side( w->pl_index ) ;
			w->routine_0 ++ ;
			w->timer0 = 32 ;
			sel_w.cur_state[w->pl_index] = 1 ;
			break ;
		}
		key = ( w->side_sw->on | w->side_sw->rep ) & ( KEY_LEFT | KEY_RIGHT ) ;
		if( key != 0 ){
			if( ( key & KEY_RIGHT ) && sel_w.ratio_sel[w->pl_index] < 3 ){
				menu_se_cursor_side( w->pl_index ) ;
				sel_w.ratio_sel[w->pl_index] ++ ;
			} else if( ( key & KEY_LEFT ) && sel_w.ratio_sel[w->pl_index] > 0 ){
				menu_se_cursor_side( w->pl_index ) ;
				sel_w.ratio_sel[w->pl_index] -- ;
			}
		}
		break ;
	case 2 :
		if( -- w->timer0 <= 0 ) w->routine_0 ++ ;
		break ;
	case 3 :
		w->routine_0 = 0 ;
		w->timer0 = 0 ;
		w->team_ratio[0] = sel_w.ratio_sel[w->pl_index] ;
		sel_w.side_step[w->pl_index] ++ ;
		break ;
	}
}

/*==============================================================*/
/*	The stage																*/
/*==============================================================*/
void sel_side_4( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	Uint16 key ;

	switch( w->routine_0 ){
	case 0 :
		if( sel_w.side_step[w->pl_index] != sel_w.side_step[w->pl_index ^ 1] ) break ;
		w->routine_0 ++ ;
	case 1 :
		w->routine_0 ++ ;
		w->timer0 = 16 ;
		w->rate_y = 3 ;
		stage_no = 11 ;
		if( sel_w.type == 3 ) stage_no = 10 ;
	case 2 :
		if( -- w->timer0 > 0 ) break ;
		w->routine_0 ++ ;
		sel_w.cur_state[w->pl_index] = 0 ;
	case 3 :
		if( em->routine_0 > w->routine_0 ){
			w->routine_0 ++ ;
			w->timer0 = 32 ;
			sel_w.cur_state[w->pl_index] = 1 ;
			return ;
		}
		key = w->side_sw->on ;
		if( sel_w.timer == 0 ) key = KEY_BUTTON ;
		if( key & ( KEY_BUTTON | KEY_START ) ){
			menu_se_decide_side( w->pl_index ) ;
			w->routine_0 ++ ;
			w->timer0 = 32 ;
			sel_w.cur_state[w->pl_index] = 1 ;
			if( stage_no == 11 ){
				stage_no = Rnd() % 11 ;
				if( !( ( ( ( Sys->stage_enable & 1 ) ? 0x100 : 0 ) | ( ( Sys->stage_enable & 2 ) ? 0x200 : 0 ) | 0xcff ) & ( 1 << stage_no ) ) ){
					stage_no = ( stage_no + 2 ) % 11 ;
				}
			}
			if( Sys->low_mem ) scene_file_req( SCENE_STAGE ) ;
			return ;
		}
		sel_stage_move( w ) ;
		break ;
	case 4 :
		if( -- w->timer0 <= 0 ) w->routine_0 ++ ;
		break ;
	case 5 :
		w->routine_0 = 0 ;
		w->timer0 = 0 ;
		sel_w.side_step[w->pl_index] ++ ;
		if( sel_w.type == 5 ) sel_w.timer = 3000 ;
		break ;
	}
}

/*==============================================================*/
/*	The stage, in a network game: one side chooses it					*/
/*==============================================================*/
void sel_side_5( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	Uint16 key ;

	switch( w->routine_0 ){
	case 0 :
		if( sel_w.side_step[w->pl_index] != sel_w.side_step[w->pl_index ^ 1] ) break ;
		w->routine_0 ++ ;
	case 1 :
		w->routine_0 ++ ;
		w->timer0 = 16 ;
		w->rate_y = 3 ;
		stage_no = 11 ;
		sel_w.end_side = ( net_game_cnt + 1 ) % 2 ;
		sel_w.end_flag = Rnd() % 11 ;
	case 2 :
		if( -- w->timer0 > 0 ) break ;
		w->routine_0 ++ ;
		sel_w.cur_state[w->pl_index] = 0 ;
	case 3 :
		if( em->routine_0 > w->routine_0 ){
			w->routine_0 ++ ;
			w->timer0 = 32 ;
			sel_w.cur_state[w->pl_index] = 1 ;
			return ;
		}
		if( sel_w.end_side != w->pl_index ) break ;
		sel_w.end_flag = ( sel_w.end_flag + 1 ) % 11 ;
		key = w->side_sw->on ;
		if( sel_w.timer == 0 ) key = KEY_BUTTON ;
		if( key & ( KEY_BUTTON | KEY_START ) ){
			menu_se_decide_side( w->pl_index ) ;
			w->routine_0 ++ ;
			w->timer0 = 32 ;
			sel_w.cur_state[w->pl_index] = 1 ;
			if( stage_no == 11 ){
				stage_no = sel_w.end_flag ;
				if( !( ( ( ( Sys->stage_enable & 1 ) ? 0x100 : 0 ) | ( ( Sys->stage_enable & 2 ) ? 0x200 : 0 ) | 0xcff ) & ( 1 << stage_no ) ) ){
					stage_no = ( stage_no + 2 ) % 11 ;
				}
			}
			if( Sys->low_mem ) scene_file_req( SCENE_STAGE ) ;
			return ;
		}
		sel_stage_move( w ) ;
		break ;
	case 4 :
		if( -- w->timer0 <= 0 ) w->routine_0 ++ ;
		break ;
	case 5 :
		w->routine_0 = 0 ;
		w->timer0 = 0 ;
		sel_w.side_step[w->pl_index] ++ ;
		if( sel_w.type == 5 ) sel_w.timer = 3000 ;
		sel_w.end_side = 0 ;
		sel_w.end_flag = 0 ;
		break ;
	}
}

/*==============================================================*/
/*	The handicap															*/
/*==============================================================*/
void sel_side_6( PLAYER_WORK *w )
{
	Uint16 key ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		sel_w.char_no[w->pl_index] = 8 ;
		w->rate_y = 5 ;
		if( w->pl_index == 0 ) w->rate_gy = 2 ;
		else w->rate_gy = 1 ;
		sel_w.cur_state[w->pl_index] = 0 ;
	case 1 :
		key = w->side_sw->on ;
		if( key & ( KEY_BUTTON | KEY_START ) ){
			menu_se_decide_side( w->pl_index ) ;
			Sys->handicap[w->pl_index] = sel_w.char_no[w->pl_index] ;
			w->routine_0 ++ ;
			w->timer0 = 32 ;
			sel_w.cur_state[w->pl_index] = 1 ;
			break ;
		}
		sel_handicap_move( w ) ;
		break ;
	case 2 :
		if( -- w->timer0 <= 0 ) w->routine_0 ++ ;
		break ;
	case 3 :
		w->routine_0 = 0 ;
		w->timer0 = 0 ;
		w->rate_gy = 0 ;
		sel_w.side_step[w->pl_index] ++ ;
		break ;
	}
}

/*==============================================================*/
/*	The opponent's side chooses next										*/
/*==============================================================*/
void sel_side_7( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	sel_w.side_step[w->pl_index] ++ ;
	training_work.pad_swap ^= 1 ;
	sel_w.side_flag |= em->side_bit ;
	if( sel_w.side_step[em->pl_index] == 0 ) sel_w.side_step[em->pl_index] ++ ;
}

/*==============================================================*/
/*	The end: the select goes on once both sides are done				*/
/*==============================================================*/
void sel_side_8( PLAYER_WORK *w )
{
	switch( w->routine_3 ){
	case 0 :
		w->routine_3 ++ ;
		w->timer0 = 32 ;
		return ;
	case 1 :
		w->timer0 -- ;
		if( w->timer0 <= 1 ) Sys->entry_stop = 1 ;
		if( w->timer0 > 0 ) return ;
		w->timer0 = 0 ;
	}
	if( sel_w.side_flag != 3 ) sel_w.routine_no[0] ++ ;
	else if( sel_w.side_step[w->pl_index] == sel_w.side_step[w->pl_index ^ 1] && sel_w.routine_no[0] == 2 ) sel_w.routine_no[0] ++ ;
	w->routine_3 = 0 ;
	if( Sys->home_mode == HOME_NETWORK ) net_flag_set( 1 ) ;
}

/* the team is full: 1 */
static int sel_team_end( PLAYER_WORK *w )
{
	SEL_WORK *sw = &sel_w ;
	int ret = 0 ;

	if( sw->ratio_side == 0 ){
		if( w->team_cnt >= 3 ) ret = 1 ;
		else if( w->team_cnt > 1 && sw->char_no[w->pl_index] == SEL_DC_END ) ret = 1 ;
		else if( w->team_cnt && w->pl_type == SEL_DC_END ) ret = 1 ;
	} else if( w->team_cnt == sel_w.ratio_side ) {
		ret = 1 ;
	}
	return ret ;
}

/* the character in the cursor's cell, moved by dy and dx, may be chosen */
#define SEL_CAN( dy, dx )	SEL_BIT( mask, sel_grid[sel_w.cur[side][1] + ( dy )][sel_w.cur[side][0] + ( dx )] )

/* the cursor moved by the stick, through the cells of the characters that may be chosen */
static void sel_char_move( PLAYER_WORK *w )
{
	Uint32 mask[2] ;
	Uint16 key ;
	Sint8 side ;
	Sint16 dx, dy ;
	Sint16 x, y ;
	Sint8 no, old, pl ;

	key = w->side_sw->now & KEY_LEVER ;
	if( !key ) return ;
	side = w->pl_index ;
	dy = dx = 0 ;
	mask[0] = 0xffffffff ;
	mask[1] = 0x0000ffff ;
	mask[1] |= 0x00010000 ;
	if( sel_w.type != 4 ){
		mask[1] |= 0x00020000 ;
		mask[1] |= 0x00040000 ;
	}
	if( ( key & ( KEY_UP | KEY_LEFT ) ) == ( KEY_UP | KEY_LEFT ) ){
		dy -= 4 ;
	} else if( ( key & ( KEY_DOWN | KEY_LEFT ) ) == ( KEY_DOWN | KEY_LEFT ) ){
		dx = -4 ;
	} else if( ( key & ( KEY_UP | KEY_RIGHT ) ) == ( KEY_UP | KEY_RIGHT ) ){
		dx = 4 ;
	} else if( ( key & ( KEY_DOWN | KEY_RIGHT ) ) == ( KEY_DOWN | KEY_RIGHT ) ){
		dy = 4 ;
	} else if( ( key & KEY_UP ) == KEY_UP ){
		dy -= 4 ;
		dx = 4 ;
	} else if( ( key & KEY_DOWN ) == KEY_DOWN ){
		dy = 4 ;
		dx = -4 ;
	} else if( ( key & KEY_LEFT ) == KEY_LEFT ){
		dy -= 4 ;
		dx = -4 ;
	} else {
		dy = 4 ;
		dx = 4 ;
	}
	sel_cur_pos[side][1] += dy ;
	sel_cur_pos[side][0] += dx ;
	if( sel_cur_pos[side][1] < 0 && sel_cur_pos[side][0] < 0 ){
		if( SEL_CAN( -1, -1 ) ){
			sel_w.cur[side][1] -- ;
			sel_w.cur[side][0] -- ;
			sel_cur_pos[side][1] = 44 ;
			sel_cur_pos[side][0] = 44 ;
		} else if( SEL_CAN( -1, 0 ) ){
			sel_w.cur[side][1] -- ;
			sel_cur_pos[side][1] = 44 ;
			sel_cur_pos[side][0] = 0 ;
		} else if( SEL_CAN( 0, -1 ) ){
			sel_w.cur[side][0] -- ;
			sel_cur_pos[side][1] = 0 ;
			sel_cur_pos[side][0] = 44 ;
		} else {
			sel_cur_pos[side][1] = 0 ;
			sel_cur_pos[side][0] = 0 ;
		}
	} else if( sel_cur_pos[side][1] >= 48 && sel_cur_pos[side][0] >= 48 ){
		if( SEL_CAN( 1, 1 ) ){
			sel_w.cur[side][1] ++ ;
			sel_w.cur[side][0] ++ ;
			sel_cur_pos[side][1] = 0 ;
			sel_cur_pos[side][0] = 0 ;
		} else if( SEL_CAN( 1, 0 ) ){
			sel_w.cur[side][1] ++ ;
			sel_cur_pos[side][1] = 0 ;
			sel_cur_pos[side][0] = 44 ;
		} else if( SEL_CAN( 0, 1 ) ){
			sel_w.cur[side][0] ++ ;
			sel_cur_pos[side][1] = 44 ;
			sel_cur_pos[side][0] = 0 ;
		} else {
			sel_cur_pos[side][1] = 44 ;
			sel_cur_pos[side][0] = 44 ;
		}
	} else if( sel_cur_pos[side][1] >= 48 && sel_cur_pos[side][0] < 0 ){
		if( SEL_CAN( 1, -1 ) ){
			sel_w.cur[side][1] ++ ;
			sel_w.cur[side][0] -- ;
			sel_cur_pos[side][1] = 0 ;
			sel_cur_pos[side][0] = 44 ;
		} else if( SEL_CAN( 1, 0 ) ){
			sel_w.cur[side][1] ++ ;
			sel_cur_pos[side][1] = 0 ;
			sel_cur_pos[side][0] = 0 ;
		} else if( SEL_CAN( 0, -1 ) ){
			sel_w.cur[side][0] -- ;
			sel_cur_pos[side][1] = 44 ;
			sel_cur_pos[side][0] = 44 ;
		} else {
			sel_cur_pos[side][1] = 44 ;
			sel_cur_pos[side][0] = 0 ;
		}
	} else if( sel_cur_pos[side][1] < 0 && sel_cur_pos[side][0] >= 48 ){
		if( SEL_CAN( -1, 1 ) ){
			sel_w.cur[side][1] -- ;
			sel_w.cur[side][0] ++ ;
			sel_cur_pos[side][1] = 44 ;
			sel_cur_pos[side][0] = 0 ;
		} else if( SEL_CAN( -1, 0 ) ){
			sel_w.cur[side][1] -- ;
			sel_cur_pos[side][1] = 44 ;
			sel_cur_pos[side][1] = 44 ;
		} else if( SEL_CAN( 0, 1 ) ){
			sel_w.cur[side][0] ++ ;
			sel_cur_pos[side][1] = 0 ;
			sel_cur_pos[side][0] = 0 ;
		} else {
			sel_cur_pos[side][1] = 0 ;
			sel_cur_pos[side][0] = 44 ;
		}
	} else if( sel_cur_pos[side][1] < 0 ){
		sel_cur_pos[side][1] = 0 ;
		if( SEL_CAN( -1, 0 ) ){
			sel_w.cur[side][1] -- ;
			sel_cur_pos[side][1] = 44 ;
		} else if( ( key & ( KEY_UP | KEY_LEFT ) ) == ( KEY_UP | KEY_LEFT ) ){
			sel_cur_pos[side][0] += 4 ;
			if( sel_cur_pos[side][0] >= 48 ){
				sel_cur_pos[side][0] = 44 ;
				if( SEL_CAN( -1, 1 ) ){
					sel_w.cur[side][1] -- ;
					sel_w.cur[side][0] ++ ;
					sel_cur_pos[side][1] = 44 ;
					sel_cur_pos[side][0] = 0 ;
				} else if( SEL_CAN( 0, 1 ) ){
					sel_w.cur[side][0] ++ ;
					sel_cur_pos[side][0] = 0 ;
				}
			}
		}
	} else if( sel_cur_pos[side][0] < 0 ){
		sel_cur_pos[side][0] = 0 ;
		if( SEL_CAN( 0, -1 ) ){
			sel_w.cur[side][0] -- ;
			sel_cur_pos[side][0] = 44 ;
		} else if( ( key & ( KEY_DOWN | KEY_LEFT ) ) == ( KEY_DOWN | KEY_LEFT ) ){
			sel_cur_pos[side][1] += 4 ;
			if( sel_cur_pos[side][1] >= 48 ){
				sel_cur_pos[side][1] = 44 ;
				if( SEL_CAN( 1, -1 ) ){
					sel_w.cur[side][1] ++ ;
					sel_w.cur[side][0] -- ;
					sel_cur_pos[side][1] = 0 ;
					sel_cur_pos[side][0] = 44 ;
				} else if( SEL_CAN( 1, 0 ) ){
					sel_w.cur[side][1] ++ ;
					sel_cur_pos[side][1] = 0 ;
				}
			}
		}
	} else if( sel_cur_pos[side][1] >= 48 ){
		sel_cur_pos[side][1] = 44 ;
		if( SEL_CAN( 1, 0 ) ){
			sel_w.cur[side][1] ++ ;
			sel_cur_pos[side][1] = 0 ;
		} else if( ( key & ( KEY_DOWN | KEY_RIGHT ) ) == ( KEY_DOWN | KEY_RIGHT ) ){
			sel_cur_pos[side][0] -= 4 ;
			if( sel_cur_pos[side][0] < 0 ){
				sel_cur_pos[side][0] = 0 ;
				if( SEL_CAN( 1, -1 ) ){
					sel_w.cur[side][1] ++ ;
					sel_w.cur[side][0] -- ;
					sel_cur_pos[side][1] = 0 ;
					sel_cur_pos[side][0] = 44 ;
				} else if( SEL_CAN( 0, -1 ) ){
					sel_w.cur[side][0] -- ;
					sel_cur_pos[side][0] = 44 ;
				}
			}
		}
	} else if( sel_cur_pos[side][0] >= 48 ){
		sel_cur_pos[side][0] = 44 ;
		if( SEL_CAN( 0, 1 ) ){
			sel_w.cur[side][0] ++ ;
			sel_cur_pos[side][0] = 0 ;
		} else if( ( key & ( KEY_UP | KEY_RIGHT ) ) == ( KEY_UP | KEY_RIGHT ) ){
			sel_cur_pos[side][1] -= 4 ;
			if( sel_cur_pos[side][1] < 0 ){
				sel_cur_pos[side][1] = 0 ;
				if( SEL_CAN( -1, 1 ) ){
					sel_w.cur[side][1] -- ;
					sel_w.cur[side][0] ++ ;
					sel_cur_pos[side][1] = 44 ;
					sel_cur_pos[side][0] = 0 ;
				} else if( SEL_CAN( -1, 0 ) ){
					sel_w.cur[side][1] -- ;
					sel_cur_pos[side][1] = 44 ;
				}
			}
		}
	}
	y = sel_w.cur[side][1] ;
	x = sel_w.cur[side][0] ;
	no = sel_grid[y][x] ;
	old = sel_w.char_no[side] ;
	pl = w->pl_type ;
	sel_w.char_no[side] = no ;
	sel_mask_set( w, mask ) ;
	if( !SEL_BIT( mask, no ) && ( old == SEL_DC_RANDOM_C || old == SEL_DC_RANDOM_S ) ){
		w->rate_gx = old ;
		return ;
	}
	if( SEL_BIT( mask, no ) && ( no < PL_MAX || no == SEL_DC_END ) ){
		w->pl_type = no ;
		w->rate_gx = 0 ;
	}
	if( w->pl_type != pl ) sel_move_se( w->pl_index, w->pl_index ) ;
}

/* the characters a side may choose now, a bit each */
static void sel_mask_set( PLAYER_WORK *w, Uint32 *mask )
{
	int i ;

	mask[0] = Sys->char_enable[0] ;
	mask[1] = Sys->char_enable[1] ;
	if( Sys->member_num || !w->team_cnt ) mask[1] &= ~0x00010000 ;
	else mask[1] |= 0x00010000 ;
	if( sel_w.type != 4 ){
		mask[1] |= 0x00020000 ;
		mask[1] |= 0x00040000 ;
	}
	if( !Sys->same_char && w->team_cnt ){
		for( i = 0 ; i < w->team_cnt ; i ++ ) mask[w->team_pl_type[i] / 32] &= ~( 1 << ( w->team_pl_type[i] % 32 ) ) ;
	}
}

/* on a random cell, a character at random shown in turn */
static void sel_random_roll( PLAYER_WORK *w )
{
	Sint16 old, no ;
	Sint8 same ;

	if( sel_w.char_no[w->pl_index] == SEL_DC_RANDOM_C || sel_w.char_no[w->pl_index] == SEL_DC_RANDOM_S || w->rate_gx ){
		if( -- sel_w.side_timer[w->pl_index] > 0 ) return ;
		sel_w.side_timer[w->pl_index] = 4 ;
		old = sel_w.random_char[w->pl_index] ;
		same = Sys->same_char ;
		if( Sys->game_timer % 3 ) same = 0 ;
		no = Rnd() % PL_MAX ;
		sel_w.random_char[w->pl_index] = sel_random_char( w, no, old, same ) ;
		w->pl_type = sel_w.random_char[w->pl_index] ;
		sel_move_se( w->pl_index, w->pl_index ) ;
	}
}

/* the first character from no on that may be chosen and is not old */
static Sint8 sel_random_char( PLAYER_WORK *w, Sint8 no, Sint8 old, Sint8 same )
{
	Uint32 mask[2] ;
	Sint8 i, q, r ;

	mask[0] = Sys->char_enable[0] ;
	mask[1] = Sys->char_enable[1] ;
	if( !same && w->team_cnt ){
		for( i = 0 ; i < w->team_cnt ; i ++ ){
			q = w->team_pl_type[i] / 32 ;
			r = w->team_pl_type[i] % 32 ;
			mask[q] &= ~( 1 << r ) ;
		}
	}
	for( i = 0 ; i < 48 ; i ++ ){
		q = no / 32 ;
		r = no % 32 ;
		if( ( mask[q] & ( 1 << r ) ) && old != no ) break ;
		no = ( no + 1 ) % 48 ;
	}
	return no ;
}

/* the colour, by the button the character was chosen with */
static void sel_color_set( PLAYER_WORK *w, Uint16 key )
{
	Sint8 q, r ;
	Uint32 bit ;

	key &= 0x8770 ;
	if( !key ) return ;
	if( sel_w.char_no[w->pl_index] == SEL_DC_END && !Sys->member_num && w->team_cnt ){
		w->pl_type = w->team_pl_type[w->team_cnt] = -1 ;
		return ;
	}
	switch( key ){
	case 0x0100 :
		w->team_color[w->team_cnt] = sel_color_free( w, 0 ) ;
		break ;
	case 0x0200 :
		w->team_color[w->team_cnt] = sel_color_free( w, 1 ) ;
		break ;
	case 0x0400 :
		w->team_color[w->team_cnt] = sel_color_free( w, 2 ) ;
		break ;
	case 0x0010 :
		w->team_color[w->team_cnt] = sel_color_free( w, 3 ) ;
		break ;
	case 0x0020 :
		w->team_color[w->team_cnt] = sel_color_free( w, 4 ) ;
		break ;
	case 0x0040 :
		w->team_color[w->team_cnt] = sel_color_free( w, 5 ) ;
		break ;
	case 0x0700 :
		w->team_color[w->team_cnt] = sel_color_free( w, 6 ) ;
		break ;
	case 0x0070 :
		w->team_color[w->team_cnt] = sel_color_free( w, 7 ) ;
		break ;
	case 0x8000 :
		if( Sys->ex_col_flag ){
			q = w->pl_type / 32 ;
			r = w->pl_type % 32 ;
			if( Sys->home_mode != HOME_NETWORK ) bit = Sys->ex_col_enable[q] ;
			else if( net_my_side == w->pl_index ) bit = col_open_bit[q] ;
			else bit = net_data_p->col_open[q] ;
			if( bit & ( 1 << r ) ) w->team_color[w->team_cnt] = sel_color_free( w, 8 ) ;
			else w->team_color[w->team_cnt] = sel_color_free( w, 0 ) ;
		} else {
			w->team_color[w->team_cnt] = sel_color_free( w, 0 ) ;
		}
		break ;
	default :
		w->team_color[w->team_cnt] = sel_color_free( w, 0 ) ;
		break ;
	}
	net_col_set( w->pl_index, w->team_cnt, w->team_color[w->team_cnt] ) ;
}

/* col, or the first colour no other member of the character has */
static Sint8 sel_color_free( PLAYER_WORK *w, Sint8 col )
{
	PLAYER_WORK *em = w->em_w ;
	Sint8 no = w->team_pl_type[w->team_cnt] ;
	Sint16 used = 0 ;
	int i ;

	if( Sys->same_char && w->team_cnt ){
		for( i = 0 ; i < w->team_cnt ; i ++ ){
			if( w->team_pl_type[i] == no ) used |= 1 << w->team_color[i] ;
		}
	}
	if( em->team_cnt && ( sel_w.side_flag | Sys->play_side ) == 3 ){
		for( i = 0 ; i < em->team_cnt ; i ++ ){
			if( em->team_pl_type[i] == no ){
				if( sel_w.type != 5 ) used |= 1 << em->team_color[i] ;
				else if( em->team_color[i] != 8 ) used |= 1 << em->team_color[i] ;
			}
		}
	}
	if( !( used & ( 1 << col ) ) ) return col ;
	for( i = 0 ; i < 8 ; i ++ ){
		if( !( used & ( 1 << i ) ) ) return i ;
	}
	return 0 ;
}

/* once a character is chosen, the cursor moved off it to the nearest that may still be chosen */
static void sel_cursor_next( PLAYER_WORK *w )
{
	Uint32 mask[2], half[2] ;
	Sint8 y, x, i, flag, no ;

	if( sel_w.char_no[w->pl_index] == SEL_DC_END && !sel_w.ratio_side ){
		if( sel_cursor_find( w->pl_index, SEL_DC_END ) ){
			w->pl_type = SEL_DC_END ;
			w->rate_gx = 0 ;
			return ;
		}
	}
	if( sel_w.char_no[w->pl_index] == SEL_DC_RANDOM_C || sel_w.char_no[w->pl_index] == SEL_DC_RANDOM_S ) return ;
	if( w->rate_gx ) return ;
	if( Sys->same_char ) return ;
	sel_mask_set( w, mask ) ;
	y = sel_w.cur[w->pl_index][1] ;
	x = sel_w.cur[w->pl_index][0] ;
	flag = 0 ;
	if( y < 12 - x ){
		if( SEL_BIT( mask, sel_grid[y + 1][x + 1] ) ){
			sel_w.cur[w->pl_index][1] ++ ;
			sel_w.cur[w->pl_index][0] ++ ;
			flag = 1 ;
		}
	} else {
		if( SEL_BIT( mask, sel_grid[y - 1][x - 1] ) ){
			sel_w.cur[w->pl_index][1] -- ;
			sel_w.cur[w->pl_index][0] -- ;
			flag = 1 ;
		}
	}
	if( flag ) goto end ;
	if( SEL_BIT( mask, sel_grid[y + 1][x + 1] ) ){
		sel_w.cur[w->pl_index][1] ++ ;
		sel_w.cur[w->pl_index][0] ++ ;
	} else if( SEL_BIT( mask, sel_grid[y - 1][x - 1] ) ){
		sel_w.cur[w->pl_index][1] -- ;
		sel_w.cur[w->pl_index][0] -- ;
	} else if( SEL_BIT( mask, sel_grid[y + 1][x - 1] ) ){
		sel_w.cur[w->pl_index][1] ++ ;
		sel_w.cur[w->pl_index][0] -- ;
	} else if( SEL_BIT( mask, sel_grid[y - 1][x + 1] ) ){
		sel_w.cur[w->pl_index][1] -- ;
		sel_w.cur[w->pl_index][0] ++ ;
	} else if( SEL_BIT( mask, sel_grid[y][x + 1] ) ){
		sel_w.cur[w->pl_index][0] ++ ;
	} else if( SEL_BIT( mask, sel_grid[y][x - 1] ) ){
		sel_w.cur[w->pl_index][0] -- ;
	} else if( SEL_BIT( mask, sel_grid[y + 1][x] ) ){
		sel_w.cur[w->pl_index][1] ++ ;
	} else if( SEL_BIT( mask, sel_grid[y - 1][x] ) ){
		sel_w.cur[w->pl_index][1] -- ;
	} else {
		flag = 0 ;
		switch( flag ){	/* each search in turn, till one finds a cell */
		case 0 :
			for( i = 1 ; i + y < 12 ; i ++ ){
				if( SEL_BIT( mask, sel_grid[y + i][x + i] ) ){
					sel_w.cur[w->pl_index][1] = y + i ;
					sel_w.cur[w->pl_index][0] = x + i ;
					flag = 1 ;
					break ;
				}
			}
			if( flag ) break ;
		case 1 :
			for( i = -1 ; y + i > 0 ; i -- ){
				if( SEL_BIT( mask, sel_grid[y + i][x + i] ) ){
					sel_w.cur[w->pl_index][1] = y + i ;
					sel_w.cur[w->pl_index][0] = x + i ;
					flag = 1 ;
					break ;
				}
			}
			if( flag ) break ;
		case 2 :
			for( i = 1 ; y + i < 12 ; i ++ ){
				if( SEL_BIT( mask, sel_grid[y + i][x - i] ) ){
					sel_w.cur[w->pl_index][1] = y + i ;
					sel_w.cur[w->pl_index][1] = x - i ;
					flag = 1 ;
					break ;
				}
			}
			if( flag ) break ;
		case 3 :
			for( i = -1 ; y + i > 0 ; i -- ){
				if( SEL_BIT( mask, sel_grid[y + i][x - i] ) ){
					sel_w.cur[w->pl_index][1] = y + i ;
					sel_w.cur[w->pl_index][1] = x - i ;
					flag = 1 ;
					break ;
				}
			}
			if( flag ) break ;
		case 4 :
			if( w->pl_index == 0 ){
				half[0] = mask[0] & 0x0000ffff ;
				half[1] = mask[1] & 0x0000b03b ;
			} else {
				half[0] = mask[0] & 0xffff0000 ;
				half[1] = mask[1] & 0x00004fc4 ;
			}
			for( i = 0 ; i < 48 ; i ++ ){
				if( SEL_BIT( half, i ) ){
					if( sel_cursor_find( w->pl_index, i ) ){
						flag = 1 ;
						break ;
					}
				}
			}
			if( flag ) break ;
		case 5 :
			if( w->pl_index == 1 ){
				half[0] = mask[0] & 0x0000ffff ;
				half[1] = mask[1] & 0x0000b03b ;
			} else {
				half[0] = mask[0] & 0xffff0000 ;
				half[1] = mask[1] & 0x00004fc4 ;
			}
			i = 0 ;
			do {
				if( SEL_BIT( half, i ) ){
					if( sel_cursor_find( w->pl_index, i ) ) break ;
				}
			} while( ++ i < 48 ) ;
		}
	}
end :
	y = sel_w.cur[w->pl_index][1] ;
	x = sel_w.cur[w->pl_index][0] ;
	no = sel_grid[y][x] ;
	sel_w.char_no[w->pl_index] = no ;
	if( no < PL_MAX || no == SEL_DC_END ) w->pl_type = no ;
}

/* the groove's cursor moved by the stick, or turned round by itself */
static void sel_groove_move( register PLAYER_WORK *w )
{
	Sint8 n ;
	Uint16 on, ex, key ;
	Sint8 old ;
	Sint8 list[6] ;

	on = w->side_sw->on ;
	key = ( on | w->side_sw->rep ) & ( KEY_UP | KEY_DOWN ) ;
	ex = on & KEY_START ;
	old = w->groove ;
	n = 0 ;
	sel_groove_list( list, &n, w->pl_index ) ;
	if( ex ) sel_w.random_char[w->pl_index] ^= 1 ;
	if( sel_w.random_char[w->pl_index] ){
		if( -- sel_w.side_timer[w->pl_index] <= 0 ){
			sel_w.side_timer[w->pl_index] = 4 ;
			sel_w.groove_cur[w->pl_index] = ( sel_w.groove_cur[w->pl_index] + n - 1 ) % n ;
		}
	} else if( key & KEY_UP ){
		sel_w.groove_cur[w->pl_index] = ( sel_w.groove_cur[w->pl_index] + n - 1 ) % n ;
	} else if( key & KEY_DOWN ){
		sel_w.groove_cur[w->pl_index] = ( sel_w.groove_cur[w->pl_index] + 1 ) % n ;
	}
	w->groove = list[sel_w.groove_cur[w->pl_index]] ;
	if( old != w->groove ) menu_se_cursor_side( w->pl_index ) ;
}

/* the grooves a side may choose, in order */
static void sel_groove_list( Sint8 *list, Sint8 *n, Sint8 side )
{
	Sint8 i, cnt ;

	cnt = 0 ;
	if( !Sys->groove_enable ){
		for( i = 0 ; i < 6 ; i ++ ){
			list[i] = i ;
			cnt ++ ;
		}
	} else {
		for( i = 0 ; i < 6 ; i ++ ){
			if( Sys->groove_enable & ( 1 << i ) ){
				list[cnt] = i ;
				cnt ++ ;
			}
		}
	}
	if( Sys->home_mode != HOME_NETWORK ){
		if( Sys->edit_groove_flag ){
			for( i = 0 ; i < 2 ; i ++ ){
				list[cnt] = i + 6 ;
				cnt ++ ;
			}
		}
	} else if( Sys->edit_groove_flag ){
		if( net_my_side == pl_work[side].pl_index ){
			if( option_w.edit_groove_flag ){
				for( i = 0 ; i < 2 ; i ++ ){
					if( groove_net_ck( &edit_groove[i] ) ){
						list[cnt] = i + 6 ;
						cnt ++ ;
					}
				}
			}
		} else if( net_data_p->edit_groove[0].point_free == 2 ){
			for( i = 0 ; i < 2 ; i ++ ){
				if( groove_net_ck( &net_data_p->edit_groove[i] ) ){
					list[cnt] = i + 6 ;
					cnt ++ ;
				}
			}
		}
	}
	*n = cnt ;
}

/* the groove set when only one may be chosen: 1 then */
static int sel_groove_one( PLAYER_WORK *w )
{
	int i, n ;
	Sint8 no ;

	if( !Sys->groove_enable ){
		w->groove = 0 ;
		return 0 ;
	}
	n = 0 ;
	for( i = 7 ; i >= 0 ; i -- ){
		if( Sys->groove_enable & ( 1 << i ) ){
			n ++ ;
			no = i ;
		}
	}
	w->groove = no ;
	if( n == 1 ) return 1 ;
	return 0 ;
}
