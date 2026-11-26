/* The network's help: sixteen topics, each a page or more of models, and the server's own topics
   as text, with the marks that show more pages, and the question that ends it. */
#include "dc.h"
#include "net_wk.h"
#include "font.h"

extern void net_wk_obj_set( PLAYER_WORK *w, Sint16 no ) ;	/* the model drawn */
extern void net_blink_init( PLAYER_WORK *w ) ;
extern void net_blink( PLAYER_WORK *w ) ;
extern void net_flash( PLAYER_WORK *w ) ;
extern Sint8 net_sel_move( Uint8 *p, Uint8 a, int b ) ;	/* a choice moved by the keys */
extern void tk_bg_set( void ) ;
extern Sint16 net_trg_ck( int key ) ;
extern void net_wk_kill( void ) ;
extern void Sound_Heart_SYSTEM( int a, int b ) ;
extern void net_mdm_mark_set( void ) ;
extern void nwDispStr_Html( Float x, Float y, Float z, char *str ) ;
extern void net_char_load( int no ) ;
extern void font_zoom_set( Float x, Float y ) ;

extern Uint8 net_routine_0 ;
extern Uint8 net_topic_cnt ;	/* the server's topics */
extern char net_topic_title[10][128] ;	/* their titles */
extern char net_topic_text[10][768] ;	/* their texts */
extern Uint8 net_mes_decided ;

/* each topic's pages: their count, then their models */
static const Sint16 pages_00[] = { 1, 29 } ;
static const Sint16 pages_01[] = { 1, 30 } ;
static const Sint16 pages_02[] = { 2, 31, 32 } ;
static const Sint16 pages_03[] = { 1, 7 } ;
static const Sint16 pages_04[] = { 1, 28 } ;
static const Sint16 pages_05[] = { 1, 9 } ;
static const Sint16 pages_06[] = { 3, 0, 11, 12 } ;
static const Sint16 pages_07[] = { 1, 13 } ;
static const Sint16 pages_08[] = { 1, 14 } ;
static const Sint16 pages_09[] = { 1, 15 } ;
static const Sint16 pages_10[] = { 4, 16, 17, 18, 19 } ;
static const Sint16 pages_11[] = { 1, 20 } ;
static const Sint16 pages_12[] = { 1, 21 } ;
static const Sint16 pages_13[] = { 2, 22, 23 } ;
static const Sint16 pages_14[] = { 1, 24 } ;
static const Sint16 pages_15[] = { 1, 25 } ;

Float help_cur_y[17] = {	/* the cursor's y on each topic */
	84.0f, 58.0f, 32.0f, -20.0f, -46.0f, -72.0f, -98.0f, -124.0f,
	84.0f, 58.0f, 32.0f, 6.0f, -20.0f, -46.0f, -72.0f, -98.0f, -124.0f,
} ;
Float help_srv_cur_y[10] = {	/* and on each of the server's */
	109.0f, 85.0f, 61.0f, 37.0f, 13.0f, -11.0f, -35.0f, -59.0f, -83.0f, -107.0f,
} ;
Sint16 help_list_no[17] = { 2, 2, 2, 2, 2, 2, 2, 2, 3, 3, 3, 3, 3, 3, 3, 3, 3 } ;	/* the list's model for each */
const Sint16 *help_page_tbl[17] = {
	pages_00, pages_01, pages_02, pages_03, pages_04, pages_05, pages_06, pages_07,
	pages_08, pages_09, pages_10, pages_11, pages_12, pages_13, pages_14, pages_15, pages_15,
} ;
char help_exit_str[24] = "PRESS B BUTTON TO EXIT" ;
Float help_srv_pos[8] = { 100.0f, 94.0f, 540.0f, 65.0f, 1.0f, 1.0f, 0.0f, 0.0f } ;	/* the server's topics' place */
Float help_mark_pos[10] = {	/* the marks' places */
	296.0f, 355.0f, 296.0f, 85.0f, 296.0f, 52.0f, 296.0f, 400.0f, 370.0f, 418.0f,
} ;
Float help_ask_cur[4] = { -148.0f, 148.0f, -180.0f, 1.0f } ;	/* the question's cursor: its x for each answer, its y and scale */

