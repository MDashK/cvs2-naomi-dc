/* Sakura's shots: the Hadouken (0), by its size, the Shinkuu Hadouken (1 to 3), which hits more
   than once, and the Hadouken that stays at her hands (4) till its animation ends. */
#include "player.h"
#include "ef_char.h"
#include "pl11_def.h"

static void hadou_main( PLAYER_WORK *ew ) ;
static void shinkuu_main( PLAYER_WORK *ew ) ;
static void hadou_init( PLAYER_WORK *ew ) ;
static void shinkuu_init( PLAYER_WORK *ew ) ;
static void hadou_move( PLAYER_WORK *ew ) ;
static void shinkuu_move( PLAYER_WORK *ew ) ;
static void hadou2_main( PLAYER_WORK *ew ) ;
static void hadou2_init( PLAYER_WORK *ew ) ;
static void hadou2_move( PLAYER_WORK *ew ) ;
static void hadou_hit( PLAYER_WORK *ew ) ;
static void hadou_hit_0( PLAYER_WORK *ew ) ;
static void hadou_hit_1( PLAYER_WORK *ew ) ;
static void shinkuu_hit( PLAYER_WORK *ew ) ;
static void shinkuu_hit_0( PLAYER_WORK *ew ) ;
static void shinkuu_hit_1( PLAYER_WORK *ew ) ;
static void hadou2_hit( PLAYER_WORK *ew ) ;
static void hadou2_hit_0( PLAYER_WORK *ew ) ;
static void hadou2_hit_1( PLAYER_WORK *ew ) ;
static void hadou_free( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A shot of Sakura's set, by type						*/
/****************************************************************/
PLAYER_WORK *shl11_hadou_set( PLAYER_WORK *w, Uint8 type )
{
	static void ( *main_tbl[] )( PLAYER_WORK *ew ) = {
		hadou_main,
		shinkuu_main,
		shinkuu_main,
		shinkuu_main,
		hadou2_main
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = shot_get( 0, W_SHOT, 0 ) ) ){
		ew->work_func = main_tbl[type] ;
		ew->type = type ;
		ew->atck_level = w->atck_level ;
		ew->master_id = w->master_id ;
		ew->orig_combo_timer = w->orig_combo_timer ;
		ew->dm_rate = w->dm_rate ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->be_flag = 1 ;
		ew->prio = 2 ;
	}
	w->shot_w = ew ;
	return ew ;
}

/*==============================================================*/
/*			Each frame, by type; gone once her work is another	*/
/*			fighter's											*/
/*==============================================================*/
static void hadou_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		hadou_init,
		hadou_move,
		hadou_hit,
		hadou_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) shot_free( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

static void shinkuu_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shinkuu_init,
		shinkuu_move,
		shinkuu_hit,
		hadou_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) shot_free( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The Hadouken's first step: its picture, speed and	*/
/*			time by its size, and its place before her hands	*/
/*==============================================================*/
static void hadou_init( PLAYER_WORK *ew )
{
	static const Sint32 spd_tbl[4] = { 0x48000, 0x38000, 0x24000, 0x24000 } ;
	static const Uint8 time_tbl[4] = { 45, 30, 20, 20 } ;
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	if( ew->type == 4 ) ew->vitality = ew->atck_level + 2 ;
	else ew->vitality = 0 ;
	ew->vital_old = ew->vitality ;
	pl_box_change( ew, ew->type ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, ew->atck_level ) ;
	ew->rate_x = spd_tbl[ew->atck_level] ;
	ew->rate_y = 0 ;
	if( w->rl_flag == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 89.0f * w->scale.x ) ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 89.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 54.0f * w->scale.y ) ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->timer0 = time_tbl[ew->atck_level] ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
	ew->repel_ok = 1 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/*==============================================================*/
/*			The Shinkuu's first step: its vitality, which its	*/
/*			frames take away, and its place before her hands	*/
/*==============================================================*/
static void shinkuu_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->vitality = ew->atck_level + 2 ;
	ew->vital_old = ew->vitality ;
	pl_box_change( ew, ew->type ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, ew->atck_level + 3 ) ;
	ew->dir = ew->cg_type ;
	ew->rate_x = 0x30000 ;
	ew->rate_y = 0 ;
	if( w->rl_flag == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 89.0f * w->scale.x ) ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 89.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 54.0f * w->scale.y ) ;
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
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->timer1 = 0 ;
}

