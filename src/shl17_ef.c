/* Iori Yagami's effects: the flames of his moves, of his entrance against Kyo and of the Saika,
   the flame where his shot is, and the fires his moves leave. */
#include "player.h"

static void free_set( PLAYER_WORK *w, Uint8 no, Uint8 type ) ;
static void efct_set( PLAYER_WORK *w, Uint8 no, Uint8 type ) ;
static void exp_fr_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;
static void exp_bk_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;
static void pls11_move( PLAYER_WORK *ew ) ;
static void pls11_fr_1_move( PLAYER_WORK *ew ) ;
static void pls11_fr_2_move( PLAYER_WORK *ew ) ;
static void pls11_fr_3_move( PLAYER_WORK *ew ) ;
static void yami_kasu11_move( PLAYER_WORK *ew ) ;
static void exp11_move( PLAYER_WORK *ew ) ;
static void pls11_int( PLAYER_WORK *ew ) ;
static void pls11_fr_1_int( PLAYER_WORK *ew ) ;
static void pls11_fr_2_int( PLAYER_WORK *ew ) ;
static void pls11_fr_3_int( PLAYER_WORK *ew ) ;
static void exp11_int( PLAYER_WORK *ew ) ;
static void yami_kasu11_int( PLAYER_WORK *ew ) ;
static void pls11_mov( PLAYER_WORK *ew ) ;
static void pls11_fr_1_mov( PLAYER_WORK *ew ) ;
static void pls11_fr_2_mov( PLAYER_WORK *ew ) ;
static void pls11_fr_3_mov( PLAYER_WORK *ew ) ;
static void exp11_mov( PLAYER_WORK *ew ) ;
static void ef17_die( PLAYER_WORK *ew ) ;
static void ef17_free( PLAYER_WORK *ew ) ;
static void pls11_fr_1_pos_set( PLAYER_WORK *ew ) ;
static void ef17_pos( PLAYER_WORK *ew ) ;
static void ef17_prio( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his, by its type						*/
/****************************************************************/
void pls11_set( PLAYER_WORK *w, Uint8 type )
{
	switch( type ){
	case 0 :
		free_set( w, 1, 0 ) ;
		efct_set( w, 2, 0 ) ;
		break ;
	case 1 :
		free_set( w, 5, 1 ) ;
		break ;
	case 2 :
		free_set( w, 4, 2 ) ;
		break ;
	case 3 :
		free_set( w, 6, 3 ) ;
		break ;
	}
}

/****************************************************************/
/*			A fire of his, x and y from him at his size			*/
/****************************************************************/
void exp11_set( PLAYER_WORK *w, Uint8 type, Sint16 x, Sint16 y )
{
	switch( type ){
	case 0 :
		exp_fr_set( w, x, y ) ;
		break ;
	case 1 :
		exp_bk_set( w, x, y ) ;
		break ;
	}
}

/****************************************************************/
/*			A flame where his shot sw is, facing its way		*/
/****************************************************************/
void yami_kasu11_set( PLAYER_WORK *sw )
{
	PLAYER_WORK *w = sw->master_w ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 0, 0 ) ) ){
		ew->work_func = yami_kasu11_move ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->xyz = sw->xyz ;
		ew->rl_flag = sw->rl_flag ;
		ew->type = 0 ;
		ew->be_flag = 1 ;
		ew->timer2 = 0 ;
	}
}

/*==============================================================*/
/*			A flame's work, behind him: picture no, its kind	*/
/*			by type												*/
/*==============================================================*/
static void free_set( PLAYER_WORK *w, Uint8 no, Uint8 type )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls11_move,
		pls11_fr_1_move,
		pls11_fr_2_move,
		pls11_fr_3_move
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 0, 0 ) ) ){
		ew->work_func = tbl[type] ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->type = no ;
		ew->be_flag = 1 ;
		ew->timer2 = 0 ;
	}
}

/* one in front of him */
static void efct_set( PLAYER_WORK *w, Uint8 no, Uint8 type )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls11_move
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 0, 0 ) ) ){
		ew->work_func = tbl[type] ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->type = no ;
		ew->be_flag = 1 ;
		ew->timer2 = 1 ;
	}
}

