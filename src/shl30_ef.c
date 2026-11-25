/* Nakoruru's effects: works drawn from her pictures, each kind run by its own routines: two over
   her in super combo 2's prayer, two that follow her frames in her moves, one thrown off the
   screen in her entrance, and the one in her third win pose that Mamahaha flies to. */
#include "player.h"
#include "pl30_def.h"

static void shl30_main( PLAYER_WORK *ew ) ;
static void shl30_00_main( PLAYER_WORK *ew ) ;
static void shl30_00_init( PLAYER_WORK *ew ) ;
static void shl30_00_move( PLAYER_WORK *ew ) ;
static void shl30_00_move0( PLAYER_WORK *ew ) ;
static void shl30_00_move1( PLAYER_WORK *ew ) ;
static void shl30_00_move2( PLAYER_WORK *ew ) ;
static void shl30_01_main( PLAYER_WORK *ew ) ;
static void shl30_01_init( PLAYER_WORK *ew ) ;
static void shl30_01_move( PLAYER_WORK *ew ) ;
static void shl30_01_move0( PLAYER_WORK *ew ) ;
static void shl30_01_move1( PLAYER_WORK *ew ) ;
static void shl30_02_main( PLAYER_WORK *ew ) ;
static void shl30_02_init( PLAYER_WORK *ew ) ;
static void shl30_02_move( PLAYER_WORK *ew ) ;
static void shl30_03_main( PLAYER_WORK *ew ) ;
static void shl30_03_init( PLAYER_WORK *ew ) ;
static void shl30_03_move( PLAYER_WORK *ew ) ;
static void shl30_04_main( PLAYER_WORK *ew ) ;
static void shl30_04_init( PLAYER_WORK *ew ) ;
static void shl30_04_move( PLAYER_WORK *ew ) ;
static void shl30_05_main( PLAYER_WORK *ew ) ;
static void shl30_05_init( PLAYER_WORK *ew ) ;
static void shl30_05_move( PLAYER_WORK *ew ) ;
static void shl30_05_move0( PLAYER_WORK *ew ) ;
static void shl30_05_move1( PLAYER_WORK *ew ) ;
static void shl30_die( PLAYER_WORK *ew ) ;
static void shl30_free( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of hers, by its number, and its work		*/
/****************************************************************/
PLAYER_WORK *shl30_ef_set( PLAYER_WORK *w, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = work_get( 0, 0, 0 ) ) ){
		ew->work_func = shl30_main ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->type = no ;
		ew->be_flag = 1 ;
		ew->prio = w->prio ;
		ew->sub_prio = -1 ;
	}
	return ew ;
}

/* each effect run by its kind, freed once its fighter's work holds another fighter */
static void shl30_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl30_00_main,
		shl30_01_main,
		shl30_02_main,
		shl30_03_main,
		shl30_04_main,
		shl30_05_main
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
		return ;
	}
	tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			Kind 0: over her head while her prayer lasts		*/
/*==============================================================*/
static void shl30_00_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl30_00_init,
		shl30_00_move,
		shl30_die,
		shl30_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
		return ;
	}
	ew->prio = w->prio ;
	ew->sub_prio = -1 ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

/* her data and colours, its picture 0 at her place, unseen at first */
static void shl30_00_init( PLAYER_WORK *ew )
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
	ew->obj_flag = w->obj_flag ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	ew->xyz = w->xyz ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	ew->col.a = 0.0f ;
	ew->timer0 = 16 ;
	shl30_00_move( ew ) ;
}

/* over her while she prays; its steps are picked by routine_0, so only the second runs */
static void shl30_00_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl30_00_move0,
		shl30_00_move1,
		shl30_00_move2
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 != 8 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		return ;
	}
	ew->xyz = w->xyz ;
	ew->xyz.y.w.h += ( Sint16 )( w->scale.y * 64.0f ) ;
	ef_char_move2( ew ) ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

/* faded in over 16 frames, to her colours */
static void shl30_00_move0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->col.a += 0.0625f ;
	if( ew->timer0-- == 0 ){
		ew->routine_1 ++ ;
		ew->col = w->col ;
		return ;
	}
	if( PL30_LW( w )->pray_end_flag ){
		ew->routine_1 ++ ;
		ew->routine_1 ++ ;
	}
}

/* till the prayer ends */
static void shl30_00_move1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( PL30_LW( w )->pray_end_flag ){
		ew->routine_1 ++ ;
		ew->timer0 = 40 ;
	}
}

/* shrunk away in 40 frames */
static void shl30_00_move2( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->scale.x -= w->scale.x / 40.0f ;
	ew->scale.y -= w->scale.y / 40.0f ;
	if( ew->timer0-- == 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			Kind 1: on her, taller, while her prayer lasts		*/
/*==============================================================*/
static void shl30_01_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl30_01_init,
		shl30_01_move,
		shl30_die,
		shl30_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

static void shl30_01_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, 1 ) ;
	ew->col = w->col ;
	ew->obj_flag = w->obj_flag | OBJ_TRNSL ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y * 1.1f ;
	ew->scale.z = w->scale.z ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz = w->xyz ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	shl30_01_move( ew ) ;
}

static void shl30_01_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl30_01_move0,
		shl30_01_move1
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 != 8 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		return ;
	}
	ef_char_move2( ew ) ;
	ew->xyz = w->xyz ;
	tbl[ew->routine_1]( ew ) ;
}

