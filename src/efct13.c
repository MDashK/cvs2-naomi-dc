/* Ryo's effects: a loose part, a work drawn from pictures his frames name just behind him, set
   at his place and way while it is shown. */
#include "player.h"

/* its own work, over the fighter's fields from obj_mtx */
typedef struct SHL19_WORK {
	Sint32	*tbl ;		/* 000: his pictures' table */
} SHL19_WORK ;
#define SHL19_WK( w )	( ( SHL19_WORK * )&( w )->obj_mtx )

static void efct13_main( PLAYER_WORK *ew ) ;
static void efct13_int( PLAYER_WORK *ew ) ;
static void efct13_mov( PLAYER_WORK *ew ) ;
static void type_0000( PLAYER_WORK *ew ) ;
static void efct13_die( PLAYER_WORK *ew ) ;
static void efct13_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			His part set up when he comes in, its work returned	*/
/****************************************************************/
PLAYER_WORK *efct13_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 0, 0 ) ) ){
		ew->work_func = efct13_main ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->be_flag = 1 ;
		ew->sub_no = w->pl_index ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each frame: drawn as he is, just behind him, and	*/
/*			its step run unless a super stops the screen		*/
/*==============================================================*/
static void efct13_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		efct13_int,
		efct13_mov,
		efct13_die,
		efct13_ers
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
/*			The first step: his data, pictures' table, place	*/
/*			and colours taken, hidden							*/
/*==============================================================*/
static void efct13_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	SHL19_WORK *wk = SHL19_WK( ew ) ;
	PL_CHAR_HEAD *hd ;

	ew->routine_0 ++ ;
	ew->disp_flag = 0 ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	wk->tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ew->xyz = w->xyz ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/*==============================================================*/
/*			Its steps, by its type; gone once his work is		*/
/*			another fighter's									*/
/*==============================================================*/
static void efct13_mov( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type_0000,
		type_0000
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			The picture his frame names for the part, set when	*/
/*			it changes, at his place and way; hidden for none	*/
/*==============================================================*/
static void type_0000( PLAYER_WORK *ew )
{
	SHL19_WORK *wk = SHL19_WK( ew ) ;
	PLAYER_WORK *w = ew->master_w ;

	switch( ew->routine_1 ){
	case 0 :
		ew->routine_1 ++ ;
		ew->dir = 0 ;
	case 1 :
		if( w->cg_adrs->back_char ){
			ew->disp_flag = 1 ;
			if( ew->dir != w->cg_adrs->back_char ){
				ew->dir = w->cg_adrs->back_char ;
				ef_char_set( ew, wk->tbl, w->cg_adrs->back_char ) ;
			}
			ew->rl_flag = w->rl_flag ;
			ew->xyz = w->xyz ;
		}
		else {
			ew->disp_flag = 0 ;
			ew->dir = 0 ;
		}
		break ;
	}
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void efct13_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ew->disp_flag = 0 ;
}

static void efct13_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}
