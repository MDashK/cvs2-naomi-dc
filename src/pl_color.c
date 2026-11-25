/* The fighters' colour effects: each frame the kind a fighter's state asks for, held for a time, and
   its palette lines mixed with that kind's colour, or put back as they were. */
#include "system.h"
#include "scr.h"
#include "player.h"

/* each side's colour effect */
typedef struct {
	Sint8	no ;		/* the kind shown, 0 none */
	Sint8	old ;		/* the kind shown the frame before */
	Sint8	timer ;		/* the frames the kind is held for */
	Sint8	req ;		/* the kind asked for this frame */
} PL_COL_WORK ;

/* a kind of colour effect */
typedef struct {
	Uint16	col ;		/* its colour */
	Sint8	mix ;		/* how the colour is mixed with each of the line's */
	Sint8	get ;		/* how the colour changes with time */
} PL_COL_DATA ;

static Sint32 pl_col_timer ;
static PL_COL_WORK pl_col_w[2] ;

static int pl_col_kind_get( PLAYER_WORK *w ) ;
static void pl_col_on( PLAYER_WORK *w, int no ) ;
static void pl_col_off( PLAYER_WORK *w ) ;
static void pl_col_reset( PLAYER_WORK *w ) ;
static Uint16 pl_col_fix( PLAYER_WORK *w, int no ) ;
static Uint16 pl_col_pulse( PLAYER_WORK *w, int no ) ;
static Uint16 pl_col_blink( PLAYER_WORK *w, int no ) ;
static Uint16 pl_col_fade( PLAYER_WORK *w, int no ) ;
static void pl_col_line_set( void *col, int no ) ;
static void pl_col_line_mix( void *col, int no, int mix, Uint16 c ) ;
static Uint16 col_light( Uint16 src, Uint16 col ) ;
static Uint16 col_tint( Uint16 src, Uint16 col ) ;
static Uint16 col_half( Uint16 src, Uint16 col ) ;
static Uint16 col_mul( Uint16 src, Uint16 col ) ;
static Uint16 col_screen( Uint16 src, Uint16 col ) ;
static Uint16 col_rev( Uint16 src, Uint16 col ) ;
static Uint16 col_contrast( Uint16 src, Uint16 col ) ;

/* the kinds: 1-4, 11 and 12 by elem_disp, 5 by counter_hit, 6 and 7 by block_flag, 9 a K-groove's full
   gauge, 10 an N-groove's, 13 by gc_bonus */
static PL_COL_DATA pl_col_data[14] = {
	{ 0x8000, 0, 0 }, { 0xc080, 3, 0 }, { 0xa010, 2, 0 }, { 0xc21f, 2, 0 },
	{ 0x81a0, 3, 0 }, { 0xc210, 4, 0 }, { 0xa21c, 4, 0 }, { 0x801f, 2, 0 },
	{ 0xffff, 0, 0 }, { 0xfc00, 3, 1 }, { 0xffff, 4, 2 }, { 0x8000, 3, 0 },
	{ 0xffff, 0, 0 }, { 0x8000, 3, 0 },
} ;

/* the ways a kind's colour is mixed with a line's */
static Uint16 ( *pl_col_mix_tbl[] )( Uint16 src, Uint16 col ) = {
	col_light, col_tint, col_half, col_mul, col_screen, col_rev, col_contrast,
} ;

/* the ways a kind's colour changes with time */
static Uint16 ( *pl_col_get_tbl[] )( PLAYER_WORK *w, int no ) = {
	pl_col_fix, pl_col_pulse, pl_col_blink, pl_col_fade,
} ;

/****************************************************************/
/*			Each frame, each fighter's colour effect			*/
/****************************************************************/
void pl_col_move( void )
{
	PLAYER_WORK *w ;
	int i, no ;

	pl_col_timer ++ ;
	for( i = 0 ; i < 2 ; i ++ ){
		w = &pl_work[i] ;
		pl_col_w[w->pl_index].old = pl_col_w[w->pl_index].no ;
		if( w->disp_flag != 0 && w->em_w->sa_stop_flag == 0 ){
			no = pl_col_kind_get( w ) ;
			if( no == 0 ) pl_col_off( w ) ;
			else pl_col_on( w, no ) ;
		}
	}
}

