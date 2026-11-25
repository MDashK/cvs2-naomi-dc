/* Shin Gouki's effects: works drawn from his pictures, each kind by its own steps: pieces sliding
   off both ways and fading (0, 1 and 4), one growing in and out (2), ones at twice his size (3), one
   at the screen's middle above his floor (7), and ones that follow him (5 and 6). */
#include "player.h"

static void shl45_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;
static void shl45_set2( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;
static void shl45_set3( PLAYER_WORK *w, Uint8 type ) ;
static void shl45_00_main( PLAYER_WORK *ew ) ;
static void shl45_02_main( PLAYER_WORK *ew ) ;
static void shl45_03_main( PLAYER_WORK *ew ) ;
static void shl45_04_main( PLAYER_WORK *ew ) ;
static void shl45_06_main( PLAYER_WORK *ew ) ;
static void shl45_00_init( PLAYER_WORK *ew ) ;
static void shl45_02_init( PLAYER_WORK *ew ) ;
static void shl45_03_init( PLAYER_WORK *ew ) ;
static void shl45_04_init( PLAYER_WORK *ew ) ;
static void shl45_06_init( PLAYER_WORK *ew ) ;
static void shl45_00_move( PLAYER_WORK *ew ) ;
static void shl45_02_move( PLAYER_WORK *ew ) ;
static void shl45_02_move0( PLAYER_WORK *ew ) ;
static void shl45_02_move1( PLAYER_WORK *ew ) ;
static void shl45_02_move2( PLAYER_WORK *ew ) ;
static void shl45_03_move( PLAYER_WORK *ew ) ;
static void shl45_04_move( PLAYER_WORK *ew ) ;
static void shl45_06_move( PLAYER_WORK *ew ) ;
static void shl45_die( PLAYER_WORK *ew ) ;
static void shl45_free( PLAYER_WORK *ew ) ;
static void shl45_07_main( PLAYER_WORK *ew ) ;
static void shl45_07_init( PLAYER_WORK *ew ) ;
static void shl45_07_move( PLAYER_WORK *ew ) ;
static void shl45_05_main( PLAYER_WORK *ew ) ;
static void shl45_05_init( PLAYER_WORK *ew ) ;
static void shl45_05_move( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his, by type							*/
/****************************************************************/
void shl45_ef_set( PLAYER_WORK *w, Uint8 type )
{
	switch( type ){
	case 0 :
		shl45_set3( w, 2 ) ;
		break ;
	case 1 :
		shl45_set( w, 0, 0 ) ;
		shl45_set( w, 0, 1 ) ;
		break ;
	case 2 :
		shl45_set( w, 1, 0 ) ;
		shl45_set( w, 1, 1 ) ;
		break ;
	case 3 :
		shl45_set( w, 2, 0 ) ;
		break ;
	case 4 :
		shl45_set( w, 3, 0 ) ;
		break ;
	case 5 :
		shl45_set( w, 3, 1 ) ;
		break ;
	case 6 :
		shl45_set( w, 4, 0 ) ;
		shl45_set( w, 4, 1 ) ;
		break ;
	case 7 :
		shl45_set2( w, 5, 0 ) ;
		break ;
	case 8 :
		shl45_set( w, 5, 8 ) ;
		break ;
	}
}

/* a work of kind type at his place; no 1 turns a piece the other way */
static void shl45_set( PLAYER_WORK *w, Uint8 type, Uint8 no )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl45_00_main,
		shl45_00_main,
		shl45_02_main,
		shl45_03_main,
		shl45_04_main,
		shl45_05_main
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = work_get( 0, 0, 0 ) ) ){
		ew->work_func = tbl[type] ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->xyz = w->xyz ;
		ew->type = type ;
		ew->sub_type = no ;
		ew->be_flag = 1 ;
	}
}

/* kind 7's work, in list 2 */
static void shl45_set2( PLAYER_WORK *w, Uint8 type, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = work_get( 0, 2, 0 ) ) ){
		ew->work_func = shl45_07_main ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->xyz = w->xyz ;
		ew->type = type ;
		ew->sub_type = no ;
		ew->be_flag = 1 ;
	}
}

