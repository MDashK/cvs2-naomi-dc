/* The page of the player's entry and the rivals met: the name, the message and the rivals with
   their games, and the steps that send and fetch them over the network. */
#include "dc.h"
#include "net_wk.h"
#include "font.h"
#include "shinobi.h"
#include "key.h"

extern char *strcpy( char *s1, const char *s2 ) ;
extern int strcmp( const char *s1, const char *s2 ) ;

extern void net_blink_init( PLAYER_WORK *w ) ;
extern void net_blink( PLAYER_WORK *w ) ;
extern Sint8 net_flash( PLAYER_WORK *w ) ;
extern void tk_eff_release( PLAYER_WORK *w ) ;
extern void net_wk_kill( void ) ;
extern Sint16 tk_sw_OK_ck( void ) ;
extern Sint16 net_cancel_ck( void ) ;
extern void Sound_Heart_SYSTEM( int a, int b ) ;
extern void kb_open( int a, int b, char *str, int c, int d ) ;
extern Sint32 kb_main( void ) ;
extern Sint32 Task_bar_ck( void ) ;
extern void nwDispStr_Html( Float x, Float y, Float z, char *str ) ;
extern Sint16 net_trg_ck( int key ) ;
extern void net_sel_move_kbd( Sint8 *p, int a, int b ) ;
extern void net_match_2( void ) ;
extern void net_match_3( void ) ;
extern void net_match_4( void ) ;
extern void net_match_5( void ) ;
extern void net_match_7( void ) ;
extern void net_match_8( void ) ;
extern void tk_bg_set( void ) ;
extern void tk_eff_dummy( PLAYER_WORK *w ) ;
extern void net_mdm_mark_set( void ) ;
void Move_SaveDataEdit( Uint8 flag ) ;
void SearchResult( void ) ;
Sint8 net_reg_ans( Uint8 flag ) ;
int net_reg_cursor_move( Uint8 flag ) ;
extern int sprintf( char *s, const char *format, ... ) ;
extern unsigned long strlen( const char *s ) ;
extern char *strncpy( char *d, const char *s, unsigned long n ) ;
extern void *memset( void *d, int c, unsigned long n ) ;
extern void *memcpy( void *d, const void *s, unsigned long n ) ;

extern char net_target_id[8] ;	/* the player's name */
extern char net_my_mes[128] ;	/* the player's message */
extern Sint8 net_call_ok ;
extern Uint8 net_mdm_loaded ;	/* the modem's settings were read from the memory card */
extern Sint8 net_sys_port, net_sys_slot ;
extern Uint8 net_mes_decided ;
extern Sint8 net_srv_ans ;	/* the server's answer */
extern char net_riv_id[] ;	/* the rival's name */
extern char net_riv_handle[] ;
extern char net_ans_str[] ;

static Sint8 net_reg_step ;
static Sint8 net_reg_sel ;	/* the choice under the cursor */
static Sint8 net_reg_send_step ;	/* the step of the page's sending */
static Sint8 net_riv_sel ;	/* the rival under the cursor */
static Sint8 net_riv_first ;	/* the first rival shown */
static Sint32 net_reg_kbd_wait ;	/* the wait before the keyboard */
static Sint8 net_reg_mes_no ;	/* the message shown */
static Uint8 net_reg_sel_done ;
static Uint8 net_riv_sel_done ;
static NET_REC net_riv_save[50] ;	/* the rivals, as they were before the page */
static Sint8 net_reg_send_mes ;

const Uint8 net_reg_cursor_tbl[2][8 * 7] = {	/* the choice the cursor moves to from each, by the key: seven keys a choice */
	{
		0, 2, 1, 4, 4, 1, 3,
		1, 0, 2, 4, 4, 2, 0,
		2, 1, 0, 3, 6, 6, 1,
		3, 5, 4, 7, 2, 0, 5,
		4, 3, 5, 0, 0, 5, 7,
		5, 4, 3, 7, 2, 3, 4,
		6, 1, 0, 2, 7, 7, 2,
		7, 1, 0, 6, 3, 4, 6,
	},
	{
		0, 2, 1, 4, 4, 1, 5,
		1, 0, 2, 5, 5, 2, 0,
		2, 1, 0, 3, 3, 3, 1,
		3, 1, 0, 2, 2, 4, 2,
		4, 5, 5, 0, 0, 5, 3,
		5, 4, 4, 1, 1, 0, 4,
		0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0,
	},
} ;

Uint8 net_reg_name_whole = 0 ;	/* the name is whole */
Float net_reg_name_x = 110.0f ;	/* the name's x */
Float net_reg_mes_x = 38.0f ;	/* the message's x */
Float net_riv_cursor_pos[3] = { 161.0f, -59.0f, 54.0f } ;	/* the rivals' cursor: its x, its step and first y */

/* the page's choices set to start from */
void net_reg_sel_init( void )
{
	net_reg_step = 0 ;
	net_reg_send_step = 0 ;
	net_reg_sel = 0 ;
	net_riv_first = 0 ;
	net_reg_sel_done = 0 ;
	net_riv_sel_done = 0 ;
	net_wk_kill() ;
	if( net_target_id[0] && strlen( net_target_id ) == 6 ) net_reg_name_whole = 1 ;
	else net_reg_name_whole = 0 ;
	memcpy( net_riv_save, net_rival_rec, sizeof( net_riv_save ) ) ;
}

