/* Vega's pieces, which nothing in the game sets: works drawn from his pictures that drop, bounce on
   the floor or fly at the opponent, each kind by its own routine. */
#include "player.h"
#include "pl08_def.h"

/* its own work, over the fighter's fields from obj_mtx */
typedef struct SHL08_PIECE_WORK {
	Sint8	unk_00 ;	/* 000 */
	Sint32	*tbl ;		/* 004: Vega's pictures' table */
	Sint16	unk_08 ;
	Sint16	floor ;		/* 00a: the height it lands at */
} SHL08_PIECE_WORK ;
#define PIECE_WK( w )	( ( SHL08_PIECE_WORK * )&( w )->obj_mtx )

static void piece_main( PLAYER_WORK *ew ) ;
static void piece_init( PLAYER_WORK *ew ) ;
static void piece_move( PLAYER_WORK *ew ) ;
static void piece_next( PLAYER_WORK *ew ) ;
static void piece_3( PLAYER_WORK *ew ) ;
static void piece_4( PLAYER_WORK *ew ) ;
static void piece_5( PLAYER_WORK *ew ) ;
static void piece_10( PLAYER_WORK *ew ) ;
static void piece_11( PLAYER_WORK *ew ) ;
static void piece_13( PLAYER_WORK *ew ) ;
static void piece_die( PLAYER_WORK *ew ) ;
static void piece_free( PLAYER_WORK *ew ) ;
static void piece_spd( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A piece of kind kind set, its work returned			*/
/****************************************************************/
PLAYER_WORK *shl08_piece_set( PLAYER_WORK *w, Sint8 kind )
{
	PLAYER_WORK *ew ;

	if( ( ew = work_get( 0, 0, 0 ) ) ){
		ew->work_func = piece_main ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->be_flag = 1 ;
		ew->sub_no = w->pl_index ;
		ew->type = kind ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each frame: drawn as he is, just behind him; gone	*/
/*			once his work is another fighter's					*/
/*==============================================================*/
static void piece_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		piece_init,
		piece_move,
		piece_die,
		piece_free,
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
		return ;
	}
	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio - 1 ;
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first step: his data, pictures, place, way and	*/
/*			colours taken										*/
/*==============================================================*/
static void piece_init( PLAYER_WORK *ew )
{
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = ew->master_w->pl_adrs ;
	ew->dir = 0 ;
	tbl = ( Sint32 * )ew->master_w->pl_adrs->char_adrs ;
	PIECE_WK( ew )->tbl = ( Sint32 * )( tbl[3] + ew->master_w->pl_adrs->char_adrs ) ;
	ew->xyz = ew->master_w->xyz ;
	ew->col_flag = 1 ;
	ew->col_no = ew->master_w->col_no ;
	ew->rl_flag = ew->master_w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/*==============================================================*/
/*			Its kind's routine run								*/
/*==============================================================*/
static void piece_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		piece_next,
		piece_next,
		piece_next,
		piece_3,
		piece_4,
		piece_5,
		piece_5,
		piece_5,
		piece_5,
		piece_5,
		piece_10,
		piece_11,
		piece_next,
		piece_13,
		piece_next,
		piece_next,
	} ;

	tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			A kind with nothing to do: gone at once				*/
/*==============================================================*/
static void piece_next( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
}

/*==============================================================*/
/*			Kind 3: dropped beside him and bounced, gone after	*/
/*			its time or its bounces								*/
/*==============================================================*/
static void piece_3( PLAYER_WORK *ew )
{
	Float ofs = 40.0f ;
	Uint16 no ;

	switch( ew->routine_1 ){
	case 0 :
		ew->routine_1 ++ ;
		ew->rl_flag = ew->master_w->rl_flag ;
		PIECE_WK( ew )->unk_00 = 2 ;
		ew->timer0 = 120 ;
		if( ew->rl_flag ) ew->xyz.x.w.h = ew->master_w->xyz.x.w.h + ( Sint16 )( ew->master_w->scale.x * ofs ) ;
		else ew->xyz.x.w.h = ew->master_w->xyz.x.w.h - ( Sint16 )( ew->master_w->scale.x * ofs ) ;
		no = random() & 63 ;
		ew->xyz.y.w.h = ( no + 96 ) * ew->master_w->scale.y ;
		ew->rate_gx = 0 ;
		ew->rate_gy = -0x4000 ;
		ew->timer1 = 3 ;
		no = random() & 7 ;
		ef_char_set2( ew, PIECE_WK( ew )->tbl, no + 7 ) ;
		break ;
	case 1 :
		ew->timer0 -- ;
		if( ew->timer0 <= 0 ){
			ew->routine_0 ++ ;
			break ;
		}
		piece_spd( ew ) ;
		if( ew->xyz.y.w.h <= ( Sint16 )( ew->master_w->scale.y * ofs ) ){
			ew->xyz.y.w.h = ew->master_w->scale.y * ofs ;
			ew->routine_1 ++ ;
			ew->rate_y = -ew->rate_y ;
			ew->rate_y /= 2 ;
		}
		ef_char_move2( ew ) ;
		break ;
	case 2 :
		ew->timer0 -- ;
		if( ew->timer0 <= 0 ){
			ew->routine_0 ++ ;
			break ;
		}
		piece_spd( ew ) ;
		if( ew->xyz.y.w.h <= ( Sint16 )( ew->master_w->scale.y * ofs ) ){
			ew->xyz.y.w.h = ew->master_w->scale.y * ofs ;
			ew->timer1 -- ;
			if( ew->timer1 < 0 ) ew->routine_0 ++ ;
			else {
				ew->rate_y = -ew->rate_y ;
				ew->rate_y /= 2 ;
			}
		}
		ef_char_move2( ew ) ;
		break ;
	}
}

/* each piece's height to land at over the floor, its x speed's start and its y speed */
static Sint16 piece_floor_tbl[24] = {
	0x10, 0x10, 0x18, 0x10, 0x18, 0x20, 0x10, 0x18, 0x20, 0x28, 0x10, 0x18,
	0x20, 0x28, 0x30, 0x10, 0x18, 0x20, 0x28, 0x30, 0x38, 0x38, 0x38, 0x38,
} ;
static Sint32 piece_x_tbl[24] = {
	0, 0x100000, 0x80000, -0x100000, -0x80000, 0, 0x200000, 0x180000,
	0x100000, 0x80000, -0x200000, -0x180000, -0x100000, -0x80000, 0, 0x300000,
	0x280000, 0x200000, 0x180000, 0x100000, 0x80000, 0x80000, 0x80000, 0x80000,
} ;
static Sint32 piece_y_tbl[24] = {
	0x9c000, 0x9c000, 0x9e000, 0x9c000, 0x9e000, 0xa0000, 0x9c000, 0x9e000,
	0xa0000, 0xa2000, 0x9c000, 0x9e000, 0xa0000, 0xa2000, 0xa4000, 0x9c000,
	0x9e000, 0xa0000, 0xa2000, 0xa4000, 0xa6000, 0xa6000, 0xa6000, 0xa6000,
} ;

/*==============================================================*/
/*			Kind 4: thrown up from him to fall at the			*/
/*			opponent, then left lying							*/
/*==============================================================*/
static void piece_4( PLAYER_WORK *ew )
{
	Sint32 x ;

	switch( ew->routine_1 ){
	case 0 :
		ew->routine_1 ++ ;
		ew->rl_flag = ew->master_w->rl_flag ;
		ew->xyz = ew->master_w->xyz ;
		ew->xyz.y.w.h += ( int )( ew->master_w->scale.y * 72.0f ) ;
		PIECE_WK( ew )->floor = piece_floor_tbl[ew->timer0] + ew->master_w->ground_y ;
		x = piece_x_tbl[ew->timer0] ;
		ew->rate_x = x + ew->master_w->em_w->xyz.x.l - ew->xyz.x.l ;
		ew->rate_y = piece_y_tbl[ew->timer0] ;
		ew->rate_gx = 0 ;
		ew->rate_gy = -0x5800 ;
		ef_char_set2( ew, PIECE_WK( ew )->tbl, ew->timer1 + 66 ) ;
		break ;
	case 1 :
		piece_spd( ew ) ;
		if( ew->xyz.y.w.h <= PIECE_WK( ew )->floor ){
			ew->routine_1 ++ ;
			ew->xyz.y.w.h = PIECE_WK( ew )->floor ;
			ew->xyz.y.w.l = 0 ;
			ef_char_set2( ew, PIECE_WK( ew )->tbl, ( random() & 3 ) + 62 ) ;
		}
		ef_char_move2( ew ) ;
		break ;
	case 2 :
		break ;
	}
}

/*==============================================================*/
/*			Kinds 5 to 9: thrown the same way, then sliding to	*/
/*			a stop												*/
/*==============================================================*/
static void piece_5( PLAYER_WORK *ew )
{
	Sint32 x ;

	switch( ew->routine_1 ){
	case 0 :
		ew->routine_1 ++ ;
		ew->rl_flag = ew->master_w->rl_flag ;
		ew->xyz = ew->master_w->xyz ;
		ew->xyz.y.w.h += ( int )( ew->master_w->scale.y * 72.0f ) ;
		PIECE_WK( ew )->floor = piece_floor_tbl[ew->timer0] + ew->master_w->ground_y ;
		x = piece_x_tbl[ew->timer0] ;
		ew->rate_x = x + ew->master_w->em_w->xyz.x.l - ew->xyz.x.l ;
		ew->rate_y = piece_y_tbl[ew->timer0] ;
		ew->rate_gx = 0 ;
		ew->rate_gy = -0x5800 ;
		ef_char_set2( ew, PIECE_WK( ew )->tbl, ew->timer1 + 66 ) ;
		break ;
	case 1 :
		piece_spd( ew ) ;
		if( ew->xyz.y.w.h <= PIECE_WK( ew )->floor ){
			ew->routine_1 ++ ;
			ew->xyz.y.w.h = PIECE_WK( ew )->floor ;
			ew->rate_x = ew->rate_gx = 0 ;
			ew->rate_y /= 4 ;
			ef_char_set2( ew, PIECE_WK( ew )->tbl, ew->timer1 + 66 ) ;
		}
		else ef_char_move2( ew ) ;
		break ;
	case 2 :
		break ;
	}
}

/* where each side's pieces start from him, x then y, their pictures and their speeds as they fly */
static Sint32 piece_pos_tbl[2][12] = {
	{ 0x480000, 0x600000, 0x780000, 0x540000, 0x6c0000, 0x6000, 0x80000, 0x80000, 0x80000, 0x180000, 0x180000, 0x280000 },
	{ 0x80000, 0x200000, 0x380000, 0x140000, 0x2c0000, 0x200000, 0x80000, 0x80000, 0x80000, 0x180000, 0x180000, 0x280000 },
} ;
static Sint32 piece_no_tbl[8] = { 0x60, 0x68, 0x78, 0x70, 0x68, 0x80, 0x80, 0x80 } ;
static struct { Sint32 x, y ; } piece_spd_tbl[6] = {
	{ -0x30000, 0x40000 }, { -0x10000, 0x40000 }, { 0x10000, 0x40000 },
	{ -0x40000, 0x40000 }, { 0x20000, 0x40000 }, { 0x10000, 0x40000 },
} ;

/*==============================================================*/
/*			Kind 10: kept on him until he is hit, then flung	*/
/*			off to bounce on the floor							*/
/*==============================================================*/
static void piece_10( PLAYER_WORK *ew )
{
	Uint32 n ;

	switch( ew->routine_1 ){
	case 0 :
		ew->routine_1 ++ ;
		ew->xyz.x.l = ew->master_w->xyz.x.l ;
		ew->xyz.y.w.h = ew->master_w->ground_y ;
		ew->xyz.y.w.l = 0 ;
		ew->rl_flag = ew->master_w->rl_flag ;
		PIECE_WK( ew )->unk_00 = 2 ;
		ew->xyz.x.l += ( int )( piece_pos_tbl[ew->master_w->pl_index][ew->timer0] * ew->master_w->scale.x ) ;
		ew->xyz.y.l += ( int )( piece_pos_tbl[ew->master_w->pl_index][ew->timer0 + 6] * ew->master_w->scale.y ) ;
		ef_char_set2( ew, PIECE_WK( ew )->tbl, piece_no_tbl[ew->timer0] ) ;
		break ;
	case 1 :
		if( PL08_LW( ew->master_w )->claw_hit_flag ){
			ew->routine_1 ++ ;
			ew->rate_x = piece_spd_tbl[ew->timer1].x ;
			ew->rate_y = piece_spd_tbl[ew->timer1].y ;
			ew->rate_gx = 0 ;
			ew->rate_gy = -0x5800 ;
			n = random() << 10 ;
			n &= 0x1ffff ;
			ew->xyz.y.l += ( int )( n * ew->master_w->scale.y ) ;
			ew->timer1 = 2 ;
		}
		break ;
	case 2 :
		piece_spd( ew ) ;
		if( ew->xyz.y.w.h <= ew->master_w->ground_y ){
			ew->xyz.y.w.h = ew->master_w->ground_y ;
			ew->xyz.y.w.l = 0 ;
			ew->timer1 -- ;
			if( ew->timer1 < 0 ) ew->routine_0 ++ ;
			else {
				ew->rate_y = -ew->rate_y ;
				ew->rate_y /= 2 ;
			}
			ef_char_move2( ew ) ;
		}
		break ;
	}
}

/*==============================================================*/
/*			Kind 11: on him until his frame's cg_type is set,	*/
/*			then gone once it is not below 0					*/
/*==============================================================*/
static void piece_11( PLAYER_WORK *ew )
{
	switch( ew->routine_1 ){
	case 0 :
		ew->routine_1 ++ ;
		ew->rl_flag = ew->master_w->rl_flag ;
		PIECE_WK( ew )->unk_00 = 4 ;
		ew->xyz = ew->master_w->xyz ;
		ef_char_set2( ew, PIECE_WK( ew )->tbl, 136 ) ;
		break ;
	case 1 :
		if( ew->master_w->cg_type ) ew->routine_1 ++ ;
	case 2 :
		ew->rl_flag = ew->master_w->rl_flag ;
		ew->xyz = ew->master_w->xyz ;
		if( ew->master_w->cg_type >= 0 ) ew->routine_0 ++ ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 13: shown beside him for a time, then dropped	*/
/*			to bounce twice										*/
/*==============================================================*/
static void piece_13( PLAYER_WORK *ew )
{
	Sint16 x ;

	switch( ew->routine_1 ){
	case 0 :
		ew->routine_1 ++ ;
		ew->rl_flag = ew->master_w->rl_flag ;
		PIECE_WK( ew )->unk_00 = 2 ;
		ew->timer1 = random() & 31 ;
		x = ( Uint8 )random() ;
		ew->xyz.x.w.h = ew->master_w->xyz.x.w.h + ( Sint16 )( x * ew->master_w->scale.x ) ;
		ew->xyz.y.w.h = ew->master_w->ground_y + ( Sint16 )( ew->master_w->scale.y * 232.0f ) ;
		ew->xyz.y.w.h = 0 ;		/* the height is put back to 0 at once */
		ew->timer0 = 2 ;
		ef_char_set2( ew, PIECE_WK( ew )->tbl, 17 ) ;
		break ;
	case 1 :
		ew->timer1 -- ;
		if( ew->timer1 < 0 ){
			ew->routine_1 ++ ;
			ew->timer1 = 120 ;
			ew->rate_gx = 0 ;
			ew->rate_x = 0 ;
			ew->rate_y = 0 ;
			ew->rate_gy = -0x5800 ;
		}
		break ;
	case 2 :
		ew->timer1 -- ;
		if( ew->timer1 < 0 ){
			ew->routine_0 ++ ;
			break ;
		}
		piece_spd( ew ) ;
		if( ew->xyz.y.w.h <= ew->master_w->ground_y ){
			ew->routine_1 ++ ;
			ew->xyz.y.w.h = ew->master_w->ground_y ;
			ew->xyz.y.w.l = 0 ;
			ew->rate_y = -ew->rate_y ;
			ew->rate_y /= 2 ;
		}
		ef_char_move2( ew ) ;
		break ;
	case 3 :
		ew->timer1 -- ;
		if( ew->timer1 < 0 ){
			ew->routine_0 ++ ;
			break ;
		}
		piece_spd( ew ) ;
		if( ew->xyz.y.w.h <= ew->master_w->ground_y ){
			ew->timer0 -- ;
			if( ew->timer0 < 0 ) ew->routine_0 ++ ;
			else {
				ew->xyz.y.w.h = ew->master_w->ground_y ;
				ew->xyz.y.w.l = 0 ;
				ew->rate_y = -ew->rate_y ;
				ew->rate_y /= 2 ;
			}
		}
		ef_char_move2( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void piece_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ew->disp_flag = 0 ;
}
static void piece_free( PLAYER_WORK *ew )
{
	work_free( ew ) ;
}

/*==============================================================*/
/*			Moved by its speed, and its speed by its pull		*/
/*==============================================================*/
static void piece_spd( PLAYER_WORK *ew )
{
	ew->xyz.x.l += ew->rate_x ;
	ew->rate_x += ew->rate_gx ;
	ew->xyz.y.l += ew->rate_y ;
	ew->rate_y += ew->rate_gy ;
}
