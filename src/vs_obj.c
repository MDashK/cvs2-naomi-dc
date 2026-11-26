/* The versus screen's models, run by their kinds: most move along their keys, some flash, flicker or
   throw lights. */
#include "system.h"
#include "nl.h"
#include "work.h"
#include "scr.h"
#include "player.h"
#include "select.h"
#include "vs.h"

/* the value a part t of the way from a to b */
#define VS_LERP( a, b, t )	( ( a ) + ( ( b ) - ( a ) ) * ( t ) )

/* a fight of one on each side: on the Dreamcast, always in survival, training and the replays */
#ifdef TARGET_DC
#define VS_SINGLE	( Sys->home_mode == HOME_SURVIVAL || Sys->home_mode == HOME_TRAINING || Sys->home_mode == HOME_REPLAY \
			|| ( Sys->home_mode == HOME_ARCADE && Sys->battle_type == BATTLE_SINGLE ) || ( Sys->home_mode == HOME_VERSUS && Sys->battle_type == BATTLE_SINGLE ) )
#else
#define VS_SINGLE	( Sys->battle_type == BATTLE_SINGLE )
#endif

static void vs_key_cnt( PLAYER_WORK *w, Sint16 *key ) ;
static void vs_key_get( PLAYER_WORK *w, Sint16 *key ) ;
static void vs_pos_set( PLAYER_WORK *w, Sint16 no ) ;
static void vs_pos_move( PLAYER_WORK *w ) ;
static void vs_rot_move( PLAYER_WORK *w ) ;
static void vs_scale_move( PLAYER_WORK *w ) ;
static void vs_fade_move( PLAYER_WORK *w ) ;
static void dm03_id00( PLAYER_WORK *w ) ;
static void dm03_id00_init( PLAYER_WORK *w ) ;
static void dm03_id00_move( PLAYER_WORK *w ) ;
static void dm03_id01( PLAYER_WORK *w ) ;
static void vs_obj1_0( PLAYER_WORK *w ) ;
static void vs_obj1_1( PLAYER_WORK *w ) ;
static void vs_obj2( PLAYER_WORK *w ) ;
static void dm03_id02_init( PLAYER_WORK *w ) ;
static void dm03_id02_move( PLAYER_WORK *w ) ;
static void vs_obj3( PLAYER_WORK *w ) ;
static void dm03_id03_init( PLAYER_WORK *w ) ;
static void dm03_id03_move( PLAYER_WORK *w ) ;
static void vs_obj4( PLAYER_WORK *w ) ;
static void vs_obj4_0( PLAYER_WORK *w ) ;
static void dm03_id04_move( PLAYER_WORK *w ) ;
static void dm03_id05( PLAYER_WORK *w ) ;
static void dm03_id05_init( PLAYER_WORK *w ) ;
static void dm03_id05_move( PLAYER_WORK *w ) ;
static void dm03_id06( PLAYER_WORK *w ) ;
static void vs_obj6_tex( PLAYER_WORK *w ) ;
static void dm03_id06_init( PLAYER_WORK *w ) ;
static void dm03_id06_move( PLAYER_WORK *w ) ;
static void dm03_id07( PLAYER_WORK *w ) ;
static void dm03_id07_init( PLAYER_WORK *w ) ;
static void dm03_id07_move( PLAYER_WORK *w ) ;
static void dm03_id08( PLAYER_WORK *w ) ;
static void dm03_id08_init( PLAYER_WORK *w ) ;
static void dm03_id08_move( PLAYER_WORK *w ) ;
static void vs_obj9( PLAYER_WORK *w ) ;
static void vs_obj9_0( PLAYER_WORK *w ) ;
static void vs_obj9_1( PLAYER_WORK *w ) ;
static void dm03_id0a( PLAYER_WORK *w ) ;
static void dm03_id0a_init( PLAYER_WORK *w ) ;
static void dm03_id0a_move( PLAYER_WORK *w ) ;
static void vs_obj11( PLAYER_WORK *w ) ;
static void dm03_id0b_init( PLAYER_WORK *w ) ;
static void dm03_id0b_move( PLAYER_WORK *w ) ;
static void vs_obj12( PLAYER_WORK *w ) ;
static void dm03_id0c_init( PLAYER_WORK *w ) ;
static void dm03_id0c_move( PLAYER_WORK *w ) ;
static void dm03_id0d( PLAYER_WORK *w ) ;
static void dm03_id0d_init( PLAYER_WORK *w ) ;
static void dm03_id0d_move( PLAYER_WORK *w ) ;
static void dm03_id0e( PLAYER_WORK *w ) ;
static void dm03_id0e_init( PLAYER_WORK *w ) ;
static void dm03_id0e_move( PLAYER_WORK *w ) ;
static void dm03_id0f( PLAYER_WORK *w ) ;
static void dm03_id0f_init( PLAYER_WORK *w ) ;
static void dm03_id0f_move( PLAYER_WORK *w ) ;
static void vs_obj16( PLAYER_WORK *w ) ;
static void vs_obj16_0( PLAYER_WORK *w ) ;
static void vs_obj16_1( PLAYER_WORK *w ) ;
static void vs_obj17( PLAYER_WORK *w ) ;
static void dm03_id11_move( PLAYER_WORK *w ) ;
static void vs_obj18( PLAYER_WORK *w ) ;
static void vs_obj18_0( PLAYER_WORK *w ) ;
static void vs_obj18_1( PLAYER_WORK *w ) ;

