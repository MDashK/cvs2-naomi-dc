/* The works of a chosen room's page: its name and the people in it, the cursor, the panel slid in
   and out with its own cursor, the arrows of the help and the mark of the entry. */
#include "dc.h"
#include "font.h"

extern void net_wk_obj_set( PLAYER_WORK *w, Sint16 no ) ;	/* the model drawn */
extern void net_blink_init( PLAYER_WORK *w ) ;
extern void net_blink( PLAYER_WORK *w ) ;
extern void net_flash( PLAYER_WORK *w ) ;
extern int sprintf( char *s, const char *format, ... ) ;

Uint8 net_panel_in ;	/* the panel is in */
static Float net_panel_x ;	/* the panel's x */
extern Uint8 net_routine_1 ;
extern Sint8 net_cursor ;	/* the choice under the cursor */
extern Sint8 net_panel_sel ;	/* the panel's choice */
extern Uint8 net_sel_done ;
extern Uint8 net_entry_state ;	/* the entry's state */
extern Uint8 net_tour_entered ;
extern Sint16 net_help_no ;	/* the help shown */
extern Sint8 net_room_sel ;	/* the room chosen, on the page */
extern Uint8 net_choice_done ;

Float net_room_cursor_pos[3][3] = {	/* the cursor's place and width on each choice */
	{ -140.0f, -105.0f, 1.0f }, { 170.0f, 100.0f, 1.0f }, { 115.0f, -105.0f, 0.8f },
} ;
Float net_panel_cursor_pos[3][3] = {	/* the panel's cursor on each of its choices */
	{ -198.0f, -109.0f, 1.0f }, { -77.0f, -109.0f, 1.0f }, { -77.0f, -109.0f, 1.0f },
} ;

/* the room's name and the people in it */
void net_room_name_disp( PLAYER_WORK *w )
{
	char str[16] ;
	VEC3 pos[3] = {
		{ 250.0f, 40.0f, 858.0f }, { 433.0f, 40.0f, 858.0f }, { 460.0f, 40.0f, 858.0f },
	} ;

	font_scale_set( 0.75f ) ;
	font_col_set( FONT_WHITE ) ;
	font_print( pos[0].x, pos[0].y, pos[0].z, net_room_list[net_room_sel].name ) ;
	font_col_set( FONT_YELLOW ) ;
	sprintf( str, "%3d", net_room_list[net_room_sel].people ) ;
	font_print( pos[1].x, pos[1].y, pos[1].z, str ) ;
	font_col_set( FONT_WHITE ) ;
	font_print( pos[2].x, pos[2].y, pos[2].z, "l" ) ;
	font_scale_set( 1.0f ) ;
}

/* the cursor */
void net_vs_room01_mv( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->obj_flag |= OBJ_SCALE ;
		w->scale.y = w->scale.z = 1.0f ;
		net_blink_init( w ) ;
	case 1 :
		w->pos.x = net_room_cursor_pos[net_cursor][0] ;
		w->pos.y = net_room_cursor_pos[net_cursor][1] ;
		w->scale.x = net_room_cursor_pos[net_cursor][2] ;
		if( net_sel_done ){
			w->routine_0 ++ ;
			net_blink_init( w ) ;
		}
		else net_blink( w ) ;
		break ;
	case 2 :
		net_flash( w ) ;
		if( net_sel_done == 0 ){
			w->routine_0 = 0 ;
			w->disp_flag = 1 ;
		}
		break ;
	}
}

/* the panel, slid in on the lobby's menu and out again */
void net_panel( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->disp_flag = 0 ;
		w->routine_0 ++ ;
		w->pos.x = -280.0f ;
		w->pos.y = 0.0f ;
	case 1 :
		if( net_routine_1 == 3 ){
			w->routine_0 ++ ;
			w->disp_flag = 1 ;
		}
		break ;
	case 2 :
		w->pos.x += 280.0f / 30.0f ;
		if( w->pos.x >= 0.0f ){
			w->pos.x = 0.0f ;
			net_panel_in = 1 ;
			w->routine_0 ++ ;
		}
	case 3 :
		if( net_routine_1 == 11 ){
			w->routine_0 = 4 ;
			net_panel_in = 0 ;
		}
		break ;
	case 4 :
		w->pos.x -= 280.0f / 30.0f ;
		if( w->pos.x <= -280.0f ){
			w->pos.x = -280.0f ;
			net_panel_in = 0 ;
			w->routine_0 = 0 ;
		}
		if( net_routine_1 == 3 ){
			w->disp_flag = 1 ;
			w->routine_0 = 2 ;
		}
		break ;
	}
	net_panel_x = w->pos.x ;
}

/* the panel's cursor, moved with the panel */
void net_vs_room03_mv( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->obj_flag |= OBJ_SCALE ;
		w->disp_flag = 0 ;
		w->pos.x = net_panel_cursor_pos[net_panel_sel][0] ;
		w->pos.y = net_panel_cursor_pos[net_panel_sel][1] ;
		w->pos.z = 1.7f ;
		w->scale.x = 0.8f ;
		w->scale.y = 1.0f ;
		w->scale.z = 1.0f ;
		net_blink_init( w ) ;
	case 1 :
		if( net_panel_in == 1 ){
			w->disp_flag = 1 ;
			w->routine_0 ++ ;
			w->pos.x = *net_panel_cursor_pos[net_panel_sel] ;	/* the row's first, its x */
		}
		break ;
	case 2 :
		if( net_choice_done ){
			w->routine_0 ++ ;
			net_blink_init( w ) ;
		}
		else {
			net_blink( w ) ;
			w->pos.x = net_panel_cursor_pos[net_panel_sel][0] ;
			break ;
		}
		break ;
	case 3 :
		net_flash( w ) ;
		if( net_panel_in == 0 ) w->routine_0 = 0 ;
		else {
			w->disp_flag = 1 ;
			w->pos.x = net_panel_cursor_pos[net_panel_sel][0] ;
		}
		break ;
	default :
		return ;
		break ;
	}
	w->pos.x = net_panel_cursor_pos[net_panel_sel][0] ;
	w->pos.x += net_panel_x ;
}

/* an arrow of the help, its model changed with the help shown */
void net_help_arrow( PLAYER_WORK *w )
{
	Sint16 no ;

	if( w->dir == 0 ) no = 68 ;
	else no = 176 ;
	switch( w->type ){
	case 0 :
		break ;
	case 1 :
		if( 0 ) ;	/* left out of the build */
		if( net_tour_entered == 0 ){
			w->disp_flag = 0 ;
			return ;
		}
		w->disp_flag = 1 ;
		break ;
	default :
		return ;
		break ;
	}
	if( net_help_no != w->char_side ){
		if( 1 ) w->char_side = net_help_no ;	/* char_side: here the work's own number */
		else w->char_side = net_help_no ;	/* left out of the build */
		net_wk_obj_set( w, no - ( net_help_no ? 1 : 0 ) ) ;
	}
}

/* the mark of the entry, shown while it is made */
void net_entry_mark( PLAYER_WORK *w )
{
	if( net_entry_state != 1 ){
		w->disp_flag = 0 ;
		w->routine_0 = 0 ;
	}
	else w->disp_flag = 1 ;
}
