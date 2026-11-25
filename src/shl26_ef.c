/* Vice's effects: the flashes and dust of her grabs and slams, placed from her opponent, and the
   pictures her frames ask for (43 on), shown while she holds the one asked for. */
#include "player.h"

static void ef26_set( PLAYER_WORK *w, Uint8 no ) ;
static void ef26_main( PLAYER_WORK *ew ) ;
static void ef26_move( PLAYER_WORK *ew ) ;
static void ef26_frame_init( PLAYER_WORK *ew ) ;
static void ef26_frame_move( PLAYER_WORK *ew ) ;
static void ef26_init( PLAYER_WORK *ew ) ;
static void ef26_die( PLAYER_WORK *ew ) ;
static void ef26_free( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of hers: 0 to 3 kinds 1 to 4, 5 to 8 the	*/
/*			kinds of their number, 43 on her frames' pictures	*/
/****************************************************************/
void shl26_ef_set( PLAYER_WORK *w, Uint8 no )
{
	switch( no ){
	case 0 :
		ef26_set( w, 1 ) ;
		break ;
	case 1 :
		ef26_set( w, 2 ) ;
		break ;
	case 2 :
		ef26_set( w, 3 ) ;
		break ;
	case 3 :
		ef26_set( w, 4 ) ;
		break ;
	case 5 :
		ef26_set( w, 5 ) ;
		break ;
	case 6 :
		ef26_set( w, 6 ) ;
		break ;
	case 7 :
		ef26_set( w, 7 ) ;
		break ;
	case 8 :
		ef26_set( w, 8 ) ;
		break ;
	}
	if( no >= 43 ) ef26_set( w, no ) ;
}

/* its work of kind no; kind 5's first frame is run at once (even when it got none) */
static void ef26_set( PLAYER_WORK *w, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = work_get( 0, 0, 0 ) ) ){
		ew->work_func = ef26_main ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->type = no ;
		ew->be_flag = 1 ;
		ew->spr_x1_flag = 0 ;
		ew->prio = 2 ;
	}
	if( no == 5 ) ef26_main( ew ) ;
}

/* each frame: drawn as she is; a picture of her frames' unless her opponent is stopped; gone once
   her work is another fighter's */
static void ef26_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ef26_init,
		ef26_move,
		ef26_die,
		ef26_free
	} ;
	static void ( *frame_tbl[] )( PLAYER_WORK *ew ) = {
		ef26_frame_init,
		ef26_frame_move,
		ef26_die,
		ef26_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
		return ;
	}
	if( ew->type >= 43 ){
		ew->col.a = w->col.a ;
		ew->obj_flag = w->obj_flag ;
		ew->obj_flag |= OBJ_TRNSL ;
		ew->scale = w->scale ;
		if( em->sa_stop_flag == 0 ) frame_tbl[ew->routine_0]( ew ) ;
	}
	else {
		ew->col.a = w->col.a ;
		ew->obj_flag |= OBJ_TRNSL ;
		tbl[ew->routine_0]( ew ) ;
	}
}

/* kind 5 thrown off on its speeds while the game goes on, to its animation's end or her move's;
   kinds 3, 4 and 6 risen at her size to its animation's end; the rest, narrower and taller for
   their last frames, for rate_x frames; all gone off the screen or once her move is over */
static void ef26_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( ew->type == 5 ){
		if( Sys->move_stop ) return ;
		else if( !scr_in_x_ck( ew ) ){
			ew->routine_0 ++ ;
			return ;
		}
		if( w->routine_0 != 1 && w->routine_1 != 1 ){
			ew->routine_0 ++ ;
			ew->disp_flag = 0 ;
		}
		ef_char_move2( ew ) ;
		if( ew->cg_type ) pl_move( ew ) ;
		return ;
	}
	else if( !scr_in_x_ck( ew ) ) ew->routine_0 ++ ;
	else {
		switch( ew->type ){
		case 3 :
		case 6 :
			ew->xyz.y.w.h += ( int )( w->scale.y * 3.0f ) ;
			if( ( w->routine_0 != 1 && w->routine_1 != 1 ) || ew->cg_end_flag < 0 ){
				ew->routine_0 ++ ;
				ew->disp_flag = 0 ;
			}
			break ;
		case 4 :
			ew->xyz.y.w.h += ( int )( w->scale.y * 4.0f ) ;
			if( ( w->routine_0 != 1 && w->routine_1 != 1 ) || ew->cg_end_flag < 0 ){
				ew->routine_0 ++ ;
				ew->disp_flag = 0 ;
			}
			break ;
		default :
			ew->rate_x -- ;
			if( ew->rate_x < 18 ) ew->scale.x *= 0.8f ;
			if( ew->rate_x < 28 ) ew->scale.y *= 1.2f ;
			break ;
		}
		if( ( w->routine_0 != 1 && w->routine_1 != 1 ) || ew->rate_x == 0 ){
			ew->routine_0 ++ ;
			ew->disp_flag = 0 ;
		}
	}
	ef_char_move2( ew ) ;
}

