/* The network game over the modem alone: the modem opened and closed, its set-up script sent, a
   number dialled or a call answered, the line's delay measured by PING and PONG, and both sides
   made ready to start. */
#include "dc.h"
#include "system.h"
#include "scr.h"
#include "font.h"
#include "key.h"

/* SHC's built-in */
#define strcpy( s1, s2 )	_builtin_strcpy( s1, s2 )
#define strcmp( s1, s2 )	_builtin_strcmp( s1, s2 )

extern Sint8 net_my_side ;	/* in a network game, the side that is this console's */
extern Uint32 random( void ) ;
extern unsigned long strlen( const char *s ) ;
extern char *strcat( char *s1, const char *s2 ) ;
extern int strncmp( const char *s1, const char *s2, unsigned long n ) ;
extern void *memcpy( void *s1, const void *s2, unsigned long n ) ;
extern int sprintf( char *s, const char *fmt, ... ) ;

extern Uint16 net_frame ;	/* the frame both sides play */
extern Uint16 net_frame_recv[2] ;	/* each side's next frame received */
extern Uint8 net_key_wait_cnt ;
extern Uint8 net_key_waiting ;
extern Sint16 net_wait_timer ;
extern Sint8 net_outside_flag ;	/* an outside line is dialled first */
extern char net_outside_no[] ;	/* its number */
extern Sint8 net_dial_type ;	/* the dial type: 0 tone, 1 pulse */
extern Sint8 net_redial_cnt ;	/* the redials left */
extern Uint8 net_line_up ;	/* the line is open */
extern Uint8 net_routine_0 ;	/* the connection's step */
extern Uint8 net_routine_1 ;	/* the step within it */
extern Uint8 net_routine_2 ;
extern Uint8 net_routine_3 ;
extern Uint8 net_routine_4 ;
extern Uint8 net_routine_5 ;
extern Uint8 net_redial_step ;	/* the redial's step */
extern Uint8 net_close_step ;	/* the modem's closing step */
extern Sint8 net_conn_stat ;	/* how the connection went: below 0 why it failed */
extern Sint8 net_start_step ;	/* the start's step: 5 both sides ready */
extern Sint16 net_step_timer ;	/* the step's timer */
extern Sint16 unk_8C269E94 ;
extern Sint8 net_dial_mode ;	/* 1 this side dials, 2 it answers */
extern Sint32 net_hn ;		/* the network's handle */
extern Uint8 net_mdm_opened ;	/* the modem is open */
extern Uint8 net_connected ;	/* a call is connected */
extern Uint8 net_mes_recv_len ;
extern Sint8 net_first_side ;	/* this side is the first */
extern Uint8 net_side_flag[2] ;
extern char net_dial_no[] ;	/* the number dialled */
extern char *net_script_p ;	/* where the modem's set-up script has been read to */
extern char net_cmd_echo[] ;	/* the last command sent, as the modem echoes it */
extern char net_rx_part[64] ;	/* the bytes read from the modem, not yet a line */
extern Sint8 net_rx_part_len ;	/* the bytes in net_rx_part */
extern char net_rx_line[] ;	/* the line received */
extern Uint8 net_rx_line_len ;	/* its length */
extern char *net_mdm_scripts[3] ;	/* the modem's set-up scripts */
extern Uint8 net_mdm_kind ;
extern Uint16 *net_word_send_p ;	/* the words to send with the keys */
extern Uint16 *net_word_recv_p ;	/* where the words received go */
extern Uint8 net_word_left ;	/* the bytes left to send */
extern Uint8 net_no_outside ;	/* the outside line's number is not dialled */
extern Uint8 net_answered ;	/* the call was answered */
extern Uint16 net_ping_time[8] ;	/* the PINGs' times, then their mean in the first three: [0] counted down by
					   net_ping_wait, [1] the frames before the start, [2] the frames the keys are sent ahead */
extern Uint8 net_ping_cnt ;	/* the PINGs made */
extern Uint8 unk_8C26A12E ;
extern Uint16 net_mes_recv[10] ;	/* the message received */
extern Uint16 net_mes_send[10] ;	/* the message sent */
extern SW_WORK net_game_sw[2] ;	/* each side's keys in the network game */
extern SW_WORK net_game_sw2[2] ;	/* and their second set */
extern NET_KEY net_key_buf[2][64] ;	/* each side's keys of the last 64 frames */
extern Sint8 net_end_code ;
extern char net_fight_time[] ;
extern void net_game_frame( void ) ;
extern void net_line_open( void ) ;
extern void net_server_open( void ) ;
extern void net_line_close( void ) ;
extern void net_line_cut( void ) ;
extern Uint8 net_line_lost ;	/* the line was lost */
extern Sint16 net_timer ;	/* the end's timer */
extern Sint16 net_dial_left ;
extern Sint16 net_timer2 ;
extern Uint8 net_pad_kind[2] ;	/* each side's pad's kind */
extern Uint8 net_my_pad_kind ;	/* this side's pad's kind */
extern char net_rx_buf[256] ;	/* the bytes read from the modem */
extern char *net_rx_p ;	/* the next of them */
extern Sint8 net_cont_cur[2] ;	/* each side's cursor after the game: 0 play again, 1 end */
extern Sint8 net_cont_ans[2] ;	/* each side's choice: 1 play again, 2 end */
extern Sint16 net_cont_timer ;	/* the frames left to choose */
extern Uint8 net_match_games ;	/* the games played before the match ends */
extern Sint8 net_cursor ;
extern Uint16 net_total_games, net_total_win, net_total_lose, net_total_draw ;	/* the totals kept */
extern Uint16 net_game_cnt ;	/* the games played */
extern Uint16 net_win_cnt, net_lose_cnt, net_draw_cnt ;	/* won, lost and drawn */
extern Uint16 net_my_win, net_my_lose, net_my_draw, net_my_games ;
extern Uint16 net_riv_win, net_riv_lose, net_riv_draw ;
extern char net_riv_id[] ;	/* the rival's name */
extern char net_riv_handle[] ;
extern Sint8 net_mdm_loaded, net_sys_port, net_sys_slot ;
extern Uint8 net_mes_decided ;
extern Uint8 net_kbd_open ;

extern void net_sw_read( void ) ;
extern void net_tex_load( Uint8 no ) ;
extern void net_err( Sint8 mes ) ;
extern void net_wk_kill( void ) ;
extern void net_bg_set( void ) ;
extern Sint16 net_trg_ck( int key ) ;
extern void net_bgm_fade_out2( int a, int b ) ;
extern void net_bgm_fade_in( int a, int b ) ;
extern void net_se_req( int a, int b ) ;
extern void net_sel_move( Sint8 *p, int a, int b ) ;
extern void net_after_page_set( void ) ;
extern Sint32 replay_save_main( void ) ;

