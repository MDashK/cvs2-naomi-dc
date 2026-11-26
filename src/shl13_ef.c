/* Akuma's effects: the mark shown on the frames of his that ask for it, the pictures beside him
   that fade out after his Shun Goku Satsu and fade in after one of his throws, the picture that
   follows his frames, and the mark at the middle of the screen after his Shun Goku Satsu; on the
   Dreamcast also a solid picture beside him. */
#include "player.h"

static void ef13_set( PLAYER_WORK *w, Uint8 type ) ;
static void ten_set( PLAYER_WORK *w, Uint8 type ) ;
static void mark_set( PLAYER_WORK *w, Uint8 type ) ;
static void pls0d_fr1_move( PLAYER_WORK *ew ) ;
static void pls0d_fr2_move( PLAYER_WORK *ew ) ;
#ifdef CVS2_REV2
static void pls0d_fr5_move( PLAYER_WORK *ew ) ;
#endif
static void pls0d_fr3_move( PLAYER_WORK *ew ) ;
static void pls0d_fr4_move( PLAYER_WORK *ew ) ;
static void ten_init( PLAYER_WORK *ew ) ;
static void ten_move( PLAYER_WORK *ew ) ;
static void mark_main( PLAYER_WORK *ew ) ;
static void pls0d_fr1_int( PLAYER_WORK *ew ) ;
static void pls0d_fr2_int( PLAYER_WORK *ew ) ;
#ifdef CVS2_REV2
static void pls0d_fr5_int( PLAYER_WORK *ew ) ;
#endif
static void pls0d_fr3_int( PLAYER_WORK *ew ) ;
static void pls0d_int( PLAYER_WORK *ew ) ;
static void pls0d_fr1_mov( PLAYER_WORK *ew ) ;
static void pls0d_fr2_mov( PLAYER_WORK *ew ) ;
#ifdef CVS2_REV2
static void pls0d_fr5_mov( PLAYER_WORK *ew ) ;
#endif
static void pls0d_mov( PLAYER_WORK *ew ) ;
static void pls0d_fr3_mov( PLAYER_WORK *ew ) ;
static void pls0d_die( PLAYER_WORK *ew ) ;
static void ef13_free( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his, by its type						*/
/****************************************************************/
void shl13_ef_set( PLAYER_WORK *w, Uint8 type )
{
	switch( type ){
	case 0 :
		mark_set( w, 2 ) ;
		break ;
	case 1 :
		ef13_set( w, 0 ) ;
		break ;
	case 2 :
		ef13_set( w, 1 ) ;
		break ;
	case 3 :
		ef13_set( w, 3 ) ;
		break ;
	case 4 :
		ten_set( w, 4 ) ;
		break ;
#ifdef CVS2_REV2
	case 5 :
		ef13_set( w, 5 ) ;
		break ;
#endif
	}
}

/*==============================================================*/
/*			The works, each run by its own main					*/
/*==============================================================*/
static void ef13_set( PLAYER_WORK *w, Uint8 type )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls0d_fr1_move,
		pls0d_fr2_move,
		pls0d_fr2_move,
		pls0d_fr3_move,
		pls0d_fr4_move
#ifdef CVS2_REV2
		, pls0d_fr5_move
#endif
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 0, 0 ) ) ){
		ew->work_func = tbl[type] ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->type = type ;
		ew->be_flag = 1 ;
	}
}

static void ten_set( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 2, 0 ) ) ){
		ew->work_func = pls0d_fr4_move ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->type = type ;
		ew->be_flag = 1 ;
	}
}

static void mark_set( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 0, 0 ) ) ){
		ew->work_func = mark_main ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->type = type ;
		ew->be_flag = 1 ;
	}
}

/*==============================================================*/
/*			Each frame: at his size just behind him, its step	*/
/*			run unless his opponent's sa_stop_flag is set; gone	*/
/*			once his work is another fighter's					*/
/*==============================================================*/
static void pls0d_fr1_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls0d_fr1_int,
		pls0d_fr1_mov,
		pls0d_die,
		ef13_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio - 1 ;
	ew->scale = w->scale ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

static void pls0d_fr2_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls0d_fr2_int,
		pls0d_fr2_mov,
		pls0d_die,
		ef13_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio - 1 ;
	ew->scale = w->scale ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

#ifdef CVS2_REV2
/* in his colour */
static void pls0d_fr5_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls0d_fr5_int,
		pls0d_fr5_mov,
		pls0d_die,
		ef13_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio - 1 ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}
#endif

