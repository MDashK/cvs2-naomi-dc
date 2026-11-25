/* God Rugal's effects: works drawn from his pictures, each kind by its own steps (0 to 6), and one
   at the screen's middle above his floor (7). */
#include "player.h"

static void shl46_set( PLAYER_WORK *w, Uint8 type ) ;
static void shl46_set2( PLAYER_WORK *w, Uint8 type ) ;
static void shl46_07_main( PLAYER_WORK *ew ) ;
static void shl46_07_init( PLAYER_WORK *ew ) ;
static void shl46_07_move( PLAYER_WORK *ew ) ;
static void shl46_main( PLAYER_WORK *ew ) ;
static void shl46_00_main( PLAYER_WORK *ew ) ;
static void shl46_01_main( PLAYER_WORK *ew ) ;
static void shl46_02_main( PLAYER_WORK *ew ) ;
static void shl46_03_main( PLAYER_WORK *ew ) ;
static void shl46_04_main( PLAYER_WORK *ew ) ;
static void shl46_05_main( PLAYER_WORK *ew ) ;
static void shl46_06_main( PLAYER_WORK *ew ) ;
static void shl46_00_init( PLAYER_WORK *ew ) ;
static void shl46_00_move( PLAYER_WORK *ew ) ;
static void shl46_00_move0( PLAYER_WORK *ew ) ;
static void shl46_00_move1( PLAYER_WORK *ew ) ;
static void shl46_01_init( PLAYER_WORK *ew ) ;
static void shl46_01_move( PLAYER_WORK *ew ) ;
static void shl46_01_move0( PLAYER_WORK *ew ) ;
static void shl46_01_move1( PLAYER_WORK *ew ) ;
static void shl46_02_init( PLAYER_WORK *ew ) ;
static void shl46_02_move( PLAYER_WORK *ew ) ;
static void shl46_02_move0( PLAYER_WORK *ew ) ;
static void shl46_02_move1( PLAYER_WORK *ew ) ;
static void shl46_02_move2( PLAYER_WORK *ew ) ;
static void shl46_03_init( PLAYER_WORK *ew ) ;
static void shl46_03_move( PLAYER_WORK *ew ) ;
static void shl46_03_move0( PLAYER_WORK *ew ) ;
static void shl46_03_move1( PLAYER_WORK *ew ) ;
static void shl46_03_move2( PLAYER_WORK *ew ) ;
static void shl46_04_init( PLAYER_WORK *ew ) ;
static void shl46_04_move( PLAYER_WORK *ew ) ;
static void shl46_04_move0( PLAYER_WORK *ew ) ;
static void shl46_05_init( PLAYER_WORK *ew ) ;
static void shl46_05_move( PLAYER_WORK *ew ) ;
static void shl46_05_move0( PLAYER_WORK *ew ) ;
static void shl46_06_init( PLAYER_WORK *ew ) ;
static void shl46_06_move( PLAYER_WORK *ew ) ;
static void shl46_06_move0( PLAYER_WORK *ew ) ;
static void shl46_die( PLAYER_WORK *ew ) ;
static void shl46_free( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his, of kind no						*/
/****************************************************************/
void shl46_ef_set( PLAYER_WORK *w, Uint8 no )
{
	switch( no ){
	case 0 :
		shl46_set2( w, 0 ) ;
		break ;
	case 1 :
		shl46_set( w, 1 ) ;
		break ;
	case 2 :
		shl46_set( w, 2 ) ;
		break ;
	case 3 :
		shl46_set( w, 3 ) ;
		break ;
	case 4 :
		shl46_set( w, 4 ) ;
		break ;
	case 5 :
		shl46_set( w, 5 ) ;
		break ;
	case 6 :
		shl46_set( w, 6 ) ;
		break ;
	}
}

/* a work of kind type, run once at once */
static void shl46_set( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = work_get( 0, 0, 0 ) ) ){
		ew->work_func = shl46_main ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->type = type ;
		ew->be_flag = 1 ;
		ew->spr_x1_flag = 0 ;
		ew->prio = 2 ;
	}
	shl46_main( ew ) ;
}

/* kind 7's work, in list 2 */
static void shl46_set2( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = work_get( 0, 2, 0 ) ) ){
		ew->work_func = shl46_07_main ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->type = type ;
		ew->be_flag = 1 ;
	}
}

