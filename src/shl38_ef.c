/* Athena's effects: works drawn from her pictures at her size and colour, each kind by its own
   steps, from the flashes of her moves to the trail of her teleport and the pieces of her throw. */
#include "player.h"

static void shl38_main( PLAYER_WORK *ew ) ;
static void shl38_00_main( PLAYER_WORK *ew ) ;
static void shl38_00_init( PLAYER_WORK *ew ) ;
static void shl38_00_move( PLAYER_WORK *ew ) ;
static void shl38_00_move0( PLAYER_WORK *ew ) ;
static void shl38_00_move1( PLAYER_WORK *ew ) ;
static void shl38_00_move2( PLAYER_WORK *ew ) ;
static void shl38_01_main( PLAYER_WORK *ew ) ;
static void shl38_01_init( PLAYER_WORK *ew ) ;
static void shl38_01_move( PLAYER_WORK *ew ) ;
static void shl38_pos_set( PLAYER_WORK *ew ) ;
static void shl38_02_main( PLAYER_WORK *ew ) ;
static void shl38_02_init( PLAYER_WORK *ew ) ;
static void shl38_02_move( PLAYER_WORK *ew ) ;
static void shl38_02_move0( PLAYER_WORK *ew ) ;
static void shl38_02_move1( PLAYER_WORK *ew ) ;
static void shl38_03_main( PLAYER_WORK *ew ) ;
static void shl38_03_init( PLAYER_WORK *ew ) ;
static void shl38_03_move( PLAYER_WORK *ew ) ;
static void shl38_04_main( PLAYER_WORK *ew ) ;
static void shl38_04_init( PLAYER_WORK *ew ) ;
static void shl38_04_move( PLAYER_WORK *ew ) ;
static void shl38_05_main( PLAYER_WORK *ew ) ;
static void shl38_05_init( PLAYER_WORK *ew ) ;
static void shl38_05_move( PLAYER_WORK *ew ) ;
static void shl38_06_main( PLAYER_WORK *ew ) ;
static void shl38_06_init( PLAYER_WORK *ew ) ;
static void shl38_06_move( PLAYER_WORK *ew ) ;
static void shl38_07_main( PLAYER_WORK *ew ) ;
static void shl38_07_init( PLAYER_WORK *ew ) ;
static void shl38_07_move( PLAYER_WORK *ew ) ;
static void shl38_08_main( PLAYER_WORK *ew ) ;
static void shl38_init( PLAYER_WORK *ew ) ;
static void shl38_08_move( PLAYER_WORK *ew ) ;
static void shl38_09_main( PLAYER_WORK *ew ) ;
static void shl38_09_move( PLAYER_WORK *ew ) ;
static void shl38_10_main( PLAYER_WORK *ew ) ;
static void shl38_10_init( PLAYER_WORK *ew ) ;
static void shl38_10_move( PLAYER_WORK *ew ) ;
static void shl38_11_main( PLAYER_WORK *ew ) ;
static void shl38_11_init( PLAYER_WORK *ew ) ;
static void shl38_11_move( PLAYER_WORK *ew ) ;
static void shl38_12_main( PLAYER_WORK *ew ) ;
static void shl38_12_init( PLAYER_WORK *ew ) ;
static void shl38_12_move( PLAYER_WORK *ew ) ;
static void shl38_13_main( PLAYER_WORK *ew ) ;
static void shl38_13_init( PLAYER_WORK *ew ) ;
static void shl38_13_move( PLAYER_WORK *ew ) ;
static void shl38_die( PLAYER_WORK *ew ) ;
static void shl38_free( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of hers, of kind type, her picture no		*/
/****************************************************************/
PLAYER_WORK *shl38_ef_set( PLAYER_WORK *w, Uint8 type, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = work_get( 0, 0, 0 ) ) ){
		ew->work_func = shl38_main ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->type = type ;
		ew->sub_type = no ;
		ew->be_flag = 1 ;
		ew->xyz = w->xyz ;
	}
	return ew ;
}

/* gone with her work or her damage_flag; its steps wait while the opponent's sa_stop_flag is set */
static void shl38_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl38_00_main,
		shl38_01_main,
		shl38_02_main,
		shl38_03_main,
		shl38_04_main,
		shl38_05_main,
		shl38_06_main,
		shl38_07_main,
		shl38_08_main,
		shl38_09_main,
		shl38_10_main,
		shl38_11_main,
		shl38_12_main,
		shl38_13_main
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
/*			Kind 0: picture 22 where it was set, then 23, 18	*/
/*			frames each											*/
/*==============================================================*/
static void shl38_00_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl38_00_init,
		shl38_00_move,
		shl38_die,
		shl38_free
	} ;
