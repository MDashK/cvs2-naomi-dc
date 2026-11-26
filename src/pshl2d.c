/* Shin Gouki's shots, as Akuma's (pshl0d.c), but placed in floats and burst at twice
   his size, or 1.6 times for those from the air. */
#include "player.h"
#include "ef_char.h"

static void pshl2d_00_move( PLAYER_WORK *ew ) ;
static void pshl2d_01_move( PLAYER_WORK *ew ) ;
static void pshl2d_02_move( PLAYER_WORK *ew ) ;
static void pshl2d_05_move( PLAYER_WORK *ew ) ;
static void pshl2d_08_move( PLAYER_WORK *ew ) ;
static void pshl2d_00_int( PLAYER_WORK *ew ) ;
static void pshl2d_01_int( PLAYER_WORK *ew ) ;
static void pshl2d_02_int( PLAYER_WORK *ew ) ;
static void pshl2d_05_int( PLAYER_WORK *ew ) ;
static void pshl2d_08_int( PLAYER_WORK *ew ) ;
static void pshl2d_00_mov( PLAYER_WORK *ew ) ;
static void hadou_hit( PLAYER_WORK *ew ) ;
static void pshl2d_00_die0( PLAYER_WORK *ew ) ;
static void pshl2d_00_die1( PLAYER_WORK *ew ) ;
static void pshl2d_00_ers( PLAYER_WORK *ew ) ;

/* the shots' speeds by strength */
static const Sint32 spd_tbl[4] = { 0x30000, 0x40000, 0x50000, 0x50000 } ;

