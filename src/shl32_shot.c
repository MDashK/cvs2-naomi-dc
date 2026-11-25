/* Balrog's shot: the Gigaton Blow's, held at him while his move (special 8) goes on, drawn behind
   him at frames with a loose part behind. */
#include "player.h"
#include "ef_char.h"

static void gigaton_main( PLAYER_WORK *ew ) ;
static void gigaton_init( PLAYER_WORK *ew ) ;
static void gigaton_move( PLAYER_WORK *ew ) ;
static void gigaton_move_0( PLAYER_WORK *ew ) ;
static void gigaton_move_1( PLAYER_WORK *ew ) ;
static void gigaton_hit( PLAYER_WORK *ew ) ;
static void gigaton_free( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A shot of Balrog's set								*/
/****************************************************************/
PLAYER_WORK *shl32_shot_set( PLAYER_WORK *w, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = shot_get( 0, W_SHOT, 0 ) ) ){
		ew->work_func = gigaton_main ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->char_side ;
		ew->spr_x1_flag = 0 ;
		ew->type = no ;
		ew->atck_level = w->atck_level ;
		ew->master_id = w->master_id ;
		ew->orig_combo_timer = w->orig_combo_timer ;
		ew->dm_rate = w->dm_rate ;
		ew->be_flag = 1 ;
		ew->prio = 5 ;
	}
	w->shot_w = ew ;
	return ew ;
}

/*==============================================================*/
/*			The Gigaton Blow's shot, by step; gone once his		*/
/*			work is another fighter's							*/
/*==============================================================*/
static void gigaton_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		gigaton_init,
		gigaton_move,
		gigaton_hit,
		gigaton_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) shot_free( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At him, its vitality without end					*/
/*--------------------------------------------------------------*/
static void gigaton_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->xyz = w->xyz ;
	ew->vitality = 0xff ;
	ew->vital_old = ew->vitality ;
	pl_box_change2( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, 0 ) ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/*--------------------------------------------------------------*/
/*			By step: at him, or again after a hit				*/
/*--------------------------------------------------------------*/
static void gigaton_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		gigaton_move_0,
		gigaton_move_1,
		gigaton_move_1,
		gigaton_move_1
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At him while his move (special 8) goes on			*/
/*--------------------------------------------------------------*/
static void gigaton_move_0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	if( w->routine_2 != 8 ) ew->routine_0 ++ ;
	else {
		ew->xyz.x.w.h = w->xyz.x.w.h ;
		ew->xyz.y.w.h = w->xyz.y.w.h ;
		if( !w->cg_adrs->back_char ) ew->be_flag = 2 ;
		else ew->be_flag = 1 ;
		hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
		tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
		ef_char_set( ew, tbl, 0 ) ;
	}
}

/*--------------------------------------------------------------*/
/*			Its hit: on again									*/
/*--------------------------------------------------------------*/
static void gigaton_move_1( PLAYER_WORK *ew )
{
	ew->be_flag = 1 ;
	ew->vitality = 0xff ;
	ew->routine_1 = 0 ;
	pl_box_change2( ew, 0 ) ;
}

/*--------------------------------------------------------------*/
/*			Its end: no longer out								*/
/*--------------------------------------------------------------*/
static void gigaton_hit( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	ew->routine_0 ++ ;
	ew->disp_flag = 0 ;
	if( ew->refrect_flag ){
		if( em->shot_w == ew ) em->shot_w = 0 ;
	}
	else w->shot_w = 0 ;
}

/*--------------------------------------------------------------*/
static void gigaton_free( PLAYER_WORK *ew )
{
	shot_free( ew ) ;
}