/* the page's text and its cursor */
void tk_eff_mv8( PLAYER_WORK *w )
{
	static const Float pos_tbl[2][8 * 4] = {	/* by the page (type): x, y, the work shown and width on each choice */
		{
			-138.0f, 112.0f, 0.0f, 1.0f, -138.0f, 22.0f, 0.0f, 1.0f,
			-240.0f, -160.0f, 1.0f, 0.6f, 162.0f, -175.0f, 0.0f, 1.0f,
			162.0f, 115.0f, 0.0f, 1.0f, 162.0f, -125.0f, 0.0f, 1.0f,
			-140.0f, -160.0f, 1.0f, 0.6f, -40.0f, -160.0f, 1.0f, 0.6f,
		},
		{
			-138.0f, 112.0f, 0.0f, 1.0f, -138.0f, 22.0f, 0.0f, 1.0f,
			-214.0f, -160.0f, 1.0f, 1.1f, -62.0f, -160.0f, 1.0f, 1.1f,
			162.0f, 115.0f, 0.0f, 1.0f, 162.0f, -125.0f, 0.0f, 1.0f,
			-138.0f, -160.0f, 1.0f, 0.8f, -138.0f, -160.0f, 1.0f, 0.8f,
		},
	} ;
	char str[128] ;
	int len ;
	int i ;
	Float *x ;

	if( w->char_side == 0 ){
		font_col_set( FONT_GREY ) ;
		font_str_zen( net_target_id, str ) ;
		font_print( net_reg_name_x, 161.0f, 858.0f, str ) ;
		font_col_set( FONT_GREY ) ;
		len = strlen( net_my_mes ) ;
		if( 0 ) { len = 128 ; } else { ; }	/* left out of the build */
		x = &net_reg_mes_x ;
		for( i = 0 ; i < 4 ; i ++ ){
			memset( str, 0, 128 ) ;
			if( len <= 0 ) break ;
			if( len < 24 ) strncpy( str, &net_my_mes[i * 24], len ) ;
			else strncpy( str, &net_my_mes[i * 24], 24 ) ;
			len -= 24 ;
			font_print( *x, 250.0f + i * 26.0f, 858.0f, str ) ;
		}
		font_col_set( FONT_GREY ) ;
		for( i = 0 ; i < 3 ; i ++ ){
			font_print( 372.0f, 161.0f + i * 59.0f, 858.0f, net_rival_rec[net_riv_first + i].name ) ;
			font_print( 404.0f, 185.0f + i * 59.0f, 858.0f, net_rival_rec[net_riv_first + i].handle ) ;
			if( net_rival_rec[net_riv_first + i].name[0] != 0 ){
				sprintf( str, "%6dí", net_rival_rec[net_riv_first + i].cnt ) ;
				font_print( 500.0f, 161.0f + i * 59.0f, 858.0f, str ) ;
			}
		}
	}
	w->disp_flag = w->char_side == pos_tbl[w->type][net_reg_sel * 4 + 2] ? 1 : 0 ;	/* char_side: here the work's own number */
	w->scale.x = pos_tbl[w->type][net_reg_sel * 4 + 3] ;
	w->scale.y = 1.0f ;
	w->pos.x = pos_tbl[w->type][net_reg_sel * 4] ;
	w->pos.y = pos_tbl[w->type][net_reg_sel * 4 + 1] ;
	switch( w->routine_1 ){
	case 0 :
		w->routine_1 ++ ;
		w->pos.x = -154.0f ;
		w->obj_flag |= OBJ_SCALE | OBJ_FADE ;
		net_blink_init( w ) ;
	case 1 :
		if( net_reg_sel_done != 0 ){
			w->routine_1 = 2 ;
			net_blink_init( w ) ;
		}
		else net_blink( w ) ;
		break ;
	case 2 :
		if( net_reg_sel_done != 0 ){
			if( net_flash( w ) ){
				w->routine_1 ++ ;
				break ;
			}
			break ;
		}
		w->routine_1 = 1 ;
		net_blink_init( w ) ;
		break ;
	case 3 :
		if( net_reg_sel_done == 0 ){
			w->routine_1 = 1 ;
			net_blink_init( w ) ;
		}
		else net_blink( w ) ;
		break ;
	}
}

/* the cursor on the rivals */
void tk_eff_mv9( PLAYER_WORK *w )
{
	w->pos.x = net_riv_cursor_pos[0] ;
	w->pos.y = net_riv_cursor_pos[2] + net_riv_sel * net_riv_cursor_pos[1] ;
	if( w->routine_1 < 4 && net_reg_send_step == 0 ){
		w->routine_1 = 4 ;
		net_blink_init( w ) ;
	}
	switch( w->routine_1 ){
	case 0 :
		w->routine_1 ++ ;
		net_blink_init( w ) ;
	case 1 :
		if( net_riv_sel_done ) w->routine_1 ++ ;
		else net_blink( w ) ;
	case 2 :
		if( net_riv_sel_done ){
			if( net_flash( w ) ) w->routine_1 ++ ;
		}
		else w->routine_1 = 1 ;
		break ;
	case 3 :
		if( net_riv_sel_done == 0 ) w->routine_1 = 1 ;
		else net_blink( w ) ;
		break ;
	default :
		tk_eff_release( w ) ;
		break ;
	}
}

