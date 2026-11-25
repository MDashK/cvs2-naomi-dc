/* Maki's effects: her loose parts, two works drawn from pictures her frames name, one behind her
   and one in front, following her each frame (her own copy of shl00_init.c's); and two more, one
   on the floor under her, and one at her place through her move 7. */
#define SHL36_EF_SET_NEW
#include "player.h"

static PLAYER_WORK *shl36_back_set( PLAYER_WORK *w ) ;
static PLAYER_WORK *shl36_front_set( PLAYER_WORK *w ) ;
static void shl36_back_main( PLAYER_WORK *ew ) ;
static void shl36_front_main( PLAYER_WORK *ew ) ;
static void shl36_back_init( PLAYER_WORK *ew ) ;
static void shl36_front_init( PLAYER_WORK *ew ) ;
static void shl36_back_move( PLAYER_WORK *ew ) ;
static void shl36_front_move( PLAYER_WORK *ew ) ;
static void shl36_die( PLAYER_WORK *ew ) ;
static void shl36_free( PLAYER_WORK *ew ) ;
static void shl36_back_char( PLAYER_WORK *ew ) ;
static void shl36_front_char( PLAYER_WORK *ew ) ;
static void shl36_main( PLAYER_WORK *ew ) ;
static void shl36_00_main( PLAYER_WORK *ew ) ;
static void shl36_00_init( PLAYER_WORK *ew ) ;
static void shl36_00_move( PLAYER_WORK *ew ) ;
static void shl36_01_main( PLAYER_WORK *ew ) ;
static void shl36_01_init( PLAYER_WORK *ew ) ;
static void shl36_01_move( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			Her parts set up when she comes in					*/
/****************************************************************/
void shl36_ef_init( PLAYER_WORK *w )
{
	shl36_back_set( w ) ;
	shl36_front_set( w ) ;
	return ;
}

/*==============================================================*/
/*			The work of the part behind her, and of the one in	*/
/*			front												*/
/*==============================================================*/
static PLAYER_WORK *shl36_back_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = work_get( 0, 0, 0 ) ) ){
		ew->work_func = shl36_back_main ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->be_flag = 1 ;
	}
	return ew ;
}

static PLAYER_WORK *shl36_front_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = work_get( 0, 0, 0 ) ) ){
		ew->work_func = shl36_front_main ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->be_flag = 1 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each frame: drawn as she is, and its step run		*/
/*			unless a super stops the screen						*/
/*==============================================================*/
static void shl36_back_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl36_back_init,
		shl36_back_move,
		shl36_die,
		shl36_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	ew->col = w->col ;
	ew->obj_flag = w->obj_flag ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	if( pl_sa_freeze_ck() == 0 ) tbl[ew->routine_0]( ew ) ;
}

static void shl36_front_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl36_front_init,
		shl36_front_move,
		shl36_die,
		shl36_free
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
/*			The first step: her data, picture, place and		*/
/*			colours taken, just behind her or in front			*/
/*==============================================================*/
static void shl36_back_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	shl36_back_char( ew ) ;
	ew->xyz = w->xyz ;
	ew->prio = w->prio ;
	ew->sub_prio = -1 ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = 0 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

static void shl36_front_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	shl36_front_char( ew ) ;
	ew->xyz = w->xyz ;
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

/*==============================================================*/
/*			Following her; gone once her work is another		*/
/*			fighter's											*/
/*==============================================================*/
static void shl36_back_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
		return ;
	}
	shl36_back_char( ew ) ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz = w->xyz ;
	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio - 1 ;
}

static void shl36_front_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
		return ;
	}
	shl36_front_char( ew ) ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz = w->xyz ;
	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio + 1 ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void shl36_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	shl36_free( ew ) ;
}

static void shl36_free( PLAYER_WORK *ew )
{
	work_free( ew ) ;
}

/*==============================================================*/
/*			The picture her frame names for the part: shown and	*/
/*			started when it changes, run on while it doesn't,	*/
/*			hidden for none										*/
/*==============================================================*/
static void shl36_back_char( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	if( w->cg_adrs->back_char ){
		ew->disp_flag = 1 ;
		if( ew->dir == w->cg_adrs->back_char ) ef_char_move2( ew ) ;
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

static void shl36_front_char( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	if( w->cg_adrs->front_char ){
		ew->disp_flag = 1 ;
		if( ew->dir == w->cg_adrs->front_char ) ef_char_move2( ew ) ;
		else {
			ew->dir = w->cg_adrs->front_char ;
			ef_char_set2( ew, tbl, w->cg_adrs->front_char ) ;
		}
	}
	else {
		ew->disp_flag = 0 ;
		ew->dir = 0 ;
	}
}

/****************************************************************/
/*			An effect of hers, of kind type						*/
/****************************************************************/
PLAYER_WORK *shl36_ef_set( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = work_get( 0, 0, 0 ) ) ){
		ew->work_func = shl36_main ;
		ew->type = type ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->be_flag = 1 ;
	}
	return ew ;
}

/* drawn as she is; still while a super stops the screen */
static void shl36_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl36_00_main,
		shl36_01_main
	} ;
	PLAYER_WORK *w = ew->master_w ;

	ew->col = w->col ;
	ew->obj_flag = w->obj_flag ;
	ew->scale = w->scale ;
	if( pl_sa_freeze_ck() == 0 ) tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			Kind 0: picture 28, 88 over the floor at her x,		*/
/*			till its animation ends								*/
/*==============================================================*/
static void shl36_00_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl36_00_init,
		shl36_00_move,
		shl36_die,
		shl36_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void shl36_00_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ew->routine_0 ++ ;
	ew->disp_flag = 1 ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	ef_char_set2( ew, tbl, 28 ) ;
	ew->xyz = w->xyz ;
	ew->xyz.y.w.h = w->ground_y + 88 ;
	ew->prio = w->prio ;
	ew->sub_prio = -1 ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

static void shl36_00_move( PLAYER_WORK *ew )
{
	ef_char_move2( ew ) ;
	if( ew->cg_end_flag < 0 ) ew->routine_0 ++ ;
}

/*==============================================================*/
/*			Kind 1: picture 29 at her place through her move 7,	*/
/*			then picture 30 once her back_char leaves 21		*/
/*			to 26, till its animation ends						*/
/*==============================================================*/
static void shl36_01_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl36_01_init,
		shl36_01_move,
		shl36_die,
		shl36_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void shl36_01_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	ew->disp_flag = 1 ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	ef_char_set2( ew, tbl, 29 ) ;
	ew->xyz = w->xyz ;
	ew->prio = w->prio ;
	ew->sub_prio = -1 ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

static void shl36_01_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 7 ){
		ew->xyz = w->xyz ;
		if( ew->routine_1 == 0 ){
			if( w->cg_adrs->back_char >= 21 && w->cg_adrs->back_char <= 26 ) ef_char_move2( ew ) ;
			else {
				ew->routine_1 ++ ;
				ef_char_set2( ew, tbl, 30 ) ;
			}
		}
		else {
			ef_char_move2( ew ) ;
			if( ew->cg_end_flag < 0 ){
				ew->routine_0 ++ ;
				ew->routine_1 = 0 ;
			}
		}
	}
	else {
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
}
