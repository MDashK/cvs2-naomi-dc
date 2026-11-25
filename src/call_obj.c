/* The calls at a round's start and end, made of models: the round's number or its final, the
   fight's start, the finishes and the round's other ends. A call's head work sets its words and
   pieces, each a work of list 6 run by its kind, which come in by the head's count, and fade. */
#include "player.h"
#include "call.h"

/* a word or piece of a call: its model, its kind, the head's counts it comes in from and by, where
   it comes from and where it goes */
typedef struct CALL_OBJ {
	Sint32	obj ;		/* 000 */
	Sint8	kind ;		/* 004 */
	Sint16	start ;		/* 006 */
	Sint16	end ;		/* 008 */
	VEC3	pos ;		/* 00c */
	VEC3	to ;		/* 018 */
} CALL_OBJ ;

/* the same, laid out for the finishes' words */
typedef struct CALL_OBJ2 {
	Sint32	obj ;		/* 000 */
	Sint8	kind ;		/* 004 */
	Sint16	start ;		/* 006 */
	VEC3	pos ;		/* 008 */
	Sint16	end ;		/* 014 */
	VEC3	to ;		/* 018 */
} CALL_OBJ2 ;

/* a piece of a finish's line: the head's counts it comes in from and by, where from and where to */
typedef struct CALL_PIECE {
	Sint16	start ;		/* 000 */
	VEC3	pos ;		/* 004 */
	Sint16	end ;		/* 010 */
	VEC3	to ;		/* 014 */
} CALL_PIECE ;

/* a piece of a round's end's line, which grows from its first size */
typedef struct CALL_PIECE2 {
	Sint16	start ;		/* 000 */
	VEC3	scale ;		/* 004 */
	VEC3	pos ;		/* 010 */
	Sint16	end ;		/* 01c */
	VEC3	to ;		/* 020 */
} CALL_PIECE2 ;

static void call_obj0( PLAYER_WORK *w ) ;
static void call_obj1( PLAYER_WORK *w ) ;
static void call_obj1_0( PLAYER_WORK *w ) ;
static void call_obj2( PLAYER_WORK *w ) ;
static void call_obj3( PLAYER_WORK *w ) ;
static void call_obj4( PLAYER_WORK *w ) ;
static void call_obj5( PLAYER_WORK *w ) ;
static void call_obj8( PLAYER_WORK *w ) ;
static void call_obj11( PLAYER_WORK *w ) ;
static void call_obj12( PLAYER_WORK *w ) ;
static void call_obj13( PLAYER_WORK *w ) ;
static void call_round_piece_set( PLAYER_WORK *pw ) ;
static void call_round_name_set( PLAYER_WORK *pw, Uint8 no ) ;
static void call_word_set( PLAYER_WORK *pw, Sint32 no ) ;
static void call_fight_piece_set( PLAYER_WORK *pw ) ;
static void call_word2_set( PLAYER_WORK *pw, Sint32 no ) ;
static void call_finish_piece_set( PLAYER_WORK *pw ) ;
static void call_finish_word_set( PLAYER_WORK *pw ) ;
static void call_finish_word2_set( PLAYER_WORK *pw ) ;
static void call_end_piece_set( PLAYER_WORK *pw ) ;
static void call_word3_no_set( PLAYER_WORK *pw, Uint8 no ) ;
static void call_word3_set( PLAYER_WORK *pw, Sint32 no ) ;

VEC3 call_base_pos = { 0.0f, 0.0f, -5.0f } ;
/* how long a kind 1 work is shown, by its sub_no */
Sint16 call_obj1_time[] = { 85, 0 } ;

/****************************************************************/
/*			A call's work, by its kind							*/
/****************************************************************/
void call_obj_move( PLAYER_WORK *w )
{
	static void ( *call_obj_jmp[] )( PLAYER_WORK *w ) = {
		call_obj0, call_obj1, call_obj2, call_obj3, call_obj4, call_obj5, call_obj5, call_obj5,
		call_obj8, call_obj8, call_obj8, call_obj11, call_obj12, call_obj13,
	} ;

	/* a call's bytes: type its routine (call_obj_jmp), sub_type its part's, sub_no its part's time, dir set when it fades by its colour, not its alpha */
	call_obj_jmp[w->type]( w ) ;
}

/* the round's call: its pieces and its number, or its final */
static void call_obj0( PLAYER_WORK *w )
{
	Uint8 n ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->timer0 = 0 ;
		call_round_piece_set( w ) ;
#ifdef TARGET_DC
		if( Sys->home_mode == HOME_SURVIVAL || Sys->home_mode == HOME_TRAINING ){
			se_req( 137, 8 ) ;
			call_round_name_set( w, 2 ) ;
			return ;
		}
#endif
		if( Sys->final_round ){
			se_req( 131, 8 ) ;
			call_round_name_set( w, 1 ) ;
		} else {
			n = ( pl_work[0].pl_type + pl_work[1].pl_type + stage_no + Sys->round_no ) % 3 ;
			se_req( 128 + n, 8 ) ;
			if( Sys->round_no >= 10 ) call_round_name_set( w, 2 ) ;
			else call_round_name_set( w, 0 ) ;
		}
		break ;
	case 1:
		w->timer0 ++ ;
		if( w->timer0 >= 900 ) w->routine_0 ++ ;
		break ;
	case 2:
		work_free( w ) ;
		break ;
	}
}

static void call_obj1( PLAYER_WORK *w )
{
	static void ( *call_obj1_jmp[] )( PLAYER_WORK *w ) = { call_obj1_0, } ;

	call_obj1_jmp[( Uint8 )w->sub_type]( w ) ;
}

/* a model shown at its place for a time */
static void call_obj1_0( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->timer0 = call_obj1_time[w->sub_no] ;
		w->obj_flag |= OBJ_POS ;
		break ;
	case 1:
		w->timer0 -- ;
		if( w->timer0 <= 0 ){
			w->routine_0 ++ ;
			w->disp_flag = 0 ;
		}
		w->pos.x = w->acc.x ;
		w->pos.y = w->acc.y ;
		w->pos.z = w->acc.z ;
		break ;
	case 2:
		work_free( w ) ;
		break ;
	}
}

