/* Vega's effects: the loose part of his second win pose, and his mask and claw, drawn over him
   while he has them; a hit can knock either off, to fall, lie on the floor and be picked up. */
#include "player.h"
#include "pl08_def.h"

static void win_main( PLAYER_WORK *ew ) ;
static void win_init( PLAYER_WORK *ew ) ;
static void win_move( PLAYER_WORK *ew ) ;
static void shl08_die( PLAYER_WORK *ew ) ;
static void shl08_free( PLAYER_WORK *ew ) ;
static void win_char( PLAYER_WORK *ew ) ;
static PLAYER_WORK *mask_off_set( PLAYER_WORK *w ) ;
static void mask_main( PLAYER_WORK *ew ) ;
static void mask_init( PLAYER_WORK *ew ) ;
static void mask_move( PLAYER_WORK *ew ) ;
static void mask_char( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mask_hit( PLAYER_WORK *ew ) ;
static void mask_off_main( PLAYER_WORK *ew ) ;
static void mask_off_init( PLAYER_WORK *ew ) ;
static void mask_off_move( PLAYER_WORK *ew ) ;
static void mask_off_fall( PLAYER_WORK *ew ) ;
static void mask_off_lie( PLAYER_WORK *ew ) ;
static void mask_no_set( PLAYER_WORK *ew, Uint16 no ) ;
static PLAYER_WORK *claw_off_set( PLAYER_WORK *w ) ;
static void claw_main( PLAYER_WORK *ew ) ;
static void claw_init( PLAYER_WORK *ew ) ;
static void claw_move( PLAYER_WORK *ew ) ;
static void claw_char( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void claw_hit( PLAYER_WORK *ew ) ;
static void claw_off_main( PLAYER_WORK *ew ) ;
static void claw_off_init( PLAYER_WORK *ew ) ;
static void claw_off_move( PLAYER_WORK *ew ) ;
static void claw_off_fall( PLAYER_WORK *ew ) ;
static void claw_off_lie( PLAYER_WORK *ew ) ;
static void claw_no_set( PLAYER_WORK *ew, Uint16 no ) ;

/****************************************************************/
/*			His second win pose's part set up, its work			*/
/*			returned											*/
/****************************************************************/
PLAYER_WORK *shl08_win_ef_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = work_get( 0, 0, 0 ) ) ){
		ew->work_func = win_main ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->be_flag = 1 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each frame: drawn as he is, just behind him, and	*/
/*			its step run unless a super stops the screen		*/
/*==============================================================*/
static void win_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		win_init,
		win_move,
		shl08_die,
		shl08_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	int d ;

	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio - 1 ;
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	if( pl_sa_freeze_ck() == 0 ) tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first step: his data, picture, place, way and	*/
/*			colours taken										*/
/*==============================================================*/
static void win_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	int d ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	win_char( ew ) ;
	ew->xyz = w->xyz ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/*==============================================================*/
/*			Following him; gone once his work is another		*/
/*			fighter's											*/
/*==============================================================*/
static void win_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	int d ;

	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
		return ;
	}
	win_char( ew ) ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz = w->xyz ;
}

/*==============================================================*/
/*			The end, shared by all his effects					*/
/*==============================================================*/
static void shl08_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	shl08_free( ew ) ;
}
static void shl08_free( PLAYER_WORK *ew )
{
	work_free( ew ) ;
}

/*==============================================================*/
/*			The picture his frame names for the part			*/
/*==============================================================*/
static void win_char( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	int d ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	if( w->cg_adrs->head.b.cg_type ){
		ew->disp_flag = 1 ;
		if( ew->dir == w->cg_adrs->head.b.cg_type ){
			if( w->hit_stop2 == 0 ) ef_char_move2( ew ) ;
		}
		else {
			ew->dir = w->cg_adrs->head.b.cg_type ;
			ef_char_set2( ew, tbl, w->cg_adrs->head.b.cg_type ) ;
		}
	}
	else {
		ew->disp_flag = 0 ;
		ew->dir = 0 ;
	}
}

