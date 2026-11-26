/* The home game's character select: the members chosen shown on the grid, the training's and the
   ratios' pieces, the network game's timer, the random cell, the arrows, the grid's cursors, and
   the colours flashed and faded on them. */
#include "dc.h"
#include "scr.h"
#include "player.h"

extern Sint32 sel_cur_pos[2][2] ;	/* select.c: each side's cursor's place, x then y */

extern void esel_work_die( PLAYER_WORK *w ) ;


void esel_work_mov12( PLAYER_WORK *w ) ;
void esel_work_mov13( PLAYER_WORK *w ) ;
void esel_work_mov13_00( PLAYER_WORK *w ) ;
void esel_work_mov13_01( PLAYER_WORK *w ) ;
void esel_work_mov13_02( PLAYER_WORK *w ) ;
void esel_work_mov14( PLAYER_WORK *w ) ;
void esel_work_mov14_00( PLAYER_WORK *w, int flag ) ;
void esel_work_mov14_01( PLAYER_WORK *w, int flag ) ;
void esel_work_mov15( PLAYER_WORK *w ) ;
void esel_work_mov16( PLAYER_WORK *w ) ;
void esel_work_mov17( PLAYER_WORK *w ) ;
static void sel_arrow_pos( PLAYER_WORK *w ) ;
void sel_obj_24( PLAYER_WORK *w ) ;
void esel_work_mov19( PLAYER_WORK *w ) ;
static void sel_cursor_col( PLAYER_WORK *w ) ;
void sel_flash_set( PLAYER_WORK *w, int no ) ;
void sel_flash( PLAYER_WORK *w, int no ) ;
void sel_fade_set( PLAYER_WORK *w, int from, int to, int time ) ;
void sel_fade( PLAYER_WORK *w ) ;
void sel_move_se( int side, int no ) ;

/* a mark on the cells of the members a side has chosen (sub_no: the side by two, and the member),
   when its members may not be the same */
void esel_work_mov12( PLAYER_WORK *w )
{
	Sint16 s, k ;
	int no ;

	if( Sys->same_char ){
		w->disp_flag = 0 ;
		return ;
	}
	s = w->sub_no / 2 ;
	k = w->sub_no % 2 ;
	if( pl_work[s].rate_y != 1 ){
		w->disp_flag = 0 ;
		return ;
	}
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->pos.z = -89.997f ;
		w->disp_flag = 0 ;
		sel_fade_set( w, 0, 8, 32 ) ;
		break ;
	case 1:
		w->disp_flag = 0 ;
		if( pl_work[s].routine_0 > 2 ){
			w->routine_0 ++ ;
			break ;
		}
		sel_fade( w ) ;
		if( pl_work[s].team_cnt > k ){
			w->disp_flag = 1 ;
			no = pl_work[s].team_pl_type[k] ;
			w->pos.x = sel_cell_pos[no].x ;
			w->pos.y = sel_cell_pos[no].y ;
		}
		break ;
	}
}

/* the training's pieces, by sub_no's high bits; shown in the training's step */
void esel_work_mov13( PLAYER_WORK *w )
{
	static void ( *sel_obj_19_jmp[] )( PLAYER_WORK *w ) = {
		esel_work_mov13_00, esel_work_mov13_01, esel_work_mov13_02,
	} ;
	Sint8 no, side ;

	no = w->sub_no / 16 ;
	side = w->sub_no % 16 ;
	if( sel_w.type != 3 ){
		w->disp_flag = 0 ;
		esel_work_die( w ) ;
		return ;
	}
	if( pl_work[side].rate_y != 4 ) w->disp_flag = 0 ;
	else w->disp_flag = 1 ;
	sel_obj_19_jmp[no]( w ) ;
}

