/* Iori's shots: the Yami Barai (0), which runs along the floor leaving flames, and the Saika's
   flame (1), which at level 1 leaves a pillar of flame and at levels 2 and 3 a run of them,
   pillars which catch the opponent. */
#include "player.h"
#include "ef_char.h"
#include "pl11_def.h"

static void yasakazuki_set( PLAYER_WORK *sw ) ;
static void yasakazuki_move( PLAYER_WORK *ew ) ;
static void yasakazuki_int( PLAYER_WORK *ew ) ;
static void yasakazuki_mov( PLAYER_WORK *ew ) ;
static void yasakazuki_die( PLAYER_WORK *ew ) ;
static PLAYER_WORK *pshl11_02_set( PLAYER_WORK *sw, Uint8 type ) ;
static void pshl11_00_move( PLAYER_WORK *ew ) ;
static void pshl11_01_move( PLAYER_WORK *ew ) ;
static void pshl11_02_move( PLAYER_WORK *ew ) ;
static void pshl11_00_int( PLAYER_WORK *ew ) ;
static void pshl11_01_int( PLAYER_WORK *ew ) ;
static void pshl11_02_int( PLAYER_WORK *ew ) ;
static void pshl11_00_mov( PLAYER_WORK *ew ) ;
static void pshl11_01_mov( PLAYER_WORK *ew ) ;
static void pshl11_02_mov( PLAYER_WORK *ew ) ;
static void pshl11_00_die( PLAYER_WORK *ew ) ;
static void pshl11_00_die0( PLAYER_WORK *ew ) ;
static void pshl11_00_die1( PLAYER_WORK *ew ) ;
static void pshl11_01_die( PLAYER_WORK *ew ) ;
static void pshl11_01_die0( PLAYER_WORK *ew ) ;
static void pshl11_01_die1( PLAYER_WORK *ew ) ;
static void pshl11_02_die( PLAYER_WORK *ew ) ;
static void pshl11_02_die0( PLAYER_WORK *ew ) ;
static void pshl11_02_die1( PLAYER_WORK *ew ) ;
static void pshl11_ers( PLAYER_WORK *ew ) ;

/*==============================================================*/
/*			The run of pillars left by the Saika's flame sw at	*/
/*			levels 2 and 3: unseen, it goes on along the floor	*/
/*==============================================================*/
static void yasakazuki_set( PLAYER_WORK *sw )
{
	PLAYER_WORK *w = sw->master_w ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( 0, W_SHOT, 0 ) ) ){
		ew->work_func = yasakazuki_move ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->master_id = sw->master_id ;
		ew->dm_rate = sw->dm_rate ;
		ew->xyz = sw->xyz ;
		ew->char_side = sw->char_side ;
		ew->atck_level = sw->atck_level ;
		ew->orig_combo_timer = sw->orig_combo_timer ;
		ew->sub_no = sw->sub_no ;
		ew->type = 0 ;
		ew->be_flag = 1 ;
		ew->prio = 2 ;
		ew->rl_flag = sw->rl_flag ;
	}
}

/*--------------------------------------------------------------*/
/*			Each frame, drawn as he is, while the screen is not	*/
/*			stopped												*/
/*--------------------------------------------------------------*/
static void yasakazuki_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		yasakazuki_int,
		yasakazuki_mov,
		yasakazuki_die,
		pshl11_ers
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( ew->pl_type != w->pl_type ){
		Push_hitck( ew ) ;
		return ;
	}
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	if( !pl_sa_freeze_ck() ) tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its pillars, 4 at level 2 and 8 at level 3, and its	*/
/*			speed											*/
/*--------------------------------------------------------------*/
static void yasakazuki_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_0 ++ ;
	if( ew->atck_level == 1 ) ew->timer0 = 4 ;
	else ew->timer0 = 8 ;
	ew->timer1 = 1 ;
	if( ew->rl_flag == 0 ) ew->rate_x = -0x48000 ;
	else ew->rate_x = 0x48000 ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->disp_flag = 0 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
}

/*--------------------------------------------------------------*/
/*			A pillar every 10 frames till they are all out		*/
/*--------------------------------------------------------------*/
static void yasakazuki_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( ew->cg_end_flag < 0 ) ew->routine_0 ++ ;
	else if( -- ew->timer1 == 0 ){
		w->shot_out_cnt ++ ;
		if( -- ew->timer0 == 0 ) ew->routine_0 ++ ;
		pshl11_02_set( ew, ew->timer0 & 1 ) ;
		ew->timer1 = 10 ;
	}
	ew->xyz.x.l += ew->rate_x ;
}

