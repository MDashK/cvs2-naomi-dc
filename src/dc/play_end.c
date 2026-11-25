/* The home game's screens after a versus match, with each side's wins and their rate, and after a
   replay, with each side's team: the menus to go on, save the replay, or leave. */
#include "dc.h"
#include "scr.h"
#include "player.h"

extern int sw_decide_ck( Sint8 side ) ;	/* the side pressed its decide button */
extern int sw_cancel_ck( Sint8 side ) ;	/* and its cancel button */
/* the replay saves: this module sees a byte result, where net_mdm.c sees an int */
extern Sint8 replay_save_main( void ) ;	/* the last match's replay saved: nonzero once done */
extern Sint8 replay_save( void ) ;	/* the replay played saved again: nonzero once done */
extern void soft_reset( int trans ) ;
extern void play_exit( void ) ;	/* back to the title */
extern void play_file_set( void ) ;	/* the replay mode's list, coming back here after */
extern Sint8 pl_name_code[][8] ;	/* each character's name, coded */
extern int sprintf( char *s, const char *format, ... ) ;
extern char end_str0[16], end_str1[16] ;	/* each side's line */
extern Sint8 end_cursor ;	/* the menu's choice */
extern Float end_step ;	/* the cursor's step down, a line at a time */

void vs_end_main( void ) ;
void replay_end_main( void ) ;
static void vs_end_obj_set( void ) ;
static void replay_end_obj_set( void ) ;
static void end_obj_main( PLAYER_WORK *w ) ;

/* after a versus match: each side's wins and their rate, and continue, save the replay, or exit */
void vs_end_main( void )
{
	Uint16 sw ;
	Sint8 side ;
	int games ;
	int rate ;

	sw = sw_work[0].on | sw_work[0].rep | sw_work[1].on | sw_work[1].rep ;
	switch( Sys->routine_1 ){
	case 0 :
		Palette_Init() ;
		Texture_Init() ;
		work_init() ;
		cam_init( 0 ) ;
		back_color_set( 0 ) ;
		fog_set( 0 ) ;
		light_set( 0 ) ;
		scene_file_set( SCENE_PLAY_END ) ;
		scene_file_set( SCENE_COMMON ) ;
		Sys->routine_1 ++ ;
		end_cursor = 0 ;
		end_step = -5.0f ;
		fade_set( 0, 0, 5 ) ;
		sel_back_set() ;
		vs_end_obj_set() ;
		bgm_load( BGM_MENU ) ;
		break ;
	case 1 :
		if( fade_cnt() ) break ;
		Sys->routine_1 ++ ;
		break ;
	case 2 :
		if( sw_decide_ck( 0 ) || sw_decide_ck( 1 ) ){
			Sys->routine_1 ++ ;
			fade_set( -1, 30, 1 ) ;
			sys_se_req( 0x92, 8 ) ;
			if( end_cursor != 1 ) s3l_fade_out_set( 30 ) ;
		} else if( sw_cancel_ck( 0 ) || sw_cancel_ck( 1 ) ){
			if( end_cursor != 2 ) sys_se_req( 0x93, 8 ) ;
			end_cursor = 2 ;
		} else if( sw & 1 ){
			end_cursor -- ;
			if( end_cursor < 0 ) end_cursor = 2 ;
			sys_se_req( 0x90, 8 ) ;
		} else if( sw & 2 ){
			end_cursor ++ ;
			if( end_cursor > 2 ) end_cursor = 0 ;
			sys_se_req( 0x90, 8 ) ;
		}
		break ;
	case 3 :
		if( fade_cnt() ) break ;
		Sys->routine_1 ++ ;
		break ;
	case 4 :
		switch( end_cursor ){
		case 0 :
			play_exit() ;
			break ;
		case 1 :
			side = Sys->pause_side ;
			Sys->pause_side = 3 ;
			if( replay_save_main() ){
				Sys->routine_1 = 5 ;
				Sys->pause_side = side ;
			} else {
				Sys->pause_side = side ;
				return ;
			}
			break ;
		case 2 :
			stream_stop() ;
			soft_reset( 1 ) ;
			return ;
		default :
			break ;
		}
		break ;
	case 5 :
		Palette_Init() ;
		Texture_Init() ;
		work_init() ;
		cam_init( 0 ) ;
		scene_file_set( SCENE_PLAY_END ) ;
		scene_file_set( SCENE_COMMON ) ;
		Sys->routine_1 = 1 ;
		fade_set( -1, 30, 0 ) ;
		sel_back_set() ;
		vs_end_obj_set() ;
		break ;
	}
	STrPrint( 126, 192, 16, "TOTAL WIN" ) ;
	STrPrint( 380, 192, 16, "TOTAL WIN" ) ;
	games = Sys->vs_cnt ;
	sprintf( end_str0, "%2d /  %2d", pl_work[0].win_cnt, games ) ;
	sprintf( end_str1, "%2d /  %2d", pl_work[1].win_cnt, games ) ;
	STrPrint( 126, 216, 16, "%s", end_str0 ) ;
	STrPrint( 380, 216, 16, "%s", end_str1 ) ;
	STrPrint( 102, 256, 16, "WIN" ) ;
	STrPrint( 356, 256, 16, "WIN" ) ;
	STrPrint( 158, 256, 16, "RATE" ) ;
	STrPrint( 412, 256, 16, "RATE" ) ;
	if( pl_work[0].win_cnt ){
		rate = ( Float )pl_work[0].win_cnt / games * 100.0f ;
		sprintf( end_str0, "%3d", rate ) ;
	} else {
		rate = 0 ;
		sprintf( end_str0, "%3d", rate ) ;
	}
	if( pl_work[1].win_cnt ){
		/* the two rates make 100 when no game was drawn */
		if( pl_work[0].win_cnt + pl_work[1].win_cnt == Sys->vs_cnt ) sprintf( end_str1, "%3d", 100 - rate ) ;
		else {
			rate = ( Float )pl_work[1].win_cnt / games * 100.0f ;
			sprintf( end_str1, "%3d", rate ) ;
		}
	} else sprintf( end_str1, "%3d", 0 ) ;
	STrPrint( 230, 256, 16, "%s%%", end_str0 ) ;
	STrPrint( 484, 256, 16, "%s%%", end_str1 ) ;
	STrPrint( 266, 327, 16, "CONTINUE" ) ;
	STrPrint( 240, 359, 16, "REPLAY" ) ;
	STrPrint( 344, 359, 16, "SAVE" ) ;
	STrPrint( 292, 391, 16, "EXIT" ) ;
	work_list_move( 5 ) ;
	SysTransSet( scene_disp_e ) ;
}

