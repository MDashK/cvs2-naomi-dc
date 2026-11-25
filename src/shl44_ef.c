/* Yun's effects: works drawn from his pictures at his size and colour, each kind by its own steps,
   among them one falling to his floor, one sliding off along it, and pictures at marks his frames
   and his shot's frames name. */
#include "player.h"

static void shl44_main( PLAYER_WORK *ew ) ;
static void shl44_00_main( PLAYER_WORK *ew ) ;
static void shl44_00_init( PLAYER_WORK *ew ) ;
static void shl44_00_move( PLAYER_WORK *ew ) ;
static void shl44_01_main( PLAYER_WORK *ew ) ;
static void shl44_01_init( PLAYER_WORK *ew ) ;
static void shl44_01_move( PLAYER_WORK *ew ) ;
static void shl44_02_main( PLAYER_WORK *ew ) ;
static void shl44_02_init( PLAYER_WORK *ew ) ;
static void shl44_02_move( PLAYER_WORK *ew ) ;
static void shl44_03_main( PLAYER_WORK *ew ) ;
static void shl44_03_init( PLAYER_WORK *ew ) ;
static void shl44_03_move( PLAYER_WORK *ew ) ;
static void shl44_04_main( PLAYER_WORK *ew ) ;
static void shl44_04_init( PLAYER_WORK *ew ) ;
static void shl44_04_move( PLAYER_WORK *ew ) ;
static void shl44_05_main( PLAYER_WORK *ew ) ;
static void shl44_05_init( PLAYER_WORK *ew ) ;
static void shl44_05_move( PLAYER_WORK *ew ) ;
static void shl44_die( PLAYER_WORK *ew ) ;
static void shl44_free( PLAYER_WORK *ew ) ;
static void shl44_char_set( PLAYER_WORK *ew, int no ) ;

/****************************************************************/
/*			An effect of his, of kind type, piece no			*/
/****************************************************************/
void shl44_ef_set( PLAYER_WORK *w, Sint8 type, Sint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = work_get( 0, 0, 0 ) ) ){
		ew->be_flag = 1 ;
		ew->work_func = shl44_main ;
		ew->type = type ;
		ew->sub_type = no ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->col_no = w->col_no ;
		ew->col_flag = 1 ;
		ew->prio = w->prio ;
		ew->sub_prio = w->sub_prio - 1 ;
		ew->xyz = w->xyz ;
	}
}

/* gone with his work; its steps wait while the opponent's sa_stop_flag is set */
static void shl44_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl44_00_main,
		shl44_01_main,
		shl44_02_main,
		shl44_03_main,
		shl44_04_main,
		shl44_05_main
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ) work_free( ew ) ;
	else if( em->sa_stop_flag == 0 ) tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			Kind 0: picture 5 at his place, with his voice 4 at	*/
/*			its frame's mark									*/
/*==============================================================*/
static void shl44_00_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl44_00_init,
		shl44_00_move,
		shl44_die,
		shl44_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void shl44_00_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	ew->disp_flag = 1 ;
	ew->dir = 0 ;
	ew->pl_adrs = w->pl_adrs ;
	shl44_char_set( ew, 5 ) ;
	ew->obj_flag = w->obj_flag ;
	ew->scale = w->scale ;
	ew->col = w->col ;
	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio + 1 ;
	ew->col_no = w->col_no ;
	ew->col_flag = 1 ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz = w->xyz ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
}

static void shl44_00_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( ew->cg_end_flag < 0 ) ew->routine_0 ++ ;
	else {
		ef_char_move2( ew ) ;
		if( ew->cg_type == 1 ){
			ew->cg_type = 0 ;
			pl_voice_set( w, 4 ) ;
		}
	}
}

/*==============================================================*/
/*			Kind 1: picture 6 high beside him, falling to his	*/
/*			floor, then picture 7								*/
/*==============================================================*/
static void shl44_01_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl44_01_init,
		shl44_01_move,
		shl44_die,
		shl44_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void shl44_01_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	ew->disp_flag = 1 ;
	ew->dir = 0 ;
	ew->pl_adrs = w->pl_adrs ;
	shl44_char_set( ew, 6 ) ;
	ew->obj_flag = w->obj_flag ;
	ew->scale = w->scale ;
	ew->col = w->col ;
	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio + 1 ;
	ew->col_no = w->col_no ;
	ew->col_flag = 1 ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz = w->xyz ;
	if( w->rl_flag == 0 ){
		ew->xyz.x.w.h += ( Sint16 )( w->scale.x * 104.0f ) ;
		ew->rate_x = -0x40000 ;
	}
	else {
		ew->xyz.x.w.h -= ( Sint16 )( w->scale.x * 104.0f ) ;
		ew->rate_x = 0x40000 ;
	}
	ew->xyz.y.w.h += ( Sint16 )( w->scale.y + 208.0f ) ;
	ew->rate_gx = 0 ;
	ew->rate_y = -0x80000 ;
	ew->rate_gy = 0 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
}

