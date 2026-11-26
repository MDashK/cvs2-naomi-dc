/* The options' button page: each side's six buttons given one of thirteen uses, its pack's vibration on
   or off, and the defaults; its works, run by opt_key_obj_main. */
#include "dc.h"
#include "scr.h"
#include "player.h"
#include "key.h"

extern int sw_decide_ck( Sint8 side ) ;	/* decide pressed on side's pad */
extern int sw_cancel_ck( Sint8 side ) ;

void button_config_move( void ) ;
static void button_conf_input_check( Sint8 side, Sint16 *cur ) ;
static int opt_key_port_ck( Sint8 side, Sint16 *cur ) ;
static void opt_key_set( void ) ;
static void opt_key_obj_main( PLAYER_WORK *w ) ;
static void bt_model_000( PLAYER_WORK *w ) ;
static void bt_model_001( PLAYER_WORK *w ) ;
static void bt_model_002( PLAYER_WORK *w ) ;
static void bt_model_003( PLAYER_WORK *w ) ;
static void bt_model_004( PLAYER_WORK *w ) ;
static void button_set00( void ) ;

/* a work of the page: its routine, its model, its side, its row and which of a row's choices */
typedef struct KEY_OBJ_DATA {
	Sint8	kind ;
	Uint8	model ;
	Sint8	side ;
	Sint8	row ;
	Sint8	no ;
} KEY_OBJ_DATA ;

/* the buttons' colours */
static NLCOLOR col_tbl[5] = {
	{ 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f, 0.3f }, { 1.0f, 0.3f, 1.0f, 0.3f },
	{ 1.0f, 1.0f, 0.3f, 0.3f }, { 1.0f, 0.3f, 0.5f, 1.0f },
} ;

/* each side's buttons' uses and its vibration, as edited */
static Uint16 opt_key_w[2][9] ;

void button_config_move( void )
{
	switch( Sys->routine_3 ){
	case 0:
		Sys->routine_3 ++ ;
		opt_key_w[0][0] = *option_w.key_config[0].key ;
		opt_key_w[0][1] = option_w.key_config[0].key[1] ;
		opt_key_w[0][2] = option_w.key_config[0].key[2] ;
		opt_key_w[0][3] = option_w.key_config[0].key[3] ;
		opt_key_w[0][4] = option_w.key_config[0].key[4] ;
		opt_key_w[0][5] = option_w.key_config[0].key[5] ;
		opt_key_w[0][6] = option_w.vib_bit & 1 ;
		opt_key_w[1][0] = *option_w.key_config[1].key ;
		opt_key_w[1][1] = option_w.key_config[1].key[1] ;
		opt_key_w[1][2] = option_w.key_config[1].key[2] ;
		opt_key_w[1][3] = option_w.key_config[1].key[3] ;
		opt_key_w[1][4] = option_w.key_config[1].key[4] ;
		opt_key_w[1][5] = option_w.key_config[1].key[5] ;
		opt_key_w[1][6] = option_w.vib_bit >> 1 ;
		cs_option_init_sub() ;
		scene_file_set( SCENE_OPT_KEY ) ;
		scene_file_set( SCENE_COMMON ) ;
		break ;
	case 1:
		if( LoadBusyCheck() ) return ;
		Sys->routine_3 ++ ;
		Sys->timer4 = 20 ;
		Sys->timer3 = 0 ;
		option_set_common() ;
		button_set00() ;
		Sys->timer2 = 0 ;
		Sys->timer0 = Sys->timer1 = 0 ;
		Sys->timer5 = Sys->timer6 = 1 ;
		Sys->timer7 = 0 ;
		opt_key_port_ck( 0, &Sys->timer0 ) ;
		opt_key_port_ck( 1, &Sys->timer1 ) ;
		fade_set( -1, Sys->timer4, 0 ) ;
		break ;
	case 2:
		Sys->timer4 -- ;
		if( Sys->timer4 > 0 ) break ;
		Sys->routine_3 ++ ;
		break ;
	case 3:
		button_conf_input_check( 0, &Sys->timer0 ) ;
		button_conf_input_check( 1, &Sys->timer1 ) ;
		break ;
	case 4:
		Sys->routine_3 ++ ;
		Sys->timer4 = 21 ;
		opt_key_set() ;
		fade_set( -1, 20, 1 ) ;
		break ;
	case 5:
		Sys->timer4 -- ;
		if( Sys->timer4 > 0 ) break ;
		opt_return() ;
		break ;
	}
}

