/* Hibiki's effects: her loose parts, two works drawn from pictures her frames name, one behind her
   and one in front, following her each frame (her own copy of shl00_init.c's); and works drawn from
   her pictures at her size and colour, each kind by its own steps, among them one over the screen
   and one at a mark on the opponent. */
#include "player.h"

static PLAYER_WORK *shl42_back_set( PLAYER_WORK *w ) ;
static PLAYER_WORK *shl42_front_set( PLAYER_WORK *w ) ;
static void shl42_back_main( PLAYER_WORK *ew ) ;
static void shl42_front_main( PLAYER_WORK *ew ) ;
static void shl42_back_init( PLAYER_WORK *ew ) ;
static void shl42_front_init( PLAYER_WORK *ew ) ;
static void shl42_back_move( PLAYER_WORK *ew ) ;
static void shl42_front_move( PLAYER_WORK *ew ) ;
static void shl42_main( PLAYER_WORK *ew ) ;
static void shl42_00_main( PLAYER_WORK *ew ) ;
static void shl42_00_init( PLAYER_WORK *ew ) ;
static void shl42_00_move( PLAYER_WORK *ew ) ;
static void shl42_01_main( PLAYER_WORK *ew ) ;
static void shl42_01_init( PLAYER_WORK *ew ) ;
static void shl42_02_main( PLAYER_WORK *ew ) ;
static void shl42_02_init( PLAYER_WORK *ew ) ;
static void shl42_02_move( PLAYER_WORK *ew ) ;
static void shl42_03_main( PLAYER_WORK *ew ) ;
static void shl42_03_init( PLAYER_WORK *ew ) ;
static void shl42_03_move( PLAYER_WORK *ew ) ;
static void shl42_die( PLAYER_WORK *ew ) ;
static void shl42_free( PLAYER_WORK *ew ) ;
static void shl42_back_char( PLAYER_WORK *ew ) ;
static void shl42_front_char( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			Her parts set up when she comes in					*/
/****************************************************************/
void shl42_ef_init( PLAYER_WORK *w )
{
	shl42_back_set( w ) ;
	shl42_front_set( w ) ;
	return ;
}

/* the work of the part behind her */
static PLAYER_WORK *shl42_back_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = work_get( 0, 0, 0 ) ) ){
		ew->work_func = shl42_back_main ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->be_flag = 1 ;
	}
	return ew ;
}

/****************************************************************/
/*			An effect of hers, of kind type, piece no			*/
/****************************************************************/
PLAYER_WORK *shl42_ef_set( PLAYER_WORK *w, Uint8 type, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = work_get( 0, 0, 0 ) ) ){
		ew->work_func = shl42_main ;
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

/* the work of the part in front of her */
static PLAYER_WORK *shl42_front_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = work_get( 0, 0, 0 ) ) ){
		ew->work_func = shl42_front_main ;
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
static void shl42_back_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl42_back_init,
		shl42_back_move,
		shl42_die,
		shl42_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	ew->col = w->col ;
	ew->obj_flag = w->obj_flag ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	if( pl_sa_freeze_ck() == 0 ) tbl[ew->routine_0]( ew ) ;
}

static void shl42_front_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl42_front_init,
		shl42_front_move,
		shl42_die,
		shl42_free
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
static void shl42_back_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	shl42_back_char( ew ) ;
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

/* drawn at half its colours */
static void shl42_front_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	shl42_front_char( ew ) ;
	ew->xyz = w->xyz ;
	ew->prio = w->prio ;
	ew->sub_prio = 1 ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = 0 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->obj_flag |= OBJ_FADE ;
	ew->col.r = 0.5f ;
	ew->col.g = 0.5f ;
	ew->col.b = 0.5f ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/*==============================================================*/
/*			Following her; gone once her work is another		*/
/*			fighter's											*/
/*==============================================================*/
static void shl42_back_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
		return ;
	}
	shl42_back_char( ew ) ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz = w->xyz ;
	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio - 1 ;
}

static void shl42_front_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
		return ;
	}
	shl42_front_char( ew ) ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz = w->xyz ;
	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio + 1 ;
}

/* gone with her work or her damage_flag; its steps wait while the opponent's sa_stop_flag is set */
static void shl42_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl42_00_main,
		shl42_01_main,
		shl42_02_main,
		shl42_03_main
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type || w->damage_flag ){
		work_free( ew ) ;
		return ;
	}
	if( em->sa_stop_flag == 0 ) tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			Kind 0: picture 55 at her place, till its animation	*/
/*			ends												*/
/*==============================================================*/
static void shl42_00_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl42_00_init,
		shl42_00_move,
		shl42_die,
		shl42_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void shl42_00_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, 55 ) ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	ew->col = w->col ;
	ew->obj_flag = w->obj_flag ;
	ew->prio = 2 ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->xyz = w->xyz ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
}

