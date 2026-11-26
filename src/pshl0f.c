/* Evil Ryu's shots: the Hadouken (0), the Shakunetsu (1), the Shinkuu Hadouken (2 to 4),
   which hits more than once, and the level 3 one (5). */
#include "player.h"
#include "ef_char.h"

static void pshl0f_00_move( PLAYER_WORK *ew ) ;
static void pshl0f_00_int( PLAYER_WORK *ew ) ;
static void pshl0f_00_mov( PLAYER_WORK *ew ) ;
static void pshl0f_00_die( PLAYER_WORK *ew ) ;
static void pshl0f_00_die0( PLAYER_WORK *ew ) ;
static void pshl0f_00_die1( PLAYER_WORK *ew ) ;
static void pshl0f_00_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A shot of Evil Ryu's set, by type					*/
/****************************************************************/
PLAYER_WORK *pshl0f_set( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( 0, W_SHOT, 0 ) ) ){
		ew->be_flag = 1 ;
		ew->work_func = pshl0f_00_move ;
		ew->type = type ;
		ew->atck_level = w->atck_level ;
		ew->orig_combo_timer = w->orig_combo_timer ;
		ew->dm_rate = w->dm_rate ;
		ew->spr_x1_flag = 0 ;
		ew->master_w = w ;
		ew->master_id = w->master_id ;
		ew->char_side = w->char_side ;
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
static void pshl0f_00_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl0f_00_int,
		pshl0f_00_mov,
		pshl0f_00_die,
		pshl0f_00_ers
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first step: its boxes, its picture and speed by	*/
/*			type and strength, and its place before his hands	*/
/*==============================================================*/
static void pshl0f_00_int( PLAYER_WORK *ew )
{
	static const Sint32 spd_tbl[3] = { 0x30000, 0x40000, 0x50000 } ;
	static const Sint32 spd_tbl2[3] = { 0x50000, 0x50000, 0x50000 } ;
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	if( ew->type == 5 ){
		ew->vitality = 4 ;
		ew->vital_old = ew->vitality ;
		ew->shell_vs_refrect = 0 ;
		ew->baigaeshi_ok = 0 ;
		ew->repel_ok = 0 ;
	}
	else if( ew->type < 2 ){
		ew->shell_vs_refrect = 1 ;
		ew->baigaeshi_ok = 1 ;
		ew->repel_ok = 1 ;
	}
	else {
		ew->vitality = ew->atck_level + 2 ;
		ew->vital_old = ew->vitality ;
		ew->shell_vs_refrect = 0 ;
		ew->baigaeshi_ok = 0 ;
		ew->repel_ok = 0 ;
	}
	pshl_tbl_set( ew, ew->type ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	if( ew->type == 5 ) shell_char_set( ew, tbl, 10 ) ;
	else if( ew->type == 0 ) shell_char_set( ew, tbl, ew->atck_level ) ;
	else if( ew->type == 1 ) shell_char_set( ew, tbl, ew->atck_level + 3 ) ;
	else shell_char_set( ew, tbl, 6 ) ;
	if( ew->type == 5 ) ew->rate_x = 0x80000 ;
	else if( ew->type < 2 ) ew->rate_x = spd_tbl[ew->atck_level] ;
	else ew->rate_x = spd_tbl2[ew->atck_level] ;
	ew->rate_y = 0 ;
	if( w->rl_flag == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 87.0f * w->scale.x ) ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 87.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 64.0f * w->scale.y ) ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	ew->rl_flag = w->rl_flag ;
	ew->timer0 = 180 ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
}

/*==============================================================*/
/*			Its flight, till it leaves the screen or its time	*/
/*			is up; a pause between its hits						*/
/*==============================================================*/
static void pshl0f_00_mov( PLAYER_WORK *ew )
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
			pshl_tbl_set( ew, ew->type ) ;
		}
		return ;
	}
	if( !screen_lr_ck( ew ) ){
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
	shell_char_move( ew ) ;
	ew->xyz.x.l += ew->rate_x ;
}

/*==============================================================*/
/*			Its hit, by step									*/
/*==============================================================*/
static void pshl0f_00_die( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl0f_00_die0,
		pshl0f_00_die1
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst by type		*/
/*--------------------------------------------------------------*/
static void pshl0f_00_die0( PLAYER_WORK *ew )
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
	if( ew->type == 0 ) shell_char_set( ew, tbl, 7 ) ;
	else if( ew->type == 1 ) shell_char_set( ew, tbl, 8 ) ;
	else if( ew->type == 5 ) shell_char_set( ew, tbl, 11 ) ;
	else shell_char_set( ew, tbl, 9 ) ;
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void pshl0f_00_die1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
static void pshl0f_00_ers( PLAYER_WORK *ew )
{
	Push_hitck( ew ) ;
}
