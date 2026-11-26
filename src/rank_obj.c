/* The ranking's models: its frame and title, each line's name and score or wins (a head model and its
   parts, which follow it), the faces of the newest entries' members and their marks, each a work of
   list 5 run by its kind; and the digits a number is drawn with. */
#include "nl.h"
#include "work.h"
#include "scr.h"
#include "player.h"
#include "select.h"
#include "rank.h"

/* a model of the ranking's frame */
typedef struct {
	Uint16	obj ;		/* its model */
	Sint8	pos ;		/* its place (rank_pos_tbl) */
	Uint8	rot ;		/* its turn (rank_rot_tbl) */
	Sint8	kind ;
} RANK_OBJ ;

/* a model's line of the ranking, kept over a fighter's field at 014 */
typedef struct {
	RANK_DATA	*rd ;	/* 000 */
} RANK_LOCAL ;

#define RANK_WK( w )	( ( RANK_LOCAL * )&( w )->ef_w )

/* a part is shown while its line's head is (on the Dreamcast, always) */
#ifdef CVS2_REV2
#define RANK_SHOWN( lw )	1
#else
#define RANK_SHOWN( lw )	( ( lw )->disp_flag )
#endif

static PLAYER_WORK *rank_pull_sub( PLAYER_WORK *lw, PLAYER_WORK *bw, Sint8 no, Uint16 obj, Sint8 kind ) ;
static void set_groove_sub( RANK_DATA *rd, Sint8 kind, Sint8 mark, Sint8 no ) ;
static void rank_obj_move( PLAYER_WORK *w ) ;
static void dm08_id00( PLAYER_WORK *w ) ;
static void dm08_id00_init( PLAYER_WORK *w ) ;
static void dm08_id00_move( PLAYER_WORK *w ) ;
static void dm08_id01( PLAYER_WORK *w ) ;
static void dm08_id01_init( PLAYER_WORK *w ) ;
static void dm08_id01_move( PLAYER_WORK *w ) ;
static void rank_obj2( PLAYER_WORK *w ) ;
static void dm08_id02_init( PLAYER_WORK *w ) ;
static void dm08_id02_move( PLAYER_WORK *w ) ;
static void dm08_id03( PLAYER_WORK *w ) ;
static void rank_uv_set( PLAYER_WORK *w, Sint8 no ) ;
static void rank_obj3_0( PLAYER_WORK *w ) ;
static void rank_obj3_1( PLAYER_WORK *w ) ;
static void dm08_id04( PLAYER_WORK *w ) ;
static void dm08_id05( PLAYER_WORK *w ) ;
static void dm08_id06( PLAYER_WORK *w ) ;
static void dm08_id07( PLAYER_WORK *w ) ;
static void dm08_id08( PLAYER_WORK *w ) ;
static void dm08_id09( PLAYER_WORK *w ) ;
static void dm08_id0a( PLAYER_WORK *w ) ;
static void dm08_id0b( PLAYER_WORK *w ) ;
static void dm08_id0c( PLAYER_WORK *w ) ;
static void dm08_id0d( PLAYER_WORK *w ) ;
static void dm08_id0e( PLAYER_WORK *w ) ;

/* the frame's models */
RANK_OBJ rank_obj_tbl[] = {
	{ 0, 4, 0, 1 },
	{ 1, 5, 0, 0 },
	{ 2, 6, 0, 0 },
	{ 3, 7, 0, 2 },
	{ 4, 7, 1, 2 },
	{ 5, 7, 2, 2 },
	{ 6, 7, 3, 2 },
	{ 7, 7, 4, 2 },
	{ 13, 0, 0, 3 },
	{ 14, 1, 0, 3 },
	{ 15, 2, 0, 3 },
	{ 16, 0, 1, 3 },
	{ 17, 1, 1, 3 },
	{ 18, 2, 1, 3 },
	{ 19, 0, 2, 3 },
	{ 20, 1, 2, 3 },
	{ 21, 2, 2, 3 },
	{ 22, 0, 3, 3 },
	{ 23, 1, 3, 3 },
	{ 24, 2, 3, 3 },
	{ 25, 0, 4, 3 },
	{ 26, 1, 4, 3 },
	{ 27, 2, 4, 3 },
	{ 84, 3, 0, 14 },
	{ 85, 3, 1, 14 },
} ;
/* their places */
VEC3 rank_pos_tbl[] = {
	{ 0.0f, 0.0f, -144.999f },
	{ 0.0f, 0.0f, -144.999f },
	{ 0.0f, 0.0f, -144.999f },
	{ 21.0f, 27.5f, -149.0f },
	{ 0.0f, 0.0f, -150.0f },
	{ 0.0f, 0.0f, -148.0f },
	{ 0.0f, 0.0f, -145.0f },
	{ 0.0f, 0.0f, -145.001f },
} ;
/* and turns */
VEC3 rank_rot_tbl[] = {
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f },
	{ 30.0f, 0.0f, 0.0f },
	{ -35.0f, 0.0f, 0.0f },
} ;
/* each digit's place on the digits' texture */
Float rank_num_uv[] = {
	0.0f, 0.0f,
	0.109375f, 0.0f,
	0.21875f, 0.0f,
	-0.65625f, 0.109375f,
	-0.546875f, 0.109375f,
	-0.4375f, 0.109375f,
	-0.328125f, 0.109375f,
	-0.21875f, 0.109375f,
	-0.109375f, 0.109375f,
	0.0f, 0.109375f,
} ;
/* each letter of a name, as its cell on the letters' texture */
Sint8 rank_char_tbl[] = {
	32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55,
#ifdef CVS2_REV2
	56, 57, 13, 11, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 0, 30, 12, 5, 72, 61, 63, 68, 67, 31,
#else
	56, 57, 13, 11, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 0, 30, 12, 5, -1, 61, 63, 68, 67, 31,
#endif
} ;

