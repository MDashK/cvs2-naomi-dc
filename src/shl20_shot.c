/* Mai's shots: the Ka Chou Sen's fan (0), the Ryuu En Bu's flame (1) and the EX move's (5),
   which go with her, the Kagerou no Mai's flames (2, 3 and 6), and a flame no move throws (4).
   A fan or a Kagerou flame beaten by a stronger shot (att_hit_ok) bounces back. */
#include "player.h"
#include "ef_char.h"
#include "pl20_def.h"

static void shot_main( PLAYER_WORK *ew ) ;
static void kachou_main( PLAYER_WORK *ew ) ;
static void kachou_init( PLAYER_WORK *ew ) ;
static void kachou_move( PLAYER_WORK *ew ) ;
static void kachou_hit( PLAYER_WORK *ew ) ;
static void kachou_free( PLAYER_WORK *ew ) ;
static void enbu_main( PLAYER_WORK *ew ) ;
static void enbu_init( PLAYER_WORK *ew ) ;
static void enbu_move( PLAYER_WORK *ew ) ;
static void enbu_hit( PLAYER_WORK *ew ) ;
static void kagerou_main( PLAYER_WORK *ew ) ;
static void kagerou_init( PLAYER_WORK *ew ) ;
static void kagerou_move( PLAYER_WORK *ew ) ;
static void kagerou_hit( PLAYER_WORK *ew ) ;
static void kagerou2_main( PLAYER_WORK *ew ) ;
static void kagerou2_init( PLAYER_WORK *ew ) ;
static void kagerou2_move( PLAYER_WORK *ew ) ;
static void kagerou2_hit( PLAYER_WORK *ew ) ;
static void flame_main( PLAYER_WORK *ew ) ;
static void flame_init( PLAYER_WORK *ew ) ;
static void flame_move( PLAYER_WORK *ew ) ;
static void exenbu_main( PLAYER_WORK *ew ) ;
static void exenbu_init( PLAYER_WORK *ew ) ;
static void exenbu_move( PLAYER_WORK *ew ) ;
static void exenbu_hit( PLAYER_WORK *ew ) ;
static void flame_hit( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A shot of Mai's set, by type						*/
/****************************************************************/
PLAYER_WORK *shl20_shot_set( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = shot_get( 0, W_SHOT, 0 ) ) ){
		ew->work_func = shot_main ;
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
/*			Each frame, by type; gone once her work is another	*/
/*			fighter's											*/
/*==============================================================*/
static void shot_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		kachou_main,
		enbu_main,
		kagerou_main,
		kagerou_main,
		flame_main,
		exenbu_main,
		kagerou2_main
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) shot_free( ew ) ;
	else tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			The Ka Chou Sen's fan, by step						*/
/*==============================================================*/
static void kachou_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		kachou_init,
		kachou_move,
		kachou_hit,
		kachou_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before her hand, its speed by strength				*/
/*--------------------------------------------------------------*/
static void kachou_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
	ew->repel_ok = 1 ;
	pl_box_change( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, ew->atck_level ) ;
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
	ew->rate_y = 0 ;
	ew->rate_gy = 0 ;
	if( w->rl_flag == 1 ) ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 98.0f * w->scale.x ) ;
	else {
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 98.0f * w->scale.x ) ;
	}
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 62.0f * w->scale.y ) ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->att_hit_ok = 0 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
}

/*--------------------------------------------------------------*/
/*			Its flight, till it falls to the floor or leaves	*/
/*			the screen											*/
/*--------------------------------------------------------------*/
static void kachou_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( pl_hitstop_ck( ew ) ) return ;
	ew->xyz.x.l += ew->rate_x ;
	ew->rate_y += ew->rate_gy ;
	ew->xyz.y.l += ew->rate_y ;
	if( ew->xyz.y.w.h < w->ground_y || !scr_in_x_ck( ew ) ) ew->routine_0 ++ ;
	ef_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit: bounced back up when beaten, else no		*/
/*			longer out											*/
/*--------------------------------------------------------------*/
static void kachou_hit( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	if( ew->att_hit_ok ){
		ew->routine_0 = 1 ;
		ew->att_hit_ok = 0 ;
		hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
		tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
		ef_char_set( ew, tbl, 3 ) ;
		ew->rate_x = -0x20000 ;
		ew->rate_gx = 0 ;
		ew->rate_y = 0x20000 ;
		ew->rate_gy = -0x8000 ;
		if( !ew->rl_flag ) ew->rate_x = -ew->rate_x ;
	}
	else {
		if( ew->refrect_flag ){
			em->shot_out_cnt -- ;
			if( em->shot_w == ew ) em->shot_w = 0 ;
		}
		else {
			w->shot_out_cnt -- ;
			w->shot_w = 0 ;
		}
		ew->routine_0 ++ ;
	}
}

