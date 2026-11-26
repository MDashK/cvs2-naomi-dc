/* A file from the network saved to the memory card: the choice of one of the files to take, asked
   yes or no, the file asked of the server and its sum checked, then saved, with the messages on the
   way, the list's lines and its cursor. */
#include "dc.h"
#include "scr.h"

#define NET_FILE_BUFF	( ( Uint8 * )RAM_ADRS( 0x0C510000 ) )	/* where a file from the server is kept */

extern PLAYER_WORK *tk_eff_set( Uint8 kind, Sint16 no, void ( *func )( PLAYER_WORK *w ) ) ;	/* this module declared the kind unsigned */
extern void tk_eff_dummy( PLAYER_WORK *w ) ;
extern void net_blink_init( PLAYER_WORK *w ) ;
extern void net_blink( PLAYER_WORK *w ) ;
extern void net_flash( PLAYER_WORK *w ) ;
extern Sint8 net_sel_move( Uint8 *p, Uint8 a, int b ) ;	/* a choice moved by the keys */
extern void tk_bg_set( void ) ;
extern Sint16 net_trg_ck( int key ) ;
extern void Sound_Heart_SYSTEM( int a, int b ) ;
extern void net_mdm_mark_set( void ) ;
extern Sint32 Task_bar_ck( void ) ;
extern void nwDispStr_Html( Float x, Float y, Float z, char *str ) ;
extern void net_scr_reset( Uint8 flag ) ;
extern void net_gauge_close( void ) ;
extern Sint32 replay_save_move( void ) ;	/* the last match's replay saved: nonzero once done */
extern void nwReq_DownLoadData( Uint8 no ) ;
extern void fade_set( int col, int time, int out ) ;
extern void file_data_set( int kind, void *data ) ;
extern char *strstr( const char *s1, const char *s2 ) ;

extern Sint8 net_call_ok ;
extern Uint8 *net_file_p ;	/* the file's bytes, as they are checked or sent */
extern Uint8 net_file_cnt ;	/* the files to take */
extern char net_file_line[3][768] ;	/* their lines */
extern char net_file_name[3][128] ;	/* and their names */
extern Uint32 net_file_size ;	/* the file's size */
extern Uint32 net_file_sum ;	/* its sum */
extern Uint8 net_disp_set ;	/* set when a step chose this frame's drawing */
extern Uint8 net_wk_moved ;	/* set when a step moved the works itself */
extern Uint8 net_card_busy ;
extern Uint8 net_mes_decided ;

Float net_save_dummy[4] = { 0.0f, 0.0f, 0.0f, 0.0f } ;	/* not read */
Float net_file_lines_pos[6] = { 104.0f, 115.0f, 104.0f, 229.0f, 104.0f, 343.0f } ;	/* the files' lines */

void Set_DownLoadChar( NET_FILE *file ) ;
Sint32 net_file_sum_ck( Uint8 *p ) ;
void net_file_lines( PLAYER_WORK *w ) ;
void net_file_cursor( PLAYER_WORK *w ) ;