/*--------------------------------------------------------------*/
/*			A model's keys, counted								*/
/*--------------------------------------------------------------*/
static void vs_key_cnt( PLAYER_WORK *w, Sint16 *key )
{
	Sint32 i ;
	Sint32 n ;

	for( i = 0 ; ; i ++ ) if( key[i] == 0 || key[i] == -1 ) break ;
	n = i ;
	if( !i ) while( 1 ) ;		/* a model with no keys */
	VS_WK( w )->keys = n - 1 ;
}

/*--------------------------------------------------------------*/
/*			The key the screen's frame is in (dir), the			*/
/*			frames into it (timer0) and its length (timer1)		*/
/*--------------------------------------------------------------*/
static void vs_key_get( PLAYER_WORK *w, Sint16 *key )
{
	Sint32 i ;

	if( Sys->timer3 < key[0] ){
		w->timer1 = key[0] - VS_WK( w )->start ;
		w->timer0 = Sys->timer3 - VS_WK( w )->start ;
		w->dir = 0 ;
	} else {
		for( i = 0 ; i < VS_WK( w )->keys ; i ++ ){
			if( Sys->timer3 >= key[i] && Sys->timer3 < *( key + i + 1 ) ){
				w->timer0 = Sys->timer3 - key[i] ;
				w->timer1 = *( key + i + 1 ) - key[i] ;
				w->dir = i + 1 ;
				return ;
			}
		}
		w->dir = VS_WK( w )->keys ;
		w->timer1 = Sys->timer3 ;
		w->timer0 = Sys->timer3 ;
	}
}

/*--------------------------------------------------------------*/
/*			A model put at its key no							*/
/*--------------------------------------------------------------*/
static void vs_pos_set( PLAYER_WORK *w, Sint16 no )
{
	w->pos = vs_pos_tbl[w->type][no] ;
	if( w->sub_type != 0xff ) w->rot = vs_rot_tbl[w->sub_type][no] ;
	else {
		w->rot.x = 0.0f ;
		w->rot.y = 0.0f ;
		w->rot.z = 0.0f ;
	}
}

/*--------------------------------------------------------------*/
/*			A model's place between its keys					*/
/*--------------------------------------------------------------*/
static void vs_pos_move( PLAYER_WORK *w )
{
	VEC3 *now, *next ;
	Float t ;

	now = &vs_pos_tbl[w->type][w->dir] ;
	next = &vs_pos_tbl[w->type][w->dir + 1] ;
	t = ( Float )w->timer0 / w->timer1 ;
	w->pos.x = VS_LERP( now->x, next->x, t ) ;
	w->pos.y = VS_LERP( now->y, next->y, t ) ;
	w->pos.z = VS_LERP( now->z, next->z, t ) ;
}

/*--------------------------------------------------------------*/
/*			Its turn											*/
/*--------------------------------------------------------------*/
static void vs_rot_move( PLAYER_WORK *w )
{
	VEC3 *now, *next ;
	Float t ;

	if( w->sub_type != 0xff ){
		now = &vs_rot_tbl[w->sub_type][w->dir] ;
		next = &vs_rot_tbl[w->sub_type][w->dir + 1] ;
		t = ( Float )w->timer0 / w->timer1 ;
		w->rot.x = VS_LERP( now->x, next->x, t ) ;
		w->rot.y = VS_LERP( now->y, next->y, t ) ;
		w->rot.z = VS_LERP( now->z, next->z, t ) ;
	} else {
		w->rot.x = 0.0f ;
		w->rot.y = 0.0f ;
		w->rot.z = 0.0f ;
	}
}

/*--------------------------------------------------------------*/
/*			Its size											*/
/*--------------------------------------------------------------*/
static void vs_scale_move( PLAYER_WORK *w )
{
	VEC3 *now, *next ;
	Float t ;

	now = &vs_rot_tbl[w->sub_type][w->dir] ;
	next = &vs_rot_tbl[w->sub_type][w->dir + 1] ;
	t = ( Float )w->timer0 / w->timer1 ;
	w->scale.x = VS_LERP( now->x, next->x, t ) ;
	w->scale.y = VS_LERP( now->y, next->y, t ) ;
	w->scale.z = VS_LERP( now->z, next->z, t ) ;
}

/*--------------------------------------------------------------*/
/*			Its fade											*/
/*--------------------------------------------------------------*/
static void vs_fade_move( PLAYER_WORK *w )
{
	Float *now, *next ;
	Float t ;

	now = &vs_fade_tbl[VS_WK( w )->fade][w->dir] ;
	next = &vs_fade_tbl[VS_WK( w )->fade][w->dir + 1] ;
	t = ( Float )w->timer0 / w->timer1 ;
	w->col.a = VS_LERP( *now, *next, t ) ;
}

/*==============================================================*/
/*			A model of the screen, run by its kind				*/
/*==============================================================*/
void vs_obj_move( PLAYER_WORK *w )
{
	static void ( *vs_obj_jmp[] )( PLAYER_WORK *w ) = {
		dm03_id00, dm03_id01, vs_obj2, vs_obj3, vs_obj4, dm03_id05, dm03_id06, dm03_id07, dm03_id08, vs_obj9,
		dm03_id0a, vs_obj11, vs_obj12, dm03_id0d, dm03_id0e, dm03_id0f, vs_obj16, vs_obj17, vs_obj18,
	} ;

	vs_obj_jmp[w->sub_no]( w ) ;
}

