/* Joe's effects: works drawn from his pictures at his size and colour, each kind by its own steps:
   those on one of his tornados, at its place till it ends (0 to 2, 5 and 6), one thrown off from
   him (3), one by him in his moves 7 and 8 (4), and his level 3 super combo's (ef2). */
#include "player.h"

static void shl34_main( PLAYER_WORK *ew ) ;
static void shl34_00_main( PLAYER_WORK *ew ) ;
static void shl34_00_init( PLAYER_WORK *ew ) ;
static void shl34_00_move( PLAYER_WORK *ew ) ;
static void shl34_01_main( PLAYER_WORK *ew ) ;
static void shl34_01_init( PLAYER_WORK *ew ) ;
static void shl34_01_move( PLAYER_WORK *ew ) ;
static void shl34_01_fade( PLAYER_WORK *ew ) ;
static void shl34_02_main( PLAYER_WORK *ew ) ;
static void shl34_02_init( PLAYER_WORK *ew ) ;
static void shl34_02_move( PLAYER_WORK *ew ) ;
static void shl34_03_main( PLAYER_WORK *ew ) ;
static void shl34_03_init( PLAYER_WORK *ew ) ;
static void shl34_03_move( PLAYER_WORK *ew ) ;
static void shl34_04_main( PLAYER_WORK *ew ) ;
static void shl34_04_init( PLAYER_WORK *ew ) ;
static void shl34_04_move( PLAYER_WORK *ew ) ;
static void shl34_05_main( PLAYER_WORK *ew ) ;
static void shl34_05_init( PLAYER_WORK *ew ) ;
static void shl34_05_move( PLAYER_WORK *ew ) ;
static void shl34_05_fade( PLAYER_WORK *ew ) ;
static void shl34_fade( PLAYER_WORK *ew ) ;
static void shl34_free( PLAYER_WORK *ew ) ;
static void shl34_ef2_main( PLAYER_WORK *ew ) ;
static void shl34_ef2_init( PLAYER_WORK *ew ) ;
static void shl34_ef2_move( PLAYER_WORK *ew ) ;
static void shl34_work_set( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void shl34_char_set( PLAYER_WORK *ew, int no ) ;

/****************************************************************/
/*			An effect of his, of kind type						*/
/****************************************************************/
PLAYER_WORK *shl34_ef_set( PLAYER_WORK *w, Uint8 type, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = work_get( 0, 0, 0 ) ) ){
		ew->be_flag = 1 ;
		ew->work_func = shl34_main ;
		ew->type = type ;
		ew->sub_type = no ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->prio = w->prio ;
		ew->sub_prio = w->sub_prio - 1 ;
	}
	return ew ;
}

/* one on his shot sw, which it follows (unk_14) */
PLAYER_WORK *shl34_shot_ef_set( PLAYER_WORK *sw, Uint8 type )
{
	PLAYER_WORK *ew ;
	PLAYER_WORK *w ;

	if( ( ew = work_get( 0, 0, 0 ) ) ){
		ew->be_flag = 1 ;
		ew->work_func = shl34_main ;
		ew->type = type ;
		w = sw->master_w ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->ef_w = sw ;
		ew->prio = w->prio ;
		ew->sub_prio = w->sub_prio - 1 ;
	}
	return ew ;
}

/* his level 3 super combo's, number no */
PLAYER_WORK *shl34_ef2_set( PLAYER_WORK *w, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = work_get( 0, 0, 0 ) ) ){
		ew->be_flag = 1 ;
		ew->work_func = shl34_ef2_main ;
		ew->type = no ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->prio = w->prio ;
		ew->sub_prio = w->sub_prio - 1 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each kind's steps, still while a super combo stops	*/
/*			the screen											*/
/*==============================================================*/
static void shl34_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl34_00_main,
		shl34_01_main,
		shl34_02_main,
		shl34_03_main,
		shl34_04_main,
		shl34_05_main,
		shl34_05_main
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
	}
	else {
		if( pl_sa_freeze_ck() == 0 ) tbl[ew->type]( ew ) ;
	}
}

/*==============================================================*/
/*			Kind 0: picture 6 on the shot, behind him			*/
/*==============================================================*/
static void shl34_00_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl34_00_init,
		shl34_00_move,
		shl34_fade,
		shl34_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->prio = 2 ;
	ew->sub_prio = -1 ;
	tbl[ew->routine_0]( ew ) ;
}

static void shl34_00_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *sw = ew->ef_w ;

	ew->routine_0 ++ ;
	shl34_work_set( ew, w ) ;
	shl34_char_set( ew, 6 ) ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz = sw->xyz ;
	ew->timer1 = ew->timer0 = 10 ;
}

/* at the shot's place till it ends */
static void shl34_00_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *sw = ew->ef_w ;

	ew->xyz = sw->xyz ;
	ef_char_move2( ew ) ;
	if( sw->routine_0 >= 2 ) ew->routine_0 ++ ;
}

