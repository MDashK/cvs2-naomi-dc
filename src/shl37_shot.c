/* Kyosuke's shots: the Cross Cutter's pair of cutters (0), the rising cutter (1), the cutter in the
   air (2), the level 3 super combo's (3, 4), the super combo by punches (5), the super combos by
   kicks (6) and the super combo of cutters (7). */
#include "player.h"
#include "ef_char.h"
#include "pl37_def.h"

static void cutter_main( PLAYER_WORK *ew ) ;
static void cutter_init( PLAYER_WORK *ew ) ;
static void cutter_move( PLAYER_WORK *ew ) ;
static void cutter_move_0( PLAYER_WORK *ew ) ;
static void cutter_move_1( PLAYER_WORK *ew ) ;
static void cutter_move_2( PLAYER_WORK *ew ) ;
static void cutter_hit( PLAYER_WORK *ew ) ;
static void cutter_hit_0( PLAYER_WORK *ew ) ;
static void cutter_hit_1( PLAYER_WORK *ew ) ;
static void cutter_hit_2( PLAYER_WORK *ew ) ;
static void up_main( PLAYER_WORK *ew ) ;
static void up_init( PLAYER_WORK *ew ) ;
static void up_move( PLAYER_WORK *ew ) ;
static void up_hit( PLAYER_WORK *ew ) ;
static void up_hit_0( PLAYER_WORK *ew ) ;
static void up_hit_1( PLAYER_WORK *ew ) ;
static void air_main( PLAYER_WORK *ew ) ;
static void air_init( PLAYER_WORK *ew ) ;
static void air_move( PLAYER_WORK *ew ) ;
static void air_hit( PLAYER_WORK *ew ) ;
static void air_hit_0( PLAYER_WORK *ew ) ;
static void air_hit_1( PLAYER_WORK *ew ) ;
static void sa3_main( PLAYER_WORK *ew ) ;
static void sa3_init( PLAYER_WORK *ew ) ;
static void sa3_move( PLAYER_WORK *ew ) ;
static void sa3_move_0( PLAYER_WORK *ew ) ;
static void sa3_move_1( PLAYER_WORK *ew ) ;
static void sa3_move_2( PLAYER_WORK *ew ) ;
static void sa3_move_3( PLAYER_WORK *ew ) ;
static void sa3_move_4( PLAYER_WORK *ew ) ;
static void sa3_hit( PLAYER_WORK *ew ) ;
static void sa3_hit_0( PLAYER_WORK *ew ) ;
static void sa3_hit_1( PLAYER_WORK *ew ) ;
static void sa3b_main( PLAYER_WORK *ew ) ;
static void sa3b_init( PLAYER_WORK *ew ) ;
static void sa3b_move( PLAYER_WORK *ew ) ;
static void sa3b_move_0( PLAYER_WORK *ew ) ;
static void sa3b_move_1( PLAYER_WORK *ew ) ;
static void sa3b_move_2( PLAYER_WORK *ew ) ;
static void shot_main( PLAYER_WORK *ew ) ;
static void shot_init( PLAYER_WORK *ew ) ;
static void shot_move( PLAYER_WORK *ew ) ;
static void shot_hit( PLAYER_WORK *ew ) ;
static void shot_hit_0( PLAYER_WORK *ew ) ;
static void shot_hit_1( PLAYER_WORK *ew ) ;
static void kick_main( PLAYER_WORK *ew ) ;
static void kick_init( PLAYER_WORK *ew ) ;
static void kick_move( PLAYER_WORK *ew ) ;
static void kick_hit( PLAYER_WORK *ew ) ;
static void kick_hit_0( PLAYER_WORK *ew ) ;
static void kick_hit_1( PLAYER_WORK *ew ) ;
static void sa_cutter_main( PLAYER_WORK *ew ) ;
static void sa_cutter_init( PLAYER_WORK *ew ) ;
static void sa_cutter_move( PLAYER_WORK *ew ) ;
static void sa_cutter_move_0( PLAYER_WORK *ew ) ;
static void sa_cutter_move_1( PLAYER_WORK *ew ) ;
static void sa_cutter_move_2( PLAYER_WORK *ew ) ;
static void kyo_free( PLAYER_WORK *ew ) ;

/* the cutter in the air's speeds, and the super combos by kicks' shot's, by strength */
static const Sint32 air_spd_tbl[3][2] = {
	{ 0x10000, -0x10000 },
	{ 0x14000, -0x14000 },
	{ 0x18000, -0x18000 }
} ;
static const Sint32 kick_spd_tbl[3][2] = {
	{ 0x10000, -0x10000 },
	{ 0x14000, -0x14000 },
	{ 0x18000, -0x18000 }
} ;

/****************************************************************/
/*			A shot of Kyosuke's set, by the move: the Cross		*/
/*			Cutter's are a pair, each the other's (unk_14)		*/
/****************************************************************/
PLAYER_WORK *shl37_shot_set( PLAYER_WORK *w, Uint8 type, Uint8 no )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		cutter_main,
		up_main,
		air_main,
		sa3_main,
		sa3b_main,
		shot_main,
		kick_main,
		sa_cutter_main
	} ;
	PLAYER_WORK *ew2, *ew ;
#ifdef CVS2_REV2
	Uint8 *flag = &PL37_LW( w )->upper_flag ;