/****************************************************************/
/*			The colour effects cleared, each fighter's lines	*/
/*			put back											*/
/****************************************************************/
void pl_col_init( void )
{
	PL_COL_WORK *cw ;

	pl_col_timer = 0 ;
	cw = pl_col_w ;
	cw->no = 0 ;
	cw->old = 0 ;
	cw->timer = 0 ;
	cw->req = 0 ;
	cw = &pl_col_w[1] ;
	cw->no = 0 ;
	cw->old = 0 ;
	cw->timer = 0 ;
	cw->req = 0 ;
	pl_col_reset( &pl_work[0] ) ;
	pl_col_reset( &pl_work[1] ) ;
}

/****************************************************************/
/*			The kind a fighter's state asks for; a kind is		*/
/*			held for its time before another is shown			*/
/****************************************************************/
static int pl_col_kind_get( PLAYER_WORK *w )
{
	int time = 0 ;
	int no = 0 ;

	if( w->elem_disp == 5 ){
		no = 11 ;
		time = 0 ;
		pl_col_w[w->pl_index].no = 11 ;
		pl_col_w[w->pl_index].req = 11 ;
	} else if( w->counter_hit == 1 ){
		no = 5 ;
		time = 4 ;
	} else if( w->elem_disp > 0 && w->elem_disp <= 4 ) no = w->elem_disp ;
	else if( w->block_flag == 1 ){
		no = 6 ;
		time = 6 ;
		if( Sys->play_mode == PLAY_DEMO ) w->block_flag = 0 ;
	} else if( w->block_flag == -1 ){
		no = 7 ;
		time = 8 ;
		if( Sys->play_mode == PLAY_DEMO ) w->block_flag = 0 ;
	} else if( w->gc_bonus == 1 ){
		no = 13 ;
		time = 8 ;
	} else if( w->elem_disp == 6 ) no = 12 ;
	else if( w->max_timer && w->groove_type == 5 ) no = 9 ;
	else if( w->max_timer && w->groove_type == 4 ) no = 10 ;
	pl_col_w[w->pl_index].req = no ;
	if( pl_col_w[w->pl_index].timer ){
		pl_col_w[w->pl_index].timer -- ;
		no = pl_col_w[w->pl_index].no ;
	} else {
		pl_col_w[w->pl_index].no = no ;
		pl_col_w[w->pl_index].timer = time ;
	}
	return no ;
}

/****************************************************************/
/*			A fighter's lines mixed with kind no's colour; some	*/
/*			characters have a second line						*/
/****************************************************************/
static void pl_col_on( PLAYER_WORK *w, int no )
{
	Uint8 *adrs ;
	int mix ;
	int col ;
	int ch ;
	int get ;

	mix = pl_col_data[no].mix ;
	get = pl_col_data[no].get ;
	col = pl_col_get_tbl[get]( w, no ) ;
	if( w->pl_color > 7 ) adrs = ( Uint8 * )Sys->edit_pal[w->pl_index] ;
	else adrs = w->pl_adrs->col_adrs + w->pl_color * 192 ;
	pl_col_line_mix( adrs, w->col_no, mix, col ) ;
	ch = w->pl_type ;
	if( ch == PL_HIBIKI || ch == PL_CHANG || ch == PL_VEGA || ch == PL_HAOHMARU || ch == PL_IORI || ch == PL_OROCHI_IORI ){
		if( w->pl_color > 7 ) adrs = w->pl_adrs->col_adrs ;
		else adrs = w->pl_adrs->col_adrs + w->pl_color * 192 ;
		adrs += 32 ;
		pl_col_line_mix( adrs, w->col_no + 1, mix, col ) ;
	}
}

/****************************************************************/
/*			A fighter's lines put back, once its effect ends	*/
/****************************************************************/
static void pl_col_off( PLAYER_WORK *w )
{
	if( pl_col_w[w->pl_index].old != pl_col_w[w->pl_index].no ) pl_col_reset( w ) ;
}

/****************************************************************/
/*			A fighter's lines put back							*/
/****************************************************************/
static void pl_col_reset( PLAYER_WORK *w )
{
	Uint8 *adrs ;
	int ch ;

	if( w->pl_color > 7 ) adrs = ( Uint8 * )Sys->edit_pal[w->pl_index] ;
	else adrs = w->pl_adrs->col_adrs + w->pl_color * 192 ;
	pl_col_line_set( adrs, w->col_no ) ;
	ch = w->pl_type ;
	if( ch == PL_HIBIKI || ch == PL_CHANG || ch == PL_VEGA || ch == PL_HAOHMARU || ch == PL_IORI || ch == PL_OROCHI_IORI ){
		if( w->pl_color > 7 ) adrs = w->pl_adrs->col_adrs ;
		else adrs = w->pl_adrs->col_adrs + w->pl_color * 192 ;
		adrs += 32 ;
		pl_col_line_set( adrs, w->col_no + 1 ) ;
	}
}

