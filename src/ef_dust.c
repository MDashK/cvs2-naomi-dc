/* The dust where a fighter lands, is slammed down or hits the screen's side, and the pad's shake
   with it: an effect that steps through a few pictures of the scene's models. */
#include "player.h"

/* a kind of dust */
typedef struct DUST_DATA {
	Sint8	no ;		/* 000: its first picture */
	Sint8	unk_01 ;
	Sint8	prio ;		/* 002: the priority it is drawn at */
	Sint8	trnsl ;		/* 003: how it is blended, 5 not at all */
	Sint8	cnt ;		/* 004: its pictures */
	Sint8	wait ;		/* 005: the frames each is shown */
	Sint32	rot ;		/* 008: its turn */
	Float	sx, sy ;	/* 00c: its scale */
} DUST_DATA ;

static void dust_set( PLAYER_WORK *w, Sint16 x, Sint16 y, int kind ) ;
static void dust_main( PLAYER_WORK *ew ) ;

/* the landings', a slam's and the wall's */
static DUST_DATA dust_tbl[5] = {
	{  16, 0, 6, 5, 16, 2,     0, 10.0f,  8.0f },
	{ 115, 0, 6, 1,  8, 2,     0,  3.0f,  6.0f },
	{  16, 0, 6, 5, 16, 1,     0,  5.74f, 5.6f },
	{ 115, 0, 6, 1,  8, 2, 16384,  3.0f,  6.0f },
	{ 115, 0, 3, 1,  8, 2,     0,  4.0f, 10.0f },
} ;


/****************************************************************/
/*			A heavy landing's dust, with the pad's shake		*/
/****************************************************************/
void ef_land_shake_set( PLAYER_WORK *w, Sint16 x, Sint16 y )
{
	vib_req( w->pl_index, 4 ) ;
	dust_set( w, x, y, 0 ) ;
}

/****************************************************************/
/*			The dust as someone is slammed down					*/
/****************************************************************/
void ef_slam_set( PLAYER_WORK *w, Sint16 x, Sint16 y )
{
	vib_req( w->pl_index, 4 ) ;
	dust_set( w, x, y, 1 ) ;
	dust_set( w, x, y, 0 ) ;
}

/****************************************************************/
/*			The landing's dust									*/
/****************************************************************/
void pl_land_ef_set( PLAYER_WORK *w, Sint16 x, Sint16 y )
{
	dust_set( w, x, y, 2 ) ;
}

/****************************************************************/
/*			The dust as someone hits the screen's side			*/
/****************************************************************/
void ef_wall_set( PLAYER_WORK *w, Sint16 x, Sint16 y )
{
	vib_req( w->pl_index, 4 ) ;
	dust_set( w, x, y, 3 ) ;
}

/****************************************************************/
/*			A blow's spark, with the pad's shake				*/
/****************************************************************/
void ef_blow_set( PLAYER_WORK *w, Sint16 x, Sint16 y )
{
#ifdef CVS2_REV2
	vib_req( w->char_side, 4 ) ;	/* the side of the effect's fighter */
#else
	vib_req( w->pl_index, 4 ) ;
#endif
	ef_blow_spark_set( w, x, y ) ;
}

/*==============================================================*/
/*			A dust of its kind, x and y from the fighter (the	*/
/*			wall's at the screen's side)						*/
/*==============================================================*/
static void dust_set( PLAYER_WORK *w, Sint16 x, Sint16 y, int kind )
{
	PLAYER_WORK *ew ;
	DUST_DATA *dd ;

	if( ( ew = work_get( 0, 3, 0 ) ) == 0 ) return ;
	ew->work_func = dust_main ;
	ew->master_w = w ;
	ew->pl_type = w->pl_type ;
	ew->char_side = w->pl_index ;
	dd = &dust_tbl[kind] ;
	ew->obj_flag = 0 ;
	ew->type = kind ;
	ew->timer0 = 0 ;
	ew->timer1 = dd->wait ;
	ew->dir = dd->cnt ;
	ew->sub_no = dd->no ;
	ew->obj_no = ew->sub_no ;
	ew->obj = effect_head->obj[ew->sub_no] ;
	ew->prio = dd->prio ;
	if( kind == 3 ){
		ew->xyz.x.w.h = scr_work.center_x.w.h + ( w->rl_flag == 0 ? -192 : 192 ) ;
		ew->xyz.y.w.h = w->xyz.y.w.h + y ;
	} else {
		ew->xyz.x.w.h = w->xyz.x.w.h + ( w->rl_flag == 0 ? x : -x ) ;
		ew->xyz.y.w.h = w->xyz.y.w.h + y ;
	}
	ew->scale.x = dd->sx ;
	ew->scale.y = dd->sy ;
	ew->scale.z = 1.0f ;
	ew->rl_flag = 0 ;
	if( kind == 3 ) ew->rl_flag = w->rl_flag ;
	ew->disp_ang = dd->rot ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = dd->trnsl ;
	if( ew->trnsl_dst != 5 ) ew->obj_flag |= OBJ_TRNSL_MODE ;
}

/*==============================================================*/
/*			Its pictures in turn, then freed					*/
/*==============================================================*/
static void dust_main( PLAYER_WORK *ew )
{
	if( ew->timer0 >= ew->dir * ew->timer1 ){
		ew->disp_flag = 0 ;
		work_free( ew ) ;
		return ;
	}
	ew->disp_flag = 1 ;
	ew->obj_no = ew->sub_no + ew->timer0 / ew->timer1 ;
	ew->obj = effect_head->obj[ew->sub_no + ew->timer0 / ew->timer1] ;
	if( ew->type == 3 ) ew->xyz.x.w.h = scr_work.center_x.w.h + ( ew->rl_flag == 0 ? -192 : 192 ) ;
	ew->timer0 ++ ;
}