#endif

	if( !type ){
		if( ( ew2 = shot_get( 0, W_SHOT, 0 ) ) ){
			ew2->work_func = tbl[type] ;
			ew2->master_w = w ;
			ew2->char_side = w->char_side ;
			ew2->pl_type = w->pl_type ;
			ew2->spr_x1_flag = 0 ;
			ew2->type = type ;
			ew2->sub_type = 0 ;
			ew2->atck_level = w->atck_level ;
			ew2->master_id = w->master_id ;
			ew2->orig_combo_timer = w->orig_combo_timer ;
			ew2->dm_rate = w->dm_rate ;
			ew2->be_flag = 1 ;
#ifdef CVS2_REV2
			*flag = 1 ;
#else
			ew2->sjump_flag = 1 ;
#endif
			ew2->prio = 2 ;
			w->shot_out_cnt ++ ;
		}
		if( ( ew = shot_get( 0, W_SHOT, 0 ) ) ){
			ew->work_func = tbl[type] ;
			ew->master_w = w ;
			ew->char_side = w->char_side ;
			ew->pl_type = w->pl_type ;
			ew->spr_x1_flag = 0 ;
			ew->type = type ;
			ew->sub_type = 1 ;
			ew->atck_level = w->atck_level ;
			ew->master_id = w->master_id ;
			ew->orig_combo_timer = w->orig_combo_timer ;
			ew->dm_rate = w->dm_rate ;
			ew->be_flag = 1 ;
#ifndef CVS2_REV2
			ew->sjump_flag = 1 ;
#endif
			ew->prio = 2 ;
			w->shot_out_cnt ++ ;
#ifndef CVS2_REV2
			ew->ef_w = ew2 ;
			ew2->ef_w = ew ;
#endif
		}
		w->shot_w = ew ;
		return ew ;
	}
	else if( ( ew = shot_get( 0, W_SHOT, 0 ) ) ){
		ew->work_func = tbl[type] ;
		ew->master_w = w ;
		ew->char_side = w->char_side ;
		ew->pl_type = w->pl_type ;
		ew->spr_x1_flag = 0 ;
		ew->type = type ;
		ew->sub_type = no ;
		ew->atck_level = w->atck_level ;
		ew->master_id = w->master_id ;
		ew->orig_combo_timer = w->orig_combo_timer ;
		ew->dm_rate = w->dm_rate ;
		ew->be_flag = 1 ;
		ew->prio = 2 ;
		w->shot_out_cnt ++ ;
	}
	w->shot_w = ew ;
	return ew ;
}

/*==============================================================*/
/*			A Cross Cutter, by step; gone once his work is		*/
/*			another fighter's									*/
/*==============================================================*/
static void cutter_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		cutter_init,
		cutter_move,
		cutter_hit,
		kyo_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) shot_free( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before him, smaller; up (sub_type 0) or down		*/
/*			(1), its speed and times by strength				*/
/*--------------------------------------------------------------*/
static void cutter_init( PLAYER_WORK *ew )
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
	if( !ew->sub_type ) ef_char_set( ew, tbl, 32 ) ;
	else ef_char_set( ew, tbl, 40 ) ;
	if( w->rl_flag == 0 ) ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 72.0f * w->scale.x ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 72.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 64.0f * w->scale.y ) ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->scale.x *= 0.6f ;
	ew->scale.y *= 0.6f ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	switch( ew->atck_level ){
	case 0 :
		ew->rate_x = 0x18000 ;
		ew->rate_y = 0x5a000 ;
		ew->rate_gy = -0x5600 ;
		ew->timer0 = 2 ;
		ew->timer1 = 8 ;
		break ;
	case 1 :
		ew->rate_x = 0x28000 ;
		ew->rate_y = 0x54000 ;
		ew->rate_gy = -0x5700 ;
		ew->timer0 = 4 ;
		ew->timer1 = 12 ;
		break ;
	case 2 :
		ew->rate_x = 0x38000 ;
		ew->rate_y = 0x48000 ;
		ew->rate_gy = -0x5800 ;
		ew->timer0 = 6 ;
		ew->timer1 = 14 ;
		break ;
	}
	ew->dir = 32 ;
	if( !ew->rl_flag ) ew->rate_x = -ew->rate_x ;
	if( ew->sub_type ){
		ew->rate_y = -ew->rate_y ;
		ew->rate_gy = -ew->rate_gy ;
	}
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/*--------------------------------------------------------------*/
/*			By step, till it leaves the screen					*/
/*--------------------------------------------------------------*/
static void cutter_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		cutter_move_0,
		cutter_move_1,
		cutter_move_2
	} ;

	if( pl_hitstop_ck( ew ) ) return ;
	tbl[ew->routine_3]( ew ) ;
	if( !scr_in_x_ck( ew ) ){
		ew->disp_flag = 0 ;
		ew->routine_0 = 2 ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
		return ;
	}
	ef_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its arc, turning by its time; at the floor it goes	*/
