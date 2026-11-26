/* Balrog's effects: works drawn from his pictures, each kind by its own steps (routine_1) after
   the first step they share: two thrown up in his win pose that fall to the floor (0, 1), two at
   the screen's x that wait for him (2, 3), one rising from the floor (4), the Gigaton Blow's two
   at his place (5, 6), and one held before him (7). */
#include "player.h"

/* an effect's own data, from base_mtx on */
typedef struct SHL32_EF_WORK {
	Sint32	*tbl ;		/* 000: his pictures' table */
	Sint8	cg_type_keep ;	/* 004: its frame's cg_type, kept; 4 draws it in front of him */
} SHL32_EF_WORK ;
#define EF32_WK( w )	( ( SHL32_EF_WORK * )&( w )->base_mtx )

static void pl20_eff_main( PLAYER_WORK *ew ) ;
static void shl32_init( PLAYER_WORK *ew ) ;
static void shl32_move( PLAYER_WORK *ew ) ;
static void shl32_00( PLAYER_WORK *ew ) ;
static void move_0000( PLAYER_WORK *ew ) ;
static void move_0001( PLAYER_WORK *ew ) ;
static void shl32_01( PLAYER_WORK *ew ) ;
static void move_1000( PLAYER_WORK *ew ) ;
static void type_2000( PLAYER_WORK *ew ) ;
static void move_2000( PLAYER_WORK *ew ) ;
static void move_2001( PLAYER_WORK *ew ) ;
static void type_3000( PLAYER_WORK *ew ) ;
static void move_3000( PLAYER_WORK *ew ) ;
static void move_3001( PLAYER_WORK *ew ) ;
static void type_4000( PLAYER_WORK *ew ) ;
static void move_4000( PLAYER_WORK *ew ) ;
static void move_4001( PLAYER_WORK *ew ) ;
static void type_5000( PLAYER_WORK *ew ) ;
static void move_5000( PLAYER_WORK *ew ) ;
static void move_5001( PLAYER_WORK *ew ) ;
static void type_7000( PLAYER_WORK *ew ) ;
static void move_7000( PLAYER_WORK *ew ) ;
static void move_7001( PLAYER_WORK *ew ) ;
static void pl20_eff_die( PLAYER_WORK *ew ) ;
static void shl32_free( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his, of kind type						*/
/****************************************************************/
PLAYER_WORK *pl20_eff_set( PLAYER_WORK *w, Sint8 type, Sint8 no )
{
	PLAYER_WORK *ew ;
	PL_CHAR_HEAD *hd ;

	if( ( ew = Pull_work( 0, 0, 0 ) ) ){
		ew->work_func = pl20_eff_main ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->type = type ;
		ew->sub_type = no ;
		ew->be_flag = 1 ;
		ew->prio = w->prio ;
		ew->sub_prio = -1 ;
		hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
		EF32_WK( ew )->tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	}
	return ew ;
}

/*==============================================================*/
/*			Drawn at his size and colour; its steps wait while	*/
/*			the opponent's sa_stop_flag is set					*/
/*==============================================================*/
static void pl20_eff_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl32_init,
		shl32_move,
		pl20_eff_die,
		shl32_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	ew->col = w->col ;
	ew->obj_flag = w->obj_flag ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

/* his data and colours, then its kind's first step */
static void shl32_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->col_no = w->col_no ;
	ew->rl_flag = 0 ;
	ew->disp_flag = 1 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
	shl32_move( ew ) ;
}

static void shl32_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl32_00,
		shl32_01,
		type_2000,
		type_3000,
		type_4000,
		type_5000,
		type_5000,
		type_7000
	} ;

	tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			Kinds 0 and 1: thrown up and back from his hands,	*/
