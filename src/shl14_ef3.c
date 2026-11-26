/* Morrigan's other effects, drawn from her pictures: the ones that follow her dash (types 0 to 3),
   the bits that fly off her (4), a picture stepped through by her buttons (5), the Vector Drain's
   (6), one set by a table of places (7) and one held to her opponent (8). */
#include "player.h"

/* the effect's own work, over the fighter's fields from obj_mtx */
typedef struct EF3_WORK {
	Sint32	*tbl ;		/* 000: Morrigan's pictures' table */
	Sint32	x ;		/* 004: its place in x from hers (types 0 to 3) */
} EF3_WORK ;
#define EF3_WK( w )	( ( EF3_WORK * )&( w )->obj_mtx )

static void pl0e_eff_main( PLAYER_WORK *ew ) ;
static void ef3_init( PLAYER_WORK *ew ) ;
static void ef3_move( PLAYER_WORK *ew ) ;
static void trail_0( PLAYER_WORK *ew ) ;
static void pos_set_00( PLAYER_WORK *ew ) ;
static void move_0000( PLAYER_WORK *ew ) ;
static void trail_move( PLAYER_WORK *ew ) ;
static void move_0002( PLAYER_WORK *ew ) ;
static void type_0004( PLAYER_WORK *ew ) ;
static void move_0400( PLAYER_WORK *ew ) ;
static void move_0401( PLAYER_WORK *ew ) ;
static void move_0402( PLAYER_WORK *ew ) ;
static void type_0005( PLAYER_WORK *ew ) ;
static void type_0006( PLAYER_WORK *ew ) ;
static void move_0600( PLAYER_WORK *ew ) ;
static void move_0601( PLAYER_WORK *ew ) ;
static void type_0007( PLAYER_WORK *ew ) ;
static void move_0700( PLAYER_WORK *ew ) ;
static void type_0008( PLAYER_WORK *ew ) ;
static void move_0800( PLAYER_WORK *ew ) ;
static void move_0801( PLAYER_WORK *ew ) ;
static void ef3_die( PLAYER_WORK *ew ) ;
static void ef3_free( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			Effect no, with its type; its work returned			*/
/****************************************************************/
PLAYER_WORK *pl0e_eff_set( PLAYER_WORK *w, Uint8 no, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 0, 0 ) ) ){
		ew->work_func = pl0e_eff_main ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->type = no ;
		ew->sub_type = type ;
		ew->master_id = w->master_id ;
		ew->be_flag = 1 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each frame: drawn as she is, its step run unless	*/
/*			her opponent's sa_stop_flag is set; gone once her	*/
/*			work is another fighter's							*/
/*==============================================================*/
static void pl0e_eff_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ef3_init,
		ef3_move,
		ef3_die,
		ef3_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

/* the first step: her pictures, unturned; run at once */
static void ef3_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w ;

	ew->routine_0 ++ ;
	w = ew->master_w ;
	ew->pl_adrs = w->pl_adrs ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = 0 ;
	ew->disp_flag = 1 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	ef3_move( ew ) ;
}

/* its moves, by the effect */
static void ef3_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		trail_0,
		trail_0,
		trail_0,
		trail_0,
		type_0004,
		type_0005,
		type_0006,
		type_0007,
		type_0008
	} ;

	tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			Effects 0 to 3: following her dash, just in front	*/
/*			of her, by its step; its type set, turned the other	*/
/*			way round her opponent								*/
/*==============================================================*/
static void trail_0( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		move_0000,
		trail_move,
		move_0002
	} ;
	PLAYER_WORK *w = ew->master_w ;

	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio + 1 ;
	tbl[ew->routine_3]( ew ) ;
}

/* at her place, the effect's distance in front of her and 5 up */
static void pos_set_00( PLAYER_WORK *ew )
{
	static const Sint32 tbl[] = { -0x100000, 0x3d0000, -0x100000, 0x3d0000 } ;
	PLAYER_WORK *w = ew->master_w ;
	EF3_WORK *ef = EF3_WK( ew ) ;
	PLAYER_WORK *em ;
	Sint32 x ;

	x = ( int )( tbl[ew->type] * ew->scale.x ) ;
	ew->xyz = w->xyz ;
	ew->xyz.y.l += ( int )( ew->scale.y * 327680.0f ) ;
	if( w->rl_flag ) x = -x ;
	ew->xyz.x.l += x ;
	ef->x = x ;
	if( ew->sub_type ){
		ew->rl_flag ^= 1 ;
		em = w->em_w ;
		x = em->xyz.x.l - ew->xyz.x.l ;
		ew->xyz.x.l = em->xyz.x.l + x ;
	}
}

