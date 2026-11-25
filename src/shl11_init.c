/* Sakura's effects: a loose part, a work drawn from pictures her frames name just behind
   her, following her each frame, and the part her third win pose throws. */
#include "player.h"

static void shl11_main( PLAYER_WORK *ew ) ;
static void shl11_init( PLAYER_WORK *ew ) ;
static void shl11_move( PLAYER_WORK *ew ) ;
static void shl11_die( PLAYER_WORK *ew ) ;
static void shl11_free( PLAYER_WORK *ew ) ;
static void shl11_char( PLAYER_WORK *ew ) ;
static void win_main( PLAYER_WORK *ew ) ;
static void win_init( PLAYER_WORK *ew ) ;
static void win_move( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			Her part set up when she comes in, its work			*/
/*			returned											*/
/****************************************************************/
PLAYER_WORK *shl11_ef_init( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = work_get( 0, 0, 0 ) ) ){
		ew->work_func = shl11_main ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 1 ;
		ew->be_flag = 1 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each frame: drawn as she is, just behind her, and	*/
/*			its step run unless a super stops the screen		*/
/*==============================================================*/
static void shl11_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl11_init,
		shl11_move,
		shl11_die,
		shl11_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio - 1 ;
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	if( pl_sa_freeze_ck() == 0 ) tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first step: her data, picture, place, way and	*/
/*			colours taken										*/
/*==============================================================*/
static void shl11_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	shl11_char( ew ) ;
	ew->xyz = w->xyz ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
}

/*==============================================================*/
/*			Following her; gone once her work is another		*/
/*			fighter's											*/
/*==============================================================*/
static void shl11_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
		return ;
	}
	shl11_char( ew ) ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz = w->xyz ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void shl11_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ew->disp_flag = 0 ;
}

static void shl11_free( PLAYER_WORK *ew )
{
	work_free( ew ) ;
}

/*==============================================================*/
/*			The picture her frame names for the part: shown and	*/
/*			started when it changes, run on while it doesn't,	*/
/*			hidden for none										*/
/*==============================================================*/
static void shl11_char( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	if( w->cg_adrs->back_char ){
		ew->disp_flag = 1 ;
		if( ew->dir == w->cg_adrs->back_char ){
			if( w->hit_stop2 == 0 ) ef_char_move2( ew ) ;
		}
		else {
			ew->dir = w->cg_adrs->back_char ;
			ef_char_set2( ew, tbl, w->cg_adrs->back_char ) ;
		}
	}
	else {
		ew->disp_flag = 0 ;
		ew->dir = 0 ;
	}
}

/****************************************************************/
/*			Her third win pose's part set up, its work returned	*/
/****************************************************************/
PLAYER_WORK *shl11_win_ef_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = work_get( 0, 0, 0 ) ) ){
		ew->work_func = win_main ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 1 ;
		ew->be_flag = 1 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each frame: gone once her work is another			*/
/*			fighter's; else drawn as she is, just behind her,	*/
/*			and its step run unless a super stops the screen	*/
/*==============================================================*/
static void win_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		win_init,
		win_move,
		shl11_die,
		shl11_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
		return ;
	}
	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio - 1 ;
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	if( pl_sa_freeze_ck() == 0 ) tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first step: picture 17 at her hand, thrown up	*/
/*			and towards her										*/
/*==============================================================*/
static void win_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;
	Float ofs ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, 17 ) ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz = w->xyz ;
	ofs = 59.0f ;
	if( ew->rl_flag ) ew->xyz.x.w.h += ( int )( ew->scale.x * ofs ) ;
	else ew->xyz.x.w.h -= ( int )( ew->scale.x * ofs ) ;
	ew->xyz.y.w.h += ( int )( ew->scale.y * 99.0f ) ;
	ew->xyz.z.w.h -= 4 ;
	ew->rate_y = 0x20000 ;
	ew->rate_gy = -0x1000 ;
	ew->rate_x = ( w->xyz.x.l - ew->xyz.x.l ) / 64 ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
}

/*==============================================================*/
/*			Its flight down to 85 above the floor, a wait,		*/
/*			then a hop and a fall to the floor, where it lies	*/
/*			as picture 18										*/
/*==============================================================*/
static void win_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	switch( ew->routine_1 ){
	case 0 :
		ew->xyz.x.l += ew->rate_x ;
		ew->xyz.y.l += ew->rate_y ;
		ew->rate_y += ew->rate_gy ;
		if( ew->xyz.y.w.h <= w->ground_y + ew->scale.y * 85.0f ){
			ew->routine_1 ++ ;
			ew->timer0 = 4 ;
		}
		ef_char_move2( ew ) ;
		break ;
	case 1 :
		ew->timer0 -- ;
		if( ew->timer0 > 0 ) break ;
		ew->routine_1 ++ ;
		ew->rate_y = 0x10000 ;
		ew->rate_gy = -0x2000 ;
		break ;
	case 2 :
		ew->xyz.x.l += ew->rate_x ;
		ew->xyz.y.l += ew->rate_y ;
		ew->rate_y += ew->rate_gy ;
		if( ew->xyz.y.w.h <= w->ground_y ){
			ew->routine_1 ++ ;
			ew->xyz.y.w.h = w->ground_y ;
			ew->xyz.y.w.l = 0 ;
			hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
			tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
			ef_char_set2( ew, tbl, 18 ) ;
		}
		else ef_char_move2( ew ) ;
		break ;
	case 3 :
		ef_char_move2( ew ) ;
		break ;
	}
}
