/* The marks shown while the server searches for a rival or the rivals choose: the word over the
   page, and the cursor on the choice to stop. */
#include "dc.h"
#include "net_wk.h"
#include "font.h"

extern void tk_eff_dummy( PLAYER_WORK *w ) ;
extern void tk_eff_release( PLAYER_WORK *w ) ;
extern void net_blink_init( PLAYER_WORK *w ) ;
extern void net_blink( PLAYER_WORK *w ) ;
extern void net_flash( PLAYER_WORK *w ) ;
extern void tk_bg_set( void ) ;
extern void net_mdm_mark_set( void ) ;

extern Sint8 net_mes_ans ;	/* the server's answer to the search */
extern Uint8 net_mes_state ;
extern Uint16 net_lobby_people[10] ;	/* [0] the people in the tournament's lobby */
extern Sint8 net_stop_sel ;	/* the choice to stop: 0 not shown, 2 taken */

Float net_search_cursor_x[2] = { -110.0f, 110.0f } ;	/* the cursor's x on each choice */

/* the word over the page: searching, or choosing once there are rivals */
void net_search_word( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->disp_flag = 0 ;
		w->pos.z = 7.0f ;
		w->timer0 = 32 ;
	case 1 :
		if( -- w->timer0 ) break ;
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
	case 2 :
		if( w->char_side == 0 ){
			if( net_lobby_people[w->type] <= 1 ){
				font_col_set( FONT_CYAN ) ;
				font_print( 284.0f, 276.0f, 2.0f, "ŒŸõ’†" ) ;
			}
			else {
				font_col_set( 24 ) ;
				font_print( 284.0f, 276.0f, 2.0f, "‘I‘ð’†" ) ;
			}
		}
		if( net_mes_ans == 12 ) tk_eff_release( w ) ;
		break ;
	}
}

/* the cursor on the choice to stop the search */
void net_search_cursor( PLAYER_WORK *w )
{
	Uint8 *no = ( Uint8 * )w->ef_w ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->disp_flag = 0 ;
		w->obj_flag |= OBJ_SCALE ;
		w->scale.x = 1.3f ;
		w->scale.y = 1.0f ;
		w->scale.z = 1.0f ;
		w->pos.x = net_search_cursor_x[*no] ;
		w->pos.y = -130.0f ;
		w->pos.z = 7.0f ;
		w->timer0 = 32 ;
	case 1 :
		if( -- w->timer0 ) break ;
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
	case 2 :
		if( net_mes_ans == 12 ){
			tk_eff_release( w ) ;
			break ;
		}
		w->pos.x = net_search_cursor_x[*no] ;
		net_blink( w ) ;
		if( net_stop_sel ){
			w->routine_0 ++ ;
			net_blink_init( w ) ;
		}
		break ;
	case 3 :
		net_flash( w ) ;
		if( net_stop_sel == 0 ){
			w->routine_0 -- ;
			net_blink_init( w ) ;
			break ;
		}
		if( net_stop_sel != 2 ) break ;
		w->routine_0 ++ ;
	default :
		net_flash( w ) ;
		if( net_mes_ans == w->char_side ) tk_eff_release( w ) ;	/* char_side: here the work's own number */
		break ;
	}
}

/* the page's frame, by the search */
void net_search_frame( Sint8 mode )
{
	PLAYER_WORK *w ;

	switch( mode ){
	case 0 :
		break ;
	case 1 :
		w = tk_eff_set( 1, 29, tk_eff_dummy ) ;
		break ;
	case 2 :
		w = tk_eff_set( 1, 30, tk_eff_dummy ) ;
		break ;
	}
}

/* the page put up while the server searches */
void net_search_set( int mode, Uint8 *p )
{
	PLAYER_WORK *w ;

	net_mes_ans = -1 ;
	net_mes_state = 1 ;
	tk_bg_set() ;
	net_search_frame( mode ) ;
	tk_disp_dialog( 12 ) ;
	w = tk_eff_set( 1, 55, net_search_word ) ;
	w->ef_w = ( PLAYER_WORK * )p ;
	w->type = mode ;
	w->char_side = 0 ;
	w = tk_eff_set( 1, 0xaa, net_search_word ) ;
	w->ef_w = ( PLAYER_WORK * )p ;
	w->type = mode ;
	w->char_side = 1 ;
	w = tk_eff_set( 1, 27, net_search_cursor ) ;
	w->ef_w = ( PLAYER_WORK * )p ;
	net_mdm_mark_set() ;
}
