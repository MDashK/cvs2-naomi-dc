/* Eagle's knocked back shot: a shot met by his swing goes back from him at the height it met him,
   kept between his chest and head, faster up by his swing's strength. */
#include "player.h"
#include "ef_char.h"

static void pshl23_move( PLAYER_WORK *ew ) ;
static void pshl23_int( PLAYER_WORK *ew ) ;
static void pshl23_mov( PLAYER_WORK *ew ) ;
static void pshl23_die( PLAYER_WORK *ew ) ;
static void pshl23_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			The shot sw knocked back by him						*/
/****************************************************************/
PLAYER_WORK *pshl23_set( PLAYER_WORK *w, PLAYER_WORK *sw )
{
	PLAYER_WORK *ew ;
	Sint16 y ;

	if( ( ew = Pull_hitck( 0, W_SHOT, 0 ) ) ){
		ew->be_flag = 1 ;
		ew->work_func = pshl23_move ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->type = w->atck_level ;
		ew->atck_level = w->atck_level ;
		ew->master_id = w->master_id ;
		ew->orig_combo_timer = w->orig_combo_timer ;
		ew->dm_rate = w->dm_rate ;
		y = sw->xyz.y.w.h ;
		if( w->xyz.y.w.h + 32.0f * w->scale.y > y ) y = w->xyz.y.w.h + ( Sint16 )( 32.0f * w->scale.y ) ;
		else if( w->xyz.y.w.h + 64.0f * w->scale.y < y ) y = w->xyz.y.w.h + ( Sint16 )( 64.0f * w->scale.y ) ;
		ew->xyz.y.w.h = y ;
		ew->prio = 2 ;
		w->shot_out_cnt ++ ;
	}
	w->shot_w = ew ;
	return ew ;
}

/*==============================================================*/
/*			The shot, by step; gone once his work is another	*/
/*			fighter's											*/
/*==============================================================*/
static void pshl23_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl23_int,
		pshl23_mov,
		pshl23_die,
		pshl23_ers
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before him, its speed by strength, drawn as he is	*/
/*--------------------------------------------------------------*/
static void pshl23_int( PLAYER_WORK *ew )
{
	static const Sint32 spd_tbl[3][2] = {
		{ 0x80000, 0 },
		{ 0x80000, 0x20000 },
		{ 0x80000, 0x50000 }
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->disp_flag = 1 ;
	ew->pl_adrs = w->pl_adrs ;
	ew->vitality = 0 ;
	ew->vital_old = ew->vitality ;
	pshl_tbl_set( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	shell_char_set( ew, tbl, 0 ) ;
	ew->rate_x = spd_tbl[ew->type][0] ;
	ew->rate_y = spd_tbl[ew->type][1] ;
	if( w->rl_flag == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 64.0f * w->scale.x ) ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 64.0f * w->scale.x ) ;
	ew->obj_flag = w->obj_flag ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->timer0 = 180 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
	ew->repel_ok = 1 ;
}

/*--------------------------------------------------------------*/
/*			Its flight till it leaves the screen, its time ends	*/
/*			or it falls below the floor							*/
/*--------------------------------------------------------------*/
static void pshl23_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	shell_char_move( ew ) ;
	if( ew->cg_type == 0 ){
		ew->xyz.x.l += ew->rate_x ;
		ew->xyz.y.l += ew->rate_y ;
	}
	if( !screen_lr_ck( ew ) ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else if( ew->timer0 -- <= 0 || ew->xyz.y.w.h < w->ground_y ) ew->routine_0 ++ ;
}

/*--------------------------------------------------------------*/
/*			Its hit: no longer out, its burst till its			*/
/*			animation ends										*/
/*--------------------------------------------------------------*/
static void pshl23_die( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	if( ew->routine_1 == 0 ){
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
		shell_char_set( ew, tbl, 1 ) ;
	}
	else {
		shell_char_move( ew ) ;
		if( ew->cg_end_flag < 0 ){
			ew->routine_0 ++ ;
			ew->routine_1 = 0 ;
		}
	}
}

/*--------------------------------------------------------------*/
static void pshl23_ers( PLAYER_WORK *ew )
{
	Push_hitck( ew ) ;
}

/* three more speeds; nothing reads them */
static const Sint32 unused_spd_tbl[3] = { 0x18000, 0x20000, 0x28000 } ;
