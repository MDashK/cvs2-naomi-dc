/* The home menus' helpers: whether the options were changed, the yes and no choice, a line of
   text in a colour, and the works that blink or slide away and come back. */
#include "dc.h"
#include "scr.h"
#include "player.h"
#include "font.h"

static char *yes_no_str[2] = { "YES", " NO" } ;

/* 1 if the options are not as they were when the menu opened */
int opt_chg_ck( void )
{
	if( opt_old_w.difficulty != option_w.difficulty ) return 1 ;
	if( opt_old_w.round_time_no != option_w.round_time_no ) return 1 ;
	if( opt_old_w.damage_level != option_w.damage_level ) return 1 ;
	if( opt_old_w.game_speed != option_w.game_speed ) return 1 ;
	if( opt_old_w.unk_04 != option_w.unk_04 ) return 1 ;
	if( opt_old_w.stereo != option_w.stereo ) return 1 ;
	if( opt_old_w.auto_save != option_w.auto_save ) return 1 ;
	if( opt_old_w.vib_bit != option_w.vib_bit ) return 1 ;
	if( opt_old_w.home_select != option_w.home_select ) return 1 ;
	if( opt_old_w.cont_select != option_w.cont_select ) return 1 ;
	if( opt_old_w.edit_groove_flag != option_w.edit_groove_flag ) return 1 ;
	if( opt_old_w.bgm_flag != option_w.bgm_flag ) return 1 ;
	if( opt_old_w.se_flag != option_w.se_flag ) return 1 ;
	if( opt_old_w.adjust_x != option_w.adjust_x ) return 1 ;
	if( opt_old_w.adjust_y != option_w.adjust_y ) return 1 ;
	if( opt_old_w.arcade_round != option_w.arcade_round ) return 1 ;
	if( opt_old_w.vs_round != option_w.vs_round ) return 1 ;
	if( opt_old_w.vs_cpu_1p != option_w.vs_cpu_1p ) return 1 ;
	if( opt_old_w.vs_cpu_2p != option_w.vs_cpu_2p ) return 1 ;
	if( opt_old_w.vital_mode_1p != option_w.vital_mode_1p ) return 1 ;
	if( opt_old_w.vital_mode_2p != option_w.vital_mode_2p ) return 1 ;
	if( opt_old_w.dummy_guard_1p != option_w.dummy_guard_1p ) return 1 ;
	if( opt_old_w.dummy_guard_2p != option_w.dummy_guard_2p ) return 1 ;
	if( opt_old_w.gauge_mode_1p != option_w.gauge_mode_1p ) return 1 ;
	if( opt_old_w.gauge_mode_2p != option_w.gauge_mode_2p ) return 1 ;
	if( opt_old_w.guard_gauge_mode_1p != option_w.guard_gauge_mode_1p ) return 1 ;
	if( opt_old_w.guard_gauge_mode_2p != option_w.guard_gauge_mode_2p ) return 1 ;
	if( opt_old_w.same_char != option_w.same_char ) return 1 ;
	if( opt_old_w.no_disp_flag != option_w.no_disp_flag ) return 1 ;
	if( opt_chg_flag ) return 1 ;
	if( opt_old_w.key_config[0].key[0] != option_w.key_config[0].key[0] ) return 1 ;
	if( opt_old_w.key_config[0].key[1] != option_w.key_config[0].key[1] ) return 1 ;
	if( opt_old_w.key_config[0].key[2] != option_w.key_config[0].key[2] ) return 1 ;
	if( opt_old_w.key_config[0].key[3] != option_w.key_config[0].key[3] ) return 1 ;
	if( opt_old_w.key_config[0].key[4] != option_w.key_config[0].key[4] ) return 1 ;
	if( opt_old_w.key_config[0].key[5] != option_w.key_config[0].key[5] ) return 1 ;
	if( opt_old_w.key_config[0].key[6] != option_w.key_config[0].key[6] ) return 1 ;
	if( opt_old_w.key_config[0].key[7] != option_w.key_config[0].key[7] ) return 1 ;
	if( opt_old_w.key_config[1].key[0] != option_w.key_config[1].key[0] ) return 1 ;
	if( opt_old_w.key_config[1].key[1] != option_w.key_config[1].key[1] ) return 1 ;
	if( opt_old_w.key_config[1].key[2] != option_w.key_config[1].key[2] ) return 1 ;
	if( opt_old_w.key_config[1].key[3] != option_w.key_config[1].key[3] ) return 1 ;
	if( opt_old_w.key_config[1].key[4] != option_w.key_config[1].key[4] ) return 1 ;
	if( opt_old_w.key_config[1].key[5] != option_w.key_config[1].key[5] ) return 1 ;
	if( opt_old_w.key_config[1].key[6] != option_w.key_config[1].key[6] ) return 1 ;
	if( opt_old_w.key_config[1].key[7] != option_w.key_config[1].key[7] ) return 1 ;
	return 0 ;
}