static Uint8 net_cont_ret ;	/* what the game's end gives back */
static Uint8 net_mdm_wait ;	/* frames before the modem's work is run */
static Sint8 net_lost_cnt ;	/* frames the lost line is waited for */
static NET_REC net_rec_keep[50] ;	/* the rivals as they were */

void net_idle_set( void ) ;
void net_idle_0( void ) ;
void net_idle_1( void ) ;
void net_mdm_open( void ) ;
Sint32 net_mdm_close( void ) ;
void net_mdm_cut( void ) ;
Sint8 net_work_init( void ) ;
void net_ppp_start( void ) ;
void net_mdm_init( void ) ;
void net_mdm_redial( void ) ;
void net_mdm_exec( void ) ;
void net_mdm_retry( void ) ;
void net_mdm_script( void ) ;
void net_mdm_dial_wait( void ) ;
void net_mdm_connect( void ) ;
void net_ping( void ) ;
void net_pong( void ) ;
void net_ping_wait( void ) ;
void net_play( void ) ;
void net_error_end( void ) ;
void net_step_disp( void ) ;
Sint8 net_step( void ) ;
void net_game_init( void ) ;
Sint8 net_ready( void ) ;
void net_key_send( Uint16 sw0, Uint16 sw1 ) ;
Sint32 net_key_recv( void ) ;
Sint32 net_line_get( void ) ;

void net_idle_set( void )
{
	net_routine_0 = 17 ;
	net_routine_5 = 0 ;
}

void net_idle_0( void )
{
}

void net_idle_1( void )
{
}

/* the modem opened: eight bits, no parity, one stop bit, 115200 */
void net_mdm_open( void )
{
	MDM_PRM prm ;
	Sint32 hn ;

	if( mdm_init() == -2 ){
		net_mdm_opened = 0 ;
		return ;
	}
	prm.len = 1 ;
	prm.parity = 0 ;
	prm.stop = 0 ;
	prm.speed = 6 ;
	prm.unk_00 = 0 ;
	hn = mdm_open( &prm ) ;
	if( hn == -1 || hn == -2 ) net_mdm_opened = 0 ;
	else net_mdm_opened = 1 ;
}

/* the modem closed a step at a time: the line still open while it is */
Sint32 net_mdm_close( void )
{
	if( !net_mdm_opened ) return 0 ;
	switch( net_close_step ){
	case 0 :
		if( net_close( net_hn ) != -2 ) net_close_step ++ ;
		else break ;
	case 1 :
		if( net_finish() != -2 ) net_close_step ++ ;
		else break ;
	case 2 :
		net_mdm_opened = net_line_up = net_connected = 0 ;
	}
	return net_line_up ;
}

/* the modem closed at once */
void net_mdm_cut( void )
{
	if( net_mdm_opened ){
		net_close( net_hn ) ;
		net_finish() ;
		net_mdm_opened = net_line_up = net_connected = 0 ;
	}
}

/* the connection's work cleared */
Sint8 net_work_init( void )
{
	Sint32 i, j ;

	net_routine_0 = 0 ;
	net_routine_1 = 0 ;
	net_routine_2 = 0 ;
	net_routine_3 = 0 ;
	net_routine_4 = 0 ;
	net_close_step = 0 ;
	net_routine_5 = 0 ;
	net_conn_stat = 0 ;
	net_start_step = 0 ;
	unk_8C269E94 = 0 ;
	net_wait_timer = 0 ;
	unk_8C26A12E = 0 ;
	net_mes_recv_len = 0 ;
	net_key_wait_cnt = 1 ;
	net_key_waiting = 0 ;
	net_line_up = 0 ;
	net_connected = 0 ;
	net_frame = 1 ;
	for( i = 0 ; i < 2 ; i ++ ) net_frame_recv[i] = 1 ;
	for( i = 0 ; i < 8 ; i ++ ){
		net_mes_send[i] = net_mes_recv[i] = 0 ;
	}
	for( i = 0 ; i < 2 ; i ++ ){
		net_game_sw[i].off = 0 ;
		net_game_sw[i].on = 0 ;
		net_game_sw[i].now = 0 ;
		net_game_sw[i].old = 0 ;
		net_side_flag[i] = net_game_sw[i].rep = net_game_sw[i].rep_cnt = 0 ;
		for( j = 0 ; j < 64 ; j ++ ){
			net_key_buf[i][j].sw_work = 0xffff ;
			net_key_buf[i][j].sw_copy = 0xffff ;
		}
	}
	net_word_recv_p = 0 ;
	net_word_send_p = 0 ;
	net_word_left = 0 ;
	return 0 ;
}

void net_ppp_start( void )
{
	net_routine_0 = 1 ;
}

/* the modem opened, closing it first if it was, and its set-up script chosen */
void net_mdm_init( void )
{
	if( net_mdm_opened ){
		if( net_mdm_close() ) return ;
		else net_close_step = 0 ;
	}
	net_mdm_open() ;
	if( !net_mdm_opened ){
		net_routine_0 = 21 ;
		net_conn_stat = -1 ;
		return ;
	}
	net_redial_cnt = 5 ;
	mdm_str_set( net_mdm_kind ) ;
	if( net_dial_mode == 1 ){
		if( net_outside_flag && net_outside_no[0] ) net_script_p = net_mdm_scripts[1] ;
		else net_script_p = net_mdm_scripts[0] ;
	} else {
		net_script_p = net_mdm_scripts[2] ;
	}
	net_rx_line_len = 0 ;
	net_rx_line[0] = 0 ;
	net_rx_part_len = 0 ;
	net_rx_part[0] = 0 ;
	net_routine_0 ++ ;
	net_routine_1 = 0 ;
	net_conn_stat = 0 ;
	net_mdm_wait = 0 ;
}

