/* The home game's character select: the order's pieces, the cursors' arrows, the characters that
   may not be chosen, and the members' marks. */
#include "dc.h"
#include "scr.h"
#include "player.h"

extern void esel_work_die( PLAYER_WORK *w ) ;

extern Sint8 sel_order_obj[3][4] ;	/* by the members and the order: the model */
extern Sint8 sel_order_pos_no[3][4] ;	/* the place */
extern Sint8 sel_order_rot_no[3][4] ;	/* the turn */
extern Sint8 sel_order_mark[3][3][3] ;	/* by the members, the order and the member: its mark, -1 none */

void esel_work_mov09_01( PLAYER_WORK *w ) ;
void esel_work_mov09_02( PLAYER_WORK *w ) ;
void esel_work_mov0a( PLAYER_WORK *w ) ;
void esel_work_mov0b( PLAYER_WORK *w ) ;
void esel_work_mov0c( PLAYER_WORK *w ) ;
void esel_work_mov0d( PLAYER_WORK *w ) ;
void esel_work_mov0e( PLAYER_WORK *w ) ;
void esel_work_mov0f( PLAYER_WORK *w ) ;
void esel_work_mov0f_00( PLAYER_WORK *w ) ;
void esel_work_mov0f_01( PLAYER_WORK *w ) ;
void esel_work_mov0f_02( PLAYER_WORK *w ) ;
void esel_work_mov10( PLAYER_WORK *w ) ;

/* the order's picture of a side, by its members and the order chosen */
void esel_work_mov09_01( PLAYER_WORK *w )
{
	Sint8 side, n, no ;

	side = w->sub_no % 16 ;
	n = pl_work[side].team_cnt - 1 ;
	w->obj_flag |= OBJ_ROT_Z ;
	no = side + sel_order_pos_no[n][sel_w.ratio_sel[side]] ;
	w->pos = sel_order_pos[no] ;
	w->pos.z = -70.0f ;
	no = sel_order_rot_no[n][sel_w.ratio_sel[side]] ;
	w->rot = sel_obj_rot[no] ;
	w->rate_x = sel_order_obj[n][sel_w.ratio_sel[side]] ;
	w->obj_no = w->rate_x ;
	w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
}

/* a member's mark in the order (sub_no: the side by three, and the member) */
void esel_work_mov09_02( PLAYER_WORK *w )
{
	Sint8 side, k, s, n, c ;
	int no ;

	side = w->sub_no % 16 ;
	k = side % 3 ;
	s = side / 3 ;
	n = pl_work[s].team_cnt - 1 ;
	c = sel_w.ratio_sel[s] ;
	no = sel_order_mark[n][c][k] ;
	if( no == -1 ){
		w->disp_flag = 0 ;
	} else {
		w->pos = sel_mark_pos[no] ;
		w->pos.x += s * 61.0f ;
		w->disp_flag = 1 ;
	}
	if( pl_work[s].rate_y != 2 ) w->disp_flag = 0 ;
}

/* a cursor's arrow in the order's step (sub_no: the side by sixteen, the arrow's place by two and
   its way), pushed as the side's stick is */
void esel_work_mov0a( PLAYER_WORK *w )
{
	Sint8 side, k, h, m, flag ;
	Uint16 key ;

	side = w->sub_no / 16 ;
	k = w->sub_no % 16 ;
	h = k / 2 ;
	m = k % 2 ;
	if( !( sel_w.side_flag & ( 1 << side ) ) ){
		w->disp_flag = 0 ;
		return ;
	}
	if( w->routine_0 == 0 ){
		w->routine_0 ++ ;
		if( m == 1 ){
			w->obj_flag |= OBJ_ROT_Z ;
			w->rot = sel_obj_rot[1] ;
		}
		w->routine_1 = 0 ;
		w->spd = w->pos ;
		w->col = sel_col_tbl[0] ;
		w->scroll_u = w->pos.z ;
	}
	if( pl_work[side].rate_y ){
		w->routine_3 = 1 ;
		w->disp_flag = 0 ;
		return ;
	}
	if( sel_w.cur_state[side] ){
		w->routine_3 = 1 ;
		w->disp_flag = 0 ;
		return ;
	}
	w->disp_flag = 1 ;
	flag = 1 ;
	if( pl_work[side].rate_y == 0 && sel_w.random_char[side] ) flag = 0 ;
	if( h ){
		w->pos.z = w->scroll_u + 0.01f ;
		key = pl_work[side].side_sw->now ;
		if( ( ( key & KEY_UP ) && m == 0 || ( key & KEY_DOWN ) && m == 1 ) && flag ) w->routine_3 = 0 ;
		else w->routine_3 = 1 ;
		obj_slide_y( w, m ) ;
	} else {
		w->disp_flag = flag ;
	}
}