/* the yes and no choice drawn at y, no the one chosen (0 yes) */
void yes_no_disp( Sint8 no, int y )
{
	int col[2] = { 17, 17 } ;

	if( no ) col[0] = 20 ;
	else col[1] = 20 ;
	STrPrint( 0x13b, y, 16, "/" ) ;
	STrPrint( 0x10e, y, col[0], yes_no_str[0] ) ;
	STrPrint( 0x14a, y, col[1], yes_no_str[1] ) ;
}

/* and at x and y */
void yes_no_disp_xy( Sint8 no, int x, int y )
{
	int col[2] = { 17, 17 } ;

	if( no ) col[0] = 20 ;
	else col[1] = 20 ;
	STrPrint( x, y, col[0], yes_no_str[0] ) ;
	STrPrint( x + 40, y, 16, "/" ) ;
	STrPrint( x + 60, y, col[1], yes_no_str[1] ) ;
}

/* the options kept as the menu opens */
void opt_old_set( void )
{
	opt_old_w = option_w ;
	opt_chg_flag = 0 ;
}

/* a line of text in a colour */
void font_col_print( Float x, Float y, Uint32 col, char *str )
{
	font_col_set( col ) ;
	font_print( x, y, 11.91f, str ) ;
}

/* the choice under the cursor: its colour pulses */
void obj_col_blink( PLAYER_WORK *w )
{
	switch( w->routine_1 ){
	case 0:
		w->routine_1 ++ ;
		w->col = menu_col_tbl[6] ;
		w->timer1 = 0 ;
	case 1:
		w->timer1 ++ ;
		if( w->timer1 >= 30 ) w->timer1 = 0 ;
		w->col.r = menu_col_tbl[6].r * nlSin( DEG_ANG( w->timer1 * 6.0f ) ) ;
		w->col.g = menu_col_tbl[6].g * nlSin( DEG_ANG( w->timer1 * 6.0f ) ) ;
		w->col.b = menu_col_tbl[6].b * nlSin( DEG_ANG( w->timer1 * 6.0f ) ) ;
		break ;
	}
}

/* a work that slides up or down from spd as it fades, again and again until routine_3 is set */
void obj_slide_y( PLAYER_WORK *w, Sint8 dir )
{
	switch( w->routine_1 ){
	case 0:
		if( w->routine_3 ){
			w->disp_flag = 0 ;
			break ;
		}
		w->routine_1 ++ ;
	case 1:
		w->routine_1 ++ ;
		w->timer0 = 40 ;
		w->disp_flag = 1 ;
		w->obj_flag |= OBJ_TRNSL ;
		w->col.a = 1.0f ;
		w->acc.y = 3.0f / w->timer0 ;
		w->acc.z = 1.0f / w->timer0 ;
	case 2:
		w->timer0 -- ;
		if( w->timer0 == 0 ){
			if( w->routine_3 ) w->routine_1 ++ ;
			else {
				w->timer0 = 40 ;
				w->pos.y = w->spd.y ;
				w->col.a = 1.0f ;
			}
		}
		if( dir ) w->pos.y = w->pos.y - w->acc.y ;
		else w->pos.y = w->pos.y + w->acc.y ;
		w->col.a = w->col.a - w->acc.z ;
		break ;
	case 3:
		if( !w->routine_3 ) w->routine_1 = 1 ;
		else w->disp_flag = 0 ;
		w->pos.y = w->spd.y ;
		break ;
	}
}

/* and left or right */
void obj_slide_x( PLAYER_WORK *w, Sint8 dir )
{
	switch( w->routine_1 ){
	case 0:
		if( w->routine_3 ){
			w->disp_flag = 0 ;
			break ;
		}
		w->routine_1 ++ ;
	case 1:
		w->routine_1 ++ ;
		w->timer0 = 40 ;
		w->disp_flag = 1 ;
		w->obj_flag |= OBJ_TRNSL ;
		w->col.a = 1.0f ;
		w->acc.x = 3.0f / w->timer0 ;
		w->acc.z = 1.0f / w->timer0 ;
	case 2:
		w->timer0 -- ;
		if( w->timer0 == 0 ){
			if( w->routine_3 ) w->routine_1 ++ ;
			else {
				w->timer0 = 40 ;
				w->pos.x = w->spd.x ;
				w->col.a = 1.0f ;
			}
		}
		if( !dir ) w->pos.x = w->pos.x - w->acc.x ;
		else w->pos.x = w->pos.x + w->acc.x ;
		w->col.a = w->col.a - w->acc.z ;
		break ;
	case 3:
		if( !w->routine_3 ) w->routine_1 = 1 ;
		else w->disp_flag = 0 ;
		w->pos.x = w->spd.x ;
		break ;
	}
}
