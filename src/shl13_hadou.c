/* Akuma's shots: the Gou Hadouken (0), the Zankuu Hadouken from the air (1), the Shakunetsu
   (2 to 4), the Messatsu Gou Hadou (5 to 7) and the Tenma Gou Zankuu (8 to 10), the last three
   by strength; those from the air end on the floor. */
#include "player.h"
#include "ef_char.h"

static void gou_main( PLAYER_WORK *ew ) ;
static void zankuu_main( PLAYER_WORK *ew ) ;
static void shaku_main( PLAYER_WORK *ew ) ;
static void messatsu_main( PLAYER_WORK *ew ) ;
static void tenma_main( PLAYER_WORK *ew ) ;
static void gou_init( PLAYER_WORK *ew ) ;
static void zankuu_init( PLAYER_WORK *ew ) ;
static void shaku_init( PLAYER_WORK *ew ) ;
static void messatsu_init( PLAYER_WORK *ew ) ;
static void tenma_init( PLAYER_WORK *ew ) ;
static void hadou_move( PLAYER_WORK *ew ) ;
static void hadou_hit( PLAYER_WORK *ew ) ;
static void hadou_hit_0( PLAYER_WORK *ew ) ;
static void hadou_hit_1( PLAYER_WORK *ew ) ;
static void hadou_free( PLAYER_WORK *ew ) ;

/* the shots' speeds by strength */
static const Sint32 spd_tbl[4] = { 0x30000, 0x40000, 0x50000, 0x50000 } ;

/****************************************************************/
/*			A shot of Akuma's set, by type						*/
/****************************************************************/
PLAYER_WORK *shl13_hadou_set( PLAYER_WORK *w, Uint8 type )
{
	static void ( *main_tbl[] )( PLAYER_WORK *ew ) = {
		gou_main,
		zankuu_main,
		shaku_main,
		shaku_main,
		shaku_main,
		messatsu_main,
		messatsu_main,
		messatsu_main,
		tenma_main,
		tenma_main,
		tenma_main
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = shot_get( 0, W_SHOT, 0 ) ) ){
		ew->work_func = main_tbl[type] ;
		ew->type = type ;
		ew->atck_level = w->atck_level ;
		ew->master_id = w->master_id ;
		ew->orig_combo_timer = w->orig_combo_timer ;
		ew->dm_rate = w->dm_rate ;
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
static void gou_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		gou_init,
		hadou_move,
		hadou_hit,
		hadou_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) shot_free( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

static void zankuu_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		zankuu_init,
		hadou_move,
		hadou_hit,
		hadou_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) shot_free( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

static void shaku_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shaku_init,
		hadou_move,
		hadou_hit,
		hadou_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) shot_free( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

static void messatsu_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		messatsu_init,
		hadou_move,
		hadou_hit,
		hadou_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) shot_free( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

static void tenma_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		tenma_init,
		hadou_move,
		hadou_hit,
		hadou_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) shot_free( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The Gou Hadouken's first step						*/
/*==============================================================*/
static void gou_init( PLAYER_WORK *ew )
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
	pl_box_change( ew, ew->type ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, ew->atck_level ) ;
	ew->rate_x = spd_tbl[ew->atck_level] ;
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
static void zankuu_init( PLAYER_WORK *ew )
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
	pl_box_change( ew, ew->type ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, ew->atck_level + 3 ) ;
	ew->rate_x = spd_tbl2[ew->atck_level * 2] ;
	ew->rate_y = spd_tbl2[ew->atck_level * 2 + 1] ;
	if( w->rl_flag == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 58.0f * w->scale.x ) ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 58.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 54.0f * w->scale.y ) ;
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
static void shaku_init( PLAYER_WORK *ew )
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
	pl_box_change( ew, ew->type ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, ew->atck_level + 6 ) ;
	ew->rate_x = spd_tbl[ew->atck_level] ;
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
static void messatsu_init( PLAYER_WORK *ew )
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
	pl_box_change( ew, ew->type ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, ew->atck_level + 9 ) ;
	ew->rate_x = spd_tbl[ew->atck_level] ;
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
static void tenma_init( PLAYER_WORK *ew )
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
	pl_box_change( ew, ew->type ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, ew->atck_level + 12 ) ;
	ew->rate_x = spd_tbl2[ew->atck_level * 2] ;
	ew->rate_y = spd_tbl2[ew->atck_level * 2 + 1] ;
	if( w->rl_flag == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 62.0f * w->scale.x ) ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 62.0f * w->scale.x ) ;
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
static void hadou_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( pl_hitstop_ck( ew ) ) return ;
	if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->timer2 = 2 ;
			ef_char_move( ew ) ;
		}
		else if( -- ew->timer2 == 0 ){
			ew->be_flag = 1 ;
			ew->routine_0 = 1 ;
			ew->routine_1 = 0 ;
			ew->routine_2 = 0 ;
			ew->routine_3 = 0 ;
			pl_box_change( ew, ew->type ) ;
		}
		return ;
	}
	if( !scr_in_x_ck( ew ) ){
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
	ef_char_move( ew ) ;
	ew->xyz.x.l += ew->rate_x ;
	ew->xyz.y.l += ew->rate_y ;
}

/*==============================================================*/
/*			Its hit, by step									*/
/*==============================================================*/
static void hadou_hit( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		hadou_hit_0,
		hadou_hit_1
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst by type		*/
/*--------------------------------------------------------------*/
static void hadou_hit_0( PLAYER_WORK *ew )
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
	switch( ew->type ){
	default :
	case 0 :
		ef_char_set( ew, tbl, 15 ) ;
		break ;
	case 1 :
		ef_char_set( ew, tbl, 16 ) ;
		ew->scale.x *= 0.8f ;
		ew->scale.y *= 0.8f ;
		break ;
	case 2 :
	case 3 :
	case 4 :
		ef_char_set( ew, tbl, 17 ) ;
		break ;
	case 5 :
	case 6 :
	case 7 :
		ef_char_set( ew, tbl, 18 ) ;
		break ;
	case 8 :
	case 9 :
	case 10 :
		ef_char_set( ew, tbl, 19 ) ;
		break ;
	}
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void hadou_hit_1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	ef_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
static void hadou_free( PLAYER_WORK *ew )
{
	shot_free( ew ) ;
}
