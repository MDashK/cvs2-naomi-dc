/* The options' page of each side's settings: ten choices, a pair for each of five settings, then
   the defaults and leave; its works, run by opt_side_obj_main. */
#include "dc.h"
#include "scr.h"
#include "player.h"
#include "key.h"

void opt_side( void ) ;
static void opt_side_set( void ) ;
static void opt_side_val_set( void ) ;
static Sint8 opt_side_no_46( Sint8 val ) ;
static Sint8 opt_side_no_4a( Sint8 val ) ;
static Sint8 opt_side_no_44( Sint8 val ) ;
static void opt_side_obj_main( PLAYER_WORK *w ) ;
static void opt_side_obj_0( PLAYER_WORK *w ) ;
static void opt_side_obj_1( PLAYER_WORK *w ) ;
static void opt_side_obj_2( PLAYER_WORK *w ) ;
static void opt_side_obj_3( PLAYER_WORK *w ) ;
static void opt_side_obj_4_disp( PLAYER_WORK *w ) ;
static void opt_side_obj_4( PLAYER_WORK *w ) ;
static void opt_side_obj_5_pos( PLAYER_WORK *w ) ;
static void opt_side_obj_5( PLAYER_WORK *w ) ;
static void opt_side_obj_set( void ) ;

/* each choice's count */
static Sint8 opt_side_max[12] = { 3, 3, 5, 5, 4, 4, 3, 3, 2, 2, 1, 1 } ;

static Sint8 opt_side_w[10] ;	/* the settings as edited: each one's choice */

void opt_side( void )
{
	Uint16 sw ;

	switch( Sys->routine_3 ){
	case 0:
		Sys->routine_3 ++ ;
		opt_scene_init() ;
		scene_file_set( SCENE_OPT_SIDE ) ;
		scene_file_set( SCENE_COMMON ) ;
		break ;
	case 1:
		if( load_ck() ) return ;
		Sys->routine_3 ++ ;
		Sys->timer4 = 20 ;
		Sys->timer3 = 0 ;
		Sys->timer1 = 0 ;
		opt_disp_set() ;
		opt_side_obj_set() ;
		opt_side_w[0] = opt_side_no_44( option_w.vital_mode_1p ) ;
		opt_side_w[1] = opt_side_no_44( option_w.vital_mode_2p ) ;
		opt_side_w[2] = opt_side_no_46( option_w.dummy_guard_1p ) ;
		opt_side_w[3] = opt_side_no_46( option_w.dummy_guard_2p ) ;
		opt_side_w[4] = option_w.gauge_mode_1p ;
		opt_side_w[5] = option_w.gauge_mode_2p ;
		opt_side_w[6] = opt_side_no_4a( option_w.guard_gauge_mode_1p ) ;
		opt_side_w[7] = opt_side_no_4a( option_w.guard_gauge_mode_2p ) ;
		opt_side_w[8] = option_w.same_char ;
		opt_side_w[9] = option_w.no_disp_flag ;
		fade_set( -1, Sys->timer4, 0 ) ;
		break ;
	case 2:
		Sys->timer4 -- ;
		if( Sys->timer4 > 0 ) break ;
		Sys->routine_3 ++ ;
		break ;
	case 3:
		if( menu_decide() ){
			if( Sys->timer2 == 11 ){
				menu_se_decide( 0 ) ;
				opt_side_set() ;
				Sys->routine_3 = 4 ;
				break ;
			}
			if( Sys->timer2 == 10 ){
				menu_se_decide( 0 ) ;
				opt_side_w[0] = option_def.vital_mode_1p ;
				opt_side_w[1] = option_def.vital_mode_2p ;
				opt_side_w[2] = option_def.dummy_guard_1p ;
				opt_side_w[3] = option_def.dummy_guard_2p ;
				opt_side_w[4] = option_def.gauge_mode_1p ;
				opt_side_w[5] = option_def.gauge_mode_2p ;
				opt_side_w[6] = option_def.guard_gauge_mode_1p ;
				opt_side_w[7] = option_def.guard_gauge_mode_2p ;
				opt_side_w[8] = option_def.same_char ;
				opt_side_w[9] = option_def.no_disp_flag ;
				opt_side_set() ;
				break ;
			}
		}
		if( !Sys->timer0 ){
			if( menu_cancel() ){
				if( Sys->timer2 != 11 ){
					Sys->timer0 = 8 ;
					menu_se_cancel( 0 ) ;
					Sys->timer2 = 11 ;
					break ;
				}
			}
			sw = menu_sw() ;
			if( sw & ( KEY_UP | KEY_DOWN ) ){
				Sys->timer0 = 8 ;
				menu_se_cursor( 0 ) ;
				if( sw & KEY_UP ) Sys->timer2 -- ;
				if( sw & KEY_DOWN ) Sys->timer2 ++ ;
				Sys->timer2 = ( Sys->timer2 + 12 ) % 12 ;
			} else if( Sys->timer2 < 10 ){
				if( sw & ( KEY_LEFT | KEY_RIGHT ) ){
					menu_se_chg( 0 ) ;
					if( sw & KEY_LEFT ){
						Sys->timer1 = 1 ;
						opt_side_w[Sys->timer2] -- ;
					} else if( sw & KEY_RIGHT ){
						Sys->timer1 = 2 ;
						opt_side_w[Sys->timer2] ++ ;
					}
					opt_side_w[Sys->timer2] = ( opt_side_w[Sys->timer2] + opt_side_max[Sys->timer2] ) % opt_side_max[Sys->timer2] ;
					opt_side_set() ;
				} else Sys->timer1 = 0 ;
			}
		} else Sys->timer0 -- ;
		break ;
	case 4:
		Sys->routine_3 ++ ;
		Sys->timer4 = 21 ;
		fade_set( -1, 20, 1 ) ;
		opt_side_set() ;
		break ;
	case 5:
		Sys->timer4 -- ;
		if( Sys->timer4 > 0 ) break ;
		opt_return() ;
		break ;
	}
}

