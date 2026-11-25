/* The network game's main: its steps and modes, the menus' keys, the screens' textures, and the
   console's network settings read. */
#include "dc.h"
#include "scr.h"

extern void *memset( void *s, int c, unsigned long n ) ;
extern void *memcpy( void *s1, const void *s2, unsigned long n ) ;
extern void font_mode_set( int mode ) ;
extern void game_start( int side ) ;	/* the home attract's: a side starts a game */
extern void scene_file_set( int no ) ;
extern void s3l_vol_set( Uint8 vol ) ;	/* the song's volume */

/* the network library's settings (ntInf) */
extern Sint32 ntInfInit( void *work, Sint32 size ) ;
extern Sint32 ntInfGetNetworkInfo( void *info ) ;
extern void ntInfExit( void ) ;

/* the network game's other modules */
extern void net_name_list_clear( void ) ;
extern void net_bg_set( void ) ;
extern Sint16 net_trg_ck( int key ) ;
extern void net_kbd_read( void ) ;
extern void net_wk_kill( void ) ;
extern void net_bgm_fade_out( int a, int b ) ;
extern void net_bgm_fade_in( int a, int b ) ;
extern void net_se_req( int a, int b ) ;
extern void net_sel_move( Sint16 *p, int a, int b ) ;
extern void net_chat_nop( void ) ;
extern Sint32 net_mode_menu( void *work ) ;
extern Sint16 net_go_menu( void *work ) ;
extern Sint8 net_work_init( void ) ;
extern Sint32 net_mdm_close( void ) ;
extern Sint8 net_step( void ) ;
extern void net_game_init( void ) ;
extern Sint8 net_ready( void ) ;

extern NET_WIN net_win_wk ;
extern Uint8 net_mes_state ;
extern Uint8 net_kbd_open ;
extern Uint8 net_line_lost ;
extern Uint8 net_routine_0 ;
extern Uint8 net_routine_1 ;
extern Uint8 net_routine_2 ;
extern Uint8 net_routine_3 ;
extern Sint8 net_start_step ;
extern Uint8 net_login_kind ;
extern Sint16 net_timer ;
extern Sint16 net_dial_left ;
extern char net_target_id[8] ;
extern char net_my_mes[128] ;
extern Sint8 net_end_code ;
extern Uint8 unk_8C26C925 ;
extern NET_ROW unk_8C26D084[6] ;
extern NET_ROW unk_8C26D0F0[6] ;
extern Uint8 *net_file_p ;
extern Uint16 net_file_blocks ;
extern Uint32 net_file_size ;
extern Uint16 net_file_sent ;
extern Uint8 net_disp_set ;
extern Uint8 net_mes_decided ;

static Sint32 net_inf_ret ;	/* what ntInfInit gave */
static Uint8 unk_8C266694 ;	/* unused */
static NET_ROW unk_8C266695[6] ;
extern Sint32 net_info_ret ;	/* what reading the settings gave: 0 read, -3 none */
extern NET_INFO net_info ;
extern NET_INFO *net_info_p ;

void net_dummy( void ) ;
void net_init( void ) ;
Sint32 net_main( void ) ;
void net_quit( void ) ;
void net_restart( void ) ;
void net_back( void ) ;
void net_0( void ) ;
void net_1( void ) ;
void net_2( void ) ;
void net_2_0( void ) ;
void net_2_3( void ) ;
void net_2_1( void ) ;
void net_2_2( void ) ;
void net_2_4( void ) ;
void net_3( void ) ;
void net_4( void ) ;
void net_5( void ) ;
void net_err( Sint8 mes ) ;
void net_end( Uint8 mes ) ;
void net_sw_read( void ) ;
void net_tex_load() ;	/* declared without its parameter: its callers pass an int */
void net_info_init( void ) ;
Sint32 net_info_ck( void ) ;

void net_dummy( void )
{
}

/* the network game's work set up */
void net_init( void )
{
	memset( &net_w, 0, sizeof( net_w ) ) ;
	net_name_list_clear() ;
	net_bgm_on = 1 ;
	net_cont_sent = 0 ;
	net_file_p = ( Uint8 * )&replay_file ;
	net_file_sent = 0 ;
	net_file_size = 0x3980 ;
	net_file_blocks = 28 ;
	net_file_sent = 0x180 ;
}

