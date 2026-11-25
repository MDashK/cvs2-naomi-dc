/* The home game's character select: the cursors of the order, the handicap and the stage, and the
   pieces of the select's screen. */
#include "dc.h"
#include "scr.h"
#include "player.h"

extern void sel_obj_3( PLAYER_WORK *w ) ;
extern void sel_obj_4( PLAYER_WORK *w ) ;
extern void sel_obj_5( PLAYER_WORK *w ) ;
extern void sel_obj_6( PLAYER_WORK *w ) ;
extern void sel_obj_7( PLAYER_WORK *w ) ;
extern void sel_obj_8( PLAYER_WORK *w ) ;
extern void sel_obj_9( PLAYER_WORK *w ) ;
extern void sel_obj_10( PLAYER_WORK *w ) ;
extern void sel_obj_11( PLAYER_WORK *w ) ;
extern void sel_obj_12( PLAYER_WORK *w ) ;
extern void sel_obj_13( PLAYER_WORK *w ) ;
extern void sel_obj_14( PLAYER_WORK *w ) ;
extern void sel_obj_15( PLAYER_WORK *w ) ;
extern void sel_obj_16( PLAYER_WORK *w ) ;
extern void sel_obj_17( PLAYER_WORK *w ) ;
extern void sel_obj_18( PLAYER_WORK *w ) ;
extern void sel_obj_19( PLAYER_WORK *w ) ;
extern void sel_obj_20( PLAYER_WORK *w ) ;
extern void sel_obj_21( PLAYER_WORK *w ) ;
extern void sel_obj_22( PLAYER_WORK *w ) ;
extern void sel_obj_23( PLAYER_WORK *w ) ;
extern void sel_obj_24( PLAYER_WORK *w ) ;
extern void sel_obj_25( PLAYER_WORK *w ) ;
extern void sel_obj_2_1( PLAYER_WORK *w ) ;

void sel_order_move( PLAYER_WORK *w ) ;
void sel_handicap_move( PLAYER_WORK *w ) ;
void sel_stage_move( PLAYER_WORK *w ) ;
void sel_obj_set( void ) ;
void sel_obj_free( PLAYER_WORK *w ) ;
static void sel_obj_move( PLAYER_WORK *w ) ;
static void sel_obj_0( PLAYER_WORK *w ) ;
static void sel_obj_1( PLAYER_WORK *w ) ;
static void sel_obj_2( PLAYER_WORK *w ) ;
static void sel_obj_2_0( PLAYER_WORK *w ) ;

/* the order's cursor moved left or right, round the three */
void sel_order_move( register PLAYER_WORK *w )
{
	Uint16 key ;
	Sint8 old ;
	int side ;

	key = ( w->side_sw->on | w->side_sw->rep ) & ( KEY_LEFT | KEY_RIGHT ) ;
	if( key != 0 ){
		side = w->pl_index ;
		old = sel_w.ratio_sel[side] ;
		if( key & KEY_RIGHT ) sel_w.ratio_sel[side] = ( sel_w.ratio_sel[side] + 1 ) % 3 ;
		else sel_w.ratio_sel[side] = ( sel_w.ratio_sel[side] + 2 ) % 3 ;
		if( 0 ){	/* left out of the build */
			w->pl_index = 3 ;
			sel_w.ratio_sel[1] = 3 ;
		}
		if( sel_w.ratio_sel[side] != old ) menu_se_cursor_side( w->pl_index ) ;
	}
}

/* the handicap's cursor moved, 0 to 8; rate_gy the arrows shown */
void sel_handicap_move( PLAYER_WORK *w )
{
	Uint16 key ;
	Sint8 old, side ;

	key = ( w->side_sw->on | w->side_sw->rep ) & ( KEY_LEFT | KEY_RIGHT ) ;
	if( key != 0 ){
		side = w->pl_index ;
		if( side == 0 ){
			if( key & KEY_LEFT ) key = KEY_RIGHT ;
			else key = KEY_LEFT ;
		}
		old = sel_w.char_no[side] ;
		if( ( key & KEY_RIGHT ) && old < 8 ){
			sel_w.char_no[side] ++ ;
			w->rate_gy = 3 ;
			if( sel_w.char_no[side] == 8 ){
				w->rate_gy = 2 ;
				if( side == 1 ) w->rate_gy = 1 ;
			}
		} else if( ( key & KEY_LEFT ) && old > 0 ){
			sel_w.char_no[side] -- ;
			w->rate_gy = 3 ;
			if( sel_w.char_no[side] == 0 ){
				w->rate_gy = 1 ;
				if( side == 1 ) w->rate_gy = 2 ;
			}
		}
		if( old != sel_w.char_no[side] ) menu_se_chg_side( w->pl_index ) ;
	}
}