/*==============================================================*/
/*			Kind 0: moved and turned along its keys				*/
/*==============================================================*/
static void dm03_id00( PLAYER_WORK *w )
{
	static void ( *vs_obj0_jmp[] )( PLAYER_WORK *w ) = { dm03_id00_init, dm03_id00_move, } ;

	vs_obj0_jmp[w->routine_0]( w ) ;
}
static void dm03_id00_init( PLAYER_WORK *w )
{
	if( Sys->timer3 < w->timer0 ) return ;
	if( VS_SINGLE && w->obj_no == 5 ){
		Push_work( w ) ;
		return ;
	}
	vs_key_cnt( w, VS_WK( w )->key ) ;
	w->disp_flag = 1 ;
	w->routine_0 ++ ;
	vs_key_get( w, VS_WK( w )->key ) ;
	vs_pos_move( w ) ;
	vs_rot_move( w ) ;
}

static void dm03_id00_move( PLAYER_WORK *w )
{
	Sint16 *key ;

	if( w->obj_no == 5 && Sys->timer3 > 175 ){
		Push_work( w ) ;
		return ;
	}
	vs_key_get( w, VS_WK( w )->key ) ;
	vs_pos_move( w ) ;
	vs_rot_move( w ) ;
	w->disp_flag = 1 ;
	if( w->timer0 == w->timer1 ){
		key = VS_WK( w )->key ;
		if( key[w->dir + 1] < 0 ) Push_work( w ) ;
	}
}

/*==============================================================*/
/*			Kind 1: a plate whose texture slides in, then		*/
/*			flickers											*/
/*==============================================================*/
static void dm03_id01( PLAYER_WORK *w )
{
	static void ( *vs_obj1_jmp[] )( PLAYER_WORK *w ) = { vs_obj1_0, vs_obj1_1, } ;

	vs_obj1_jmp[w->routine_0]( w ) ;
}
static void vs_obj1_0( PLAYER_WORK *w )
{
	if( Sys->timer3 < w->timer0 ) return ;
	if( VS_SINGLE ){
		Push_work( w ) ;
		return ;
	}
	w->disp_flag = 1 ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
	w->obj_flag &= ~( OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z ) ;
	w->obj_flag |= OBJ_UV_SCROLL ;
	w->timer0 = Sys->timer3 - 28 ;
	w->timer1 = 11 ;
	vs_obj1_1( w ) ;
}

