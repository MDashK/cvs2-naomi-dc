/* Rock's effects: works drawn from his pictures at his size and colour, each kind by its own steps,
   among them his shadows in the Hard Edge, the Shine Knuckle's, and one thrown at the opponent from
   behind his head in a win pose; and one at his shot's place. */
#include "player.h"
#include "pl29_def.h"

static void pls29_move( PLAYER_WORK *ew ) ;
static void type00_move( PLAYER_WORK *ew ) ;
static void type00_int( PLAYER_WORK *ew ) ;
static void type00_mov( PLAYER_WORK *ew ) ;
static void type01_move( PLAYER_WORK *ew ) ;
static void type01_int( PLAYER_WORK *ew ) ;
static void shl41_01_move( PLAYER_WORK *ew ) ;
static void ty01_m00( PLAYER_WORK *ew ) ;
static void ty01_m01( PLAYER_WORK *ew ) ;
static void ty01_m02( PLAYER_WORK *ew ) ;
static void type02_move( PLAYER_WORK *ew ) ;
static void type02_int( PLAYER_WORK *ew ) ;
static void type02_target_set( PLAYER_WORK *ew, PLAYER_WORK *em, int no ) ;
static void type02_mov( PLAYER_WORK *ew ) ;
static void ty02_m00( PLAYER_WORK *ew ) ;
static void ty02_m01( PLAYER_WORK *ew ) ;
static void ty02_m02( PLAYER_WORK *ew ) ;
static void type03_move( PLAYER_WORK *ew ) ;
static void shl41_03_init( PLAYER_WORK *ew ) ;
static void shl41_03_move( PLAYER_WORK *ew ) ;
static void type03_die( PLAYER_WORK *ew ) ;
static void type03_pos_set( PLAYER_WORK *ew ) ;
static void type04_move( PLAYER_WORK *ew ) ;
static void type04_int( PLAYER_WORK *ew ) ;
static void type04_mov( PLAYER_WORK *ew ) ;
static void type05_move( PLAYER_WORK *ew ) ;
static void type05_int( PLAYER_WORK *ew ) ;
static void type05_mov( PLAYER_WORK *ew ) ;
static void type06_move( PLAYER_WORK *ew ) ;
static void type06_int( PLAYER_WORK *ew ) ;
static void type06_mov( PLAYER_WORK *ew ) ;
static void type07_move( PLAYER_WORK *ew ) ;
static void type07_int( PLAYER_WORK *ew ) ;
static void type07_mov( PLAYER_WORK *ew ) ;
static void type08_move( PLAYER_WORK *ew ) ;
static void type08_int( PLAYER_WORK *ew ) ;
static void type08_mov( PLAYER_WORK *ew ) ;
static void type09_move( PLAYER_WORK *ew ) ;
static void type0a_move( PLAYER_WORK *ew ) ;
static void type0a_int( PLAYER_WORK *ew ) ;
static void type0a_mov( PLAYER_WORK *ew ) ;
static void pls29_die( PLAYER_WORK *ew ) ;
static void pls29_ers( PLAYER_WORK *ew ) ;
static void shl41_char_set( PLAYER_WORK *ew, int no ) ;

/* kind 2's mark on each character, ahead of its place and up, by its pl_type: on the screen, then
   off it (and for characters 23 and 42) */
