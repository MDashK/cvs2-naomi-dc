/* The page of a lobby's rooms: their names, the people in each and whether it can be entered,
   with the cursor, the page's marks and its numbers. */
#include "dc.h"
#include "net_wk.h"
#include "font.h"

extern void tk_eff_dummy( PLAYER_WORK *w ) ;
extern void net_blink_init( PLAYER_WORK *w ) ;
extern void net_blink( PLAYER_WORK *w ) ;
extern void net_flash( PLAYER_WORK *w ) ;
extern void tk_bg_set( void ) ;
extern void net_wk_kill( void ) ;
extern void net_mdm_mark_set( void ) ;
extern int sprintf( char *s, const char *format, ... ) ;

extern Uint8 net_routine_2 ;
extern Sint8 net_cursor ;	/* the room under the cursor */
extern Uint8 net_sel_done ;
extern Sint8 net_room_last_page ;	/* the last page */
extern Sint8 net_room_page ;	/* the page shown */
extern Sint8 net_room_known ;	/* the rooms known on the page */

static void net_vs_room_obj01_mv( PLAYER_WORK *w ) ;
static void net_vs_room_obj02_mv( PLAYER_WORK *w ) ;
static void net_vs_room_obj03_mv( PLAYER_WORK *w ) ;
static void net_rooms_page_mark( PLAYER_WORK *w ) ;
static void net_rooms_page_no( PLAYER_WORK *w ) ;

Float net_rooms_page_mark_x[5] = { 78.0f, 123.0f, 168.0f, 213.0f, 258.0f } ;	/* the page mark's x, by the page */
Float net_rooms_page_no_x[5] = { 78.0f, 123.0f, 168.0f, 213.0f, 258.0f } ;	/* the pages' numbers' x */
Float net_room_open_pos[3] = { 168.0f, -154.0f, 638.0f } ;	/* the mark of a room that can be entered */
Float net_rooms_dummy[12] = {	/* not read */
	5.8379f, 9.1622f, -18.712f, 9.03f, 9.1622f, -18.712f,
	12.242f, 9.1622f, -18.712f, 15.43f, 9.1622f, -18.712f,
} ;
VEC3 net_rooms_cursor_pos[10] = {	/* the cursor's place on each room */
	{ 3.0f, 132.5f, 638.0f }, { 3.0f, 101.0f, 638.0f }, { 3.0f, 69.5f, 638.0f },
	{ 3.0f, 37.0f, 638.0f }, { 3.0f, 6.0f, 638.0f }, { 3.0f, -25.0f, 638.0f },
	{ 3.0f, -56.5f, 638.0f }, { 3.0f, -88.0f, 638.0f }, { 3.0f, -120.0f, 638.0f },
	{ 3.0f, -152.5f, 638.0f },
} ;
char *net_people_mes = "êl" ;
char *net_room_state_mes[2] = { "Åõ", "Å~" } ;	/* a room open, and full */

void net_rooms_end( void )
{
	net_wk_kill() ;
}

/* the page put up */
void net_vs_room_obj( void )
{
	PLAYER_WORK *w ;
	int i ;

	tk_bg_set() ;
	tk_eff_set( 1, 16, net_vs_room_obj03_mv ) ;
	tk_eff_set( 1, 160, tk_eff_dummy ) ;
	tk_eff_set( 1, 26, net_vs_room_obj01_mv ) ;
	tk_eff_set( 1, 56, net_vs_room_obj02_mv ) ;
	tk_eff_set( 1, 61, net_rooms_page_mark ) ;
	for( i = 0 ; i < 5 ; i ++ ){
		w = tk_eff_set( 1, 60, net_rooms_page_no ) ;
		w->char_side = i ;	/* char_side: here the work's own number */
	}
	net_mdm_mark_set() ;
}

/* the mark of a room that can be entered */
static void net_vs_room_obj01_mv( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->obj_flag |= OBJ_SCALE ;
		w->scale.x = 0.8f ;
		w->scale.y = 1.0f ;
		w->scale.z = 1.0f ;
		w->pos.x = net_room_open_pos[0] ;
		w->pos.y = net_room_open_pos[1] ;
		net_blink_init( w ) ;
	case 1 :
		if( net_room_list[net_cursor].state == 3 && net_routine_2 == 3 ) w->disp_flag = 1 ;
		else w->disp_flag = 0 ;
		net_blink( w ) ;
		break ;
	}
}

/* the cursor */
static void net_vs_room_obj02_mv( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->obj_flag |= OBJ_SCALE ;
		w->scale.x = 1.03f ;
		w->scale.y = 1.0f ;
		w->scale.z = 1.0f ;
		w->disp_flag = 1 ;
		net_blink_init( w ) ;
	case 1 :
		net_blink( w ) ;
		if( net_routine_2 >= 3 && net_routine_2 <= 6 ) w->disp_flag = 1 ;
		else w->disp_flag = 0 ;
		w->pos.x = net_rooms_cursor_pos[net_cursor].x ;
		w->pos.y = net_rooms_cursor_pos[net_cursor].y ;
		if( net_sel_done ){
			w->routine_0 = 2 ;
			net_blink_init( w ) ;
		}
		break ;
	case 2 :
		if( net_sel_done == 0 ) w->routine_0 = 0 ;
		else net_flash( w ) ;
		break ;
	}
}

/* the rooms' names, the people in each and whether it can be entered */
static void net_vs_room_obj03_mv( PLAYER_WORK *w )
{
	register Sint8 n ;
	register Uint8 i ;
	char str[16] ;
	char **mes ;

	if( net_room_known >= 10 ) n = 10 ;
	else n = net_room_known ;
	font_zoom_set( 1.0f, 1.0f ) ;
	mes = &net_people_mes ;
	for( i = 0 ; i < n ; i ++ ){
		font_col_set( FONT_WHITE ) ;
		font_print( 35.0f, 96.0f + i * 31.5f, 858.0f, net_room_list[i].name ) ;
		font_col_set( 23 ) ;
		sprintf( str, "%3d", net_room_list[i].people ) ;
		font_print( 278.0f, 96.0f + i * 31.5f, 858.0f, str ) ;
		font_col_set( FONT_WHITE ) ;
		font_print( 315.0f, 96.0f + i * 31.5f, 858.0f, *mes ) ;
		if( net_room_list[i].state == 3 ){
			font_col_set( 22 ) ;
			font_print( 340.0f, 96.0f + i * 31.5f, 858.0f, net_room_state_mes[0] ) ;
		}
		else {
			font_col_set( 5 ) ;
			font_print( 340.0f, 96.0f + i * 31.5f, 858.0f, net_room_state_mes[1] ) ;
		}
	}
}

/* the mark of the page shown */
static void net_rooms_page_mark( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->scale.x = 1.0f ;
		w->scale.y = 1.0f ;
		w->pos.y = 50.0f ;
		net_blink_init( w ) ;
	case 1 :
		if( net_routine_2 == 3 ) w->disp_flag = 1 ;
		else w->disp_flag = 0 ;
		w->pos.x = net_rooms_page_mark_x[net_room_page] ;
		net_blink( w ) ;
		break ;
	}
}

/* a page's number, shown while the page is there */
static void net_rooms_page_no( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->scale.x = 1.0f ;
		w->scale.y = 1.0f ;
		w->pos.x = net_rooms_page_no_x[w->char_side] ;
		w->pos.y = 25.0f ;
		net_blink_init( w ) ;
	case 1 :
		if( w->char_side <= net_room_last_page && net_routine_2 == 3 ) w->disp_flag = 0 ;
		else w->disp_flag = 1 ;
		break ;
	}
}
