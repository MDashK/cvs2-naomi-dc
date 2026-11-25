/* Sagat's shots: the Tiger Shot (0), the Ground Tiger Shot (1) and the Tiger Cannon's (2 to 7,
   high and low by strength), which take hits and pause between theirs. */
#include "player.h"
#include "ef_char.h"

static void tiger_main( PLAYER_WORK *ew ) ;
static void tiger_init( PLAYER_WORK *ew ) ;
static void tiger_move( PLAYER_WORK *ew ) ;
static void tiger_hit( PLAYER_WORK *ew ) ;
static void tiger_hit_0( PLAYER_WORK *ew ) ;
static void tiger_hit_1( PLAYER_WORK *ew ) ;
static void tiger_free( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A shot of Sagat's set, by type						*/
/****************************************************************/
PLAYER_WORK *shl09_shot_set( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = shot_get( 0, W_SHOT, 0 ) ) ){
		ew->work_func = tiger_main ;
		ew->type = type ;
		ew->atck_level = w->atck_level ;
		ew->master_w = w ;
		ew->master_id = w->master_id ;
		ew->orig_combo_timer = w->orig_combo_timer ;
		ew->dm_rate = w->dm_rate ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->pl_type = w->pl_type ;
		ew->be_flag = 1 ;
		ew->prio = 2 ;
	}
	w->shot_w = ew ;
	return ew ;
}

/*==============================================================*/
/*			Each frame; gone once his work is another fighter's	*/
/*==============================================================*/
static void tiger_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		tiger_init,
		tiger_move,
		tiger_hit,
		tiger_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) shot_free( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first step: its vitality, boxes, picture and	*/
/*			speed by type and strength, and its place, high		*/
/*			or low												*/
/*==============================================================*/
static void tiger_init( PLAYER_WORK *ew )
{
	static const Sint32 spd_tbl[3] = { 0x34000, 0x44000, 0x54000 } ;
	static const Sint32 spd_tbl2[3] = { 0x70000, 0x70000, 0x70000 } ;
	static const Sint32 spd_tbl3[3] = { 0x58000, 0x58000, 0x58000 } ;
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	if( ew->type < 2 ) ew->vitality = 0 ;
	else ew->vitality = ew->atck_level + 3 ;
	ew->vital_old = ew->vitality ;
	pl_box_change( ew, ew->type ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	if( ew->type == 0 ) ef_char_set( ew, tbl, ew->atck_level ) ;
	else if( ew->type == 1 ) ef_char_set( ew, tbl, ew->atck_level + 3 ) ;
	else ef_char_set( ew, tbl, ew->atck_level + 6 ) ;
	if( ew->type < 2 ) ew->rate_x = spd_tbl[ew->atck_level] ;
	else if( ew->type < 5 ) ew->rate_x = spd_tbl2[ew->atck_level] ;
	else ew->rate_x = spd_tbl3[ew->atck_level] ;
	ew->rate_y = 0 ;
	if( ew->type < 2 ){
		ew->shell_vs_refrect = 1 ;
		ew->baigaeshi_ok = 1 ;
		ew->repel_ok = 1 ;
	}
	else {
		ew->shell_vs_refrect = 0 ;
		ew->baigaeshi_ok = 0 ;
		ew->repel_ok = 0 ;
	}
	if( ew->type == 1 || ew->type >= 5 ){
		if( w->rl_flag == 0 ){
			ew->rate_x = -ew->rate_x ;
			ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 106.0f * w->scale.x ) ;
		}
		else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 106.0f * w->scale.x ) ;
		ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 51.0f * w->scale.y ) ;
	}
	else {
		if( w->rl_flag == 0 ){
			ew->rate_x = -ew->rate_x ;
			ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 120.0f * w->scale.x ) ;
		}
		else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 120.0f * w->scale.x ) ;
		ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 86.0f * w->scale.y ) ;
	}
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->timer0 = 180 ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/*==============================================================*/
/*			Its flight, till it leaves the screen or its time	*/
/*			is up; a pause between its hits						*/
/*==============================================================*/
static void tiger_move( PLAYER_WORK *ew )
{
	if( pl_hitstop_ck( ew ) ) return ;
	if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->timer2 = 2 ;
			ef_char_move( ew ) ;
		}
		else if( -- ew->timer2 == 0 ){
			ew->be_flag = 1 ;
			ew->routine_0 = 1 ;
			ew->routine_1 = 0 ;
			ew->routine_2 = 0 ;
			ew->routine_3 = 0 ;
			pl_box_change( ew, ew->type ) ;
		}
		return ;
	}
	if( !scr_in_x_ck( ew ) ){
		ew->disp_flag = 0 ;
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	else if( ew->timer0 -- <= 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	ef_char_move( ew ) ;
	ew->xyz.x.l += ew->rate_x ;
}

/*==============================================================*/
/*			Its hit, by step									*/
/*==============================================================*/
static void tiger_hit( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		tiger_hit_0,
		tiger_hit_1
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst				*/
/*--------------------------------------------------------------*/
static void tiger_hit_0( PLAYER_WORK *ew )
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
	if( ew->type < 2 ) ef_char_set( ew, tbl, 9 ) ;
	else ef_char_set( ew, tbl, 10 ) ;
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void tiger_hit_1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	ef_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
static void tiger_free( PLAYER_WORK *ew )
{
	shot_free( ew ) ;
}