void help_obj_text( PLAYER_WORK *w ) ;
void tk_eff_waku( PLAYER_WORK *w ) ;
void help_obj_list( PLAYER_WORK *w ) ;
void tk_eff1_mv( PLAYER_WORK *w ) ;
void help_obj_frame( PLAYER_WORK *w ) ;
void help_obj_cursor( PLAYER_WORK *w ) ;
void help_obj_exit( PLAYER_WORK *w ) ;
void help_end_set( NET_FILE *file, Uint8 end ) ;

/* the help's works put up */
void nwSetChar_RulesAndRegulation( NET_FILE *file )
{
	PLAYER_WORK *w ;

	tk_bg_set() ;
	if( !file->mode ){
		file->disp_page = 0 ;
		file->disp_kind = 0 ;
		w = tk_eff_set( 6, 2, help_obj_list ) ;
		w->ef_w = ( PLAYER_WORK * )file ;
		w->type = 0 ;
		w->disp_flag = 1 ;
		w = tk_eff_set( 6, 2, tk_eff1_mv ) ;
		w->ef_w = ( PLAYER_WORK * )file ;
		w->type = 0 ;
		w->disp_flag = 0 ;
	}
	else {
		file->routine_1 = 2 ;
		file->routine_2 = 0 ;
		file->disp_page = 0 ;
		file->disp_kind = 2 ;
		w = tk_eff_set( 6, 5, help_obj_frame ) ;
		w->ef_w = ( PLAYER_WORK * )file ;
		w->disp_flag = 1 ;
		w = tk_eff_set( 6, 34, help_obj_frame ) ;
		w->ef_w = ( PLAYER_WORK * )file ;
		w->disp_flag = 1 ;
	}
	w = tk_eff_set( 6, 4, tk_eff_waku ) ;
	w->ef_w = ( PLAYER_WORK * )file ;
	w->type = 0 ;
	w->disp_flag = 1 ;
	w = tk_eff_set( 6, 2, help_obj_text ) ;
	w->ef_w = ( PLAYER_WORK * )file ;
	w->type = 0 ;
	w->disp_flag = 0 ;
	w = tk_eff_set( 6, 39, help_obj_exit ) ;
	w->ef_w = ( PLAYER_WORK * )file ;
	w->type = 0 ;
	w->disp_flag = 0 ;
	if( net_topic_cnt ){
		w = tk_eff_set( 6, 33, help_obj_list ) ;
		w->ef_w = ( PLAYER_WORK * )file ;
		w->disp_flag = 0 ;
		w->type = 1 ;
	}
	w = tk_eff_set( 6, 1, help_obj_cursor ) ;
	w->ef_w = ( PLAYER_WORK * )file ;
	net_mdm_mark_set() ;
}

/* the screen faded out, its textures loaded and the works put up */
void help_0( NET_FILE *file )
{
	switch( file->routine_1 ){
	case 0 :
		file->routine_1 ++ ;
		file->timer = 20 ;
		if( net_routine_0 != 3 ) break ;
		fade_set( 0xff000000, 20, 1 ) ;
		break ;
	case 1 :
		file->timer -- ;
		if( file->timer >= 0 ) break ;
		file->routine_1 ++ ;
		net_wk_kill() ;
		net_char_load( 4 ) ;
		break ;
	case 2 :
		file->routine_0 ++ ;
		file->routine_1 = 0 ;
		nwSetChar_RulesAndRegulation( file ) ;
		if( net_routine_0 != 3 ) fade_set( -1, 60, 0 ) ;
		else fade_set( 0xff000000, 20, 0 ) ;
		break ;
	}
}