/****************************************************************/
/*			A shot of Shin Gouki's set, by type						*/
/****************************************************************/
PLAYER_WORK *pshl2d_set( PLAYER_WORK *w, Uint8 type )
{
	static void ( *main_tbl[] )( PLAYER_WORK *ew ) = {
		pshl2d_00_move,
		pshl2d_01_move,
		pshl2d_02_move,
		pshl2d_02_move,
		pshl2d_02_move,
		pshl2d_05_move,
		pshl2d_05_move,
		pshl2d_05_move,
		pshl2d_08_move,
		pshl2d_08_move,
		pshl2d_08_move
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( 0, W_SHOT, 0 ) ) ){
		ew->work_func = main_tbl[type] ;
		ew->type = type ;
		ew->atck_level = w->atck_level ;
		ew->dm_rate = w->dm_rate ;
		ew->master_id = w->master_id ;
		ew->orig_combo_timer = w->orig_combo_timer ;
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
/*			Each frame, by type; gone once his work is another	*/
/*			fighter's											*/
/*==============================================================*/
static void pshl2d_00_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl2d_00_int,
		pshl2d_00_mov,
		hadou_hit,
		pshl2d_00_ers
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

static void pshl2d_01_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl2d_01_int,
		pshl2d_00_mov,
		hadou_hit,
		pshl2d_00_ers
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

static void pshl2d_02_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl2d_02_int,
		pshl2d_00_mov,
		hadou_hit,
		pshl2d_00_ers
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

static void pshl2d_05_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl2d_05_int,
		pshl2d_00_mov,
		hadou_hit,
		pshl2d_00_ers
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

static void pshl2d_08_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl2d_08_int,
		pshl2d_00_mov,
		hadou_hit,
		pshl2d_00_ers
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The Gou Hadouken's first step						*/
/*==============================================================*/
static void pshl2d_00_int( PLAYER_WORK *ew )
{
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
	pshl_tbl_set( ew, ew->type ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	shell_char_set( ew, tbl, ew->atck_level ) ;
	ew->rate_x = spd_tbl[ew->atck_level] ;
	ew->rate_y = 0 ;
	if( w->rl_flag == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - 87.0f * w->scale.x ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + 87.0f * w->scale.x ;
	ew->xyz.y.w.h = w->xyz.y.w.h + 64.0f * w->scale.y ;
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
}

/*==============================================================*/
/*			The Zankuu's: down at an angle					*/
/*==============================================================*/
static void pshl2d_01_int( PLAYER_WORK *ew )
{
	static const Sint32 spd_tbl2[3 * 2] = {	/* x and y, by strength */
		0x28000, -0x30000,
		0x30000, -0x38000,
		0x38000, -0x40000
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
	ew->repel_ok = 1 ;
	ew->vitality = 0 ;
	ew->vital_old = 0 ;
	pshl_tbl_set( ew, ew->type ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	shell_char_set( ew, tbl, ew->atck_level + 3 ) ;
	ew->rate_x = spd_tbl2[ew->atck_level * 2] ;
	ew->rate_y = spd_tbl2[ew->atck_level * 2 + 1] ;
	if( w->rl_flag == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - 58.0f * w->scale.x ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + 58.0f * w->scale.x ;
	ew->xyz.y.w.h = w->xyz.y.w.h + 54.0f * w->scale.y ;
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
}

/*==============================================================*/
/*			The Shakunetsu's: its boxes by strength			*/
/*==============================================================*/
static void pshl2d_02_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
	ew->repel_ok = 1 ;
	ew->shot_one_hit = 1 ;
	ew->vitality = ew->atck_level ;
	ew->vital_old = ew->vitality ;
	pshl_tbl_set( ew, ew->type ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	shell_char_set( ew, tbl, ew->atck_level + 6 ) ;
	ew->rate_x = spd_tbl[ew->atck_level] ;
	ew->rate_y = 0 ;
	if( w->rl_flag == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - 87.0f * w->scale.x ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + 87.0f * w->scale.x ;
	ew->xyz.y.w.h = w->xyz.y.w.h + 64.0f * w->scale.y ;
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
}

/*==============================================================*/
/*			The Messatsu Gou Hadou's: its vitality by strength	*/
/*==============================================================*/
static void pshl2d_05_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->vitality = ew->atck_level * 2 + 3 ;
	ew->vital_old = ew->vitality ;
	pshl_tbl_set( ew, ew->type ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	shell_char_set( ew, tbl, ew->atck_level + 9 ) ;
	ew->rate_x = spd_tbl[ew->atck_level] ;
	ew->rate_y = 0 ;
	if( w->rl_flag == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - 87.0f * w->scale.x ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + 87.0f * w->scale.x ;
	ew->xyz.y.w.h = w->xyz.y.w.h + 64.0f * w->scale.y ;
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
}

/*==============================================================*/
/*			The Tenma Gou Zankuu's: down at an angle			*/
/*==============================================================*/
static void pshl2d_08_int( PLAYER_WORK *ew )
{
	static const Sint32 spd_tbl2[3 * 2] = {	/* x and y, by strength */
		0x50000, -0x40000,
		0x50000, -0x40000,
		0x50000, -0x40000
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->vitality = ew->atck_level * 2 + 3 ;
	ew->vital_old = ew->vitality ;
	pshl_tbl_set( ew, ew->type ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	shell_char_set( ew, tbl, ew->atck_level + 12 ) ;
	ew->rate_x = spd_tbl2[ew->atck_level * 2] ;
	ew->rate_y = spd_tbl2[ew->atck_level * 2 + 1] ;
	if( w->rl_flag == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - 62.0f * w->scale.x ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + 62.0f * w->scale.x ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 49.0f * w->scale.y ) ;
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
}

/*==============================================================*/
/*			Its flight, till it leaves the screen, its time is	*/
/*			up or it reaches the floor; a pause between its hits	*/
/*==============================================================*/
static void pshl2d_00_mov( PLAYER_WORK *ew )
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
	else if( w->ground_y > ew->xyz.y.w.h ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
		ef_se42_set( ew ) ;
	}
	shell_char_move( ew ) ;
	ew->xyz.x.l += ew->rate_x ;
	ew->xyz.y.l += ew->rate_y ;
}

/*==============================================================*/
/*			Its hit, by step									*/
/*==============================================================*/
static void hadou_hit( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl2d_00_die0,
		pshl2d_00_die1
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst by type, at	*/
/*			his size times two, or 1.6 from the air				*/
/*--------------------------------------------------------------*/
static void pshl2d_00_die0( PLAYER_WORK *ew )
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
	ew->scale = w->scale ;
	switch( ew->type ){
	default :
	case 0 :
		shell_char_set( ew, tbl, 15 ) ;
		ew->scale.x *= 2.0f ;
		ew->scale.y *= 2.0f ;
		break ;
	case 1 :
		shell_char_set( ew, tbl, 16 ) ;
		ew->scale.x *= 1.6f ;
		ew->scale.y *= 1.6f ;
		break ;
	case 2 :
	case 3 :
	case 4 :
		shell_char_set( ew, tbl, 17 ) ;
		ew->scale.x *= 2.0f ;
		ew->scale.y *= 2.0f ;
		break ;
	case 5 :
	case 6 :
	case 7 :
		shell_char_set( ew, tbl, 18 ) ;
		ew->scale.x *= 2.0f ;
		ew->scale.y *= 2.0f ;
		break ;
	case 8 :
	case 9 :
	case 10 :
		shell_char_set( ew, tbl, 19 ) ;
		ew->scale.x *= 1.6f ;
		ew->scale.y *= 1.6f ;
		break ;
	}
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void pshl2d_00_die1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
static void pshl2d_00_ers( PLAYER_WORK *ew )
{
	Push_hitck( ew ) ;
}
