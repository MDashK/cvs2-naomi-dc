/* King's kicked shots: special move 0's (sp0), special move 5's two (sp5, sp5b) and super combo 9's
   two great ones (sc9, sc9b), these with a vitality and a pause between their hits. */
#include "player.h"
#include "ef_char.h"

static void sp0_main( PLAYER_WORK *ew ) ;
static void sp0_init( PLAYER_WORK *ew ) ;
static void kick_move( PLAYER_WORK *ew ) ;
static void sp5_main( PLAYER_WORK *ew ) ;
static void sp5_init( PLAYER_WORK *ew ) ;
static void sc9_main( PLAYER_WORK *ew ) ;
static void sc9_init( PLAYER_WORK *ew ) ;
static void sc9_move( PLAYER_WORK *ew ) ;
static void sp5b_main( PLAYER_WORK *ew ) ;
static void sp5b_init( PLAYER_WORK *ew ) ;
static void sc9b_main( PLAYER_WORK *ew ) ;
static void sc9b_init( PLAYER_WORK *ew ) ;
static void sc9b_move( PLAYER_WORK *ew ) ;
static void king_hit( PLAYER_WORK *ew ) ;
static void king_hit_0( PLAYER_WORK *ew ) ;
static void king_hit_1( PLAYER_WORK *ew ) ;
static void king_free( PLAYER_WORK *ew ) ;

/* the speeds by strength, of special move 0's shot, of special move 5's two, and of super combo 9's
   two; super combo 9's shots' vitality */
static const Sint32 spd0_tbl[3] = { 0x30000, 0x40000, 0x50000 } ;
static const Sint32 spd1_tbl[3] = { 0x30000, 0x40000, 0x50000 } ;
static const Sint32 spd2_tbl[3] = { 0x30000, 0x40000, 0x50000 } ;
static const Sint32 vit_tbl[3] = { 1, 2, 3 } ;

/****************************************************************/
/*			A shot of King's set, by the move					*/
/****************************************************************/
PLAYER_WORK *shl29_shot_set( PLAYER_WORK *w, Uint8 no )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		sp0_main,
		sp5_main,
		sp5b_main,
		sc9_main,
		sc9b_main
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
/*			Special move 0's shot, by step; gone once her work	*/
/*			is another fighter's								*/
/*==============================================================*/
static void sp0_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		sp0_init,
		kick_move,
		king_hit,
		king_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) shot_free( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At her foot, its picture by the shot and strength;	*/
/*			also the start of the others						*/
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
	ef_char_set( ew, tbl, ew->type * 3 + ew->atck_level ) ;
	ew->rate_x = spd0_tbl[ew->atck_level] ;
	ew->rate_y = 0 ;
	if( w->rl_flag == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - 72.0f * w->scale.x ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + 72.0f * w->scale.x ;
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

/*--------------------------------------------------------------*/
/*			Across till it leaves the screen or its time ends	*/
/*--------------------------------------------------------------*/
static void kick_move( PLAYER_WORK *ew )
{
	if( pl_hitstop_ck( ew ) ) return ;
	if( !scr_in_x_ck( ew ) || ew->timer0 -- <= 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
		ew->disp_flag = 0 ;
	}
	ef_char_move( ew ) ;
	ew->xyz.x.l += ew->rate_x ;
}

/*==============================================================*/
/*			Special move 5's first shot, by step				*/
/*==============================================================*/
static void sp5_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		sp5_init,
		kick_move,
		king_hit,
		king_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) shot_free( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
static void sp5_init( PLAYER_WORK *ew )
{
	sp0_init( ew ) ;
	ew->rate_x = spd1_tbl[ew->atck_level] ;
	ew->rate_y = 0 ;
	if( ew->rl_flag == 0 ) ew->rate_x = -ew->rate_x ;
}

/*==============================================================*/
/*			Super combo 9's first shot, by step					*/
/*==============================================================*/
static void sc9_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		sc9_init,
		sc9_move,
		king_hit,
		king_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) shot_free( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Higher and further out, its vitality and box by		*/
/*			strength											*/
/*--------------------------------------------------------------*/
static void sc9_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	sp0_init( ew ) ;
	if( w->rl_flag == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - 73.0f * w->scale.x ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + 73.0f * w->scale.x ;
	ew->xyz.y.w.h = w->xyz.y.w.h + 52.0f * w->scale.y ;
	ew->rate_x = spd2_tbl[ew->atck_level] ;
	ew->rate_y = 0 ;
	if( ew->rl_flag == 0 ) ew->rate_x = -ew->rate_x ;
	ew->vitality = vit_tbl[ew->atck_level] ;
	ew->vital_old = ew->vitality ;
	pl_box_change( ew, ew->atck_level ) ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
}

/*--------------------------------------------------------------*/
/*			Across, a pause between its hits					*/
/*--------------------------------------------------------------*/
static void sc9_move( PLAYER_WORK *ew )
{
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
				pl_box_change( ew, ew->atck_level ) ;
			}
			return ;
		}
	}
	else {
		ew->xyz.x.l += ew->rate_x ;
		if( !scr_in_x_ck( ew ) || ew->timer0 -- <= 0 ){
			ew->routine_0 ++ ;
			ew->disp_flag = 0 ;
			return ;
		}
		ef_char_move( ew ) ;
		return ;
	}
	ef_char_move( ew ) ;
}

