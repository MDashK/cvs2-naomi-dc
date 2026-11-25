/* The options' ranking shown: five places of the chosen ranking at a time, each with its groove,
   its name, its team and its score, wins or time, and the marks beside them. */
#include "dc.h"
#include "scr.h"
#include "player.h"

extern int sprintf( char *s, const char *fmt, ... ) ;
extern char *strcpy( char *s1, const char *s2 ) ;
extern char *strcat( char *s1, const char *s2 ) ;

extern Sint8 pl_name_code[][8] ;	/* each character's name, coded */
extern char *letter_tbl[] ;	/* the name entry's letters, by letter number */

void opt_rank_disp_set( void ) ;
void opt_rank_disp( void ) ;
static void opt_rank_disp_scroll( void ) ;
static void opt_rank_score_disp( void ) ;
static void opt_rank_win_disp( void ) ;
static void opt_rank_gp_disp( void ) ;
static void opt_rank_place( int x, int y, int line ) ;
static void opt_rank_name( int x, int y, int line ) ;
static void opt_rank_groove( int x, int y, int line ) ;
static void opt_rank_score( int x, int y, int line ) ;
static void opt_rank_gp( int x, int y, int line ) ;
static void opt_rank_win( int x, int y, int line ) ;
static void opt_rank_time( int x, int y, int line ) ;
static void opt_rank_team( int x, int y, int line ) ;
static void opt_rank_char( int x, int y, int line ) ;
static void opt_rank_mark_set( void ) ;
static void opt_rank_mark_main( PLAYER_WORK *w ) ;
static void opt_rank_mark_0( PLAYER_WORK *w ) ;
static void opt_rank_mark_1( PLAYER_WORK *w ) ;
static void opt_rank_mark_2( PLAYER_WORK *w ) ;
static void opt_rank_mark_3( PLAYER_WORK *w ) ;
static void opt_rank_mark_ck( PLAYER_WORK *w ) ;

/* the grooves' letters */
static char *groove_str[8] = { "  C", "  A", "  P", "  S", "  N", "  K", "EX1", "EX2" } ;

/* the ranking of the groove chosen on its page, from its top */
void opt_rank_disp_set( void )
{
	int kind ;

	if( Sys->timer2 == 0 ) kind = Sys->timer1 ;
	else if( Sys->timer2 == 1 ) kind = opt_rank_w + 3 ;
	else if( Sys->timer2 == 2 ) kind = Sys->timer4 + 6 ;
	Sys->timer6 = 0 ;
	Sys->timer7 = kind ;
	Sys->timer5 = 0 ;
}

void opt_rank_disp( void )
{
	static void ( *disp_tbl[8] )( void ) = {
		opt_rank_score_disp, opt_rank_score_disp, opt_rank_score_disp,
		opt_rank_win_disp, opt_rank_win_disp, opt_rank_win_disp,
		opt_rank_gp_disp, opt_rank_gp_disp,
	} ;

	if( !Sys->timer5 && !Sys->timer2 ){
		Sys->timer5 = 1 ;
		opt_rank_mark_set() ;
	}
	opt_rank_disp_scroll() ;
	disp_tbl[Sys->timer7]() ;
}

/* up and down move the five places shown */
static void opt_rank_disp_scroll( void )
{
	Uint16 sw ;

	sw = menu_sw() ;
	if( sw & KEY_UP && Sys->timer6 > 0 ){
		menu_se_cursor( 0 ) ;
		Sys->timer6 -- ;
	}else if( sw & KEY_DOWN && Sys->timer6 < 5 ){
		menu_se_cursor( 0 ) ;
		Sys->timer6 ++ ;
	}
}

/* the Capcom grooves' rankings: their scores */
static void opt_rank_score_disp( void )
{
	Sint16 kind ;
	int i, y, line, top, first ;

	kind = Sys->timer7 ;
	top = Sys->timer6 ;
	first = top ;	/* set, and not used */
	for( i = 0, y = 112, line = top ; i < 5 ; i ++, y += 65, line ++ ){
		opt_rank_groove( 248, y + 36, line ) ;
		opt_rank_place( 28, y + 20, line ) ;
		opt_rank_name( 96, y + 11, line ) ;
		opt_rank_score( 200, y + 8, line ) ;
		opt_rank_team( 492, y, line ) ;
	}
}