/* the topics: one chosen, its pages turned, and the server's topics read */
void help_1( NET_FILE *file )
{
	const Sint16 *p ;
	Uint8 n ;

	switch( file->routine_1 ){
	case 0 :
		switch( file->routine_2 ){
		case 0 :
			if( 0 ) Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;	/* left out of the build */
			file->routine_2 ++ ;
			file->mes_no = 0 ;
			file->disp_page = 0 ;
			file->disp_kind = 0 ;
			break ;
		case 1 :
			if( net_trg_ck( 0x1010 ) ){
				file->routine_2 ++ ;
				file->timer = 16 ;
				Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			}
			else if( net_trg_ck( KEY_MK ) ){
				file->routine_0 = 2 ;
				if( 0 ) break ;	/* left out of the build */
				file->routine_1 = 0 ;
				file->routine_2 = 0 ;
				Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			}
			else if( net_sel_move( &file->list_no, !net_topic_cnt ? 15 : 16, SEL_UD_STOP ) ) file->mes_no = 1 ;
			break ;
		case 2 :
			file->timer -- ;
			if( file->timer >= 0 ) break ;
			if( file->list_no != 16 ){
				file->routine_1 ++ ;
				file->routine_2 = 0 ;
				file->disp_page = 1 ;
				file->disp_kind = 1 ;
				p = help_page_tbl[file->list_no] ;
				file->sel_no = *p ;
				file->ans_no = 0 ;
			}
			else {
				file->routine_1 = 2 ;
				file->routine_2 = 0 ;
				file->disp_page = 0 ;
				file->disp_kind = 2 ;
			}
			break ;
		}
		break ;
	case 1 :
		switch( file->routine_2 ){
		case 0 :
			file->routine_2 ++ ;
			p = help_page_tbl[file->list_no] ;
			file->sel_no = *p ;
			file->mes_no = 1 ;
			file->ans_no = 0 ;
			break ;
		case 1 :
			if( net_trg_ck( KEY_MK ) ){
				file->routine_0 = 1 ;
				file->routine_1 = 0 ;
				file->routine_2 = 0 ;
				Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			}
			else if( net_sel_move( &file->ans_no, file->sel_no - 1, SEL_UD_STOP ) ) file->mes_no = 1 ;
			break ;
		}
		break ;
	case 2 :
		switch( file->routine_2 ){
		case 0 :
			file->routine_2 ++ ;
			file->sel_no = 0 ;
			file->ans_no = 0 ;
			file->disp_page = 0 ;
			break ;
		case 1 :
			if( net_trg_ck( 0x1010 ) ){
				file->routine_2 ++ ;
				file->disp_page = 1 ;
				Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			}
			else if( net_trg_ck( KEY_MK ) ){
				if( !file->mode ){
					file->routine_0 = 1 ;
					file->routine_1 = 0 ;
					file->routine_2 = 0 ;
					Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
				}
			}
			else {
				if( 0 ) file->mes_no = 1 ;	/* left out of the build */
				if( !file->mode ) n = net_topic_cnt - 1 ;
				else n = net_topic_cnt ;
				if( net_sel_move( &file->sel_no, n, SEL_UD_STOP ) ){
					if( net_topic_cnt == file->sel_no ){
						file->routine_2 = 3 ;
						file->disp_kind = 3 ;
						file->ans_no = 1 ;
					}
				}
			}
			break ;
		case 2 :
			if( net_trg_ck( KEY_MK ) ){
				file->routine_2 = 1 ;
				file->disp_page = 0 ;
				Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			}
			break ;
		case 3 :
			if( net_sel_move( &file->sel_no, net_topic_cnt, SEL_UD_STOP ) ){
				if( net_trg_ck( KEY_UP ) ){
					file->routine_2 = 1 ;
					file->disp_kind = 2 ;
					file->sel_no = net_topic_cnt - 1 ;
				}
			}
			else if( net_trg_ck( 0x1010 ) ){
				file->mes_no = 1 ;
				Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
				file->routine_2 = !file->ans_no ? 4 : 5 ;
				file->routine_3 = 0 ;
			}
			else if( net_trg_ck( KEY_MK ) ){
				if( !file->ans_no ){
					file->ans_no = 1 ;
					Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
				}
			}
			else net_sel_move( &file->ans_no, 1, SEL_LR_STOP ) ;
			break ;
		case 4 :	/* the question asked: back to the topics, or saved */
			switch( file->routine_3 ){
			case 0 :
				file->routine_3 ++ ;
				file->timer = 16 ;
				break ;
			case 1 :
				file->timer -- ;
				if( file->timer < 0 ){
					file->routine_3 ++ ;
					file->mes_no = 0 ;
					file->yes_no = 1 ;
					file->timer = 32 ;
					tk_disp_dialog2( 25, &file->yes_no ) ;
				}
				break ;
			case 2 :
				file->timer -- ;
				if( file->timer < 0 ) file->routine_3 ++ ;
				break ;
			case 3 :
				net_sel_move( &file->yes_no, 1, SEL_UD_STOP ) ;
				if( net_trg_ck( 0x1010 ) ){
					net_mes_decided = 1 ;
					Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
					if( !file->yes_no ){
						file->routine_3 ++ ;
						file->timer = 16 ;
					}
					else {
						file->routine_3 = 6 ;
						file->timer = 16 ;
					}
				}
				else if( net_trg_ck( KEY_MK ) ){
					file->routine_3 = 6 ;
					file->timer = 0 ;
					Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
				}
				break ;
			case 4 :
				file->timer -- ;
				if( 0 ) net_mes_answer( 25 ) ;	/* left out of the build */
				if( file->timer >= 0 ) break ;
				help_end_set( file, 0 ) ;
				break ;
			case 5 :
				file->timer -- ;
				if( file->timer >= 0 ) break ;
				help_end_set( file, 0 ) ;
				break ;
			case 6 :
				if( 0 ) Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;	/* left out of the build */
				file->timer -- ;
				if( file->timer >= 0 ) break ;
				file->routine_2 = 3 ;
				net_mes_answer( 25 ) ;
				break ;
			}
			break ;
		case 5 :
			switch( file->routine_3 ){
			case 0 :
				file->routine_3 ++ ;
				file->timer = 16 ;
				break ;
			case 1 :
				file->timer -- ;
				if( file->timer >= 0 ) break ;
				file->routine_3 ++ ;
				file->mes_no = 0 ;
				file->yes_no = 1 ;
				file->timer = 32 ;
				tk_disp_dialog2( 38, &file->yes_no ) ;
				break ;
			case 2 :
				file->timer -- ;
				if( file->timer < 0 ) file->routine_3 ++ ;
				break ;
			case 3 :
				net_sel_move( &file->yes_no, 1, SEL_UD_STOP ) ;
				if( net_trg_ck( 0x1010 ) ){
					file->routine_3 ++ ;
					file->timer = 16 ;
					if( 0 ) net_sel_move( &file->sel_no, 0, SEL_UD_STOP ) ;	/* left out of the build */
					if( 0 ) break ;	/* left out of the build */
					net_mes_decided = 1 ;
					Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
				}
				else if( net_trg_ck( KEY_MK ) ){
					file->routine_2 = 3 ;
					net_mes_answer( 38 ) ;
					Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
				}
				break ;
			case 4 :
				file->timer -- ;
				if( file->timer >= 0 ) break ;
				if( !file->yes_no ){
					file->routine_3 ++ ;
					file->timer = 16 ;
				}
				else {
					file->routine_2 = 3 ;
					net_mes_answer( 38 ) ;
				}
				break ;
			case 5 :
				file->timer -- ;
				if( file->timer >= 0 ) break ;
				help_end_set( file, 1 ) ;
				break ;
			}
			break ;
		}
		break ;
	}
}

