/* The select's last step: each side shares its team's ratio among its members, then the select
   waits, fades and ends. */
#include "system.h"
#include "scr.h"
#include "key.h"
#include "player.h"
#include "select.h"

extern void sel_back_set( void ) ;

static void sel_end_side( PLAYER_WORK *w ) ;
static void sel_end_0( PLAYER_WORK *w ) ;
static void sel_end_1( PLAYER_WORK *w ) ;
static void sel_end_2( PLAYER_WORK *w ) ;
static void sel_end_3( PLAYER_WORK *w ) ;
static void sel_end_4( PLAYER_WORK *w ) ;
static void sel_end_init( PLAYER_WORK *w ) ;

/* each member's ratio, less one, by the team's members and the side's choice */
Sint8 sel_ratio_tbl[3][3][3] = {
	{ { 3, -1, -1 }, { 3, -1, -1 }, { 3, -1, -1 } },
	{ { 1, 1, -1 }, { 2, 0, -1 }, { 0, 2, -1 } },
	{ { 1, 0, 0 }, { 0, 1, 0 }, { 0, 0, 1 } },
} ;

/****************************************************************/
/*			The ratios chosen, the wait and the fade			*/
/****************************************************************/
void sel_end_move( void )
{
	int i ;

	switch( sel_w.routine_no[2] ){
	case 0:
		sel_w.routine_no[2] ++ ;
		sel_w.wait_timer = 1200 ;
		sel_end_init( &pl_work[0] ) ;
		sel_end_init( &pl_work[1] ) ;
		sel_back_set() ;
		sel_ratio_obj_set() ;
		sel_ratio_mark_set() ;
		break ;
	case 1:
		if( sel_w.timer > 120 ){
			sel_w.wait_timer -- ;
			if( sel_w.wait_timer <= 0 ) sel_w.wait_timer = 0 ;
		}
		for( i = 0 ; i < 2 ; i ++ ) sel_end_side( &pl_work[i] ) ;
		if( sel_w.ratio_side == 3 ){
			sel_w.routine_no[2] ++ ;
			if( sel_w.timer < 120 ) sel_w.wait_timer = 160 - sel_w.timer ;
			else sel_w.wait_timer = 40 ;
		}
		break ;
	case 2:
		sel_w.wait_timer -- ;
		if( ( Sint16 )sel_w.wait_timer <= 0 ){
			sel_w.routine_no[2] ++ ;
			fade_set( 0, 40, 6 ) ;
		}
		break ;
	case 3:
		if( fade_cnt() == 0 ){
			sel_w.wait_timer = 0 ;
			sel_w.ratio_side = 48 ;
		}
		break ;
	}
}

/****************************************************************/
/*			A side's step in the ratio's choice					*/
/****************************************************************/
static void sel_end_side( PLAYER_WORK *w )
{
	static void ( *sel_end_jmp[] )( PLAYER_WORK *w ) = {
		sel_end_0, sel_end_1, sel_end_2, sel_end_3, sel_end_4,
	} ;

	sel_end_jmp[sel_w.side_step[w->pl_index]]( w ) ;
}

/*--------------------------------------------------------------*/
/*			A side that chooses starts at its first choice; a	*/
/*			side with no choice is done at once					*/
/*--------------------------------------------------------------*/
static void sel_end_0( PLAYER_WORK *w )
{
	sel_w.side_step[w->pl_index] ++ ;
	if( !sel_start_ck( w ) || !sel_ratio_ck( w ) ){
		sel_w.side_step[w->pl_index] = 3 ;
		sel_ratio_ok_set( w ) ;
	} else sel_w.ratio_sel[w->pl_index] = 0 ;
}

/*--------------------------------------------------------------*/
/*			The wait till the select has run 120 frames			*/
/*--------------------------------------------------------------*/
static void sel_end_1( PLAYER_WORK *w )
{
	if( sel_w.timer > 120 ) sel_w.side_step[w->pl_index] ++ ;
}

