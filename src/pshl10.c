/* Kyo's shots: the Orochinagi's flame (0), which goes with him, and the flame he throws (1),
   which flies straight. */
#include "player.h"

/* this module's callers declared the animation's number signed (ef_char.h has it unsigned) */
extern void shell_char_set( PLAYER_WORK *w, Sint32 *tbl, Sint32 no ) ;

static void pshl10_00_move( PLAYER_WORK *ew ) ;
static void pshl10_01_move( PLAYER_WORK *ew ) ;
static void pshl10_00_int( PLAYER_WORK *ew ) ;
static void pshl10_01_int( PLAYER_WORK *ew ) ;
static void pshl10_00_mov( PLAYER_WORK *ew ) ;
static void pshl10_01_mov( PLAYER_WORK *ew ) ;
static void pshl10_00_die( PLAYER_WORK *ew ) ;
static void pshl10_00_die0( PLAYER_WORK *ew ) ;
static void pshl10_00_die1( PLAYER_WORK *ew ) ;
static void pshl10_01_die( PLAYER_WORK *ew ) ;
static void pshl10_01_die0( PLAYER_WORK *ew ) ;
static void pshl10_01_die1( PLAYER_WORK *ew ) ;
static void pshl10_00_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A shot of Kyo's set, by type						*/
/****************************************************************/
PLAYER_WORK *pshl10_set( PLAYER_WORK *w, Uint8 type )
{
	static void ( *main_tbl[] )( PLAYER_WORK *ew ) = {
		pshl10_00_move,
		pshl10_01_move
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( 0, W_SHOT, 0 ) ) ){
		ew->work_func = main_tbl[type] ;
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
		w->ef_w = ew ;
	}
	w->shot_w = ew ;
	return ew ;
}

/*==============================================================*/
/*			Each frame; gone once his work is another fighter's	*/
/*==============================================================*/
static void pshl10_00_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl10_00_int,
		pshl10_00_mov,
		pshl10_00_die,
		pshl10_00_ers
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

static void pshl10_01_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl10_01_int,
		pshl10_01_mov,
		pshl10_01_die,
		pshl10_00_ers
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The Orochinagi's flame: at his place, twice his		*/
/*			size, its boxes and vitality by strength			*/
/*==============================================================*/
static void pshl10_00_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->xyz = w->xyz ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->vitality = ew->atck_level ;
	pshl_tbl_set( ew, ew->type + ew->atck_level ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	if( 0 ) ew->rate_x = 0 ;	/* left out of the build */
	shell_char_set( ew, tbl, 0 ) ;
	ew->rate_x = 0 ;
	ew->rate_gx = 0 ;
	ew->rate_y = 0 ;
	ew->rate_gy = 0 ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->scale.x *= 2.0f ;
	ew->scale.y *= 2.0f ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->timer0 = 180 ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/*==============================================================*/
/*			The flame thrown: before his hands, its speed by	*/
/*			strength											*/
/*==============================================================*/
static void pshl10_01_int( PLAYER_WORK *ew )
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
	pshl_tbl_set( ew, 3 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	shell_char_set( ew, tbl, ew->atck_level + 1 ) ;
	ew->rate_x = spd_tbl[ew->atck_level] ;
	ew->rate_y = 0 ;
	if( w->rl_flag == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 48.0f * w->scale.x ) ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 48.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->scale.x *= 2.0f ;
	ew->scale.y *= 2.0f ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->timer0 = 180 ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/*==============================================================*/
/*			With him, till his move ends (damage_flag) or its	*/
/*			animation does; a pause between its hits			*/
/*==============================================================*/
static void pshl10_00_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	if( w->damage_flag ){
		ew->disp_flag = 0 ;
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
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
			pshl_tbl_set( ew, ew->atck_level + ew->type ) ;
		}
		return ;
	}
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	shell_char_move( ew ) ;
	ew->xyz.x.w.h = w->xyz.x.w.h ;
}

/*==============================================================*/
/*			Its flight, till it leaves the screen or its time	*/
/*			is up												*/
/*==============================================================*/
static void pshl10_01_mov( PLAYER_WORK *ew )
{
	if( pshl_hit_stop_ck( ew ) ) return ;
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
/*			The Orochinagi flame's hit, by step					*/
/*==============================================================*/
static void pshl10_00_die( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl10_00_die0,
		pshl10_00_die1
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			No longer out; it goes on as it was					*/
/*--------------------------------------------------------------*/
static void pshl10_00_die0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;	/* set and never read */

	ew->hit_end_flag = 1 ;
	ew->routine_1 ++ ;
	w->shot_out_cnt -- ;
	w->shot_w = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	ew->xyz.x.w.h = w->xyz.x.w.h ;
	if( ew == w->ef_w ) w->ef_w = 0 ;
}

/*--------------------------------------------------------------*/
/*			With him, till its animation ends					*/
/*--------------------------------------------------------------*/
static void pshl10_00_die1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	shell_char_move( ew ) ;
	ew->xyz.x.w.h = w->xyz.x.w.h ;
}

/*==============================================================*/
/*			The thrown flame's hit, by step						*/
/*==============================================================*/
static void pshl10_01_die( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl10_01_die0,
		pshl10_01_die1
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst				*/
/*--------------------------------------------------------------*/
static void pshl10_01_die0( PLAYER_WORK *ew )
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
	shell_char_set( ew, tbl, 3 ) ;
	if( ew == w->ef_w ) w->ef_w = 0 ;
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void pshl10_01_die1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
static void pshl10_00_ers( PLAYER_WORK *ew )
{
	Push_hitck( ew ) ;
}
