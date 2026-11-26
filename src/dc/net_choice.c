/* A menu of four choices on the network, the second only while there are files to take, and its
   cursor. */
#include "dc.h"
#include "net_wk.h"

extern void tk_eff_dummy( PLAYER_WORK *w ) ;
extern void net_blink_init( PLAYER_WORK *w ) ;
extern void net_blink( PLAYER_WORK *w ) ;
extern void net_flash( PLAYER_WORK *w ) ;
extern void net_sel_move_shut( Uint8 *p, int a, int b, Uint8 *tbl ) ;	/* a choice moved by the keys, past those shut */
extern void tk_bg_set( void ) ;
extern Sint16 net_trg_ck( int key ) ;
extern void Sound_Heart_SYSTEM( int a, int b ) ;
extern void net_mdm_mark_set( void ) ;
extern Sint32 Task_bar_ck( void ) ;

extern Uint8 net_file_cnt ;	/* the files to take */

Uint8 net_choice_shut[8] = { 0, 0, 0, 0, 0, 0xff, 0, 0 } ;	/* the choices shut, with files and without */

void net_choice_cursor( PLAYER_WORK *w ) ;

/* the choice made: its number once made, -1 until then */
Sint32 nwSetMenu_DataBase( NET_FILE *file )
{
	PLAYER_WORK *w ;
	Uint8 *tbl ;

	switch( file->routine_0 ){
	case 0 :
		file->routine_0 ++ ;
		tk_bg_set() ;
		tk_eff_set( 1, 0x96, tk_eff_dummy ) ;
		tk_eff_set( 1, 0xb5, tk_eff_dummy ) ;
		w = tk_eff_set( 1, 26, net_choice_cursor ) ;
		w->type = 0 ;
		w->ef_w = ( PLAYER_WORK * )file ;
		if( !net_file_cnt ){
			w = tk_eff_set( 1, 28, tk_eff_dummy ) ;
			w->obj_flag |= OBJ_SCALE ;
			w->pos.x = -5.0f ;
			w->pos.y = 67.0f ;
			w->pos.z = 1.0f ;
			w->scale.x = 1.7f ;
			w->scale.y = 1.1f ;
		}
		if( 0 ){	/* the player's place, money and players, left out: only their strings remain */
			nwSetEff_FreeDialog( 20, "%6dˆÊ^%6dl’†" ) ;
			nwSetEff_FreeDialog( 20, "%8d‰~" ) ;
			nwSetEff_FreeDialog( 20, "%4dl" ) ;
		}
		net_mdm_mark_set() ;
		break ;
	case 1 :
		if( !Task_bar_ck() ){
			tbl = net_choice_shut ;
			if( !net_file_cnt ) net_sel_move_shut( &file->sel_no, 3, SEL_UD_STOP, tbl + 4 ) ;
			else net_sel_move_shut( &file->sel_no, 3, SEL_UD_STOP, tbl ) ;
			if( net_trg_ck( 0x1010 ) ){
				file->routine_0 ++ ;
				file->mes_no = 1 ;
				file->timer = 16 ;
				Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			}
			else if( net_trg_ck( KEY_MK ) && file->sel_no != 3 ){
				file->sel_no = 3 ;
				Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			}
		}
		break ;
	case 2 :
		file->timer -- ;
		if( file->timer >= 0 ) break ;
		return file->sel_no ;
	}
	return -1 ;
}

/* the cursor */
void net_choice_cursor( PLAYER_WORK *w )
{
	static const Float pos_tbl[4] = { 116.0f, 65.0f, 16.0f, -34.0f } ;	/* its y on each choice */
	NET_FILE *file = ( NET_FILE * )w->ef_w ;

	switch( w->routine_1 ){
	case 0 :
		w->routine_1 ++ ;
		w->pos.x = -5.0f ;
		net_blink_init( w ) ;
	case 1 :
	case 2 :
		w->pos.y = pos_tbl[file->sel_no] ;
		if( file->mes_no ){
			w->routine_1 = 3 ;
			net_blink_init( w ) ;
		}
		else net_blink( w ) ;
		break ;
	case 3 :
		net_flash( w ) ;
		break ;
	}
}