/****************************************************************/
/*			His mask set up, its work returned					*/
/****************************************************************/
PLAYER_WORK *shl08_mask_init( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = work_get( 0, 0, 0 ) ) ){
		ew->work_func = mask_main ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->be_flag = 1 ;
	}
	return ew ;
}

/*==============================================================*/
/*			The mask knocked off him, its work returned			*/
/*==============================================================*/
static PLAYER_WORK *mask_off_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = work_get( 0, 0, 0 ) ) ){
		ew->work_func = mask_off_main ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->be_flag = 1 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each frame: drawn as he is, turned as he is, just	*/
/*			behind him											*/
/*==============================================================*/
static void mask_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		mask_init,
		mask_move,
		shl08_die,
		shl08_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	int d ;

	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio - 1 ;
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->disp_ang = w->disp_ang ;
	tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first step: his data, place, way and colours	*/
/*			taken, and the hits it takes before it can fall		*/
/*==============================================================*/
static void mask_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	int d ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->xyz = w->xyz ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->timer0 = 180 ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
	ew->dir = 16 ;
	mask_move( ew ) ;
}

/*==============================================================*/
/*			On him while he has it: each hit he takes may knock	*/
/*			it off once it has taken enough						*/
/*==============================================================*/
static void mask_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	int d ;

	ew->disp_flag = 0 ;
	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
		return ;
	}
	if( PL08_LW( w )->mask_flag != 0 ){
		if( PL08_LW( w )->mask_hit_flag ){
			PL08_LW( w )->mask_hit_flag = 0 ;
			if( ew->dir == 0 ) mask_hit( ew ) ;
			else ew->dir -- ;
		}
		ew->disp_flag = w->disp_flag ;
		ew->col.r = w->col.r ;
		ew->col.g = w->col.g ;
		ew->col.b = w->col.b ;
	}
	mask_char( ew, w ) ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz = w->xyz ;
	ew->xyz.x.w.h += w->quake_x ;
}

/*==============================================================*/
/*			The mask's picture for his frame's picture			*/
/*==============================================================*/
static void mask_char( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	Sint32 *tbl ;
	Uint16 no ;
	Uint16 pic ;
	Sint32 *p ;

	tbl = ( Sint32 * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( tbl[4] + w->pl_adrs->char_adrs ) ;
	tbl = ( Sint32 * )( tbl[1] + w->pl_adrs->char_adrs ) ;
	no = w->cg_adrs->back_char << 8 ;
	no += w->cg_adrs->front_char ;
	p = ( Sint32 * )ew->pl_adrs->data_adrs ;
	p = ( Sint32 * )( p[8] + ew->pl_adrs->data_adrs ) ;
	p = ( Sint32 * )( p[1] + ew->pl_adrs->data_adrs ) ;
	pic = ( ( Sint16 * )p )[no * 2 + 1] ;
	ef_char_set2( ew, tbl, pic ) ;
}

/*==============================================================*/
/*			A hit on the mask: one time in four it is knocked	*/
/*			off													*/
/*==============================================================*/
static void mask_hit( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	int d ;

	if( ( random() & 3 ) == 0 ){
		ew->dir = 16 ;
		pl_sound_set( w, 2 ) ;
		mask_off_set( w ) ;
	}
}

/*==============================================================*/
/*			Each frame: drawn as he is, turned as he is, and	*/
/*			its step run unless a super stops the screen		*/
/*==============================================================*/
static void mask_off_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		mask_off_init,
		mask_off_move,
		shl08_die,
		shl08_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	int d ;

	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio - 1 ;
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	if( pl_sa_freeze_ck() == 0 ) tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first step: off his face and thrown up,			*/
/*			towards x 0											*/
/*==============================================================*/
static void mask_off_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	int d ;
	Float ofs ;

	ew->routine_0 ++ ;
	PL08_LW( w )->mask_flag = 0 ;
	ew->pl_adrs = w->pl_adrs ;
	mask_no_set( ew, 0 ) ;
	ew->xyz = w->xyz ;
	ofs = 10.0f ;
	if( ew->rl_flag ) ew->xyz.x.w.h += ( int )( ew->scale.x * ofs ) ;
	else ew->xyz.x.w.h -= ( int )( ew->scale.x * ofs ) ;
	ew->xyz.y.w.h += ( int )( ew->scale.y * 85.0f ) ;
	ew->rate_x = 0x10000 ;
	ew->rate_gx = 0 ;
	ew->rate_y = 0x40000 ;
	ew->rate_gy = -0x2000 ;
	if( w->xyz.x.w.h > 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->rate_gx = -ew->rate_gx ;
	}
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->timer0 = 180 ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
	mask_off_move( ew ) ;
}

