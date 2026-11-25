/* The tournament's lobby: its pages put up, the counts of the players in the lobby and in the
   tournament, the entry members, the draw with each player's place and round, and the time left to
   enter. */
#include "dc.h"
#include "net_wk.h"
#include "font.h"

extern void net_wk_nop( PLAYER_WORK *w ) ;
extern void net_wk_obj_set( PLAYER_WORK *w, Sint16 no ) ;	/* the model drawn */
extern void net_wk_free( PLAYER_WORK *w ) ;
extern void net_blink_init( PLAYER_WORK *w ) ;
extern void net_blink( PLAYER_WORK *w ) ;
extern void net_flash( PLAYER_WORK *w ) ;
extern void net_bg_set( void ) ;
extern void net_mdm_mark_set( void ) ;
extern void net_help_arrows_set( Uint8 flag ) ;
extern Uint8 net_draw_kinds( void ) ;
extern void net_text_put( Float x, Float y, Float z, char *str ) ;
extern void font_zoom_set( Float x, Float y ) ;	/* the letters' scale, times the font's own */
extern int sprintf( char *s, const char *format, ... ) ;
extern unsigned long strlen( const char *s ) ;

extern Uint8 net_routine_1 ;
extern Uint8 net_routine_2 ;
extern Uint8 net_kbd_open ;
extern Sint8 net_cursor ;	/* the choice under the cursor */
extern Uint8 net_sel_done ;
extern Uint8 net_entry_state ;	/* the entry's state */
extern Uint8 net_tour_entered ;
extern Uint8 net_draw_made ;
extern Uint8 net_draw_on ;
extern Uint16 net_sec_left ;
extern char net_lobby_mes[128] ;
extern char net_tour_text[128] ;
extern char net_entry_text[128] ;
extern Uint8 net_entry_now ;
extern Uint8 net_entry_cnt ;	/* the entries */
extern Uint8 net_draw_block ;
extern Uint8 net_draw_round ;
extern Uint8 net_draw_place_cnt ;
extern NET_ENTRY net_my_entry ;	/* our own entry */
extern NET_ENTRY net_entry_list[10] ;
extern NET_ENTRY *net_draw_page_p ;	/* the draw's page shown */
extern Uint16 net_room_people[10] ;
extern Sint8 net_menu3_state ;

Float unk_8C1C1494[4] = { 0.0f, 1.0f, 1.0f, -120.0f } ;

char *net_entry_mes[4] = { "エントリーメンバー", "開催準備中", "しばらく", "お待ちください" } ;

void net_lobby_pict( PLAYER_WORK *w ) ;
void net_tour_cursor( PLAYER_WORK *w ) ;
void net_tour_words( PLAYER_WORK *w ) ;
void net_draw_mark( PLAYER_WORK *w ) ;
void net_entry_time_set( void ) ;

/* the tournament's lobby put up */
void net_tour_lobby_set( void )
{
	PLAYER_WORK *w ;

	net_bg_set() ;
	net_wk_set( 1, 31, net_wk_nop ) ;
	net_wk_set( 1, 0xa5, net_wk_nop ) ;
	if( ( w = net_wk_set( 1, 0, net_lobby_pict ) ) != 0 ) w->type = 3 ;
	if( ( w = net_wk_set( 1, 0, net_tour_words ) ) != 0 ) w->type = 1 ;
	if( ( w = net_wk_set( 1, 27, net_tour_cursor ) ) != 0 ) w->type = 0 ;
	net_mdm_mark_set() ;
	net_entry_time_set() ;
}