/* the screen faded out at the end */
void help_2( NET_FILE *file )
{
	switch( file->routine_1 ){
	case 0 :
		if( net_routine_0 != 3 ){
			file->routine_1 = 1 ;
			file->timer = 40 ;
			fade_set( -1, 40, 1 ) ;
			break ;
		}
		file->routine_1 = 2 ;
		break ;
	case 1 :
		if( -- file->timer ) break ;
		file->routine_1 = 2 ;
		net_wk_kill() ;
	case 2 :
		file->routine_0 = 3 ;
		break ;
	}
}

/* the step it ends with */
void help_end_set( NET_FILE *file, Uint8 end )
{
	switch( end ){
	case 0 :
		file->routine_0 = 3 ;
		break ;
	case 1 :
		file->routine_0 = 4 ;
		break ;
	}
}

/* the help: 0 or 1 at its end, -1 until then */
Sint16 help_main( NET_FILE *file )
{
	switch( file->routine_0 ){
	case 0 :
		help_0( file ) ;
		break ;
	case 1 :
		help_1( file ) ;
		break ;
	case 2 :
		help_2( file ) ;
		break ;
	case 3 :
		return 0 ;
	case 4 :
		return 1 ;
	}
	return -1 ;
}

/* the server's topics' texts, and the marks */
void help_obj_text( PLAYER_WORK *w )
{
	NET_FILE *file = ( NET_FILE * )w->ef_w ;
	char buf[32] ;
	int i ;

	if( file->disp_kind == 2 || file->disp_kind == 3 ){
		if( file->disp_page == 0 ){
			for( i = 0 ; i < net_topic_cnt ; i ++ ){
				nwDispStr_Html( help_srv_pos[0], help_srv_pos[1] + ( Float )( i * 24 ), 858.0f, net_topic_title[i] ) ;
			}
		}
		else nwDispStr_Html( help_srv_pos[0], help_srv_pos[1], 858.0f, net_topic_text[file->sel_no] ) ;
	}
	if( 0 ) font_col_set( 4 ) ;	/* left out of the build */
	font_col_set( 4 ) ;
	font_zoom_set( 1.0f, 1.0f ) ;
	if( !file->disp_page ){
		if( !file->disp_kind ){
			if( file->list_no <= 7 ) font_print( help_mark_pos[0], help_mark_pos[1], 858.0f, "¥" ) ;
			else font_print( help_mark_pos[2], help_mark_pos[3], 858.0f, "£" ) ;
		}
	}
	else if( file->disp_kind == 1 ){
		if( file->ans_no ) font_print( help_mark_pos[4], help_mark_pos[5], 858.0f, "£" ) ;
		if( file->ans_no + 1 < file->sel_no ) font_print( help_mark_pos[6], help_mark_pos[7], 858.0f, "¥" ) ;
	}
}

