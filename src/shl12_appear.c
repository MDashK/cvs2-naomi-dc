/* Cammy's entrance effect: a work drawn from her pictures on the floor below her, which jumps
   away once she lands and fades out. */
#include "player.h"

/* its own work, over the fighter's fields from obj_mtx */
typedef struct SHL12_APPEAR_WORK {
	Sint32	*tbl ;		/* 000: Cammy's pictures' table */
} SHL12_APPEAR_WORK ;
#define APPEAR_WK( w )	( ( SHL12_APPEAR_WORK * )&( w )->obj_mtx )

static void pl0c_eff_main( PLAYER_WORK *ew ) ;
static void appear_init( PLAYER_WORK *ew ) ;
static void appear_move( PLAYER_WORK *ew ) ;
static void type_0000( PLAYER_WORK *ew ) ;
static void appear_die( PLAYER_WORK *ew ) ;
static void appear_free( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			Her entrance effect of type type set, its work		*/
/*			returned											*/
/****************************************************************/
PLAYER_WORK *pl0c_eff_set( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 0, 0 ) ) ){
		ew->work_func = pl0c_eff_main ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 1 ;
		ew->be_flag = 1 ;
		ew->type = type ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each frame: gone once her work is another			*/
/*			fighter's; else her size taken, just behind her,	*/
/*			and its step run unless a super stops the screen	*/
/*==============================================================*/
static void pl0c_eff_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		appear_init,
		appear_move,
		appear_die,
		appear_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio - 1 ;
	ew->scale = w->scale ;
	if( pl_sa_freeze_ck() == 0 ) tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first step: her data and pictures' table taken,	*/
/*			hidden until she lands								*/
/*==============================================================*/
static void appear_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w ;
	PL_CHAR_HEAD *hd ;

	ew->routine_0 ++ ;
	w = ew->master_w ;
	ew->pl_adrs = w->pl_adrs ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	APPEAR_WK( ew )->tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->disp_flag = 0 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
	appear_move( ew ) ;
}

/*==============================================================*/
/*			Its steps, by its type								*/
/*==============================================================*/
static void appear_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type_0000,
		type_0000
	} ;

	tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			Put on the floor below her; once she has landed it	*/
/*			jumps up and away from her way, then fades out		*/
/*==============================================================*/
static void type_0000( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	switch( ew->routine_1 ){
	case 0 :
		ew->routine_1 ++ ;
		ew->obj_flag = 0 ;
		ef_char_set( ew, APPEAR_WK( ew )->tbl, 1 ) ;
		ew->rl_flag = w->rl_flag ;
		ew->xyz.x.w.h = w->xyz.x.w.h ;
		ew->xyz.y.w.h = w->ground_y ;
		ew->disp_flag = 0 ;
		break ;
	case 1 :
		if( Sys->move_stop ) break ;
		if( w->cg_type == 0 ) break ;
		ew->routine_1 ++ ;
		ew->disp_flag = 1 ;
		ew->timer0 = 19 ;
		ew->rate_x = 0x20000 ;
		ew->rate_gx = 0 ;
		ew->rate_y = 0x60000 ;
		ew->rate_gy = -0x4000 ;
		if( ew->rl_flag ) ew->rate_x = -ew->rate_x ;
		break ;
	case 2 :
		ew->timer0 -- ;
		if( ew->timer0 <= 0 ){
			ew->routine_1 ++ ;
			ew->timer0 = 32 ;
			ew->col.a = 1.0f ;
		}
		pl_jump_sub( ew ) ;
		ef_char_move( ew ) ;
		break ;
	case 3 :
		ew->obj_flag = OBJ_TRNSL ;
		ew->col.a -= 0.03125f ;
		ew->timer0 -- ;
		if( ew->timer0 <= 0 ){
			ew->routine_0 ++ ;
			break ;
		}
		pl_jump_sub( ew ) ;
		ef_char_move( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void appear_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ew->disp_flag = 0 ;
}

static void appear_free( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}
