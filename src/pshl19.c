/* Rugal's shots: the Reppuken (0), the Kaiser Wave (1), the Dark Barrier (2), which sends shots
   back, special move 5's (3), special move 6's from the air (4) and the Gigantic Pressure's
   blast (5). His unk_14 holds the one that is out. */
#include "player.h"
#include "ef_char.h"
#include "pl19_def.h"

static void pshl19_move( PLAYER_WORK *ew ) ;
static void pshl19_00_move( PLAYER_WORK *ew ) ;
static void pshl19_00_int( PLAYER_WORK *ew ) ;
static void pshl19_00_mov( PLAYER_WORK *ew ) ;
static void pshl19_00_die( PLAYER_WORK *ew ) ;
static void pshl19_00_die0( PLAYER_WORK *ew ) ;
static void pshl19_00_die1( PLAYER_WORK *ew ) ;
static void pshl19_01_move( PLAYER_WORK *ew ) ;
static void pshl19_01_int( PLAYER_WORK *ew ) ;
static void pshl19_01_mov( PLAYER_WORK *ew ) ;
static void pshl19_01_die( PLAYER_WORK *ew ) ;
static void pshl19_01_die0( PLAYER_WORK *ew ) ;
static void pshl19_01_die1( PLAYER_WORK *ew ) ;
static void barrier_main( PLAYER_WORK *ew ) ;
static void pshl19_02_int( PLAYER_WORK *ew ) ;
static void pshl19_02_mov( PLAYER_WORK *ew ) ;
static void pshl19_02_mov0( PLAYER_WORK *ew ) ;
static void pshl19_02_mov1( PLAYER_WORK *ew ) ;
static void pshl19_02_pos( PLAYER_WORK *ew ) ;
static void barrier_hit( PLAYER_WORK *ew ) ;
static void pshl19_02_die0( PLAYER_WORK *ew ) ;
static void pshl19_02_die1( PLAYER_WORK *ew ) ;
static void pshl19_03_move( PLAYER_WORK *ew ) ;
static void pshl19_03_int( PLAYER_WORK *ew ) ;
static void pshl19_03_mov( PLAYER_WORK *ew ) ;
static void pshl19_03_mov00( PLAYER_WORK *ew ) ;
static void pshl19_03_mov01( PLAYER_WORK *ew ) ;
static void pshl19_03_die( PLAYER_WORK *ew ) ;
static void pshl19_04_move( PLAYER_WORK *ew ) ;
static void pshl19_04_int( PLAYER_WORK *ew ) ;
static void pshl19_04_mov( PLAYER_WORK *ew ) ;
static void pshl19_04_die( PLAYER_WORK *ew ) ;
static void pshl19_05_move( PLAYER_WORK *ew ) ;
static void pshl19_05_int( PLAYER_WORK *ew ) ;
static void pshl19_05_mov( PLAYER_WORK *ew ) ;
static void pshl19_05_die( PLAYER_WORK *ew ) ;
static void pshl19_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A shot of Rugal's set, by the move					*/
/****************************************************************/
PLAYER_WORK *pshl19_set( PLAYER_WORK *w, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( 0, W_SHOT, 0 ) ) ){
		ew->work_func = pshl19_move ;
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
		w->ef_w = ew ;
		w->shot_out_cnt ++ ;
	}
	w->shot_w = ew ;
	return ew ;
}

/*==============================================================*/
/*			Each frame, by type; gone once his work is another	*/
/*			fighter's											*/
/*==============================================================*/
static void pshl19_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl19_00_move,
		pshl19_01_move,
		barrier_main,
		pshl19_03_move,
		pshl19_04_move,
		pshl19_05_move
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			The Reppuken, by step								*/
/*==============================================================*/
static void pshl19_00_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl19_00_int,
		pshl19_00_mov,
		pshl19_00_die,
		pshl19_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At him, its speed by strength						*/