/* kinds 0 and 1 */
static void shl42_00_move( PLAYER_WORK *ew )
{
	ef_char_move2( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			Kind 1: a picture by its piece no at a mark on her,	*/
/*			till its animation ends								*/
/*==============================================================*/
static void shl42_01_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl42_01_init,
		shl42_00_move,
		shl42_die,
		shl42_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void shl42_01_init( PLAYER_WORK *ew )
{
	Sint16 pos_tbl[7][2] = { { 38, 30 }, { 44, 16 }, { 24, 26 }, { 24, 26 }, { 5, 46 }, { 14, 38 }, { 4, 39 } } ;
	Sint16 char_tbl[7] = { 56, 56, 56, 57, 57, 58, 57 } ;
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, char_tbl[ew->sub_type] ) ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	ew->col = w->col ;
	ew->obj_flag = w->obj_flag ;
	ew->prio = 2 ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->xyz = w->xyz ;
	if( !ew->rl_flag ) ew->xyz.x.w.h -= pos_tbl[ew->sub_type][0] ;
	else ew->xyz.x.w.h += pos_tbl[ew->sub_type][0] ;
	ew->xyz.y.w.h += pos_tbl[ew->sub_type][1] ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/*==============================================================*/
/*			Kind 2: picture 61 over the screen, 64 times wide	*/
/*			and 32 high, while her elem_disp is set				*/
/*==============================================================*/
static void shl42_02_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl42_02_init,
		shl42_02_move,
		shl42_die,
		shl42_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void shl42_02_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, 61 ) ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	ew->col = w->col ;
	ew->obj_flag = w->obj_flag ;
	ew->prio = 4 ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = 0 ;
	ew->disp_flag = 1 ;
	ew->scale.x = 64.0f ;
	ew->scale.y = 32.0f ;
	ew->xyz = w->xyz ;
	ew->xyz.x.w.h = scr_work.center_x.w.h - 224 ;
	ew->xyz.y.w.h = scr_work.center_y.w.h + 224 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
}

static void shl42_02_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( w->elem_disp == 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			Kind 3: picture 62 at a mark on the opponent, by	*/
/*			its character, at her size; while its frame's cg_type	*/
/*			is set the opponent's frame is held					*/
/*==============================================================*/
static void shl42_03_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl42_03_init,
		shl42_03_move,
		shl42_die,
		shl42_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void shl42_03_init( PLAYER_WORK *ew )
{
	static Sint16 pos_tbl[PL_MAX][2] = {
		{ 2, 70 }, { 2, 70 }, { 0, 64 }, { 12, 74 }, { -24, 70 }, { -2, 62 }, { -10, 58 }, { 2, 62 },
		{ 15, 65 }, { -5, 85 }, { -8, 62 }, { 4, 58 }, { 12, 62 }, { 2, 70 }, { 6, 58 }, { 2, 70 },
		{ 10, 70 }, { -18, 76 }, { 0, 70 }, { -4, 70 }, { 8, 60 }, { -4, 66 }, { -2, 72 }, { -20, 74 },
		{ -6, 84 }, { -6, 85 }, { 4, 68 }, { 8, 74 }, { 2, 64 }, { -4, 72 }, { 0, 62 }, { -18, 76 },
		{ -28, 69 }, { 2, 68 }, { -6, 70 }, { -6, 76 }, { -12, 72 }, { -4, 72 }, { 9, 61 }, { -18, 77 },
		{ -8, 73 }, { 2, 67 }, { 12, 58 }, { -6, 52 }, { 14, 64 }, { 2, 70 }, { -6, 85 }, { -16, 68 },
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, 62 ) ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	ew->col = w->col ;
	ew->obj_flag = w->obj_flag ;
	ew->prio = 2 ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = em->rl_flag ;
	ew->disp_flag = 1 ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->xyz = em->xyz ;
	if( em->rl_flag == 0 ) ew->xyz.x.w.h += ( Sint16 )( pos_tbl[em->pl_type][0] * w->scale.x ) ;
	else ew->xyz.x.w.h -= ( Sint16 )( pos_tbl[em->pl_type][0] * w->scale.x ) ;
	ew->xyz.y.w.h += ( Sint16 )( pos_tbl[em->pl_type][1] * w->scale.y ) ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

static void shl42_03_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	ef_char_move2( ew ) ;
	if( ew->cg_type ) em->cg_ctr = 32 ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void shl42_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	shl42_free( ew ) ;
}

static void shl42_free( PLAYER_WORK *ew )
{
	work_free( ew ) ;
}

/*==============================================================*/
/*			The picture her frame names for the part: shown and	*/
/*			started when it changes, run on while it doesn't,	*/
/*			hidden for none										*/
/*==============================================================*/
static void shl42_back_char( PLAYER_WORK *ew )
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

static void shl42_front_char( PLAYER_WORK *ew )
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
