/* Chang's effects: works drawn from his pictures at his size and colour, most of them on his iron
   ball (his work's shot_w) while its moves run, and one circling over him. */
#include "player.h"

static void pls27_move( PLAYER_WORK *ew ) ;
static void type01_move( PLAYER_WORK *ew ) ;
static void type01_int( PLAYER_WORK *ew ) ;
static void type01_mov( PLAYER_WORK *ew ) ;
static void type01_die( PLAYER_WORK *ew ) ;
static void type02_move( PLAYER_WORK *ew ) ;
static void type02_int( PLAYER_WORK *ew ) ;
static void type02_mov( PLAYER_WORK *ew ) ;
static void type02_die( PLAYER_WORK *ew ) ;
static void shl39_03_main( PLAYER_WORK *ew ) ;
static void type03_int( PLAYER_WORK *ew ) ;
static void type03_mov( PLAYER_WORK *ew ) ;
static void shl39_04_main( PLAYER_WORK *ew ) ;
static void type04_int( PLAYER_WORK *ew ) ;
static void type04_mov( PLAYER_WORK *ew ) ;
static void type05_move( PLAYER_WORK *ew ) ;
static void type05_int( PLAYER_WORK *ew ) ;
static void type05_mov( PLAYER_WORK *ew ) ;
static void shl39_die( PLAYER_WORK *ew ) ;
static void shl39_free( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his, of kind type, number no			*/
/****************************************************************/
PLAYER_WORK *pls27_set( PLAYER_WORK *w, Uint8 type, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 0, 0 ) ) ){
		ew->work_func = pls27_move ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->type = type ;
		ew->sub_type = no ;
		ew->be_flag = 1 ;
	}
	return ew ;
}

/* gone with his work or his damage_flag; its steps wait while the opponent's sa_stop_flag is set */
static void pls27_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type01_move,
		type01_move,
		type02_move,
		shl39_03_main,
		shl39_04_main,
		type05_move
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type || w->damage_flag ){
		Push_work( ew ) ;
		return ;
	}
	if( em->sa_stop_flag == 0 ) tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			Kinds 0 and 1: picture 2 on his ball while its		*/
/*			dir is 5, then faded over 10 frames					*/
/*==============================================================*/
static void type01_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type01_int,
		type01_mov,
		type01_die,
		shl39_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void type01_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *sw = w->shot_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, 2 ) ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	ew->col = w->col ;
	ew->obj_flag = w->obj_flag | OBJ_TRNSL ;
	ew->prio = 1 ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->xyz = sw->xyz ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 64 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

static void type01_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *sw = w->shot_w ;

	if( sw->dir == 5 && sw->cg_prm ){
		ew->xyz = sw->xyz ;
		ef_char_move( ew ) ;
	}
	else {
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->timer0 = 10 ;
	}
}

static void type01_die( PLAYER_WORK *ew )
{
	if( -- ew->timer0 == 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else ew->col.a -= 0.1f ;
}

/*==============================================================*/
/*			Kind 2: picture 3 on the floor under his ball,		*/
/*			growing up to 1.2 high while its dir is 6, then		*/
/*			faded over 10 frames								*/
/*==============================================================*/
static void type02_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type02_int,
		type02_mov,
		type02_die,
		shl39_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void type02_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *sw = w->shot_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, 3 ) ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	ew->col = w->col ;
	ew->obj_flag = w->obj_flag | OBJ_TRNSL ;
	ew->prio = 1 ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->xyz = sw->xyz ;
	ew->xyz.y.w.h = w->ground_y ;
	ew->scale.y = 0.0f ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 64 ;
	ew->timer1 = 10 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

static void type02_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *sw = w->shot_w ;

	ew->xyz = sw->xyz ;
	ew->xyz.y.w.h = w->ground_y ;
	if( sw->dir == 6 && sw->cg_prm ){
		ef_char_move( ew ) ;
		if( ew->scale.y <= 1.2f && ew->cg_type == 0 ) ew->scale.y += 0.05f ;
	}
	else {
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->timer0 = 10 ;
	}
}

static void type02_die( PLAYER_WORK *ew )
{
	if( -- ew->timer0 == 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else ew->col.a -= 0.1f ;
}

/*==============================================================*/
/*			Kind 3: picture 6 + no on his ball, no * 16 behind	*/
/*			it, till its animation ends							*/
/*==============================================================*/
static void shl39_03_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type03_int,
		type03_mov,
		shl39_die,
		shl39_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void type03_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *sw = w->shot_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, ew->sub_type + 6 ) ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	ew->col = w->col ;
	ew->obj_flag = w->obj_flag ;
	ew->prio = 1 ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->xyz = sw->xyz ;
	if( !ew->rl_flag ) ew->xyz.x.w.h -= ( Sint16 )( ew->sub_type * 16 * ew->scale.x ) ;
	else ew->xyz.x.w.h += ( Sint16 )( ew->sub_type * 16 * ew->scale.x ) ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 64 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

static void type03_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( ew->cg_end_flag < 0 || w->damage_flag ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else ef_char_move( ew ) ;
}

/*==============================================================*/
/*			Kind 4: picture 1, 144 over him, circling ahead of	*/
/*			him through his move 8								*/
/*==============================================================*/
static void shl39_04_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type04_int,
		type04_mov,
		shl39_die,
		shl39_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void type04_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, 1 ) ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	ew->col = w->col ;
	ew->obj_flag = w->obj_flag ;
	ew->prio = 3 ;
	ew->sub_prio = -1 ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->xyz = w->xyz ;
	ew->xyz.y.w.h += ( Sint16 )( ew->scale.y * 144.0f ) ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 64 ;
	ew->timer0 = 0 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
}

/* its angle in timer0, a turn in 16 frames unless his hit_stop is set */
static void type04_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 8 && w->cg_prm < 0 && !w->damage_flag ){
		if( w->hit_stop == 0 ) ew->timer0 += 0x1000 ;
		ew->xyz = w->xyz ;
		if( w->rl_flag ) ew->xyz.x.l += get_sin( ew->timer0 ) * 112 ;
		else ew->xyz.x.l -= get_sin( ew->timer0 ) * 112 ;
		ew->xyz.y.l += ( Sint32 )( get_sin( 0x2000 - ew->timer0 ) * 48 + ew->scale.y * 0x800000 ) ;
	}
	else {
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			Kind 5: picture 5 on his ball, facing as it does,	*/
/*			till its animation ends								*/
/*==============================================================*/
static void type05_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type05_int,
		type05_mov,
		shl39_die,
		shl39_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void type05_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *sw = w->shot_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, 5 ) ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	ew->col = w->col ;
	ew->obj_flag = w->obj_flag ;
	ew->prio = 1 ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = sw->rl_flag ;
	ew->disp_flag = 1 ;
	ew->xyz = sw->xyz ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 64 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

static void type05_mov( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

static void shl39_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	shl39_free( ew ) ;
}

static void shl39_free( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}
