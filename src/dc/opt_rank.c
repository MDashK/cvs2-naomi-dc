/* The options' ranking page: a groove's ranking chosen from the Capcom, SNK and EX grooves and
   shown, or the rankings cleared; its works, run by opt_rank_obj_main. */
#include "dc.h"
#include "scr.h"
#include "player.h"
#include "key.h"
#include "font.h"

extern char *strcpy( char *s1, const char *s2 ) ;
extern unsigned long strlen( const char *s ) ;

void history_option_move( void ) ;
static void opt_rank_obj_main( PLAYER_WORK *w ) ;
static void his_model_000( PLAYER_WORK *w ) ;
static void his_model_001( PLAYER_WORK *w ) ;
static void his_model_002( PLAYER_WORK *w ) ;
static void his_model_003( PLAYER_WORK *w ) ;
static void opt_rank_obj_4_col( PLAYER_WORK *w ) ;
static void his_model_004( PLAYER_WORK *w ) ;
static void opt_rank_obj_5_col( PLAYER_WORK *w ) ;
static void his_model_005( PLAYER_WORK *w ) ;
static void his_model_006( PLAYER_WORK *w ) ;
static void his_model_007( PLAYER_WORK *w ) ;
static void history_op_set00( void ) ;
static void opt_rank_clr_set( void ) ;
static void opt_rank_disp_obj_set( void ) ;

Sint16 opt_rank_w ;	/* the SNK groove chosen (the Capcom one is Sys->timer1, the EX one Sys->timer4) */
static Sint8 opt_rank_lr ;	/* the arrow pressed this frame: 1 left, 2 right */

