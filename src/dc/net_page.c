/* The network game's pages: the choice of what to do on the network, the pages of a player's
   ranking and money, and the mark of a modem's connection. */
#include "dc.h"
#include "net_wk.h"
#include "font.h"

extern void net_wk_nop( PLAYER_WORK *w ) ;
extern void net_mode_name_set( Sint8 no, Float x, Float y ) ;	/* the mode's name put up */
extern void net_blink_init( PLAYER_WORK *w ) ;
extern void net_blink( PLAYER_WORK *w ) ;
extern void net_flash( PLAYER_WORK *w ) ;
extern void net_sel_move( Sint8 *p, int a, int b ) ;	/* a choice moved by the keys */
extern void net_bg_set( void ) ;
extern Sint16 net_trg_ck( int key ) ;
extern void net_se_req( int a, int b ) ;
extern Sint32 net_start_exit_ck( void ) ;
extern void net_draw_words_set( void ) ;
extern void net_mdm_mark( PLAYER_WORK *w ) ;
extern int sprintf( char *s, const char *format, ... ) ;
extern unsigned long strlen( const char *s ) ;

extern Uint8 net_mes_state ;
extern Uint8 net_routine_0 ;
extern Uint8 net_routine_1 ;
extern Uint8 net_sel_done ;
extern char net_my_handle[18] ;
extern Uint32 net_my_money ;	/* the player's money */
extern Uint8 net_my_rank ;
extern Uint32 net_my_place ;	/* the player's place in the ranking */
extern Uint32 net_ranked_cnt ;	/* the players ranked */
extern Uint16 net_my_win ;
extern Uint16 net_my_lose ;
extern Uint16 net_room_people[10] ;
extern Uint16 net_lobby_people[10] ;
extern Sint8 net_menu3_state ;
extern Sint8 net_page_sel[3] ;
extern Uint16 net_req_cnt ;
extern char net_srv_lines[2][64] ;
extern Uint8 net_list_pages ;

void net_mdm_mark_set( void ) ;
static void net_srv_lines_disp( PLAYER_WORK *w ) ;
static void net_my_place_disp( PLAYER_WORK *w ) ;
static void net_my_money_disp( PLAYER_WORK *w ) ;
static void net_page_sel_cursor( PLAYER_WORK *w ) ;
static void net_page_cursor( PLAYER_WORK *w ) ;
void net_page_choice_set( Sint8 no ) ;

Sint32 net_mdm_mark_on = 0 ;	/* the modem's mark is up */
Float net_srv_lines_pos[4] = { 165.0f, 327.0f, 305.0f, 327.0f } ;	/* the places of the two lines of a message */
Float net_rank_x = 310.0f ;	/* the ranking's x */

/* the choice of what to do on the network: the choice made, or -1 until it is */
Sint32 net_page_sel_main( NET_FILE *file )
{
	PLAYER_WORK *w ;

	switch( file->routine_0 ){
	case 0 :
		file->routine_0 ++ ;
		net_bg_set() ;
		net_wk_set( 1, 147, net_wk_nop ) ;
		net_wk_set( 1, 179, net_wk_nop ) ;
		net_wk_set( 1, 15, net_my_money_disp ) ;
		if( net_list_pages ) net_wk_set( 1, 146, net_srv_lines_disp ) ;
		w = net_wk_set( 1, 26, net_page_sel_cursor ) ;
		w->type = 0 ;
		w->ef_w = (PLAYER_WORK *)file ;
		net_mdm_mark_set() ;
		break ;
	case 1 :
		if( net_start_exit_ck() == 0 ){
			if( net_list_pages == 0 ) net_sel_move( &net_page_sel[0], 3, SEL_UD_STOP ) ;
			else net_sel_move( &net_page_sel[0], 4, SEL_UD_STOP ) ;
			file->sel_no = net_page_sel[0] ;
			if( net_trg_ck( 0x1010 ) ){
				file->routine_0 ++ ;
				file->mes_no = 1 ;
				file->timer = 16 ;
				net_se_req( 0, NET_SE_DECIDE ) ;
			}
		}
		break ;
	case 2 :
		file->timer -- ;
		if( file->timer < 0 ) return net_page_sel[0] ;
		break ;
	}
	return -1 ;
}

/* the two lines of a message from the network */
static void net_srv_lines_disp( PLAYER_WORK *w )
{
	Uint8 len ;

	font_col_set( FONT_WHITE ) ;
	font_zoom_set( 1.0f, 1.0f ) ;
	len = strlen( net_srv_lines[0] ) ;
	font_print( net_srv_lines_pos[0] - len * 12 / 2, 327.0f, 858.0f, net_srv_lines[0] ) ;
	font_print( net_srv_lines_pos[2], net_srv_lines_pos[3], 858.0f, net_srv_lines[1] ) ;
}

/* the page of the player's ranking */
void net_rank_page_set( void )
{
	PLAYER_WORK *w ;

	net_bg_set() ;
	net_wk_set( 1, 12, net_my_place_disp ) ;
	net_wk_set( 1, 13, net_wk_nop ) ;
	net_wk_set( 1, 158, net_wk_nop ) ;
	net_wk_set( 1, 15, net_my_money_disp ) ;
	w = net_wk_set( 1, 26, net_page_cursor ) ;
	w->type = 1 ;
	w->ef_w = (PLAYER_WORK *)&net_page_sel[1] ;
	net_mode_name_set( net_my_rank, 232.0f, 192.0f ) ;
	net_draw_words_set() ;
	net_mdm_mark_set() ;
}

