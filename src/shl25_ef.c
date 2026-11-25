/* Rugal's effects: the pictures his entrances throw out beside him, and the ones on him through
   his special move 8, each kind by its own routines. */
#include "player.h"

static void ef25_set( PLAYER_WORK *w, Uint8 kind ) ;
static void ef25_main( PLAYER_WORK *ew ) ;
static void ef25_0_main( PLAYER_WORK *ew ) ;
static void ef25_1_main( PLAYER_WORK *ew ) ;
static void ef25_2_main( PLAYER_WORK *ew ) ;
static void ef25_3_main( PLAYER_WORK *ew ) ;
static void ef25_4_main( PLAYER_WORK *ew ) ;
static void ef25_5_main( PLAYER_WORK *ew ) ;
static void ef25_6_main( PLAYER_WORK *ew ) ;
static void ef25_0_init( PLAYER_WORK *ew ) ;
static void ef25_0_move( PLAYER_WORK *ew ) ;
static void ef25_0_rise( PLAYER_WORK *ew ) ;
static void ef25_0_out( PLAYER_WORK *ew ) ;
static void ef25_1_init( PLAYER_WORK *ew ) ;
static void ef25_1_move( PLAYER_WORK *ew ) ;
static void ef25_1_wait( PLAYER_WORK *ew ) ;
static void ef25_1_out( PLAYER_WORK *ew ) ;
static void ef25_2_init( PLAYER_WORK *ew ) ;
static void ef25_2_move( PLAYER_WORK *ew ) ;
static void ef25_2_wait( PLAYER_WORK *ew ) ;
static void ef25_2_end( PLAYER_WORK *ew ) ;
static void ef25_2_fly( PLAYER_WORK *ew ) ;
static void ef25_3_init( PLAYER_WORK *ew ) ;
static void ef25_3_move( PLAYER_WORK *ew ) ;
static void ef25_3_wait( PLAYER_WORK *ew ) ;
static void ef25_3_end( PLAYER_WORK *ew ) ;
static void ef25_3_fly( PLAYER_WORK *ew ) ;
static void ef25_4_init( PLAYER_WORK *ew ) ;
static void ef25_4_move( PLAYER_WORK *ew ) ;
static void ef25_4_on( PLAYER_WORK *ew ) ;
static void ef25_5_init( PLAYER_WORK *ew ) ;
static void ef25_5_move( PLAYER_WORK *ew ) ;
static void ef25_5_on( PLAYER_WORK *ew ) ;
static void ef25_6_init( PLAYER_WORK *ew ) ;
static void ef25_6_move( PLAYER_WORK *ew ) ;
static void ef25_6_on( PLAYER_WORK *ew ) ;
static void ef25_die( PLAYER_WORK *ew ) ;
static void ef25_free( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his, of kind no: 0 to 3 his entrances',	*/
/*			4 to 6 his special move 8's							*/
/****************************************************************/
void shl25_ef_set( PLAYER_WORK *w, Uint8 no )
{
	switch( no ){
	case 0 :
		ef25_set( w, 0 ) ;
		break ;
	case 1 :
		ef25_set( w, 1 ) ;
		break ;
	case 2 :
		ef25_set( w, 2 ) ;
		break ;
	case 3 :
		ef25_set( w, 3 ) ;
		break ;
	case 4 :
		ef25_set( w, 4 ) ;
		break ;
	case 5 :
		ef25_set( w, 5 ) ;
		break ;
	case 6 :
		ef25_set( w, 6 ) ;
		break ;
	}
}

/* its work, its first frame run at once (even when it got none) */
static void ef25_set( PLAYER_WORK *w, Uint8 kind )
{
	PLAYER_WORK *ew ;

	if( ( ew = work_get( 0, 0, 0 ) ) ){
		ew->work_func = ef25_main ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->type = kind ;
		ew->be_flag = 1 ;
		ew->spr_x1_flag = 0 ;
		ew->prio = 2 ;
	}
	ef25_main( ew ) ;
}

/* each frame: drawn as he is, by its kind's routines unless his opponent is stopped; gone once
   his work is another fighter's. Kinds 5 and 6 were meant to keep their own colour, but the test
   lets every kind through */
static void ef25_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ef25_0_main,
		ef25_1_main,
		ef25_2_main,
		ef25_3_main,
		ef25_4_main,
		ef25_5_main,
		ef25_6_main
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
		return ;
	}
	ew->obj_flag = w->obj_flag ;
	ew->scale = w->scale ;
	if( ew->type != 5 || ew->type != 6 ){
		ew->obj_flag |= OBJ_TRNSL ;
		ew->col.a = w->col.a ;
	}
	if( em->sa_stop_flag == 0 ) tbl[ew->type]( ew ) ;
}

