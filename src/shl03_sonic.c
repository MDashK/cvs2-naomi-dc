/* Guile's shots: the Sonic Boom (also thrown in his entrance) and the Sonic Hurricane, which
   stays at his hands and hits more than once while his move lasts. */
#include "player.h"
#include "ef_char.h"

static void sonic_main( PLAYER_WORK *ew ) ;
static void sonic2_main( PLAYER_WORK *ew ) ;
static void sonic_init( PLAYER_WORK *ew ) ;
static void sonic2_init( PLAYER_WORK *ew ) ;
static void sonic_move( PLAYER_WORK *ew ) ;
static void sonic2_move( PLAYER_WORK *ew ) ;
static void sonic_hit( PLAYER_WORK *ew ) ;
static void sonic_hit_0( PLAYER_WORK *ew ) ;
static void sonic_hit_1( PLAYER_WORK *ew ) ;
static void sonic_free( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A shot of Guile's set: type 0 the Sonic Boom,		*/
/*			1 the Sonic Hurricane, 2 the entrance's, which		*/
/*			starts at once										*/
/****************************************************************/
PLAYER_WORK *shl03_sonic_set( PLAYER_WORK *w, Uint8 type )
{
	static void ( *main_tbl[] )( PLAYER_WORK *ew ) = {
		sonic_main,
		sonic2_main,
		sonic_main
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = shot_get( 0, W_SHOT, 0 ) ) ){
		w->shot_out_cnt ++ ;
		ew->work_func = main_tbl[type] ;
		ew->type = type ;
		ew->master_w = w ;
		ew->atck_level = w->atck_level ;
		ew->master_id = w->master_id ;
		ew->char_side = w->char_side ;
		ew->orig_combo_timer = w->orig_combo_timer ;
		ew->dm_rate = w->dm_rate ;
		ew->spr_x1_flag = 0 ;
		ew->pl_type = w->pl_type ;
		ew->be_flag = 1 ;
		ew->prio = 2 ;
	}
	w->shot_w = ew ;
	if( type == 2 ) sonic_main( ew ) ;
	return ew ;
}

/*==============================================================*/
/*			Each frame; gone once his work is another fighter's	*/
/*==============================================================*/
static void sonic_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		sonic_init,
		sonic_move,
		sonic_hit,
		sonic_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) shot_free( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

static void sonic2_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		sonic2_init,
		sonic2_move,
		sonic_hit,
		sonic_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) shot_free( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The Sonic Boom's first step: its boxes, its			*/
/*			picture, its speed by strength and its place		*/
/*==============================================================*/
static void sonic_init( PLAYER_WORK *ew )
{
	static const Sint32 spd_tbl[3] = { 0x30000, 0x40000, 0x50000 } ;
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
	if( ew->type == 2 ) ef_char_set( ew, tbl, 0 ) ;
	else ef_char_set( ew, tbl, ew->atck_level ) ;
	ew->rate_y = 0 ;
	ew->rate_x = spd_tbl[ew->atck_level] ;
	if( w->rl_flag == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 64.0f * w->scale.x ) ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 64.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 60.0f * w->scale.y ) ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->timer0 = 180 ;
	if( ew->type == 2 ) ew->timer0 = 28 ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/*==============================================================*/
/*			The Sonic Hurricane's: still, with vitality to		*/
/*			take hits											*/
/*==============================================================*/
static void sonic2_init( PLAYER_WORK *ew )
{
	static const Sint32 spd_tbl[3] = { 0, 0, 0 } ;
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->vitality = ew->vital_old = 10 ;
	pl_box_change2( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, ew->atck_level + 3 ) ;
	ew->rate_y = 0 ;
	ew->rate_x = spd_tbl[ew->atck_level] ;
	if( w->rl_flag == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 92.0f * w->scale.x ) ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 92.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 60.0f * w->scale.y ) ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->timer0 = 60 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/*==============================================================*/
/*			The Sonic Boom's flight, till it leaves the screen	*/
/*			or its time is up									*/
/*==============================================================*/
static void sonic_move( PLAYER_WORK *ew )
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
			pl_box_change2( ew, 0 ) ;
			ew->rate_x = 0 ;
			ew->rate_gx = 0 ;
		}
		return ;
	}
	if( !scr_in_x_ck( ew ) || ew->timer0 -- <= 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	ef_char_move( ew ) ;
	ew->xyz.x.l += ew->rate_x ;
}

/*==============================================================*/
/*			The Sonic Hurricane's, while his move lasts and its	*/
/*			time is not up; a pause between its hits			*/
/*==============================================================*/
static void sonic2_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( pl_hitstop_ck( ew ) ) return ;
	if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->timer2 = 8 ;
		}
		else if( -- ew->timer2 == 0 ){
			ew->be_flag = 1 ;
			ew->routine_0 = 1 ;
			ew->routine_1 = 0 ;
			ew->routine_2 = 0 ;
			ew->routine_3 = 0 ;
			pl_box_change2( ew, 0 ) ;
		}
	}
	else if( w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 != 8 || ew->timer0 -- <= 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	ef_char_move( ew ) ;
}

/*==============================================================*/
/*			Its hit, by step									*/
/*==============================================================*/
static void sonic_hit( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		sonic_hit_0,
		sonic_hit_1
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst; the Sonic	*/
/*			Hurricane goes on, out again, as a third type		*/
/*--------------------------------------------------------------*/
static void sonic_hit_0( PLAYER_WORK *ew )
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
	if( ew->type == 1 ){
		ew->be_flag = 1 ;
		ew->routine_0 = 1 ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
		ew->type = 2 ;
		ew->vitality = ew->vital_old = 0 ;
		pl_box_change2( ew, 0 ) ;
		ef_char_set( ew, tbl, ew->atck_level + 7 ) ;
		w->shot_out_cnt ++ ;
		w->shot_w = ew ;
	}
	if( ew->type == 0 ) ef_char_set( ew, tbl, 6 ) ;
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void sonic_hit_1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	ef_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
static void sonic_free( PLAYER_WORK *ew )
{
	shot_free( ew ) ;
}