/* the choices kept in option_w, as the settings' own values */
static void opt_side_set( void )
{
	option_w.vital_mode_1p = opt_side_w[0] ;
	option_w.vital_mode_2p = opt_side_w[1] ;
	option_w.dummy_guard_1p = opt_side_w[2] ;
	option_w.dummy_guard_2p = opt_side_w[3] ;
	option_w.gauge_mode_1p = opt_side_w[4] ;
	option_w.gauge_mode_2p = opt_side_w[5] ;
	option_w.guard_gauge_mode_1p = opt_side_w[6] ;
	option_w.guard_gauge_mode_2p = opt_side_w[7] ;
	option_w.same_char = opt_side_w[8] ;
	option_w.no_disp_flag = opt_side_w[9] ;
	opt_side_val_set() ;
}

/* a choice in option_w as the setting's value */
static void opt_side_val_set( void )
{
	static Sint8 val_46[5] = { 0, 1, 4, 6, 13 } ;
	static Sint8 val_44[3] = { 0, 2, 3 } ;
	static Sint8 val_4a[3] = { 0, 2, 3 } ;

	option_w.dummy_guard_1p = val_46[option_w.dummy_guard_1p] ;
	option_w.dummy_guard_2p = val_46[option_w.dummy_guard_2p] ;
	option_w.vital_mode_1p = val_44[option_w.vital_mode_1p] ;
	option_w.vital_mode_2p = val_44[option_w.vital_mode_2p] ;
	option_w.guard_gauge_mode_1p = val_4a[option_w.guard_gauge_mode_1p] ;
	option_w.guard_gauge_mode_2p = val_4a[option_w.guard_gauge_mode_2p] ;
}

/* a setting's value as its choice */
static Sint8 opt_side_no_46( Sint8 val )
{
	switch( val ){
	case 0:
		val = 0 ;
		break ;
	case 1:
		val = 1 ;
		break ;
	case 4:
		val = 2 ;
		break ;
	case 6:
		val = 3 ;
		break ;
	case 13:
		val = 4 ;
		break ;
	}
	return val ;
}

static Sint8 opt_side_no_4a( Sint8 val )
{
	switch( val ){
	case 0:
		val = 0 ;
		break ;
	case 2:
		val = 1 ;
		break ;
	case 3:
		val = 2 ;
		break ;
	}
	return val ;
}

static Sint8 opt_side_no_44( Sint8 val )
{
	switch( val ){
	case 0:
		val = 0 ;
		break ;
	case 2:
		val = 1 ;
		break ;
	case 3:
		val = 2 ;
		break ;
	}
	return val ;
}

static void opt_side_obj_main( PLAYER_WORK *w )
{
	static void ( *opt_side_obj_jmp[] )( PLAYER_WORK *w ) = {
		opt_side_obj_0, opt_side_obj_1, opt_side_obj_2, opt_side_obj_3, opt_side_obj_4, opt_side_obj_5,
	} ;

	opt_side_obj_jmp[MENU_WK( w )->type]( w ) ;
}

