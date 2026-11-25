/* Dhalsim's effects: the picture shown as he comes in, which drifts down and fades out once it
   has run. */
#include "player.h"

static void intro_main( PLAYER_WORK *ew ) ;
static void intro_0( PLAYER_WORK *ew ) ;
static void intro_init( PLAYER_WORK *ew ) ;
static void intro_move( PLAYER_WORK *ew ) ;
static void intro_run( PLAYER_WORK *ew ) ;
static void intro_fade( PLAYER_WORK *ew ) ;
static void intro_die( PLAYER_WORK *ew ) ;
static void intro_free( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his, by its type; its work returned	*/
/****************************************************************/
PLAYER_WORK *shl05_ef_set( PLAYER_WORK *w, Uint8 type, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = work_get( 0, 0, 0 ) ) ){
		ew->work_func = intro_main ;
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
/*			Each frame: at his priority, just behind him and at	*/
/*			his size, and its type run unless his opponent's	*/
/*			sa_stop_flag is set; gone once his work is another	*/
/*			fighter's											*/
/*==============================================================*/
static void intro_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		intro_0
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
		return ;
	}
	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio - 1 ;
	ew->scale = w->scale ;
	if( em->sa_stop_flag == 0 ) tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			Type 0: the picture of his entrance, by its step	*/
/*==============================================================*/
static void intro_0( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		intro_init,
		intro_move,
		intro_die,
		intro_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first step: picture 0 at his place and way, run	*/
/*			at once												*/
/*==============================================================*/
static void intro_init( PLAYER_WORK *ew )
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
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	intro_move( ew ) ;
}

/*==============================================================*/
/*			Its moves, by its second step						*/
/*==============================================================*/
static void intro_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		intro_run,
		intro_fade
	} ;
	PLAYER_WORK *w = ew->master_w ;

	tbl[ew->routine_1]( ew ) ;
}

/* the picture run; once it has run out, set to sink for 30 frames, solid */
static void intro_run( PLAYER_WORK *ew )
{
	ef_char_move2( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_1 ++ ;
		ew->timer0 = 30 ;
		ew->rate_x = 0 ;
		ew->rate_gx = 0 ;
		ew->rate_y = -0x2000 ;
		ew->rate_gy = 0 ;
		ew->col.a = 1.0f ;
		if( ew->rl_flag ){
			ew->rate_x = -ew->rate_x ;
			ew->rate_gx = -ew->rate_gx ;
		}
	}
}

/* sinking and fading out; hidden at the end */
static void intro_fade( PLAYER_WORK *ew )
{
	pl_move( ew ) ;
	ew->obj_flag = OBJ_TRNSL ;
	ew->col.a -= 1.0f / 30.0f ;
	if( ew->timer0 -- == 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void intro_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	intro_free( ew ) ;
}

static void intro_free( PLAYER_WORK *ew )
{
	work_free( ew ) ;
}
