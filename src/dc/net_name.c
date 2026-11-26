/* The name used on the network chosen from the memory card's entries, or typed in, and saved. */
#include "dc.h"
#include "net_wk.h"

extern void *memset( void *s, int c, unsigned long n ) ;
extern char *strcpy( char *s1, const char *s2 ) ;

extern void tk_eff_dummy( PLAYER_WORK *w ) ;
extern void tk_eff_moji( PLAYER_WORK *w ) ;
extern void net_name_win( PLAYER_WORK *w ) ;
extern void net_mdm_mark_set( void ) ;
extern void net_sel_move_kbd( Uint8 *p, int a, int b ) ;	/* a choice moved by the keys */
extern void tk_bg_set( void ) ;
extern Sint16 tk_sw_OK_ck( void ) ;
extern Sint16 net_cancel_ck( void ) ;
extern void Sound_Heart_SYSTEM( int a, int b ) ;
extern void kb_open( int a, int b, char *str, int c, int d ) ;
extern Sint32 kb_main( void ) ;
extern void net_str_clean( char *str, int size ) ;

extern Uint8 net_login_kind ;
extern char net_my_handle[18] ;
extern char net_handle_buf[18] ;
extern char net_entry_handle[3][18] ;
extern Uint8 net_entry_id_cnt ;
extern Uint8 net_entry_used ;	/* the entry used */
extern Uint8 net_mes_decided ;

/* the name chosen: 1 when it is, 0 when backed out of, -1 while it is chosen */
Sint32 net_name_sel( NET_FILE *file )
{
	static Sint8 shut_tbl[4] = { 0, 0, 0, 0 } ;	/* no place of the grid shut */
	static Float unk_tbl[2] = { 50.0f, 50.0f } ;	/* never read */
	PLAYER_WORK *w ;

	switch( file->routine_0 ){
	case 0 :
		file->routine_0 ++ ;
		memset( net_handle_buf, 0, sizeof( net_handle_buf ) ) ;
		strcpy( net_handle_buf, net_entry_handle[net_entry_used] ) ;
		tk_bg_set() ;
		w = tk_eff_set( 1, 0x91, tk_eff_moji ) ;
		w->type = 1 ;
		tk_eff_set( 1, 0xb2, tk_eff_dummy ) ;
		w = tk_eff_set( 1, 35, net_name_win ) ;
		w->type = 0 ;
		w->ef_w = (PLAYER_WORK *)file ;
		w = tk_eff_set( 1, 26, net_name_win ) ;
		w->type = 1 ;
		w->ef_w = (PLAYER_WORK *)file ;
		if( net_login_kind == 1 || net_entry_id_cnt == 0 ){
			w = tk_eff_set( 1, 28, tk_eff_dummy ) ;
			w->obj_flag |= OBJ_SCALE ;
			w->pos.x = -141.0f ;
			w->pos.y = -189.0f ;
			w->pos.z = 1.0f ;
			w->scale.x = 1.64f ;
			w->scale.y = 1.0f ;
		}
		net_mdm_mark_set() ;
		break ;
	case 1 :
		net_grid_move( &file->sel_no, &file->ans_no, 2, 2, shut_tbl ) ;
		if( net_login_kind == 1 || net_entry_id_cnt == 0 ) file->sel_no = 1 ;
		if( tk_sw_OK_ck() ){
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			if( file->ans_no == 0 ){
				file->routine_0 ++ ;
				file->mes_no = 1 ;
				file->timer = 16 ;
			}
			else if( file->sel_no == 0 && file->ans_no ){
				file->routine_0 = 4 ;
				file->routine_1 = 0 ;
			}
			else if( net_handle_buf[0] == '\0' ){
				file->routine_0 = 5 ;
				file->routine_1 = 0 ;
			}
			else {
				file->routine_0 = 6 ;
				file->routine_1 = 0 ;
			}
		}
		else if( net_cancel_ck() ){
			if( net_login_kind != 1 && net_entry_id_cnt ){
				Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
				return 0 ;
			}
		}
		break ;
	case 2 :
		file->timer -- ;
		if( file->timer >= 0 ) break ;
		file->mes_no = 0 ;
		file->routine_0 ++ ;
		kb_open( 0, 0, net_handle_buf, 16, 3 ) ;
		kb_main() ;
		break ;
	case 3 :
		if( kb_main() ){
			file->routine_0 = 1 ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			net_str_clean( net_handle_buf, 18 ) ;
		}
		break ;
	case 4 :
		switch( file->routine_1 ){
		case 0 :
			file->routine_1 ++ ;
			file->mes_no = 1 ;
			file->timer = 16 ;
			break ;
		case 1 :
			file->timer -- ;
			if( file->timer >= 0 ) break ;
			return 0 ;
		}
		break ;
	case 5 :
		switch( file->routine_1 ){
		case 0 :
			file->routine_1 ++ ;
			file->mes_no = 1 ;
			file->timer = 16 ;
			break ;
		case 1 :
			file->timer -- ;
			if( file->timer >= 0 ) break ;
			file->routine_1 ++ ;
			file->mes_no = 2 ;
			file->timer = 152 ;
			tk_disp_dialog( 18 ) ;
			break ;
		case 2 :
			file->timer -- ;
			if( file->timer >= 0 ) break ;
			file->routine_1 ++ ;
			file->timer = 12 ;
			net_mes_answer( 18 ) ;
			break ;
		case 3 :
			file->timer -- ;
			if( file->timer >= 0 ) break ;
			file->routine_0 = 1 ;
			file->routine_1 = 0 ;
			break ;
		}
		break ;
	case 6 :
		switch( file->routine_1 ){
		case 0 :
			file->routine_1 ++ ;
			file->mes_no = 1 ;
			file->timer = 16 ;
			break ;
		case 1 :
			file->timer -- ;
			if( file->timer >= 0 ) break ;
			file->routine_1 ++ ;
			file->mes_no = 2 ;
			file->yes_no = 1 ;
			file->timer = 32 ;
			tk_disp_dialog2( 19, &file->yes_no ) ;
			break ;
		case 2 :
			file->timer -- ;
			if( file->timer >= 0 ) break ;
			file->routine_1 ++ ;
			break ;
		case 3 :
			net_sel_move_kbd( &file->yes_no, 1, SEL_UD_STOP ) ;
			if( tk_sw_OK_ck() ){
				net_mes_decided = 1 ;
				Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
				if( file->yes_no == 0 ){
					file->routine_1 ++ ;
					file->timer = 16 ;
				}
				else {
					file->routine_1 = 6 ;
					file->timer = 16 ;
				}
			}
			else if( net_cancel_ck() ){
				file->routine_1 = 6 ;
				file->timer = 0 ;
				Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			}
			break ;
		case 4 :
			file->timer -- ;
			if( file->timer >= 0 ) break ;
			file->routine_1 ++ ;
			file->timer = 12 ;
			net_mes_answer( 19 ) ;
			break ;
		case 5 :
			file->timer -- ;
			if( file->timer < 0 ){
				strcpy( net_my_handle, net_handle_buf ) ;
				return 1 ;
			}
			break ;
		case 6 :
			file->timer -- ;
			if( file->timer >= 0 ) break ;
			file->routine_0 = 1 ;
			file->routine_1 = 0 ;
			net_mes_answer( 19 ) ;
			break ;
		}
		break ;
	}
	return -1 ;
}
