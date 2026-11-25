/* Yun's shots: the kick super combo's, thrown ahead to fall and kick off the floor, the level 3
   dive's throw, kept beyond the one he holds, and the stamping palm's, kept on him in the move. */
#include "player.h"
#include "ef_char.h"

static void shot_main( PLAYER_WORK *ew ) ;
static void kick_main( PLAYER_WORK *ew ) ;
static void kick_init( PLAYER_WORK *ew ) ;
static void kick_move( PLAYER_WORK *ew ) ;
static void kick_move_0( PLAYER_WORK *ew ) ;
static void kick_move_1( PLAYER_WORK *ew ) ;
static void kick_move_2( PLAYER_WORK *ew ) ;
static void kick_move_3( PLAYER_WORK *ew ) ;
static void kick_move_4( PLAYER_WORK *ew ) ;
static void kick_move_5( PLAYER_WORK *ew ) ;
static void kick_hit( PLAYER_WORK *ew ) ;
static void kick_hit_0( PLAYER_WORK *ew ) ;
static void kick_hit_1( PLAYER_WORK *ew ) ;
static void dive_main( PLAYER_WORK *ew ) ;
static void dive_init( PLAYER_WORK *ew ) ;
static void dive_move( PLAYER_WORK *ew ) ;
static void dive_move_0( PLAYER_WORK *ew ) ;
static void dive_move_1( PLAYER_WORK *ew ) ;
static void dive_move_2( PLAYER_WORK *ew ) ;
static void dive_hit( PLAYER_WORK *ew ) ;
static void dive_hit_0( PLAYER_WORK *ew ) ;
static void dive_hit_1( PLAYER_WORK *ew ) ;
static void palm_main( PLAYER_WORK *ew ) ;
static void palm_init( PLAYER_WORK *ew ) ;
static void palm_move( PLAYER_WORK *ew ) ;
static void palm_move_0( PLAYER_WORK *ew ) ;
static void palm_move_1( PLAYER_WORK *ew ) ;
static void palm_hit( PLAYER_WORK *ew ) ;
static void yun_free( PLAYER_WORK *ew ) ;
static void yun_char_set( PLAYER_WORK *ew, Uint32 no ) ;
static void dive_pos_set( PLAYER_WORK *ew ) ;
static void dive_se_set( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A shot of Yun's set, by its type, one more of his	*/
/*			out (shot_out_cnt); the last set is his shot_w			*/
/****************************************************************/
PLAYER_WORK *shl44_shot_set( PLAYER_WORK *w, Uint8 type )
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
		ew->prio = w->prio ;
		w->shot_out_cnt ++ ;
	}
	w->shot_w = ew ;
	return ew ;
}

/*==============================================================*/
/*			A shot, by its type									*/
/*==============================================================*/
static void shot_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		kick_main,
		dive_main,
		palm_main
	} ;

	tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			The kick super combo's, by step; gone once his work	*/
/*			is another fighter's								*/
/*==============================================================*/
static void kick_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		kick_init,
		kick_move,
		kick_hit,
		yun_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) shot_free( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Ahead of him by his strength and 208 up, thrown		*/
/*			back and down										*/
/*--------------------------------------------------------------*/
static void kick_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;
	int x ;

	ew->routine_0 ++ ;
	ew->routine_3 = 0 ;
	ew->pl_adrs = w->pl_adrs ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->shot_keep_flag = 1 ;
	ew->vitality = 0 ;
	ew->vital_old = ew->vitality ;
	ew->att_hit_ok = 0 ;
	pl_box_change( ew, 0 ) ;
	switch( w->atck_level ){
	case 0:
		x = 160 ;
		break ;
	case 1:
		x = 128 ;
		break ;
	case 2:
		x = 96 ;
		break ;
	}
	if( !w->rl_flag ){
		ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( x * w->scale.x ) ;
		ew->rate_x = -0x80000 ;
	}
	else {
		ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( x * w->scale.x ) ;
		ew->rate_x = 0x80000 ;
	}
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( w->scale.y + 208.0f ) ;
	ew->rate_y = -0x90000 ;
	ew->rate_gy = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, 0 ) ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale.x = ew->scale.y = ew->scale.z = 1.0f ;
	ew->prio = w->prio ;
	ew->sub_prio = -1 ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 64 ;
	ew->att_hit_ok = 0 ;
	ew->timer1 = 0 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
}