/*==============================================================*/
/*			Her frames' picture type at her place				*/
/*==============================================================*/
static void ef26_frame_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	ew->xyz = w->xyz ;
	ew->prio = 3 ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, ew->type ) ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 32 ;
	ew->size_right = ew->size_left = 32 ;
}

/* on her while it is on the screen, her unk_114[2] is still its picture and her fight goes on */
static void ef26_frame_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	Uint8 *p = w->unk_114 ;

	ew->xyz = w->xyz ;
	if( !scr_in_x_ck( ew ) ) ew->routine_0 ++ ;
	else if( ew->type != p[2] || ( w->routine_0 != 1 && w->routine_1 != 1 ) ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			Kinds 1 to 8, placed from her opponent by her size	*/
/*==============================================================*/
static void ef26_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w ;
	PLAYER_WORK *em ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;
	Sint16 ofs = 0 ;
	int x ;

	w = ew->master_w ;
	em = w->em_w ;
	ew->routine_0 ++ ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 32 ;
	ew->size_right = ew->size_left = 32 ;
	ew->pl_adrs = w->pl_adrs ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	ew->xyz = w->xyz ;
	ew->col.a = 1.0f ;
	ew->obj_flag = w->obj_flag ;
	ew->obj_flag |= OBJ_TRNSL ;
	ew->scale = w->scale ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	switch( ew->type ){
	case 0 :
		ofs = 16 ;
		ef_char_set2( ew, tbl, w->atck_level + 40 ) ;
		ew->rate_x = 30 ;
		break ;
	case 1 :
		ofs = 16 ;
		ef_char_set2( ew, tbl, 32 ) ;
		ew->rate_x = 88 ;
		ew->scale.x *= 1.5f ;
		ew->scale.y *= 1.5f ;
		break ;
	case 2 :
		ofs = 16 ;
		if( w->atck_level == 1 ) ef_char_set2( ew, tbl, 32 ) ;
		else ef_char_set2( ew, tbl, 36 ) ;
		ew->rate_x = 98 ;
		ew->scale.x *= 1.5f ;
		ew->scale.y *= 1.5f ;
		break ;
	case 3 :
		ofs = 40 ;
		ew->xyz.y.w.h += ( int )( w->scale.y * 16.0f ) ;
		ef_char_set2( ew, tbl, 41 ) ;
		ew->rate_x = 30 ;
		break ;
	case 4 :
		ofs = -36 ;
		ew->xyz.y.w.h -= ( int )( w->scale.y * 16.0f ) ;
		ef_char_set2( ew, tbl, w->atck_level + 40 ) ;
		ew->rate_x = 30 ;
		break ;
	case 5 :
		x = -( w->scale.x * 58.0f ) ;
		ew->rate_x = 0x70000 ;
		ew->rate_gx = 0 ;
		ew->rate_y = 0x58000 ;
		ew->rate_gy = -0x4000 ;
		ew->prio = 2 ;
		ew->trnsl_dst = 5 ;
		if( w->rl_flag != 0 ){
			ew->rate_x = -ew->rate_x ;
			x = -x ;
		}
		ew->xyz.x.w.h += x ;
		ef_char_set2( ew, tbl, 54 ) ;
		return ;
	case 6 :
		ofs = -36 ;
		ew->xyz.y.w.h -= ( int )( w->scale.y * 16.0f ) ;
		ef_char_set2( ew, tbl, 41 ) ;
		ew->rate_x = 30 ;
		break ;
	case 7 :
		ofs = 16 ;
		ef_char_set2( ew, tbl, 32 ) ;
		ew->rate_x = 88 ;
		ew->scale.x *= 1.2f ;
		ew->scale.y *= 1.2f ;
		break ;
	case 8 :
		ofs = 16 ;
		if( w->atck_level == 1 ) ef_char_set2( ew, tbl, 32 ) ;
		else ef_char_set2( ew, tbl, 36 ) ;
		ew->rate_x = 98 ;
		ew->scale.x *= 1.2f ;
		ew->scale.y *= 1.2f ;
		break ;
	}
	if( !ew->rl_flag ) ew->xyz.x.w.h = em->xyz.x.w.h - ofs * w->scale.x ;
	else ew->xyz.x.w.h = em->xyz.x.w.h + ofs * w->scale.x ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void ef26_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ef26_free( ew ) ;
}

static void ef26_free( PLAYER_WORK *ew )
{
	work_free( ew ) ;
}