/* the page of the tournament's entry put up */
void net_tour_entry_set( void )
{
	PLAYER_WORK *w ;

	net_bg_set() ;
	if( ( w = net_wk_set( 1, 32, net_lobby_pict ) ) != 0 ){
		w->disp_flag = 1 ;
		w->type = 1 ;
	}
	if( ( w = net_wk_set( 1, 0xa6, net_lobby_pict ) ) != 0 ){
		w->disp_flag = 1 ;
		w->type = 1 ;
	}
	if( ( w = net_wk_set( 1, 33, net_lobby_pict ) ) != 0 ){
		w->disp_flag = 0 ;
		w->type = 2 ;
	}
	if( ( w = net_wk_set( 1, 0xa7, net_lobby_pict ) ) != 0 ){
		w->disp_flag = 0 ;
		w->type = 2 ;
	}
	net_help_arrows_set( 1 ) ;
	if( ( w = net_wk_set( 1, 0, net_lobby_pict ) ) != 0 ) w->type = 3 ;
	if( ( w = net_wk_set( 1, 0, net_tour_words ) ) != 0 ) w->type = 2 ;
	if( ( w = net_wk_set( 1, 34, net_lobby_pict ) ) != 0 ) w->type = 4 ;
	if( ( w = net_wk_set( 1, 27, net_tour_cursor ) ) != 0 ) w->type = 1 ;
	net_mdm_mark_set() ;
	net_entry_time_set() ;
}

/* the page of the tournament's draw put up */
void net_tour_draw_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	net_bg_set() ;
	if( ( w = net_wk_set( 1, 32, net_lobby_pict ) ) != 0 ){
		w->disp_flag = 1 ;
		w->type = 1 ;
	}
	if( ( w = net_wk_set( 1, 0xa6, net_lobby_pict ) ) != 0 ){
		w->disp_flag = 1 ;
		w->type = 1 ;
	}
	if( ( w = net_wk_set( 1, 0, net_tour_words ) ) != 0 ) w->type = 2 ;
	if( ( w = net_wk_set( 1, 34, net_lobby_pict ) ) != 0 ) w->type = 4 ;
	if( ( w = net_wk_set( 1, 27, net_tour_cursor ) ) != 0 ) w->type = 1 ;
	for( i = 0 ; i < 2 ; i ++ ){
		if( ( w = net_wk_set( 1, 57, net_draw_mark ) ) != 0 ) w->type = i ;
	}
	net_mdm_mark_set() ;
}

void net_lobby_pict_none( PLAYER_WORK *w ) ;
void net_pict_entry_open( PLAYER_WORK *w ) ;
void net_pict_entry_closed( PLAYER_WORK *w ) ;
void net_entry_members_disp( PLAYER_WORK *w ) ;
void net_pict_draw_made( PLAYER_WORK *w ) ;

/* the lobby's pictures and words, run by kind */
void net_lobby_pict( PLAYER_WORK *w )
{
	static void ( *func_tbl[5] )( PLAYER_WORK *w ) = {
		net_lobby_pict_none, net_pict_entry_open, net_pict_entry_closed, net_entry_members_disp, net_pict_draw_made,
	} ;

	/* a piece's bytes: type which of the routine's pieces (func_tbl); in the draw's, sub_type its part */
	func_tbl[w->type]( w ) ;
}

void net_lobby_pict_none( PLAYER_WORK *w )
{
}

/* a picture shown while the entry is open */
void net_pict_entry_open( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->disp_flag = w->routine_0 = 1 ;
		w->obj_flag |= OBJ_SCALE ;
		w->scale.x = 1.0f ;
		w->scale.y = 1.0f ;
		w->scale.z = 1.0f ;
		w->pos.x = 0.0f ;
		w->pos.y = 0.0f ;
	case 1 :
		if( !net_tour_entered ) w->disp_flag = 1 ;
		else w->disp_flag = 0 ;
		break ;
	case 2 :
	case 3 :
		break ;
	}
}

/* a picture shown once the entry is closed */
void net_pict_entry_closed( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->disp_flag = w->routine_0 = 1 ;
		w->obj_flag |= OBJ_SCALE ;
		w->scale.x = 1.0f ;
		w->scale.y = 1.0f ;
		w->scale.z = 1.0f ;
		w->pos.x = 0.0f ;
		w->pos.y = 0.0f ;
	case 1 :
		if( !net_tour_entered ) w->disp_flag = 0 ;
		else w->disp_flag = 1 ;
		break ;
	case 2 :
	case 3 :
		break ;
	}
}