/*==============================================================*/
/*			On, by step, out while he is						*/
/*==============================================================*/
static void kick_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		kick_move_0,
		kick_move_1,
		kick_move_2,
		kick_move_3,
		kick_move_4,
		kick_move_5
	} ;
	PLAYER_WORK *w = ew->master_w ;

	ew->disp_flag = w->disp_flag ;
	tbl[ew->routine_3]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Falling till his floor; there kicking off on, or on	*/
/*			him in his move (2) when it has hit; thrown up and	*/
/*			back once he is hit (damage_flag)					*/
/*--------------------------------------------------------------*/
static void kick_move_0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ef_char_move( ew ) ;
	if( !ew->att_hit_ok ) ew->xyz.x.l += ew->rate_x ;
	ew->xyz.y.l += ew->rate_y ;
	if( w->damage_flag ){
		ew->routine_3 = 4 ;
		ew->rate_x = 0x60000 ;
		ew->rate_y = 0x80000 ;
		ew->rate_gy = -0x6000 ;
		if( ew->rl_flag ) ew->rate_x = -ew->rate_x ;
		yun_char_set( ew, 3 ) ;
		return ;
	}
	if( w->ground_y > ew->xyz.y.w.h ){
		ew->xyz.y.w.h = w->ground_y ;
		ew->xyz.y.w.l = 0 ;
		if( ew->att_hit_ok == 1 && w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 8 ){
			ew->routine_3 = 3 ;
			ew->hit_end_flag = 0 ;
			ew->att_hit_ok = 0 ;
			ew->be_flag = 1 ;
			yun_char_set( ew, ew->atck_level + 8 ) ;
		}
		else {
			ew->routine_3 ++ ;
			yun_char_set( ew, 2 ) ;
		}
	}
}

/*--------------------------------------------------------------*/
/*			Kicking off the floor: back the way it came			*/
/*--------------------------------------------------------------*/
static void kick_move_1( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	if( ew->cg_type ){
		ew->routine_3 ++ ;
		ew->rate_x = -ew->rate_x ;
		ew->rate_y = -ew->rate_y ;
		ew->timer0 = 30 ;
	}
}

/*--------------------------------------------------------------*/
/*			Off for 30 frames									*/
/*--------------------------------------------------------------*/
static void kick_move_2( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	ew->xyz.x.l += ew->rate_x ;
	ew->xyz.y.l += ew->rate_y ;
	if( -- ew->timer0 == 0 ){
		ew->routine_0 ++ ;
		ew->routine_3 = 0 ;
		ew->disp_flag = 0 ;
	}
}

/*--------------------------------------------------------------*/
/*			Kicking on him, at half its speed, a sound every	*/
/*			second hit; then off up								*/
/*--------------------------------------------------------------*/
static void kick_move_3( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	if( ew->cg_prm ){
		ew->be_flag = 1 ;
		ew->hit_end_flag = 0 ;
		ew->xyz.x.l += ew->rate_x / 2 ;
		if( ew->att_hit_ok ){
			ew->att_hit_ok = 0 ;
			if( ew->timer1 == 0 ) ef_sound_set( ew, 41 ) ;
			ew->timer1 ^= 1 ;
		}
	}
	if( ew->cg_type == 2 ){
		ew->cg_type = 0 ;
		if( ew->att_hit_ok != 1 ){
			ew->routine_3 = 1 ;
			yun_char_set( ew, 2 ) ;
		}
	}
	if( ew->cg_type ){
		ew->routine_3 = 2 ;
		ew->rate_y = -ew->rate_y ;
		ew->timer0 = 30 ;
		if( scr_in_x_ck( ew ) ) ef_sound_set( ew, 22 ) ;
	}
}

