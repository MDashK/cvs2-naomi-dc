/* The options' screen position page: the picture moved by up to ten steps each way, with the
   defaults and leave; its works, run by opt_adj_obj_main. */
#include "dc.h"
#include "scr.h"
#include "player.h"
#include "key.h"

extern void disp_adjust_set( void ) ;

void display_adjust_move( void ) ;
static void opt_adj_set( void ) ;
static void opt_adj_obj_main( PLAYER_WORK *w ) ;
static void adj_model_000( PLAYER_WORK *w ) ;
static void adj_model_001( PLAYER_WORK *w ) ;
static void adj_model_002( PLAYER_WORK *w ) ;
static void adj_model_003( PLAYER_WORK *w ) ;
static void adj_model_004( PLAYER_WORK *w ) ;
static void adj_model_005( PLAYER_WORK *w ) ;
static void adj_model_006( PLAYER_WORK *w ) ;
static void adj_model_007( PLAYER_WORK *w ) ;
static void display_set00( void ) ;
static void opt_adj_obj_7_set( PLAYER_WORK *w ) ;

static Sint8 opt_adj_w[2] ;	/* the position being set, x and y, -10 to 10 */
static Sint8 opt_adj_old[2] ;	/* and as the page opened */

void display_adjust_move( void )
{
	Uint16 sw ;

	switch( Sys->routine_3 ){
	case 0:
		Sys->routine_3 ++ ;
		cs_option_init_sub() ;
		scene_file_set( SCENE_OPT_ADJ ) ;
		scene_file_set( SCENE_COMMON ) ;
		opt_adj_w[0] = option_w.adjust_x ;
		opt_adj_w[1] = option_w.adjust_y ;
		opt_adj_old[0] = opt_adj_w[0] ;
		opt_adj_old[1] = opt_adj_w[1] ;
		break ;
	case 1:
		if( LoadBusyCheck() ) return ;
		Sys->routine_3 ++ ;
		Sys->timer3 = 0 ;
		option_set_common() ;
		display_set00() ;
		Sys->timer0 = 20 ;
		fade_set( -1, Sys->timer0, 0 ) ;
		break ;
	case 2:
		Sys->timer0 -- ;
		if( Sys->timer0 > 0 ) break ;
		Sys->routine_3 ++ ;
		Sys->timer2 = 0 ;
		Sys->timer0 = 0 ;
		break ;
	case 3:
		if( menu_decide() ){
			switch( Sys->timer2 ){
			case 1:
				menu_se_decide( 0 ) ;
				Sys->timer2 = 0 ;
				break ;
			case 0:
				menu_se_decide( 0 ) ;
				Sys->timer2 = 1 ;
				break ;
			case 3:
				menu_se_decide( 0 ) ;
				Sys->routine_3 = 4 ;
				opt_adj_set() ;
				break ;
			case 2:
				menu_se_decide( 0 ) ;
				opt_adj_w[0] = option_def.adjust_x ;
				opt_adj_w[1] = option_def.adjust_y ;
				opt_adj_set() ;
				break ;
			}
			break ;
		}
		sw = menu_sw() ;
		if( Sys->timer2 == 1 ){
			if( menu_cancel() ){
				menu_se_cancel( 0 ) ;
				opt_adj_w[0] = opt_adj_old[0] ;
				opt_adj_w[1] = opt_adj_old[1] ;
				opt_adj_set() ;
				break ;
			}
			if( !( sw & ( KEY_UP | KEY_DOWN | KEY_LEFT | KEY_RIGHT ) ) ) break ;
			if( sw & KEY_RIGHT && opt_adj_w[0] < 10 ) opt_adj_w[0] ++ ;
			if( sw & KEY_LEFT && opt_adj_w[0] > -10 ) opt_adj_w[0] -- ;
			if( sw & KEY_UP && opt_adj_w[1] > -10 ) opt_adj_w[1] -- ;
			if( sw & KEY_DOWN && opt_adj_w[1] < 10 ) opt_adj_w[1] ++ ;
			opt_adj_set() ;
		} else if( !Sys->timer0 ){
			if( menu_cancel() ){
				switch( Sys->timer2 ){
				case 0:
				case 2:
					Sys->timer0 = 8 ;
					menu_se_cancel( 0 ) ;
					Sys->timer2 = 3 ;
					break ;
				}
			} else if( sw & ( KEY_UP | KEY_DOWN ) ){
				Sys->timer0 = 8 ;
				menu_se_cursor( 0 ) ;
				switch( Sys->timer2 ){
				case 0:
					if( sw & KEY_UP ) Sys->timer2 = 3 ;
					else Sys->timer2 = 2 ;
					break ;
				case 2:
					if( sw & KEY_UP ) Sys->timer2 = 0 ;
					else Sys->timer2 = 3 ;
					break ;
				case 3:
					if( sw & KEY_UP ) Sys->timer2 = 2 ;
					else Sys->timer2 = 0 ;
					break ;
				}
			}
		} else Sys->timer0 -- ;
		break ;
	case 4:
		Sys->routine_3 ++ ;
		Sys->timer0 = 21 ;
		opt_adj_set() ;
		fade_set( -1, 20, 1 ) ;
		break ;
	case 5:
		Sys->timer0 -- ;
		if( Sys->timer0 > 0 ) break ;
		opt_return() ;
		disp_adjust_set() ;
		break ;
	}
}

