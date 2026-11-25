/* Haohmaru's effects: works drawn from his pictures at his size, each kind by its own steps: one 64
   ahead of him while he is in a move's first part (0), and the next it sets off (1); and one at his
   place (2). */
#include "player.h"

static void shl43_set( PLAYER_WORK *w, Uint8 type ) ;
static void shl43_main( PLAYER_WORK *ew ) ;
static void shl43_00_main( PLAYER_WORK *ew ) ;
static void shl43_01_main( PLAYER_WORK *ew ) ;
static void shl43_02_main( PLAYER_WORK *ew ) ;
static void shl43_00_init( PLAYER_WORK *ew ) ;
static void shl43_00_move( PLAYER_WORK *ew ) ;
static void shl43_01_init( PLAYER_WORK *ew ) ;
static void shl43_01_move( PLAYER_WORK *ew ) ;
static void shl43_02_init( PLAYER_WORK *ew ) ;
static void shl43_02_move( PLAYER_WORK *ew ) ;
static void shl43_die( PLAYER_WORK *ew ) ;
static void shl43_free( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his, of kind no						*/
/****************************************************************/
void shl43_ef_set( PLAYER_WORK *w, Uint8 no )
{
	switch( no ){
	case 0 :
		shl43_set( w, 0 ) ;
		break ;
	case 1 :
		shl43_set( w, 1 ) ;
		break ;
	case 2 :
		shl43_set( w, 2 ) ;
		break ;
	}
}

/* its work, run once at once */
static void shl43_set( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = work_get( 0, 0, 0 ) ) ){
		ew->work_func = shl43_main ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->char_side ;
		ew->spr_x1_flag = 0 ;
		ew->type = type ;
		ew->be_flag = 1 ;
	}
	shl43_main( ew ) ;
}

/* gone with his work; in his colours */
static void shl43_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl43_00_main,
		shl43_01_main,
		shl43_02_main
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
		return ;
	}
	ew->col = w->col ;
	tbl[ew->type]( ew ) ;
}

static void shl43_00_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl43_00_init,
		shl43_00_move,
		shl43_die,
		shl43_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void shl43_01_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl43_01_init,
		shl43_01_move,
		shl43_die,
		shl43_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void shl43_02_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl43_02_init,
		shl43_02_move,
		shl43_die,
		shl43_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			Kind 0: picture 51, 64 ahead of him					*/
/*==============================================================*/
static void shl43_00_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, 51 ) ;
	ew->xyz = w->xyz ;
	if( w->rl_flag == 0 ) ew->xyz.x.w.h -= ( Sint16 )( w->scale.x * 64.0f ) ;
	else ew->xyz.x.w.h += ( Sint16 )( w->scale.x * 64.0f ) ;
	ew->col.a = 1.0f ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->prio = 2 ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 32 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/* while he is in his move's first part and it is on the screen and above his floor; its frame's
   cg_type sets off kind 1 */
static void shl43_00_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ef_char_move2( ew ) ;
	if( scr_in_x_ck( ew ) == 0 || ( w->routine_0 != 1 && w->routine_1 != 1 ) || ew->xyz.y.w.h < w->ground_y ){
		ew->routine_0 ++ ;
		return ;
	}
	if( ew->cg_end_flag < 0 ) ew->routine_0 ++ ;
	if( ew->cg_type ){
		ew->cg_type = 0 ;
		shl43_ef_set( w, 1 ) ;
	}
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
}

/*==============================================================*/
/*			Kind 1: picture 52, 64 ahead of him, a tenth over	*/
/*			his size											*/
/*==============================================================*/
static void shl43_01_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, 52 ) ;
	ew->xyz = w->xyz ;
	if( w->rl_flag == 0 ) ew->xyz.x.w.h -= ( Sint16 )( w->scale.x * 64.0f ) ;
	else ew->xyz.x.w.h += ( Sint16 )( w->scale.x * 64.0f ) ;
	ew->col.a = 1.0f ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	ew->prio = 1 ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 32 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

static void shl43_01_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ef_char_move2( ew ) ;
	if( scr_in_x_ck( ew ) == 0 || ( w->routine_0 != 1 && w->routine_1 != 1 ) || ew->xyz.y.w.h < w->ground_y ){
		ew->routine_0 ++ ;
		return ;
	}
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		return ;
	}
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->scale.x *= 1.1f ;
	ew->scale.y *= 1.1f ;
}

/*==============================================================*/
/*			Kind 2: picture 87 at his place, held while he		*/
/*			stops												*/
/*==============================================================*/
static void shl43_02_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, 87 ) ;
	ew->xyz = w->xyz ;
	ew->col.a = 1.0f ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->prio = 2 ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 32 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

static void shl43_02_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( w->hit_stop2 == 0 ) ef_char_move2( ew ) ;
	if( ew->cg_end_flag < 0 ) ew->routine_0 ++ ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void shl43_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
}

static void shl43_free( PLAYER_WORK *ew )
{
	work_free( ew ) ;
}
