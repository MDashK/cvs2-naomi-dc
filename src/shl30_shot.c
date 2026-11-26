/* Nakoruru's shots, each kept with what throws it (unk_14): Mamahaha's, as she flies at the
   opponent (fly), shoots (shoot), dives (dive) or flies at it from super combo 9 (sc9), and
   Nakoruru's own, move 10's slash (slash). */
#include "player.h"
#include "ef_char.h"
#include "pl1e_def.h"

static void pshl1e_move( PLAYER_WORK *ew ) ;
static void fly_main( PLAYER_WORK *ew ) ;
static void fly_init( PLAYER_WORK *ew ) ;
static void fly_move( PLAYER_WORK *ew ) ;
static void fly_hit( PLAYER_WORK *ew ) ;
static void shoot_main( PLAYER_WORK *ew ) ;
static void shoot_init( PLAYER_WORK *ew ) ;
static void shoot_move( PLAYER_WORK *ew ) ;
static void shoot_hit( PLAYER_WORK *ew ) ;
static void dive_main( PLAYER_WORK *ew ) ;
static void dive_init( PLAYER_WORK *ew ) ;
static void dive_move( PLAYER_WORK *ew ) ;
static void type02_die( PLAYER_WORK *ew ) ;
static void slash_main( PLAYER_WORK *ew ) ;
static void slash_init( PLAYER_WORK *ew ) ;
static void slash_move( PLAYER_WORK *ew ) ;
static void slash_hit( PLAYER_WORK *ew ) ;
static void slash_pos( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void type04_move( PLAYER_WORK *ew ) ;
static void sc9_init( PLAYER_WORK *ew ) ;
static void sc9_move( PLAYER_WORK *ew ) ;
static void nako_hit( PLAYER_WORK *ew ) ;
static void nako_free( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A shot of Mamahaha's set, by what she does			*/
/****************************************************************/
PLAYER_WORK *pshl1e_set( PLAYER_WORK *ew, Uint8 kind, Uint8 no )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *sw ;

	if( ( sw = Pull_hitck( 0, W_SHOT, 0 ) ) ){
		sw->work_func = pshl1e_move ;
		sw->master_w = w ;
		sw->pl_type = w->pl_type ;
		sw->char_side = w->pl_index ;
		sw->spr_x1_flag = 0 ;
		sw->ef_w = ew ;
		sw->type = kind ;
		sw->sub_type = no ;
		sw->atck_level = w->atck_level ;
		sw->dm_rate = w->dm_rate ;
		sw->master_id = w->master_id ;
		sw->orig_combo_timer = w->orig_combo_timer ;
		sw->be_flag = 1 ;
		sw->prio = 2 ;
		sw->sub_prio = -1 ;
		w->shot_out_cnt ++ ;
	}
	w->shot_w = sw ;
	return sw ;
}

/****************************************************************/
/*			A shot of Nakoruru's own set, by the move			*/
/****************************************************************/
PLAYER_WORK *pshl1e_set2( PLAYER_WORK *w, Uint8 no, Uint8 kind )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( 0, W_SHOT, 0 ) ) ){
		ew->work_func = pshl1e_move ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->ef_w = w ;
		ew->type = no ;
		ew->sub_type = kind ;
		ew->atck_level = w->atck_level ;
		ew->dm_rate = w->dm_rate ;
		ew->master_id = w->master_id ;
		ew->orig_combo_timer = w->orig_combo_timer ;
		ew->be_flag = 1 ;
		ew->prio = 2 ;
		ew->sub_prio = -1 ;
		w->shot_out_cnt ++ ;
	}
	w->shot_w = ew ;
	return ew ;
}

/*==============================================================*/
/*			A shot, by its kind; gone once her work is another	*/
/*			fighter's											*/
/*==============================================================*/
static void pshl1e_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		fly_main,
		shoot_main,
		dive_main,
		slash_main,
		type04_move
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			Mamahaha's as she flies at the opponent, by step	*/
/*==============================================================*/
static void fly_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		fly_init,
		fly_move,
		fly_hit,
		nako_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At Mamahaha, its picture by strength				*/
