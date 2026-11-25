/* Ken's effects: the flame of his Shoryuken, set at his place and run on while he rises. */
#include "player.h"

static void flame_set( PLAYER_WORK *w, Uint8 type ) ;
static void flame_main( PLAYER_WORK *ew ) ;
static void flame_init( PLAYER_WORK *ew ) ;
static void flame_move( PLAYER_WORK *ew ) ;
static void flame_die( PLAYER_WORK *ew ) ;
static void flame_free( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his, by its type: the flame, picture	*/
/*			0 for type 0 and 2 for type 1						*/
/****************************************************************/
void shl01_ef_set( PLAYER_WORK *w, Uint8 type )
{
	switch( type ){
	case 0 :
		flame_set( w, 0 ) ;
		break ;
	case 1 :
		flame_set( w, 2 ) ;
		break ;
	}
}

/*==============================================================*/
/*			The flame's work, with its picture					*/
/*==============================================================*/
static void flame_set( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = work_get( 0, 0, 0 ) ) ){
		ew->work_func = flame_main ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->type = type ;
		ew->be_flag = 1 ;
	}
}

/*==============================================================*/
/*			Each frame: drawn as he is, just behind him, and	*/
/*			its step run unless his opponent's sa_stop_flag is	*/
/*			set; gone once his work is another fighter's		*/
/*==============================================================*/
static void flame_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		flame_init,
		flame_move,
		flame_die,
		flame_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
		return ;
	}
	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio - 1 ;
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first step: its picture, at his place and way	*/
/*==============================================================*/
static void flame_init( PLAYER_WORK *ew )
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

/*==============================================================*/
/*			Run on while its picture lasts and he is still in	*/
/*			his Shoryuken's rise; hidden after					*/
/*==============================================================*/
static void flame_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( ew->cg_end_flag < 0 || w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 != 7 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else ef_char_move2( ew ) ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void flame_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	flame_free( ew ) ;
}

static void flame_free( PLAYER_WORK *ew )
{
	work_free( ew ) ;
}