/* the title: the topics' or a topic's */
void tk_eff_waku( PLAYER_WORK *w )
{
	NET_FILE *file = ( NET_FILE * )w->ef_w ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->timer0 = file->disp_page ;
	case 1 :
		if( w->timer0 == file->disp_page ) break ;
		w->timer0 = file->disp_page ;
		switch( file->disp_page ){
		case 0 :
			net_wk_obj_set( w, 4 ) ;
			break ;
		case 1 :
			net_wk_obj_set( w, 6 ) ;
			break ;
		}
		break ;
	}
}

/* the list of topics (type 0), and the server's (1) */
void help_obj_list( PLAYER_WORK *w )
{
	NET_FILE *file = ( NET_FILE * )w->ef_w ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
	case 1 :
		w->disp_flag = 0 ;
		if( file->disp_kind ) break ;
		w->disp_flag = 1 ;
		if( !w->type ){
			if( !file->mes_no ) break ;
			file->mes_no = 0 ;
			net_wk_obj_set( w, help_list_no[file->list_no] ) ;
		}
		else if( net_topic_cnt && file->list_no >= 8 ) w->disp_flag = 1 ;
		else w->disp_flag = 0 ;
		break ;
	}
}

/* a topic's page */
void tk_eff1_mv( PLAYER_WORK *w )
{
	NET_FILE *file = ( NET_FILE * )w->ef_w ;
	const Sint16 *p ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
	case 1 :
		w->disp_flag = 0 ;
		if( file->disp_kind != 1 || !file->mes_no ) break ;
		w->routine_0 ++ ;
		file->mes_no = 0 ;
		p = help_page_tbl[file->list_no] ;
		net_wk_obj_set( w, p[file->ans_no + 1] ) ;
		break ;
	case 2 :
		if( file->disp_kind == 1 ){
			w->disp_flag = 1 ;
			if( !file->mes_no ) break ;
			file->mes_no = 0 ;
			p = help_page_tbl[file->list_no] ;
			net_wk_obj_set( w, p[file->ans_no + 1] ) ;
		}
		else {
			w->routine_0 = 1 ;
			w->disp_flag = 0 ;
		}
		break ;
	}
}

