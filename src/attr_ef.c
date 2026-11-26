/* The glow of a hit's element on the fighter it struck: fire, electricity and others, four pictures round
   the fighter at its frame's places, tinted by the element, till the element ends or the fighter falls. */
#include "player.h"

/* a picture's first frames while it glows and as it ends */
typedef struct ATTR_NO {
	Uint8	*loop ;
	Uint8	*end ;
} ATTR_NO ;

/* each element's pictures and its tint */
typedef struct ATTR_DATA {
	ATTR_NO	*no ;
	Uint32	col ;
} ATTR_DATA ;

/* its own work, over the fighter's fields from 090 */
typedef struct ATTR_WORK {
	Sint32	no ;	/* 000: the element */
	Sint32	loop ;	/* 004: the first frame while it glows */
	Sint32	end ;	/* 008: the first frame as it ends */
} ATTR_WORK ;
#define ATTR_WK( w )	( ( ATTR_WORK * )&( w )->rate_x )

static void attr_ef_main( PLAYER_WORK *ew ) ;
static int attr_ck( PLAYER_WORK *w ) ;
static void attr_0( PLAYER_WORK *ew ) ;
static void attr_1( PLAYER_WORK *ew ) ;
static void attr_2( PLAYER_WORK *ew ) ;
static void attr_3( PLAYER_WORK *ew ) ;
static void attr_col_reset( PLAYER_WORK *w ) ;
static void attr_pos( PLAYER_WORK *ew ) ;

static Uint8 attr_no[7] = { 64, 72, 48, 56, 88, 96, 104 } ;
static ATTR_NO attr_no0[4] = {
	{ &attr_no[0], &attr_no[1] }, { &attr_no[0], &attr_no[1] }, { &attr_no[2], &attr_no[3] }, { &attr_no[2], &attr_no[3] }
} ;
static ATTR_NO attr_no1[4] = {
	{ &attr_no[4], &attr_no[4] }, { &attr_no[4], &attr_no[4] }, { &attr_no[5], &attr_no[5] }, { &attr_no[6], &attr_no[6] }
} ;
static ATTR_DATA attr_data[5] = {
	{ attr_no0, 0xffff9f15 }, { attr_no0, 0xffff9f15 }, { attr_no0, 0xffe45aec }, { attr_no1, 0xffffffff },
	{ attr_no0, 0xff00ff00 }
} ;

/****************************************************************/
/*			The element's glow, once for each new element		*/
/****************************************************************/
void ef_fire_set( PLAYER_WORK *w, int no )
{
	PLAYER_WORK *ew ;
	int i ;

	if( attr_ck( w ) == -1 ) return ;
	for( i = 0 ; i < 4 ; i ++ ){
		if( ( ew = Pull_work( 0, 3, 0 ) ) == 0 ){
			attr_col_reset( w ) ;
			return ;
		}
		ew->work_func = attr_ef_main ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->obj_flag = OBJ_POS ;
		/* an effect's bytes: sub_no its number in the set, sub_type the model its loop starts at */
		ew->sub_no = i ;
		ew->unk_8d = 0 ;
		ATTR_WK( ew )->no = w->elem_disp ;
		ew->type = 0 ;
		ew->timer0 = 0 ;
		ew->timer1 = 0 ;
		ew->trnsl_src = 4 ;
		ew->trnsl_dst = 1 ;
		ew->prio = w->prio ;
		ew->sub_prio = -1 ;
	}
}

/*==============================================================*/
/*			-1 if the fighter already glows with this element	*/
/*==============================================================*/
static int attr_ck( PLAYER_WORK *w )
{
	if( w->elem_disp == 0 ){
		w->elem_disp = w->dm_elem ;
		return 0 ;
	} else if( w->elem_disp == w->dm_elem ) return -1 ;
	else {
		w->elem_disp = w->dm_elem ;
		return 0 ;
	}
}

