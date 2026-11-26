/* Geese's shots: the Shippuken (0), down from the air, the Reppuken (1) along the floor, the
   gust at his hand as he throws it (2), the Raging Storm's blast (3) and a blast no move
   throws (4). In his entrance (sub_type 1) the Reppuken shakes the screen at the opponent's
   place and tells him so (his timer1). */
#include "player.h"
#include "ef_char.h"
#include "pl16_def.h"

static void pshl16_move( PLAYER_WORK *ew ) ;
static void shippu_main( PLAYER_WORK *ew ) ;
static void type00_int( PLAYER_WORK *ew ) ;
static void type00_mov( PLAYER_WORK *ew ) ;
static void type01_move( PLAYER_WORK *ew ) ;
static void type01_int( PLAYER_WORK *ew ) ;
static void type01_mov( PLAYER_WORK *ew ) ;
static void reppu_hit( PLAYER_WORK *ew ) ;
static void type01_die0( PLAYER_WORK *ew ) ;
static void type01_die1( PLAYER_WORK *ew ) ;
static void type02_move( PLAYER_WORK *ew ) ;
static void type02_int( PLAYER_WORK *ew ) ;
static void type02_mov( PLAYER_WORK *ew ) ;
static void type03_move( PLAYER_WORK *ew ) ;
static void type03_int( PLAYER_WORK *ew ) ;
static void type03_mov( PLAYER_WORK *ew ) ;
static void type04_move( PLAYER_WORK *ew ) ;
static void type04_int( PLAYER_WORK *ew ) ;
static void type04_mov( PLAYER_WORK *ew ) ;
static void pshl16_die( PLAYER_WORK *ew ) ;
static void pshl16_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A shot of Geese's set, by type						*/
/****************************************************************/
PLAYER_WORK *pshl16_set( PLAYER_WORK *w, Uint8 type, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( 0, W_SHOT, 0 ) ) ){
		ew->work_func = pshl16_move ;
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
		ew->be_flag = 1 ;
		ew->prio = 2 ;
		w->shot_out_cnt ++ ;
	}
	w->shot_w = ew ;
	return ew ;
}

/*==============================================================*/
/*			Each frame, by type; gone once his work is another	*/
/*			fighter's											*/
/*==============================================================*/
static void pshl16_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shippu_main,
		type01_move,
		type02_move,
		type03_move,
		type04_move
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			The Shippuken, by step								*/
/*==============================================================*/
static void shippu_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type00_int,
		type00_mov,
		reppu_hit,
		pshl16_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before him, down at a slant by strength				*/
/*--------------------------------------------------------------*/
static void type00_int( PLAYER_WORK *ew )
{
	static Sint32 spd_tbl[6] = {
		-0x28000, -0x30000,
		-0x30000, -0x38000,
		-0x38000, -0x40000
	} ;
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
	shell_char_set( ew, tbl, w->atck_level ) ;
	ew->rl_flag = w->rl_flag ;
	ew->rate_x = spd_tbl[ew->atck_level * 2] ;
	ew->rate_gx = 0 ;
	ew->rate_y = spd_tbl[ew->atck_level * 2 + 1] ;
	ew->rate_gy = 0 ;
	if( ew->rl_flag ){
		ew->rate_x = -ew->rate_x ;
		ew->rate_gx = -ew->rate_gx ;
	}
	if( !w->rl_flag ) ew->xyz.x.w.h = w->xyz.x.w.h - 89.0f * w->scale.x ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + 89.0f * w->scale.x ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 54.0f * w->scale.y ) ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/*--------------------------------------------------------------*/
/*			Its flight, till it leaves the screen or reaches	*/
/*			the floor											*/
/*--------------------------------------------------------------*/
static void type00_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	pl_rate_add( ew ) ;
	shell_char_move( ew ) ;
	if( !screen_lr_ck( ew ) ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		ew->be_flag = 2 ;
	}
	else if( ew->xyz.y.w.h <= w->ground_y ){
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
		ef_se42_set( ew ) ;
	}
}

/*==============================================================*/
/*			The Reppuken, by step								*/
/*==============================================================*/
static void type01_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type01_int,
		type01_mov,
		reppu_hit,
		pshl16_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before him on the floor, its speed by strength		*/
/*--------------------------------------------------------------*/
static void type01_int( PLAYER_WORK *ew )
{
	static Sint32 spd_tbl[3] = { -0x40000, -0x50000, -0x60000 } ;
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
	shell_char_set( ew, tbl, w->atck_level + 3 ) ;
	ew->rl_flag = w->rl_flag ;
	ew->rate_x = spd_tbl[ew->atck_level] ;
	ew->rate_gx = 0 ;
	if( ew->rl_flag ){
		ew->rate_x = -ew->rate_x ;
		ew->rate_gx = -ew->rate_gx ;
	}
	if( !ew->rl_flag ) ew->xyz.x.w.h = w->xyz.x.w.h - 56.0f * w->scale.x ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + 56.0f * w->scale.x ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/*--------------------------------------------------------------*/
/*			Its run, till it leaves the screen; in his			*/
/*			entrance, till it passes the opponent's place		*/
/*--------------------------------------------------------------*/
static void type01_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;
	Uint8 past ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	pl_rate_add_x( ew ) ;
	shell_char_move( ew ) ;
	if( !screen_lr_ck( ew ) ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		ew->be_flag = 2 ;
	}
	else if( ew->sub_type == 1 ){
		past = 0 ;
		if( !w->pl_index ){
			if( pl_start_pos[em->pl_index].x.l < ew->xyz.x.l ) past = 1 ;
		}
		else if( pl_start_pos[em->pl_index].x.l > ew->xyz.x.l ) past = 1 ;
		if( past ){
			ew->routine_0 ++ ;
			quake_set( 3 ) ;
			w->timer1 = 1 ;
		}
	}
}