/*--------------------------------------------------------------*/
/*			The choice moved left and right, and chosen; the	*/
/*			time running out chooses it							*/
/*--------------------------------------------------------------*/
static void sel_end_2( PLAYER_WORK *w )
{
	if( sel_w.wait_timer <= 0 ){
		sel_w.side_step[w->pl_index] ++ ;
		sel_ratio_ok_set( w ) ;
		return ;
	}
	if( !sel_w.side_timer[w->pl_index] ){
		if( w->side_sw->on & ( KEY_START | KEY_BUTTON ) ){
			sel_w.side_step[w->pl_index] ++ ;
			sel_ratio_ok_set( w ) ;
		} else if( ( w->side_sw->on | w->side_sw->rep ) & KEY_LEFT ){
			sel_w.ratio_sel[w->pl_index] -- ;
			sel_w.side_timer[w->pl_index] = 1 ;
			na_req( w->pl_index << 2, 8, 0 ) ;
		} else if( ( w->side_sw->on | w->side_sw->rep ) & KEY_RIGHT ){
			sel_w.ratio_sel[w->pl_index] ++ ;
			sel_w.side_timer[w->pl_index] = 1 ;
			na_req( w->pl_index << 2, 8, 0 ) ;
		}
		sel_w.ratio_sel[w->pl_index] = ( sel_w.ratio_sel[w->pl_index] + 3 ) % 3 ;
	} else sel_w.side_timer[w->pl_index] -- ;
}

/*--------------------------------------------------------------*/
/*			The side done, its members' ratios set from its		*/
/*			choice												*/
/*--------------------------------------------------------------*/
static void sel_end_3( PLAYER_WORK *w )
{
	int i ;

	sel_w.side_step[w->pl_index] ++ ;
	sel_w.ratio_side |= 1 << w->pl_index ;
	if( Sys->play_side & w->side_bit ) return ;
	for( i = 0 ; i < 3 ; i ++ ) w->team_ratio[i] = sel_ratio_tbl[w->team_cnt - 1][sel_w.ratio_sel[w->pl_index]][i] ;
}

/*--------------------------------------------------------------*/
/*			Done												*/
/*--------------------------------------------------------------*/
static void sel_end_4( PLAYER_WORK *w )
{
}

/****************************************************************/
/*			A side's first choice, the one its members' ratios	*/
/*			already give										*/
/****************************************************************/
static void sel_end_init( PLAYER_WORK *w )
{
	Sint8 ret ;

	ret = sel_ratio_ck( w ) ;
	if( !ret ) sel_w.ratio_sel[w->pl_index] = 0 ;
	if( Sys->play_side & w->side_bit ) return ;
	if( Sys->new_side & ( 1 << w->pl_index ) ) return ;
	switch( w->team_cnt ){
	case 1:
		sel_w.ratio_sel[w->pl_index] = 0 ;
		break ;
	case 2:
		switch( w->team_ratio[0] ){
		case 2:
			sel_w.ratio_sel[w->pl_index] = 1 ;
			break ;
		case 0:
			sel_w.ratio_sel[w->pl_index] = 2 ;
			break ;
		case 1:
		default:
			sel_w.ratio_sel[w->pl_index] = 0 ;
			break ;
		}
		break ;
	case 3:
		switch( w->team_ratio[0] ){
		case 0:
			if( w->team_ratio[1] == 1 ) sel_w.ratio_sel[w->pl_index] = 1 ;
			else sel_w.ratio_sel[w->pl_index] = 2 ;
			break ;
		case 1:
		default:
			sel_w.ratio_sel[w->pl_index] = 0 ;
			break ;
		}
		break ;
	default:
		w->team_cnt = 1 ;
		w->team_pl_type[0] = PL_RYU ;
		sel_w.ratio_sel[w->pl_index] = 0 ;
		break ;
	}
}

/****************************************************************/
/*			Set if the side started the game					*/
/****************************************************************/
Sint8 sel_start_ck( PLAYER_WORK *w )
{
	if( Sys->new_side & ( 1 << w->pl_index ) ) return 1 ;
	return 0 ;
}

/****************************************************************/
/*			Set if the side's team has a ratio to share			*/
/****************************************************************/
Sint8 sel_ratio_ck( PLAYER_WORK *w )
{
	if( w->team_cnt == 1 ) return 0 ;
	return 1 ;
}
