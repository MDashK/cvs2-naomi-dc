/* Orochi Iori's effects: works drawn from his pictures at twice his size, each kind by its own
   routines, behind him or in front, that follow his moves' frames; a fire at a place by him, and
   his picture left at an effect's place, which nothing in the game sets. */
#include "player.h"

static void free_set( PLAYER_WORK *w, Uint8 no, Uint8 kind ) ;
static void efct_set( PLAYER_WORK *w, Uint8 no, Uint8 kind ) ;
static void shl31_fire_put( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;
static void shl31_fire_put2( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;
static void pls1f_move( PLAYER_WORK *ew ) ;
static void pls1f_fr_1_move( PLAYER_WORK *ew ) ;
static void pls1f_fr_2_move( PLAYER_WORK *ew ) ;
static void pls1f_fr_3_move( PLAYER_WORK *ew ) ;
static void pls1f_fr_4_move( PLAYER_WORK *ew ) ;
static void shl31_05_main( PLAYER_WORK *ew ) ;
static void pls1f_int( PLAYER_WORK *ew ) ;
static void shl31_06_main( PLAYER_WORK *ew ) ;
static void shl31_00_init( PLAYER_WORK *ew ) ;
static void pls1f_fr_1_int( PLAYER_WORK *ew ) ;
static void pls1f_fr_2_int( PLAYER_WORK *ew ) ;
static void pls1f_fr_3_int( PLAYER_WORK *ew ) ;
static void shl31_06_init( PLAYER_WORK *ew ) ;
static void pls1f_mov( PLAYER_WORK *ew ) ;
static void pls1f_fr_1_mov( PLAYER_WORK *ew ) ;
static void pls1f_fr_2_mov( PLAYER_WORK *ew ) ;
static void pls1f_fr_3_mov( PLAYER_WORK *ew ) ;
static void pls1f_fr_4_mov( PLAYER_WORK *ew ) ;
static void shl31_06_move( PLAYER_WORK *ew ) ;
static void shl31_die( PLAYER_WORK *ew ) ;
static void shl31_free( PLAYER_WORK *ew ) ;
static void pls1f_fr_1_pos_set( PLAYER_WORK *ew ) ;
static void shl31_pos_set2( PLAYER_WORK *ew ) ;

/* where kind 1 is put from him, x and y by his size, by his frame's cg_type */
static const Sint16 pos_tbl[10] = {
	9, 94, -2, 91, -8, 87, -13, 81, -14, 68,
} ;

/****************************************************************/
/*			An effect of his, by its number						*/
/****************************************************************/
void pls1f_set( PLAYER_WORK *w, Uint8 no )
{
	switch( no ){
	case 0 :
		free_set( w, 1, 0 ) ;
		efct_set( w, 2, 0 ) ;
		break ;
	case 1 :
		free_set( w, 5, 1 ) ;
		break ;
	case 2 :
		free_set( w, 4, 2 ) ;
		break ;
	case 3 :
		free_set( w, 6, 3 ) ;
		break ;
	case 4 :
		free_set( w, 1, 4 ) ;
		efct_set( w, 2, 1 ) ;
		break ;
	}
}

/* a fire of his at x, y from him, behind him (0) or in front (1) */
void shl31_fire_set( PLAYER_WORK *w, Uint8 type, Sint16 x, Sint16 y )
{
	switch( type ){
	case 0 :
		shl31_fire_put( w, x, y ) ;
		break ;
	case 1 :
		shl31_fire_put2( w, x, y ) ;
		break ;
	}
}

/* his picture 0 left at an effect's place, till his animation ends */
void shl31_stay_set( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *nw ;

	if( ( nw = Pull_work( 0, 0, 0 ) ) ){
		nw->work_func = shl31_05_main ;
		nw->master_w = w ;
		nw->pl_type = w->pl_type ;
		nw->char_side = w->pl_index ;
		nw->spr_x1_flag = 0 ;
		nw->xyz = ew->xyz ;
		nw->rl_flag = ew->rl_flag ;
		nw->type = 0 ;
		nw->be_flag = 1 ;
	}
}

/*==============================================================*/
/*			A work of kind kind from his picture no, behind him	*/
/*==============================================================*/
static void free_set( PLAYER_WORK *w, Uint8 no, Uint8 kind )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls1f_move,
		pls1f_fr_1_move,
		pls1f_fr_2_move,
		pls1f_fr_3_move,
		pls1f_fr_4_move
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 0, 0 ) ) ){
		ew->work_func = tbl[kind] ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->type = no ;
		ew->be_flag = 1 ;
		ew->prio = w->prio ;
		ew->sub_prio = -1 ;
	}
}