/* the fight's start */
static void call_obj2( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->timer0 = 0 ;
		call_fight_piece_set( w ) ;
		se_req( 132, 8 ) ;
	case 1:
		w->timer0 ++ ;
		if( w->timer0 >= 300 ) w->routine_0 ++ ;
		break ;
	case 2:
		work_free( w ) ;
		break ;
	}
}

/* a round's other ends, by sub_type */
static void call_obj3( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->timer0 = 0 ;
		w->timer1 = 900 ;
		switch( ( Uint8 )w->sub_type ){
		case 0:
			call_word3_set( w, 22 ) ;
			call_end_piece_set( w ) ;
			break ;
		case 1:
			call_word3_set( w, 23 ) ;
			call_end_piece_set( w ) ;
			break ;
		case 2:
			call_word3_set( w, 24 ) ;
			call_end_piece_set( w ) ;
			break ;
		case 3:
			call_end_piece_set( w ) ;
			call_word3_set( w, 25 ) ;
			break ;
		case 4:
			call_word2_set( w, 21 ) ;
			break ;
		}
		break ;
	case 1:
		w->timer0 ++ ;
		if( w->timer0 >= w->timer1 ) w->routine_0 ++ ;
		break ;
	case 2:
		work_free( w ) ;
		break ;
	}
}

/* a finish, by sub_type */
static void call_obj4( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->timer0 = 0 ;
		switch( ( Uint8 )w->sub_type ){
		case 0:
			w->timer1 = 900 ;
			switch( Sys->finish_type ){
			case 0:
				sys_se_req( 133, 8 ) ;
				sys_se_req( 104, 8 ) ;
				w->timer2 = 0 ;
				break ;
			case 2:
				w->timer2 = 15 ;
				break ;
			case 4:
			case 5:
				w->timer2 = 0 ;
				break ;
			default:
				w->timer2 = 0 ;
				sys_se_req( 133, 8 ) ;
				break ;
			}
			call_finish_piece_set( w ) ;
			call_finish_word_set( w ) ;
			break ;
		case 1:
			w->timer1 = 900 ;
			se_req( 135, 8 ) ;
			sys_se_req( 104, 8 ) ;
			call_finish_piece_set( w ) ;
			call_finish_word2_set( w ) ;
			break ;
		case 2:
			w->timer1 = 900 ;
			call_end_piece_set( w ) ;
			call_word3_no_set( w, 1 ) ;
			break ;
		case 3:
			w->timer1 = 900 ;
			se_req( 136, 8 ) ;
			call_end_piece_set( w ) ;
			call_word3_no_set( w, 0 ) ;
			break ;
		}
		break ;
	case 1:
		if( Sys->finish_type == 2 && w->timer2 ){
			w->timer2 -- ;
			if( w->timer2 == 0 ) sys_se_req( 133, 8 ) ;
		}
		w->timer0 ++ ;
		if( w->timer0 >= w->timer1 ) w->routine_0 ++ ;
		break ;
	case 2:
		work_free( w ) ;
		break ;
	}
}

/* a model that moves to its place, at a steady speed (kind 5), speeding up (6) or slowing down (7),
   then fades: its colour to black if dir is set, else to nothing */
static void call_obj5( PLAYER_WORK *w )
{
	PLAYER_WORK *pw = w->master_w ;

	switch( w->routine_0 ){
	case 0:
		if( pw->timer0 < w->timer0 ) break ;
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->timer0 = pw->timer0 ;
		switch( w->type ){
		case 5:
			call_line_set( &w->spd, &w->acc, call_vec_to( w->pos, w->acc ), w->timer1 - w->timer0 ) ;
			break ;
		case 6:
			call_start_set( &w->spd, &w->acc, call_vec_to( w->pos, w->acc ), w->timer1 - w->timer0 ) ;
			break ;
		case 7:
			call_stop_set( &w->spd, &w->acc, call_vec_to( w->pos, w->acc ), w->timer1 - w->timer0 ) ;
			break ;
		}
	case 1:
		if( pw->timer0 >= w->timer1 ) w->routine_0 ++ ;
		else call_vec_move( &w->pos, &w->spd, &w->acc ) ;
		break ;
	case 2:
		if( pw->timer0 < w->timer2 ) break ;
		w->timer0 = 5 ;
		w->routine_0 ++ ;
		if( w->dir ){
			w->spd.x = w->col.r / w->timer0 ;
			w->spd.y = w->col.g / w->timer0 ;
			w->spd.z = w->col.b / w->timer0 ;
		} else {
			w->obj_flag |= OBJ_TRNSL ;
			w->col.a = 1.0f ;
			w->spd.x = w->col.a / w->timer0 ;
		}
	case 3:
		w->timer0 -- ;
		if( w->timer0 <= 0 ){
			w->routine_0 ++ ;
			w->disp_flag = 0 ;
		} else if( w->dir ){
			w->col.r = w->col.r - w->spd.x ;
			w->col.g = w->col.g - w->spd.y ;
			w->col.b = w->col.b - w->spd.z ;
		} else {
			w->col.a = w->col.a - w->spd.x ;
		}
		break ;
	case 4:
		work_free( w ) ;
		break ;
	}
}

