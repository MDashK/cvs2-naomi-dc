/* The pages after a network game: the choice to play again or end with the seconds left, the note
   that the match can be saved, the blinking mark on the player's side, and both players' names,
   titles, ranks and records, this match's and in all. */
#include "dc.h"
#include "net_wk.h"
#include "font.h"
#include "nl.h"

extern Sint8 net_my_side ;	/* in a network game, the side that is this console's */
extern void net_wk_nop( PLAYER_WORK *w ) ;
extern void net_wk_free( PLAYER_WORK *w ) ;
extern void net_blink_init( PLAYER_WORK *w ) ;
extern void net_blink( PLAYER_WORK *w ) ;
extern Sint8 net_flash( PLAYER_WORK *w ) ;
extern void net_bg_set( void ) ;
extern void net_tex_load( Uint8 no ) ;
extern void font_zoom_set( Float x, Float y ) ;	/* the letters' scale, times the font's own */
extern int sprintf( char *s, const char *format, ... ) ;
extern unsigned long strlen( const char *s ) ;

extern Sint16 net_mode_name_no[] ;	/* the works' pictures, by the network's mode */
extern Sint8 net_mes_ans ;	/* the server's answer to the search */
extern Sint8 net_cont_cur[2] ;	/* each side's cursor after the game: 0 play again, 1 end */
extern Sint8 net_cont_ans[2] ;	/* each side's choice: 1 play again, 2 end */
extern Sint16 net_cont_timer ;	/* the frames left to choose */
extern Uint8 net_match_games ;	/* the games played before the match ends */
extern char net_my_id[8] ;
extern char net_my_handle[18] ;
extern Uint16 net_game_cnt ;	/* the games played */
extern Uint16 net_win_cnt, net_lose_cnt, net_draw_cnt ;	/* won, lost and drawn */
extern Uint8 net_my_rank ;
extern Uint16 net_my_win, net_my_lose, net_my_draw ;
extern char net_riv_id[] ;	/* the rival's name */
extern char net_riv_handle[] ;
extern Uint16 net_riv_rank, net_riv_win, net_riv_lose, net_riv_draw ;
extern Uint8 net_choice_done ;

Float net_result_cursor_x[4] = { 0.0f, -149.0f, 149.0f, 0.0f } ;	/* the cursor's x on each choice */

Float net_result_pos[10][2][2] = {	/* the works' places on each side */
	{ { -155.0f, 70.0f }, { 155.0f, 70.0f } },	/* the records */
	{ { 0.0f, 0.0f }, { 0.0f, 0.0f } },
	{ { -80.0f, 127.0f }, { 240.0f, 127.0f } },	/* the ranks, after a game */
	{ { -80.0f, 127.0f }, { 240.0f, 127.0f } },	/* and after the match */
	{ { 151.0f, 186.0f }, { 484.0f, 186.0f } },
	{ { 0.0f, 0.0f }, { 0.0f, 0.0f } },
	{ { 57.0f, 234.0f }, { 390.0f, 234.0f } },
	{ { 0.0f, 0.0f }, { 0.0f, 0.0f } },
	{ { 45.0f, 281.0f }, { 378.0f, 281.0f } },
	{ { 0.0f, 0.0f }, { 0.0f, 0.0f } },
} ;
Float net_side_lines_pos[2][10] = {	/* each side's lines, x and y: the title, this match's record, the word, the record in all, the name */
	{ 65.0f, 175.0f, 44.0f, 205.0f, 44.0f, 235.0f, 44.0f, 265.0f, 124.0f, 150.0f },
	{ 383.0f, 175.0f, 380.0f, 205.0f, 380.0f, 235.0f, 380.0f, 265.0f, 442.0f, 150.0f },
} ;
Float net_side_cursor_x[2][2] = { { -224.0f, -95.0f }, { 95.0f, 224.0f } } ;	/* each side's cursor on each choice */

void net_result_cursor( PLAYER_WORK *w ) ;
void net_side_rec_disp( PLAYER_WORK *w ) ;

/* the choice put up */
void net_result_sel_set( Sint8 *p )
{
	PLAYER_WORK *w ;

	net_bg_set() ;
	net_wk_set( 1, 65, net_wk_nop ) ;
	net_wk_set( 1, 0xae, net_wk_nop ) ;
	w = net_wk_set( 1, 27, net_result_cursor ) ;
	w->ef_w = ( PLAYER_WORK * )p ;
}