/*==============================================================*/
/*			Its fall or its wait on the floor; shown as he is,	*/
/*			unless his elem_disp is 5								*/
/*==============================================================*/
static void mask_off_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		mask_off_fall,
		mask_off_lie
	} ;
	PLAYER_WORK *w = ew->master_w ;
	int d ;

	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
		return ;
	}
	tbl[ew->routine_1]( ew ) ;
	ew->disp_flag = w->disp_flag ;
	if( w->elem_disp == 5 ) ew->disp_flag = 0 ;
}

/*==============================================================*/
/*			Falling to the floor, where it lies					*/
/*==============================================================*/
static void mask_off_fall( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	int d ;

	pl_move( ew ) ;
	if( w->ground_y > ew->xyz.y.w.h ){
		ew->routine_1 ++ ;
		ew->xyz.y.w.h = w->ground_y ;
		ew->xyz.y.w.l = 0 ;
		mask_no_set( ew, 1 ) ;
	}
	ef_char_move2( ew ) ;
}

/*==============================================================*/
/*			On the floor until he stands over it, when he takes	*/
/*			it back												*/
/*==============================================================*/
static void mask_off_lie( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	int d ;

	if( w->stand_flag == 0 && w->jump_flag == 0 && w->routine_0 == 1 && w->routine_1 == 0 ){
		if( w->routine_2 == 0 || w->routine_2 == 2 ){
			d = w->xyz.x.w.h - ew->xyz.x.w.h < 0 ? ew->xyz.x.w.h - w->xyz.x.w.h : w->xyz.x.w.h - ew->xyz.x.w.h ;
			if( ( Sint16 )d + 24 < 48 ){
				ew->routine_0 ++ ;
				ew->routine_1 = 0 ;
				PL08_LW( w )->mask_flag = 1 ;
				pl_se_set( w, 55 ) ;
				shl08_die( ew ) ;
				return ;
			}
		}
	}
	ef_char_move2( ew ) ;
}

/*==============================================================*/
/*			The knocked off mask's picture no					*/
/*==============================================================*/
static void mask_no_set( PLAYER_WORK *ew, Uint16 no )
{
	PLAYER_WORK *w = ew->master_w ;
	int d ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, no ) ;
}

/****************************************************************/
/*			His claw set up, its work returned					*/
/****************************************************************/
PLAYER_WORK *shl08_ef_init( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = work_get( 0, 0, 0 ) ) ){
		ew->work_func = claw_main ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->be_flag = 1 ;
	}
	return ew ;
}

/*==============================================================*/
/*			The claw knocked off him, its work returned			*/
/*==============================================================*/
static PLAYER_WORK *claw_off_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = work_get( 0, 0, 0 ) ) ){
		ew->work_func = claw_off_main ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->be_flag = 1 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each frame: drawn as he is, turned as he is, behind	*/
/*			him and his mask									*/
/*==============================================================*/
static void claw_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		claw_init,
		claw_move,
		shl08_die,
		shl08_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	int d ;

	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio - 2 ;
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->disp_ang = w->disp_ang ;
	tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first step: his data, place, way and colours	*/
/*			taken, and the hits it takes before it can fall		*/
/*==============================================================*/
static void claw_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	int d ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->xyz = w->xyz ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->timer0 = 180 ;
	ew->disp_flag = 2 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
	ew->dir = 8 ;
	claw_move( ew ) ;
}