/* the training's frame, faded in, and flashed once the side is done */
void esel_work_mov13_00( PLAYER_WORK *w )
{
	Sint8 side ;

	side = w->sub_no % 16 ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		sel_fade_set( w, 0, 5, 32 ) ;
		w->pos.z = -70.01f ;
		w->disp_flag = 0 ;
		break ;
	case 1:
		if( pl_work[side].rate_y == 4 ) w->routine_0 ++ ;
		else {
			sel_fade( w ) ;
			return ;
		}
	case 2:
		if( sel_w.cur_state[side] ){
			w->routine_0 ++ ;
			w->timer0 = 32 ;
			w->col = sel_col_tbl[0] ;
			return ;
		}
		sel_fade( w ) ;
		w->disp_flag = 1 ;
		break ;
	case 3:
		if( -- w->timer0 <= 0 ){
			w->routine_0 ++ ;
			w->col = sel_col_tbl[5] ;
			return ;
		}
		w->col = sel_col_tbl[( ( w->timer0 / 2 ) % 2 ) * 5] ;
		break ;
	}
}

/* the training's choice of a side, by the order's cursor */
void esel_work_mov13_01( PLAYER_WORK *w )
{
	Sint16 side, no ;

	side = w->sub_no % 16 ;
	if( w->routine_0 == 0 ){
		w->routine_0 ++ ;
		w->pos.z = -70.0f ;
	}
	no = sel_w.ratio_sel[side] ;
	w->obj_no = w->rate_x + no ;
	w->obj = scene_head->obj[w->rate_x + no] ;
}

/* and the cursor on it */
void esel_work_mov13_02( PLAYER_WORK *w )
{
	Sint16 side, no ;

	side = w->sub_no % 16 ;
	no = sel_w.ratio_sel[side] ;
	w->pos.z = -69.95f ;
	w->obj_no = w->rate_x + no ;
	w->obj = scene_head->obj[w->rate_x + no] ;
}

/* the pieces lit while a side chooses its characters, by sub_no */
void esel_work_mov14( PLAYER_WORK *w )
{
	static void ( *sel_obj_20_jmp[] )( PLAYER_WORK *w, int flag ) = {
		esel_work_mov14_00, esel_work_mov14_01,
	} ;
	PLAYER_WORK *p0, *p1 ;
	int flag ;

	p0 = &pl_work[0] ;
	p1 = &pl_work[1] ;
	flag = 0 ;
	if( sel_w.side_flag == 3 ){
		if( p0->rate_y == 1 && p0->routine_0 ) flag = 1 ;
		if( p1->rate_y == 1 && p1->routine_0 ) flag = 1 ;
	} else if( ( sel_w.side_flag & 1 ) && p0->rate_y == 1 ) flag = 1 ;
	else if( ( sel_w.side_flag & 2 ) && p1->rate_y == 1 ) flag = 1 ;
	sel_obj_20_jmp[w->sub_no]( w, flag ) ;
}

/* faded while lit, grey while not */
void esel_work_mov14_00( PLAYER_WORK *w, int flag )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		sel_fade_set( w, 4, 0, 32 ) ;
		w->disp_flag = 1 ;
	case 1:
		if( !flag ) w->col = sel_col_tbl[4] ;
		else sel_fade( w ) ;
		break ;
	}
}

/* grey, drawn in its own colours while lit */
void esel_work_mov14_01( PLAYER_WORK *w, int flag )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->col = sel_col_tbl[4] ;
		w->disp_flag = 1 ;
		break ;
	case 1:
		if( flag ) w->obj_flag &= ~OBJ_FADE ;
		else w->obj_flag |= OBJ_FADE ;
		break ;
	}
}

/* a digit of the network game's timer (sub_no: the tens of seconds, the seconds, or the tenths),
   lit below ten seconds */
