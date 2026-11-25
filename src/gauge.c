/* The fight's gauges of a side: the vitality bar and its red part, the guard bar and its warning,
   the frame's two lights, the marks of the team's members left, and the groove's power gauge with
   its parts, each a work of list 5 or 6. */
#include "system.h"
#include "work.h"
#include "player.h"

/* a part of a groove's power gauge: its routine, its kind, and its obj_flag */
typedef struct {
	Uint8	func_no ;
	Sint8	kind ;
	Uint16	flag ;
} GROOVE_PART ;

static void gauge_main( PLAYER_WORK *ew ) ;
static void vital_bar_main( PLAYER_WORK *ew, PLAYER_WORK *pl_w ) ;
static void gauge_icon_main( PLAYER_WORK *ew, PLAYER_WORK *pl_w ) ;
static void vital_red_main( PLAYER_WORK *ew, PLAYER_WORK *pl_w ) ;
static void guard_bar_main( PLAYER_WORK *ew, PLAYER_WORK *pl_w ) ;
static void guard_flash_main( PLAYER_WORK *ew, PLAYER_WORK *pl_w ) ;
static void team_mark_main( PLAYER_WORK *ew ) ;
static void groove_parts_set( PLAYER_WORK *gw, int groove ) ;
static void groove_gauge_main( PLAYER_WORK *ew ) ;
static void groove_obj_main( PLAYER_WORK *ew ) ;
static void c_level_main( PLAYER_WORK *ew ) ;
static void c_bar_main( PLAYER_WORK *ew ) ;
static void a_max_main( PLAYER_WORK *ew ) ;
static void a_bar_main( PLAYER_WORK *ew ) ;
static void p_max_main( PLAYER_WORK *ew ) ;
static void p_bar_main( PLAYER_WORK *ew ) ;
static void s_max_main( PLAYER_WORK *ew ) ;
static void s_bar_main( PLAYER_WORK *ew ) ;
static void n_stock_main( PLAYER_WORK *ew ) ;
static void n_bar_main( PLAYER_WORK *ew ) ;
static void k_rage_main( PLAYER_WORK *ew ) ;
static void k_bar_main( PLAYER_WORK *ew ) ;
static void groove_name_main( PLAYER_WORK *ew ) ;

static VEC3 gauge_one = { 1.0f, 1.0f, 1.0f } ;
static VEC3 gauge_zero = { 0.0f, 0.0f, 0.0f } ;

/* the frame's two lights' models, by side */
static Uint16 gauge_icon_no[4] = { 2, 12, 6, 16 } ;

/* each groove's models of its power gauge, by side */
static Uint16 groove_obj_no[6 * 2 * 4] = {
	0, 75, 79, 0, 0, 85, 89, 0,
	0, 95, 99, 0, 0, 102, 106, 0,
	0, 109, 112, 0, 0, 115, 118, 0,
	0, 121, 123, 0, 0, 127, 129, 0,
	0, 133, 135, 138, 0, 143, 145, 148,
	0, 153, 155, 0, 0, 165, 167, 0,
} ;

/****************************************************************/
/*			A side's gauges set									*/
/****************************************************************/
void gauge_set( PLAYER_WORK *pl_w )
{
	PLAYER_WORK *ew ;
	int i, j, k, n ;

	for( i = 0 ; i < 4 ; i ++ ){
		if( ( ew = work_get( 0, 5, 1 ) ) == 0 ) return ;
		ew->work_func = gauge_main ;
		ew->ef_w = pl_w ;
		ew->obj_flag |= OBJ_POS | OBJ_FADE ;
		/* a gauge part's bytes: sub_no its part and routine (gauge_main), type its side, sub_type its number among the side's */
		ew->sub_no = i ;
		ew->type = pl_w->pl_index ;
		ew->master_w = pl_w ;
		ew->scale = gauge_one ;
	}
	for( i = 0 ; i < 2 ; i ++ ){
		if( ( ew = work_get( 0, 5, 1 ) ) == 0 ) return ;
		ew->work_func = gauge_main ;
		ew->ef_w = pl_w ;
		ew->obj_flag |= OBJ_POS | OBJ_FADE ;
		ew->sub_no = 4 ;
		ew->type = pl_w->pl_index ;
		ew->sub_type = i ;
		ew->master_w = pl_w ;
		ew->scale = gauge_one ;
	}
	if( Sys->battle_type == BATTLE_SINGLE ) n = 1 ;
	else n = pl_w->team_cnt - pl_w->team_no ;
	for( j = 0, k = i = 0 ; j < n ; j ++, i += 2, k += 2 ){
		if( ( ew = work_get( 0, 5, 1 ) ) == 0 ) return ;
		ew->work_func = team_mark_main ;
		ew->obj_flag |= OBJ_POS ;
		ew->type = pl_w->pl_index ;
		ew->sub_no = 0 ;
		ew->disp_flag = 1 ;
		ew->obj_no = pl_w->pl_index * 6 + k + 50 ;
		ew->obj = scene_head->obj[( Sint16 )( pl_w->pl_index * 6 + k + 50 )] ;
		if( ( ew = work_get( 0, 5, 1 ) ) == 0 ) return ;
		ew->work_func = team_mark_main ;
		ew->obj_flag |= OBJ_POS ;
		ew->type = pl_w->pl_index ;
		ew->sub_no = 1 ;
		ew->disp_flag = 1 ;
		ew->obj_no = pl_w->pl_index * 6 + i + 51 ;
		ew->obj = scene_head->obj[( Sint16 )( pl_w->pl_index * 6 + i + 51 )] ;
	}
	if( ( ew = work_get( 0, 6, 1 ) ) == 0 ) return ;
	ew->work_func = groove_gauge_main ;
	ew->ef_w = pl_w ;
	ew->obj_flag |= OBJ_POS ;
	ew->sub_no = 0 ;
	ew->sub_type = ew->type = pl_w->pl_index ;
	ew->pl_type = pl_w->pl_type ;
	ew->routine_3 = pl_w->groove_type ;
}