static Sint8 rank_num[7] ;	/* the digits of the number set, the highest first, -1 none */

/*==============================================================*/
/*			The ranking's frame and title						*/
/*==============================================================*/
void Dm08_set( void )
{
	PLAYER_WORK *w ;
	RANK_DATA *rd ;
	RANK_OBJ *ot ;
	int side ;
	Sint32 i, n ;

	side = Sys->demo_no & 1 ;
#ifdef TARGET_DC
	if( !side ) rd = rank_data[Sys->rank_kind] ;
	else rd = rank_data[Sys->rank_kind + 3] ;
	ot = rank_obj_tbl ;
	n = 25 ;
#else
	if( !side ) rd = rank_data[Sys->battle_type] ;
	else rd = rank_data[Sys->battle_type + 3] ;
	ot = rank_obj_tbl ;
	if( !Sys->pass_open ) n = 23 ;
	else n = 25 ;
#endif
	for( i = 0 ; i < n ; i ++ , ot ++ ){
		w = Pull_work( 0, 5, 0 ) ;
		w->work_func = rank_obj_move ;
		w->disp_flag = 1 ;
		w->routine_3 = ot->obj ;
		w->obj_no = ot->obj ;
		w->obj = scene_head->obj[ot->obj] ;
		w->type = ot->pos ;
		w->sub_type = ot->rot ;
		w->sub_no = ot->kind ;
		w->obj_flag |= OBJ_POS | OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z ;
		w->pos = rank_pos_tbl[w->type] ;
		w->rot = rank_rot_tbl[w->sub_type] ;
		RANK_WK( w )->rd = rd ;
		w->routine_2 = side ;
	}
	sel_item00_set() ;
}

/*--------------------------------------------------------------*/
/*			A digit of the number set							*/
/*--------------------------------------------------------------*/
Sint8 rank_num_get( Sint8 no )
{
	return rank_num[no] ;
}

/*--------------------------------------------------------------*/
/*			A number set as its digits, with no leading zeros	*/
/*--------------------------------------------------------------*/
void rank_num_set( Sint32 num, Sint8 digits )
{
	Sint32 i ;
	Sint32 d ;
	Sint32 on ;
	Sint8 *p ;

	for( i = 0 ; i < digits ; i ++ ) rank_num[i] = -1 ;
	if( !num ){
		if( digits == 7 ){
			rank_num[0] = rank_num[1] = rank_num[2] = -1 ;
			rank_num[3] = 0 ;
			rank_num[4] = rank_num[5] = rank_num[6] = 0 ;
		} else rank_num[2] = 0 ;
		return ;
	}
	d = 1 ;
	for( i = 0 ; i < digits - 1 ; i ++ ) d *= 10 ;
	on = 0 ;
	p = rank_num ;
	for( i = 0 ; i < digits ; i ++ ){
		if( num >= d ){
			p[i] = num / d ;
			on = 1 ;
		} else if( on ) p[i] = 0 ;
		num %= d ;
		d /= 10 ;
	}
}