/*--------------------------------------------------------------*/
static void fly_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *hk = ew->ef_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->vitality = ew->vital_old = 0 ;
	pshl_tbl_set( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	shell_char_set( ew, tbl, ew->atck_level ) ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz = hk->xyz ;
	ew->disp_flag = 1 ;
	ew->att_hit_ok = 0 ;
	ew->vitality = 0xff ;
	ew->vital_old = 0xff ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	fly_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			With Mamahaha till she stops flying at the			*/
/*			opponent or reaches the floor						*/
/*--------------------------------------------------------------*/
static void fly_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *hk = ew->ef_w ;
	PLAYER_WORK *w = ew->master_w ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	shell_char_move( ew ) ;
	ew->xyz = hk->xyz ;
	ew->xyz.x.l += hk->rate_x ;
	ew->xyz.y.l += hk->rate_y ;
	if( hk->routine_0 >= 2 || hk->routine_1 != 1 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		ew->be_flag = 2 ;
	}
	if( w->ground_y >= ew->xyz.y.w.h ){
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
	}
}

/*--------------------------------------------------------------*/
static void fly_hit( PLAYER_WORK *ew )
{
	nako_hit( ew ) ;
}

/*==============================================================*/
/*			Mamahaha's as she shoots, by step					*/
/*==============================================================*/
static void shoot_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shoot_init,
		shoot_move,
		shoot_hit,
		nako_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At Mamahaha, its picture by the shot				*/
/*--------------------------------------------------------------*/
static void shoot_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *hk = ew->ef_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->vitality = ew->vital_old = 0 ;
	pshl_tbl_set( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	if( !ew->sub_type ) shell_char_set( ew, tbl, 10 ) ;
	else shell_char_set( ew, tbl, 11 ) ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz = hk->xyz ;
	ew->disp_flag = 1 ;
	ew->att_hit_ok = 0 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	shoot_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			With Mamahaha while she shoots (act 3)				*/
/*--------------------------------------------------------------*/
static void shoot_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *hk = ew->ef_w ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	if( hk->routine_1 != 3 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		ew->be_flag = 2 ;
	}
	else shell_char_move( ew ) ;
	ew->xyz = hk->xyz ;
}

/*--------------------------------------------------------------*/
static void shoot_hit( PLAYER_WORK *ew )
{
	nako_hit( ew ) ;
}

/*==============================================================*/
/*			Mamahaha's as she dives, by step					*/
/*==============================================================*/
static void dive_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		dive_init,
		dive_move,
		type02_die,
		nako_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At Mamahaha, its vitality, box and picture by		*/
/*			strength											*/
/*--------------------------------------------------------------*/
static void dive_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *hk = ew->ef_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->vitality = ew->vital_old = ew->atck_level + 2 ;
	pshl_tbl_set( ew, ew->atck_level + 3 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	shell_char_set( ew, tbl, ew->atck_level + 4 ) ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz = hk->xyz ;
	ew->disp_flag = 1 ;
	ew->att_hit_ok = 0 ;
	ew->hit_stop = 0 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	dive_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			With Mamahaha while she dives (act 5), her pause	*/
/*			at its first hit; a pause between its hits			*/
/*--------------------------------------------------------------*/
static void dive_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *hk = ew->ef_w ;

	if( ew->dir == 0 && ( ew->hit_stop != 0 || ew->hit_stop2 != 0 || ew->att_hit_ok == -2 ) ){
		hk->timer2 = 4 ;
		ew->dir = 1 ;
	}
	if( pshl_hit_stop_ck( ew ) ) return ;
	if( hk->routine_1 != 5 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		ew->be_flag = 2 ;
		ew->hit_stop = 0 ;
		return ;
	}
	ew->xyz = hk->xyz ;
	if( hk->timer2 < 1 ) ew->xyz.x.l += hk->rate_x ;
	if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->timer2 = 2 ;
			shell_char_move( ew ) ;
			ew->hit_stop = 0 ;
			ew->att_hit_ok = 0 ;
			ew->dir = 0 ;
		}
		else if( -- ew->timer2 == 0 ){
			ew->be_flag = 1 ;
			ew->routine_0 = 1 ;
			ew->routine_1 = 0 ;
			ew->routine_2 = 0 ;
			ew->routine_3 = 0 ;
			pshl_tbl_set( ew, ew->atck_level + 3 ) ;
		}
		return ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit: its burst, if it hit, till its animation	*/
/*			ends												*/
/*--------------------------------------------------------------*/
static void type02_die( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *hk = ew->ef_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->xyz = hk->xyz ;
	if( !ew->routine_1 ){
		if( ew->att_hit_ok ){
			ew->routine_1 ++ ;
			hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
			tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
			shell_char_set( ew, tbl, ew->atck_level + 7 ) ;
		}
		else nako_hit( ew ) ;
	}
	else {
		shell_char_move( ew ) ;
		if( ew->cg_end_flag < 0 ) nako_hit( ew ) ;
	}
}