/* the counts of the entry, the entry members, or the word to wait */
void net_entry_members_disp( PLAYER_WORK *w )
{
	char str[48] ;
	Uint8 col ;
	Float y ;
	int i ;

	w->disp_flag = 0 ;
	if( net_draw_on ){
		net_wk_free( w ) ;
		return ;
	}
	font_scale_set( 0.95f ) ;
	if( net_entry_state != 0 ){
		if( net_tour_entered == 0 ) y = 287.5f ;
		else y = 38.0f ;
		if( net_entry_now > net_entry_cnt / 2 ) col = 17 ;
		else col = 16 ;
		font_col_set( 17 ) ;
		sprintf( str, "   ／%3d", net_entry_cnt ) ;
		font_print( 500.0f, y, 858.0f, str ) ;
		font_col_set( col ) ;
		sprintf( str, "%3d", net_entry_now ) ;
		font_print( 500.0f, y, 858.0f, str ) ;
		if( net_tour_entered ) return ;
		font_zoom_set( 1.0f, 1.0f ) ;
		font_col_set( FONT_GREY ) ;
		for( i = 0 ; i < 8 ; i ++ ){
			if( !net_entry_list[i].place ) continue ;
			sprintf( str, "%3d:%s", net_entry_list[i].place, &net_entry_list[i].handle[0] ) ;
			font_print( 370.0f, 84.0f + ( Float )i * 25.5f, 858.0f, str ) ;
		}
	}
	else {
		font_col_set( FONT_GREY ) ;
		font_zoom_set( 1.0f, 1.0f ) ;
		font_print( 428.0f, 135.0f, 858.0f, net_entry_mes[1] ) ;
		font_print( 440.0f, 165.0f, 858.0f, net_entry_mes[2] ) ;
		font_print( 405.0f, 195.0f, 858.0f, net_entry_mes[3] ) ;
	}
}

/* a picture shown once the draw is made */
void net_pict_draw_made( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->disp_flag = w->routine_0 = 1 ;
		w->obj_flag |= OBJ_SCALE ;
		w->scale.x = 1.0f ;
		w->scale.y = 1.0f ;
		w->scale.z = 1.0f ;
		w->pos.x = 0.0f ;
		w->pos.y = 0.0f ;
	case 1 :
		if( !net_draw_made ) w->disp_flag = 0 ;
		else w->disp_flag = 1 ;
		break ;
	case 2 :
	case 3 :
		break ;
	}
}

void net_lobby_cursor( PLAYER_WORK *w ) ;
void net_entry_cursor( PLAYER_WORK *w ) ;

/* the cursor, run by its page */
void net_tour_cursor( PLAYER_WORK *w )
{
	static void ( *func_tbl[2] )( PLAYER_WORK *w ) = { net_lobby_cursor, net_entry_cursor } ;

	func_tbl[w->type]( w ) ;
}

/* the cursor on the lobby's choices */
void net_lobby_cursor( PLAYER_WORK *w )
{
	static const Float pos_tbl[9] = {	/* x, y and width on each choice */
		103.0f, -175.0f, 1.0f, 235.0f, -175.0f, 1.0f, 168.0f, -100.0f, 2.0f,
	} ;

	switch( w->routine_0 ){
	case 0 :
		w->disp_flag = w->routine_0 = 1 ;
		w->obj_flag |= OBJ_SCALE | OBJ_FADE ;
		w->scale.x = 1.0f ;
		w->scale.y = 1.0f ;
		w->scale.z = 1.0f ;
		net_blink_init( w ) ;
	case 1 :
		if( net_routine_1 == 17 && net_routine_2 <= 3 ) w->disp_flag = 0 ;
		else w->disp_flag = 1 ;
		net_blink( w ) ;
		w->pos.x = pos_tbl[net_cursor * 3] ;
		w->pos.y = pos_tbl[net_cursor * 3 + 1] ;
		w->scale.x = pos_tbl[net_cursor * 3 + 2] ;
		if( net_sel_done ){
			w->routine_0 = 2 ;
			net_blink_init( w ) ;
		}
		break ;
	case 2 :
	case 3 :
		net_flash( w ) ;
		if( net_sel_done == 0 ){
			w->routine_0 = 1 ;
			net_blink_init( w ) ;
		}
		break ;
	}
}

