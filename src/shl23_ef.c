/* Ryuji Yamazaki's effects: the flashes of his kicks and his grab, the paler ones and the one
   thrown in his entrance against character 18. */
#include "player.h"

static void ef23_set( PLAYER_WORK *w, Uint8 no ) ;
static void ef23_main( PLAYER_WORK *ew ) ;
static void ef23_init( PLAYER_WORK *ew ) ;
static void ef23_move( PLAYER_WORK *ew ) ;
static PLAYER_WORK *ef23_obj_set( PLAYER_WORK *w, Uint8 no ) ;
static void ef23_obj_main( PLAYER_WORK *ew ) ;
static void ef23_obj_init( PLAYER_WORK *ew ) ;
static void ef23_obj_move( PLAYER_WORK *ew ) ;
static PLAYER_WORK *ef23_tall_set( PLAYER_WORK *w, Uint8 no ) ;
static void ef23_pale_main( PLAYER_WORK *ew ) ;
static void ef23_pale_init( PLAYER_WORK *ew ) ;
static PLAYER_WORK *ef23_back_set( PLAYER_WORK *w, Uint8 no ) ;
static PLAYER_WORK *ef23_pale_set( PLAYER_WORK *w, Uint8 no ) ;
static PLAYER_WORK *ef23_ent_set( PLAYER_WORK *w, Uint8 no ) ;
static void ef23_ent_main( PLAYER_WORK *ew ) ;
static void ef23_ent_init( PLAYER_WORK *ew ) ;
static void ef23_ent_move( PLAYER_WORK *ew ) ;
static void ef23_ent_fly( PLAYER_WORK *ew ) ;
static void ef23_ent_wait( PLAYER_WORK *ew ) ;
static void ef23_ent_end( PLAYER_WORK *ew ) ;
static void ef23_tall_main( PLAYER_WORK *ew ) ;
static void ef23_die( PLAYER_WORK *ew ) ;
static void ef23_free( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his, by its type						*/
/****************************************************************/
void shl23_ef_set( PLAYER_WORK *w, Uint8 no )
{
	switch( no ){
	case 0 :
		ef23_tall_set( w, 17 ) ;
		ef23_pale_set( w, 18 ) ;
		break ;
	case 1 :
		ef23_set( w, 18 ) ;
		break ;
	case 2 :
		ef23_tall_set( w, 19 ) ;
		break ;
	case 3 :
		ef23_obj_set( w, 28 ) ;
		break ;
	case 4 :
		ef23_back_set( w, w->atck_level + 50 ) ;
		break ;
	case 5 :
		ef23_ent_set( w, 48 ) ;
		break ;
	}
}

/*==============================================================*/
/*			A flash in front of him: picture no					*/
/*==============================================================*/
static void ef23_set( PLAYER_WORK *w, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 0, 0 ) ) ){
		ew->work_func = ef23_main ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->type = no ;
		ew->be_flag = 1 ;
		ew->spr_x1_flag = 0 ;
		ew->sub_type = 1 ;
	}
}

/* each frame: drawn as he is, behind him or in front by sub_type, unless his opponent is stopped;
   gone once his work is another fighter's */
static void ef23_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ef23_init,
		ef23_move,
		ef23_die,
		ef23_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->col.a = w->col.a ;
	ew->obj_flag = w->obj_flag | OBJ_TRNSL ;
	ew->scale = w->scale ;
	ew->prio = w->prio ;
	if( !ew->sub_type ) ew->sub_prio = w->sub_prio - 1 ;
	else ew->sub_prio = w->sub_prio + 1 ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

/* picture type at his place, solid */
static void ef23_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, ew->type ) ;
	ew->xyz = w->xyz ;
	ew->xyz.z.w.h -= 4 ;
	ew->col.a = 1.0f ;
	ew->obj_flag = w->obj_flag ;
	ew->obj_flag |= OBJ_TRNSL ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/* at his x to its animation's end, while his special move goes on */
static void ef23_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( ew->cg_end_flag < 0 || w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 != 7 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else {
		ef_char_move( ew ) ;
		ew->xyz.x.w.h = w->xyz.x.w.h ;
	}
	ew->obj_flag = w->obj_flag ;
}

/*==============================================================*/
/*			A flash drawn with his own flags					*/
/*==============================================================*/
static PLAYER_WORK *ef23_obj_set( PLAYER_WORK *w, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 0, 0 ) ) ){
		ew->work_func = ef23_obj_main ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->type = no ;
		ew->be_flag = 1 ;
		ew->unk_8d = 0 ;
		ew->sub_type = 1 ;
	}
	return ew ;
}

static void ef23_obj_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ef23_obj_init,
		ef23_obj_move,
		ef23_die,
		ef23_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->col.a = w->col.a ;
	ew->obj_flag = w->obj_flag | OBJ_TRNSL ;
	ew->scale = w->scale ;
	ew->prio = w->prio ;
	if( !ew->sub_type ) ew->sub_prio = w->sub_prio - 1 ;
	else ew->sub_prio = w->sub_prio + 1 ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

static void ef23_obj_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ef23_init( ew ) ;
	ew->obj_flag = w->obj_flag ;
}

static void ef23_obj_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( ew->cg_end_flag < 0 || w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 != 7 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else {
		ef_char_move( ew ) ;
		ew->xyz.x.w.h = w->xyz.x.w.h ;
	}
	ew->obj_flag = w->obj_flag ;
}