/* kind 6's work, its picture type */
static void shl45_set3( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = work_get( 0, 0, 0 ) ) ){
		ew->work_func = shl45_06_main ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->type = type ;
		ew->be_flag = 1 ;
	}
}

/*==============================================================*/
/*			Each kind's main: gone with his work, one below him	*/
/*			in the draw order; its steps wait while the			*/
/*			opponent's sa_stop_flag is set						*/
/*==============================================================*/
static void shl45_00_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl45_00_init,
		shl45_00_move,
		shl45_die,
		shl45_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
		return ;
	}
	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio - 1 ;
	ew->scale = w->scale ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

static void shl45_02_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl45_02_init,
		shl45_02_move,
		shl45_die,
		shl45_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
		return ;
	}
	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio - 1 ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

static void shl45_03_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl45_03_init,
		shl45_03_move,
		shl45_die,
		shl45_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
		return ;
	}
	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio - 1 ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

static void shl45_04_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl45_04_init,
		shl45_04_move,
		shl45_die,
		shl45_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
		return ;
	}
	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio - 1 ;
	ew->scale = w->scale ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

/* one above him in the draw order, in his colours */
static void shl45_06_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl45_06_init,
		shl45_06_move,
		shl45_die,
		shl45_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
		return ;
	}
	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio + 1 ;
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			Each kind's start									*/
/*==============================================================*/
/* kinds 0 and 1: picture 0 or 1, see-through, sliding off and slowing, the other way for no 1 */
static void shl45_00_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, ew->type ) ;
	ew->obj_flag = OBJ_TRNSL ;
	ew->col.a = 1.0f ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->scale = w->scale ;
	ew->rl_flag = w->rl_flag ;
	ew->rate_x = 0x30000 ;
	ew->rate_gx = -0x3000 ;
	if( ew->sub_type ){
		ew->rate_x = -ew->rate_x ;
		ew->rate_gx = -ew->rate_gx ;
	}
	ew->disp_flag = 1 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
	ew->timer0 = 16 ;
}

/* kind 2: picture 3, 80 above him, from nothing */
static void shl45_02_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, 3 ) ;
	ew->obj_flag = OBJ_TRNSL | OBJ_TRNSL_MODE ;
	ew->col.a = 0.0f ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->scale = w->scale ;
	ew->scale.x = 0.0f ;
	ew->scale.y = 0.0f ;
	ew->xyz.y.w.h += 80 ;
	ew->disp_flag = 1 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	ew->timer0 = 90 ;
}

/* kind 3: picture 4 + no, at twice his size */
static void shl45_03_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, ew->sub_type + 4 ) ;
	ew->obj_flag = 0 ;
	ew->col = w->col ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->scale = w->scale ;
	ew->scale.x *= 2.0f ;
	ew->scale.y *= 2.0f ;
	ew->disp_flag = 1 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/* kind 4: picture 6, as kinds 0 and 1 */
static void shl45_04_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, 6 ) ;
	ew->obj_flag = OBJ_TRNSL ;
	ew->col.a = 1.0f ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->scale = w->scale ;
	ew->rl_flag = w->rl_flag ;
	ew->rate_x = 0x30000 ;
	ew->rate_gx = -0x3000 ;
	if( ew->sub_type ){
		ew->rate_x = -ew->rate_x ;
		ew->rate_gx = -ew->rate_gx ;
	}
	ew->disp_flag = 1 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
	ew->timer0 = 32 ;
}

