/* Six of the network's settings, each a text of up to sixteen characters: shown on a grid, one chosen and
   typed in on the keyboard, and the six kept. */
#include "dc.h"
#include "net_wk.h"
#include "font.h"

extern void *memcpy( void *s1, const void *s2, unsigned long n ) ;
extern void *memset( void *s, int c, unsigned long n ) ;

extern PLAYER_WORK *tk_eff_set2( Sint16 no, void ( *func )( PLAYER_WORK *w ) ) ;
extern void tk_eff_dummy( PLAYER_WORK *w ) ;
extern void net_blink( PLAYER_WORK *w ) ;
extern void net_flash( PLAYER_WORK *w ) ;
extern Sint32 Task_bar_ck( void ) ;
extern void net_mdm_mark_set( void ) ;
extern void tk_bg_set( void ) ;
extern Sint16 tk_sw_OK_ck( void ) ;
extern Sint16 net_cancel_ck( void ) ;
extern void net_wk_kill( void ) ;
extern void Sound_Heart_SYSTEM( int a, int b ) ;
extern void kb_open( int x, int y, char *str, int max, int kind ) ;
extern Sint32 kb_main( void ) ;
extern void check_kinsi( char *str ) ;
extern void font_zoom_set( Float x, Float y ) ;

extern Uint8 net_routine_0 ;
static Uint8 net_six_col ;	/* the grid's column */
static Uint8 net_six_row ;	/* and row */
extern char net_six_texts[6][18] ;	/* the texts typed */

Float net_six_cursor_pos[16] = {	/* the cursor's place on the grid: x and y, two to a row */
	-145.0f, 70.0f, 145.0f, 70.0f,
	-145.0f, -15.0f, 145.0f, -15.0f,
	-145.0f, -100.0f, 145.0f, -100.0f,
	140.0f, -190.0f, 140.0f, -190.0f,
} ;
Float net_six_texts_pos[6][2] = {	/* the texts' places */
	{ 78.0f, 184.0f }, { 370.0f, 184.0f },
	{ 78.0f, 270.0f }, { 370.0f, 270.0f },
	{ 78.0f, 354.0f }, { 370.0f, 354.0f },
} ;
Sint8 net_six_shut[8] = { 0, 0, 0, 0, 0, 0, -1, 0 } ;	/* the grid's places shut, two to a row */

void net_six_texts_disp( PLAYER_WORK *w ) ;
void net_six_cursor( PLAYER_WORK *w ) ;