/* the server's topics' frames */
void help_obj_frame( PLAYER_WORK *w )
{
	NET_FILE *file = ( NET_FILE * )w->ef_w ;

	switch( file->disp_page ){
	case 0 :
		w->disp_flag = 1 ;
		break ;
	case 1 :
		w->disp_flag = 0 ;
		break ;
	}
}

/* the cursor, and the question's */
void help_obj_cursor( PLAYER_WORK *w )
{
	NET_FILE *file = ( NET_FILE * )w->ef_w ;
	Float s ;	/* its size, the same both ways */

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->pos.x = 0.0f ;
		w->obj_flag |= OBJ_SCALE ;
		s = 1.0f ;
		w->scale.x = s ;
		w->scale.y = s ;
		net_blink_init( w ) ;
	case 1 :
		if( file->disp_kind == 3 ){
			w->routine_0 ++ ;
			w->disp_flag = 0 ;
			w->pos.z = 0.05f ;
			net_blink_init( w ) ;
			net_wk_obj_set( w, 26 ) ;
			break ;
		}
		if( !file->disp_page ) w->disp_flag = 1 ;
		else w->disp_flag = 0 ;
		net_blink( w ) ;
		if( !file->disp_kind ) w->pos.y = help_cur_y[file->list_no] ;
		else w->pos.y = help_srv_cur_y[file->sel_no] ;
		break ;
	case 2 :
		if( file->disp_kind != 3 ){
			w->routine_0 = 0 ;
			w->disp_flag = 0 ;
			w->pos.z = -0.1f ;
			net_wk_obj_set( w, 1 ) ;
			break ;
		}
		if( !file->mes_no ){
			w->disp_flag = 1 ;
			net_blink( w ) ;
			w->pos.x = help_ask_cur[file->ans_no] ;
			w->pos.y = help_ask_cur[2] ;
			w->scale.x = help_ask_cur[3] ;
			break ;
		}
		w->routine_0 ++ ;
		net_blink_init( w ) ;
		break ;
	case 3 :
		if( !file->mes_no ){
			w->routine_0 = 2 ;
			net_blink_init( w ) ;
		}
		else net_flash( w ) ;
		break ;
	}
}

/* the B button's mark */
void help_obj_exit( PLAYER_WORK *w )
{
	NET_FILE *file = ( NET_FILE * )w->ef_w ;

	switch( file->disp_page ){
	case 0 :
		if( !file->mode ) w->disp_flag = 1 ;
		else w->disp_flag = 0 ;
		w->pos.x = 170.0f ;
		w->pos.y = -139.0f ;
		w->pos.z = 0.15f ;
		break ;
	case 1 :
		w->disp_flag = 1 ;
		w->pos.x = 180.0f ;
		w->pos.y = -189.0f ;
		w->pos.z = 0.15f ;
		break ;
	}
}