/* after a replay: each side's team and handicap, and restart, save it again, the file list, or exit */
void replay_end_main( void )
{
	Uint16 side ;
	Uint16 sw ;
	int i ;

	side = Sys->pause_side ;
	sw = 0 ;
	if( side & 1 ) sw |= sw_work[0].on | sw_work[0].rep ;
	if( side & 2 ) sw |= sw_work[1].on | sw_work[1].rep ;
	switch( Sys->routine_1 ){
	case 0 :
		Palette_Init() ;
		Texture_Init() ;
		work_init() ;
		cam_init( 0 ) ;
		back_color_set( 0 ) ;
		fog_set( 0 ) ;
		light_set( 0 ) ;
		scene_file_set( SCENE_PLAY_END ) ;
		scene_file_set( SCENE_COMMON ) ;
		Sys->routine_1 ++ ;
		end_cursor = 0 ;
		end_step = -3.8f ;
		fade_set( 0, 0, 5 ) ;
		sel_back_set() ;
		replay_end_obj_set() ;
		bgm_load( BGM_MENU ) ;
		break ;
	case 1 :
		if( fade_cnt() ) break ;
		Sys->routine_1 ++ ;
		break ;
	case 2 :
		if( side & 1 && sw_decide_ck( 0 ) || side & 2 && sw_decide_ck( 1 ) ){
			Sys->routine_1 ++ ;
			fade_set( -1, 30, 1 ) ;
			sys_se_req( 0x92, 8 ) ;
			if( end_cursor != 1 && end_cursor != 2 ) s3l_fade_out_set( 30 ) ;
		} else if( side & 1 && sw_cancel_ck( 0 ) || side & 2 && sw_cancel_ck( 1 ) ){
			if( end_cursor != 3 ) sys_se_req( 0x93, 8 ) ;
			end_cursor = 3 ;
		} else if( sw & 1 ){
			end_cursor -- ;
			if( end_cursor < 0 ) end_cursor = 3 ;
			sys_se_req( 0x90, 8 ) ;
		} else if( sw & 2 ){
			end_cursor ++ ;
			if( end_cursor > 3 ) end_cursor = 0 ;
			sys_se_req( 0x90, 8 ) ;
		}
		break ;
	case 3 :
		if( fade_cnt() ) break ;
		Sys->routine_1 ++ ;
		break ;
	case 4 :
		switch( end_cursor ){
		case 0 :
			play_exit() ;
			break ;
		case 1 :
			if( replay_save() ) Sys->routine_1 = 5 ;
			else return ;
			break ;
		case 2 :
			play_file_set() ;
			break ;
		case 3 :
			stream_stop() ;
			soft_reset( 1 ) ;
			return ;
		default :
			break ;
		}
		break ;
	case 5 :
		Palette_Init() ;
		Texture_Init() ;
		work_init() ;
		cam_init( 0 ) ;
		scene_file_set( SCENE_PLAY_END ) ;
		scene_file_set( SCENE_COMMON ) ;
		Sys->routine_1 = 1 ;
		fade_set( -1, 30, 0 ) ;
		sel_back_set() ;
		replay_end_obj_set() ;
		break ;
	}
	if( replay_file.side & 1 ) STrPrint( 118, 184, 16, "HUMAN" ) ;
	else STrPrint( 118, 184, 16, "CPU" ) ;
	for( i = 0 ; i < replay_file.head.member[0] ; i ++ ){
		name_decode( pl_name_code[( Uint8 )replay_file.head.chr[0][i]], end_str0 ) ;
		STrPrint( 118, i * 16 + 208, 16, "%s", end_str0 ) ;
	}
	sprintf( end_str0, "HANDICAP %2d", replay_file.handicap[0] - 8 ) ;
	STrPrint( 118, 264, 16, "%s", end_str0 ) ;
	if( replay_file.side & 2 ) STrPrint( 372, 184, 16, "HUMAN" ) ;
	else STrPrint( 372, 184, 16, "CPU" ) ;
	for( i = 0 ; i < replay_file.head.member[1] ; i ++ ){
		name_decode( pl_name_code[( Uint8 )replay_file.head.chr[1][i]], end_str1 ) ;
		STrPrint( 372, i * 16 + 208, 16, "%s", end_str1 ) ;
	}
	sprintf( end_str1, "HANDICAP %2d", replay_file.handicap[1] - 8 ) ;
	STrPrint( 372, 264, 16, "%s", end_str1 ) ;
	STrPrint( 272, 327, 16, "RESTART" ) ;
	STrPrint( 224, 351, 16, "REPLAY" ) ;
	STrPrint( 328, 351, 16, "RESAVE" ) ;
	STrPrint( 240, 375, 16, "FILE SELECT" ) ;
	STrPrint( 292, 399, 16, "EXIT" ) ;
	work_list_move( 5 ) ;
	SysTransSet( scene_disp_e ) ;
}