/* the cursor, and the seconds left to choose */
void net_result_cursor( PLAYER_WORK *w )
{
	Uint8 *no = ( Uint8 * )w->ef_w ;
	char zen[8] ;
	char str[8] ;
	Sint16 t ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->obj_flag |= OBJ_FADE ;
		w->pos.x = net_result_cursor_x[*no] ;
		w->pos.y = -6.0f ;
		net_blink_init( w ) ;
	case 1 :
		w->routine_0 ++ ;
	case 2 :
		w->pos.x = net_result_cursor_x[*no] ;
		net_blink( w ) ;
		if( net_choice_done ){
			w->routine_0 ++ ;
			net_blink_init( w ) ;
		}
		break ;
	case 3 :
		if( net_flash( w ) ) w->routine_0 ++ ;
		if( net_mes_ans != w->char_side ) break ;	/* char_side: here the work's own number */
		net_wk_free( w ) ;
		return ;
	default :
		net_flash( w ) ;
		if( net_mes_ans != w->char_side ) break ;
		net_wk_free( w ) ;
		return ;
	}
	if( w->char_side == 0 && w->routine_0 < 3 ){
		t = net_w.timer[0] ;
		if( t < 0 ) t = 0 ;
		font_col_set( FONT_YELLOW ) ;
		sprintf( &str[0], "%2d", ( Uint16 )( t / 60 ) ) ;
		font_str_zen( &str[0], &zen[0] ) ;
		font_print( 288.0f, 164.0f, 2.0f, &zen[0] ) ;
	}
}

/* the note that the match can be saved */
void net_save_note( PLAYER_WORK *w )
{
	font_col_set( FONT_WHITE ) ;
	font_print( 30.0f, 402.0f, 2.0f, "「対戦終了」で今の試合データがセーブ可能！！" ) ;
}

/* the mark on the player's side, blinking */
void net_my_side_mark( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->obj_flag |= OBJ_TRNSL ;
		w->pos.y = 0.0f ;
	case 1 :
		if( net_my_side == 0 ) w->pos.x = -160.0f ;
		else w->pos.x = 160.0f ;
		w->timer0 ++ ;
		w->col.a = 0.5f + 0.5f * nlSin( ( int )( ( Float )( w->timer0 * 2048 ) * 360.0f / 65536.0f * 65536.0f / 360.0f + 0.5f ) & 0xffff ) ;
		break ;
	}
}

/* a side's rank on the page of the game's result */
void net_result_rank_disp( Sint8 side )
{
	PLAYER_WORK *w ;
	Sint8 n ;

	/* the rival's rank for the side that isn't ours, side taken as a truth value */
	if( !net_my_side ? !!side : side == 0 ) n = net_riv_rank ;
	else n = net_my_rank ;
	if( n >= 20 ) n = 19 ;
	w = net_wk_set( 2, net_mode_name_no[n], net_wk_nop ) ;
	w->pos.x = net_result_pos[2][side][0] ;
	w->pos.y = net_result_pos[2][side][1] ;
	w->char_side = side ;
	w->type = 0 ;
}

/* a side's rank on the page after the match */
void net_after_rank_disp( Sint8 side )
{
	PLAYER_WORK *w ;
	Sint8 n ;

	/* the rival's rank for the side that isn't ours, side taken as a truth value */
	if( !net_my_side ? !!side : side == 0 ) n = net_riv_rank ;
	else n = net_my_rank ;
	if( n >= 20 ) n = 19 ;
	w = net_wk_set( 2, net_mode_name_no[n], net_wk_nop ) ;
	w->pos.x = net_result_pos[3][side][0] ;
	w->pos.y = net_result_pos[3][side][1] ;
	w->char_side = side ;
	w->type = 0 ;
}

/* the page of the game's result put up */
void net_result_page_set( void )
{
	PLAYER_WORK *w ;

	net_tex_load( 2 ) ;
	net_bg_set() ;
	net_wk_set( 2, net_cont_sent + 4, net_wk_nop ) ;
	net_wk_set( 2, 12, net_wk_nop ) ;
	w = net_wk_set( 2, 0, net_side_rec_disp ) ;
	w->char_side = 0 ;
	w->type = 0 ;
	w->disp_flag = 0 ;
	w = net_wk_set( 2, 0, net_side_rec_disp ) ;
	w->char_side = 1 ;
	w->type = 0 ;
	w->disp_flag = 0 ;
	net_result_rank_disp( 0 ) ;
	net_result_rank_disp( 1 ) ;
	net_wk_set( 2, 11, net_my_side_mark ) ;
}

