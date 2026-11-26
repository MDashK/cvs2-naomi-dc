/* Kyo's effects: a loose part, a work drawn twice his size from pictures his frames name just
   behind him, following him each frame. */
#include "player.h"

static void efct10_move( PLAYER_WORK *ew ) ;
static void shl16_init( PLAYER_WORK *ew ) ;
static void efct10_mov( PLAYER_WORK *ew ) ;
static void shl16_die( PLAYER_WORK *ew ) ;
static void shl16_free( PLAYER_WORK *ew ) ;
static void efct10_char_set( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			His part set up when he comes in, its work returned	*/
/****************************************************************/
PLAYER_WORK *efct10_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 0, 0 ) ) ){
		ew->work_func = efct10_move ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->be_flag = 1 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each frame: drawn as he is at twice his size, just	*/
/*			behind him, and its step run unless a super stops	*/
/*			the screen											*/
/*==============================================================*/
static void efct10_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl16_init,
		efct10_mov,
		shl16_die,
		shl16_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio - 1 ;
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->scale.x *= 2.0f ;
	ew->scale.y *= 2.0f ;
	if( pl_sa_freeze_ck() == 0 ) tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first step: his data, picture, place, way and	*/
/*			colours taken										*/
/*==============================================================*/
static void shl16_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	efct10_char_set( ew ) ;
	ew->xyz = w->xyz ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/*==============================================================*/
/*			Following him; gone once his work is another		*/
/*			fighter's											*/
/*==============================================================*/
static void efct10_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	efct10_char_set( ew ) ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz = w->xyz ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void shl16_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	shl16_free( ew ) ;
}

static void shl16_free( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/*==============================================================*/
/*			The picture his frame names for the part: shown and	*/
/*			started when it changes, run on while it doesn't	*/
/*			unless a hit stops him, hidden for none; pictures	*/
/*			13 and 14 drawn at priority 0, the rest last in his	*/
/*==============================================================*/
static void efct10_char_set( PLAYER_WORK *ew )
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
		if( ew->dir == 13 || ew->dir == 14 ) ew->prio = 0 ;
		else ew->sub_prio = -1 ;
	}
	else {
		ew->disp_flag = 0 ;
		ew->dir = 0 ;
	}
}