/*--------------------------------------------------------------*/
/*			A part of a line, after bw: it follows the line's	*/
/*			head lw													*/
/*--------------------------------------------------------------*/
static PLAYER_WORK *rank_pull_sub( PLAYER_WORK *lw, PLAYER_WORK *bw, Sint8 no, Uint16 obj, Sint8 kind )
{
	PLAYER_WORK *w ;

	w = Pull_work( bw, 5, 2 ) ;
	w->work_func = rank_obj_move ;
	w->disp_flag = 0 ;
	w->routine_3 = obj ;
	w->obj_no = obj ;
	w->obj = scene_head->obj[obj] ;
	w->type = bw->type ;
	if( no < 0 ) w->sub_type = 0xff ;
	else w->sub_type = no ;
	w->sub_no = kind ;
	w->base_mtx = &lw->obj_mtx ;
	w->master_w = lw ;
	w->obj_flag |= OBJ_BASE_MTX ;
	RANK_WK( w )->rd = RANK_WK( lw )->rd ;
	return w ;
}

/*==============================================================*/
/*			A line of the ranking: its name, and its score or	*/
/*			wins; the newest entry's again at its side			*/
/*==============================================================*/
void Set_rank_name( int no )
{
	PLAYER_WORK *lw ;
	PLAYER_WORK *w ;
	PLAYER_WORK *bw ;
	RANK_DATA *rd ;
	int side ;
	Sint32 i ;

	side = Sys->demo_no & 1 ;
#ifdef TARGET_DC
	if( !side ) rd = &rank_data[Sys->rank_kind][no - 1] ;
	else rd = &rank_data[Sys->rank_kind + 3][no - 1] ;
#else
	if( !side ) rd = &rank_data[Sys->battle_type][no - 1] ;
	else rd = &rank_data[Sys->battle_type + 3][no - 1] ;
#endif
	w = Pull_work( 0, 5, 0 ) ;
	w->work_func = rank_obj_move ;
	w->disp_flag = 0 ;
	w->routine_3 = 39 ;
	w->obj_no = w->routine_3 ;
	w->obj = scene_head->obj[w->routine_3] ;
	w->type = no ;
	w->sub_type = rank_char_tbl[rd->name[0]] ;
	w->sub_no = 4 ;
	w->obj_flag |= OBJ_POS | OBJ_ROT_X ;
	RANK_WK( w )->rd = rd ;
	lw = w ;
	for( i = 1 ; i < 3 ; i ++ ){
		bw = w ;
		w = Pull_work( bw, 5, 2 ) ;
		w->work_func = rank_obj_move ;
		w->disp_flag = 0 ;
		w->routine_3 = i + 39 ;
		w->obj_no = w->routine_3 ;
		w->obj = scene_head->obj[w->routine_3] ;
		w->type = no ;
		w->sub_type = rank_char_tbl[rd->name[i]] ;
		w->sub_no = 5 ;
		w->base_mtx = &lw->obj_mtx ;
		w->master_w = lw ;
		w->obj_flag |= OBJ_BASE_MTX ;
		RANK_WK( w )->rd = RANK_WK( lw )->rd ;
	}
	if( !side ){
		rank_num_set( rd->score, 7 ) ;
		w = rank_pull_sub( lw, w, rank_num[0], 42, 6 ) ;
		w = rank_pull_sub( lw, w, rank_num[1], 43, 6 ) ;
		w = rank_pull_sub( lw, w, rank_num[2], 44, 6 ) ;
		w = rank_pull_sub( lw, w, rank_num[3], 45, 6 ) ;
		w = rank_pull_sub( lw, w, rank_num[4], 47, 6 ) ;
		w = rank_pull_sub( lw, w, rank_num[5], 48, 6 ) ;
		w = rank_pull_sub( lw, w, rank_num[6], 49, 6 ) ;
		w = rank_pull_sub( lw, w, 0, 46, 7 ) ;
		if( rd->new_flag ){
			for( i = 0 ; i < 3 ; i ++ ) w = rank_pull_sub( lw, w, rank_char_tbl[rd->name[i]], i + 50, 11 ) ;
			w = rank_pull_sub( lw, w, rank_num[0], 53, 12 ) ;
			w = rank_pull_sub( lw, w, rank_num[1], 54, 12 ) ;
			w = rank_pull_sub( lw, w, rank_num[2], 55, 12 ) ;
			w = rank_pull_sub( lw, w, rank_num[3], 56, 12 ) ;
			w = rank_pull_sub( lw, w, rank_num[4], 58, 12 ) ;
			w = rank_pull_sub( lw, w, rank_num[5], 59, 12 ) ;
			w = rank_pull_sub( lw, w, rank_num[6], 60, 12 ) ;
			rank_pull_sub( lw, w, 0, 57, 13 ) ;
		}
	} else {
		rank_num_set( rd->win_cnt, 3 ) ;
		w = rank_pull_sub( lw, w, rank_num[0], 42, 6 ) ;
		w = rank_pull_sub( lw, w, rank_num[1], 43, 6 ) ;
		w = rank_pull_sub( lw, w, rank_num[2], 44, 6 ) ;
		if( rd->win_cnt > 1 ) w = rank_pull_sub( lw, w, 0, 80, 7 ) ;
		else w = rank_pull_sub( lw, w, 0, 61, 7 ) ;
		if( rd->new_flag ){
			for( i = 0 ; i < 3 ; i ++ ) w = rank_pull_sub( lw, w, rank_char_tbl[rd->name[i]], i + 50, 11 ) ;
			for( i = 0 ; i < 3 ; i ++ ) w = rank_pull_sub( lw, w, rank_num[i], i + 53, 12 ) ;
			if( rd->win_cnt > 1 ) rank_pull_sub( lw, w, 0, 81, 13 ) ;
			else rank_pull_sub( lw, w, 0, 62, 13 ) ;
		}
	}
}