static void shl44_01_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( ew->routine_1 == 0 ){
		ew->xyz.x.l += ew->rate_x ;
		ew->xyz.y.l += ew->rate_y ;
		if( w->ground_y > ew->xyz.y.w.h ){
			ew->routine_1 ++ ;
			ew->xyz.y.w.h = w->ground_y ;
			ew->xyz.y.w.l = 0 ;
			shl44_char_set( ew, 7 ) ;
		}
		else ef_char_move2( ew ) ;
	}
	else ef_char_move2( ew ) ;
}

/*==============================================================*/
/*			Kind 2: picture 0 at his place, unseen till his		*/
/*			att_hit_ok is set, or gone once his cg_prm is not	*/
/*			17													*/
/*==============================================================*/
static void shl44_02_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl44_02_init,
		shl44_02_move,
		shl44_die,
		shl44_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void shl44_02_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	ew->disp_flag = 0 ;
	ew->dir = 0 ;
	ew->pl_adrs = w->pl_adrs ;
	shl44_char_set( ew, 0 ) ;
	ew->obj_flag = w->obj_flag ;
	ew->scale = w->scale ;
	ew->col = w->col ;
	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio + 1 ;
	ew->col_no = w->col_no ;
	ew->col_flag = 1 ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz = w->xyz ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

static void shl44_02_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( !ew->routine_3 ){
		if( w->att_hit_ok ){
			ew->routine_3 ++ ;
			ew->disp_flag = 1 ;
		}
		else if( w->cg_prm != 17 ){
			ew->routine_0 ++ ;
			ew->disp_flag = 0 ;
		}
	}
	else {
		ef_char_move2( ew ) ;
		if( ew->cg_end_flag < 0 ){
			ew->routine_0 ++ ;
			ew->disp_flag = 0 ;
		}
	}
}

/*==============================================================*/
/*			Kind 3: picture 4 beside him, at his speeds, till	*/
/*			it lands, then sliding on till it leaves the screen	*/
/*==============================================================*/
static void shl44_03_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl44_03_init,
		shl44_03_move,
		shl44_die,
		shl44_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void shl44_03_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	ew->disp_flag = 1 ;
	ew->dir = 0 ;
	ew->pl_adrs = w->pl_adrs ;
	shl44_char_set( ew, 4 ) ;
	ew->obj_flag = w->obj_flag ;
	ew->scale = w->scale ;
	ew->col = w->col ;
	ew->prio = w->prio ;
	ew->sub_prio = -1 ;
	ew->col_no = w->col_no ;
	ew->col_flag = 1 ;
	ew->rl_flag = w->rl_flag ;
	ew->rate_x = w->rate_x ;
	ew->rate_gx = w->rate_gx ;
	ew->rate_y = w->rate_y ;
	ew->rate_gy = w->rate_gy ;
	ew->xyz = w->xyz ;
	ew->xyz.x.w.h += ew->rl_flag == 0 ? -40 : 40 ;
	ew->xyz.y.w.h -= 39 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
}

static void shl44_03_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( ew->routine_1 == 0 ){
		pl_move( ew ) ;
		if( ew->xyz.y.w.h <= w->ground_y ){
			ew->xyz.y.w.h = w->ground_y ;
			ew->xyz.y.w.l = 0 ;
			ew->routine_1 ++ ;
			ew->cg_ctr = 1 ;
		}
	}
	else {
		ew->xyz.x.l += ew->rate_x ;
		if( scr_in_x_ck( ew ) == 0 ){
			ew->routine_0 ++ ;
			ew->routine_1 = 0 ;
		}
	}
	ef_char_move2( ew ) ;
}