void esel_work_mov15( PLAYER_WORK *w )
{
	int timer ;
	Sint8 sec, tens, ones, tenths ;

	timer = sel_w.timer ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		if( sel_w.type != 5 ){
			w->routine_0 ++ ;
			w->disp_flag = 0 ;
			return ;
		}
		w->disp_flag = 1 ;
		w->obj_flag |= OBJ_FADE ;
	case 1:
		if( timer < 600 ) w->col = sel_col_tbl[1] ;
		else w->col = sel_col_tbl[0] ;
		sec = timer / 60 ;
		tens = sec / 10 ;
		tenths = ( timer - sec * 60 ) / 6 ;
		ones = sec % 10 ;
		if( w->sub_no == 0 ){
			w->obj_no = w->rate_x + tens ;
			w->obj = scene_head->obj[w->rate_x + tens] ;
		} else if( w->sub_no == 1 ){
			w->obj_no = w->rate_x + ones ;
			w->obj = scene_head->obj[w->rate_x + ones] ;
		} else {
			w->obj_no = w->rate_x + tenths ;
			w->obj = scene_head->obj[w->rate_x + tenths] ;
		}
		break ;
	}
}

/* a cell's grey cover, lit while a side chooses its characters; always lit in the training's select,
   and on the end cell where the mode sets the members and in the selects of types 2 and 3 */
void esel_work_mov16( PLAYER_WORK *w )
{
	int flag ;

	flag = 0 ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 0 ;
		w->col = sel_col_tbl[4] ;
		if( sel_w.type == 4 || w->sub_no == SEL_DC_END && ( Sys->member_num || sel_w.type == 3 || sel_w.type == 2 ) ){
			w->disp_flag = 1 ;
			return ;
		}
	case 1:
		if( sel_w.side_flag == 3 ){
			if( pl_work[0].rate_y == 1 && pl_work[0].routine_0 ) flag = 1 ;
			if( pl_work[1].rate_y == 1 && pl_work[1].routine_0 ) flag = 1 ;
		} else if( ( sel_w.side_flag & 1 ) && pl_work[0].rate_y == 1 ) flag = 1 ;
		else if( ( sel_w.side_flag & 2 ) && pl_work[1].rate_y == 1 ) flag = 1 ;
		if( flag ) w->obj_flag &= ~OBJ_FADE ;
		else w->obj_flag |= OBJ_FADE ;
		break ;
	}
}

/* a cursor's arrow in the handicap's, the order's and the training's steps (sub_no: the side by
   sixteen, the arrow's place by two and its way), pushed as the side's stick is */
void esel_work_mov17( PLAYER_WORK *w )
{
	Sint8 side, k, h, m, step, flag ;
	Uint16 key ;

	side = w->sub_no / 16 ;
	k = w->sub_no % 16 ;
	h = k / 2 ;
	m = k % 2 ;
	if( w->routine_0 == 0 ){
		w->routine_0 ++ ;
		w->obj_flag |= OBJ_ROT_Z | OBJ_SCALE | OBJ_TRNSL ;
		w->scale = sel_obj_scale[2] ;
		if( m == 1 ) w->rot = sel_obj_rot[4] ;
		else w->rot = sel_obj_rot[3] ;
		w->routine_1 = 0 ;
		w->timer2 = 0 ;
		w->spd = w->pos ;
		w->col = sel_col_tbl[0] ;
		w->scroll_u = w->pos.z ;
		w->disp_flag = 0 ;
	}
	step = pl_work[side].rate_y ;
	if( step != 5 && step != 2 ){
		if( step != 4 ){
			w->routine_3 = 1 ;
			w->timer2 = 0 ;
			w->disp_flag = 0 ;
			return ;
		}
	}
	if( sel_w.cur_state[side] ){
		w->routine_3 = 1 ;
		w->timer2 = 0 ;
		w->disp_flag = 0 ;
		return ;
	}
	if( w->timer2 == 0 ){
		w->timer2 ++ ;
		sel_arrow_pos( w ) ;
		w->pos.z = w->scroll_u + 0.01f ;
		w->disp_flag = 1 ;
	}
	flag = 1 ;
	if( step == 5 ){
		if( !( pl_work[side].rate_gy & ( 1 << m ) ) ) flag = 0 ;
	}
	if( h ){
		key = pl_work[side].side_sw->now ;
		if( ( ( key & KEY_LEFT ) && m == 0 || ( key & KEY_RIGHT ) && m == 1 ) && flag ) w->routine_3 = 0 ;
		else w->routine_3 = 1 ;
		obj_slide_x( w, m ) ;
	} else {
		w->disp_flag = flag ;
	}
}

