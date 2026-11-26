/* Rock's shots: the Reppuken (0) and the piece set at his hand after it (1), a short piece
   kept by him while the Shine Knuckle waits (2, set by nothing) and the Shine Knuckle's (3). */
#include "player.h"
#include "ef_char.h"
#include "pl29_def.h"

static void pshl29_move( PLAYER_WORK *ew ) ;
static void type00_move( PLAYER_WORK *ew ) ;
static void type00_int( PLAYER_WORK *ew ) ;
static void type00_mov( PLAYER_WORK *ew ) ;
static void reppu2_main( PLAYER_WORK *ew ) ;
static void type01_int( PLAYER_WORK *ew ) ;
static void type01_mov( PLAYER_WORK *ew ) ;
static void flash_main( PLAYER_WORK *ew ) ;
static void type02_int( PLAYER_WORK *ew ) ;
static void type02_mov( PLAYER_WORK *ew ) ;
static void type03_move( PLAYER_WORK *ew ) ;
static void type03_int( PLAYER_WORK *ew ) ;
static void type03_mov( PLAYER_WORK *ew ) ;
static void pshl29_die( PLAYER_WORK *ew ) ;
static void pshl29_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A shot of Rock's set, by its type and number; the	*/
/*			last set is his shot_w								*/
/****************************************************************/
PLAYER_WORK *pshl29_set( PLAYER_WORK *w, Uint8 type, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( 0, W_SHOT, 0 ) ) ){
		ew->be_flag = 1 ;
		ew->work_func = pshl29_move ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->type = type ;
		ew->sub_type = no ;
		ew->atck_level = w->atck_level ;
		ew->dm_rate = w->dm_rate ;
		ew->master_id = w->master_id ;
		ew->orig_combo_timer = w->orig_combo_timer ;
		w->shot_out_cnt ++ ;
		ew->prio = 2 ;
	}
	w->shot_w = ew ;
	return ew ;
}

/*==============================================================*/
/*			A shot, by its type; gone once his work is another	*/
/*			fighter's											*/
/*==============================================================*/
static void pshl29_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type00_move,
		reppu2_main,
		flash_main,
		type03_move
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			The Reppuken, by step								*/
/*==============================================================*/
static void type00_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type00_int,
		type00_mov,
		pshl29_die,
		pshl29_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before him on his floor, its speed and size by his	*/
