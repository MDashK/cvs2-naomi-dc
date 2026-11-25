/* Raiden's effects: a flash on him, picture 1 or 2, shown until his frame's cg_type is 2. Nothing
   in either program sets it; it sits between Yamazaki's effects and Rugal's. */
#include "player.h"

static void ef24_set( PLAYER_WORK *w, Uint8 no ) ;
static void ef24_main( PLAYER_WORK *ew ) ;
static void ef24_init( PLAYER_WORK *ew ) ;
static void ef24_move( PLAYER_WORK *ew ) ;
static void ef24_die( PLAYER_WORK *ew ) ;
static void ef24_free( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A flash: type 0 picture 1, 1 picture 2				*/
/****************************************************************/
void shl24_ef_set( PLAYER_WORK *w, Uint8 type )
{
	switch( type ){
	case 0 :
		ef24_set( w, 1 ) ;
		break ;
	case 1 :
		ef24_set( w, 2 ) ;
		break ;
	}
}

static void ef24_set( PLAYER_WORK *w, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = work_get( 0, 0, 0 ) ) ){
		ew->work_func = ef24_main ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->type = no ;
		ew->be_flag = 1 ;
		ew->spr_x1_flag = 0 ;
	}
}

/* each frame: drawn as he is, just behind him, unless his opponent is stopped; gone once his
   work is another fighter's */
static void ef24_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ef24_init,
		ef24_move,
		ef24_die,
		ef24_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
		return ;
	}
	ew->obj_flag = w->obj_flag ;
	ew->obj_flag = w->obj_flag ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio - 1 ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

/* picture type at his place, hidden for its first frame */
static void ef24_init( PLAYER_WORK *ew )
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
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	ew->xyz = w->xyz ;
	ew->xyz.z.w.h -= 4 ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 0 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/* on him until his frame's cg_type is 2 */
static void ef24_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->disp_flag = 1 ;
	if( w->cg_type == 2 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else {
		ew->xyz = w->xyz ;
		ef_char_move2( ew ) ;
	}
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void ef24_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ef24_free( ew ) ;
}

static void ef24_free( PLAYER_WORK *ew )
{
	work_free( ew ) ;
}