/* kind 6: picture type at his place, hidden */
static void shl45_06_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, ew->type ) ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	ew->xyz = w->xyz ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 0 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/*==============================================================*/
/*			Each kind's steps									*/
/*==============================================================*/
/* kinds 0 and 1: fading for 16 frames */
static void shl45_00_move( PLAYER_WORK *ew )
{
	pl_move( ew ) ;
	ew->col.a -= 0.0625f ;
	if( ew->timer0 -- == 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/* kind 2: growing in, held, and going */
static void shl45_02_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl45_02_move0,
		shl45_02_move1,
		shl45_02_move2
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/* fading in and growing over 90 frames, but not while Sys->move_stop is set */
static void shl45_02_move0( PLAYER_WORK *ew )
{
	if( Sys->move_stop == 0 ){
		ew->col.a += 1.0f / 90.0f ;
		ew->scale.x += 1.0f / 90.0f ;
		ew->scale.y += 1.0f / 90.0f ;
		if( -- ew->timer0 <= 0 ){
			ew->timer0 = 45 ;
			ew->routine_1 ++ ;
		}
		ef_char_move2( ew ) ;
	}
}

/* growing for 45 more */
static void shl45_02_move1( PLAYER_WORK *ew )
{
	ew->scale.x += 1.0f / 90.0f ;
	ew->scale.y += 1.0f / 90.0f ;
	if( -- ew->timer0 <= 0 ){
		ew->timer0 = 90 ;
		ew->routine_1 ++ ;
	}
	ef_char_move2( ew ) ;
}

/* fading out and shrinking over 90 */
static void shl45_02_move2( PLAYER_WORK *ew )
{
	ew->col.a -= 1.0f / 90.0f ;
	ew->scale.x -= 1.0f / 90.0f ;
	ew->scale.y -= 1.0f / 90.0f ;
	if( -- ew->timer0 <= 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	ef_char_move2( ew ) ;
}

/* kind 3: till its animation ends */
static void shl45_03_move( PLAYER_WORK *ew )
{
	ef_char_move2( ew ) ;
	if( ew->cg_end_flag < 0 ) ew->routine_0 ++ ;
}

/* kind 4: fading for 32 frames */
static void shl45_04_move( PLAYER_WORK *ew )
{
	pl_move( ew ) ;
	ew->col.a -= 0.03125f ;
	if( ew->timer0 -- == 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/* kind 6: shown at his place while his frame's own_prm is set */
static void shl45_06_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( w->cg_adrs->own_prm == 0 ) ew->disp_flag = 0 ;
	else {
		ew->disp_flag = 1 ;
		ew->xyz = w->xyz ;
		ew->rl_flag = w->rl_flag ;
		ef_char_move2( ew ) ;
	}
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void shl45_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
}

static void shl45_free( PLAYER_WORK *ew )
{
	work_free( ew ) ;
}

/*==============================================================*/
/*			Kind 7: picture 7 at the screen's middle, 113		*/
/*			above his floor, at 1.4 times his size				*/
/*==============================================================*/
static void shl45_07_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl45_07_init,
		shl45_07_move,
		shl45_die,
		shl45_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
		return ;
	}
	ew->prio = 7 ;
	ew->sub_prio = w->sub_prio - 1 ;
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->scale.x *= 1.4f ;
	ew->scale.y *= 1.4f ;
	ew->xyz.x.w.h = scr_work.center_x.w.h ;
	ew->xyz.y.w.h = scr_work.quake_y / 2 + w->ground_y + 113 ;
	tbl[ew->routine_0]( ew ) ;
}

static void shl45_07_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->rl_flag = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, 7 ) ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->disp_flag = 1 ;
	ew->timer0 = 10 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
	shl45_07_move( ew ) ;
}

/* 10 frames, then till Sys->finish_timer is 0 */
static void shl45_07_move( PLAYER_WORK *ew )
{
	if( ew->timer0 == 0 ){
		if( Sys->finish_timer == 0 ){
			ew->routine_0 ++ ;
			ew->disp_flag = 0 ;
		}
	}
	else ew->timer0 -- ;
}

/*==============================================================*/
/*			Kind 5: picture 8 at his place, 4 to the side		*/
/*			while his rl_flag is set, till its animation ends	*/
/*==============================================================*/
static void shl45_05_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl45_05_init,
		shl45_05_move,
		shl45_die,
		shl45_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
		return ;
	}
	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio - 1 ;
	ew->scale = w->scale ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

static void shl45_05_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, 8 ) ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	ew->xyz = w->xyz ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->obj_flag = w->obj_flag | OBJ_TRNSL ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	if( w->rl_flag ) ew->xyz.x.w.h += ( Sint16 )( ew->scale.x * 4.0f ) ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
}

static void shl45_05_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	ew->xyz = w->xyz ;
	if( w->rl_flag ) ew->xyz.x.w.h += ( Sint16 )( ew->scale.x * 4.0f ) ;
	ef_char_move2( ew ) ;
}