/*--------------------------------------------------------------*/
/*			A gauge's model, by its kind (sub_no)				*/
/*--------------------------------------------------------------*/
static void gauge_main( PLAYER_WORK *ew )
{
	if( ew->sub_no == 0 ) vital_bar_main( ew, ew->master_w ) ;
	else if( ew->sub_no == 1 ) vital_red_main( ew, ew->master_w ) ;
	else if( ew->sub_no == 2 ) guard_bar_main( ew, ew->master_w ) ;
	else if( ew->sub_no == 3 ) guard_flash_main( ew, ew->master_w ) ;
	else gauge_icon_main( ew, ew->master_w ) ;
}

/*--------------------------------------------------------------*/
/*			The vitality bar, its texture moved by the			*/
/*			vitality and shaken as it falls; in the groove		*/
/*			that charges, flashing while the side is weak		*/
/*--------------------------------------------------------------*/
static void vital_bar_main( PLAYER_WORK *ew, PLAYER_WORK *pl_w )
{
	Float rate ;

	rate = ( Float )pl_w->vitality / pl_w->vital_max ;
	ew->scroll_v = 0.0f ;
	ew->scroll_u = ( 1.0f - rate ) * 0.5f ;
	switch( ew->routine_0 ){
	case 0 :
		ew->obj_no = ew->type * 4 ;
		ew->obj = scene_head->obj[ew->type * 4] ;
		ew->disp_flag = 1 ;
		ew->routine_0 ++ ;
		ew->obj_flag = OBJ_UV_SCROLL ;
		ew->scroll_v = 0.0f ;
		ew->timer0 = 0 ;
		ew->timer1 = 0 ;
		ew->timer2 = 0 ;
		break ;
	case 1 :
		if( rate <= 0.75f ) ew->scroll_v = -0.005f ;
		if( rate <= 0.5f ) ew->scroll_v = -0.01f ;
		if( rate <= 0.25f ) ew->scroll_v = -0.015f ;
		if( pl_w->groove_type != 3 ) break ;
		if( pl_w->vitality > pl_w->pinch_vital ) break ;
		ew->routine_0 ++ ;
	case 2 :
		if( pl_w->vitality > pl_w->pinch_vital ){
			if( rate <= 0.75f ) ew->scroll_v = -0.005f ;
			if( rate <= 0.5f ) ew->scroll_v = -0.01f ;
			if( rate <= 0.25f ) ew->scroll_v = -0.015f ;
			ew->routine_0 = 1 ;
			break ;
		}
		if( ew->timer1 & 1 ){
			if( -- ew->timer0 < 0 ){
				ew->timer0 = 0 ;
				ew->timer1 ^= 1 ;
			}
		} else {
			if( ++ ew->timer0 > 6 ){
				ew->timer0 = 6 ;
				ew->timer1 ^= 1 ;
			}
		}
		ew->scroll_v = -( ew->timer0 * 0.003f ) + 0.006f ;
		break ;
	}
}

/*--------------------------------------------------------------*/
/*			One of the frame's two lights (sub_type), flashing	*/
/*			from routine_0 2 on									*/
/*--------------------------------------------------------------*/
static void gauge_icon_main( PLAYER_WORK *ew, PLAYER_WORK *pl_w )
{
	switch( ew->routine_0 ){
	case 0 :
		ew->obj_no = gauge_icon_no[ew->type * 2 + ew->sub_type] ;
		if( 1 ) ew->obj = scene_head->obj[gauge_icon_no[ew->type * 2 + ew->sub_type]] ;
		else ew->obj = scene_head->obj[gauge_icon_no[ew->type * 2 + ew->sub_type]] ;	/* never run */
		ew->disp_flag = 1 ;
		ew->routine_0 ++ ;
		ew->scroll_u = 0.0f ;
		ew->scroll_v = 0.0f ;
		ew->timer0 = 0 ;
		ew->timer1 = 0 ;
		ew->col.r = 1.0f ;
		ew->col.g = 1.0f ;
		ew->col.b = 1.0f ;
		break ;
	case 1 :
		break ;
	case 2 :
		ew->routine_0 ++ ;
		ew->timer0 = 3 ;
		if( !( ew->timer1 & 1 ) ){
			ew->col.r = 1.0f ;
			ew->col.g = 0.1875f ;
			ew->col.b = 0.0f ;
		} else {
			ew->col.r = 1.0f ;
			ew->col.g = 1.0f ;
			ew->col.b = 1.0f ;
		}
	case 3 :
		if( -- ew->timer0 < 0 ){
			ew->routine_0 = 2 ;
			ew->timer1 ^= 1 ;
		}
		break ;
	}
}