/* the cursor on the entry's choices */
void net_entry_cursor( PLAYER_WORK *w )
{
	static const Float pos_tbl[12] = {	/* x, y and width on each choice */
		80.0f, -175.0f, 0.6f, 167.0f, -175.0f, 0.6f, 255.0f, -175.0f, 0.6f, 168.0f, -99.0f, 2.0f,
	} ;

	switch( w->routine_0 ){
	case 0 :
		w->disp_flag = w->routine_0 = 1 ;
		w->obj_flag |= OBJ_SCALE | OBJ_FADE ;
		w->scale.x = 1.0f ;
		w->scale.y = 1.0f ;
		w->scale.z = 1.0f ;
		net_blink_init( w ) ;
	case 1 :
		if( net_routine_1 == 18 && net_routine_2 <= 3 ) w->disp_flag = 0 ;
		else w->disp_flag = 1 ;
		net_blink( w ) ;
		w->pos.x = pos_tbl[net_cursor * 3] ;
		w->pos.y = pos_tbl[net_cursor * 3 + 1] ;
		w->scale.x = pos_tbl[net_cursor * 3 + 2] ;
		if( net_sel_done ){
			w->routine_0 = 2 ;
			net_blink_init( w ) ;
		}
		break ;
	case 2 :
	case 3 :
		net_flash( w ) ;
		if( net_sel_done == 0 ){
			w->routine_0 = 1 ;
			net_blink_init( w ) ;
		}
		break ;
	}
}

void net_lobby_words( PLAYER_WORK *w ) ;
void net_entry_words( PLAYER_WORK *w ) ;
void net_draw_words( PLAYER_WORK *w ) ;

/* the page's words, run by its page */
void net_tour_words( PLAYER_WORK *w )
{
	static void ( *func_tbl[3] )( PLAYER_WORK *w ) = { net_lobby_words, net_entry_words, net_draw_words } ;

	func_tbl[w->type]( w ) ;
}

/* the lobby's words: its message and the players in the lobby and in the tournament */
void net_lobby_words( PLAYER_WORK *w )
{
	char str[100] ;

	w->disp_flag = 0 ;
	font_zoom_set( 1.0f, 1.0f ) ;
	font_col_set( FONT_WHITE ) ;
	net_text_put( 44.0f, 254.0f, 858.0f, net_lobby_mes ) ;
	font_zoom_set( 1.0f, 1.0f ) ;
	font_col_set( FONT_WHITE ) ;
	sprintf( str, "%s%4d%s", "通　常　対　戦（接　続　人　数）　　　　", net_room_people[0], "人" ) ;
	font_print( 44.0f, 327.0f, 858.0f, str ) ;
	sprintf( str, "%s%3d%s%3d%s", "トーナメント　（エントリー状況）　", net_entry_now, "人／", net_entry_cnt, "人" ) ;
	font_print( 44.0f, 355.0f, 858.0f, str ) ;
	font_zoom_set( 1.0f, 1.0f ) ;
}

/* the entry's words */
void net_entry_words( PLAYER_WORK *w )
{
	char str[256] ;

	w->disp_flag = 0 ;
	net_text_put( 22.0f, 37.0f, 858.0f, net_tour_text ) ;
	net_text_put( 48.0f, 103.0f, 858.0f, net_entry_text ) ;
	font_zoom_set( 1.0f, 1.0f ) ;
}

/* the draw's words and the names on its page */
void net_draw_words( PLAYER_WORK *w )
{
	char str[48] ;
	char buf[256] ;
	Uint8 i ;

	w->disp_flag = 0 ;
	net_text_put( 22.0f, 37.0f, 858.0f, net_tour_text ) ;
	if( !net_draw_on ) return ;
	if( net_tour_entered ) return ;
	for( i = 0 ; i < 8 ; i ++ ){
		if( net_draw_page_p[i].out ) font_col_set( 16 ) ;
		else font_col_set( FONT_GREY ) ;
		sprintf( str, "%s", &net_draw_page_p[i].handle[0] ) ;
		font_print( 414.0f, 84.0f + ( Float )i * 25.5f, 858.0f, str ) ;
	}
}