/* a side's frame of the grid, flashed once the side is done */
void esel_work_mov0b( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		if( w->sub_no ){
			w->obj_flag |= OBJ_ROT_Y ;
			w->rot = sel_obj_rot[2] ;
		}
		sel_fade_set( w, 0, 3, 32 ) ;
		w->disp_flag = 1 ;
		break ;
	case 1:
		if( pl_work[w->sub_no].rate_y == 1 ) w->routine_0 ++ ;
		break ;
	case 2:
		if( sel_w.cur_state[w->sub_no] ){
			w->routine_0 ++ ;
			w->timer1 = pl_work[w->sub_no].timer0 ;
			return ;
		}
		sel_fade( w ) ;
		break ;
	case 3:
		if( -- w->timer1 <= 0 ){
			if( pl_work[w->sub_no].rate_y != 1 ){
				w->routine_0 ++ ;
				w->obj_flag &= ~OBJ_FADE ;
				return ;
			} else if( !sel_w.cur_state[w->sub_no] ){
				w->routine_0 -- ;
				w->obj_flag |= OBJ_FADE ;
				sel_fade_set( w, 0, 3, 32 ) ;
				return ;
			}
		}
		w->col = sel_col_tbl[( ( w->timer1 / 2 ) % 2 ) * 3] ;
		break ;
	}
}

/* a side's mark, in its colour, for a side choosing (or in the training) */
void esel_work_mov0c( PLAYER_WORK *w )
{
	if( ( ( sel_w.side_flag | Sys->play_side ) & ( 1 << w->sub_no ) ) || sel_w.type == 3 ){
		if( w->routine_0 == 0 ){
			w->routine_0 ++ ;
			w->obj_flag |= OBJ_FADE ;
			w->col = ( sel_col_tbl + 1 )[w->sub_no] ;
			if( w->sub_no ){
				w->obj_flag |= OBJ_ROT_Z ;
				w->rot = sel_obj_rot[1] ;
			}
			w->disp_flag = 1 ;
		}
	} else {
		w->disp_flag = 0 ;
	}
}

/* the training's piece, moved over for a side that may pause */
void esel_work_mov0d( PLAYER_WORK *w )
{
	if( w->routine_0 == 0 ){
		w->routine_0 ++ ;
		if( sel_w.type == 3 ) w->disp_flag = 1 ;
		else w->disp_flag = 0 ;
		if( Sys->pause_side & 1 ) w->pos = sel_obj_pos[3] ;
		w->pos.z = -114.95f ;
	}
}

/* the cover of a character that may not be chosen (sub_no: the character), lit while a side chooses
   its characters */
void esel_work_mov0e( PLAYER_WORK *w )
{
	Sint8 n, b ;
	Sint16 flag ;

	flag = 0 ;
	n = w->sub_no / 32 ;
	b = w->sub_no % 32 ;
	if( w->routine_0 == 0 ){
		if( Sys->char_enable[n] & ( 1 << b ) ){
			w->disp_flag = 0 ;
			esel_work_die( w ) ;
			return ;
		}
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->obj_flag |= OBJ_POS ;
		w->pos = sel_cell_pos[w->sub_no] ;
		w->pos.z = -89.995f ;
	}
	if( sel_w.side_flag == 3 ){
		if( pl_work[0].rate_y == 1 && pl_work[0].routine_0 ) flag = 1 ;
		if( pl_work[1].rate_y == 1 && pl_work[1].routine_0 ) flag = 1 ;
	} else if( ( sel_w.side_flag & 1 ) && pl_work[0].rate_y == 1 ) flag = 1 ;
	else if( ( sel_w.side_flag & 2 ) && pl_work[1].rate_y == 1 ) flag = 1 ;
	switch( w->routine_1 ){
	case 0:
		w->routine_1 ++ ;
		w->col = sel_col_tbl[4] ;
		break ;
	case 1:
		if( flag ) w->obj_flag &= ~OBJ_FADE ;
		else w->obj_flag |= OBJ_FADE ;
		break ;
	}
}

/* the order's and the members' pieces, by sub_no's high bits */
void esel_work_mov0f( PLAYER_WORK *w )
{
	static void ( *sel_obj_15_jmp[] )( PLAYER_WORK *w ) = {
		esel_work_mov0f_00, esel_work_mov0f_01, esel_work_mov0f_02,
	} ;
	Sint8 no ;

	no = w->sub_no / 16 ;
	sel_obj_15_jmp[no]( w ) ;
}