/* the first step: picture 5, her way round */
static void move_0000( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;

	ew->routine_3 ++ ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	EF3_WK( ew )->tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, EF3_WK( ew )->tbl, 5 ) ;
	ew->rl_flag = w->rl_flag ^ 1 ;
	pos_set_00( ew ) ;
}

/* with her while she keeps up her dash (special move 7, step 8) */
static void trail_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	EF3_WORK *ef = EF3_WK( ew ) ;
	PLAYER_WORK *em ;
	Sint16 x ;

	ew->rl_flag = w->rl_flag ^ 1 ;
	if( !ew->sub_type && ( w->damage_flag != 0 || w->routine_2 != 8 || w->pl_sp_kind != 7 ) ) goto next ;
	if( w->dir != 0 ){
next :
		ew->routine_3 ++ ;
	}
	else {
		ew->xyz.x.l = w->xyz.x.l + ef->x ;
		if( ew->sub_type ){
			em = w->em_w ;
			x = em->xyz.x.w.h - ew->xyz.x.w.h ;
			ew->xyz.x.w.h = em->xyz.x.w.h + x ;
			ew->xyz.y.w.h = ( int )( ew->scale.x * 5.0f ) + w->xyz.y.w.h ;
		}
	}
}

/* to the end of its picture */
static void move_0002( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ) ew->routine_0 ++ ;
	else ef_char_move( ew ) ;
}

/*==============================================================*/
/*			Effect 4: a bit flying off her, just in front of	*/
/*			her, by its step									*/
/*==============================================================*/
static void type_0004( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		move_0400,
		move_0401,
		move_0402
	} ;
	PLAYER_WORK *w = ew->master_w ;

	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio + 1 ;
	tbl[ew->routine_3]( ew ) ;
}

/* the first step: at her place, 40 up and a little either way, sent back at her speed over
   twice its type, picture 2 or 3 for up to 31 frames */
static void move_0400( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint16 y ;
	Sint16 t ;

	ew->routine_3 ++ ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz = w->xyz ;
	y = Rnd() & 15 ;
	y -= 8 ;
	ew->xyz.y.w.h += ( int )( y * ew->scale.y ) ;
	ew->xyz.y.w.h += ( int )( ew->scale.y * 40.0f ) ;
	ew->rate_gx = ew->rate_y = ew->rate_gy = 0 ;
	ew->sub_type &= 15 ;
	ew->rate_x = w->rate_x / ( ew->sub_type * 2 ) ;
	if( ew->rl_flag == 0 ) ew->rate_x = -ew->rate_x ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	EF3_WK( ew )->tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	t = Rnd() & 31 ;
	if( t > 15 ) ef_char_set( ew, EF3_WK( ew )->tbl, 2 ) ;
	else ef_char_set( ew, EF3_WK( ew )->tbl, 3 ) ;
	ew->timer0 = t ;
}

/* flying; picture 4 once its frames are up */
static void move_0401( PLAYER_WORK *ew )
{
	ew->timer0 -- ;
	if( ew->timer0 <= 0 ){
		ew->routine_3 ++ ;
		ef_char_set( ew, EF3_WK( ew )->tbl, 4 ) ;
	}
	pl_jump_sub( ew ) ;
	ef_char_move( ew ) ;
}

/* flying to the end of its picture */
static void move_0402( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ) ew->routine_0 ++ ;
	else {
		pl_jump_sub( ew ) ;
		ef_char_move( ew ) ;
	}
}