static void vs_obj1_1( register PLAYER_WORK *w )
{
	Float t ;

	if( Sys->timer3 > 54 ){
		Push_work( w ) ;
		return ;
	}
	switch( w->routine_1 ){
	case 0:
		if( Sys->timer3 >= 39 ){
			w->routine_1 ++ ;
			w->scroll_v = 0.5f ;
		} else {
			w->timer0 = Sys->timer3 - 28 ;
			t = ( Float )w->timer0 / w->timer1 ;
			w->scroll_v = VS_LERP( 0.0f, 0.5f, t ) ;
		}
		break ;
	case 1:
		w->disp_flag = !( Sys->timer3 & 4 ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 2: put at its first key						*/
/*==============================================================*/
static void vs_obj2( PLAYER_WORK *w )
{
	static void ( *vs_obj2_jmp[] )( PLAYER_WORK *w ) = { dm03_id02_init, dm03_id02_move, } ;

	vs_obj2_jmp[w->routine_0]( w ) ;
}
static void dm03_id02_init( PLAYER_WORK *w )
{
	if( Sys->timer3 < w->timer0 ) return ;
	if( VS_SINGLE ){
		if( w->obj_no == 7 || w->obj_no == 8 || w->obj_no == 103 || w->obj_no == 104 ){
			Push_work( w ) ;
			return ;
		}
	}
	w->disp_flag = 1 ;
	w->routine_0 ++ ;
	vs_pos_set( w, 0 ) ;
}

static void dm03_id02_move( PLAYER_WORK *w )
{
	if( ( w->obj_no == 7 || w->obj_no == 8 || w->obj_no == 103 || w->obj_no == 104 ) && Sys->timer3 > 175 )
		Push_work( w ) ;
}

/*==============================================================*/
/*			Kind 3: moved and sized along its keys				*/
/*==============================================================*/
static void vs_obj3( PLAYER_WORK *w )
{
	static void ( *vs_obj3_jmp[] )( PLAYER_WORK *w ) = { dm03_id03_init, dm03_id03_move, } ;

	vs_obj3_jmp[w->routine_0]( w ) ;
}
static void dm03_id03_init( PLAYER_WORK *w )
{
	if( Sys->timer3 < w->timer0 ) return ;
	vs_key_cnt( w, VS_WK( w )->key ) ;
	w->disp_flag = 1 ;
	w->routine_0 ++ ;
	w->obj_flag &= ~( OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z ) ;
	w->obj_flag |= OBJ_SCALE ;
	vs_key_get( w, VS_WK( w )->key ) ;
	vs_pos_move( w ) ;
	vs_scale_move( w ) ;
}

static void dm03_id03_move( PLAYER_WORK *w )
{
	Sint16 *key ;

	vs_key_get( w, VS_WK( w )->key ) ;
	vs_pos_move( w ) ;
	vs_scale_move( w ) ;
	w->disp_flag = 1 ;
	if( w->timer0 == w->timer1 ){
		key = VS_WK( w )->key ;
		if( key[w->dir + 1] < 0 ) Push_work( w ) ;
	}
}

/*==============================================================*/
/*			Kind 4: moved, sized and faded along its keys		*/
/*==============================================================*/
static void vs_obj4( PLAYER_WORK *w )
{
	static void ( *vs_obj4_jmp[] )( PLAYER_WORK *w ) = { vs_obj4_0, dm03_id04_move, } ;

	vs_obj4_jmp[w->routine_0]( w ) ;
}
static void vs_obj4_0( PLAYER_WORK *w )
{
	if( Sys->timer3 < w->timer0 ) return ;
	vs_key_cnt( w, VS_WK( w )->key ) ;
	w->disp_flag = 1 ;
	w->routine_0 ++ ;
	w->obj_flag &= ~( OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z ) ;
	w->obj_flag |= OBJ_SCALE | OBJ_TRNSL ;
	vs_key_get( w, VS_WK( w )->key ) ;
	vs_pos_move( w ) ;
	vs_scale_move( w ) ;
	vs_fade_move( w ) ;
}

static void dm03_id04_move( PLAYER_WORK *w )
{
	Sint16 *key ;

	vs_key_get( w, VS_WK( w )->key ) ;
	vs_pos_move( w ) ;
	vs_scale_move( w ) ;
	vs_fade_move( w ) ;
	w->disp_flag = 1 ;
	if( w->timer0 == w->timer1 ){
		key = VS_WK( w )->key ;
		if( key[w->dir + 1] < 0 ) Push_work( w ) ;
	}
}

/*==============================================================*/
/*			Kind 5: the stage's name, faded along its keys		*/
/*==============================================================*/
static void dm03_id05( PLAYER_WORK *w )
{
	static void ( *vs_obj5_jmp[] )( PLAYER_WORK *w ) = { dm03_id05_init, dm03_id05_move, } ;

	vs_obj5_jmp[w->routine_0]( w ) ;
}
static void dm03_id05_init( PLAYER_WORK *w )
{
	static Uint16 vs_stage_name[] = {
		78, 78, 82, 80, 80, 80, 84, 78, 78, 78, 78,
#ifdef CVS2_REV2
		79, 79, 83, 81, 81, 86, 85, 79, 79, 79, 79,
#else
		79, 79, 83, 81, 81, 86, 85, 79, 79, 79, 78,
#endif
	} ;
	Uint16 no ;

	if( Sys->timer3 < w->timer0 ) return ;
	vs_key_cnt( w, VS_WK( w )->key ) ;
	w->disp_flag = 1 ;
	w->routine_0 ++ ;
	w->obj_flag &= ~( OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z ) ;
	w->obj_flag |= OBJ_TRNSL ;
	VS_WK( w )->fade = w->sub_type ;
	no = w->routine_3 - 78 ;
	w->pos.z = -15.001f ;
	w->obj_no = vs_stage_name[no * 11 + stage_no] ;
	w->obj = scene_head->obj[vs_stage_name[no * 11 + stage_no]] ;
	vs_key_get( w, VS_WK( w )->key ) ;
	vs_fade_move( w ) ;
}

static void dm03_id05_move( PLAYER_WORK *w )
{
	Sint16 *key ;

	vs_key_get( w, VS_WK( w )->key ) ;
	vs_fade_move( w ) ;
	w->disp_flag = 1 ;
	if( w->timer0 == w->timer1 ){
		key = VS_WK( w )->key ;
		if( key[w->dir + 1] < 0 ) Push_work( w ) ;
	}
}

/*==============================================================*/
/*			Kind 6: the stage's picture, moved and faded along	*/
/*			its keys, its texture swaying before it comes		*/
/*==============================================================*/
static void dm03_id06( PLAYER_WORK *w )
{
	static void ( *vs_obj6_jmp[] )( PLAYER_WORK *w ) = { dm03_id06_init, dm03_id06_move, } ;

	vs_obj6_jmp[w->routine_0]( w ) ;
}
/*--------------------------------------------------------------*/
/*			The picture's texture: swaying at its first key,	*/
/*			then the stage's own								*/
/*--------------------------------------------------------------*/
static void vs_obj6_tex( PLAYER_WORK *w )
{
	static Float vs_obj6_u[] = { 0.0f, 0.0f, 0.1875f, 0.1875f } ;
	Float *now, *next ;
	Float t ;

	now = &vs_obj6_u[w->dir] ;
	next = &vs_obj6_u[w->dir + 1] ;
	if( !w->dir ){
		w->rate_x += 0x200 ;
		w->scroll_u = nlSin( DEG_ANG( w->rate_x ) ) * 0.0625f ;
		w->scroll_v = 0.6640625f ;
		w->obj_no = 98 ;
		w->obj = scene_head->obj[98] ;
	} else {
		t = ( Float )w->timer0 / w->timer1 ;
		w->scroll_u = VS_LERP( *now, *next, t ) ;
		w->scroll_v = stage_no % 3 * 0.33203125f ;
		w->obj_no = stage_no / 3 + 95 ;
		w->obj = scene_head->obj[stage_no / 3 + 95] ;
	}
}

static void dm03_id06_init( PLAYER_WORK *w )
{
	if( Sys->timer3 < w->timer0 ) return ;
	vs_key_cnt( w, VS_WK( w )->key ) ;
	w->disp_flag = 1 ;
	w->routine_0 ++ ;
	w->obj_flag &= ~( OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z ) ;
	w->obj_flag |= OBJ_SCALE | OBJ_TRNSL | OBJ_UV_SCROLL ;
	VS_WK( w )->fade = 1 ;
	w->rate_x = 0 ;
	vs_key_get( w, VS_WK( w )->key ) ;
	vs_pos_move( w ) ;
	vs_fade_move( w ) ;
	vs_obj6_tex( w ) ;
}

static void dm03_id06_move( PLAYER_WORK *w )
{
	Sint16 *key ;
	Sint16 rot ;

	vs_key_get( w, VS_WK( w )->key ) ;
	vs_pos_move( w ) ;
	vs_fade_move( w ) ;
	vs_obj6_tex( w ) ;
	rot = w->sub_type ;
	w->sub_type = 11 ;
	vs_scale_move( w ) ;
	w->sub_type = rot ;
	w->disp_flag = 1 ;
	if( w->timer0 == w->timer1 ){
		key = VS_WK( w )->key ;
		if( key[w->dir + 1] < 0 ) Push_work( w ) ;
	}
}

/*==============================================================*/
/*			Kind 7: moved and faded along its keys				*/
/*==============================================================*/
static void dm03_id07( PLAYER_WORK *w )
{
	static void ( *vs_obj7_jmp[] )( PLAYER_WORK *w ) = { dm03_id07_init, dm03_id07_move, } ;

	vs_obj7_jmp[w->routine_0]( w ) ;
}
static void dm03_id07_init( PLAYER_WORK *w )
{
	if( Sys->timer3 < w->timer0 ) return ;
	vs_key_cnt( w, VS_WK( w )->key ) ;
	w->disp_flag = 1 ;
	w->routine_0 ++ ;
	w->obj_flag &= ~( OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z ) ;
	w->obj_flag |= OBJ_TRNSL ;
	VS_WK( w )->fade = w->sub_type ;
	vs_key_get( w, VS_WK( w )->key ) ;
	vs_pos_move( w ) ;
	vs_fade_move( w ) ;
}

static void dm03_id07_move( PLAYER_WORK *w )
{
	Sint16 *key ;

	vs_key_get( w, VS_WK( w )->key ) ;
	vs_pos_move( w ) ;
	vs_fade_move( w ) ;
	w->disp_flag = 1 ;
	if( w->timer0 == w->timer1 ){
		key = VS_WK( w )->key ;
		if( key[w->dir + 1] < 0 ) Push_work( w ) ;
	}
}

/*==============================================================*/
/*			Kind 8: turned and sized along its keys in its		*/
/*			place												*/
/*==============================================================*/
static void dm03_id08( PLAYER_WORK *w )
{
	static void ( *vs_obj8_jmp[] )( PLAYER_WORK *w ) = { dm03_id08_init, dm03_id08_move, } ;

	vs_obj8_jmp[w->routine_0]( w ) ;
}
static void dm03_id08_init( PLAYER_WORK *w )
{
	static VEC3 vs_obj8_pos[] = {
		{ 2.477f, -1.591f, -7.0f },
		{ 3.114f, -2.227f, -7.0f },
		{ 3.75f, -2.864f, -7.0f },
		{ 4.386f, -3.5f, -7.0f },
		{ 5.023f, -4.136f, -7.0f },
		{ 5.654f, -4.768f, -7.0f },
	} ;
	Sint16 rot ;

	if( Sys->timer3 < w->timer0 ) return ;
	vs_key_cnt( w, VS_WK( w )->key ) ;
	w->disp_flag = 1 ;
	w->routine_0 ++ ;
	w->obj_flag |= OBJ_SCALE ;
	w->pos = vs_obj8_pos[w->type] ;
	vs_key_get( w, VS_WK( w )->key ) ;
	vs_rot_move( w ) ;
	rot = w->sub_type ;
	w->sub_type = 7 ;
	vs_scale_move( w ) ;
	w->sub_type = rot ;
}

static void dm03_id08_move( PLAYER_WORK *w )
{
	Sint16 *key ;
	Sint16 rot ;

	vs_key_get( w, VS_WK( w )->key ) ;
	vs_rot_move( w ) ;
	rot = w->sub_type ;
	w->sub_type = 7 ;
	vs_scale_move( w ) ;
	w->sub_type = rot ;
	w->disp_flag = 1 ;
	if( w->timer0 == w->timer1 ){
		key = VS_WK( w )->key ;
		if( key[w->dir + 1] < 0 ) Push_work( w ) ;
	}
}

/*==============================================================*/
/*			Kind 9: the stage's mark, by stage_no				*/
/*==============================================================*/
static void vs_obj9( PLAYER_WORK *w )
{
	static void ( *vs_obj9_jmp[] )( PLAYER_WORK *w ) = { vs_obj9_0, vs_obj9_1, } ;

	vs_obj9_jmp[w->routine_0]( w ) ;
}
static void vs_obj9_0( PLAYER_WORK *w )
{
	static Uint8 vs_stage_mark[] = { 43, 44, 45, 46, 47, 48, 49, 50, 50, 50, 50 } ;

	if( Sys->timer3 < w->timer0 ) return ;
	w->disp_flag = 1 ;
	w->routine_0 ++ ;
	w->obj_flag &= ~( OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z ) ;
	w->obj_no = vs_stage_mark[stage_no] ;
	w->obj = scene_head->obj[vs_stage_mark[stage_no]] ;
	vs_obj9_1( w ) ;
}

static void vs_obj9_1( PLAYER_WORK *w )
{
	if( Sys->timer3 >= 330 ) Push_work( w ) ;
}

/*==============================================================*/
/*			Kind 10: a light that slides and slows, throwing	*/
/*			sparks, then fades									*/
/*==============================================================*/
static void dm03_id0a( PLAYER_WORK *w )
{
	static void ( *vs_obj10_jmp[] )( PLAYER_WORK *w ) = { dm03_id0a_init, dm03_id0a_move, } ;

	vs_obj10_jmp[w->routine_0]( w ) ;
}
static void dm03_id0a_init( PLAYER_WORK *w )
{
	Sint16 sum ;

	if( Sys->timer3 < w->timer0 ) return ;
	w->disp_flag = 1 ;
	w->routine_0 ++ ;
	w->obj_flag &= ~( OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z ) ;
	w->obj_flag |= OBJ_FADE | OBJ_UV_SCROLL ;
	w->col.r = 1.0f ;
	w->col.g = 1.0f ;
	w->col.b = 1.0f ;
	w->timer1 = 10 ;
	w->timer0 = Sys->timer3 - 240 ;
	if( w->dir ){
		w->pos.x = w->pos.y = 0.0f ;
		w->pos.z = 1.25f ;
		w->timer0 = 5 ;
	} else w->timer0 = 10 ;
	sum = w->timer0 + w->timer0 * ( w->timer0 - 1 ) / 2 ;
	w->acc.x = 0.5f / sum ;
	w->spd.x = w->acc.x * w->timer0 ;
	w->acc.x = -w->acc.x ;
	dm03_id0a_move( w ) ;
}

static void dm03_id0a_move( PLAYER_WORK *w )
{
	switch( w->routine_1 ){
	case 0:
		if( -- w->timer1 <= 0 ){
			w->routine_1 ++ ;
			w->timer0 = 10 ;
			return ;
		}
		sel_spark_set( w ) ;
		w->scroll_v = w->scroll_v - w->spd.x ;
		w->spd.x = w->spd.x + w->acc.x ;
		break ;
	case 1:
		if( -- w->timer0 < 0 ){
			Push_work( w ) ;
			return ;
		}
		w->col.g = w->col.b = w->col.r = w->timer0 * 0.1f ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 11: a model played through its frames, with	*/
/*			a sound												*/
/*==============================================================*/
static void vs_obj11( PLAYER_WORK *w )
{
	static void ( *vs_obj11_jmp[] )( PLAYER_WORK *w ) = { dm03_id0b_init, dm03_id0b_move, } ;

	vs_obj11_jmp[w->routine_0]( w ) ;
}
static void dm03_id0b_init( PLAYER_WORK *w )
{
	if( Sys->timer3 < w->timer0 ) return ;
	w->disp_flag = 1 ;
	w->routine_0 ++ ;
	w->obj_flag &= ~( OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z ) ;
	w->timer0 = 1 ;
	CpSnd_cm_sd_Req( 81, 8 ) ;
	dm03_id0b_move( w ) ;
}

static void dm03_id0b_move( PLAYER_WORK *w )
{
	if( Sys->timer3 >= 175 ){
		Push_work( w ) ;
		return ;
	}
	if( w->timer0 > 19 ){
		w->obj_no = ( Uint8 )w->routine_3 ;
		w->obj = scene_head->obj[( Uint8 )w->routine_3] ;
	} else {
		w->obj_no = ( Uint8 )w->routine_3 + w->timer0 ;
		w->obj = scene_head->obj[( Uint8 )w->routine_3 + w->timer0] ;
		w->timer0 ++ ;
	}
}

/*==============================================================*/
/*			Kind 12: a member's frame, moved, turned and sized	*/
/*			along its keys, its model by the team's members		*/
/*==============================================================*/
static void vs_obj12( PLAYER_WORK *w )
{
	static void ( *vs_obj12_jmp[] )( PLAYER_WORK *w ) = { dm03_id0c_init, dm03_id0c_move, } ;

	vs_obj12_jmp[w->routine_0]( w ) ;
}
static void dm03_id0c_init( PLAYER_WORK *w )
{
	Sint16 side ;
	Sint16 no ;
	Sint16 rot ;

	if( Sys->timer3 < w->timer0 ) return ;
	vs_key_cnt( w, VS_WK( w )->key ) ;
	w->disp_flag = 1 ;
	w->routine_0 ++ ;
	w->obj_flag |= OBJ_SCALE ;
	vs_key_get( w, VS_WK( w )->key ) ;
	vs_pos_move( w ) ;
	if( w->routine_3 >= 71 ) w->pos.z -= 0.001f ;
	else {
		side = ( w->type - 15 ) / 3 ;
		no = ( w->type - 15 ) % 3 ;
		switch( no ){
		case 0:
			if( pl_work[side].team_cnt == 1 ){
				w->obj_no = w->type + 74 ;
				w->obj = scene_head->obj[( Sint32 )( w->type + 74 )] ;
			}
			break ;
		case 1:
			if( pl_work[side].team_cnt == 2 ){
				w->obj_no = w->type + 74 ;
				w->obj = scene_head->obj[( Sint32 )( w->type + 74 )] ;
			}
			break ;
		case 2:
			if( pl_work[side].team_cnt == 1 ){
				w->obj_no = w->type + 74 ;
				w->obj = scene_head->obj[( Sint32 )( w->type + 74 )] ;
			}
			break ;
		}
	}
	vs_rot_move( w ) ;
	rot = w->sub_type ;
	w->sub_type = 2 ;
	vs_scale_move( w ) ;
	w->sub_type = rot ;
}

static void dm03_id0c_move( PLAYER_WORK *w )
{
	Sint16 *key ;
	Sint16 rot ;

	vs_key_get( w, VS_WK( w )->key ) ;
	vs_pos_move( w ) ;
	if( w->routine_3 >= 71 ) w->pos.z -= 0.1f ;
	vs_rot_move( w ) ;
	rot = w->sub_type ;
	w->sub_type = 2 ;
	vs_scale_move( w ) ;
	w->sub_type = rot ;
	w->disp_flag = 1 ;
	if( w->timer0 == w->timer1 ){
		key = VS_WK( w )->key ;
		if( key[w->dir + 1] < 0 ) Push_work( w ) ;
	}
}

/*==============================================================*/
/*			Kind 13: a member's face, shown by the team's		*/
/*			members												*/
/*==============================================================*/
static void dm03_id0d( PLAYER_WORK *w )
{
	static void ( *vs_obj13_jmp[] )( PLAYER_WORK *w ) = { dm03_id0d_init, dm03_id0d_move, } ;

	vs_obj13_jmp[w->routine_0]( w ) ;
}
static void dm03_id0d_init( PLAYER_WORK *w )
{
	static VEC3 vs_face_pos1 = { -8.75f, -8.75f, 0.0f } ;
	static VEC3 vs_face_pos2 = { 8.75f, -8.75f, 0.0f } ;

	if( Sys->timer3 < w->timer0 ) return ;
	w->routine_0 ++ ;
	w->routine_1 = 0 ;
	w->timer0 = 0 ;
	w->obj_flag &= ~( OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z ) ;
	w->obj_no = w->sub_type * 3 + w->type + 23 ;
	w->obj = scene_head->obj[( Sint32 )( w->sub_type * 3 + w->type + 23 )] ;
	w->disp_flag = 0 ;
	switch( w->type ){
	case 0:
		w->disp_flag = 1 ;
		if( pl_work[w->sub_type].team_cnt == 1 ){
			w->pos = vs_face_pos1 ;
			if( w->sub_type ) w->pos.x = -w->pos.x ;
		}
		break ;
	case 1:
		if( pl_work[w->sub_type].team_cnt == 2 ){
			w->pos = vs_face_pos2 ;
			if( w->sub_type ) w->pos.x = -w->pos.x ;
			w->disp_flag = 1 ;
		} else if( pl_work[w->sub_type].team_cnt == 3 ) w->disp_flag = 1 ;
		break ;
	case 2:
		if( pl_work[w->sub_type].team_cnt == 3 ) w->disp_flag = 1 ;
		break ;
	default:
		Push_work( w ) ;
		break ;
	}
}

static void dm03_id0d_move( PLAYER_WORK *w )
{
	if( Sys->timer3 >= 176 ) Push_work( w ) ;
}

/*==============================================================*/
/*			Kind 14: the stage's name plate, which flashes		*/
/*			and throws lights									*/
/*==============================================================*/
static void dm03_id0e( PLAYER_WORK *w )
{
	static void ( *vs_obj14_jmp[] )( PLAYER_WORK *w ) = { dm03_id0e_init, dm03_id0e_move, } ;

	vs_obj14_jmp[w->routine_0]( w ) ;
}
static void dm03_id0e_init( PLAYER_WORK *w )
{
	if( Sys->timer3 < w->timer0 ) return ;
	w->routine_0 ++ ;
	w->disp_flag = w->routine_1 = 0 ;
	w->pos = vs_stage_pos[stage_no] ;
	w->timer1 = 0 ;
}

static void dm03_id0e_move( PLAYER_WORK *w )
{
	PLAYER_WORK *nw ;
	Sint32 i ;

	if( Sys->timer3 >= 480 ){
		Push_work( w ) ;
		return ;
	}
	if( -- w->timer1 < 0 ){
		w->disp_flag ^= 1 ;
		if( w->disp_flag ){
			CpSnd_st_vo_Req( 3 ) ;
			for( i = 0 ; i < 2 ; i ++ ){
				nw = Pull_work( 0, 5, 1 ) ;
				nw->work_func = vs_obj_move ;
				nw->sub_no = 15 ;
				nw->obj_flag |= OBJ_POS | OBJ_SCALE | OBJ_FADE ;
				nw->master_w = w->master_w ;
				nw->obj_no = ( Uint8 )w->routine_3 + 1 ;
				nw->obj = scene_head->obj[( Uint8 )w->routine_3 + 1] ;
				nw->timer0 = i * 12 ;
			}
		}
		w->timer1 = 24 ;
	}
}

/*==============================================================*/
/*			Kind 15: the plate's light, which grows and fades	*/
/*==============================================================*/
static void dm03_id0f( PLAYER_WORK *w )
{
	static void ( *vs_obj15_jmp[] )( PLAYER_WORK *w ) = { dm03_id0f_init, dm03_id0f_move, } ;

	vs_obj15_jmp[w->routine_0]( w ) ;
}
static void dm03_id0f_init( PLAYER_WORK *w )
{
	if( -- w->timer0 < 0 ){
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->pos = vs_stage_pos[stage_no] ;
		w->pos.z = -13.0f ;
		w->col.r = 1.0f ;
		w->col.g = 1.0f ;
		w->col.b = 1.0f ;
		w->scale.x = w->scale.y = w->scale.z = 0.0f ;
		w->timer0 = 24 ;
		w->spd.x = -1.0f / 24.0f ;
		w->acc.x = 1.0f / 12.0f ;
	}
}

static void dm03_id0f_move( PLAYER_WORK *w )
{
	if( Sys->timer3 >= 480 ){
		Push_work( w ) ;
		return ;
	}
	w->col.r += w->spd.x ;
	w->col.g += w->spd.x ;
	w->col.b += w->spd.x ;
	w->scale.x += w->acc.x ;
	w->scale.y += w->acc.x ;
	w->scale.z += w->acc.x ;
	if( -- w->timer0 < 0 ) Push_work( w ) ;
}

/*==============================================================*/
/*			Kind 16: a side's mark, and its flash				*/
/*==============================================================*/
static void vs_obj16( PLAYER_WORK *w )
{
	static void ( *vs_obj16_jmp[] )( PLAYER_WORK *w ) = { vs_obj16_0, vs_obj16_1, } ;

	vs_obj16_jmp[w->routine_0]( w ) ;
}
static void vs_obj16_0( PLAYER_WORK *w )
{
	static VEC3 vs_mark_pos = { -10.2f, -2.0f, -30.0f } ;

	w->routine_0 ++ ;
	w->disp_flag = 1 ;
	w->timer0 = 16 ;
	w->pos = vs_mark_pos ;
	if( w->sub_type ) w->pos.x = -w->pos.x ;
	if( w->type ){
		w->col.r = w->col.g = w->col.b = 0.0f ;
		w->spd.x = 1.0f / ( w->timer0 / 2 ) ;
	}
	vs_obj16_1( w ) ;
}

static void vs_obj16_1( PLAYER_WORK *w )
{
	if( -- w->timer0 < 0 ) Push_work( w ) ;
	else if( w->type ){
		if( w->timer0 == 8 ) w->spd.x = -w->spd.x ;
		w->col.r += w->spd.x ;
		if( w->col.r < 0.0f ) w->col.r = 0.0f ;
		w->col.g = w->col.b = w->col.r ;
	}
}

/*==============================================================*/
/*			Kind 17: kind 0's, shown in flashes by the system's	*/
/*			unk_16												*/
/*==============================================================*/
static void vs_obj17( PLAYER_WORK *w )
{
	static void ( *vs_obj17_jmp[] )( PLAYER_WORK *w ) = { dm03_id00_init, dm03_id11_move, } ;

	vs_obj17_jmp[w->routine_0]( w ) ;
}

static void dm03_id11_move( PLAYER_WORK *w )
{
	Sint8 bit ;

	dm03_id00_move( w ) ;
	if( !w->routine_1 ){
		bit = w->routine_3 - 15 ;
		if( Sys->timer7 & ( 1 << bit ) ){
			w->routine_1 ++ ;
			w->timer2 = 16 ;
		}
	} else {
		w->disp_flag = 0 ;
		if( !( -- w->timer2 ) ){
			w->disp_flag = 1 ;
			w->routine_1 = 0 ;
		}
	}
}

/*==============================================================*/
/*			Kind 18: a model's texture by its no, or a flicker	*/
/*==============================================================*/
static void vs_obj18( PLAYER_WORK *w )
{
	static void ( *vs_obj18_jmp[] )( PLAYER_WORK *w ) = { vs_obj18_0, vs_obj18_1, } ;

	vs_obj18_jmp[w->routine_0]( w ) ;
}
static void vs_obj18_0( PLAYER_WORK *w )
{
	if( Sys->timer3 < w->timer0 ) return ;
	w->routine_0 ++ ;
	w->disp_flag = 1 ;
	w->obj_flag &= ~( OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z ) ;
	w->obj_flag |= OBJ_UV_SCROLL ;
	vs_obj18_1( w ) ;
}

static void vs_obj18_1( PLAYER_WORK *w )
{
	static Uint8 vs_obj18_v[] = { 0, 7, 0, 0 } ;

	if( w->type != 4 ) w->scroll_v = vs_obj18_v[w->type] * 0.0625f ;
	else {
		switch( w->routine_1 ){
		case 0:
			w->timer0 = 20 ;
			w->routine_1 ++ ;
			break ;
		case 1:
			if( -- w->timer0 < 0 ){
				w->disp_flag ^= 1 ;
				w->timer0 = 20 ;
			}
			break ;
		}
	}
}