/*--------------------------------------------------------------*/
static void pshl19_00_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
	ew->repel_ok = 1 ;
	pshl_tbl_set( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	shell_char_set( ew, tbl, ew->atck_level ) ;
	ew->rl_flag = w->rl_flag ;
	if( w->rl_flag == 1 ) ew->xyz.x.w.h = w->xyz.x.w.h + 57.0f * w->scale.x ;
	else ew->xyz.x.w.h = w->xyz.x.w.h - 57.0f * w->scale.x ;
	switch( ew->atck_level ){
	case 0 :
		ew->rate_x = 0x40000 ;
		break ;
	case 1 :
		ew->rate_x = 0x50000 ;
		break ;
	case 2 :
		ew->rate_x = 0x60000 ;
		break ;
	}
	ew->rate_gx = 0 ;
	ew->rate_y = 0 ;
	ew->rate_gy = 0 ;
	if( w->rl_flag == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->rate_gx = -ew->rate_gx ;
	}
	ew->xyz = w->xyz ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/*--------------------------------------------------------------*/
/*			Its run, till it leaves the screen or his move is	*/
/*			past												*/
/*--------------------------------------------------------------*/
static void pshl19_00_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	ew->xyz.x.l += ew->rate_x ;
	if( !screen_lr_ck( ew ) ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else if( w->routine_0 != 1 && w->routine_1 != 1 ) ew->routine_0 ++ ;
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit, by step									*/
/*--------------------------------------------------------------*/
static void pshl19_00_die( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl19_00_die0,
		pshl19_00_die1
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst				*/
/*--------------------------------------------------------------*/
static void pshl19_00_die0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	ew->routine_1 ++ ;
	if( ew->refrect_flag ){
		em->shot_out_cnt -- ;
		if( em->shot_w == ew ) em->shot_w = 0 ;
	}
	else {
		w->shot_out_cnt -- ;
		w->shot_w = 0 ;
	}
	shell_char_set( ew, tbl, 14 ) ;
	if( ew == w->ef_w ) w->ef_w = 0 ;
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void pshl19_00_die1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->disp_flag = 0 ;
	}
	shell_char_move( ew ) ;
}

/*==============================================================*/
/*			The Kaiser Wave, by step							*/
/*==============================================================*/
static void pshl19_01_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl19_01_int,
		pshl19_01_mov,
		pshl19_01_die,
		pshl19_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before him for 180 frames, its vitality, box and	*/
/*			speed by strength									*/
/*--------------------------------------------------------------*/
static void pshl19_01_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL19_LOCAL *lw = PL19_LW( w ) ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
	ew->repel_ok = 1 ;
	ew->shot_take_end = 1 ;
	ew->vitality = ew->atck_level ;
	ew->vital_old = ew->vitality ;
	pshl_tbl_set( ew, ew->atck_level + 1 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	shell_char_set( ew, tbl, ew->atck_level + 3 ) ;
	ew->rl_flag = w->rl_flag ;
	switch( ew->atck_level ){
	case 0 :
		ew->rate_x = 0x50000 ;
		break ;
	case 1 :
		ew->rate_x = 0x60000 ;
		break ;
	case 2 :
		ew->rate_x = 0x70000 ;
		break ;
	}
	ew->rate_gx = 0 ;
	ew->rate_y = 0 ;
	ew->rate_gy = 0 ;
	if( w->rl_flag == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->rate_gx = -ew->rate_gx ;
	}
	if( w->rl_flag == 1 ) ew->xyz.x.w.h = w->xyz.x.w.h + 104.0f * w->scale.x ;
	else ew->xyz.x.w.h = w->xyz.x.w.h - 104.0f * w->scale.x ;
	ew->xyz.y.w.h = w->xyz.y.w.h + 72.0f * w->scale.y ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->disp_flag = 1 ;
	ew->timer0 = 180 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	ew->rate_gx = 6 ;
	lw->unk_3c6 = 0 ;
	lw->unk_3c7 = 0 ;
}

/*--------------------------------------------------------------*/
/*			Its flight, till its time is up or it leaves the	*/
/*			screen; a pause between its hits					*/
/*--------------------------------------------------------------*/
static void pshl19_01_mov( PLAYER_WORK *ew )
{
	if( pshl_hit_stop_ck( ew ) ) return ;
	if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->timer2 = 2 ;
			shell_char_move( ew ) ;
		}
		else {
			if( -- ew->timer2 == 0 ){
				ew->be_flag = 1 ;
				ew->routine_0 = 1 ;
				ew->routine_1 = 0 ;
				ew->routine_2 = 0 ;
				ew->routine_3 = 0 ;
				pshl_tbl_set( ew, ew->atck_level + 1 ) ;
			}
		}
		return ;
	}
	if( !screen_lr_ck( ew ) || ew->timer0 -- <= 0 ){
		ew->disp_flag = 0 ;
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	shell_char_move( ew ) ;
	ew->xyz.x.l += ew->rate_x ;
}