static void ef25_0_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ef25_0_init,
		ef25_0_move,
		ef25_die,
		ef25_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void ef25_1_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ef25_1_init,
		ef25_1_move,
		ef25_die,
		ef25_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void ef25_2_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ef25_2_init,
		ef25_2_move,
		ef25_die,
		ef25_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void ef25_3_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ef25_3_init,
		ef25_3_move,
		ef25_die,
		ef25_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void ef25_4_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ef25_4_init,
		ef25_4_move,
		ef25_die,
		ef25_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void ef25_5_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ef25_5_init,
		ef25_5_move,
		ef25_die,
		ef25_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void ef25_6_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ef25_6_init,
		ef25_6_move,
		ef25_die,
		ef25_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			Kind 0, against Guile: picture 11, 96 to his side	*/
/*			and turned to face him								*/
/*==============================================================*/
static void ef25_0_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	ew->xyz = w->xyz ;
	if( !w->rl_flag ) ew->xyz.x.w.h -= ( int )( w->scale.x * 96.0f ) ;
	else ew->xyz.x.w.h += ( int )( w->scale.x * 96.0f ) ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->rl_flag = ( ew->rl_flag + 1 ) & 1 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, 11 ) ;
	ew->prio = 7 ;
	ew->rate_x = 134 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 32 ;
	ew->size_right = ew->size_left = 32 ;
}

static void ef25_0_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ef25_0_rise,
		ef25_0_out
	} ;

	if( !Sys->move_stop ) tbl[ew->routine_1]( ew ) ;
}

/* to its animation's end, while it is on the screen, his fight goes on and it is not below the
   floor */
static void ef25_0_rise( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( scr_in_x_ck( ew ) ){
		if( ( w->routine_0 != 1 && w->routine_1 != 1 ) || ew->xyz.y.w.h < w->ground_y ) ew->routine_1 ++ ;
		if( ew->cg_end_flag < 0 ) ew->routine_1 ++ ;
	}
	else ew->routine_1 ++ ;
	ef_char_move2( ew ) ;
}

/* gone once off the screen */
static void ef25_0_out( PLAYER_WORK *ew )
{
	if( !scr_in_x_ck( ew ) ) ew->routine_0 ++ ;
}

/*==============================================================*/
/*			Kind 1, set by nothing: picture 12, 32 to his side	*/
/*			and turned to face him, for 30 frames				*/
/*==============================================================*/
static void ef25_1_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	ew->xyz = w->xyz ;
	if( !w->rl_flag ) ew->xyz.x.w.h -= ( int )( w->scale.x * 32.0f ) ;
	else ew->xyz.x.w.h += ( int )( w->scale.x * 32.0f ) ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->rl_flag = ( ew->rl_flag + 1 ) & 1 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, 12 ) ;
	ew->prio = 5 ;
	ew->rate_x = 30 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 32 ;
	ew->size_right = ew->size_left = 32 ;
}

static void ef25_1_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ef25_1_wait,
		ef25_1_out
	} ;

	if( !Sys->move_stop ) tbl[ew->routine_1]( ew ) ;
}

static void ef25_1_wait( PLAYER_WORK *ew )
{
	if( scr_in_x_ck( ew ) ){
		ew->rate_x -- ;
		if( !ew->rate_x ) ew->routine_0 ++ ;
	}
	else ew->routine_0 ++ ;
	ef_char_move2( ew ) ;
}

static void ef25_1_out( PLAYER_WORK *ew )
{
	if( !scr_in_x_ck( ew ) ) ew->routine_0 ++ ;
}

/*==============================================================*/
/*			Kind 2, his entrance: picture 13 or 17 at random,	*/
/*			32 to his side, held 176 frames while his fight		*/
/*			goes on, then pictures 14 and 15, flying off		*/
/*==============================================================*/
static void ef25_2_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	ew->xyz = w->xyz ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	if( random() & 1 ) ef_char_set2( ew, tbl, 13 ) ;
	else ef_char_set2( ew, tbl, 17 ) ;
	ew->rate_x = 70 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 32 ;
	ew->size_right = ew->size_left = 32 ;
	ew->xyz = w->xyz ;
	if( ew->rl_flag ) ew->xyz.x.w.h -= ( int )( w->scale.x * 32.0f ) ;
	else ew->xyz.x.w.h += ( int )( w->scale.x * 32.0f ) ;
	ew->timer0 = 176 ;
	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio - 1 ;
}

static void ef25_2_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ef25_2_wait,
		ef25_2_end,
		ef25_2_fly
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( !Sys->move_stop ) tbl[ew->routine_1]( ew ) ;
}

static void ef25_2_wait( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	if( w->routine_0 != 1 && w->routine_1 != 1 ) ew->routine_1 ++ ;
	else {
		ew->timer0 -- ;
		if( !ew->timer0 ){
			ew->routine_1 ++ ;
			hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
			tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
			ef_char_set2( ew, tbl, 14 ) ;
		}
	}
	ef_char_move2( ew ) ;
}

static void ef25_2_end( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	if( ew->cg_end_flag < 0 ){
		ew->routine_1 ++ ;
		hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
		tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
		ef_char_set2( ew, tbl, 15 ) ;
	}
	ef_char_move2( ew ) ;
}

