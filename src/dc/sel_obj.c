/* The home game's character select: the pieces of its screen drawn for each side, the stage's
   picture and the title's last piece. */
#include "dc.h"
#include "scr.h"
#include "player.h"


void esel_work_mov02_01( PLAYER_WORK *w ) ;
void esel_work_mov03( PLAYER_WORK *w ) ;
void esel_work_mov04( PLAYER_WORK *w ) ;
void esel_work_mov05( PLAYER_WORK *w ) ;
static void sel_stage_uv( PLAYER_WORK *w ) ;

/* the title's model, by the system's unk_12b, in the arcade's modes */
void esel_work_mov02_01( PLAYER_WORK *w )
{
	Sint8 tbl[4] = { 0, 1, -1, 2 } ;
	Sint8 type, no ;

	if( w->routine_0 == 0 ){
		w->routine_0 ++ ;
		type = sel_w.type ;
		if( type == 1 || type == 0 || type == 5 ){
			no = tbl[Sys->member_num] ;
			if( no >= 0 ){
				w->obj_no = w->rate_x + tbl[Sys->member_num] ;
				w->obj = scene_head->obj[w->rate_x + tbl[Sys->member_num]] ;
				w->disp_flag = 1 ;
			}else w->disp_flag = 0 ;
		}else w->disp_flag = 0 ;
	}
}

/* a side's piece by its character (sub_no: the side, and its kind) */
void esel_work_mov03( PLAYER_WORK *w )
{
	Sint8 side, n, no ;

	side = w->sub_no % 2 ;
	n = w->sub_no / 2 ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		no = sel_w.char_no[side] ;
		w->pos = sel_cell_pos[no] ;
		if( w->sub_no == 1 ) w->pos.z = -89.99f ;
		else if( n == 1 ) w->pos.z = -89.97f ;
		else if( n == 2 ) w->pos.z = ( side == 0 ) ? -89.75f : -89.78f ;
		if( n == 1 ) sel_flash_set( w, side + 6 ) ;
		else sel_flash_set( w, 0 ) ;
		w->disp_flag = 0 ;
		break ;
	case 1:
		if( n == 1 ) sel_flash( w, side + 6 ) ;
		else sel_flash( w, 0 ) ;
		if( pl_work[side].rate_y != 1 ){
			w->disp_flag = 0 ;
			return ;
		}
		if( pl_work[side].routine_0 > 2 ){
			w->routine_0 ++ ;
			w->disp_flag = 0 ;
			return ;
		}
		if( sel_w.char_no[side] == SEL_DC_RANDOM_C || sel_w.char_no[side] == SEL_DC_RANDOM_S ) no = sel_w.char_no[side] ;
		else if( pl_work[side].rate_gx ) no = pl_work[side].rate_gx ;
		else if( sel_w.char_no[side] == SEL_DC_END && !Sys->member_num && pl_work[side].team_cnt ) no = sel_w.char_no[side] ;
		else if( pl_work[side].pl_type == -1 ) no = pl_work[side].team_pl_type[pl_work[side].team_cnt - 1] ;
		else no = pl_work[side].pl_type ;
		w->pos.x = sel_cell_pos[no].x ;
		w->pos.y = sel_cell_pos[no].y ;
		w->disp_flag = 1 ;
		break ;
	}
}

/* a side's piece by its fighter's groove, flashing once the side is done */
void esel_work_mov04( PLAYER_WORK *w )
{
	register Sint8 no ;

	if( !( sel_w.side_flag & ( 1 << w->sub_no ) ) || pl_work[w->sub_no].rate_y ){
		w->disp_flag = 0 ;
	} else {
		no = pl_work[w->sub_no].groove ;
		switch( w->routine_0 ){
		case 0:
			w->routine_0 ++ ;
			w->dir = no ;
			sel_fade_set( w, no + 9, 0, 32 ) ;
			w->obj_no = w->rate_x + no ;
			w->obj = scene_head->obj[w->rate_x + no] ;
			w->disp_flag = 1 ;
			break ;
		case 1:
			if( sel_w.cur_state[w->sub_no] ){
				w->routine_0 ++ ;
				w->timer0 = 0 ;
				w->col = ( sel_col_tbl + 9 )[no] ;
				return ;
			}
			if( w->dir != no ){
				w->dir = no ;
				sel_fade_set( w, no + 9, 0, 32 ) ;
				w->obj_no = w->rate_x + no ;
				w->obj = scene_head->obj[w->rate_x + no] ;
			} else {
				sel_fade( w ) ;
			}
			break ;
		case 2:
			w->timer0 ++ ;
			if( ( w->timer0 / 2 ) % 2 ) w->col = sel_col_tbl[0] ;
			else w->col = ( sel_col_tbl + 9 )[no] ;
			break ;
		}
	}
}

/* the stage's picture and its frame, in the select's stage step */
void esel_work_mov05( PLAYER_WORK *w )
{
	if( pl_work[0].rate_y != 3 && pl_work[1].rate_y != 3 ){
		w->obj_flag &= ~OBJ_UV_SCROLL ;
		w->disp_flag = 0 ;
		return ;
	}
	w->disp_flag = 1 ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->obj_flag |= OBJ_SCALE | OBJ_UV_SCROLL ;
		w->scale = sel_obj_scale[1] ;
		w->timer1 = 16 ;
		w->rot.y = 0.0625f ;
		if( w->sub_no == 1 ){
			sel_stage_uv( w ) ;
			break ;
		}
		w->obj_flag |= OBJ_FADE ;
		sel_fade_set( w, 0, 3, 32 ) ;
		break ;
	case 1:
		if( -- w->timer1 <= 0 ){
			w->routine_0 ++ ;
			w->obj_flag &= ~OBJ_SCALE ;
			return ;
		}
		if( w->sub_no == 0 ) sel_fade( w ) ;
		w->scale.y += w->rot.y ;
		break ;
	case 2:
		if( w->sub_no == 1 ) sel_stage_uv( w ) ;
		else sel_fade( w ) ;
		if( sel_w.cur_state[0] | sel_w.cur_state[1] ){
			w->routine_0 ++ ;
			w->col = sel_col_tbl[0] ;
			w->timer1 = 32 ;
		}
		break ;
	case 3:
		if( -- w->timer1 <= 0 ){
			w->routine_0 ++ ;
			return ;
		}
		if( w->sub_no == 0 ){
			w->col = sel_col_tbl[0] ;
			if( ( w->timer1 / 2 ) % 2 ) w->col = sel_col_tbl[3] ;
		}
		break ;
	}
}

/* the stage's picture: its texture scrolled to the stage's cell, two across and six down */
static void sel_stage_uv( PLAYER_WORK *w )
{
	Sint8 x, y ;

	w->obj_flag |= OBJ_UV_SCROLL ;
	x = stage_no % 2 ;
	y = stage_no / 2 ;
	w->scroll_u = x * 126.0f / 256.0f ;
	w->scroll_v = y * 42.0f / 256.0f ;
}