/*--------------------------------------------------------------*/
static void kachou_free( PLAYER_WORK *ew )
{
	shot_free( ew ) ;
}

/*==============================================================*/
/*			The Ryuu En Bu's flame, by step						*/
/*==============================================================*/
static void enbu_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		enbu_init,
		enbu_move,
		enbu_hit,
		kachou_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At her place, twice her size						*/
/*--------------------------------------------------------------*/
static void enbu_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	pl_box_change( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, ew->atck_level + 4 ) ;
	ew->xyz = w->xyz ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->scale.x *= 2.0f ;
	ew->scale.y *= 2.0f ;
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
/*			With her, while her move goes on and its animation	*/
/*			lasts; still while she is stopped by a hit			*/
/*--------------------------------------------------------------*/
static void enbu_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( w->hit_stop2 ) return ;
	if( pl_hitstop_ck( ew ) ) return ;
	if( !scr_in_x_ck( ew ) ) ew->routine_0 ++ ;
	else if( w->routine_2 != 7 || w->pl_sp_kind != 2 || w->damage_flag != 0 || ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	ef_char_move( ew ) ;
	ew->xyz = w->xyz ;
}

/*--------------------------------------------------------------*/
/*			Its hit: no longer out								*/
/*--------------------------------------------------------------*/
static void enbu_hit( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_0 ++ ;
	w->shot_out_cnt -- ;
}

/*==============================================================*/
/*			A Kagerou no Mai flame, by step						*/
/*==============================================================*/
static void kagerou_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		kagerou_init,
		kagerou_move,
		kagerou_hit,
		kachou_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its place and speed by which of her flames it is	*/
/*			(her unk_3c4); a trail that follows it				*/
/*--------------------------------------------------------------*/
static void kagerou_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL20_LOCAL *lw = PL20_LW( w ) ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	if( ew->atck_level == 2 ){
		ew->vitality = 1 ;
		ew->vital_old = ew->vitality ;
	}
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	pl_box_change( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	if( ew->type == 2 ) ef_char_set( ew, tbl, ew->atck_level + 7 ) ;
	else ef_char_set( ew, tbl, ew->atck_level + 10 ) ;
	if( lw->shot_no == 1 ){
		if( w->rl_flag == 1 ) ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 98.0f * w->scale.x ) ;
		else ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 98.0f * w->scale.x ) ;
		ew->rate_x = 0x60000 ;
		ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 62.0f * w->scale.y ) ;
	}
	else if( lw->shot_no == 2 ){
		if( w->rl_flag == 1 ) ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 98.0f * w->scale.x ) ;
		else ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 98.0f * w->scale.x ) ;
		ew->rate_x = 0x80000 ;
		ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 52.0f * w->scale.y ) ;
	}
	else {
		if( w->rl_flag == 1 ) ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 98.0f * w->scale.x ) ;
		else ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 98.0f * w->scale.x ) ;
		ew->rate_x = 0xa0000 ;
		ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 24.0f * w->scale.y ) ;
	}
	ew->rate_gx = 0 ;
	ew->rate_y = 0 ;
	ew->rate_gy = 0 ;
	if( !w->rl_flag ){
		ew->rate_x = -ew->rate_x ;
		ew->rate_gx = -ew->rate_gx ;
	}
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->att_hit_ok = 0 ;
	ew->timer0 = 180 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
	shl20_part_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its flight, till it falls to the floor or leaves	*/
/*			the screen; a pause between its hits				*/
/*--------------------------------------------------------------*/
static void kagerou_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( pl_hitstop_ck( ew ) ) return ;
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
				pl_box_change( ew, 0 ) ;
			}
			return ;
		}
	}
	else {
		ew->xyz.x.l += ew->rate_x ;
		ew->rate_y += ew->rate_gy ;
		ew->xyz.y.l += ew->rate_y ;
		if( ew->xyz.y.w.h < w->ground_y || !scr_in_x_ck( ew ) ) ew->routine_0 ++ ;
	}
	ef_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit: bounced back up when beaten, else no		*/
/*			longer out											*/
/*--------------------------------------------------------------*/
static void kagerou_hit( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	if( ew->att_hit_ok ){
		ew->routine_0 = 1 ;
		ew->att_hit_ok = 0 ;
		hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
		tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
		ef_char_set( ew, tbl, 3 ) ;
		ew->rate_x = -0x20000 ;
		ew->rate_gx = 0 ;
		ew->rate_y = 0x20000 ;
		ew->rate_gy = -0x8000 ;
		if( !ew->rl_flag ){
			ew->rate_x = -ew->rate_x ;
			ew->rate_gx = -ew->rate_gx ;
		}
	}
	else {
		if( ew->refrect_flag ){
			em->shot_out_cnt -- ;
			if( em->shot_w == ew ) em->shot_w = 0 ;
		}
		else {
			w->shot_out_cnt -- ;
			w->shot_w = 0 ;
		}
		ew->routine_0 ++ ;
	}
}

