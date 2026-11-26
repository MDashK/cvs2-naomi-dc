/* Todoh's effects: his loose parts, two works drawn from pictures his frames name, following him
   each frame (his own copy of shl00_init.c's); and two more, a picture thrown back off him once
   his frame is done with it, and one coming in from the screen's side. */
#include "player.h"

static PLAYER_WORK *free_set( PLAYER_WORK *w ) ;
static PLAYER_WORK *efct_set( PLAYER_WORK *w ) ;
static void free_move( PLAYER_WORK *ew ) ;
static void efct_move( PLAYER_WORK *ew ) ;
static void shl40_back_init( PLAYER_WORK *ew ) ;
static void shl40_front_init( PLAYER_WORK *ew ) ;
static void free_mov( PLAYER_WORK *ew ) ;
static void efct_mov( PLAYER_WORK *ew ) ;
static void shl40_die( PLAYER_WORK *ew ) ;
static void shl40_free( PLAYER_WORK *ew ) ;
static void free_char_set( PLAYER_WORK *ew ) ;
static void efct_char_set( PLAYER_WORK *ew ) ;
static void pls28_move( PLAYER_WORK *ew ) ;
static void type00_move( PLAYER_WORK *ew ) ;
static void type00_int( PLAYER_WORK *ew ) ;
static void type00_mov( PLAYER_WORK *ew ) ;
static void type01_move( PLAYER_WORK *ew ) ;
static void type01_int( PLAYER_WORK *ew ) ;
static void type01_mov( PLAYER_WORK *ew ) ;
static void pls28_die( PLAYER_WORK *ew ) ;
static void pls28_ers( PLAYER_WORK *ew ) ;
static void shl40_char_set( PLAYER_WORK *ew, int no ) ;

/****************************************************************/
/*			His parts set up when he comes in					*/
/****************************************************************/
void efct28_set( PLAYER_WORK *w )
{
	free_set( w ) ;
	efct_set( w ) ;
	return ;
}

/*==============================================================*/
/*			The work of each part								*/
/*==============================================================*/
static PLAYER_WORK *free_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 0, 0 ) ) ){
		ew->work_func = free_move ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->char_side ;
		ew->be_flag = 1 ;
		ew->unk_8d = 0 ;
	}
	return ew ;
}

static PLAYER_WORK *efct_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 0, 0 ) ) ){
		ew->work_func = efct_move ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->char_side ;
		ew->be_flag = 1 ;
		ew->unk_8d = 0 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each frame: drawn as he is, and its step run		*/
/*			unless a super stops the screen						*/
/*==============================================================*/
static void free_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl40_back_init,
		free_mov,
		shl40_die,
		shl40_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	ew->col = w->col ;
	ew->obj_flag = w->obj_flag ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	if( pl_sa_freeze_ck() == 0 ) tbl[ew->routine_0]( ew ) ;
}

static void efct_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl40_front_init,
		efct_mov,
		shl40_die,
		shl40_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	ew->col = w->col ;
	ew->obj_flag = w->obj_flag ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	if( pl_sa_freeze_ck() == 0 ) tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first step: his data, picture, place and		*/
/*			colours taken, 4 nearer than he is					*/
/*==============================================================*/
static void shl40_back_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	free_char_set( ew ) ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	ew->xyz = w->xyz ;
	ew->xyz.z.w.h -= 4 ;
	ew->prio = w->prio ;
	ew->sub_prio = 1 ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = 0 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

static void shl40_front_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	efct_char_set( ew ) ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	ew->xyz = w->xyz ;
	ew->xyz.z.w.h -= 4 ;
	ew->prio = w->prio ;
	ew->sub_prio = -1 ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = 0 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->obj_flag |= OBJ_FADE ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/*==============================================================*/
/*			Following him; gone once his work is another		*/
/*			fighter's											*/
/*==============================================================*/
static void free_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	free_char_set( ew ) ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz = w->xyz ;
}

static void efct_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	efct_char_set( ew ) ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz = w->xyz ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void shl40_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	shl40_free( ew ) ;
}