#ifdef CVS2_REV2
	PLAYER_WORK *w = ew->master_w ;
#endif

#ifdef CVS2_REV2
	/* gone once her special move is no longer 2 */
	if( w->pl_sp_kind != 2 ){
		work_free( ew ) ;
		return ;
	}
#endif
	tbl[ew->routine_0]( ew ) ;
}

static void shl38_00_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, 22 ) ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	ew->col = w->col ;
	ew->obj_flag = w->obj_flag ;
	ew->prio = 2 ;
	ew->sub_prio = -3 ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->xyz = w->xyz ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

static void shl38_00_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl38_00_move0,
		shl38_00_move1,
		shl38_00_move2
	} ;

	tbl[ew->routine_1]( ew ) ;
}

static void shl38_00_move0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_1 ++ ;
	ew->timer0 = 18 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, 22 ) ;
}

static void shl38_00_move1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ef_char_move2( ew ) ;
	if( -- ew->timer0 == 0 ){
		ew->routine_1 ++ ;
		ew->timer0 = 18 ;
		hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
		tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
		ef_char_set2( ew, tbl, 23 ) ;
	}
}

static void shl38_00_move2( PLAYER_WORK *ew )
{
	ef_char_move2( ew ) ;
	if( -- ew->timer0 == 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			Kind 1: picture 25 at half her size, at the place	*/
/*			her frame's cg_prm names, for 18 frames				*/
/*==============================================================*/
static void shl38_01_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl38_01_init,
		shl38_01_move,
		shl38_die,
		shl38_free
	} ;
#ifdef CVS2_REV2
	PLAYER_WORK *w = ew->master_w ;
#endif

#ifdef CVS2_REV2
	/* gone once her special move is no longer 2 */
	if( w->pl_sp_kind != 2 ){
		work_free( ew ) ;
		return ;
	}
#endif
	tbl[ew->routine_0]( ew ) ;
}

static void shl38_01_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, 25 ) ;
	ew->scale.x = w->scale.x * 0.5f ;
	ew->scale.y = w->scale.y * 0.5f ;
	ew->scale.z = w->scale.z * 0.5f ;
	ew->col = w->col ;
	ew->obj_flag = w->obj_flag ;
	ew->prio = 2 ;
	ew->sub_prio = -2 ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->xyz = w->xyz ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	ew->timer0 = 18 ;
	shl38_pos_set( ew ) ;
}

static void shl38_01_move( PLAYER_WORK *ew )
{
	ef_char_move2( ew ) ;
	if( -- ew->timer0 == 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else shl38_pos_set( ew ) ;
}

/* at her place and the offset her frame's cg_prm picks */
static void shl38_pos_set( PLAYER_WORK *ew )
{
	static Sint16 pos_tbl[8][2] = {
		{ 0, 0 }, { -18, 54 }, { -20, 78 }, { 20, 82 }, { 18, 86 }, { -2, 90 }, { -76, 54 }, { -54, 54 },
	} ;
	PLAYER_WORK *w = ew->master_w ;

	ew->xyz = w->xyz ;
	if( ew->rl_flag ) ew->xyz.x.w.h -= pos_tbl[w->cg_prm][0] ;
	else ew->xyz.x.w.h += pos_tbl[w->cg_prm][0] ;
	ew->xyz.y.w.h += pos_tbl[w->cg_prm][1] ;
}

/*==============================================================*/
/*			Kind 2: picture 21 where it was set, till its		*/
/*			animation ends										*/
/*==============================================================*/
static void shl38_02_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl38_02_init,
		shl38_02_move,
		shl38_die,
		shl38_free
	} ;
#ifdef CVS2_REV2
	PLAYER_WORK *w = ew->master_w ;
#endif

#ifdef CVS2_REV2
	/* gone once her special move is no longer 2 */
	if( w->pl_sp_kind != 2 ){
		work_free( ew ) ;
		return ;
	}
#endif
	tbl[ew->routine_0]( ew ) ;
}

static void shl38_02_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, 21 ) ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	ew->col = w->col ;
	ew->obj_flag = w->obj_flag ;
	ew->prio = w->prio ;
	ew->sub_prio = -1 ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->xyz = w->xyz ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

static void shl38_02_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl38_02_move0,
		shl38_02_move1
	} ;

	tbl[ew->routine_1]( ew ) ;
}

static void shl38_02_move0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_1 ++ ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, 21 ) ;
}

