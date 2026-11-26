/* The screen's fades: a colour over the screen that clears or covers it over a number of frames,
   and the wipe between scenes, nine bars of list 9 that close over the screen and open again. */
#include "system.h"
#include "work.h"
#include "scr.h"
#include "pl_work.h"

extern void *memset( void *s, int c, unsigned long n ) ;
extern void sound_lock( void ) ;
extern void sound_unlock( void ) ;

/* the fade's drawing goes on the second queue on the Dreamcast */
#ifdef CVS2_REV2
#define FADE_TRANS_SET( func )	SysTransSet2( func )
#else
#define FADE_TRANS_SET( func )	SysTransSet( func )
#endif

static void fade_0( void ) ;
static void fade_1( void ) ;
static void screen_stop_in( void ) ;
static void screen_stop_out( void ) ;
static void screen_stop_here( void ) ;
static void screen_wipe_in( void ) ;
static void fade_6( void ) ;
static void wipe_in00( void ) ;
static void wipe_out_1( void ) ;
static void wipe_in02( void ) ;
static void wipe_out00( void ) ;
static void wipe_out01( void ) ;
static void wipe_out02( void ) ;
static void wipe_screen_mv( PLAYER_WORK *w ) ;

/****************************************************************/
/*			Stop the fade and the wipe							*/
/****************************************************************/
void screen_init( void )
{
	memset( &fade_work, 0, sizeof( fade_work ) ) ;
	Work_chain_init( 9 ) ;
}

/****************************************************************/
/*			Start a fade of colour col over time frames, of		*/
/*			the kind out										*/
/****************************************************************/
void fade_set( int col, int time, int out )
{
	FADE_WORK *fw = &fade_work ;

	fw->on = 1 ;
	fw->col = col ;
	fw->cnt = time ;
	fw->time = time ;
	fw->out = out ;
	fw->step = 0 ;
	if( out < 2 ) return ;
	FADE_TRANS_SET( scene_disp_box ) ;
}

/*--------------------------------------------------------------*/
/*			Kind 0: the colour clears							*/
/*--------------------------------------------------------------*/
static void fade_0( void )
{
	FADE_WORK *fw = &fade_work ;
	Uint32 alpha ;
	Uint32 cnt ;

	if( fw->cnt > 0 ) fw->cnt -- ;
	cnt = fw->cnt ;
	if( !cnt ){
		fw->on = 0 ;
		return ;
	}
	alpha = cnt * 255 / fw->time ;
	fw->col &= 0xffffff ;
	fw->col |= ( Uint8 )alpha << 24 ;
	FADE_TRANS_SET( scene_disp_box ) ;
}

/*--------------------------------------------------------------*/
/*			Kind 1: the colour covers the screen and stays		*/
/*--------------------------------------------------------------*/
static void fade_1( void )
{
	FADE_WORK *fw = &fade_work ;
	Uint32 alpha ;

	if( fw->cnt > 0 ) fw->cnt -- ;
	alpha = ( fw->time - fw->cnt ) * 255 / fw->time ;
	fw->col &= 0xffffff ;
	fw->col |= ( Uint8 )alpha << 24 ;
	FADE_TRANS_SET( scene_disp_box ) ;
}

/*--------------------------------------------------------------*/
/*			Kind 2: kind 0's colour, not drawn					*/
/*--------------------------------------------------------------*/
static void screen_stop_in( void )
{
	FADE_WORK *fw = &fade_work ;
	Uint32 alpha ;
	Uint32 cnt ;

	if( fw->cnt > 0 ) fw->cnt -- ;
	cnt = fw->cnt ;
	if( !cnt ){
		fw->on = 0 ;
		return ;
	}
	alpha = cnt * 255 / fw->time ;
	fw->col &= 0xffffff ;
	fw->col |= ( Uint8 )alpha << 24 ;
}

