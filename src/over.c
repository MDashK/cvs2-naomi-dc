/* The game over scene: its two words that come in and part, the score, the background, and the
   name entry's board of letters for a side whose score is ranked. */
#include "system.h"
#include "work.h"
#include "player.h"
#include "scr.h"
#include "nl.h"

#ifdef CVS2_REV2
extern void *memcpy( void *s1, const void *s2, unsigned long n ) ;
#endif
#ifdef TARGET_DC
extern int card_sv_main( void ) ;	/* the save run: 0 once done */
extern void card_sv_init( void ) ;	/* the save started */
#endif

static void gameover_load( void ) ;
static void gameover_init( void ) ;
static void gameover_move( void ) ;
static void over_3( void ) ;
static void gameover_exit( void ) ;
static void gover_set_0000( PLAYER_WORK *ew ) ;
static void gover_set_0001( PLAYER_WORK *ew ) ;
static void gemeover_set00( void ) ;
static void gemeover_set01( void ) ;
static void sand_storm_set( void ) ;
static void sand_storm( PLAYER_WORK *ew ) ;
static void name_entry_set( void ) ;
static void name_entry_set2( void ) ;
static void mdl_pos_set( PLAYER_WORK *ew, VEC3 *v ) ;
static void mdl_rot_set( PLAYER_WORK *ew, VEC3 *v ) ;
static void rate_add( PLAYER_WORK *ew ) ;
static void name_entry_move( PLAYER_WORK *ew ) ;
static void entry_mv00( PLAYER_WORK *ew ) ;
static void entry_mv02( PLAYER_WORK *ew ) ;
static void entry_mv03( PLAYER_WORK *ew ) ;

static Sint8 over_side ;	/* the side whose score is shown */
static Sint32 over_score ;	/* and the score */

/* the two words' places, sizes and turns: where they come in from, where they stop, and where
   they part to */