/* the network game run a frame: 1 back to the menu, 2 to the title */
Sint32 net_main( void )
{
	static void ( *net_jmp[] )( void ) = {
		net_0, net_1, net_2, net_3, net_4, net_5, net_dummy, net_dummy, net_dummy,
	} ;

	net_sw_read() ;
	switch( net_w.r_no[0] ){
	case 0 :
		unk_8C26C925 = 0 ;
		net_kbd_open = 0 ;
		net_mes_state = 0 ;
		net_w.r_no[0] ++ ;
		pdKbdInit() ;
	case 1 :
		net_kbd_read() ;
		net_jmp[net_w.r_no[1]]() ;
		break ;
	case 2 :
		NET_R_NO_SET( 0, 0 ) ;
		NET_R_NO_SET( 4, 0 ) ;
		if( !net_bgm_on ){
			bgm_load( BGM_MENU ) ;
			s3l_vol_set( 0 ) ;
			net_bgm_fade_in( 30, 0 ) ;
			net_bgm_on = 1 ;
		}
		net_wk_kill() ;
		net_chat_nop() ;
		return 2 ;
	case 3 :
		NET_R_NO_SET( 0, 0x201 ) ;
		NET_R_NO_SET( 4, 0 ) ;
		net_kbd_open = 0 ;
		net_wk_kill() ;
		net_tex_load( 0 ) ;
		if( !net_bgm_on ){
			bgm_load( BGM_MENU ) ;
			s3l_vol_set( 0 ) ;
			net_bgm_fade_in( 30, 0 ) ;
			net_bgm_on = 1 ;
		}
		break ;
	case 4 :
		NET_R_NO_SET( 0, 0 ) ;
		NET_R_NO_SET( 4, 0 ) ;
		net_wk_kill() ;
		back_color_set( 1 ) ;
		net_chat_nop() ;
		if( !net_bgm_on ){
			bgm_load( BGM_MENU ) ;
			s3l_vol_set( 0 ) ;
			net_bgm_fade_in( 30, 0 ) ;
			net_bgm_on = 1 ;
		}
		return 1 ;
	}
	return 0 ;
}

void net_quit( void )
{
	net_w.r_no[0] = 2 ;
}

void net_restart( void )
{
	net_w.r_no[0] = 3 ;
}

void net_back( void )
{
	net_w.r_no[0] = 4 ;
}

/* the files loaded: the first screen's textures */
void net_0( void )
{
	if( load_ck() ) return ;
	net_wk_kill() ;
	net_tex_load( 0 ) ;
	/* the steps cleared, each with a zero of its own (+0) */
	net_routine_0 = +0 ;
	net_routine_1 = +0 ;
	net_routine_2 = +0 ;
	net_routine_3 = +0 ;
	net_w.r_no[1] ++ ;
	net_w.r_no[2] = +0 ;
	net_w.r_no[3] = +0 ;
	net_w.r_no[4] = +0 ;
	net_w.r_no[5] = +0 ;
}

void net_1( void )
{
	net_w.r_no[1] ++ ;
	net_w.r_no[2] = 0 ;
	net_w.r_no[3] = 0 ;
}

/* the network game's first menu, and the mode chosen there */
void net_2( void )
{
	static void ( *net_2_jmp[] )( void ) = {
		net_2_0, net_2_1, net_2_2, net_2_3, net_2_4,
	} ;
	Uint8 ret ;

	switch( net_w.r_no[2] ){
	case 0 :
		net_w.r_no[2] ++ ;
		net_w.r_no[3] = 0 ;
		net_w.r_no[4] = 0 ;
		net_end_code = 0 ;
		net_wk_kill() ;
		memset( &net_win_wk, 0, sizeof( net_win_wk ) ) ;
		memset( net_target_id, 0, 8 ) ;
		memset( net_my_mes, 0, sizeof( net_my_mes ) ) ;
		if( 0 ) memset( net_my_mes, 0, sizeof( net_my_mes ) ) ;	/* left out of the build */
		break ;
	case 1 :
		ret = net_mode_menu( &net_win_wk ) ;
		switch( ret ){
		case 0 :
			net_login_kind = 1 ;
			net_w.r_no[2] ++ ;
			net_w.r_no[3] = ret ;
			break ;
		case 1 :
			net_login_kind = 0 ;
			net_w.r_no[2] ++ ;
			net_w.r_no[3] = ret ;
			break ;
		case 3 :
			net_login_kind = 2 ;
			net_w.r_no[2] ++ ;
			net_w.r_no[3] = ret ;
			break ;
		case 2 :
		case 4 :
			net_w.r_no[2] ++ ;
			net_w.r_no[3] = ret ;
			break ;
		case 5 :
			net_quit() ;
			return ;
		}
		break ;
	case 2 :
		net_2_jmp[net_w.r_no[3]]() ;
		break ;
	}
}