/* the modem closed, a wait, and opened again to dial again */
void net_mdm_redial( void )
{
	switch( net_redial_step ){
	case 0 :
		if( net_mdm_opened ){
			if( !net_mdm_close() ){
				net_redial_step ++ ;
				net_close_step = 0 ;
				net_step_timer = 180 ;
			}
		} else {
			net_redial_step ++ ;
			net_close_step = 0 ;
			net_step_timer = 20 ;
		}
		break ;
	case 1 :
		if( -- net_step_timer <= 0 ) net_redial_step ++ ;
		break ;
	case 2 :
		net_mdm_open() ;
		if( !net_mdm_opened ){
			net_routine_0 = 21 ;
			net_conn_stat = -1 ;
			return ;
		}
		mdm_str_set( net_mdm_kind ) ;
		if( net_dial_mode == 1 ){
			if( net_outside_flag && net_outside_no[0] ) net_script_p = net_mdm_scripts[1] ;
			else net_script_p = net_mdm_scripts[0] ;
		} else {
			net_script_p = net_mdm_scripts[2] ;
		}
		net_routine_0 = 9 ;
		net_routine_1 = 0 ;
		net_conn_stat = 0 ;
		net_mdm_wait = 0 ;
		break ;
	}
}

void net_mdm_exec( void )
{
	if( net_mdm_wait ) net_mdm_wait -- ;
	else if( mdm_exec( net_hn ) == 0 ) net_routine_0 ++ ;
}

/* dialled again, or given up when the redials are spent */
void net_mdm_retry( void )
{
	if( -- net_redial_cnt < 0 ){
		net_conn_stat = -10 ;
		net_routine_0 = 21 ;
		return ;
	} else {
		net_routine_0 = 19 ;
		net_redial_step = 0 ;
	}
}

/* the set-up script: each "s" line sent and its OK waited for, then the number dialled at "xx" */
void net_mdm_script( void )
{
	char buf[64] ;
	Sint32 sent[1] ;	/* set and never read */
	char *p ;
	Sint32 i, len, n ;

	if( net_routine_1 == 0 ){
		if( strncmp( net_script_p, "s ", 2 ) == 0 ){
			net_script_p += 2 ;
			i = 0 ;
			while( *net_script_p != '\n' ){
				buf[i ++] = *net_script_p ;
				net_script_p ++ ;
			}
			net_script_p ++ ;
			buf[i] = 0 ;
			strcpy( net_cmd_echo, buf ) ;
			strcat( buf, "\r\n" ) ;
			sent[0] = 0 ;
			len = strlen( buf ) ;
			p = buf ;
			if( len ){
				do {
					n = mdm_write( net_hn, p, len ) ;
					if( n == -1 || n == -2 ) net_mdm_retry() ;
					len -= n ;
					p += n ;
				} while( n != len ) ;
			}
			if( 0 ) buf[net_hn] = 0 ;	/* left out of the build */
		} else if( strncmp( net_script_p, "xx", 2 ) == 0 ){
			if( net_dial_mode == 1 ){
				if( net_dial_type ) strcpy( buf, "ATDP" ) ;
				else strcpy( buf, "ATDT" ) ;
				if( net_outside_flag && net_outside_no[0] && net_no_outside == 0 ){
					strcat( buf, net_outside_no ) ;
					strcat( buf, "," ) ;
				}
				strcat( buf, net_dial_no ) ;
				strcat( buf, "\r\n" ) ;
				sent[0] = 0 ;
				len = strlen( buf ) ;
				p = buf ;
				if( len ){
					if( 0 ) len = 2 ;	/* left out of the build */
					do {
						n = mdm_write( net_hn, p, len ) ;
						if( n == -1 || n == -2 ) net_mdm_retry() ;
						len -= n ;
						p += n ;
					} while( n != len ) ;
				}
				if( 0 ) buf[0] = 1 ;	/* left out of the build */
				if( 0 ) ;	/* left out of the build */
			}
			net_routine_0 ++ ;
			net_routine_1 = 0 ;
			net_step_timer = 3600 ;
			net_rx_line_len = 0 ;
			if( 0 ) { ; } else { ; }	/* left out of the build */
			return ;
		}
		net_routine_1 = 1 ;
		net_step_timer = 300 ;
	} else {
		if( -- net_step_timer <= 0 ) net_mdm_retry() ;
		if( net_line_get() == 1 ){
			net_rx_line_len = 0 ;
			if( strncmp( net_rx_line, "OK", 2 ) == 0 ) net_routine_1 = 0 ;
			else if( strncmp( net_rx_line, net_cmd_echo, strlen( net_rx_line ) ) ) net_mdm_retry() ;
		}
	}
}

/* the modem's answer to the dial waited for */
void net_mdm_dial_wait( void )
{
	char buf[12] ;
	Sint32 n ;

	if( -- net_step_timer < 0 ){
		net_routine_0 = 21 ;
		strcpy( net_rx_line, "NO CARRIER" ) ;
		if( net_dial_mode == 2 ) net_conn_stat = -16 ;
		else net_conn_stat = -2 ;
		return ;
	}
	if( net_line_get() != 1 ) return ;
	net_rx_line_len = 0 ;
	if( strncmp( net_rx_line, "CONNECT", 7 ) == 0 ){
		net_routine_0 ++ ;
		net_conn_stat = 1 ;
		net_step_timer = 60 ;
	} else if( strncmp( net_rx_line, "NO CARRIER", 10 ) == 0 ){
		net_conn_stat = -2 ;
		net_routine_0 = 21 ;
	} else if( strncmp( net_rx_line, "BUSY", 4 ) == 0 ){
		net_conn_stat = -3 ;
		net_routine_0 = 21 ;
	} else if( strncmp( net_rx_line, "LINE IN USE", 11 ) == 0 ){
		net_conn_stat = -20 ;
		net_routine_0 = 21 ;
	} else if( strncmp( net_rx_line, "DELAYED", 7 ) == 0 ){
		net_conn_stat = -4 ;
		net_routine_0 = 21 ;
	} else if( strncmp( net_rx_line, "NO DIALTONE", 11 ) == 0 ){
		net_conn_stat = -5 ;
		net_routine_0 = 21 ;
	} else if( strncmp( net_rx_line, "RING", 4 ) == 0 ){
		strcpy( buf, "ATA\r\n" ) ;
		n = mdm_write( net_hn, buf, strlen( buf ) ) ;
		if( n == -1 || n == -2 ){
			net_conn_stat = -10 ;
			net_routine_0 = 21 ;
		} else {
			net_conn_stat = 2 ;
			net_step_timer = 6000 ;
			net_answered = 1 ;
		}
	}
}