/*--------------------------------------------------------------*/
static void yasakazuki_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
}

/****************************************************************/
/*			A shot of Iori's set, by type						*/
/****************************************************************/
PLAYER_WORK *pshl11_set( PLAYER_WORK *w, Uint8 type )
{
	static void ( *main_tbl[] )( PLAYER_WORK *ew ) = {
		pshl11_00_move,
		pshl11_01_move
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
		ew->master_id = w->master_id ;
		ew->dm_rate = w->dm_rate ;
		ew->orig_combo_timer = w->orig_combo_timer ;
		ew->be_flag = 1 ;
		ew->prio = 2 ;
	}
	w->shot_w = ew ;
	return ew ;
}

/*==============================================================*/
/*			A pillar of flame where the shot sw is				*/
/*==============================================================*/
static PLAYER_WORK *pshl11_02_set( PLAYER_WORK *sw, Uint8 type )
{
	PLAYER_WORK *w = sw->master_w ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( 0, W_SHOT, 0 ) ) ){
		ew->work_func = pshl11_02_move ;
		ew->master_w = w ;
		ew->pl_type = sw->pl_type ;
		ew->char_side = sw->char_side ;
		ew->spr_x1_flag = sw->spr_x1_flag ;
		ew->type = type ;
		ew->atck_level = sw->atck_level ;
		ew->master_id = sw->master_id ;
		ew->dm_rate = sw->dm_rate ;
		ew->orig_combo_timer = sw->orig_combo_timer ;
		ew->be_flag = 1 ;
		ew->prio = sw->prio ;
		ew->xyz = sw->xyz ;
		ew->rl_flag = sw->rl_flag ;
	}
	w->shot_w = ew ;
	return ew ;
}

/*==============================================================*/
/*			Each frame; gone once his work is another fighter's	*/
/*==============================================================*/
static void pshl11_00_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl11_00_int,
		pshl11_00_mov,
		pshl11_00_die,
		pshl11_ers
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

static void pshl11_01_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl11_01_int,
		pshl11_01_mov,
		pshl11_01_die,
		pshl11_ers
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