/*--------------------------------------------------------------*/
/*			Its hit, by step									*/
/*--------------------------------------------------------------*/
static void pshl19_01_die( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl19_01_die0,
		pshl19_01_die1
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst				*/
/*--------------------------------------------------------------*/
static void pshl19_01_die0( PLAYER_WORK *ew )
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
	shell_char_set( ew, tbl, 15 ) ;
	if( ew == w->ef_w ) w->ef_w = 0 ;
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void pshl19_01_die1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->disp_flag = 0 ;
	}
	shell_char_move( ew ) ;
}

/*==============================================================*/
/*			The Dark Barrier, by step							*/
/*==============================================================*/
static void barrier_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl19_02_int,
		pshl19_02_mov,
		barrier_hit,
		pshl19_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before him, small, its time by strength				*/
/*--------------------------------------------------------------*/
static void pshl19_02_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->shell_vs_refrect = -1 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	pshl_tbl_set( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	shell_char_set( ew, tbl, ew->atck_level + 6 ) ;
	ew->rl_flag = w->rl_flag ;
	pshl19_02_pos( ew ) ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->scale.x *= 0.1f ;
	ew->scale.y *= 0.1f ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	ew->rate_x = 10 ;
	ew->disp_flag = 1 ;
	switch( ew->atck_level ){
	case 0 :
		ew->timer0 = 30 ;
		break ;
	case 1 :
		ew->timer0 = 60 ;
		break ;
	case 2 :
		ew->timer0 = 75 ;
		break ;
	}
}

/*--------------------------------------------------------------*/
/*			By step: growing, then held							*/
/*--------------------------------------------------------------*/
static void pshl19_02_mov( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl19_02_mov0,
		pshl19_02_mov1
	} ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Grown to his size over 10 frames; gone once his		*/
/*			move ends or a shot meets him (his att_hit_ok)			*/
/*--------------------------------------------------------------*/
static void pshl19_02_mov0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->rate_x -- ;
	ew->scale.x += 0.1f * w->scale.y ;
	ew->scale.y += 0.1f * w->scale.y ;
	if( ew->rate_x == 0 ){
		ew->routine_1 ++ ;
		ew->scale.x = w->scale.x ;
		ew->scale.y = w->scale.y ;
	}
	if( w->damage_flag || w->att_hit_ok ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->disp_flag = 0 ;
	}
	pshl19_02_pos( ew ) ;
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Held while its time lasts and his move (special 7)	*/
/*			goes on												*/
/*--------------------------------------------------------------*/
static void pshl19_02_mov1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( -- ew->timer0 <= 0 || w->damage_flag || w->routine_2 != 7 || w->pl_sp_kind != 2 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	else {
		pshl19_02_pos( ew ) ;
		shell_char_move( ew ) ;
	}
}

/*--------------------------------------------------------------*/
/*			Its place before him								*/
/*--------------------------------------------------------------*/
static void pshl19_02_pos( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( ew->rl_flag == 1 ) ew->xyz.x.w.h = w->xyz.x.w.h + 72.0f * w->scale.x ;
	else ew->xyz.x.w.h = w->xyz.x.w.h - 72.0f * w->scale.x ;
	ew->xyz.y.w.h = w->xyz.y.w.h + 52.0f * w->scale.y ;
}

