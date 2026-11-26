/* Ryo's shots: the Ko-Ou Ken (0) and it from the air (1), and the Haoh Shoukou Ken (2), which
   grows as it goes and can beat shots of its own strength. */
#include "player.h"
#include "ef_char.h"

static void pshl13_00_move( PLAYER_WORK *ew ) ;
static void pshl13_00_int( PLAYER_WORK *ew ) ;
static void pshl13_00_mov( PLAYER_WORK *ew ) ;
static void pshl13_01_move( PLAYER_WORK *ew ) ;
static void pshl13_01_int( PLAYER_WORK *ew ) ;
static void pshl13_01_mov( PLAYER_WORK *ew ) ;
static void pshl13_01_die( PLAYER_WORK *ew ) ;
static void pshl13_01_die0( PLAYER_WORK *ew ) ;
static void pshl13_die( PLAYER_WORK *ew ) ;
static void pshl13_die0( PLAYER_WORK *ew ) ;
static void pshl13_die1( PLAYER_WORK *ew ) ;
static void pshl13_ers( PLAYER_WORK *ew ) ;

/* where each type starts before his hand, x and y */
static const Sint16 pos_tbl[3][2] = {
	{ 96, 64 },
	{ 56, 42 },
	{ 96, 60 }
} ;

/****************************************************************/
/*			A shot of Ryo's set, by type						*/
/****************************************************************/
PLAYER_WORK *pshl13_00_set( PLAYER_WORK *w, Uint8 type )
{
	static void ( *main_tbl[] )( PLAYER_WORK *ew ) = {
		pshl13_00_move,
		pshl13_00_move,
		pshl13_01_move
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
/*			The Ko-Ou Ken, each frame; gone once his work is	*/
/*			another fighter's									*/
/*==============================================================*/
static void pshl13_00_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl13_00_int,
		pshl13_00_mov,
		pshl13_die,
		pshl13_ers
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its first step: its picture and speed by type and	*/
/*			strength, down at an angle from the air				*/
/*--------------------------------------------------------------*/
static void pshl13_00_int( PLAYER_WORK *ew )
{
	static Sint32 spd_tbl[2 * 3][2] = {
		{ 0x30000, 0 },
		{ 0x40000, 0 },
		{ 0x50000, 0 },
		{ 0x30000, -0x18000 },
		{ 0x40000, -0x20000 },
		{ 0x50000, -0x28000 }
	} ;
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
	shell_char_set( ew, tbl, ew->atck_level + ew->type * 3 ) ;
	ew->rate_x = spd_tbl[ew->atck_level + ew->type * 3][0] ;
	ew->rate_y = spd_tbl[ew->atck_level + ew->type * 3][1] ;
	if( w->rl_flag == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( pos_tbl[ew->type][0] * w->scale.x ) ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( pos_tbl[ew->type][0] * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( pos_tbl[ew->type][1] * w->scale.y ) ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->timer0 = 100 ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/*--------------------------------------------------------------*/
/*			Its flight, till it leaves the screen, its time is	*/
/*			up or it reaches the floor; a pause between its hits	*/
/*--------------------------------------------------------------*/
static void pshl13_00_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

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
	ew->xyz.x.l += ew->rate_x ;
	ew->xyz.y.l += ew->rate_y ;
	if( !screen_lr_ck( ew ) ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else if( ew->timer0 -- <= 0 ) ew->routine_0 ++ ;
	else if( ew->xyz.y.w.h < w->ground_y ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
		ef_se42_set( ew ) ;
	}
	shell_char_move( ew ) ;
}

/*==============================================================*/
/*			The Haoh Shoukou Ken, each frame					*/
/*==============================================================*/
static void pshl13_01_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl13_01_int,
		pshl13_01_mov,
		pshl13_01_die,
		pshl13_ers
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its first step: its vitality, picture, speed and	*/
/*			growth by strength									*/
/*--------------------------------------------------------------*/
static void pshl13_01_int( PLAYER_WORK *ew )
{
	static Sint32 spd_tbl[3][2] = {
		{ 0x48000, 0 },
		{ 0x58000, 0 },
		{ 0x68000, 0 }
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->vitality = ew->atck_level * 2 ;
	if( ew->vitality == 0 ) ew->vitality = 1 ;
	ew->vital_old = ew->vitality ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	pshl_tbl_set( ew, ew->atck_level + ew->type ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	shell_char_set( ew, tbl, ew->atck_level + 6 ) ;
	ew->rate_x = spd_tbl[ew->atck_level][0] ;
	ew->rate_y = spd_tbl[ew->atck_level][1] ;
	if( w->rl_flag == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( pos_tbl[ew->type][0] * w->scale.x ) ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( pos_tbl[ew->type][0] * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( pos_tbl[ew->type][1] * w->scale.y ) ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->scale.x *= 0.3f ;
	ew->scale.y *= 0.3f ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->timer0 = 60 ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	ew->timer1 = ew->atck_level * 2 + 7 ;
}

/*--------------------------------------------------------------*/
/*			Its flight, growing for timer1's frames, till its	*/
/*			time is up or it leaves the screen					*/
/*--------------------------------------------------------------*/
static void pshl13_01_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	if( ew->timer1 ){
		ew->timer1 -- ;
		ew->scale.x += w->scale.x * 0.1f ;
		ew->scale.y += w->scale.y * 0.1f ;
	}
	if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->timer2 = 2 ;
		}
		else {
			if( -- ew->timer2 == 0 ){
				ew->be_flag = 1 ;
				ew->routine_0 = 1 ;
				ew->routine_1 = 0 ;
				ew->routine_2 = 0 ;
				ew->routine_3 = 0 ;
				pshl_tbl_set( ew, ew->atck_level + ew->type ) ;
			}
			return ;
		}
	}
	else {
		ew->xyz.x.l += ew->rate_x ;
		if( ew->timer0 -- <= 0 ){
			ew->routine_0 ++ ;
			ew->att_hit_ok = 0 ;
			return ;
		}
		else if( !screen_lr_ck( ew ) ){
			ew->routine_0 ++ ;
			ew->disp_flag = 0 ;
			ew->att_hit_ok = 0 ;
			return ;
		}
		shell_char_move( ew ) ;
		return ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit, by step									*/
/*--------------------------------------------------------------*/
static void pshl13_01_die( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl13_01_die0,
		pshl13_die1
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			No longer out, and its burst; a sound when it was	*/
/*			beaten by another shot (att_hit_ok)					*/
/*--------------------------------------------------------------*/
static void pshl13_01_die0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_1 ++ ;
	if( ew->att_hit_ok == 1 && ew->vitality < 0 ){
		ew->att_hit_ok = 0 ;
		CpSnd_cm_vo_Req( em, 2 ) ;
	}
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
	shell_char_set( ew, tbl, 11 ) ;
}

/*==============================================================*/
/*			The Ko-Ou Ken's hit, by step						*/
/*==============================================================*/
static void pshl13_die( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl13_die0,
		pshl13_die1
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst, smaller from	*/
/*			the air												*/
/*--------------------------------------------------------------*/
static void pshl13_die0( PLAYER_WORK *ew )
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
	if( ew->type == 0 ) shell_char_set( ew, tbl, 12 ) ;
	else {
		shell_char_set( ew, tbl, 13 ) ;
		ew->scale.x *= 0.8f ;
		ew->scale.y *= 0.8f ;
	}
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void pshl13_die1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
static void pshl13_ers( PLAYER_WORK *ew )
{
	Push_hitck( ew ) ;
}

/* nothing reads it */
static const Uint8 unused_tbl[4] = { 0, 2, 255, 0 } ;
