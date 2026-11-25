/* Ryu's effects: the whirl on the floor under his air Shinkuu Tatsumaki, following him across
   until his move ends. */
#include "player.h"

static void tatsu_set( PLAYER_WORK *w, Uint8 type ) ;
static void tatsu_main( PLAYER_WORK *ew ) ;
static void tatsu_init( PLAYER_WORK *ew ) ;
static void tatsu_move( PLAYER_WORK *ew ) ;
static void tatsu_die( PLAYER_WORK *ew ) ;
static void tatsu_free( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his, by its type						*/
/****************************************************************/
void shl00_ef_set( PLAYER_WORK *w, Uint8 type )
{
	switch( type ){
	case 0 :
		tatsu_set( w, 0 ) ;
		break ;
	}
}

/*==============================================================*/
/*			The whirl's work									*/
/*==============================================================*/
static void tatsu_set( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = work_get( 0, 0, 0 ) ) ){
		ew->work_func = tatsu_main ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->prio = 2 ;
		ew->type = type ;
		ew->be_flag = 1 ;
	}
}

/*==============================================================*/
/*			Each frame: drawn as he is, just behind him, with	*/
/*			OBJ_TRNSL_MODE, and its step run unless his		*/
/*			opponent's sa_stop_flag is set; gone once his work	*/
/*			is another fighter's								*/
/*==============================================================*/
static void tatsu_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		tatsu_init,
		tatsu_move,
		tatsu_die,
		tatsu_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
		return ;
	}
	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio - 1 ;
	ew->obj_flag = w->obj_flag | OBJ_TRNSL_MODE ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first step: picture 0, below him on the floor	*/
/*==============================================================*/
static void tatsu_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, 0 ) ;
	ew->xyz = w->xyz ;
	ew->xyz.y.w.h = w->ground_y ;
	ew->xyz.y.w.l = 0 ;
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
/*			Following him across; hidden once his damage_flag	*/
/*			is set, picture 1 once his Shinkuu Tatsumaki's spin	*/
/*			is over												*/
/*==============================================================*/
static void tatsu_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ef_char_move2( ew ) ;
	ew->xyz.x.w.h = w->xyz.x.w.h ;
	if( w->damage_flag ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		return ;
	}
	if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 8 && w->routine_3 < 5 && w->pl_sp_kind == 5 ) return ;
	ew->routine_0 ++ ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, 1 ) ;
}

/*==============================================================*/
/*			The end: once its picture has run out				*/
/*==============================================================*/
static void tatsu_die( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		tatsu_free( ew ) ;
	}
	else ef_char_move2( ew ) ;
}

static void tatsu_free( PLAYER_WORK *ew )
{
	work_free( ew ) ;
}