/* the panel */
static void opt_side_obj_0( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
	case 1:
		opt_obj_end_ck( w ) ;
		break ;
	case 99:
		work_free( w ) ;
		break ;
	}
}

/* the cursor: it moves to its row after six frames */
static void opt_side_obj_1( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		MENU_WK( w )->no = Sys->timer2 ;
		w->pos.y = -( Sys->timer2 * 80.2f ) ;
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
		w->pos.y = -( Sys->timer2 * 80.2f ) ;
		break ;
	case 99:
		work_free( w ) ;
		break ;
	}
}

/* the cursor's mark: it turns in to its row, then spins there */
static void opt_side_obj_2( PLAYER_WORK *w )
{
	static Float pos_y[12] = {
		411.0f, 338.0f, 263.0f, 184.0f, 110.0f, 32.0f, -42.0f, -116.0f, -197.0f, -272.0f, -346.0f, -423.0f,
	} ;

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
		w->spd.x = -750.0f ;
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
			w->pos.x = -750.0f ;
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
		work_free( w ) ;
		break ;
	}
}

/* a setting's name, lit while the cursor is on it */
static void opt_side_obj_3( PLAYER_WORK *w )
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
		work_free( w ) ;
		break ;
	}
}

/* a setting's choice: its model and colour */
static void opt_side_obj_4_disp( PLAYER_WORK *w )
{
	static Sint8 opt_side_model[10][5] = {
		{ 17, 18, 19, 0, 0 }, { 17, 18, 19, 0, 0 }, { 17, 20, 28, 29, 30 }, { 17, 20, 28, 29, 30 },
		{ 17, 21, 18, 22, 0 }, { 17, 21, 18, 22, 0 }, { 17, 19, 31, 0, 0 }, { 17, 19, 31, 0, 0 },
		{ 23, 24, 0, 0, 0 }, { 24, 23, 0, 0, 0 },
	} ;

	if( MENU_WK( w )->item == Sys->timer2 ) w->col = menu_col_tbl[6] ;
	else w->col = menu_col_tbl[8] ;
	w->rate_x = opt_side_model[MENU_WK( w )->item][opt_side_w[MENU_WK( w )->no]] ;
	w->obj_no = w->rate_x ;
	w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
}

/* a setting's choice, on its row */
static void opt_side_obj_4( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		MENU_WK( w )->sub = Sys->timer2 ;
		w->routine_1 = 0 ;
		w->pos.y = -( MENU_WK( w )->no * 80 ) ;
	case 1:
		if( opt_obj_end_ck( w ) ) break ;
		if( MENU_WK( w )->sub != ( Uint8 )Sys->timer2 ){
			w->routine_0 ++ ;
			w->timer0 = 6 ;
			MENU_WK( w )->sub = Sys->timer2 ;
			break ;
		}
		opt_side_obj_4_disp( w ) ;
		break ;
	case 2:
		if( opt_obj_end_ck( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 > 0 ) break ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		opt_side_obj_4_disp( w ) ;
		break ;
	case 99:
		work_free( w ) ;
		break ;
	}
}

/* an arrow: beside the cursor, while it is on the settings */
static void opt_side_obj_5_pos( PLAYER_WORK *w )
{
	PLAYER_WORK *cur_w ;
	Float row ;	/* the cursor's row, 0 to 10 */

	cur_w = w->master_w ;
	if( cur_w->pos.y <= -802.0f ) w->disp_flag = 0 ;
	else {
		w->disp_flag = 1 ;
		row = cur_w->pos.y / -80.2f ;
		w->pos.y = -( row * 80.0f ) ;
		w->pos.x = 0.0f ;
	}
}

/* the arrows: one lit for six frames as its way is pressed */
static void opt_side_obj_5( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->timer0 = 0 ;
	case 1:
		if( opt_obj_end_ck( w ) ) break ;
		switch( Sys->timer1 ){
		case 1:
			if( !MENU_WK( w )->item ) w->timer0 = 6 ;
			break ;
		case 2:
			if( MENU_WK( w )->item ) w->timer0 = 6 ;
			break ;
		}
		if( w->timer0 ){
			w->timer0 -- ;
			w->col = menu_col_tbl[6] ;
		} else w->col = menu_col_tbl[10] ;
		opt_side_obj_5_pos( w ) ;
		break ;
	case 99:
		work_free( w ) ;
		break ;
	}
}