/*			they fall to the floor								*/
/*==============================================================*/
static void shl32_00( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		move_0000,
		move_0001,
		pl20_eff_die,
		shl32_free
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/* picture 0, 70 behind him and 87 up, by his size */
static void move_0000( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_1 ++ ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz = w->xyz ;
	if( ew->rl_flag ) ew->xyz.x.w.h -= ( Sint16 )-( w->scale.x * 70.0f ) ;
	else ew->xyz.x.w.h += ( Sint16 )-( w->scale.x * 70.0f ) ;
	ew->xyz.y.w.h += ( Sint16 )( w->scale.y * 87.0f ) ;
	ew->rate_x = 0x10000 ;
	ew->rate_gx = 0 ;
	ew->rate_y = 0x10000 ;
	ew->rate_gy = -0x4000 ;
	ef_char_set( ew, EF32_WK( ew )->tbl, 0 ) ;
}

/* falling till it reaches the floor, then still */
static void move_0001( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	switch( ew->routine_2 ){
	case 0 :
		pl_rate_dir( ew ) ;
		if( ew->xyz.y.w.h <= w->ground_y ){
			ew->routine_2 ++ ;
			ew->xyz.y.w.h = w->ground_y ;
			ew->timer0 = 16 ;
		}
		if( ew->cg_type == 0 ) ef_char_move( ew ) ;
		break ;
	case 1 :
		ef_char_move( ew ) ;
		break ;
	}
}

static void shl32_01( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		move_1000,
		move_0001,
		pl20_eff_die,
		shl32_free
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/* picture 1, 70 before him and 87 up, by his size */
static void move_1000( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_1 ++ ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz = w->xyz ;
	if( ew->rl_flag ) ew->xyz.x.w.h -= ( Sint16 )( w->scale.x * 70.0f ) ;
	else ew->xyz.x.w.h += ( Sint16 )( w->scale.x * 70.0f ) ;
	ew->xyz.y.w.h += ( Sint16 )( w->scale.y * 87.0f ) ;
	ew->rate_x = -0x10000 ;
	ew->rate_gx = 0 ;
	ew->rate_y = 0x10000 ;
	ew->rate_gy = -0x4000 ;
	ef_char_set( ew, EF32_WK( ew )->tbl, 1 ) ;
}

/*==============================================================*/
/*			Kind 2: at the screen's x and his height, it runs	*/
/*			off the screen once he is near						*/
/*==============================================================*/
static void type_2000( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		move_2000,
		move_2001,
		pl20_eff_die,
		shl32_free
	} ;

	tbl[ew->routine_1]( ew ) ;
}

static void move_2000( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_1 ++ ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz.x.w.h = scr_work.center_x.w.h ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
	if( ew->rl_flag ) ew->xyz.x.w.h += ( Sint16 )( w->scale.x * 8.0f ) ;
	else ew->xyz.x.w.h -= ( Sint16 )( w->scale.x * 8.0f ) ;
	ew->size_top = ew->size_bottom = 64 ;
	ew->size_right = ew->size_left = 64 ;
	ef_char_set( ew, EF32_WK( ew )->tbl, 2 ) ;
}

/* set going when his frame's cg_type is negative and he is within 0x160 of it, till it leaves the
   screen */
static void move_2001( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	Sint16 x ;

	switch( ew->routine_2 ){
	case 0 :
		if( w->cg_type < 0 ){
			x = w->xyz.x.w.h - ew->xyz.x.w.h - ( Sint16 )( w->scale.x * 176.0f ) ;
			if( x <= 0x160 ) ew->routine_2 ++ ;
		}
		break ;
	case 1 :
		ew->routine_2 ++ ;
		ew->rate_x = 0xc0000 ;
		ew->rate_gx = 0 ;
		ef_char_move( ew ) ;
		break ;
	case 2 :
		pl_rate_dir_x( ew ) ;
		if( screen_in_ck( ew ) == 0 ){
			ew->routine_0 ++ ;
			break ;
		}
		ef_char_move( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 3: at the screen's x and his height, its		*/
/*			animation, and 32 frames after it ends				*/
/*==============================================================*/
static void type_3000( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		move_3000,
		move_3001,
		pl20_eff_die,
		shl32_free
	} ;

	tbl[ew->routine_1]( ew ) ;
}

static void move_3000( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_1 ++ ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz.x.w.h = scr_work.center_x.w.h ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
	if( ew->rl_flag ) ew->xyz.x.w.h -= ( Sint16 )( w->scale.x * 70.0f ) ;
	else ew->xyz.x.w.h += ( Sint16 )( w->scale.x * 70.0f ) ;
	ew->size_top = ew->size_bottom = 64 ;
	ew->size_right = ew->size_left = 64 ;
	ef_char_set( ew, EF32_WK( ew )->tbl, 3 ) ;
}

static void move_3001( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	Sint16 x ;

	switch( ew->routine_2 ){
	case 0 :
		if( w->cg_type < 0 ){
			x = w->xyz.x.w.h - ew->xyz.x.w.h - ( Sint16 )( w->scale.x * 112.0f ) ;
			if( x <= 0xe0 ) ew->routine_2 ++ ;
		}
		ef_char_move( ew ) ;
		break ;
	case 1 :
		if( ew->cg_end_flag < 0 ){
			ew->routine_2 ++ ;
			ew->timer0 = 32 ;
		}
		ef_char_move( ew ) ;
		break ;
	case 2 :
		ew->timer0 -- ;
		if( ew->timer0 < 0 ) ew->routine_0 ++ ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 4: from the floor 48 before him, rising		*/
/*==============================================================*/
static void type_4000( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		move_4000,
		move_4001,
		pl20_eff_die,
		shl32_free
	} ;

	tbl[ew->routine_1]( ew ) ;
}

static void move_4000( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_1 ++ ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz.x.w.h = w->xyz.x.w.h ;
	ew->xyz.y.w.h = w->ground_y ;
	if( ew->rl_flag ) ew->xyz.x.w.h -= ( Sint16 )( w->scale.x * 48.0f ) ;
	else ew->xyz.x.w.h += ( Sint16 )( w->scale.x * 48.0f ) ;
	ew->rate_y = 0 ;
	ew->rate_gy = 0x3000 ;
	ef_char_set( ew, EF32_WK( ew )->tbl, 4 ) ;
}

/* till its animation ends */
static void move_4001( PLAYER_WORK *ew )
{
	pl_rate_add_y( ew ) ;
	if( ew->cg_end_flag < 0 ) ew->routine_0 ++ ;
	else ef_char_move( ew ) ;
}

/*==============================================================*/
/*			Kinds 5 and 6: at his place, set off by his frame's	*/
/*			cg_prm in the Gigaton Blow, in front of him or		*/
/*			behind by its frame									*/
/*==============================================================*/
static void type_5000( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		move_5000,
		move_5001,
		pl20_eff_die,
		shl32_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	tbl[ew->routine_1]( ew ) ;
	ew->prio = w->prio ;
	if( EF32_WK( ew )->cg_type_keep != 4 ) ew->sub_prio = -1 ;
	else ew->sub_prio = 1 ;
}

/* his picture 4, unseen at first */
static void move_5000( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_1 ++ ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz = w->xyz ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, 4 ) ;
	EF32_WK( ew )->cg_type_keep = 0 ;
	ew->disp_flag = 0 ;
}

/* shown from his frame's cg_prm, for 120 frames at most of his move 8 */
static void move_5001( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	switch( ew->routine_2 ){
	case 0 :
		if( w->cg_prm == 0 ) break ;
		ew->routine_2 ++ ;
		ew->timer0 = 120 ;
		ew->disp_flag = 1 ;
	case 1 :
		ef_char_move( ew ) ;
		if( w->cg_prm >= 0 && w->routine_2 == 8 ){
			ew->timer0 -- ;
			if( ew->timer0 > 0 ){
				ef_char_move( ew ) ;
				ew->xyz = w->xyz ;
				EF32_WK( ew )->cg_type_keep = ew->cg_type ;
				break ;
			}
		}
		ew->routine_0 ++ ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 7: held 80 before him through his move 8,		*/
/*			flickering											*/
/*==============================================================*/
static void type_7000( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		move_7000,
		move_7001,
		pl20_eff_die,
		shl32_free
	} ;

	tbl[ew->routine_1]( ew ) ;
}

static void move_7000( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_1 ++ ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz = w->xyz ;
	EF32_WK( ew )->cg_type_keep = 0 ;
	ew->timer0 = 0 ;
	ef_char_set( ew, EF32_WK( ew )->tbl, 4 ) ;
}

static void move_7001( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	Sint8 end = 0 ;

	if( w->rate_x < 0 || w->routine_2 != 8 ) end = 1 ;
	else {
		if( w->rl_flag ) ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( w->scale.x * 80.0f ) ;
		else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( w->scale.x * 80.0f ) ;
		ef_char_move( ew ) ;
		ew->timer0 ++ ;
		ew->timer0 &= 1 ;
		ew->disp_flag = ew->timer0 ;
	}
	if( end ) ew->routine_0 ++ ;
}

static void pl20_eff_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ew->disp_flag = 0 ;
}

static void shl32_free( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}