/* the stage's cursor moved left or right, past the stages that may not be chosen */
void sel_stage_move( PLAYER_WORK *w )
{
	Uint16 key, mask ;
	Sint16 old ;
	int i ;

	key = ( w->side_sw->on | w->side_sw->rep ) & ( KEY_UP | KEY_DOWN ) ;
	if( key != 0 ){
		mask = ( ( Sys->stage_enable & 1 ) ? 0x100 : 0 ) | ( ( Sys->stage_enable & 2 ) ? 0x200 : 0 ) | 0xcff ;
		old = stage_no ;
		if( key & KEY_UP ){
			for( i = 0 ; i < 3 ; i ++ ){
				stage_no = ( stage_no + 11 ) % 12 ;
				if( mask & ( 1 << stage_no ) ) break ;
			}
		} else {
			for( i = 0 ; i < 3 ; i ++ ){
				stage_no = ( stage_no + 1 ) % 12 ;
				if( mask & ( 1 << stage_no ) ) break ;
			}
		}
		if( old != stage_no ) menu_se_cursor_side( w->pl_index ) ;
	}
}

/* the select screen's pieces, from a table */
void sel_obj_set( void )
{
	PLAYER_WORK *w ;
	const SEL_OBJ *p ;
	int i ;

	for( i = 0 ; ; i ++ ){
		p = &sel_obj_tbl[i] ;
		if( p->obj_no < 0 ) break ;
		if( ( w = work_get( 0, 5, 0 ) ) == 0 ) return ;
		w->work_func = sel_obj_move ;
		w->sub_no = p->sub_no ;
		w->type = p->type ;
		w->rate_x = p->obj_no ;
		w->pos = sel_obj_pos[p->pos] ;
		w->obj_flag = OBJ_POS ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		w->disp_flag = 0 ;
		sel_obj_move( w ) ;
	}
}

void sel_obj_free( PLAYER_WORK *w )
{
	work_free( w ) ;
}

/* a piece's routine, by its kind */
static void sel_obj_move( PLAYER_WORK *w )
{
	static void ( *sel_obj_jmp[] )( PLAYER_WORK *w ) = {
		sel_obj_0, sel_obj_1, sel_obj_2, sel_obj_3, sel_obj_4, sel_obj_5, sel_obj_6,
		sel_obj_7, sel_obj_8, sel_obj_9, sel_obj_10, sel_obj_11, sel_obj_12,
		sel_obj_13, sel_obj_14, sel_obj_15, sel_obj_16, sel_obj_17, sel_obj_18,
		sel_obj_19, sel_obj_20, sel_obj_21, sel_obj_22, sel_obj_23, sel_obj_24,
		sel_obj_25,
	} ;

	sel_obj_jmp[w->type]( w ) ;
}

/* always shown */
static void sel_obj_0( PLAYER_WORK *w )
{
	w->disp_flag = 1 ;
}

/* a side's piece (sub_no: the side, and from 2 on, one shown only for a side that may pause in
   the training) */
static void sel_obj_1( PLAYER_WORK *w )
{
	int side, n ;

	side = w->sub_no % 2 ;
	n = w->sub_no / 2 ;
	w->disp_flag = 0 ;
	if( ( sel_w.side_flag | Sys->play_side ) & ( 1 << side ) ) w->disp_flag = 1 ;
	if( n && sel_w.type == 3 && !( Sys->pause_side & ( 1 << side ) ) ) w->disp_flag = 0 ;
}

/* the title's pieces, by sub_no */
static void sel_obj_2( PLAYER_WORK *w )
{
	static void ( *sel_obj_2_jmp[] )( PLAYER_WORK *w ) = {
		sel_obj_2_0, sel_obj_2_1,
	} ;

	sel_obj_2_jmp[w->sub_no]( w ) ;
}

/* the title, by the select's type */
static void sel_obj_2_0( PLAYER_WORK *w )
{
	Sint8 tbl[8] = { 0, 1, 2, 3, 4, 75, 0, 0 } ;
	Sint8 type ;

	if( w->routine_0 == 0 ){
		w->routine_0 ++ ;
		type = sel_w.type ;
		w->obj_no = tbl[type] ;
		w->obj = scene_head->obj[tbl[type]] ;
		if( type == 1 || type == 0 || type == 5 ) w->pos.x = w->pos.x + -5.0f ;
		w->disp_flag = 1 ;
	}
}