/* the same, a model that grows or shrinks to its size (kinds 8 to 10) */
static void call_obj8( PLAYER_WORK *w )
{
	PLAYER_WORK *pw = w->master_w ;

	switch( w->routine_0 ){
	case 0:
		if( pw->timer0 < w->timer0 ) break ;
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->timer0 = pw->timer0 ;
		w->obj_flag |= OBJ_SCALE ;
		switch( w->type ){
		case 8:
			call_line_set( &w->spd, &w->acc, call_vec_to( w->scale, w->acc ), w->timer1 - w->timer0 ) ;
			break ;
		case 9:
			call_start_set( &w->spd, &w->acc, call_vec_to( w->scale, w->acc ), w->timer1 - w->timer0 ) ;
			break ;
		case 10:
			call_stop_set( &w->spd, &w->acc, call_vec_to( w->scale, w->acc ), w->timer1 - w->timer0 ) ;
			break ;
		}
	case 1:
		if( pw->timer0 >= w->timer1 ) w->routine_0 ++ ;
		else call_vec_move( &w->scale, &w->spd, &w->acc ) ;
		break ;
	case 2:
		if( pw->timer0 < w->timer2 ) break ;
		w->routine_0 ++ ;
		if( w->rate_x == 14 ) w->timer0 = 20 ;
		else w->timer0 = 5 ;
		if( w->dir ){
			w->spd.x = w->col.r / w->timer0 ;
			w->spd.y = w->col.g / w->timer0 ;
			w->spd.z = w->col.b / w->timer0 ;
		} else {
			w->obj_flag |= OBJ_TRNSL ;
			w->col.a = 1.0f ;
			w->spd.x = w->col.a / w->timer0 ;
		}
	case 3:
		w->timer0 -- ;
		if( w->timer0 <= 0 ){
			w->routine_0 ++ ;
			w->disp_flag = 0 ;
		} else if( w->dir ){
			w->col.r = w->col.r - w->spd.x ;
			w->col.g = w->col.g - w->spd.y ;
			w->col.b = w->col.b - w->spd.z ;
		} else {
			w->col.a = w->col.a - w->spd.x ;
		}
		break ;
	case 4:
		work_free( w ) ;
		break ;
	}
}

/* a see-through copy of a word that grows to its size, then on, wider, and fades */
static void call_obj11( PLAYER_WORK *w )
{
	PLAYER_WORK *pw = w->master_w ;

	switch( w->routine_0 ){
	case 0:
		if( pw->timer0 < w->timer0 ) break ;
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->timer0 = pw->timer0 ;
		w->obj_flag |= OBJ_SCALE ;
		call_line_set( &w->spd, &w->acc, call_vec_to( w->scale, w->acc ), w->timer1 - w->timer0 ) ;
		w->col.a = 0.8f ;
	case 1:
		if( pw->timer0 >= w->timer1 ){
			w->routine_0 ++ ;
			w->spd.x = ( 2.5f - w->scale.x ) / 10.0f ;
			if( Sys->final_round ) w->timer0 = 4 ;
			else w->timer0 = 8 ;
			w->spd.z = w->col.a / w->timer0 ;
		} else {
			w->scale.x = w->scale.x + w->spd.x ;
			w->scale.y = w->scale.y + w->spd.y ;
		}
		break ;
	case 2:
		if( pw->timer0 > 65 ){
			w->routine_0 ++ ;
			w->disp_flag = 0 ;
		} else {
			w->scale.x = w->scale.x + w->spd.x ;
			w->timer0 -- ;
			if( w->timer0 > 0 ) w->col.a = w->col.a - w->spd.z ;
			else w->col.a = 0.0f ;
		}
		break ;
	case 3:
		work_free( w ) ;
		break ;
	}
}

static void call_obj12( PLAYER_WORK *w )
{
	PLAYER_WORK *pw = w->master_w ;

	switch( w->routine_0 ){
	case 0:
		if( pw->timer0 < w->timer0 ) break ;
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->timer0 = pw->timer0 ;
		w->obj_flag |= OBJ_SCALE ;
		call_line_set( &w->spd, &w->acc, call_vec_to( w->scale, w->acc ), w->timer1 - w->timer0 ) ;
		w->col.a = 0.8f ;
	case 1:
		if( pw->timer0 >= w->timer1 ){
			w->routine_0 ++ ;
			w->spd.x = ( 2.5f - w->scale.x ) / 10.0f ;
			w->timer0 = 4 ;
			w->spd.z = w->col.a / w->timer0 ;
		} else {
			w->scale.x = w->scale.x + w->spd.x ;
			w->scale.y = w->scale.y + w->spd.y ;
		}
		break ;
	case 2:
		if( pw->timer0 > 45 ){
			w->routine_0 ++ ;
			w->disp_flag = 0 ;
		} else {
			w->scale.x = w->scale.x + w->spd.x ;
			w->timer0 -- ;
			if( w->timer0 <= 0 ) w->col.a = 0.0f ;
			else w->col.a = w->col.a - w->spd.z ;
		}
		break ;
	case 3:
		work_free( w ) ;
		break ;
	}
}

/* the same, taller */
static void call_obj13( PLAYER_WORK *w )
{
	PLAYER_WORK *pw = w->master_w ;

	switch( w->routine_0 ){
	case 0:
		if( pw->timer0 < w->timer0 ) break ;
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->timer0 = pw->timer0 ;
		w->obj_flag |= OBJ_SCALE ;
		call_line_set( &w->spd, &w->acc, call_vec_to( w->scale, w->acc ), w->timer1 - w->timer0 ) ;
		w->col.a = 0.8f ;
	case 1:
		if( pw->timer0 >= w->timer1 ){
			w->routine_0 ++ ;
			w->spd.y = ( 3.0f - w->scale.y ) / 20.0f ;
			w->timer0 = 20 ;
			w->spd.z = w->col.a / w->timer0 ;
		} else {
			w->scale.x = w->scale.x + w->spd.x ;
			w->scale.y = w->scale.y + w->spd.y ;
		}
		break ;
	case 2:
		if( pw->timer0 > 40 ){
			w->routine_0 ++ ;
			w->disp_flag = 0 ;
		} else {
			w->scale.y = w->scale.y + w->spd.y ;
			w->timer0 -- ;
			if( w->timer0 > 0 ) w->col.a = w->col.a - w->spd.z ;
			else w->col.a = 0.0f ;
		}
		break ;
	case 3:
		work_free( w ) ;
		break ;
	}
}

