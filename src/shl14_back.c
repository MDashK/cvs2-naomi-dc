/* Morrigan's loose part for one of her own works: a work drawn from the picture the other
   work's frame names, just behind it, following it each frame. */
#include "player.h"

static void efct_move( PLAYER_WORK *ew ) ;
static void back_init( PLAYER_WORK *ew ) ;
static void efct_mov( PLAYER_WORK *ew ) ;
static void back_die( PLAYER_WORK *ew ) ;
static void back_free( PLAYER_WORK *ew ) ;
static void efct_char_set( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			Set for work mw; its work returned					*/
/****************************************************************/
PLAYER_WORK *efct0e_set( PLAYER_WORK *mw )
{
	PLAYER_WORK *w = mw->master_w ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 0, 0 ) ) ){
		ew->work_func = efct_move ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->ef_w = mw ;
		ew->be_flag = 1 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each frame: drawn as the work is, just behind it,	*/
/*			and its step run unless a super stops the screen	*/
/*==============================================================*/
static void efct_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		back_init,
		efct_mov,
		back_die,
		back_free
	} ;
	PLAYER_WORK *mw = ew->ef_w ;

	ew->prio = mw->prio ;
	ew->sub_prio = mw->sub_prio - 1 ;
	ew->obj_flag = mw->obj_flag ;
	ew->col = mw->col ;
	ew->scale = mw->scale ;
	if( pl_sa_freeze_ck() == 0 ) tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first step: her data taken, and the work's		*/
/*			picture, place, way and colours						*/
/*==============================================================*/
static void back_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *mw = ew->ef_w ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	efct_char_set( ew ) ;
	ew->xyz = mw->xyz ;
	ew->col_flag = 1 ;
	ew->col_no = mw->col_no ;
	ew->rl_flag = mw->rl_flag ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/*==============================================================*/
/*			Following the work; gone once it is gone, ending or	*/
/*			another fighter's									*/
/*==============================================================*/
static void efct_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *mw = ew->ef_w ;

	if( mw == 0 || mw->routine_0 > 1 ){
		Push_work( ew ) ;
		return ;
	}
	if( ew->pl_type != mw->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	efct_char_set( ew ) ;
	ew->rl_flag = mw->rl_flag ;
	ew->xyz = mw->xyz ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void back_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	back_free( ew ) ;
}

static void back_free( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/*==============================================================*/
/*			The picture the work's frame names for the part:	*/
/*			shown and started when it changes, run on while it	*/
/*			doesn't, hidden for none							*/
/*==============================================================*/
static void efct_char_set( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *mw = ew->ef_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	if( mw->cg_adrs->back_char ){
		ew->disp_flag = 1 ;
		if( ew->dir == mw->cg_adrs->back_char ) ef_char_move( ew ) ;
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