/*--------------------------------------------------------------*/
/*			Kind 3: kind 1's colour, not drawn, which ends		*/
/*--------------------------------------------------------------*/
static void screen_stop_out( void )
{
	FADE_WORK *fw = &fade_work ;
	Uint32 alpha ;
	Uint32 cnt ;

	if( fw->cnt > 0 ) fw->cnt -- ;
	cnt = fw->cnt ;
	if( !cnt ){
		fw->on = 0 ;
		return ;
	}
	alpha = ( fw->time - cnt ) * 255 / fw->time ;
	fw->col &= 0xffffff ;
	fw->col |= ( Uint8 )alpha << 24 ;
}

/*--------------------------------------------------------------*/
/*			Kind 4: nothing										*/
/*--------------------------------------------------------------*/
static void screen_stop_here( void )
{
}

/*--------------------------------------------------------------*/
/*			Kind 5: the wipe closes over the screen				*/
/*--------------------------------------------------------------*/
static void screen_wipe_in( void )
{
	static void ( *wipe_out_jmp[] )( void ) = {
		wipe_in00, wipe_out_1, wipe_in02,
	} ;

	Sys->entry_stop = 1 ;
	wipe_out_jmp[fade_work.step]() ;
	FADE_TRANS_SET( scene_disp_i ) ;
}

/*--------------------------------------------------------------*/
/*			The bars set, closing								*/
/*--------------------------------------------------------------*/
static void wipe_in00( void )
{
	PLAYER_WORK *w ;
	int i ;

#ifndef CVS2_REV2
	scene_load( SCENE_FADE ) ;
#endif
	Work_chain_init( 9 ) ;
	for( i = 0 ; i < 9 ; i ++ ){
		if( ( w = Pull_work( 0, 9, 0 ) ) == 0 ) return ;
		w->work_func = wipe_screen_mv ;
		/* a wipe piece's bytes: type its number, sub_no 1 as the wipe opens */
		w->type = i ;
		w->sub_no = 0 ;
	}
	fade_work.cnt = 32 ;
	fade_work.step ++ ;
	Work_move( 9 ) ;
}

/*--------------------------------------------------------------*/
/*			The bars close										*/
/*--------------------------------------------------------------*/
static void wipe_out_1( void )
{
	if( fade_work.cnt <= 1 ) fade_work.step ++ ;
	else fade_work.cnt -- ;
	Work_move( 9 ) ;
}

/*--------------------------------------------------------------*/
/*			Closed: the fade ends								*/
/*--------------------------------------------------------------*/
static void wipe_in02( void )
{
	fade_work.step = 0 ;
	fade_work.cnt = 0 ;
	fade_work.on = 0 ;
	if( Sys->play_side ) Sys->entry_stop = 0 ;
	screen_init() ;
}

/*--------------------------------------------------------------*/
/*			Kind 6: the wipe opens								*/
/*--------------------------------------------------------------*/
static void fade_6( void )
{
	static void ( *wipe_in_jmp[] )( void ) = {
		wipe_out00, wipe_out01, wipe_out02,
	} ;

	Sys->entry_stop = 1 ;
	wipe_in_jmp[fade_work.step]() ;
	FADE_TRANS_SET( scene_disp_i ) ;
}

/*--------------------------------------------------------------*/
/*			The bars set, opening, and the sounds stopped		*/
/*--------------------------------------------------------------*/
static void wipe_out00( void )
{
	PLAYER_WORK *w ;
	int i ;

#ifndef CVS2_REV2
	scene_load( SCENE_FADE ) ;
#endif
	Work_chain_init( 9 ) ;
	for( i = 0 ; i < 9 ; i ++ ){
		if( ( w = Pull_work( 0, 9, 0 ) ) == 0 ) return ;
		w->work_func = wipe_screen_mv ;
		w->type = i ;
		w->sub_no = 1 ;
	}
	se_all_off() ;
	CpSnd_cm_sd_Req( 158, 8 ) ;
	sound_lock() ;
	fade_work.cnt = 40 ;
	fade_work.step ++ ;
	Work_move( 9 ) ;
}

/*--------------------------------------------------------------*/
/*			The bars open										*/
/*--------------------------------------------------------------*/
static void wipe_out01( void )
{
	if( fade_work.cnt <= 1 ) fade_work.step ++ ;
	else fade_work.cnt -- ;
	Work_move( 9 ) ;
}