static void pshl11_02_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl11_02_int,
		pshl11_02_mov,
		pshl11_02_die,
		pshl11_ers
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The Yami Barai's first step: before his hand, its	*/
/*			picture and speed by strength						*/
/*==============================================================*/
static void pshl11_00_int( PLAYER_WORK *ew )
{
	static const Sint32 spd_tbl[3] = { 0x30000, 0x40000, 0x50000 } ;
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
	ew->rate_x = spd_tbl[ew->atck_level] ;
	ew->rate_y = 0 ;
	if( w->rl_flag == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 48.0f * w->scale.x ) ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 48.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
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
/*			The Saika's flame: before his hand, for a time by	*/
/*			strength											*/
/*==============================================================*/
static void pshl11_01_int( PLAYER_WORK *ew )
{
	static const Sint32 spd_tbl[3] = { 0x30000, 0x30000, 0x30000 } ;
	static const Sint16 time_tbl[3] = { 15, 15, 15 } ;
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	pshl_tbl_set( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	shell_char_set( ew, tbl, 3 ) ;
	ew->rate_x = spd_tbl[ew->atck_level] ;
	ew->rate_y = 0 ;
	if( w->rl_flag == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 48.0f * w->scale.x ) ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 48.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->timer0 = time_tbl[ew->atck_level] ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/*==============================================================*/
/*			A pillar's: still, its picture by type; it hits		*/
/*			only while the opponent can be hit					*/
/*==============================================================*/
static void pshl11_02_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	pshl_tbl_set( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	if( ew->type == 0 ) shell_char_set( ew, tbl, 4 ) ;
	else shell_char_set( ew, tbl, 6 ) ;
	ew->rate_x = 0 ;
	ew->rate_y = 0 ;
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
	if( em->dm_hold_flag ) ew->hit_end_flag = 1 ;
	else ew->hit_end_flag = 0 ;
}

/*==============================================================*/
/*			The Yami Barai's run, till it leaves the screen or	*/
/*			its time is up; a flame left where its frame says	*/
/*==============================================================*/
static void pshl11_00_mov( PLAYER_WORK *ew )
{
	if( pshl_hit_stop_ck( ew ) ) return ;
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
	shell_char_move( ew ) ;
	if( ew->cg_type ){
		ew->cg_type = 0 ;
		yami_kasu11_set( ew ) ;
	}
	ew->xyz.x.l += ew->rate_x ;
}

/*==============================================================*/
/*			The Saika flame's, the same							*/
/*==============================================================*/
static void pshl11_01_mov( PLAYER_WORK *ew )
{
	if( pshl_hit_stop_ck( ew ) ) return ;
	if( !screen_lr_ck( ew ) ){
		ew->disp_flag = 0 ;
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 1 ;
	}
	else if( ew->timer0 -- <= 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	shell_char_move( ew ) ;
	if( ew->cg_type ){
		ew->cg_type = 0 ;
		yami_kasu11_set( ew ) ;
	}
	ew->xyz.x.l += ew->rate_x ;
}

/*==============================================================*/
/*			A pillar's, till its animation ends					*/
/*==============================================================*/
static void pshl11_02_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	if( em->dm_hold_flag ) ew->hit_end_flag = 1 ;
	else ew->hit_end_flag = 0 ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	shell_char_move( ew ) ;
}

/*==============================================================*/
/*			The Yami Barai's hit, by step						*/
/*==============================================================*/
static void pshl11_00_die( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl11_00_die0,
		pshl11_00_die1
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst				*/
/*--------------------------------------------------------------*/
static void pshl11_00_die0( PLAYER_WORK *ew )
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
	shell_char_set( ew, tbl, 7 ) ;
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void pshl11_00_die1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	shell_char_move( ew ) ;
}

/*==============================================================*/
/*			The Saika flame's end, by step						*/
/*==============================================================*/
static void pshl11_01_die( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl11_01_die0,
		pshl11_01_die1
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its time up: a pillar at level 1, a run of them		*/
/*			above												*/
/*--------------------------------------------------------------*/
static void pshl11_01_die0( PLAYER_WORK *ew )
{
	ew->disp_flag = 0 ;
	ew->routine_0 ++ ;
	if( ew->atck_level == 0 ) pshl11_02_set( ew, 0 ) ;
	else yasakazuki_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit: no longer out								*/
/*--------------------------------------------------------------*/
static void pshl11_01_die1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	w->disp_flag = 0 ;
	ew->routine_0 ++ ;
	if( ew->refrect_flag ){
		em->shot_out_cnt -- ;
		if( em->shot_w == ew ) em->shot_w = 0 ;
	}
	else {
		w->shot_out_cnt -- ;
		w->shot_w = 0 ;
	}
}

/*==============================================================*/
/*			A pillar's hit, by step								*/
/*==============================================================*/
static void pshl11_02_die( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl11_02_die0,
		pshl11_02_die1
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Once its animation ends: the opponent caught, if it	*/
/*			is in the reaction to it and none holds it yet, and	*/
/*			held for a time by strength; else its end			*/
/*--------------------------------------------------------------*/
static void pshl11_02_die0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;
	PL11_LOCAL *lw = PL11_LW( w ) ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	if( ew->cg_end_flag < 0 ){
		if( em->dam_r_no == 9 && em->dam_type == 37 && lw->flame_hold_flag == 0 ){
			lw->flame_hold_flag ++ ;
			switch( ew->atck_level ){
			case 0 :
				em->timer1 = 3 ;
				break ;
			case 1 :
				em->timer1 = 4 ;
				break ;
			case 2 :
				em->timer1 = 5 ;
				break ;
			}
			ew->routine_1 ++ ;
			hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
			tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
			ew->xyz.x.w.h = em->xyz.x.w.h ;
			ew->prio = 5 ;
			shell_char_set( ew, tbl, 5 ) ;
		}
		else {
			ew->routine_0 ++ ;
			ew->routine_1 = 0 ;
			w->shot_out_cnt -- ;
			w->shot_w = 0 ;
		}
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			With the opponent while it is held					*/
/*--------------------------------------------------------------*/
static void pshl11_02_die1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;
	PL11_LOCAL *lw = PL11_LW( w ) ;

	if( em->down_flag || em->dam_type != 37 || !em->dm_hold_flag ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		lw->flame_hold_flag = 0 ;
		w->shot_out_cnt -- ;
		w->shot_w = 0 ;
	}
	else {
		shell_char_move( ew ) ;
		ew->xyz.x.w.h = em->xyz.x.w.h ;
	}
}

/*--------------------------------------------------------------*/
static void pshl11_ers( PLAYER_WORK *ew )
{
	Push_hitck( ew ) ;
}
