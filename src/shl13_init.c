/* Akuma's effects: a loose part, a work drawn from pictures his frames name just behind
   him, following him each frame. */
#include "player.h"

static void shl13_main( PLAYER_WORK *ew ) ;
static void shl13_init( PLAYER_WORK *ew ) ;
static void shl13_move( PLAYER_WORK *ew ) ;
static void shl13_die( PLAYER_WORK *ew ) ;
static void shl13_free( PLAYER_WORK *ew ) ;
static void shl13_char( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			His part set up when he comes in, its work returned	*/
/****************************************************************/
PLAYER_WORK *shl13_ef_init( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = work_get( 0, 0, 0 ) ) ){
		ew->work_func = shl13_main ;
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
/*			its step run unless a super stops the screen		*/
/*==============================================================*/
static void shl13_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl13_init,
		shl13_move,
		shl13_die,
		shl13_free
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
/*			The first step: his data, picture, place and		*/
/*			colours taken, its way 0							*/
/*==============================================================*/
static void shl13_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	shl13_char( ew ) ;
	ew->xyz = w->xyz ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = 0 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/*==============================================================*/
/*			Following him, 5 (by its size) less in x while		*/
/*			his rl_flag is set; gone once his work is			*/
/*			another fighter's									*/
/*==============================================================*/
static void shl13_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
		return ;
	}
	shl13_char( ew ) ;
	ew->xyz = w->xyz ;
	if( w->rl_flag ) ew->xyz.x.w.h -= ( int )( ew->scale.x * 5.0f ) ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void shl13_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	shl13_free( ew ) ;
}

static void shl13_free( PLAYER_WORK *ew )
{
	work_free( ew ) ;
}

/*==============================================================*/
/*			The picture his frame names for the part, set		*/
/*			again each frame; hidden for none					*/
/*==============================================================*/
static void shl13_char( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	if( w->cg_adrs->back_char ){
		ew->disp_flag = 1 ;
		ef_char_set2( ew, tbl, w->cg_adrs->back_char ) ;
	}
	else {
		ew->disp_flag = 0 ;
		ew->dir = 0 ;
	}
}