static Sint8 shl41_pos_tbl[96][2] = {
	{ 42, 4 }, { 42, 4 }, { 42, 0 }, { 52, 0 }, { 74, 4 }, { 50, 0 }, { 55, 5 }, { 64, 4 },
	{ 54, 0 }, { 48, 4 }, { 56, 0 }, { 44, 4 }, { 36, 0 }, { 44, 4 }, { 36, 0 }, { 42, 4 },
	{ 59, 0 }, { 42, 2 }, { 42, 3 }, { 50, 1 }, { 39, 0 }, { 49, 2 }, { 48, 0 }, { -21, 0 },
	{ 68, 2 }, { 58, 0 }, { 49, 2 }, { 49, 2 }, { 28, 0 }, { 50, 0 }, { 38, 0 }, { 42, 2 },
	{ 48, 3 }, { 36, 1 }, { 42, 0 }, { 53, 0 }, { 48, 0 }, { 48, 0 }, { 40, 0 }, { 63, 4 },
	{ 42, 0 }, { 46, 0 }, { -22, 0 }, { 41, 2 }, { 34, 0 }, { 44, 4 }, { 55, 1 }, { 37, 0 },
	{ 16, 6 }, { 16, 6 }, { 7, 3 }, { 18, 2 }, { 31, 21 }, { 10, 3 }, { 16, 17 }, { 21, 15 },
	{ 30, 3 }, { 26, 5 }, { 3, 9 }, { 20, 0 }, { 7, 0 }, { 13, 9 }, { 13, 0 }, { 16, 7 },
	{ 32, 0 }, { 12, 0 }, { 12, 1 }, { 14, 2 }, { 16, 2 }, { 6, 3 }, { 7, 2 }, { 8, 17 },
	{ 18, 21 }, { 18, 0 }, { 18, 4 }, { 12, 4 }, { 0, 0 }, { 17, 1 }, { 8, 0 }, { 12, 0 },
	{ 18, 6 }, { 0, 7 }, { 5, 2 }, { 25, 1 }, { 12, 0 }, { 12, 3 }, { 8, 0 }, { 25, 25 },
	{ 17, 4 }, { 30, 3 }, { 0, 0 }, { 17, 8 }, { 12, 0 }, { 13, 9 }, { 18, 0 }, { 6, 0 },
} ;

/* kind 6's sizes, by its no */
static Float shl41_scale_tbl[8] = { 1.0f, 0.8f, 0.6f, 0.8f, 0.6f, 0.4f, 1.0f, 1.0f } ;

/****************************************************************/
/*			An effect of his, of kind type, piece no			*/
/****************************************************************/
void pls29_set( PLAYER_WORK *w, Uint8 type, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 0, 0 ) ) ){
		ew->be_flag = 1 ;
		ew->work_func = pls29_move ;
		ew->type = type ;
		ew->sub_type = no ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->col_flag = 1 ;
		ew->col_no = w->col_no ;
		ew->prio = 2 ;
		ew->sub_prio = w->sub_prio - 1 ;
	}
}

/* kind 7, at his shot sw's place */
void ef_delshl29_set( PLAYER_WORK *sw )
{
	PLAYER_WORK *ew ;
	PLAYER_WORK *w = sw->master_w ;

	if( ( ew = Pull_work( 0, 0, 0 ) ) ){
		ew->be_flag = 1 ;
		ew->work_func = pls29_move ;
		ew->type = 7 ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->xyz = sw->xyz ;
		ew->rl_flag = sw->rl_flag ;
		ew->prio = 2 ;
		ew->sub_prio = w->sub_prio - 1 ;
	}
}

/* gone with his work; its steps wait while the opponent's sa_stop_flag is set */
static void pls29_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type00_move,
		type01_move,
		type02_move,
		type03_move,
		type04_move,
		type05_move,
		type06_move,
		type07_move,
		type08_move,
		type09_move,
		type0a_move
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	if( em->sa_stop_flag == 0 ) tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			Kind 0: picture 3 or 6 following him through his	*/
/*			move 7, till its animation ends						*/
/*==============================================================*/
static void type00_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type00_int,
		type00_mov,
		pls29_die,
		pls29_ers
	} ;
	PLAYER_WORK *w = ew->master_w ;

	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->prio = 2 ;
	ew->sub_prio = w->sub_prio - 1 ;
	tbl[ew->routine_0]( ew ) ;
}

static void type00_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_0 ++ ;
	ew->disp_flag = 1 ;
	ew->dir = 0 ;
	ew->pl_adrs = w->pl_adrs ;
	shl41_char_set( ew, !ew->sub_type ? 6 : 3 ) ;
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz = w->xyz ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

static void type00_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( w->routine_0 != 1 || w->routine_1 || w->routine_2 != 7 ){
		ew->routine_0 ++ ;
		return ;
	}
	ew->xyz = w->xyz ;
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			Kind 1: the Shine Knuckle's, by its piece no: grown	*/
/*			to his size over 4 frames while he holds it back,	*/
/*			then its next pictures once he lets it go			*/
/*==============================================================*/
static void type01_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type01_int,
		shl41_01_move,
		pls29_die,
		pls29_ers
	} ;
	PLAYER_WORK *w = ew->master_w ;

	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	if( ew->sub_type < 3 ){
		ew->prio = 2 ;
		ew->sub_prio = w->sub_prio - 1 ;
	}
	else {
		ew->prio = 5 ;
		ew->sub_prio = w->sub_prio + 1 ;
	}
	tbl[ew->routine_0]( ew ) ;
}

