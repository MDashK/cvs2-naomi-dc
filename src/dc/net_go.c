/* The menu of two that network_rules_and_regulation asks before the connection, the question that makes sure of the
   first, and its cursor. */
#include "dc.h"
#include "net_wk.h"

extern void tk_eff_dummy( PLAYER_WORK *w ) ;
extern void net_blink_init( PLAYER_WORK *w ) ;
extern void net_blink( PLAYER_WORK *w ) ;
extern void net_flash( PLAYER_WORK *w ) ;
extern Sint8 net_sel_move( Uint8 *p, Uint8 a, int b ) ;	/* a choice moved by the keys */
extern void tk_bg_set( void ) ;
extern Sint16 net_trg_ck( int key ) ;
extern void Sound_Heart_SYSTEM( int a, int b ) ;

extern Uint8 net_mes_decided ;

void net_go_cursor( PLAYER_WORK *w ) ;

/* network_rules_and_regulation's menu of two: 1 or 2 once chosen, 0 until then */
Sint16 net_go_menu( NET_ASK *ask )
{
	PLAYER_WORK *w ;

	switch( ask->step ){
	case 0 :
		if( !ask->step2 ){
			ask->step2 ++ ;
			tk_bg_set() ;
			tk_eff_set( 0, 12, tk_eff_dummy ) ;
			w = tk_eff_set( 0, 28, tk_eff_dummy ) ;
			w->pos.x = -15.25f ;
			w->pos.y = 27.0f ;
			w->pos.z = 0.1f ;
			w = tk_eff_set( 0, 29, tk_eff_dummy ) ;
			w->pos.z = 0.1f ;
			ask->fade_timer = 60 ;
			fade_set( -1, 60, 0 ) ;
		}
		if( -- ask->fade_timer ) break ;
		ask->step ++ ;
		ask->step2 = 0 ;
		ask->sel2 = 1 ;
		w = tk_eff_set( 0, 26, net_go_cursor ) ;
		w->char_side = 2 ;	/* char_side: here the work's own number */
		w->ef_w = ( PLAYER_WORK * )ask ;
		break ;
	case 1 :
		switch( ask->step2 ){
		case 0 :
			if( net_trg_ck( 0x1010 ) ){
				ask->step2 ++ ;
				ask->decided = 1 ;
				ask->timer = 16 ;
				Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			}
			else if( net_trg_ck( KEY_MK ) ){
				if( !ask->sel2 ) Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
				ask->sel2 = 1 ;
			}
			else net_sel_move( &ask->sel2, 1, SEL_LR_STOP ) ;
			break ;
		case 1 :
			ask->timer -- ;
			if( ask->timer >= 0 ) break ;
			if( ask->sel2 ) ask->step = 3 ;
			else ask->step ++ ;
			ask->step2 = 0 ;
			ask->decided = 0 ;
			break ;
		}
		break ;
	case 2 :
		switch( ask->step2 ){
		case 0 :
			ask->step2 ++ ;
			ask->sel = 1 ;
			ask->timer = 32 ;
			tk_disp_dialog2( 27, &ask->sel ) ;
			break ;
		case 1 :
			ask->timer -- ;
			if( ask->timer < 0 ) ask->step2 ++ ;
			break ;
		case 2 :
			net_sel_move( &ask->sel, 1, SEL_UD_STOP ) ;
			if( net_trg_ck( 0x1010 ) ){
				net_mes_decided = 1 ;
				ask->step2 ++ ;
				ask->timer = 16 ;
				Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			}
			else if( net_trg_ck( KEY_MK ) ){
				ask->step = 1 ;
				ask->step2 = 0 ;
				net_mes_answer( 27 ) ;
				Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			}
			break ;
		case 3 :
			ask->timer -- ;
			if( ask->timer < 0 ){
				ask->step2 ++ ;
				ask->timer = 12 ;
				net_mes_answer( 27 ) ;
			}
		case 4 :
			ask->timer -- ;
			if( ask->timer >= 0 ) break ;
			if( !ask->sel ){
				ask->step ++ ;
				ask->step2 = 0 ;
				ask->step3 = 0 ;
			}
			else {
				ask->step = 1 ;
				ask->step2 = 0 ;
			}
			break ;
		}
		break ;
	case 3 :
		switch( ask->step2 ){
		case 0 :
			ask->step2 ++ ;
			if( !ask->sel2 ) fade_set( 0xff000000, 40, 1 ) ;
			else fade_set( -1, 40, 1 ) ;
			ask->fade_timer = 40 ;
		case 1 :
			if( -- ask->fade_timer == 0 ) ask->step2 ++ ;
			break ;
		case 2 :
			return ask->sel2 + 1 ;
		}
		break ;
	}
	return 0 ;
}

/* its cursor */
void net_go_cursor( PLAYER_WORK *w )
{
	NET_ASK *ask = ( NET_ASK * )w->ef_w ;

	if( w->char_side != 2 ) return ;
	if( !ask->sel2 ) w->pos.x = -128.0f ;
	else w->pos.x = 128.0f ;
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->pos.y = -176.0f ;
		w->pos.z = 0.05f ;
		break ;
	case 1 :
		switch( w->routine_1 ){
		case 0 :
			net_blink( w ) ;
			if( ask->decided ){
				w->routine_1 ++ ;
				net_blink_init( w ) ;
			}
			break ;
		case 1 :
			net_flash( w ) ;
			if( !ask->decided ){
				w->routine_1 = 0 ;
				net_blink_init( w ) ;
			}
			break ;
		}
		break ;
	}
}
