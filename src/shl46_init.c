/* God Rugal's effects: a loose part, a work drawn from pictures his frames name just behind him,
   following him each frame, at twice his size while its cg_type is set. */
#include "player.h"

static void shl46_main( PLAYER_WORK *ew ) ;
static void shl46_init( PLAYER_WORK *ew ) ;
static void shl46_move( PLAYER_WORK *ew ) ;
static void shl46_die( PLAYER_WORK *ew ) ;
static void shl46_free( PLAYER_WORK *ew ) ;
static void shl46_char( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			His part set up when he comes in, its work returned	*/
/****************************************************************/
PLAYER_WORK *shl46_ef_init( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = work_get( 0, 0, 0 ) ) ){
		ew->work_func = shl46_main ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->be_flag = 1 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each frame: drawn as he is, just behind him, and	*/
/*			its step run unless a super stops the screen; twice	*/
/*			his size while its cg_type is set					*/
/*==============================================================*/
static void shl46_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl46_init,
		shl46_move,
		shl46_die,
		shl46_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio - 1 ;
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	if( pl_sa_freeze_ck() == 0 ) tbl[ew->routine_0]( ew ) ;
	ew->scale = w->scale ;
	if( ew->cg_type ){
		ew->scale.x *= 2.0f ;
		ew->scale.y *= 2.0f ;
	}
}

/*==============================================================*/
/*			The first step: his data, picture, place, way and	*/
/*			colours taken										*/
/*==============================================================*/
static void shl46_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	shl46_char( ew ) ;
	ew->xyz = w->xyz ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 1 ;
	ew->trnsl_dst = 1 ;
}

/*==============================================================*/
/*			Following him; gone once his work is another		*/
/*			fighter's											*/
/*==============================================================*/
static void shl46_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
		return ;
	}
	shl46_char( ew ) ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz = w->xyz ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void shl46_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	shl46_free( ew ) ;
}

static void shl46_free( PLAYER_WORK *ew )
{
	work_free( ew ) ;
}

/*==============================================================*/
/*			The picture his frame names for the part: shown and	*/
/*			started when it changes, run on while it doesn't	*/
/*			unless a hit stops him, hidden for none				*/
/*==============================================================*/
static void shl46_char( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	if( w->cg_adrs->back_char ){
		ew->disp_flag = 1 ;
		if( ew->dir == w->cg_adrs->back_char ){
			if( w->hit_stop2 == 0 ) ef_char_move2( ew ) ;
		}
		else {
			ew->dir = w->cg_adrs->back_char ;
			ef_char_set2( ew, tbl, w->cg_adrs->back_char ) ;
		}
	}
	else {
		ew->disp_flag = 0 ;
		ew->dir = 0 ;
	}
}
