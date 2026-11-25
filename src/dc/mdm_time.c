/* The mark of the modem's connection: after a while on the line, the time connected faded in. */
#include "dc.h"
#include "font.h"

extern void net_wk_free( PLAYER_WORK *w ) ;
extern int sprintf( char *s, const char *format, ... ) ;

extern Sint8 net_menu3_state ;
extern Sint32 net_frames_on ;	/* the frames connected */
extern Sint32 net_mdm_mark_on ;

/* the time connected, in hours, minutes and seconds */
static void net_mdm_time_disp( Float a )
{
	char str[32] ;
	int h, m, s ;
	int t ;
	int n ;
	int len ;

	h = net_frames_on / 216000 ;
	if( h > 9999 ) h = 9999 ;
	t = net_frames_on % 216000 ;
	m = t / 3600 ;
	t %= 3600 ;
	s = t / 60 ;
	sprintf( &str[0], "%4d:%02d:%02d", h, m, s ) ;
	for( n = 1 ; n < 4 ; n ++ ){
		h /= 10 ;
		if( h < 1 ) break ;
	}
	len = n + 6 ;
	font_zoom_set( 1.0f, 1.0f ) ;
	font_col_set( FONT_WHITE ) ;
	font_trnsl_set( a ) ;
	font_print( 46.0f - ( 10 - len ) * 12.0f / 2.0f, 434.0f, 754.0f, &str[0] ) ;
	font_trnsl_set( 1.0f ) ;
}

/* the mark's work: it waits for the line to be quiet, fades the time in, and out again */
void net_mdm_mark( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		switch( w->routine_1 ){
		case 0 :
			w->routine_1 ++ ;
			w->timer0 = 120 ;
			break ;
		case 1 :
			if( net_menu3_state == 0 ){
				if( -- w->timer0 == 0 ){
					w->routine_0 = 1 ;
					w->routine_1 = 0 ;
					break ;
				}
				if( net_pad[0].on == 0 ) break ;
			}
			w->routine_1 = 0 ;
			break ;
		}
		break ;
	case 1 :
		switch( w->routine_1 ){
		case 0 :
			w->routine_1 ++ ;
			w->timer0 = 16 ;
			w->disp_flag = 1 ;
		case 1 :
			if( -- w->timer0 == 0 ) w->routine_1 ++ ;
			w->col.a = 1.0f - w->timer0 * 0.0625f ;
			net_mdm_time_disp( w->col.a ) ;
			break ;
		case 2 :
			if( net_menu3_state != 0 ){
				w->routine_0 = 0 ;
				w->routine_1 = 0 ;
				w->disp_flag = 0 ;
				w->col.a = 0.0f ;
				net_mdm_time_disp( w->col.a ) ;
				break ;
			}
			else if( net_pad[0].on ){
				w->routine_0 = 2 ;
				w->routine_1 = 0 ;
			}
			net_mdm_time_disp( 1.0f ) ;
			break ;
		}
		break ;
	case 2 :
		switch( w->routine_1 ){
		case 0 :
			w->routine_1 ++ ;
			w->timer0 = 16 ;
		case 1 :
			if( -- w->timer0 == 0 ) w->routine_1 ++ ;
			w->col.a = w->timer0 * 0.0625f ;
			net_mdm_time_disp( w->col.a ) ;
			break ;
		case 2 :
			w->routine_0 = 0 ;
			w->routine_1 = 0 ;
			w->disp_flag = 0 ;
			break ;
		}
		break ;
	}
	if( net_mdm_mark_on == 0 ) net_wk_free( w ) ;
}