/* and in front of him */
static void efct_set( PLAYER_WORK *w, Uint8 no, Uint8 kind )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls1f_move,
		pls1f_fr_4_move
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 0, 0 ) ) ){
		ew->work_func = tbl[kind] ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->type = no ;
		ew->be_flag = 1 ;
		ew->prio = w->prio ;
		ew->sub_prio = 1 ;
	}
}

/* a fire, picture 3 at x, y from him by his size, behind him */
static void shl31_fire_put( PLAYER_WORK *w, Sint16 x, Sint16 y )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 0, 0 ) ) ){
		ew->work_func = shl31_06_main ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->rate_x = x ;
		ew->rate_y = y ;
		ew->type = 3 ;
		ew->be_flag = 1 ;
		ew->prio = w->prio ;
		ew->sub_prio = -1 ;
	}
}

/* and in front of him */
static void shl31_fire_put2( PLAYER_WORK *w, Sint16 x, Sint16 y )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 0, 0 ) ) ){
		ew->work_func = shl31_06_main ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->rate_x = x ;
		ew->rate_y = y ;
		ew->type = 3 ;
		ew->be_flag = 1 ;
		ew->prio = w->prio ;
		ew->sub_prio = 1 ;
	}
}

/*==============================================================*/
/*			Each kind drawn as he is at twice his size; its		*/
/*			steps wait while the opponent's sa_stop_flag is		*/
/*			set, and kinds 0 and 4 also while he stops at a hit	*/
/*==============================================================*/
static void pls1f_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl31_00_init,
		pls1f_mov,
		shl31_die,
		shl31_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->col = w->col ;
	ew->obj_flag = w->obj_flag ;
	ew->scale = w->scale ;
	ew->scale.x *= 2.0f ;
	ew->scale.y *= 2.0f ;
	ew->prio = w->prio ;
	if( w->hit_stop2 == 0 && em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

static void pls1f_fr_1_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls1f_fr_1_int,
		pls1f_fr_1_mov,
		shl31_die,
		shl31_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->col = w->col ;
	ew->obj_flag = w->obj_flag ;
	ew->scale = w->scale ;
	ew->scale.x *= 2.0f ;
	ew->scale.y *= 2.0f ;
	ew->prio = w->prio ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

static void pls1f_fr_2_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls1f_fr_2_int,
		pls1f_fr_2_mov,
		shl31_die,
		shl31_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->col = w->col ;
	ew->obj_flag = w->obj_flag ;
	ew->scale = w->scale ;
	ew->scale.x *= 2.0f ;
	ew->scale.y *= 2.0f ;
	ew->prio = w->prio ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

static void pls1f_fr_3_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls1f_fr_3_int,
		pls1f_fr_3_mov,
		shl31_die,
		shl31_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->col = w->col ;
	ew->obj_flag = w->obj_flag ;
	ew->scale = w->scale ;
	ew->scale.x *= 2.0f ;
	ew->scale.y *= 2.0f ;
	ew->prio = w->prio ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

static void pls1f_fr_4_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl31_00_init,
		pls1f_fr_4_mov,
		shl31_die,
		shl31_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->col = w->col ;
	ew->obj_flag = w->obj_flag ;
	ew->scale = w->scale ;
	ew->scale.x *= 2.0f ;
	ew->scale.y *= 2.0f ;
	ew->prio = w->prio ;
	if( w->hit_stop2 == 0 && em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

/* the picture left behind, at his size */
static void shl31_05_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls1f_int,
		pls1f_fr_2_mov,
		shl31_die,
		shl31_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

static void pls1f_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, 0 ) ;
	ew->rate_x = 0 ;
	ew->rate_gx = 0 ;
	ew->rate_y = 0 ;
	ew->rate_gy = 0 ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/* the fire */
static void shl31_06_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl31_06_init,
		shl31_06_move,
		shl31_die,
		shl31_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->col = w->col ;
	ew->obj_flag = w->obj_flag ;
	ew->scale = w->scale ;
	ew->scale.x *= 2.0f ;
	ew->scale.y *= 2.0f ;
	ew->prio = w->prio ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first steps: his data and colours, and the		*/
/*			picture no at his place								*/
/*==============================================================*/
static void shl31_00_init( PLAYER_WORK *ew )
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
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/* placed by his frame */
static void pls1f_fr_1_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = ew->type ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, ew->dir ) ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	pls1f_fr_1_pos_set( ew ) ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/* at 14 before him and 97 up, by his size */
static void pls1f_fr_2_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = ew->type ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, ew->dir ) ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	ew->xyz = w->xyz ;
	if( w->rl_flag == 0 ) ew->xyz.x.w.h += ( Sint16 )( w->scale.x * 14.0f ) ;
	else ew->xyz.x.w.h -= ( Sint16 )( w->scale.x * 14.0f ) ;
	ew->xyz.y.w.h += ( Sint16 )( w->scale.y * 97.0f ) ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