/* the call connected: the dialling side sends the first PING */
void net_mdm_connect( void )
{
	char buf[8] ;
	Sint32 i ;
	Sint32 n ;

	if( mdm_dcd( net_hn ) ){
		net_line_up = net_connected = 1 ;
		net_ping_cnt = 0 ;
		if( net_dial_mode == 1 ){
			strcpy( buf, "\nPING\n" ) ;
			n = mdm_write( net_hn, buf, strlen( buf ) ) ;
			if( n == -1 || n == -2 ){
				net_conn_stat = -18 ;
				net_routine_0 = 21 ;
				return ;
			}
			for( i = 0 ; i < 8 ; i ++ ) net_ping_time[i] = 0 ;
			net_routine_0 ++ ;
		} else {
			net_step_timer = 2400 ;
			net_routine_0 += 2 ;
		}
	} else {
		net_step_timer -- ;
		if( net_step_timer <= 0 ){
			net_conn_stat = -16 ;
			net_routine_0 = 21 ;
			return ;
		}
	}
	net_conn_stat = 0 ;
	net_rx_line_len = 0 ;
}

/* PING sent and PONG waited for, eight times, the frames each took kept: then START */
void net_ping( void )
{
	char buf[12] ;
	Sint32 n ;

	net_ping_time[net_ping_cnt] ++ ;
	if( mdm_dcd( net_hn ) == 0 || net_ping_time[net_ping_cnt] > 240 ){
		net_routine_0 = 21 ;
		net_conn_stat = -6 ;
		return ;
	}
	if( net_line_get() == 1 ){
		net_rx_line_len = 0 ;
		if( strncmp( net_rx_line, "PONG", 4 ) ) return ;
		if( ++ net_ping_cnt < 8 ){
			strcpy( buf, "PING\n" ) ;
			n = mdm_write( net_hn, buf, strlen( buf ) ) ;
			if( n == -1 || n == -2 ){
				net_conn_stat = -18 ;
				net_routine_0 = 21 ;
				return ;
			}
		} else {
			net_ping_time[0] = net_ping_time[1] = net_ping_time[2] = ( net_ping_time[3] + net_ping_time[4]
				+ net_ping_time[5] + net_ping_time[6] + net_ping_time[7] + 5 ) / 10 ;
			strcpy( buf, "START\n" ) ;
			n = mdm_write( net_hn, buf, strlen( buf ) ) ;
			if( n == -1 || n == -2 ){
				net_conn_stat = -18 ;
				net_routine_0 = 21 ;
				return ;
			}
			else net_routine_0 += 2 ;
		}
	}
	net_conn_stat = 0 ;
}

/* each PING answered with PONG, the timer kept: at START the times from them */
void net_pong( void )
{
	char buf[12] ;
	Sint32 n ;
	Sint8 i ;

	if( net_step_timer ) net_step_timer -- ;
	if( mdm_dcd( net_hn ) == 0 || !net_step_timer ){
		net_routine_0 = 21 ;
		net_conn_stat = -6 ;
		return ;
	}
	if( net_line_get() == 1 ){
		net_rx_line_len = 0 ;
		if( strncmp( net_rx_line, "PING", 4 ) == 0 ){
			strcpy( buf, "PONG\n" ) ;
			n = mdm_write( net_hn, buf, strlen( buf ) ) ;
			if( n == -1 ){
				net_conn_stat = -18 ;
				net_routine_0 = 21 ;
				return ;
			} else if( n == -2 ){
				net_conn_stat = -18 ;
				net_routine_0 = 21 ;
				return ;
			}
			net_ping_time[net_ping_cnt] = net_step_timer ;
			net_ping_cnt ++ ;
			net_conn_stat = 0 ;
		} else if( strncmp( net_rx_line, "START", 5 ) == 0 ){
			net_routine_0 = 16 ;
			net_conn_stat = 3 ;
			for( i = 7 ; i >= 1 ; i -- ) net_ping_time[i] = net_ping_time[i - 1] - net_ping_time[i] ;
			net_ping_time[0] = net_ping_time[1] = net_ping_time[2] = ( net_ping_time[3] + net_ping_time[4]
				+ net_ping_time[5] + net_ping_time[6] + net_ping_time[7] + 5 ) / 10 ;
			return ;
		}
	} else net_conn_stat = 0 ;
}

/* the dialling side waits the line's delay before the game starts */
void net_ping_wait( void )
{
	if( -- net_ping_time[0] <= 0 ){
		net_routine_0 = 16 ;
		net_conn_stat = 3 ;
	}
}

void net_play( void )
{
}

/* the modem closed after an error, and the network game left */
void net_error_end( void )
{
	if( net_mdm_close() == 0 ){
		net_routine_0 = 0 ;
		net_end_code = 3 ;
	}
}

/* the connection's step and result shown, for debugging */
void net_step_disp( void )
{
	STrPrint( 160, 256, 5, "COM_R_No_0: %d", net_routine_0 ) ;
	STrPrint( 160, 272, 5, "COM_RET   : %d", net_conn_stat ) ;
}

/* the connection run a step: how it went */
Sint8 net_step( void )
{
	static void ( *net_step_tbl[] )( void ) = {
		net_ppp_start, net_line_open, net_server_open, net_game_frame,
		net_line_close, net_line_cut, net_step_disp, net_idle_set,
		net_mdm_init, net_mdm_exec, net_mdm_script, net_mdm_dial_wait,
		net_mdm_connect, net_ping, net_pong, net_ping_wait,
		net_play, net_idle_0, net_idle_1, net_mdm_redial,
		net_step_disp, net_error_end, net_step_disp,
	} ;

	net_step_tbl[net_routine_0]() ;
	return net_conn_stat ;
}

/* the network game's start: which side is first, and the random numbers drawn the same on both */
void net_game_init( void )
{
	Sint8 i, n ;

	if( net_my_side == 0 ) net_first_side = 1 ;
	else net_first_side = 0 ;
	rnd_init() ;
	Sys->start_char[0] = -1 ;
	Sys->start_char[1] = -1 ;
	if( net_no_outside == 0 ){
		n = net_fight_time[13] - '0' ;
		n += net_fight_time[12] - '0' ;
		n += ( net_fight_time[8] - '0' ) * 2 ;
		for( i = 0 ; i < n ; i ++ ) random() ;
	}
}

