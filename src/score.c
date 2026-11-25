/* The fight's score and time: the points a side scores, the round's time, the score's digits and
   its messages as points are scored, the versus wins, the single match's win marks and the ratio
   match's damage rates, each a work of list 5. */
#include "system.h"
#include "work.h"
#include "player.h"

/* the score's own data */
typedef struct {
	Sint8	num[7] ;	/* its digits from the highest, -1 not shown */
} SCORE_WORK ;
#define SCORE_WK( w )	( ( SCORE_WORK * )&( w )->rate_x )

static void time_main( PLAYER_WORK *ew ) ;
static void score_frame_main( PLAYER_WORK *ew ) ;
static void score_main( PLAYER_WORK *ew ) ;
static void score_num_main( PLAYER_WORK *ew ) ;
static void vs_frame_main( PLAYER_WORK *ew ) ;
static void vs_win_main( PLAYER_WORK *ew ) ;
static void score_mes_main( PLAYER_WORK *ew ) ;
static void score_mark_main( PLAYER_WORK *ew ) ;
static void win_mark_main( PLAYER_WORK *ew ) ;
static void rate_main( PLAYER_WORK *ew ) ;

static Sint8 score_flag ;	/* set for a frame as points are scored */
static Sint8 score_no ;		/* the kind of points scored */

/****************************************************************/
/*			Points to a side's score							*/
/****************************************************************/
void score_add( PLAYER_WORK *w, Sint32 pts, int no )
{
	if( w->cpu_flag ) return ;
	if( Sys->vs_flag ) return ;
#ifdef TARGET_DC
	if( Sys->home_mode == HOME_TRAINING ) return ;
#endif
	w->gp_point += pts ;
	if( w->gp_point < -999999 ) w->gp_point = -999999 ;
	if( w->gp_point >= 10000000 ) w->gp_point = 9999999 ;
	if( no >= 0 ){
		score_flag = 1 ;
		score_no = no ;
	}
}

/****************************************************************/
/*			The score's message, with no points					*/
/****************************************************************/
void score_flag_set( PLAYER_WORK *w, Sint8 no )
{
	if( w->cpu_flag ) return ;
	if( Sys->vs_flag ) return ;
#ifdef TARGET_DC
	if( Sys->home_mode == HOME_TRAINING ) return ;
#endif
	score_flag = 1 ;
	score_no = no ;
}

