/* Yuri's shots: super combo 7's great shot (sc7), growing as it goes; special move 0's, thrown
   down from her hop, with its burst on the floor (sp0, burst); special move 1's (sp1); and
   special move 2's blast at arm's length (sp2), held while her move goes on. */
#include "player.h"
#include "ef_char.h"
#include "pl28_def.h"

static void sc7_main( PLAYER_WORK *ew ) ;
static void sc7_init( PLAYER_WORK *ew ) ;
static void sc7_move( PLAYER_WORK *ew ) ;
static void sc7_hit( PLAYER_WORK *ew ) ;
static void sc7_hit_0( PLAYER_WORK *ew ) ;
static void sc7_hit_1( PLAYER_WORK *ew ) ;
static void sp0_init( PLAYER_WORK *ew ) ;
static void sp0_main( PLAYER_WORK *ew ) ;
static void sp0_move( PLAYER_WORK *ew ) ;
static void sp0_hit( PLAYER_WORK *ew ) ;
static void sp0_hit_0( PLAYER_WORK *ew ) ;
static void sp0_hit_1( PLAYER_WORK *ew ) ;
static void sp1_main( PLAYER_WORK *ew ) ;
static void sp1_init( PLAYER_WORK *ew ) ;
static void sp1_move( PLAYER_WORK *ew ) ;
static void sp1_hit( PLAYER_WORK *ew ) ;
static void sp2_main( PLAYER_WORK *ew ) ;
static void sp2_init( PLAYER_WORK *ew ) ;
static void sp2_move( PLAYER_WORK *ew ) ;
static void burst_main( PLAYER_WORK *ew ) ;
static void burst_init( PLAYER_WORK *ew ) ;
static void burst_move( PLAYER_WORK *ew ) ;
static void burst_hit( PLAYER_WORK *ew ) ;
static void yuri_free( PLAYER_WORK *ew ) ;

/* the speed across and up, the picture and the place from her, by the shot and strength */
static const Sint32 spd_tbl[15][2] = {
	{ 0x48000, 0 }, { 0x58000, 0 }, { 0x68000, 0 },
	{ 0x22800, -0x24800 }, { 0x2d400, -0x2ac00 }, { 0x38000, -0x31000 },
	{ 0x29000, 0 }, { 0x39000, 0 }, { 0x49000, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }
} ;
static const Sint32 ef_tbl[15] = {
	0, 1, 2,
	3, 4, 5,
	9, 10, 11,
	12, 13, 14,
	6, 7, 8
} ;
static const Sint16 pos_tbl[15][2] = {
	{ 80, 56 }, { 80, 56 }, { 80, 56 },
	{ 48, 72 }, { 48, 72 }, { 48, 72 },
	{ 72, 64 }, { 72, 64 }, { 72, 64 },
	{ 48, 80 }, { 48, 80 }, { 48, 80 },
	{ 48, 72 }, { 48, 72 }, { 48, 72 }
} ;

/****************************************************************/
/*			A shot of Yuri's set, by the move and strength		*/
/****************************************************************/
PLAYER_WORK *shl28_shot_set( PLAYER_WORK *w, Uint8 no )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		sc7_main,
		sc7_main,
		sc7_main,
		sp0_main,
		sp0_main,
		sp0_main,
		sp1_main,
		sp1_main,
		sp1_main,
		sp2_main,
		sp2_main,
		sp2_main,
		burst_main,
		burst_main,
		burst_main
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = shot_get( 0, W_SHOT, 0 ) ) ){
		ew->work_func = tbl[no] ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->type = no ;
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
/*			Super combo 7's shot, by step; gone once her work	*/
/*			is another fighter's								*/
/*==============================================================*/
static void sc7_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		sc7_init,
		sc7_move,
		sc7_hit,
		yuri_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) shot_free( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At her hands, small, its vitality by strength		*/
/*--------------------------------------------------------------*/
static void sc7_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->atck_level = w->atck_level ;
	ew->vitality = ew->atck_level * 2 ;
	if( !ew->vitality ) ew->vitality = 1 ;
	ew->vital_old = ew->vitality ;
	pl_box_change( ew, ew->type ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, w->atck_level ) ;
	ew->rate_x = spd_tbl[ew->type][0] ;
	ew->rate_y = spd_tbl[ew->type][1] ;
	if( w->rl_flag == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - pos_tbl[ew->type][0] * w->scale.x ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + pos_tbl[ew->type][0] * w->scale.x ;
	ew->xyz.y.w.h = w->xyz.y.w.h + pos_tbl[ew->type][1] * w->scale.y ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->scale.x *= 0.3f ;
	ew->scale.y *= 0.3f ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->timer0 = 300 ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/*--------------------------------------------------------------*/
/*			Growing to her size as it goes; a pause between its	*/
/*			hits												*/
/*--------------------------------------------------------------*/
static void sc7_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( pl_hitstop_ck( ew ) ) return ;
	ew->scale.x += 0.2f ;
	ew->scale.y += 0.2f ;
	if( ew->scale.x >= w->scale.x ) ew->scale = w->scale ;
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
				pl_box_change( ew, ew->type ) ;
			}
			return ;
		}
	}
	else {
		ew->xyz.x.l += ew->rate_x ;
		if( !scr_in_x_ck( ew ) ){
			ew->routine_0 ++ ;
			ew->disp_flag = 0 ;
		}
		else if( ew->timer0 -- <= 0 ){
			ew->routine_0 ++ ;
		}
	}
	ef_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit, by step									*/