/* the draw's words put up */
void net_draw_words_set( void )
{
	PLAYER_WORK *w ;

	if( ( w = net_wk_set( 1, 0, net_tour_words ) ) != 0 ) w->type = 0 ;
}

/* a mark on the draw's page */
void net_draw_mark( PLAYER_WORK *w )
{
	static const Float pos_tbl[6] = { 80.0f, -175.0f, 167.0f, -175.0f, 255.0f, -175.0f } ;	/* x and y of each */

	switch( w->routine_0 ){
	case 0 :
		w->disp_flag = w->routine_0 = 1 ;
		w->obj_flag |= OBJ_SCALE ;
		w->scale.x = 0.32f ;
		w->scale.y = 1.0f ;
		w->scale.z = 1.0f ;
		w->pos.x = pos_tbl[w->type * 2] ;
		w->pos.y = pos_tbl[w->type * 2 + 1] ;
	case 1 :
	case 2 :
	case 3 :
		break ;
	}
}

Uint8 net_draw_models[4][2] = { { 90, 89 }, { 99, 98 }, { 104, 103 }, { 0, 0 } } ;	/* the models of each part of the draw */
Float net_draw_scroll_0[4] = { 0.0f, 0.2f, 0.35f, 0.5f } ;
Float net_draw_scroll_1[3] = { 0.0f, 0.25f, 0.5f } ;
Float net_draw_scroll_2[2] = { 0.0f, 0.5f } ;
Float *net_draw_scroll[3] = { net_draw_scroll_0, net_draw_scroll_1, net_draw_scroll_2 } ;	/* the scroll of each round won */
Float net_draw_line_y_0[8] = { 120.0f, 80.0f, 40.0f, 0.0f, -40.0f, -80.0f, -120.0f, -160.0f } ;
Float net_draw_line_y_1[4] = { 100.0f, 20.0f, -60.0f, -140.0f } ;
Float net_draw_line_y_2[2] = { 60.0f, -100.0f } ;
Float *net_draw_line_y[3] = { net_draw_line_y_0, net_draw_line_y_1, net_draw_line_y_2 } ;	/* the lines' y on each part of the draw */
Float net_draw_name_y[8] = { 147.0f, 121.0f, 95.5f, 70.0f, 44.0f, 18.0f, -8.0f, -35.0f } ;
Uint8 net_draw_part_tbl[9] = { 0, 0, 2, 0, 1, 0, 0, 0, 0 } ;	/* the part of the draw for the players entered */
Float net_draw_mark_y[8] = { 147.0f, 120.0f, 95.0f, 69.0f, 44.0f, 18.0f, -8.0f, -33.0f } ;
Float unk_8C1C15A4 = 0.0f ;
Float net_draw_mark_pos[2] = { 10.0f, 0.0f } ;

/* the texture's scroll set from a fraction */
void net_tex_scroll_set( PLAYER_WORK *w, Float v, Uint8 no )
{
	if( ( w->scroll_u = ( v < 0.0f ) ? -v : v ) >= 1.0f ) w->scroll_u -= 1.0f ;
	w->scroll_v = 0.0f ;
}

/* a player's round on the draw, shown on the draw's block */
void net_draw_round_disp( PLAYER_WORK *w )
{
	Float *tbl ;
	int n ;

	if( net_tour_entered || net_draw_part_tbl[net_draw_place_cnt] != w->sub_type ){
		w->disp_flag = 0 ;
		return ;
	}
	w->disp_flag = 1 ;
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 = 1 ;
		w->obj_flag |= OBJ_UV_SCROLL ;
		w->timer0 = -1 ;
	case 1 :
		if( w->timer0 == net_draw_page_p[w->type].win ) break ;
		w->timer0 = net_draw_page_p[w->type].win ;
		tbl = net_draw_scroll[w->sub_type] ;
		n = net_draw_page_p[w->type].win ;
		if( n > 3 ) n = 3 ;
		net_tex_scroll_set( w, tbl[n], w->type + net_draw_models[w->sub_type][0] ) ;
		break ;
	}
}