/* the network's settings looked at */
void net_2_0( void )
{
	switch( net_w.r_no[4] ){
	case 0 :
		net_w.r_no[4] ++ ;
		net_wk_kill() ;
		memset( &net_menu_wk, 0, sizeof( net_menu_wk ) ) ;
		net_menu_wk.mode = 0 ;
	case 1 :
		switch( net_user_edit( &net_menu_wk ) ){
		case 0 :
			net_w.r_no[2] = 2 ;
			net_w.r_no[3] = 1 ;
			net_w.r_no[4] = 0 ;
			net_w.r_no[5] = 0 ;
			break ;
		case 1 :
			net_w.r_no[2] = 0 ;
			net_w.r_no[4] = 0 ;
			break ;
		}
		break ;
	}
}

void net_2_3( void )
{
	switch( net_w.r_no[4] ){
	case 0 :
		net_w.r_no[4] ++ ;
		net_wk_kill() ;
		memset( &net_menu_wk, 0, sizeof( net_menu_wk ) ) ;
		net_menu_wk.mode = 1 ;
	case 1 :
		switch( net_user_edit( &net_menu_wk ) ){
		case 0 :
			net_w.r_no[2] = 2 ;
			net_w.r_no[3] = 1 ;
			net_w.r_no[4] = 0 ;
			net_w.r_no[5] = 0 ;
			break ;
		case 1 :
			net_w.r_no[2] = 0 ;
			net_w.r_no[4] = 0 ;
			break ;
		}
		break ;
	}
}

void net_2_1( void )
{
	switch( net_w.r_no[4] ){
	case 0 :
		net_w.r_no[4] ++ ;
		net_wk_kill() ;
		memset( &net_win_wk, 0, sizeof( net_win_wk ) ) ;
	case 1 :
		net_w.r_no[1] ++ ;
		net_w.r_no[2] = 0 ;
		net_w.r_no[3] = 0 ;
		net_w.r_no[4] = 0 ;
		net_w.r_no[5] = 0 ;
		break ;
	}
}

void net_2_2( void )
{
	switch( net_w.r_no[4] ){
	case 0 :
		net_w.r_no[4] ++ ;
		net_wk_kill() ;
		memset( &net_menu_wk, 0, sizeof( net_menu_wk ) ) ;
	case 1 :
		switch( help_main( &net_menu_wk ) ){
		case 0 :
			net_wk_kill() ;
			net_w.r_no[2] = 0 ;
			net_tex_load( net_w.r_no[4] = 0 ) ;	/* the step and the texture both 0 */
			break ;
		case -1 :
			break ;
		}
		break ;
	}
}

void net_2_4( void )
{
	Uint32 i ;

	switch( net_w.r_no[4] ){
	case 0 :
		net_w.r_no[4] ++ ;
		net_wk_kill() ;
		memset( &net_menu_wk, 0, sizeof( net_menu_wk ) ) ;
		memset( unk_8C266695, 0, sizeof( unk_8C266695 ) ) ;
		for( i = 0 ; i < 6 ; i ++ ){
			memcpy( unk_8C26D084[i].text, unk_8C26D0F0[i].text, sizeof( unk_8C26D084[i].text ) ) ;
			memcpy( unk_8C266695[i].text, unk_8C26D0F0[i].text, sizeof( unk_8C266695[i].text ) ) ;
		}
	case 1 :
		switch( net_six_edit( &net_menu_wk ) ){
		case 1 :
			net_w.r_no[4] ++ ;
			return ;
		case -2 :
			net_w.r_no[2] = 0 ;
			net_w.r_no[4] = 0 ;
			return ;
		}
		break ;
	case 2 :
		net_w.r_no[4] ++ ;
		card_init() ;
		break ;
	case 3 :
		if( card_main( CARD_SYS | CARD_SAVE ) ){
			net_wk_kill() ;
			net_w.r_no[2] = 0 ;
			net_w.r_no[4] = 0 ;
			net_tex_load( 0 ) ;
		} else {
			net_disp_set = 1 ;
			SysTransSet( scene_disp_c ) ;
		}
		break ;
	}
}