/*--------------------------------------------------------------*/
/*			The vitality's red part, the damage it falls		*/
/*			behind by												*/
/*--------------------------------------------------------------*/
static void vital_red_main( PLAYER_WORK *ew, PLAYER_WORK *pl_w )
{
	if( !ew->routine_0 ){
		ew->obj_no = ew->type * 4 + 1 ;
		ew->obj = scene_head->obj[ew->type * 4 + 1] ;
		ew->disp_flag = 1 ;
		ew->routine_0 ++ ;
		ew->obj_flag = OBJ_UV_SCROLL ;
		ew->scroll_v = 0.0f ;
	}
	ew->scroll_u = ( 1.0f - ( Float )pl_w->vital_old / pl_w->vital_max ) * 0.5f ;
	if( pl_w->vital_old <= pl_w->vitality ){
		pl_w->vital_old = pl_w->vitality ;
		return ;
	}
	pl_w->vital_old -= 50 ;
}

/*--------------------------------------------------------------*/
/*			The guard bar									*/
/*--------------------------------------------------------------*/
static void guard_bar_main( PLAYER_WORK *ew, PLAYER_WORK *pl_w )
{
	Sint8 guard ;

	if( !ew->routine_0 ){
		ew->obj_no = ew->type * 4 + 10 ;
		ew->obj = scene_head->obj[ew->type * 4 + 10] ;
		ew->disp_flag = 1 ;
		ew->routine_0 ++ ;
		ew->obj_flag = OBJ_UV_SCROLL ;
		ew->scroll_v = 0.0f ;
	}
	guard = pl_w->guard_point ;
	if( guard < 0 ) guard = 0 ;
	ew->scroll_u = ( 1.0f - ( Float )guard / pl_w->guard_max ) * 0.5f ;
}

/*--------------------------------------------------------------*/
/*			The guard's warning, shown while the guard is low,	*/
/*			flashing											*/
/*--------------------------------------------------------------*/
static void guard_flash_main( PLAYER_WORK *ew, PLAYER_WORK *pl_w )
{
	VEC3 *col ;

	if( !ew->routine_0 ){
		ew->obj_no = ew->type * 4 + 11 ;
		ew->obj = scene_head->obj[ew->type * 4U + 11] ;
		ew->disp_flag = 0 ;
		ew->routine_0 ++ ;
		ew->col.r = 1.0f ;
		ew->col.g = 1.0f ;
		ew->col.b = 1.0f ;
	}
	if( pl_w->guard_point <= 16 ){
		ew->disp_flag = 1 ;
		if( !( Sys->vblank_cnt & 4 ) ) col = &gauge_one ;
		else col = &gauge_zero ;
		ew->col.r = col->x ;
		ew->col.b = col->y ;
		ew->col.g = col->z ;
	} else {
		ew->disp_flag = 0 ;
	}
}

/*--------------------------------------------------------------*/
/*			A mark of a team member left, as it is				*/
/*--------------------------------------------------------------*/
static void team_mark_main( PLAYER_WORK *ew )
{
}

/*--------------------------------------------------------------*/
/*			A groove's parts of its power gauge set				*/
/*--------------------------------------------------------------*/
static void groove_parts_set( PLAYER_WORK *gw, int groove )
{
	static GROOVE_PART c_parts[5] = {
		{ 0, 0, 0 }, { 0, 1, 0 }, { 1, 0, OBJ_POS | OBJ_SCALE }, { 1, 1, OBJ_POS | OBJ_SCALE }, { 1, 2, OBJ_POS | OBJ_SCALE },
	} ;
	static GROOVE_PART a_parts[2] = { { 2, 0, 0 }, { 3, 0, OBJ_POS | OBJ_SCALE } } ;
	static GROOVE_PART p_parts[2] = { { 4, 0, 0 }, { 5, 0, OBJ_POS | OBJ_SCALE } } ;
	static GROOVE_PART s_parts[2] = { { 6, 0, 0 }, { 7, 0, OBJ_POS | OBJ_SCALE } } ;
	static GROOVE_PART n_parts[10] = {
		{ 8, 0, 0 }, { 8, 1, 0 }, { 8, 2, 0 }, { 8, 3, 0 }, { 8, 4, 0 }, { 8, 5, 0 }, { 8, 6, 0 },
		{ 9, 0, OBJ_POS | OBJ_SCALE }, { 9, 1, OBJ_POS | OBJ_SCALE }, { 9, 2, OBJ_POS | OBJ_SCALE },
	} ;
	static GROOVE_PART k_parts[3] = { { 11, 0, 0x11 }, { 10, 0, 0 }, { 10, 1, 0 } } ;
	static GROOVE_PART *parts_tbl[6] = { c_parts, a_parts, p_parts, s_parts, n_parts, k_parts } ;
	static Uint8 parts_num[6] = { 5, 2, 2, 2, 10, 3 } ;
	static void ( *parts_jmp[12] )( PLAYER_WORK *ew ) = {
		c_level_main, c_bar_main, a_max_main, a_bar_main, p_max_main, p_bar_main,
		s_max_main, s_bar_main, n_stock_main, n_bar_main, k_rage_main, k_bar_main,
	} ;
	PLAYER_WORK *ew ;
	GROOVE_PART *p ;
	int i, n ;

	n = parts_num[groove] ;
	p = parts_tbl[groove] ;
	for( i = 0 ; i < n ; i ++, p ++ ){
		if( ( ew = work_get( 0, 6, 1 ) ) == 0 ) return ;
		ew->work_func = parts_jmp[p->func_no] ;
		ew->type = p->kind ;
		ew->sub_type = gw->sub_type ;
		ew->pl_type = gw->pl_type ;
		ew->routine_3 = gw->routine_3 ;
		ew->ef_w = gw->ef_w ;
		ew->obj_flag = p->flag ;
		ew->scale = gauge_one ;
	}
}

