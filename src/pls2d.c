/* Shin Gouki's effects: works drawn from his pictures, each kind by its own steps: pieces sliding
   off both ways and fading (0, 1 and 4), one growing in and out (2), ones at twice his size (3), one
   at the screen's middle above his floor (7), and ones that follow him (5 and 6). */
#include "player.h"

static void free_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;
static void free_set2( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;
static void efct_set( PLAYER_WORK *w, Uint8 type ) ;
static void pls2d_fr1_move( PLAYER_WORK *ew ) ;
static void pls2d_fr2_move( PLAYER_WORK *ew ) ;
static void pls2d_fr3_move( PLAYER_WORK *ew ) ;
static void pls2d_fr4_move( PLAYER_WORK *ew ) ;
static void pls2d_move( PLAYER_WORK *ew ) ;
static void pls2d_fr1_int( PLAYER_WORK *ew ) ;
static void pls2d_fr2_int( PLAYER_WORK *ew ) ;
static void pls2d_fr3_int( PLAYER_WORK *ew ) ;
static void pls2d_fr4_int( PLAYER_WORK *ew ) ;
static void pls2d_int( PLAYER_WORK *ew ) ;
static void pls2d_fr1_mov( PLAYER_WORK *ew ) ;
static void shl45_02_move( PLAYER_WORK *ew ) ;
static void pls2d_fr2_mov0( PLAYER_WORK *ew ) ;
static void pls2d_fr2_mov1( PLAYER_WORK *ew ) ;
static void pls2d_fr2_mov2( PLAYER_WORK *ew ) ;
static void pls2d_fr3_mov( PLAYER_WORK *ew ) ;
static void pls2d_fr4_mov( PLAYER_WORK *ew ) ;
static void pls2d_mov( PLAYER_WORK *ew ) ;
static void pls2d_die( PLAYER_WORK *ew ) ;
static void pls2d_ers( PLAYER_WORK *ew ) ;
static void pls2d_fr5_move( PLAYER_WORK *ew ) ;
static void shl45_07_init( PLAYER_WORK *ew ) ;
static void shl45_07_move( PLAYER_WORK *ew ) ;
static void pls2d_fr6_move( PLAYER_WORK *ew ) ;
static void pls2d_fr6_int( PLAYER_WORK *ew ) ;
static void pls2d_fr6_mov( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his, by type							*/
/****************************************************************/
void pls2d_set( PLAYER_WORK *w, Uint8 type )
{
	switch( type ){
	case 0 :
		efct_set( w, 2 ) ;
		break ;
	case 1 :
		free_set( w, 0, 0 ) ;
		free_set( w, 0, 1 ) ;
		break ;
	case 2 :
		free_set( w, 1, 0 ) ;
		free_set( w, 1, 1 ) ;
		break ;
	case 3 :
		free_set( w, 2, 0 ) ;
		break ;
	case 4 :
		free_set( w, 3, 0 ) ;
		break ;
	case 5 :
		free_set( w, 3, 1 ) ;
		break ;
	case 6 :
		free_set( w, 4, 0 ) ;
		free_set( w, 4, 1 ) ;
		break ;
	case 7 :
		free_set2( w, 5, 0 ) ;
		break ;
	case 8 :
		free_set( w, 5, 8 ) ;
		break ;
	}
}

/* a work of kind type at his place; no 1 turns a piece the other way */
static void free_set( PLAYER_WORK *w, Uint8 type, Uint8 no )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls2d_fr1_move,
		pls2d_fr1_move,
		pls2d_fr2_move,
		pls2d_fr3_move,
		pls2d_fr4_move,
		pls2d_fr6_move
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 0, 0 ) ) ){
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
static void free_set2( PLAYER_WORK *w, Uint8 type, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 2, 0 ) ) ){
		ew->work_func = pls2d_fr5_move ;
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
static void efct_set( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 0, 0 ) ) ){
		ew->work_func = pls2d_move ;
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
static void pls2d_fr1_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls2d_fr1_int,
		pls2d_fr1_mov,
		pls2d_die,
		pls2d_ers
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio - 1 ;
	ew->scale = w->scale ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

static void pls2d_fr2_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls2d_fr2_int,
		shl45_02_move,
		pls2d_die,
		pls2d_ers
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio - 1 ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

static void pls2d_fr3_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls2d_fr3_int,
		pls2d_fr3_mov,
		pls2d_die,
		pls2d_ers
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio - 1 ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

static void pls2d_fr4_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls2d_fr4_int,
		pls2d_fr4_mov,
		pls2d_die,
		pls2d_ers
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio - 1 ;
	ew->scale = w->scale ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

/* one above him in the draw order, in his colours */
static void pls2d_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls2d_int,
		pls2d_mov,
		pls2d_die,
		pls2d_ers
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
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
static void pls2d_fr1_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, ew->type ) ;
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
static void pls2d_fr2_int( PLAYER_WORK *ew )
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
	ef_char_set( ew, tbl, 3 ) ;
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
static void pls2d_fr3_int( PLAYER_WORK *ew )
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
	ef_char_set( ew, tbl, ew->sub_type + 4 ) ;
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
static void pls2d_fr4_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, 6 ) ;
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
static void pls2d_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, ew->type ) ;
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
static void pls2d_fr1_mov( PLAYER_WORK *ew )
{
	pl_rate_add( ew ) ;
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
		pls2d_fr2_mov0,
		pls2d_fr2_mov1,
		pls2d_fr2_mov2
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/* fading in and growing over 90 frames, but not while Sys->move_stop is set */
static void pls2d_fr2_mov0( PLAYER_WORK *ew )
{
	if( Sys->move_stop == 0 ){
		ew->col.a += 1.0f / 90.0f ;
		ew->scale.x += 1.0f / 90.0f ;
		ew->scale.y += 1.0f / 90.0f ;
		if( -- ew->timer0 <= 0 ){
			ew->timer0 = 45 ;
			ew->routine_1 ++ ;
		}
		ef_char_move( ew ) ;
	}
}

/* growing for 45 more */
static void pls2d_fr2_mov1( PLAYER_WORK *ew )
{
	ew->scale.x += 1.0f / 90.0f ;
	ew->scale.y += 1.0f / 90.0f ;
	if( -- ew->timer0 <= 0 ){
		ew->timer0 = 90 ;
		ew->routine_1 ++ ;
	}
	ef_char_move( ew ) ;
}

/* fading out and shrinking over 90 */
static void pls2d_fr2_mov2( PLAYER_WORK *ew )
{
	ew->col.a -= 1.0f / 90.0f ;
	ew->scale.x -= 1.0f / 90.0f ;
	ew->scale.y -= 1.0f / 90.0f ;
	if( -- ew->timer0 <= 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	ef_char_move( ew ) ;
}

/* kind 3: till its animation ends */
static void pls2d_fr3_mov( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ) ew->routine_0 ++ ;
}

/* kind 4: fading for 32 frames */
static void pls2d_fr4_mov( PLAYER_WORK *ew )
{
	pl_rate_add( ew ) ;
	ew->col.a -= 0.03125f ;
	if( ew->timer0 -- == 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/* kind 6: shown at his place while his frame's own_prm is set */
static void pls2d_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( w->cg_adrs->own_prm == 0 ) ew->disp_flag = 0 ;
	else {
		ew->disp_flag = 1 ;
		ew->xyz = w->xyz ;
		ew->rl_flag = w->rl_flag ;
		ef_char_move( ew ) ;
	}
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void pls2d_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
}

static void pls2d_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/*==============================================================*/
/*			Kind 7: picture 7 at the screen's middle, 113		*/
/*			above his floor, at 1.4 times his size				*/
/*==============================================================*/
static void pls2d_fr5_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl45_07_init,
		shl45_07_move,
		pls2d_die,
		pls2d_ers
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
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
	ef_char_set( ew, tbl, 7 ) ;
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
static void pls2d_fr6_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls2d_fr6_int,
		pls2d_fr6_mov,
		pls2d_die,
		pls2d_ers
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio - 1 ;
	ew->scale = w->scale ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

static void pls2d_fr6_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, 8 ) ;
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

static void pls2d_fr6_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	ew->xyz = w->xyz ;
	if( w->rl_flag ) ew->xyz.x.w.h += ( Sint16 )( ew->scale.x * 4.0f ) ;
	ef_char_move( ew ) ;
}