/*			strength											*/
/*--------------------------------------------------------------*/
static void type00_int( PLAYER_WORK *ew )
{
	static Sint32 spd_tbl[3] = { -0x40000, -0x50000, -0x60000 } ;
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->disp_flag = 1 ;
	ew->pl_adrs = w->pl_adrs ;
	ew->vitality = ew->vital_old = 0 ;
	pshl_tbl_set( ew, 0 ) ;
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
	ew->repel_ok = 1 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	shell_char_set( ew, tbl, w->atck_level ) ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	if( ew->atck_level == 2 ) ew->scale.x = ew->scale.y = ew->scale.z = 1.0f ;
	else ew->scale.x = ew->scale.y = ew->scale.z = 0.7f ;
	ew->rate_x = spd_tbl[ew->atck_level] ;
	ew->rate_gx = 0 ;
	if( ew->rl_flag ){
		ew->rate_x = -ew->rate_x ;
		ew->rate_gx = -ew->rate_gx ;
	}
	if( !ew->rl_flag ) ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( w->scale.x * 64.0f ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( w->scale.x * 64.0f ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/*--------------------------------------------------------------*/
/*			On till it leaves the screen						*/
/*--------------------------------------------------------------*/
static void type00_mov( PLAYER_WORK *ew )
{
	if( pshl_hit_stop_ck( ew ) ) return ;
	pl_rate_add_x( ew ) ;
	shell_char_move( ew ) ;
	if( !screen_lr_ck( ew ) ){
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
	}
}

/*==============================================================*/
/*			The piece at his hand, by step						*/
/*==============================================================*/
static void reppu2_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type01_int,
		type01_mov,
		pshl29_die,
		pshl29_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			56 before him, for 26 frames						*/
/*--------------------------------------------------------------*/
static void type01_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->disp_flag = 1 ;
	ew->pl_adrs = w->pl_adrs ;
	ew->vitality = ew->vital_old = 0 ;
	pshl_tbl_set( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	shell_char_set( ew, tbl, 3 ) ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	if( !ew->rl_flag ) ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( w->scale.x * 56.0f ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( w->scale.x * 56.0f ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale.x = ew->scale.y = ew->scale.z = 1.0f ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	ew->timer0 = 26 ;
}

/*--------------------------------------------------------------*/
/*			Gone at its time, once his Reppuken is out or once	*/
/*			he is hit											*/
/*--------------------------------------------------------------*/
static void type01_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL29_LOCAL *lw = PL29_LW( w ) ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	shell_char_move( ew ) ;
	if( lw->reppu_flag == 1 || -- ew->timer0 == 0 || w->damage_flag ){
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
	}
}

/*==============================================================*/
/*			The short piece, by step							*/
/*==============================================================*/
static void flash_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type02_int,
		type02_mov,
		pshl29_die,
		pshl29_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			12 before him, at his size; its picture by its		*/
/*			number and his strength								*/
/*--------------------------------------------------------------*/
static void type02_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->disp_flag = 1 ;
	ew->pl_adrs = w->pl_adrs ;
	ew->vitality = ew->vital_old = 0 ;
	pshl_tbl_set( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	if( !ew->sub_type ) shell_char_set( ew, tbl, ew->atck_level + 4 ) ;
	else shell_char_set( ew, tbl, ew->atck_level + 7 ) ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	if( !w->rl_flag ) ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( w->scale.x * 12.0f ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( w->scale.x * 12.0f ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	ew->timer0 = 4 ;
}

/*--------------------------------------------------------------*/
/*			Gone after five frames, as the Shine Knuckle's last	*/
/*			part starts or once he leaves its wait (his step 8)	*/
/*--------------------------------------------------------------*/
static void type02_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL29_LOCAL *lw = PL29_LW( w ) ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	if( lw->knuckle_end_flag ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		ew->be_flag = 2 ;
		return ;
	}
	if( ew->timer0 -- == 0 ){
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
		return ;
	}
	if( !( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 8 ) ){
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
	}
}

/*==============================================================*/
/*			The Shine Knuckle's, by step						*/
/*==============================================================*/
static void type03_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type03_int,
		type03_mov,
		pshl29_die,
		pshl29_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			12 before him, at his size; it takes 255 hits		*/
/*--------------------------------------------------------------*/
static void type03_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->disp_flag = 1 ;
	ew->pl_adrs = w->pl_adrs ;
	ew->vitality = ew->vital_old = 0 ;
	pshl_tbl_set( ew, 0 ) ;
	ew->vitality = 0xff ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	shell_char_set( ew, tbl, 10 ) ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	if( !w->rl_flag ) ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( w->scale.x * 12.0f ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( w->scale.x * 12.0f ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	ew->timer0 = 4 ;
}

/*--------------------------------------------------------------*/
/*			Kept before him while he waits (his step 8), set	*/
/*			out again after each hit; gone as the last part		*/
/*			starts or once he leaves the wait					*/
/*--------------------------------------------------------------*/
static void type03_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL29_LOCAL *lw = PL29_LW( w ) ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	if( lw->knuckle_end_flag ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		ew->be_flag = 2 ;
	}
	else if( !( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 8 ) ){
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
	}
	else if( ew->routine_1 ){
		ew->be_flag = 1 ;
		ew->vitality = 0xff ;
		ew->routine_1 = 0 ;
	}
	if( !w->rl_flag ) ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( w->scale.x * 12.0f ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( w->scale.x * 12.0f ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
}

/*==============================================================*/
/*			Its hit: its effect for the types that have one,	*/
/*			then no longer out									*/
/*==============================================================*/
static void pshl29_die( PLAYER_WORK *ew )
{
	static Sint8 ef_tbl[4] = { 1, 1, -1, -1 } ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	ew->routine_0 ++ ;
	if( ( ew->att_hit_ok || !ew->disp_flag ) && ef_tbl[ew->type] != -1 ) ef_delshl29_set( ew ) ;
	if( ew->refrect_flag ){
		em->shot_out_cnt -- ;
		if( em->shot_w == ew ) em->shot_w = 0 ;
	}
	else {
		w->shot_out_cnt -- ;
		w->shot_w = 0 ;
	}
}

/*--------------------------------------------------------------*/
static void pshl29_ers( PLAYER_WORK *ew )
{
	ew->disp_flag = 0 ;
	Push_hitck( ew ) ;
}