static void pls1f_fr_3_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = ew->type ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, ew->dir ) ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	shl31_pos_set2( ew ) ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/* the fire at its x and y from him, by his size */
static void shl31_06_init( PLAYER_WORK *ew )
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
	if( w->rl_flag == 0 ) ew->xyz.x.w.h += ( Sint16 )( ew->rate_x * w->scale.x ) ;
	else ew->xyz.x.w.h -= ( Sint16 )( ew->rate_x * w->scale.x ) ;
	ew->xyz.y.w.h += ( Sint16 )( ew->rate_y * w->scale.y ) ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/*==============================================================*/
/*			The moves: each ends its work (routine_0 on, unseen)	*/
/*			when what it follows ends							*/
/*==============================================================*/
/* at his x through his move 7 */
static void pls1f_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( ew->cg_end_flag < 0 || w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 != 7 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else {
		ef_char_move( ew ) ;
		ew->xyz.x.w.h = w->xyz.x.w.h ;
	}
}

/* placed by his frame while its cg_type is not negative */
static void pls1f_fr_1_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( w->cg_type < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else {
		ef_char_move( ew ) ;
		pls1f_fr_1_pos_set( ew ) ;
	}
}

/* till his animation ends */
static void pls1f_fr_2_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( w->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else {
		ef_char_move( ew ) ;
	}
}

/* by him while his frame's cg_prm is set */
static void pls1f_fr_3_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( w->cg_prm == 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else {
		shl31_pos_set2( ew ) ;
		ef_char_move( ew ) ;
	}
}

/* at his x through his move 8 */
static void pls1f_fr_4_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( ew->cg_end_flag < 0 || w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 != 8 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else {
		ef_char_move( ew ) ;
		ew->xyz.x.w.h = w->xyz.x.w.h ;
	}
}

/* till its own animation ends */
static void shl31_06_move( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else {
		ef_char_move( ew ) ;
	}
}

static void shl31_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	shl31_free( ew ) ;
}

static void shl31_free( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/*==============================================================*/
/*			Kind 1's place by his frame's cg_type, and its		*/
/*			picture by the frame's own_prm						*/
/*==============================================================*/
static void pls1f_fr_1_pos_set( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;
	Sint16 x ;

	ew->xyz = w->xyz ;
	x = pos_tbl[w->cg_type * 2] * w->scale.x ;
	ew->xyz.y.w.h = pos_tbl[w->cg_type * 2 + 1] * w->scale.y ;
	if( w->rl_flag == 0 ) ew->xyz.x.w.h += x ;
	else ew->xyz.x.w.h -= x ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	if( w->cg_adrs->head.b.cg_type >= 0 ){
		ew->disp_flag = 1 ;
		if( ew->dir == w->cg_adrs->own_prm ) ef_char_move( ew ) ;
		else {
			ew->dir = w->cg_adrs->own_prm ;
			ef_char_set( ew, tbl, w->cg_adrs->own_prm ) ;
		}
	}
	else {
		ew->disp_flag = 0 ;
		ew->dir = 0 ;
	}
}

/* kind 3's: 25 before him and 83 up, by his size */
static void shl31_pos_set2( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->xyz = w->xyz ;
	if( w->rl_flag == 0 ) ew->xyz.x.w.h += ( Sint16 )( w->scale.x * 25.0f ) ;
	else ew->xyz.x.w.h -= ( Sint16 )( w->scale.x * 25.0f ) ;
	ew->xyz.y.w.h += ( Sint16 )( w->scale.y * 83.0f ) ;
}