static void type01_int( PLAYER_WORK *ew )
{
	static Uint8 char_tbl[] = { 16, 25, 27, 29, 31 } ;
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_0 ++ ;
	ew->disp_flag = 1 ;
	ew->dir = 0 ;
	ew->pl_adrs = w->pl_adrs ;
	shl41_char_set( ew, char_tbl[ew->sub_type] ) ;
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz = w->xyz ;
	ew->timer0 = 0 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	shl41_01_move( ew ) ;
}

/* gone once he is out of the move, or in its part 8 before its blow; held while he stops */
static void shl41_01_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ty01_m00,
		ty01_m01,
		ty01_m02
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->damage_flag || w->routine_0 != 1 || w->routine_1 || w->routine_2 == 7
	 || ( w->routine_2 == 8 && ( w->pl_sp_kind != 6 || w->routine_3 <= 1 ) ) ){
		ew->routine_0 ++ ;
		return ;
	}
	if( w->hit_stop2 == 0 ) tbl[ew->routine_1]( ew ) ;
}

static void ty01_m00( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL29_LOCAL *lw = PL29_LW( w ) ;

	ew->xyz = w->xyz ;
	if( ew->timer0 < 4 ){
		ew->timer0 ++ ;
		ew->scale.x = w->scale.x / 4.0f * ew->timer0 ;
		ew->scale.y = w->scale.y / 4.0f * ew->timer0 ;
	}
	else ew->scale = w->scale ;
	if( lw->knuckle_end_flag == 1 ){
		ew->routine_1 ++ ;
		ty01_m01( ew ) ;
	}
	else ef_char_move( ew ) ;
}

static void ty01_m01( PLAYER_WORK *ew )
{
	static Uint8 char_tbl[] = { 24, 26, 28, 30, 32 } ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 8 && w->pl_sp_kind == 6 ) ew->xyz = w->xyz ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_1 ++ ;
		ew->timer0 = 0 ;
		shl41_char_set( ew, char_tbl[ew->sub_type] ) ;
	}
	else ef_char_move( ew ) ;
}

static void ty01_m02( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 8 && w->pl_sp_kind == 6 ) ew->xyz = w->xyz ;
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ) Push_work( ew ) ;
}

/*==============================================================*/
/*			Kind 2: picture 20 thrown from behind his head at	*/
/*			the opponent's mark, then picture 21 where it lands	*/
/*==============================================================*/
static void type02_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type02_int,
		type02_mov,
		pls29_die,
		pls29_ers
	} ;
	PLAYER_WORK *w = ew->master_w ;

	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->prio = w->prio ;
	ew->sub_prio = 1 ;
	tbl[ew->routine_0]( ew ) ;
}

/* its mark, timer0 and timer1, on the opponent; its own place 44 behind his and 92 up; and its
   speeds to reach the mark in 64 frames, falling */