/*==============================================================*/
/*			Special move 5's second shot, by step				*/
/*==============================================================*/
static void sp5b_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		sp5b_init,
		kick_move,
		king_hit,
		king_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) shot_free( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its picture										*/
/*--------------------------------------------------------------*/
static void sp5b_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	sp0_init( ew ) ;
	ew->rate_x = spd1_tbl[ew->atck_level] ;
	ew->rate_y = 0 ;
	if( ew->rl_flag == 0 ) ew->rate_x = -ew->rate_x ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, ew->atck_level + 6 ) ;
}

/*==============================================================*/
/*			Super combo 9's second shot, by step				*/
/*==============================================================*/
static void sc9b_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		sc9b_init,
		sc9b_move,
		king_hit,
		king_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) shot_free( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Special move 5's second shot's picture; its			*/
/*			vitality and box by strength						*/
/*--------------------------------------------------------------*/
static void sc9b_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->type = 2 ;
	sp0_init( ew ) ;
	if( w->rl_flag == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - 73.0f * w->scale.x ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + 73.0f * w->scale.x ;
	ew->xyz.y.w.h = w->xyz.y.w.h + 52.0f * w->scale.y ;
	ew->rate_x = spd2_tbl[ew->atck_level] ;
	ew->rate_y = 0 ;
	if( ew->rl_flag == 0 ) ew->rate_x = -ew->rate_x ;
	ew->vitality = vit_tbl[ew->atck_level] ;
	ew->vital_old = ew->vitality ;
	pl_box_change( ew, ew->atck_level + 9 ) ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
}

/*--------------------------------------------------------------*/
/*			Across, a pause between its hits					*/
/*--------------------------------------------------------------*/
static void sc9b_move( PLAYER_WORK *ew )
{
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
				pl_box_change( ew, ew->atck_level + 9 ) ;
			}
			return ;
		}
	}
	else {
		ew->xyz.x.l += ew->rate_x ;
		if( !scr_in_x_ck( ew ) ){
			ew->routine_0 ++ ;
			ew->disp_flag = 0 ;
			return ;
		}
		if( ew->timer0 -- <= 0 ){
			ew->routine_0 ++ ;
			return ;
		}
		ef_char_move( ew ) ;
		return ;
	}
	ef_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit, by step									*/
/*--------------------------------------------------------------*/
static void king_hit( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		king_hit_0,
		king_hit_1
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst				*/
/*--------------------------------------------------------------*/
static void king_hit_0( PLAYER_WORK *ew )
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
	ef_char_set( ew, tbl, 9 ) ;
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void king_hit_1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	ef_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
static void king_free( PLAYER_WORK *ew )
{
	ew->hit_end_flag = 0 ;
	shot_free( ew ) ;
}