/*==============================================================*/
/*			Kind 7: picture 0 at the screen's middle, 81 above	*/
/*			his floor, in his colours, one below him in the		*/
/*			draw order											*/
/*==============================================================*/
static void shl46_07_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl46_07_init,
		shl46_07_move,
		shl46_die,
		shl46_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
		return ;
	}
	ew->prio = 7 ;
	ew->sub_prio = w->sub_prio - 1 ;
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->xyz.x.w.h = scr_work.center_x.w.h ;
	ew->xyz.y.w.h = scr_work.quake_y / 2 + w->ground_y + 81 ;
	tbl[ew->routine_0]( ew ) ;
}

static void shl46_07_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->rl_flag = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, 0 ) ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->disp_flag = 1 ;
	ew->timer0 = 10 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
}

/* 10 frames, then till Sys->finish_timer is 0 */
static void shl46_07_move( PLAYER_WORK *ew )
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
/*			Kinds 0 to 6: gone with his work, at his size and	*/
/*			see-through as he is (the test for kinds 5 and 6	*/
/*			always passes); their steps wait while the			*/
/*			opponent's sa_stop_flag is set						*/
/*==============================================================*/
static void shl46_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl46_00_main,
		shl46_01_main,
		shl46_02_main,
		shl46_03_main,
		shl46_04_main,
		shl46_05_main,
		shl46_06_main
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
		return ;
	}
	ew->obj_flag = w->obj_flag ;
	ew->scale = w->scale ;
	if( ew->type != 5 || ew->type != 6 ){
		ew->obj_flag |= OBJ_TRNSL ;
		ew->col.a = w->col.a ;
	}
	if( em->sa_stop_flag == 0 ) tbl[ew->type]( ew ) ;
}

static void shl46_00_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl46_00_init,
		shl46_00_move,
		shl46_die,
		shl46_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void shl46_01_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl46_01_init,
		shl46_01_move,
		shl46_die,
		shl46_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void shl46_02_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl46_02_init,
		shl46_02_move,
		shl46_die,
		shl46_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void shl46_03_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl46_03_init,
		shl46_03_move,
		shl46_die,
		shl46_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void shl46_04_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl46_04_init,
		shl46_04_move,
		shl46_die,
		shl46_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void shl46_05_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl46_05_init,
		shl46_05_move,
		shl46_die,
		shl46_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void shl46_06_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl46_06_init,
		shl46_06_move,
		shl46_die,
		shl46_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			Kind 0: picture 11, 96 to his side and facing him,	*/
/*			till he leaves his move's first part or it is below	*/
/*			his floor or its animation ends, then till it		*/
/*			leaves the screen									*/
/*==============================================================*/
static void shl46_00_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	ew->xyz = w->xyz ;
	if( w->rl_flag == 0 ) ew->xyz.x.w.h -= ( Sint16 )( w->scale.x * 96.0f ) ;
	else ew->xyz.x.w.h += ( Sint16 )( w->scale.x * 96.0f ) ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->rl_flag = ( ew->rl_flag + 1 ) & 1 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, 11 ) ;
	ew->prio = 7 ;
	ew->rate_x = 134 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 32 ;
	ew->size_right = ew->size_left = 32 ;
}

/* its steps, but not while Sys->move_stop is set */
static void shl46_00_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl46_00_move0,
		shl46_00_move1
	} ;

	if( !Sys->move_stop ) tbl[ew->routine_1]( ew ) ;
}

static void shl46_00_move0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( scr_in_x_ck( ew ) == 0 ) ew->routine_1 ++ ;
	else {
		if( ( w->routine_0 != 1 && w->routine_1 != 1 ) || ew->xyz.y.w.h < w->ground_y ) ew->routine_1 ++ ;
		if( ew->cg_end_flag < 0 ) ew->routine_1 ++ ;
	}
	ef_char_move2( ew ) ;
}

static void shl46_00_move1( PLAYER_WORK *ew )
{
	if( scr_in_x_ck( ew ) == 0 ) ew->routine_0 ++ ;
}

