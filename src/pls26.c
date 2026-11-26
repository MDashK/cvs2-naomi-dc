/* Athena's effects: works drawn from her pictures at her size and colour, each kind by its own
   steps, from the flashes of her moves to the trail of her teleport and the pieces of her throw. */
#include "player.h"

static void pls26_move( PLAYER_WORK *ew ) ;
static void type00_move( PLAYER_WORK *ew ) ;
static void type00_int( PLAYER_WORK *ew ) ;
static void shl38_00_move( PLAYER_WORK *ew ) ;
static void ty00_m00( PLAYER_WORK *ew ) ;
static void ty00_m01( PLAYER_WORK *ew ) ;
static void ty00_m02( PLAYER_WORK *ew ) ;
static void type01_move( PLAYER_WORK *ew ) ;
static void type01_int( PLAYER_WORK *ew ) ;
static void type01_mov( PLAYER_WORK *ew ) ;
static void ty01_ofst_sub( PLAYER_WORK *ew ) ;
static void type02_move( PLAYER_WORK *ew ) ;
static void type02_int( PLAYER_WORK *ew ) ;
static void shl38_02_move( PLAYER_WORK *ew ) ;
static void ty02_m00( PLAYER_WORK *ew ) ;
static void ty02_m01( PLAYER_WORK *ew ) ;
static void shl38_03_main( PLAYER_WORK *ew ) ;
static void type03_int( PLAYER_WORK *ew ) ;
static void type03_mov( PLAYER_WORK *ew ) ;
static void type04_move( PLAYER_WORK *ew ) ;
static void type04_int( PLAYER_WORK *ew ) ;
static void type04_mov( PLAYER_WORK *ew ) ;
static void type05_move( PLAYER_WORK *ew ) ;
static void type05_int( PLAYER_WORK *ew ) ;
static void type05_mov( PLAYER_WORK *ew ) ;
static void type06_move( PLAYER_WORK *ew ) ;
static void type06_int( PLAYER_WORK *ew ) ;
static void type06_mov( PLAYER_WORK *ew ) ;
static void type07_move( PLAYER_WORK *ew ) ;
static void type07_int( PLAYER_WORK *ew ) ;
static void type07_mov( PLAYER_WORK *ew ) ;
static void shl38_08_main( PLAYER_WORK *ew ) ;
static void type08_int( PLAYER_WORK *ew ) ;
static void type08_mov( PLAYER_WORK *ew ) ;
static void type09_move( PLAYER_WORK *ew ) ;
static void type09_mov( PLAYER_WORK *ew ) ;
static void shl38_10_main( PLAYER_WORK *ew ) ;
static void type0A_int( PLAYER_WORK *ew ) ;
static void type0A_mov( PLAYER_WORK *ew ) ;
static void shl38_11_main( PLAYER_WORK *ew ) ;
static void type0B_int( PLAYER_WORK *ew ) ;
static void type0B_mov( PLAYER_WORK *ew ) ;
static void type0C_move( PLAYER_WORK *ew ) ;
static void type0C_int( PLAYER_WORK *ew ) ;
static void type0C_mov( PLAYER_WORK *ew ) ;
static void shl38_13_main( PLAYER_WORK *ew ) ;
static void type0D_int( PLAYER_WORK *ew ) ;
static void type0D_mov( PLAYER_WORK *ew ) ;
static void shl38_die( PLAYER_WORK *ew ) ;
static void shl38_free( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of hers, of kind type, her picture no		*/
/****************************************************************/
PLAYER_WORK *pls26_set( PLAYER_WORK *w, Uint8 type, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 0, 0 ) ) ){
		ew->work_func = pls26_move ;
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
static void pls26_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type00_move,
		type01_move,
		type02_move,
		shl38_03_main,
		type04_move,
		type05_move,
		type06_move,
		type07_move,
		shl38_08_main,
		type09_move,
		shl38_10_main,
		shl38_11_main,
		type0C_move,
		shl38_13_main
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type || w->damage_flag ){
		Push_work( ew ) ;
		return ;
	}
	if( em->sa_stop_flag == 0 ) tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			Kind 0: picture 22 where it was set, then 23, 18	*/
/*			frames each											*/
/*==============================================================*/
static void type00_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type00_int,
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
		Push_work( ew ) ;
		return ;
	}
#endif
	tbl[ew->routine_0]( ew ) ;
}