/*--------------------------------------------------------------*/
/*			Thrown up, falling till his floor					*/
/*--------------------------------------------------------------*/
static void kick_move_4( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ef_char_move( ew ) ;
	ew->xyz.x.l += ew->rate_x ;
	ew->xyz.y.l += ew->rate_y ;
	ew->rate_y += ew->rate_gy ;
	if( w->ground_y > ew->xyz.y.w.h ){
		ew->routine_3 ++ ;
		ew->hit_end_flag = 0 ;
		ew->xyz.y.w.h = w->ground_y ;
		ew->xyz.y.w.l = 0 ;
		yun_char_set( ew, 4 ) ;
	}
}

/*--------------------------------------------------------------*/
/*			Its animation, till it ends							*/
/*--------------------------------------------------------------*/
static void kick_move_5( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_3 = 0 ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			Its hit, by step									*/
/*==============================================================*/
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
}

/*--------------------------------------------------------------*/
/*			Its animation, till it ends							*/
/*--------------------------------------------------------------*/
static void kick_hit_1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	ef_char_move( ew ) ;
}

/*==============================================================*/
/*			The dive's throw, by step; gone once his work is	*/
/*			another fighter's									*/
/*==============================================================*/
static void dive_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		dive_init,
		dive_move,
		dive_hit,
		yun_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) shot_free( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			256 behind him and 208 up, falling forward			*/
/*--------------------------------------------------------------*/
static void dive_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->routine_3 = 0 ;
	ew->pl_adrs = w->pl_adrs ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->shot_keep_flag = 1 ;
	ew->vitality = 0 ;
	ew->vital_old = ew->vitality ;
	ew->att_hit_ok = 0 ;
	pl_box_change( ew, 0 ) ;
	ew->dir = 0 ;
	ew->timer1 = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, 5 ) ;
	dive_se_set( ew ) ;
	if( !w->rl_flag ){
		ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( w->scale.x * 256.0f ) ;
		ew->rate_x = 0x40000 ;
	}
	else {
		ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( w->scale.x * 256.0f ) ;
		ew->rate_x = -0x40000 ;
	}
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( w->scale.y + 208.0f ) ;
	ew->rate_y = -0x80000 ;
	ew->rate_gy = 0 ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale.x = ew->scale.y = ew->scale.z = 1.0f ;
	ew->prio = w->prio ;
	ew->sub_prio = 1 ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 64 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
}

/*==============================================================*/
/*			On, by step, out while he is						*/
/*==============================================================*/
static void dive_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		dive_move_0,
		dive_move_1,
		dive_move_2
	} ;
	PLAYER_WORK *w = ew->master_w ;

	ew->disp_flag = w->disp_flag ;
	tbl[ew->routine_3]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Falling till his floor								*/
/*--------------------------------------------------------------*/
static void dive_move_0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ef_char_move( ew ) ;
	ew->xyz.x.l += ew->rate_x ;
	ew->xyz.y.l += ew->rate_y ;
	if( w->ground_y > ew->xyz.y.w.h ){
		ew->routine_3 ++ ;
		ew->hit_end_flag = 0 ;
		ew->xyz.y.w.h = w->ground_y ;
		ew->xyz.y.w.l = 0 ;
		dive_pos_set( ew ) ;
	}
}

/*--------------------------------------------------------------*/
/*			Beyond the one he holds, in the pictures his frames	*/
/*			name; off up when they stop							*/
/*--------------------------------------------------------------*/
static void dive_move_1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( !w->cg_prm ){
		ew->routine_3 ++ ;
		ew->timer0 = 30 ;
		ew->rate_x = 0x40000 ;
		ew->rate_y = 0x80000 ;
		ew->rate_gy = 0 ;
		if( ew->rl_flag ) ew->rate_x = -ew->rate_x ;
		yun_char_set( ew, 80 ) ;
		if( scr_in_x_ck( ew ) ) ef_sound_set( ew, 21 ) ;
		return ;
	}
	dive_pos_set( ew ) ;
	if( ew->cg_adrs->atck_no == 0 ){
		ew->hit_end_flag = 0 ;
		ew->be_flag = 1 ;
	}
	dive_se_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Off for 30 frames									*/