/****************************************************************/
/*			The kind's colour as it is							*/
/****************************************************************/
static Uint16 pl_col_fix( PLAYER_WORK *w, int no )
{
	return pl_col_data[no].col ;
}

/****************************************************************/
/*			A colour that swings between two reds every 40		*/
/*			frames												*/
/****************************************************************/
static Uint16 pl_col_pulse( PLAYER_WORK *w, int no )
{
	const Uint8 sh[4] = { 10, 5, 0 } ;
	int dir, t, i ;
	Uint8 a, b, c, d ;
	Uint16 col ;

	dir = pl_col_timer / 40 % 2 ;
	t = pl_col_timer % 40 ;
	col = 0x8000 ;
	for( i = 0 ; i < 3 ; i ++ ){
		a = 0xf2b3 >> sh[i] & 31 ;
		b = 0xf127 >> sh[i] & 31 ;
		d = ( a - b ) / 40.0f * t ;
		if( dir == 0 ) c = b + d & 31 ;
		else c = a - d & 31 ;
		col |= c << sh[i] ;
	}
	return col ;
}

/****************************************************************/
/*			A colour that blinks every 8 frames					*/
/****************************************************************/
static Uint16 pl_col_blink( PLAYER_WORK *w, int no )
{
	const Uint16 col[2] = { 0xb184, 0x8000 } ;
	int i ;

	i = pl_col_timer / 8 % 2 ;
	return col[i] ;
}

/****************************************************************/
/*			A grey that brightens as the kind's time runs out;	*/
/*			black while a kind is asked for						*/
/****************************************************************/
static Uint16 pl_col_fade( PLAYER_WORK *w, int no )
{
	Sint16 t ;
	Uint16 c ;

	if( pl_col_w[w->pl_index].req ) return 0x8000 ;
	else {
		t = 16 - pl_col_w[w->pl_index].timer ;
		c = t * 1.9375f ;
		c &= 31 ;
		return c << 10 | c << 5 | c | 0x8000U ;
	}
}

/****************************************************************/
/*			A line of 16 colours into col_work's line no, its	*/
/*			first clear											*/
/****************************************************************/
static void pl_col_line_set( void *col, int no )
{
	COL_WORK *cw = &col_work[no] ;
	Uint16 *adrs = col ;
	Uint16 *dst ;
	Uint32 j ;

	cw->trans_flag = 1 ;
	dst = cw->col ;
	*dst ++ = 0 ;
	adrs ++ ;
	for( j = 1 ; j < 16 ; j ++, dst ++ ){
		*dst = *adrs ++ ;
		*dst |= 0x8000 ;
	}
}

/****************************************************************/
/*			The same, each colour mixed with c					*/
/****************************************************************/
static void pl_col_line_mix( void *col, int no, int mix, Uint16 c )
{
	COL_WORK *cw = &col_work[no] ;
	Uint16 *adrs = col ;
	Uint16 *dst ;
	Uint32 j ;

	cw->trans_flag = 1 ;
	dst = cw->col ;
	*dst ++ = 0 ;
	adrs ++ ;
	j = 1 ;
	do {
		*dst = pl_col_mix_tbl[mix]( *adrs, c ) ;
		adrs ++ ;
		*dst++ |= 0x8000 ;
	} while( ++ j < 16 ) ;
}

/****************************************************************/
/*			col lit by src's brightness							*/
/****************************************************************/
static Uint16 col_light( Uint16 src, Uint16 col )
{
	Uint8 a[3], b[3], c[3] ;
	const Uint8 sh[4] = { 10, 5, 0 } ;
	Float max = 31.0f ;
	Uint16 res ;
	Float f ;
	int i ;

	for( i = 0 ; i < 3 ; i ++ ){
		a[i] = src >> sh[i] & 31 ;
		b[i] = col >> sh[i] & 31 ;
	}
	f = ( a[0] + a[1] + a[2] ) / 3.0f ;
	res = 0x8000 ;
	for( i = 0 ; i < 3 ; i ++ ){
		c[i] = ( 31 - b[i] ) / max * f ;
		c[i] += b[i] ;
		res |= c[i] << sh[i] ;
	}
	return res ;
}