/* the SNK grooves' rankings: their wins */
static void opt_rank_win_disp( void )
{
	Sint16 kind ;
	int i, y, line, top, x, num ;

	x = 476 ;	/* the teams' column */
	kind = Sys->timer7 ;
	top = Sys->timer6 ;
	num = 5 ;	/* the rows on a page */
	i = 0 ;
	line = top ;
	y = 112 ;
	while( i < num ){
		opt_rank_groove( 268, y + 38, line ) ;
		opt_rank_place( 28, y + 20, line ) ;
		opt_rank_name( 112, y + 11, line ) ;
		opt_rank_win( 268, y + 11, line ) ;
		opt_rank_team( x, y, line ) ;
		i ++, y += 65, line ++ ;
	}
}

/* the EX grooves' rankings: their points, wins and times */
static void opt_rank_gp_disp( void )
{
	Sint16 kind ;
	int i, y, top ;

	kind = Sys->timer7 ;
	top = Sys->timer6 ;
	y = 112 ;
	for( i = 0 ; i < 5 ; i ++ ){
		opt_rank_groove( 252, y + 38, top + i ) ;
		opt_rank_place( 28, y + 20, top + i ) ;
		opt_rank_name( 104, y + 3, top + i ) ;
		opt_rank_gp( 416, y + 9, top + i ) ;
		if( Sys->timer7 == 7 ) opt_rank_win( 228, y + 11, top + i ) ;
		else opt_rank_win( 252, y + 11, top + i ) ;
		opt_rank_time( 416, y + 33, top + i ) ;
		opt_rank_char( 104, y + 38, top + i ) ;
		y += 65 ;
	}
}

/* the place: 1st to 3rd, then 4th on */
static void opt_rank_place( int x, int y, int line )
{
	char buf[8] ;

	if( line < 3 ){
		if( line == 0 ) strcpy( buf, " 1st" ) ;
		else if( line == 1 ) strcpy( buf, " 2nd" ) ;
		else strcpy( buf, " 3rd" ) ;
	}else{
		sprintf( buf, "%2dth", line + 1 ) ;
	}
	STrPrint( x - 16, y, 8, buf ) ;
}

/* the name entered, three letters */
static void opt_rank_name( int x, int y, int line )
{
	RANK_DATA *rd ;
	int i ;

	rd = rank_data[Sys->timer7] ;
	rd = rd + line ;
	for( i = 0 ; i < 3 ; i ++ ){
		STrPrint( x + i * 32, y, 14, "%s", letter_tbl[rd->name[i]] ) ;
	}
}

/* the groove played, in its colour */
static void opt_rank_groove( int x, int y, register int line )
{
	static Sint8 col_tbl[8] = { 24, 25, 26, 27, 28, 29, 30, 30 } ;
	RANK_DATA *rd ;
	char buf[16] ;

	rd = &rank_data[Sys->timer7][line] ;
	strcpy( buf, groove_str[rd->groove] ) ;
	STrPrint( x, y, col_tbl[rd->groove], buf ) ;
	strcpy( buf, "-GROOVE" ) ;
	STrPrint( x + 44, y, col_tbl[rd->groove], buf ) ;
}

/* the score, in thousands, a letter at a time */
static void opt_rank_score( int x, int y, int line )
{
	RANK_DATA *rd ;
	Sint16 whole, frac ;
	char buf[16], str[16] ;
	int i ;

	rd = rank_data[Sys->timer7] ;
	whole = rd[line].score / 1000 ;
	frac = rd[line].score % 1000 ;
	sprintf( buf, "%4d", whole ) ;
	sprintf( str, "%03d", frac ) ;
	strcat( buf, "." ) ;
	strcat( buf, str ) ;
	for( i = 0 ; i < 16 ; i ++ ){
		if( buf[i] == 0 ) break ;
		STrPrint( x + i * 24, y, 13, "%c", buf[i] ) ;
	}
}

/* the groove points, in thousands, which may be below 0 */
static void opt_rank_gp( int x, int y, int line )
{
	RANK_DATA *rd ;
	Sint32 v ;
	Sint16 whole, frac ;
	char str[16], buf[16] ;

	rd = rank_data[Sys->timer7] ;
	v = rd[line].score ;
	if( v < 0 ) v = -v ;
	whole = v / 1000 ;
	frac = v % 1000 ;
	if( whole > 9999 ) whole = 9999 ;
	if( rd[line].score < 0 ){
		if( whole > 999 ) whole = 999 ;
		whole = -whole ;
		if( whole == 0 && frac ) sprintf( buf, "  -0.%03d", frac ) ;
		else sprintf( buf, "% 4d.%03d", whole, frac ) ;
	}else sprintf( buf, "% 4d.%03d", whole, frac ) ;
	sprintf( str, "GP   " ) ;
	strcat( str, buf ) ;
	STrPrint( x, y, 8, str ) ;
}