static void type02_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	ew->routine_0 ++ ;
	ew->disp_flag = 1 ;
	ew->dir = 0 ;
	ew->pl_adrs = w->pl_adrs ;
	shl41_char_set( ew, 20 ) ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	type02_target_set( ew, em, 0 ) ;
	ew->xyz.x.w.h = ew->timer0 ;
	ew->xyz.x.w.l = 0 ;
	ew->xyz.y.w.h = ew->timer1 ;
	ew->xyz.y.w.l = 0 ;
	if( screen_lr_ck( ew ) == 0 ) type02_target_set( ew, em, 48 ) ;
	if( w->rl_flag == 0 ) ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( w->scale.x * 44.0f ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( w->scale.x * 44.0f ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( w->scale.y * 92.0f ) ;
	if( ( w->rl_flag == 0 && ew->timer0 >= ew->xyz.x.w.h ) || ( w->rl_flag != 0 && ew->timer0 <= ew->xyz.x.w.h ) ){
		if( em->pl_type == PL_YAMAZAKI || em->pl_type == PL_HIBIKI ) type02_target_set( ew, em, 48 ) ;
		else type02_target_set( ew, em, 0 ) ;
	}
	ew->rate_y = 0x49000 ;
	ew->rate_gy = -0x3000 ;
	ew->rate_x = ew->timer0 << 16 ;
	ew->rate_x = ( ew->rate_x - ew->xyz.x.l ) >> 6 ;
	ew->rate_gx = 0 ;
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
	type02_mov( ew ) ;
}

/* the mark on em from row no of the table */
static void type02_target_set( PLAYER_WORK *ew, PLAYER_WORK *em, int no )
{
	int x, y ;

	x = shl41_pos_tbl[em->pl_type + no][0] * em->scale.x ;
	if( em->rl_flag ) x = -x ;
	ew->timer0 = em->xyz.x.w.h + x ;
	y = shl41_pos_tbl[em->pl_type + no][1] * em->scale.y ;
	ew->timer1 = em->xyz.y.w.h + y ;
}

static void type02_mov( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ty02_m00,
		ty02_m01,
		ty02_m02
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/* flying till it is down to its mark, or to his feet */
static void ty02_m00( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ef_char_move( ew ) ;
	ew->xyz.x.l += ew->rate_x ;
	ew->xyz.y.l += ew->rate_y ;
	ew->rate_x += ew->rate_gx ;
	ew->rate_y += ew->rate_gy ;
	if( ew->xyz.y.w.h < ew->timer1 ){
		ew->routine_1 ++ ;
		ew->xyz.y.w.h = ew->timer1 ;
		ew->xyz.y.w.l = 0 ;
		shl41_char_set( ew, 21 ) ;
	}
	else if( ew->xyz.y.w.h < w->xyz.y.w.h ){
		ew->routine_1 ++ ;
		ew->xyz.y.l = w->xyz.y.l ;
		shl41_char_set( ew, 21 ) ;
	}
}

/* his pose told it is done as its animation ends */
static void ty02_m01( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL29_LOCAL *lw = PL29_LW( w ) ;

	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_1 ++ ;
		ew->timer0 = 180 ;
		lw->win_ef_end_flag = 1 ;
	}
}

/* left lying till his pose ends */
static void ty02_m02( PLAYER_WORK *ew )
{
	if( -- ew->timer0 == 0 ) ;
}

/*==============================================================*/
/*			Kind 3: picture 2 or 23 at a mark on him while his	*/
/*			frame's voice stays, then faded out over 8 frames	*/
/*==============================================================*/
static void type03_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl41_03_init,
		shl41_03_move,
		type03_die,
		pls29_ers
	} ;
	PLAYER_WORK *w = ew->master_w ;

	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->prio = w->prio ;
	ew->sub_prio = -1 ;
	tbl[ew->routine_0]( ew ) ;
}

static void shl41_03_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_0 ++ ;
	ew->disp_flag = 1 ;
	ew->pl_adrs = w->pl_adrs ;
	shl41_char_set( ew, ew->sub_type == 3 ? 2 : 23 ) ;
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	type03_pos_set( ew ) ;
	ew->dir = w->cg_adrs->own_prm ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	shl41_03_move( ew ) ;
}

static void shl41_03_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( w->damage_flag ){
		Push_work( ew ) ;
		return ;
	}
	type03_pos_set( ew ) ;
	ef_char_move( ew ) ;
	if( w->cg_adrs->own_prm != ew->dir ){
		ew->routine_0 ++ ;
		ew->timer1 = ew->timer0 = 8 ;
		type03_die( ew ) ;
	}
}

static void type03_die( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( w->damage_flag ) Push_work( ew ) ;
	else {
		type03_pos_set( ew ) ;
		if( -- ew->timer0 <= 0 ) Push_work( ew ) ;
		else {
			ef_char_move( ew ) ;
			ew->obj_flag |= OBJ_TRNSL ;
			ew->col.a = ew->timer0 * ( 1.0f / ew->timer1 ) ;
		}
	}
}