/* the name's page: the name and the cursor */
void net_reg_name_disp( PLAYER_WORK *w )
{
	static const Float pos_tbl[2 * 4] = {
		-150.0f, -160.0f, 1.0f, 0.7f, 157.0f, -160.0f, 1.0f, 0.7f,
	} ;
	static const Float str_pos[4] = { 250.0f, 117.0f, 176.0f, 178.0f } ;
	char str[128] ;

	font_col_set( FONT_GREY ) ;
	font_str_zen( net_target_id, str ) ;
	font_print( str_pos[0], str_pos[1], 858.0f, str ) ;
	nwDispStr_Html( str_pos[2], str_pos[3], 858.0f, net_req.place ) ;
	w->pos.x = pos_tbl[net_reg_sel * 4] ;
	w->pos.y = pos_tbl[net_reg_sel * 4 + 1] ;
	w->scale.x = pos_tbl[net_reg_sel * 4 + 3] ;
	w->scale.y = 1.0f ;
	switch( w->routine_1 ){
	case 0 :
		w->routine_1 ++ ;
		w->pos.x = -154.0f ;
		w->obj_flag |= OBJ_SCALE | OBJ_FADE ;
		net_blink_init( w ) ;
	case 1 :
		if( net_reg_sel_done != 0 ){
			w->routine_1 = 2 ;
			net_blink_init( w ) ;
		}
		else net_blink( w ) ;
		break ;
	case 2 :
		if( net_reg_sel_done == 0 ) w->routine_1 = 0 ;
		else net_flash( w ) ;
		break ;
	}
}

/* the name typed on the keyboard */
void Input_UserId( Uint8 flag )
{
	switch( net_reg_send_step ){
	case 0 :
		if( Task_bar_ck() ) return ;
		if( tk_sw_OK_ck() ){
			net_reg_send_step ++ ;
			net_reg_sel_done = 1 ;
			net_reg_kbd_wait = 16 ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			break ;
		}
		else if( net_cancel_ck() ){
			net_reg_sel = 3 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
		}
		else net_reg_sel = net_reg_cursor_move( flag ) ;
		break ;
	case 1 :
		net_reg_kbd_wait -- ;
		if( net_reg_kbd_wait < 0 ){
			net_reg_send_step ++ ;
			net_reg_sel_done = 0 ;
			kb_open( 0, 0, net_target_id, 6, 6 ) ;
		}
		break ;
	default :
		if( kb_main() ){
			net_reg_send_step = 0 ;
			if( net_target_id[0] != 0 && strlen( net_target_id ) == 6 ) net_reg_name_whole = 1 ;
			else net_reg_name_whole = 0 ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
		}
		break ;
	}
}

/* the message typed on the keyboard */
void Input_UserComment( Uint8 flag )
{
	switch( net_reg_send_step ){
	case 0 :
		if( Task_bar_ck() ) return ;
		if( tk_sw_OK_ck() ){
			net_reg_send_step ++ ;
			net_reg_sel_done = 1 ;
			net_reg_kbd_wait = 16 ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			break ;
		}
		else if( net_cancel_ck() ){
			net_reg_sel = 3 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
		}
		else net_reg_sel = net_reg_cursor_move( flag ) ;
		break ;
	case 1 :
		net_reg_kbd_wait -- ;
		if( net_reg_kbd_wait < 0 ){
			net_reg_send_step ++ ;
			net_reg_sel_done = 0 ;
			kb_open( 0, 0, net_my_mes, 96, 3 ) ;
		}
		break ;
	default :
		if( kb_main() ){
			net_reg_send_step = 0 ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
		}
		break ;
	}
}