/* the versus end's pieces: the three menu models, the cursor, and each side's mark */
static void vs_end_obj_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 3 ; i ++ ){
		if( !( w = work_get( 0, 5, 0 ) ) ) return ;
		w->work_func = end_obj_main ;
		MENU_WK( w )->no = i ;
		MENU_WK( w )->type = 0 ;
	}
	if( !( w = work_get( 0, 5, 0 ) ) ) return ;
	w->work_func = end_obj_main ;
	MENU_WK( w )->type = 1 ;
	if( !( w = work_get( 0, 5, 0 ) ) ) return ;
	w->work_func = end_obj_main ;
	MENU_WK( w )->type = 2 ;
	MENU_WK( w )->no = 0 ;
	if( Sys->winner == -1 ) MENU_WK( w )->item = -1 ;
	else if( Sys->winner == 0 ) MENU_WK( w )->item = 0 ;
	else MENU_WK( w )->item = 1 ;
	if( !( w = work_get( 0, 5, 0 ) ) ) return ;
	w->work_func = end_obj_main ;
	MENU_WK( w )->type = 2 ;
	MENU_WK( w )->no = 1 ;
	if( Sys->winner == -1 ) MENU_WK( w )->item = -1 ;
	else if( Sys->winner == 1 ) MENU_WK( w )->item = 0 ;
	else MENU_WK( w )->item = 1 ;
}

