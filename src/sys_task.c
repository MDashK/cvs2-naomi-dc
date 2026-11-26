/* The system's work set up, and its frame: the system task Sys->task_no picks, unless it is held
   this frame, then the palettes and the font. */
#include "system.h"
#include "work.h"
#include "scr.h"

extern void *memset( void *s, int c, unsigned long n ) ;
#ifdef TARGET_DC
extern void home_menu( void ) ;
#endif

static void sys_task( void ) ;

/****************************************************************/
/*			Sys cleared, and the system's work started			*/
/****************************************************************/
void sys_work_init( void )
{
	Sys = &sys_work ;
	memset( &sys_work, 0, SYS_HALF ) ;
	Sys->play_mode = PLAY_INIT ;
	Sys->monitor_31k = 0 ;
	Sys->cable_type = 1 ;
	Sys->attract_step = 0 ;
#ifdef TARGET_DC
	Sys->low_mem = 1 ;
#else
	Sys->low_mem = 0 ;
#endif
#ifdef CVS2_REV2
	memset( patch_buf, 0, sizeof( patch_buf ) ) ;
#endif
	unk_0C254BEC = 6 ;
	unk_0C254BED = 0 ;
	unk_0C254BEE = 0 ;
	task_wait = 3 ;
	unk_0C225144 = 0 ;
	unk_0C225145 = 0 ;
	stage_no = 0 ;
	dbg_mode = 0 ;
	tex_req_no = 0 ;
	sprite_keep_flag = 0 ;
	Sys->unk_23 = 0 ;
	cam_init( 0 ) ;
	back_color_set( 0 ) ;
	light_set( 0 ) ;
	fog_init( 0 ) ;
	dbg_flag_init() ;
	Sys->unk_20 = 0 ;
	Rank_work_init() ;
	Work_init_all_all() ;
}

/****************************************************************/
/*			The system's frame									*/
/****************************************************************/
void System_Main( void )
{
	if( !Sys->task_stop ) sys_task() ;
	Sys->task_stop = 0 ;
	col_send() ;
	if( sprite_keep_flag ) font_tex_send() ;
}

/*==============================================================*/
static void sys_task( void )
{
	static void ( *sys_task_jmp[] )( void ) = {
		task_init,
		task_attract,
		task_game,
#ifdef TARGET_DC
		home_menu,
#else
		test_mode_jump,
#endif
	} ;

#ifdef CVS2_REV2
	SysTransReset() ;
	if( !task_wait ){
#else
	if( !task_wait ){
		SysTransReset() ;
#endif
		sys_task_jmp[Sys->task_no]() ;
		fade_move() ;
	}
	vib_move() ;
}