/* both sides made ready: READY, OK and START sent and answered, then the start: the step, or -1 */
Sint8 net_ready( void )
{
	char buf[16] ;
	Sint32 n ;

	if( net_start_step < 5 ) net_wait_timer ++ ;
	if( net_wait_timer > 1200 ){
		net_conn_stat = 0 ;
		net_start_step = 0 ;
		return -1 ;
	}
	switch( net_start_step ){
	case 0 :
		if( net_dial_mode == 1 ){
			strcpy( buf, "\nREADY\n" ) ;
			n = mdm_write( net_hn, buf, strlen( buf ) ) ;
			if( n == -1 || n == -2 ) goto err ;
			else net_start_step = 2 ;
		} else {
			net_start_step = 1 ;
		}
		net_rx_line_len = 0 ;
		break ;
	case 1 :
	case 3 :
		if( net_line_get() == 1 ){
			net_rx_line_len = 0 ;
			if( strncmp( net_rx_line, "READY", 5 ) == 0 ){
				strcpy( buf, "\nOK\n" ) ;
				n = mdm_write( net_hn, buf, strlen( buf ) ) ;
				if( n == -1 || n == -2 ) goto err ;
				net_wait_timer = 0 ;
				net_start_step = 3 ;
			} else if( strncmp( net_rx_line, "START", 5 ) == 0 ){
				net_wait_timer = 0 ;
				net_start_step = 5 ;
			}
		}
		break ;
	case 2 :
		if( net_line_get() == 1 ){
			net_rx_line_len = 0 ;
			if( strncmp( net_rx_line, "OK", 2 ) == 0 ){
				strcpy( buf, "START\n" ) ;
				n = mdm_write( net_hn, buf, strlen( buf ) ) ;
				if( n == -1 || n == -2 ){
err :
					net_conn_stat = -6 ;
					net_start_step = -1 ;
					net_routine_0 = 21 ;
					return -1 ;
				}
				net_wait_timer = 0 ;
				net_start_step = 4 ;
			}
		}
		break ;
	case 4 :
		if( -- net_ping_time[1] <= 0 ){
			net_start_step = 5 ;
			net_wait_timer = 0 ;
		}
		break ;
	}
	return net_start_step ;
}

/* this side's keys of the frame kept and sent, ahead of the frame played */
void net_key_send( Uint16 sw0, Uint16 sw1 )
{
	NET_KEY key ;
	Uint16 *p, *q ;
	Sint32 no, i, size, ofs, n ;

	no = net_frame_recv[net_my_side] ;
	key.sw_work = sw0 ;
	key.sw_copy = sw1 ;
	key.pad = net_my_pad_kind ;
	key.flag = net_side_flag[net_my_side] ;
	key.no = no ;
	p = ( Uint16 * )&key ;	/* sent as 16-bit words */
	if( ( ( no - net_frame ) & 63 ) < net_ping_time[2] + 2 ){
		if( net_word_send_p && net_word_left ){
			q = net_word_send_p ;
			net_mes_send[8] = *q ;
			net_word_send_p = q + 1 ;
			key.pad |= NET_KEY_WORD ;
			net_word_left -= 2 ;
		}
		net_key_buf[net_my_side][no] = key ;
		i = 0 ;
		for( q = net_mes_send ; i < sizeof( NET_KEY ) ; i += 2 ){
			*q = *p ++ ;
			q += 2 ;
		}
		no ++ ;
		no &= 63 ;
		net_frame_recv[net_my_side] = no ;
		size = 20 ;
		ofs = 0 ;
		do {
			n = mdm_write( net_hn, ( char * )net_mes_send + ofs, size ) ;
			if( n == -1 || n == -2 ){
				net_line_lost = 1 ;
				return ;
			}
			size -= n ;
			ofs += n ;
		} while( size ) ;
	}
}

/* the other side's keys read as they come: 0 still waited for or the line lost, 1 read */
Sint32 net_key_recv( void )
{
	Sint32 size ;
	Sint32 i, no ;
	Uint16 *p, *q ;
	NET_KEY *key ;
	Sint32 time ;

	net_answered = 0 ;
	size = mdm_read( net_hn, net_rx_buf, 256 ) ;
	net_answered = size ;
	net_rx_p = net_rx_buf ;
	if( size == -1 || size == -2 ){
		net_line_lost = 1 ;
		return 0 ;
	}
	do {
		while( net_mes_recv_len < sizeof( net_mes_recv ) ){
			if( size == 0 ) break ;
			memcpy( ( char * )net_mes_recv + net_mes_recv_len, net_rx_p, 1 ) ;
			net_rx_p ++ ;
			size -- ;
			net_mes_recv_len ++ ;
		}
		if( net_mes_recv_len == sizeof( net_mes_recv ) ){
			no = net_frame_recv[net_first_side] ;
			p = ( Uint16 * )&net_key_buf[net_first_side][no] ;	/* read as 16-bit words */
			for( i = 0 ; i < sizeof( NET_KEY ) ; i += 2 ){
				*p ++ = net_mes_recv[i] ;
			}
			key = &net_key_buf[net_first_side][no] ;
			if( key->pad & NET_KEY_WORD ){
				if( ( q = net_word_recv_p ) != NULL ){
					*q ++ = net_mes_recv[8] ;
					net_word_recv_p = q ;
				}
				key->pad &= ~NET_KEY_WORD ;
			}
			if( key->no != no ){
				net_line_lost = 1 ;
				return 0 ;
			}
			no ++ ;
			no &= 63 ;
			net_frame_recv[net_first_side] = no ;
			net_wait_timer = 0 ;
			net_mes_recv_len = 0 ;
			if( net_key_wait_cnt ) net_key_wait_cnt -- ;
		} else if( net_frame == net_frame_recv[net_first_side] ){
			if( net_key_wait_cnt == 0 ) net_key_waiting = 1 ;
			if( net_side_flag[net_first_side] & 1 ) time = 2100 ;
			else time = 900 ;
			if( ++ net_wait_timer > time ) net_line_lost = 1 ;
			return 0 ;
		}
	} while( size ) ;
	return 1 ;
}

/* the keys sent and read: 1 both sides' frame is here, 0 waited for, -1 the line lost */
Sint32 net_key_trans( void )
{
	if( mdm_dcd( net_hn ) == 0 || !net_mdm_opened ){
		net_line_lost = 1 ;
		return -1 ;
	}
	net_my_pad_kind = pad_kind() ;
	net_key_send( sw_work[0].now, sw_copy[0].now ) ;
	net_key_waiting = 0 ;
	net_key_recv() ;
	if( net_line_lost ) return -1 ;
	if( net_frame != net_frame_recv[net_my_side] && net_frame != net_frame_recv[net_first_side] && net_key_wait_cnt == 0 ) return 1 ;
	return 0 ;
}

