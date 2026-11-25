/* Evil Ryu's effect: the mark at the middle of the screen after one of his moves. */
#include "player.h"

static void metsu_set( PLAYER_WORK *w, Uint8 type ) ;
static void metsu_main( PLAYER_WORK *ew ) ;
static void metsu_init( PLAYER_WORK *ew ) ;
static void metsu_move( PLAYER_WORK *ew ) ;
static void ef15_die( PLAYER_WORK *ew ) ;
static void ef15_free( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his, by its type						*/
/****************************************************************/
void shl15_ef_set( PLAYER_WORK *w, Uint8 type )
{
	switch( type ){
	case 0 :
		metsu_set( w, 0 ) ;
		break ;
	}
}

/*==============================================================*/
/*			The mark's work										*/
/*==============================================================*/
static void metsu_set( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = work_get( 0, 2, 0 ) ) ){
		ew->work_func = metsu_main ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->type = type ;
		ew->be_flag = 1 ;
	}
}

/*==============================================================*/
/*			Each frame: drawn as he is, on its own layer, at	*/
/*			the screen's middle, 81 over his floor and with the	*/
/*			screen's shake; its step run every frame			*/
/*==============================================================*/
static void metsu_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		metsu_init,
		metsu_move,
		ef15_die,
		ef15_free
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
	ew->xyz.x.w.h = scr_work.center_x.w.h ;
	ew->xyz.y.w.h = scr_work.quake_y / 2 + w->ground_y + 81 ;
	tbl[ew->routine_0]( ew ) ;
}

/* the first step: picture 0, unturned, for at least 10 frames */
static void metsu_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->rl_flag = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, 0 ) ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->disp_flag = 1 ;
	ew->timer0 = 10 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
}

/* hidden once its frames are up and Sys->finish_timer is clear */
static void metsu_move( PLAYER_WORK *ew )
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
/*			The end												*/
/*==============================================================*/
static void ef15_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
}

static void ef15_free( PLAYER_WORK *ew )
{
	work_free( ew ) ;
}