/*==============================================================*/
/*			Effect 5: picture type at her place, 80 in front,	*/
/*			stepped on by her first button, back by her second,	*/
/*			and run while she holds 0x100						*/
/*==============================================================*/
static void type_0005( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio + 1 ;
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->xyz = w->xyz ;
		ew->xyz.x.l += ( int )( ew->scale.x * 5242880.0f ) ;
		hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
		EF3_WK( ew )->tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
		ef_char_set( ew, EF3_WK( ew )->tbl, ew->sub_type ) ;
		break ;
	case 1 :
		if( w->pl_sw.on & KEY_UP ){
			ew->sub_type ++ ;
			if( ew->sub_type > 5 ) ew->sub_type = 0 ;
			hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
			EF3_WK( ew )->tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
			ef_char_set( ew, EF3_WK( ew )->tbl, ew->sub_type ) ;
		}
		else if( w->pl_sw.on & KEY_DOWN ){
			ew->sub_type -- ;
			if( ( Sint8 )ew->sub_type < 0 ) ew->sub_type = 4 ;
			hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
			EF3_WK( ew )->tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
			ef_char_set( ew, EF3_WK( ew )->tbl, ew->sub_type ) ;
		}
		else if( w->pl_sw.now & KEY_LP ) ef_char_move( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			Effect 6: the Vector Drain's, just in front of her,	*/
/*			by its step											*/
/*==============================================================*/
static void type_0006( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		move_0600,
		move_0601
	} ;
	PLAYER_WORK *w = ew->master_w ;

	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio + 1 ;
	tbl[ew->routine_3]( ew ) ;
}

/* the first step: picture 0 at her place, 32 behind her */
static void move_0600( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;

	ew->routine_3 ++ ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz = w->xyz ;
	if( ew->rl_flag ) ew->xyz.x.w.h += ( int )-( ew->scale.x * 32.0f ) ;
	else ew->xyz.x.w.h += ( int )( ew->scale.x * 32.0f ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	EF3_WK( ew )->tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, EF3_WK( ew )->tbl, 0 ) ;
}

/* to the end of its picture */
static void move_0601( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ) ew->routine_0 ++ ;
	else ef_char_move( ew ) ;
}

/*==============================================================*/
/*			Effect 7: at a place its type picks, just in front	*/
/*			of her, by its step									*/
/*==============================================================*/
static void type_0007( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		move_0700,
		move_0601
	} ;
	PLAYER_WORK *w = ew->master_w ;

	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio + 1 ;
	tbl[ew->routine_3]( ew ) ;
}

/* the first step: picture 0, moved its type's place her way */
static void move_0700( PLAYER_WORK *ew )
{
	static Sint32 pos_tbl[][2] = {
		{ 0, 0 },
		{ -0x40000, 0x40000 },
		{ -0x150000, 0x30000 },
		{ -0x230000, 0x10000 },
		{ -0x300000, 0x10000 }
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;

	ew->routine_3 ++ ;
	ew->rl_flag = w->rl_flag ;
	ew->pos = w->pos ;
	if( ew->rl_flag ) ew->xyz.x.l += ( int )( pos_tbl[ew->sub_type][0] * ew->scale.x ) ;
	else ew->xyz.x.l -= ( int )( pos_tbl[ew->sub_type][0] * ew->scale.x ) ;
	ew->xyz.y.l += ( int )( pos_tbl[ew->sub_type][1] * ew->scale.x ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	EF3_WK( ew )->tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, EF3_WK( ew )->tbl, 0 ) ;
}

/*==============================================================*/
/*			Effect 8: held to her opponent, by its step			*/
/*==============================================================*/
static void type_0008( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		move_0800,
		move_0801
	} ;

	tbl[ew->routine_3]( ew ) ;
}

/* the first step: picture 7 at her place, 106 in front and 69 up */
static void move_0800( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;

	ew->routine_3 ++ ;
	ew->trnsl_dst = 5 ;
	ew->rl_flag = w->rl_flag ;
	ew->pos = w->pos ;
	ew->prio = 1 ;
	ew->xyz = w->xyz ;
	if( ew->rl_flag ) ew->xyz.x.w.h += ( int )( ew->scale.x * 106.0f ) ;
	else ew->xyz.x.w.h -= ( int )( ew->scale.x * 106.0f ) ;
	ew->xyz.y.w.h += ( int )( ew->scale.y * 69.0f ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	EF3_WK( ew )->tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, EF3_WK( ew )->tbl, 7 ) ;
}

/* 34 in front of her opponent and 69 over her once her step is 2, until neither has catch_flag */
static void move_0801( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( w->catch_flag || em->catch_flag ){
		if( w->routine_3 >= 2 ){
			if( ew->rl_flag ) ew->xyz.x.w.h = ( int )( ew->scale.x * 34.0f ) + em->xyz.x.w.h ;
			else ew->xyz.x.w.h = em->xyz.x.w.h - ( Sint16 )( ew->scale.x * 34.0f ) ;
			ew->xyz.y.w.h = ( int )( ew->scale.y * 69.0f ) + w->xyz.y.w.h ;
		}
	}
	else ew->routine_0 ++ ;
	ef_char_move( ew ) ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void ef3_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ew->disp_flag = 0 ;
}

static void ef3_free( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}