/*==============================================================*/
/*			On him while he has it: each hit he takes may knock	*/
/*			it off once it has taken enough						*/
/*==============================================================*/
static void claw_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	int d ;

	ew->disp_flag = 0 ;
	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
		return ;
	}
	if( PL08_LW( w )->claw_flag != 0 ){
		if( PL08_LW( w )->claw_hit_flag ){
			PL08_LW( w )->claw_hit_flag = 0 ;
			if( ew->dir == 0 ) claw_hit( ew ) ;
			else ew->dir -- ;
		}
		ew->disp_flag = w->disp_flag ;
		ew->col.r = w->col.r ;
		ew->col.g = w->col.g ;
		ew->col.b = w->col.b ;
	}
	claw_char( ew, w ) ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz.x.w.h = w->xyz.x.w.h + w->quake_x ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
}

/*==============================================================*/
/*			The claw's picture for his frame's picture			*/
/*==============================================================*/
static void claw_char( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	Sint32 *tbl ;
	Uint16 no ;
	Uint16 pic ;
	Sint32 *p ;

	tbl = ( Sint32 * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( tbl[4] + w->pl_adrs->char_adrs ) ;
	tbl = ( Sint32 * )( tbl[0] + w->pl_adrs->char_adrs ) ;
	no = w->cg_adrs->back_char << 8 ;
	no += w->cg_adrs->front_char ;
	p = ( Sint32 * )ew->pl_adrs->data_adrs ;
	p = ( Sint32 * )( p[8] + w->pl_adrs->data_adrs ) ;
	p = ( Sint32 * )( p[1] + ew->pl_adrs->data_adrs ) ;
	pic = ( ( Sint16 * )p )[no * 2] ;
	ef_char_set2( ew, tbl, pic ) ;
}

/*==============================================================*/
/*			A hit on the claw: one time in four it is knocked	*/
/*			off, and his boxes are the clawless ones			*/
/*==============================================================*/
static void claw_hit( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	int d ;
	Sint32 *box ;

	if( ( random() & 3 ) == 0 ){
		ew->dir = 8 ;
		pl_sound_set( w, 2 ) ;
		pl_sound_set( w, 45 ) ;
		w->blade_flag = 0 ;
		claw_off_set( w ) ;
		box = ( Sint32 * )w->pl_adrs->data_adrs ;
		box = ( Sint32 * )( box[8] + w->pl_adrs->data_adrs ) ;
		box = ( Sint32 * )( box[0] + w->pl_adrs->data_adrs ) ;
		w->body_box_tbl0 = ( void * )( box[0] + w->pl_adrs->data_adrs ) ;
		w->body_box_tbl1 = ( void * )( box[1] + w->pl_adrs->data_adrs ) ;
		w->body_box_tbl2 = ( void * )( box[2] + w->pl_adrs->data_adrs ) ;
		w->push_box_tbl = ( void * )( box[3] + w->pl_adrs->data_adrs ) ;
		w->hit_data_tbl = ( void * )( box[4] + w->pl_adrs->data_adrs ) ;
	}
}

/*==============================================================*/
/*			Each frame: drawn as he is, turned as he is, and	*/
/*			its step run unless a super stops the screen		*/
/*==============================================================*/
static void claw_off_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		claw_off_init,
		claw_off_move,
		shl08_die,
		shl08_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	int d ;

	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio - 2 ;
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	if( pl_sa_freeze_ck() == 0 ) tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first step: off his hand and thrown up,			*/
/*			towards x 0											*/
/*==============================================================*/
static void claw_off_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	int d ;
	Float ofs ;

	ew->routine_0 ++ ;
	PL08_LW( w )->claw_flag = 0 ;
	w->blade_flag = 0 ;
	ew->pl_adrs = w->pl_adrs ;
	claw_no_set( ew, 2 ) ;
	ew->xyz = w->xyz ;
	ofs = 10.0f ;
	if( ew->rl_flag ) ew->xyz.x.w.h += ( int )( ew->scale.x * ofs ) ;
	else ew->xyz.x.w.h -= ( int )( ew->scale.x * ofs ) ;
	ew->xyz.y.w.h += ( int )( ew->scale.y * 85.0f ) ;
	ew->rate_x = 0x10000 ;
	ew->rate_gx = 0 ;
	ew->rate_y = 0x40000 ;
	ew->rate_gy = -0x2000 ;
	if( w->xyz.x.w.h > 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->rate_gx = -ew->rate_gx ;
	}
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->timer0 = 180 ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
	claw_off_move( ew ) ;
}