/* a file saved: 1 when the player goes back, -1 until then */
Sint32 nwSetMenu_DbDownLoad( NET_FILE *file )
{
	switch( file->routine_0 ){
	case 0 :
		file->routine_0 ++ ;
		Set_DownLoadChar( file ) ;
		break ;
	case 1 :
		net_call_ok = 1 ;
		if( !Task_bar_ck() ){
			net_sel_move( &file->sel_no, net_file_cnt, SEL_UD_STOP ) ;
			if( net_trg_ck( 0x1010 ) ){
				file->routine_0 ++ ;
				file->mes_no = 1 ;
				file->timer = 16 ;
				Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			}
			else if( net_trg_ck( KEY_MK ) ){
				if( file->sel_no != net_file_cnt ){
					file->sel_no = net_file_cnt ;
					Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
				}
			}
		}
		break ;
	case 2 :
		file->timer -- ;
		if( file->timer >= 0 ) break ;
		if( file->sel_no != net_file_cnt ){
			file->routine_0 ++ ;
			file->routine_1 = 0 ;
			file->mes_no = 0 ;
		}
		else return 1 ;
		break ;
	case 3 :	/* asked yes or no */
		switch( file->routine_1 ){
		case 0 :
			file->routine_1 ++ ;
			net_call_ok = 0 ;
			file->yes_no = 1 ;
			file->timer = 32 ;
			tk_disp_dialog2( 4, &file->yes_no ) ;
			break ;
		case 1 :
			file->timer -- ;
			if( file->timer < 0 ) file->routine_1 ++ ;
			break ;
		case 2 :
			net_sel_move( &file->yes_no, 1, SEL_UD_STOP ) ;
			if( net_trg_ck( 0x1010 ) ){
				net_mes_decided = 1 ;
				file->routine_1 ++ ;
				file->timer = 16 ;
				Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			}
			else if( net_trg_ck( KEY_MK ) ){
				file->routine_0 = 1 ;
				file->routine_1 = 0 ;
				Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
				net_mes_answer( 4 ) ;
			}
			break ;
		case 3 :
			file->timer -- ;
			if( file->timer < 0 ){
				file->routine_1 ++ ;
				file->timer = 12 ;
				net_mes_answer( 4 ) ;
			}
			break ;
		case 4 :
			file->timer -- ;
			if( file->timer >= 0 ) break ;
			if( !file->yes_no ){
				file->routine_0 ++ ;
				file->routine_1 = 0 ;
			}
			else {
				file->routine_0 = 1 ;
				file->routine_1 = 0 ;
			}
			break ;
		}
		break ;
	case 4 :	/* the file asked of the server and checked */
		switch( file->routine_1 ){
		case 0 :
			file->routine_1 ++ ;
			file->timer = 32 ;
			tk_disp_dialog( 6 ) ;
			break ;
		case 1 :
			file->timer -- ;
			if( file->timer >= 0 ) break ;
			file->routine_1 ++ ;
			file->file_err = 0 ;
			nwReq_DownLoadData( file->sel_no ) ;
			break ;
		case 2 :
			file->routine_1 ++ ;
			file->timer = 30 ;
			break ;
		case 3 :
			file->timer -- ;
			if( file->timer >= 0 ) break ;
			file->routine_1 ++ ;
			file->timer = 12 ;
			net_mes_answer( 6 ) ;
			net_gauge_close() ;
			break ;
		case 4 :
			file->timer -- ;
			if( file->timer < 0 ){
				if( !net_file_sum_ck( NET_FILE_BUFF ) || file->file_err ){
					file->routine_0 ++ ;
					file->routine_1 = 0 ;
					net_call_ok = 1 ;
				}
				else {
					file->routine_0 = 6 ;
					file->routine_1 = 0 ;
				}
			}
			break ;
		}
		break ;
	case 5 :	/* it did not come */
		switch( file->routine_1 ){
		case 0 :
			file->routine_1 ++ ;
			file->timer = 152 ;
			tk_disp_dialog( 9 ) ;
			break ;
		case 1 :
			file->timer -- ;
			if( file->timer < 0 ){
				file->routine_1 ++ ;
				file->timer = 12 ;
				net_mes_answer( 9 ) ;
			}
			break ;
		case 2 :
			file->timer -- ;
			if( file->timer >= 0 ) break ;
			file->routine_0 = 1 ;
			file->routine_1 = 0 ;
			break ;
		}
		break ;
	case 6 :	/* it came */
		switch( file->routine_1 ){
		case 0 :
			file->routine_1 ++ ;
			file->timer = 92 ;
			tk_disp_dialog( 13 ) ;
			break ;
		case 1 :
			file->timer -- ;
			if( file->timer < 0 ){
				file->routine_1 ++ ;
				file->timer = 12 ;
				net_mes_answer( 13 ) ;
			}
			break ;
		case 2 :
			file->timer -- ;
			if( file->timer >= 0 ) break ;
			file->routine_0 = 7 ;
			file->routine_1 = 0 ;
			break ;
		}
		break ;
	case 7 :	/* saved to the memory card */
		switch( file->routine_1 ){
		case 0 :
			file->routine_1 ++ ;
			Sys->routine_2 = 0 ;
			memory_card_move_init() ;
			if( strstr( net_file_name[file->sel_no], ".SYS" ) ) file->mode = 0 ;
			else file->mode = 1 ;
			file->timer = 20 ;
			fade_set( -1, 20, 1 ) ;
			file_data_set( file->mode, NET_FILE_BUFF ) ;
			break ;
		case 1 :
			file->timer -- ;
			if( file->timer >= 0 ) break ;
			file->routine_1 ++ ;
			break ;
		case 2 :
			if( !file->mode ){
				net_card_busy = 1 ;
				if( !memory_card_move( CARD_SYS | CARD_SAVE ) ){
					net_disp_set = 1 ;
					SysTransSet( scene_disp_c ) ;
					return -1 ;
				}
			}
			else {
				net_wk_moved = 1 ;
				net_disp_set = 1 ;
				net_card_busy = 1 ;
				if( !replay_save_move() ) return -1 ;
			}
			file->routine_1 ++ ;
			net_scr_reset( 1 ) ;
			Set_DownLoadChar( file ) ;
			file->timer = 20 ;
			fade_set( -1, 20, 0 ) ;
			break ;
		case 3 :
			file->timer -- ;
			if( file->timer >= 0 ) break ;
			file->routine_0 = 1 ;
			file->routine_1 = 0 ;
			net_call_ok = 1 ;
			break ;
		}
		break ;
	}
	return -1 ;
}