/*==============================================================*/
/*			Kind 1: picture 7 on the shot, drawn as it is		*/
/*==============================================================*/
static void shl34_01_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl34_01_init,
		shl34_01_move,
		shl34_01_fade,
		shl34_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *sw = ew->ef_w ;

	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->prio = sw->prio ;
	ew->sub_prio = sw->sub_prio ;
	tbl[ew->routine_0]( ew ) ;
}

static void shl34_01_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *sw = ew->ef_w ;

	ew->routine_0 ++ ;
	shl34_work_set( ew, w ) ;
	shl34_char_set( ew, 7 ) ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz = sw->xyz ;
	ew->timer0 = 60 ;
	ew->timer1 = -1 ;
	shl34_01_move( ew ) ;
}

/* at the shot's place, while it is not stopped by a hit, till it ends: then 20 frames at most
   unless its att_hit_ok is 1 */
static void shl34_01_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *sw = ew->ef_w ;

	ew->xyz = sw->xyz ;
	if( sw->hit_stop2 == 0 ){
		ef_char_move2( ew ) ;
		if( ew->timer0 > 0 ) ew->timer0 -- ;
		if( sw->routine_0 >= 2 ){
			if( sw->att_hit_ok != 1 && ew->timer0 > 20 ) ew->timer0 = 20 ;
			ew->routine_0 ++ ;
		}
	}
}

/* its frames left, then faded out over 16 */
static void shl34_01_fade( PLAYER_WORK *ew )
{
	if( ew->timer1 == -1 ){
		if( -- ew->timer0 <= 0 ){
			ew->timer0 = 16 ;
			ew->timer1 = 16 ;
		}
		else ef_char_move2( ew ) ;
	}
	else if( -- ew->timer0 <= 0 ) work_free( ew ) ;
	else {
		ef_char_move2( ew ) ;
		ew->obj_flag |= OBJ_TRNSL ;
		ew->col.a = ( Float )ew->timer0 * ( 1.0f / ( Float )ew->timer1 ) ;
	}
}

/*==============================================================*/
/*			Kind 2: picture 8 on the shot, 8 before it			*/
/*==============================================================*/
static void shl34_02_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl34_02_init,
		shl34_02_move,
		shl34_fade,
		shl34_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->prio = 2 ;
	ew->sub_prio = -1 ;
	tbl[ew->routine_0]( ew ) ;
}

static void shl34_02_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *sw = ew->ef_w ;

	ew->routine_0 ++ ;
	shl34_work_set( ew, w ) ;
	shl34_char_set( ew, 8 ) ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz = sw->xyz ;
	if( ew->rl_flag == 0 ) ew->xyz.x.w.h += ( Sint16 )( ew->scale.x * 8.0f ) ;
	else ew->xyz.x.w.h -= ( Sint16 )( ew->scale.x * 8.0f ) ;
	ew->timer1 = ew->timer0 = 10 ;
	shl34_02_move( ew ) ;
}

static void shl34_02_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *sw = ew->ef_w ;

	ew->xyz = sw->xyz ;
	if( ew->rl_flag == 0 ) ew->xyz.x.w.h += ( Sint16 )( ew->scale.x * 8.0f ) ;
	else ew->xyz.x.w.h -= ( Sint16 )( ew->scale.x * 8.0f ) ;
	ef_char_move2( ew ) ;
	if( sw->routine_0 >= 2 ) ew->routine_0 ++ ;
}

/*==============================================================*/
/*			Kind 3: thrown off from him, picture 6 or 8 by its	*/
/*			number's bit 0, for 16 or 28 frames by bit 7		*/
/*==============================================================*/
static void shl34_03_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl34_03_init,
		shl34_03_move,
		shl34_fade,
		shl34_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->prio = 2 ;
	ew->sub_prio = -1 ;
	tbl[ew->routine_0]( ew ) ;
}

static void shl34_03_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	int x ;

	ew->routine_0 ++ ;
	shl34_work_set( ew, w ) ;
	shl34_char_set( ew, ( ew->sub_type & 1 ) == 0 ? 6 : 8 ) ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz = w->xyz ;
	if( ( ew->sub_type & 1 ) == 0 ) x = w->scale.x * 64.0f ;
	else x = ew->scale.x * 56.0f ;
	if( ew->rl_flag == 0 ) x = -x ;
	ew->xyz.x.w.h += x ;
	if( ( ew->sub_type & 0x80 ) == 0 ){
		ew->rate_x = ew->rl_flag == 0 ? -0x30000 : 0x30000 ;
		ew->timer0 = 16 ;
	}
	else {
		ew->rate_x = ew->rl_flag == 0 ? -0x30000 : 0x30000 ;
		ew->timer0 = 28 ;
	}
	ew->timer1 = 10 ;
	shl34_03_move( ew ) ;
}

/* moving in x for its frames, then faded out over 10 */
static void shl34_03_move( PLAYER_WORK *ew )
{
	ef_char_move2( ew ) ;
	ew->xyz.x.l += ew->rate_x ;
	if( -- ew->timer0 == 0 ){
		ew->routine_0 ++ ;
		ew->timer0 = ew->timer1 ;
	}
}

/*==============================================================*/
/*			Kind 4: picture 9 at his place through his moves 7	*/
/*			and 8												*/
/*==============================================================*/
static void shl34_04_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl34_04_init,
		shl34_04_move,
		shl34_free,
		shl34_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio - 1 ;
	tbl[ew->routine_0]( ew ) ;
}