/*==============================================================*/
/*			The faces of the members of the five lines from no,	*/
/*			and in the scores' ranking their marks				*/
/*==============================================================*/
void SetGroove( RANK_DATA *rd, int no )
{
	PLAYER_WORK *w ;
	RANK_DATA *r ;
	Sint32 mark ;
	Sint32 i ;

	rd = rd - ( 10 - no ) ;
	for( i = 0 ; i < 5 ; i ++ ){
		w = Pull_work( 0, 5, 1 ) ;
		w->work_func = rank_obj_move ;
		w->disp_flag = 0 ;
		w->sub_no = 8 ;
		w->type = rd[i].groove ;
		w->sub_type = i ;
		w->obj_no = w->type + 28 ;
		w->obj = scene_head->obj[w->type + 28] ;
		w->obj_flag |= OBJ_POS | OBJ_SCALE ;
	}
	if( !( Sys->demo_no & 1 ) ){
		for( i = 0 ; i < 5 ; i ++ ){
			r = &rd[i] ;
			if( !r->ending_flag ) continue ;
			mark = r->ending_flag ;
			if( mark & 0x7f ){
				set_groove_sub( r, 9, mark & 0x7f, i ) ;
				set_groove_sub( r, 10, mark & 0x7f, i ) ;
			}
			if( mark & 0x80 ){
				set_groove_sub( r, 9, mark, i ) ;
				set_groove_sub( r, 10, mark, i ) ;
			}
		}
	}
}

/*--------------------------------------------------------------*/
/*			A mark of line no's members							*/
/*--------------------------------------------------------------*/
static void set_groove_sub( RANK_DATA *rd, Sint8 kind, Sint8 mark, Sint8 no )
{
	PLAYER_WORK *w ;
	int obj_no ;

	w = Pull_work( 0, 5, 1 ) ;
	w->work_func = rank_obj_move ;
	w->disp_flag = 0 ;
	w->sub_no = kind ;
	w->sub_type = no ;
	mark ^= 3 ;
	w->obj_flag |= OBJ_POS | OBJ_SCALE ;
	if( mark & 0x80 ){
		w->dir = 0 ;
		if( ( mark & 0x7f ) != 3 ) w->dir = 1 ;
		mark = 4 ;
	}
	w->type = mark ;
	if( kind == 9 ){
		if( mark == 4 ){
			w->obj_no = 82 ;
			w->obj = scene_head->obj[82] ;
		} else {
			w->obj_no = mark + 35 ;
			obj_no = mark + 35 ;
			w->obj = scene_head->obj[obj_no] ;
		}
	} else {
		if( mark == 4 ){
			w->obj_no = 83 ;
			w->obj = scene_head->obj[83] ;
		} else {
			w->obj_no = 38 ;
			w->obj = scene_head->obj[38] ;
		}
	}
}

/*==============================================================*/
/*			A model of the ranking, run by its kind				*/
/*==============================================================*/
static void rank_obj_move( PLAYER_WORK *w )
{
	static void ( *rank_obj_jmp[] )( PLAYER_WORK *w ) = {
		dm08_id00, dm08_id01, rank_obj2, dm08_id03, dm08_id04, dm08_id05, dm08_id06, dm08_id07, dm08_id08,
		dm08_id09, dm08_id0a, dm08_id0b, dm08_id0c, dm08_id0d, dm08_id0e,
	} ;

	/* a model's bytes: sub_no its kind and routine (rank_obj_jmp); type its row of places or its line; sub_type its turns, its letter or its number; dir whether it is set off */
	rank_obj_jmp[w->sub_no]( w ) ;
}

/*==============================================================*/
/*			Kind 0: still										*/
/*==============================================================*/
static void dm08_id00( PLAYER_WORK *w )
{
	static void ( *rank_obj0_jmp[] )( PLAYER_WORK *w ) = { dm08_id00_init, dm08_id00_move, } ;

	rank_obj0_jmp[w->routine_0]( w ) ;
}