/*--------------------------------------------------------------*/
/*			The groove's power gauge: its frame's models, the	*/
/*			name, and the groove's parts						*/
/*--------------------------------------------------------------*/
static void groove_gauge_main( PLAYER_WORK *ew )
{
	PLAYER_WORK *pl_w, *w ;
	Uint16 *no ;
	int i ;

	pl_w = ew->ef_w ;
	switch( ew->routine_0 ){
	case 0 :
		if( pl_w->groove_type == -1 ) break ;
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		if( ( w = work_get( 0, 6, 1 ) ) == 0 ) break ;
		else {
			w->work_func = groove_name_main ;
			w->ef_w = pl_w ;
			no = &groove_obj_no[pl_w->pl_index * 4 + pl_w->groove_type * 8] ;
			for( i = 0 ; i < 4 ; i ++ ){
				if( *no != 0 ){
					if( ( w = work_get( 0, 6, 1 ) ) == 0 ) return ;
					w->work_func = groove_obj_main ;
					w->disp_flag = 1 ;
					w->sub_type = ew->sub_type ;
					w->pl_type = ew->pl_type ;
					w->routine_3 = ew->routine_3 ;
					w->ef_w = ew->ef_w ;
					w->obj_no = *no ;
					w->obj = scene_head->obj[*no] ;
				}
				no ++ ;
			}
			groove_parts_set( ew, pl_w->groove_type ) ;
			break ;
		}
	}
}

/*--------------------------------------------------------------*/
/*			A model of the power gauge's frame, as it is		*/
/*--------------------------------------------------------------*/
static void groove_obj_main( PLAYER_WORK *ew )
{
}

/*--------------------------------------------------------------*/
/*			The C groove's level: its mark from the first		*/
/*			level on (kind 0), and the level's digit (kind 1)	*/
/*--------------------------------------------------------------*/
static void c_level_main( PLAYER_WORK *ew )
{
	PLAYER_WORK *pl_w ;
	int lv ;

	pl_w = ew->ef_w ;
	if( !ew->type ){
		if( pl_w->gauge >= 56 ){
			ew->disp_flag = 1 ;
			lv = ew->sub_type ? 10 : 0 ;
			ew->obj_no = lv + 80 ;
			ew->obj = scene_head->obj[( Sint16 )( lv + 80 )] ;
		} else {
			ew->disp_flag = 0 ;
		}
	} else {
		lv = pl_w->gauge / 56 ;
		if( lv == 0 ){
			ew->disp_flag = 0 ;
		} else {
			ew->disp_flag = 1 ;
			lv += ew->sub_type ? 10 : 0 ;
			ew->obj_no = lv + 80 ;
			ew->obj = scene_head->obj[( Sint16 )( lv + 80 )] ;
		}
	}
}

/*--------------------------------------------------------------*/
/*			One of the C groove's three level bars (kind),		*/
/*			its light running while it is full					*/
/*--------------------------------------------------------------*/
static void c_bar_main( PLAYER_WORK *ew )
{
	static Float pos_x[3] = { -1.1519f, -3.8367f, -6.5186f } ;
	static Uint16 bar_min[3] = { 0, 56, 112 } ;
	PLAYER_WORK *pl_w ;
	Sint16 no ;

	pl_w = ew->ef_w ;
	if( ew->routine_0 == 0 ){
		ew->disp_flag = 1 ;
		ew->routine_0 = 1 ;
		ew->routine_1 = 0 ;
		ew->obj_flag |= OBJ_UV_SCROLL ;
	}
	no = ew->sub_type ? ew->type + 86 : ew->type + 76 ;
	ew->scale.x = ( pl_w->gauge - bar_min[ew->type] ) / 56.0f ;
	if( ew->scale.x >= 1.0f ) ew->scale.x = 1.0f ;
	else if( ew->scale.x < 0.0f ) ew->scale.x = 0.0f ;
	ew->obj_no = no ;
	ew->obj = scene_head->obj[no] ;
	ew->pos.x = pos_x[ew->type] ;
	if( ew->sub_type ) ew->pos.x = -ew->pos.x ;
	switch( ew->routine_1 ){
	case 0 :
		if( pl_w->gauge - bar_min[ew->type] - 56 >= 0 ){
			ew->routine_1 ++ ;
			ew->timer0 = 0 ;
			ew->scroll_u = 0.0f ;
			ew->scroll_v = 0.0f ;
		}
		break ;
	case 1 :
		if( pl_w->gauge - bar_min[ew->type] - 56 < 0 ){
			ew->routine_1 = 0 ;
			ew->scroll_u = 0.0f ;
			break ;
		}
		ew->scroll_u = ew->timer0 * 0.025f ;
		if( ++ ew->timer0 >= 40 ) ew->timer0 = 0 ;
		break ;
	}
}

