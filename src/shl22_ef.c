/* Geese Howard's effects: the flashes of his Shippuken, his Reppuken, his three shots and his
   Raging Storm, and the one of his entrance. */
#include "player.h"
#include "pl22_def.h"

static void ef22_main( PLAYER_WORK *ew ) ;
static void ef22_0( PLAYER_WORK *ew ) ;
static void ef22_0_init( PLAYER_WORK *ew ) ;
static void ef22_0_move( PLAYER_WORK *ew ) ;
static void ef22_0_on( PLAYER_WORK *ew ) ;
static void ef22_1( PLAYER_WORK *ew ) ;
static void ef22_1_init( PLAYER_WORK *ew ) ;
static void ef22_1_move( PLAYER_WORK *ew ) ;
static void ef22_2( PLAYER_WORK *ew ) ;
static void ef22_2_init( PLAYER_WORK *ew ) ;
static void ef22_2_move( PLAYER_WORK *ew ) ;
static void ef22_3( PLAYER_WORK *ew ) ;
static void ef22_3_init( PLAYER_WORK *ew ) ;
static void ef22_3_move( PLAYER_WORK *ew ) ;
static void ef22_3_on( PLAYER_WORK *ew ) ;
static void ef22_3_last( PLAYER_WORK *ew ) ;
static void ef22_4( PLAYER_WORK *ew ) ;
static void ef22_4_init( PLAYER_WORK *ew ) ;
static void ef22_4_move( PLAYER_WORK *ew ) ;
static void ef22_4_fade( PLAYER_WORK *ew ) ;
static void ef22_die( PLAYER_WORK *ew ) ;
static void ef22_free( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his: type its kind, no 0 behind him or	*/
/*			1 in front											*/
/****************************************************************/
void shl22_ef_set( PLAYER_WORK *w, Uint8 type, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = work_get( 0, 0, 0 ) ) ){
		ew->work_func = ef22_main ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->type = type ;
		ew->sub_type = no ;
		ew->be_flag = 1 ;
		ew->spr_x1_flag = 0 ;
	}
}

/*==============================================================*/
/*			Each frame: drawn as he is, just behind him, by		*/
/*			its kind unless his opponent is stopped; gone once	*/
/*			his work is another fighter's						*/
/*==============================================================*/
static void ef22_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ef22_0,
		ef22_1,
		ef22_2,
		ef22_3,
		ef22_4
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
		return ;
	}
	ew->col.a = w->col.a ;
	ew->obj_flag = w->obj_flag | OBJ_TRNSL ;
	ew->scale = w->scale ;
	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio - 1 ;
	if( em->sa_stop_flag == 0 ) tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			Kind 0: the Shippuken's flash, on him to its		*/
/*			animation's end while his special move goes on		*/
/*==============================================================*/
static void ef22_0( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ef22_0_init,
		ef22_0_move,
		ef22_die,
		ef22_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/* picture 1 */
static void ef22_0_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, 1 ) ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->xyz = w->xyz ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

static void ef22_0_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ef22_0_on
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 != 7 ){
		ew->routine_0 ++ ;
		return ;
	}
	tbl[ew->routine_1]( ew ) ;
}

static void ef22_0_on( PLAYER_WORK *ew )
{
	ew->xyz = ew->master_w->xyz ;
	ef_char_move2( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			Kind 1: the Reppuken's flash, pictures 3 and 2;		*/
/*			kind 2: the three shots', 4 and 5, as kind 1		*/
/*==============================================================*/
static void ef22_1( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ef22_1_init,
		ef22_1_move,
		ef22_die,
		ef22_free
	} ;

	if( ew->sub_type ){
		ew->prio = ew->master_w->prio ;
		ew->sub_prio = ew->master_w->sub_prio + 1 ;
	}
	tbl[ew->routine_0]( ew ) ;
}

static void ef22_1_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	if( !ew->sub_type ) ef_char_set2( ew, tbl, 3 ) ;
	else ef_char_set2( ew, tbl, 2 ) ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->xyz = w->xyz ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/* on him to its animation's end while his special move goes on */
static void ef22_1_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 != 7 ){
		ew->routine_0 ++ ;
		return ;
	}
	ew->xyz = w->xyz ;
	ef_char_move2( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

static void ef22_2( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ef22_2_init,
		ef22_2_move,
		ef22_die,
		ef22_free
	} ;

	if( ew->sub_type ){
		ew->prio = ew->master_w->prio ;
		ew->sub_prio = ew->master_w->sub_prio + 1 ;
	}
	tbl[ew->routine_0]( ew ) ;
}

static void ef22_2_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	if( !ew->sub_type ) ef_char_set2( ew, tbl, 4 ) ;
	else ef_char_set2( ew, tbl, 5 ) ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->xyz = w->xyz ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

static void ef22_2_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 != 7 ){
		ew->routine_0 ++ ;
		return ;
	}
	ew->xyz = w->xyz ;
	ef_char_move2( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			Kind 3: the Raging Storm's, pictures 6 and 8, then	*/
/*			7 and 9 for its last part							*/
/*==============================================================*/
static void ef22_3( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ef22_3_init,
		ef22_3_move,
		ef22_die,
		ef22_free
	} ;

	if( ew->sub_type ){
		ew->prio = ew->master_w->prio ;
		ew->sub_prio = ew->master_w->sub_prio + 1 ;
	}
	tbl[ew->routine_0]( ew ) ;
}

static void ef22_3_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	if( !ew->sub_type ) ef_char_set2( ew, tbl, 6 ) ;
	else ef_char_set2( ew, tbl, 8 ) ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->xyz = w->xyz ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	ef22_3_move( ew ) ;
}

/* on him while his super combo 3 goes on, unless he is stopped */
static void ef22_3_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ef22_3_on,
		ef22_3_last
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 != 8 || w->pl_sp_kind != 3 ) ew->routine_0 ++ ;
	else {
		ew->xyz = w->xyz ;
		if( w->hit_stop2 == 0 ) tbl[ew->routine_1]( ew ) ;
	}
}

/* to the start of its last part */
static void ef22_3_on( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ef_char_move2( ew ) ;
	if( PL22_LW( w )->storm_end_flag ){
		ew->routine_1 ++ ;
		hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
		tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
		if( !ew->sub_type ) ef_char_set2( ew, tbl, 7 ) ;
		else ef_char_set2( ew, tbl, 9 ) ;
	}
}

/* to its animation's end */
static void ef22_3_last( PLAYER_WORK *ew )
{
	ef_char_move2( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			Kind 4: his entrance's, picture 10 in front of him,	*/
/*			fading out over 30 frames							*/
/*==============================================================*/
static void ef22_4( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ef22_4_init,
		ef22_4_move,
		ef22_die,
		ef22_free
	} ;

	ew->prio = ew->master_w->prio ;
	ew->sub_prio = ew->master_w->sub_prio + 1 ;
	tbl[ew->routine_0]( ew ) ;
}

static void ef22_4_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, 10 ) ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->xyz = w->xyz ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
	ew->timer0 = 30 ;
	ef22_4_move( ew ) ;
}

static void ef22_4_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ef22_4_fade
	} ;

	tbl[ew->routine_1]( ew ) ;
}

static void ef22_4_fade( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->xyz = w->xyz ;
	ew->col.a -= 1.0f / 30.0f ;
	if( ew->timer0-- == 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void ef22_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ew->disp_flag = 0 ;
}

static void ef22_free( PLAYER_WORK *ew )
{
	work_free( ew ) ;
}