/* the way from one place to another */
VEC3 call_vec_to( VEC3 from, VEC3 to )
{
	VEC3 d ;

	d.x = to.x - from.x ;
	d.y = to.y - from.y ;
	d.z = to.z - from.z ;
	return d ;
}

/* a move of d in n frames: at a steady speed */
void call_line_set( VEC3 *step, VEC3 *acc, VEC3 d, Sint16 n )
{
	step->x = d.x / n ;
	step->y = d.y / n ;
	step->z = d.z / n ;
	acc->x = acc->y = acc->z = 0.0f ;
}

/* slowing down to a stop */
void call_stop_set( VEC3 *step, VEC3 *acc, VEC3 d, Sint16 n )
{
	Sint16 sum ;

	sum = n * ( n - 1 ) / 2 + n ;
	acc->x = d.x / sum ;
	step->x = acc->x * n ;
	acc->x = -acc->x ;
	acc->y = d.y / sum ;
	step->y = acc->y * n ;
	acc->y = -acc->y ;
	acc->z = d.z / sum ;
	step->z = acc->z * n ;
	acc->z = -acc->z ;
}

/* speeding up from a stop */
void call_start_set( VEC3 *step, VEC3 *acc, VEC3 d, Sint16 n )
{
	Sint16 sum ;

	sum = n * ( n - 1 ) / 2 + n ;
	step->x = acc->x = d.x / sum ;
	step->y = acc->y = d.y / sum ;
	step->z = acc->z = d.z / sum ;
}

/* a frame of the move */
void call_vec_move( VEC3 *pos, VEC3 *step, VEC3 *acc )
{
	pos->x = pos->x + step->x ;
	step->x = step->x + acc->x ;
	pos->y = pos->y + step->y ;
	step->y = step->y + acc->y ;
	pos->z = pos->z + step->z ;
	step->z = step->z + acc->z ;
}

/****************************************************************/
/*			The round's call									*/
/****************************************************************/
void call_round_set( void )
{
	PLAYER_WORK *w ;

	if( ( w = work_get( 0, 6, 0 ) ) == 0 ) return ;
	w->work_func = call_obj_move ;
	w->disp_flag = 0 ;
	w->timer0 = 0 ;
	w->timer1 = 0 ;
	w->type = 0 ;
	w->sub_no = 0 ;
	w->dir = 0 ;
	w->obj_flag = 0 ;
}

/* its seven pieces */
static void call_round_piece_set( PLAYER_WORK *pw )
{
	static CALL_OBJ call_round_piece[7] = {
		{ 20, 5, 1, 10, { 4.636f, 7.915f, -7.5f }, { -2.864f, 0.415f, -7.5f } },
		{ 20, 5, 10, 27, { -9.409f, -8.04f, -7.5f }, { -1.909f, -0.54f, -7.5f } },
		{ 20, 5, 5, 18, { 6.545f, 7.915f, -7.5f }, { -0.955f, 0.415f, -7.5f } },
		{ 20, 5, 5, 18, { -7.5f, -8.04f, -7.5f }, { 0.0f, -0.54f, -7.5f } },
		{ 20, 5, 10, 27, { 8.455f, 7.915f, -7.5f }, { 0.955f, 0.415f, -7.5f } },
		{ 20, 5, 1, 10, { -5.591f, -8.04f, -7.5f }, { 1.909f, -0.54f, -7.5f } },
		{ 20, 5, 15, 32, { 10.364f, 7.915f, -7.5f }, { 2.864f, 0.415f, -7.5f } },
	} ;
	PLAYER_WORK *w ;
	Sint8 i ;

	for( i = 0 ; i < sizeof( call_round_piece ) / sizeof( call_round_piece[0] ) ; i ++ ){
		if( ( w = work_get( 0, 6, 0 ) ) == 0 ) return ;
		w->work_func = call_obj_move ;
		w->disp_flag = 0 ;
		w->type = call_round_piece[i].kind ;
		w->rate_x = call_round_piece[i].obj ;
		w->timer0 = call_round_piece[i].start ;
		w->timer1 = call_round_piece[i].end ;
		w->pos = call_round_piece[i].pos ;
		w->acc = call_round_piece[i].to ;
		w->sub_no = i ;
		w->dir = 0 ;
		w->obj_flag = OBJ_POS ;
		w->obj_no = w->rate_x ;
		w->obj = common_head->obj[( Sint16 )w->rate_x] ;
		w->master_w = pw ;
		w->timer2 = 120 ;
	}
}

/* its name, model 10 + no: with the round's number (no 0), or the final round's (1) or a round's
   from the eleventh on (2) */
static void call_round_name_set( PLAYER_WORK *pw, Uint8 no )
{
	call_word_set( pw, no + 10 ) ;
	if( !no ) call_word_set( pw, Sys->round_no + 1 ) ;
}