/*--------------------------------------------------------------*/
/*			Open: the sounds may start again					*/
/*--------------------------------------------------------------*/
static void wipe_out02( void )
{
	sound_unlock() ;
	fade_work.cnt = 0 ;
	Work_move( 9 ) ;
}

/****************************************************************/
/*			Run the fade, by its kind							*/
/****************************************************************/
void fade_move( void )
{
	static void ( *fade_jmp[] )( void ) = {
		fade_0, fade_1, screen_stop_in, screen_stop_out, screen_stop_here, screen_wipe_in, fade_6,
	} ;

	if( !fade_work.on ) return ;
	fade_jmp[fade_work.out]() ;
}

/****************************************************************/
/*			The frames the fade has left						*/
/****************************************************************/
Uint32 fade_cnt( void )
{
	return fade_work.cnt ;
}

/****************************************************************/
/*			A bar of the wipe: it waits, then slides in or out	*/
/*			across the screen									*/
/****************************************************************/
static void wipe_screen_mv( PLAYER_WORK *w )
{
	static VEC3 wipe_pos[9] = {
		{ -0.852f, 0.0f, -0.8f },
		{ -0.568f, 0.0f, -0.8f },
		{ -0.284f, 0.0f, -0.8f },
		{ 0.0f, 0.0f, -0.8f },
		{ 0.284f, 0.0f, -0.8f },
		{ 0.568f, 0.0f, -0.8f },
		{ 0.852f, 0.0f, -0.8f },
		{ -1.15f, 0.0f, -0.8f },
		{ 1.15f, 0.0f, -0.8f },
	} ;
	static Sint16 wipe_time[9] = { 30, 25, 20, 15, 10, 5, 0, 0, 0 } ;
	static Sint16 wipe_wait[2][9] = {
		{ 0, 4, 8, 12, 10, 6, 2, 0, 0 },
		{ 12, 8, 4, 0, 2, 6, 10, 0, 0 },
	} ;

	if( w->sub_no ){
		switch( w->routine_0 ){
		case 0:
			w->timer0 = 0 ;
			w->timer1 = 0 ;
			w->routine_0 ++ ;
			w->disp_flag = 1 ;
			if( 0 ) w->disp_flag = 1 ;	/* left out of the build */
			w->obj_flag |= OBJ_POS ;
			w->obj_no = 0 ;
			w->obj = fade_head->obj[0] ;
			w->pos = wipe_pos[7] ;
			if( w->type > 6 ){
				w->routine_0 = 3 ;
				break ;
			}
			w->spd.x = ( wipe_pos[w->type].x - w->pos.x ) / 5.0f ;
			w->timer0 = wipe_time[w->type] ;
			w->timer1 = 5 ;
			break ;
		case 1:
			if( -- w->timer0 < 0 ) w->routine_0 ++ ;
			break ;
		case 2:
			w->pos.x += w->spd.x ;
			if( -- w->timer1 <= 0 ) w->routine_0 ++ ;
			break ;
		case 3:
			break ;
		}
	} else {
		switch( w->routine_0 ){
		case 0:
			w->timer0 = 0 ;
			w->timer1 = 0 ;
			w->routine_0 ++ ;
			w->disp_flag = 1 ;
			w->obj_flag |= OBJ_POS ;
			w->obj_no = 0 ;
			w->obj = fade_head->obj[0] ;
			w->pos = wipe_pos[w->type] ;
			if( w->type > 6 ){
				w->routine_0 = 3 ;
				break ;
			}
			w->timer0 = wipe_wait[0][w->type] * 2 ;
			w->timer1 = ( 24 - wipe_wait[1][w->type] * 2 ) / 2 ;
			if( w->type > 3 ) w->spd.x = ( wipe_pos[8].x - w->pos.x ) / w->timer1 ;
			else w->spd.x = ( wipe_pos[7].x - w->pos.x ) / w->timer1 ;
			break ;
		case 1:
			if( -- w->timer0 < 0 ) w->routine_0 ++ ;
			break ;
		case 2:
			w->pos.x += w->spd.x ;
			if( -- w->timer1 <= 0 ) w->routine_0 ++ ;
			break ;
		case 3:
			break ;
		}
	}
}