/* drawn as he is */
static void pls0d_fr3_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls0d_fr3_int,
		pls0d_fr3_mov,
		pls0d_die,
		ef13_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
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
/*			The mark at the screen's middle: drawn as he is,	*/
/*			on its own layer, 88 over his floor and with the	*/
/*			screen's shake; its step run every frame			*/
/*==============================================================*/
static void pls0d_fr4_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ten_init,
		ten_move,
		pls0d_die,
		ef13_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->prio = 7 ;
	ew->sub_prio = w->sub_prio - 1 ;
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->xyz.x.w.h = scr_work.center_x.w.h ;
	ew->xyz.y.w.h = scr_work.quake_y / 2 + w->ground_y + 88 ;
	tbl[ew->routine_0]( ew ) ;
}

/* the first step: picture 0, unturned, for at least 10 frames; run at once */
static void ten_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->rl_flag = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, 0 ) ;
	ew->xyz.x.w.h = scr_work.center_x.w.h ;
	ew->xyz.y.w.h = w->ground_y + 88 ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->disp_flag = 1 ;
	ew->timer0 = 10 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
	ten_move( ew ) ;
}

/* hidden once its frames are up and Sys->finish_timer is clear */
static void ten_move( PLAYER_WORK *ew )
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
/*			The mark on his frames: at his size and look just	*/
/*			in front of him										*/
/*==============================================================*/
static void mark_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls0d_int,
		pls0d_mov,
		pls0d_die,
		ef13_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio + 1 ;
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first steps										*/
/*==============================================================*/
/* picture 1, solid, 21 to the side he faces */
static void pls0d_fr1_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, 1 ) ;
	ew->xyz = w->xyz ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->obj_flag = w->obj_flag | OBJ_TRNSL ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	if( w->rl_flag ) ew->xyz.x.w.h += ( int )( ew->scale.x * 21.0f ) ;
	else ew->xyz.x.w.h -= ( int )( ew->scale.x * 21.0f ) ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/* picture 1, 21 to the side he faces; on the Dreamcast, from clear */
static void pls0d_fr2_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, 1 ) ;
	ew->xyz = w->xyz ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
#ifdef CVS2_REV2
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 0.0f ;
#endif
	if( w->rl_flag ) ew->xyz.x.w.h += ( int )( ew->scale.x * 21.0f ) ;
	else ew->xyz.x.w.h -= ( int )( ew->scale.x * 21.0f ) ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

#ifdef CVS2_REV2
/* as the one that fades in, but solid from the start */
static void pls0d_fr5_int( PLAYER_WORK *ew )
{
	pls0d_fr2_int( ew ) ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
}
#endif

/* picture 17, its dir his way */
static void pls0d_fr3_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = w->rl_flag ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, 17 ) ;
	ew->xyz = w->xyz ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/* the picture of its type, hidden until a frame of his asks for it */
static void pls0d_int( PLAYER_WORK *ew )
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
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 0 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/*==============================================================*/
/*			The moves											*/
/*==============================================================*/
/* beside him; fading out once his frame's cg_type is clear, hidden when gone */
static void pls0d_fr1_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( w->cg_type == 0 ){
		if( ew->col.a > 0.0f ){
			if( ( ew->col.a -= 0.1f ) <= 0.0f ){
				ew->routine_0 ++ ;
				ew->disp_flag = 0 ;
			}
		}
	}
	ew->xyz = w->xyz ;
	if( w->rl_flag ) ew->xyz.x.w.h += ( int )( ew->scale.x * 21.0f ) ;
	else ew->xyz.x.w.h -= ( int )( ew->scale.x * 21.0f ) ;
}

/* beside him, fading in */
static void pls0d_fr2_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( ew->col.a < 1.0f ) ew->col.a += 0.1f ;
	ew->xyz = w->xyz ;
	if( w->rl_flag ) ew->xyz.x.w.h += ( int )( ew->scale.x * 21.0f ) ;
	else ew->xyz.x.w.h -= ( int )( ew->scale.x * 21.0f ) ;
}

#ifdef CVS2_REV2
/* beside him */
static void pls0d_fr5_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->xyz = w->xyz ;
	if( w->rl_flag ) ew->xyz.x.w.h += ( int )( ew->scale.x * 21.0f ) ;
	else ew->xyz.x.w.h -= ( int )( ew->scale.x * 21.0f ) ;
}
#endif

/* shown at his place on the frames whose own_prm is set */
static void pls0d_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( w->cg_adrs->own_prm == 0 ) ew->disp_flag = 0 ;
	else {
		ew->disp_flag = 1 ;
		ew->xyz = w->xyz ;
		ew->rl_flag = w->rl_flag ;
		ef_char_move( ew ) ;
	}
}

/* at his place until his picture runs out */
static void pls0d_fr3_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( w->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	else {
		ew->disp_flag = 1 ;
		ew->xyz = w->xyz ;
		ew->rl_flag = w->rl_flag ;
		ef_char_move( ew ) ;
	}
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void pls0d_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
}

static void ef13_free( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}
