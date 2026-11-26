/* Haohmaru's shot: the Senpuu Retsuzan's tornado, on along the floor for three seconds or
   till it leaves the screen, its hit by what it met. */
#include "player.h"
#include "ef_char.h"

static void pshl2b_move( PLAYER_WORK *ew ) ;
static void pshl2b_00_move( PLAYER_WORK *ew ) ;
static void pshl2b_00_int( PLAYER_WORK *ew ) ;
static void pshl2b_00_mov( PLAYER_WORK *ew ) ;
static void tornado_hit( PLAYER_WORK *ew ) ;
static void pshl2b_00_die0( PLAYER_WORK *ew ) ;
static void pshl2b_00_die1( PLAYER_WORK *ew ) ;
static void pshl2b_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A shot of Haohmaru's set, by its type; the last set	*/
/*			is his shot_w										*/
/****************************************************************/
PLAYER_WORK *pshl2b_set( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( 0, W_SHOT, 0 ) ) ){
		ew->work_func = pshl2b_move ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->type = type ;
		ew->atck_level = w->atck_level ;
		ew->dm_rate = w->dm_rate ;
		ew->master_id = w->master_id ;
		ew->orig_combo_timer = w->orig_combo_timer ;
		ew->be_flag = 1 ;
		ew->prio = w->prio ;
	}
	w->shot_w = ew ;
	return ew ;
}

/*==============================================================*/
/*			A shot, by its type; gone once his work is another	*/
/*			fighter's											*/
/*==============================================================*/
static void pshl2b_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl2b_00_move
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			The tornado, by step								*/
/*==============================================================*/
static void pshl2b_00_move( register PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl2b_00_int,
		pshl2b_00_mov,
		tornado_hit,
		pshl2b_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			72 before him, its speed by his strength			*/
/*--------------------------------------------------------------*/
static void pshl2b_00_int( PLAYER_WORK *ew )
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
	ew->vitality = 0 ;
	ew->vital_old = ew->vitality ;
	pshl_tbl_set( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	shell_char_set( ew, tbl, ew->atck_level ) ;
	ew->rl_flag = w->rl_flag ;
	ew->rate_x = spd_tbl[ew->atck_level] ;
	if( w->rl_flag == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( w->scale.x * 72.0f ) ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( w->scale.x * 72.0f ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale.x = ew->scale.y = ew->scale.z = 1.0f ;
	ew->prio = 2 ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->timer0 = 180 ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	ew->dir = 0 ;
}

/*--------------------------------------------------------------*/
/*			On till its time is up or it leaves the screen		*/
/*			(dir then set); after a hit (routine_1) set out		*/
/*			again two frames later								*/
/*--------------------------------------------------------------*/
static void pshl2b_00_mov( PLAYER_WORK *ew )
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
		ew->dir = 1 ;
	}
	else if( ew->timer0 -- < 0 ){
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
static void tornado_hit( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl2b_00_die0,
		pshl2b_00_die1
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			No longer out; on a fighter (att_hit_ok 1) stood up	*/
/*			at that fighter's place with its sound, unless it	*/
/*			left the screen										*/
/*--------------------------------------------------------------*/
static void pshl2b_00_die0( PLAYER_WORK *ew )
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
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	if( ew->att_hit_ok == 1 ){
		ew->scale.y = 1.2f ;
		if( ew->refrect_flag ) ew->xyz.x.w.h = w->xyz.x.w.h ;
		else ew->xyz.x.w.h = em->xyz.x.w.h ;
		shell_char_set( ew, tbl, 3 ) ;
		if( ew->dir == 0 ) CpSnd_wk_vo_Req( ew, 42 ) ;
	}
	else shell_char_set( ew, tbl, 4 ) ;
}

/*--------------------------------------------------------------*/
/*			Its animation, till it ends							*/
/*--------------------------------------------------------------*/
static void pshl2b_00_die1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
static void pshl2b_ers( PLAYER_WORK *ew )
{
	Push_hitck( ew ) ;
}