/*--------------------------------------------------------------*/
/*			Its hit, by step									*/
/*--------------------------------------------------------------*/
static void barrier_hit( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl19_02_die0,
		pshl19_02_die1
	} ;

	tbl[ew->routine_2]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its burst at his size, a sound if a shot met it		*/
/*--------------------------------------------------------------*/
static void pshl19_02_die0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_2 ++ ;
	ew->rate_x = 20 ;
	ew->scale = w->scale ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	shell_char_set( ew, tbl, 9 ) ;
	if( ew->att_hit_ok ) pl_sound_set( w, 43 ) ;
	if( ew == w->ef_w ) w->ef_w = 0 ;
}

/*--------------------------------------------------------------*/
/*			Shrunk over 20 frames, then no longer out			*/
/*--------------------------------------------------------------*/
static void pshl19_02_die1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->rate_x -- ;
	ew->scale.x -= 0.05f * w->scale.y ;
	ew->scale.y -= 0.05f * w->scale.y ;
	if( ew->rate_x == 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->disp_flag = 0 ;
		w->shot_out_cnt -- ;
		w->shot_w = 0 ;
	}
	shell_char_move( ew ) ;
}

/*==============================================================*/
/*			Special move 5's shot, by step						*/
/*==============================================================*/
static void pshl19_03_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl19_03_int,
		pshl19_03_mov,
		pshl19_03_die,
		pshl19_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before him, small									*/
/*--------------------------------------------------------------*/
static void pshl19_03_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	pshl_tbl_set( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	shell_char_set( ew, tbl, 10 ) ;
	ew->rl_flag = w->rl_flag ;
	if( w->rl_flag == 1 ) ew->xyz.x.w.h = w->xyz.x.w.h + 96.0f * w->scale.x ;
	else ew->xyz.x.w.h = w->xyz.x.w.h - 96.0f * w->scale.x ;
	ew->xyz.y.w.h = w->xyz.y.w.h + 68.0f * w->scale.y ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->scale.x *= 0.2f ;
	ew->scale.y *= 0.2f ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	ew->rate_gx = 6 ;
}

/*--------------------------------------------------------------*/
/*			By step, while it hits								*/
/*--------------------------------------------------------------*/
static void pshl19_03_mov( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl19_03_mov00,
		pshl19_03_mov01
	} ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	tbl[ew->routine_3]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Out to 116 before him, growing for 6 frames; gone	*/