/* a word: the word, which grows into its size, its black shadow, and a see-through copy */
static void call_word_set( PLAYER_WORK *pw, Sint32 no )
{
	static VEC3 call_word_pos[7] = {
		{ 0.0f, 0.0f, -5.0f }, { 0.0f, 5.0f, 1.0f }, { 1.0f, 1.0f, 1.0f },
		{ 0.075f, -0.1f, -5.04f },
		{ 0.0f, 0.0f, -5.01f }, { 0.0f, 5.75f, 1.0f }, { 1.0f, 1.0f, 1.0f },
	} ;
	PLAYER_WORK *w ;

	if( ( w = work_get( 0, 6, 0 ) ) == 0 ) return ;
	w->work_func = call_obj_move ;
	w->disp_flag = 0 ;
	w->type = 10 ;
	w->rate_x = no ;
	w->timer0 = 35 ;
	w->timer1 = 60 ;
	w->pos = call_word_pos[0] ;
	w->scale = call_word_pos[1] ;
	w->acc = call_word_pos[2] ;
	w->sub_no = 0 ;
	w->dir = 0 ;
	w->obj_flag = OBJ_POS ;
	w->obj_no = w->rate_x ;
	w->obj = common_head->obj[( Sint16 )w->rate_x] ;
	w->master_w = pw ;
	w->timer2 = 95 ;

	if( ( w = work_get( 0, 6, 0 ) ) == 0 ) return ;
	w->work_func = call_obj_move ;
	w->disp_flag = 0 ;
	w->type = 5 ;
	w->rate_x = no ;
	w->timer0 = 60 ;
	w->timer1 = 61 ;
	w->pos = call_word_pos[3] ;
	w->acc = w->pos ;
	w->sub_no = 0 ;
	w->dir = 0 ;
	w->col.r = w->col.g = w->col.b = 0.0f ;
	w->obj_flag = OBJ_POS | OBJ_FADE ;
	w->obj_no = w->rate_x ;
	w->obj = common_head->obj[( Sint16 )w->rate_x] ;
	w->master_w = pw ;
	w->timer2 = 95 ;

	if( ( w = work_get( 0, 6, 0 ) ) == 0 ) return ;
	w->work_func = call_obj_move ;
	w->disp_flag = 0 ;
	w->type = 11 ;
	w->rate_x = no ;
	w->timer0 = 35 ;
	w->timer1 = 55 ;
	w->pos = call_word_pos[4] ;
	w->scale = call_word_pos[5] ;
	w->acc = call_word_pos[6] ;
	w->sub_no = 0 ;
	w->dir = 0 ;
	w->obj_flag = OBJ_POS | OBJ_SCALE | OBJ_TRNSL ;
	w->obj_no = w->rate_x ;
	w->obj = common_head->obj[( Sint16 )w->rate_x] ;
	w->col.a = 1.0f ;
	w->master_w = pw ;
	w->timer2 = 90 ;
}

/****************************************************************/
/*			The fight's start									*/
/****************************************************************/
void call_fight_set( void )
{
	PLAYER_WORK *w ;

	if( ( w = work_get( 0, 6, 0 ) ) == 0 ) return ;
	w->work_func = call_obj_move ;
	w->disp_flag = 0 ;
	w->timer0 = 0 ;
	w->timer1 = 0 ;
	w->type = 2 ;
	w->sub_no = 0 ;
	w->dir = 0 ;
	w->obj_flag = 0 ;
}

/* its word, its black shadow and its see-through copy */
static void call_fight_piece_set( PLAYER_WORK *pw )
{
	static CALL_OBJ call_fight_piece[3] = {
		{ 13, 6, 0, 10, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, -5.0f } },
		{ 13, 5, 10, 10, { 0.075f, -0.1f, -5.04f }, { 0.075f, -0.1f, -5.04f } },
		{ 14, 9, 13, 25, { 0.0f, 0.0f, -5.0f }, { 1.0f, 1.0f, 1.0f } },
	} ;
	PLAYER_WORK *w ;
	Sint8 i ;

	for( i = 0 ; i < sizeof( call_fight_piece ) / sizeof( call_fight_piece[0] ) ; i ++ ){
		if( ( w = work_get( 0, 6, 0 ) ) == 0 ) return ;
		w->work_func = call_obj_move ;
		w->disp_flag = 0 ;
		w->type = call_fight_piece[i].kind ;
		w->rate_x = call_fight_piece[i].obj ;
		w->timer0 = call_fight_piece[i].start ;
		w->timer1 = call_fight_piece[i].end ;
		w->pos = call_fight_piece[i].pos ;
		w->acc = call_fight_piece[i].to ;
		w->sub_no = 0 ;
		w->dir = 0 ;
		w->obj_no = w->rate_x ;
		w->obj = common_head->obj[( Sint16 )w->rate_x] ;
		w->master_w = pw ;
		switch( i ){
		case 0:
			w->timer2 = 20 ;
			w->obj_flag = OBJ_POS ;
			break ;
		case 1:
			w->obj_flag = OBJ_POS | OBJ_FADE ;
			w->col.r = w->col.g = w->col.b = 0.0f ;
			w->timer2 = 15 ;
			break ;
		case 2:
			w->timer2 = 25 ;
			w->obj_flag = OBJ_POS | OBJ_SCALE | OBJ_FADE ;
			w->scale.x = 1.0f ;
			w->scale.y = 1.0f ;
			w->scale.z = 0.0f ;
			w->col.r = 1.0f ;
			w->col.g = 1.0f ;
			w->col.b = 1.0f ;
			w->dir = 1 ;
			break ;
		}
	}
}

/****************************************************************/
/*			A finish's call, by its kind (Sys->finish_type)			*/
/****************************************************************/
void call_finish_set( Sint8 no )
{
	PLAYER_WORK *w ;

	if( Sys->finish_type == 1 ) return ;
	if( Sys->finish_type == 4 ) return ;
	if( Sys->finish_type == 5 ) return ;
	if( ( w = work_get( 0, 6, 0 ) ) == 0 ) return ;
	w->work_func = call_obj_move ;
	w->disp_flag = 0 ;
	w->timer0 = 0 ;
	w->timer1 = 0 ;
	w->type = 4 ;
	w->sub_type = no ;
	w->sub_no = 0 ;
	w->dir = 0 ;
	w->obj_flag = 0 ;
}

/****************************************************************/
/*			A round's other ends								*/
/****************************************************************/
void call_end0_set( void )
{
	PLAYER_WORK *w ;

	if( ( w = work_get( 0, 6, 0 ) ) == 0 ) return ;
	w->work_func = call_obj_move ;
	w->disp_flag = 0 ;
	w->timer0 = 0 ;
	w->timer1 = 0 ;
	w->type = 3 ;
	w->sub_type = 0 ;
	w->sub_no = 0 ;
	w->dir = 0 ;
	w->obj_flag = 0 ;
}