void history_option_move( void )
{
	Uint16 sw ;

	switch( Sys->routine_3 ){
	case 0:
		Sys->routine_3 ++ ;
		cs_option_init_sub() ;
		nfInit( 0 ) ;
		scene_file_set( SCENE_OPT_RANK ) ;
		scene_file_set( SCENE_COMMON ) ;
		opt_rank_w = 0 ;
		Sys->timer1 = 0 ;
		Sys->timer4 = 0 ;
		break ;
	case 1:
		if( LoadBusyCheck() ) return ;
		Sys->routine_3 ++ ;
		sel_item00_set() ;
	case 2:
		Sys->routine_3 ++ ;
		option_set_common_sub() ;
		Sys->timer0 = 20 ;
		Sys->timer3 = 0 ;
		Sys->timer1 = Sys->timer1 % 3 ;
		Sys->timer4 &= 1 ;
		opt_rank_w = opt_rank_w % 3 ;
		history_op_set00() ;
		fade_set( -1, Sys->timer0, 0 ) ;
		break ;
	case 3:
		Sys->timer0 -- ;
		if( Sys->timer0 > 0 ) break ;
		Sys->routine_3 ++ ;
		break ;
	case 4:
		if( menu_decide_se() ){
			switch( Sys->timer2 ){
			case 4:
				Sys->routine_3 = 10 ;
				return ;
				break ;
			case 3:
				Sys->timer5 = 1 ;
				opt_rank_clr_set() ;
				Sys->timer0 = 0 ;
				Sys->routine_3 = 8 ;
				return ;
				break ;
			default:
				Sys->timer0 = 20 ;
				fade_set( -1, Sys->timer0, 1 ) ;
				Sys->routine_3 = 5 ;
				opt_rank_disp_set() ;
			}
			break ;
		}
		if( !Sys->timer0 ){
			if( menu_cancel() ){
				if( Sys->timer2 == 4 ) return ;
				Sys->timer0 = 8 ;
				Sys->timer2 = 4 ;
				menu_se_cancel( 0 ) ;
			} else {
				sw = menu_sw() ;
				if( sw & ( KEY_UP | KEY_DOWN ) ){
					Sys->timer0 = 8 ;
					menu_se_cursor( 0 ) ;
					if( sw & KEY_UP ) Sys->timer2 -- ;
					if( sw & KEY_DOWN ) Sys->timer2 ++ ;
					Sys->timer2 = ( Sys->timer2 + 5 ) % 5 ;
				} else if( sw & ( KEY_LEFT | KEY_RIGHT ) ){
					switch( Sys->timer2 ){
					case 0:
						menu_se_chg( 0 ) ;
						if( sw & KEY_LEFT ){
							Sys->timer1 ++ ;
							opt_rank_lr = 1 ;
						}
						if( sw & KEY_RIGHT ){
							Sys->timer1 -- ;
							opt_rank_lr = 2 ;
						}
						Sys->timer1 = ( Sys->timer1 + 3 ) % 3 ;
						break ;
					case 2:
						menu_se_chg( 0 ) ;
						if( sw & KEY_LEFT ){
							Sys->timer4 -- ;
							opt_rank_lr = 1 ;
						}
						if( sw & KEY_RIGHT ){
							Sys->timer4 ++ ;
							opt_rank_lr = 2 ;
						}
						Sys->timer4 &= 1 ;
						break ;
					case 1:
						menu_se_chg( 0 ) ;
						if( sw & KEY_LEFT ){
							opt_rank_w ++ ;
							opt_rank_lr = 1 ;
						}
						if( sw & KEY_RIGHT ){
							opt_rank_w -- ;
							opt_rank_lr = 2 ;
						}
						opt_rank_w = ( opt_rank_w + 3 ) % 3 ;
						break ;
					}
				} else opt_rank_lr = 0 ;
			}
		} else Sys->timer0 -- ;
		break ;
	case 5:
		Sys->timer0 -- ;
		if( Sys->timer0 >= 0 ) return ;
		Sys->routine_3 ++ ;
		Sys->timer0 = 20 ;
		fade_set( -1, Sys->timer0, 0 ) ;
		opt_rank_disp() ;
		Sys->timer3 = 1 ;
		break ;
	case 6:
		Sys->routine_3 ++ ;
		Sys->timer3 = 0 ;
		opt_rank_disp_obj_set() ;
	case 7:
		Sys->timer0 -- ;
		opt_rank_disp() ;
		if( Sys->timer0 > 0 ) break ;
		Sys->routine_3 ++ ;
	case 8:
		switch( Sys->timer2 ){
		case 0:
		case 1:
		case 2:
			opt_rank_disp() ;
			if( menu_cancel_se() ){
				menu_se_cancel( 0 ) ;
				Sys->routine_3 = 9 ;
				Sys->timer0 = 20 ;
				fade_set( -1, Sys->timer0, 1 ) ;
			}
			break ;
		case 3:
			if( menu_cancel_se() ) Sys->routine_3 = 4 ;
			else if( menu_decide_se() ){
				if( !Sys->timer5 ){
					Rank_work_init() ;
					opt_chg_flag = 1 ;
				}
				Sys->routine_3 = 4 ;
			} else {
				sw = menu_sw() ;
				if( sw & ( KEY_LEFT | KEY_RIGHT ) ){
					menu_se_chg( 0 ) ;
					if( sw & KEY_LEFT ) Sys->timer5 -- ;
					if( sw & KEY_RIGHT ) Sys->timer5 ++ ;
					Sys->timer5 &= 1 ;
				}
			}
			break ;
		}
		break ;
	case 9:
		Sys->timer0 -- ;
		if( Sys->timer0 < 0 ){
			Sys->timer3 = 1 ;
			Sys->routine_3 = 2 ;
		}
		opt_rank_disp() ;
		break ;
	case 10:
		Sys->routine_3 ++ ;
		Sys->timer0 = 21 ;
		fade_set( -1, 20, 1 ) ;
		break ;
	case 11:
		Sys->timer0 -- ;
		if( Sys->timer0 > 0 ) break ;
		opt_return() ;
		break ;
	}
}

static void opt_rank_obj_main( PLAYER_WORK *w )
{
	static void ( *opt_rank_obj_jmp[] )( PLAYER_WORK *w ) = {
		his_model_000, his_model_001, his_model_002, his_model_003, his_model_004, his_model_005,
		his_model_006, his_model_007,
	} ;

	opt_rank_obj_jmp[MENU_WK( w )->type]( w ) ;
}

