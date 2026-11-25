/* Morrigan's Soul Fist and Finishing Shower from the air: shots down at an angle, each with a
   trail that follows it, that end on the floor. */
#include "player.h"
#include "ef_char.h"

static void jsoul_main( PLAYER_WORK *ew ) ;
static void jshower_main( PLAYER_WORK *ew ) ;
static void jsoul_init( PLAYER_WORK *ew ) ;
static void jshower_init( PLAYER_WORK *ew ) ;
static void jsoul_move( PLAYER_WORK *ew ) ;
static void jshower_move( PLAYER_WORK *ew ) ;
static void jsoul_hit( PLAYER_WORK *ew ) ;
static void jsoul_hit_0( PLAYER_WORK *ew ) ;
static void jsoul_hit_1( PLAYER_WORK *ew ) ;
static void jshower_hit_0( PLAYER_WORK *ew ) ;
static void jsoul_free( PLAYER_WORK *ew ) ;

/* a shot's time, vitality and speed, by strength */
typedef struct {
	Sint16	time ;
	Sint16	vital ;
	Sint32	spd_x ;
	Sint32	spd_y ;
} JSOUL_DATA ;

static JSOUL_DATA jsoul_tbl[4] = {
	{ 56, 1, 0x30000, -0x20000 },
	{ 72, 1, 0x3c000, -0x28000 },
	{ 88, 1, 0x48000, -0x30000 },
	{ 104, 3, 0x60000, -0x20000 }
} ;

static JSOUL_DATA jshower_tbl[3] = {
	{ 72, 1, 0x48000, -0x30000 },
	{ 88, 2, 0x48000, -0x30000 },
	{ 104, 3, 0x48000, -0x30000 }
} ;

/****************************************************************/
/*			The Soul Fist's shot set, in the air				*/
/****************************************************************/
PLAYER_WORK *shl14_jsoul_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = shot_get( 0, W_SHOT, 0 ) ) ){
		ew->work_func = jsoul_main ;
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
		shl14_back_set( ew ) ;
	}
	w->shot_w = ew ;
	return ew ;
}

/****************************************************************/
/*			A Finishing Shower's shot set, in the air			*/
/****************************************************************/
PLAYER_WORK *shl14_jshower_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = shot_get( 0, W_SHOT, 0 ) ) ){
		ew->work_func = jshower_main ;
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
		shl14_back_set( ew ) ;
	}
	w->shot_w = ew ;
	return ew ;
}

/*==============================================================*/
/*			Each frame; gone once her work is another fighter's	*/
/*==============================================================*/
static void jsoul_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		jsoul_init,
		jsoul_move,
		jsoul_hit,
		jsoul_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) shot_free( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

static void jshower_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		jshower_init,
		jshower_move,
		jsoul_hit,
		jsoul_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) shot_free( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The Soul Fist's first step: its time and speed by	*/
/*			strength, and its place before her hand				*/
/*==============================================================*/
static void jsoul_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;
	JSOUL_DATA *dp ;

	ew->routine_0 ++ ;
	ew->rl_flag = w->rl_flag ;
	dp = &jsoul_tbl[ew->atck_level] ;
	ew->timer0 = dp->time ;
	ew->vitality = dp->vital ;
	ew->rate_x = dp->spd_x ;
	ew->rate_y = dp->spd_y ;
	if( w->rl_flag == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 45.0f * w->scale.x ) ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 45.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 80.0f * w->scale.y ) ;
	ew->pl_adrs = w->pl_adrs ;
	ew->vitality = 0 ;
	ew->vital_old = ew->vitality ;
	pl_box_change( ew, 2 ) ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, ew->atck_level + 6 ) ;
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
static void jshower_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;
	JSOUL_DATA *dp ;

	ew->routine_0 ++ ;
	ew->rl_flag = w->rl_flag ;
	dp = &jshower_tbl[ew->atck_level] ;
	ew->timer0 = dp->time ;
	ew->vitality = dp->vital ;
	ew->rate_x = dp->spd_x ;
	ew->rate_y = dp->spd_y ;
	if( w->rl_flag == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 45.0f * w->scale.x ) ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 45.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 80.0f * w->scale.y ) ;
	ew->pl_adrs = w->pl_adrs ;
	ew->vital_old = ew->vitality ;
	pl_box_change( ew, ew->atck_level + 6 ) ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, ew->atck_level + 15 ) ;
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
/*			Its flight, till it leaves the screen, its time is	*/
/*			up (timer1 set) or it reaches the floor; a pause	*/
/*			between its hits									*/
/*==============================================================*/
static void jsoul_move( PLAYER_WORK *ew )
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
			pl_box_change( ew, 0 ) ;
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
		ew->timer1 = 1 ;
	}
	else if( ew->xyz.y.w.h <= w->ground_y ){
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

static void jshower_move( PLAYER_WORK *ew )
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
			pl_box_change( ew, ew->atck_level + 6 ) ;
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
		ew->timer1 = 1 ;
	}
	else if( ew->xyz.y.w.h <= w->ground_y ){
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
/*			The hit of either, by step							*/
/*==============================================================*/
static void jsoul_hit( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		jsoul_hit_0,
		jsoul_hit_1
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/* the Finishing Shower's own hit steps, which nothing reads: its shots take the Soul Fist's */
static void ( *jshower_hit_tbl[] )( PLAYER_WORK *ew ) = {
	jshower_hit_0,
	jsoul_hit_1
} ;

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst, or its end	*/
/*			once its time is up									*/
/*--------------------------------------------------------------*/
static void jsoul_hit_0( PLAYER_WORK *ew )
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
	if( ew->timer1 == 0 ) ef_char_set( ew, tbl, 10 ) ;
	else ef_char_set( ew, tbl, 21 ) ;
	ew->scale = w->scale ;
	ew->scale.x *= 0.8f ;
	ew->scale.y *= 0.8f ;
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void jsoul_hit_1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->disp_flag = 0 ;
	}
	ef_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
static void jshower_hit_0( PLAYER_WORK *ew )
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
	if( ew->timer1 == 0 ) ef_char_set( ew, tbl, 18 ) ;
	else ef_char_set( ew, tbl, 22 ) ;
	ew->scale = w->scale ;
}

/*--------------------------------------------------------------*/
static void jsoul_free( PLAYER_WORK *ew )
{
	shot_free( ew ) ;
}