/*			along it, unless the other of the pair is gone		*/
/*--------------------------------------------------------------*/
static void cutter_move_0( PLAYER_WORK *ew )
{
	static Sint8 up_tbl[48] = {
		32, 32, 32, 32, 32, 32, 32, 32, 33, 33, 33, 33, 34, 34, 34, 34,
		35, 35, 35, 35, 36, 36, 36, 36, 36, 36, 36, 36, 37, 37, 37, 37,
		38, 38, 38, 38, 39, 39, 39, 39, 40, 40, 40, 40, 40, 40, 40, 40
	} ;
	static Sint8 down_tbl[48] = {
		40, 40, 40, 40, 40, 40, 40, 40, 39, 39, 39, 39, 38, 38, 38, 38,
		37, 37, 37, 37, 36, 36, 36, 36, 36, 36, 36, 36, 35, 35, 35, 35,
		34, 34, 34, 34, 33, 33, 33, 33, 32, 32, 32, 32, 32, 32, 32, 32
	} ;
	PLAYER_WORK *w = ew->master_w ;
#ifdef CVS2_REV2
	PL37_LOCAL *lw = PL37_LW( w ) ;
#endif
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->xyz.x.l += ew->rate_x ;
	ew->xyz.y.l += ew->rate_y ;
	ew->rate_y += ew->rate_gy ;
	if( ew->timer1 >= 47 ) ew->timer1 = 46 ;
	if( !ew->sub_type ){
		if( up_tbl[ew->timer1 ++] != ew->dir ){
			ew->dir = up_tbl[ew->timer1] ;
			hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
			tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
			ef_char_set( ew, tbl, ew->dir ) ;
		}
	}
	else if( down_tbl[ew->timer1 ++] != ew->dir ){
		ew->dir = down_tbl[ew->timer1] ;
		hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
		tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
		ef_char_set( ew, tbl, ew->dir ) ;
	}
	if( !ew->sub_type ){
		if( ew->xyz.y.w.h > w->ground_y + 64 ) return ;
		ew->routine_3 ++ ;
		ew->scale = w->scale ;
		ew->xyz.y.w.h = w->ground_y + ( Sint16 )( 64.0f * w->scale.y ) ;
		ew->rate_x = 0x70000 ;
		if( !ew->rl_flag ) ew->rate_x = -ew->rate_x ;
		hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
		tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
		ef_char_set( ew, tbl, ew->atck_level ) ;
	}
	else {
		if( ew->xyz.y.w.h < w->ground_y + 64 ) return ;
#ifdef CVS2_REV2
		if( !lw->upper_flag ){
#else
		if( !ew->ef_w->sjump_flag ){
#endif
			ew->routine_3 ++ ;
			ew->scale = w->scale ;
			ew->xyz.y.w.h = w->ground_y + ( Sint16 )( 64.0f * w->scale.y ) ;
			ew->rate_x = 0x70000 ;
			if( !ew->rl_flag ) ew->rate_x = -ew->rate_x ;
			hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
			tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
			ef_char_set( ew, tbl, ew->atck_level ) ;
		}
		else {
			ew->disp_flag = 0 ;
			ew->routine_0 = 2 ;
			ew->routine_1 = 0 ;
			ew->routine_2 = 0 ;
			ew->routine_3 = 0 ;
		}
	}
}

/*--------------------------------------------------------------*/
/*			Along the floor for its time						*/
/*--------------------------------------------------------------*/
static void cutter_move_1( PLAYER_WORK *ew )
{
	ew->xyz.x.l += ew->rate_x ;
	if( -- ew->timer0 == 0 ){
		ew->routine_3 ++ ;
		ew->timer0 = 6 ;
	}
}

/*--------------------------------------------------------------*/
/*			Shrinking to its end								*/
/*--------------------------------------------------------------*/
static void cutter_move_2( PLAYER_WORK *ew )
{
	ew->xyz.x.l += ew->rate_x ;
	ew->scale.x -= 0.1f ;
	ew->scale.y -= 0.1f ;
	if( -- ew->timer0 == 0 ){
		ew->routine_0 = 2 ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
}

/*--------------------------------------------------------------*/
/*			Its hit, by step									*/
/*--------------------------------------------------------------*/
static void cutter_hit( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		cutter_hit_0,
		cutter_hit_1,
		cutter_hit_2
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			No longer out: its burst where it hit, or it		*/
/*			shrinks on											*/
/*--------------------------------------------------------------*/
static void cutter_hit_0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;
#ifdef CVS2_REV2
	PL37_LOCAL *lw = PL37_LW( w ) ;
#endif
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_1 ++ ;
#ifdef CVS2_REV2
	if( !ew->sub_type ) lw->upper_flag = 0 ;
#else
	ew->sjump_flag = 0 ;
#endif
	if( ew->refrect_flag ){
		em->shot_out_cnt -- ;
		if( em->shot_w == ew ) em->shot_w = 0 ;
	}
	else {
		w->shot_out_cnt -- ;
		w->shot_w = 0 ;
	}
	if( ew->att_hit_ok ){
		ew->routine_1 = 2 ;
		ew->disp_flag = 1 ;
		hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
		tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
		ef_char_set( ew, tbl, 22 ) ;
	}
	else {
		ew->timer0 = 4 ;
		ew->disp_flag = 1 ;
		ew->xyz.x.l += ew->rate_x ;
	}
}

/*--------------------------------------------------------------*/
/*			Shrinking for its time								*/
/*--------------------------------------------------------------*/
static void cutter_hit_1( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	ew->scale.x -= 0.1f ;
	ew->scale.y -= 0.1f ;
	if( -- ew->timer0 == 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->disp_flag = 0 ;
	}
	ew->xyz.x.l += ew->rate_x ;
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void cutter_hit_2( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			The rising cutter, by step							*/
/*==============================================================*/
static void up_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		up_init,
		up_move,
		up_hit,
		kyo_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) shot_free( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before him by strength, at his feet					*/
/*--------------------------------------------------------------*/
static void up_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	pl_box_change( ew, 0 ) ;
	switch( ew->atck_level ){
	case 0 :
		ew->xyz.x.l = 0x400000 ;
		break ;
	case 1 :
		ew->xyz.x.l = 0x500000 ;
		break ;
	case 2 :
		ew->xyz.x.l = 0x600000 ;
		break ;
	}
	if( w->rl_flag == 0 ) ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( ew->xyz.x.w.h * w->scale.x ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( ew->xyz.x.w.h * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, ew->atck_level + 6 ) ;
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
/*			Till its animation ends								*/
/*--------------------------------------------------------------*/
static void up_move( PLAYER_WORK *ew )
{
	if( pl_hitstop_ck( ew ) ) return ;
	if( !scr_in_x_ck( ew ) ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
}

/*--------------------------------------------------------------*/
/*			Its hit, by step									*/
/*--------------------------------------------------------------*/
static void up_hit( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		up_hit_0,
		up_hit_1
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			No longer out										*/
/*--------------------------------------------------------------*/
static void up_hit_0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	ew->routine_1 ++ ;
	if( ew->refrect_flag ){
		em->shot_out_cnt -- ;
		if( em->shot_w == ew ) em->shot_w = 0 ;
	}
	else {
		w->shot_out_cnt -- ;
		w->shot_w = 0 ;
	}
	ef_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Till its animation ends								*/
/*--------------------------------------------------------------*/
static void up_hit_1( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			The cutter in the air, by step						*/
/*==============================================================*/
static void air_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		air_init,
		air_move,
		air_hit,
		kyo_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) shot_free( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At him, down and on by strength						*/
/*--------------------------------------------------------------*/
static void air_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	pl_box_change( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, ew->atck_level + 3 ) ;
	ew->rate_x = air_spd_tbl[ew->atck_level][0] ;
	ew->rate_y = air_spd_tbl[ew->atck_level][1] ;
	ew->xyz = w->xyz ;
	if( w->rl_flag == 0 ) ew->rate_x = -ew->rate_x ;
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
/*			Its flight till the floor, the screen's edge or		*/
/*			its animation's end									*/
/*--------------------------------------------------------------*/
static void air_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( pl_hitstop_ck( ew ) ) return ;
	ew->xyz.x.l += ew->rate_x ;
	ew->xyz.y.l += ew->rate_y ;
	if( ew->xyz.y.w.h < w->ground_y ) ew->disp_flag = 0 ;
	else if( !scr_in_x_ck( ew ) ) ew->disp_flag = 0 ;
	else {
		ef_char_move( ew ) ;
		if( ew->cg_end_flag >= 0 ) return ;
	}
	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	ew->routine_2 = 0 ;
	ew->routine_3 = 0 ;
}

/*--------------------------------------------------------------*/
/*			Its hit, by step									*/
/*--------------------------------------------------------------*/
static void air_hit( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		air_hit_0,
		air_hit_1
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			No longer out										*/
/*--------------------------------------------------------------*/
static void air_hit_0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	ew->routine_1 ++ ;
	if( ew->refrect_flag ){
		em->shot_out_cnt -- ;
		if( em->shot_w == ew ) em->shot_w = 0 ;
	}
	else {
		w->shot_out_cnt -- ;
		w->shot_w = 0 ;
	}
	ef_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Till its animation ends								*/
/*--------------------------------------------------------------*/
static void air_hit_1( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			The level 3 super combo's first blow, by step		*/
/*==============================================================*/
static void sa3_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		sa3_init,
		sa3_move,
		sa3_hit,
		kyo_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) shot_free( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Far behind the opponent, facing him					*/
/*--------------------------------------------------------------*/
static void sa3_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
	ew->repel_ok = 1 ;
	ew->vitality = 0 ;
	ew->vital_old = ew->vitality ;
	ew->shot_keep_flag = 1 ;
	pl_box_change( ew, 0 ) ;
	if( w->rl_flag == 0 ) ew->xyz.x.w.h = em->xyz.x.w.h - ( Sint16 )( 400.0f * w->scale.x ) ;
	else ew->xyz.x.w.h = em->xyz.x.w.h + ( Sint16 )( 400.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, 14 ) ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ^ 1 ;
	ew->disp_flag = 1 ;
	ew->timer0 = 26 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
}

/*--------------------------------------------------------------*/
/*			By step												*/
/*--------------------------------------------------------------*/
static void sa3_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		sa3_move_0,
		sa3_move_1,
		sa3_move_2,
		sa3_move_3,
		sa3_move_4
	} ;

	tbl[ew->routine_3]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			In from the screen's edge for its time				*/
/*--------------------------------------------------------------*/
static void sa3_move_0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( -- ew->timer0 == 0 ){
		ew->routine_3 ++ ;
		ew->timer0 = 0 ;
		ew->att_hit_ok = 0 ;
		ef_char_move( ew ) ;
	}
	else {
		ew->xyz.x.l = scr_work.center_x.l ;
		if( w->rl_flag == 0 ) ew->xyz.x.l -= ( ew->timer0 << 20 ) + 0x900000 ;
		else ew->xyz.x.l += ( ew->timer0 << 20 ) + 0x900000 ;
	}
}

/*--------------------------------------------------------------*/
/*			Its blow: the opponent it catches held before it	*/
/*--------------------------------------------------------------*/
static void sa3_move_1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	ef_char_move( ew ) ;
	if( ew->att_hit_ok ){
		em->rl_flag = w->rl_flag ;
		w->dm_rl_keep = 1 ;
	}
	if( !ew->cg_adrs->atck_no ){
		ew->be_flag = 1 ;
		ew->hit_end_flag = 0 ;
	}
	if( !ew->timer0 && ew->att_hit_ok ){
		em->xyz.x.l = ew->xyz.x.l ;
		ew->timer0 ++ ;
		if( ew->rl_flag ) em->xyz.x.w.h += ( Sint16 )( 64.0f * w->scale.x ) ;
		else em->xyz.x.w.h -= ( Sint16 )( 64.0f * w->scale.x ) ;
	}
	if( ew->cg_type ){
		ew->routine_3 ++ ;
		ew->rate_x = 0x10000 ;
		ew->timer0 = 3 ;
		ew->cg_type = 0 ;
		if( !ew->rl_flag ) ew->rate_x = -ew->rate_x ;
	}
}

/*--------------------------------------------------------------*/
/*			On a little, three times							*/
/*--------------------------------------------------------------*/
static void sa3_move_2( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ef_char_move( ew ) ;
	ew->xyz.x.l += ew->rate_x ;
	if( !ew->cg_adrs->atck_no ){
		ew->be_flag = 1 ;
		ew->hit_end_flag = 0 ;
	}
	if( ew->cg_type ){
		ew->cg_type = 0 ;
		if( -- ew->timer0 == 0 ){
			ew->routine_3 ++ ;
			ew->rate_x = 0x40000 ;
			if( ew->rl_flag ) ew->rate_x = -ew->rate_x ;
			hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
			tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
			ef_char_set( ew, tbl, 15 ) ;
		}
	}
}

/*--------------------------------------------------------------*/
/*			Back, till its animation ends						*/
/*--------------------------------------------------------------*/
static void sa3_move_3( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	if( ew->cg_type ) ew->xyz.x.l += ew->rate_x ;
	if( !ew->cg_adrs->atck_no ){
		ew->be_flag = 1 ;
		ew->hit_end_flag = 0 ;
	}
	if( ew->cg_end_flag < 0 ){
		ew->routine_3 ++ ;
		ew->timer0 = 30 ;
		ew->rate_x = 0x80000 ;
		if( ew->rl_flag ) ew->rate_x = -ew->rate_x ;
	}
}

/*--------------------------------------------------------------*/
/*			Away for its time									*/
/*--------------------------------------------------------------*/
static void sa3_move_4( PLAYER_WORK *ew )
{
	ew->xyz.x.l += ew->rate_x ;
	if( -- ew->timer0 == 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_3 = 0 ;
		ew->disp_flag = 0 ;
	}
}

/*--------------------------------------------------------------*/
/*			Its hit, by step									*/
/*--------------------------------------------------------------*/
static void sa3_hit( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		sa3_hit_0,
		sa3_hit_1
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			No longer out										*/
/*--------------------------------------------------------------*/
static void sa3_hit_0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	ew->routine_1 ++ ;
	if( ew->refrect_flag ){
		em->shot_out_cnt -- ;
		if( em->shot_w == ew ) em->shot_w = 0 ;
	}
	else {
		w->shot_out_cnt -- ;
		w->shot_w = 0 ;
	}
	ef_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Till its animation ends								*/
/*--------------------------------------------------------------*/
static void sa3_hit_1( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			The level 3 super combo's second blow, by step		*/
/*==============================================================*/
static void sa3b_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		sa3b_init,
		sa3b_move,
		sa3_hit,
		kyo_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) shot_free( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Far before the opponent, facing him					*/
/*--------------------------------------------------------------*/
static void sa3b_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
	ew->repel_ok = 1 ;
	ew->vitality = 0 ;
	ew->vital_old = ew->vitality ;
	ew->shot_keep_flag = 1 ;
	pl_box_change( ew, 0 ) ;
	if( w->rl_flag == 0 ) ew->xyz.x.w.h = em->xyz.x.w.h + ( Sint16 )( 384.0f * w->scale.x ) ;
	else ew->xyz.x.w.h = em->xyz.x.w.h - ( Sint16 )( 384.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, 13 ) ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ^ 1 ;
	ew->disp_flag = 1 ;
	ew->timer0 = 40 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
}

/*--------------------------------------------------------------*/
/*			By step												*/
/*--------------------------------------------------------------*/
static void sa3b_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		sa3b_move_0,
		sa3b_move_1,
		sa3b_move_2
	} ;

	tbl[ew->routine_3]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			In to the opponent for its time					*/
/*--------------------------------------------------------------*/
static void sa3b_move_0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( -- ew->timer0 == 0 ){
		ew->routine_3 ++ ;
		ew->timer0 = 0 ;
		ew->att_hit_ok = 0 ;
		ef_char_move( ew ) ;
	}
	else {
		ew->xyz.x.w.h = em->xyz.x.w.h ;
		if( w->rl_flag == 0 ) ew->xyz.x.w.h += ( Sint16 )( ( ew->timer0 * 10 + 64 ) * w->scale.x ) ;
		else ew->xyz.x.w.h -= ( Sint16 )( ( ew->timer0 * 10 + 64 ) * w->scale.x ) ;
	}
}

/*--------------------------------------------------------------*/
/*			Its blows: the opponent it catches held before it,	*/
/*			itself moved at its frames							*/
/*--------------------------------------------------------------*/
static void sa3b_move_1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;
	Sint16 pos_tbl[13] = { 0, 3, 4, 15, -15, -22, -19, -2, -11, -5, 26, 8, 16 } ;

	ef_char_move( ew ) ;
	if( ew->att_hit_ok ){
		em->rl_flag = w->rl_flag ^ 1 ;
		w->dm_rl_keep = 1 ;
	}
	if( !ew->cg_adrs->atck_no ){
		ew->be_flag = 1 ;
		ew->hit_end_flag = 0 ;
	}
	if( !ew->timer0 && ew->att_hit_ok ){
		em->xyz.x.l = ew->xyz.x.l ;
		ew->timer0 ++ ;
		if( ew->rl_flag == 0 ) em->xyz.x.w.h += ( Sint16 )( 80.0f * w->scale.x ) ;
		else em->xyz.x.w.h -= ( Sint16 )( 80.0f * w->scale.x ) ;
	}
	if( ew->cg_prm ){
		if( ew->rl_flag == 0 ) ew->xyz.x.w.h += pos_tbl[ew->cg_prm] ;
		else ew->xyz.x.w.h -= pos_tbl[ew->cg_prm] ;
		ew->cg_prm = 0 ;
	}
	if( ew->cg_end_flag < 0 ){
		ew->routine_3 ++ ;
		ew->timer0 = 30 ;
		ew->rate_x = 0x80000 ;
		if( !ew->rl_flag ) ew->rate_x = -ew->rate_x ;
	}
}

/*--------------------------------------------------------------*/
/*			Away for its time									*/
/*--------------------------------------------------------------*/
static void sa3b_move_2( PLAYER_WORK *ew )
{
	ew->xyz.x.l += ew->rate_x ;
	if( -- ew->timer0 == 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_3 = 0 ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			The super combo by punches' shot, by step			*/
/*==============================================================*/
static void shot_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shot_init,
		shot_move,
		shot_hit,
		kyo_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) shot_free( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before him, its vitality and time by strength		*/
/*--------------------------------------------------------------*/
static void shot_init( PLAYER_WORK *ew )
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
	pl_box_change( ew, 1 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, ew->atck_level + 9 ) ;
	switch( ew->atck_level ){
	case 0 :
		ew->xyz.x.l = 0x500000 ;
		ew->timer0 = 40 ;
		break ;
	case 1 :
		ew->xyz.x.l = 0x500000 ;
		ew->timer0 = 60 ;
		break ;
	case 2 :
		ew->xyz.x.l = 0x500000 ;
		ew->timer0 = 80 ;
		break ;
	}
	if( w->rl_flag == 0 ) ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( ew->xyz.x.w.h * w->scale.x ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( ew->xyz.x.w.h * w->scale.x ) ;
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
/*			Held till its time ends or he lands, a pause		*/
/*			between its hits									*/
/*--------------------------------------------------------------*/
static void shot_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( pl_hitstop_ck( ew ) ) return ;
	if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->timer2 = 8 ;
			ef_char_move( ew ) ;
		}
		else if( -- ew->timer2 == 0 ){
			ew->be_flag = 1 ;
			ew->routine_0 = 1 ;
			ew->routine_1 = 0 ;
			ew->routine_2 = 0 ;
			ew->routine_3 = 0 ;
			pl_box_change( ew, 1 ) ;
		}
		return ;
	}
	if( !scr_in_x_ck( ew ) ) goto end ;
	ef_char_move( ew ) ;
	if( -- ew->timer0 != 0 && w->jump_flag == 0 ) return ;
end :
	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	ew->routine_2 = 0 ;
	ew->routine_3 = 0 ;
}

/*--------------------------------------------------------------*/
/*			Its hit, by step									*/
/*--------------------------------------------------------------*/
static void shot_hit( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shot_hit_0,
		shot_hit_1
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			No longer out, and its end							*/
/*--------------------------------------------------------------*/
static void shot_hit_0( PLAYER_WORK *ew )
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
	ef_char_set( ew, tbl, 12 ) ;
}

/*--------------------------------------------------------------*/
/*			Till its animation ends								*/
/*--------------------------------------------------------------*/
static void shot_hit_1( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			The super combos by kicks' shot, by step			*/
/*==============================================================*/
static void kick_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		kick_init,
		kick_move,
		kick_hit,
		kyo_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) shot_free( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At him, down and on by strength, with a vitality	*/
/*--------------------------------------------------------------*/
static void kick_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->vitality = ew->atck_level + 3 ;
	ew->vital_old = ew->vitality ;
	pl_box_change( ew, 1 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, ew->atck_level + 16 ) ;
	ew->rate_x = kick_spd_tbl[ew->atck_level][0] ;
	ew->rate_y = kick_spd_tbl[ew->atck_level][1] ;
	ew->xyz = w->xyz ;
	if( !w->rl_flag ) ew->rate_x = -ew->rate_x ;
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
/*			Its flight till the floor, the screen's edge or		*/
/*			its animation's end, a pause between its hits		*/
/*--------------------------------------------------------------*/
static void kick_move( PLAYER_WORK *ew )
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
			pl_box_change( ew, 1 ) ;
		}
		return ;
	}
	ew->xyz.x.l += ew->rate_x ;
	ew->xyz.y.l += ew->rate_y ;
	if( ew->xyz.y.w.h < w->ground_y ) ew->disp_flag = 0 ;
	else if( !scr_in_x_ck( ew ) ) ew->disp_flag = 0 ;
	else {
		ef_char_move( ew ) ;
		if( ew->cg_end_flag >= 0 ) return ;
	}
	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	ew->routine_2 = 0 ;
	ew->routine_3 = 0 ;
}

/*--------------------------------------------------------------*/
/*			Its hit, by step									*/
/*--------------------------------------------------------------*/
static void kick_hit( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		kick_hit_0,
		kick_hit_1
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			No longer out										*/
/*--------------------------------------------------------------*/
static void kick_hit_0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	ew->routine_1 ++ ;
	if( ew->refrect_flag ){
		em->shot_out_cnt -- ;
		if( em->shot_w == ew ) em->shot_w = 0 ;
	}
	else {
		w->shot_out_cnt -- ;
		w->shot_w = 0 ;
	}
	ef_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Till its animation ends								*/
/*--------------------------------------------------------------*/
static void kick_hit_1( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			A cutter of the super combo of cutters, by step		*/
/*==============================================================*/
static void sa_cutter_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		sa_cutter_init,
		sa_cutter_move,
		cutter_hit,
		kyo_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) shot_free( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before him, smaller, fanned out by its number		*/
/*			(sub_type) among the four to six of its strength	*/
/*--------------------------------------------------------------*/
static void sa_cutter_init( PLAYER_WORK *ew )
{
	static Sint32 spd0_tbl[4][2] = {
		{ 0x60000, -0x6000 }, { 0x20000, -0x2000 }, { -0x20000, 0x2000 }, { -0x60000, 0x6000 }
	} ;
	static Sint32 spd1_tbl[5][2] = {
		{ 0x60000, -0x6000 }, { 0x30000, -0x3000 }, { 0, 0 }, { -0x30000, 0x3000 }, { -0x60000, 0x6000 }
	} ;
	static Sint32 spd2_tbl[6][2] = {
		{ 0x60000, -0x6000 }, { 0x40000, -0x4000 }, { 0x20000, -0x2000 },
		{ -0x20000, 0x2000 }, { -0x40000, 0x4000 }, { -0x60000, 0x6000 }
	} ;
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
	ew->repel_ok = 1 ;
	ew->vitality = 0 ;
	ew->vital_old = ew->vitality ;
	pl_box_change( ew, ew->atck_level + 2 ) ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->scale.x *= 0.6f ;
	ew->scale.y *= 0.6f ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	switch( ew->atck_level ){
	case 0 :
		ew->rate_y = spd0_tbl[ew->sub_type][0] ;
		ew->rate_gy = spd0_tbl[ew->sub_type][1] ;
		ew->rate_x = 0x20000 ;
		break ;
	case 1 :
		ew->rate_y = spd1_tbl[ew->sub_type][0] ;
		ew->rate_gy = spd1_tbl[ew->sub_type][1] ;
		ew->rate_x = 0x30000 ;
		break ;
	case 2 :
		ew->rate_y = spd2_tbl[ew->sub_type][0] ;
		ew->rate_gy = spd2_tbl[ew->sub_type][1] ;
		ew->rate_x = 0x40000 ;
		break ;
	}
	if( w->rl_flag == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 72.0f * w->scale.x ) ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 72.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 64.0f * w->scale.y ) ;
	ew->disp_flag = 1 ;
	ew->timer0 = 31 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	sa_cutter_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			By step, till it leaves the screen					*/
/*--------------------------------------------------------------*/
static void sa_cutter_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		sa_cutter_move_0,
		sa_cutter_move_1,
		sa_cutter_move_2
	} ;

	if( pl_hitstop_ck( ew ) ) return ;
	tbl[ew->routine_3]( ew ) ;
	if( !scr_in_x_ck( ew ) ){
		ew->disp_flag = 0 ;
		ew->routine_0 = 2 ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
		return ;
	}
	ef_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its arc, turning by its time and its place in the	*/
/*			fan; along the floor after its time					*/
/*--------------------------------------------------------------*/
static void sa_cutter_move_0( PLAYER_WORK *ew )
{
	static Sint8 ang0_tbl[32] = {
		32, 32, 32, 32, 33, 33, 33, 33, 34, 34, 34, 35, 35, 36, 36, 36,
		36, 36, 36, 36, 37, 37, 38, 38, 39, 39, 39, 39, 38, 38, 37, 36
	} ;
	static Sint8 ang1_tbl[32] = {
		32, 32, 32, 32, 33, 33, 33, 33, 34, 34, 34, 35, 35, 36, 36, 36,
		36, 36, 36, 36, 37, 37, 38, 38, 39, 39, 39, 39, 38, 38, 37, 36
	} ;
	static Sint8 ang2_tbl[32] = {
		32, 32, 32, 32, 33, 33, 33, 33, 34, 34, 34, 35, 35, 36, 36, 36,
		36, 36, 36, 36, 37, 37, 38, 38, 39, 39, 39, 39, 38, 38, 37, 36
	} ;
	static Sint8 ang3_tbl[32] = {
		32, 32, 32, 32, 33, 33, 33, 33, 34, 34, 34, 35, 35, 36, 36, 36,
		36, 36, 36, 36, 37, 37, 38, 38, 39, 39, 39, 39, 38, 38, 37, 36
	} ;
	static Sint8 ang4_tbl[32] = {
		36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36,
		36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36
	} ;
	static Sint8 ang5_tbl[32] = {
		40, 40, 40, 40, 39, 39, 39, 39, 38, 38, 38, 37, 37, 36, 36, 36,
		36, 36, 36, 36, 35, 35, 34, 34, 33, 33, 33, 33, 34, 34, 35, 36
	} ;
	static Sint8 ang6_tbl[32] = {
		40, 40, 40, 40, 39, 39, 39, 39, 38, 38, 38, 37, 37, 36, 36, 36,
		36, 36, 36, 36, 35, 35, 34, 34, 33, 33, 33, 33, 34, 34, 35, 36
	} ;
	static Sint8 ang7_tbl[32] = {
		40, 40, 40, 40, 39, 39, 39, 39, 38, 38, 38, 37, 37, 36, 36, 36,
		36, 36, 36, 36, 35, 35, 34, 34, 33, 33, 33, 33, 34, 34, 35, 36
	} ;
	static Sint8 ang8_tbl[32] = {
		40, 40, 40, 40, 39, 39, 39, 39, 38, 38, 38, 37, 37, 36, 36, 36,
		36, 36, 36, 36, 35, 35, 34, 34, 33, 33, 33, 33, 34, 34, 35, 36
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->xyz.x.l += ew->rate_x ;
	ew->xyz.y.l += ew->rate_y ;
	ew->rate_y += ew->rate_gy ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	if( ew->timer1 >= 32 ) ew->timer1 = 31 ;
	switch( ew->atck_level ){
	case 0 :
		switch( ew->sub_type ){
		case 0 :
			if( ang0_tbl[ew->timer1 ++] != ew->dir ){
				ew->dir = ang0_tbl[ew->timer1] ;
				ef_char_set( ew, tbl, ew->dir ) ;
			}
			break ;
		case 1 :
			if( ang3_tbl[ew->timer1 ++] != ew->dir ){
				ew->dir = ang3_tbl[ew->timer1] ;
				ef_char_set( ew, tbl, ew->dir ) ;
			}
			break ;
		case 2 :
			if( ang5_tbl[ew->timer1 ++] != ew->dir ){
				ew->dir = ang5_tbl[ew->timer1] ;
				ef_char_set( ew, tbl, ew->dir ) ;
			}
			break ;
		case 3 :
			if( ang8_tbl[ew->timer1 ++] != ew->dir ){
				ew->dir = ang8_tbl[ew->timer1] ;
				ef_char_set( ew, tbl, ew->dir ) ;
			}
			break ;
		}
		break ;
	case 1 :
		switch( ew->sub_type ){
		case 0 :
			if( ang0_tbl[ew->timer1 ++] != ew->dir ){
				ew->dir = ang0_tbl[ew->timer1] ;
				ef_char_set( ew, tbl, ew->dir ) ;
			}
			break ;
		case 1 :
			if( ang2_tbl[ew->timer1 ++] != ew->dir ){
				ew->dir = ang2_tbl[ew->timer1] ;
				ef_char_set( ew, tbl, ew->dir ) ;
			}
			break ;
		case 2 :
			if( ang4_tbl[ew->timer1 ++] != ew->dir ){
				ew->dir = ang4_tbl[ew->timer1] ;
				ef_char_set( ew, tbl, ew->dir ) ;
			}
			break ;
		case 3 :
			if( ang6_tbl[ew->timer1 ++] != ew->dir ){
				ew->dir = ang6_tbl[ew->timer1] ;
				ef_char_set( ew, tbl, ew->dir ) ;
			}
			break ;
		case 4 :
			if( ang8_tbl[ew->timer1 ++] != ew->dir ){
				ew->dir = ang8_tbl[ew->timer1] ;
				ef_char_set( ew, tbl, ew->dir ) ;
			}
			break ;
		}
		break ;
	case 2 :
		switch( ew->sub_type ){
		case 0 :
			if( ang0_tbl[ew->timer1 ++] != ew->dir ){
				ew->dir = ang0_tbl[ew->timer1] ;
				ef_char_set( ew, tbl, ew->dir ) ;
			}
			break ;
		case 1 :
			if( ang1_tbl[ew->timer1 ++] != ew->dir ){
				ew->dir = ang1_tbl[ew->timer1] ;
				ef_char_set( ew, tbl, ew->dir ) ;
			}
			break ;
		case 2 :
			if( ang3_tbl[ew->timer1 ++] != ew->dir ){
				ew->dir = ang3_tbl[ew->timer1] ;
				ef_char_set( ew, tbl, ew->dir ) ;
			}
			break ;
		case 3 :
			if( ang5_tbl[ew->timer1 ++] != ew->dir ){
				ew->dir = ang5_tbl[ew->timer1] ;
				ef_char_set( ew, tbl, ew->dir ) ;
			}
			break ;
		case 4 :
			if( ang7_tbl[ew->timer1 ++] != ew->dir ){
				ew->dir = ang7_tbl[ew->timer1] ;
				ef_char_set( ew, tbl, ew->dir ) ;
			}
			break ;
		case 5 :
			if( ang8_tbl[ew->timer1 ++] != ew->dir ){
				ew->dir = ang8_tbl[ew->timer1] ;
				ef_char_set( ew, tbl, ew->dir ) ;
			}
			break ;
		}
		break ;
	}
	if( -- ew->timer0 == 0 ){
		ew->routine_3 ++ ;
		ew->scale = w->scale ;
		ew->timer0 = 10 ;
		ew->xyz.y.w.h = w->ground_y + ( Sint16 )( 64.0f * w->scale.y ) ;
		ew->rate_x = 0x70000 ;
		if( !ew->rl_flag ) ew->rate_x = -ew->rate_x ;
		hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
		tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
		ef_char_set( ew, tbl, ew->atck_level + 19 ) ;
	}
}

/*--------------------------------------------------------------*/
/*			Along the floor for its time						*/
/*--------------------------------------------------------------*/
static void sa_cutter_move_1( PLAYER_WORK *ew )
{
	ew->xyz.x.l += ew->rate_x ;
	if( -- ew->timer0 == 0 ){
		ew->routine_3 ++ ;
		ew->timer0 = 6 ;
	}
}

/*--------------------------------------------------------------*/
/*			Shrinking to its end								*/
/*--------------------------------------------------------------*/
static void sa_cutter_move_2( PLAYER_WORK *ew )
{
	ew->xyz.x.l += ew->rate_x ;
	ew->scale.x -= 0.1f ;
	ew->scale.y -= 0.1f ;
	if( -- ew->timer0 == 0 ){
		ew->routine_0 = 2 ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
}

/*--------------------------------------------------------------*/
static void kyo_free( PLAYER_WORK *ew )
{
	shot_free( ew ) ;
}