/****************************************************************/
/*			col darkened by src's brightness					*/
/****************************************************************/
static Uint16 col_tint( Uint16 src, Uint16 col )
{
	Uint8 a[3], b[3], c[3] ;
	const Uint8 sh[4] = { 10, 5, 0 } ;
	Float max = 31.0f ;
	Uint16 res ;
	Float f ;
	int i ;

	for( i = 0 ; i < 3 ; i ++ ){
		a[i] = src >> sh[i] & 31 ;
		b[i] = col >> sh[i] & 31 ;
	}
	f = ( a[0] + a[1] + a[2] ) / 3.0f ;
	res = 0x8000 ;
	for( i = 0 ; i < 3 ; i ++ ){
		c[i] = ( int )( b[i] * ( f / max ) ) & 31 ;
		res |= c[i] << sh[i] ;
	}
	return res ;
}

/****************************************************************/
/*			Halfway between col_light's and col_tint's			*/
/****************************************************************/
static Uint16 col_half( Uint16 src, Uint16 col )
{
	Uint8 a[3], b[3], c[3] ;
	const Uint8 sh[4] = { 10, 5, 0 } ;
	Float max = 31.0f ;
	Uint16 res ;
	Float f ;
	Uint8 p, q ;
	int i ;

	for( i = 0 ; i < 3 ; i ++ ){
		a[i] = src >> sh[i] & 31 ;
		b[i] = col >> sh[i] & 31 ;
	}
	f = ( a[0] + a[1] + a[2] ) / 3.0f ;
	res = 0x8000 ;
	for( i = 0 ; i < 3 ; i ++ ){
		p = ( 31 - b[i] ) / max * f ;
		p += b[i] ;
		q = ( int )( b[i] * ( f / max ) ) & 31 ;
		c[i] = ( p + q ) / 2 ;
		res |= c[i] << sh[i] ;
	}
	return res ;
}

/****************************************************************/
/*			src times col										*/
/****************************************************************/
static Uint16 col_mul( Uint16 src, Uint16 col )
{
	Uint8 a[3], b[3], c[3] ;
	const Uint8 sh[4] = { 10, 5, 0 } ;
	Float max = 31.0f ;
	Uint16 res ;
	int i ;

	for( i = 0 ; i < 3 ; i ++ ){
		a[i] = src >> sh[i] & 31 ;
		b[i] = col >> sh[i] & 31 ;
	}
	res = 0x8000 ;
	for( i = 0 ; i < 3 ; i ++ ){
		c[i] = ( int )( a[i] / max * b[i] ) & 31 ;
		res |= c[i] << sh[i] ;
	}
	return res ;
}

/****************************************************************/
/*			src screened with col								*/
/****************************************************************/
static Uint16 col_screen( Uint16 src, Uint16 col )
{
	Uint8 a[3], b[3], c[3] ;
	const Uint8 sh[4] = { 10, 5, 0 } ;
	Float max = 31.0f ;
	Uint16 res ;
	int i ;

	for( i = 0 ; i < 3 ; i ++ ){
		a[i] = src >> sh[i] & 31 ;
		b[i] = col >> sh[i] & 31 ;
	}
	res = 0x8000 ;
	for( i = 0 ; i < 3 ; i ++ ){
		c[i] = ( 31 - b[i] ) / max * a[i] ;
		c[i] += b[i] ;
		res |= c[i] << sh[i] ;
	}
	return res ;
}

/****************************************************************/
/*			src's negative										*/
/****************************************************************/
static Uint16 col_rev( Uint16 src, Uint16 col )
{
	const Uint8 sh[4] = { 10, 5, 0 } ;
	Uint16 res ;
	Uint8 a, c ;
	int i ;

	res = 0x8000 ;
	for( i = 0 ; i < 3 ; i ++ ){
		a = src >> sh[i] & 31 ;
		c = 31 - a ;
		res |= c << sh[i] ;
	}
	return res ;
}

/****************************************************************/
/*			src's brightness, its colour scaled by col			*/
/****************************************************************/
static Uint16 col_contrast( Uint16 src, Uint16 col )
{
	Uint8 a[3], b[3], c[3] ;
	const Uint8 sh[4] = { 10, 5, 0 } ;
	Float max = 31.0f ;
	Uint16 res ;
	Float f ;
	int i ;

	for( i = 0 ; i < 3 ; i ++ ){
		a[i] = src >> sh[i] & 31 ;
		b[i] = col >> sh[i] & 31 ;
	}
	f = ( a[0] + a[1] + a[2] ) / 3.0f ;
	res = 0x8000 ;
	for( i = 0 ; i < 3 ; i ++ ){
		c[i] = f + ( a[i] - f ) / max * b[i] ;
		res |= c[i] << sh[i] ;
	}
	return res ;
}