/* the rivals' page: the cursor over them, a rival's record sent, and a rival struck off */
void Move_SaveDataEdit( Uint8 flag )
{
	int i ;
	int n ;

	switch( net_reg_send_step ){
	case 0 :
		if( Task_bar_ck() ) return ;
		if( tk_sw_OK_ck() ){
			net_reg_send_step ++ ;
			net_reg_kbd_wait = 16 ;
			net_reg_sel_done = 1 ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			break ;
		}
		else if( net_cancel_ck() ){
			net_reg_sel = 3 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
		}
		else net_reg_sel = net_reg_cursor_move( flag ) ;
		break ;
	case 1 :
		net_reg_kbd_wait -- ;
		if( net_reg_kbd_wait < 0 ){
			net_reg_send_step ++ ;
			net_reg_sel_done = 0 ;
			net_riv_sel = 0 ;
			tk_eff_set( 1, 59, tk_eff_mv9 ) ;
		}
		break ;
	case 2 :
		if( tk_sw_OK_ck() && net_riv_save[net_riv_first + net_riv_sel].name[0] ){
			net_reg_send_step ++ ;
			net_riv_sel_done = 1 ;
			net_reg_kbd_wait = 16 ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			net_call_ok = 0 ;
			break ;
		}
		else if( net_cancel_ck() ){
			net_reg_send_step = 0 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			break ;
		}
		if( net_trg_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP || net_kbd.key == PDD_KEYUS_TAB && net_kbd.shift & KB_SHIFT ){
			net_riv_sel -- ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
			if( net_riv_sel < 0 ){
				if( net_riv_first == 0 ){
					for( i = 0 ; i < 50 ; i ++ ){
						if( net_riv_save[i].name[0] == 0 ) break ;
					}
					if( i < 3 ) net_riv_sel = !i ? 0 : i - 1 ;
					else {
						net_riv_first = i - 3 ;
						net_riv_sel = 2 ;
					}
				}
				else {
					net_riv_first -- ;
					net_riv_sel = 0 ;
				}
			}
		}
		if( net_trg_ck( KEY_DOWN ) || net_kbd.key == PDD_KEYUS_DOWN || net_kbd.key == PDD_KEYUS_TAB ){
			net_riv_sel ++ ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
			if( net_riv_sel > 2 ){
				if( net_riv_first + net_riv_sel >= 50 || net_riv_save[net_riv_first + net_riv_sel].name[0] == 0 ){
					net_riv_sel = 0 ;
					net_riv_first = 0 ;
				}
				else {
					net_riv_sel = 2 ;
					net_riv_first ++ ;
				}
			}
			else if( net_riv_save[net_riv_first + net_riv_sel].name[0] == 0 ) net_riv_sel -- ;
		}
		break ;
	case 3 :
		net_reg_kbd_wait -- ;
		if( net_reg_kbd_wait < 0 ){
			net_reg_send_step ++ ;
			net_riv_sel_done = 0 ;
			net_reg_mes_no = 1 ;
			net_w.timer[0] = 32 ;
			net_mes_set_rec( 60, &net_reg_mes_no, &net_riv_save[net_riv_first + net_riv_sel] ) ;
		}
		break ;
	case 4 :
		if( -- net_w.timer[0] > 0 ) break ;
		net_reg_send_step ++ ;
		break ;
	case 5 :
		if( net_cancel_ck() ){
			Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			net_call_ok = 1 ;
			net_reg_send_step = 7 ;
			net_w.timer[0] = 12 ;
			net_mes_answer( 60 ) ;
		}
		else if( tk_sw_OK_ck() ){
			net_reg_send_step ++ ;
			net_mes_decided = 1 ;
			net_w.timer[0] = 16 ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
		}
		else net_sel_move_kbd( &net_reg_mes_no, 1, SEL_UD ) ;
		break ;
	case 6 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] < 0 ){
			if( net_reg_mes_no == 0 ){
				net_reg_send_step = 8 ;
				net_w.timer[0] = 12 ;
				net_mes_answer( 60 ) ;
			}
			else {
				net_reg_send_step ++ ;
				net_call_ok = 1 ;
				net_w.timer[0] = 12 ;
				net_mes_answer( 60 ) ;
			}
		}
		break ;
	case 7 :
		if( -- net_w.timer[0] > 0 ) break ;
		net_reg_send_step = 0 ;
		break ;
	case 8 :
		if( -- net_w.timer[0] > 0 ) break ;
		memcpy( &net_riv_save[net_riv_first + net_riv_sel], &net_riv_save[net_riv_first + net_riv_sel + 1],
			( 49 - net_riv_first - net_riv_sel ) * sizeof( NET_REC ) ) ;
		net_riv_save[49].name[0] = 0 ;
		net_riv_save[49].handle[0] = 0 ;
		net_riv_save[49].cnt = 0 ;
		if( !net_mdm_loaded ){
			net_reg_send_step = 0 ;
			net_call_ok = 1 ;
			memcpy( net_rival_rec, net_riv_save, sizeof( net_rival_rec ) ) ;
		}
		else {
			net_reg_send_step ++ ;
			net_call_ok = 0 ;
			card_init2() ;
			memcpy( card_rival_rec, net_riv_save, sizeof( card_rival_rec ) ) ;
		}
		break ;
	case 9 :
		if( ( n = card_net_auto( net_sys_port, net_sys_slot ) ) ){
			net_reg_send_step = 0 ;
			net_call_ok = 1 ;
			if( n < 0 ){
				memcpy( net_riv_save, net_rival_rec, sizeof( net_riv_save ) ) ;
				memcpy( card_rival_rec, net_rival_rec, sizeof( card_rival_rec ) ) ;
			}
			else memcpy( net_rival_rec, card_rival_rec, sizeof( net_rival_rec ) ) ;
		}
		break ;
	}
}

void search_move_00( void )
{
	Input_UserId( 0 ) ;
}

void search_move_10( void )
{
	Input_UserComment( 0 ) ;
}

/* the entry sent to the server */
void search_move_20( void )
{
	switch( net_reg_send_step ){
	case 0 :
		if( Task_bar_ck() ) return ;
		if( tk_sw_OK_ck() ){
			if( net_reg_name_whole ){
				net_reg_send_step ++ ;
				Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
				net_reg_kbd_wait = 20 ;
				tk_disp_dialog( net_reg_mes_no = 53 ) ;
				net_reg_sel_done = 1 ;
				net_match_2() ;
				break ;
			}
		}
		else if( net_cancel_ck() ){
			net_reg_sel = 3 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			break ;
		}
		else net_reg_sel = net_reg_cursor_move( 0 ) ;
		break ;
	case 1 :
		net_reg_kbd_wait -- ;
		if( net_reg_kbd_wait <= 0 ){
			net_reg_send_step ++ ;
			net_reg_sel_done = 0 ;
		}
		break ;
	case 2 :
		switch( net_reg_ans( 0 ) ){
		case 0 :
			break ;
		default :
			net_reg_send_step = 3 ;
			net_reg_kbd_wait = 16 ;
			net_mes_answer( net_reg_mes_no ) ;
			break ;
		}
		break ;
	case 3 :
		net_reg_kbd_wait -- ;
		if( net_reg_kbd_wait <= 0 ){
			net_reg_send_step ++ ;
			nwSetEff_FreeDialog( 20, net_ans_str ) ;
		}
		break ;
	case 4 :
		break ;
	}
}