/*--------------------------------------------------------------*/
/*			Its hit, by step									*/
/*--------------------------------------------------------------*/
static void reppu_hit( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type01_die0,
		type01_die1
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst				*/
/*--------------------------------------------------------------*/
static void type01_die0( PLAYER_WORK *ew )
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
	if( ew->type == 0 ){
		shell_char_set( ew, tbl, 14 ) ;
		ew->scale.x *= 0.8f ;
		ew->scale.y *= 0.8f ;
	}
	else shell_char_set( ew, tbl, 13 ) ;
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void type01_die1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	shell_char_move( ew ) ;
}

/*==============================================================*/
/*			The gust at his hand, by step						*/
/*==============================================================*/
static void type02_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type02_int,
		type02_mov,
		reppu_hit,
		pshl16_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
static void type02_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	pshl_tbl_set( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	shell_char_set( ew, tbl, 6 ) ;
	ew->rl_flag = w->rl_flag ;
	ew->rate_x = 0 ;
	ew->rate_gx = 0 ;
	ew->rate_y = 0 ;
	ew->rate_gy = 0 ;
	if( !ew->rl_flag ) ew->xyz.x.w.h = w->xyz.x.w.h - 56.0f * w->scale.x ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + 56.0f * w->scale.x ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/*--------------------------------------------------------------*/
/*			Till the Reppuken is thrown or his move is past		*/
/*--------------------------------------------------------------*/
static void type02_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	shell_char_move( ew ) ;
	if( PL16_LW( w )->reppu_flag ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		ew->be_flag = 2 ;
	}
	else switch( ew->sub_type ){
	case 0 :
		if( w->routine_0 != 1 || w->routine_1 || w->routine_2 != 7 ){
			ew->routine_0 ++ ;
			ew->be_flag = 2 ;
		}
		break ;
	case 1 :
		if( w->routine_0 != 1 || w->routine_1 != 7 ) ew->routine_0 ++ ;
		break ;
	}
}

/*==============================================================*/
/*			The Raging Storm's blast, by step					*/
/*==============================================================*/
static void type03_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type03_int,
		type03_mov,
		pshl16_die,
		pshl16_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At him, unbeatable									*/
/*--------------------------------------------------------------*/
static void type03_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->vitality = ew->vital_old = 0 ;
	pshl_tbl_set( ew, 0 ) ;
	ew->vitality = 255 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	shell_char_set( ew, tbl, 15 ) ;
	ew->rate_x = 0 ;
	ew->rate_gx = 0 ;
	ew->rate_y = 0 ;
	ew->rate_gy = 0 ;
	if( !w->rl_flag ) ew->xyz.x.w.h = w->xyz.x.w.h - 12.0f * w->scale.x ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + 12.0f * w->scale.x ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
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
}

/*--------------------------------------------------------------*/
/*			With him while his move (special 8) goes on, ready	*/
/*			to hit again once it has hit						*/
/*--------------------------------------------------------------*/
static void type03_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	if( PL16_LW( w )->storm_end_flag ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		ew->be_flag = 2 ;
	}
	else if( w->routine_0 != 1 || w->routine_1 || w->routine_2 != 8 ){
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
	}
	else if( ew->routine_1 ){
		ew->be_flag = 1 ;
		ew->vitality = 255 ;
		ew->routine_1 = 0 ;
	}
	if( !w->rl_flag ) ew->xyz.x.w.h = w->xyz.x.w.h - 12.0f * w->scale.x ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + 12.0f * w->scale.x ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
}

/*==============================================================*/
/*			A blast no move throws, by step						*/
/*==============================================================*/
static void type04_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type04_int,
		type04_mov,
		pshl16_die,
		pshl16_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At him for 4 frames, its picture by sub_type		*/
/*--------------------------------------------------------------*/
static void type04_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	pshl_tbl_set( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	if( !ew->sub_type ) shell_char_set( ew, tbl, ew->atck_level + 7 ) ;
	else shell_char_set( ew, tbl, ew->atck_level + 10 ) ;
	ew->rate_x = 0 ;
	ew->rate_gx = 0 ;
	ew->rate_y = 0 ;
	ew->rate_gy = 0 ;
	if( !w->rl_flag ) ew->xyz.x.w.h = w->xyz.x.w.h - 12.0f * w->scale.x ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + 12.0f * w->scale.x ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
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
	ew->timer0 = 4 ;
}

/*--------------------------------------------------------------*/
/*			Till its time is up or his move is past				*/
/*--------------------------------------------------------------*/
static void type04_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	if( PL16_LW( w )->storm_end_flag ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		ew->be_flag = 2 ;
	}
	else if( ew->timer0 -- == 0 ){
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
	}
	else if( w->routine_0 != 1 ){
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
	}
	else if( w->routine_1 ){
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
	}
	else if( w->routine_2 != 8 ){
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
	}
}

/*--------------------------------------------------------------*/
/*			Its hit: its shot no longer out						*/
/*--------------------------------------------------------------*/
static void pshl16_die( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	ew->routine_0 ++ ;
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
static void pshl16_ers( PLAYER_WORK *ew )
{
	Push_hitck( ew ) ;
}