/* the settings typed: 1 when kept, -2 when backed out of, -1 until then */
Sint16 nwSetMenu_BalloonMessage( NET_FILE *file )
{
	PLAYER_WORK *w ;
	Sint32 ret ;
	int i ;

	switch( file->routine_0 ){
	case 0 :
		memset( net_six_texts, 0, sizeof( net_six_texts ) ) ;
		for( i = 0 ; i < 6 ; i ++ ) memcpy( net_six_texts[i], quick_msg[i], 16 ) ;
		if( net_routine_0 != 3 ){
			file->routine_0 ++ ;
			file->routine_1 = 0 ;
			file->timer = 20 ;
			fade_set( -1, 20, 0 ) ;
		}
		else {
			file->routine_0 ++ ;
			file->routine_1 = 1 ;
		}
		tk_bg_set() ;
		file->mes_no = 0 ;
		file->routine_2 = 0 ;
		file->routine_3 = 0 ;
		net_six_row = 0 ;
		net_six_col = 0 ;
		tk_eff_set2( 0, net_six_texts_disp ) ;
		w = tk_eff_set2( 1, tk_eff_dummy ) ;
		w->pos.z = 0.1f ;
		w = tk_eff_set( 1, 26, net_six_cursor ) ;
		w->ef_w = ( PLAYER_WORK * )file ;
		net_mdm_mark_set() ;
	case 1 :
		switch( file->routine_1 ){
		case 0 :
			if( -- file->timer ) break ;
			file->routine_1 ++ ;
			file->routine_3 = 0 ;
			file->routine_2 = 0 ;
		case 1 :
			if( !Task_bar_ck() ){
				net_grid_move( &net_six_col, &net_six_row, 2, 4, net_six_shut ) ;
				if( tk_sw_OK_ck() ){
					file->routine_1 ++ ;
					file->routine_2 = 0 ;
					file->mes_no = 1 ;
					Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
				}
				else if( net_cancel_ck() ){
					Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
					file->routine_0 = 3 ;
					file->routine_1 = 0 ;
				}
			}
			break ;
		case 2 :
			switch( file->routine_2 ){
			case 0 :
				file->routine_2 = 1 ;
				file->timer = 16 ;
				break ;
			case 1 :
				file->timer -- ;
				if( file->timer >= 0 ) break ;
				file->mes_no = 0 ;
				if( net_six_row == 3 ){
					file->routine_0 ++ ;
					file->routine_1 = 0 ;
					file->routine_2 = 0 ;
				}
				else {
					file->routine_1 = 3 ;
					file->routine_2 = 0 ;
				}
				break ;
			}
			break ;
		case 3 :
			switch( file->routine_2 ){
			case 0 :
				file->routine_2 = 1 ;
				kb_open( 0, 0, net_six_texts[net_six_row * 2 + net_six_col], 16, 3 ) ;
				kb_main() ;
				break ;
			case 1 :
				ret = kb_main() ;
				if( ret == 1 ){
					check_kinsi( net_six_texts[net_six_row * 2 + net_six_col] ) ;
					file->routine_1 = 1 ;
					file->routine_2 = 0 ;
				}
				else if( ret == -1 ){
					file->routine_1 = 1 ;
					file->routine_2 = 0 ;
				}
				break ;
			}
			break ;
		}
		break ;
	case 2 :
		switch( file->routine_1 ){
		case 0 :
			file->routine_1 ++ ;
			file->timer = 16 ;
			for( i = 0 ; i < 6 ; i ++ ) memcpy( quick_msg[i], net_six_texts[i], sizeof( quick_msg[i] ) ) ;
			break ;
		case 1 :
			file->timer -- ;
			if( file->timer >= 0 ) break ;
			file->mes_no = 0 ;
			if( net_routine_0 != 3 ){
				file->routine_1 ++ ;
				net_w.timer[0] = 20 ;
				fade_set( -1, 20, 1 ) ;
			}
			else file->routine_1 = 3 ;
			break ;
		case 2 :
			if( -- net_w.timer[0] > 0 ) break ;
			file->routine_1 ++ ;
			break ;
		default :
			return 1 ;
		}
		break ;
	case 3 :
		switch( file->routine_1 ){
		case 0 :
			if( net_routine_0 != 3 ){
				file->routine_1 = 1 ;
				file->timer = 20 ;
				fade_set( -1, 20, 1 ) ;
			}
			else file->routine_1 = 2 ;
			break ;
		case 1 :
			if( -- file->timer ) break ;
			file->routine_1 = 2 ;
			net_wk_kill() ;
			break ;
		case 2 :
			return -2 ;
		}
		break ;
	}
	return -1 ;
}

/* the texts */
void net_six_texts_disp( PLAYER_WORK *w )
{
	Float *p ;
	int i ;

	font_col_set( FONT_GREY ) ;
	font_zoom_set( 1.0f, 1.0f ) ;
	p = net_six_texts_pos[0] ;
	for( i = 0 ; i < 6 ; i ++ ){
		font_print( p[0], p[1], 858.0f, net_six_texts[i] ) ;
		p = p + 2 ;
	}
}

/* the cursor on the grid */
void net_six_cursor( PLAYER_WORK *w )
{
	NET_FILE *file = ( NET_FILE * )w->ef_w ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
	case 1 :
		w->pos.x = net_six_cursor_pos[net_six_row * 4 + net_six_col * 2] ;
		w->pos.y = net_six_cursor_pos[net_six_row * 4 + net_six_col * 2 + 1] ;
		w->pos.z = 0.05f ;
		if( file->mes_no ) w->routine_0 ++ ;
		else net_blink( w ) ;
		break ;
	case 2 :
		if( !file->mes_no ) w->routine_0 = 0 ;
		else net_flash( w ) ;
		break ;
	}
}
