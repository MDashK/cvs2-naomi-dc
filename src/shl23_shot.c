/* Yamazaki's shot: the one the Baigaeshi sends back, its speed and place by strength. */
#include "player.h"
#include "ef_char.h"
#include "pl23_def.h"

static void shot_main( PLAYER_WORK *ew ) ;
static void baigae_init( PLAYER_WORK *ew ) ;
static void baigae_move( PLAYER_WORK *ew ) ;
static void baigae_hit( PLAYER_WORK *ew ) ;
static void baigae_hit_0( PLAYER_WORK *ew ) ;
static void baigae_hit_1( PLAYER_WORK *ew ) ;
static void baigae_free( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			The shot set, by strength							*/
/****************************************************************/
PLAYER_WORK *shl23_shot_set( PLAYER_WORK *w, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = shot_get( 0, W_SHOT, 0 ) ) ){
		ew->work_func = shot_main ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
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
static void shot_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		baigae_init,
		baigae_move,
		baigae_hit,
		baigae_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) shot_free( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before his hand, for 60 frames						*/
/*--------------------------------------------------------------*/
static void baigae_init( PLAYER_WORK *ew )
{
	static const Sint32 spd_tbl[3][2] = {
		{ 0x70000, 0 },
		{ 0x80000, 0 },
		{ 0x90000, 0 }
	} ;
	static const Sint16 pos_tbl[3][2] = {
		{ 68, 60 },
		{ 68, 60 },
		{ 68, 60 }
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
	ew->repel_ok = 1 ;
	pl_box_change( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, ew->type ) ;
	ew->rate_x = spd_tbl[ew->type][0] ;
	ew->rate_y = spd_tbl[ew->type][1] ;
	if( w->rl_flag == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - pos_tbl[ew->type][0] * w->scale.x ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + pos_tbl[ew->type][0] * w->scale.x ;
	ew->xyz.y.w.h = w->xyz.y.w.h + pos_tbl[ew->type][1] * w->scale.y ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->timer0 = 60 ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/*--------------------------------------------------------------*/
/*			Its flight, till its time is up, it leaves the		*/
/*			screen or it falls to the floor						*/
/*--------------------------------------------------------------*/
static void baigae_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( pl_hitstop_ck( ew ) ) return ;
	ew->xyz.x.l += ew->rate_x ;
	ew->xyz.y.l += ew->rate_y ;
	if( !scr_in_x_ck( ew ) || ew->timer0 -- <= 0 ) ew->routine_0 ++ ;
	else if( ew->xyz.y.w.h < w->ground_y ){
		ew->disp_flag = 0 ;
		ew->routine_0 ++ ;
	}
	ef_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit, by step									*/
/*--------------------------------------------------------------*/
static void baigae_hit( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		baigae_hit_0,
		baigae_hit_1
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst				*/
/*--------------------------------------------------------------*/
static void baigae_hit_0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_1 ++ ;
	if( ew->refrect_flag ){
		em->shot_out_cnt -- ;
		if( em->shot_w == ew ) em->shot_w = 0 ;
	}
	else {
		w->shot_out_cnt -- ;
		w->shot_w = 0 ;
	}
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, 3 ) ;
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void baigae_hit_1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	ef_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
static void baigae_free( PLAYER_WORK *ew )
{
	shot_free( ew ) ;
}