static void shl38_02_move1( PLAYER_WORK *ew )
{
	ef_char_move2( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			Kind 3: picture 24 in front of her, raised 64 when	*/
/*			its frame's cg_type is set							*/
/*==============================================================*/
static void shl38_03_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl38_03_init,
		shl38_03_move,
		shl38_die,
		shl38_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void shl38_03_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, 24 ) ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	ew->col = w->col ;
	ew->obj_flag = w->obj_flag ;
	ew->prio = w->prio ;
	ew->sub_prio = 1 ;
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

static void shl38_03_move( PLAYER_WORK *ew )
{
	ef_char_move2( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	if( ew->cg_type ){
		ew->cg_type = 0 ;
		ew->trnsl_dst = 1 ;
		ew->xyz.y.w.h += ( Sint16 )( ew->scale.y * 64.0f ) ;
	}
}

/*==============================================================*/
/*			Kind 4: picture 26 half seen, 64 over her, till her	*/
/*			timer0 runs out or her special move is 7			*/
/*==============================================================*/
static void shl38_04_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl38_04_init,
		shl38_04_move,
		shl38_die,
		shl38_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void shl38_04_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, 26 ) ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	ew->col.a = 0.5f ;
	ew->obj_flag = w->obj_flag ;
	ew->prio = 2 ;
	ew->sub_prio = -1 ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->xyz = w->xyz ;
	ew->xyz.y.w.h += ( Sint16 )( ew->scale.y * 64.0f ) ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

static void shl38_04_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ef_char_move2( ew ) ;
	ew->xyz = w->xyz ;
	ew->xyz.y.w.h += ( Sint16 )( ew->scale.y * 64.0f ) ;
	if( w->timer0 == 0 || w->pl_sp_kind == 7 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			Kind 5: picture 31, 40 over where it was set,		*/
/*			shrinking for 10 frames								*/
/*==============================================================*/
static void shl38_05_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl38_05_init,
		shl38_05_move,
		shl38_die,
		shl38_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void shl38_05_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, 31 ) ;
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
	ew->xyz.y.w.h += ( Sint16 )( ew->scale.y * 40.0f ) ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->timer0 = 10 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

static void shl38_05_move( PLAYER_WORK *ew )
{
	ef_char_move2( ew ) ;
	ew->scale.x -= 0.1f ;
	ew->scale.y -= 0.1f ;
	if( -- ew->timer0 == 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			Kind 6: picture 30 + no at her, ahead 9 and up 38,	*/
/*			faint for no 1, through her special moves 3 and 8	*/
/*			in the air											*/
/*==============================================================*/
static void shl38_06_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl38_06_init,
		shl38_06_move,
		shl38_die,
		shl38_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void shl38_06_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, ew->sub_type + 30 ) ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	ew->col = w->col ;
	ew->obj_flag = w->obj_flag | OBJ_TRNSL ;
	ew->prio = w->prio ;
	ew->sub_prio = -1 ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->xyz = w->xyz ;
	if( ew->rl_flag ) ew->xyz.x.w.h -= ( Sint16 )( ew->scale.x * 9.0f ) ;
	else ew->xyz.x.w.h += ( Sint16 )( ew->scale.x * 9.0f ) ;
	ew->xyz.y.w.h += ( Sint16 )( ew->scale.y * 40.0f ) ;
	ew->disp_flag = w->cg_prm ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
	ew->col.a = ew->sub_type ? 0.35f : 1.0f ;
}

static void shl38_06_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ef_char_move2( ew ) ;
	ew->xyz = w->xyz ;
	ew->trnsl_dst = 1 ;
	ew->prio = w->prio ;
	ew->sub_prio = -1 ;
	if( ew->rl_flag ) ew->xyz.x.w.h -= ( Sint16 )( ew->scale.x * 9.0f ) ;
	else ew->xyz.x.w.h += ( Sint16 )( ew->scale.x * 9.0f ) ;
	ew->xyz.y.w.h += ( Sint16 )( ew->scale.y * 38.0f ) ;
	ew->disp_flag = w->cg_prm ;
	if( w->jump_flag == 0 || ( w->pl_sp_kind != 3 && w->pl_sp_kind != 8 ) ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			Kind 7: picture 32 behind her and 116 up, till its	*/
/*			animation ends										*/
/*==============================================================*/
static void shl38_07_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl38_07_init,
		shl38_07_move,
		shl38_die,
		shl38_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void shl38_07_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, 32 ) ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	ew->col = w->col ;
	ew->obj_flag = w->obj_flag ;
	ew->prio = w->prio ;
	ew->sub_prio = -1 ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->xyz = w->xyz ;
	if( ew->rl_flag == 0 ) ew->xyz.x.w.h -= ( Sint16 )( ew->scale.x * 24.0f ) ;
	else ew->xyz.x.w.h += ( Sint16 )( ew->scale.x * 24.0f ) ;
	ew->xyz.y.w.h += ( Sint16 )( ew->scale.y * 116.0f ) ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

static void shl38_07_move( PLAYER_WORK *ew )
{
	ef_char_move2( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			Kind 8: her picture no following her, and kind 9:	*/
/*			left where it was set, till its animation ends		*/
/*==============================================================*/
static void shl38_08_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl38_init,
		shl38_08_move,
		shl38_die,
		shl38_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/* kinds 8 and 9: her picture no at her place */
static void shl38_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, ew->sub_type ) ;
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
	ew->trnsl_dst = 1 ;
}

static void shl38_08_move( PLAYER_WORK *ew )
{
	ew->xyz = ew->master_w->xyz ;
	ef_char_move2( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

static void shl38_09_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl38_init,
		shl38_09_move,
		shl38_die,
		shl38_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void shl38_09_move( PLAYER_WORK *ew )
{
	ef_char_move2( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			Kind 10: her picture no ahead 50 and up 110,		*/
/*			drifting forward and down as it fades over 10		*/
/*			frames												*/
/*==============================================================*/
static void shl38_10_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl38_10_init,
		shl38_10_move,
		shl38_die,
		shl38_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void shl38_10_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, ew->sub_type ) ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	ew->col = w->col ;
	ew->obj_flag = w->obj_flag | OBJ_TRNSL ;
	ew->prio = 2 ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->rate_x = 0x20000 ;
	ew->rate_y = -0x10000 ;
	ew->xyz = w->xyz ;
	if( ew->rl_flag ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h -= ( Sint16 )( ew->scale.x * 50.0f ) ;
	}
	else ew->xyz.x.w.h += ( Sint16 )( ew->scale.x * 50.0f ) ;
	ew->xyz.y.w.h += ( Sint16 )( ew->scale.y * 110.0f ) ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->timer0 = 10 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
}

static void shl38_10_move( PLAYER_WORK *ew )
{
	ew->xyz.x.l += ew->rate_x ;
	ew->xyz.y.l += ew->rate_y ;
	ew->col.a -= 0.1f ;
	if( -- ew->timer0 == 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			Kind 11: picture 62 on her Psycho Ball till it is	*/
/*			gone												*/
/*==============================================================*/
static void shl38_11_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl38_11_init,
		shl38_11_move,
		shl38_die,
		shl38_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void shl38_11_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *sw = w->shot_w ;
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
	ew->obj_flag = w->obj_flag | OBJ_TRNSL ;
	ew->prio = 2 ;
	ew->sub_prio = -1 ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->xyz = sw->xyz ;
	ew->ef_w = sw ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

static void shl38_11_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *sw = ew->ef_w ;

	ew->xyz = sw->xyz ;
	ew->rl_flag = sw->rl_flag ;
	ef_char_move2( ew ) ;
	if( sw->routine_0 >= 2 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			Kind 12: picture 58 at the place her frame's cg_prm	*/
/*			names, till its animation ends						*/
/*==============================================================*/
static void shl38_12_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl38_12_init,
		shl38_12_move,
		shl38_die,
		shl38_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void shl38_12_init( PLAYER_WORK *ew )
{
	static Sint16 pos_tbl[6][2] = {
		{ -66, 66 }, { -50, 61 }, { -37, 73 }, { -15, 81 }, { 29, 85 }, { 67, 48 },
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, 58 ) ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	ew->col = w->col ;
	ew->obj_flag = w->obj_flag | OBJ_TRNSL ;
	ew->prio = 2 ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->xyz = w->xyz ;
	if( !w->rl_flag ) ew->xyz.x.w.h += pos_tbl[w->cg_prm - 1][0] ;
	else ew->xyz.x.w.h -= pos_tbl[w->cg_prm - 1][0] ;
	ew->xyz.y.w.h += pos_tbl[w->cg_prm - 1][1] ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

static void shl38_12_move( PLAYER_WORK *ew )
{
	ef_char_move2( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			Kind 13: her picture no following her till it ends	*/
/*			or her frame's cg_prm clears, then her sound 53		*/
/*==============================================================*/
static void shl38_13_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl38_13_init,
		shl38_13_move,
		shl38_die,
		shl38_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void shl38_13_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, ew->sub_type ) ;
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
	ew->trnsl_dst = 1 ;
}

static void shl38_13_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->xyz = w->xyz ;
	ef_char_move2( ew ) ;
	if( ew->cg_end_flag < 0 || w->cg_prm == 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		pl_sound53_set( w ) ;
	}
}

static void shl38_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	shl38_free( ew ) ;
}

static void shl38_free( PLAYER_WORK *ew )
{
	work_free( ew ) ;
}
