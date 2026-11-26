/* A scene that shows scene 19's picture for 300 frames, fades it out and goes on to the game
   over. Nothing in the game starts it. */
#include "system.h"
#include "work.h"
#include "player.h"
#include "scr.h"

#ifdef TARGET_DC
extern void scene_file_req( int no ) ;
#endif

void pict_main( void ) ;
static void pict_0( void ) ;
static void pict_1( void ) ;
static void pict_2( void ) ;
static void pict_ef( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			The scene, run each frame							*/
/****************************************************************/
void pict_main( void )
{
	static void ( *pict_jmp[3] )( void ) = {
		pict_0, pict_1, pict_2,
	} ;

	pict_jmp[Sys->routine_0]() ;
	Work_move( 5 ) ;
	SysTransSet( scene_disp_e ) ;
}

/*==============================================================*/
/*			The start, with the picture's files					*/
/*==============================================================*/
static void pict_0( void )
{
	PLAYER_WORK *ew ;

	if( LoadBusyCheck() ) return ;
	Sys->routine_0 ++ ;
	Sys->routine_1 = Sys->routine_2 = Sys->routine_3 = Sys->timer0 = Sys->timer1 = Sys->timer2 = Sys->timer3 = Sys->timer4 = Sys->timer5 = Sys->timer6 = Sys->timer7 = 0 ;
	Sys->entry_stop = 1 ;
	Sys->name_stop = 1 ;
	Palette_Init() ;
	Texture_Init() ;
	Work_init_all() ;
	load_init() ;
#ifdef CVS2_REV2
	if( Sys->low_mem ){
		scene_file_req( SCENE_RESULT_1 ) ;
		scene_file_req( SCENE_RESULT_2 ) ;
	}
#endif
	cam_init( 0 ) ;
	back_color_set( 0 ) ;
	fog_init( 0 ) ;
	light_set( 0 ) ;
	screen_init() ;
	scene_file_set( SCENE_PICT ) ;
	Sys->timer0 = 300 ;
	if( ( ew = Pull_work( 0, 5, 0 ) ) != 0 ) ew->work_func = pict_ef ;
}

/*==============================================================*/
/*			The picture's time, then its fade					*/
/*==============================================================*/
static void pict_1( void )
{
	if( -- Sys->timer0 >= 0 ) return ;
	Sys->routine_0 ++ ;
	fade_set( 0xff000000, 16, 1 ) ;
}

/*==============================================================*/
/*			The fade done: on to the game over					*/
/*==============================================================*/
static void pict_2( void )
{
	if( fade_cnt() ) return ;
	Work_init_all() ;
	Sys->scene_no = 5 ;
	Sys->routine_0 = 0 ;
	Sys->routine_1 = 0 ;
	Sys->routine_2 = 0 ;
	Sys->routine_3 = 0 ;
	Sys->exit_flag = 0 ;
	Sys->play_side = 0 ;
}

/* the picture: the scene's first model */
static void pict_ef( PLAYER_WORK *ew )
{
	if( ew->routine_0 ) return ;
	ew->routine_0 ++ ;
	ew->disp_flag = 1 ;
	ew->obj_no = 0 ;
	ew->obj = scene_head->obj[0] ;
}