/* a player's name on the draw, by the block */
void net_draw_name_disp( PLAYER_WORK *w )
{
	Float *tbl ;

	if( net_tour_entered != 0 ){
		w->disp_flag = 0 ;
		return ;
	}
	switch( w->sub_type ){
	case 0 :
		tbl = net_draw_line_y[net_draw_part_tbl[net_draw_place_cnt]] ;
		if( net_draw_place_cnt > w->type && net_draw_page_p[w->type].block ){
			if( net_draw_page_p[w->type].block <= 16 ){
				w->pos.y = tbl[w->type] ;
				w->disp_flag = 1 ;
				net_wk_obj_set( w, net_draw_page_p[w->type].block + 116 ) ;
				return ;
			}
		}
		w->disp_flag = 0 ;
		break ;
	case 1 :
		if( net_draw_place_cnt > w->type && net_draw_page_p[w->type].block ){
			if( net_draw_page_p[w->type].block <= 16 ){
				w->disp_flag = 1 ;
				net_wk_obj_set( w, net_draw_page_p[w->type].block + 116 ) ;
				return ;
			}
		}
		w->disp_flag = 0 ;
		break ;
	}
}

/* a player's place in the block on the draw */
void net_draw_place_disp( PLAYER_WORK *w )
{
	Float *tbl ;

	if( net_tour_entered ){
		w->disp_flag = 0 ;
		return ;
	}
	switch( w->sub_type ){
	case 0 :
		tbl = net_draw_line_y[net_draw_part_tbl[net_draw_place_cnt]] ;
		if( net_draw_place_cnt > w->type && net_draw_page_p[w->type].place ){
			if( net_draw_page_p[w->type].place <= 8 ){
				w->disp_flag = 1 ;
				w->pos.y = tbl[w->type] ;
				net_wk_obj_set( w, net_draw_page_p[w->type].place + 107 ) ;
				return ;
			}
		}
		w->disp_flag = 0 ;
		break ;
	case 1 :
		if( net_draw_place_cnt > w->type && net_draw_page_p[w->type].place ){
			if( net_draw_page_p[w->type].place <= 8 ){
				w->disp_flag = 1 ;
				net_wk_obj_set( w, net_draw_page_p[w->type].place + 107 ) ;
				return ;
			}
		}
		w->disp_flag = 0 ;
		break ;
	}
}

/* a part of the draw shown on the block's page */
void net_draw_part_disp( PLAYER_WORK *w )
{
	if( net_tour_entered || net_draw_part_tbl[net_draw_place_cnt] != w->sub_type ) w->disp_flag = 0 ;
	else w->disp_flag = 1 ;
}

/* the mark of the player's own block or the final */
void net_draw_my_block_mark( PLAYER_WORK *w )
{
	int no ;

	if( net_tour_entered ) w->disp_flag = 0 ;
	else {
		w->disp_flag = 1 ;
		if( net_draw_round != net_draw_kinds() ) no = 0x85 ;
		else if( net_draw_round == 3 ) no = 0x8d ;
		else no = 0x86 ;
		if( w->disp_flag ) net_wk_obj_set( w, no ) ;
	}
}

/* the mark of the player's own round */
void net_draw_my_round_mark( PLAYER_WORK *w )
{
	if( net_tour_entered ) w->disp_flag = 0 ;
	else {
		w->disp_flag = 1 ;
		if( net_draw_round == net_draw_kinds() && net_draw_round != 1 ) net_wk_obj_set( w, 0x8c ) ;
		else net_wk_obj_set( w, 116 ) ;
	}
}

/* the mark of the player's block on the final's page */
void net_draw_final_block_mark( PLAYER_WORK *w )
{
	int no ;

	if( net_tour_entered ){
		w->disp_flag = 0 ;
		return ;
	}
	w->disp_flag = 1 ;
	if( net_draw_kinds() == 3 ){
		if( net_draw_round == 1 ) no = 0x88 ;
		else if( net_draw_round == 2 ) no = 0x89 ;
		else w->disp_flag = 0 ;
	}
	else if( net_draw_round == 1 ) no = 0x89 ;
	else w->disp_flag = 0 ;
	if( w->disp_flag ) net_wk_obj_set( w, no ) ;
}