static VEC3 over_pos[6] = {
	{ 11.0f, 1.5f, -9.9f }, { 5.8f, 1.5f, -9.9f }, { 5.8f, 0.0f, -9.9f },
	{ -11.0f, -1.5f, -9.9f }, { -5.25f, -1.5f, -9.9f }, { -5.25f, 0.0f, -9.9f },
} ;
static VEC3 over_scale[6] = {
	{ 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f }, { 2.0f, 0.0f, 1.0f },
	{ 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f }, { 2.0f, 0.0f, 1.0f },
} ;
static VEC3 over_rot[6] = {
	{ 0.0f, 45.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
	{ 0.0f, -45.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
} ;

/* the name entry's board: the rank's and the grooves' models, and the board's and the letters'
   places and turns as they come in and go */
static Sint16 over_name_no[9] = { 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, } ;
static VEC3 over_name_pos[3] = {
	{ -16.0f, 4.5f, -8.7f }, { -10.0f, 3.0f, -8.7f }, { -10.0f, 3.0f, -8.7f },
} ;
static VEC3 over_name_rot[3] = {
	{ 0.0f, -35.0f, -20.0f }, { 0.0f, 0.0f, -20.0f }, { 0.0f, 3.0f, -20.0f },
} ;
static VEC3 over_letter_pos[12] = {
	{ -7.2085f, 0.7762f, -2.4569f }, { 0.7063f, -1.4431f, -8.7f }, { 0.6948f, -1.4361f, -9.3083f },
	{ -5.669f, 0.2159f, -1.3098f }, { 2.6397f, -2.1271f, -8.7f }, { 2.6272f, -2.1183f, -9.413f },
	{ -4.1295f, -0.3444f, -0.1626f }, { 4.5191f, -2.8112f, -8.7f }, { 4.504f, -2.8014f, -9.5176f },
	{ -2.1943f, -1.0488f, 1.0786f }, { 6.3985f, -3.4952f, -8.7f }, { 6.3808f, -3.4854f, -9.6223f },
} ;
static VEC3 over_letter_rot[3] = {
	{ 0.0f, -35.0f, -20.0f }, { 0.0f, 0.0f, -20.0f }, { 0.0f, 3.0f, -20.0f },
} ;

/* each letter's model, 0xff for none */
static Uint8 over_letter_no[56] = {
	0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19,
	0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f, 0x20, 0x21, 0x22, 0x23, 0x30, 0x2e, 0x00, 0x01, 0x02, 0x03,
	0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x24, 0x37, 0x2f, 0x29, 0xff, 0x3c, 0x3e, 0x43, 0x42, 0x38,
	0x40, 0x3f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
} ;

/****************************************************************/
/*			The game over scene, run each frame					*/
/****************************************************************/
void GameoverMainMove( void )
{
	static void ( *over_jmp[5] )( void ) = {
		gameover_load, gameover_init, gameover_move, over_3, gameover_exit,
	} ;

	over_jmp[Sys->routine_0]() ;
	Work_move( 5 ) ;
	SysTransSet( scene_disp_e ) ;
}

/*==============================================================*/
/*			The start with the scene's files and set-up			*/
/*==============================================================*/
static void gameover_load( void )
{
	if( LoadBusyCheck() ) return ;
	Sys->routine_0 = 2 ;
	Sys->entry_stop = 1 ;
	Sys->name_stop = 1 ;
	Palette_Init() ;
	Texture_Init() ;
	Work_init_all() ;
	load_init() ;
	cam_init( 0 ) ;
	back_color_set( 0 ) ;
	fog_init( 0 ) ;
	light_set( 0 ) ;
	screen_init() ;
#ifdef CVS2_REV2
	if( Sys->low_mem ){
		memcpy( ( void * )RAM_ADRS( 0x0c860000 ), ( void * )RAM_ADRS( 0x0c560000 ), 0x130000 ) ;
		scene_load( SCENE_COMMON ) ;
		scene_load( SCENE_RESULT_1 ) ;
		scene_load( SCENE_RESULT_2 ) ;
	} else {
		scene_load( SCENE_COMMON ) ;
		scene_file_set( SCENE_RESULT_1 ) ;
		scene_file_set( SCENE_RESULT_2 ) ;
	}
#else
	scene_file_set( SCENE_COMMON ) ;
	scene_file_set( SCENE_RESULT_1 ) ;
	scene_file_set( SCENE_RESULT_2 ) ;
#endif
	ex_sound_load2() ;
#ifdef CVS2_REV2
	if( !Sys->ending_flag ){
		if( Sys->entry_side & 1 ) over_side = 0 ;
		else over_side = 1 ;
	} else {
		over_side = Sys->ending_side ;
	}
#else
	if( Sys->entry_side & 1 ) over_side = 0 ;
	else over_side = 1 ;
#endif
#ifdef CVS2_REV2
	over_score = pl_work[over_side].rank.score ;
#else
	over_score = pl_work[over_side].gp_point ;
#endif
}

/*==============================================================*/
/*			The start, from the continue						*/
/*==============================================================*/
static void gameover_init( void )
{
	Sys->routine_0 ++ ;
	Sys->entry_stop = 1 ;
	Sys->name_stop = 1 ;
#ifndef TARGET_DC
	if( Sys->event_flag ) fade_set( 0, 32, 5 ) ;
#endif
#ifdef CVS2_REV2
	if( !Sys->ending_flag ){
		if( Sys->entry_side & 1 ) over_side = 0 ;
		else over_side = 1 ;
	} else {
		over_side = Sys->ending_side ;
	}
#else
	if( Sys->entry_side & 1 ) over_side = 0 ;
	else over_side = 1 ;
#endif
#ifdef CVS2_REV2
	over_score = pl_work[over_side].rank.score ;
#else
	over_score = pl_work[over_side].gp_point ;
#endif
	if( Sys->code_flag || !Sys->cont_enable ) continue_fade() ;
}

/*==============================================================*/
/*			The words and the score, then the name entry for a	*/
/*			side in it											*/
/*==============================================================*/
static void gameover_move( void )
{
	int side ;	/* worked out and not used */

	switch( Sys->routine_1 ){
	case 0 :
		Sys->routine_1 ++ ;
		Sys->timer0 = 30 ;
		break ;
	case 1 :
		if( -- Sys->timer0 <= 0 ){
			Sys->routine_1 ++ ;
			Sys->timer0 = 120 ;
			if( ( Sys->entry_side || Sys->name_side ) && !Sys->event_flag ){
				if( Sys->name_side & 1 ) side = 0 ;
				else side = 1 ;
				if( Sys->name_side ){
					Sys->routine_1 ++ ;
					Sys->timer0 = 120 ;
					name_entry_set() ;
#ifdef TARGET_DC
					bgm_load( BGM_NAME ) ;
#else
					bgm_req( BGM_NAME ) ;
#endif
					break ;
				}
				Sys->name_stop = 0 ;
			}
			sand_storm_set() ;
#ifdef TARGET_DC
			bgm_load( BGM_OVER ) ;
#else
			bgm_req( BGM_OVER ) ;
#endif
			break ;	/* each way out of the wait ends in a break, as the name entry's */
		}
		break ;
	case 2 :
		if( -- Sys->timer0 <= 0 ){
			Sys->routine_1 = 6 ;
			Sys->timer0 = 240 ;
		}
		if( Sys->timer0 == 60 ){
			gemeover_set00() ;
			gemeover_set01() ;
		}
		break ;
	case 3 :
		if( -- Sys->timer0 <= 0 ){
			Sys->routine_1 ++ ;
			Sys->name_stop = 0 ;
		}
		break ;
	case 4 :
		if( Sys->entry_side & 1 ) side = 0 ;
		else side = 1 ;
		if( !Sys->name_side ){
			Sys->timer0 = 120 ;
			Sys->routine_1 ++ ;
			sand_storm_set() ;
#ifdef TARGET_DC
			bgm_load( BGM_OVER ) ;
#else
			bgm_req( BGM_OVER ) ;
#endif
		}
		break ;
	case 5 :
		if( -- Sys->timer0 <= 0 ){
			Sys->routine_1 ++ ;
			Sys->timer0 = 240 ;
		}
		if( Sys->timer0 == 60 ){
			gemeover_set00() ;
			gemeover_set01() ;
		}
		break ;
	case 6 :
		if( -- Sys->timer0 <= 0 ){
			Work_init_all() ;
			Sys->routine_0 ++ ;
			Sys->routine_1 = 0 ;
			Sys->routine_3 = 0 ;
			Sys->exit_flag = 0 ;
#ifdef TARGET_DC
			card_sv_init() ;
#endif
		}
		break ;
	}
}

/*==============================================================*/
/*			On to the end (on the DC, once the save is done)	*/
/*==============================================================*/
static void over_3( void )
{
#ifdef TARGET_DC
	if( card_sv_main() ) return ;
#endif
	Sys->routine_0 ++ ;
}

/*==============================================================*/
/*			On to the attract									*/
/*==============================================================*/
static void gameover_exit( void )
{
	sdStreamStopN() ;
	Sys->scene_no = 6 ;
	Sys->routine_0 = 0 ;
	Sys->routine_1 = 0 ;
	Sys->routine_2 = 0 ;
	Sys->routine_3 = 0 ;
	Sys->exit_flag = 0 ;
	Sys->timer0 = 0 ;
	Sys->timer1 = 0 ;
	Sys->timer2 = 0 ;
	Sys->timer3 = 0 ;
	if( !Sys->demo_no ) Sys->attract_step = 1 ;
	else Sys->attract_step = 3 ;
}

/****************************************************************/
/*			A model's frame, by its kind						*/
/****************************************************************/
static void gover_set_move( PLAYER_WORK *ew )
{
	static void ( *over_ef_tbl[2] )( PLAYER_WORK *ew ) = {
		gover_set_0000, gover_set_0001,
	} ;

	/* an effect's bytes: sub_no its routine (over_ef_tbl), type its number, sub_type its row */
	over_ef_tbl[ew->sub_no]( ew ) ;
}

/*==============================================================*/
/*			Kind 0: a word, which comes in turning, and parts	*/
/*			from the other as it grows wide						*/
/*==============================================================*/
static void gover_set_0000( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->disp_flag = 1 ;
		ew->timer0 = 60 ;
		ew->spd.x = ( over_pos[ew->type * 3 + 1].x - ew->pos.x ) / ew->timer0 ;
		ew->spd.y = ( over_pos[ew->type * 3 + 1].y - ew->pos.y ) / ew->timer0 ;
		ew->spd.z = ( over_pos[ew->type * 3 + 1].z - ew->pos.z ) / ew->timer0 ;
		ew->acc.y = ( over_rot[ew->type * 3 + 1].y - ew->rot.y ) / ew->timer0 ;
	case 1 :
		ew->timer0 -- ;
		if( ew->timer0 < 0 ){
			ew->routine_0 ++ ;
			ew->timer0 = 60 ;
		} else {
			ew->pos.x = ew->pos.x + ew->spd.x ;
			ew->pos.y = ew->pos.y + ew->spd.y ;
			ew->pos.z = ew->pos.z + ew->spd.z ;
			ew->rot.y = ew->rot.y + ew->acc.y ;
		}
		break ;
	case 2 :
		ew->timer0 -- ;
		if( ew->timer0 <= 0 ){
			ew->routine_0 ++ ;
			ew->timer0 = 60 ;
			ew->spd.x = ( over_pos[ew->type * 3 + 2].x - ew->pos.x ) / ew->timer0 ;
			ew->spd.y = ( over_pos[ew->type * 3 + 2].y - ew->pos.y ) / ew->timer0 ;
			ew->spd.z = ( over_pos[ew->type * 3 + 2].z - ew->pos.z ) / ew->timer0 ;
			ew->acc.x = ( over_scale[ew->type * 3 + 2].x - ew->scale.x ) / ew->timer0 ;
			ew->acc.y = ( over_scale[ew->type * 3 + 2].y - ew->scale.y ) / ew->timer0 ;
			ew->acc.z = ( over_scale[ew->type * 3 + 2].z - ew->scale.z ) / ew->timer0 ;
		}
		break ;
	case 3 :
		ew->timer0 -- ;
		if( ew->timer0 < 0 ){
			ew->routine_0 ++ ;
			ew->disp_flag = 0 ;
		} else {
			ew->pos.x = ew->pos.x + ew->spd.x ;
			ew->pos.y = ew->pos.y + ew->spd.y ;
			ew->pos.z = ew->pos.z + ew->spd.z ;
			ew->scale.x = ew->scale.x + ew->acc.x ;
			ew->scale.y = ew->scale.y + ew->acc.y ;
			ew->scale.z = ew->scale.z + ew->acc.z ;
		}
		break ;
	case 4 :
		Push_work( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 1: a letter or a digit of the score, which		*/
/*			fades in and out									*/
/*==============================================================*/
static void gover_set_0001( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->obj_flag |= OBJ_TRNSL ;
		ew->col.a = 0.0f ;
		ew->disp_flag = 1 ;
		ew->timer0 = 60 ;
		ew->spd.x = 1.0f / ew->timer0 ;
	case 1 :
		ew->timer0 -- ;
		if( ew->timer0 <= 0 ){
			ew->routine_0 ++ ;
			ew->timer0 = 60 ;
			ew->col.a = 1.0f ;
		} else {
			ew->col.a = ew->col.a + ew->spd.x ;
		}
		break ;
	case 2 :
		ew->timer0 -- ;
		if( ew->timer0 < 0 ){
			ew->routine_0 ++ ;
			ew->timer0 = 90 ;
			ew->spd.x = 1.0f / ew->timer0 ;
		}
		break ;
	case 3 :
		ew->timer0 -- ;
		if( ew->timer0 <= 0 ){
			ew->routine_0 ++ ;
			ew->disp_flag = 0 ;
		} else {
			ew->col.a = ew->col.a - ew->spd.x ;
		}
		break ;
	case 4 :
		Push_work( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			The two words										*/
/*==============================================================*/
static void gemeover_set00( void )
{
	PLAYER_WORK *w ;
	Sint8 i ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( ( w = Pull_work( 0, 5, 0 ) ) == 0 ) return ;
		w->work_func = gover_set_move ;
		w->disp_flag = 0 ;
		w->sub_no = 0 ;
		w->type = i ;
		w->pos = over_pos[i * 3] ;
		w->rot = over_rot[i * 3] ;
		w->scale = over_scale[i * 3] ;
		w->rate_x = i + 0xf8 ;
		w->obj_no = w->rate_x ;
		w->obj = cont_head->obj[( Sint16 )w->rate_x] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		w->obj_flag = OBJ_POS | OBJ_ROT_Y | OBJ_SCALE ;
	}
}

/* the score's letters' places and models, and its digits' sizes and places */
static Float over_word_x[8] = {
	-6.298f, -4.9184f, -2.9957f, -1.6128f, -0.3087f, 1.0536f, 2.5129f, 3.6759f,
} ;
static VEC3 over_digit_scale[7] = {
	{ 0.63f, 0.63f, 0.63f }, { 0.63f, 0.63f, 0.63f }, { 0.63f, 0.63f, 0.63f }, { 0.63f, 0.63f, 0.63f },
	{ 0.441f, 0.441f, 0.441f }, { 0.441f, 0.441f, 0.441f }, { 0.441f, 0.441f, 0.441f },
} ;
static Float over_digit_x[8] = {
	-1.7128f, -0.3488f, 0.9992f, 2.3672f, 4.3392f, 5.3072f, 6.2352f, 3.688f,
} ;
static Sint32 over_word_no[8] = { 0x7e, 0x87, 0x89, 0x7c, 0x8a, 0x8c, 0x83, 0x8b, } ;

/*==============================================================*/
/*			The score: its word, its sign, its seven digits		*/
/*			and its mark										*/
/*==============================================================*/
static void gemeover_set01( void )
{
	PLAYER_WORK *w ;
	Sint32 score, div, n ;
	int i ;

	if( Sys->event_flag ) return ;
#ifdef CVS2_REV2
	if( Sys->vs_flag ) return ;
#endif
	for( i = 0 ; i < 8 ; i ++ ){
		if( ( w = Pull_work( 0, 5, 0 ) ) == 0 ) return ;
		w->work_func = gover_set_move ;
		w->disp_flag = 0 ;
		w->sub_no = 1 ;
		w->pos.x = over_word_x[i] ;
		w->pos.y = -3.66f ;
		w->pos.z = -9.9f ;
		w->rot = over_rot[5] ;
		w->scale.x = 0.63f ;
		w->scale.y = 0.63f ;
		w->scale.z = 0.63f ;
		w->rate_x = over_word_no[i] ;
		w->obj_no = w->rate_x ;
		w->obj = cont_head->obj[( Sint16 )w->rate_x] ;
		w->col.r = 1.0f ;
		w->col.g = 1.0f ;
		w->col.b = 0.0f ;
		w->obj_flag = OBJ_POS | OBJ_SCALE | OBJ_FADE ;
	}
	score = over_score ;
	if( score < 0 ){
		if( ( w = Pull_work( 0, 5, 0 ) ) == 0 ) return ;
		w->work_func = gover_set_move ;
		w->disp_flag = 0 ;
		w->sub_no = 1 ;
		w->pos.x = -3.024f ;
		w->pos.y = -5.0f ;
		w->pos.z = -9.9f ;
		w->rot = over_rot[5] ;
		w->scale = over_digit_scale[0] ;
		w->obj_flag = OBJ_POS | OBJ_SCALE | OBJ_FADE ;
		w->col.r = 1.0f ;
		w->col.g = 1.0f ;
		w->col.b = 1.0f ;
		w->rate_x = 0x9d ;
		w->obj_no = w->rate_x ;
		w->obj = cont_head->obj[( Sint16 )w->rate_x] ;
		score = -score ;
	}
	div = 1000000 ;
	for( i = 0 ; i < 7 ; i ++ ){
		if( ( w = Pull_work( 0, 5, 0 ) ) == 0 ) return ;
		w->work_func = gover_set_move ;
		w->disp_flag = 0 ;
		w->sub_no = 1 ;
		w->pos.x = over_digit_x[i] ;
		w->pos.y = -5.0f ;
		w->pos.z = -9.9f ;
		w->rot = over_rot[5] ;
		w->scale = over_digit_scale[i] ;
		w->obj_flag = OBJ_POS | OBJ_SCALE | OBJ_FADE ;
		w->col.r = 1.0f ;
		w->col.g = 1.0f ;
		w->col.b = 1.0f ;
		n = score / div ;
		n %= 10 ;
		score -= n * div ;
		div /= 10 ;
		n += 110 ;
		w->rate_x = n ;
		w->obj_no = w->rate_x ;
		w->obj = cont_head->obj[( Sint16 )w->rate_x] ;
	}
	if( ( w = Pull_work( 0, 5, 0 ) ) == 0 ) return ;
	w->work_func = gover_set_move ;
	w->disp_flag = 0 ;
	w->sub_no = 1 ;
	w->pos.x = 3.496f ;
	w->pos.y = -5.0f ;
	w->pos.z = -9.9f ;
	w->rot = over_rot[5] ;
	w->scale = over_digit_scale[0] ;
	w->obj_flag = OBJ_POS | OBJ_SCALE | OBJ_FADE ;
	w->col.r = 1.0f ;
	w->col.g = 1.0f ;
	w->col.b = 1.0f ;
	w->rate_x = 0x9e ;
	w->obj_no = w->rate_x ;
	w->obj = cont_head->obj[( Sint16 )w->rate_x] ;
}

/*==============================================================*/
/*			The background										*/
/*==============================================================*/
static void sand_storm_set( void )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( 0, 5, 0 ) ) == 0 ) return ;
	w->work_func = sand_storm ;
	Sys->timer3 = -1 ;
}

/*==============================================================*/
/*			The background's texture, swaying					*/
/*==============================================================*/
static void sand_storm( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->timer1 = 0 ;
		ew->obj_flag |= OBJ_POS | OBJ_UV_SCROLL ;
		ew->disp_flag = 1 ;
		ew->spd.x = 0.00390625f ;
		ew->spd.y = 0.00390625f ;
		ew->pos.z = -10.0f ;
		ew->obj_no = 65 ;
		ew->obj = scene_head->obj[65] ;
		break ;
	case 1 :
		ew->scroll_u = ew->spd.x * nlSin( ( int )( ew->timer1 * 65536.0f / 360.0f + 0.5f ) & 0xffff ) * 16.0f ;
		ew->scroll_v = ew->spd.y * nlCos( ( int )( ew->timer1 * 65536.0f / 360.0f + 0.5f ) & 0xffff ) * 16.0f ;
		ew->timer1 += 0x200 ;
		break ;
	}
}

/*==============================================================*/
/*			The name entry's board: its rank and groove, the	*/
/*			letters and the wheels of letters by them			*/
/*==============================================================*/
static void name_entry_set( void )
{
	PLAYER_WORK *pw, *w ;
	int i, j ;

	if( Sys->name_side & 1 ) pw = &pl_work[0] ;
	else pw = &pl_work[1] ;
	if( ( w = Pull_work( 0, 5, 0 ) ) == 0 ) return ;
	w->work_func = name_entry_move ;
	w->sub_no = 0 ;
	w->type = 0 ;
	w->sub_type = 0 ;
	w->ef_w = pw ;
	if( ( w = Pull_work( 0, 5, 0 ) ) == 0 ) return ;
	w->work_func = name_entry_move ;
	w->sub_no = 0 ;
	w->type = 1 ;
	w->sub_type = pw->rank.groove ;
	w->ef_w = pw ;
	for( i = 0 ; i < 3 ; i ++ ){
		if( ( w = Pull_work( 0, 5, 0 ) ) == 0 ) return ;
		w->work_func = name_entry_move ;
		w->sub_no = 1 ;
		w->type = i ;
		w->sub_type = 0 ;
		w->ef_w = pw ;
	}
	for( i = 0 ; i < 4 ; i ++ ){
		if( ( w = Pull_work( 0, 5, 0 ) ) == 0 ) return ;
		w->work_func = name_entry_move ;
		w->sub_no = 2 ;
		w->type = i ;
		w->sub_type = 0 ;
		w->ef_w = pw ;
	}
	for( j = 1 ; j < 8 ; j ++ ){
		for( i = 0 ; i < 3 ; i ++ ){
			if( ( w = Pull_work( 0, 5, 0 ) ) == 0 ) return ;
			w->work_func = name_entry_move ;
			w->sub_no = 2 ;
			w->type = i ;
			w->sub_type = j ;
			w->ef_w = pw ;
		}
	}
	name_entry_set2() ;
}

/*==============================================================*/
/*			The lights over the name's three letters			*/
/*==============================================================*/
static void name_entry_set2( void )
{
	PLAYER_WORK *pw, *w ;
	Sint8 side ;
	int i ;

	if( Sys->name_side & 1 ){
		pw = &pl_work[0] ;
		side = 1 ;
	} else {
		pw = &pl_work[1] ;
		side = 2 ;
	}
	for( i = 0 ; i < 3 ; i ++ ){
		if( ( w = Pull_work( 0, 5, 0 ) ) == 0 ) return ;
		w->work_func = name_entry_move ;
		w->sub_no = 3 ;
		w->type = i ;
		w->sub_type = 0 ;
		w->ef_w = pw ;
		w->pl_type = side ;
	}
}

/*==============================================================*/
/*			A move from v[0] to v[1] over timer0's frames		*/
/*==============================================================*/
static void mdl_pos_set( PLAYER_WORK *ew, VEC3 *v )
{
	ew->pos.x = v[0].x ;
	ew->pos.y = v[0].y ;
	ew->pos.z = v[0].z ;
	ew->spd.x = ( v[1].x - v[0].x ) / ew->timer0 ;
	ew->spd.y = ( v[1].y - v[0].y ) / ew->timer0 ;
	ew->spd.z = ( v[1].z - v[0].z ) / ew->timer0 ;
}

/*==============================================================*/
/*			And a turn										*/
/*==============================================================*/
static void mdl_rot_set( PLAYER_WORK *ew, VEC3 *v )
{
	ew->rot.x = 0.0f ;
	ew->rot.y = v[0].y ;
	ew->rot.z = v[0].z ;
	ew->acc.y = ( v[1].y - v[0].y ) / ew->timer0 ;
	ew->acc.z = ( v[1].z - v[0].z ) / ew->timer0 ;
}

/*==============================================================*/
/*			The move and turn's frame							*/
/*==============================================================*/
static void rate_add( PLAYER_WORK *ew )
{
	ew->pos.x += ew->spd.x ;
	ew->pos.y += ew->spd.y ;
	ew->pos.z += ew->spd.z ;
	ew->rot.y += ew->acc.y ;
	ew->rot.z += ew->acc.z ;
}

/****************************************************************/
/*			A model of the name entry's board, by its kind		*/
/****************************************************************/
static void name_entry_move( PLAYER_WORK *ew )
{
	switch( ew->sub_no ){
	case 0 :
	case 1 :
		entry_mv00( ew ) ;
		break ;
	case 2 :
		entry_mv02( ew ) ;
		break ;
	case 3 :
		entry_mv03( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kinds 0 and 1: the rank, the groove and the rank's	*/
/*			number												*/
/*==============================================================*/
static void entry_mv00( PLAYER_WORK *ew )
{
	PLAYER_WORK *pw = ew->ef_w ;
	Uint16 n ;

	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->disp_flag = 1 ;
		ew->timer0 = 120 ;
		ew->obj_flag |= OBJ_POS | OBJ_ROT_Y | OBJ_ROT_Z | OBJ_TRNSL ;
		ew->col.a = 1.0f ;
		mdl_pos_set( ew, &over_name_pos[0] ) ;
		mdl_rot_set( ew, &over_name_rot[0] ) ;
		if( !ew->sub_no ){
			n = over_name_no[ew->type + ew->sub_type] ;
		} else {
			switch( ew->type ){
			case 0 :
				if( pw->best_rank < 9 ) ew->disp_flag = 0 ;
				else n = ( pw->best_rank + 1 ) / 10 + 90 ;
				break ;
			case 1 :
				n = ( pw->best_rank + 1 ) % 10 + 100 ;
				break ;
			case 2 :
				if( pw->best_rank < 3 ) n = pw->best_rank + 0xfa ;
				else n = 0xfd ;
				break ;
			}
		}
		ew->obj_no = n ;
		ew->obj = cont_head->obj[n] ;
		break ;
	case 1 :
		rate_add( ew ) ;
		if( -- ew->timer0 <= 0 ){
			ew->routine_0 ++ ;
			Sys->name_stop = 0 ;
		}
		break ;
	case 2 :
		if( pw->name_cursor == 5 ){
			ew->routine_0 ++ ;
			ew->timer0 = 20 ;
		}
		break ;
	case 3 :
		if( -- ew->timer0 <= 0 ){
			ew->routine_0 ++ ;
			ew->timer0 = 100 ;
			ew->acc.x = -1.0f / ew->timer0 ;
			mdl_pos_set( ew, &over_name_pos[1] ) ;
			mdl_rot_set( ew, &over_name_rot[1] ) ;
		}
		break ;
	case 4 :
		rate_add( ew ) ;
		ew->col.a += ew->acc.x ;
		if( -- ew->timer0 <= 0 ){
			Push_work( ew ) ;
		}
		break ;
	}
}

/* each wheel's row's height and side, and its letter's step from the name's */
static Float over_row_y[9] = { 0.0f, -4.0f, -2.0f, 2.0f, 4.0f, 6.0f, 8.0f, 10.0f, 12.0f, } ;
static Float over_row_x[9] = { 0.0f, -2.0f, -1.0f, 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, } ;
static Sint8 over_row_ofs[9] = { 0, 2, 1, -1, -2, -3, -4, -5, -6, } ;
/* the lights' places */
static VEC3 over_light_pos[3] = {
	{ 0.7063f, -1.4431f, -8.6f }, { 2.6397f, -2.1271f, -8.6f }, { 4.5191f, -2.8112f, -8.6f },
} ;

/*==============================================================*/
/*			Kind 2: a letter of the name (row 0) or of the		*/
/*			wheel round it										*/
/*==============================================================*/
static void entry_mv02( PLAYER_WORK *ew )
{
	PLAYER_WORK *pw = ew->ef_w ;
	Sint32 c ;
	Uint16 n ;

	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->disp_flag = 1 ;
		ew->timer0 = 120 ;
		ew->obj_flag |= OBJ_POS | OBJ_ROT_Y | OBJ_ROT_Z | OBJ_SCALE | OBJ_TRNSL | OBJ_FADE ;
		ew->col.a = 1.0f ;
		mdl_pos_set( ew, &over_letter_pos[ew->type * 3] ) ;
		mdl_rot_set( ew, &over_letter_rot[0] ) ;
		ew->pos.y += over_row_y[ew->sub_type] ;
		if( !ew->sub_type ){
			ew->scale.x = 1.0f ;
			ew->scale.y = 1.0f ;
			ew->scale.z = 1.0f ;
			ew->col.g = 1.0f ;
			ew->col.r = 1.0f ;
			ew->col.b = 0.0f ;
			break ;
		}
		ew->scale.x = 0.7f ;
		ew->scale.y = 0.7f ;
		ew->scale.z = 0.7f ;
		ew->col.r = ew->col.g = ew->col.b = 0.5f ;
		ew->pos.x += over_row_x[ew->sub_type] ;
		ew->pos.z -= 0.1f ;
		break ;
	case 1 :
		rate_add( ew ) ;
		if( -- ew->timer0 <= 0 ){
			ew->routine_0 ++ ;
		}
		break ;
	case 2 :
		if( pw->name_cursor == 5 ){
			ew->routine_0 ++ ;
			ew->timer0 = 20 ;
		}
		break ;
	case 3 :
		if( -- ew->timer0 <= 0 ){
			ew->routine_0 ++ ;
			ew->timer0 = 100 ;
			ew->acc.x = -1.0f / ew->timer0 ;
			mdl_pos_set( ew, &over_letter_pos[ew->type * 3 + 1] ) ;
			mdl_rot_set( ew, &over_letter_rot[1] ) ;
			ew->pos.y += over_row_y[ew->sub_type] ;
			if( ew->sub_type ){
				ew->pos.x += over_row_x[ew->sub_type] ;
				ew->pos.z -= 0.1f ;
			}
		}
		break ;
	case 4 :
		rate_add( ew ) ;
		ew->col.a += ew->acc.x ;
		if( -- ew->timer0 <= 0 ){
			Push_work( ew ) ;
			return ;
		}
		break ;
	}
	ew->disp_flag = 1 ;
	switch( ew->sub_type ){
	case 0 :
		n = over_letter_no[pw->rank.name[ew->type]] ;
		break ;
	default :
		c = pw->rank.name[ew->type] + over_row_ofs[ew->sub_type] ;
		if( c < 0 ) c += 50 ;
		if( c > 49 ) c -= 50 ;
		n = over_letter_no[c] ;
		break ;
	}
	if( n == 0xff ) ew->disp_flag = 0 ;
	if( !ew->sub_type && pw->name_cursor != 5 && pw->name_cursor == ew->type && !pw->blink_flag ){
		n = 60 ;
		ew->disp_flag = 1 ;
	}
	ew->obj_no = n + 110 ;
	ew->obj = cont_head->obj[n + 110] ;
}

/*==============================================================*/
/*			Kind 3: a light over a letter of the name as it is	*/
/*			entered, which brightens and fades					*/
/*==============================================================*/
static void entry_mv03( PLAYER_WORK *ew )
{
	PLAYER_WORK *pw = ew->ef_w ;
	Uint16 n ;

	switch( ew->routine_0 ){
	case 0 :
		if( Sys->name_side & ew->pl_type ) break ;
		ew->routine_0 ++ ;
		ew->disp_flag = 1 ;
		ew->obj_flag = OBJ_POS | OBJ_ROT_Z | OBJ_FADE ;
		ew->rot.z = -20.0f ;
		ew->pos = over_light_pos[ew->type] ;
		ew->col.r = ew->col.g = ew->col.b = 0.0f ;
		ew->timer0 = 10 ;
		ew->spd.x = 1.0f / ew->timer0 ;
		if( ( n = over_letter_no[pw->rank.name[ew->type]] ) == 0xff ) ew->disp_flag = 0 ;
		ew->obj_no = n + 0xb3 ;
		ew->obj = cont_head->obj[( Uint32 )n + 0xb3] ;	/* the sum taken unsigned */
	case 1 :
		ew->col.r += ew->spd.x ;
		ew->col.g += ew->spd.x ;
		ew->col.b += ew->spd.x ;
		if( -- ew->timer0 > 0 ) break ;
		ew->routine_0 ++ ;
		ew->timer0 = 10 ;
		ew->spd.x = -1.0f / ew->timer0 ;
	case 2 :
		if( -- ew->timer0 <= 0 ){
			Push_work( ew ) ;
		}
		break ;
	}
}