/* an arrow's place, by the side, its way and the step */
static void sel_arrow_pos( PLAYER_WORK *w )
{
	Sint8 tbl[2] = { 51, 63 } ;
	Sint8 m ;
	Sint8 side, k, h, no ;

	side = w->sub_no / 16 ;
	k = w->sub_no % 16 ;
	h = k / 2 ;		/* decoded as esel_work_mov17 does, unused here */
	m = k % 2 ;
	if( pl_work[side].rate_y == 5 ) no = tbl[0] ;
	else no = tbl[1] ;
	w->pos = sel_obj_pos[side == 0 ? no + m : no + m + 2] ;
	w->spd = w->pos ;
}

/* the handicap's piece of a side, shown in its handicap step */
void sel_obj_24( PLAYER_WORK *w )
{
	w->disp_flag = pl_work[w->sub_no].rate_y == 5 ;
}

/* a side's cursor on the grid, on its cell, moved by its place in the cell, and its colours cycled */
void esel_work_mov19( PLAYER_WORK *w )
{
	Sint8 side ;
	Sint8 no ;
	Float x, y, dx, dy ;
	int cx, cy ;

	side = w->sub_no ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		no = sel_w.char_no[side] ;
		w->pos = sel_cell_pos[no] ;
		w->pos.z = ( side == 0 ) ? -89.75f : -89.78f ;
		sel_cursor_col( w ) ;
		w->disp_flag = 0 ;
		break ;
	case 1:
		sel_cursor_col( w ) ;
		if( pl_work[side].rate_y != 1 ){
			w->disp_flag = 0 ;
			return ;
		}
		if( pl_work[side].routine_0 > 2 ){
			w->disp_flag = 0 ;
			w->routine_0 ++ ;
			return ;
		}
		no = sel_w.char_no[side] ;
		w->pos.x = sel_cell_pos[no].x ;
		w->pos.y = sel_cell_pos[no].y ;
		cx = sel_cur_pos[side][1] - 24 ;
		x = cx * 0.25f ;
		cy = sel_cur_pos[side][0] - 24 ;
		y = cy * 0.25f ;
		dx = nlCos( 0xe001 ) * x - nlSin( 0xe001 ) * y ;
		dy = nlSin( 0xe001 ) * x + nlCos( 0xe001 ) * y ;
		w->pos.x = w->pos.x + dx ;
		w->pos.y = w->pos.y + dy ;
		w->disp_flag = 1 ;
		break ;
	}
}

/* a cursor's colours: white, faded to its side's, to grey and back */
static void sel_cursor_col( PLAYER_WORK *w )
{
	Sint8 side ;
	int no ;

	side = w->sub_no ;
	if( 0 ) side = w->sub_no ;	/* left out of the build */
	if( w->routine_2 == 0 ){
		w->routine_2 ++ ;
		w->timer1 = 24 ;
		w->routine_1 = 0 ;
		w->col = sel_col_tbl[0] ;
	}
	no = side + 17 ;
	switch( w->routine_1 ){
	case 0:
		if( -- w->timer1 <= 0 ){
			w->routine_1 ++ ;
			w->timer1 = 10 ;
			sel_fade_set( w, 0, no, w->timer1 ) ;
		}
		break ;
	case 1:
		if( -- w->timer1 <= 0 ){
			w->routine_1 ++ ;
			w->timer1 = 8 ;
			sel_fade_set( w, no, 5, w->timer1 ) ;
		} else {
			sel_fade( w ) ;
		}
		break ;
	case 2:
		if( -- w->timer1 <= 0 ){
			w->routine_1 ++ ;
			w->timer1 = 12 ;
			sel_fade_set( w, 5, 0, w->timer1 ) ;
		} else {
			sel_fade( w ) ;
		}
		break ;
	case 3:
		if( -- w->timer1 <= 0 ){
			w->routine_1 = 0 ;
			w->timer1 = 24 ;
			w->col = sel_col_tbl[0] ;
		} else {
			sel_fade( w ) ;
		}
		break ;
	}
}