/* a side's cursor: rows 0 to 5 its buttons, 6 the vibration, 7 the defaults, 8 leave */
static void button_conf_input_check( Sint8 side, Sint16 *cur )
{
	Uint16 sw ;

	if( opt_key_port_ck( side, cur ) ) return ;
	if( sw_decide_ck( side ) ){
		switch( *cur ){
		case 8:
			menu_se_decide( side ) ;
			Sys->routine_3 = 4 ;
			opt_key_set() ;
			return ;
		case 7:
			menu_se_decide( side ) ;
			opt_key_w[side][0] = option_def.key_config[side].key[0] ;
			opt_key_w[side][1] = option_def.key_config[side].key[1] ;
			opt_key_w[side][2] = option_def.key_config[side].key[2] ;
			opt_key_w[side][3] = option_def.key_config[side].key[3] ;
			opt_key_w[side][4] = option_def.key_config[side].key[4] ;
			opt_key_w[side][5] = option_def.key_config[side].key[5] ;
			opt_key_w[side][6] = ( option_def.vib_bit >> side ) & 1 ;
			opt_key_set() ;
			return ;
		}
	}else if( sw_cancel_ck( side ) ){
		menu_se_cancel( side ) ;
		*cur = 8 ;
		return ;
	}
	if( Sys->timer2 > 0 ) Sys->timer2 = Sys->timer2 - 1 ;
	else Sys->timer2 = 0 ;
	sw = sw_work[side].rep | sw_work[side].on ;
	if( sw & ( KEY_UP | KEY_DOWN ) ){
		menu_se_cursor_side( side ) ;
		if( sw & KEY_UP ) ( *cur ) -- ;
		if( sw & KEY_DOWN ) ( *cur ) ++ ;
		*cur = ( *cur + 9 ) % 9 ;
	}else if( sw & ( KEY_LEFT | KEY_RIGHT ) ){
		if( *cur >= 7 ) return ;
		if( *cur == 6 ){
			if( !Sys->timer2 ){
				if( sw & KEY_LEFT ){
					if( opt_key_w[side][6] != 1 ){
						Sys->timer2 = 60 ;
						opt_key_w[side][6] = 1 ;
						opt_key_set() ;
						Vib_req( side, 1 ) ;
					}
				}
				if( sw & KEY_RIGHT ){
					if( opt_key_w[side][6] != 0 ){
						Sys->timer2 = 60 ;
						opt_key_w[side][6] = 0 ;
						opt_key_set() ;
					}
				}
			}
		}else if( sw & KEY_LEFT ){
			Sys->timer7 |= 1 << ( side * 4 ) ;
			opt_key_w[side][*cur] -- ;
			if( ( Sint16 )opt_key_w[side][*cur] < 0 ) opt_key_w[side][*cur] = 12 ;
			opt_key_set() ;
		}else if( sw & KEY_RIGHT ){
			Sys->timer7 |= 2 << ( side * 4 ) ;
			opt_key_w[side][*cur] ++ ;
			if( opt_key_w[side][*cur] > 12 ) opt_key_w[side][*cur] = 0 ;
			opt_key_set() ;
		}else{
			Sys->timer7 &= ~( 15 << ( side * 4 ) ) ;
		}
		if( *cur < 7 ) menu_se_chg_side( side ) ;
	}else{
		Sys->timer7 &= ~( 15 << ( side * 4 ) ) ;
	}
}

/* a side's pad: the cursor to leave while there is none, to the top once one is put in; 1 while none */
static int opt_key_port_ck( Sint8 side, Sint16 *cur )
{
	Sint16 *p ;

	if( side ) p = &Sys->timer6 ;
	else p = &Sys->timer5 ;
	if( *p != port_state[side].now ){
		*p = port_state[side].now ;
		if( port_state[side].now ) *cur = 0 ;
		else{
			*cur = 8 ;
			return 1 ;
		}
	}else if( !port_state[side].now ) return 1 ;
	return 0 ;
}