/*==============================================================*/
/*			A fire's work, picture 3 at x and y (rate_x and		*/
/*			rate_y) from him; behind him or in front			*/
/*==============================================================*/
static void exp_fr_set( PLAYER_WORK *w, Sint16 x, Sint16 y )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 0, 0 ) ) ){
		ew->work_func = exp11_move ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->type = 3 ;
		ew->be_flag = 1 ;
		ew->rate_x = x ;
		ew->rate_y = y ;
		ew->timer2 = 0 ;
	}
}

static void exp_bk_set( PLAYER_WORK *w, Sint16 x, Sint16 y )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 0, 0 ) ) ){
		ew->work_func = exp11_move ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->type = 3 ;
		ew->be_flag = 1 ;
		ew->rate_x = x ;
		ew->rate_y = y ;
		ew->timer2 = 1 ;
	}
}

/*==============================================================*/
/*			Each frame: drawn as he is at twice his size, by	*/
/*			its step unless he or his opponent is stopped;		*/
/*			gone once his work is another fighter's				*/
/*==============================================================*/
/* kind 0: on him while his special move goes on */
static void pls11_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls11_int,
		pls11_mov,
		ef17_die,
		ef17_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ef17_prio( ew ) ;
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale.x = w->scale.x * 2.0f ;
	ew->scale.y = w->scale.y * 2.0f ;
	ew->scale.z = w->scale.z ;
	if( w->hit_stop2 == 0 && em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

/* kind 1: at his hand in his entrance against Kyo */
static void pls11_fr_1_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls11_fr_1_int,
		pls11_fr_1_mov,
		ef17_die,
		ef17_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ef17_prio( ew ) ;
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale.x = w->scale.x * 2.0f ;
	ew->scale.y = w->scale.y * 2.0f ;
	ew->scale.z = w->scale.z ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

/* kind 2: before him in his entrance against Kyo */
static void pls11_fr_2_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls11_fr_2_int,
		pls11_fr_2_mov,
		ef17_die,
		ef17_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ef17_prio( ew ) ;
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale.x = w->scale.x * 2.0f ;
	ew->scale.y = w->scale.y * 2.0f ;
	ew->scale.z = w->scale.z ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

/* kind 3: at his hand through the Saika's start */
static void pls11_fr_3_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls11_fr_3_int,
		pls11_fr_3_mov,
		ef17_die,
		ef17_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ef17_prio( ew ) ;
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale.x = w->scale.x * 2.0f ;
	ew->scale.y = w->scale.y * 2.0f ;
	ew->scale.z = w->scale.z ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

/* the flame at his shot, at his own size */
static void yami_kasu11_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		yami_kasu11_int,
		pls11_fr_2_mov,
		ef17_die,
		ef17_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ef17_prio( ew ) ;
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

/* a fire: in its place to its animation's end */
static void exp11_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		exp11_int,
		exp11_mov,
		ef17_die,
		ef17_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ef17_prio( ew ) ;
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale.x = w->scale.x * 2.0f ;
	ew->scale.y = w->scale.y * 2.0f ;
	ew->scale.z = w->scale.z ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first steps: picture type, as he faces			*/
/*==============================================================*/
/* at his place */
static void pls11_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, ew->type ) ;
	ew->xyz = w->xyz ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/* at his hand as his frame says */
static void pls11_fr_1_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = ew->type ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, ew->dir ) ;
	pls11_fr_1_pos_set( ew ) ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/* 14 behind him and 97 up, at his size */
static void pls11_fr_2_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = ew->type ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, ew->dir ) ;
	ew->xyz = w->xyz ;
	if( w->rl_flag == 0 ) ew->xyz.x.w.h += ( int )( w->scale.x * 14.0f ) ;
	else ew->xyz.x.w.h -= ( int )( w->scale.x * 14.0f ) ;
	ew->xyz.y.w.h += ( int )( w->scale.y * 97.0f ) ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/* at his hand in the Saika */
