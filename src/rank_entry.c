/* A side's game as a ranking entry, and the entry put in its place in the score's ranking of its
   match kind and in the wins' ranking, the entries below it moved down. On the Dreamcast, a game
   played with other settings than the first is marked, and kept out of the rankings, and the
   survival has rankings of its own. */
#include "system.h"
#include "work.h"
#include "pl_work.h"

static int rank_ng_ck( PLAYER_WORK *pl_w ) ;
#ifdef TARGET_DC
static int surv_rank_ck( PLAYER_WORK *pl_w, RANK_DATA *rd ) ;
#endif

/****************************************************************/
/*			The side's game as its ranking entry				*/
/****************************************************************/
void rank_data_set( PLAYER_WORK *pl_w )
{
	pl_w->rank.score = pl_w->gp_point ;
	pl_w->rank.ending_flag = 0 ;
	if( Sys->ending_flag ){
		pl_w->rank.score = pl_w->gp_point ;	/* stored again */
		if( Sys->ending_type ) pl_w->rank.ending_flag = ( Sys->ending_type - 1 >> 1 ) + 1 ;
		if( !Sys->entry_flag ) pl_w->rank.ending_flag |= 0x80 ;
	}
	pl_w->rank.rank_ng = 0 ;
#ifdef TARGET_DC
	/* any setting not at its default marks the entry */
	if( Sys->difficulty != option_def.difficulty ) pl_w->rank.rank_ng = 1 ;
	else {
		if( Sys->round_time_no != option_def.round_time_no ){ pl_w->rank.rank_ng = 1 ; return ; }
		if( Sys->damage_level == option_def.damage_level ) return ;
		else pl_w->rank.rank_ng = 1 ;
	}
#endif
}

/****************************************************************/
/*			The entry in the score's ranking, at its place		*/
/****************************************************************/
void rank_entry( PLAYER_WORK *pl_w )
{
	RANK_DATA *rd ;
	RANK_DATA *up ;
	int rank ;

	rank = pl_w->score_rank ;
#ifdef TARGET_DC
	if( !Sys->battle_type ) up = rd = &rank_data[0][rank] ;
	else if( Sys->battle_type == BATTLE_SINGLE ) up = rd = &rank_data[1][rank] ;
	else up = rd = &rank_data[2][rank] ;
	up -- ;
#else
	rd = &rank_data[Sys->battle_type][rank] ;
	up = rd - 1 ;
#endif
	if( !rank_ng_ck( pl_w ) ){
		do {
			if( up->score > pl_w->rank.score ) break ;
			*rd = *up ;
			rd = up ;
			up -- ;
		} while( -- rank ) ;
		rd->score = pl_w->rank.score ;
		rd->ending_flag = pl_w->rank.ending_flag ;
		rd->win_cnt = pl_w->rank.win_cnt ;
		rd->groove = pl_w->rank.groove ;
		rd->member[0] = pl_w->rank.member[0] ;
		rd->member[1] = pl_w->rank.member[1] ;
		rd->member[2] = pl_w->rank.member[2] ;
		rd->member[3] = pl_w->rank.member[3] ;
		rd->name[0] = 2 ;
		rd->name[1] = 0 ;
		rd->name[2] = 15 ;
		rd->name[3] = 42 ;
#ifdef TARGET_DC
		rd->rank_ng = pl_w->rank.rank_ng ;
#endif
	}
	pl_w->score_rank = rank ;
}

/****************************************************************/
/*			The entry in the wins' ranking, at its place		*/
/****************************************************************/
void vs_rank_entry( PLAYER_WORK *pl_w )
{
	RANK_DATA *rd ;
	RANK_DATA *up ;
	int rank ;

	rank = pl_w->win_rank ;
#ifdef TARGET_DC
	if( !Sys->battle_type ) up = rd = &rank_data[3][rank] ;
	else if( Sys->battle_type == BATTLE_SINGLE ) up = rd = &rank_data[4][rank] ;
	else up = rd = &rank_data[5][rank] ;
	up -- ;
#else
	rd = &rank_data[3][rank] ;
	up = rd - 1 ;
#endif
	if( !rank_ng_ck( pl_w ) ){
		do {
			if( up->win_cnt > pl_w->rank.win_cnt ) break ;
			*rd = *up ;
			rd = up ;
			up -- ;
		} while( -- rank ) ;
		rd->score = pl_w->rank.score ;
		rd->ending_flag = 0 ;
		rd->win_cnt = pl_w->rank.win_cnt ;
		rd->groove = pl_w->rank.groove ;
		rd->member[0] = pl_w->rank.member[0] ;
		rd->member[1] = pl_w->rank.member[1] ;
		rd->member[2] = pl_w->rank.member[2] ;
		rd->member[3] = pl_w->rank.member[3] ;
		rd->name[0] = 2 ;
		rd->name[1] = 14 ;
		rd->name[2] = 12 ;
		rd->name[3] = 42 ;
#ifdef TARGET_DC
		rd->rank_ng = pl_w->rank.rank_ng ;
#endif
	}
	pl_w->win_rank = rank ;
}