/*--------------------------------------------------------------*/
static void sc7_hit( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		sc7_hit_0,
		sc7_hit_1
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst; a sound for	*/
/*			one beaten by another shot							*/
/*--------------------------------------------------------------*/
static void sc7_hit_0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_1 ++ ;
	if( ew->att_hit_ok == 1 && ew->vitality < 0 ){
		ew->att_hit_ok = 0 ;
		pl_se_set( em, 2 ) ;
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
	ef_char_set( ew, tbl, 15 ) ;
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void sc7_hit_1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->disp_flag = 0 ;
	}
	ef_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At her hands, its picture, speed and place by the	*/
/*			shot and strength; also the start of special moves	*/
/*			1's and 2's											*/
/*--------------------------------------------------------------*/
static void sp0_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
	ew->repel_ok = 1 ;
	pl_box_change( ew, 3 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, ef_tbl[ew->type] ) ;
	ew->rate_x = spd_tbl[ew->type][0] ;
	ew->rate_y = spd_tbl[ew->type][1] ;
	if( w->rl_flag == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - pos_tbl[ew->type][0] * w->scale.x ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + pos_tbl[ew->type][0] * w->scale.x ;
	ew->xyz.y.w.h = w->xyz.y.w.h + pos_tbl[ew->type][1] * w->scale.y ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->timer0 = 300 ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/*==============================================================*/
/*			Special move 0's shot, by step						*/
/*==============================================================*/
static void sp0_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		sp0_init,
		sp0_move,
		sp0_hit,
		yuri_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) shot_free( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Down till the floor, where its burst is set			*/
/*--------------------------------------------------------------*/
static void sp0_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *sw ;

	if( pl_hitstop_ck( ew ) ) return ;
	if( !scr_in_x_ck( ew ) ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else if( ew->xyz.y.w.h <= w->ground_y ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		sw = shl28_shot_set( w, ew->atck_level + 12 ) ;
		if( sw ){
			sw->xyz = ew->xyz ;
			sw->atck_level = ew->atck_level ;
		}
		ef_se42_set( ew ) ;
		return ;
	}
	ef_char_move( ew ) ;
	ew->xyz.x.l += ew->rate_x ;
	ew->xyz.y.l += ew->rate_y ;
}

/*--------------------------------------------------------------*/
/*			Its hit, by step									*/
/*--------------------------------------------------------------*/
static void sp0_hit( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		sp0_hit_0,
		sp0_hit_1
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst				*/
/*--------------------------------------------------------------*/
static void sp0_hit_0( PLAYER_WORK *ew )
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
	ef_char_set( ew, tbl, 16 ) ;
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void sp0_hit_1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	ef_char_move( ew ) ;
}

/*==============================================================*/
/*			Special move 1's shot, by step						*/
/*==============================================================*/
static void sp1_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		sp1_init,
		sp1_move,
		sp1_hit,
		yuri_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) shot_free( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
static void sp1_init( PLAYER_WORK *ew )
{
	sp0_init( ew ) ;
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
	ew->repel_ok = 1 ;
}

/*--------------------------------------------------------------*/
/*			Across till its animation or time ends, or she is	*/
/*			hit													*/
/*--------------------------------------------------------------*/
static void sp1_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( pl_hitstop_ck( ew ) ) return ;
	if( w->routine_1 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		return ;
	}
	ew->xyz.x.l += ew->rate_x ;
	if( ew->cg_end_flag < 0 || ew->timer0 -- <= 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	ef_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit: on till its animation ends, then no longer	*/
/*			out													*/
/*--------------------------------------------------------------*/
static void sp1_hit( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 || !ew->disp_flag ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->disp_flag = 0 ;
		if( ew->refrect_flag ){
			em->shot_out_cnt -- ;
			if( em->shot_w == ew ) em->shot_w = 0 ;
		}
		else {
			w->shot_out_cnt -- ;
			w->shot_w = 0 ;
		}
	}
}

/*==============================================================*/
/*			Special move 2's blast, by step						*/
/*==============================================================*/
static void sp2_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		sp2_init,
		sp2_move,
		sp1_hit,
		yuri_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) shot_free( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Held after its animation for a time by strength		*/
/*--------------------------------------------------------------*/
static void sp2_init( PLAYER_WORK *ew )
{
	sp0_init( ew ) ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->timer0 = ew->atck_level + 1 ;
}

/*--------------------------------------------------------------*/
/*			While her move (special 7, move 2) goes on, then	*/
/*			for its time										*/
/*--------------------------------------------------------------*/
static void sp2_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( pl_hitstop_ck( ew ) ) return ;
	if( ew->cg_end_flag < 0 ){
		if( -- ew->timer0 < 0 ){
			ew->routine_0 ++ ;
			ew->disp_flag = 0 ;
		}
	}
	else if( w->routine_2 != 7 || w->pl_sp_kind != 2 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	ef_char_move( ew ) ;
}

/*==============================================================*/
/*			Special move 0's burst on the floor, by step		*/
/*==============================================================*/
static void burst_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		burst_init,
		burst_move,
		burst_hit,
		yuri_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) shot_free( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Where its shot came down							*/
/*--------------------------------------------------------------*/
static void burst_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->vitality = 0 ;
	ew->vital_old = 0 ;
	pl_box_change( ew, 3 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, w->atck_level + 6 ) ;
	ew->rate_x = 0 ;
	ew->rate_y = 0 ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->timer0 = 300 ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/*--------------------------------------------------------------*/
/*			Till its animation ends								*/
/*--------------------------------------------------------------*/
static void burst_move( PLAYER_WORK *ew )
{
	if( pl_hitstop_ck( ew ) ) return ;
	if( !scr_in_x_ck( ew ) ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
	}
	ef_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit: no longer out								*/
/*--------------------------------------------------------------*/
static void burst_hit( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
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
static void yuri_free( PLAYER_WORK *ew )
{
	shot_free( ew ) ;
}