void net_3( void )
{
	net_w.r_no[1] ++ ;
	net_w.r_no[2] = 0 ;
	net_w.r_no[3] = 0 ;
	net_w.r_no[4] = 0 ;
}

void net_4( void )
{
	switch( net_w.r_no[2] ){
	case 0 :
		net_w.r_no[2] ++ ;
		net_wk_kill() ;
		memset( &net_win_wk, 0, sizeof( net_win_wk ) ) ;
	case 1 :
		switch( net_go_menu( &net_win_wk ) ){
		case 1 :
			net_w.r_no[1] ++ ;
			net_w.r_no[2] = 0 ;
			net_w.r_no[3] = 0 ;
			net_w.r_no[4] = 0 ;
			net_w.r_no[5] = 0 ;
			break ;
		case 2 :
			net_w.r_no[1] = 2 ;
			net_w.r_no[2] = 0 ;
			net_w.r_no[3] = 0 ;
			net_w.r_no[4] = 0 ;
			net_w.r_no[5] = 0 ;
			break ;
		}
		break ;
	}
}

/* the connection, the game over the network, and the ways it ends */
void net_5( void )
{
	Sint8 ret ;

	switch( net_w.r_no[4] ){
	case 0 :
		switch( net_w.r_no[5] ){
		case 0 :
			net_wk_kill() ;
			net_w.r_no[5] ++ ;
			net_tex_load( 1 ) ;
			net_work_init() ;
			net_line_lost = 0 ;
			memset( &net_win_wk, 0, sizeof( net_win_wk ) ) ;
			net_bgm_fade_out( 30, 0 ) ;
			net_w.timer[0] = 32 ;
			break ;
		case 1 :
			if( -- net_w.timer[0] > 0 ) break ;
			net_bgm_on = 0 ;
			net_w.r_no[4] ++ ;
			net_w.r_no[5] = 0 ;
			break ;
		}
		break ;
	case 1 :
		ret = net_step() ;
		switch( ret ){
		case 0 :
			break ;
		case 1 :
		case 2 :
			break ;
		case 3 :
			net_w.r_no[4] ++ ;
			net_game_init() ;
			break ;
		case -1 :
			net_err( 37 ) ;
			break ;
		case -2 :
			net_err( 8 ) ;
			break ;
		case -20 :
		case -3 :
			net_err( 8 ) ;
			break ;
		case -4 :
			net_err( 10 ) ;
			break ;
		case -5 :
			net_err( 37 ) ;
			break ;
		case -6 :
			net_err( 8 ) ;
			break ;
		case -18 :
		case -7 :
			net_err( 7 ) ;
			break ;
		case -8 :
			net_end( 75 ) ;
			break ;
		case -9 :
			if( !net_mdm_close() ) net_restart() ;
			break ;
		case -10 :
			net_err( 68 ) ;
			break ;
		case -16 :
			net_err( 79 ) ;
			break ;
		case -11 :
			net_back() ;
			break ;
		case -12 :
			net_w.timer[0] = 0 ;
			net_w.r_no[4] = 14 ;
			net_w.r_no[5] = 0 ;
			break ;
		case -13 :
			net_end( 41 ) ;
			break ;
		case -14 :
			net_end( 8 ) ;
			break ;
		case -15 :
			break ;
		case -17 :
			net_end( 80 ) ;
			break ;
		case -19 :
			net_end( 54 ) ;
			break ;
		}
		return ;
	case 2 :
		ret = net_ready() ;
		if( ret < 0 ) net_err( 43 ) ;
		if( net_start_step == 5 ){
			Sys->routine_0 = 1 ;
			Sys->routine_1 = 0 ;
			Sys->game_timer = 0 ;
			Sys->vblank_cnt = 0 ;
			Sys->no_challenge_flag = 1 ;
			Sys->event_flag = 1 ;
			Sys->cont_enable = 0 ;
			Sys->pause_side = 3 ;
			game_start( 3 ) ;
			work_init() ;
			Palette_Init() ;
			Texture_Init() ;
		}
		break ;
	case 3 :
		switch( net_w.r_no[5] ){
		case 0 :
			if( net_mdm_close() ) break ;
			net_w.r_no[5] ++ ;
			net_w.timer[0] = 900 ;
			fade_init() ;
			break ;
		case 1 :
			if( -- net_w.timer[0] > 540 ) break ;
			if( -- net_w.timer[0] >= 0 && !net_trg_ck( 0x1010 ) ) break ;
			net_w.r_no[5] ++ ;
			net_w.timer[0] = 20 ;
			fade_set( 0xff000000, 20, 1 ) ;
			break ;
		case 2 :
			if( -- net_w.timer[0] > 0 ) break ;
			net_line_lost = 0 ;
			net_game_end( 0 ) ;
			break ;
		}
		break ;
	case 4 :
		switch( net_w.r_no[5] ){
		case 0 :
			fade_set( 0xff000000, 1, 0 ) ;
			net_w.r_no[5] ++ ;
			net_wk_kill() ;
			net_bg_set() ;
			net_w.timer[0] = 0 ;
			net_mes_set( net_w.mes ) ;
			break ;
		case 1 :
			net_w.timer[0] ++ ;
			if( net_w.timer[0] >= 480 ){
				net_w.r_no[5] ++ ;
				net_w.timer[0] = 20 ;
				fade_set( -1, 20, 1 ) ;
			}
			else if( net_w.timer[0] >= 60 && net_trg_ck( KEY_MK ) || net_trg_ck( 0x1010 ) ){
				net_w.r_no[5] ++ ;
				net_w.timer[0] = 20 ;
				fade_set( -1, 20, 1 ) ;
			}
			break ;
		case 2 :
			if( -- net_w.timer[0] > 0 ) break ;
			net_restart() ;
			break ;
		}
		break ;
	case 14 :
		switch( net_w.r_no[5] ){
		case 0 :
			net_w.r_no[5] ++ ;
			net_wk_kill() ;
			net_bg_set() ;
			net_timer = 0 ;
			net_dial_left = 0 ;
			net_mes_set_pict( 78, &net_dial_left ) ;
			fade_set( 0xff000000, 1, 0 ) ;
		case 1 :
			if( ++ net_timer < 32 ) break ;
			net_w.r_no[5] ++ ;
		case 2 :
			net_sel_move( &net_dial_left, 1, SEL_UD_STOP ) ;
			if( net_trg_ck( 0x1010 ) ){
				net_mes_decided = 1 ;
				net_se_req( 0, NET_SE_DECIDE ) ;
				net_timer = 16 ;
				net_w.r_no[5] ++ ;
			}
			break ;
		case 3 :
			if( -- net_timer > 0 ) break ;
			net_w.r_no[5] ++ ;
			net_w.timer[0] = 20 ;
			if( !net_dial_left ) fade_set( 0xff000000, 20, 1 ) ;
			else fade_set( -1, 20, 1 ) ;
			break ;
		case 4 :
			if( -- net_w.timer[0] > 0 ) break ;
			if( net_dial_left == 0 ) net_game_end( 0 ) ;
			else net_restart() ;
			break ;
		}
	}
}

