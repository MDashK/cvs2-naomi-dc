/* Morrigan's Soul Fist and the Finishing Shower's shots, each with a trail that follows it. */
#include "player.h"
#include "ef_char.h"

static void pshl0e_000_move( PLAYER_WORK *ew ) ;
static void pshl0e_es_move( PLAYER_WORK *ew ) ;
static void pshl0e_000_int( PLAYER_WORK *ew ) ;
static void pshl0e_es_int( PLAYER_WORK *ew ) ;
static void pshl0e_000_mov( PLAYER_WORK *ew ) ;
static void pshl0e_es_mov( PLAYER_WORK *ew ) ;
static void pshl0e_000_die( PLAYER_WORK *ew ) ;
static void pshl0e_000_die0( PLAYER_WORK *ew ) ;
static void pshl0e_000_die1( PLAYER_WORK *ew ) ;
static void pshl0e_es_die( PLAYER_WORK *ew ) ;
static void pshl0e_es_die0( PLAYER_WORK *ew ) ;
static void pshl0e_000_ers( PLAYER_WORK *ew ) ;

/* a shot's time, vitality and speed, by strength */
typedef struct {
	Sint16	time ;
	Sint16	vital ;
	Sint32	spd ;
} SOUL_DATA ;

static SOUL_DATA soul_tbl[3] = {
	{ 56, 0, 0x40000 },
	{ 72, 0, 0x50000 },
	{ 88, 0, 0x60000 }
} ;

static SOUL_DATA shower_tbl[3] = {
	{ 72, 2, 0x60000 },
	{ 88, 3, 0x60000 },
	{ 104, 4, 0x60000 }
} ;

/****************************************************************/
/*			The Soul Fist's shot set							*/
/****************************************************************/
PLAYER_WORK *pshl0e_00_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( 0, W_SHOT, 0 ) ) ){
		ew->work_func = pshl0e_000_move ;
		ew->atck_level = w->atck_level ;
		ew->master_w = w ;
		ew->master_id = w->master_id ;
		ew->orig_combo_timer = w->orig_combo_timer ;
		ew->dm_rate = w->dm_rate ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 1 ;
		ew->pl_type = w->pl_type ;
		ew->be_flag = 1 ;
		ew->prio = 2 ;
		efct0e_set( ew ) ;
	}
	w->shot_w = ew ;
	return ew ;
}

/****************************************************************/
/*			A Finishing Shower's shot set						*/
/****************************************************************/
PLAYER_WORK *pshl0e_es_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( 0, W_SHOT, 0 ) ) ){
		ew->work_func = pshl0e_es_move ;
		ew->atck_level = w->atck_level ;
		ew->master_w = w ;
		ew->master_id = w->master_id ;
		ew->orig_combo_timer = w->orig_combo_timer ;
		ew->dm_rate = w->dm_rate ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 1 ;
		ew->pl_type = w->pl_type ;
		ew->be_flag = 1 ;
		ew->prio = 2 ;
		efct0e_set( ew ) ;
	}
	w->shot_w = ew ;
	return ew ;
}

/*==============================================================*/
/*			Each frame; gone once her work is another fighter's	*/
/*==============================================================*/
static void pshl0e_000_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl0e_000_int,
		pshl0e_000_mov,
		pshl0e_000_die,
		pshl0e_000_ers
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

static void pshl0e_es_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl0e_es_int,
		pshl0e_es_mov,
		pshl0e_es_die,
		pshl0e_000_ers
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The Soul Fist's first step: its place before her	*/
/*			hand, and its time and speed by strength			*/
/*==============================================================*/
static void pshl0e_000_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;
	SOUL_DATA *dp ;

	ew->routine_0 ++ ;
	ew->rl_flag = w->rl_flag ;
	if( ew->rl_flag ) ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 9.0f * w->scale.x ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 9.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 54.0f * w->scale.y ) ;
	dp = &soul_tbl[ew->atck_level] ;
	ew->timer0 = dp->time ;
	ew->vitality = dp->vital ;
	ew->rate_x = dp->spd ;
	if( !ew->rl_flag ) ew->rate_x = -ew->rate_x ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 54.0f * w->scale.y ) ;
	ew->pl_adrs = w->pl_adrs ;
	ew->vitality = 0 ;
	ew->vital_old = ew->vitality ;
	pshl_tbl_set( ew, 0 ) ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	shell_char_set( ew, tbl, ew->atck_level + 3 ) ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
	ew->repel_ok = 1 ;
	ew->timer1 = 0 ;
}

