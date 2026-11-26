/* The network game's main: its steps and modes, the menus' keys, the screens' textures, and the
   console's network settings read. */
#include "dc.h"
#include "scr.h"

extern void *memset( void *s, int c, unsigned long n ) ;
extern void *memcpy( void *s1, const void *s2, unsigned long n ) ;
extern void nfInit( int mode ) ;
extern void game_start( int side ) ;	/* the home attract's: a side starts a game */
extern void scene_file_set( int no ) ;
extern void sdStrVolumeSetN( Uint8 vol ) ;	/* the song's volume */

/* the network library's settings (ntInf) */
extern Sint32 ntInfInit( void *work, Sint32 size ) ;
extern Sint32 ntInfGetNetworkInfo( void *info ) ;
extern void ntInfExit( void ) ;

/* the network game's other modules */
extern void net_name_list_clear( void ) ;
extern void tk_bg_set( void ) ;
extern Sint16 net_trg_ck( int key ) ;
extern void net_kbd_read( void ) ;
extern void net_wk_kill( void ) ;
extern void net_bgm_fade_out( int a, int b ) ;
extern void net_bgm_fade_in( int a, int b ) ;
extern void Sound_Heart_SYSTEM( int a, int b ) ;
extern void net_sel_move( Sint16 *p, int a, int b ) ;
extern void net_chat_nop( void ) ;
extern Sint32 netSetMenu_NetworkMode( void *work ) ;
extern Sint16 net_go_menu( void *work ) ;
extern Sint8 net_work_init( void ) ;
extern Sint32 modem_finish( void ) ;
extern Sint8 net_step( void ) ;
extern void modem_IO_sync_init( void ) ;
extern Sint8 match_IO_sync( void ) ;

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

void dcon_dummy( void ) ;
void dcon_task_init( void ) ;
Sint32 dcon_task( void ) ;
void net_quit( void ) ;
void net_restart( void ) ;
void net_back( void ) ;
void dcon_init( void ) ;
void net_1( void ) ;
void network_select_menu( void ) ;
void new_connect( void ) ;
void change_connect( void ) ;
void continue_connect( void ) ;
void rules_and_regulation( void ) ;
void mess_setting( void ) ;
void network_data_load( void ) ;
void network_rules_and_regulation( void ) ;
void network_connect( void ) ;
void Set_DirectModemError( Sint8 mes ) ;
void net_end( Uint8 mes ) ;
void net_sw_read( void ) ;
void net_char_load() ;	/* declared without its parameter: its callers pass an int */
void net_info_init( void ) ;
Sint32 net_info_ck( void ) ;

void dcon_dummy( void )
{
}