/* at his place, moved to its piece's mark at its size */
static void type03_pos_set( PLAYER_WORK *ew )
{
	static Sint8 pos_tbl[4][2] = { { -30, 74 }, { 36, 62 }, { 8, 70 }, { -23, 69 } } ;
	int x, y ;

	ew->xyz = ew->master_w->xyz ;
	x = pos_tbl[ew->sub_type][0] * ew->scale.x ;
	if( ew->rl_flag ) x = -x ;
	ew->xyz.x.w.h += x ;
	y = pos_tbl[ew->sub_type][1] * ew->scale.y ;
	ew->xyz.y.w.h += y ;
}

/*==============================================================*/
/*			Kind 4: picture 9, 32 behind him, while he is in	*/
/*			his move 7											*/
/*==============================================================*/
static void type04_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type04_int,
		type04_mov,
		pls29_die,
		pls29_ers
	} ;
	PLAYER_WORK *w = ew->master_w ;

	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->prio = 2 ;
	ew->sub_prio = w->sub_prio - 1 ;
	tbl[ew->routine_0]( ew ) ;
}

static void type04_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_0 ++ ;
	ew->disp_flag = 1 ;
	ew->dir = 0 ;
	ew->pl_adrs = w->pl_adrs ;
	shl41_char_set( ew, 9 ) ;
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz = w->xyz ;
	if( ew->rl_flag == 0 ) ew->xyz.x.w.h -= 32 ;
	else ew->xyz.x.w.h += 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

static void type04_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 || w->routine_0 != 1 || w->routine_1 || w->routine_2 != 7 ) Push_work( ew ) ;
}

/*==============================================================*/
/*			Kind 5: picture 10 at his place, his way (0) or		*/
/*			turned (1), while he is in his move 7				*/
/*==============================================================*/
static void type05_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type05_int,
		type05_mov,
		pls29_die,
		pls29_ers
	} ;
	PLAYER_WORK *w = ew->master_w ;

	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->prio = w->prio ;
	ew->sub_prio = -1 ;
	tbl[ew->routine_0]( ew ) ;
}

static void type05_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_0 ++ ;
	ew->disp_flag = 1 ;
	ew->dir = 0 ;
	ew->pl_adrs = w->pl_adrs ;
	shl41_char_set( ew, 10 ) ;
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->xyz = w->xyz ;
	if( ew->sub_type == 0 ){
		ew->xyz.x.w.h += w->rl_flag == 0 ? -16 : 16 ;
		ew->rl_flag = w->rl_flag ;
	}
	else {
		ew->xyz.x.w.h += w->rl_flag == 0 ? -32 : 32 ;
		ew->rl_flag = w->rl_flag ^ 1 ;
	}
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

static void type05_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 || w->routine_0 != 1 || w->routine_1 || w->routine_2 != 7 ) Push_work( ew ) ;
}

/*==============================================================*/
/*			Kind 6: the Hard Edge's shadows, picture 11 by its	*/
/*			no at a place and size of their own					*/
/*==============================================================*/
static void type06_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type06_int,
		type06_mov,
		pls29_die,
		pls29_ers
	} ;
	PLAYER_WORK *w = ew->master_w ;

	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->prio = w->prio ;
	ew->sub_prio = -1 ;
	tbl[ew->routine_0]( ew ) ;
}

/* 0 to 2 his way, the rest turned */
static void type06_int( PLAYER_WORK *ew )
{
	static Sint8 pos_tbl[] = { 48, 48, 48, -48, -64, -72 } ;
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_0 ++ ;
	ew->disp_flag = 1 ;
	ew->dir = 0 ;
	ew->pl_adrs = w->pl_adrs ;
	shl41_char_set( ew, 11 ) ;
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	if( ew->sub_type < 3 ) ew->rl_flag = w->rl_flag ;
	else ew->rl_flag = w->rl_flag ^ 1 ;
	ew->xyz = w->xyz ;
	if( w->rl_flag == 0 ) ew->xyz.x.w.h += ( Sint16 )( pos_tbl[ew->sub_type] * w->scale.x ) ;
	else ew->xyz.x.w.h -= ( Sint16 )( pos_tbl[ew->sub_type] * w->scale.x ) ;
	if( ew->sub_type & 7 ){
		ew->scale.x = w->scale.x * shl41_scale_tbl[ew->sub_type] ;
		ew->scale.y = w->scale.y * shl41_scale_tbl[ew->sub_type] ;
	}
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

static void type06_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ef_char_move( ew ) ;
	if( ew->sub_type & 7 ){
		ew->scale.x = w->scale.x * shl41_scale_tbl[ew->sub_type] ;
		ew->scale.y = w->scale.y * shl41_scale_tbl[ew->sub_type] ;
	}
	if( ew->cg_end_flag < 0 ) Push_work( ew ) ;
}