static void pls11_fr_3_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = ew->type ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, ew->dir ) ;
	ef17_pos( ew ) ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/* at rate_x and rate_y from him, at his size */
static void exp11_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, ew->type ) ;
	ew->xyz = w->xyz ;
	if( w->rl_flag == 0 ) ew->xyz.x.w.h += ( int )( ew->rate_x * w->scale.x ) ;
	else ew->xyz.x.w.h -= ( int )( ew->rate_x * w->scale.x ) ;
	ew->xyz.y.w.h += ( int )( ew->rate_y * w->scale.y ) ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/* picture 0, still, where it was set */
static void yami_kasu11_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, 0 ) ;
	ew->rate_x = 0 ;
	ew->rate_gx = 0 ;
	ew->rate_y = 0 ;
	ew->rate_gy = 0 ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/*==============================================================*/
/*			The moves: hidden once his move is over				*/
/*==============================================================*/
/* at his x while its animation and his special move go on */
static void pls11_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( ew->cg_end_flag < 0 || w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 != 7 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else {
		ef_char_move( ew ) ;
		ew->xyz.x.w.h = w->xyz.x.w.h ;
	}
}

/* at his hand while his frame has a place for it */
static void pls11_fr_1_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( w->cg_type < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else {
		ef_char_move( ew ) ;
		pls11_fr_1_pos_set( ew ) ;
	}
}

/* to his animation's end */
static void pls11_fr_2_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( w->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else ef_char_move( ew ) ;
}

/* at his hand while his frame's cg_prm is set */
static void pls11_fr_3_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( w->cg_prm == 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else {
		ef17_pos( ew ) ;
		ef_char_move( ew ) ;
	}
}

/* to its animation's end */
static void exp11_mov( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else ef_char_move( ew ) ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void ef17_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ef17_free( ew ) ;
}

static void ef17_free( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/*==============================================================*/
/*			Its place at his hand									*/
/*==============================================================*/
/* by his frame's cg_type, at his size: its picture his frame's own_prm, shown while his frame
   has a place */
static void pls11_fr_1_pos_set( PLAYER_WORK *ew )
{
	static const Sint16 pos_tbl[] = {
		9, 94,
		-2, 91,
		-8, 87,
		-13, 81,
		-14, 68
	} ;
	PLAYER_WORK *w = ew->master_w ;
	Sint32 dx ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->xyz = w->xyz ;
	dx = ( int )( pos_tbl[w->cg_type * 2] * w->scale.x ) ;
	ew->xyz.y.w.h = ( int )( pos_tbl[w->cg_type * 2 + 1] * w->scale.y ) ;
	if( w->rl_flag == 0 ) ew->xyz.x.w.h += dx ;
	else ew->xyz.x.w.h -= dx ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	if( w->cg_adrs->head.b.cg_type >= 0 ){
		ew->disp_flag = 1 ;
		if( ew->dir == w->cg_adrs->own_prm ) ef_char_move( ew ) ;
		else {
			ew->dir = w->cg_adrs->own_prm ;
			ef_char_set( ew, tbl, w->cg_adrs->own_prm ) ;
		}
	}
	else {
		ew->disp_flag = 0 ;
		ew->dir = 0 ;
	}
}

/* 25 before him and 83 up, at his size */
static void ef17_pos( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->xyz = w->xyz ;
	if( w->rl_flag == 0 ) ew->xyz.x.w.h += ( int )( w->scale.x * 25.0f ) ;
	else ew->xyz.x.w.h -= ( int )( w->scale.x * 25.0f ) ;
	ew->xyz.y.w.h += ( int )( w->scale.y * 83.0f ) ;
}

/* its layer by timer2: 0 just behind him, 1 just in front, 2 its own */
static void ef17_prio( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	switch( ew->timer2 ){
	case 0 :
		ew->prio = w->prio ;
		ew->sub_prio = w->sub_prio - 1 ;
		break ;
	case 1 :
		ew->prio = w->prio ;
		ew->sub_prio = w->sub_prio + 1 ;
		break ;
	case 2 :
		break ;
	}
}