/*==============================================================*/
/*			A Finishing Shower's: its vitality by strength		*/
/*==============================================================*/
static void pshl0e_es_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;
	SOUL_DATA *dp ;

	ew->routine_0 ++ ;
	ew->rl_flag = w->rl_flag ;
	if( ew->rl_flag ) ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 9.0f * w->scale.x ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 9.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 54.0f * w->scale.y ) ;
	dp = &shower_tbl[ew->atck_level] ;
	ew->timer0 = dp->time ;
	ew->vitality = dp->vital ;
	ew->rate_x = dp->spd ;
	if( !ew->rl_flag ) ew->rate_x = -ew->rate_x ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 54.0f * w->scale.y ) ;
	ew->pl_adrs = w->pl_adrs ;
	ew->vital_old = ew->vitality ;
	pshl_tbl_set( ew, ew->atck_level + 3 ) ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	shell_char_set( ew, tbl, ew->atck_level + 11 ) ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->timer1 = 0 ;
}

/*==============================================================*/
/*			Its flight, till it leaves the screen or its time	*/
/*			is up (timer1 set); a pause between its hits		*/
/*==============================================================*/
static void pshl0e_000_mov( PLAYER_WORK *ew )
{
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
			pshl_tbl_set( ew, 0 ) ;
		}
		return ;
	}
	if( !screen_lr_ck( ew ) ){
		ew->disp_flag = 0 ;
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
		ew->timer1 = 1 ;
	}
	else if( ew->timer0 -- <= 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
		ew->timer1 = 1 ;
	}
	shell_char_move( ew ) ;
	ew->xyz.x.l += ew->rate_x ;
}

static void pshl0e_es_mov( PLAYER_WORK *ew )
{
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
			pshl_tbl_set( ew, ew->atck_level + 3 ) ;
		}
		return ;
	}
	if( !screen_lr_ck( ew ) ){
		ew->disp_flag = 0 ;
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
		ew->timer1 = 1 ;
	}
	else if( ew->timer0 -- <= 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
		ew->timer1 = 1 ;
	}
	shell_char_move( ew ) ;
	ew->xyz.x.l += ew->rate_x ;
}

/*==============================================================*/
/*			The Soul Fist's hit, by step						*/
/*==============================================================*/
static void pshl0e_000_die( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl0e_000_die0,
		pshl0e_000_die1
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst, or its end	*/
/*			once its time is up									*/
/*--------------------------------------------------------------*/
static void pshl0e_000_die0( PLAYER_WORK *ew )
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
	ew->spr_x1_flag = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	if( ew->timer1 == 0 ) shell_char_set( ew, tbl, 9 ) ;
	else shell_char_set( ew, tbl, 19 ) ;
	ew->scale = w->scale ;
	ew->scale.x *= 0.8f ;
	ew->scale.y *= 0.8f ;
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void pshl0e_000_die1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->disp_flag = 0 ;
	}
	shell_char_move( ew ) ;
}

/*==============================================================*/
/*			A Finishing Shower's hit, by step					*/
/*==============================================================*/
static void pshl0e_es_die( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl0e_es_die0,
		pshl0e_000_die1
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
static void pshl0e_es_die0( PLAYER_WORK *ew )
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
	ew->spr_x1_flag = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	if( ew->timer1 == 0 ) shell_char_set( ew, tbl, 14 ) ;
	else shell_char_set( ew, tbl, 20 ) ;
	ew->scale = w->scale ;
}

/*--------------------------------------------------------------*/
static void pshl0e_000_ers( PLAYER_WORK *ew )
{
	Push_hitck( ew ) ;
}
