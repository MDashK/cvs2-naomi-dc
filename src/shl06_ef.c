/* E. Honda's effects: the picture shown with his stamp, as he comes in and in his taunt. */
#include "player.h"

static void stamp_main( PLAYER_WORK *ew ) ;
static void stamp_0( PLAYER_WORK *ew ) ;
static void stamp_init( PLAYER_WORK *ew ) ;
static void stamp_move( PLAYER_WORK *ew ) ;
static void stamp_run( PLAYER_WORK *ew ) ;
static void stamp_die( PLAYER_WORK *ew ) ;
static void stamp_free( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his, by its type; its work returned	*/
/****************************************************************/
PLAYER_WORK *shl06_ef_set( PLAYER_WORK *w, Uint8 type, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = work_get( 0, 0, 0 ) ) ){
		ew->work_func = stamp_main ;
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
/*			Each frame: drawn as he is, just behind him, and	*/
/*			its type run unless his opponent's sa_stop_flag is	*/
/*			set; gone once his work is another fighter's		*/
/*==============================================================*/
static void stamp_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		stamp_0
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
		return ;
	}
	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio - 1 ;
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	if( em->sa_stop_flag == 0 ) tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			Type 0: the picture of his stamp, by its step		*/
/*==============================================================*/
static void stamp_0( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		stamp_init,
		stamp_move,
		stamp_die,
		stamp_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first step: picture 0 at his place and way,		*/
/*			4 less on z											*/
/*==============================================================*/
static void stamp_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, 0 ) ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->xyz = w->xyz ;
	ew->xyz.z.w.h -= 4 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/*==============================================================*/
/*			Its moves, by its second step						*/
/*==============================================================*/
static void stamp_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		stamp_run
	} ;
	PLAYER_WORK *w = ew->master_w ;

	tbl[ew->routine_1]( ew ) ;
}

/* the picture run; hidden once it has run out */
static void stamp_run( PLAYER_WORK *ew )
{
	ef_char_move2( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void stamp_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	stamp_free( ew ) ;
}

static void stamp_free( PLAYER_WORK *ew )
{
	work_free( ew ) ;
}
