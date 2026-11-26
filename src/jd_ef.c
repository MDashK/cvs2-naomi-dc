/* The flash of a just defend: three pictures of the scene's models that swell, stretch and fade
   by tables of points, in front of the fighter. */
#include "player.h"

static void jd_ef_one_set( PLAYER_WORK *w, Sint16 x, Sint16 y, int kind ) ;
static void jd_ef_main( PLAYER_WORK *ew ) ;

/* each picture's width and height, and the last two's brightness, by frame, in sixteenths */
static TBL_POINT jd_sx0[4] = { { 24, 0 }, { 48, 1 }, { 52, 2 }, { 80, 12 } } ;
static TBL_POINT jd_sy0[4] = { { 38, 0 }, { 48, 1 }, { 52, 2 }, {  0, 12 } } ;
static TBL_POINT jd_sx1[3] = { { 33, 0 }, { 48, 2 }, { 60, 10 } } ;
static TBL_POINT jd_sy1[3] = { { 33, 0 }, { 48, 2 }, { 60, 10 } } ;
static TBL_POINT jd_col1[2] = { { 16, 5 }, {  0, 12 } } ;
static TBL_POINT jd_sx2[3] = { { 24, 0 }, { 48, 3 }, { 72, 9 } } ;
static TBL_POINT jd_sy2[3] = { { 38, 0 }, { 48, 3 }, { 57, 9 } } ;
static TBL_POINT jd_col2[2] = { { 16, 3 }, {  0, 10 } } ;

/* a picture's tables start at its dir */
static TBL_POINT *jd_tbl[8] = { jd_sx0, jd_sy0, jd_sx1, jd_sy1, jd_col1, jd_sx2, jd_sy2, jd_col2 } ;
static Sint8 jd_cnt[8] = { 4, 4, 3, 3, 2, 3, 3, 2 } ;


/****************************************************************/
/*			The just defend's flash								*/
/****************************************************************/
void jd_ef_set( PLAYER_WORK *w, Sint16 x, Sint16 y )
{
	jd_ef_one_set( w, x, y, 0 ) ;
	jd_ef_one_set( w, x, y, 1 ) ;
	jd_ef_one_set( w, x, y, 2 ) ;
}

/*==============================================================*/
/*			One of its pictures, in front of the fighter		*/
/*==============================================================*/
static void jd_ef_one_set( PLAYER_WORK *w, Sint16 x, Sint16 y, int kind )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 3, 0 ) ) == 0 ) return ;
	ew->work_func = jd_ef_main ;
	ew->master_w = w ;
	ew->pl_type = w->pl_type ;
	ew->char_side = w->pl_index ;
	ew->obj_flag = 0 ;
	/* an effect's bytes: type its kind, sub_no its model, dir its row of jd_tbl */
	ew->type = kind ;
	ew->timer1 = ew->timer0 = 0 ;
	switch( kind ){
	case 0 :
		ew->dir = 0 ;
		ew->sub_no = 123 ;
		ew->prio = 1 ;
		break ;
	case 1 :
		ew->dir = 2 ;
		ew->sub_no = 124 ;
		ew->prio = 1 ;
		break ;
	case 2 :
		ew->sub_no = 127 ;
		ew->prio = 2 ;
		ew->dir = 5 ;
		break ;
	}
	ew->obj_no = ew->sub_no ;
	ew->obj = effect_head->obj[ew->sub_no] ;
	if( w->rl_flag ) ew->xyz.x.w.h = w->xyz.x.w.h + 40 ;
	else ew->xyz.x.w.h = w->xyz.x.w.h - 40 ;
	if( w->stand_flag ) ew->xyz.y.w.h = w->xyz.y.w.h + 48 ;
	else ew->xyz.y.w.h = w->xyz.y.w.h + 64 ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_ang = 0 ;
	ew->obj_flag |= OBJ_TRNSL_MODE ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/*==============================================================*/
/*			Its size and brightness by frame, then freed		*/
/*==============================================================*/
static void jd_ef_main( PLAYER_WORK *ew )
{
	TBL_POINT **tbl ;
	Sint8 *cnt ;

	if( ew->timer0 >= 13 ){
		ew->disp_flag = 0 ;
		Push_work( ew ) ;
		return ;
	}
	ew->disp_flag = 1 ;
	tbl = &jd_tbl[ew->dir] ;
	cnt = &jd_cnt[ew->dir] ;
	ew->scale.x = motion_float_liner( tbl[0], ew->timer0, cnt[0] ) / 16.0f ;
	ew->scale.y = motion_float_liner( tbl[1], ew->timer0, cnt[1] ) / 16.0f ;
	if( ew->type ){
		ew->obj_flag |= OBJ_FADE ;
		ew->col.r = ew->col.g = ew->col.b = motion_float_liner( tbl[2], ew->timer0, cnt[2] ) / 16.0f ;
	}
	ew->timer0 ++ ;
}