/*==============================================================*/
/*			The Hadouken's flight, till it leaves the screen or	*/
/*			its time is up; a pause between its hits			*/
/*==============================================================*/
static void hadou_move( PLAYER_WORK *ew )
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
/*			The Shinkuu's flight: a box less at each new frame,	*/
/*			till it leaves the screen, its time is up or its	*/
/*			animation ends (timer1 set)							*/
/*==============================================================*/
static void shinkuu_move( PLAYER_WORK *ew )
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
	if( ew->dir != ew->cg_type ){
		ew->dir = ew->cg_type ;
		if( ew->vitality ){
			ew->vitality -- ;
			pl_box_change( ew, ew->type ) ;
		}
	}
	if( !scr_in_x_ck( ew ) ){
		ew->disp_flag = 0 ;
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
		ew->timer1 = 1 ;
	}
	else if( ew->timer0 -- <= 0 || ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
		ew->timer1 = 1 ;
	}
	ef_char_move( ew ) ;
	ew->xyz.x.l += ew->rate_x ;
}

/*==============================================================*/
/*			The Hadouken at her hands							*/
/*==============================================================*/
static void hadou2_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		hadou2_init,
		hadou2_move,
		hadou2_hit,
		hadou_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) shot_free( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its boxes and picture by strength, and no speed		*/
/*--------------------------------------------------------------*/
static void hadou2_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->vitality = ew->atck_level ;
	ew->vital_old = ew->vitality ;
	pl_box_change( ew, ew->type ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, ew->atck_level + 15 ) ;
	ew->rate_gx = 0 ;
	ew->rate_x = 0 ;
	ew->rate_gy = 0 ;
	ew->rate_y = 0 ;
	if( w->rl_flag == 0 ) ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 89.0f * w->scale.x ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 89.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 54.0f * w->scale.y ) ;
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
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
}

/*--------------------------------------------------------------*/
/*			Till her move is struck or its animation ends; a	*/
/*			pause between its hits								*/
/*--------------------------------------------------------------*/
static void hadou2_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( pl_hitstop_ck( ew ) ) return ;
	if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->timer2 = 12 ;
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
	if( w->damage_flag ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
		ew->disp_flag = 0 ;
		return ;
	}
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	ef_char_move( ew ) ;
}

/*==============================================================*/
/*			The Hadouken's hit, by step							*/
/*==============================================================*/
static void hadou_hit( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		hadou_hit_0,
		hadou_hit_1
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst				*/
/*--------------------------------------------------------------*/
static void hadou_hit_0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_1 ++ ;
	ew->be_flag = 2 ;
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
	ef_char_set( ew, tbl, ew->atck_level + 6 ) ;
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void hadou_hit_1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	ef_char_move( ew ) ;
}

/*==============================================================*/
/*			The Shinkuu's hit, by step							*/
/*==============================================================*/
static void shinkuu_hit( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shinkuu_hit_0,
		shinkuu_hit_1
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst, or its end	*/
/*			once its animation has ended						*/
/*--------------------------------------------------------------*/
static void shinkuu_hit_0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_1 ++ ;
	ew->be_flag = 2 ;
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
	if( ew->timer1 != 0 ) ef_char_set( ew, tbl, ew->atck_level + 9 ) ;
	else ef_char_set( ew, tbl, ew->atck_level + 21 ) ;
}

/*--------------------------------------------------------------*/
static void shinkuu_hit_1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	ef_char_move( ew ) ;
}

/*==============================================================*/
/*			The Hadouken at her hands: its hit, by step			*/
/*==============================================================*/
static void hadou2_hit( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		hadou2_hit_0,
		hadou2_hit_1
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out; its picture plays on		*/
/*--------------------------------------------------------------*/
static void hadou2_hit_0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;	/* set and never read */

	ew->routine_1 ++ ;
	if( ew->refrect_flag ){
		em->shot_out_cnt -- ;
		if( em->shot_w == ew ) em->shot_w = 0 ;
	}
	else {
		w->shot_out_cnt -- ;
		w->shot_w = 0 ;
	}
	ew->be_flag = 2 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
}

/*--------------------------------------------------------------*/
/*			Till its animation ends, which lets her move go on	*/
/*--------------------------------------------------------------*/
static void hadou2_hit_1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w ;
	PL11_LOCAL *lw ;

	if( ew->cg_end_flag < 0 ){
		w = ew->master_w ;
		lw = PL11_LW( w ) ;
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		lw->shot_end_flag = 1 ;
	}
	ef_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
static void hadou_free( PLAYER_WORK *ew )
{
	shot_free( ew ) ;
}