static void shl34_04_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_0 ++ ;
	shl34_work_set( ew, w ) ;
	shl34_char_set( ew, 9 ) ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz = w->xyz ;
	shl34_04_move( ew ) ;
}

/* freed when its animation or his move ends; still while he stops at a hit */
static void shl34_04_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( ew->cg_end_flag < 0 || w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 != 7 && w->routine_2 != 8 ) work_free( ew ) ;
	else if( w->hit_stop2 == 0 ) ef_char_move2( ew ) ;
}

/*==============================================================*/
/*			Kinds 5 and 6: picture 7 on the shot, 72 before him	*/
/*			in front (5) or 48 behind him facing back (6)		*/
/*==============================================================*/
static void shl34_05_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl34_05_init,
		shl34_05_move,
		shl34_05_fade,
		shl34_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	tbl[ew->routine_0]( ew ) ;
}

static void shl34_05_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	int x ;

	ew->routine_0 ++ ;
	shl34_work_set( ew, w ) ;
	shl34_char_set( ew, 7 ) ;
	ew->rl_flag = w->rl_flag ;
	if( ew->type == 5 ){
		ew->rl_flag = w->rl_flag ;
		x = w->scale.x * 72.0f ;
		ew->prio = 4 ;
		ew->sub_prio = w->sub_prio + 1 ;
	}
	else {
		ew->rl_flag = w->rl_flag ^ 1 ;
		x = -( int )( w->scale.x * 48.0f ) ;
		ew->prio = 2 ;
		ew->sub_prio = w->sub_prio - 1 ;
	}
	if( w->rl_flag == 0 ) x = -x ;
	ew->xyz = w->xyz ;
	ew->xyz.x.w.h += x ;
	ew->timer0 = 60 ;
	ew->timer1 = -1 ;
	shl34_05_move( ew ) ;
}

/* till the shot ends, while it is not stopped by a hit; at once when his damage_flag is set */
static void shl34_05_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *sw = ew->ef_w ;

	if( w->damage_flag ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
		ew->timer0 = 0 ;
		return ;
	}
	if( sw->hit_stop2 ) return ;
	ef_char_move2( ew ) ;
	if( ew->timer0 > 0 ) ew->timer0 -- ;
	if( sw->routine_0 >= 2 ) ew->routine_0 ++ ;
}

static void shl34_05_fade( PLAYER_WORK *ew )
{
	if( ew->timer1 == -1 ){
		if( -- ew->timer0 <= 0 ){
			ew->timer0 = 16 ;
			ew->timer1 = 16 ;
		}
		else ef_char_move2( ew ) ;
	}
	else if( -- ew->timer0 <= 0 ) work_free( ew ) ;
	else {
		ef_char_move2( ew ) ;
		ew->obj_flag |= OBJ_TRNSL ;
		ew->col.a = ( Float )ew->timer0 * ( 1.0f / ( Float )ew->timer1 ) ;
	}
}

/* faded out over timer1's frames */
static void shl34_fade( PLAYER_WORK *ew )
{
	if( -- ew->timer0 <= 0 ) work_free( ew ) ;
	else {
		ef_char_move2( ew ) ;
		ew->obj_flag |= OBJ_TRNSL ;
		ew->col.a = ( Float )ew->timer0 * ( 1.0f / ( Float )ew->timer1 ) ;
	}
}

static void shl34_free( PLAYER_WORK *ew )
{
	work_free( ew ) ;
}

/*==============================================================*/
/*			His level 3 super combo's: picture 2, 6 before him	*/
/*			facing back, till its animation ends				*/
/*==============================================================*/
static void shl34_ef2_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl34_ef2_init,
		shl34_ef2_move,
		shl34_fade,
		shl34_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio - 1 ;
	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
	}
	else {
		if( pl_sa_freeze_ck() == 0 ) tbl[ew->routine_0]( ew ) ;
	}
}

static void shl34_ef2_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_0 ++ ;
	shl34_work_set( ew, w ) ;
	shl34_char_set( ew, 2 ) ;
	ew->rl_flag = w->rl_flag ^ 1 ;
	ew->xyz = w->xyz ;
	if( ew->rl_flag == 0 ) ew->xyz.x.w.h -= ( Sint16 )( ew->scale.x * 6.0f ) ;
	else ew->xyz.x.w.h += ( Sint16 )( ew->scale.x * 6.0f ) ;
}

static void shl34_ef2_move( PLAYER_WORK *ew )
{
	ef_char_move2( ew ) ;
	if( ew->cg_end_flag < 0 ) ew->routine_0 ++ ;
}

/*==============================================================*/
/*			The first step's share: his data, colour and size	*/
/*==============================================================*/
static void shl34_work_set( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ew->routine_1 = 0 ;
	ew->disp_flag = 1 ;
	ew->dir = 0 ;
	ew->pl_adrs = w->pl_adrs ;
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/* his picture no */
static void shl34_char_set( PLAYER_WORK *ew, int no )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, no ) ;
}