void call_end1_set( void )
{
	PLAYER_WORK *w ;

	if( ( w = work_get( 0, 6, 0 ) ) == 0 ) return ;
	w->work_func = call_obj_move ;
	w->disp_flag = 0 ;
	w->timer0 = 0 ;
	w->timer1 = 0 ;
	w->type = 3 ;
	w->sub_type = 1 ;
	w->sub_no = 0 ;
	w->dir = 0 ;
	w->obj_flag = 0 ;
}

void call_end2_set( void )
{
	PLAYER_WORK *w ;

	if( ( w = work_get( 0, 6, 0 ) ) == 0 ) return ;
	w->work_func = call_obj_move ;
	w->disp_flag = 0 ;
	w->timer0 = 0 ;
	w->timer1 = 0 ;
	w->type = 3 ;
	w->sub_type = 2 ;
	w->sub_no = 0 ;
	w->dir = 0 ;
	w->obj_flag = 0 ;
}

void call_end3_set( void )
{
	PLAYER_WORK *w ;

	if( ( w = work_get( 0, 6, 0 ) ) == 0 ) return ;
	w->work_func = call_obj_move ;
	w->disp_flag = 0 ;
	w->timer0 = 0 ;
	w->timer1 = 0 ;
	w->type = 3 ;
	w->sub_type = 3 ;
	w->sub_no = 0 ;
	w->dir = 0 ;
	w->obj_flag = 0 ;
}

void call_end4_set( void )
{
	PLAYER_WORK *w ;

	if( ( w = work_get( 0, 6, 0 ) ) == 0 ) return ;
	w->work_func = call_obj_move ;
	w->disp_flag = 0 ;
	w->timer0 = 0 ;
	w->timer1 = 0 ;
	w->type = 3 ;
	w->sub_type = 4 ;
	w->sub_no = 0 ;
	w->dir = 0 ;
	w->obj_flag = 0 ;
}

/* a word: the word, its black shadow and a see-through copy that grows taller */
static void call_word2_set( PLAYER_WORK *pw, Sint32 no )
{
	static VEC3 call_word2_pos[7] = {
		{ 0.0f, 1.65f, -5.0f }, { 1.0f, 0.0f, 1.0f }, { 1.0f, 1.0f, 1.0f },
		{ 0.075f, 1.55f, -5.01f },
		{ 0.0f, 1.65f, -5.0f }, { 1.0f, 0.0f, 1.0f }, { 1.0f, 1.0f, 1.0f },
	} ;
	PLAYER_WORK *w ;

	if( ( w = work_get( 0, 6, 0 ) ) == 0 ) return ;
	w->work_func = call_obj_move ;
	w->disp_flag = 0 ;
	w->type = 10 ;
	w->rate_x = no ;
	w->timer0 = 1 ;
	w->timer1 = 25 ;
	w->pos = call_word2_pos[0] ;
	w->scale = call_word2_pos[1] ;
	w->acc = call_word2_pos[2] ;
	w->sub_no = 0 ;
	w->dir = 0 ;
	w->obj_flag = OBJ_POS ;
	w->obj_no = w->rate_x ;
	w->obj = common_head->obj[( Sint16 )w->rate_x] ;
	w->master_w = pw ;
	w->timer2 = 40 ;

	if( ( w = work_get( 0, 6, 0 ) ) == 0 ) return ;
	w->work_func = call_obj_move ;
	w->disp_flag = 0 ;
	w->type = 5 ;
	w->rate_x = no ;
	w->timer0 = 1 ;
	w->timer1 = 25 ;
	w->pos = call_word2_pos[3] ;
	w->acc = w->pos ;
	w->sub_no = 0 ;
	w->dir = 0 ;
	w->col.r = w->col.g = w->col.b = 0.0f ;
	w->obj_flag = OBJ_POS | OBJ_FADE ;
	w->obj_no = w->rate_x ;
	w->obj = common_head->obj[( Sint16 )w->rate_x] ;
	w->master_w = pw ;
	w->timer2 = 40 ;

	if( ( w = work_get( 0, 6, 0 ) ) == 0 ) return ;
	w->work_func = call_obj_move ;
	w->disp_flag = 0 ;
	w->type = 13 ;
	w->rate_x = no ;
	w->timer0 = 1 ;
	w->timer1 = 20 ;
	w->pos = call_word2_pos[4] ;
	w->scale = call_word2_pos[5] ;
	w->acc = call_word2_pos[6] ;
	w->sub_no = 0 ;
	w->dir = 0 ;
	w->obj_flag = OBJ_POS | OBJ_SCALE | OBJ_TRNSL ;
	w->obj_no = w->rate_x ;
	w->obj = common_head->obj[( Sint16 )w->rate_x] ;
	w->col.a = 1.0f ;
	w->master_w = pw ;
	w->timer2 = 20 ;
}

/****************************************************************/
/*			The finishes' words									*/
/****************************************************************/
/* the line of seven pieces under a finish's word, which fade sooner for the other finish */
static void call_finish_piece_set( PLAYER_WORK *pw )
{
	static CALL_PIECE call_finish_piece[7] = {
		{ 1, { -2.864f, 0.415f, 0.0f }, 10, { -2.864f, 0.415f, -7.5f } },
		{ 5, { -1.909f, -0.54f, 0.0f }, 15, { -1.909f, -0.54f, -7.5f } },
		{ 10, { -0.955f, 0.415f, 0.0f }, 20, { -0.955f, 0.415f, -7.5f } },
		{ 15, { 0.0f, -0.54f, 0.0f }, 25, { 0.0f, -0.54f, -7.5f } },
		{ 10, { 0.955f, 0.415f, 0.0f }, 20, { 0.955f, 0.415f, -7.5f } },
		{ 5, { 1.909f, -0.54f, 0.0f }, 15, { 1.909f, -0.54f, -7.5f } },
		{ 1, { 2.864f, 0.415f, 0.0f }, 10, { 2.864f, 0.415f, -7.5f } },
	} ;
	PLAYER_WORK *w ;
	Sint8 i ;

	for( i = 0 ; i < sizeof( call_finish_piece ) / sizeof( call_finish_piece[0] ) ; i ++ ){
		if( ( w = work_get( 0, 6, 0 ) ) == 0 ) return ;
		w->work_func = call_obj_move ;
		w->disp_flag = 0 ;
		w->sub_no = 0 ;
		w->dir = 0 ;
		w->type = 7 ;
		w->rate_x = 20 ;
		w->sub_type = pw->sub_type ;
		w->timer0 = call_finish_piece[i].start ;
		w->timer1 = call_finish_piece[i].end ;
		w->pos = call_finish_piece[i].pos ;
		w->acc = call_finish_piece[i].to ;
		w->obj_flag = OBJ_POS ;
		w->obj_no = w->rate_x ;
		w->obj = common_head->obj[( Sint16 )w->rate_x] ;
		w->master_w = pw ;
		if( w->sub_type ) w->timer2 = 70 ;
		else w->timer2 = 110 ;
	}
}

