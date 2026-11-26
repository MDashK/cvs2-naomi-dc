/* The home game's character select: the names of each side's members, the steps' frames, and the
   first of the order's pieces. */
#include "dc.h"
#include "scr.h"
#include "player.h"


void esel_work_mov07( PLAYER_WORK *w ) ;
void esel_work_mov08( PLAYER_WORK *w ) ;
void esel_work_mov09( PLAYER_WORK *w ) ;
void esel_work_mov09_00( PLAYER_WORK *w ) ;
extern void esel_work_mov09_01( PLAYER_WORK *w ) ;
extern void esel_work_mov09_02( PLAYER_WORK *w ) ;

/* the name of a member of a side's team (sub_no: the side by three, and the member) */
void esel_work_mov07( PLAYER_WORK *w )
{
	Sint8 side, no, pl_no ;

	side = w->sub_no / 3 ;
	no = w->sub_no % 3 ;
	if( w->routine_0 == 0 ){
		w->routine_0 ++ ;
		sel_fade_set( w, 0, 4, 32 ) ;
	}
	sel_fade( w ) ;
	w->obj_flag &= ~OBJ_FADE ;
	w->obj_flag &= ~OBJ_UV_SCROLL ;
	if( pl_work[side].rate_y != 1 && pl_work[side].rate_y != 6 ){
		w->disp_flag = 0 ;
		return ;
	}
	if( no <= pl_work[side].team_cnt ){
		w->disp_flag = 1 ;
		if( no == pl_work[side].team_cnt ){
			w->obj_flag |= OBJ_FADE ;
			pl_no = pl_work[side].pl_type ;
			if( sel_w.cur_state[side] ) w->disp_flag = 0 ;
			else if( sel_w.char_no[side] == SEL_DC_RANDOM_C || sel_w.char_no[side] == SEL_DC_RANDOM_S ) pl_no = sel_w.random_char[side] ;
			else if( pl_work[side].rate_gx ) pl_no = sel_w.random_char[side] ;
			else if( sel_w.char_no[side] == SEL_DC_END && !Sys->member_num && pl_work[side].team_cnt ) w->disp_flag = 0 ;
			else if( pl_no == SEL_DC_END || pl_no == -1 ) w->disp_flag = 0 ;
		} else {
			pl_no = pl_work[side].team_pl_type[no] ;
		}
		if( pl_no < PL_MAX ){
			Sint8 x, y ;

			w->obj_flag |= OBJ_UV_SCROLL ;
			x = sel_name_tbl[pl_no] / 16 ;
			y = sel_name_tbl[pl_no] % 16 ;
			w->scroll_u = x * 85.0f / 256.0f ;
			w->scroll_v = y * 16.0f / 256.0f ;
		}
	} else {
		w->disp_flag = 0 ;
	}
}

/* a step's frame of a side (sub_no: the side by sixteen, and the step), shown in that step; the
   stage's, step 3, for either side */
void esel_work_mov08( PLAYER_WORK *w )
{
	Sint8 side, step ;

	side = w->sub_no / 16 ;
	step = w->sub_no % 16 ;
	if( step == 3 ){
		w->disp_flag = 0 ;
		if( pl_work[0].rate_y == step || pl_work[1].rate_y == step ) w->disp_flag = 1 ;
	} else {
		if( step == pl_work[side].rate_y ) w->disp_flag = 1 ;
		else w->disp_flag = 0 ;
		if( !( sel_w.side_flag & ( 1 << side ) ) ) w->disp_flag = 0 ;
	}
	if( w->routine_0 == 0 ){
		w->routine_0 ++ ;
		sel_fade_set( w, 0, 4, 32 ) ;
	}
	sel_fade( w ) ;
	if( sel_w.cur_state[side] ) w->obj_flag &= ~OBJ_FADE ;
	else w->obj_flag |= OBJ_FADE ;
}

/* the order's pieces (sub_no: the piece by sixteen, and the side), shown in the order's step */
void esel_work_mov09( PLAYER_WORK *w )
{
	static void ( *sel_obj_9_jmp[] )( PLAYER_WORK *w ) = {
		esel_work_mov09_00, esel_work_mov09_01, esel_work_mov09_02,
	} ;
	Sint8 no, side ;

	no = w->sub_no / 16 ;
	side = w->sub_no % 16 ;
	if( pl_work[side].rate_y == 2 ) w->disp_flag = 1 ;
	else w->disp_flag = 0 ;
	sel_obj_9_jmp[no]( w ) ;
}

/* the order's frame of a side, faded in, and flashed once the side is done */
void esel_work_mov09_00( PLAYER_WORK *w )
{
	int side ;

	side = w->sub_no % 16 ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		sel_fade_set( w, 0, 5, 32 ) ;
		w->pos.z = -70.01f ;
		w->disp_flag = 0 ;
		break ;
	case 1:
		if( pl_work[side].rate_y == 2 ){
			w->routine_0 ++ ;
			w->disp_flag = 1 ;
		}
		sel_fade( w ) ;
		break ;
	case 2:
		if( sel_w.cur_state[side] ){
			w->routine_0 ++ ;
			w->timer0 = 32 ;
			w->col = sel_col_tbl[0] ;
			return ;
		}
		sel_fade( w ) ;
		break ;
	case 3:
		if( -- w->timer0 <= 0 ){
			w->routine_0 ++ ;
			w->col = sel_col_tbl[5] ;
			return ;
		}
		w->col = sel_col_tbl[( ( w->timer0 / 2 ) % 2 ) * 5] ;
		break ;
	case 4:
		if( pl_work[side].rate_y != 2 ){
			w->routine_0 ++ ;
			w->disp_flag = 0 ;
		}
		break ;
	}
}