/* the wins, or all the fights cleared */
static void opt_rank_win( int x, int y, int line )
{
	RANK_DATA *rd ;
	int v, i, wx ;
	char buf[16] ;

	rd = rank_data[Sys->timer7] ;
	if( Sys->timer7 == 6 || Sys->timer7 == 7 ){
		v = rd[line].surv_win_cnt ;
		if( v >= 999 ) v = 999 ;
	}else{
		v = rd[line].win_cnt ;
		if( v >= 99 ) v = 99 ;
	}
	if( Sys->timer7 == 6 && v >= 48 ){
		strcpy( buf, "ALL CLEAR" ) ;
		for( i = 0 ; i < 16 ; i ++ ){
			if( buf[i] == 0 ) break ;
			STrPrint( x + i * 22 - 40, y, 13, "%c", buf[i] ) ;
		}
	}else{
		if( Sys->timer7 == 7 ){
			sprintf( buf, "%3d", v ) ;
			wx = x + 24 ;
		}else{
			sprintf( buf, "%2d", v ) ;
			wx = x ;
		}
		for( i = 0 ; i < 16 ; i ++ ){
			if( buf[i] == 0 ) break ;
			STrPrint( x + i * 24, y, 13, "%c", buf[i] ) ;
		}
		if( v <= 1 ) STrPrint( wx + 64, y + 8, 8, "WIN" ) ;
		else STrPrint( wx + 64, y + 8, 8, "WINS" ) ;
	}
}

/* the time played: minutes, seconds and hundredths */
static void opt_rank_time( int x, int y, int line )
{
	RANK_DATA *rd ;
	Sint32 t, min, sec, cs ;
	char buf[16], str[16] ;

	rd = rank_data[Sys->timer7] ;
	t = rd[line].surv_time ;
	min = t / 3600 ;
	sec = ( t - min * 3600 ) / 60 ;
	t = t - min * 3600 - sec * 60 ;
	cs = ( Float )t / 60.0f * 100.0f ;
	if( min > 99 ){
		min = 99 ;
		sec = 59 ;
		cs = 99 ;
	}
	sprintf( buf, "TIME " ) ;
	sprintf( str, "%02d'", min ) ;
	strcat( buf, str ) ;
	sprintf( str, "%02d\"", sec ) ;
	strcat( buf, str ) ;
	sprintf( str, "%02d", cs ) ;
	strcat( buf, str ) ;
	STrPrint( x, y, 8, buf ) ;
}

/* the team's characters, one to three of them */
static void opt_rank_team( int x, int y, int line )
{
	RANK_DATA *rd ;
	Sint16 n ;
	char buf[24] ;

	rd = rank_data[Sys->timer7] ;
	rd = rd + line ;
	for( n = 0 ; n < 4 ; n ++ ){
		if( rd->member[n] == 48 ) break ;
	}
	switch( n ){
	case 1:
		name_decode( pl_name_code[rd->member[0]], buf ) ;
		STrPrint( x, y + 21, 8, buf ) ;
		break ;
	case 2:
		name_decode( pl_name_code[rd->member[0]], buf ) ;
		STrPrint( x, y + 8, 8, buf ) ;
		name_decode( pl_name_code[rd->member[1]], buf ) ;
		STrPrint( x, y + 32, 8, buf ) ;
		break ;
	case 3:
		name_decode( pl_name_code[rd->member[0]], buf ) ;
		STrPrint( x, y + 1, 8, buf ) ;
		name_decode( pl_name_code[rd->member[1]], buf ) ;
		STrPrint( x, y + 21, 8, buf ) ;
		name_decode( pl_name_code[rd->member[2]], buf ) ;
		STrPrint( x, y + 41, 8, buf ) ;
		break ;
	}
}

/* the first character's name */
static void opt_rank_char( int x, int y, int line )
{
	register RANK_DATA *rd ;
	char buf[24] ;

	rd = rank_data[Sys->timer7] ;
	rd += line ;
	name_decode( pl_name_code[rd->member[0]], buf ) ;
	STrPrint( x, y, 8, buf ) ;
}