/* the list put up, its slots without a file shut */
void Set_DownLoadChar( NET_FILE *file )
{
	static const Float pos_tbl[3] = { 0.0f, 35.0f, -80.0f } ;	/* each slot's y */
	PLAYER_WORK *w ;
	int i ;

	tk_bg_set() ;
	tk_eff_set( 1, 0x99, net_file_lines ) ;
	tk_eff_set( 1, 0xb7, tk_eff_dummy ) ;
	w = tk_eff_set( 1, 0x98, net_file_cursor ) ;
	w->type = 0 ;
	w->ef_w = ( PLAYER_WORK * )file ;
	w = tk_eff_set( 1, 26, net_file_cursor ) ;
	w->type = 1 ;
	w->ef_w = ( PLAYER_WORK * )file ;
	for( i = 0 ; i < 3 ; i ++ ){
		if( net_file_cnt <= i ){
			w = tk_eff_set( 1, 28, tk_eff_dummy ) ;
			w->disp_flag = 1 ;
			w->obj_flag |= OBJ_SCALE ;
			w->pos.x = 0.0f ;
			w->pos.y = pos_tbl[i] ;
			w->pos.z = 1.5f ;
			w->scale.x = 1.8f ;
			w->scale.y = 1.0f ;
		}
	}
	net_mdm_mark_set() ;
}

/* the file's sum checked: 1 when it is right */
Sint32 net_file_sum_ck( Uint8 *p )
{
	Uint32 sum ;
	Uint32 i ;

	net_file_p = p ;
	sum = 0 ;
	for( i = 0 ; i < net_file_size ; i ++ ){
		sum += *net_file_p ;
		net_file_p ++ ;
	}
	if( net_file_sum == sum ) return 1 ;
	return 0 ;
}

/* the files' lines */
void net_file_lines( PLAYER_WORK *w )
{
	nwDispStr_Html( net_file_lines_pos[0], net_file_lines_pos[1], 858.0f, net_file_line[0] ) ;
	nwDispStr_Html( net_file_lines_pos[2], net_file_lines_pos[3], 858.0f, net_file_line[1] ) ;
	nwDispStr_Html( net_file_lines_pos[4], net_file_lines_pos[5], 858.0f, net_file_line[2] ) ;
}

/* the cursor on the files (type 0) and on going back (1) */
void net_file_cursor( PLAYER_WORK *w )
{
	static const Float pos_tbl[5] = { 0.0f, -115.0f, -230.0f, -196.0f, 1.0f } ;	/* its y on each file, then on going back and its scale */
	NET_FILE *file = ( NET_FILE * )w->ef_w ;

	if( w->type && file->sel_no == net_file_cnt ){
		w->disp_flag = 1 ;
		w->pos.x = 140.0f ;
		w->pos.y = pos_tbl[3] ;
		w->scale.x = 1.0f ;
		w->scale.y = pos_tbl[4] ;
	}
	else if( !w->type && file->sel_no < net_file_cnt ){
		w->disp_flag = 1 ;
		w->pos.x = 0.0f ;
		w->pos.y = pos_tbl[file->sel_no] ;
	}
	else w->disp_flag = 0 ;
	switch( w->routine_1 ){
	case 0 :
		w->routine_1 ++ ;
		w->obj_flag |= OBJ_SCALE ;
		w->scale.x = 1.0f ;
		w->scale.y = 1.0f ;
		w->scale.z = 1.0f ;
		net_blink_init( w ) ;
	case 1 :
	case 2 :
		if( file->mes_no ){
			w->routine_1 = 3 ;
			net_blink_init( w ) ;
		}
		else net_blink( w ) ;
		break ;
	case 3 :
		if( !file->mes_no ) w->routine_1 = 0 ;
		else net_flash( w ) ;
		break ;
	}
}