/* the page of the player's battles */
void net_battle_page_set( void )
{
	PLAYER_WORK *w ;

	net_bg_set() ;
	net_wk_set( 1, 12, net_my_place_disp ) ;
	net_wk_set( 1, 14, net_wk_nop ) ;
	net_wk_set( 1, 159, net_wk_nop ) ;
	net_wk_set( 1, 15, net_my_money_disp ) ;
	w = net_wk_set( 1, 26, net_page_cursor ) ;
	w->type = 2 ;
	w->ef_w = (PLAYER_WORK *)&net_page_sel[2] ;
	if( net_my_win + net_my_lose >= 50 ) net_wk_set( 1, 21, net_wk_nop ) ;
	else net_page_choice_set( 2 ) ;
	net_page_choice_set( 1 ) ;
	net_mode_name_set( net_my_rank, 232.0f, 192.0f ) ;
	net_mdm_mark_set() ;
}

/* the player's name, place in the ranking and, in the tournament, the people in it */
static void net_my_place_disp( PLAYER_WORK *w )
{
	char str[48] ;

	font_col_set( FONT_WHITE ) ;
	font_print( 322.0f, 50.0f, 858.0f, net_my_handle ) ;
	font_col_set( FONT_WHITE ) ;
	sprintf( str, "%8uˆÊ^%8ul’†", net_my_place, net_ranked_cnt ) ;
	font_print( net_rank_x, 78.0f, 858.0f, str ) ;
	if( net_routine_1 == 1 ){
		font_col_set( FONT_WHITE ) ;
		sprintf( str, "%4dl", net_room_people[0] ) ;
		font_print( 479.0f, 370.0f, 858.0f, str ) ;
	}
}

/* the player's money */
static void net_my_money_disp( PLAYER_WORK *w )
{
	char str[32] ;
	Uint32 money ;

	font_col_set( FONT_WHITE ) ;
	money = net_my_money > 99999999 ? 99999999 : net_my_money ;
	sprintf( str, "%8u‰~", money ) ;
	font_print( 430.0f, 405.0f, 858.0f, str ) ;
}

/* the cursor of the network's choice */
static void net_page_sel_cursor( PLAYER_WORK *w )
{
	static const Float pos_tbl[5] = { 101.0f, 51.0f, 1.0f, -49.0f, -99.0f } ;
	NET_FILE *file = (NET_FILE *)w->ef_w ;

	switch( w->routine_1 ){
	case 0 :
		w->routine_1 ++ ;
		w->pos.x = -154.0f ;
		net_blink_init( w ) ;
	case 1 :
	case 2 :
		w->pos.y = pos_tbl[file->sel_no] ;
		if( file->mes_no ){
			w->routine_1 = 3 ;
			net_blink_init( w ) ;
		}
		else net_blink( w ) ;
		break ;
	case 3 :
		net_flash( w ) ;
		break ;
	}
}

/* the cursor of a page's choice */
static void net_page_cursor( PLAYER_WORK *w )
{
	static const Float pos_tbl[3][5] = {
		{ 101.0f, 51.0f, 1.0f, -49.0f, -99.0f },
		{ 75.0f, 25.0f, -25.0f, -75.0f, -125.0f },
		{ 101.0f, 51.0f, 1.0f, -49.0f, -99.0f },
	} ;
	Uint8 *no = (Uint8 *)w->ef_w ;

	w->pos.y = pos_tbl[w->type][*no] ;
	if( !net_menu3_state && net_mes_state == 0 ){
		if( w->routine_1 < 3 && net_sel_done ){
			w->routine_1 = 3 ;
			net_blink_init( w ) ;
		}
	}
	switch( w->routine_1 ){
	case 0 :
		w->routine_1 ++ ;
		w->pos.x = -154.0f ;
		net_blink_init( w ) ;
	case 1 :
	case 2 :
		net_blink( w ) ;
		break ;
	case 3 :
		net_flash( w ) ;
		break ;
	}
}

/* a choice of the page shown only while it can be made */
static void net_page_choice( PLAYER_WORK *w )
{
	static const Float pos_tbl[6] = { 250.0f, -107.0f, 260.0f, 50.0f, 260.0f, 0.0f } ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
	case 1 :
		switch( w->char_side ){
		case 0 :
			if( net_routine_1 == 3 ){
				if( net_req_cnt > 1 ) w->disp_flag = 1 ;
				else w->disp_flag = 0 ;
			}
			else if( net_req_cnt ) w->disp_flag = 1 ;
			else w->disp_flag = 0 ;
			break ;
		case 1 :
		case 2 :
			if( net_lobby_people[w->char_side] ) w->disp_flag = 1 ;	/* char_side: here the work's own number */
			else w->disp_flag = 0 ;
			break ;
		}
		w->pos.x = pos_tbl[w->char_side * 2] ;
		w->pos.y = pos_tbl[w->char_side * 2 + 1] ;
		w->pos.z = 2.0f ;
		break ;
	}
}

void net_page_choice_set( Sint8 no )
{
	PLAYER_WORK *w ;

	w = net_wk_set( 1, 177, net_page_choice ) ;
	w->char_side = no ;
	w->disp_flag = 0 ;
}

/* the mark of the modem's connection, put up on the modem */
void net_mdm_mark_set( void )
{
	PLAYER_WORK *w ;

	if( net_routine_0 != 3 ) return ;
	w = net_wk_set( 1, 43, net_mdm_mark ) ;
	w->routine_0 = 0 ;
	w->routine_1 = 0 ;
	w->disp_flag = 0 ;
	w->obj_flag |= OBJ_TRNSL ;
	net_mdm_mark_on = 1 ;
}

void net_mdm_mark_off( void )
{
	net_mdm_mark_on = 0 ;
}