/*--------------------------------------------------------------*/
/*			The A groove's mark while its gauge is full			*/
/*--------------------------------------------------------------*/
static void a_max_main( PLAYER_WORK *ew )
{
	PLAYER_WORK *pl_w ;
	int no ;

	pl_w = ew->ef_w ;
	if( ew->type ) return ;
	if( pl_w->gauge >= 144 ){
		ew->disp_flag = 1 ;
		no = ew->sub_type ? 7 : 0 ;
		ew->obj_no = no + 100 ;
		ew->obj = scene_head->obj[( Sint16 )( no + 100 )] ;
	} else {
		ew->disp_flag = 0 ;
	}
}

/*--------------------------------------------------------------*/
/*			The A groove's bar, flashing while it is full		*/
/*--------------------------------------------------------------*/
static void a_bar_main( PLAYER_WORK *ew )
{
	PLAYER_WORK *pl_w ;
	int no ;

	pl_w = ew->ef_w ;
	no = ew->sub_type ? 7 : 0 ;
	switch( ew->routine_0 ){
	case 0 :
		ew->disp_flag = 1 ;
		ew->routine_0 ++ ;
		ew->obj_flag |= OBJ_UV_SCROLL ;
		ew->scroll_u = 0.5f ;
		ew->scroll_v = 0.0f ;
		ew->obj_no = no + 96 ;
		ew->obj = scene_head->obj[( Sint16 )( no + 96 )] ;
		break ;
	case 1 :
		if( pl_w->gauge >= 144 ){
			ew->routine_0 ++ ;
			ew->scroll_u = 0.0f ;
			ew->timer0 = 0 ;
		} else {
			ew->scroll_u = ( 1.0f - pl_w->gauge / 144.0f ) * 0.5f ;
		}
		break ;
	case 2 :
		if( pl_w->gauge < 144 ){
			ew->obj_no = no + 96 ;
			ew->obj = scene_head->obj[( Sint16 )( no + 96 )] ;
			ew->routine_0 = 1 ;
			ew->scroll_u = 0.5f ;
			ew->scroll_v = 0.0f ;
		} else {
			ew->scroll_v = ( ew->timer0 / 5 & 1 ) * 0.004f ;
			if( ++ ew->timer0 >= 40 ) ew->timer0 = 0 ;
		}
		break ;
	}
}

/*--------------------------------------------------------------*/
/*			The P groove's mark while its gauge is full			*/
/*--------------------------------------------------------------*/
static void p_max_main( PLAYER_WORK *ew )
{
	PLAYER_WORK *pl_w ;
	int no ;

	pl_w = ew->ef_w ;
	if( pl_w->gauge >= 192 ){
		ew->disp_flag = 1 ;
		no = ew->sub_type ? 6 : 0 ;
		ew->obj_no = no + 113 ;
		ew->obj = scene_head->obj[( Sint16 )( no + 113 )] ;
	} else {
		ew->disp_flag = 0 ;
	}
}

/*--------------------------------------------------------------*/
/*			The P groove's bar, its light running while it is	*/
/*			full												*/
/*--------------------------------------------------------------*/
static void p_bar_main( PLAYER_WORK *ew )
{
	PLAYER_WORK *pl_w ;
	int no ;
	int no2 ;

	pl_w = ew->ef_w ;
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->disp_flag = 1 ;
		ew->obj_flag |= OBJ_UV_SCROLL ;
		ew->scroll_u = 0.5f ;
		ew->scroll_v = 0.0f ;
		no = ew->sub_type ? 116 : 110 ;
		ew->obj_no = no ;
		ew->obj = scene_head->obj[( Sint16 )no] ;
		break ;
	case 1 :
		if( pl_w->gauge >= 192 ){
			ew->routine_0 ++ ;
			ew->scroll_u = 0.0f ;
			ew->scroll_u = -0.005f ;
			ew->timer0 = 0 ;
			no = ew->sub_type ? 116 : 110 ;
			ew->obj_no = no2 = no + 1 ;
			ew->obj = scene_head->obj[no2] ;
		} else {
			ew->scroll_u = ( 1.0f - pl_w->gauge / 192.0f ) * 0.5f ;
		}
		break ;
	case 2 :
		if( pl_w->gauge < 192 ){
			ew->routine_0 = 0 ;
			ew->scroll_u = 0.5f ;
			ew->scroll_v = 0.0f ;
		} else {
			ew->scroll_u = ew->timer0 * 0.025f ;
			if( ++ ew->timer0 >= 40 ) ew->timer0 = 0 ;
		}
		break ;
	}
}

