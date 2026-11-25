/* Orochi Iori's effects: his loose parts, two works drawn from pictures his frames name, one
   behind him and one in front, following him each frame, see-through from picture 9 on. */
#include "player.h"

static PLAYER_WORK *shl31_back_set( PLAYER_WORK *w ) ;
static PLAYER_WORK *shl31_front_set( PLAYER_WORK *w ) ;
static void shl31_back_main( PLAYER_WORK *ew ) ;
static void shl31_front_main( PLAYER_WORK *ew ) ;
static void shl31_back_init( PLAYER_WORK *ew ) ;
static void shl31_front_init( PLAYER_WORK *ew ) ;
static void shl31_back_move( PLAYER_WORK *ew ) ;
static void shl31_front_move( PLAYER_WORK *ew ) ;
static void shl31_die( PLAYER_WORK *ew ) ;
static void shl31_free( PLAYER_WORK *ew ) ;
static void shl31_back_char( PLAYER_WORK *ew ) ;
static void shl31_front_char( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			His parts set up when he comes in					*/
/****************************************************************/
void shl31_ef_init( PLAYER_WORK *w )
{
	shl31_back_set( w ) ;
	shl31_front_set( w ) ;
	return ;
}

/*==============================================================*/
/*			The work of the part behind him, and of the one in	*/
/*			front												*/
/*==============================================================*/
static PLAYER_WORK *shl31_back_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = work_get( 0, 0, 0 ) ) ){
		ew->work_func = shl31_back_main ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->be_flag = 1 ;
	}
	return ew ;
}

static PLAYER_WORK *shl31_front_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = work_get( 0, 0, 0 ) ) ){
		ew->work_func = shl31_front_main ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->be_flag = 1 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each frame: drawn as he is at twice his size (the	*/
/*			part behind only while its cg_type is clear), just	*/
/*			behind him or in front, see-through from picture 9	*/
/*			on, and its step run unless a super stops the		*/
/*			screen												*/
/*==============================================================*/
static void shl31_back_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl31_back_init,
		shl31_back_move,
		shl31_die,
		shl31_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio - 1 ;
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	if( ew->cg_type == 0 ){
		ew->scale.x *= 2.0f ;
		ew->scale.y *= 2.0f ;
	}
	if( ew->dir >= 9 ){
		ew->obj_flag = OBJ_TRNSL ;
		ew->col.a = 0.7f ;
	}
	if( pl_sa_freeze_ck() == 0 ) tbl[ew->routine_0]( ew ) ;
}

static void shl31_front_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl31_front_init,
		shl31_front_move,
		shl31_die,
		shl31_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio + 1 ;
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->scale.x *= 2.0f ;
	ew->scale.y *= 2.0f ;
	if( ew->dir >= 9 ){
		ew->obj_flag = OBJ_TRNSL ;
		ew->col.a = 0.7f ;
	}
	if( pl_sa_freeze_ck() == 0 ) tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first step: his data, picture, place, way and	*/
/*			colours taken											*/
/*==============================================================*/
static void shl31_back_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	shl31_back_char( ew ) ;
	ew->xyz = w->xyz ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

static void shl31_front_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	shl31_front_char( ew ) ;
	ew->xyz = w->xyz ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/*==============================================================*/
/*			Following him; gone once his work is another		*/
/*			fighter's											*/
/*==============================================================*/
static void shl31_back_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
		return ;
	}
	shl31_back_char( ew ) ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz = w->xyz ;
}

static void shl31_front_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
		return ;
	}
	shl31_front_char( ew ) ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz = w->xyz ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void shl31_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	shl31_free( ew ) ;
}

static void shl31_free( PLAYER_WORK *ew )
{
	work_free( ew ) ;
}

/*==============================================================*/
/*			The picture his frame names for the part: shown and	*/
/*			started when it changes, run on while it doesn't,	*/
/*			hidden for none										*/
/*==============================================================*/
static void shl31_back_char( PLAYER_WORK *ew )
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

static void shl31_front_char( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	if( w->cg_adrs->front_char ){
		ew->disp_flag = 1 ;
		if( ew->dir == w->cg_adrs->front_char ){
			if( w->hit_stop2 == 0 ) ef_char_move2( ew ) ;
		}
		else {
			ew->dir = w->cg_adrs->front_char ;
			ef_char_set2( ew, tbl, w->cg_adrs->front_char ) ;
		}
	}
	else {
		ew->disp_flag = 0 ;
		ew->dir = 0 ;
	}
}