/* the position into the options */
static void opt_adj_set( void )
{
	option_w.adjust_x = opt_adj_w[0] ;
	option_w.adjust_y = opt_adj_w[1] ;
}

static void opt_adj_obj_main( PLAYER_WORK *w )
{
	static void ( *opt_adj_obj_jmp[] )( PLAYER_WORK *w ) = {
		adj_model_000, adj_model_001, adj_model_002, adj_model_003, adj_model_004, adj_model_005,
		adj_model_006, adj_model_007,
	} ;

	opt_adj_obj_jmp[MENU_WK( w )->type]( w ) ;
}

/* the cursor: it moves to its row after six frames */
static void adj_model_000( PLAYER_WORK *w )
{
	static Float pos_y[4] = { 0.0f, 0.0f, -742.0f, -864.0f } ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->obj_flag |= OBJ_FADE ;
		w->col = menu_col_tbl[1] ;
		w->pos.y = pos_y[Sys->timer2] ;
		w->pos.z = -938.0f ;
		MENU_WK( w )->no = Sys->timer2 ;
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
static void adj_model_001( PLAYER_WORK *w )
{
	static Float pos[4][2] = {
		{ -420.0f, 400.0f }, { -420.0f, 400.0f }, { -420.0f, -296.0f }, { -220.0f, -412.0f },
	} ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->obj_flag |= OBJ_ROT_X | OBJ_ROT_Y | OBJ_FADE ;
		w->col = menu_col_tbl[2] ;
		w->rot.x = 360.0f ;
		w->rot.y = 360.0f ;
		w->timer0 = 10 ;
		w->acc.x = w->rot.x / w->timer0 ;
		w->acc.y = w->rot.y / w->timer0 ;
		w->pos.x = 50.0f ;
		w->pos.y = 30.0f ;
		w->pos.z = 150.0f ;
		w->spd.x = pos[Sys->timer2][0] ;
		w->spd.y = pos[Sys->timer2][1] ;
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
		w->pos.x = pos[Sys->timer2][0] ;
		w->pos.y = pos[Sys->timer2][1] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* an arrow beside the picture (unk_00: up, down, left, right): lit while the position is set, it
   jumps out and back as its key moves the picture */
static void adj_model_002( PLAYER_WORK *w )
{
	static Float move[4][2] = { { 0.0f, 120.0f }, { 0.0f, -120.0f }, { -120.0f, 0.0f }, { 120.0f, 0.0f } } ;
	Uint16 sw ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->obj_flag |= OBJ_TRNSL | OBJ_FADE ;
		w->col = menu_col_tbl[0] ;
		w->pos = menu_vec_tbl[3] ;
		w->timer0 = 0 ;
		w->acc.x = move[MENU_WK( w )->no][0] / 30.0f ;
		w->acc.y = move[MENU_WK( w )->no][1] / 30.0f ;
		w->acc.z = 1.0f / 30.0f ;
		w->spd.x = move[MENU_WK( w )->no][0] / 30.0f ;
		w->spd.y = move[MENU_WK( w )->no][1] / 30.0f ;
		w->spd.z = 1.0f / 30.0f ;
	case 1:
		if( opt_obj_end_ck( w ) ) break ;
		if( Sys->timer2 == 1 ){
			w->col = menu_col_tbl[1] ;
			sw = menu_sw() ;
			if( sw & KEY_UP && MENU_WK( w )->no == 0 ) w->routine_0 = 2 ;
			if( sw & KEY_DOWN && MENU_WK( w )->no == 1 ) w->routine_0 = 2 ;
			if( sw & KEY_LEFT && MENU_WK( w )->no == 2 ) w->routine_0 = 2 ;
			if( sw & KEY_RIGHT && MENU_WK( w )->no == 3 ) w->routine_0 = 2 ;
		} else {
			w->routine_1 = 0 ;
			w->col = menu_col_tbl[0] ;
		}
		break ;
	case 2:
		w->routine_0 = 1 ;
		switch( MENU_WK( w )->no ){
		case 0:
			if( opt_adj_w[1] <= -10 ) return ;
			break ;
		case 1:
			if( opt_adj_w[1] >= 10 ) return ;
			break ;
		case 2:
			if( opt_adj_w[0] <= -10 ) return ;
			break ;
		case 3:
			if( opt_adj_w[0] >= 10 ) return ;
			break ;
		}
		w->routine_0 = 3 ;
		opt_adj_obj_7_set( w ) ;
	case 3:
		w->timer0 ++ ;
		if( w->timer0 > 30 ){
			w->routine_0 = 1 ;
			w->timer0 = 0 ;
			w->pos = menu_vec_tbl[3] ;
		} else {
			w->pos.x = w->pos.x + w->spd.x ;
			w->pos.y = w->pos.y + w->spd.y ;
		}
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a value's sign (unk_00: x or y) */
static void adj_model_003( PLAYER_WORK *w )
{
	static Float pos_y[2] = { 0.0f, -140.0f } ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->obj_flag |= OBJ_FADE ;
		w->pos.y = pos_y[MENU_WK( w )->no] ;
	case 1:
		if( opt_obj_end_ck( w ) ) break ;
		if( Sys->timer2 == 1 ) w->col = menu_col_tbl[0] ;
		else w->col = menu_col_tbl[5] ;
		if( opt_adj_w[MENU_WK( w )->no] < 0 ){
			if( w->rate_x != 11 ){
				w->rate_x = 11 ;
				w->obj_no = w->rate_x ;
				w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
			}
		} else if( w->rate_x != 10 ){
			w->rate_x = 10 ;
			w->obj_no = w->rate_x ;
			w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		}
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a value's digit (unk_00: x or y; unk_01: the ones or the tens, shown only when not 0) */
static void adj_model_004( PLAYER_WORK *w )
{
	static Float pos[2][2][2] = {
		{ { 80.0f, 0.0f }, { 0.0f, 0.0f } }, { { 80.0f, -140.0f }, { 0.0f, -140.0f } },
	} ;
	Sint8 n, no ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->obj_flag |= OBJ_FADE ;
		w->pos.x = pos[MENU_WK( w )->no][MENU_WK( w )->sub][0] ;
		w->pos.y = pos[MENU_WK( w )->no][MENU_WK( w )->sub][1] ;
	case 1:
		if( opt_obj_end_ck( w ) ) break ;
		if( Sys->timer2 == 1 ) w->col = menu_col_tbl[0] ;
		else w->col = menu_col_tbl[5] ;
		if( opt_adj_w[MENU_WK( w )->no] < 0 ) n = -opt_adj_w[MENU_WK( w )->no] ;
		else n = opt_adj_w[MENU_WK( w )->no] ;
		switch( MENU_WK( w )->sub ){
		case 0:
			no = n % 10 + 12 ;
			break ;
		case 1:
			no = n / 10 ;
			if( no == 0 ) goto blank ;
			no += 12 ;
			w->disp_flag = 1 ;
			break ;
		default:
			return ;
			break ;
		}
		if( w->rate_x == no ) break ;
		menu_se_chg( 0 ) ;
		w->rate_x = no ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		break ;
	blank :	/* no tens digit: it is hidden */
		w->disp_flag = 0 ;
		return ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a row's name, lit while the cursor is on it */
static void adj_model_005( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->obj_flag |= OBJ_FADE ;
		MENU_WK( w )->item = Sys->timer2 ;
		w->col = menu_col_tbl[5] ;
		return ;
	case 1:
		if( opt_obj_end_ck( w ) ) break ;
		if( MENU_WK( w )->item == ( Sint8 )Sys->timer2 ) break ;
		w->routine_0 ++ ;
		w->timer0 = 6 ;
		MENU_WK( w )->item = Sys->timer2 ;
		break ;
	case 2:
		if( opt_obj_end_ck( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 > 0 ) break ;
		w->routine_0 = 1 ;
		if( MENU_WK( w )->sub ){
			if( ( Sint8 )Sys->timer2 == MENU_WK( w )->no ){
				w->col = menu_col_tbl[0] ;
				return ;
			}
		} else if( ( Sint8 )Sys->timer2 == MENU_WK( w )->no ){
			w->col = menu_col_tbl[7] ;
			break ;
		}
		w->col = menu_col_tbl[5] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* the frame of the picture, moved with the position */
static void adj_model_006( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->obj_flag |= OBJ_FADE ;
		w->col = menu_col_tbl[0] ;
		w->pos.z = -935.0f ;
		w->spd = w->pos ;
	case 1:
		if( opt_obj_end_ck( w ) ) break ;
		w->pos.x = w->spd.x + ( opt_adj_w[0] - opt_adj_old[0] ) * 2.0f ;
		w->pos.y = w->spd.y - ( opt_adj_w[1] - opt_adj_old[1] ) * 2.0f ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* an arrow's trail: it waits, then flies out and fades, and comes back */
static void adj_model_007( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->col = menu_col_tbl[1] ;
		w->timer0 = 0 ;
		w->timer1 = MENU_WK( w )->sub * 15 ;
	case 1:
		if( opt_obj_end_ck( w ) ) break ;
		w->timer1 -- ;
		if( w->timer1 >= 0 ) break ;
		w->routine_0 ++ ;
		break ;
	case 2:
		if( opt_obj_end_ck( w ) ) break ;
		w->timer0 ++ ;
		if( w->timer0 > 30 ){
			w->routine_0 ++ ;
			w->timer0 = 10 ;
			w->spd.z = 1.0f / w->timer0 ;
		} else {
			w->pos.x = w->pos.x + w->spd.x ;
			w->pos.y = w->pos.y + w->spd.y ;
			w->col.a = w->col.a - w->spd.z ;
		}
		break ;
	case 3:
		w->timer0 -- ;
		if( w->timer0 < 0 ){
			w->routine_0 = 99 ;
			w->disp_flag = 1 ;
		} else {
			w->pos.x = w->pos.x - w->spd.x ;
			w->pos.y = w->pos.y - w->spd.y ;
		}
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

static void display_set00( void )
{
	/* the model, the kind and the two numbers kept in unk_00 and unk_01 */
	static struct {
		Uint8	model;
		Sint8	kind;
		Sint8	no;
		Sint8	sub;
	} adj_tbl[20] = {
		{ 0, 0, 0, 0 }, { 1, 1, 0, 0 }, { 9, 6, 0, 0 }, { 10, 3, 0, 0 }, { 11, 3, 0, 1 },
		{ 10, 3, 1, 0 }, { 11, 3, 1, 1 }, { 12, 4, 0, 0 }, { 12, 4, 0, 1 }, { 12, 4, 1, 0 },
		{ 12, 4, 1, 1 }, { 22, 5, 1, 0 }, { 23, 5, 2, 0 }, { 24, 5, 3, 0 }, { 25, 5, 1, 1 },
		{ 26, 5, 1, 1 }, { 5, 2, 0, 0 }, { 6, 2, 1, 0 }, { 7, 2, 2, 0 }, { 8, 2, 3, 0 },
	} ;
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < sizeof( adj_tbl ) / sizeof( adj_tbl[0] ) ; i ++ ){
		if( ( w = Pull_work( 0, 3, 0 ) ) == 0 ) return ;
		w->work_func = opt_adj_obj_main ;
		w->obj_flag = OBJ_POS | OBJ_FADE ;
		w->disp_flag = 0 ;
		w->rate_x = adj_tbl[i].model ;
		MENU_WK( w )->type = adj_tbl[i].kind ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->no = adj_tbl[i].no ;
		MENU_WK( w )->sub = adj_tbl[i].sub ;
		w->pos = menu_vec_tbl[0] ;
		w->rot = menu_vec_tbl[1] ;
		if( w->rate_x == 22 ) w->col = menu_col_tbl[7] ;
		else w->col = menu_col_tbl[5] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
	}
	option_bg_set( 27 ) ;
}

/* an arrow's two trails */
static void opt_adj_obj_7_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( ( ew = Pull_work( 0, 3, 0 ) ) == 0 ) return ;
		ew->work_func = opt_adj_obj_main ;
		ew->obj_flag = OBJ_POS | OBJ_TRNSL | OBJ_FADE ;
		ew->disp_flag = 0 ;
		ew->rate_x = MENU_WK( w )->no + 5 ;
		MENU_WK( ew )->type = 7 ;
		ew->obj_no = ew->rate_x ;
		ew->obj = scene_head->obj[( Sint16 )ew->rate_x] ;
		ew->spd = w->acc ;
		MENU_WK( ew )->no = MENU_WK( w )->no ;
		MENU_WK( ew )->sub = i + 1 ;
		ew->pos = menu_vec_tbl[3] ;
		ew->timer0 = 0 ;
		ew->timer1 = 0 ;
	}
}