static void shl40_free( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/*==============================================================*/
/*			The picture his frame names for the part: shown and	*/
/*			started when it changes, run on while it doesn't,	*/
/*			hidden for none										*/
/*==============================================================*/
static void free_char_set( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	if( w->cg_adrs->back_char ){
		ew->disp_flag = 1 ;
		if( ew->dir == w->cg_adrs->back_char ) ef_char_move( ew ) ;
		else {
			ew->dir = w->cg_adrs->back_char ;
			ef_char_set( ew, tbl, w->cg_adrs->back_char ) ;
		}
	}
	else {
		ew->disp_flag = 0 ;
		ew->dir = 0 ;
	}
}

static void efct_char_set( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	if( w->cg_adrs->front_char ){
		ew->disp_flag = 1 ;
		if( ew->dir == w->cg_adrs->front_char ) ef_char_move( ew ) ;
		else {
			ew->dir = w->cg_adrs->front_char ;
			ef_char_set( ew, tbl, w->cg_adrs->front_char ) ;
		}
	}
	else {
		ew->disp_flag = 0 ;
		ew->dir = 0 ;
	}
}

/****************************************************************/
/*			An effect of his, of kind type						*/
/****************************************************************/
PLAYER_WORK *pls28_set( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 0, 0 ) ) ){
		ew->be_flag = 1 ;
		ew->work_func = pls28_move ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->char_side ;
		ew->spr_x1_flag = 0 ;
		ew->prio = 2 ;
		ew->type = type ;
	}
	return ew ;
}

/* gone with his work; drawn just behind him, as he is */
static void pls28_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type00_move,
		type01_move
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( ew->pl_type != w->pl_type ) Push_work( ew ) ;
	else {
		ew->prio = 2 ;
		ew->sub_prio = w->sub_prio - 1 ;
		ew->obj_flag = w->obj_flag ;
		ew->col = w->col ;
		ew->scale = w->scale ;
		tbl[ew->type]( ew ) ;
	}
}

/*==============================================================*/
/*			Kind 0: the picture his frame's cg_prm names, 64	*/
/*			ahead of him, then picture 13 thrown back with		*/
/*			sound 63 for 32 frames or till it leaves the screen	*/
/*==============================================================*/
static void type00_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type00_int,
		type00_mov,
		pls28_die,
		pls28_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void type00_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	ew->disp_flag = 1 ;
	ew->dir = 0 ;
	ew->pl_adrs = w->pl_adrs ;
	shl40_char_set( ew, w->cg_prm ) ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz = w->xyz ;
	if( ew->rl_flag == 0 ) ew->xyz.x.w.h += ( Sint16 )( w->scale.x * 64.0f ) ;
	else ew->xyz.x.w.h -= ( Sint16 )( w->scale.x * 64.0f ) ;
	ew->col_no = w->col_no ;
	ew->col_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
}

static void type00_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( !ew->routine_1 ){
		if( w->cg_prm ){
			shl40_char_set( ew, w->cg_prm ) ;
			return ;
		}
		ew->routine_1 ++ ;
		ew->timer0 = 32 ;
		ew->rate_x = -0x40000 ;
		ew->rate_gx = 0 ;
		ew->rate_y = 0x10000 ;
		ew->rate_gy = -0x2000 ;
		shl40_char_set( ew, 13 ) ;
		pl_rate_dir( ew ) ;
		CpSnd_cw_vo_Req( ew, 63 ) ;
	}
	else {
		if( screen_lr_ck( ew ) == 0 || -- ew->timer0 == 0 ) ew->routine_0 ++ ;
		else pl_rate_dir( ew ) ;
	}
}

/*==============================================================*/
/*			Kind 1: picture 14, 472 to his side of him, coming	*/
/*			in from the side the screen's middle is off, for 96	*/
/*			frames, then picture 15								*/
/*==============================================================*/
static void type01_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type01_int,
		type01_mov,
		pls28_die,
		pls28_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void type01_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	ew->disp_flag = 1 ;
	ew->dir = 0 ;
	ew->pl_adrs = w->pl_adrs ;
	shl40_char_set( ew, 14 ) ;
	ew->xyz = w->xyz ;
	ew->xyz.x.w.l = 0 ;
	if( w->xyz.x.l > scr_work.center_x.l ){
		ew->rl_flag = 1 ;
		ew->xyz.x.w.h -= 472 ;
	}
	else {
		ew->rl_flag = 0 ;
		ew->xyz.x.w.h += 472 ;
	}
	ew->rate_x = ew->rl_flag == 0 ? -0x40000 : 0x40000 ;
	ew->timer0 = 96 ;
	ew->col_no = w->col_no ;
	ew->col_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
}

static void type01_mov( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	if( ew->routine_1 == 0 ){
		ew->xyz.x.l += ew->rate_x ;
		if( -- ew->timer0 == 0 ){
			ew->routine_1 ++ ;
			shl40_char_set( ew, 15 ) ;
		}
	}
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void pls28_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ew->disp_flag = 0 ;
}

static void pls28_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/* his picture no */
static void shl40_char_set( PLAYER_WORK *ew, int no )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, no ) ;
}