static void opt_side_obj_set( void )
{
	/* the model, the kind and the colour */
	static struct {
		Sint32	model;
		Sint8	kind;
		Sint8	col;
	} side_tbl[2] = { { 1, 2, 2 }, { 0, 1, 1 } } ;
	/* the names: the model and the row */
	static struct {
		Sint32	model;
		Sint8	no;
	} side_name_tbl[12] = {
		{ 5, 0 }, { 6, 1 }, { 7, 2 }, { 8, 3 }, { 9, 4 }, { 10, 5 }, { 11, 6 }, { 12, 7 }, { 13, 8 },
		{ 14, 9 }, { 15, 10 }, { 16, 11 },
	} ;
	/* the choices: the model and the row */
	static struct {
		Sint32	model;
		Sint8	no;
	} side_val_tbl[10] = {
		{ 17, 0 }, { 17, 1 }, { 17, 2 }, { 17, 3 }, { 17, 4 }, { 17, 5 }, { 17, 6 }, { 17, 7 }, { 23, 8 },
		{ 24, 9 },
	} ;
	PLAYER_WORK *w, *cur_w ;
	int i ;
	int j ;

	for( i = 0 ; i < sizeof( side_tbl ) / sizeof( side_tbl[0] ) ; i ++ ){
		if( ( cur_w = work_get( 0, 3, 0 ) ) == 0 ) return ;
		cur_w->work_func = opt_side_obj_main ;
		cur_w->obj_flag = OBJ_POS ;
		cur_w->disp_flag = 0 ;
		cur_w->rate_x = side_tbl[i].model ;
		cur_w->obj_no = cur_w->rate_x ;
		cur_w->obj = scene_head->obj[( Sint16 )cur_w->rate_x] ;
		MENU_WK( cur_w )->type = side_tbl[i].kind ;
		cur_w->pos = menu_vec_tbl[0] ;
		cur_w->rot = menu_vec_tbl[1] ;
		cur_w->col = menu_col_tbl[side_tbl[i].col] ;
		if( cur_w->col.r != 1.0f || cur_w->col.g != 1.0f || cur_w->col.b != 1.0f ) cur_w->obj_flag |= OBJ_FADE ;
		if( cur_w->col.a != 1.0f ) cur_w->obj_flag |= OBJ_TRNSL ;
		cur_w->timer0 = 0 ;
		cur_w->timer1 = 0 ;
		MENU_WK( cur_w )->item = 0 ;
	}
	for( i = 0 ; i < sizeof( side_name_tbl ) / sizeof( side_name_tbl[0] ) ; i ++ ){
		if( ( w = work_get( 0, 3, 0 ) ) == 0 ) return ;
		w->work_func = opt_side_obj_main ;
		w->obj_flag = OBJ_POS | OBJ_FADE ;
		w->disp_flag = 0 ;
		w->rate_x = side_name_tbl[i].model ;
		MENU_WK( w )->item = side_name_tbl[i].no ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->type = 3 ;
		w->pos = menu_vec_tbl[0] ;
		w->rot = menu_vec_tbl[1] ;
		if( MENU_WK( w )->item == 0 ) w->col = menu_col_tbl[7] ;
		else w->col = menu_col_tbl[5] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
	}
	for( i = 0 ; i < sizeof( side_val_tbl ) / sizeof( side_val_tbl[0] ) ; i ++ ){
		if( ( w = work_get( 0, 3, 0 ) ) == 0 ) return ;
		w->work_func = opt_side_obj_main ;
		w->obj_flag = OBJ_POS | OBJ_FADE ;
		w->disp_flag = 0 ;
		w->rate_x = side_val_tbl[i].model ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->item = side_val_tbl[i].no ;
		MENU_WK( w )->type = 4 ;
		MENU_WK( w )->no = i ;
		w->pos = menu_vec_tbl[0] ;
		w->rot = menu_vec_tbl[1] ;
		if( MENU_WK( w )->item == 0 ) w->col = menu_col_tbl[7] ;
		else w->col = menu_col_tbl[5] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
	}
	for( j = 0 ; j < 2 ; j ++ ){
		if( ( w = work_get( 0, 3, 0 ) ) == 0 ) return ;
		w->work_func = opt_side_obj_main ;
		w->obj_flag = OBJ_POS | OBJ_FADE ;
		w->disp_flag = 0 ;
		w->rate_x = j + 25 ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->type = 5 ;
		MENU_WK( w )->item = j ;
		w->pos = menu_vec_tbl[0] ;
		w->rot = menu_vec_tbl[1] ;
		w->col = menu_col_tbl[7] ;
		w->master_w = cur_w ;
	}
	opt_panel_set( 27 ) ;
}