/* the network game's work set up */
void dcon_task_init( void )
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
Sint32 dcon_task( void )
{
	static void ( *net_jmp[] )( void ) = {
		dcon_init, net_1, network_select_menu, network_data_load, network_rules_and_regulation, network_connect, dcon_dummy, dcon_dummy, dcon_dummy,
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
			sdStrVolumeSetN( 0 ) ;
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
		net_char_load( 0 ) ;
		if( !net_bgm_on ){
			bgm_load( BGM_MENU ) ;
			sdStrVolumeSetN( 0 ) ;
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
			sdStrVolumeSetN( 0 ) ;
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
void dcon_init( void )
{
	if( LoadBusyCheck() ) return ;
	net_wk_kill() ;
	net_char_load( 0 ) ;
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
void network_select_menu( void )
{
	static void ( *net_2_jmp[] )( void ) = {
		new_connect, continue_connect, rules_and_regulation, change_connect, mess_setting,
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
		ret = netSetMenu_NetworkMode( &net_win_wk ) ;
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
void new_connect( void )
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

void change_connect( void )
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

void continue_connect( void )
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

void rules_and_regulation( void )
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
			net_char_load( net_w.r_no[4] = 0 ) ;	/* the step and the texture both 0 */
			break ;
		case -1 :
			break ;
		}
		break ;
	}
}

void mess_setting( void )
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
		switch( nwSetMenu_BalloonMessage( &net_menu_wk ) ){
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
		memory_card_move_init() ;
		break ;
	case 3 :
		if( memory_card_move( CARD_SYS | CARD_SAVE ) ){
			net_wk_kill() ;
			net_w.r_no[2] = 0 ;
			net_w.r_no[4] = 0 ;
			net_char_load( 0 ) ;
		} else {
			net_disp_set = 1 ;
			SysTransSet( scene_disp_c ) ;
		}
		break ;
	}
}

void network_data_load( void )
{
	net_w.r_no[1] ++ ;
	net_w.r_no[2] = 0 ;
	net_w.r_no[3] = 0 ;
	net_w.r_no[4] = 0 ;
}

void network_rules_and_regulation( void )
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
void network_connect( void )
{
	Sint8 ret ;

	switch( net_w.r_no[4] ){
	case 0 :
		switch( net_w.r_no[5] ){
		case 0 :
			net_wk_kill() ;
			net_w.r_no[5] ++ ;
			net_char_load( 1 ) ;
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
			modem_IO_sync_init() ;
			break ;
		case -1 :
			Set_DirectModemError( 37 ) ;
			break ;
		case -2 :
			Set_DirectModemError( 8 ) ;
			break ;
		case -20 :
		case -3 :
			Set_DirectModemError( 8 ) ;
			break ;
		case -4 :
			Set_DirectModemError( 10 ) ;
			break ;
		case -5 :
			Set_DirectModemError( 37 ) ;
			break ;
		case -6 :
			Set_DirectModemError( 8 ) ;
			break ;
		case -18 :
		case -7 :
			Set_DirectModemError( 7 ) ;
			break ;
		case -8 :
			net_end( 75 ) ;
			break ;
		case -9 :
			if( !modem_finish() ) net_restart() ;
			break ;
		case -10 :
			Set_DirectModemError( 68 ) ;
			break ;
		case -16 :
			Set_DirectModemError( 79 ) ;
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
		ret = match_IO_sync() ;
		if( ret < 0 ) Set_DirectModemError( 43 ) ;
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
			Work_init_all() ;
			Palette_Init() ;
			Texture_Init() ;
		}
		break ;
	case 3 :
		switch( net_w.r_no[5] ){
		case 0 :
			if( modem_finish() ) break ;
			net_w.r_no[5] ++ ;
			net_w.timer[0] = 900 ;
			screen_init() ;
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
			ret_lobby_init( 0 ) ;
			break ;
		}
		break ;
	case 4 :
		switch( net_w.r_no[5] ){
		case 0 :
			fade_set( 0xff000000, 1, 0 ) ;
			net_w.r_no[5] ++ ;
			net_wk_kill() ;
			tk_bg_set() ;
			net_w.timer[0] = 0 ;
			tk_disp_dialog( net_w.mes ) ;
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
			tk_bg_set() ;
			net_timer = 0 ;
			net_dial_left = 0 ;
			tk_disp_dialog2( 78, &net_dial_left ) ;
			fade_set( 0xff000000, 1, 0 ) ;
		case 1 :
			if( ++ net_timer < 32 ) break ;
			net_w.r_no[5] ++ ;
		case 2 :
			net_sel_move( &net_dial_left, 1, SEL_UD_STOP ) ;
			if( net_trg_ck( 0x1010 ) ){
				net_mes_decided = 1 ;
				Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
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
			if( net_dial_left == 0 ) ret_lobby_init( 0 ) ;
			else net_restart() ;
			break ;
		}
	}
}

/* the network game ends with a message */
void Set_DirectModemError( Sint8 mes )
{
	if( net_routine_0 == 21 ) net_end_code = 3 ;
	net_w.r_no[4] = 3 ;
	net_w.r_no[5] = 0 ;
	net_w.timer[0] = 600 ;
	net_wk_kill() ;
	tk_bg_set() ;
	tk_disp_dialog( mes ) ;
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
void net_char_load( Uint8 no )
{
	switch( no ){
	case 0 :
		Palette_Init() ;
		Texture_Init() ;
		scene_file_set( SCENE_NET_1 ) ;
		scene_file_set( SCENE_NET_COMMON ) ;
		scene_file_set( SCENE_COMMON ) ;
		nfInit( 2 ) ;
		ask_file_load() ;
		break ;
	case 1 :
		Palette_Init() ;
		Texture_Init() ;
		scene_file_set( SCENE_NET_2 ) ;
		scene_file_set( SCENE_NET_COMMON ) ;
		scene_file_set( SCENE_COMMON ) ;
		nfInit( 2 ) ;
		ask_file_load() ;
		break ;
	case 2 :
	case 3 :
		Palette_Init() ;
		Texture_Init() ;
		scene_file_set( SCENE_NET_RESULT ) ;
		scene_file_set( SCENE_COMMON ) ;
		nfInit( 2 ) ;
		break ;
	case 4 :
		Palette_Init() ;
		Texture_Init() ;
		scene_file_set( SCENE_NET_HELP ) ;
		scene_file_set( SCENE_COMMON ) ;
		nfInit( 2 ) ;
		break ;
	case 5 :
		Palette_Init() ;
		Texture_Init() ;
		scene_file_set( SCENE_NET_HOME ) ;
		scene_file_set( SCENE_COMMON ) ;
		nfInit( 2 ) ;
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
