/* Vega's effects: what he tosses at his opponent, which falls, lies and fades, and what drops
   from over him as he comes in. */
#include "player.h"

static void pls08_move( PLAYER_WORK *ew ) ;
static void type00_move( PLAYER_WORK *ew ) ;
static void toss_init( PLAYER_WORK *ew ) ;
static void toss_move( PLAYER_WORK *ew ) ;
static void toss_wait( PLAYER_WORK *ew ) ;
static void toss_fall( PLAYER_WORK *ew ) ;
static void toss_lie( PLAYER_WORK *ew ) ;
static void toss_fade( PLAYER_WORK *ew ) ;
static void type01_move( PLAYER_WORK *ew ) ;
static void drop_init( PLAYER_WORK *ew ) ;
static void drop_move( PLAYER_WORK *ew ) ;
static void drop_fall( PLAYER_WORK *ew ) ;
static void drop_run( PLAYER_WORK *ew ) ;
static void ef08_die( PLAYER_WORK *ew ) ;
static void ef08_free( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his, by its type; its work returned	*/
/****************************************************************/
PLAYER_WORK *pls08_set( PLAYER_WORK *w, Uint8 type, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 0, 0 ) ) ){
		ew->work_func = pls08_move ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->type = type ;
		ew->sub_type = no ;
		ew->be_flag = 1 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each frame: his look and size, and its type run		*/
/*			unless his opponent's sa_stop_flag is set; gone		*/
/*			once his work is another fighter's					*/
/*==============================================================*/
static void pls08_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type00_move,
		type01_move
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	if( em->sa_stop_flag == 0 ) tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			Type 0: the thing he tosses, by its step			*/
/*==============================================================*/
static void type00_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		toss_init,
		toss_move,
		ef08_die,
		ef08_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/* the first step: picture 5 at his place and way, in front of his priority */
static void toss_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, 5 ) ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->prio = 0 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
	ew->xyz = w->xyz ;
}

/* its moves, by its second step */
static void toss_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		toss_wait,
		toss_fall,
		toss_lie,
		toss_fade
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/* in his hand until its frame's cg_type: then let go, thrown up towards his opponent */
static void toss_wait( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;
	Sint32 x ;

	ef_char_move( ew ) ;
	if( ew->cg_type ){
		ew->cg_type = 0 ;
		ew->routine_1 ++ ;
		x = ( em->xyz.x.w.h - ew->xyz.x.w.h ) / 32 ;
		ew->rate_x = x * 0x6000 ;
		ew->rate_gx = 0 ;
		ew->rate_y = 0x60000 ;
		ew->rate_gy = -0x3000 ;
		if( ew->rl_flag == 0 ) ew->xyz.x.w.h -= ( int )( ew->scale.x * 35.0f ) ;
		else ew->xyz.x.w.h += ( int )( ew->scale.x * 35.0f ) ;
		ew->xyz.y.w.h += ( int )( ew->scale.y * 127.0f ) ;
	}
}

/* falling to the floor; picture 6 there, to lie 60 frames */
static void toss_fall( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	pl_rate_add( ew ) ;
	if( w->ground_y > ew->xyz.y.w.h ){
		ew->xyz.y.w.h = w->ground_y ;
		ew->xyz.y.w.l = 0 ;
		ew->routine_1 ++ ;
		hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
		tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
		ef_char_set( ew, tbl, 6 ) ;
		ew->timer0 = 60 ;
	}
}

/* lying there, then 30 frames to fade */
static void toss_lie( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	if( ew->timer0 -- == 0 ){
		ew->routine_1 ++ ;
		ew->timer0 = 30 ;
	}
}

/* fading out; hidden at the end */
static void toss_fade( PLAYER_WORK *ew )
{
	ew->obj_flag |= OBJ_TRNSL ;
	ew->col.a -= 1.0f / 30.0f ;
	if( ew->timer0 -- == 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			Type 1: the thing that drops as he comes in, by its	*/
/*			step												*/
/*==============================================================*/
static void type01_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		drop_init,
		drop_move,
		ef08_die,
		ef08_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/* the first step: picture 0 high over him, falling; run at once */
static void drop_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, 0 ) ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->xyz = w->xyz ;
	ew->xyz.y.w.h += ( int )( ew->scale.y * 144.0f ) ;
	ew->rate_y = -0x10000 ;
	ew->rate_gy = 0 ;
	ew->prio = 0 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
	drop_move( ew ) ;
}

/* its moves, by its second step */
static void drop_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		drop_fall,
		drop_run
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/* falling until his frame's cg_type; picture 1 then */
static void drop_fall( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ef_char_move( ew ) ;
	pl_rate_add_y( ew ) ;
	if( w->cg_type ){
		ew->routine_1 ++ ;
		hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
		tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
		ef_char_set( ew, tbl, 1 ) ;
	}
}

/* run until its picture runs out */
static void drop_run( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ) ew->routine_0 ++ ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void ef08_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ew->disp_flag = 0 ;
}

static void ef08_free( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}
