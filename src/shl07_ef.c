/* Blanka's effects: the sparks of his Ground Shave Rolling, the glow over him as it starts and
   the bursts its roll gives off, each at twice its size while its cg_type is set. */
#include "player.h"

static void shave_set( PLAYER_WORK *w, Uint8 type ) ;
static void shave_main( PLAYER_WORK *ew ) ;
static void shave_init( PLAYER_WORK *ew ) ;
static void shave_move( PLAYER_WORK *ew ) ;
static void shave_die( PLAYER_WORK *ew ) ;
static void shave_free( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his, by its type: the Ground Shave's	*/
/*			glow (picture 78), then its bursts (72 to 74)		*/
/****************************************************************/
void shl07_ef_set( PLAYER_WORK *w, Uint8 type )
{
	switch( type ){
	case 0 :
		shave_set( w, 78 ) ;
		break ;
	case 1 :
		shave_set( w, 72 ) ;
		break ;
	case 2 :
		shave_set( w, 73 ) ;
		break ;
	case 3 :
		shave_set( w, 74 ) ;
		break ;
	}
}

/*==============================================================*/
/*			A spark's work, with its picture					*/
/*==============================================================*/
static void shave_set( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = work_get( 0, 0, 0 ) ) ){
		ew->work_func = shave_main ;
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
/*			set; twice his size while its cg_type is set; gone	*/
/*			once his work is another fighter's					*/
/*==============================================================*/
static void shave_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shave_init,
		shave_move,
		shave_die,
		shave_free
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
	if( ew->cg_type ){
		ew->scale.x *= 2.0f ;
		ew->scale.y *= 2.0f ;
	}
}

/*==============================================================*/
/*			The first step: its picture, at his place and way	*/
/*==============================================================*/
static void shave_init( PLAYER_WORK *ew )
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
/*			The glow over him while his roll starts; a burst	*/
/*			above his height, 32 or 56 by its picture, while it	*/
/*			lasts; hidden after									*/
/*==============================================================*/
static void shave_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( ew->type != 78 ){
		if( ew->type != 72 ) ew->xyz.y.w.h = ( int )( ew->scale.y * 32.0f ) + w->xyz.y.w.h ;
		if( ew->type != 73 ) ew->xyz.y.w.h = ( int )( ew->scale.y * 56.0f ) + w->xyz.y.w.h ;
		if( ew->cg_end_flag < 0 ){
			ew->routine_0 ++ ;
			ew->disp_flag = 0 ;
		}
		else ef_char_move2( ew ) ;
	}
	else {
		ew->xyz = w->xyz ;
		ew->xyz.y.w.h += ( int )( ew->scale.y * 16.0f ) ;
		if( w->routine_0 != 1 || w->routine_1 != 0 || w->routine_3 > 4 ){
			ew->routine_0 ++ ;
			ew->disp_flag = 0 ;
		}
		else ef_char_move2( ew ) ;
	}
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void shave_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	shave_free( ew ) ;
}

static void shave_free( PLAYER_WORK *ew )
{
	work_free( ew ) ;
}