/* the rivals kept as they were, or put back */
void search_move_30( void )
{
	switch( net_reg_send_step ){
	case 0 :
		if( Task_bar_ck() ) return ;
		if( tk_sw_OK_ck() ){
			net_reg_send_step ++ ;
			net_w.timer[0] = 16 ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			net_call_ok = 0 ;
			memcpy( net_rival_rec, net_riv_save, sizeof( net_rival_rec ) ) ;
			net_reg_sel_done = 1 ;
			return ;
		}
		else net_reg_sel = net_reg_cursor_move( 0 ) ;
		break ;
	case 1 :
		if( -- net_w.timer[0] <= 0 ) net_reg_send_step ++ ;
		break ;
	default :
		net_reg_step = 10 ;
		break ;
	}
}

/* a rival's name taken for the player's own */
void search_move_40( void )
{
	int i ;

	switch( net_reg_send_step ){
	case 0 :
		if( Task_bar_ck() ) return ;
		if( tk_sw_OK_ck() ){
			net_reg_send_step ++ ;
			net_reg_kbd_wait = 16 ;
			net_reg_sel_done = 1 ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			break ;
		}
		else if( net_cancel_ck() ){
			net_reg_sel = 3 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			break ;
		}
		else net_reg_sel = net_reg_cursor_move( 0 ) ;
		break ;
	case 1 :
		net_reg_kbd_wait -- ;
		if( net_reg_kbd_wait < 0 ){
			net_reg_send_step ++ ;
			net_reg_sel_done = 0 ;
			net_riv_sel = 0 ;
			tk_eff_set( 1, 59, tk_eff_mv9 ) ;
		}
		break ;
	case 2 :
		if( tk_sw_OK_ck() && net_riv_save[net_riv_first + net_riv_sel].name[0] ){
			net_reg_send_step ++ ;
			net_riv_sel_done = 1 ;
			net_reg_kbd_wait = 16 ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			break ;
		}
		else if( net_cancel_ck() ){
			net_reg_send_step = 0 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			break ;
		}
		if( net_trg_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP || net_kbd.key == PDD_KEYUS_TAB && net_kbd.shift & KB_SHIFT ){
			net_riv_sel -- ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
			if( net_riv_sel < 0 ){
				if( !net_riv_first ){
					for( i = 0 ; i < 50 ; i ++ ){
						if( net_riv_save[i].name[0] == 0 ) break ;
					}
					if( i < 3 ) net_riv_sel = !i ? 0 : i - 1 ;
					else {
						net_riv_first = i - 3 ;
						net_riv_sel = 2 ;
					}
				}
				else {
					net_riv_first -- ;
					net_riv_sel = 0 ;
				}
			}
		}
		if( net_trg_ck( KEY_DOWN ) || net_kbd.key == PDD_KEYUS_DOWN || net_kbd.key == PDD_KEYUS_TAB ){
			net_riv_sel ++ ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
			if( net_riv_sel > 2 ){
				if( net_riv_first + net_riv_sel >= 50 || net_riv_save[net_riv_first + net_riv_sel].name[0] == 0 ){
					net_riv_sel = 0 ;
					net_riv_first = 0 ;
				}
				else {
					net_riv_sel = 2 ;
					net_riv_first ++ ;
				}
			}
			else if( net_riv_save[net_riv_first + net_riv_sel].name[0] == 0 ) net_riv_sel -- ;
		}
		break ;
	case 3 :
		net_reg_kbd_wait -- ;
		if( net_reg_kbd_wait < 0 ){
			net_reg_send_step = 0 ;
			net_riv_sel_done = 0 ;
			strcpy( net_target_id, net_riv_save[net_riv_first + net_riv_sel].name ) ;
			if( net_target_id[0] && strlen( net_target_id ) == 6 ) net_reg_name_whole = 1 ;
			else net_reg_name_whole = 0 ;
		}
		break ;
	}
}

void search_move_50( void )
{
	Move_SaveDataEdit( 0 ) ;
}

/* the player's message sent to the server */
void search_move_60( void )
{
	switch( net_reg_send_step ){
	case 0 :
		if( Task_bar_ck() ) return ;
		if( tk_sw_OK_ck() ){
			if( net_reg_name_whole ){
				net_reg_send_step ++ ;
				Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
				tk_disp_dialog( net_reg_mes_no = 92 ) ;
				net_reg_kbd_wait = 20 ;
				net_reg_sel_done = 1 ;
				net_match_3() ;
			}
		}
		else if( net_cancel_ck() ){
			net_reg_sel = 3 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			break ;
		}
		else net_reg_sel = net_reg_cursor_move( 0 ) ;
		break ;
	case 1 :
		net_reg_kbd_wait -- ;
		if( net_reg_kbd_wait <= 0 ){
			net_reg_send_step ++ ;
			net_reg_sel_done = 0 ;
		}
		break ;
	case 2 :
		switch( net_reg_ans( 0 ) ){
		case 0 :
			break ;
		default :
			net_reg_send_step = 3 ;
			net_reg_kbd_wait = 16 ;
			net_mes_answer( net_reg_mes_no ) ;
			break ;
		}
		break ;
	case 3 :
		net_reg_kbd_wait -- ;
		if( net_reg_kbd_wait <= 0 ){
			net_reg_send_step ++ ;
			nwSetEff_FreeDialog( 20, net_ans_str ) ;
		}
		break ;
	case 4 :
		break ;
	}
}