/*==============================================================*/
/*			Kind 4: at the mark his frame's own_prm names, its	*/
/*			picture, till its animation ends; again at the next	*/
/*==============================================================*/
static void shl44_04_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl44_04_init,
		shl44_04_move,
		shl44_die,
		shl44_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void shl44_04_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	ew->disp_flag = 0 ;
	ew->pl_adrs = w->pl_adrs ;
	shl44_char_set( ew, 8 ) ;
	ew->obj_flag = w->obj_flag ;
	ew->scale = w->scale ;
	ew->col = w->col ;
	ew->prio = w->prio ;
	ew->sub_prio = 1 ;
	ew->col_no = w->col_no ;
	ew->col_flag = 1 ;
	ew->rl_flag = w->rl_flag ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

static void shl44_04_move( PLAYER_WORK *ew )
{
	static Sint16 pos_tbl[18][2] = {
		{ 0, 0 }, { -48, 0 }, { -76, 0 }, { -64, -2 }, { -42, -1 }, { -16, 0 }, { -64, 0 }, { -48, -3 }, { -44, -2 },
		{ -58, -2 }, { -36, -1 }, { -32, -1 }, { -68, -3 }, { -64, -2 }, { -86, -1 }, { -50, -1 }, { -24, -1 }, { -36, -1 },
	} ;
	static Uint8 char_tbl[18] = { 8, 8, 8, 9, 9, 9, 9, 10, 8, 8, 8, 8, 10, 9, 9, 8, 8, 8 } ;
	PLAYER_WORK *w = ew->master_w ;
	Sint8 no ;

	if( !ew->routine_1 ){
		if( w->damage_flag ) ew->routine_1 = 0 ;
		else if( ( no = w->cg_adrs->own_prm ) ){
			ew->routine_1 ++ ;
			ew->disp_flag = 1 ;
			ew->xyz = w->xyz ;
			ew->rl_flag = w->rl_flag ;
			if( ew->rl_flag == 0 ) ew->xyz.x.w.h += pos_tbl[no][0] ;
			else ew->xyz.x.w.h -= pos_tbl[no][0] ;
			ew->xyz.y.w.h += pos_tbl[no][1] ;
			shl44_char_set( ew, char_tbl[no] ) ;
		}
	}
	else {
		ef_char_move2( ew ) ;
		if( ew->cg_end_flag < 0 ){
			ew->routine_1 = 0 ;
			ew->disp_flag = 0 ;
		}
	}
}

/*==============================================================*/
/*			Kind 5: picture 8 at the mark his shot's frame's	*/
/*			unk_0c names, again at the next; gone with it		*/
/*==============================================================*/
static void shl44_05_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl44_05_init,
		shl44_05_move,
		shl44_die,
		shl44_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void shl44_05_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	ew->disp_flag = 0 ;
	ew->pl_adrs = w->pl_adrs ;
	shl44_char_set( ew, 8 ) ;
	ew->obj_flag = w->obj_flag ;
	ew->scale = w->scale ;
	ew->col = w->col ;
	ew->prio = w->prio ;
	ew->sub_prio = 1 ;
	ew->col_no = w->col_no ;
	ew->col_flag = 1 ;
	ew->rl_flag = w->rl_flag ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

static void shl44_05_move( PLAYER_WORK *ew )
{
	static Sint16 pos_tbl[6][2] = { { 0, 0 }, { -44, -2 }, { -54, -1 }, { -36, -1 }, { -32, 1 }, { -43, -3 } } ;
	PLAYER_WORK *sw = ew->master_w->shot_w ;
	Sint8 no ;

	if( !ew->routine_1 ){
		if( sw->routine_0 >= 2 ){
			ew->routine_0 ++ ;
			ew->disp_flag = 0 ;
			return ;
		}
		if( ( no = sw->cg_adrs->own_prm ) ){
			ew->routine_1 ++ ;
			ew->disp_flag = 1 ;
			ew->xyz = sw->xyz ;
			ew->rl_flag = sw->rl_flag ;
			if( ew->rl_flag ) ew->xyz.x.w.h += pos_tbl[no][0] ;
			else ew->xyz.x.w.h -= pos_tbl[no][0] ;
			ew->xyz.y.w.h += pos_tbl[no][1] ;
			shl44_char_set( ew, 8 ) ;
		}
	}
	else {
		ef_char_move2( ew ) ;
		if( ew->cg_end_flag < 0 ){
			ew->routine_1 = 0 ;
			ew->disp_flag = 0 ;
		}
	}
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void shl44_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	shl44_free( ew ) ;
}

static void shl44_free( PLAYER_WORK *ew )
{
	work_free( ew ) ;
}

/* his picture no */
static void shl44_char_set( PLAYER_WORK *ew, int no )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, no ) ;
}