/* the options set from the page */
static void opt_key_set( void )
{
	*option_w.key_config[0].key = opt_key_w[0][0] ;
	option_w.key_config[0].key[1] = opt_key_w[0][1] ;
	option_w.key_config[0].key[2] = opt_key_w[0][2] ;
	option_w.key_config[0].key[3] = opt_key_w[0][3] ;
	option_w.key_config[0].key[4] = opt_key_w[0][4] ;
	option_w.key_config[0].key[5] = opt_key_w[0][5] ;
	*option_w.key_config[1].key = opt_key_w[1][0] ;
	option_w.key_config[1].key[1] = opt_key_w[1][1] ;
	option_w.key_config[1].key[2] = opt_key_w[1][2] ;
	option_w.key_config[1].key[3] = opt_key_w[1][3] ;
	option_w.key_config[1].key[4] = opt_key_w[1][4] ;
	option_w.key_config[1].key[5] = opt_key_w[1][5] ;
	option_w.vib_bit = ( opt_key_w[1][6] & 1 ) << 1 | opt_key_w[0][6] & 1 ;
}

static void opt_key_obj_main( PLAYER_WORK *w )
{
	static void ( *opt_key_obj_jmp[] )( PLAYER_WORK *w ) = {
		bt_model_000, bt_model_001, bt_model_002, bt_model_003, bt_model_004,
	} ;

	opt_key_obj_jmp[MENU_WK( w )->type]( w ) ;
}