/* both sides' keys of the frame played given to the players */
void net_key_set( void )
{
	NET_KEY *key ;
	Sint32 i ;
	Uint16 sw0, sw1 ;

	for( i = 0 ; i < 2 ; i ++ ){
		key = &net_key_buf[i][net_frame] ;
		sw0 = key->sw_work ;
		sw1 = key->sw_copy ;
		net_game_sw[i].old = net_game_sw[i].now ;
		net_game_sw[i].now = sw0 ;
		net_game_sw[i].on = ~net_game_sw[i].old & net_game_sw[i].now ;
		net_game_sw[i].off = net_game_sw[i].old & ~net_game_sw[i].now ;
		net_game_sw2[i].old = net_game_sw2[i].now ;
		net_game_sw2[i].now = sw1 ;
		net_game_sw2[i].on = ~net_game_sw2[i].old & net_game_sw2[i].now ;
		net_game_sw2[i].off = net_game_sw2[i].old & ~net_game_sw2[i].now ;
		net_pad_kind[i] = key->pad ;
		key_repeat( &net_game_sw[i] ) ;
		if( i == net_first_side ) net_side_flag[i] = key->flag ;
	}
	net_frame ++ ;
	net_frame &= 63 ;
	pl_work[0].side_sw = &net_game_sw[0] ;
	pl_work[1].side_sw = &net_game_sw[1] ;
	pl_work[0].play_sw = &net_game_sw2[0] ;
	pl_work[1].play_sw = &net_game_sw2[1] ;
}

/* the game's result counted */
void net_result_count( void )
{
	Sint32 win ;

	net_game_cnt ++ ;
	if( !net_rule_adrs->net_no_record ) net_my_games ++ ;
	win = net_winner_get() ;
	if( win != -1 ){
		if( win == net_my_side ){
			net_win_cnt ++ ;
			if( !net_rule_adrs->net_no_record ){
				net_my_win ++ ;
				net_riv_lose ++ ;
			}
		} else {
			net_lose_cnt ++ ;
			if( !net_rule_adrs->net_no_record ){
				net_my_lose ++ ;
				net_riv_win ++ ;
			}
		}
	} else {
		net_draw_cnt ++ ;
		if( !net_rule_adrs->net_no_record ){
			net_my_draw ++ ;
			net_riv_draw ++ ;
		}
	}
}

/* in a match, the game's result counted when more games are to come: 1 if so */
Sint32 net_result_next( void )
{
	NET_RULE *rule ;

	rule = net_rule_adrs ;
	if( rule->net_single ) return 0 ;
	if( rule->game_max == 0 || rule->game_max > 10 ) return 0 ;
	if( ( Sint8 )( net_game_cnt + 1 ) >= rule->game_max ) return 0 ;
	net_result_count() ;
	return 1 ;
}

/* the games played before the match ends */
void net_game_max_set( void )
{
	if( net_rule_adrs->net_single ) net_match_games = 1 ;
	else net_match_games = 10 ;
}

/* the game's end: the result counted, and both sides asked to play again */
void net_cont_0( void )
{
	net_routine_5 ++ ;
	fade_set( 0, 0, 5 ) ;
	net_result_count() ;
	net_cont_ans[1] = 0 ;
	net_cont_ans[0] = 0 ;
	net_dial_left = 16 ;
	net_lost_cnt = 30 ;
	if( net_game_cnt >= net_match_games || net_cont_sent ){
		net_cont_cur[0] = net_cont_cur[1] = 1 ;
	} else {
		net_cont_cur[0] = net_cont_cur[1] = 0 ;
	}
	net_cont_timer = 1800 ;
	net_wk_kill() ;
	net_tex_load( 3 ) ;
	net_after_page_set() ;
	bgm_load( BGM_MENU ) ;
	net_bgm_fade_in( 30, 0 ) ;
	net_flag_set( 0 ) ;
}

/* the keys of a side's choice, by its pad's kind: 1 chosen, 2 cancelled */
Sint32 net_cont_key( Uint16 sw, Uint8 pad )
{
	Sint32 ret ;

	ret = 0 ;
	switch( pad ){
	case 2 :
		if( sw & KEY_LK ) ret = 1 ;
		if( sw & KEY_HK ) ret |= 1 ;
		if( sw & KEY_MK ) ret |= 2 ;
		break ;
	case 1 :
		if( sw & KEY_LK ) ret = 1 ;
		if( sw & KEY_MK ) ret |= 2 ;
		break ;
	case 3 :
		if( sw & KEY_MK ) ret = 1 ;
		if( sw & KEY_LK ) ret |= 2 ;
		break ;
	}
	return ret ;
}

/* each side's cursor moved and its choice made */
void net_cont_sel( void )
{
	Sint32 i, ret ;
	Uint16 sw ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( !net_cont_ans[i] ){
			sw = net_game_sw[i].on ;
			ret = net_cont_key( sw, net_pad_kind[i] ) ;
			if( ret & 1 ){
				net_cont_ans[i] = net_cont_cur[i] + 1 ;
				net_timer = 30 ;
				net_se_req( net_my_side * 2, NET_SE_DECIDE ) ;
			} else if( ret & 2 ){
				net_cont_cur[i] = 1 ;
			}
			if( net_game_cnt >= net_match_games || net_cont_sent ){
				net_cont_cur[i] = 1 ;
			} else if( sw & 8 ){
				if( net_cont_cur[i] < 1 ){
					net_cont_cur[i] ++ ;
					net_se_req( net_my_side * 2, NET_SE_CURSOR ) ;
				}
			} else if( sw & 4 ){
				if( net_cont_cur[i] > 0 ){
					net_cont_cur[i] -- ;
					net_se_req( net_my_side * 2, NET_SE_CURSOR ) ;
				}
			}
		}
	}
}

/* both sides choose to play again or end */
void net_cont_1( void )
{
	if( fade_cnt() ) return ;
	switch( net_key_trans() ){
	case 1 :
		net_key_set() ;
		if( !net_dial_left ){
			net_cont_sel() ;
		} else {
			net_dial_left -- ;
			return ;
		}
		if( net_cont_timer ){
			if( -- net_cont_timer == 0 ){
				net_cont_cur[0] = net_cont_cur[1] = 1 ;
				net_cont_ans[0] = net_cont_ans[1] = 2 ;
				net_timer = 30 ;
			}
		}
		if( net_cont_ans[0] == 1 && net_cont_ans[1] == 1 ){
			net_cont_timer = 0 ;
			net_flag_set( 1 ) ;
			if( -- net_timer == 0 ){
				net_cont_ret = 1 ;
				net_ping_time[0] = net_ping_time[1] = net_ping_time[2] = ( net_ping_time[3] + net_ping_time[4] + net_ping_time[5] + net_ping_time[6] + net_ping_time[7] + 5 ) / 10 ;
			} else if( net_timer == 16 ){
				fade_set( 0, 0, 6 ) ;
			}
		} else if( net_cont_ans[0] == 2 || net_cont_ans[1] == 2 ){
			net_cont_timer = 0 ;
			if( -- net_timer == 0 ){
				net_routine_5 ++ ;
				net_cont_cur[0] = net_cont_cur[1] = 1 ;
				net_cont_ans[0] = net_cont_ans[1] = 2 ;
			}
		}
		break ;
	case -1 :
		if( -- net_lost_cnt == 0 ){
			net_routine_5 ++ ;
			net_line_lost = 0 ;
		}
		net_cont_cur[0] = net_cont_cur[1] = 1 ;
		net_cont_ans[0] = net_cont_ans[1] = 2 ;
		break ;
	case 0 :
		break ;
	}
}