/*==============================================================*/
/*			Kind 1: picture 12, 32 to his side and facing him,	*/
/*			for 30 frames or till it leaves the screen			*/
/*==============================================================*/
static void shl46_01_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	ew->xyz = w->xyz ;
	if( w->rl_flag == 0 ) ew->xyz.x.w.h -= ( Sint16 )( w->scale.x * 32.0f ) ;
	else ew->xyz.x.w.h += ( Sint16 )( w->scale.x * 32.0f ) ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->rl_flag = ( ew->rl_flag + 1 ) & 1 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, 12 ) ;
	ew->prio = 5 ;
	ew->rate_x = 30 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 32 ;
	ew->size_right = ew->size_left = 32 ;
}

static void shl46_01_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl46_01_move0,
		shl46_01_move1
	} ;

	if( !Sys->move_stop ) tbl[ew->routine_1]( ew ) ;
}

static void shl46_01_move0( PLAYER_WORK *ew )
{
	if( scr_in_x_ck( ew ) == 0 ) ew->routine_0 ++ ;
	else {
		ew->rate_x -- ;
		if( ew->rate_x == 0 ) ew->routine_0 ++ ;
	}
	ef_char_move2( ew ) ;
}

static void shl46_01_move1( PLAYER_WORK *ew )
{
	if( scr_in_x_ck( ew ) == 0 ) ew->routine_0 ++ ;
}

/*==============================================================*/
/*			Kind 2: picture 13 or 17 at random, 32 ahead of		*/
/*			him; picture 14 once 176 frames are up while he is	*/
/*			in his move's first part, then 15, sliding on till	*/
/*			it leaves the screen								*/
/*==============================================================*/
static void shl46_02_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	ew->xyz = w->xyz ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	if( random() & 1 ) ef_char_set2( ew, tbl, 13 ) ;
	else ef_char_set2( ew, tbl, 17 ) ;
	ew->rate_x = 70 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 32 ;
	ew->size_right = ew->size_left = 32 ;
	ew->xyz = w->xyz ;
	if( ew->rl_flag ) ew->xyz.x.w.h -= ( Sint16 )( w->scale.x * 32.0f ) ;
	else ew->xyz.x.w.h += ( Sint16 )( w->scale.x * 32.0f ) ;
	ew->timer0 = 176 ;
	ew->prio = 3 ;
}

static void shl46_02_move( register PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl46_02_move0,
		shl46_02_move1,
		shl46_02_move2
	} ;

	if( !Sys->move_stop ) tbl[ew->routine_1]( ew ) ;
}

static void shl46_02_move0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	if( w->routine_0 != 1 && w->routine_1 != 1 ) ew->routine_1 ++ ;
	else {
		ew->timer0 -- ;
		if( ew->timer0 == 0 ){
			ew->routine_1 ++ ;
			hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
			tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
			ef_char_set2( ew, tbl, 14 ) ;
		}
	}
	ef_char_move2( ew ) ;
}

static void shl46_02_move1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	if( ew->cg_end_flag < 0 ){
		ew->routine_1 ++ ;
		hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
		tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
		ef_char_set2( ew, tbl, 15 ) ;
	}
	ef_char_move2( ew ) ;
}

static void shl46_02_move2( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( scr_in_x_ck( ew ) == 0 ) ew->routine_0 ++ ;
	else {
		if( ew->rl_flag ) ew->xyz.x.w.h -= ( Sint16 )( w->scale.x * 3.0f ) ;
		else ew->xyz.x.w.h += ( Sint16 )( w->scale.x * 3.0f ) ;
		ef_char_move2( ew ) ;
	}
}

/*==============================================================*/
/*			Kind 3: as kind 2 from picture 47, then 16 and 15,	*/
/*			with his sound 39 at its frames' mark				*/
/*==============================================================*/
static void shl46_03_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	ew->xyz = w->xyz ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, 47 ) ;
	ew->rate_x = 70 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 32 ;
	ew->size_right = ew->size_left = 32 ;
	ew->xyz = w->xyz ;
	if( ew->rl_flag ) ew->xyz.x.w.h -= ( Sint16 )( w->scale.x * 32.0f ) ;
	else ew->xyz.x.w.h += ( Sint16 )( w->scale.x * 32.0f ) ;
	ew->timer0 = 176 ;
	ew->prio = 3 ;
}

static void shl46_03_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl46_03_move0,
		shl46_03_move1,
		shl46_03_move2
	} ;

	if( !Sys->move_stop ) tbl[ew->routine_1]( ew ) ;
}

