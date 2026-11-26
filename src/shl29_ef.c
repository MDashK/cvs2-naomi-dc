/* King's effects: works drawn from her pictures, each kind by its own routines, set off by her
   frame's cg_prm: one thrown up in three win poses that falls to the floor, one thrown off the
   screen in her entrance, and one held by her in super combo 7. */
#include "player.h"

static void shl29_put( PLAYER_WORK *w, Uint8 no, Uint8 kind, Uint8 pos ) ;
static void shl29_init( PLAYER_WORK *ew ) ;
static void shl29_00_main( PLAYER_WORK *ew ) ;
static void shl29_00_init( PLAYER_WORK *ew ) ;
static void shl29_00_move( PLAYER_WORK *ew ) ;
static void shl29_00_move0( PLAYER_WORK *ew ) ;
static void shl29_00_move1( PLAYER_WORK *ew ) ;
static void shl29_00_move2( PLAYER_WORK *ew ) ;
static void shl29_00_move3( PLAYER_WORK *ew ) ;
static void shl29_01_main( PLAYER_WORK *ew ) ;
static void shl29_01_init( PLAYER_WORK *ew ) ;
static void shl29_01_move( PLAYER_WORK *ew ) ;
static void shl29_02_main( PLAYER_WORK *ew ) ;
static void shl29_02_init( PLAYER_WORK *ew ) ;
static void shl29_02_move( PLAYER_WORK *ew ) ;
static void shl29_die( PLAYER_WORK *ew ) ;
static void shl29_free( PLAYER_WORK *ew ) ;
static void shl29_pos_set( PLAYER_WORK *ew ) ;

/* where each place puts a work from her, x and y, by her size */
static const Sint16 pos_tbl[6] = {
	-40, 56, -84, 80, 0, 0,
} ;

/****************************************************************/
/*			An effect of hers, by its number					*/
/****************************************************************/
void shl29_ef_set( PLAYER_WORK *w, Uint8 no )
{
	switch( no ){
	case 0 :
		shl29_put( w, 5, 0, 0 ) ;
		break ;
	case 1 :
		shl29_put( w, 6, 1, 1 ) ;
		break ;
	case 2 :
		shl29_put( w, 7, 2, 2 ) ;
		break ;
	}
}

/*==============================================================*/
/*			A work of kind kind, drawn from her picture no at	*/
/*			place pos											*/
/*==============================================================*/
static void shl29_put( PLAYER_WORK *w, Uint8 no, Uint8 kind, Uint8 pos )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl29_00_main,
		shl29_01_main,
		shl29_02_main
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 0, 0 ) ) ){
		ew->work_func = tbl[kind] ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->type = no ;
		ew->be_flag = 1 ;
		ew->spr_x1_flag = 0 ;
		ew->sub_type = pos ;
	}
}

/* the first step of each kind: her data and colours, its picture, and its place by her */
static void shl29_init( PLAYER_WORK *ew )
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
	shl29_pos_set( ew ) ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
	ew->timer0 = w->char_index ;
}

/*==============================================================*/
/*			Kind 0: thrown up from her hand, it falls to the	*/
/*			floor and lies there								*/
/*==============================================================*/
static void shl29_00_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl29_00_init,
		shl29_00_move,
		shl29_die,
		shl29_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->col = w->col ;
	ew->obj_flag = w->obj_flag ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	ew->prio = w->prio ;
	ew->sub_prio = -1 ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

/* set going by her frame's cg_prm */
static void shl29_00_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( w->cg_prm ) shl29_init( ew ) ;
}

static void shl29_00_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl29_00_move0,
		shl29_00_move1,
		shl29_00_move2,
		shl29_00_move3
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/* in her hand until its own frame's cg_prm, then thrown up and back */
static void shl29_00_move0( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	if( ew->cg_prm ){
		ew->routine_1 ++ ;
		ew->rate_x = ew->rl_flag ? 0x4400 : -0x4400 ;
		ew->rate_gx = 0 ;
		ew->rate_y = -0x2c00 ;
		ew->rate_gy = -0x580 ;
	}
}

/* falling, till it reaches the floor: then its picture 8 */
static void shl29_00_move1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ef_char_move( ew ) ;
	pl_rate_add( ew ) ;
	if( ew->xyz.y.w.h <= w->ground_y ){
		ew->xyz.y.w.h = w->ground_y ;
		ew->routine_1 ++ ;
		hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
		tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
		ef_char_set( ew, tbl, 8 ) ;
	}
}

/* its animation on the floor, till it ends */
static void shl29_00_move2( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ) ew->routine_1 ++ ;
}

static void shl29_00_move3( PLAYER_WORK *ew )
{
}

/*==============================================================*/
/*			Kind 1: thrown off the screen, drawn behind her		*/
/*==============================================================*/
static void shl29_01_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl29_01_init,
		shl29_01_move,
		shl29_die,
		shl29_free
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
	ew->prio = 2 ;
	ew->sub_prio = w->sub_prio - 1 ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

/* set going by her frame's cg_prm, forward and up */
static void shl29_01_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( w->cg_prm ){
		shl29_init( ew ) ;
		ew->rate_x = w->rl_flag ? -0x6c000 : 0x6c000 ;
		ew->rate_gx = 0 ;
		ew->rate_y = 0x3c000 ;
		ew->rate_gy = -0x3800 ;
	}
}

/* till it leaves the screen */
static void shl29_01_move( PLAYER_WORK *ew )
{
	pl_rate_add( ew ) ;
	if( screen_lr_ck( ew ) == 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			Kind 2: held by her, no more solid than 0.7 while	*/
/*			its frame's cg_type is set							*/
/*==============================================================*/
static void shl29_02_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl29_02_init,
		shl29_02_move,
		shl29_die,
		shl29_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->obj_flag = w->obj_flag ;
	ew->scale = w->scale ;
	ew->prio = w->prio ;
	ew->sub_prio = -1 ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
	if( ew->cg_type ){
		if( w->col.a >= 0.7f ){
			ew->col.a = 0.7f ;
			return ;
		}
	}
	ew->col = w->col ;
}

/* set going when her frame's cg_prm is 2 */
static void shl29_02_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( w->cg_prm == 2 ){
		shl29_init( ew ) ;
		ew->trnsl_src = 4 ;
		ew->trnsl_dst = 1 ;
	}
}

/* by her till its animation ends */
static void shl29_02_move( PLAYER_WORK *ew )
{
	shl29_pos_set( ew ) ;
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

static void shl29_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	shl29_free( ew ) ;
}

static void shl29_free( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/*==============================================================*/
/*			Its place by her, at its place's offset				*/
/*==============================================================*/
static void shl29_pos_set( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	Sint16 x ;

	ew->xyz.x.w.h = w->xyz.x.w.h ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
	x = pos_tbl[ew->sub_type * 2] * w->scale.x ;
	ew->xyz.y.w.h += ( Sint16 )( pos_tbl[ew->sub_type * 2 + 1] * w->scale.y ) ;
	if( w->rl_flag == 0 ) ew->xyz.x.w.h += x ;
	else ew->xyz.x.w.h -= x ;
}