/* a piece flashed: its colour cycled by a cosine through ten frames, ten times (rot.x the step,
   rot.y the angle) */
void sel_flash_set( PLAYER_WORK *w, int no )
{
	w->timer0 = 10 ;
	w->timer1 = 10 ;
	w->rot.x = 180.0f / w->timer0 ;
	w->rot.y = 0.0f ;
	w->col = sel_col_tbl[no] ;
	if( no == 0 ) w->obj_flag |= OBJ_TRNSL ;
	else w->obj_flag |= OBJ_FADE ;
}

void sel_flash( PLAYER_WORK *w, int no )
{
	if( -- w->timer0 <= 0 ){
		w->col = sel_col_tbl[no] ;
		if( -- w->timer1 <= 0 ){
			w->timer0 = 10 ;
			w->timer1 = 10 ;
			w->rot.y = 0.0f ;
		}
	} else {
		w->rot.y += w->rot.x ;
		w->col.a = w->col.r = w->col.g = w->col.b = nlCos( ( int )( w->rot.y * 65536.0f / 360.0f + 0.5f ) & 0xffff ) ;
		if( w->obj_flag & OBJ_FADE ){
			w->col.a = 1.0f ;
			w->col.r = w->col.r * sel_col_tbl[no].r ;
			w->col.g = w->col.g * sel_col_tbl[no].g ;
			w->col.b = w->col.b * sel_col_tbl[no].b ;
		}
	}
}

/* a piece's colour faded from one of the colours to another in time frames, and back (spd.z and
   acc the steps) */
void sel_fade_set( PLAYER_WORK *w, int from, int to, int time )
{
	w->col = sel_col_tbl[from] ;
	if( sel_col_tbl[from].a < 1.0f || sel_col_tbl[to].a < 1.0f ){
		w->obj_flag |= OBJ_TRNSL ;
		w->spd.z = ( sel_col_tbl[from].a - sel_col_tbl[to].a ) / -time ;
	}
	w->obj_flag |= OBJ_FADE ;
	w->acc.x = ( sel_col_tbl[from].r - sel_col_tbl[to].r ) / -time ;
	w->acc.y = ( sel_col_tbl[from].g - sel_col_tbl[to].g ) / -time ;
	w->acc.z = ( sel_col_tbl[from].b - sel_col_tbl[to].b ) / -time ;
	w->timer0 = w->timer2 = time ;
}

void sel_fade( PLAYER_WORK *w )
{
	if( -- w->timer0 <= 0 ){
		w->timer0 = w->timer2 ;
		w->spd.z = -1.0f * w->spd.z ;
		w->acc.x = -1.0f * w->acc.x ;
		w->acc.y = -1.0f * w->acc.y ;
		w->acc.z = -1.0f * w->acc.z ;
	}
	w->col.a = w->col.a + w->spd.z ;
	w->col.r = w->col.r + w->acc.x ;
	w->col.g = w->col.g + w->acc.y ;
	w->col.b = w->col.b + w->acc.z ;
}

/* the sound of a side's cursor moving */
void sel_move_se( int side, int no )
{
	if( side ) CpSnd_cm_sd_Req( 0x95, no + 1 ) ;
	else CpSnd_cm_sd_Req( 0x90, no + 1 ) ;
}