/* a side's cursor: wider at the vibration's row, and at leave out to its side */
static void bt_model_000( PLAYER_WORK *w )
{
	static VEC3 scale_tbl[9] = {
		{ 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f },
		{ 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f }, { 1.0f, 0.8f, 1.0f }, { 1.0f, 0.8f, 1.0f },
		{ 1.155f, 1.0f, 1.0f },
	} ;
	static Float pos_y[9] = { -90.0f, -180.0f, -270.0f, -360.0f, -450.0f, -540.0f, -636.0f, -716.0f, -910.0f } ;
	Sint16 cur ;

	if( MENU_WK( w )->no ) cur = Sys->timer1 ;
	else cur = Sys->timer0 ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->col = menu_col_tbl[1] ;
		w->obj_flag |= OBJ_SCALE ;
		w->scale.y = w->scale.z = 1.0f ;
		w->pos.z = 0.0f ;
	case 1:
		if( opt_obj_end_ck( w ) ) break ;
		w->disp_flag = 1 ;
		w->scale = scale_tbl[cur] ;
		if( cur >= 8 ){
			if( MENU_WK( w )->no ) w->pos.x = -51.0f ;
			else w->pos.x = 51.0f ;
		}else w->pos.x = 0.0f ;
		w->pos.y = pos_y[cur] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a button's name: the C and Z buttons' as the pad has them */
static void bt_model_001( PLAYER_WORK *w )
{
	static Sint8 col_no[6] = { 1, 2, 0, 3, 4, 0 } ;	/* each row's colour */
	Sint16 cur ;

	if( MENU_WK( w )->no ) cur = Sys->timer1 ;
	else cur = Sys->timer0 ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->obj_flag |= OBJ_FADE ;
		w->pos.x = MENU_WK( w )->no * 820 ;
		w->pos.z = 0.0f ;
		w->disp_flag = 1 ;
	case 1:
		if( opt_obj_end_ck( w ) ) break ;
		switch( MENU_WK( w )->sub ){
		case 2:
			if( port_state[MENU_WK( w )->no].six_button == 1 ){
				w->obj_no = 11 ;
				w->obj = scene_head->obj[11] ;
			}else{
				w->obj_no = 7 ;
				w->obj = scene_head->obj[7] ;
			}
			break ;
		case 5:
			if( port_state[MENU_WK( w )->no].six_button == 1 ){
				w->obj_no = 12 ;
				w->obj = scene_head->obj[12] ;
			}else{
				w->obj_no = 10 ;
				w->obj = scene_head->obj[10] ;
			}
			break ;
		}
		if( cur >= 8 ) w->col = menu_col_tbl[5] ;
		else w->col = col_tbl[col_no[MENU_WK( w )->sub]] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a side's panel */
static void bt_model_002( PLAYER_WORK *w )
{
	Sint16 cur ;

	if( MENU_WK( w )->no ) cur = Sys->timer1 ;
	else cur = Sys->timer0 ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->pos.z = 0.0f ;
	case 1:
		if( opt_obj_end_ck( w ) ) break ;
		if( cur >= 8 ) w->col = menu_col_tbl[5] ;
		else w->col = menu_col_tbl[0] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* the rows' heights */
static Float row_y[9] = { -90.0f, -180.0f, -270.0f, -360.0f, -450.0f, -540.0f, 0.0f, 0.0f, 0.0f } ;

/* a row's choice: a button's use, the vibration's on and off, the defaults and leave */
static void bt_model_003( PLAYER_WORK *w )
{
	Sint16 cur ;

	if( MENU_WK( w )->no ) cur = Sys->timer1 ;
	else cur = Sys->timer0 ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->routine_1 = 0 ;
		w->pos.z = 0.0f ;
		w->pos.x = MENU_WK( w )->no * 820 ;
		w->pos.y = row_y[MENU_WK( w )->sub] ;
	case 1:
		if( opt_obj_end_ck( w ) ) break ;
		if( MENU_WK( w )->sub < 6 ){
			w->obj_no = opt_key_w[MENU_WK( w )->no][MENU_WK( w )->sub] + 25 ;
			w->obj = scene_head->obj[opt_key_w[MENU_WK( w )->no][MENU_WK( w )->sub] + 25] ;
		}
		if( cur >= 8 ){
			if( MENU_WK( w )->sub == 8 ) w->col = menu_col_tbl[7] ;
			else w->col = menu_col_tbl[5] ;
		}else if( MENU_WK( w )->item ){
			if( MENU_WK( w )->sub == cur ){
				if( opt_key_w[MENU_WK( w )->no][6] ){
					if( MENU_WK( w )->item == 1 ) obj_col_blink( w ) ;
					else w->col = menu_col_tbl[7] ;
				}else{
					if( MENU_WK( w )->item == 2 ) obj_col_blink( w ) ;
					else w->col = menu_col_tbl[7] ;
				}
			}else{
				if( opt_key_w[MENU_WK( w )->no][6] ){
					if( MENU_WK( w )->item == 1 ) w->col = menu_col_tbl[8] ;
					else w->col = menu_col_tbl[5] ;
				}else{
					if( MENU_WK( w )->item == 2 ) w->col = menu_col_tbl[8] ;
					else w->col = menu_col_tbl[5] ;
				}
			}
		}else{
			w->col = menu_col_tbl[7] ;
		}
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* the arrows either side of the cursor's use, lit for six frames as it changes */
static void bt_model_004( PLAYER_WORK *w )
{
	Sint16 cur ;

	if( MENU_WK( w )->no ) cur = Sys->timer1 ;
	else cur = Sys->timer0 ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->pos.x = MENU_WK( w )->no * 820 ;
		w->pos.y = row_y[MENU_WK( w )->sub] ;
		w->timer0 = 0 ;
	case 1:
		if( opt_obj_end_ck( w ) ) break ;
		w->disp_flag = 0 ;
		if( cur < 8 ){
			if( MENU_WK( w )->sub == ( Uint8 )cur ){
				w->disp_flag = 1 ;
				/* the side's key bit, as wide as unk_16 */
				if( MENU_WK( w )->item ){
					if( Sys->timer7 & ( Sint16 )( 2 << ( MENU_WK( w )->no * 4 ) ) ) w->timer0 = 6 ;
				}else{
					if( Sys->timer7 & ( Sint16 )( 1 << ( MENU_WK( w )->no * 4 ) ) ) w->timer0 = 6 ;
				}
				if( w->timer0 ){
					w->timer0 -- ;
					w->col = menu_col_tbl[6] ;
				}else{
					w->col = menu_col_tbl[10] ;
				}
				break ;
			}
		}
		w->col = menu_col_tbl[5] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* the page's works: the two cursors, then the rest from a table */
static void button_set00( void )
{
	static KEY_OBJ_DATA key_obj_tbl[60] = {
		{ 2, 23, 0, 0, 0 }, { 2, 24, 1, 0, 0 },
		{ 1, 5, 0, 0, 0 }, { 1, 6, 0, 1, 0 }, { 1, 7, 0, 2, 0 }, { 1, 8, 0, 3, 0 }, { 1, 9, 0, 4, 0 }, { 1, 10, 0, 5, 0 },
		{ 1, 5, 1, 0, 0 }, { 1, 6, 1, 1, 0 }, { 1, 7, 1, 2, 0 }, { 1, 8, 1, 3, 0 }, { 1, 9, 1, 4, 0 }, { 1, 10, 1, 5, 0 },
		{ 3, 25, 0, 0, 0 }, { 3, 25, 0, 1, 0 }, { 3, 25, 0, 2, 0 }, { 3, 25, 0, 3, 0 }, { 3, 25, 0, 4, 0 }, { 3, 25, 0, 5, 0 },
		{ 3, 21, 0, 6, 0 }, { 3, 38, 0, 6, 1 }, { 3, 39, 0, 6, 2 }, { 3, 22, 0, 7, 0 }, { 3, 42, 0, 8, 0 },
		{ 3, 25, 1, 0, 0 }, { 3, 25, 1, 1, 0 }, { 3, 25, 1, 2, 0 }, { 3, 25, 1, 3, 0 }, { 3, 25, 1, 4, 0 }, { 3, 25, 1, 5, 0 },
		{ 3, 21, 1, 6, 0 }, { 3, 38, 1, 6, 1 }, { 3, 39, 1, 6, 2 }, { 3, 22, 1, 7, 0 }, { 3, 42, 1, 8, 0 },
		{ 4, 40, 0, 0, 0 }, { 4, 41, 0, 0, 1 }, { 4, 40, 0, 1, 0 }, { 4, 41, 0, 1, 1 }, { 4, 40, 0, 2, 0 }, { 4, 41, 0, 2, 1 },
		{ 4, 40, 0, 3, 0 }, { 4, 41, 0, 3, 1 }, { 4, 40, 0, 4, 0 }, { 4, 41, 0, 4, 1 }, { 4, 40, 0, 5, 0 }, { 4, 41, 0, 5, 1 },
		{ 4, 40, 1, 0, 0 }, { 4, 41, 1, 0, 1 }, { 4, 40, 1, 1, 0 }, { 4, 41, 1, 1, 1 }, { 4, 40, 1, 2, 0 }, { 4, 41, 1, 2, 1 },
		{ 4, 40, 1, 3, 0 }, { 4, 41, 1, 3, 1 }, { 4, 40, 1, 4, 0 }, { 4, 41, 1, 4, 1 }, { 4, 40, 1, 5, 0 }, { 4, 41, 1, 5, 1 },
	} ;
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( ( w = Pull_work( 0, 3, 0 ) ) == 0 ) return ;
		w->work_func = opt_key_obj_main ;
		w->obj_flag = OBJ_POS | OBJ_FADE ;
		w->disp_flag = 0 ;
		w->rate_x = i ;
		MENU_WK( w )->no = i ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->type = 0 ;
		w->pos = menu_vec_tbl[0] ;
		w->rot = menu_vec_tbl[1] ;
		w->col = menu_col_tbl[1] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
	}
	for( i = 0 ; i < sizeof( key_obj_tbl ) / sizeof( key_obj_tbl[0] ) ; i ++ ){
		if( ( w = Pull_work( 0, 3, 0 ) ) == 0 ) return ;
		w->work_func = opt_key_obj_main ;
		w->obj_flag = OBJ_POS | OBJ_FADE ;
		w->disp_flag = 0 ;
		w->rate_x = key_obj_tbl[i].model ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->type = key_obj_tbl[i].kind ;
		MENU_WK( w )->no = key_obj_tbl[i].side ;
		MENU_WK( w )->sub = key_obj_tbl[i].row ;
		MENU_WK( w )->item = key_obj_tbl[i].no ;
		w->pos = menu_vec_tbl[0] ;
		w->rot = menu_vec_tbl[1] ;
		w->col = menu_col_tbl[5] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
	}
	option_bg_set( 44 ) ;
}
