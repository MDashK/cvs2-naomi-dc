/* Chun-Li's shots: the Kikouken, which flies and slows by its strength's time, and the
   Kikoushou, a burst held at her hands while her move lasts. */
#include "player.h"
#include "ef_char.h"

static void pshl02_move( PLAYER_WORK *ew ) ;
static void kikou0_main( PLAYER_WORK *ew ) ;
static void type00_int( PLAYER_WORK *ew ) ;
static void type00_mov( PLAYER_WORK *ew ) ;
static void type00_die( PLAYER_WORK *ew ) ;
static void type00_die_int( PLAYER_WORK *ew ) ;
static void type00_die_mov( PLAYER_WORK *ew ) ;
static void type01_move( PLAYER_WORK *ew ) ;
static void kikou1_init( PLAYER_WORK *ew ) ;
static void kikou1_move( PLAYER_WORK *ew ) ;
static void kikou1_end( PLAYER_WORK *ew ) ;
static void pshl02_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A shot of Chun-Li's set: type 0 the Kikouken,		*/
/*			1 the Kikoushou										*/
/****************************************************************/
PLAYER_WORK *pshl02_set( PLAYER_WORK *w, Uint8 type, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( 0, W_SHOT, 0 ) ) ){
		ew->work_func = pshl02_move ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->type = type ;
		ew->sub_type = no ;
		ew->spr_x1_flag = 0 ;
		w->shot_out_cnt ++ ;
		ew->master_id = w->master_id ;
		ew->orig_combo_timer = w->orig_combo_timer ;
		ew->atck_level = w->atck_level ;
		ew->dm_rate = w->dm_rate ;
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
static void pshl02_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		kikou0_main,
		type01_move
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			The Kikouken										*/
/*==============================================================*/
static void kikou0_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type00_int,
		type00_mov,
		type00_die,
		pshl02_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its boxes, its picture, its speed and time by		*/
/*			strength, and its place before her hands			*/
/*--------------------------------------------------------------*/
static void type00_int( PLAYER_WORK *ew )
{
	static const Sint32 spd_tbl[3] = { -0x30000, -0x40000, -0x50000 } ;
	static const Uint8 time_tbl[3] = { 56, 24, 8 } ;
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	pshl_tbl_set( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	shell_char_set( ew, tbl, w->atck_level ) ;
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
	ew->repel_ok = 1 ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->rate_x = spd_tbl[ew->atck_level] ;
	ew->rate_gx = 0 ;
	if( w->rl_flag ) ew->rate_x = -ew->rate_x ;
	if( w->rl_flag == 0 ) ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 88.0f * w->scale.x ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 88.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 56.0f * w->scale.y ) ;
	ew->timer0 = time_tbl[ew->atck_level] ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	ew->timer1 = 0 ;
}

/*--------------------------------------------------------------*/
/*			Its flight, till it leaves the screen or its time	*/
/*			is up												*/
/*--------------------------------------------------------------*/
static void type00_mov( PLAYER_WORK *ew )
{
	shell_char_move( ew ) ;
	pl_rate_add_x( ew ) ;
	if( !screen_lr_ck( ew ) ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else {
		if( ew->timer0 -- ) return ;
		ew->routine_0 ++ ;
		ew->timer1 = 1 ;
	}
	ew->be_flag = 2 ;
}

/*--------------------------------------------------------------*/
/*			Its hit, or its end, by step						*/
/*--------------------------------------------------------------*/
static void type00_die( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type00_die_int,
		type00_die_mov
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst, or its		*/
/*			fading at its time's end							*/
/*--------------------------------------------------------------*/
static void type00_die_int( PLAYER_WORK *ew )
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
	if( ew->timer1 == 0 ) shell_char_set( ew, tbl, 3 ) ;
	else shell_char_set( ew, tbl, 5 ) ;
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void type00_die_mov( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->disp_flag = 0 ;
	}
	shell_char_move( ew ) ;
}

/*==============================================================*/
/*			The Kikoushou										*/
/*==============================================================*/
static void type01_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		kikou1_init,
		kikou1_move,
		kikou1_end,
		pshl02_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its boxes and its picture, and no vitality to lose	*/
/*--------------------------------------------------------------*/
static void kikou1_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->vitality = ew->vital_old = 0 ;
	pshl_tbl_set( ew, 0 ) ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	shell_char_set( ew, tbl, 4 ) ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 0 ;
	ew->size_right = ew->size_left = 0 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	ew->timer0 = 6 ;
	kikou1_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Held at her hands while her move lasts and its		*/
/*			time is not up										*/
/*--------------------------------------------------------------*/
static void kikou1_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 != 8 ){
		ew->disp_flag = 0 ;
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
		return ;
	}
	if( ew->timer0 -- == 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		ew->be_flag = 2 ;
		return ;
	}
	if( w->rl_flag == 0 ) ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 72.0f * w->scale.x ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 72.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 58.0f * w->scale.y ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out								*/
/*--------------------------------------------------------------*/
static void kikou1_end( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_0 ++ ;
	w->shot_out_cnt -- ;
	ew->disp_flag = 0 ;
}

/*--------------------------------------------------------------*/
static void pshl02_ers( PLAYER_WORK *ew )
{
	ew->disp_flag = 0 ;
	Push_hitck( ew ) ;
}