/* the player's block, or the final's side */
void net_draw_my_side( PLAYER_WORK *w )
{
	int no ;

	if( net_tour_entered ){
		w->disp_flag = 0 ;
		return ;
	}
	w->disp_flag = 1 ;
	if( net_draw_kinds() == 3 ){
		switch( net_draw_round ){
		case 1 :
			if( net_draw_block > 16 ) w->disp_flag = 0 ;
			else no = net_draw_block + 116 ;
			break ;
		case 2 :
			if( net_draw_block == 1 ) no = 0x8a ;
			else no = 0x8b ;
			break ;
		default :
			w->disp_flag = 0 ;
			break ;
		}
	}
	else if( net_draw_round == 1 ){
		if( net_draw_block <= 16 ) no = net_draw_block + 116 ;
		else w->disp_flag = 0 ;
	}
	else w->disp_flag = 0 ;
	if( w->disp_flag ) net_wk_obj_set( w, no ) ;
}

/* the mark on the player's own line of the draw */
void net_draw_my_line( PLAYER_WORK *w )
{
	int i ;

	w->pos.x = net_draw_mark_pos[0] ;
	w->pos.y = net_draw_mark_pos[1] ;
	if( net_tour_entered || !net_my_entry.block || !net_my_entry.place ){
		w->disp_flag = 0 ;
		return ;
	}
	for( i = 0 ; i < net_draw_place_cnt ; i ++ ){
		if( net_draw_page_p[i].block == net_my_entry.block && net_draw_page_p[i].place == net_my_entry.place ){
			w->disp_flag = 1 ;
			w->pos.y = net_draw_mark_y[i] ;
			return ;
		}
	}
	w->disp_flag = 0 ;
}

/* the mark on a line of the draw whose player is out */
void net_draw_out_mark( PLAYER_WORK *w )
{
	Float *tbl ;

	if( !net_tour_entered ){
		if( net_draw_place_cnt > w->type && net_draw_page_p[w->type].out ){
			w->disp_flag = 1 ;
			tbl = net_draw_line_y[net_draw_part_tbl[net_draw_place_cnt]] ;
			w->pos.y = tbl[w->type] ;
		}
		else w->disp_flag = 0 ;
	}
	else w->disp_flag = 0 ;
}