/*--------------------------------------------------------------*/
/*			The S groove's mark: lit while its gauge is at		*/
/*			its max												*/
/*--------------------------------------------------------------*/
static void s_max_main( PLAYER_WORK *ew )
{
	PLAYER_WORK *pl_w ;
	int n ;

	pl_w = ew->ef_w ;
	n = ew->sub_type ? 6 : 0 ;
	switch( ew->routine_0 ){
	case 0 :
		ew->disp_flag = 1 ;
	case 1 :
		if( pl_w->max_timer ){
			ew->obj_no = n + 125 ;
			ew->obj = scene_head->obj[( Sint16 )( n + 125 )] ;
			ew->routine_0 ++ ;
		} else {
			ew->obj_no = n + 124 ;
			ew->obj = scene_head->obj[( Sint16 )( n + 124 )] ;
		}
		break ;
	case 2 :
		if( !pl_w->max_timer ) ew->routine_0 = 1 ;
		break ;
	}
}

/*--------------------------------------------------------------*/
/*			The S groove's bar									*/
/*--------------------------------------------------------------*/
static void s_bar_main( PLAYER_WORK *ew )
{
	PLAYER_WORK *pl_w ;
	int no ;

	pl_w = ew->ef_w ;
	ew->disp_flag = 1 ;
	if( ew->sub_type ) no = 128 ;
	else no = 122 ;
	ew->scale.x = pl_w->gauge / 100.0f ;
	if( ew->scale.x >= 1.0f ) ew->scale.x = 1.0f ;
	else if( ew->scale.x < 0.0f ) ew->scale.x = 0.0f ;
	ew->obj_no = no ;
	ew->obj = scene_head->obj[no] ;
	ew->pos.x = -1.405f ;
	if( ew->sub_type ) ew->pos.x = -ew->pos.x ;
}

/*--------------------------------------------------------------*/
/*			The N groove's stocks: its mark while all three		*/
/*			are full (kind 0), and each stock's lamp, the first	*/
/*			row glowing and the second's swelling (kinds 1 to 6)	*/
/*--------------------------------------------------------------*/
static void n_stock_main( PLAYER_WORK *ew )
{
	static Float lamp_x[6] = { 0.0f, -0.51f, -1.02f, 2.748f, 3.258f, 3.768f } ;
	static Float lamp2_x[6] = { -1.3739f, -1.8839f, -2.3939f, 1.3741f, 1.8841f, 2.3941f } ;
	PLAYER_WORK *pl_w ;
	int ofs ;

	pl_w = ew->ef_w ;
	if( ew->type == 0 ){
		ew->disp_flag = 1 ;
		ofs = ew->sub_type ? 10 : 0 ;
		if( pl_w->gauge >= 216 ){
			ew->obj_no = ofs + 137 ;
			ew->obj = scene_head->obj[( Sint16 )( ofs + 137 )] ;
		} else {
			ew->obj_no = ofs + 136 ;
			ew->obj = scene_head->obj[( Sint16 )( ofs + 136 )] ;
		}
		return ;
	}
	if( ew->routine_0 == 0 ){
		if( pl_w->gauge / 72 < ( ew->type - 1 ) % 3 + 1 ){
			ew->disp_flag = 0 ;
			return ;
		}
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->obj_flag |= OBJ_POS ;
		ew->disp_flag = 1 ;
		if( ( ew->type - 1 ) / 3 == 0 ){
			ew->obj_flag |= OBJ_FADE ;
			ew->obj_no = 139 ;
			ew->obj = scene_head->obj[139] ;
			ew->pos.x = lamp_x[ew->sub_type * 3 + ( ew->type - 1 ) % 3] ;
			ew->col.r = 0.1875f ;
			ew->col.g = 0.0f ;
			ew->col.b = 0.0f ;
			ew->spd.x = 0.05078125f ;
			ew->spd.y = 0.01171875f ;
			ew->timer0 = 16 ;
		} else {
			ew->obj_no = 235 ;
			ew->obj = scene_head->obj[235] ;
			ew->pos.x = lamp2_x[ew->sub_type * 3 + ( ew->type - 1 ) % 3] ;
#ifdef TARGET_DC
			ew->pos.y = Sys->cable_type ? -6.2323f : -6.7323f ;	/* higher on a television */
#else
			ew->pos.y = -6.7323f ;
#endif
			ew->scale.x = 0.0f ;
			ew->scale.y = 0.0f ;
			ew->scale.z = 1.0f ;
			ew->obj_flag |= OBJ_SCALE | OBJ_FADE ;
			ew->col.r = 1.0f ;
			ew->col.g = 1.0f ;
			ew->col.b = 1.0f ;
			ew->timer1 = 12 ;
			ew->timer0 = 4 ;
			ew->spd.x = 1.0f / ew->timer0 ;
		}
		return ;
	}
	if( ( ew->type - 1 ) / 3 == 0 ){
		if( ew->routine_1 == 0 ){
			ew->col.r += ew->spd.x ;
			ew->col.g += ew->spd.y ;
			if( -- ew->timer0 < 0 ){
				ew->timer0 = 16 ;
				ew->routine_1 ^= 1 ;
				ew->col.r = 1.0f ;
				ew->col.g = 0.1875f ;
			}
		} else {
			ew->col.r -= ew->spd.x ;
			ew->col.g -= ew->spd.y ;
			if( -- ew->timer0 < 0 ){
				ew->timer0 = 16 ;
				ew->routine_1 ^= 1 ;
				ew->col.r = 0.1875f ;
				ew->col.g = 0.0f ;
			}
		}
	} else {
		switch( ew->routine_1 ){
		case 0 :
			if( -- ew->timer1 <= 0 ){
				ew->routine_1 ++ ;
				ew->timer0 = 4 ;
			}
			break ;
		case 1 :
			ew->scale.x += ew->spd.x ;
			ew->scale.y += ew->spd.x ;
			if( -- ew->timer0 < 0 ){
				ew->timer0 = 16 ;
				ew->routine_1 ++ ;
				ew->scale.x = 0.0f ;
				ew->scale.y = 0.0f ;
			}
			break ;
		case 2 :
			if( -- ew->timer0 < 0 ){
				ew->routine_1 = 0 ;
				ew->timer0 = 4 ;
				ew->timer1 = 12 ;
			}
			break ;
		}
	}
	if( pl_w->gauge / 72 < ( ew->type - 1 ) % 3 + 1 ){
		ew->routine_0 = 0 ;
		ew->disp_flag = 0 ;
	}
}

