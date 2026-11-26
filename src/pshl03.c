/* Guile's shots: the Sonic Boom (also thrown in his entrance) and the Sonic Hurricane, which
   stays at his hands and hits more than once while his move lasts. */
#include "player.h"
#include "ef_char.h"

static void pshl03_00_move( PLAYER_WORK *ew ) ;
static void pshl03_01_move( PLAYER_WORK *ew ) ;
static void pshl03_00_int( PLAYER_WORK *ew ) ;
static void pshl03_01_int( PLAYER_WORK *ew ) ;
static void pshl03_00_mov( PLAYER_WORK *ew ) ;
static void pshl03_01_mov( PLAYER_WORK *ew ) ;
static void pshl03_00_die( PLAYER_WORK *ew ) ;
static void pshl03_00_die0( PLAYER_WORK *ew ) ;
static void pshl03_00_die1( PLAYER_WORK *ew ) ;
static void pshl03_00_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A shot of Guile's set: type 0 the Sonic Boom,		*/
/*			1 the Sonic Hurricane, 2 the entrance's, which		*/
/*			starts at once										*/
/****************************************************************/
PLAYER_WORK *pshl03_00_set( PLAYER_WORK *w, Uint8 type )
{
	static void ( *main_tbl[] )( PLAYER_WORK *ew ) = {
		pshl03_00_move,
		pshl03_01_move,
		pshl03_00_move
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( 0, W_SHOT, 0 ) ) ){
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
	if( type == 2 ) pshl03_00_move( ew ) ;
	return ew ;
}

/*==============================================================*/
/*			Each frame; gone once his work is another fighter's	*/
/*==============================================================*/
static void pshl03_00_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl03_00_int,
		pshl03_00_mov,
		pshl03_00_die,
		pshl03_00_ers
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

static void pshl03_01_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl03_01_int,
		pshl03_01_mov,
		pshl03_00_die,
		pshl03_00_ers
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The Sonic Boom's first step: its boxes, its			*/
/*			picture, its speed by strength and its place		*/
/*==============================================================*/
static void pshl03_00_int( PLAYER_WORK *ew )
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
	pshl_tbl_set( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	if( ew->type == 2 ) shell_char_set( ew, tbl, 0 ) ;
	else shell_char_set( ew, tbl, ew->atck_level ) ;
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
static void pshl03_01_int( PLAYER_WORK *ew )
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
	pshl_tbl_set2( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	shell_char_set( ew, tbl, ew->atck_level + 3 ) ;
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
static void pshl03_00_mov( PLAYER_WORK *ew )
{
	if( pshl_hit_stop_ck( ew ) ) return ;
	if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->timer2 = 2 ;
			shell_char_move( ew ) ;
		}
		else if( -- ew->timer2 == 0 ){
			ew->be_flag = 1 ;
			ew->routine_0 = 1 ;
			ew->routine_1 = 0 ;
			ew->routine_2 = 0 ;
			ew->routine_3 = 0 ;
			pshl_tbl_set2( ew, 0 ) ;
			ew->rate_x = 0 ;
			ew->rate_gx = 0 ;
		}
		return ;
	}
	if( !screen_lr_ck( ew ) || ew->timer0 -- <= 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	shell_char_move( ew ) ;
	ew->xyz.x.l += ew->rate_x ;
}

/*==============================================================*/
/*			The Sonic Hurricane's, while his move lasts and its	*/
/*			time is not up; a pause between its hits			*/
/*==============================================================*/
static void pshl03_01_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( pshl_hit_stop_ck( ew ) ) return ;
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
			pshl_tbl_set2( ew, 0 ) ;
		}
	}
	else if( w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 != 8 || ew->timer0 -- <= 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	shell_char_move( ew ) ;
}

/*==============================================================*/
/*			Its hit, by step									*/
/*==============================================================*/
static void pshl03_00_die( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl03_00_die0,
		pshl03_00_die1
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst; the Sonic	*/
/*			Hurricane goes on, out again, as a third type		*/
/*--------------------------------------------------------------*/
static void pshl03_00_die0( PLAYER_WORK *ew )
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
		pshl_tbl_set2( ew, 0 ) ;
		shell_char_set( ew, tbl, ew->atck_level + 7 ) ;
		w->shot_out_cnt ++ ;
		w->shot_w = ew ;
	}
	if( ew->type == 0 ) shell_char_set( ew, tbl, 6 ) ;
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void pshl03_00_die1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
static void pshl03_00_ers( PLAYER_WORK *ew )
{
	Push_hitck( ew ) ;
}