/* a member's frame in the order (sub_no: the side by three, and the member), faded in, and flashed
   once the side is done */
void esel_work_mov0f_00( PLAYER_WORK *w )
{
	int no ;
	Sint8 side, k, s ;

	no = w->sub_no ;
	side = no % 16 ;
	k = side % 3 ;
	s = side / 3 ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		sel_fade_set( w, 0, 5, 32 ) ;
		w->disp_flag = 0 ;
		w->pos.z = -80.01f ;
	case 1:
		if( pl_work[s].rate_y != 2 ) break ;
		w->routine_0 ++ ;
	case 2:
		if( sel_w.cur_state[s] ){
			w->routine_0 ++ ;
			w->timer0 = 32 ;
			w->col = sel_col_tbl[0] ;
			return ;
		}
		sel_fade( w ) ;
		if( k < pl_work[s].team_cnt ) w->disp_flag = 1 ;
		else w->disp_flag = 0 ;
		break ;
	case 3:
		if( -- w->timer0 <= 0 ){
			w->routine_0 ++ ;
			w->col = sel_col_tbl[5] ;
			break ;
		}
		w->col = sel_col_tbl[( ( w->timer0 / 2 ) % 2 ) * 5] ;
		break ;
	case 4:
		if( pl_work[s].rate_y != 2 ){
			w->routine_0 ++ ;
			w->disp_flag = 0 ;
		}
		break ;
	}
}

/* a member's piece in the order, in its side's colour */
void esel_work_mov0f_01( PLAYER_WORK *w )
{
	Sint16 side, k, s ;

	side = w->sub_no % 16 ;
	k = side % 3 ;
	s = side / 3 ;
	if( w->routine_0 == 0 ){
		w->routine_0 ++ ;
		w->obj_flag |= OBJ_FADE ;
		w->pos.z = -80.0f ;
		w->col = ( sel_col_tbl + 1 )[s] ;
	}
	if( pl_work[s].rate_y == 2 ){
		w->disp_flag = 1 ;
member :	/* nothing jumps here */
		if( k < pl_work[s].team_cnt ){
			w->disp_flag = 1 ;
			goto end ;
		}
	}
	w->disp_flag = 0 ;
end :
	;
}

/* a member's piece in the order, drawn over the one before */
void esel_work_mov0f_02( PLAYER_WORK *w )
{
	Sint16 side, k, s ;

	side = w->sub_no % 16 ;
	k = side % 3 ;
	s = side / 3 ;
	w->pos.z = -79.995f ;
	if( pl_work[s].rate_y == 2 ){
		w->disp_flag = 1 ;
member :	/* nothing jumps here */
		if( k < pl_work[s].team_cnt ){
			w->disp_flag = 1 ;
			goto end ;
		}
	}
	w->disp_flag = 0 ;
end :
	;
}

/* a cursor's arrow in the stage's step (sub_no: the side by sixteen, the arrow's place by two and
   its way), pushed as the side's stick is */
void esel_work_mov10( PLAYER_WORK *w )
{
	Sint8 side, k, h, m ;
	Uint16 key ;

	side = w->sub_no / 16 ;
	k = w->sub_no % 16 ;
	h = k / 2 ;
	m = k % 2 ;
	if( w->routine_0 == 0 ){
		w->routine_0 ++ ;
		w->obj_flag |= OBJ_SCALE ;
		w->scale = sel_obj_scale[0] ;
		if( m == 1 ){
			w->obj_flag |= OBJ_ROT_Z ;
			w->rot = sel_obj_rot[1] ;
		}
		w->routine_1 = 0 ;
		w->spd = w->pos ;
		w->col = sel_col_tbl[0] ;
		w->disp_flag = 0 ;
		w->scroll_u = w->pos.z ;
	}
	if( pl_work[side].rate_y != 3 || sel_w.cur_state[side] ){
		w->routine_3 = 1 ;
		w->disp_flag = 0 ;
		return ;
	}
	if( sel_w.type == 5 && sel_w.end_side != side ){
		w->disp_flag = 0 ;
		return ;
	}
	w->disp_flag = 1 ;
	if( h == 0 ) return ;
	w->pos.z = w->scroll_u + 0.01f ;
	key = pl_work[side].side_sw->now ;
	if( ( key & KEY_UP ) && m == 0 || ( key & KEY_DOWN ) && m == 1 ) w->routine_3 = 0 ;
	else w->routine_3 = 1 ;
	obj_slide_y( w, m ) ;
}
