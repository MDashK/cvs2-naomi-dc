/* Mai's effects: her loose parts, works drawn twice her size from pictures her frames name, one
   behind her and one in front, and one behind another of her works, each following its own. */
#include "player.h"

static void free14_move( PLAYER_WORK *ew ) ;
static void free14_ps_move( PLAYER_WORK *ew ) ;
static void shl20_init( PLAYER_WORK *ew ) ;
static void part_init( PLAYER_WORK *ew ) ;
static void free14_mov( PLAYER_WORK *ew ) ;
static void free14_ps_mov( PLAYER_WORK *ew ) ;
static void shl20_die( PLAYER_WORK *ew ) ;
static void shl20_free( PLAYER_WORK *ew ) ;
static void free14_char_set( PLAYER_WORK *ew ) ;
static void efct14_char_set( PLAYER_WORK *ew ) ;
static void free14_ps_char_set( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			Her parts set up when she comes in, the one behind	*/
/*			her (type 0) and the one in front (1); the last		*/
/*			work returned										*/
/****************************************************************/
PLAYER_WORK *efct14_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 0, 0 ) ) ){
		ew->work_func = free14_move ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->type = 0 ;
		ew->be_flag = 1 ;
	}
	if( ( ew = Pull_work( 0, 0, 0 ) ) ){
		ew->work_func = free14_move ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->type = 1 ;
		ew->be_flag = 1 ;
	}
	return ew ;
}

/****************************************************************/
/*			A part behind her work mw; its work returned		*/
/****************************************************************/
PLAYER_WORK *free14_ps_set( PLAYER_WORK *mw )
{
	PLAYER_WORK *w = mw->master_w ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 0, 0 ) ) ){
		ew->work_func = free14_ps_move ;
		ew->master_w = w ;
		ew->ef_w = mw ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->be_flag = 1 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each frame: drawn as she is at twice her size, just	*/
/*			behind her or in front, and its step run unless a	*/
/*			super stops the screen								*/
/*==============================================================*/
static void free14_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl20_init,
		free14_mov,
		shl20_die,
		shl20_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	ew->prio = w->prio ;
	if( ew->type == 0 ) ew->sub_prio = w->sub_prio - 1 ;
	else ew->sub_prio = w->sub_prio + 1 ;
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->scale.x *= 2.0f ;
	ew->scale.y *= 2.0f ;
	if( pl_sa_freeze_ck() == 0 ) tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The same, just behind her work						*/
/*==============================================================*/
static void free14_ps_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		part_init,
		free14_ps_mov,
		shl20_die,
		shl20_free
	} ;
	PLAYER_WORK *mw = ew->ef_w ;
	PLAYER_WORK *w = ew->master_w ;

	ew->prio = mw->prio ;
	ew->sub_prio = mw->sub_prio - 1 ;
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->scale.x *= 2.0f ;
	ew->scale.y *= 2.0f ;
	if( pl_sa_freeze_ck() == 0 ) tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first step: her data, picture, place and		*/
/*			colours taken, its way 0							*/
/*==============================================================*/
static void shl20_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	if( ew->type == 0 ) free14_char_set( ew ) ;
	else efct14_char_set( ew ) ;
	ew->xyz = w->xyz ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = 0 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

static void part_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *mw = ew->ef_w ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	free14_ps_char_set( ew ) ;
	ew->xyz = mw->xyz ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = 0 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/*==============================================================*/
/*			Following her, or her work; ended once that ends,	*/
/*			gone once her work is another fighter's				*/
/*==============================================================*/
static void free14_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	if( w->routine_0 >= 2 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else if( ew->type == 0 ) free14_char_set( ew ) ;
	else efct14_char_set( ew ) ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz = w->xyz ;
}

static void free14_ps_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *mw = ew->ef_w ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	if( mw->routine_0 >= 2 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else free14_ps_char_set( ew ) ;
	ew->rl_flag = mw->rl_flag ;
	ew->xyz = mw->xyz ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void shl20_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	shl20_free( ew ) ;
}

static void shl20_free( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/*==============================================================*/
/*			The picture her frame names for the part: shown and	*/
/*			started when it changes, run on while it doesn't	*/
/*			unless a hit stops her, hidden for none				*/
/*==============================================================*/
static void free14_char_set( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	if( w->cg_adrs->back_char ){
		ew->disp_flag = 1 ;
		if( ew->dir == w->cg_adrs->back_char ){
			if( w->hit_stop2 == 0 ) ef_char_move( ew ) ;
		}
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

static void efct14_char_set( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	if( w->cg_adrs->front_char ){
		ew->disp_flag = 1 ;
		if( ew->dir == w->cg_adrs->front_char ){
			if( w->hit_stop2 == 0 ) ef_char_move( ew ) ;
		}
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

/* the picture her work's frame names */
static void free14_ps_char_set( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *mw = ew->ef_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	if( mw->cg_adrs->back_char ){
		ew->disp_flag = 1 ;
		if( ew->dir == mw->cg_adrs->back_char ){
			if( w->hit_stop2 == 0 ) ef_char_move( ew ) ;
		}
		else {
			ew->dir = mw->cg_adrs->back_char ;
			ef_char_set( ew, tbl, mw->cg_adrs->back_char ) ;
		}
	}
	else {
		ew->disp_flag = 0 ;
		ew->dir = 0 ;
	}
}
