/* A chosen room's page put up, with the two arrows of its help. */
#include "dc.h"
#include "net_wk.h"

extern void tk_eff_dummy( PLAYER_WORK *w ) ;
extern void tk_bg_set( void ) ;
extern void net_page_choice_set( Sint8 no ) ;
extern void net_mdm_mark_set( void ) ;
extern void net_room_name_disp( PLAYER_WORK *w ) ;
extern void net_vs_room01_mv( PLAYER_WORK *w ) ;
extern void net_panel( PLAYER_WORK *w ) ;
extern void net_vs_room03_mv( PLAYER_WORK *w ) ;
extern void net_help_arrow( PLAYER_WORK *w ) ;
extern void net_entry_mark( PLAYER_WORK *w ) ;

extern Uint8 net_panel_in ;
extern Sint16 net_help_no ;	/* the help shown */

void net_help_arrows_set( Uint8 flag ) ;

/* the help page put up */
void net_room_help_set( void )
{
	PLAYER_WORK *w ;

	tk_bg_set() ;
	tk_eff_set( 1, 17, net_room_name_disp ) ;
	tk_eff_set( 1, 161, tk_eff_dummy ) ;
	tk_eff_set( 1, 26, net_vs_room01_mv ) ;
	tk_eff_set( 1, 54, net_panel ) ;
	tk_eff_set( 1, 169, net_panel ) ;
	tk_eff_set( 1, 184, net_vs_room03_mv ) ;
	w = tk_eff_set( 1, 142, net_entry_mark ) ;
	w->disp_flag = 0 ;
	net_help_arrows_set( 0 ) ;
	net_page_choice_set( 0 ) ;
	net_mdm_mark_set() ;
	disp_1line_set( 0 ) ;
	net_panel_in = 0 ;
}

/* the two arrows, hidden and lower down when flag is set */
void net_help_arrows_set( Uint8 flag )
{
	PLAYER_WORK *w ;

	w = tk_eff_set( 1, 68 - ( net_help_no ? 1 : 0 ), net_help_arrow ) ;
	w->char_side = net_help_no ;	/* char_side: here the work's own number */
	w->type = flag ;
	w->dir = 0 ;
	if( flag ){
		w->disp_flag = 0 ;
		w->pos.y = -40.0f ;
	}
	w = tk_eff_set( 1, 176 - ( net_help_no ? 1 : 0 ), net_help_arrow ) ;
	w->char_side = net_help_no ;
	w->type = flag ;
	w->dir = 1 ;
	if( flag ){
		w->disp_flag = 0 ;
		w->pos.y = -40.0f ;
	}
}
