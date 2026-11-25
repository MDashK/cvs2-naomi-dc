/* Dan's shots: the Gadouken (type 0) and the Shinkuu Gadouken (1 to 3, by its level), a short
   flight slowing to a stop; the Shinkuu Gadouken has a vitality and a pause between its hits. */
#include "player.h"
#include "ef_char.h"

static void gadou_main( PLAYER_WORK *ew ) ;
static void gadou_init( PLAYER_WORK *ew ) ;
static void gadou_move( PLAYER_WORK *ew ) ;
static void gadou_hit( PLAYER_WORK *ew ) ;
static void gadou_hit_0( PLAYER_WORK *ew ) ;
static void gadou_hit_1( PLAYER_WORK *ew ) ;
static void gadou_hit_2( PLAYER_WORK *ew ) ;
static void gadou_hit_3( PLAYER_WORK *ew ) ;
static void gadou_free( PLAYER_WORK *ew ) ;
static void gadou_spd( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A shot of Dan's set, by the move					*/
/****************************************************************/
PLAYER_WORK *shl33_shot_set( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = shot_get( 0, W_SHOT, 0 ) ) ){
		ew->work_func = gadou_main ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->type = type ;
		ew->atck_level = w->atck_level ;
		ew->master_id = w->master_id ;
		ew->orig_combo_timer = w->orig_combo_timer ;
		ew->dm_rate = w->dm_rate ;
		ew->be_flag = 1 ;
		ew->prio = 2 ;
	}
	w->shot_w = ew ;
	return ew ;
}

/*==============================================================*/
/*			The shot, by step; gone once his work is another	*/
/*			fighter's											*/
/*==============================================================*/
static void gadou_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		gadou_init,
		gadou_move,
		gadou_hit,
		gadou_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) shot_free( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At his hands, its vitality, picture, speed and time	*/
/*			by the shot and strength							*/
/*--------------------------------------------------------------*/
static void gadou_init( PLAYER_WORK *ew )
{
	static const Sint32 spd0_tbl[3] = { 0x30000, 0x40000, 0x50000 } ;
	static const Sint32 spd1_tbl[3] = { 0x50000, 0x50000, 0x50000 } ;
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	if( ew->type < 1 ){
		ew->vitality = 0 ;
		ew->vital_old = 0 ;
		ew->shell_vs_refrect = 1 ;
		ew->baigaeshi_ok = 1 ;
		ew->repel_ok = 1 ;
	}
	else {
		ew->vitality = ew->atck_level + 2 ;
		ew->vital_old = ew->vitality ;
		ew->shell_vs_refrect = 1 ;
		ew->baigaeshi_ok = 1 ;
		ew->repel_ok = 1 ;
	}
	pl_box_change( ew, ew->type ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	if( ew->type < 1 ) ef_char_set( ew, tbl, ew->atck_level ) ;
	else ef_char_set( ew, tbl, ew->atck_level + 3 ) ;
	if( ew->type < 1 ) ew->rate_x = spd0_tbl[ew->atck_level] ;
	else ew->rate_x = spd1_tbl[ew->atck_level] ;
	ew->rate_gx = 0 ;
	ew->rate_y = 0 ;
	ew->rate_gy = 0 ;
	if( w->rl_flag == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 90.0f * w->scale.x ) ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 90.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 68.0f * w->scale.y ) ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	if( ew->type < 1 ) ew->timer0 = ew->atck_level * 3 + 6 ;
	else ew->timer0 = ew->atck_level * 2 + 14 ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	ew->timer1 = 0 ;
}

/*--------------------------------------------------------------*/
/*			Its flight, a pause between its hits; at its end it	*/
/*			fades (timer1 set) or, out of the screen, is gone	*/
/*--------------------------------------------------------------*/
static void gadou_move( PLAYER_WORK *ew )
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
		ew->timer1 = 1 ;
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	else if( ew->timer0 -- <= 0 ){
		ew->be_flag = 2 ;
		ew->timer1 = 1 ;
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	ef_char_move( ew ) ;
	gadou_spd( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit, or its end, by step						*/
/*--------------------------------------------------------------*/
static void gadou_hit( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		gadou_hit_0,
		gadou_hit_1,
		gadou_hit_2,
		gadou_hit_3
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			No longer out, slowing to a stop					*/
/*--------------------------------------------------------------*/
static void gadou_hit_0( PLAYER_WORK *ew )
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
	ew->rate_gx = -ew->rate_x / 24 ;
	gadou_hit_1( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its burst where it hit, or its fade at its end,		*/
/*			by the shot											*/
/*--------------------------------------------------------------*/
static void gadou_hit_1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_1 ++ ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	if( !ew->timer1 ){
		ew->routine_1 ++ ;
		ew->rate_x = 0 ;
		ew->rate_gx = 0 ;
		if( ew->type < 1 ) ef_char_set( ew, tbl, 8 ) ;
		else ef_char_set( ew, tbl, 9 ) ;
	}
	else {
		if( ew->type < 1 ) ef_char_set( ew, tbl, 6 ) ;
		else ef_char_set( ew, tbl, 7 ) ;
		ew->rate_x /= 2 ;
	}
	ef_char_move( ew ) ;
	gadou_spd( ew ) ;
}

/*--------------------------------------------------------------*/
/*			The fade, till its animation ends					*/
/*--------------------------------------------------------------*/
static void gadou_hit_2( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	else gadou_spd( ew ) ;
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void gadou_hit_3( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
}

/*--------------------------------------------------------------*/
static void gadou_free( PLAYER_WORK *ew )
{
	shot_free( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Across, slowing by rate_gx till it stops				*/
/*--------------------------------------------------------------*/
static void gadou_spd( PLAYER_WORK *ew )
{
	if( ew->rate_x ){
		ew->xyz.x.l += ew->rate_x ;
		ew->rate_x += ew->rate_gx ;
		if( ew->rate_x * ew->rate_gx > 0 ){
			ew->rate_x = 0 ;
			ew->rate_gx = 0 ;
		}
	}
}