/* four marks for each of the five places */
static void opt_rank_mark_set( void )
{
	static Uint8 obj_tbl[4] = { 0x1a, 0x1c, 0x20, 0x21 } ;
	static Sint16 pos_x[4] = { 410, 290, 410, 290 } ;
	static Sint16 pos_y[5] = { 340, 160, -30, -230, -420 } ;
	PLAYER_WORK *w ;
	int i, j ;

	for( i = 0 ; i < 4 ; i ++ ){
		for( j = 0 ; j < 5 ; j ++ ){
			if( ( w = work_get( 0, 3, 0 ) ) == 0 ) return ;
			w->work_func = opt_rank_mark_main ;
			w->sub_no = i ;
			w->rate_gx = j ;
			w->obj_flag = OBJ_POS ;
			w->pos.x = pos_x[i] ;
			w->pos.y = pos_y[j] ;
			if( i / 2 == 0 ) w->pos.z = -929.0f ;
			else w->pos.z = -928.99f ;
			w->sub_type = obj_tbl[i] ;
			w->obj_no = w->sub_type ;
			w->obj = scene_head->obj[w->sub_type] ;
			w->timer0 = 0 ;
			w->rate_gy = 0 ;
			w->disp_flag = 0 ;
		}
	}
}

static void opt_rank_mark_main( PLAYER_WORK *w )
{
	static void ( *mark_tbl[4] )( PLAYER_WORK *w ) = {
		opt_rank_mark_0, opt_rank_mark_1, opt_rank_mark_2, opt_rank_mark_3,
	} ;

	if( Sys->routine_3 < 6 ){
		work_free( w ) ;
		return ;
	}
	/* a mark's bytes: sub_no its routine (mark_tbl), sub_type its first model */
	mark_tbl[w->sub_no]( w ) ;
}

/* the place's mark, of the kind it was won with */
static void opt_rank_mark_0( PLAYER_WORK *w )
{
	opt_rank_mark_ck( w ) ;
	w->obj_no = w->sub_type + w->rate_gy ;
	w->obj = scene_head->obj[( Sint16 )( w->sub_type + w->rate_gy )] ;
}

/* shown while the place is marked */
static void opt_rank_mark_1( PLAYER_WORK *w )
{
	RANK_DATA *rd ;
	int i ;
	int n ;

	rd = rank_data[Sys->timer7] ;
	i = Sys->timer6 ;
	rd += i + w->rate_gx ;
	n = rd->ending_flag & 0x80 ;
	if( n ) w->disp_flag = 1 ;
	else w->disp_flag = 0 ;
}

/* a glow behind the place's mark, its colour of the mark's kind */
static void opt_rank_mark_2( PLAYER_WORK *w )
{
	Float col[2][3] = { { 0.0f, 0.235f, 1.0f }, { 1.0f, 0.168f, 0.0f } } ;
	int n ;
	Float f ;

	opt_rank_mark_ck( w ) ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->obj_flag |= OBJ_SCALE | OBJ_FADE ;
		w->timer0 = 0 ;
		w->scale.z = 1.0f ;
		break ;
	default:
		w->timer0 = ( w->timer0 + 1 ) % 64 ;
		if( w->timer0 > 32 ) n = 64 - w->timer0 ;
		else n = w->timer0 ;
		f = n / 32.0f ;
		w->col.r = col[w->rate_gy][0] * f ;
		w->col.g = col[w->rate_gy][1] * f ;
		w->col.b = col[w->rate_gy][2] * f ;
		if( w->rate_gy ){
			f = 0.2f * f + 1.0f ;
			w->scale.x = w->scale.y = f ;
		}else{
			w->scale.x = w->scale.y = 1.0f ;
		}
		break ;
	}
}

/* the mark blinking, now and then */
static void opt_rank_mark_3( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		if( -- w->timer0 > 0 ) break ;
		w->routine_0 ++ ;
		w->timer1 = 4 ;
		break ;
	case 1:
		if( -- w->timer1 <= 0 ){
			w->routine_0 -- ;
			w->timer0 = 64 ;
			w->disp_flag = 0 ;
		}
		if( w->timer1 % 2 ){
			w->disp_flag = 1 ;
			opt_rank_mark_1( w ) ;
		}else{
			w->disp_flag = 0 ;
		}
		break ;
	}
}

/* the place's kind of mark: shown if it has one */
static void opt_rank_mark_ck( PLAYER_WORK *w )
{
	RANK_DATA *rd ;
	int i ;
	Sint16 n ;

	rd = rank_data[Sys->timer7] ;
	i = Sys->timer6 ;
	rd += i + w->rate_gx ;
	n = rd->ending_flag & 0x7f ;
	if( n ){
		w->rate_gy = n - 1 ;
		w->disp_flag = 1 ;
	}else{
		w->disp_flag = 0 ;
	}
}

/* 1 if the ranking can scroll up (dir 0) or down */
Sint8 opt_rank_scroll_ck( Sint8 dir )
{
	if( dir ){
		if( Sys->timer6 != 5 ) goto ok ;
	}else{
		if( Sys->timer6 != 0 ) goto ok ;
	}
	return 0 ;
ok:
	return 1 ;
}