/*			once his move ends or its frame says so (his cg_type)	*/
/*--------------------------------------------------------------*/
static void pshl19_03_mov00( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( !screen_lr_ck( ew ) ) ew->routine_0 ++ ;
	else if( w->damage_flag || !w->cg_type ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	if( ew->rl_flag == 1 ){
		if( ew->xyz.x.w.h >= ( Sint16 )( w->xyz.x.w.h + 116.0f * w->scale.x ) ) ew->xyz.x.w.h = w->xyz.x.w.h + 116.0f * w->scale.x ;
		else ew->xyz.x.w.h += ( Sint16 )( 4.0f * w->scale.x ) ;
	}
	else {
		if( ew->xyz.x.w.h <= ( Sint16 )( w->xyz.x.w.h - 116.0f * w->scale.x ) ) ew->xyz.x.w.h = w->xyz.x.w.h - 116.0f * w->scale.x ;
		else ew->xyz.x.w.h -= ( Sint16 )( 4.0f * w->scale.x ) ;
	}
	ew->rate_gx -- ;
	ew->scale.x *= 1.2f ;
	ew->scale.y *= 1.2f ;
	if( ew->rate_gx == 0 ){
		ew->routine_3 = 1 ;
		ew->scale.x = w->scale.x * 0.7f ;
		ew->scale.y = w->scale.y * 0.7f ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Held 116 before him									*/
/*--------------------------------------------------------------*/
static void pshl19_03_mov01( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( !screen_lr_ck( ew ) ) ew->routine_0 ++ ;
	else if( w->damage_flag || !w->cg_type ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	if( ew->rl_flag == 1 ) ew->xyz.x.w.h = w->xyz.x.w.h + 116.0f * w->scale.x ;
	else ew->xyz.x.w.h = w->xyz.x.w.h - 116.0f * w->scale.x ;
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit: no longer out								*/
/*--------------------------------------------------------------*/
static void pshl19_03_die( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( ew == w->ef_w ) w->ef_w = 0 ;
	ew->routine_0 ++ ;
	w->shot_out_cnt -- ;
}

/*==============================================================*/
/*			Special move 6's shot from the air, by step			*/
/*==============================================================*/
static void pshl19_04_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl19_04_int,
		pshl19_04_mov,
		pshl19_04_die,
		pshl19_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At him												*/
/*--------------------------------------------------------------*/
static void pshl19_04_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->vitality = ew->vital_old = 1 ;
	pshl_tbl_set( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	shell_char_set( ew, tbl, 10 ) ;
	ew->xyz = w->xyz ;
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
/*			With him till his move ends or its frame says so	*/
/*			(his cg_type); a pause between its hits				*/
/*--------------------------------------------------------------*/
static void pshl19_04_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->timer2 = 2 ;
			shell_char_move( ew ) ;
		}
		else {
			if( -- ew->timer2 == 0 ){
				ew->be_flag = 2 ;
				ew->routine_0 = 1 ;
				ew->routine_1 = 0 ;
				ew->routine_2 = 0 ;
				ew->routine_3 = 0 ;
				ew->vitality = ew->vital_old = 1 ;
				pshl_tbl_set( ew, 0 ) ;
			}
		}
		return ;
	}
	if( !screen_lr_ck( ew ) ) ew->routine_0 ++ ;
	else if( w->damage_flag || !w->cg_type ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		pshl19_04_die( ew ) ;
		return ;
	}
	else ew->xyz = w->xyz ;
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit: its shot no longer out						*/
/*--------------------------------------------------------------*/
static void pshl19_04_die( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( ew == w->ef_w ) w->ef_w = 0 ;
	ew->routine_0 ++ ;
	w->shot_out_cnt -- ;
	w->shot_w = 0 ;
}

/*==============================================================*/
/*			The Gigantic Pressure's blast, by step				*/
/*==============================================================*/
static void pshl19_05_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl19_05_int,
		pshl19_05_mov,
		pshl19_05_die,
		pshl19_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before him, half again his size, for 88 frames		*/
/*--------------------------------------------------------------*/
static void pshl19_05_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	pshl_tbl_set( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	shell_char_set( ew, tbl, ew->atck_level + 11 ) ;
	ew->rl_flag = w->rl_flag ;
	if( ew->rl_flag != 1 ) ew->xyz.x.w.h = w->xyz.x.w.h - 80.0f * w->scale.x ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + 80.0f * w->scale.x ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->scale.x *= 1.5f ;
	ew->scale.y *= 1.5f ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 32 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	ew->rate_x = 88 ;
	pl_sound_set( w, 51 ) ;
}

/*--------------------------------------------------------------*/
/*			Narrowed and stretched as its time runs out			*/
/*--------------------------------------------------------------*/
static void pshl19_05_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	if( !screen_lr_ck( ew ) ) ew->routine_0 ++ ;
	else ew->rate_x -- ;
	if( ew->rate_x < 28 ) ew->scale.x *= 0.8f ;
	if( ew->rate_x < 48 ) ew->scale.y *= 1.2f ;
	if( w->damage_flag || ew->rate_x == 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit: no longer out								*/
/*--------------------------------------------------------------*/
static void pshl19_05_die( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( ew == w->ef_w ) w->ef_w = 0 ;
	ew->routine_0 ++ ;
	w->shot_out_cnt -- ;
}

/*--------------------------------------------------------------*/
static void pshl19_ers( PLAYER_WORK *ew )
{
	Push_hitck( ew ) ;
}