/* the panels */
static void his_model_000( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
	case 1:
		opt_obj_end_ck( w ) ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* the cursor: it moves to its row after six frames */
static void his_model_001( PLAYER_WORK *w )
{
	static Float pos_y[5] = { 0.0f, -130.0f, -260.0f, -390.0f, -875.0f } ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		MENU_WK( w )->no = Sys->timer2 ;
		w->pos.y = pos_y[Sys->timer2] ;
	case 1:
		if( opt_obj_end_ck( w ) ) break ;
		if( MENU_WK( w )->no == Sys->timer2 ) break ;
		w->routine_0 ++ ;
		w->timer0 = 6 ;
		MENU_WK( w )->no = Sys->timer2 ;
		break ;
	case 2:
		if( opt_obj_end_ck( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 > 0 ) break ;
		w->routine_0 = 1 ;
		w->pos.y = pos_y[Sys->timer2] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* the cursor's mark: it turns in to its row, then spins there */
static void his_model_002( PLAYER_WORK *w )
{
	static Float pos_y[5] = { 365.0f, 245.0f, 122.0f, 0.0f, -456.0f } ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->obj_flag |= OBJ_ROT_X | OBJ_ROT_Y ;
		w->rot.x = 360.0f ;
		w->rot.y = 360.0f ;
		w->timer0 = 10 ;
		w->acc.x = w->rot.x / w->timer0 ;
		w->acc.y = w->rot.y / w->timer0 ;
		w->pos.x = 50.0f ;
		w->pos.y = 30.0f ;
		w->pos.z = 150.0f ;
		w->spd.x = -730.0f ;
		w->spd.y = pos_y[Sys->timer2] ;
		w->spd.z = -880.0f ;
		w->spd.x = ( w->spd.x - w->pos.x ) / w->timer0 ;
		w->spd.y = ( w->spd.y - w->pos.y ) / w->timer0 ;
		w->spd.z = ( w->spd.z - w->pos.z ) / w->timer0 ;
	case 1:
		if( opt_obj_end_ck( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 <= 0 ){
			w->routine_0 ++ ;
			w->rot.x = w->rot.y = 0.0f ;
			w->timer1 = 0 ;
			w->pos.x = -730.0f ;
			w->pos.z = -880.0f ;
		} else {
			w->rot.x = w->rot.x - w->acc.x ;
			w->rot.y = w->rot.y - w->acc.y ;
			w->pos.x = w->pos.x + w->spd.x ;
			w->pos.y = w->pos.y + w->spd.y ;
			w->pos.z = w->pos.z + w->spd.z ;
		}
		break ;
	case 2:
		if( opt_obj_end_ck( w ) ) break ;
		w->timer1 += 4 ;
		if( w->timer1 > 360 ) w->timer1 = 0 ;
		w->rot.x = w->timer1 * 2 ;
		w->rot.y = w->timer1 ;
		w->pos.y = pos_y[Sys->timer2] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a row's name, lit while the cursor is on it */
static void his_model_003( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		MENU_WK( w )->no = Sys->timer2 ;
		if( MENU_WK( w )->item == Sys->timer2 ) w->col = menu_col_tbl[7] ;
		else w->col = menu_col_tbl[5] ;
	case 1:
		if( opt_obj_end_ck( w ) ) break ;
		if( MENU_WK( w )->no == Sys->timer2 ) break ;
		w->routine_0 ++ ;
		w->timer0 = 6 ;
		MENU_WK( w )->no = Sys->timer2 ;
		break ;
	case 2:
		if( opt_obj_end_ck( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 > 0 ) break ;
		w->routine_0 = 1 ;
		if( MENU_WK( w )->item == Sys->timer2 ) w->col = menu_col_tbl[7] ;
		else w->col = menu_col_tbl[5] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a row's groove: its name's model and colour */
static void opt_rank_obj_4_col( PLAYER_WORK *w )
{
	if( MENU_WK( w )->item == Sys->timer2 ) w->col = menu_col_tbl[6] ;
	else w->col = menu_col_tbl[8] ;
	switch( MENU_WK( w )->item ){
	case 0:
		w->obj_no = w->rate_x + Sys->timer1 ;
		w->obj = scene_head->obj[Sys->timer1 + w->rate_x] ;
		break ;
	case 1:
		w->obj_no = w->rate_x + opt_rank_w ;
		w->obj = scene_head->obj[w->rate_x + opt_rank_w] ;
		break ;
	case 2:
		w->obj_no = w->rate_x + Sys->timer4 ;
		w->obj = scene_head->obj[Sys->timer4 + w->rate_x] ;
		break ;
	}
}

/* a row's groove */
static void his_model_004( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		MENU_WK( w )->sub = Sys->timer2 ;
		w->routine_1 = 0 ;
		w->pos.y = MENU_WK( w )->no * -130 ;
	case 1:
		if( opt_obj_end_ck( w ) ) break ;
		if( MENU_WK( w )->sub != ( Uint8 )Sys->timer2 ){
			w->routine_0 ++ ;
			w->timer0 = 6 ;
			MENU_WK( w )->sub = Sys->timer2 ;
			break ;
		}
		opt_rank_obj_4_col( w ) ;
		break ;
	case 2:
		if( opt_obj_end_ck( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 > 0 ) break ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		opt_rank_obj_4_col( w ) ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a row's arrow (item: left or right): shown on the cursor's row, lit for six frames as its key
   is pressed */
static void opt_rank_obj_5_col( PLAYER_WORK *w )
{
	if( Sys->timer2 == MENU_WK( w )->no ){
		w->disp_flag = 1 ;
		switch( opt_rank_lr ){
		case 1:
			if( MENU_WK( w )->item == 0 ) w->timer0 = 6 ;
			break ;
		case 2:
			if( MENU_WK( w )->item != 0 ) w->timer0 = 6 ;
			break ;
		}
		if( w->timer0 ){
			w->timer0 -- ;
			w->col = menu_col_tbl[6] ;
		} else w->col = menu_col_tbl[10] ;
	} else {
		w->disp_flag = 0 ;
		w->timer0 = 0 ;
		w->col = menu_col_tbl[5] ;
	}
}

/* a row's arrow */
static void his_model_005( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 0 ;
		w->timer0 = 0 ;
		MENU_WK( w )->sub = Sys->timer2 ;
	case 1:
		if( opt_obj_end_ck( w ) ) break ;
		if( ( Sint8 )MENU_WK( w )->sub != Sys->timer2 ){
			w->routine_0 ++ ;
			w->timer0 = 6 ;
			MENU_WK( w )->sub = Sys->timer2 ;
			break ;
		}
		opt_rank_obj_5_col( w ) ;
		break ;
	case 2:
		if( opt_obj_end_ck( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 > 0 ) break ;
		w->routine_0 = 1 ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* the question whether to clear the rankings, with its yes and no */
static void his_model_006( PLAYER_WORK *w )
{
	static char *clr_str[1] = { "\x82g\x82h\x82r\x82s\x82n\x82q\x82x\x82\xf0\x83N\x83\x8a\x83" "A\x82\xb5\x82\xdc\x82\xb7\x82\xa9\x81H" } ;
	char str[80] ;
	char **msg ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
	case 1:
		if( Sys->routine_3 != 8 ){
			w->routine_0 = 99 ;
			w->disp_flag = 0 ;
		} else {
			font_col_set( FONT_WHITE ) ;
			msg = clr_str ;
			strcpy( str, msg[0] ) ;
			font_col_print( 320 - ( int )strlen( str ) / 2 * 10, 320.0f, FONT_WHITE, str ) ;
			yes_no_disp( Sys->timer5, 350 ) ;
		}
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* the ranking's arrows (unk_00: up or down): the ones that slide as their key is held (item set)
   and the ones shown while the ranking can scroll that way */
static void his_model_007( PLAYER_WORK *w )
{
	Uint16 sw ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->routine_1 = 0 ;
		w->spd = w->pos ;
	case 1:
		if( MENU_WK( w )->item ){
			if( Sys->pause_side & 1 ) sw = sw_work[0].now ;
			else sw = sw_work[1].now ;
			if( ( ( sw & KEY_UP && MENU_WK( w )->no == 0 ) || ( sw & KEY_DOWN && MENU_WK( w )->no == 1 ) )
			 && opt_rank_scroll_ck( MENU_WK( w )->no ) ) w->routine_3 = 0 ;
			else w->routine_3 = 1 ;
			obj_slide_y( w, MENU_WK( w )->no ) ;
		} else w->disp_flag = opt_rank_scroll_ck( MENU_WK( w )->no ) ;
		opt_obj_end_ck( w ) ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

static void history_op_set00( void )
{
	/* the model, the kind and the colour */
	static struct {
		Sint32	model;
		Sint8	kind;
		Sint8	col;
	} rank_tbl[2] = { { 1, 2, 2 }, { 0, 1, 1 } } ;
	/* the rows' names: the model and the row */
	static struct {
		Sint32	model;
		Sint8	no;
	} rank_name_tbl[5] = { { 5, 0 }, { 30, 1 }, { 6, 2 }, { 7, 3 }, { 8, 4 } } ;
	/* the rows' grooves: the first model and the row */
	static struct {
		Sint32	model;
		Sint8	no;
	} rank_val_tbl[3] = { { 13, 0 }, { 13, 1 }, { 9, 2 } } ;
	PLAYER_WORK *w ;
	int i, j ;

	for( i = 0 ; i < sizeof( rank_tbl ) / sizeof( rank_tbl[0] ) ; i ++ ){
		if( ( w = Pull_work( 0, 3, 0 ) ) == 0 ) return ;
		w->work_func = opt_rank_obj_main ;
		w->obj_flag = OBJ_POS ;
		w->disp_flag = 0 ;
		w->rate_x = rank_tbl[i].model ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->type = rank_tbl[i].kind ;
		w->pos = menu_vec_tbl[0] ;
		w->rot = menu_vec_tbl[1] ;
		w->col = menu_col_tbl[rank_tbl[i].col] ;
		if( w->col.r != 1.0f || w->col.g != 1.0f || w->col.b != 1.0f ) w->obj_flag |= OBJ_FADE ;
		if( w->col.a != 1.0f ) w->obj_flag |= OBJ_TRNSL ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		MENU_WK( w )->item = 0 ;
	}
	for( i = 0 ; i < sizeof( rank_name_tbl ) / sizeof( rank_name_tbl[0] ) ; i ++ ){
		if( ( w = Pull_work( 0, 3, 0 ) ) == 0 ) return ;
		w->work_func = opt_rank_obj_main ;
		w->obj_flag = OBJ_POS | OBJ_FADE ;
		w->disp_flag = 0 ;
		w->rate_x = rank_name_tbl[i].model ;
		MENU_WK( w )->item = rank_name_tbl[i].no ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->type = 3 ;
		w->pos = menu_vec_tbl[0] ;
		w->rot = menu_vec_tbl[1] ;
		if( MENU_WK( w )->item == Sys->timer2 ) w->col = menu_col_tbl[7] ;
		else w->col = menu_col_tbl[5] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
	}
	for( i = 0 ; i < sizeof( rank_val_tbl ) / sizeof( rank_val_tbl[0] ) ; i ++ ){
		if( ( w = Pull_work( 0, 3, 0 ) ) == 0 ) return ;
		w->work_func = opt_rank_obj_main ;
		w->obj_flag = OBJ_POS | OBJ_FADE ;
		w->disp_flag = 0 ;
		w->rate_x = rank_val_tbl[i].model ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->item = rank_val_tbl[i].no ;
		MENU_WK( w )->type = 4 ;
		MENU_WK( w )->no = i ;
		w->pos = menu_vec_tbl[0] ;
		w->rot = menu_vec_tbl[1] ;
		if( MENU_WK( w )->item == Sys->timer2 ) w->col = menu_col_tbl[7] ;
		else w->col = menu_col_tbl[5] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
	}
	for( i = 0 ; i < 3 ; i ++ ){
		for( j = 0 ; j < 2 ; j ++ ){
			if( ( w = Pull_work( 0, 3, 0 ) ) == 0 ) return ;
			w->work_func = opt_rank_obj_main ;
			w->obj_flag = OBJ_POS | OBJ_FADE ;
			w->disp_flag = 0 ;
			w->rate_x = j + 16 ;
			w->obj_no = w->rate_x ;
			w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
			MENU_WK( w )->type = 5 ;
			MENU_WK( w )->no = i ;
			MENU_WK( w )->item = j ;
			w->pos = menu_vec_tbl[0] ;
			w->pos.y = i * -130 ;
			w->rot = menu_vec_tbl[1] ;
			w->col = menu_col_tbl[7] ;
		}
	}
	option_bg_set( 12 ) ;
}

/* the question whether to clear the rankings */
static void opt_rank_clr_set( void )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( 0, 3, 0 ) ) == 0 ) return ;
	w->work_func = opt_rank_obj_main ;
	w->obj_flag = OBJ_POS ;
	w->disp_flag = 0 ;
	w->rate_x = 11 ;
	w->obj_no = w->rate_x ;
	w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
	MENU_WK( w )->type = 6 ;
	w->pos = menu_vec_tbl[0] ;
	w->rot = menu_vec_tbl[1] ;
	w->col = menu_col_tbl[0] ;
	w->timer0 = 0 ;
	w->timer1 = 0 ;
	MENU_WK( w )->item = 0 ;
}

/* the ranking shown: its arrows, its five rows' panels, its frame and the groove's name */
static void opt_rank_disp_obj_set( void )
{
	static Float pos_y[5] = { 350.0f, 160.0f, -30.0f, -220.0f, -410.0f } ;
	PLAYER_WORK *w ;
	Sint32 i, j ;

	for( i = 0 ; i < 2 ; i ++ ){
		for( j = 0 ; j < 2 ; j ++ ){
			if( ( w = Pull_work( 0, 3, 1 ) ) == 0 ) return ;
			w->work_func = opt_rank_obj_main ;
			w->obj_flag = OBJ_POS ;
			w->disp_flag = 0 ;
			w->rate_x = j + 24 ;
			w->obj_no = w->rate_x ;
			w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
			MENU_WK( w )->type = 7 ;
			MENU_WK( w )->no = j ;
			w->pos.x = 5.0f ;
			if( j & 1 ) w->pos.y = 57.0f ;
			else w->pos.y = 50.0f ;
			MENU_WK( w )->item = i ;
			if( MENU_WK( w )->item ) w->pos.z = 0.01f ;
			else w->pos.z = 0.0f ;
			w->rot = menu_vec_tbl[1] ;
			w->col = menu_col_tbl[0] ;
		}
	}
	for( i = 0 ; i < 5 ; i ++ ){
		if( ( w = Pull_work( 0, 3, 0 ) ) == 0 ) return ;
		w->work_func = opt_rank_obj_main ;
		w->obj_flag = OBJ_POS | OBJ_TRNSL | OBJ_FADE ;
		w->disp_flag = 0 ;
		w->rate_x = 29 ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->type = 0 ;
		w->pos.x = 0.0f ;
		w->pos.y = pos_y[i] ;
		w->pos.z = -930.0f ;
		w->rot = menu_vec_tbl[1] ;
		w->col = menu_col_tbl[3] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		MENU_WK( w )->item = 0 ;
	}
	if( ( w = Pull_work( 0, 3, 0 ) ) == 0 ) return ;
	w->work_func = opt_rank_obj_main ;
	w->obj_flag = OBJ_POS | OBJ_FADE ;
	w->disp_flag = 0 ;
	w->rate_x = 3 ;
	w->obj_no = w->rate_x ;
	w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
	MENU_WK( w )->type = 0 ;
	w->pos = menu_vec_tbl[0] ;
	w->rot = menu_vec_tbl[1] ;
	w->col = menu_col_tbl[4] ;
	if( ( w = Pull_work( 0, 3, 0 ) ) == 0 ) return ;
	w->work_func = opt_rank_obj_main ;
	w->obj_flag = OBJ_POS ;
	w->disp_flag = 0 ;
	{ w->rate_x = 4 ; }	/* a block of its own */
	w->obj_no = w->rate_x ;
	w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
	MENU_WK( w )->type = 0 ;
	w->pos = menu_vec_tbl[0] ;
	w->rot = menu_vec_tbl[1] ;
	w->col = menu_col_tbl[0] ;
	if( Sys->timer2 == 2 ){
		if( ( w = Pull_work( 0, 3, 0 ) ) == 0 ) return ;
		w->work_func = opt_rank_obj_main ;
		w->obj_flag = OBJ_POS ;
		w->disp_flag = 0 ;
		w->rate_x = 23 - Sys->timer4 ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[+( Sint16 )w->rate_x] ;	/* kept apart from the else's */
		MENU_WK( w )->type = 0 ;
		w->pos = menu_vec_tbl[0] ;
		w->rot = menu_vec_tbl[1] ;
		w->col = menu_col_tbl[0] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		MENU_WK( w )->item = 0 ;
	} else {
		if( ( w = Pull_work( 0, 3, 0 ) ) == 0 ) return ;
		w->work_func = opt_rank_obj_main ;
		w->obj_flag = OBJ_POS ;
		w->disp_flag = 0 ;
		if( Sys->timer2 == 0 ) w->rate_x = 18 ;
		else w->rate_x = 31 ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->type = 0 ;
		w->pos = menu_vec_tbl[0] ;
		w->rot = menu_vec_tbl[1] ;
		w->col = menu_col_tbl[0] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		MENU_WK( w )->item = 0 ;
		if( ( w = Pull_work( 0, 3, 0 ) ) == 0 ) return ;
		w->work_func = opt_rank_obj_main ;
		w->obj_flag = OBJ_POS ;
		w->disp_flag = 0 ;
		if( Sys->timer2 == 0 ) w->rate_x = Sys->timer1 + 19 ;
		else w->rate_x = opt_rank_w + 19 ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->type = 0 ;
		w->pos = menu_vec_tbl[0] ;
		w->rot = menu_vec_tbl[1] ;
		w->col = menu_col_tbl[0] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		MENU_WK( w )->item = 0 ;
	}
}