/* the network game ends with a message */
void net_err( Sint8 mes )
{
	if( net_routine_0 == 21 ) net_end_code = 3 ;
	net_w.r_no[4] = 3 ;
	net_w.r_no[5] = 0 ;
	net_w.timer[0] = 600 ;
	net_wk_kill() ;
	net_bg_set() ;
	net_mes_set( mes ) ;
	fade_set( 0xff000000, 1, 0 ) ;
}

/* the message shown, then back to the menu */
void net_end( Uint8 mes )
{
	net_w.r_no[4] = 4 ;
	net_w.r_no[5] = 0 ;
	net_w.mes = mes ;
}

/* the sides' keys for the menus: the R trigger as the A button */
void net_sw_read( void )
{
	net_pad[0].old = net_pad[0].on ;
	net_pad[0].on = sw_work[0].now ;
	net_pad[0].on &= 0x877f ;
	if( port_peri[0]->support & 0x101 ){
		if( net_pad[0].on & 0x40 ) net_pad[0].on = net_pad[0].on & 0xffbf | 0x1000 ;
		if( net_pad[0].old & 0x40 ) net_pad[0].old = net_pad[0].old & 0xffbf | 0x1000 ;
	}
	net_pad[0].trg = ~net_pad[0].old & net_pad[0].on ;
	net_pad[1].on = sw_work[1].now ;
	net_pad[1].old = sw_work[1].old ;
	if( port_peri[1]->support & 0x101 ){
		if( net_pad[1].on & 0x40 ) net_pad[1].on = net_pad[0].on & 0xffbf | 0x1000 ;
		if( net_pad[1].old & 0x40 ) net_pad[1].old = net_pad[0].old & 0xffbf | 0x1000 ;
	}
	net_pad[1].trg = ~net_pad[1].old & net_pad[1].on ;
}

