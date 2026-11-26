/* The system's set-up at power on: the settings into Sys, the palettes and the system textures
   loaded, and the vertical blank's routine and the wait for it. */
#include "system.h"
#include "work.h"
#include "scr.h"

#define VSYNC_WAIT	167000	/* the longest wait for the vertical blank, in microseconds */

/****************************************************************/
/*			The system's set-up, once at power on				*/
/****************************************************************/
#ifndef TARGET_DC
void System_Init( void )
{
	sys_work_init() ;
	nlSysSetAutoSortMode( 1 ) ;
	Sys->country = sys_flag->Country ;
	Sys->cable_type = 0 ;
	if( sys_flag->DisplayMode == NLA_DISPLAY_31K ) Sys->monitor_31k = 1 ;
	sys_conf_set() ;
	vib_init() ;
	Palette_Init() ;
	Texture_Init() ;
}
#else
/* The home version: the options and buttons from their defaults, Japan's country, and the screen
   from the video cable. */
void System_Init( void )
{
	sys_work_init() ;
	nlSysSetAutoSortMode( 1 ) ;
	option_init() ;
	key_config_init() ;
	Sys->country = 0 ;
	Sys->attract_step = 6 ;
	switch( syCblCheck() ){
	case SYE_CBL_VGA :
		Sys->monitor_31k = 1 ;
		Sys->cable_type = 0 ;
		break ;
	case SYE_CBL_NTSC :
		Sys->cable_type = 1 ;
		break ;
	case SYE_CBL_PAL :
		Sys->cable_type = 2 ;
		break ;
	}
	sys_conf_set() ;
	vib_init() ;
	Palette_Init() ;
	Texture_Init() ;
	CS_Network_init() ;
	nwInit_WorkReset() ;
}
#endif

/****************************************************************/
/*			Free the palettes, and give each of col_work's		*/
/*			lines its own										*/
/****************************************************************/
void Palette_Init( void )
{
	int i ;

	nlFreePaletteAll() ;
	for( i = 0 ; i < 16 ; i ++ ){
		col_work[i].pal_no = i ;
		col_work[i].cnt = 16 ;
		col_work[i].trans_flag = 0 ;
		col_work[i].unk_09 = 0 ;
		col_work[i].unk_0a = 0 ;
	}
}

/****************************************************************/
/*			Load the system's textures and forget the scenes'	*/
/*			models; in a game, scenes 9 and 21 load again		*/
/****************************************************************/
void Texture_Init( void )
{
	nlFreeCommonTextureAll() ;
	nlSetCommonTextureOffset( 0 ) ;
	nlDispStripLoadTexture( 0, sys_font_thd ) ;
	nlSetCommonTextureOffset( 1 ) ;
	nlSpriteLoadTexture( sys_spr_thd, 0 ) ;
	nlSetCommonTextureOffset( 0 ) ;
	nlSetCommonTextureOffset( 0 ) ;
	stage_head = NULL ;
	effect_head = NULL ;
	scene_head = NULL ;
	common_head = NULL ;
	join_head = NULL ;
	cont_head = NULL ;
	fade_head = NULL ;
	unk_0C224AA0 = NULL ;
	unk_0C224AA4 = NULL ;
	unk_0C224AA8 = NULL ;
	sprite_keep_flag = 0 ;
	if( Sys->play_mode == PLAY_GAME ){
		scene_load( SCENE_FADE ) ;
		scene_load( SCENE_JOIN ) ;
	}
}

/****************************************************************/
/*			The vertical blank									*/
/****************************************************************/
Sint32 vblank_func( void )
{
	vsync_flag = 1 ;
	nlLoadCorePaletteData() ;
	tex_req_send() ;
	return 0 ;
}

/****************************************************************/
/*			Wait for the vertical blank, or give up after		*/
/*			VSYNC_WAIT											*/
/****************************************************************/
void vsync_wait( void )
{
	Uint32 start ;
	Uint32 us ;

	start = syTmrGetCount() ;
	while( !vsync_flag ){
		us = syTmrDiffCount( start, syTmrGetCount() ) ;
		us = syTmrCountToMicro( us ) ;
		if( us > VSYNC_WAIT ) break ;
	}
}

/****************************************************************/
/*			Does nothing; never called							*/
/****************************************************************/
void sys_dummy( void )
{
}

/*==============================================================*/
/*	End of File.												*/
/*==============================================================*/
/* "sys_init.c" End of File	*/