static void dm08_id00_init( PLAYER_WORK *w )
{
}

static void dm08_id00_move( PLAYER_WORK *w )
{
}

/*==============================================================*/
/*			Kind 1: the title, the wins' in their ranking		*/
/*==============================================================*/
static void dm08_id01( PLAYER_WORK *w )
{
	static void ( *rank_obj1_jmp[] )( PLAYER_WORK *w ) = { dm08_id01_init, dm08_id01_move, } ;

	rank_obj1_jmp[w->routine_0]( w ) ;
}

static void dm08_id01_init( PLAYER_WORK *w )
{
	w->routine_0 ++ ;
	if( w->routine_2 ) w->routine_3 = 79 ;
	w->obj_no = w->routine_3 ;
	w->obj = scene_head->obj[w->routine_3] ;
}

static void dm08_id01_move( PLAYER_WORK *w )
{
}

/*==============================================================*/
/*			Kind 2: a place's number; its texture rocks until	*/
/*			its line shows										*/
/*==============================================================*/
static void rank_obj2( PLAYER_WORK *w )
{
	static void ( *rank_obj2_jmp[] )( PLAYER_WORK *w ) = { dm08_id02_init, dm08_id02_move, } ;

	rank_obj2_jmp[w->routine_0]( w ) ;
}

static void dm08_id02_init( PLAYER_WORK *w )
{
	w->routine_0 ++ ;
	w->obj_flag &= ~( OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z ) ;
	w->obj_flag |= OBJ_UV_SCROLL ;
	w->spd.x = 0.00390625f ;
	w->spd.y = 0.00390625f ;
}

static void dm08_id02_move( PLAYER_WORK *w )
{
	Sint32 n ;

	n = Sys->timer6 + w->sub_type + 3 ;
	if( n <= 30 && n >= 1 && Sys->routine_2 ){
		w->scroll_u = ( n - 1 ) % 8 * 0.125f ;
		w->scroll_v = ( n - 1 ) / 8 * 0.125f ;
		w->obj_no = w->sub_type + 8 ;
		w->obj = scene_head->obj[w->sub_type + 8] ;
	} else {
		w->obj_no = w->sub_type + 3 ;
		w->obj = scene_head->obj[w->sub_type + 3] ;
		w->timer0 += 512 ;
		w->scroll_u = w->spd.x * nlSin( DEG_ANG( w->timer0 ) ) * 16.0f ;
		w->scroll_v = w->spd.y * nlCos( DEG_ANG( w->timer0 ) ) * 16.0f ;
	}
}

/*==============================================================*/
/*			Kind 3: a member's face in a line; the faces turn	*/
/*			over until the line shows							*/
/*==============================================================*/
static void dm08_id03( PLAYER_WORK *w )
{
	static void ( *rank_obj3_jmp[] )( PLAYER_WORK *w ) = { rank_obj3_0, rank_obj3_1, } ;

	rank_obj3_jmp[w->routine_0]( w ) ;
}

/*--------------------------------------------------------------*/
/*			The face of character no, from the faces' texture	*/
/*--------------------------------------------------------------*/
static void rank_uv_set( PLAYER_WORK *w, Sint8 no )
{
	w->scroll_u = no % 8 * 0.125f ;
	w->scroll_v = no / 8 * 0.125f ;
}

static void rank_obj3_0( PLAYER_WORK *w )
{
	w->routine_0 ++ ;
	w->disp_flag = 1 ;
	w->timer0 = 0 ;
	w->timer1 = 3 ;
	w->obj_flag &= ~( OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z ) ;
	w->obj_flag |= OBJ_UV_SCROLL ;
	rank_uv_set( w, 0 ) ;
	rank_obj3_1( w ) ;
}

static void rank_obj3_1( PLAYER_WORK *w )
{
	Sint32 n ;
	Sint8 no ;
	RANK_DATA *rd ;

	n = Sys->timer6 + w->sub_type + 3 ;
	if( !Sys->routine_2 ){
		w->obj_no = w->routine_3 + 51 ;
		w->obj = scene_head->obj[( Sint32 )( w->routine_3 + 51 )] ;
		w->rate_x += 512 ;
		w->scroll_u = nlSin( DEG_ANG( w->rate_x ) ) * 0.0625f ;
		w->scroll_v = nlCos( DEG_ANG( w->rate_x ) ) * 0.0625f ;
	} else {
		w->obj_no = w->routine_3 ;
		w->obj = scene_head->obj[w->routine_3] ;
		if( n <= 30 && n >= 1 ){
			rd = RANK_WK( w )->rd ;
			no = rd[n - 1].member[w->type] ;
			rank_uv_set( w, no ) ;
		}
		else {
			if( -- w->timer1 < 0 ){
				w->timer1 = 3 ;
				w->timer0 ++ ;
				if( w->timer0 > 47 ) w->timer0 = 0 ;
			}
			rank_uv_set( w, w->timer0 ) ;
		}
	}
}