/* the player's entry taken off the server */
void search_move_70( void )
{
	switch( net_reg_send_step ){
	case 0 :
		if( Task_bar_ck() ) return ;
		if( tk_sw_OK_ck() ){
			if( net_reg_name_whole ){
				net_reg_send_step ++ ;
				Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
				net_reg_kbd_wait = 62 ;
				tk_disp_dialog( net_reg_mes_no = 114 ) ;
				net_reg_sel_done = 1 ;
				net_match_4() ;
				break ;
			}
		}
		else if( net_cancel_ck() ){
			net_reg_sel = 3 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			break ;
		}
		else net_reg_sel = net_reg_cursor_move( 0 ) ;
		break ;
	case 1 :
		net_reg_kbd_wait -- ;
		if( net_reg_kbd_wait <= 0 ){
			net_reg_send_step ++ ;
			net_reg_sel_done = 0 ;
		}
		break ;
	case 2 :
		switch( net_reg_ans( 0 ) ){
		case 0 :
			break ;
		case 1 :
			net_reg_send_step = 3 ;
			net_reg_kbd_wait = 16 ;
			net_mes_answer( net_reg_mes_no ) ;
			break ;
		case 2 :
			net_reg_send_step = 5 ;
			net_reg_kbd_wait = 16 ;
			net_mes_answer( net_reg_mes_no ) ;
			break ;
		}
		break ;
	case 3 :
		net_reg_kbd_wait -- ;
		if( net_reg_kbd_wait <= 0 ){
			net_reg_send_step ++ ;
			nwSetEff_FreeDialog( 20, net_ans_str ) ;
			break ;
		}
		break ;
	case 4 :
		break ;
	case 5 :
		net_reg_step ++ ;
		net_reg_send_step = 0 ;
		break ;
	}
}

/* the page of the name: the name kept, or the fight asked for at once */
void SearchResult( void )
{
	PLAYER_WORK *w ;

	switch( net_reg_send_step ){
	case 0 :
		net_reg_send_step ++ ;
		net_reg_sel = 0 ;
		net_reg_sel_done = 0 ;
		net_wk_kill() ;
		tk_bg_set() ;
		tk_eff_set( 1, 27, net_reg_name_disp ) ;
		tk_eff_set( 1, 39, tk_eff_dummy ) ;
		tk_eff_set( 1, 0xa8, tk_eff_dummy ) ;
		net_mdm_mark_set() ;
		if( net_req.game == 1 && net_req.req_kind == 1 && net_req.room ) break ;
		w = tk_eff_set( 1, 28, tk_eff_dummy ) ;
		w->obj_flag |= OBJ_SCALE ;
		w->scale.x = 0.6f ;
		w->scale.y = 1.2f ;
		w->scale.z = 1.0f ;
		w->pos.x = -151.0f ;
		w->pos.y = -160.0f ;
		w->pos.z = 3.15f ;
		net_reg_sel = 1 ;
		break ;
	case 1 :
		if( !net_reg_sel ){
			if( net_trg_ck( KEY_RIGHT ) || net_kbd.key == PDD_KEYUS_RIGHT ){
				net_reg_sel = 1 ;
				Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
			}
		}
		else if( net_req.game == 1 && net_req.req_kind == 1 && net_req.room ){
			if( net_trg_ck( KEY_LEFT ) || net_kbd.key == PDD_KEYUS_LEFT ){
				net_reg_sel = 0 ;
				Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
			}
		}
		if( tk_sw_OK_ck() ){
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			if( !net_reg_sel ){
				net_reg_send_step ++ ;
				net_reg_kbd_wait = 62 ;
				tk_disp_dialog( net_reg_mes_no = 52 ) ;
				net_reg_sel_done = 1 ;
				net_match_5() ;
			}
			else {
				net_reg_sel_done = 1 ;
				net_reg_send_step = 6 ;
				net_reg_kbd_wait = 16 ;
			}
		}
		else if( net_cancel_ck() ){
			net_reg_sel = 1 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			break ;
		}
		break ;
	case 2 :
		net_reg_kbd_wait -- ;
		if( net_reg_kbd_wait <= 0 ) net_reg_send_step ++ ;
		break ;
	case 3 :
		switch( net_reg_ans( 0 ) ){
		case 0 :
			break ;
		default :
			net_reg_send_step = 4 ;
			net_reg_kbd_wait = 16 ;
			net_mes_answer( net_reg_mes_no ) ;
			break ;
		}
		break ;
	case 4 :
		net_reg_kbd_wait -- ;
		if( net_reg_kbd_wait <= 0 ){
			net_reg_send_step ++ ;
			nwSetEff_FreeDialog( 20, net_ans_str ) ;
		}
		break ;
	case 5 :
		break ;
	case 6 :
		net_reg_kbd_wait -- ;
		if( net_reg_kbd_wait <= 0 ) net_match_7() ;
		break ;
	}
}