static void type00_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, 22 ) ;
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
		ty00_m00,
		ty00_m01,
		ty00_m02
	} ;

	tbl[ew->routine_1]( ew ) ;
}

static void ty00_m00( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_1 ++ ;
	ew->timer0 = 18 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, 22 ) ;
}

static void ty00_m01( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ef_char_move( ew ) ;
	if( -- ew->timer0 == 0 ){
		ew->routine_1 ++ ;
		ew->timer0 = 18 ;
		hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
		tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
		ef_char_set( ew, tbl, 23 ) ;
	}
}

static void ty00_m02( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	if( -- ew->timer0 == 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			Kind 1: picture 25 at half her size, at the place	*/
/*			her frame's cg_prm names, for 18 frames				*/
/*==============================================================*/
static void type01_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type01_int,
		type01_mov,
		shl38_die,
		shl38_free
	} ;
#ifdef CVS2_REV2
	PLAYER_WORK *w = ew->master_w ;
#endif

#ifdef CVS2_REV2
	/* gone once her special move is no longer 2 */
	if( w->pl_sp_kind != 2 ){
		Push_work( ew ) ;
		return ;
	}
#endif
	tbl[ew->routine_0]( ew ) ;
}

static void type01_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, 25 ) ;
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
	ty01_ofst_sub( ew ) ;
}

static void type01_mov( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	if( -- ew->timer0 == 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else ty01_ofst_sub( ew ) ;
}

/* at her place and the offset her frame's cg_prm picks */
static void ty01_ofst_sub( PLAYER_WORK *ew )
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
static void type02_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type02_int,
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
		Push_work( ew ) ;
		return ;
	}
#endif
	tbl[ew->routine_0]( ew ) ;
}

static void type02_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, 21 ) ;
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
		ty02_m00,
		ty02_m01
	} ;

	tbl[ew->routine_1]( ew ) ;
}

static void ty02_m00( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_1 ++ ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, 21 ) ;
}

static void ty02_m01( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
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
		type03_int,
		type03_mov,
		shl38_die,
		shl38_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void type03_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, 24 ) ;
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

static void type03_mov( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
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
static void type04_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type04_int,
		type04_mov,
		shl38_die,
		shl38_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void type04_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, 26 ) ;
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

static void type04_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ef_char_move( ew ) ;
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
static void type05_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type05_int,
		type05_mov,
		shl38_die,
		shl38_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void type05_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, 31 ) ;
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

static void type05_mov( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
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
static void type06_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type06_int,
		type06_mov,
		shl38_die,
		shl38_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void type06_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, ew->sub_type + 30 ) ;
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

static void type06_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ef_char_move( ew ) ;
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
static void type07_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type07_int,
		type07_mov,
		shl38_die,
		shl38_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void type07_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, 32 ) ;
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

static void type07_mov( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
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
		type08_int,
		type08_mov,
		shl38_die,
		shl38_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/* kinds 8 and 9: her picture no at her place */
static void type08_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, ew->sub_type ) ;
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

static void type08_mov( PLAYER_WORK *ew )
{
	ew->xyz = ew->master_w->xyz ;
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

static void type09_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type08_int,
		type09_mov,
		shl38_die,
		shl38_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void type09_mov( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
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
		type0A_int,
		type0A_mov,
		shl38_die,
		shl38_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void type0A_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, ew->sub_type ) ;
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

static void type0A_mov( PLAYER_WORK *ew )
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
		type0B_int,
		type0B_mov,
		shl38_die,
		shl38_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void type0B_int( PLAYER_WORK *ew )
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
	ef_char_set( ew, tbl, 62 ) ;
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

static void type0B_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *sw = ew->ef_w ;

	ew->xyz = sw->xyz ;
	ew->rl_flag = sw->rl_flag ;
	ef_char_move( ew ) ;
	if( sw->routine_0 >= 2 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			Kind 12: picture 58 at the place her frame's cg_prm	*/
/*			names, till its animation ends						*/
/*==============================================================*/
static void type0C_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type0C_int,
		type0C_mov,
		shl38_die,
		shl38_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void type0C_int( PLAYER_WORK *ew )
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
	ef_char_set( ew, tbl, 58 ) ;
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

static void type0C_mov( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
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
		type0D_int,
		type0D_mov,
		shl38_die,
		shl38_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void type0D_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, ew->sub_type ) ;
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

static void type0D_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->xyz = w->xyz ;
	ef_char_move( ew ) ;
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
	Push_work( ew ) ;
}