/* the mark of the game's winner or loser on a side */
void net_win_lose_mark( PLAYER_WORK *w )
{
	static const Float pos_tbl[2][2] = { { -160.0f, -75.0f }, { 160.0f, -75.0f } } ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->routine_1 = 0 ;
		w->pos.x = pos_tbl[w->char_side][0] ;
		w->pos.y = pos_tbl[w->char_side][1] ;
	case 1 :
		break ;
	}
}

/* a side's cursor on playing again or ending, and the seconds left to choose */
void net_side_cursor( PLAYER_WORK *w )
{
	char zen[8] ;
	char str[8] ;
	Sint16 t ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->routine_1 = 0 ;
		w->pos.y = -121.0f ;
		w->pos.z = 0.0f ;
	case 1 :
		if( !w->routine_1 ){
			if( w->type == net_my_side ){
				t = net_cont_timer ;
				if( t < 0 ) t = 0 ;
				font_col_set( FONT_YELLOW ) ;
				sprintf( &str[0], "%2d", ( Uint16 )( t / 60 ) ) ;
				font_str_zen( &str[0], &zen[0] ) ;
				font_print( 554.0f, 402.0f, 858.0f, &zen[0] ) ;
			}
			if( net_cont_ans[w->type] == 0 ){
				w->pos.x = net_side_cursor_x[w->char_side][net_cont_cur[w->type]] ;
				net_blink( w ) ;
			}
			else {
				w->routine_1 ++ ;
				w->pos.x = net_side_cursor_x[w->char_side][net_cont_cur[w->type]] ;
				net_blink_init( w ) ;
			}
		}
		else {
			w->pos.x = net_side_cursor_x[w->char_side][net_cont_cur[w->type]] ;
			if( net_flash( w ) ) w->routine_0 ++ ;
		}
		break ;
	case 2 :
		w->pos.x = net_side_cursor_x[w->char_side][net_cont_cur[w->type]] ;
		net_flash( w ) ;
		break ;
	}
}