/* the page of the player's entry, its choices run */
void search_move( void )
{
	static void ( *func_tbl[8] )( void ) = {
		search_move_00, search_move_10, search_move_20, search_move_30,
		search_move_40, search_move_50, search_move_60, search_move_70,
	} ;
	PLAYER_WORK *w ;

	switch( net_reg_step ){
	case 0 :
		net_reg_step ++ ;
		tk_bg_set() ;
		tk_eff_set( 1, 18, tk_eff_dummy ) ;
		tk_eff_set( 1, 0xa2, tk_eff_dummy ) ;
		if( ( w = tk_eff_set( 1, 26, tk_eff_mv8 ) ) != 0 ){
			w->type = 0 ;
			w->char_side = 0 ;
		}
		if( ( w = tk_eff_set( 1, 27, tk_eff_mv8 ) ) != 0 ){
			w->type = 0 ;
			w->char_side = 1 ;
		}
		if( ( w = tk_eff_set( 1, 26, tk_eff_mv8 ) ) != 0 ){
			w->type = 0 ;
			w->char_side = 2 ;
		}
		net_mdm_mark_set() ;
		break ;
	case 1 :
		func_tbl[net_reg_sel]() ;
		break ;
	case 2 :
		SearchResult() ;
		break ;
	default :
		net_call_ok = 1 ;
		net_match_8() ;
		break ;
	}
}

/* the server's answer, as it came */
Sint8 net_reg_ans( Uint8 flag )
{
	return net_srv_ans ;
}

void message_move_00( void )
{
	Input_UserId( 1 ) ;
}

void message_move_10( void )
{
	Input_UserComment( 1 ) ;
}

/* the player's message sent to the server, from the second page */
void message_move_20( void )
{
	switch( net_reg_send_step ){
	case 0 :
		if( tk_sw_OK_ck() ){
			if( net_reg_name_whole ){
				net_reg_send_step ++ ;
				Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
				tk_disp_dialog( net_reg_mes_no = 92 ) ;
				net_reg_kbd_wait = 20 ;
				net_reg_sel_done = 1 ;
				net_match_3() ;
			}
		}
		else if( net_cancel_ck() ){
			net_reg_sel = 3 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			break ;
		}
		else net_reg_sel = net_reg_cursor_move( 1 ) ;
		break ;
	case 1 :
		net_reg_kbd_wait -- ;
		if( net_reg_kbd_wait <= 0 ){
			net_reg_send_step ++ ;
			net_reg_sel_done = 0 ;
		}
		break ;
	case 2 :
		switch( net_reg_ans( 0 ) ){
		case 0 :
			break ;
		default :
			net_reg_send_step = 3 ;
			net_reg_kbd_wait = 16 ;
			net_mes_answer( net_reg_mes_no ) ;
			break ;
		}
		break ;
	case 3 :
		net_reg_kbd_wait -- ;
		if( net_reg_kbd_wait <= 0 ){
			net_reg_send_step ++ ;
			nwSetEff_FreeDialog( 20, net_ans_str ) ;
		}
		break ;
	case 4 :
		break ;
	}
}

/* the rivals kept as they were, or put back, from the second page */
void message_move_30( void )
{
	switch( net_reg_send_step ){
	case 0 :
		if( tk_sw_OK_ck() ){
			net_reg_send_step ++ ;
			net_reg_sel_done = 1 ;
			net_w.timer[0] = 16 ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			net_call_ok = 0 ;
			memcpy( net_rival_rec, net_riv_save, sizeof( net_rival_rec ) ) ;
		}
		else net_reg_sel = net_reg_cursor_move( 1 ) ;
		break ;
	case 1 :
		if( -- net_w.timer[0] <= 0 ) net_reg_send_step ++ ;
		break ;
	default :
		net_reg_step ++ ;
		break ;
	}
}

void net_reg_rivals_2( void )
{
	Move_SaveDataEdit( 1 ) ;
}