/* a finish's word, its black shadow and its see-through copy */
CALL_OBJ2 call_finish_obj[3] = {
	{ 15, 7, 20, { 0.0f, 0.0f, -10.0f }, 30, { 0.0f, 0.0f, -15.0f } },
	{ 15, 7, 30, { 0.0f, 0.0f, -15.04f }, 35, { 0.075f, -0.1f, -15.04f } },
	{ 16, 8, 30, { 0.0f, 0.0f, -5.0f }, 55, { 1.0f, 1.0f, 0.0f } },
} ;

static void call_finish_word_set( PLAYER_WORK *pw )
{
	PLAYER_WORK *w ;
	Sint8 i ;

	for( i = 0 ; i < sizeof( call_finish_obj ) / sizeof( call_finish_obj[0] ) ; i ++ ){
		if( ( w = work_get( 0, 6, 0 ) ) == 0 ) return ;
		w->work_func = call_obj_move ;
		w->disp_flag = 0 ;
		w->sub_no = 0 ;
		w->dir = 0 ;
		w->type = call_finish_obj[i].kind ;
		w->rate_x = call_finish_obj[i].obj ;
		w->sub_type = pw->sub_type ;
		w->timer0 = call_finish_obj[i].start ;
		w->timer1 = call_finish_obj[i].end ;
		w->pos = call_finish_obj[i].pos ;
		w->acc = call_finish_obj[i].to ;
		w->scale.x = w->scale.y = w->scale.z = 1.0f ;
		switch( i ){
		case 0:
			w->obj_flag = OBJ_POS ;
			break ;
		case 1:
			w->col.r = w->col.g = w->col.b = 0.0f ;
			w->obj_flag = OBJ_POS | OBJ_FADE ;
			break ;
		case 2:
			w->obj_flag = OBJ_POS | OBJ_SCALE ;
			break ;
		}
		w->obj_no = w->rate_x ;
		w->obj = common_head->obj[( Sint16 )w->rate_x] ;
		w->master_w = pw ;
		w->timer2 = 110 ;
	}
}

/* the other finish's: its word that grows wide and its shadow, then the first two of the
   finish's, wider */
static void call_finish_word2_set( PLAYER_WORK *pw )
{
	static CALL_OBJ2 call_finish2_obj[2] = {
		{ 17, 9, 20, { 0.0f, 1.35f, -5.0f }, 30, { 1.0f, 1.0f, 1.0f } },
		{ 17, 9, 20, { 0.075f, 1.25f, -5.04f }, 30, { 1.0f, 1.0f, 1.0f } },
	} ;
	PLAYER_WORK *w ;
	Sint8 i ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( ( w = work_get( 0, 6, 0 ) ) == 0 ) return ;
		w->work_func = call_obj_move ;
		w->disp_flag = 0 ;
		w->sub_no = 0 ;
		w->dir = 0 ;
		w->type = call_finish2_obj[i].kind ;
		w->rate_x = call_finish2_obj[i].obj ;
		w->sub_type = pw->sub_type ;
		w->timer0 = call_finish2_obj[i].start ;
		w->timer1 = call_finish2_obj[i].end ;
		w->pos = call_finish2_obj[i].pos ;
		w->acc = call_finish2_obj[i].to ;
		w->scale.x = 0.0f ;
		w->scale.y = 1.0f ;
		w->scale.z = 1.0f ;
		switch( i ){
		case 0:
			w->obj_flag = OBJ_POS | OBJ_SCALE ;
			break ;
		case 1:
			w->col.r = w->col.g = w->col.b = 0.0f ;
			w->obj_flag = OBJ_POS | OBJ_SCALE | OBJ_FADE ;
			break ;
		}
		w->obj_no = w->rate_x ;
		w->obj = common_head->obj[( Sint16 )w->rate_x] ;
		w->master_w = pw ;
		w->timer2 = 70 ;
	}
	for( i = 0 ; i < 2 ; i ++ ){
		if( ( w = work_get( 0, 6, 0 ) ) == 0 ) return ;
		w->work_func = call_obj_move ;
		w->disp_flag = 0 ;
		w->sub_no = 0 ;
		w->dir = 0 ;
		w->type = call_finish_obj[i].kind ;
		w->rate_x = call_finish_obj[i].obj ;
		w->sub_type = pw->sub_type ;
		w->timer0 = call_finish_obj[i].start ;
		w->timer1 = call_finish_obj[i].end ;
		w->pos = call_finish_obj[i].pos ;
		w->acc = call_finish_obj[i].to ;
		w->scale.x = 0.75f ;
		w->scale.y = 0.75f ;
		w->scale.z = 1.0f ;
		switch( i ){
		case 0:
			w->obj_flag = OBJ_POS | OBJ_SCALE ;
			break ;
		case 1:
			w->col.r = w->col.g = w->col.b = 0.0f ;
			w->obj_flag = OBJ_POS | OBJ_SCALE | OBJ_FADE ;
			break ;
		}
		w->obj_no = w->rate_x ;
		w->obj = common_head->obj[( Sint16 )w->rate_x] ;
		w->master_w = pw ;
		w->timer2 = 70 ;
	}
}