/* a side's name, title and records: this match's and in all, or in all before it */
void net_side_rec_disp( PLAYER_WORK *w )
{
	char *name[2] ;
	char *title[2] ;
	Uint16 win[4] ;
	Uint16 lose[4] ;
	Uint16 game[4] ;
	char str[48] ;
	Sint8 i ;
	Uint16 len ;

	if( !net_my_side ){
		name[0] = net_my_id ;
		name[1] = net_riv_id ;
		title[0] = net_my_handle ;
		title[1] = net_riv_handle ;
		win[0] = net_my_win ;
		win[1] = net_riv_win ;
		win[2] = net_win_cnt ;
		win[3] = net_lose_cnt ;
		if( net_my_lose + net_my_draw < 10000U ) lose[0] = net_my_lose + net_my_draw ;
		else lose[0] = 9999 ;
		if( net_riv_lose + net_riv_draw < 10000U ) lose[1] = net_riv_lose + net_riv_draw ;
		else lose[1] = 9999 ;
		lose[2] = net_lose_cnt + net_draw_cnt ;
		lose[3] = net_win_cnt + net_draw_cnt ;
	}
	else {
		name[1] = net_my_id ;
		name[0] = net_riv_id ;
		title[1] = net_my_handle ;
		title[0] = net_riv_handle ;
		win[1] = net_my_win ;
		win[0] = net_riv_win ;
		win[3] = net_win_cnt ;
		win[2] = net_lose_cnt ;
		if( net_my_lose + net_my_draw < 10000U ) lose[1] = net_my_lose + net_my_draw ;
		else lose[1] = 9999 ;
		if( net_riv_lose + net_riv_draw < 10000U ) lose[0] = net_riv_lose + net_riv_draw ;
		else lose[0] = 9999 ;
		lose[3] = net_lose_cnt + net_draw_cnt ;
		lose[2] = net_win_cnt + net_draw_cnt ;
	}
	for( i = 0 ; i < 4 ; i ++ ){
		if( win[i] + lose[i] < 10000U ) game[i] = win[i] + lose[i] ;
		else game[i] = 9999 ;
		if( win[i] > 9999 ) win[i] = 9999 ;
		if( lose[i] > 9999 ) lose[i] = 9999 ;
	}
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->pos.x = net_result_pos[0][w->char_side][0] ;
		if( 0 ) ;	/* left out of the build */
		w->pos.y = net_result_pos[0][w->char_side][1] ;
		if( w->type ){
			PLAYER_WORK *mark ;
			Sint16 no ;
			Sint32 winner ;

			winner = net_winner_get() ;
			if( w->char_side == winner ) no = 13 ;
			else no = 14 ;
			mark = net_wk_set( 2, no, net_win_lose_mark ) ;
			mark->char_side = w->char_side ;
			mark->type = no ;
		}
	case 1 :
		switch( w->char_side ){
		case 0 :
		case 1 :
			font_zoom_set( 1.0f, 1.0f ) ;
			font_col_set( FONT_CYAN ) ;
			font_print( net_side_lines_pos[w->char_side][8], net_side_lines_pos[w->char_side][9], 858.0f, name[w->char_side] ) ;
			font_col_set( FONT_YELLOW ) ;
			len = ( int )strlen( title[w->char_side] ) / 2 ;
			font_print( net_side_lines_pos[w->char_side][0] + ( Float )( ( 8 - len ) * 24 / 2 ), net_side_lines_pos[w->char_side][1], 858.0f, title[w->char_side] ) ;
			if( !net_cont_sent && w->type ){
				font_col_set( FONT_WHITE ) ;
				sprintf( str, "%4d戦%4d勝%4d敗", game[w->char_side + 2], win[w->char_side + 2], lose[w->char_side + 2] ) ;
				font_print( net_side_lines_pos[w->char_side][2], net_side_lines_pos[w->char_side][3], 858.0f, str ) ;
			}
			font_col_set( FONT_WHITE ) ;
			font_print( net_side_lines_pos[w->char_side][4], net_side_lines_pos[w->char_side][5], 858.0f, "累計" ) ;
			if( net_cont_sent != 0 ){
				sprintf( str, "%4d戦%4d勝%4d敗", game[w->char_side] - game[w->char_side + 2], win[w->char_side] - win[w->char_side + 2], lose[w->char_side] - lose[w->char_side + 2] ) ;
				font_print( net_side_lines_pos[w->char_side][6], net_side_lines_pos[w->char_side][7], 858.0f, str ) ;
			}
			else {
				sprintf( str, "%4d戦%4d勝%4d敗", game[w->char_side], win[w->char_side], lose[w->char_side] ) ;
				font_print( net_side_lines_pos[w->char_side][6], net_side_lines_pos[w->char_side][7], 858.0f, str ) ;
			}
			break ;
		}
		break ;
	}
}

/* the page after the match put up */
void net_after_page_set( void )
{
	PLAYER_WORK *w ;

	net_bg_set() ;
	net_wk_set( 2, 15, net_save_note ) ;
	net_wk_set( 2, 16, net_wk_nop ) ;
	if( net_game_cnt >= net_match_games || net_cont_sent ){
		w = net_wk_set( 2, 28, net_wk_nop ) ;
		w->obj_flag |= OBJ_SCALE ;
		w->scale.x = 1.0f ;
		w->scale.y = 1.05f ;
		w->scale.z = 1.0f ;
		w->pos.x = net_side_cursor_x[0][0] ;
		w->pos.y = -120.0f ;
		w = net_wk_set( 2, 28, net_wk_nop ) ;
		w->obj_flag |= OBJ_SCALE ;
		w->scale.x = 1.0f ;
		w->scale.y = 1.05f ;
		w->scale.z = 1.0f ;
		w->pos.x = net_side_cursor_x[1][0] ;
		w->pos.y = -120.0f ;
	}
	net_wk_set( 2, 11, net_my_side_mark ) ;
	w = net_wk_set( 2, 0, net_side_rec_disp ) ;
	w->char_side = 0 ;
	w->type = 1 ;
	w->disp_flag = 0 ;
	w = net_wk_set( 2, 0, net_side_rec_disp ) ;
	w->char_side = 1 ;
	w->type = 1 ;
	w->disp_flag = 0 ;
	net_after_rank_disp( 0 ) ;
	net_after_rank_disp( 1 ) ;
	w = net_wk_set( 2, 27, net_side_cursor ) ;
	w->char_side = 0 ;
	w->type = 0 ;
	w = net_wk_set( 2, 27, net_side_cursor ) ;
	w->char_side = 1 ;
	w->type = 1 ;
}