/*==============================================================*/
/*			The last Kagerou flame at full strength, by step	*/
/*==============================================================*/
static void kagerou2_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		kagerou2_init,
		kagerou2_move,
		kagerou2_hit,
		kachou_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Low and fast, with a trail							*/
/*--------------------------------------------------------------*/
static void kagerou2_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->vitality = 1 ;
	ew->vital_old = ew->vitality ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	pl_box_change( ew, 1 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, 12 ) ;
	if( w->rl_flag == 1 ) ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 98.0f * w->scale.x ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 98.0f * w->scale.x ) ;
	ew->rate_x = 0xa0000 ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 24.0f * w->scale.y ) ;
	ew->rate_gx = 0 ;
	ew->rate_y = 0 ;
	ew->rate_gy = 0 ;
	if( !w->rl_flag ){
		ew->rate_x = -ew->rate_x ;
		ew->rate_gx = -ew->rate_gx ;
	}
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->att_hit_ok = 0 ;
	ew->timer0 = 180 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
	shl20_part_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			As the other Kagerou flames							*/
/*--------------------------------------------------------------*/
static void kagerou2_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( pl_hitstop_ck( ew ) ) return ;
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
				pl_box_change( ew, 1 ) ;
			}
			return ;
		}
	}
	else {
		ew->xyz.x.l += ew->rate_x ;
		ew->rate_y += ew->rate_gy ;
		ew->xyz.y.l += ew->rate_y ;
		if( ew->xyz.y.w.h < w->ground_y || !scr_in_x_ck( ew ) ) ew->routine_0 ++ ;
	}
	ef_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
static void kagerou2_hit( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	if( ew->att_hit_ok ){
		ew->routine_0 = 1 ;
		ew->att_hit_ok = 0 ;
		hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
		tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
		ef_char_set( ew, tbl, 3 ) ;
		ew->rate_x = -0x20000 ;
		ew->rate_gx = 0 ;
		ew->rate_y = 0x20000 ;
		ew->rate_gy = -0x8000 ;
		if( !ew->rl_flag ){
			ew->rate_x = -ew->rate_x ;
			ew->rate_gx = -ew->rate_gx ;
		}
	}
	else {
		if( ew->refrect_flag ){
			em->shot_out_cnt -- ;
			if( em->shot_w == ew ) em->shot_w = 0 ;
		}
		else {
			w->shot_out_cnt -- ;
			w->shot_w = 0 ;
		}
		ew->routine_0 ++ ;
	}
}

/*==============================================================*/
/*			A flame with her that no move throws, by step		*/
/*==============================================================*/
static void flame_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		flame_init,
		flame_move,
		flame_hit,
		kachou_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
static void flame_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	pl_box_change( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, ew->atck_level + 13 ) ;
	ew->xyz = w->xyz ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->scale.x *= 2.0f ;
	ew->scale.y *= 2.0f ;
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
/*			With her till her move ends or its animation does	*/
/*--------------------------------------------------------------*/
static void flame_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( pl_hitstop_ck( ew ) ) return ;
	ew->xyz = w->xyz ;
	if( !scr_in_x_ck( ew ) ) ew->routine_0 ++ ;
	else if( w->damage_flag != 0 || ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	ef_char_move( ew ) ;
}

/*==============================================================*/
/*			The EX Ryuu En Bu's flame, by step					*/
/*==============================================================*/
static void exenbu_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		exenbu_init,
		exenbu_move,
		exenbu_hit,
		kachou_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
static void exenbu_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	pl_box_change( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, 5 ) ;
	ew->xyz = w->xyz ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->scale.x *= 2.0f ;
	ew->scale.y *= 2.0f ;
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
/*			With her, while her move (special 10) goes on		*/
/*--------------------------------------------------------------*/
static void exenbu_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( pl_hitstop_ck( ew ) ) return ;
	if( !scr_in_x_ck( ew ) ) ew->routine_0 ++ ;
	else if( w->routine_2 != 7 || w->pl_sp_kind != 10 || w->damage_flag != 0 || ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	ef_char_move( ew ) ;
	ew->xyz = w->xyz ;
}

/*--------------------------------------------------------------*/
static void exenbu_hit( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_0 ++ ;
	w->shot_out_cnt -- ;
}

/*--------------------------------------------------------------*/
static void flame_hit( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_0 ++ ;
	w->shot_out_cnt -- ;
}
