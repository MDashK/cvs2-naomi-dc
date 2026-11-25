/* The home game's mode menu: the help under it, two lines for the mode or the choice the cursor is
   on, and the warnings over the modes that save to a system file. */
#include "dc.h"
#include "font.h"

extern char *strcpy( char *s1, const char *s2 ) ;
extern unsigned long strlen( const char *s ) ;
extern void font_col_set( Uint32 col ) ;

void home_help_disp( void ) ;

/* the help, each line centred */
void home_help_disp( void )
{
	char buf[80] ;
	char **mes ;

	font_col_set( FONT_WHITE ) ;
	if( Sys->timer1 != 0 && Sys->timer4 != 0 ){
		switch( Sys->home_mode ){
		case HOME_SURVIVAL :
			mes = home_help[12 + Sys->battle_type] ;
			break ;
		case HOME_ARCADE :
		case HOME_VERSUS :
			mes = home_help[9 + Sys->battle_type] ;
			break ;
		case HOME_COLOR_EDIT :
		case HOME_GROOVE_EDIT :
			if( Sys->timer4 ){
				mes = home_help[14] ;
				strcpy( buf, mes[0] ) ;
				font_print( 320 - ( int )strlen( buf ) / 2 * 10, 180.0f, 9.7f, buf ) ;
				strcpy( buf, mes[1] ) ;
				font_print( 320 - ( int )strlen( buf ) / 2 * 10, 208.0f, 9.7f, buf ) ;
			}
			mes = home_help[Sys->home_mode] ;
			break ;
		case HOME_NETWORK :
			if( Sys->timer4 ){
				mes = home_help[15] ;
				strcpy( buf, mes[0] ) ;
				font_print( 320 - ( int )strlen( buf ) / 2 * 10, 150.0f, 9.7f, buf ) ;
				strcpy( buf, mes[1] ) ;
				font_print( 320 - ( int )strlen( buf ) / 2 * 10, 178.0f, 9.7f, buf ) ;
				strcpy( buf, mes[2] ) ;
				font_print( 320 - ( int )strlen( buf ) / 2 * 10, 206.0f, 9.7f, buf ) ;
				yes_no_disp( Sys->timer5, 0x106 ) ;
			}
			mes = home_help[Sys->home_mode] ;
			break ;
		}
	} else mes = home_help[Sys->home_mode] ;
	strcpy( buf, mes[0] ) ;
	font_print( 320 - ( int )strlen( buf ) / 2 * 10, 378.0f, 11.91f, buf ) ;
	strcpy( buf, mes[1] ) ;
	font_print( 320 - ( int )strlen( buf ) / 2 * 10, 406.0f, 11.91f, buf ) ;
}