/*==============================================================*/
/*			A paler flash behind him, half as tall again		*/
/*==============================================================*/
static PLAYER_WORK *ef23_tall_set( PLAYER_WORK *w, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 0, 0 ) ) ){
		ew->work_func = ef23_tall_main ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->type = no ;
		ew->be_flag = 1 ;
		ew->spr_x1_flag = 0 ;
		ew->sub_type = 0 ;
	}
	return ew ;
}

/*==============================================================*/
/*			A paler flash, at 0.7								*/
/*==============================================================*/
static void ef23_pale_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ef23_pale_init,
		ef23_move,
		ef23_die,
		ef23_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->col.a = w->col.a * 0.7f ;
	ew->obj_flag = w->obj_flag | OBJ_TRNSL ;
	ew->scale = w->scale ;
	ew->prio = w->prio ;
	if( !ew->sub_type ) ew->sub_prio = w->sub_prio - 1 ;
	else ew->sub_prio = w->sub_prio + 1 ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

static void ef23_pale_init( PLAYER_WORK *ew )
{
	ef23_init( ew ) ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	ew->col.a = 0.7f ;
	ew->obj_flag |= OBJ_TRNSL ;
}

/* a flash behind him; it clears his own sub_type, not the effect's */
static PLAYER_WORK *ef23_back_set( PLAYER_WORK *w, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 0, 0 ) ) ){
		ew->work_func = ef23_main ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->type = no ;
		ew->be_flag = 1 ;
		ew->spr_x1_flag = 0 ;
		w->sub_type = 0 ;
	}
	return ew ;
}

/* a paler flash in front of him */
static PLAYER_WORK *ef23_pale_set( PLAYER_WORK *w, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 0, 0 ) ) ){
		ew->work_func = ef23_pale_main ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->type = no ;
		ew->be_flag = 1 ;
		ew->spr_x1_flag = 0 ;
		ew->sub_type = 1 ;
	}
	return ew ;
}

/*==============================================================*/
/*			His entrance's: thrown before him, it sounds as his	*/
/*			opponent's when its frames say, and turns to		*/
/*			picture 49 when his opponent's frame says			*/
/*==============================================================*/
static PLAYER_WORK *ef23_ent_set( PLAYER_WORK *w, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 0, 0 ) ) ){
		ew->work_func = ef23_ent_main ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->type = no ;
		ew->be_flag = 1 ;
		ew->spr_x1_flag = 0 ;
		ew->sub_type = 0 ;
	}
	return ew ;
}

static void ef23_ent_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ef23_ent_init,
		ef23_ent_move,
		ef23_die,
		ef23_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->col.a = w->col.a ;
	ew->obj_flag = w->obj_flag ;
	ew->scale = w->scale ;
	ew->prio = w->prio ;
	if( !ew->sub_type ) ew->sub_prio = w->sub_prio - 10 ;
	else ew->sub_prio = w->sub_prio + 10 ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

/* 59 before him at his size, moving on at 6.25 a frame */
static void ef23_ent_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ef23_init( ew ) ;
	ew->routine_1 = 0 ;
	ew->rate_x = w->rl_flag ? 0x64000 : -0x64000 ;
	ew->xyz.x.w.h += w->rl_flag ? ( Sint16 )( w->scale.x * 59.0f ) : ( Sint16 )-( w->scale.x * 59.0f ) ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
}

static void ef23_ent_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ef23_ent_fly,
		ef23_ent_wait,
		ef23_ent_end
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	tbl[ew->routine_1]( ew ) ;
	ew->obj_flag = w->obj_flag ;
}

/* on while its frames say, to its animation's end */
static void ef23_ent_fly( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->cg_end_flag < 0 ) ew->routine_1 ++ ;
	ef_char_move( ew ) ;
	if( ew->cg_prm ){
		ew->cg_prm = 0 ;
		ew->char_side = em->pl_index ;
		ew->pl_type = em->pl_type ;
		CpSnd_wk_vo_Req( ew, 44 ) ;
		ew->char_side = w->pl_index ;
		ew->pl_type = w->pl_type ;
	}
	if( ew->cg_type ) ew->xyz.x.l += ew->rate_x ;
}

static void ef23_ent_wait( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	if( em->cg_type ){
		ew->routine_1 ++ ;
		hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
		tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
		ef_char_set( ew, tbl, 49 ) ;
		ew->char_side = em->pl_index ;
		ew->pl_type = em->pl_type ;
		CpSnd_wk_vo_Req( ew, 44 ) ;
		ew->char_side = w->pl_index ;
		ew->pl_type = w->pl_type ;
	}
}

static void ef23_ent_end( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	ef_char_move( ew ) ;
}

/* paler, and half as tall again */
static void ef23_tall_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ef23_pale_init,
		ef23_move,
		ef23_die,
		ef23_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->col.a = w->col.a * 0.7f ;
	ew->obj_flag = w->obj_flag | OBJ_TRNSL ;
	ew->scale = w->scale ;
	ew->scale.y *= 1.5f ;
	ew->prio = w->prio ;
	if( !ew->sub_type ) ew->sub_prio = w->sub_prio - 1 ;
	else ew->sub_prio = w->sub_prio + 1 ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void ef23_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ef23_free( ew ) ;
}

static void ef23_free( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}
