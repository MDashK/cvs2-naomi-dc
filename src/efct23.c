/* Eagle's effects: a loose part, a work drawn from pictures his frames name just behind him,
   following him each frame, and the flash of his counter super combo's swings. */
#include "player.h"

static void efct23_move( PLAYER_WORK *ew ) ;
static void shl35_init( PLAYER_WORK *ew ) ;
static void shl35_move( PLAYER_WORK *ew ) ;
static void shl35_die( PLAYER_WORK *ew ) ;
static void shl35_free( PLAYER_WORK *ew ) ;
static void efct23_char_set( PLAYER_WORK *ew ) ;
static void smoke23_move( PLAYER_WORK *ew ) ;
static void smoke23_int( PLAYER_WORK *ew ) ;
static void smoke23_mov( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			His part set up when he comes in, its work returned	*/
/****************************************************************/
PLAYER_WORK *efct23_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 0, 0 ) ) ){
		ew->be_flag = 1 ;
		ew->work_func = efct23_move ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each frame: drawn as he is, just behind him, and	*/
/*			its step run unless a super stops the screen; at	*/
/*			priority 2 from picture 7 on						*/
/*==============================================================*/
static void efct23_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl35_init,
		shl35_move,
		shl35_die,
		shl35_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio - 1 ;
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	if( pl_sa_freeze_ck() == 0 ) tbl[ew->routine_0]( ew ) ;
	if( ew->dir >= 7 ) ew->prio = 2 ;
}

/*==============================================================*/
/*			The first step: his data, picture, place, way and	*/
/*			colours taken										*/
/*==============================================================*/
static void shl35_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	efct23_char_set( ew ) ;
	ew->xyz = w->xyz ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = ( ew->dir >= 7 ) ? 5 : 1 ;
}

/*==============================================================*/
/*			Following him; gone once his work is another		*/
/*			fighter's											*/
/*==============================================================*/
static void shl35_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	efct23_char_set( ew ) ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz = w->xyz ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void shl35_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	shl35_free( ew ) ;
}

static void shl35_free( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/*==============================================================*/
/*			The picture his frame names for the part: shown and	*/
/*			started when it changes, last in its priority from	*/
/*			picture 7 on, run on while it doesn't unless a hit	*/
/*			stops him, hidden for none							*/
/*==============================================================*/
static void efct23_char_set( PLAYER_WORK *ew )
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
			ew->trnsl_dst = ( ew->dir >= 7 ) ? 5 : 1 ;
		}
	}
	else {
		ew->disp_flag = 0 ;
		ew->dir = 0 ;
	}
}

/****************************************************************/
/*			The flash of his counter super combo's swings; its	*/
/*			work returned										*/
/****************************************************************/
PLAYER_WORK *efct23_smoke_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 0, 0 ) ) ){
		ew->be_flag = 1 ;
		ew->work_func = smoke23_move ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each frame: drawn as he is, just behind him, and	*/
/*			its step run unless a super stops the screen		*/
/*==============================================================*/
static void smoke23_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		smoke23_int,
		smoke23_mov,
		shl35_die,
		shl35_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio - 1 ;
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	if( pl_sa_freeze_ck() == 0 ) tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first step: picture 5 of his, at his place and	*/
/*			way, with his colours								*/
/*==============================================================*/
static void smoke23_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	ew->disp_flag = 1 ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, 5 ) ;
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
/*			Following him: picture 6 once picture 5 has run		*/
/*			out, unless his frame names picture 4 for it; gone	*/
/*			when 6 has run out, or once his work is another		*/
/*			fighter's											*/
/*==============================================================*/
static void smoke23_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->rl_flag = w->rl_flag ;
	ew->xyz = w->xyz ;
	ef_char_move( ew ) ;
	if( ew->routine_1 == 0 ){
		if( w->cg_adrs->back_char != 4 && ew->cg_end_flag < 0 ){
			ew->routine_1 ++ ;
			hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
			tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
			ef_char_set( ew, tbl, 6 ) ;
		}
	}
	else if( ew->cg_end_flag < 0 ) Push_work( ew ) ;
}