/* the rival just met kept among the rivals, or put among them */
void message_move_40( void )
{
	Sint32 j ;
	Sint32 i ;
	int n ;
	Sint32 found ;

	switch( net_reg_send_step ){
	case 0 :
		if( tk_sw_OK_ck() ){
			found = 0 ;
			for( j = 0 ; j < 50 ; j ++ ){
				if( strcmp( net_riv_save[j].name, net_riv_id ) == 0 ){
					if( strcmp( net_riv_save[j].handle, net_riv_handle ) == 0 ) found = 1 ;
				}
			}
			if( !found ){
				net_reg_send_step ++ ;
				net_reg_kbd_wait = 16 ;
				net_reg_sel_done = 1 ;
				Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
				break ;
			}
		}
		else if( net_cancel_ck() ){
			net_reg_sel = 3 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			break ;
		}
		else net_reg_sel = net_reg_cursor_move( 1 ) ;
		break ;
	case 1 :
		net_reg_kbd_wait -- ;
		if( net_reg_kbd_wait < 0 ){
			net_reg_send_step ++ ;
			net_reg_sel_done = 0 ;
			net_reg_mes_no = 1 ;
			net_w.timer[0] = 32 ;
			tk_disp_dialog2( 32, &net_reg_mes_no ) ;
		}
		break ;
	case 2 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] ) break ;
		net_reg_send_step ++ ;
		break ;
	case 3 :
		net_sel_move_kbd( &net_reg_mes_no, 1, SEL_UD_STOP ) ;
		if( tk_sw_OK_ck() ){
			net_reg_send_step ++ ;
			net_mes_decided = 1 ;
			net_w.timer[0] = 16 ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
		}
		else if( net_cancel_ck() ){
			net_reg_send_step = 0 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			net_mes_answer( 32 ) ;
			break ;
		}
		break ;
	case 4 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] >= 0 ) return ;
		if( !net_reg_mes_no ){
			net_reg_send_step ++ ;
			net_w.timer[0] = 32 ;
		}
		else net_reg_send_step = 0 ;
		net_mes_answer( 32 ) ;
		return ;
	case 5 :
		if( -- net_w.timer[0] > 0 ) break ;
		net_reg_send_step ++ ;
		found = 0 ;
		for( i = 0 ; i < 50 ; i ++ ){
			if( strcmp( net_riv_save[i].name, net_riv_id ) == 0 ){
				strcpy( net_riv_save[i].handle, net_riv_handle ) ;
				found = 1 ;
				net_call_ok = 0 ;
				break ;
			}
			else if( !net_riv_save[i].name[0] ){
				strcpy( net_riv_save[i].name, net_riv_id ) ;
				strcpy( net_riv_save[i].handle, net_riv_handle ) ;
				net_riv_save[i].cnt = 0 ;
				found = 1 ;
				net_call_ok = 0 ;
				break ;
			}
		}
		if( !found ){
			net_reg_send_step = 9 ;
			net_w.timer[0] = 332 ;
			tk_disp_dialog( net_reg_send_mes = 22 ) ;
		}
		break ;
	case 6 :
		memcpy( card_rival_rec, net_riv_save, sizeof( card_rival_rec ) ) ;
		if( net_mdm_loaded == 0 ){
			net_reg_send_step = 0 ;
			net_call_ok = 1 ;
			memcpy( net_rival_rec, net_riv_save, sizeof( net_rival_rec ) ) ;
		}
		else {
			net_reg_send_step ++ ;
			net_call_ok = 0 ;
			card_init2() ;
		}
		break ;
	case 7 :
		if( ( n = card_net_auto( net_sys_port, net_sys_slot ) ) ){
			net_reg_send_step = 0 ;
			net_call_ok = 1 ;
			if( n < 0 ){
				memcpy( net_riv_save, net_rival_rec, sizeof( net_riv_save ) ) ;
				memcpy( card_rival_rec, net_rival_rec, sizeof( card_rival_rec ) ) ;
			}
			else memcpy( net_rival_rec, card_rival_rec, sizeof( net_rival_rec ) ) ;
		}
		break ;
	case 8 :
		break ;
	case 9 :
		if( -- net_w.timer[0] > 0 ) break ;
		net_reg_send_step ++ ;
		net_w.timer[0] = 32 ;
		net_mes_answer( net_reg_send_mes ) ;
		break ;
	case 10 :
		if( -- net_w.timer[0] > 0 ) break ;
		net_reg_send_step = 0 ;
		net_call_ok = 1 ;
		break ;
	}
}

/* the second page of the player's entry, its choices run; 1 when it is left */
Sint32 message_move( void )
{
	static void ( *func_tbl[7] )( void ) = {
		message_move_00, message_move_10, message_move_20, message_move_30,
		message_move_40, net_reg_rivals_2, message_move_00,
	} ;
	PLAYER_WORK *w ;

	switch( net_reg_step ){
	case 0 :
		net_reg_step ++ ;
		tk_bg_set() ;
		tk_eff_set( 1, 63, tk_eff_dummy ) ;
		tk_eff_set( 1, 0xac, tk_eff_dummy ) ;
		if( ( w = tk_eff_set( 1, 26, tk_eff_mv8 ) ) != 0 ){
			w->type = 1 ;
			w->char_side = 0 ;
		}
		if( ( w = tk_eff_set( 1, 27, tk_eff_mv8 ) ) != 0 ){
			w->type = 1 ;
			w->char_side = 1 ;
		}
		if( ( w = tk_eff_set( 1, 26, tk_eff_mv8 ) ) != 0 ){
			w->type = 1 ;
			w->char_side = 2 ;
		}
		net_mdm_mark_set() ;
		break ;
	case 1 :
		func_tbl[net_reg_sel]() ;
		break ;
	default :
		net_call_ok = 1 ;
		net_match_8() ;
		return 1 ;
	}
	return 0 ;
}

/* the choice the cursor moves to, by the key pressed */
int net_reg_cursor_move( Uint8 flag )
{
	Uint8 k ;

	k = 0 ;
	if( net_trg_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP ){
		k = 1 ;
		Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
	}
	else if( net_trg_ck( KEY_DOWN ) || net_kbd.key == PDD_KEYUS_DOWN ){
		k = 2 ;
		Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
	}
	else if( net_trg_ck( KEY_LEFT ) || net_kbd.key == PDD_KEYUS_LEFT ){
		k = 3 ;
		Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
	}
	else if( net_trg_ck( KEY_RIGHT ) || net_kbd.key == PDD_KEYUS_RIGHT ){
		k = 4 ;
		Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
	}
	else if( net_kbd.key == PDD_KEYUS_TAB && net_kbd.shift & KB_SHIFT ){
		k = 6 ;
		Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
	}
	else if( net_kbd.key == PDD_KEYUS_TAB ){
		k = 5 ;
		Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
	}
	return net_reg_cursor_tbl[flag][net_reg_sel * 7 + k] ;
}
