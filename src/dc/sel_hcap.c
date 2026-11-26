/* The home game's character select: the handicap's pieces, its stars and its frame. */
#include "dc.h"
#include "scr.h"
#include "player.h"

void esel_work_mov06( PLAYER_WORK *w ) ;
void esel_work_mov06_00( PLAYER_WORK *w ) ;
void esel_work_mov06_01( PLAYER_WORK *w ) ;

/* the handicap's pieces, by sub_no's high bits */
void esel_work_mov06( PLAYER_WORK *w )
{
	static void ( *sel_obj_6_jmp[] )( PLAYER_WORK *w ) = {
		esel_work_mov06_00, esel_work_mov06_01,
	} ;
	int no ;

	no = w->sub_no / 16 ;
	sel_obj_6_jmp[no]( w ) ;
}

/* a star of a side's handicap (sub_no: the side by eight, and the star), shown while the handicap
   is above it */
void esel_work_mov06_00( PLAYER_WORK *w )
{
	Sint8 side, no ;

	side = w->sub_no / 8 ;
	no = w->sub_no % 8 ;
	if( pl_work[side].rate_y != 5 ){
		w->disp_flag = 0 ;
		return ;
	}
	if( w->routine_0 == 0 ){
		w->routine_0 ++ ;
		w->obj_flag |= OBJ_FADE ;
		w->col = ( sel_col_tbl + 1 )[side] ;
	}
	if( sel_w.char_no[side] < no + 1 ) w->disp_flag = 0 ;
	else w->disp_flag = 1 ;
}

/* the handicap's frame of a side, faded in, and flashed once the side is done */
void esel_work_mov06_01( PLAYER_WORK *w )
{
	Sint8 side ;

	side = w->sub_no % 16 ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		sel_fade_set( w, 0, 5, 32 ) ;
		w->disp_flag = 0 ;
		break ;
	case 1:
		if( pl_work[side].rate_y != 5 ){
			sel_fade( w ) ;
			break ;
		}
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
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
		if( pl_work[side].rate_y != 3 ) w->routine_0 ++ ;
		break ;
	}
}