/* the draw's page put up: each line of the blocks, of the semi-finals and of the final */
void net_draw_obj_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 8 ; i ++ ){
		if( ( w = net_wk_set( 1, net_draw_models[0][0] + i, net_draw_round_disp ) ) != 0 ){
			w->type = i ;
			w->sub_type = 0 ;
			w->disp_flag = 0 ;
		}
		if( ( w = net_wk_set( 1, 117, net_draw_name_disp ) ) != 0 ){
			w->type = i ;
			if( 0 ) w->type = i ;	/* left out of the build */
			w->disp_flag = 0 ;
			w->sub_type = 0 ;
			w->pos.x = -272.0f ;
		}
		if( ( w = net_wk_set( 1, 108, net_draw_place_disp ) ) != 0 ){
			w->type = i ;
			w->disp_flag = 0 ;
			w->sub_type = 0 ;
			w->pos.x = -242.0f ;
		}
		if( ( w = net_wk_set( 1, 117, net_draw_name_disp ) ) != 0 ){
			w->type = i ;
			w->disp_flag = 0 ;
			w->sub_type = 1 ;
			w->obj_flag |= OBJ_SCALE ;
			w->pos.y = net_draw_name_y[w->type] ;
			w->pos.x = 60.0f ;
			w->scale.y = 0.55f ;
			w->scale.x = 0.55f ;
			w->scale.z = 1.0f ;
		}
		if( ( w = net_wk_set( 1, 108, net_draw_place_disp ) ) != 0 ){
			w->type = i ;
			w->disp_flag = 0 ;
			w->sub_type = 1 ;
			w->obj_flag |= OBJ_SCALE ;
			w->pos.y = net_draw_name_y[w->type] ;
			w->pos.x = 80.0f ;
			w->scale.y = 0.55f ;
			w->scale.x = 0.55f ;
			w->scale.z = 1.0f ;
		}
		if( ( w = net_wk_set( 1, 66, net_draw_out_mark ) ) != 0 ){
			w->type = i ;
			w->pos.x = -255.0f ;
			w->disp_flag = 0 ;
		}
	}
	w = net_wk_set( 1, net_draw_models[0][1], net_draw_part_disp ) ;
	w->sub_type = 0 ;
	w->disp_flag = 0 ;
	for( i = 0 ; i < 4 ; i ++ ){
		if( ( w = net_wk_set( 1, net_draw_models[1][0] + i, net_draw_round_disp ) ) != 0 ){
			w->type = i ;
			w->sub_type = 1 ;
			w->disp_flag = 0 ;
		}
	}
	w = net_wk_set( 1, net_draw_models[1][1], net_draw_part_disp ) ;
	if( 0 ) w->sub_type = 1 ;	/* left out of the build */
	w->sub_type = 1 ;
	w->disp_flag = 0 ;
	for( i = 0 ; i < 2 ; i ++ ){
		if( ( w = net_wk_set( 1, net_draw_models[2][0] + i, net_draw_round_disp ) ) != 0 ){
			w->type = i ;
			w->sub_type = 2 ;
			w->disp_flag = 0 ;
		}
	}
	w = net_wk_set( 1, net_draw_models[2][1], net_draw_part_disp ) ;
	w->disp_flag = 0 ;
	w->sub_type = 2 ;
	if( ( w = net_wk_set( 1, 0x85, net_draw_my_block_mark ) ) != 0 ){
		w->disp_flag = 0 ;
	}
	if( ( w = net_wk_set( 1, 116, net_draw_my_round_mark ) ) != 0 ){
		w->disp_flag = 0 ;
		w->pos.x = -80.0f ;
		w->pos.y = 120.0f ;
	}
	if( ( w = net_wk_set( 1, 0x89, net_draw_final_block_mark ) ) != 0 ){
		w->disp_flag = 0 ;
		w->pos.x = -80.0f ;
		w->pos.y = 120.0f ;
	}
	if( ( w = net_wk_set( 1, 0x8a, net_draw_my_side ) ) != 0 ){
		w->disp_flag = 0 ;
		w->pos.x = -80.0f ;
		w->pos.y = 120.0f ;
	}
	if( ( w = net_wk_set( 1, 58, net_draw_my_line ) ) != 0 ){
		w->disp_flag = 0 ;
		w->pos.x = 0.0f ;
		w->pos.z = 0.5f ;
	}
}

/* the time left to enter the tournament */
void net_entry_time_disp( PLAYER_WORK *w )
{
	char str[32] ;
	int min, sec ;
	int len, n ;

	if( net_menu3_state != 0 || net_sec_left == 0 || net_kbd_open != 0 ){
		w->disp_flag = 0 ;
		return ;
	}
	w->disp_flag = 1 ;
	min = net_sec_left / 60 ;
	len = net_sec_left - min * 60 ;
	sec = len / 10 ;
	sec *= 10 ;
	if( min > 9999 ) min = 9999 ;
	if( min == 0 ) sprintf( &str[0], "まもなくエントリー受付終了" ) ;
	else sprintf( &str[0], "受付終了まで 約 %4d分%02d秒", min, sec ) ;
	for( n = 1 ; n < 4 ; n ++ ){
		min /= 10 ;
		if( min < 1 ) break ;
	}
	len = strlen( str ) ;
	font_col_set( FONT_WHITE ) ;
	font_print( 350.0f - ( Float )len * 12.0f / 2.0f, 435.0f, 754.0f, str ) ;
}

/* the time left put up */
void net_entry_time_set( void )
{
	PLAYER_WORK *w ;

	w = net_wk_set( 1, 43, net_entry_time_disp ) ;
	w->obj_flag |= OBJ_SCALE ;
	w->pos.x = 28.0f ;
	w->pos.y = -207.0f ;
	w->scale.x = 2.15f ;
	w->scale.y = w->scale.z = 1.0f ;
}