/* till the prayer ends */
static void shl30_01_move0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( PL30_LW( w )->pray_end_flag ){
		ew->routine_1 ++ ;
		ew->timer0 = 40 ;
	}
}

/* widened and faded out in 40 frames */
static void shl30_01_move1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->scale.x += w->scale.x / 40.0f / 2.0f ;
	ew->col.a -= 0.025f ;
	if( ew->timer0-- == 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			Kind 2: on her while her frame's cg_type is set		*/
/*==============================================================*/
static void shl30_02_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl30_02_init,
		shl30_02_move,
		shl30_die,
		shl30_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
		return ;
	}
	ew->prio = w->prio ;
	ew->sub_prio = -1 ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

static void shl30_02_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, 19 ) ;
	ew->col = w->col ;
	ew->obj_flag = w->obj_flag | OBJ_TRNSL ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz = w->xyz ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

static void shl30_02_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( w->cg_type == 0 || w->damage_flag != 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		return ;
	}
	ef_char_move2( ew ) ;
	ew->xyz = w->xyz ;
}

/*==============================================================*/
/*			Kind 3: kind 2 with picture 23						*/
/*==============================================================*/
static void shl30_03_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl30_03_init,
		shl30_03_move,
		shl30_die,
		shl30_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
		return ;
	}
	ew->prio = w->prio ;
	ew->sub_prio = -1 ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

static void shl30_03_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, 23 ) ;
	ew->col = w->col ;
	ew->obj_flag = w->obj_flag | OBJ_TRNSL ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz = w->xyz ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

static void shl30_03_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( w->cg_type == 0 || w->damage_flag != 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		return ;
	}
	ef_char_move2( ew ) ;
	ew->xyz = w->xyz ;
}

/*==============================================================*/
/*			Kind 4: from 60 before her, off the screen			*/
/*==============================================================*/
static void shl30_04_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl30_04_init,
		shl30_04_move,
		shl30_die,
		shl30_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
	}
	else {
		ew->prio = w->prio ;
		ew->sub_prio = -1 ;
		tbl[ew->routine_0]( ew ) ;
	}
}

static void shl30_04_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->disp_flag = 1 ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, 25 ) ;
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz = w->xyz ;
	if( w->rl_flag == 0 ){
		ew->xyz.x.w.h += ( Sint16 )( w->scale.x * 60.0f ) ;
		ew->rate_x = 0x40000 ;
	}
	else {
		ew->xyz.x.w.h -= ( Sint16 )( w->scale.x * 60.0f ) ;
		ew->rate_x = -0x40000 ;
	}
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
}

/* moved while its frame's cg_type is set, till it leaves the screen */
static void shl30_04_move( PLAYER_WORK *ew )
{
	ef_char_move2( ew ) ;
	if( ew->cg_type != 0 ) ew->xyz.x.l += ew->rate_x ;
	if( scr_in_x_ck( ew ) == 0 ) ew->routine_0 ++ ;
}

/*==============================================================*/
/*			Kind 5: her third win pose's, from off the screen	*/
/*			behind her for 72 frames, then still while			*/
/*			Mamahaha comes to it (her win_ef_step)					*/
/*==============================================================*/
static void shl30_05_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl30_05_init,
		shl30_05_move,
		shl30_die,
		shl30_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
	}
	else {
		ew->prio = w->prio ;
		ew->sub_prio = -1 ;
		tbl[ew->routine_0]( ew ) ;
	}
}

static void shl30_05_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	ew->disp_flag = 1 ;
	ew->dir = 0 ;
	ew->pl_adrs = w->pl_adrs ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, 26 ) ;
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz = w->xyz ;
	if( ew->rl_flag == 0 ){
		ew->rate_x = -0x38000 ;
		ew->xyz.x.w.h = w->xyz.x.w.h + 430 ;
	}
	else {
		ew->rate_x = 0x38000 ;
		ew->xyz.x.w.h = w->xyz.x.w.h - 430 ;
	}
	ew->timer0 = 72 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
}

static void shl30_05_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl30_05_move0,
		shl30_05_move1
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/* moving in; then its picture 27, and her win_ef_step 1 */
static void shl30_05_move0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	if( -- ew->timer0 == 0 ){
		ew->routine_1 ++ ;
		PL30_LW( w )->win_ef_step = 1 ;
		hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
		tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
		ef_char_set2( ew, tbl, 27 ) ;
	}
	else {
		ef_char_move2( ew ) ;
		ew->xyz.x.l += ew->rate_x ;
	}
}

/* stepped back by its frames' cg_prm, moved while cg_type is 1; at 2, her win_ef_step 2 */
static void shl30_05_move1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ef_char_move2( ew ) ;
	if( ew->cg_prm != 0 ){
		if( ew->rl_flag == 0 ) ew->xyz.x.w.h -= ew->cg_prm ;
		else ew->xyz.x.w.h += ew->cg_prm ;
		ew->cg_prm = 0 ;
	}
	if( ew->cg_type == 1 ) ew->xyz.x.l += ew->rate_x ;
	if( ew->cg_type == 2 ){
		ew->cg_type = 0 ;
		PL30_LW( w )->win_ef_step = 2 ;
	}
}

static void shl30_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ew->disp_flag = 0 ;
}

static void shl30_free( PLAYER_WORK *ew )
{
	work_free( ew ) ;
}