/* away from him at 3 a frame, gone once off the screen */
static void ef25_2_fly( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( !scr_in_x_ck( ew ) ) ew->routine_0 ++ ;
	else {
		if( ew->rl_flag ) ew->xyz.x.w.h -= ( int )( w->scale.x * 3.0f ) ;
		else ew->xyz.x.w.h += ( int )( w->scale.x * 3.0f ) ;
		ef_char_move2( ew ) ;
	}
}

/*==============================================================*/
/*			Kind 3, against Sagat: picture 47, as kind 2 but	*/
/*			ending in pictures 16 and 15, with his sound 39		*/
/*==============================================================*/
static void ef25_3_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	ew->xyz = w->xyz ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, 47 ) ;
	ew->rate_x = 70 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 32 ;
	ew->size_right = ew->size_left = 32 ;
	ew->xyz = w->xyz ;
	if( ew->rl_flag ) ew->xyz.x.w.h -= ( int )( w->scale.x * 32.0f ) ;
	else ew->xyz.x.w.h += ( int )( w->scale.x * 32.0f ) ;
	ew->timer0 = 176 ;
	ew->prio = 3 ;
}

static void ef25_3_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ef25_3_wait,
		ef25_3_end,
		ef25_3_fly
	} ;

	if( !Sys->move_stop ) tbl[ew->routine_1]( ew ) ;
}

static void ef25_3_wait( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	if( w->routine_0 != 1 && w->routine_1 != 1 ) ew->routine_1 ++ ;
	else {
		ew->timer0 -- ;
		if( !ew->timer0 ){
			ew->routine_1 ++ ;
			hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
			tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
			ef_char_set2( ew, tbl, 16 ) ;
		}
	}
	ef_char_move2( ew ) ;
	if( ew->cg_type == 2 ){
		ew->cg_type = 0 ;
		pl_sound_set( w, 39 ) ;
	}
}

static void ef25_3_end( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	if( ew->cg_end_flag < 0 ){
		ew->routine_1 ++ ;
		hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
		tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
		ef_char_set2( ew, tbl, 15 ) ;
	}
	ef_char_move2( ew ) ;
	if( ew->cg_type == 2 ){
		ew->cg_type = 0 ;
		pl_sound_set( w, 39 ) ;
	}
}

static void ef25_3_fly( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( !scr_in_x_ck( ew ) ) ew->routine_0 ++ ;
	else {
		if( ew->rl_flag ) ew->xyz.x.w.h -= ( int )( w->scale.x * 3.0f ) ;
		else ew->xyz.x.w.h += ( int )( w->scale.x * 3.0f ) ;
		ef_char_move2( ew ) ;
	}
}

/*==============================================================*/
/*			Kinds 4 to 6, his special move 8: pictures 44 to 46	*/
/*			on him while his fight goes on, the last two paler	*/
/*==============================================================*/
static void ef25_4_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	ew->xyz = w->xyz ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, 44 ) ;
	ew->prio = 7 ;
	ew->rate_x = 134 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 32 ;
	ew->size_right = ew->size_left = 32 ;
}

static void ef25_4_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ef25_4_on
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/* at his place to its animation's end, while it is on the screen and his fight goes on */
static void ef25_4_on( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->xyz = w->xyz ;
	if( !scr_in_x_ck( ew ) || ( w->routine_0 != 1 && w->routine_1 != 1 ) || ew->cg_end_flag < 0 ) ew->routine_0 ++ ;
	ef_char_move2( ew ) ;
}

static void ef25_5_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	ew->xyz = w->xyz ;
	ew->col.a = 0.75f ;
	ew->obj_flag |= OBJ_TRNSL ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, 45 ) ;
	ew->prio = 6 ;
	ew->rate_x = 134 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 32 ;
	ew->size_right = ew->size_left = 32 ;
}

static void ef25_5_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ef25_5_on
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/* the same, paler while its frame's cg_type is 1, and left where it is while it is 2 */
static void ef25_5_on( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( !scr_in_x_ck( ew ) || ( w->routine_0 != 1 && w->routine_1 != 1 ) || ew->cg_end_flag < 0 ) ew->routine_0 ++ ;
	ef_char_move2( ew ) ;
	ew->col.a = ew->cg_type == 1 ? 0.5f : 0.75f ;
	if( ew->cg_type != 2 ) ew->xyz = w->xyz ;
}

static void ef25_6_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	ew->xyz = w->xyz ;
	ew->col.a = 0.5f ;
	ew->obj_flag |= OBJ_TRNSL ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, 46 ) ;
	ew->prio = 7 ;
	ew->rate_x = 134 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 32 ;
	ew->size_right = ew->size_left = 32 ;
}

static void ef25_6_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ef25_6_on
	} ;

	tbl[ew->routine_1]( ew ) ;
}

static void ef25_6_on( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->xyz = w->xyz ;
	if( !scr_in_x_ck( ew ) || ( w->routine_0 != 1 && w->routine_1 != 1 ) || ew->cg_end_flag < 0 ) ew->routine_0 ++ ;
	ef_char_move2( ew ) ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void ef25_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
}

static void ef25_free( PLAYER_WORK *ew )
{
	work_free( ew ) ;
}
