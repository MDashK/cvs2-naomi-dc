/* M. Bison's effects: the glow on him through one of his moves, the cape he throws off as he
   comes in, and the two shadows his warp leaves. */
#include "player.h"

static void pls0a_move( PLAYER_WORK *ew ) ;
static void type00_move( PLAYER_WORK *ew ) ;
static void aura_init( PLAYER_WORK *ew ) ;
static void aura_move( PLAYER_WORK *ew ) ;
static void ty00_m00( PLAYER_WORK *ew ) ;
static void type01_move( PLAYER_WORK *ew ) ;
static void type01_int( PLAYER_WORK *ew ) ;
static void cape_move( PLAYER_WORK *ew ) ;
static void ty01_m00( PLAYER_WORK *ew ) ;
static void type02_move( PLAYER_WORK *ew ) ;
static void warp_init( PLAYER_WORK *ew ) ;
static void warp_move( PLAYER_WORK *ew ) ;
static void ef10_die( PLAYER_WORK *ew ) ;
static void ef10_free( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his, by its type; its work returned	*/
/****************************************************************/
PLAYER_WORK *pls0a_set( PLAYER_WORK *w, Uint8 type, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 0, 0 ) ) ){
		ew->work_func = pls0a_move ;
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

/*==============================================================*/
/*			Each frame: its type run unless his opponent's		*/
/*			sa_stop_flag is set; gone once his work is another	*/
/*			fighter's											*/
/*==============================================================*/
static void pls0a_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type00_move,
		type01_move,
		type02_move
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	if( em->sa_stop_flag == 0 ) tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			Type 0: the glow, drawn as he is just behind him,	*/
/*			by its step											*/
/*==============================================================*/
static void type00_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		aura_init,
		aura_move,
		ef10_die,
		ef10_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio - 1 ;
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	tbl[ew->routine_0]( ew ) ;
}

/* the first step: picture 56; run at once */
static void aura_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, 56 ) ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	aura_move( ew ) ;
}

/* its moves, by its second step */
static void aura_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ty00_m00
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/* at his place while his frame's cg_prm is set in his move 1, 0, 7; hidden after */
static void ty00_m00( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ef_char_move( ew ) ;
	ew->xyz = w->xyz ;
	if( w->cg_prm == 0 || w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 != 7 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			Type 1: the cape, at his size just in front of him,	*/
/*			by its step											*/
/*==============================================================*/
static void type01_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type01_int,
		cape_move,
		ef10_die,
		ef10_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio + 1 ;
	ew->scale = w->scale ;
	tbl[ew->routine_0]( ew ) ;
}

/* the first step: picture 1, see-through, off his shoulders, thrown back and up for 30
   frames; run at once */
static void type01_int( PLAYER_WORK *ew )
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
	ew->obj_flag = OBJ_TRNSL ;
	ew->col.a = 1.0f ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz = w->xyz ;
	if( ew->rl_flag == 0 ) ew->xyz.x.w.h += ( int )( ew->scale.x * 25.0f ) ;
	else ew->xyz.x.w.h -= ( int )( ew->scale.x * 25.0f ) ;
	ew->xyz.y.w.h += ( int )( ew->scale.y * 92.0f ) ;
	ew->rate_x = 0x30000 ;
	ew->rate_gx = 0 ;
	ew->rate_y = 0 ;
	ew->rate_gy = -0x2000 ;
	if( ew->rl_flag ){
		ew->rate_x = -ew->rate_x ;
		ew->rate_gx = -ew->rate_gx ;
	}
	ew->disp_flag = 1 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
	ew->timer0 = 30 ;
	cape_move( ew ) ;
}

/* its moves, by its second step */
static void cape_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ty01_m00
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/* flying off and fading out; hidden at the end */
static void ty01_m00( PLAYER_WORK *ew )
{
	pl_rate_add( ew ) ;
	ew->col.a -= 1.0f / 30.0f ;
	if( ew->timer0 -- == 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			Type 2: a shadow of his warp, at his size just in	*/
/*			front of him, by its step							*/
/*==============================================================*/
static void type02_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		warp_init,
		warp_move,
		ef10_die,
		ef10_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio + 1 ;
	ew->scale = w->scale ;
	tbl[ew->routine_0]( ew ) ;
}

/* the first step: picture 0, see-through, at his place, sent off for 16 frames, the other
   way for its sub_type; run at once */
static void warp_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, 0 ) ;
	ew->obj_flag = OBJ_TRNSL ;
	ew->col.a = 1.0f ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz = w->xyz ;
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
	warp_move( ew ) ;
}

/* drifting off and fading out; hidden at the end */
static void warp_move( PLAYER_WORK *ew )
{
	pl_rate_add( ew ) ;
	ew->col.a -= 1.0f / 16.0f ;
	if( ew->timer0 -- == 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void ef10_die( PLAYER_WORK *ew )
{
	ew->disp_flag = 0 ;
	ew->routine_0 ++ ;
}

static void ef10_free( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}