/*==============================================================*/
/*			Its routines									*/
/*==============================================================*/
static void attr_ef_main( PLAYER_WORK *ew )
{
	static void ( *attr_tbl[4] )( PLAYER_WORK *ew ) = { attr_0, attr_1, attr_2, attr_3 } ;

	attr_tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			Its pictures and its tint							*/
/*==============================================================*/
static void attr_0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	ATTR_WK( ew )->loop = *attr_data[ATTR_WK( ew )->no].no[ew->sub_no].loop ;
	ATTR_WK( ew )->end = *attr_data[ATTR_WK( ew )->no].no[ew->sub_no].end ;
	ew->rl_flag = 0 ;
	attr_pos( ew ) ;
	ew->obj_flag |= OBJ_FADE ;
	ew->col.r = ( attr_data[ATTR_WK( ew )->no].col >> 16 & 0xff ) / 255.0f ;
	ew->col.g = ( attr_data[ATTR_WK( ew )->no].col >> 8 & 0xff ) / 255.0f ;
	ew->col.b = ( attr_data[ATTR_WK( ew )->no].col & 0xff ) / 255.0f ;
	ew->obj_flag |= OBJ_SCALE ;
	ew->scale.x = 4.0f ;
	ew->scale.y = 4.0f ;
	ew->scale.z = 4.0f ;
	ew->sub_type = ATTR_WK( ew )->loop ;
	ew->obj_no = ew->sub_type ;
	ew->obj = effect_head->obj[ew->sub_type] ;
	ew->prio = w->prio ;
	ew->disp_flag = 1 ;
}

/*==============================================================*/
/*			Round the fighter while the element lasts; as it	*/
/*			ends, its last frames							*/
/*==============================================================*/
static void attr_1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	Sint32 no ;

	if( w->routine_1 == 4 || w->routine_1 == 5 || w->routine_1 == 6 ){
		w->elem_disp = 0 ;
		attr_col_reset( w ) ;
		ew->disp_flag = 0 ;
		ew->routine_0 ++ ;
		return ;
	}
	if( w->dm_elem == 0 ){
		if( ATTR_WK( ew )->no != w->dm_elem ){
			w->elem_disp = w->dm_elem ;
			ATTR_WK( ew )->no = w->elem_disp ;
			attr_col_reset( w ) ;
		}
		attr_pos( ew ) ;
		no = ATTR_WK( ew )->end ;
		ew->obj_no = ( Uint8 )no + ew->timer1 ;
		ew->obj = effect_head->obj[( Uint8 )no + ew->timer1] ;
		ew->timer1 ++ ;
		if( ew->timer1 >= 8 ){
			ew->disp_flag = 0 ;
			ew->routine_0 += 1 ;
			return ;
		}
		return ;
	}
	if( w->elem_disp != ATTR_WK( ew )->no ){
		ew->disp_flag = 0 ;
		ew->routine_0 ++ ;
		return ;
	}
	ew->timer0 ++ ;
	if( ew->timer0 >= 8 ) ew->timer0 = 0 ;
	ew->prio = w->prio ;
	attr_pos( ew ) ;
	no = ATTR_WK( ew )->loop ;
	ew->obj_no = ( Uint8 )no + ew->timer0 ;
	ew->obj = effect_head->obj[( Uint8 )no + ew->timer0] ;
}

/*==============================================================*/
/*			The fighter's own colour back						*/
/*==============================================================*/
static void attr_col_reset( PLAYER_WORK *w )
{
	w->col.r = 1.0f ;
	w->col.g = 1.0f ;
	w->col.b = 1.0f ;
}

static void attr_2( PLAYER_WORK *ew )
{
	ew->disp_flag = 0 ;
	attr_3( ew ) ;
}

static void attr_3( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/*==============================================================*/
/*			At the fighter, by its frame's place for this		*/
/*			picture, turned with it							*/
/*==============================================================*/
static void attr_pos( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	Uint8 no = w->cg_adrs->ef_pos_no ;
	PL_DATA_HEAD *hd = ( PL_DATA_HEAD * )w->pl_adrs->data_adrs ;
	ATTR_SET *set = ( ATTR_SET * )( hd->ef_pos_tbl + w->pl_adrs->data_adrs ) ;
	Sint8 rl ;

	set += no ;
	ew->rl_flag = 0 ;
	if( w->rl_flag == 0 ) rl = 1 ;
	else rl = -1 ;
	ew->xyz = w->xyz ;
	ew->xyz.x.w.h += set->pos[ew->sub_no].x * rl ;
	ew->xyz.y.w.h += set->pos[ew->sub_no].y ;
}