/* the replay end's pieces: its menu models, the cursor, and each side's mark */
static void replay_end_obj_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	if( !( w = work_get( 0, 5, 0 ) ) ) return ;
	w->work_func = end_obj_main ;
	MENU_WK( w )->no = 6 ;
	MENU_WK( w )->type = 0 ;
	for( i = 1 ; i < 3 ; i ++ ){
		if( !( w = work_get( 0, 5, 0 ) ) ) return ;
		w->work_func = end_obj_main ;
		MENU_WK( w )->no = i ;
		MENU_WK( w )->type = 0 ;
	}
	if( !( w = work_get( 0, 5, 0 ) ) ) return ;
	w->work_func = end_obj_main ;
	MENU_WK( w )->type = 1 ;
	if( !( w = work_get( 0, 5, 0 ) ) ) return ;
	w->work_func = end_obj_main ;
	MENU_WK( w )->type = 2 ;
	MENU_WK( w )->no = 0 ;
	if( replay_file.head.winner == -1 ) MENU_WK( w )->item = -1 ;
	else if( replay_file.head.winner == 0 ) MENU_WK( w )->item = 0 ;
	else MENU_WK( w )->item = 1 ;
	if( !( w = work_get( 0, 5, 0 ) ) ) return ;
	w->work_func = end_obj_main ;
	MENU_WK( w )->type = 2 ;
	MENU_WK( w )->no = 1 ;
	if( replay_file.head.winner == -1 ) MENU_WK( w )->item = -1 ;
	else if( replay_file.head.winner == 1 ) MENU_WK( w )->item = 0 ;
	else MENU_WK( w )->item = 1 ;
}

/* a piece of the screens after a match: type 0 a menu model, 1 the cursor, 2 a side's win, loss or draw */
static void end_obj_main( PLAYER_WORK *w )
{
	/* the marks' colours: a win, a loss and a draw */
	static NLCOLOR end_col_tbl[3] = {
		{ 0.0f, 1.0f, 0.15f, 0.0f },
		{ 0.0f, 0.0f, 0.5f, 1.0f },
		{ 0.0f, 0.75f, 0.15f, 1.0f },
	} ;

	switch( MENU_WK( w )->type ){
	case 0 :
		if( w->routine_0 ) break ;
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->obj_no = MENU_WK( w )->no ;
		w->obj = scene_head->obj[MENU_WK( w )->no] ;
		if( MENU_WK( w )->no != 1 ) break ;
		w->obj_flag |= OBJ_POS | OBJ_TRNSL | OBJ_FADE ;
		w->pos.z = -100.0f ;
		w->col.a = 0.7f ;
		w->col.r = 0.149f ;
		w->col.g = 0.066f ;
		w->col.b = 0.0f ;
		break ;
	case 1 :
		if( !w->routine_0 ){
			w->routine_0 ++ ;
			w->disp_flag = 1 ;
			w->obj_flag |= OBJ_POS | OBJ_TRNSL | OBJ_FADE ;
			MENU_WK( w )->item = end_cursor ;
			w->pos.z = -50.0f ;
			w->obj_no = 3 ;
			w->obj = scene_head->obj[3] ;
		}
		if( w->routine_0 == 1 ){
			w->routine_0 = 2 ;
			w->timer0 = 30 ;
			w->col.a = 1.0f ;
			w->col.r = 0.95f ;
			w->col.g = 0.1f ;
			w->col.b = 0.0f ;
			w->spd.x = w->col.r / w->timer0 ;
			w->spd.y = w->col.g / w->timer0 ;
			w->spd.z = w->col.a / w->timer0 ;
		} else if( w->routine_0 == 2 ){
			/* it fades out and back in */
			w->col.a -= w->spd.z ;
			if( -- w->timer0 <= 0 ){
				w->timer0 = 30 ;
				w->spd.x = -w->spd.x ;
				w->spd.y = -w->spd.y ;
				w->spd.z = -w->spd.z ;
			}
		}
		if( end_cursor != MENU_WK( w )->item ){
			MENU_WK( w )->item = end_cursor ;
			w->routine_0 = 1 ;
			w->pos.y = end_cursor * end_step ;
		}
		else w->pos.y = end_cursor * end_step ;
		break ;
	case 2 :
		if( w->routine_0 ) break ;
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->obj_flag |= OBJ_POS | OBJ_FADE ;
		if( MENU_WK( w )->item == -1 ){
			w->obj_no = 7 ;
			w->obj = scene_head->obj[7] ;
			w->col = end_col_tbl[2] ;
		} else {
			w->obj_no = MENU_WK( w )->item + 4 ;
			w->obj = scene_head->obj[MENU_WK( w )->item + 4] ;
			w->col = end_col_tbl[MENU_WK( w )->item] ;
		}
		w->pos.x = MENU_WK( w )->no * 40 ;
		break ;
	}
}