/*--------------------------------------------------------------*/
/*			The N groove's bars: the stock filling (kind 0),	*/
/*			the mark of its power-up (kind 1), and the bar of	*/
/*			the power-up's time left (kind 2)					*/
/*--------------------------------------------------------------*/
static void n_bar_main( PLAYER_WORK *ew )
{
	static Uint16 bar_min[3] = { 0, 48, 96 } ;	/* not used */
	PLAYER_WORK *pl_w ;
	Sint16 no ;
	int no2, k ;

	pl_w = ew->ef_w ;
	if( ew->type == 0 ){
		ew->disp_flag = 1 ;
		no = ew->sub_type ? 144 : 134 ;
		if( pl_w->gauge == 216 ){
			ew->scale.x = 1.0f ;
		} else {
			ew->scale.x = pl_w->gauge % 72 / 72.0f ;
			if( ew->scale.x >= 1.0f ) ew->scale.x = 1.0f ;
			else if( ew->scale.x < 0.0f ) ew->scale.x = 0.0f ;
		}
		ew->obj_no = no ;
		ew->obj = scene_head->obj[no] ;
		ew->pos.x = -2.8491f ;
		if( ew->sub_type ) ew->pos.x = -ew->pos.x ;
	} else if( ew->type == 1 ){
		ew->disp_flag = 0 ;
		if( pl_w->max_timer ){
			ew->disp_flag = 1 ;
			no = ew->sub_type ? 150 : 140 ;
			ew->obj_no = no ;
			ew->obj = scene_head->obj[no] ;
		}
	} else if( ew->routine_0 == 0 ){
		ew->disp_flag = 0 ;
		if( pl_w->max_timer == 0 ) return ;
		ew->routine_0 ++ ;
		ew->timer0 = pl_w->max_timer ;
		no2 = ew->sub_type ? 150 : 140 ;
		ew->obj_no = k = no2 + 1 ;
		ew->obj = scene_head->obj[k] ;
		ew->disp_flag = 1 ;
		ew->pos.x = -1.135f ;
		if( ew->sub_type ) ew->pos.x = -ew->pos.x ;
	} else {
		if( pl_w->max_timer ){
			ew->disp_flag = 1 ;
			ew->scale.x = ( Float )pl_w->max_timer / ew->timer0 ;
		} else {
			ew->routine_0 = 0 ;
		}
	}
}