/****************************************************************/
/*			The score and time set								*/
/****************************************************************/
void score_disp_set( void )
{
	static VEC3 time_pos[3] = {
		{ -1.5f, 0.0f, 0.0f }, { 7.0f, 0.0f, 0.0f }, { 15.5f, 0.0f, 0.0f },
	} ;
	static VEC3 score_pos[12] = {
		{ 0.0f, -0.4f, 0.0f }, { 3.5f, -0.4f, -0.005f }, { 7.0f, -0.4f, -0.01f }, { 10.5f, -0.4f, -0.015f },
		{ 0.0f, -0.4f, 0.0f }, { 2.45f, -0.4f, -0.005f }, { 4.9f, -0.4f, -0.01f },
		{ 0.0f, -0.4f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
	} ;
	static VEC3 win_pos[4 * 2] = {
		{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
		{ -39.9f, 65.8f, -100.0f }, { 25.4f, 65.8f, -100.0f },
		{ -37.1f, 65.8f, -100.0f }, { 28.2f, 65.8f, -100.0f },
		{ -34.3f, 65.8f, -100.0f }, { 31.0f, 65.8f, -100.0f },
	} ;
	PLAYER_WORK *w, *sw, *pl_w, *bw ;
	int i, j ;

	/* the works' bytes: sub_no a digit's place, type a side or a message's kind, sub_type a win mark's number, dir a blink's toggle */
#ifdef TARGET_DC
	score_no = 0 ;
	score_flag = 0 ;
#else
	score_flag = score_no = 0 ;
#endif
	if( ( w = work_get( 0, 5, 1 ) ) == 0 ) return ;
	w->work_func = score_frame_main ;
	w->obj_flag |= OBJ_POS ;
	w->sub_no = 0 ;
	if( Sys->round_time_no == 3 ){
		if( ( w = work_get( 0, 5, 1 ) ) == 0 ) return ;
		w->work_func = time_main ;
		w->sub_no = 0 ;
	} else {
		for( i = 0 ; i < 3 ; i ++ ){
			if( ( w = work_get( 0, 5, 1 ) ) == 0 ) return ;
			w->work_func = time_main ;
			w->obj_flag |= OBJ_POS ;
			w->sub_no = i ;
			w->pos = time_pos[i] ;
		}
	}
#ifdef TARGET_DC
	if( Sys->home_mode == HOME_TRAINING ) goto vs_set ;	/* no score in home mode 3: the vs frame instead */
#endif
	if( !Sys->vs_flag ){
		if( ( w = work_get( 0, 5, 1 ) ) == 0 ) return ;
		w->work_func = score_main ;
		if( Sys->play_side & 1 ){
			w->ef_w = &pl_work[0] ;
			pl_w = &pl_work[0] ;
		} else {
			w->ef_w = &pl_work[1] ;
			pl_w = &pl_work[1] ;
		}
		sw = w ;
		for( i = 0 ; i < 12 ; i ++ ){
			bw = w ;
			if( ( w = work_get( bw, 5, 2 ) ) == 0 ) return ;
			w->work_func = score_num_main ;
			w->obj_flag |= OBJ_POS ;
			w->sub_no = i ;
			w->pos = score_pos[i] ;
			w->disp_flag = 1 ;
			w->master_w = sw ;
			w->ef_w = pl_w ;
		}
		if( ( w = work_get( 0, 5, 1 ) ) == 0 ) return ;
		w->work_func = score_mark_main ;
		w->char_side = pl_w->pl_index ;
		w->ef_w = pl_w ;
		if( ( w = work_get( 0, 5, 1 ) ) == 0 ) return ;
		w->work_func = score_mes_main ;
		w->char_side = pl_w->pl_index ;
		w->ef_w = pl_w ;
#ifdef TARGET_DC
		/* survival counts its wins too */
		if( Sys->home_mode == HOME_SURVIVAL ) goto win_set ;
#endif
	} else {
#ifdef TARGET_DC
	vs_set :
#endif
		if( ( w = work_get( 0, 5, 1 ) ) == 0 ) return ;
		w->work_func = vs_frame_main ;
#ifdef TARGET_DC
	win_set :
#endif
		for( j = 0 ; j < 2 ; j ++ ){
			pl_w = &pl_work[j] ;
			for( i = 0 ; i < 4 ; i ++ ){
				if( ( w = work_get( 0, 5, 1 ) ) == 0 ) return ;
				w->work_func = vs_win_main ;
				w->master_w = pl_w ;
				w->type = i ;
				w->pos = win_pos[i * 2 + j] ;
#ifdef TARGET_DC
				/* lower on a television */
				if( Sys->cable_type != 0 && i * 2 + j >= 2 ) w->pos.y = 60.8f ;
#endif
			}
		}
	}
#ifdef TARGET_DC
	if( Sys->home_mode != HOME_SURVIVAL && Sys->battle_type == BATTLE_SINGLE ){
#else
	if( Sys->battle_type == BATTLE_SINGLE ){
#endif
		for( j = 0 ; j < 2 ; j ++ ){
			pl_w = &pl_work[j] ;
			for( i = 0 ; i < Sys->round_win_max ; i ++ ){
				if( ( w = work_get( 0, 5, 1 ) ) == 0 ) return ;
				w->work_func = win_mark_main ;
				w->master_w = pl_w ;
				w->type = i & 1 ;
				w->sub_type = i ;
			}
		}
	}
	if( ( w = work_get( 0, 5, 1 ) ) == 0 ) return ;
	w->work_func = rate_main ;
	w->ef_w = &pl_work[0] ;
	w->char_side = pl_work[0].pl_index ;
	if( ( w = work_get( 0, 5, 1 ) ) == 0 ) return ;
	w->work_func = rate_main ;
	w->ef_w = &pl_work[1] ;
	w->char_side = pl_work[1].pl_index ;
}

/*--------------------------------------------------------------*/
/*			The round's time, a digit (sub_no), reddened		*/
/*			under 10; a sign of its own with no time limit		*/
/*--------------------------------------------------------------*/
static void time_main( PLAYER_WORK *ew )
{
	int no ;

	if( !ew->routine_0 ){
		ew->routine_0 ++ ;
		ew->obj_flag = ew->obj_flag | OBJ_FADE ;
		ew->col.r = 1.0f ;
		ew->col.g = 1.0f ;
		ew->col.b = 1.0f ;
		ew->disp_flag = 1 ;
	}
	if( ew->routine_0 == 1 ){
		if( Sys->round_time < 10 ){
			ew->col.r = 1.0f ;
			ew->col.g = 0.1875f ;
			ew->col.b = 0.0f ;
			ew->routine_0 ++ ;
		}
	}
	if( Sys->round_time_no == 3 ){
		ew->obj_no = 196 ;
		ew->obj = scene_head->obj[196] ;
	} else {
		if( ew->sub_no == 0 ) no = Sys->round_time / 10 ;
		else if( ew->sub_no == 1 ) no = Sys->round_time % 10 ;
		else no = time_tenth_get() ;
		ew->obj_no = no + 40 ;
		ew->obj = scene_head->obj[( Sint16 )( no + 40 )] ;
	}
}

/*--------------------------------------------------------------*/
/*			The score's frame, its texture run as points		*/
/*			are scored, its model changed each time				*/
/*--------------------------------------------------------------*/
static void score_frame_main( PLAYER_WORK *ew )
{
	if( score_flag ){
		ew->routine_1 = 1 ;
		ew->scroll_u = 0.0f ;
		ew->dir = ( score_no == 2 ) ? 0 : 1 ;
	}
	switch( ew->routine_0 ){
	case 0 :
		ew->disp_flag = 1 ;
		ew->routine_0 ++ ;
		ew->obj_flag |= OBJ_UV_SCROLL ;
		ew->obj_no = 20 ;
		ew->obj = scene_head->obj[20] ;
	case 1 :
		switch( ew->routine_1 ){
		case 0 :
			break ;
		case 1 :
			ew->routine_1 ++ ;
			if( !ew->dir ){
				ew->obj_no = 20 ;
				ew->obj = scene_head->obj[20] ;
			} else {
				ew->obj_no = 8 ;
				ew->obj = scene_head->obj[8] ;
			}
			ew->spd.x = 0.046875f ;
			ew->timer0 = 16 ;
			ew->dir ^= 1 ;
			break ;
		case 2 :
			ew->scroll_u += ew->spd.x ;
			if( -- ew->timer0 < 0 ){
				ew->scroll_u = 0.0f ;
				ew->routine_1 = 0 ;
			}
			break ;
		}
		break ;
	}
}

/*--------------------------------------------------------------*/
/*			A side's score, cut into its digits; from 90 on		*/
/*			the clock, 500 off each second						*/
/*--------------------------------------------------------------*/
static void score_main( PLAYER_WORK *ew )
{
	PLAYER_WORK *pl_w ;
	Sint8 *num ;
	int score, div ;
	int i, flag ;

	pl_w = ew->ef_w ;
	if( ew->routine_0 == 0 ){
		ew->routine_0 ++ ;
		ew->timer0 = Sys->round_time ;
	}
	score = pl_w->gp_point < 0 ? -pl_w->gp_point : pl_w->gp_point ;
	for( i = 0 ; i < 7 ; i ++ ) SCORE_WK( ew )->num[i] = -1 ;
	num = &SCORE_WK( ew )->num[0] ;
	if( score == 0 ){
		SCORE_WK( ew )->num[3] = SCORE_WK( ew )->num[4] = SCORE_WK( ew )->num[5] = SCORE_WK( ew )->num[6] = 0 ;
	} else {
		if( score < 1000 ){
			SCORE_WK( ew )->num[3] = 0 ;
			SCORE_WK( ew )->num[4] = SCORE_WK( ew )->num[5] = SCORE_WK( ew )->num[6] = 0 ;
		}
		div = 1 ;
		for( i = 0 ; i < 6 ; i ++ ) div *= 10 ;
		flag = 0 ;
		for( i = 0 ; i < 7 ; i ++ ){
			if( score >= div ){
				num[i] = score / div ;
				flag = 1 ;
			} else if( flag ){
				num[i] = 0 ;
			}
			score %= div ;
			div /= 10 ;
		}
	}
	if( Sys->round_time_no != 3 && Sys->finish_timer == 0 && ( pl_work[0].sa_stop_flag | pl_work[1].sa_stop_flag ) == 0
	 && !Sys->vs_flag && Sys->round_time < 90 ){
		if( ew->timer0 - Sys->round_time >= 1 ){
			ew->timer0 = Sys->round_time ;
			score_add( pl_w, -500, 2 ) ;
		}
	}
}

/*--------------------------------------------------------------*/
/*			A part of the score (sub_no): its digits, its		*/
/*			marks, and the minus sign before the first digit	*/
/*--------------------------------------------------------------*/
static void score_num_main( PLAYER_WORK *ew )
{
	static VEC3 minus_pos[5] = {
		{ 0.0f, 0.0f, 0.0f }, { 3.5f, 0.0f, -0.005f }, { 7.0f, 0.0f, -0.01f }, { -3.5f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
	} ;
	PLAYER_WORK *sw, *pl_w ;
	Sint16 no ;
	int k ;

	sw = ew->master_w ;
	pl_w = sw->ef_w ;
	switch( ew->sub_no ){
	case 0 :
	case 1 :
	case 2 :
	case 3 :
		if( SCORE_WK( sw )->num[ew->sub_no] < 0 ) ew->disp_flag = 0 ;
		else {
			ew->disp_flag = 1 ;
			no = SCORE_WK( sw )->num[ew->sub_no] + 21 ;
		}
		break ;
	case 4 :
	case 5 :
	case 6 :
		if( SCORE_WK( sw )->num[ew->sub_no] < 0 ) ew->disp_flag = 0 ;
		else {
			ew->disp_flag = 1 ;
			no = SCORE_WK( sw )->num[ew->sub_no] + 62 ;
		}
		break ;
	case 7 :
		no = 32 ;
		break ;
	case 8 :
		no = 33 ;
		break ;
	case 9 :
		no = 35 ;
		break ;
	case 10 :
		no = 37 ;
		break ;
	case 11 :
		if( pl_w->gp_point < 0 ){
			ew->disp_flag = 1 ;
			no = 31 ;
			for( k = 2 ; k >= 0 ; k -- ){
				if( SCORE_WK( sw )->num[k] < 0 ) break ;
			}
			if( k < 0 ) ew->pos = minus_pos[3] ;
			else ew->pos = minus_pos[k] ;
		} else ew->disp_flag = 0 ;
		break ;
	}
	ew->obj_no = no ;
	ew->obj = scene_head->obj[no] ;
}

/*--------------------------------------------------------------*/
/*			Versus' frame, by the country						*/
/*--------------------------------------------------------------*/
static void vs_frame_main( PLAYER_WORK *ew )
{
	ew->disp_flag = 1 ;
#ifdef TARGET_DC
	ew->obj_no = 18 ;
	ew->obj = scene_head->obj[18] ;
#else
	if( !Sys->country ){
		ew->obj_no = 18 ;
		ew->obj = scene_head->obj[18] ;
	} else {
		ew->obj_no = 19 ;
		ew->obj = scene_head->obj[19] ;
	}
#endif
}

/*--------------------------------------------------------------*/
/*			A side's wins in versus (win_cnt): the word, one	*/
/*			or more, and three digits; set again as they change	*/
/*--------------------------------------------------------------*/
static void vs_win_main( PLAYER_WORK *ew )
{
	PLAYER_WORK *pl_w ;
	Sint16 win ;

	pl_w = ew->master_w ;
#ifdef TARGET_DC
	/* none in replays; survival's count of wins */
	if( Sys->home_mode == HOME_REPLAY ){
		work_free( ew ) ;
		return ;
	}
	if( Sys->home_mode == HOME_SURVIVAL ) win = pl_w->surv_win_cnt ;
	else win = pl_w->win_cnt ;
#else
	win = pl_w->win_cnt ;
#endif
	if( !win ){
		ew->disp_flag = 0 ;
		ew->routine_0 = 0 ;
		return ;
	}
	if( !ew->routine_0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 1 ;
		ew->obj_flag |= OBJ_POS ;
		ew->timer0 = win ;
		switch( ew->type ){
		case 0 :
			if( win < 2 ){
				ew->obj_no = pl_w->pl_index + 237 ;
				ew->obj = scene_head->obj[pl_w->pl_index + 237] ;
			} else {
				ew->obj_no = pl_w->pl_index + 104 ;
				ew->obj = scene_head->obj[pl_w->pl_index + 104] ;
			}
			break ;
		case 1 :
			ew->disp_flag = win >= 100 ? 1 : 0 ;
			ew->obj_no = win / 100 + 240 ;
			ew->obj = scene_head->obj[win / 100 + 240] ;
			break ;
		case 2 :
			ew->disp_flag = win >= 10 ? 1 : 0 ;
			ew->obj_no = win % 100 / 10 + 240 ;
			ew->obj = scene_head->obj[win % 100 / 10 + 240] ;
			break ;
		case 3 :
			ew->obj_no = win % 10 + 240 ;
			ew->obj = scene_head->obj[win % 10 + 240] ;
			break ;
		}
		if( ew->type ){
			ew->obj_flag |= OBJ_FADE ;
			ew->col.r = 1.0f ;
			ew->col.g = 0.78125f ;
			ew->col.b = 0.0f ;
		}
	}
	if( ew->timer0 != win ){
		ew->timer0 = win ;
		ew->routine_0 = 0 ;
	}
}

/*--------------------------------------------------------------*/
/*			The message of the points scored (score_no),		*/
/*			swelling for 8 frames								*/
/*--------------------------------------------------------------*/
static void score_mes_main( PLAYER_WORK *ew )
{
	static VEC3 mes_pos[3] = {
		{ -7.0f, 69.428f, 0.0f }, { 3.5f, 69.428f, 0.0f }, { 10.374f, 69.428f, 0.0f },
	} ;
	Sint8 no ;

	no = score_no ;
	switch( ew->routine_0 ){
	case 0 :
		if( !score_flag ) break ;
		ew->type = no ;
		ew->routine_0 ++ ;
		ew->disp_flag = 1 ;
		if( ew->type == 2 ){
			ew->obj_no = 149 ;
			ew->obj = scene_head->obj[149] ;
		} else {
			ew->obj_no = 234 ;
			ew->obj = scene_head->obj[234] ;
		}
		if( !ew->type ) ew->scale.x = 1.4f ;
		else ew->scale.x = 1.0f ;
		ew->scale.z = 1.0f ;
		ew->scale.y = 1.0f ;
		ew->pos = mes_pos[ew->type] ;
#ifdef TARGET_DC
		if( Sys->cable_type ) ew->pos.y = 64.428f ;	/* lower on a television */
#endif
		ew->timer0 = 8 ;
		ew->spd.x = 0.05f ;
		ew->col.r = 0.8f ;
		ew->col.g = 0.8f ;
		ew->col.b = 0.8f ;
		ew->obj_flag |= OBJ_POS | OBJ_SCALE | OBJ_FADE ;
		break ;
	case 1 :
		if( no != ew->type ){
			ew->routine_0 = 0 ;
			ew->disp_flag = 0 ;
		}
		ew->timer0 -- ;
		if( ew->timer0 == 4 ) ew->spd.x = -ew->spd.x ;
		ew->scale.x += ew->spd.x ;
		if( ew->timer0 < 0 ){
			ew->routine_0 = 0 ;
			ew->disp_flag = 0 ;
		}
		break ;
	}
}

/*--------------------------------------------------------------*/
/*			The mark of the points scored, for 8 frames			*/
/*--------------------------------------------------------------*/
static void score_mark_main( PLAYER_WORK *ew )
{
	Sint8 no ;

	no = score_no ;
	switch( ew->routine_0 ){
	case 0 :
		if( !score_flag ) break ;
		ew->type = no ;
		ew->routine_0 ++ ;
		ew->disp_flag = 1 ;
		ew->obj_no = ew->type * 2 + 34 ;
		ew->obj = scene_head->obj[ew->type * 2 + 34] ;
		ew->timer0 = 8 ;
		ew->spd.x = 0.05f ;
		break ;
	case 1 :
		if( no != ew->type ){
			ew->routine_0 = 0 ;
			ew->disp_flag = 0 ;
		}
		if( -- ew->timer0 < 0 ){
			ew->routine_0 = 0 ;
			ew->disp_flag = 0 ;
		}
		break ;
	}
}

/*--------------------------------------------------------------*/
/*			A single match's win mark (sub_type), lit once the	*/
/*			side has won as many rounds							*/
/*--------------------------------------------------------------*/
static void win_mark_main( PLAYER_WORK *ew )
{
	static Float mark_x[3 * 2] = {
		-18.0f, 18.0f, -24.0f, 24.0f, -30.0f, 30.0f,
	} ;
	PLAYER_WORK *pl_w ;

	pl_w = ew->master_w ;
	if( !ew->routine_0 ){
		ew->disp_flag = 1 ;
#ifdef TARGET_DC
		if( Sys->home_mode != HOME_SURVIVAL && Sys->battle_type == BATTLE_SINGLE ){
#else
		if( Sys->battle_type == BATTLE_SINGLE ){
#endif
			ew->routine_0 ++ ;
			ew->obj_flag |= OBJ_POS ;
			ew->pos.x = mark_x[ew->sub_type * 2 + pl_w->pl_index] ;
			ew->obj_no = 73 ;
			ew->obj = scene_head->obj[73] ;
		} else {
			work_free( ew ) ;
			return ;
		}
	}
	if( pl_w->round_win_cnt >= ew->sub_type + 1 ){
		ew->obj_no = 72 ;
		ew->obj = scene_head->obj[72] ;
	}
}

/*--------------------------------------------------------------*/
/*			A ratio match's damage rate of a side (dm_rate),	*/
/*			its texture moved by it; the score's flag cleared	*/
/*--------------------------------------------------------------*/
static void rate_main( PLAYER_WORK *ew )
{
	PLAYER_WORK *pl_w ;

	pl_w = ew->ef_w ;
#ifdef TARGET_DC
	if( !Sys->battle_type && Sys->home_mode != HOME_SURVIVAL ){
#else
	if( !Sys->battle_type ){
#endif
		if( !ew->routine_0 ){
			ew->disp_flag = 1 ;
			ew->routine_0 ++ ;
			ew->obj_flag |= OBJ_POS | OBJ_UV_SCROLL ;
			ew->obj_no = 236 ;
			ew->obj = scene_head->obj[236] ;
			if( !ew->char_side ) ew->pos.x = -95.853f ;
			else ew->pos.x = 95.853f ;
			ew->scroll_u = pl_w->dm_rate * 0.125f ;
		}
	} else ew->disp_flag = 0 ;
	score_flag = 0 ;
}
