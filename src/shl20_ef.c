/* Mai Shiranui's effects: two flames on her through the Hishou Ryuu En Jin (her special move 7),
   behind her and in front, the one behind ending in picture 22. Nothing in either program sets
   them; they sit between Terry's effects and Geese's, and hers is the only move 7 there that is
   a special move. */
#include "player.h"

static void ef20_set( PLAYER_WORK *w, Uint8 no ) ;
static void ef20_main( PLAYER_WORK *ew ) ;
static void ef20_init( PLAYER_WORK *ew ) ;
static void ef20_move( PLAYER_WORK *ew ) ;
static void ef20_on( PLAYER_WORK *ew ) ;
static void ef20_end( PLAYER_WORK *ew ) ;
static void ef20_die( PLAYER_WORK *ew ) ;
static void ef20_free( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A flame: 0 behind her, 1 in front					*/
/****************************************************************/
void shl20_ef_set( PLAYER_WORK *w, Uint8 type )
{
	switch( type ){
	case 0 :
		ef20_set( w, 0 ) ;
		break ;
	case 1 :
		ef20_set( w, 1 ) ;
		break ;
	}
}

/*==============================================================*/
/*			Its work, of kind no								*/
/*==============================================================*/
static void ef20_set( PLAYER_WORK *w, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = work_get( 0, 0, 0 ) ) ){
		ew->work_func = ef20_main ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->type = no ;
		ew->be_flag = 1 ;
	}
}

/*==============================================================*/
/*			Each frame: drawn as she is at twice her size, by	*/
/*			its step unless her opponent is stopped; gone once	*/
/*			her work is another fighter's						*/
/*==============================================================*/
static void ef20_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ef20_init,
		ef20_move,
		ef20_die,
		ef20_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
		return ;
	}
	ew->prio = w->prio ;
	if( ew->type ) ew->sub_prio = w->sub_prio + 1 ;
	else ew->sub_prio = w->sub_prio - 1 ;
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->scale.x *= 2.0f ;
	ew->scale.y *= 2.0f ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

/* picture 20 or 21 by its kind, at her place as she faces */
static void ef20_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->xyz = w->xyz ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, ew->type + 20 ) ;
	ew->rate_x = 70 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 32 ;
	ew->size_right = ew->size_left = 32 ;
}

static void ef20_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ef20_on,
		ef20_end
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/* at her place while her unk_114[1] is set and the move goes on; then the one behind shows
   picture 22, the one in front is hidden */
static void ef20_on( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	Uint8 *p = w->unk_114 ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->xyz = w->xyz ;
	if( scr_in_x_ck( ew ) == 0 ) ew->routine_1 ++ ;
	else if( ( w->routine_0 != 1 && w->routine_1 != 1 ) || p[1] == 0 ){
		ew->routine_1 ++ ;
		if( !ew->type ){
			hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
			tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
			ef_char_set2( ew, tbl, 22 ) ;
		}
		else ew->disp_flag = 0 ;
	}
	else if( ew->type == 1 && ew->cg_end_flag < 0 ){
		ew->routine_1 ++ ;
		ew->disp_flag = 0 ;
	}
	else if( w->routine_2 != 7 || w->pl_sp_kind != 7 ){
		ew->routine_1 ++ ;
		if( !ew->type ){
			hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
			tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
			ef_char_set2( ew, tbl, 22 ) ;
		}
	}
	ef_char_move2( ew ) ;
}

/* at her place to its animation's end, or until her move is over */
static void ef20_end( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->xyz = w->xyz ;
	if( scr_in_x_ck( ew ) == 0 ) ew->routine_0 ++ ;
	else if( ( w->routine_0 != 1 && w->routine_1 != 1 ) || ew->cg_end_flag < 0
	  || w->routine_2 != 7 || w->pl_sp_kind != 7 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	ef_char_move2( ew ) ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void ef20_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
}

static void ef20_free( PLAYER_WORK *ew )
{
	work_free( ew ) ;
}