/*--------------------------------------------------------------*/
/*			The K groove's rage: its mark swelling and			*/
/*			throbbing while the rage lasts (kind 0), and the	*/
/*			rage's flames (kind 1)								*/
/*--------------------------------------------------------------*/
static void k_rage_main( PLAYER_WORK *ew )
{
	PLAYER_WORK *pl_w ;
	int ofs, k ;

	pl_w = ew->ef_w ;
	if( !ew->type ){
		ofs = ew->sub_type ? 12 : 0 ;
		switch( ew->routine_0 ){
		case 0 :
			ew->disp_flag = 1 ;
			ew->obj_flag |= OBJ_POS | OBJ_SCALE ;
			ew->pos.x = 0.0f ;
			ew->pos.y = 0.0f ;
			ew->obj_no = ofs + 156 ;
			ew->obj = scene_head->obj[( Sint16 )( ofs + 156 )] ;	/* the number as obj_no holds it */
		case 1 :
			if( pl_w->max_timer == 0 ) break ;
			ew->routine_0 ++ ;
			ew->obj_no = k = ofs + 157 ;
			ew->obj = scene_head->obj[k] ;
			ew->pos.x = -7.98f ;
#ifdef TARGET_DC
			ew->pos.y = Sys->cable_type ? -6.63f : -7.13f ;	/* higher on a television */
#else
			ew->pos.y = -7.13f ;
#endif
			if( ew->sub_type ) ew->pos.x = -ew->pos.x ;
			ew->timer0 = 8 ;
			ew->spd.x = 0.14999998f / ew->timer0 ;
			ew->scale.x = 0.85f ;
			ew->scale.y = 0.85f ;
		case 2 :
			if( pl_w->max_timer ){
				if( ew->timer0 ){
					ew->timer0 -- ;
					ew->scale.x += ew->spd.x ;
					ew->scale.y += ew->spd.x ;
				} else {
					ew->routine_0 ++ ;
					ew->scale.x = ew->scale.y = 1.0f ;
					ew->timer0 = 60 ;
					ew->spd.x = 0.15f / ew->timer0 ;
				}
			} else {
				ew->scale.x = ew->scale.y = 1.0f ;
				ew->routine_0 = 1 ;
				ew->obj_no = ofs + 156 ;
				ew->obj = scene_head->obj[( Sint16 )( ofs + 156 )] ;
				ew->pos.x = 0.0f ;
				ew->pos.y = 0.0f ;
			}
			break ;
		case 3 :
			if( pl_w->max_timer ){
				ew->scale.x += ew->spd.x ;
				ew->scale.y += ew->spd.x ;
				if( -- ew->timer0 <= 0 ){
					ew->timer0 = 60 ;
					ew->spd.x = -ew->spd.x ;
				}
			} else {
				ew->scale.x = ew->scale.y = 1.0f ;
				ew->routine_0 = 1 ;
				ew->obj_no = ofs + 156 ;
				ew->obj = scene_head->obj[( Sint16 )( ofs + 156 )] ;
				ew->pos.x = 0.0f ;
				ew->pos.y = 0.0f ;
			}
			break ;
		}
	} else if( ew->routine_0 == 0 ){
		ew->disp_flag = 0 ;
		if( pl_w->max_timer == 0 ) return ;
		ew->disp_flag = 0 ;
		ew->routine_0 ++ ;
		ew->timer0 = 0 ;
		ew->timer1 = 0 ;
		ew->timer2 = 8 ;
		k = ew->sub_type ? 12 : 0 ;
		ew->obj_no = k + 158 ;
		ew->obj = scene_head->obj[( Sint16 )( k + 158 )] ;
		pl_gauge_se3_set( pl_w ) ;
	} else {
		if( pl_w->max_timer == 0 ){
			ew->routine_0 = 0 ;
			return ;
		}
		else if( !ew->timer2 ) ew->disp_flag = 1 ;
		else ew->timer2 -- ;
		ew->timer0 ++ ;
		ew->timer0 &= 3 ;
		if( ew->timer0 == 0 ){
			ew->timer1 = ew->timer1 + 1 ;
			ew->timer1 = ew->timer1 % 6 ;
			ofs = ew->sub_type ? 12 : 0 ;
			ew->obj_no = ew->timer1 + ofs + 158 ;
			ew->obj = scene_head->obj[ofs + 158 + ew->timer1] ;
		}
	}
}

/*--------------------------------------------------------------*/
/*			The K groove's bar: the rage gauge, and while the	*/
/*			rage lasts its time left							*/
/*--------------------------------------------------------------*/
static void k_bar_main( PLAYER_WORK *ew )
{
	PLAYER_WORK *pl_w ;
	int no ;

	pl_w = ew->ef_w ;
	ew->disp_flag = 1 ;
	if( ew->sub_type ) no = 166 ;
	else no = 154 ;
	if( !pl_w->max_timer ) ew->scale.x = pl_w->gauge / 72.0f ;
	else ew->scale.x = pl_w->max_timer / 1080.0f ;
	if( ew->scale.x >= 1.0f ) ew->scale.x = 1.0f ;
	else if( ew->scale.x < 0.0f ) ew->scale.x = 0.0f ;
	ew->obj_no = no ;
	ew->obj = scene_head->obj[( Sint16 )no] ;
	ew->pos.x = -1.1955f ;
	if( ew->sub_type ) ew->pos.x = -ew->pos.x ;
}

/*--------------------------------------------------------------*/
/*			The groove's name, by the groove and the side; a	*/
/*			name of its own for groove_no's 6 and 7				*/
/*--------------------------------------------------------------*/
static void groove_name_main( PLAYER_WORK *ew )
{
	static Uint16 name_no[6 * 2] = {
		74, 84, 94, 101, 108, 114, 120, 126, 132, 142, 152, 164,
	} ;
	static Float name_x[2 * 2] = { 0.0f, 5.1f, 0.0f, 5.15f } ;
	PLAYER_WORK *pl_w ;

	pl_w = ew->ef_w ;
	if( ew->routine_0 != 0 ) return ;
	ew->routine_0 ++ ;
	ew->disp_flag = 1 ;
	ew->obj_flag |= OBJ_POS ;
	if( pl_w->groove_type == -1 ){
		work_free( ew ) ;
		return ;
	}
	if( pl_w->groove_no == 6 || pl_w->groove_no == 7 ){
		ew->pos.x = name_x[( pl_w->groove_no - 6 ) * 2 + pl_w->pl_index] ;
		ew->obj_no = pl_w->groove_no + 91 ;
		ew->obj = scene_head->obj[pl_w->groove_no - 6 + 97] ;
	} else {
		ew->obj_no = name_no[pl_w->groove_type * 2 + pl_w->pl_index] ;
		ew->obj = scene_head->obj[name_no[pl_w->groove_type * 2 + pl_w->pl_index]] ;
	}
}