/* the modem closed */
void net_cont_2( void )
{
	if( net_mdm_close() == 0 ){
		net_end_code = 2 ;
		net_routine_5 ++ ;
		net_redial_step = 0 ;
	}
}

/* the rival entered in the memory card's list, if the player wants */
void net_rec_entry( void )
{
	NET_REC *rec ;
	Uint16 i, ret ;
	Sint16 time ;
	char str[8], buf[8] ;
	Sint32 n ;

	rec = net_rival_rec ;
	switch( net_redial_step ){
	case 0 :
		net_redial_step ++ ;
		net_cursor = 0 ;
		net_wk_kill() ;
		net_bg_set() ;
		net_timer = 20 ;
		fade_set( 0xff000000, 20, 0 ) ;
		break ;
	case 1 :
		if( -- net_timer ) break ;
		net_redial_step ++ ;
		net_dial_left = 0 ;
		ret = 0 ;
		net_timer2 = 1200 ;
		if( 0 ) { if( net_redial_step ) if( net_redial_step ) ; }	/* left out of the build */
		for( i = 0 ; i < 50 ; i ++, rec ++ ){
			if( strcmp( rec->name, net_riv_id ) == 0 ){
				ret = 1 ;
				break ;
			}
		}
		if( ret == 0 ){
			net_timer = 34 ;
			net_mes_set_pict( 32, &net_cursor ) ;
			break ;
		}
		net_redial_step = 5 ;
		net_timer = 1 ;
		net_dial_left = 1 ;
		break ;
	case 2 :
		if( -- net_timer ) break ;
		net_redial_step ++ ;
		break ;
	case 3 :
		time = net_timer2 ;
		if( time < 0 ) time = 0 ;
		font_col_set( FONT_YELLOW ) ;
		sprintf( &buf[0], "%2d", ( Uint16 )( time / 60 ) ) ;
		font_str_zen( &buf[0], &str[0] ) ;
		font_print( 296.0f, 368.0f, 2.0f, &str[0] ) ;
		if( net_trg_ck( 0x1010 ) ){
			if( !net_cursor ) net_dial_left = 1 ;
			else net_dial_left = 2 ;
			if( 0 ) net_timer = 0xff000000 ;	/* left out of the build */
			net_mes_decided = 1 ;
			net_redial_step ++ ;
			net_timer = 16 ;
			net_se_req( net_my_side * 2, NET_SE_DECIDE ) ;
			break ;
		}
		if( net_trg_ck( KEY_MK ) || -- net_timer2 == 0 ){
			net_dial_left = 2 ;
			net_redial_step ++ ;
			net_timer = 2 ;
			net_se_req( net_my_side * 2, NET_SE_CANCEL ) ;
			break ;
		}
		net_sel_move( &net_cursor, 1, SEL_UD_STOP ) ;
		break ;
	case 4 :
		if( -- net_timer ) break ;
		net_redial_step ++ ;
		net_timer = 14 ;
		net_mes_answer( 32 ) ;
	case 5 :
		if( -- net_timer ) break ;
		memcpy( net_rec_keep, rec, sizeof( net_rec_keep ) ) ;
		if( net_dial_left == 1 ){
			ret = 0 ;
			i = 0 ;
			do {
				if( rec[i].name[0] == 0 ){
					ret = 1 ;
					strcpy( rec[i].name, net_riv_id ) ;
					strcpy( rec[i].handle, net_riv_handle ) ;
					rec[i].cnt = 1 ;
					break ;
				}
				if( strncmp( rec[i].name, net_riv_id, 6 ) == 0 ){
					ret = 2 ;
					strcpy( rec[i].handle, net_riv_handle ) ;
					if( rec[i].cnt != -1 ) rec[i].cnt ++ ;
					break ;
				}
				i ++ ;
			} while( i < 50 ) ;
			if( ret != 0 ){
				if( 0 ) ret = 1200 ;	/* left out of the build */
				if( net_mdm_loaded ){
					net_redial_step = 6 ;
					card_init2() ;
					memcpy( card_rival_rec, rec, sizeof( card_rival_rec ) ) ;
				}
				else if( ret == 1 ){
					net_redial_step = 7 ;
					net_timer = 34 ;
					net_mes_set( 21 ) ;
					net_timer2 = 21 ;
				}
				else net_redial_step = 10 ;
			}
			else {
				net_redial_step = 7 ;
				net_timer = 34 ;
				net_dial_left = 3 ;
				net_mes_set( 22 ) ;
				net_timer2 = 22 ;
			}
		} else {
			net_redial_step = 7 ;
			net_timer = 34 ;
			net_mes_set( 66 ) ;
			net_timer2 = 66 ;
		}
		break ;
	case 6 :
		if( ( n = card_net_auto( net_sys_port, net_sys_slot ) ) != 0 ) net_redial_step = 10 ;
		if( n < 0 ){
			memcpy( rec, net_rec_keep, sizeof( net_rec_keep ) ) ;
			memcpy( card_rival_rec, net_rec_keep, sizeof( net_rec_keep ) ) ;
		}
		break ;
	case 7 :
		if( -- net_timer ) break ;
		net_redial_step ++ ;
		net_timer = 180 ;
		break ;
	case 8 :
		if( -- net_timer > 120 ) break ;
		if( !net_timer ){
			net_redial_step = 9 ;
			net_mes_answer( net_timer2 ) ;
			net_timer = 14 ;
		}
		if( net_trg_ck( 0x1030 ) ){
			net_redial_step = 9 ;
			net_mes_answer( net_timer2 ) ;
			net_timer = 14 ;
		}
		break ;
	case 9 :
		if( -- net_timer ) break ;
		net_redial_step = 10 ;
	case 10 :
		break ;
	}
}

/* the rival entered, then the next step */
void net_cont_3( void )
{
	net_sw_read() ;
	net_rec_entry() ;
	if( net_redial_step == 10 ){
		net_routine_5 ++ ;
		net_redial_step = 2 ;
		net_timer = 32 ;
	}
}

