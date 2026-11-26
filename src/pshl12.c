/* Terry's shots: the Power Geyser's blasts (0 to 2), each one further before him, and the Power
   Wave (6 to 8), which runs along the floor. */
#include "player.h"
#include "ef_char.h"
#include "pl12_def.h"

static void pshl12_move( PLAYER_WORK *ew ) ;
static void pshl12_00_move( PLAYER_WORK *ew ) ;
static void pshl12_00_int( PLAYER_WORK *ew ) ;
static void pshl12_00_mov( PLAYER_WORK *ew ) ;
static void pshl12_00_die( PLAYER_WORK *ew ) ;
static void pshl12_ers( PLAYER_WORK *ew ) ;
static void wave_main( PLAYER_WORK *ew ) ;
static void pshl12_08_int( PLAYER_WORK *ew ) ;
static void pshl12_08_mov( PLAYER_WORK *ew ) ;
static void pshl12_08_die( PLAYER_WORK *ew ) ;
static void pshl12_08_die0( PLAYER_WORK *ew ) ;
static void pshl12_08_die1( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A shot of Terry's set, by type						*/
/****************************************************************/
PLAYER_WORK *pshl12_00_set( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( 0, W_SHOT, 0 ) ) ){
		ew->work_func = pshl12_move ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->type = type ;
		ew->atck_level = w->atck_level ;
		ew->master_id = w->master_id ;
		ew->dm_rate = w->dm_rate ;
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
static void pshl12_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl12_00_move,
		pshl12_00_move,
		pshl12_00_move,
		pshl12_00_move,
		pshl12_00_move,
		pshl12_00_move,
		wave_main,
		wave_main,
		wave_main
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			A Power Geyser blast, by step						*/
/*==============================================================*/
static void pshl12_00_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl12_00_int,
		pshl12_00_mov,
		pshl12_00_die,
		pshl12_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before him, 40 further for each blast made, twice	*/
/*			his size; the dust it raises						*/
/*--------------------------------------------------------------*/
static void pshl12_00_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL12_LOCAL *lw = PL12_LW( w ) ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	pshl_tbl_set( ew, ew->type ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	shell_char_set( ew, tbl, ew->atck_level + 1 ) ;
	ew->rl_flag = w->rl_flag ;
	if( ew->rl_flag == 1 ) ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 48.0f * w->scale.x ) + lw->geyser_cnt * 40 ;
	else ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 48.0f * w->scale.x ) - lw->geyser_cnt * 40 ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->scale.x *= 2.0f ;
	ew->scale.y *= 2.0f ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	ef_sp_gr_hit_set( w, 0, 0 ) ;
}

/*--------------------------------------------------------------*/
/*			Till it leaves the screen, or his move is past and	*/
/*			its animation ends									*/
/*--------------------------------------------------------------*/
static void pshl12_00_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	if( !screen_lr_ck( ew ) || ( w->routine_0 != 1 && w->routine_1 != 1 ) || ew->cg_end_flag < 0 ) ew->routine_0 ++ ;
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit: on till its animation ends					*/
/*--------------------------------------------------------------*/
static void pshl12_00_die( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		w->shot_out_cnt -- ;
		w->shot_w = 0 ;
	}
	else ew->hit_end_flag = 1 ;
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
static void pshl12_ers( PLAYER_WORK *ew )
{
	Push_hitck( ew ) ;
}

/*==============================================================*/
/*			The Power Wave, by step								*/
/*==============================================================*/
static void wave_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl12_08_int,
		pshl12_08_mov,
		pshl12_08_die,
		pshl12_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before him, its speed by strength					*/
/*--------------------------------------------------------------*/
static void pshl12_08_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
	ew->repel_ok = 1 ;
	pshl_tbl_set( ew, ew->type ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	shell_char_set( ew, tbl, ew->atck_level + 7 ) ;
	ew->rl_flag = w->rl_flag ;
	switch( ew->atck_level ){
	case 0 :
		ew->rate_x = 0x30000 ;
		ew->rate_gx = 0 ;
		break ;
	case 1 :
		ew->rate_x = 0x40000 ;
		ew->rate_gx = 0 ;
		break ;
	case 2 :
		ew->rate_x = 0x50000 ;
		ew->rate_gx = 0 ;
		break ;
	}
	if( !ew->rl_flag ){
		ew->rate_x = -ew->rate_x ;
		ew->rate_gx = -ew->rate_gx ;
	}
	if( ew->rl_flag == 1 ) ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 57.0f * w->scale.x ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 57.0f * w->scale.x ) ;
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
/*			Its run, till it leaves the screen					*/
/*--------------------------------------------------------------*/
static void pshl12_08_mov( PLAYER_WORK *ew )
{
	if( pshl_hit_stop_ck( ew ) ) return ;
	ew->xyz.x.l += ew->rate_x ;
	if( !screen_lr_ck( ew ) ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit, by step									*/
/*--------------------------------------------------------------*/
static void pshl12_08_die( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl12_08_die0,
		pshl12_08_die1
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst				*/
/*--------------------------------------------------------------*/
static void pshl12_08_die0( PLAYER_WORK *ew )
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
	shell_char_set( ew, tbl, 12 ) ;
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void pshl12_08_die1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	shell_char_move( ew ) ;
}