/*==============================================================*/
/*			Move 10's slash, by step							*/
/*==============================================================*/
static void slash_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		slash_init,
		slash_move,
		slash_hit,
		nako_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before her, as she is drawn; the EX move's its own	*/
/*			picture												*/
/*--------------------------------------------------------------*/
static void slash_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	PL1E_LW( w )->slash_w = ew ;
	ew->pl_adrs = w->pl_adrs ;
	ew->shell_vs_refrect = -1 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->vitality = ew->vital_old = 0 ;
	pshl_tbl_set( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	if( ew->sub_type ) shell_char_set( ew, tbl, 15 ) ;
	else shell_char_set( ew, tbl, ew->atck_level + 12 ) ;
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	slash_pos( ew, w ) ;
	ew->disp_flag = 1 ;
	ew->att_hit_ok = 0 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	ew->timer0 = 9 ;
	slash_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before her for 9 frames, held while she is in a		*/
/*			hit's pause; gone if she is hit						*/
/*--------------------------------------------------------------*/
static void slash_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( w->hit_stop2 != 0 ) return ;
	if( w->damage_flag || -- ew->timer0 == 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->disp_flag = 0 ;
		return ;
	}
	slash_pos( ew, w ) ;
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit: no longer out								*/
/*--------------------------------------------------------------*/
static void slash_hit( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_0 ++ ;
	if( w->shot_w == ew ) w->shot_w = 0 ;
	PL1E_LW( w )->slash_w = 0 ;
	w->shot_out_cnt -- ;
}

/*--------------------------------------------------------------*/
/*			Before her, by her size								*/
/*--------------------------------------------------------------*/
static void slash_pos( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( ew->rl_flag == 1 ) ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 80.0f * w->scale.x ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 80.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 52.0f * w->scale.y ) ;
}

/*==============================================================*/
/*			Mamahaha's from super combo 9, by step				*/
/*==============================================================*/
static void type04_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		sc9_init,
		sc9_move,
		nako_hit,
		nako_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At Mamahaha, its vitality and box by strength		*/
/*--------------------------------------------------------------*/
static void sc9_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *hk = ew->ef_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->disp_flag = 1 ;
	ew->dir = 0 ;
	ew->att_hit_ok = 0 ;
	ew->hit_stop = 0 ;
	ew->pl_adrs = w->pl_adrs ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->vitality = ( ew->atck_level == 2 ) ? 6 : 2 ;
	ew->vital_old = ew->vitality ;
	pshl_tbl_set( ew, ew->atck_level ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	shell_char_set( ew, tbl, 0 ) ;
	ew->obj_flag = w->obj_flag ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz = hk->xyz ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	sc9_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			With Mamahaha while she flies at the opponent		*/
/*			(act 11), her pause at its first hit; a pause		*/
/*			between its hits									*/
/*--------------------------------------------------------------*/
static void sc9_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *hk = ew->ef_w ;

	if( ew->dir == 0 && ( ew->hit_stop != 0 || ew->hit_stop2 != 0 || ew->att_hit_ok == -2 ) ){
		hk->timer2 = 4 ;
		ew->dir = 1 ;
	}
	if( pshl_hit_stop_ck( ew ) ) return ;
	if( hk->routine_0 >= 2 || hk->routine_1 != 11 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		ew->be_flag = 2 ;
		return ;
	}
	ew->xyz = hk->xyz ;
	if( hk->timer2 < 1 ){
		ew->xyz.x.l += hk->rate_x ;
		ew->xyz.y.l += hk->rate_y ;
	}
	if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->timer2 = 2 ;
			ew->hit_stop = 0 ;
			ew->att_hit_ok = 0 ;
			ew->dir = 0 ;
		}
		else if( -- ew->timer2 == 0 ){
			ew->be_flag = 1 ;
			ew->routine_0 = 1 ;
			ew->routine_1 = 0 ;
			ew->routine_2 = 0 ;
			ew->routine_3 = 0 ;
			pshl_tbl_set( ew, ew->atck_level ) ;
		}
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit: no longer out								*/
/*--------------------------------------------------------------*/
static void nako_hit( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	w->shot_out_cnt -- ;
	ew->routine_0 ++ ;
	ew->disp_flag = 0 ;
}

/*--------------------------------------------------------------*/
static void nako_free( PLAYER_WORK *ew )
{
	ew->disp_flag = 0 ;
	Push_hitck( ew ) ;
}