/* the player asked to save, and the save made: 1 done */
Sint32 net_save( void )
{
	switch( net_redial_step ){
	case 0 :
		net_redial_step ++ ;
		net_wk_kill() ;
		net_bg_set() ;
		net_timer = 20 ;
		fade_set( 0xff000000, 20, 0 ) ;
		break ;
	case 1 :
		if( -- net_timer ) break ;
		net_redial_step ++ ;
	case 2 :
		net_redial_step ++ ;
		net_cursor = 0 ;
		net_dial_left = 0 ;
		net_timer = 34 ;
		net_mes_set_pict( 84, &net_cursor ) ;
	case 3 :
		if( -- net_timer ) break ;
		net_redial_step ++ ;
		break ;
	case 4 :
		if( net_trg_ck( 0x1010 ) ){
			net_redial_step ++ ;
			net_se_req( net_my_side * 2, NET_SE_DECIDE ) ;
			net_mes_decided = 1 ;
			net_dial_left = net_cursor ;
			net_timer = 16 ;
			break ;
		}
		if( net_trg_ck( KEY_MK ) ){
			net_se_req( net_my_side * 2, NET_SE_CANCEL ) ;
			net_redial_step ++ ;
			net_dial_left = 1 ;
			net_timer = 0 ;
			break ;
		}
		net_sel_move( &net_cursor, 1, SEL_UD_STOP ) ;
		break ;
	case 5 :
		net_timer -- ;
		if( net_timer < 0 ){
			net_redial_step ++ ;
			net_timer = 14 ;
			net_mes_answer( 84 ) ;
		}
		break ;
	case 6 :
		if( -- net_timer ) break ;
		if( !net_dial_left ){
			net_redial_step = 7 ;
			net_timer = 20 ;
			fade_set( -1, 20, 1 ) ;
		} else {
			fade_set( 0xff000000, 20, 1 ) ;
			net_timer = 20 ;
			net_redial_step = 10 ;
		}
		break ;
	case 7 :
		if( -- net_timer ) break ;
		net_redial_step ++ ;
		Sys->routine_2 = 0 ;
	case 8 :
		net_cont_ret = 3 ;
		if( replay_save_main() ) net_redial_step ++ ;
		break ;
	case 9 :
		return 1 ;
	case 10 :
		if( -- net_timer ) break ;
		return 1 ;
	}
	return 0 ;
}

/* the save, then the next step */
void net_cont_4( void )
{
	net_sw_read() ;
	if( net_save() ){
		net_routine_5 ++ ;
		net_redial_step = 0 ;
		net_timer = 32 ;
		net_bgm_fade_out2( 30, 0 ) ;
		net_bgm_on = 0 ;
	}
}

/* the totals kept, and the network game ended */
void net_cont_5( void )
{
	if( net_cont_sent == 0 ){
		net_total_games += net_game_cnt ;
		net_total_win += net_win_cnt ;
		net_total_lose += net_lose_cnt ;
		net_total_draw += net_draw_cnt ;
	}
	net_game_end( 1 ) ;
	net_cont_ret = 4 ;
}

/* the network game's end run a frame: 1 both play again, 3 saved, 4 ended */
Sint32 net_cont( void )
{
	static void ( *net_cont_tbl[] )( void ) = {
		net_cont_0, net_cont_1, net_cont_2, net_cont_3, net_cont_4, net_cont_5,
	} ;

	net_cont_ret = 0 ;
	net_cont_tbl[net_routine_5]() ;
	return net_cont_ret ;
}

/* a line read from the modem into net_rx_line: 1 read, 0 none yet, -1 the buffer full */
Sint32 net_line_get( void )
{
	Sint32 size, i, len, n ;
	char c ;
	Sint32 hit ;
	Sint32 pos ;	/* where the bytes read go */

	size = 64 ;
	size -= net_rx_part_len ;
	pos = net_rx_part_len ;
	if( 0 ) net_conn_stat = size + size ;	/* left out of the build */
	if( size == 0 ) return -1 ;
	else n = mdm_read( net_hn, &net_rx_part[pos], size ) ;
	if( n == -1 || n == -2 ){
		net_conn_stat = -18 ;
		net_routine_0 = 21 ;
		return 0 ;
	}
	net_rx_part_len += n ;
	hit = 0 ;
	for( i = 0 ; i < net_rx_part_len ; i ++ ){
		c = net_rx_part[i] ;
		if( c == '\n' || c == '\r' ){
			hit = 1 ;
			len = i ;
			break ;
		}
	}
	if( hit == 0 ) return 0 ;
	else {
		for( i = 0 ; i < len ; i ++ ){
			c = net_rx_part[i] ;
			net_rx_line[i] = c ;
			net_rx_line_len ++ ;
		}
	}
	net_rx_line[i] = 0 ;
	if( 1 ) i = len ;	/* always run */
	do {
		i ++ ;
		c = net_rx_part[i] ;
	} while( c == '\n' || c == '\r' ) ;
	for( n = 0 ; n < net_rx_part_len ; n ++ ) net_rx_part[n] = net_rx_part[i + n] ;
	net_rx_part_len -= i ;
	if( net_rx_line_len ) return 1 ;
	return 0 ;
}

void net_flag_set( Sint32 flag )
{
	net_side_flag[net_my_side] = flag ;
}

/* the network game ended: back to the network menu, or to its error */
void net_game_end( Sint32 a )
{
	stream_stop() ;
	sound_all_off() ;
	net_wk_kill() ;
	net_work_init() ;
	Sys->play_mode = PLAY_TEST ;
	Sys->task_no = 3 ;
	Sys->task_step = 7 ;
	Sys->routine_0 = 2 ;
	Sys->routine_1 = 2 ;
	Sys->routine_2 = 0 ;
	Sys->routine_3 = 0 ;
	Sys->exit_flag = 0 ;
	Sys->timer0 = 0 ;
	Sys->timer1 = 0 ;
	Sys->timer2 = 0 ;
	Sys->timer3 = 0 ;
	net_w.r_no[0] = 0 ;
	net_w.r_no[1] = 5 ;
	net_w.r_no[2] = 3 ;
	net_w.r_no[3] = 1 ;
	net_w.r_no[4] = 0 ;
	net_w.r_no[5] = 0 ;
	net_kbd_open = 0 ;
	if( net_line_lost ){
		replay_net_end() ;
		net_tex_load( 0 ) ;
		net_w.r_no[4] = 3 ;
		net_err( 43 ) ;
	}
}
