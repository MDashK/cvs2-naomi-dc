/* Raiden's mist: the Dokugiri's (0) and the super combo's (1), which hits again and again while
   his move goes on. His unk_14 holds it while it is out. */
#include "player.h"
#include "ef_char.h"
#include "pl18_def.h"

static void pshl18_00_move( PLAYER_WORK *ew ) ;
static void pshl18_00_int( PLAYER_WORK *ew ) ;
static void pshl18_00_mov( PLAYER_WORK *ew ) ;
static void pshl18_00_die( PLAYER_WORK *ew ) ;
static void pshl18_00_die0( PLAYER_WORK *ew ) ;
static void pshl18_00_die1( PLAYER_WORK *ew ) ;
static void pshl18_00_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			The mist set										*/
/****************************************************************/
PLAYER_WORK *pshl18_00_set( PLAYER_WORK *w, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( 0, W_SHOT, 0 ) ) ){
		ew->work_func = pshl18_00_move ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		w->ef_w = ew ;
		ew->type = no ;
		ew->atck_level = w->atck_level ;
		ew->dm_rate = w->dm_rate ;
		ew->master_id = w->master_id ;
		ew->orig_combo_timer = w->orig_combo_timer ;
		ew->be_flag = 1 ;
		ew->prio = 2 ;
		w->shot_out_cnt ++ ;
	}
	w->shot_w = ew ;
	return ew ;
}

/*==============================================================*/
/*			Each frame, by step; gone once his work is another	*/
/*			fighter's											*/
/*==============================================================*/
static void pshl18_00_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl18_00_int,
		pshl18_00_mov,
		pshl18_00_die,
		pshl18_00_ers
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At him; the super combo's, its vitality and box by	*/
/*			strength											*/
/*--------------------------------------------------------------*/
static void pshl18_00_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	if( ew->type == 1 ){
		ew->vitality = ew->atck_level + 2 ;
		ew->vital_old = ew->vitality ;
		pshl_tbl_set( ew, ew->atck_level + 1 ) ;
	}
	else pshl_tbl_set( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	shell_char_set( ew, tbl, ew->atck_level + ew->type * 3 ) ;
	ew->xyz = w->xyz ;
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
	if( ew->type == 1 ) ew->trnsl_dst = 1 ;
	else ew->trnsl_dst = 5 ;
}

/*--------------------------------------------------------------*/
/*			With him till his move (the super combo's, special	*/
/*			8's first part) ends or its animation does; a pause	*/
/*			between its hits									*/
/*--------------------------------------------------------------*/
static void pshl18_00_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	if( !screen_lr_ck( ew ) ) ew->routine_0 ++ ;
	else if( ( ew->type == 1 && ( w->routine_2 != 8 || w->pl_sp_kind != 1 ) ) || w->damage_flag || ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->disp_flag = 0 ;
	}
	else if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->timer2 = 8 ;
			shell_char_move( ew ) ;
			return ;
		}
		if( -- ew->timer2 == 0 ){
			ew->be_flag = 1 ;
			ew->routine_0 = 1 ;
			ew->routine_1 = 0 ;
			ew->routine_2 = 0 ;
			ew->routine_3 = 0 ;
			pshl_tbl_set( ew, ew->atck_level + 1 ) ;
		}
		return ;
	}
	ew->xyz = w->xyz ;
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit, by step									*/
/*--------------------------------------------------------------*/
static void pshl18_00_die( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl18_00_die0,
		pshl18_00_die1
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out; the Dokugiri's gone			*/
/*--------------------------------------------------------------*/
static void pshl18_00_die0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	ew->routine_1 ++ ;
	if( ew->refrect_flag ){
		em->shot_out_cnt -- ;
		if( em->shot_w == ew ) em->shot_w = 0 ;
	}
	else {
		w->shot_out_cnt -- ;
		w->shot_w = 0 ;
	}
	if( ew->type == 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->disp_flag = 0 ;
		if( ew == w->ef_w ) w->ef_w = 0 ;
	}
}

/*--------------------------------------------------------------*/
/*			The super combo's, till its animation ends			*/
/*--------------------------------------------------------------*/
static void pshl18_00_die1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		if( ew == w->ef_w ) w->ef_w = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
static void pshl18_00_ers( PLAYER_WORK *ew )
{
	Push_hitck( ew ) ;
}