static void shl46_03_move0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	if( w->routine_0 != 1 && w->routine_1 != 1 ) ew->routine_1 ++ ;
	else {
		ew->timer0 -- ;
		if( ew->timer0 == 0 ){
			ew->routine_1 ++ ;
			hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
			tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
			ef_char_set2( ew, tbl, 16 ) ;
		}
	}
	ef_char_move2( ew ) ;
	if( ew->cg_type == 2 ){
		ew->cg_type = 0 ;
		pl_sound_set( w, 39 ) ;
	}
}

static void shl46_03_move1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	if( ew->cg_end_flag < 0 ){
		ew->routine_1 ++ ;
		hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
		tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
		ef_char_set2( ew, tbl, 15 ) ;
	}
	ef_char_move2( ew ) ;
	if( ew->cg_type == 2 ){
		ew->cg_type = 0 ;
		pl_sound_set( w, 39 ) ;
	}
}

static void shl46_03_move2( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( scr_in_x_ck( ew ) == 0 ) ew->routine_0 ++ ;
	else {
		if( ew->rl_flag ) ew->xyz.x.w.h -= ( Sint16 )( w->scale.x * 3.0f ) ;
		else ew->xyz.x.w.h += ( Sint16 )( w->scale.x * 3.0f ) ;
		ef_char_move2( ew ) ;
	}
}

/*==============================================================*/
/*			Kind 4: picture 44 at his place, till he leaves his	*/
/*			move's first part or his cg_prm is 1				*/
/*==============================================================*/
static void shl46_04_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	ew->xyz = w->xyz ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, 44 ) ;
	ew->prio = 7 ;
	ew->rate_x = 134 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 32 ;
	ew->size_right = ew->size_left = 32 ;
}

static void shl46_04_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl46_04_move0
	} ;

	tbl[ew->routine_1]( ew ) ;
}

static void shl46_04_move0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->xyz = w->xyz ;
	if( scr_in_x_ck( ew ) == 0 || ( w->routine_0 != 1 && w->routine_1 != 1 ) || w->cg_prm == 1 ) ew->routine_0 ++ ;
	ef_char_move2( ew ) ;
}

/*==============================================================*/
/*			Kind 5: picture 45 at his place, see-through, till	*/
/*			he leaves his move's first part or its animation	*/
/*			ends; less solid at its frames' mark 1 and left		*/
/*			behind at mark 2									*/
/*==============================================================*/
static void shl46_05_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	ew->xyz = w->xyz ;
	ew->col.a = 0.75f ;
	ew->obj_flag |= OBJ_TRNSL ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, 45 ) ;
	ew->prio = 6 ;
	ew->rate_x = 134 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 32 ;
	ew->size_right = ew->size_left = 32 ;
}

static void shl46_05_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl46_05_move0
	} ;

	tbl[ew->routine_1]( ew ) ;
}

static void shl46_05_move0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( scr_in_x_ck( ew ) == 0 || ( w->routine_0 != 1 && w->routine_1 != 1 ) || ew->cg_end_flag < 0 ) ew->routine_0 ++ ;
	ef_char_move2( ew ) ;
	ew->col.a = ew->cg_type == 1 ? 0.5f : 0.75f ;
	if( ew->cg_type != 2 ) ew->xyz = w->xyz ;
}

/*==============================================================*/
/*			Kind 6: picture 46 at his place, half see-through,	*/
/*			till he leaves his move's first part or its			*/
/*			animation ends										*/
/*==============================================================*/
static void shl46_06_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	ew->xyz = w->xyz ;
	ew->col.a = 0.5f ;
	ew->obj_flag |= OBJ_TRNSL ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, 46 ) ;
	ew->prio = 7 ;
	ew->rate_x = 134 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 32 ;
	ew->size_right = ew->size_left = 32 ;
}

static void shl46_06_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl46_06_move0
	} ;

	tbl[ew->routine_1]( ew ) ;
}

static void shl46_06_move0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->xyz = w->xyz ;
	if( scr_in_x_ck( ew ) == 0 || ( w->routine_0 != 1 && w->routine_1 != 1 ) || ew->cg_end_flag < 0 ) ew->routine_0 ++ ;
	ef_char_move2( ew ) ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void shl46_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
}

static void shl46_free( PLAYER_WORK *ew )
{
	work_free( ew ) ;
}