/*==============================================================*/
/*			Kind 4: a line's head, its name's first letter; the	*/
/*			lines roll up, a step each 32 frames				*/
/*==============================================================*/
static void dm08_id04( PLAYER_WORK *w )
{
	static VEC3 rank_line_pos = { -0.75f, 0.0f, -100.0f } ;
	static Float rank_line_rot[] = { -11.1f, -5.55f, 0.0f, 5.55f, 11.1f, 16.65f, 22.2f, 27.75f, 33.3f } ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->pos = rank_line_pos ;
		w->rot.x = -16.65f ;
		w->spd.x = 0.1734375f ;
		w->timer0 = 32 ;
		w->timer1 = 0 ;
		if( w->sub_type & 0x80 ) w->disp_flag = 0 ;
		w->scroll_u = w->sub_type % 9 * 0.109375f ;
		w->scroll_v = w->sub_type / 9 * 0.109375f ;
		w->obj_flag |= OBJ_FADE | OBJ_UV_SCROLL ;
		w->col.r = 1.0f ;
		w->col.g = 0.784f ;
		w->col.b = 0.0f ;
	case 1:
		if( Sys->routine_2 > 0 ) break ;
		if( Sys->routine_2 < 0 && w->type < 6 ) break ;
		w->rot.x += w->spd.x ;
		if( -- w->timer0 > 0 ) break ;
		w->timer0 = 32 ;
		w->rot.x = rank_line_rot[w->timer1] ;
		w->timer1 ++ ;
		if( w->timer1 > 8 ) w->routine_0 = 2 ;
		break ;
	case 2:
		Push_work( w ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 5: a letter of a line's name					*/
/*==============================================================*/
static void dm08_id05( PLAYER_WORK *w )
{
	PLAYER_WORK *lw ;

	lw = w->master_w ;
#ifdef CVS2_REV2
	w->disp_flag = !( w->sub_type & 0x80 ) ;
#else
	if( w->sub_type & 0x80 ) w->disp_flag = 0 ;
	else w->disp_flag = lw->disp_flag ;
#endif
	w->obj_flag |= OBJ_FADE | OBJ_UV_SCROLL ;
	w->col = lw->col ;
	w->scroll_u = w->sub_type % 9 * 0.109375f ;
	w->scroll_v = w->sub_type / 9 * 0.109375f ;
	if( lw->routine_0 == 2 ) Push_work( w ) ;
}

/*==============================================================*/
/*			Kind 6: a digit of a line's score or wins			*/
/*==============================================================*/
static void dm08_id06( PLAYER_WORK *w )
{
	PLAYER_WORK *lw ;

	lw = w->master_w ;
	if( w->sub_type == 0xff ){
		Push_work( w ) ;
		return ;
	}
	w->disp_flag = RANK_SHOWN( lw ) ;
	w->obj_flag |= OBJ_UV_SCROLL ;
	w->scroll_u = rank_num_uv[w->sub_type * 2] ;
	w->scroll_v = rank_num_uv[w->sub_type * 2 + 1] ;
	if( lw->routine_0 == 2 ) Push_work( w ) ;
}

/*==============================================================*/
/*			Kind 7: the rest of a line							*/
/*==============================================================*/
static void dm08_id07( PLAYER_WORK *w )
{
	PLAYER_WORK *lw ;

	lw = w->master_w ;
	w->disp_flag = RANK_SHOWN( lw ) ;
	if( lw->routine_0 == 2 ) Push_work( w ) ;
}

/*==============================================================*/
/*			Kind 8: a member's face, opened out while the		*/
/*			ranking pauses										*/
/*==============================================================*/
static void dm08_id08( PLAYER_WORK *w )
{
	static VEC3 rank_member_pos[] = {
		{ -7.25f, 10.25f, -18.0f },
		{ -7.25f, 5.9f, -18.0f },
		{ -7.25f, 1.55f, -18.0f },
		{ -7.25f, -2.8f, -18.0f },
		{ -7.25f, -7.15f, -18.0f },
	} ;

	if( !Sys->routine_2 ){
		Push_work( w ) ;
		return ;
	}
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->scale.y = 0.0f ;
		w->scale.x = 1.0f ;
		w->scale.z = 1.0f ;
		w->pos = rank_member_pos[w->sub_type] ;
		w->spd.y = 0.125f ;
		w->timer0 = 8 ;
	case 1:
		w->scale.y += w->spd.y ;
		if( -- w->timer0 < 0 ){
			w->routine_0 ++ ;
			w->scale.y = 1.0f ;
		}
		break ;
	case 2:
		if( Sys->routine_2 ) break ;
		Push_work( w ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 9: a mark by a line's members					*/
/*==============================================================*/
static void dm08_id09( PLAYER_WORK *w )
{
	static VEC3 rank_mark_pos[] = {
		{ 0.0f, 0.0f, -40.0f },
		{ 0.0f, -9.25f, -40.0f },
		{ 0.0f, -18.5f, -40.0f },
		{ 0.0f, -27.75f, -40.0f },
		{ 0.0f, -37.0f, -40.0f },
	} ;

	if( !Sys->routine_2 ){
		Push_work( w ) ;
		return ;
	}
	if( !w->routine_0 ){
		w->disp_flag = 1 ;
		w->scale.y = 1.0f ;
		w->scale.x = 1.0f ;
		w->scale.z = 1.0f ;
		w->pos = rank_mark_pos[w->sub_type] ;
		if( w->dir ) w->pos.x += -4.0f ;
	}
}

/*==============================================================*/
/*			Kind 10: a mark's light, pulsing; the last kind		*/
/*			flashes												*/
/*==============================================================*/
static void dm08_id0a( PLAYER_WORK *w )
{
	static VEC3 rank_light_pos[] = {
		{ 17.275f, 19.25f, -39.999f },
		{ 17.275f, 10.0f, -39.999f },
		{ 17.275f, 0.75f, -39.999f },
		{ 17.275f, -8.5f, -39.999f },
		{ 17.275f, -17.75f, -39.999f },
	} ;
	static VEC3 rank_flash_pos[] = {
		{ 0.0f, 0.0f, -39.95f },
		{ 0.0f, -9.25f, -39.95f },
		{ 0.0f, -18.5f, -39.95f },
		{ 0.0f, -27.75f, -39.95f },
		{ 0.0f, -37.0f, -39.95f },
	} ;

	if( !Sys->routine_2 ){
		Push_work( w ) ;
		return ;
	}
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->scale.y = 1.0f ;
		w->scale.x = 1.0f ;
		w->scale.z = 1.0f ;
		w->pos = rank_light_pos[w->sub_type] ;
		w->timer0 = 16 ;
		w->obj_flag |= OBJ_FADE ;
		if( w->type == 4 ) w->pos = rank_flash_pos[w->sub_type] ;
		if( w->dir ) w->pos.x += -4.0f ;
		if( w->type == 1 ){
			w->acc.x = w->col.r = 1.0f ;
			w->acc.y = w->col.g = 0.168f ;
			w->acc.z = w->col.b = 0.0f ;
			w->rot.x = 0.025f ;
		} else if( w->type == 2 ){
			w->acc.x = w->col.r = 0.0f ;
			w->acc.y = w->col.g = 0.235f ;
			w->acc.z = w->col.b = 1.0f ;
			w->rot.x = 0.0125f ;
		} else if( w->type == 4 ){
			w->routine_0 = 3 ;
			w->acc.x = w->col.r = 1.0f ;
			w->acc.y = w->col.g = 1.0f ;
			w->acc.z = w->col.b = 1.0f ;
			w->timer0 = 4 ;
		}
		w->spd.x = w->acc.x / 16.0f ;
		w->spd.y = w->acc.y / 16.0f ;
		w->spd.z = w->acc.z / 16.0f ;
	case 1:
		w->scale.x += w->rot.x ;
		w->scale.y += w->rot.x ;
		w->scale.z += w->rot.x ;
		w->col.r += w->spd.x ;
		w->col.g += w->spd.y ;
		w->col.b += w->spd.z ;
		if( -- w->timer0 < 0 ){
			w->timer0 = 16 ;
			w->rot.x = -w->rot.x ;
			w->spd.x = -w->spd.x ;
			w->spd.y = -w->spd.y ;
			w->spd.z = -w->spd.z ;
		}
		break ;
	case 2:
		break ;
	case 3:
		if( w->timer0 & 2 ) w->disp_flag = 0 ;
		else w->disp_flag = 1 ;
		if( -- w->timer0 < 0 ){
			w->routine_0 = 4 ;
			w->timer0 = 64 ;
			w->disp_flag = 0 ;
		}
		break ;
	case 4:
		if( -- w->timer0 < 0 ){
			w->routine_0 = 3 ;
			w->timer0 = 4 ;
		}
		break ;
	}
}

/*==============================================================*/
/*			Kind 11: a letter of the newest entry's name,		*/
/*			flashing											*/
/*==============================================================*/
static void dm08_id0b( PLAYER_WORK *w )
{
	PLAYER_WORK *lw ;

	lw = w->master_w ;
	if( w->sub_type == 0xff ) w->disp_flag = 0 ;
	else w->disp_flag = RANK_SHOWN( lw ) ;
	if( !w->routine_0 ){
		w->routine_0 ++ ;
		w->obj_flag |= OBJ_FADE | OBJ_UV_SCROLL ;
		w->timer0 = 16 ;
		w->spd.x = -0.0625f ;
		w->col.r = w->col.g = w->col.b = 1.0f ;
	}
	w->col.r += w->spd.x ;
	w->col.g += w->spd.x ;
	w->col.b += w->spd.x ;
	if( -- w->timer0 < 0 ){
		w->timer0 = 16 ;
		w->spd.x = -w->spd.x ;
	}
	w->scroll_u = w->sub_type % 9 * 0.109375f ;
	w->scroll_v = w->sub_type / 9 * 0.109375f ;
	if( lw->routine_0 == 2 ) Push_work( w ) ;
}

/*==============================================================*/
/*			Kind 12: a digit of the newest entry's, flashing	*/
/*==============================================================*/
static void dm08_id0c( PLAYER_WORK *w )
{
	PLAYER_WORK *lw ;

	lw = w->master_w ;
	if( w->sub_type == 0xff ){
		Push_work( w ) ;
		return ;
	}
	if( w->sub_type == 0xff ) w->disp_flag = 0 ;
	else w->disp_flag = RANK_SHOWN( lw ) ;
	if( !w->routine_0 ){
		w->routine_0 ++ ;
		w->obj_flag |= OBJ_FADE | OBJ_UV_SCROLL ;
		w->timer0 = 16 ;
		w->spd.x = -0.0625f ;
		w->col.r = w->col.g = w->col.b = 1.0f ;
	}
	w->col.r += w->spd.x ;
	w->col.g += w->spd.x ;
	w->col.b += w->spd.x ;
	if( -- w->timer0 < 0 ){
		w->timer0 = 16 ;
		w->spd.x = -w->spd.x ;
	}
	w->scroll_u = rank_num_uv[w->sub_type * 2] ;
	w->scroll_v = rank_num_uv[w->sub_type * 2 + 1] ;
	if( lw->routine_0 == 2 ) Push_work( w ) ;
}

/*==============================================================*/
/*			Kind 13: the rest of the newest entry's, flashing	*/
/*==============================================================*/
static void dm08_id0d( PLAYER_WORK *w )
{
	PLAYER_WORK *lw ;

	lw = w->master_w ;
	w->disp_flag = RANK_SHOWN( lw ) ;
	if( !w->routine_0 ){
		w->routine_0 ++ ;
		w->obj_flag |= OBJ_FADE ;
		w->timer0 = 16 ;
		w->spd.x = -0.0625f ;
		w->col.r = w->col.g = w->col.b = 1.0f ;
	}
	w->col.r += w->spd.x ;
	w->col.g += w->spd.x ;
	w->col.b += w->spd.x ;
	if( -- w->timer0 < 0 ){
		w->timer0 = 16 ;
		w->spd.x = -w->spd.x ;
	}
	if( lw->routine_0 == 2 ) Push_work( w ) ;
}

/*==============================================================*/
/*			Kind 14: the match kind's name, and its plate		*/
/*==============================================================*/
static void dm08_id0e( PLAYER_WORK *w )
{
	static Uint8 rank_kind_obj[] = { 85, 87, 86, } ;
	static VEC3 rank_kind_pos[] = {
		{ 13.5f, 27.4f, -148.8f },
		{ 12.5f, 27.4f, -148.8f },
		{ 14.0f, 27.4f, -148.8f },
	} ;

	if( !w->routine_0 ){
		w->obj_flag &= ~( OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z ) ;
		w->routine_0 ++ ;
		if( !w->sub_type ){
			w->obj_flag |= OBJ_FADE ;
			w->col.r = 1.0f ;
			w->col.g = 0.165f ;
			w->col.b = 0.0f ;
		} else {
#ifdef TARGET_DC
			w->pos = rank_kind_pos[Sys->rank_kind] ;
			w->obj_no = rank_kind_obj[Sys->rank_kind] ;
			w->obj = scene_head->obj[rank_kind_obj[Sys->rank_kind]] ;
#else
			w->pos = rank_kind_pos[Sys->battle_type] ;
			w->obj_no = rank_kind_obj[Sys->battle_type] ;
			w->obj = scene_head->obj[rank_kind_obj[Sys->battle_type]] ;
#endif
		}
	}
}