/*--------------------------------------------------------------*/
/*			Set if the entry is kept out of the rankings: never	*/
/*--------------------------------------------------------------*/
#ifdef TARGET_DC
/*--------------------------------------------------------------*/
/*			Set if the game was played with other settings		*/
/*			than the first, and the entry marked so				*/
/*--------------------------------------------------------------*/
static int rank_ng_ck( PLAYER_WORK *pl_w )
{
	if( Sys->vital_mode[0] != option_def.vital_mode_1p ) goto ng ;
	if( Sys->dummy_guard[0] != option_def.dummy_guard_1p ) goto ng ;
	if( Sys->gauge_mode[0] != option_def.gauge_mode_1p ) goto ng ;
	if( Sys->guard_gauge_mode[0] != option_def.guard_gauge_mode_1p ) goto ng ;
	if( Sys->vital_mode[1] != option_def.vital_mode_2p ) goto ng ;
	if( Sys->dummy_guard[1] != option_def.dummy_guard_2p ) goto ng ;
	if( Sys->gauge_mode[1] != option_def.gauge_mode_2p ) goto ng ;
	if( Sys->guard_gauge_mode[1] != option_def.guard_gauge_mode_2p ) goto ng ;
	return 0 ;
ng :
	pl_w->rank.rank_ng = 1 ;
	return 1 ;
}

/****************************************************************/
/*			The entry in survival's ranking, at its place		*/
/****************************************************************/
void surv_rank_entry( PLAYER_WORK *pl_w )
{
	RANK_DATA *rd ;
	RANK_DATA *up ;
	int rank ;

	if( Sys->home_mode != HOME_SURVIVAL ) return ;
	rank = pl_w->best_rank ;
	if( !Sys->battle_type ) up = rd = &rank_data[6][rank] ;
	else if( Sys->battle_type == BATTLE_SINGLE ) up = rd = &rank_data[7][rank] ;
	up -- ;
	if( surv_rank_ck( pl_w, up ) && !rank_ng_ck( pl_w ) ){
		do {
			if( !surv_rank_ck( pl_w, up ) ) break ;
			*rd = *up ;
			rd = up ;
			up -- ;
		} while( -- rank ) ;
		rd->score = pl_w->rank.score ;
		rd->ending_flag = pl_w->rank.ending_flag ;
		rd->win_cnt = pl_w->rank.win_cnt ;
		rd->groove = pl_w->rank.groove ;
		rd->member[0] = pl_w->rank.member[0] ;
		rd->member[1] = pl_w->rank.member[1] ;
		rd->member[2] = pl_w->rank.member[2] ;
		rd->member[3] = pl_w->rank.member[3] ;
		rd->surv_time = pl_w->rank.surv_time ;
		rd->rank_ng = pl_w->rank.rank_ng ;
		rd->surv_win_cnt = pl_w->rank.surv_win_cnt ;
		rd->name[0] = 2 ;
		rd->name[1] = 0 ;
		rd->name[2] = 15 ;
		rd->name[3] = 42 ;
	}
	pl_w->best_rank = rank ;
}

/*--------------------------------------------------------------*/
/*			Set if the side's survival beats the entry rd: more	*/
/*			wins, or as many in less time, or in as much time	*/
/*			with a higher score									*/
/*--------------------------------------------------------------*/
static int surv_rank_ck( PLAYER_WORK *pl_w, RANK_DATA *rd )
{
	if( pl_w->rank.surv_win_cnt > rd->surv_win_cnt ) goto ok ;
	if( pl_w->rank.surv_win_cnt < rd->surv_win_cnt ) goto ng ;
	if( pl_w->rank.surv_time < rd->surv_time ) goto ok ;
	if( pl_w->rank.surv_time > rd->surv_time ) goto ng ;
	if( pl_w->rank.score <= rd->score ) goto ng ;
ok :
	return 1 ;
ng :
	return 0 ;
}
#else
/*--------------------------------------------------------------*/
/*			Set if the entry is kept out of the rankings: never	*/
/*--------------------------------------------------------------*/
static int rank_ng_ck( PLAYER_WORK *pl_w )
{
#ifndef TARGET_US
	pl_w->rank.rank_ng = 0 ;
#endif
	return 0 ;
}
#endif