/*--------------------------------------------------------------*/
static void dive_move_2( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	dive_se_set( ew ) ;
	if( !ew->cg_type ){
		ew->xyz.x.l += ew->rate_x ;
		ew->xyz.y.l += ew->rate_y ;
	}
	if( -- ew->timer0 == 0 ){
		ew->routine_0 ++ ;
		ew->routine_3 = 0 ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			Its hit, by step									*/
/*==============================================================*/
static void dive_hit( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		dive_hit_0,
		dive_hit_1
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			No longer out										*/
/*--------------------------------------------------------------*/
static void dive_hit_0( PLAYER_WORK *ew )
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
}

/*--------------------------------------------------------------*/
/*			Its animation, till it ends							*/
/*--------------------------------------------------------------*/
static void dive_hit_1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	ef_char_move( ew ) ;
}

/*==============================================================*/
/*			The stamping palm's, by step; gone once his work is	*/
/*			another fighter's									*/
/*==============================================================*/
static void palm_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		palm_init,
		palm_move,
		palm_hit,
		yun_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) shot_free( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At his place, and on at once						*/
/*--------------------------------------------------------------*/
static void palm_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->att_hit_ok = 0 ;
	ew->vitality = 0 ;
	ew->vital_old = ew->vitality ;
	pl_box_change( ew, 0 ) ;
	ew->be_flag = 2 ;
	ew->dir = 0 ;
	ew->timer1 = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, 11 ) ;
	ew->xyz = w->xyz ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale.x = ew->scale.y = ew->scale.z = 1.0f ;
	ew->prio = w->prio ;
	ew->sub_prio = 1 ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 64 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	palm_move( ew ) ;
}

/*==============================================================*/
/*			On, by step											*/
/*==============================================================*/
static void palm_move( register PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		palm_move_0,
		palm_move_1,
		palm_move_1,
		palm_move_1
	} ;

	tbl[ew->routine_3]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			On him while he is in the palm (his move 7) and its	*/
/*			frames say (cg_type, its be_flag)					*/
/*--------------------------------------------------------------*/
static void palm_move_0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( !( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 7 ) ){
		ew->disp_flag = 0 ;
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
		return ;
	}
	if( !w->cg_type ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		ew->be_flag = 2 ;
		return ;
	}
	ew->be_flag = w->cg_type ;
	ew->xyz = w->xyz ;
}

/*--------------------------------------------------------------*/
static void palm_move_1( PLAYER_WORK *ew )
{
	ew->disp_flag = 0 ;
	ew->routine_0 = 2 ;
	ew->be_flag = 2 ;
}

/*==============================================================*/
/*			Its hit: no longer out								*/
/*==============================================================*/
static void palm_hit( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_0 ++ ;
	ew->disp_flag = 0 ;
	w->shot_out_cnt -- ;
	w->shot_w = 0 ;
}

/*--------------------------------------------------------------*/
static void yun_free( PLAYER_WORK *ew )
{
	shot_free( ew ) ;
}

/*--------------------------------------------------------------*/
/*			A picture of his shots' set							*/
/*--------------------------------------------------------------*/
static void yun_char_set( PLAYER_WORK *ew, Uint32 no )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, no ) ;
}

/*--------------------------------------------------------------*/
/*			The throw's: as far beyond the one he holds as he	*/
/*			is before, in the picture his frame names (cg_prm)	*/
/*--------------------------------------------------------------*/
static void dive_pos_set( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;
	Sint16 x ;

	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	if( w->cg_prm != 0 ){
		if( ew->dir != w->cg_prm ){
			ef_char_set( ew, tbl, w->cg_prm ) ;
			ew->dir = w->cg_prm ;
		}
	}
	else ew->dir = 0 ;
	x = w->xyz.x.w.h - em->xyz.x.w.h ;
	ew->xyz.x.w.h = em->xyz.x.w.h - x ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
}

/*--------------------------------------------------------------*/
/*			The throw's sounds, one of the shared ones by the	*/
/*			one he holds, as its frames name them (1 to 8)		*/
/*--------------------------------------------------------------*/
static void dive_se_set( PLAYER_WORK *ew )
{
	static Sint8 se_tbl[8] = { 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x3f, 0x54 } ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;
	Sint16 no = ew->cg_adrs->catch_se ;

	if( no > 8 ) return ;
	if( no != 0 ){
		if( ew->timer1 != no ){
			ew->timer1 = no ;
			no -- ;
			pl_se_set( em, se_tbl[no] ) ;
		}
	}
	else ew->timer1 = 0 ;
}
