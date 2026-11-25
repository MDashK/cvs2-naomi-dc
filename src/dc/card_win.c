/* The works of the choice of a memory card entry: the cursor on the entries, the cursor on yes and
   no, and the window that slides down with them. */
#include "dc.h"

extern void net_blink_init( PLAYER_WORK *w ) ;
extern void net_blink( PLAYER_WORK *w ) ;
extern void net_flash( PLAYER_WORK *w ) ;

/* the cursor on the entries */
void net_card_cursor( PLAYER_WORK *w )
{
	static const Float y_tbl[3] = { 0.0f, -80.0f, -160.0f } ;
	NET_FILE *file ;

	file = (NET_FILE *)w->ef_w ;
	switch( w->routine_1 ){
	case 0 :
		w->routine_1 ++ ;
		w->pos.x = 0.0f ;
		net_blink_init( w ) ;
	case 1 :
	case 2 :
		w->pos.y = y_tbl[file->sel_no] ;
		if( file->mes_no == 1 ){
			w->routine_1 = 3 ;
			net_blink_init( w ) ;
		}
		else net_blink( w ) ;
		break ;
	case 3 :
		if( file->mes_no == 1 ) net_flash( w ) ;
		else w->routine_1 ++ ;
		break ;
	case 4 :
		if( file->mes_no ) net_blink( w ) ;
		else w->routine_1 = 0 ;
		break ;
	}
}

/* the cursor on yes and no */
void net_card_yn_cursor( PLAYER_WORK *w )
{
	static const Float pos_tbl[4] = { -140.0f, -190.0f, 140.0f, -190.0f } ;
	NET_FILE *file ;

	file = (NET_FILE *)w->ef_w ;
	switch( w->routine_1 ){
	case 0 :
		w->routine_1 ++ ;
		w->pos.x = 0.0f ;
		w->disp_flag = 0 ;
		net_blink_init( w ) ;
	case 1 :
		if( file->mes_no != 3 ) break ;
		w->routine_1 = 2 ;
		net_blink_init( w ) ;
		w->disp_flag = 1 ;
		w->pos.x = pos_tbl[file->ans_no * 2] ;
		w->pos.y = pos_tbl[file->ans_no * 2 + 1] ;
		break ;
	case 2 :
		w->pos.x = pos_tbl[file->ans_no * 2] ;
		w->pos.y = pos_tbl[file->ans_no * 2 + 1] ;
		if( file->mes_no == 4 ){
			w->routine_1 = 3 ;
			net_blink_init( w ) ;
		}
		else if( file->mes_no == 0 ) w->routine_1 = 0 ;
		else net_blink( w ) ;
		break ;
	case 3 :
		net_flash( w ) ;
		break ;
	}
}

/* the window, slid down when the entry is chosen */
void net_card_win( PLAYER_WORK *w )
{
	NET_FILE *file ;

	file = (NET_FILE *)w->ef_w ;
	switch( w->routine_1 ){
	case 0 :
		w->routine_1 ++ ;
		w->disp_flag = 0 ;
		w->pos.x = 0.0f ;
		w->pos.y = -80.0f ;
	case 1 :
		if( file->mes_no == 2 ){
			w->routine_1 ++ ;
			w->disp_flag = 1 ;
		}
		break ;
	case 2 :
		w->pos.y += 6.0f ;
		if( w->pos.y >= 0.0f ){
			w->routine_1 ++ ;
			w->pos.y = 0.0f ;
			file->mes_no = 3 ;
		}
		break ;
	case 3 :
		if( file->mes_no == 0 ) w->routine_1 = 0 ;
		break ;
	}
}