/* the textures of the network game's screens */
void net_tex_load( Uint8 no )
{
	switch( no ){
	case 0 :
		Palette_Init() ;
		Texture_Init() ;
		scene_file_set( SCENE_NET_1 ) ;
		scene_file_set( SCENE_NET_COMMON ) ;
		scene_file_set( SCENE_COMMON ) ;
		font_mode_set( 2 ) ;
		ask_file_load() ;
		break ;
	case 1 :
		Palette_Init() ;
		Texture_Init() ;
		scene_file_set( SCENE_NET_2 ) ;
		scene_file_set( SCENE_NET_COMMON ) ;
		scene_file_set( SCENE_COMMON ) ;
		font_mode_set( 2 ) ;
		ask_file_load() ;
		break ;
	case 2 :
	case 3 :
		Palette_Init() ;
		Texture_Init() ;
		scene_file_set( SCENE_NET_RESULT ) ;
		scene_file_set( SCENE_COMMON ) ;
		font_mode_set( 2 ) ;
		break ;
	case 4 :
		Palette_Init() ;
		Texture_Init() ;
		scene_file_set( SCENE_NET_HELP ) ;
		scene_file_set( SCENE_COMMON ) ;
		font_mode_set( 2 ) ;
		break ;
	case 5 :
		Palette_Init() ;
		Texture_Init() ;
		scene_file_set( SCENE_NET_HOME ) ;
		scene_file_set( SCENE_COMMON ) ;
		font_mode_set( 2 ) ;
		ask_file_load() ;
		break ;
	}
}

/* the console's network settings read */
void net_info_init( void )
{
	net_info_ret = -3 ;
	if( ( net_inf_ret = ntInfInit( 0, 0 ) ) == 0 ){
		net_info_ret = ntInfGetNetworkInfo( &net_info_p ) ;
		if( net_info_ret != -3 ){
			net_info = *net_info_p ;
			net_info_p = &net_info ;
		}
		ntInfExit() ;
	}
}

/* the console has network settings */
Sint32 net_info_ck( void )
{
	if( net_info_ret == 0 ) return 1 ;
	return 0 ;
}

/* the words a name may not be (name_code's) */
char *ng_word_tbl[54] = {
	"", "AHO", "AHOAHO", "SEX", "SEXSEX", "HIV", "HIVHIV", "FUC", "FUCFUC",
	"FUK", "FUKFUK", "ASS", "ASSASS", "AUM", "AUMAUM", "DIE", "DIEDIE", "ETA",
	"ETAETA", "IRA", "IRAIRA", "OSI", "OSIOSI", "OSHI", "OSHIOSHI", "PEE", "PEEPEE",
	"PIS", "PISPIS", "PLO", "PLOPLO", "AAA", "AAAA", "AAAAA", "AAAAAA", "AAAAAAA",
	"AAAAAAAA", "666", "KKK", "XXX", "FUCK", "FUCKFUCK", "FUCKYOU", "KILL", "KILLKILL",
	"KILLYOU", "BITCH", "OMEKO", "OMECO", "OMANKO", "OMANCO", "CHINKO", "CHINCO", "KINTAMA"
} ;