/****************************************************************/
/*			The round's other ends' words						*/
/****************************************************************/
/* the line of seven pieces under the word, which grow in */
static void call_end_piece_set( PLAYER_WORK *pw )
{
	static CALL_PIECE2 call_end_piece[7] = {
		{ 1, { 0.0f, 1.0f, 1.0f }, { -2.864f, 0.415f, -7.5f }, 6, { 1.0f, 1.0f, 1.0f } },
		{ 3, { 0.0f, 1.0f, 1.0f }, { -1.909f, -0.54f, -7.5f }, 9, { 1.0f, 1.0f, 1.0f } },
		{ 6, { 0.0f, 1.0f, 1.0f }, { -0.955f, 0.415f, -7.5f }, 12, { 1.0f, 1.0f, 1.0f } },
		{ 9, { 0.0f, 1.0f, 1.0f }, { 0.0f, -0.54f, -7.5f }, 15, { 1.0f, 1.0f, 1.0f } },
		{ 6, { 0.0f, 1.0f, 1.0f }, { 0.955f, 0.415f, -7.5f }, 12, { 1.0f, 1.0f, 1.0f } },
		{ 3, { 0.0f, 1.0f, 1.0f }, { 1.909f, -0.54f, -7.5f }, 9, { 1.0f, 1.0f, 1.0f } },
		{ 1, { 0.0f, 1.0f, 1.0f }, { 2.864f, 0.415f, -7.5f }, 6, { 1.0f, 1.0f, 1.0f } },
	} ;
	PLAYER_WORK *w ;
	Sint8 i ;

	for( i = 0 ; i < sizeof( call_end_piece ) / sizeof( call_end_piece[0] ) ; i ++ ){
		if( ( w = work_get( 0, 6, 0 ) ) == 0 ) return ;
		w->work_func = call_obj_move ;
		w->disp_flag = 0 ;
		w->sub_no = 0 ;
		w->dir = 0 ;
		w->type = 10 ;
		w->rate_x = 20 ;
		w->sub_type = pw->sub_type ;
		w->timer0 = call_end_piece[i].start ;
		w->timer1 = call_end_piece[i].end ;
		w->pos = call_end_piece[i].pos ;
		w->scale = call_end_piece[i].scale ;
		w->acc = call_end_piece[i].to ;
		w->obj_flag = OBJ_POS | OBJ_SCALE ;
		w->obj_no = w->rate_x ;
		w->obj = common_head->obj[( Sint16 )w->rate_x] ;
		w->master_w = pw ;
		w->timer2 = 90 ;
	}
}

/* the word of model 18 + no */
static void call_word3_no_set( PLAYER_WORK *pw, Uint8 no )
{
	Sint32 obj ;

	obj = no + 18 ;
	call_word3_set( pw, obj ) ;
}

/* a word: the word, its black shadow and a see-through copy */
static void call_word3_set( PLAYER_WORK *pw, Sint32 no )
{
	static VEC3 call_word3_pos[8] = {
		{ 0.0f, 0.0f, -5.0f }, { 0.0f, 5.0f, 1.0f }, { 1.0f, 1.0f, 1.0f },
		{ 0.0f, 0.0f, -5.04f }, { 0.075f, -0.1f, -5.04f },
		{ 0.0f, 0.0f, -5.01f }, { 0.0f, 5.75f, 1.0f }, { 1.0f, 1.0f, 1.0f },
	} ;
	PLAYER_WORK *w ;

	if( ( w = work_get( 0, 6, 0 ) ) == 0 ) return ;
	w->work_func = call_obj_move ;
	w->disp_flag = 0 ;
	w->type = 10 ;
	w->rate_x = no ;
	w->timer0 = 20 ;
	w->timer1 = 35 ;
	w->pos = call_word3_pos[0] ;
	w->scale = call_word3_pos[1] ;
	w->acc = call_word3_pos[2] ;
	w->sub_no = 0 ;
	w->dir = 0 ;
	w->obj_flag = OBJ_POS ;
	w->obj_no = w->rate_x ;
	w->obj = common_head->obj[( Sint16 )w->rate_x] ;
	w->master_w = pw ;
	w->timer2 = 90 ;

	if( ( w = work_get( 0, 6, 0 ) ) == 0 ) return ;
	w->work_func = call_obj_move ;
	w->disp_flag = 0 ;
	w->type = 7 ;
	w->rate_x = no ;
	w->timer0 = 30 ;
	w->timer1 = 35 ;
	w->pos = call_word3_pos[3] ;
	w->acc = call_word3_pos[4] ;
	w->sub_no = 0 ;
	w->dir = 0 ;
	w->col.r = w->col.g = w->col.b = 0.0f ;
	w->obj_flag = OBJ_POS | OBJ_FADE ;
	w->obj_no = w->rate_x ;
	w->obj = common_head->obj[( Sint16 )w->rate_x] ;
	w->master_w = pw ;
	w->timer2 = 90 ;

	if( ( w = work_get( 0, 6, 0 ) ) == 0 ) return ;
	w->work_func = call_obj_move ;
	w->disp_flag = 0 ;
	w->type = 12 ;
	w->rate_x = no ;
	w->timer0 = 15 ;
	w->timer1 = 35 ;
	w->pos = call_word3_pos[5] ;
	w->scale = call_word3_pos[6] ;
	w->acc = call_word3_pos[7] ;
	w->sub_no = 0 ;
	w->dir = 0 ;
	w->obj_flag = OBJ_POS | OBJ_SCALE | OBJ_TRNSL ;
	w->obj_no = w->rate_x ;
	w->obj = common_head->obj[( Sint16 )w->rate_x] ;
	w->col.a = 1.0f ;
	w->master_w = pw ;
	w->timer2 = 90 ;
}