/*==============================================================*/
/*			Its fall or its wait on the floor; shown as he is,	*/
/*			unless his elem_disp is 5								*/
/*==============================================================*/
static void claw_off_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		claw_off_fall,
		claw_off_lie
	} ;
	PLAYER_WORK *w = ew->master_w ;
	int d ;

	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
		return ;
	}
	tbl[ew->routine_1]( ew ) ;
	ew->disp_flag = w->disp_flag ;
	if( w->elem_disp == 5 ) ew->disp_flag = 0 ;
}

/*==============================================================*/
/*			Falling to the floor, where it lies					*/
/*==============================================================*/
static void claw_off_fall( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	int d ;

	pl_move( ew ) ;
	if( w->ground_y > ew->xyz.y.w.h ){
		ew->routine_1 ++ ;
		ew->xyz.y.w.h = w->ground_y ;
		ew->xyz.y.w.l = 0 ;
		claw_no_set( ew, 3 ) ;
	}
	ef_char_move2( ew ) ;
}

/*==============================================================*/
/*			On the floor until he stands over it, when he takes	*/
/*			it back with his own boxes							*/
/*==============================================================*/
static void claw_off_lie( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	Sint32 *box ;
	int d ;

	if( w->stand_flag == 0 && w->jump_flag == 0 && w->routine_0 == 1 && w->routine_1 == 0 ){
		if( w->routine_2 == 0 || w->routine_2 == 2 ){
			d = w->xyz.x.w.h - ew->xyz.x.w.h < 0 ? ew->xyz.x.w.h - w->xyz.x.w.h : w->xyz.x.w.h - ew->xyz.x.w.h ;
			if( ( Sint16 )d + 24 < 48 ){
				ew->routine_0 ++ ;
				ew->routine_1 = 0 ;
				PL08_LW( w )->claw_flag = 1 ;
				w->blade_flag = 1 ;
				pl_sound_set( w, 15 ) ;
				pl_sound_set( w, 45 ) ;
				shl08_die( ew ) ;
				box = ( Sint32 * )w->pl_adrs->data_adrs ;
				box = ( Sint32 * )( box[2] + w->pl_adrs->data_adrs ) ;
				w->body_box_tbl0 = ( void * )( box[0] + w->pl_adrs->data_adrs ) ;
				w->body_box_tbl1 = ( void * )( box[1] + w->pl_adrs->data_adrs ) ;
				w->body_box_tbl2 = ( void * )( box[2] + w->pl_adrs->data_adrs ) ;
				w->push_box_tbl = ( void * )( box[3] + w->pl_adrs->data_adrs ) ;
				w->hit_data_tbl = ( void * )( box[4] + w->pl_adrs->data_adrs ) ;
				return ;
			}
		}
	}
	ef_char_move2( ew ) ;
}

/*==============================================================*/
/*			The knocked off claw's picture no					*/
/*==============================================================*/
static void claw_no_set( PLAYER_WORK *ew, Uint16 no )
{
	PLAYER_WORK *w = ew->master_w ;
	int d ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, no ) ;
}