/*==============================================================*/
/*			Kind 7: picture 33 at his shot's place, twice his	*/
/*			size, till its animation ends						*/
/*==============================================================*/
static void type07_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type07_int,
		type07_mov,
		pls29_die,
		pls29_ers
	} ;
	PLAYER_WORK *w = ew->master_w ;

	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->prio = 2 ;
	ew->sub_prio = w->sub_prio - 1 ;
	tbl[ew->routine_0]( ew ) ;
}

static void type07_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_0 ++ ;
	ew->disp_flag = 1 ;
	ew->dir = 0 ;
	ew->pl_adrs = w->pl_adrs ;
	shl41_char_set( ew, 33 ) ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->scale.x = w->scale.x * 2.0f ;
	ew->scale.y = w->scale.y * 2.0f ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

static void type07_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ef_char_move( ew ) ;
	ew->scale.x = w->scale.x * 2.0f ;
	ew->scale.y = w->scale.y * 2.0f ;
	if( ew->cg_end_flag < 0 ) Push_work( ew ) ;
}

/*==============================================================*/
/*			Kind 8: picture 13 where it was set, while he is in	*/
/*			his move 7											*/
/*==============================================================*/
static void type08_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type08_int,
		type08_mov,
		pls29_die,
		pls29_ers
	} ;
	PLAYER_WORK *w = ew->master_w ;

	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio - 1 ;
	tbl[ew->routine_0]( ew ) ;
}

static void type08_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_0 ++ ;
	ew->disp_flag = 1 ;
	ew->dir = 0 ;
	ew->pl_adrs = w->pl_adrs ;
	ew->xyz = w->xyz ;
	ew->rl_flag = w->rl_flag ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	shl41_char_set( ew, 13 ) ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

static void type08_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 || w->routine_0 != 1 || w->routine_1 || w->routine_2 != 7 ) Push_work( ew ) ;
}

/*==============================================================*/
/*			Kind 9: unseen, for 90 frames of the Deadly Rave's	*/
/*			end; Sys's finish_timer at least 0 as it goes			*/
/*==============================================================*/
static void type09_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( w->hit_stop2 ) return ;
	if( ew->routine_0 == 0 ){
		ew->routine_0 ++ ;
		ew->timer0 = 90 ;
	}
	ew->disp_flag = 0 ;
	if( w->routine_0 != 1 || w->routine_1 || w->routine_2 != 8 || w->pl_sp_kind != 9 || w->cg_type == 2
	 || w->damage_flag || -- ew->timer0 <= 0 ){
		if( Sys->finish_timer <= -1 ) Sys->finish_timer = 0 ;
		Push_work( ew ) ;
	}
}

/*==============================================================*/
/*			Kind 10: picture 18 following him through his move	*/
/*			8, held while he stops at a hit unless it is piece	*/
/*			2													*/
/*==============================================================*/
static void type0a_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type0a_int,
		type0a_mov,
		pls29_die,
		pls29_ers
	} ;
	PLAYER_WORK *w = ew->master_w ;

	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio - 1 ;
	tbl[ew->routine_0]( ew ) ;
}

static void type0a_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_0 ++ ;
	ew->disp_flag = 1 ;
	ew->dir = 0 ;
	ew->pl_adrs = w->pl_adrs ;
	ew->xyz = w->xyz ;
	ew->rl_flag = w->rl_flag ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	shl41_char_set( ew, 18 ) ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

static void type0a_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( ew->cg_end_flag < 0 || w->damage_flag || w->routine_0 != 1 || w->routine_1 || w->routine_2 != 8 ){
		Push_work( ew ) ;
		return ;
	}
	ew->xyz = w->xyz ;
	if( w->hit_stop2 == 0 && ( ew->sub_type == 2 || w->hit_stop == 0 ) ) ef_char_move( ew ) ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void pls29_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ew->disp_flag = 0 ;
}

static void pls29_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/* his picture no */
static void shl41_char_set( PLAYER_WORK *ew, int no )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, no ) ;
}
