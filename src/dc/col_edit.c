/* The home game's colour edit: a character chosen, its colours changed line by line and its edit named
   and saved, with the menu's pieces. */
#include "dc.h"
#include "scr.h"
#include "player.h"

/* the edit's work */
typedef struct CE_WORK {
	Sint8	x;		/* 000: the menu's cursor, across */
	Sint8	y;		/* 001: and down */
	Sint8	item;		/* 002: the choice under it */
	Sint8	cursor;		/* 003: the name's letter edited */
	Sint8	pal_no;		/* 004: the palette's colour edited, 1 to 15 */
	Sint8	pl_color;	/* 005: the set of colours edited, 0 to 7, the fighter's pl_color */
	Sint8	rgb;		/* 006: the part of the colour changed: 0 red, 1 green, 2 blue */
	Sint8	rgb_mode;	/* 007: what is being changed: 0 nothing, 1 that part, 2 all three (both buttons held) */
	Sint8	copy_no;	/* 008: the palette's colour marked to be copied, 0 none */
	Sint8	flag;		/* 009: 2 the name was changed */
	Sint8	saved;		/* 00a: 1 once a save has gone through: its message shown as the edit closes */
	Sint8	opened;		/* 00b: 1 this save opened the character's extra colours */
	Sint8	side;		/* 00c: the side editing */
	Sint8	pl_type;	/* 00d: its character */
	Sint8	card_on;	/* 00e: 1 while the memory card's screen is up, drawn in place of the edit */
	Sint8	yes;		/* 00f: the save's choice, 1 yes; the copy tools' character */
	Sint8	name[8];	/* 010: the edit's name */
	Sint8	tool;		/* 018: the tool chosen, 8 leave */
	Sint8	add_r;		/* 019: the brightness tool's step in red, -31 to 31 (ce_col_bright) */
	Sint8	add_g;		/* 01a: in green */
	Sint8	add_b;		/* 01b: in blue */
	Sint16	tool_mask;	/* 01c: the colours the tools change, a bit each; 0 all */
	Sint8	flag_keep;	/* 01e: flag as the tools started, for taking their change back */
} CE_WORK;

/* a piece of the edit's screen */
typedef struct CE_OBJ {
	Sint16	model;		/* 000: its model, -1 the end */
	Sint8	no;		/* 002: which of its kind (sub_no) */
	Sint8	kind;		/* 003: its routine (type) */
} CE_OBJ;

extern int sw_decide_ck( Sint8 side ) ;	/* the side pressed its decide button */
extern int sw_cancel_ck( Sint8 side ) ;	/* or its cancel button */
extern int EasySelectMainMove( void ) ;	/* the home modes' select: 1 once a character is chosen */
extern void home_menu_return( void ) ;
extern void sel_item00_set( void ) ;	/* the select's background */
extern Sint8 name_char_next( int down, Sint8 c ) ;
extern void EditNameSlangCheck( Sint8 *code, Sint8 chr ) ;

extern const Sint8 pl_name_code[PL_MAX][8] ;	/* and the names they start with */
extern void name_char_decode( Uint8 c, char *str ) ;
extern unsigned long strlen( const char *s ) ;
extern int sprintf( char *s, const char *format, ... ) ;
extern void win_box_disp( NLVERTEX01 *vt ) ;	/* a box from corner vt[0] to vt[1], in vt[0]'s colour */
extern void *memcpy( void *s1, const void *s2, unsigned long n ) ;

void col_edit( void ) ;
static void color_edit_mode_main( void ) ;
static void ce_work_init( void ) ;
static void cs_c_edit_00( void ) ;
static void cs_c_edit_01( void ) ;
static void cs_c_edit_02( void ) ;
static void cs_c_edit_03( void ) ;
static void cs_c_edit_04( void ) ;
static void cs_c_edit_05( void ) ;
static void cs_c_edit_06( void ) ;
static void cs_c_edit_07( void ) ;
static void cs_c_edit_xx( void ) ;
static void ce_menu( void ) ;
static void ce_name( void ) ;
static void ce_name_00( void ) ;
static void ce_name_01( void ) ;
static void ce_name_02( void ) ;
static void ce_pcng( void ) ;
static void ce_pcng_00( void ) ;
static void ce_pcng_01( void ) ;
static void ce_dcol( void ) ;
static void ce_reset_work( void ) ;
static void ce_card_save( void ) ;
static void ce_card_load( void ) ;
static void ce_ccng( void ) ;
static void ce_exit( void ) ;
static void cs_c_edit_plt_init( void ) ;
static void cs_c_edit_plt_save( void ) ;
static void cs_c_edit_plt_editinit( void ) ;
static void ce_col_mark( void ) ;
static void cs_c_edit_plt_defcol( void ) ;
static void ce_col_clear( void ) ;
static void cs_c_edit_plt_backup( void ) ;
static void cs_c_edit_plt_undo( void ) ;
static void ce_work_set( void ) ;
static void ce_obj_main( PLAYER_WORK *w ) ;
static void ce_work_mov00( PLAYER_WORK *w ) ;
static void ce_work_mov01( PLAYER_WORK *w ) ;
static void ce_obj_2( PLAYER_WORK *w ) ;
static void ce_work_mov02_00( PLAYER_WORK *w ) ;
static void ce_obj_2_1( PLAYER_WORK *w ) ;
static void ce_work_mov03( PLAYER_WORK *w ) ;
static void ce_work_mov03_00( PLAYER_WORK *w ) ;
static void ce_obj_3_1( PLAYER_WORK *w ) ;
static void ce_work_mov04( PLAYER_WORK *w ) ;
static void ce_obj_4_0( PLAYER_WORK *w ) ;
static void ce_obj_4_1( PLAYER_WORK *w ) ;
static void ce_work_mov05( PLAYER_WORK *w ) ;
static void ce_work_mov05_00( PLAYER_WORK *w ) ;
static void ce_work_mov05_01( PLAYER_WORK *w ) ;
static void ce_obj_6( PLAYER_WORK *w ) ;
static void ce_obj_6_0( PLAYER_WORK *w ) ;
static void ce_obj_6_1( PLAYER_WORK *w ) ;
static void ce_work_mov07( PLAYER_WORK *w ) ;
static void ce_work_mov08( PLAYER_WORK *w ) ;
static void ce_work_mov08_00( PLAYER_WORK *w ) ;
static void ce_work_mov08_01( PLAYER_WORK *w ) ;
static void ce_work_mov08_01_00( PLAYER_WORK *w ) ;
static void ce_work_mov08_01_01( PLAYER_WORK *w ) ;
static void ce_work_mov08_01_02( PLAYER_WORK *w ) ;
static void ce_work_mov09( PLAYER_WORK *w ) ;
static void ce_work_mov09_00( PLAYER_WORK *w ) ;
static void ce_work_mov09_01( PLAYER_WORK *w ) ;
static void ce_work_mov0a( PLAYER_WORK *w ) ;
static void ce_work_mov0b( PLAYER_WORK *w ) ;
static void ce_work_mov0c( PLAYER_WORK *w ) ;
static void ce_work_mov0d( PLAYER_WORK *w ) ;
static void edit_player( PLAYER_WORK *w ) ;
static Uint16 ce_col_gray( Uint16 c ) ;
static Uint16 ce_col_neg( Uint16 c ) ;
static void ce_name_init( void ) ;
static void ce_name_back( void ) ;
static void ce_name_keep( void ) ;
static void ce_name_reset( void ) ;
static void ce_name_disp( void ) ;
static void ce_col_open( void ) ;
static void ce_col_unopen( void ) ;
static void ce_msg( Sint8 no, int yesno ) ;
static void ce_yes_disp( Float y ) ;
static void ce_box( Float x, Float y, Float z, Float w, Float h, Uint32 col ) ;
static void ce_font_init( void ) ;
static void ce_tool_start( void ) ;
static void omake_select( void ) ;
static void ce_tool_end( void ) ;
static void ce_tool_set( void ) ;
static void omake_set00ini( void ) ;
static void omake_set05ini( void ) ;
static void omake_setxxini( void ) ;
static void ce_tool_run( void ) ;
static void omake_set00( void ) ;
static void omake_set01( void ) ;
static void omake_set02( void ) ;
static void omake_set03( void ) ;
static void omake_set04( void ) ;
static void omake_set05( void ) ;
static void omake_setxx( void ) ;
static void omake_set07( void ) ;
static Uint16 ce_col_bright( Uint16 c ) ;
static void omakeram_set( void ) ;
static void omake_window( void ) ;
static void ce_tool_disp_sub( Sint8 no, Float y ) ;
static void ce_tool_disp_0( Float y ) ;
static void omake_sub_mess02( Float y ) ;
static void omake_sub_mess04( Float y ) ;
static void omake_sub_mess05( Float y ) ;
static void ce_tool_disp_7( Float y ) ;


static CE_WORK ce_w ;
Sint8 unk_8C265854 ;	/* ReplayModeMain clears it as a replay is loaded */

static Uint8 ce_rgb_shift[] = { 10, 5, 0 } ;	/* where red, green and blue sit in a colour */
static VEC3 ce_pal_pos[16] = {	/* the line's 16 colours */
	{ -32.0f, -20.1f, -112.0f }, { -22.6f, -20.1f, -112.0f }, { -15.5f, -20.1f, -112.0f },
	{ -8.3f, -20.1f, -112.0f }, { -1.1f, -20.1f, -112.0f }, { 6.0f, -20.1f, -112.0f },
	{ 13.0f, -20.1f, -112.0f }, { 20.2f, -20.1f, -112.0f }, { 27.5f, -20.1f, -112.0f },
	{ 34.5f, -20.1f, -112.0f }, { 41.6f, -20.1f, -112.0f }, { 48.6f, -20.1f, -112.0f },
	{ 56.0f, -20.1f, -112.0f }, { 63.0f, -20.1f, -112.0f }, { 70.0f, -20.1f, -112.0f },
	{ 77.3f, -20.1f, -112.0f },
} ;
static VEC3 ce_num_pos[6] = {	/* the parts' numbers, two digits each */
	{ -90.7f, 55.0f, -111.8f }, { -86.7f, 55.0f, -111.8f }, { -79.45f, 55.0f, -111.8f },
	{ -75.45f, 55.0f, -111.8f }, { -68.5f, 55.0f, -111.8f }, { -64.5f, 55.0f, -111.8f },
} ;
static VEC3 ce_rgb_pos[3] = {	/* the red, green and blue bars */
	{ -89.5f, -20.0f, -112.6f }, { -78.0f, -20.0f, -112.6f }, { -67.0f, -20.0f, -112.6f },
} ;
static VEC3 ce_letter_pos[8] = {	/* the name's letters */
	{ -1.5f, -5.5f, -13.4f }, { -0.83f, -5.5f, -13.4f }, { -0.16f, -5.5f, -13.4f },
	{ 0.49f, -5.5f, -13.4f }, { 1.19f, -5.5f, -13.4f }, { 1.86f, -5.5f, -13.4f },
	{ 2.53f, -5.5f, -13.4f }, { 3.2f, -5.5f, -13.4f },
} ;
static VEC3 ce_sub_pos[8] = {	/* the screen's single pieces */
	{ 0.0f, -0.05f, -13.55f }, { 0.0f, 0.0f, -13.3f }, { 0.0f, 0.0f, -13.4f }, { 0.0f, 0.0f, -14.0f },
	{ 0.0f, 0.0f, -112.0f }, { 0.0f, 0.0f, -113.1f }, { 0.0f, 0.0f, -13.9f }, { 0.0f, 0.0f, -114.0f },
} ;
static VEC3 ce_bar_tbl[2] = {	/* a colour bar's scale, and its height for each step */
	{ 8.0f, 0.0f, 1.0f }, { 0.0f, 0.22f, 0.0f }
} ;
static CE_OBJ ce_obj_tbl[] = {	/* the pieces: their model, number and kind */
	{ 0, 0, 0 }, { 27, 0, 0 }, { 28, 0, 0 }, { 2, 15, 1 }, { 3, 14, 1 }, { 4, 13, 1 }, { 5, 12, 1 },
	{ 6, 11, 1 }, { 7, 10, 1 }, { 8, 9, 1 }, { 9, 8, 1 }, { 10, 7, 1 }, { 11, 6, 1 }, { 12, 5, 1 },
	{ 13, 4, 1 }, { 14, 3, 1 }, { 15, 2, 1 }, { 16, 1, 1 }, { 17, 0, 6 }, { 17, 1, 6 }, { 18, 0, 7 },
	{ 1, 1, 7 }, { 54, 2, 7 }, { 19, 0, 5 }, { 20, 1, 5 }, { 21, 2, 5 }, { 22, 0, 4 }, { 23, 1, 4 },
	{ 24, 2, 4 }, { 25, 0, 9 }, { 26, 1, 9 }, { 47, 0, 8 }, { 29, 1, 8 }, { 30, 2, 8 }, { 37, 0, 2 },
	{ 37, 1, 2 }, { 37, 2, 2 }, { 37, 3, 2 }, { 37, 4, 2 }, { 37, 5, 2 }, { 31, 2, 3 }, { 32, 3, 3 },
	{ 33, 6, 3 }, { 34, 4, 3 }, { 35, 5, 3 }, { 36, 7, 3 }, { 48, 18, 3 }, { 49, 19, 3 },
	{ 50, 22, 3 }, { 51, 20, 3 }, { 52, 21, 3 }, { 53, 23, 3 }, { 54, 0, 11 }, { 1, 1, 11 },
	{ 55, 0, 10 }, { 56, 1, 10 }, { 55, 2, 10 }, { 56, 3, 10 }, { 57, 0, 12 }, { 58, 1, 12 },
	{ 59, 1, 12 }, { 60, 1, 12 }, { 61, 2, 12 }, { 62, 3, 12 }, { 63, 4, 12 }, { 17, 1, 13 },
	{ 17, 2, 13 }, { 17, 3, 13 }, { 17, 4, 13 }, { 17, 5, 13 }, { 17, 6, 13 }, { 17, 7, 13 },
	{ 17, 8, 13 }, { 17, 9, 13 }, { 17, 10, 13 }, { 17, 11, 13 }, { 17, 12, 13 }, { 17, 13, 13 },
	{ 17, 14, 13 }, { 17, 15, 13 }, { -1, 0, 0 },
} ;

/****************************************************************/
/*			The colour edit, each frame							*/
/****************************************************************/
void col_edit( void )
{
	if( !Sys->timer2 ){
		Sys->timer2 ++ ;
		ce_w.saved = 0 ;
	} else color_edit_mode_main() ;
}

/* its steps, and the drawing */
static void color_edit_mode_main( void )
{
	static void ( *col_edit_jmp[] )( void ) = {
		cs_c_edit_xx, cs_c_edit_00, cs_c_edit_01, cs_c_edit_02, cs_c_edit_03, cs_c_edit_04, cs_c_edit_05, cs_c_edit_06, cs_c_edit_07,
	} ;

	int disp ;

	col_edit_jmp[Sys->routine_1]() ;
	if( Sys->routine_1 != 0 ){
		Work_move( 5 ) ;
		disp = ce_w.card_on ;
		if( disp == 1 ){
			Work_move( 3 ) ;
			SysTransSet( scene_disp_c ) ;
		} else if( !disp ){
			ce_name_disp() ;
			SysTransSet( scene_disp_e ) ;
		}
	}
}

/* the work set up for the character chosen */
static void ce_work_init( void )
{
	ce_w.x = 0 ;
	ce_w.y = 1 ;
	ce_w.item = 2 ;
	ce_w.cursor = 0 ;
	ce_w.pal_no = 1 ;
	ce_w.pl_color = 0 ;
	ce_w.rgb = 0 ;
	ce_w.rgb_mode = 0 ;
	ce_w.copy_no = 0 ;
	ce_w.flag = 0 ;
	ce_w.opened = 0 ;
	ce_w.card_on = 0 ;
	ce_w.yes = 0 ;
	cs_c_edit_plt_init() ;
	ce_name_init() ;
	ce_w.tool = 0 ;
	ce_w.tool_mask = 0 ;
	if( pl_work[ce_w.side].pl_color <= 7 ) ce_w.pl_color = pl_work[ce_w.side].pl_color ;
}

/* once loaded, the scene set up */
static void cs_c_edit_00( void )
{
	if( LoadBusyCheck() ) return ;
	Sys->routine_1 ++ ;
	Sys->routine_2 = 0 ;
	Sys->routine_3 = 0 ;
	Sys->timer0 = 0 ;
	Sys->timer1 = 0 ;
	Palette_Init() ;
	Texture_Init() ;
	Work_init_all() ;
	load_init() ;
	cam_init( 0 ) ;
	back_color_set( 0 ) ;
	fog_init( 0 ) ;
	light_set( 0 ) ;
	scene_file_set( SCENE_COL_EDIT ) ;
	scene_file_set( SCENE_COMMON ) ;
}

/* once loaded, the edit set up and faded in */
static void cs_c_edit_01( void )
{
	if( LoadBusyCheck() ) return ;
	Sys->routine_1 ++ ;
	Sys->timer0 = 32 ;
	ce_font_init() ;
	ce_work_init() ;
	sel_item00_set() ;
	ce_work_set() ;
	ce_col_mark() ;
	ce_col_clear() ;
	fade_set( -1, Sys->timer0, 0 ) ;
}

/* the fade in */
static void cs_c_edit_02( void )
{
	if( -- Sys->timer0 <= 0 ){
		Sys->routine_1 ++ ;
		Sys->timer0 = 0 ;
	}
}

/* the edit, by its page */
static void cs_c_edit_03( void )
{
	static void ( *ce_edit_jmp[] )( void ) = {
		ce_menu, ce_name, ce_pcng, ce_dcol, ce_card_save, ce_card_load, ce_ccng, ce_exit,
	} ;

	ce_edit_jmp[Sys->routine_2]() ;
}

/* the save's message shown, then the fade out */
static void cs_c_edit_04( void )
{
	if( ce_w.saved ){
		ce_msg( 3, 0 ) ;
		switch( Sys->routine_3 ){
		case 0:
			Sys->routine_3 ++ ;
			Sys->timer0 = 120 ;
			return ;
		case 1:
			if( sw_decide_ck( ce_w.side ) || sw_cancel_ck( ce_w.side ) ) Sys->timer0 = 1 ;
			if( -- Sys->timer0 > 0 ) return ;
			Sys->routine_3 = 0 ;
			break ;
		}
	}
	Sys->routine_1 ++ ;
	Sys->timer0 = 32 ;
	fade_set( -1, Sys->timer0, 1 ) ;
}

/* once faded out, back to the mode menu */
static void cs_c_edit_05( void )
{
	if( ce_w.saved ) ce_msg( 3, 0 ) ;
	if( fade_cnt() ) return ;
	Work_chain_init( 5 ) ;
	Sys->task_step = 0 ;
	Sys->timer2 = 0 ;
	Sys->routine_1 = 0 ;
	Sys->routine_2 = 0 ;
	Sys->routine_3 = 0 ;
	Sys->timer0 = 0 ;
	Sys->timer1 = 0 ;
	home_menu_return() ;
}

/* the fade out, to choose again */
static void cs_c_edit_06( void )
{
	Sys->routine_1 ++ ;
	Sys->timer0 = 32 ;
	fade_set( -1, Sys->timer0, 1 ) ;
}

/* once faded out, back to the select */
static void cs_c_edit_07( void )
{
	if( fade_cnt() ) return ;
	Work_chain_init( 5 ) ;
	Sys->routine_1 = 0 ;
	Sys->routine_2 = 0 ;
	Sys->routine_3 = 0 ;
	Sys->timer0 = 0 ;
	Sys->timer1 = 0 ;
}

/* the select, then the side that chose and its character */
static void cs_c_edit_xx( void )
{
	if( !EasySelectMainMove() ) return ;
	Sys->routine_1 ++ ;
	if( Sys->pause_side & 1 ) ce_w.side = 0 ;
	else if( Sys->pause_side & 2 ) ce_w.side = 1 ;
	Sys->pic_no = pl_work[ce_w.side].pl_type ;
	edit_no = ce_w.pl_type = pl_work[ce_w.side].pl_type ;
}

/* the menu: the cursor moved over its grid, a choice made, or leave */
static void ce_menu( void )
{
	static Sint8 ce_menu_tbl[4][3] = { { 1, 1, 1 }, { 2, 3, 3 }, { 6, 4, 5 }, { 7, 7, 7 } } ;
	static Sint8 ce_menu_w[4] = { 3, 2, 3, 3 } ;
	Uint16 sw ;
	Sint8 old ;

	sw = menu_sw() ;
	if( !sw ) return ;
	old = ce_menu_tbl[ce_w.y][ce_w.x] ;
	if( sw & KEY_LEFT ) ce_w.x = ( ce_w.x + ce_menu_w[ce_w.y] - 1 ) % ce_menu_w[ce_w.y] ;
	else if( sw & KEY_RIGHT ) ce_w.x = ( ce_w.x + 1 ) % ce_menu_w[ce_w.y] ;
	if( sw & KEY_UP ) ce_w.y = ( ce_w.y + 3 ) % 4 ;
	else if( sw & KEY_DOWN ) ce_w.y = ( ce_w.y + 1 ) % 4 ;
	ce_w.item = ce_menu_tbl[ce_w.y][ce_w.x] ;
	if( ce_w.item != old ) menu_se_cursor( 0 ) ;
	if( sw_cancel_ck( ce_w.side ) ){
		ce_w.x = 0 ;
		ce_w.y = 3 ;
		ce_w.item = ce_menu_tbl[ce_w.y][ce_w.x] ;
		if( old != ce_w.item ) menu_se_cancel( 0 ) ;
	} else if( sw_decide_ck( ce_w.side ) ){
		menu_se_decide( 0 ) ;
		ce_w.yes = 0 ;
		Sys->routine_2 = ce_w.item ;
	}
}

/* the name: its letters changed, then saved or left */
static void ce_name( void )
{
	Uint16 sw ;

	sw = menu_sw() ;
	switch( Sys->routine_3 ){
	case 0:
		ce_name_keep() ;
		Sys->routine_3 ++ ;
	case 1:
		if( sw_cancel_ck( ce_w.side ) ){
			menu_se_cancel( 0 ) ;
			ce_name_back() ;
			Sys->routine_2 = 0 ;
			Sys->routine_3 = 0 ;
		} else if( sw_decide_ck( ce_w.side ) ){
			menu_se_decide( 0 ) ;
			ce_w.flag |= 2 ;
			EditNameSlangCheck( ce_w.name, ce_w.pl_type ) ;
			Sys->routine_2 = 0 ;
			Sys->routine_3 = 0 ;
			return ;
		} else if( sw & KEY_LP ){
			menu_se_decide( 0 ) ;
			Sys->routine_3 ++ ;
			ce_w.yes = 0 ;
		} else {
			ce_name_00() ;
			ce_name_02() ;
		}
		break ;
	case 2:
		ce_name_01() ;
		break ;
	}
}

/* the letter edited chosen, and changed */
static void ce_name_00( void )
{
	Uint16 sw ;
	Sint8 c ;

	sw = menu_sw() ;
	if( sw & KEY_LEFT ){
		menu_se_cursor( 0 ) ;
		ce_w.cursor = ( ce_w.cursor + 7 ) % 8 ;
	} else if( sw & KEY_RIGHT ){
		menu_se_cursor( 0 ) ;
		ce_w.cursor = ( ce_w.cursor + 1 ) % 8 ;
	}
	c = ce_w.name[ce_w.cursor] ;
	if( sw == KEY_UP ){
		menu_se_chg( 0 ) ;
		c = name_char_next( 1, c ) ;
	} else if( sw == KEY_DOWN ){
		menu_se_chg( 0 ) ;
		c = name_char_next( 0, c ) ;
	}
	ce_w.name[ce_w.cursor] = c ;
}

/* the question on leaving: the name saved or not */
static void ce_name_01( void )
{
	Uint16 sw ;
	Sint8 old ;

	ce_msg( 2, 1 ) ;
	sw = menu_sw() & ( KEY_LEFT | KEY_RIGHT ) ;
	old = ce_w.yes ;
	if( ( sw & KEY_LEFT ) == KEY_LEFT ) ce_w.yes = ( ce_w.yes + 1 ) % 2 ;
	else if( ( sw & KEY_RIGHT ) == KEY_RIGHT ) ce_w.yes = ( ce_w.yes + 1 ) % 2 ;
	if( old != ce_w.yes ) menu_se_chg( 0 ) ;
	if( sw_cancel_ck( ce_w.side ) ){
		Sys->routine_3 -- ;
		menu_se_cancel( 0 ) ;
		return ;
	}
	if( sw_decide_ck( ce_w.side ) ){
		Sys->routine_3 -- ;
		menu_se_decide( 0 ) ;
		if( ce_w.yes ){
			ce_w.flag |= 2 ;
			ce_name_reset() ;
			ce_name_keep() ;
		}
	}
}

/* the letter's kind changed: capitals, small letters, figures, signs */
static void ce_name_02( void )
{
	Uint16 sw ;
	Sint8 c ;

	sw = menu_sw() & KEY_MP ;
	if( sw ){
		menu_se_chg( 0 ) ;
		c = ce_w.name[ce_w.cursor] ;
		if( c >= 65 ) c = 0 ;
		else if( c >= 33 ) c = 65 ;
		else if( c >= 16 ) c = 33 ;
		else c = 16 ;
		ce_w.name[ce_w.cursor] = c ;
	}
}

/* the colours, by step */
static void ce_pcng( void )
{
	static void ( *ce_col_jmp[] )( void ) = { ce_pcng_00, ce_pcng_01, omake_select } ;

	ce_col_jmp[Sys->routine_3]() ;
}

/* a colour of the line chosen, copied onto another, or its parts edited */
static void ce_pcng_00( void )
{
	Uint16 sw ;
	int old ;
	int no ;

	sw = menu_sw() ;
	if( !sw ) return ;
	if( sw_cancel_ck( ce_w.side ) ){
		menu_se_cancel( 0 ) ;
		Sys->routine_2 = 0 ;
		Sys->routine_3 = 0 ;
		ce_w.rgb_mode = 0 ;
		ce_w.copy_no = 0 ;
		return ;
	}
	if( sw_decide_ck( ce_w.side ) ){
		cs_c_edit_plt_backup() ;
		menu_se_decide( 0 ) ;
		Sys->routine_3 ++ ;
		ce_w.copy_no = 0 ;
	}
	if( sw & KEY_START ){
		menu_se_decide( 0 ) ;
		Sys->routine_3 = 2 ;
		cs_c_edit_plt_backup() ;
		ce_tool_start() ;
		return ;
	}
	old = ce_w.pal_no ;
	no = ce_w.pal_no - 1 ;
	if( sw & KEY_LEFT ) no = ( no + 14 ) % 15 ;
	else if( sw & KEY_RIGHT ) no = ( no + 1 ) % 15 ;
	ce_w.pal_no = no + 1 ;
	if( ce_w.pal_no != old ){
		menu_se_chg( 0 ) ;
		ce_col_mark() ;
	}
	if( sw & KEY_MP ){
		no = ce_w.copy_no ;
		if( no == ce_w.pal_no ){
			menu_se_cancel( 0 ) ;
			ce_w.copy_no = 0 ;
		} else if( no ){
			menu_se_decide( 0 ) ;
			col_work[0].trans_flag = 1 ;
			col_work[0].col[ce_w.pal_no] = col_work[0].col[ce_w.copy_no] ;
			ce_w.flag |= 1 ;
		}
	} else if( sw & KEY_LP ){
		menu_se_decide( 0 ) ;
		ce_w.copy_no = ce_w.pal_no ;
	}
}

/* the colour's red, green or blue chosen and changed, or all three */
static void ce_pcng_01( void )
{
	Uint16 sw ;
	Uint16 *pal ;
	Uint16 *col ;
	Uint16 c ;
	Uint16 v ;
	int i ;

	if( sw_work[Sys->pause_side - 1].now & ( KEY_LP | KEY_MP ) ) ce_w.rgb_mode = 2 ;
	else ce_w.rgb_mode = 1 ;
	sw = menu_sw() ;
	if( !sw ) return ;
	if( sw_cancel_ck( ce_w.side ) ){
		cs_c_edit_plt_undo() ;
		menu_se_cancel( 0 ) ;
		Sys->routine_3 = 0 ;
		ce_w.rgb_mode = 0 ;
		return ;
	}
	if( sw_decide_ck( ce_w.side ) ){
		cs_c_edit_plt_backup() ;
		menu_se_decide( 0 ) ;
		Sys->routine_3 = 0 ;
		ce_w.flag |= 1 ;
		ce_w.rgb_mode = 0 ;
		return ;
	}
	if( sw & KEY_LEFT ){
		menu_se_cursor( 0 ) ;
		ce_w.rgb = ( ce_w.rgb + 2 ) % 3 ;
		return ;
	} else if( sw & KEY_RIGHT ){
		menu_se_cursor( 0 ) ;
		ce_w.rgb = ( ce_w.rgb + 1 ) % 3 ;
	} else {
		pal = col_work[0].col ;
		col = &pal[ce_w.pal_no] ;
		c = *col ;
		if( sw & KEY_UP ){
			v = *col >> ce_rgb_shift[ce_w.rgb] & 31 ;
			if( v < 31 ){
				c = v << ce_rgb_shift[ce_w.rgb] ^ *col ;
				v ++ ;
				c |= v << ce_rgb_shift[ce_w.rgb] ;
			}
		} else if( sw & KEY_DOWN ){
			v = *col >> ce_rgb_shift[ce_w.rgb] & 31 ;
			if( v > 0 ){
				c = v << ce_rgb_shift[ce_w.rgb] ^ *col ;
				v -- ;
				c |= v << ce_rgb_shift[ce_w.rgb] ;
			}
		} else if( sw & KEY_MP ){
			c = 0x8000 ;
			for( i = 0 ; i < 3 ; i ++ ){
				v = *col >> ce_rgb_shift[i] & 31 ;
				if( v < 31 ) v ++ ;
				c |= v << ce_rgb_shift[i] ;
			}
		} else if( sw & KEY_LP ){
			c = 0x8000 ;
			for( i = 0 ; i < 3 ; i ++ ){
				v = *col >> ce_rgb_shift[i] & 31 ;
				if( v > 0 ) v -- ;
				c |= v << ce_rgb_shift[i] ;
			}
		}
		if( *col != c ){
			menu_se_chg( 0 ) ;
			col_work[0].trans_flag = 1 ;
			pal[ce_w.pal_no] = c ;
		}
	}
}

/* which of the eight colours the edit is saved as, asking first when the line was changed */
static void ce_dcol( void )
{
	Uint16 sw ;
	Sint16 old ;

	switch( Sys->routine_3 ){
	case 0:
		Sys->routine_3 ++ ;
		cs_c_edit_plt_backup() ;
		cs_c_edit_plt_defcol() ;
	case 1:
		sw = menu_sw() ;
		if( !sw ) break ;
		old = ce_w.pl_color ;
		if( sw & KEY_LEFT ) ce_w.pl_color = ( ce_w.pl_color + 7 ) % 8 ;
		else if( sw & KEY_RIGHT ) ce_w.pl_color = ( ce_w.pl_color + 1 ) % 8 ;
		if( old != ce_w.pl_color ){
			menu_se_chg( 0 ) ;
			cs_c_edit_plt_defcol() ;
		}
		if( sw_cancel_ck( ce_w.side ) ){
			menu_se_cancel( 0 ) ;
			cs_c_edit_plt_undo() ;
			Sys->routine_3 = 0 ;
			Sys->routine_2 = 0 ;
			return ;
		} else if( sw_decide_ck( ce_w.side ) ){
			menu_se_decide( 0 ) ;
			if( ce_w.flag & 1 ){
				Sys->routine_3 ++ ;
				ce_w.yes = 0 ;
			} else {
				Sys->routine_3 = 0 ;
				Sys->routine_2 = 0 ;
				pl_work[ce_w.side].pl_color = ce_w.pl_color ;
				cs_c_edit_plt_init() ;
			}
		}
		break ;
	case 2:
		ce_msg( 4, 1 ) ;
		sw = menu_sw() ;
		old = ce_w.yes ;
		if( !sw ) return ;
		if( sw & KEY_LEFT ) ce_w.yes = ( ce_w.yes + 1 ) % 2 ;
		else if( sw & KEY_RIGHT ) ce_w.yes = ( ce_w.yes + 1 ) % 2 ;
		if( old != ce_w.yes ) menu_se_chg( 0 ) ;
		if( sw_cancel_ck( ce_w.side ) ){
			menu_se_cancel( 0 ) ;
			Sys->routine_3 -- ;
		} else if( sw_decide_ck( ce_w.side ) ){
			menu_se_decide( 0 ) ;
			if( ce_w.yes == 0 ){
				Sys->routine_3 -- ;
				return ;
			}
			else {
				ce_w.flag |= 1 ;
				Sys->routine_3 = 0 ;
				Sys->routine_2 = 0 ;
				pl_work[ce_w.side].pl_color = ce_w.pl_color ;
				cs_c_edit_plt_init() ;
			}
		}
		break ;
	}
}

/* the edit's screen set up again */
static void ce_reset_work( void )
{
	Work_init_all() ;
	Texture_Init() ;
	scene_file_set( SCENE_COL_EDIT ) ;
	scene_file_set( SCENE_COMMON ) ;
	cs_c_edit_plt_editinit() ;
	ce_name_back() ;
	sel_item00_set() ;
	ce_work_set() ;
	ce_col_mark() ;
	ce_col_clear() ;
}

/* the edits saved to the memory card */
static void ce_card_save( void )
{
	switch( Sys->routine_3 ){
	case 0:
		Sys->routine_3 ++ ;
		ce_name_keep() ;
		cs_c_edit_plt_save() ;
		memory_card_move_init() ;
		Sys->timer0 = 32 ;
		fade_set( -1, Sys->timer0, 1 ) ;
		break ;
	case 1:
		if( !fade_cnt() ){
			Sys->routine_3 ++ ;
			ce_w.card_on = 1 ;
			ce_col_open() ;
		}
		break ;
	case 2:
		if( memory_card_move( CARD_COL | CARD_SAVE ) ){
			Sys->routine_3 ++ ;
			Sys->timer0 = 32 ;
			ce_reset_work() ;
			ce_w.card_on = 0 ;
			if( card_w.result > 0 ){
				ce_w.opened = 0 ;
				ce_w.flag = 0 ;
				ce_w.saved = 1 ;
			} else ce_col_unopen() ;
			fade_set( -1, Sys->timer0, 0 ) ;
		}
		break ;
	default:
		if( !fade_cnt() ){
			Sys->routine_3 = 0 ;
			Sys->routine_2 = 0 ;
			ce_font_init() ;
		}
		break ;
	}
}

/* the edits loaded from the memory card */
static void ce_card_load( void )
{
	switch( Sys->routine_3 ){
	case 0:
		Sys->routine_3 ++ ;
		memory_card_move_init() ;
		ce_name_keep() ;
		cs_c_edit_plt_save() ;
		Sys->timer0 = 32 ;
		fade_set( -1, Sys->timer0, 1 ) ;
		break ;
	case 1:
		if( !fade_cnt() ){
			Sys->routine_3 ++ ;
			ce_w.card_on = 1 ;
		}
		break ;
	case 2:
		if( memory_card_move( CARD_COL | CARD_LOAD ) ){
			Sys->routine_3 ++ ;
			ce_w.card_on = 0 ;
			if( card_w.result > 0 ) ce_w.flag = 0 ;
			Sys->timer0 = 32 ;
			ce_reset_work() ;
			fade_set( -1, Sys->timer0, 0 ) ;
		}
		break ;
	default:
		if( !fade_cnt() ){
			Sys->routine_3 = 0 ;
			Sys->routine_2 = 0 ;
			ce_font_init() ;
		}
		break ;
	}
}

/* another character chosen, asked first when the edit was not saved */
static void ce_ccng( void )
{
	Uint16 sw ;

	if( ce_w.flag == 0 ) Sys->routine_1 = 7 ;
	else {
		ce_msg( 0, 1 ) ;
		sw = menu_sw() ;
		if( !sw ) return ;
		if( ( sw & KEY_LEFT ) == KEY_LEFT || ( sw & KEY_RIGHT ) == KEY_RIGHT ){
			ce_w.yes = ( ce_w.yes + 1 ) % 2 ;
			menu_se_chg( 0 ) ;
		} else if( sw_decide_ck( ce_w.side ) ){
			menu_se_decide( 0 ) ;
			if( ce_w.yes == 1 ){
				Sys->routine_1 = 7 ;
				return ;
			}
			Sys->routine_2 = 0 ;
		} else if( sw_cancel_ck( ce_w.side ) ){
			menu_se_cancel( 0 ) ;
			Sys->routine_2 = 0 ;
		}
	}
}

/* back to the mode menu, asked first when the edit was not saved */
static void ce_exit( void )
{
	Uint16 sw ;
	Sint8 old ;

	if( ce_w.flag == 0 ){
		Sys->routine_1 ++ ;
		Sys->routine_2 = 0 ;
		Sys->routine_3 = 0 ;
	} else {
		sw = menu_sw() ;
		ce_msg( 1, 1 ) ;
		if( !sw ) return ;
		old = ce_w.yes ;
		if( ( sw & KEY_LEFT ) == KEY_LEFT ) ce_w.yes = ( ce_w.yes + 1 ) % 2 ;
		else if( ( sw & KEY_RIGHT ) == KEY_RIGHT ) ce_w.yes = ( ce_w.yes + 1 ) % 2 ;
		if( old != ce_w.yes ){
			menu_se_chg( 0 ) ;
			return ;
		}
		if( sw_cancel_ck( ce_w.side ) ){
			menu_se_cancel( 0 ) ;
			Sys->routine_2 = 0 ;
		} else if( sw_decide_ck( ce_w.side ) ){
			menu_se_decide( 0 ) ;
			if( ce_w.yes == 1 ){
				Sys->routine_1 ++ ;
				Sys->routine_2 = 0 ;
				Sys->routine_3 = 0 ;
			} else Sys->routine_2 = 0 ;
		}
	}
}

/* the line edited set up from the side's colour: the file's, or the edit saved when it is past 7 */
static void cs_c_edit_plt_init( void )
{
	Sint32 *top ;
	Sint8 type ;
	Sint8 col ;
	Uint16 *c ;
	Sint8 i ;

	c = col_work[0].col ;
	col_work[0].trans_flag = 1 ;
	type = pl_work[ce_w.side].pl_type ;
	col = pl_work[ce_w.side].pl_color ;
	if( col <= 7 ){
		top = ( Sint32 * )RAM_ADRS( 0x0cbac000 ) ;
		cpsprpltset( ( Uint8 * )top + top[0], 0, 2 ) ;
		cpsprpltset( ( Uint8 * )top + top[0] + col * 64, 0, 1 ) ;
	} else memcpy( c, col_edit_pal[type], 32 ) ;
	for( i = 1 ; i < sizeof( col_work[0].col ) / sizeof( Uint16 ) ; i ++ ) c[i] |= 0x8000 ;
	ce_col_mark() ;
	cs_c_edit_plt_backup() ;
}

/* the line edited stored for the save, the one it replaces kept in line 5 */
static void cs_c_edit_plt_save( void )
{
	Uint16 *c ;
	Sint8 type ;

	type = pl_work[ce_w.side].pl_type ;
	c = col_work[0].col ;
	memcpy( col_work[5].col, col_edit_pal[type], sizeof( col_work[5].col ) ) ;
	memcpy( col_edit_pal[type], c, sizeof( col_edit_pal[type] ) ) ;
	cs_c_edit_plt_backup() ;
}

/* the line edited set up from the edit saved */
static void cs_c_edit_plt_editinit( void )
{
	Sint32 *top ;
	Sint8 type ;
	Sint8 col ;
	Uint16 *c ;
	Sint8 i ;

	type = pl_work[ce_w.side].pl_type ;
	c = col_work[0].col ;
	col_work[0].trans_flag = 1 ;
	col = pl_work[ce_w.side].pl_color ;
	top = ( Sint32 * )RAM_ADRS( 0x0cbac000 ) ;
	cpsprpltset( ( Uint8 * )top + top[0], 0, 2 ) ;
	cpsprpltset( ( Uint8 * )top + top[0] + col * 64, 0, 1 ) ;
	memcpy( c, col_edit_pal[type], 32 ) ;
	for( i = 1 ; i < sizeof( col_work[0].col ) / sizeof( Uint16 ) ; i ++ ) c[i] |= 0x8000 ;
	cs_c_edit_plt_backup() ;
}

/* the mark on the colour chosen, in line 2 */
static void ce_col_mark( void )
{
	Uint16 *col ;
	int i ;

	col = col_work[2].col ;
	col_work[2].trans_flag = 1 ;
	for( i = 1 ; i < 16 ; i ++ ){
		if( ce_w.pal_no == i ) col[i] = 0xffff ;
		else col[i] = 0x8000 ;
	}
}

/* the file's line for the colour chosen to save as (c and type are read and not used) */
static void cs_c_edit_plt_defcol( void )
{
	Sint32 *top ;
	Sint8 type ;
	Sint8 col ;
	Uint16 c ;

	c = col_work[0].col[0] ;
	col_work[0].trans_flag = 1 ;
	type = pl_work[ce_w.side].pl_type ;
	col = ce_w.pl_color ;
	top = ( Sint32 * )RAM_ADRS( 0x0cbac000 ) ;
	cpsprpltset( ( Uint8 * )top + top[0] + col * 64, 0, 1 ) ;
}

/* line 3 cleared */
static void ce_col_clear( void )
{
	Uint16 *col ;
	int i ;

	col = col_work[3].col ;
	col_work[3].trans_flag = 1 ;
	for( i = 1 ; i < 16 ; i ++ ) col[i] = 0x8000 ;
}

/* the line edited kept in line 4 */
static void cs_c_edit_plt_backup( void )
{
	Uint16 *dst, *src ;

	src = col_work[0].col ;
	dst = col_work[4].col ;
	memcpy( dst, src, 32 ) ;
}

/* and given back */
static void cs_c_edit_plt_undo( void )
{
	Uint16 *dst, *src ;

	dst = col_work[0].col ;
	src = col_work[4].col ;
	col_work[0].trans_flag = 1 ;
	memcpy( dst, src, 32 ) ;
}

/* the screen's pieces, and the character shown */
static void ce_work_set( void )
{
	PLAYER_WORK *w ;
	CE_OBJ *p ;
	int i ;

	for( i = 0 ; ; i ++ ){
		p = &ce_obj_tbl[i] ;
		if( p->model < 0 ) break ;
		if( !( w = Pull_work( 0, 5, 0 ) ) ) return ;
		w->work_func = ce_obj_main ;
		w->sub_no = p->no ;
		w->type = p->kind ;
		w->rate_x = p->model ;
		w->obj_no = p->model ;
		w->obj = scene_head->obj[p->model] ;
		w->disp_flag = 1 ;
	}
	if( !( w = Pull_work( 0, 5, 1 ) ) ) return ;
	w->work_func = edit_player ;
	w->type = pl_work[ce_w.side].pl_type ;
}

/* a piece run by its kind */
static void ce_obj_main( PLAYER_WORK *w )
{
	static void ( *ce_obj_jmp[] )( PLAYER_WORK *w ) = {
		ce_work_mov00, ce_work_mov01, ce_obj_2, ce_work_mov03, ce_work_mov04, ce_work_mov05, ce_obj_6,
		ce_work_mov07, ce_work_mov08, ce_work_mov09, ce_work_mov0a, ce_work_mov0b, ce_work_mov0c,
		ce_work_mov0d,
	} ;

	/* a model's bytes: type its routine (ce_obj_jmp); sub_no and sub_type the colour or slider it shows */
	ce_obj_jmp[w->type]( w ) ;
}

/* nothing to do */
static void ce_work_mov00( PLAYER_WORK *w )
{
}

/* a colour of the line, drawn in it */
static void ce_work_mov01( PLAYER_WORK *w )
{
	Uint16 *col ;
	Uint16 r ;
	Uint16 g ;
	Uint16 b ;

	w->obj_flag = OBJ_FADE ;
	col = col_work[0].col ;
	r = col[w->sub_no] >> ce_rgb_shift[0] & 31 ;
	g = col[w->sub_no] >> ce_rgb_shift[1] & 31 ;
	b = col[w->sub_no] >> ce_rgb_shift[2] & 31 ;
	w->col.r = r * ( 1.0f / 31.0f ) ;
	w->col.g = g * ( 1.0f / 31.0f ) ;
	w->col.b = b * ( 1.0f / 31.0f ) ;
}

/* a digit of a part of the colour chosen, run by its step */
static void ce_obj_2( PLAYER_WORK *w )
{
	static void ( *ce_obj_2_jmp[] )( PLAYER_WORK *w ) = { ce_work_mov02_00, ce_obj_2_1 } ;

	ce_obj_2_jmp[w->routine_0]( w ) ;
}

/* set up, then as below */
static void ce_work_mov02_00( PLAYER_WORK *w )
{
	Uint16 *col ;
	Uint16 v ;
	Sint16 n ;

	w->routine_0 ++ ;
	w->obj_flag = OBJ_POS | OBJ_FADE ;
	w->pos = ce_num_pos[w->sub_no] ;
	w->sub_type = w->sub_no / 2 ;
	w->col.r = w->col.g = w->col.b = 0.5f ;
	col = col_work[0].col ;
	v = col[ce_w.pal_no] >> ce_rgb_shift[w->sub_type] & 31 ;
	if( !( w->sub_no % 2 ) ) n = v / 10 ;
	else n = v % 10 ;
	w->obj_no = w->rate_x + n ;
	w->obj = scene_head->obj[( Sint16 )( w->rate_x + n )] ;	/* the model's number, as obj_no holds it */
}

/* the digit, lit while the parts are edited */
static void ce_obj_2_1( PLAYER_WORK *w )
{
	Uint16 *col ;
	Uint16 v ;
	Sint16 n ;

	if( Sys->routine_2 != 2 ){
		w->col.r = w->col.g = w->col.b = 0.5f ;
		return ;
	}
	w->col.r = w->col.g = w->col.b = 1.0f ;
	col = col_work[0].col ;
	v = col[ce_w.pal_no] >> ce_rgb_shift[w->sub_type] & 31 ;
	if( !( w->sub_no % 2 ) ) n = v / 10 ;
	else n = v % 10 ;
	w->obj_no = w->rate_x + n ;
	w->obj = scene_head->obj[( Sint16 )( w->rate_x + n )] ;	/* the model's number, as obj_no holds it */
}

/* a choice of the menu: its name, or the frame round it */
static void ce_work_mov03( PLAYER_WORK *w )
{
	static void ( *ce_obj_3_jmp[] )( PLAYER_WORK *w ) = { ce_work_mov03_00, ce_obj_3_1 } ;
	int i ;

	i = w->sub_no / 16 ;
	ce_obj_3_jmp[i]( w ) ;
}

/* the name, lit under the cursor */
static void ce_work_mov03_00( PLAYER_WORK *w )
{
	int no ;

	no = w->sub_no % 16 ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->obj_flag |= OBJ_POS | OBJ_FADE ;
		w->pos = ce_sub_pos[1] ;
	case 1:
		w->col.r = w->col.g = w->col.b = ce_w.item == no ? 1.0f : 0.5f ;
		break ;
	}
}

/* the frame: it pulses under the cursor, and blinks while its choice runs */
static void ce_obj_3_1( PLAYER_WORK *w )
{
	NLCOLOR col = { 1.0f, 1.0f, 0.19f, 0.0f } ;
	int no ;

	no = w->sub_no % 16 ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->obj_flag |= OBJ_POS | OBJ_TRNSL | OBJ_FADE ;
		w->col = col ;
		w->pos = ce_sub_pos[2] ;
		w->timer0 = 16 ;
		w->acc.x = 1.0f / -w->timer0 ;
	case 1:
		if( Sys->routine_2 == no ){
			w->routine_0 ++ ;
			w->col.a = 1.0f ;
			w->timer0 = 16 ;
			w->timer1 = 16 ;
			w->acc.x = 1.0f / -w->timer0 ;
			break ;
		}
		if( -- w->timer0 <= 0 ){
			w->timer0 = 16 ;
			w->acc.x = -w->acc.x * 1.0f ;
		}
		w->col.a = w->col.a + w->acc.x ;
		if( ce_w.item != no ) w->disp_flag = 0 ;
		else w->disp_flag = 1 ;
		break ;
	case 2:
		if( -- w->timer1 <= 0 ){
			w->routine_0 ++ ;
			w->disp_flag = 1 ;
		} else if( Sys->routine_2 != no ){
			w->routine_0 -- ;
			w->disp_flag = 1 ;
		} else w->disp_flag = w->timer1 / 2 % 2 ;
		break ;
	case 3:
		if( Sys->routine_2 != no ) w->routine_0 = 1 ;
		break ;
	}
}

/* a bar of a part of the colour chosen, run by its step */
static void ce_work_mov04( PLAYER_WORK *w )
{
	static void ( *ce_obj_4_jmp[] )( PLAYER_WORK *w ) = { ce_obj_4_0, ce_obj_4_1 } ;

	ce_obj_4_jmp[w->routine_0]( w ) ;
}

/* set up, then as below */
static void ce_obj_4_0( PLAYER_WORK *w )
{
	w->routine_0 ++ ;
	w->obj_flag = OBJ_POS | OBJ_SCALE | OBJ_FADE ;
	w->pos = ce_rgb_pos[w->sub_no] ;
	w->scale = ce_bar_tbl[0] ;
	ce_obj_4_1( w ) ;
}

/* the bar as long as its part, lit while it is edited */
static void ce_obj_4_1( PLAYER_WORK *w )
{
	Uint16 *col ;
	Uint16 v ;

	if( ce_w.rgb_mode == 1 && w->sub_no == ce_w.rgb || ce_w.rgb_mode == 2 ) w->col.r = w->col.g = w->col.b = 1.0f ;
	else w->col.r = w->col.g = w->col.b = 0.5f ;
	col = col_work[0].col ;
	v = col[ce_w.pal_no] >> ce_rgb_shift[w->sub_no] & 31 ;
	w->scale.y = ce_bar_tbl[1].y * v ;
}

/* a part's name, run by its step */
static void ce_work_mov05( PLAYER_WORK *w )
{
	static void ( *ce_obj_5_jmp[] )( PLAYER_WORK *w ) = { ce_work_mov05_00, ce_work_mov05_01 } ;

	ce_obj_5_jmp[w->routine_0]( w ) ;
}

/* set up */
static void ce_work_mov05_00( PLAYER_WORK *w )
{
	w->routine_0 ++ ;
	w->obj_flag = OBJ_FADE ;
	w->col.r = w->col.g = w->col.b = 0.5f ;
}

/* lit while the part is edited */
static void ce_work_mov05_01( PLAYER_WORK *w )
{
	if( !ce_w.rgb_mode ){
		w->col.r = w->col.g = w->col.b = 0.5f ;
		return ;
	}
	if( ce_w.rgb_mode == 1 && w->sub_no == ce_w.rgb || ce_w.rgb_mode == 2 ) w->col.r = w->col.g = w->col.b = 1.0f ;
	else w->col.r = w->col.g = w->col.b = 0.5f ;
}

/* the cursor on the line's colours, and the mark on the one copied, run by its step */
static void ce_obj_6( PLAYER_WORK *w )
{
	static void ( *ce_obj_6_jmp[] )( PLAYER_WORK *w ) = { ce_obj_6_0, ce_obj_6_1 } ;

	ce_obj_6_jmp[w->routine_0]( w ) ;
}

/* set up */
static void ce_obj_6_0( PLAYER_WORK *w )
{
	w->routine_0 ++ ;
	w->obj_flag = OBJ_POS ;
	w->pos = ce_pal_pos[ce_w.pal_no] ;
	w->disp_flag = 0 ;
	if( w->sub_no ){
		w->obj_flag |= OBJ_FADE ;
		w->col.r = 0.0f ;
		w->col.g = 0.0f ;
		w->col.b = 1.0f ;
	}
}

/* shown while the colours are chosen: the cursor on the one chosen, the mark blinking on the one copied */
static void ce_obj_6_1( PLAYER_WORK *w )
{
	Float c ;

	if( Sys->routine_2 != 2 ){
		w->disp_flag = 0 ;
		return ;
	}
	if( !w->sub_no ){
		w->disp_flag = 1 ;
		w->pos = ce_pal_pos[ce_w.pal_no] ;
	} else if( ce_w.copy_no ){
		w->pos = ce_pal_pos[ce_w.copy_no] ;
		w->pos.z -= 0.2f ;
		w->timer0 ++ ;
		w->disp_flag = 1 ;
		c = w->timer0 / 30 % 2 ? 0.8f : 0.5f ;
		w->col.r = c ;
		w->col.g = c ;
	} else {
		w->timer0 = 0 ;
		w->disp_flag = 0 ;
	}
}

/* the colours' title, lit while they are chosen */
static void ce_work_mov07( PLAYER_WORK *w )
{
	w->obj_flag = OBJ_FADE ;
	w->col.r = w->col.g = w->col.b = Sys->routine_2 == 2 ? 1.0f : 0.5f ;
}

/* the name's letters and marks, run by its step */
static void ce_work_mov08( PLAYER_WORK *w )
{
	static void ( *ce_obj_8_jmp[] )( PLAYER_WORK *w ) = { ce_work_mov08_00, ce_work_mov08_01 } ;

	ce_obj_8_jmp[w->routine_0]( w ) ;
}

/* set up: the cursor on the letter edited, or a mark */
static void ce_work_mov08_00( PLAYER_WORK *w )
{
	w->routine_0 ++ ;
	if( !w->sub_no ){
		w->obj_flag = OBJ_POS | OBJ_FADE ;
		w->pos = ce_letter_pos[ce_w.cursor] ;
		w->col.r = w->col.g = w->col.b = 1.0f ;
		w->sub_type = ce_w.cursor ;
	} else {
		w->obj_flag = OBJ_POS | OBJ_FADE ;
		w->pos = ce_sub_pos[w->sub_no - 1] ;
		w->col.r = w->col.g = w->col.b = 0.5f ;
	}
}

/* then by which it is */
static void ce_work_mov08_01( PLAYER_WORK *w )
{
	static void ( *ce_obj_8_1_jmp[] )( PLAYER_WORK *w ) = { ce_work_mov08_01_00, ce_work_mov08_01_01, ce_work_mov08_01_02 } ;

	ce_obj_8_1_jmp[w->sub_no]( w ) ;
}

/* the cursor, blinking on the letter edited while the name is */
static void ce_work_mov08_01_00( PLAYER_WORK *w )
{
	if( Sys->routine_2 != 1 ){
		w->disp_flag = 0 ;
		w->timer0 = 0 ;
		return ;
	}
	if( w->sub_type != ce_w.cursor ){
		w->timer0 = 0 ;
		w->sub_type = ce_w.cursor ;
	}
	w->timer0 ++ ;
	w->pos = ce_letter_pos[ce_w.cursor] ;
	if( !( w->timer0 / 30 % 2 ) ) w->disp_flag = 1 ;
	else w->disp_flag = 0 ;
}

/* a mark lit while the name is edited */
static void ce_work_mov08_01_01( PLAYER_WORK *w )
{
	w->col.r = w->col.g = w->col.b = Sys->routine_2 != 1 ? 0.5f : 1.0f ;
}

/* and one lit under the cursor */
static void ce_work_mov08_01_02( PLAYER_WORK *w )
{
	w->col.r = w->col.g = w->col.b = ce_w.item != 1 ? 0.5f : 1.0f ;
}

/* the colour's swatch and its title, by which it is; drawn in its own colour */
static void ce_work_mov09( PLAYER_WORK *w )
{
	static void ( *ce_obj_9_jmp[] )( PLAYER_WORK *w ) = { ce_work_mov09_00, ce_work_mov09_01 } ;

	ce_obj_9_jmp[w->sub_no]( w ) ;
	w->obj_flag = OBJ_FADE ;
}

/* the title, lit while the colours are chosen */
static void ce_work_mov09_00( PLAYER_WORK *w )
{
	w->col.r = w->col.g = w->col.b = Sys->routine_2 == 2 ? 1.0f : 0.5f ;
}

/* the swatch, in the colour chosen; dim while the colours are not chosen */
static void ce_work_mov09_01( PLAYER_WORK *w )
{
	Uint16 *col ;
	Uint16 r, g, b ;

	col = col_work[0].col ;
	r = col[ce_w.pal_no] >> ce_rgb_shift[0] & 31 ;
	g = col[ce_w.pal_no] >> ce_rgb_shift[1] & 31 ;
	b = col[ce_w.pal_no] >> ce_rgb_shift[2] & 31 ;
	w->col.r = r * ( 1.0f / 31.0f ) ;
	w->col.g = g * ( 1.0f / 31.0f ) ;
	w->col.b = b * ( 1.0f / 31.0f ) ;
	if( Sys->routine_2 != 2 ){
		w->col.r *= 0.5f ;
		w->col.g *= 0.5f ;
		w->col.b *= 0.5f ;
	}
}

/* an arrow by the menu's choices (sub_no: its place by two and its way), pushed as the side's stick is */
static void ce_work_mov0a( PLAYER_WORK *w )
{
	Sint8 h, m ;
	Uint16 key ;

	h = w->sub_no / 2 ;
	m = w->sub_no % 2 ;
	if( w->routine_0 == 0 ){
		w->routine_0 ++ ;
		w->obj_flag |= OBJ_POS | OBJ_TRNSL ;
		w->routine_1 = 0 ;
		w->pos.x = w->pos.y = w->pos.z = 0.0f ;
		w->spd = w->pos ;
		w->col.a = 1.0f ;
		w->col.r = w->col.g = w->col.b = 1.0f ;
		w->disp_flag = 0 ;
	}
	if( Sys->routine_2 != 3 ){
		w->disp_flag = 0 ;
		w->routine_3 = 1 ;
		obj_slide_x( w, m ) ;
	} else {
		w->disp_flag = 1 ;
		if( h == 0 ) return ;
		w->pos.z = -0.01f ;
		key = pl_work[ce_w.side].side_sw->now ;
		if( ( key & KEY_LEFT ) && m == 0 || ( key & KEY_RIGHT ) && m == 1 ) w->routine_3 = 0 ;
		else w->routine_3 = 1 ;
		obj_slide_x( w, m ) ;
	}
}

/* the line's arrows, lit while the stick is pushed their way as the colours are chosen */
static void ce_work_mov0b( PLAYER_WORK *w )
{
	Uint16 key ;

	key = pl_work[ce_w.side].side_sw->now & ( KEY_LEFT | KEY_RIGHT ) ;
	w->disp_flag = 0 ;
	if( Sys->routine_2 == 2 ){
		if( key == KEY_LEFT && w->sub_no == 0 ) w->disp_flag = 1 ;
		else if( key == KEY_RIGHT && w->sub_no == 1 ) w->disp_flag = 1 ;
	}
}

/* the screen's other pieces; the edit's mark lit while a colour is edited */
static void ce_work_mov0c( PLAYER_WORK *w )
{
	static Sint8 ce_obj_12_pos[] = { 3, 4, 5, 6, 7 } ;

	if( !w->routine_0 ){
		w->obj_flag |= OBJ_POS ;
		w->pos = ce_sub_pos[ce_obj_12_pos[w->sub_no]] ;
		w->disp_flag = 1 ;
	}
	if( w->sub_no == 1 ){
		w->obj_flag |= OBJ_FADE ;
		w->col.r = w->col.g = w->col.b = 0.5f ;
		if( ce_w.rgb_mode ) w->col.r = w->col.g = w->col.b = 1.0f ;
	}
}

/* a mark on each of the line's colours, blinking on those tool_mask has */
static void ce_work_mov0d( PLAYER_WORK *w )
{
	Float c ;

	if( w->routine_0 == 0 ){
		w->routine_0 ++ ;
		w->obj_flag |= OBJ_POS | OBJ_SCALE | OBJ_FADE ;
		w->pos = ce_pal_pos[w->sub_no] ;
		w->pos.z -= w->sub_no * 0.01f + 0.2f ;
		w->col.r = 8.0f ;
		c = 1.0f ;
		w->col.g = c ;
		w->col.b = 8.0f ;
		w->scale.x = 0.7f ;
		w->scale.y = 0.65f ;
		w->scale.z = c ;
		w->timer0 = 0 ;
		w->disp_flag = 0 ;
	}
	w->timer0 ++ ;
	w->disp_flag = 0 ;
	if( !ce_w.tool_mask ) return ;
	if( ce_w.tool_mask & 1 << w->sub_no ){
		c = w->timer0 / 30 % 2 ? 0.8f : 0.5f ;
		w->col.b = w->col.r = c ;
		w->disp_flag = 1 ;
	}
}

/* the character shown (type); some have a second model */
static void edit_player( PLAYER_WORK *w )
{
	if( w->routine_0 == 0 ){
		w->disp_flag = 1 ;
		w->obj_flag = OBJ_SPR_TBL ;
		if( w->type == 8 || w->type == 42 || w->type == 43 || w->type == 39 ) w->obj_no = 1 ;
		else w->obj_no = 0 ;
		w->routine_0 ++ ;
		w->pos.z = 12.0f ;
	}
}

/* a colour made grey: each part the parts' mean */
static Uint16 ce_col_gray( Uint16 c )
{
	Uint8 v[3] ;
	Uint8 shift[4] = { 10, 5, 0 } ;
	Uint16 g ;
	Uint16 n ;
	Sint16 i ;

	for( i = 0 ; i < 3 ; i ++ ) v[i] = c >> shift[i] & 31 ;
	if( 0 ) g = ( v[0] + v[1] + v[2] ) / 3 ;	/* left out of the build */
	g = ( v[0] + v[1] + v[2] ) / 3 ;
	n = 0x8000 ;
	for( i = 0 ; i < 3 ; i ++ ) n |= g << shift[i] ;
	return n ;
}

/* a colour's negative */
static Uint16 ce_col_neg( Uint16 c )
{
	Uint8 v[3] ;
	Uint8 shift[4] = { 10, 5, 0 } ;
	Uint16 n ;
	Uint8 neg ;
	Sint16 i ;

	n = 0x8000 ;
	for( i = 0 ; i < 3 ; i ++ ){
		v[i] = c >> shift[i] & 31 ;
		neg = 31 - v[i] ;
		n |= neg << shift[i] ;
	}
	return n ;
}

/* the name: the one saved for an extra colour, else the character's own */
static void ce_name_init( void )
{
	Sint8 type = pl_work[ce_w.side].pl_type ;
	Sint8 col = pl_work[ce_w.side].pl_color ;

	if( col <= 7 ) memcpy( ce_w.name, pl_name_code[type], 8 ) ;
	else memcpy( ce_w.name, col_edit_name[type], 8 ) ;
}

/* the name put back as it was kept */
static void ce_name_back( void )
{
	Sint8 type = pl_work[ce_w.side].pl_type ;

	memcpy( ce_w.name, col_edit_name[type], 8 ) ;
}

/* the name kept */
static void ce_name_keep( void )
{
	Sint8 type = pl_work[ce_w.side].pl_type ;

	memcpy( &col_edit_name[type][0], ce_w.name, 8 ) ;
}

/* the name the character starts with */
static void ce_name_reset( void )
{
	Sint8 type = pl_work[ce_w.side].pl_type ;

	memcpy( ce_w.name, pl_name_code[type], 8 ) ;
}

/* the name written out, lit while it is edited */
static void ce_name_disp( void )
{
	char s[4] ;
	Sint32 col ;
	Sint16 i ;

	if( Sys->routine_2 == 1 ) col = 16 ;
	else col = 19 ;
	for( i = 0 ; i < 8 ; i ++ ){
		name_char_decode( ce_w.name[i], s ) ;
		GTrPrint( i * 16 + 276, 345, col, "%s", s ) ;
	}
}

/* the character's extra colours opened by the save */
static void ce_col_open( void )
{
	Sint8 q = pl_work[ce_w.side].pl_type / 32 ;
	Sint8 b = pl_work[ce_w.side].pl_type % 32 ;

	if( !( col_open_bit[q] & 1 << b ) ) ce_w.opened = 1 ;
	col_open_bit[q] |= 1 << b ;
	Sys->ex_col_enable[q] |= 1 << b ;
}

/* the save failed: the extra colours shut again if it opened them, and the line put back */
static void ce_col_unopen( void )
{
	Sint8 q = pl_work[ce_w.side].pl_type / 32 ;
	Sint8 b = pl_work[ce_w.side].pl_type % 32 ;

	if( ce_w.opened ){
		col_open_bit[q] &= ~( 1 << b ) ;
		Sys->ex_col_enable[q] &= ~( 1 << b ) ;
	}
	ce_w.opened = 0 ;
	memcpy( col_edit_pal[ce_w.pl_type], col_work[5].col, sizeof( col_edit_pal[ce_w.pl_type] ) ) ;
}

/* a message in a box (no: which), with the yes and no under it if yesno */
static void ce_msg( Sint8 no, int yesno )
{
	static char *ce_msg_0[] = {	/* the colour and name made are lost: back to the select? */
		"作成中のカラーや名前は破棄されますが",
		"キャラクター選択画面に戻りますか？",
	} ;
	static char *ce_msg_1[] = {	/* the colour and name made are lost: leave the colour edit? */
		"作成中のカラーや名前は破棄されますが",
		"COLOR EDIT MODEを終了しますか？",
	} ;
	static char *ce_msg_2[] = {	/* the name made is lost: back to the first name? */
		"作成中の名前は破棄されますが",
		"初期の名前に戻しますか？",
	} ;
	static char *ce_msg_3[] = {	/* the colour and name made are used when the character is chosen with START */
		"作成されたカラーや名前は",
		"              でキャラクターを",
		"選択すると使用することができます",
		"スタートボタン                ",	/* drawn over the second line in its own colour */
	} ;
	static char *ce_msg_4[] = {	/* the colour made is lost: change to this colour? */
		"作成中のカラーは破棄されますが",
		"このカラーに変更しますか？",
	} ;
	static char **ce_msg_tbl[] = { ce_msg_0, ce_msg_1, ce_msg_2, ce_msg_3, ce_msg_4 } ;
	static Uint8 ce_msg_lines[] = { 2, 2, 2, 3, 2 } ;
	Sint8 lines ;
	Float x0, y0, x, y, h ;
	Sint8 i ;
	int len ;

	lines = ce_msg_lines[no] ;
	x0 = 120.0f ;
	y = 200.0f ;
	y0 = y ;
	font_col_set( FONT_WHITE ) ;
	if( 0 ) font_col_set( FONT_WHITE ) ;	/* left out of the build */
	for( i = 0 ; i < lines ; i ++, y += 20.0f ){
		len = strlen( ce_msg_tbl[no][i] ) ;
		x = ( 40 - len ) * 5 + x0 ;
		font_print( x, y, 2.0f, ce_msg_tbl[no][i] ) ;
		if( no == 3 && i == 1 ){
			font_col_set( 5 ) ;
			font_print( x, y, 2.0f, ce_msg_tbl[no][lines] ) ;
			font_col_set( FONT_WHITE ) ;
		}
	}
	h = lines * 20.0f ;
	if( yesno ){
		ce_yes_disp( y + 20.0f ) ;
		h += 40.0f ;
	}
	ce_box( 114.0f, y0 - 6.0f, 11.0f, 412.0f, h + 12.0f, 0xff000000 ) ;
	ce_box( 112.0f, y0 - 8.0f, 11.1f, 416.0f, h + 16.0f, 0xffffffff ) ;
}

/* the yes and no, the one chosen lit */
static void ce_yes_disp( Float y )
{
	static char *ce_yes_str[] = { "YES", " NO" } ;
	Sint32 col[2] = { 17, 17 } ;
	int i ;
	Float x ;

	if( !ce_w.yes ) col[0] = 20 ;
	else col[1] = 20 ;
	GTrPrint( 315, y, 16, "/" ) ;
	x = 260.0f ;
	for( i = 0 ; i < 2 ; i ++ ) GTrPrint( i * 60 + x + 10.0f, y, col[i], ce_yes_str[i] ) ;
}

/* a box from x, y, w across and h down */
static void ce_box( Float x, Float y, Float z, Float w, Float h, Uint32 col )
{
	NLVERTEX01 vt[2] ;

	vt[0].x = x ;
	vt[0].y = y ;
	vt[1].x = x + w ;
	vt[1].y = y + h ;
	vt[0].z = vt[1].z = z ;
	vt[0].col = vt[1].col = col ;
	win_box_disp( vt ) ;
}

/* the font as the edit draws it */
static void ce_font_init( void )
{
	nfInit( 0 ) ;
}

static char *ce_tool_name[] = {	/* the tools, in their order */
	" NAME COPY", " COLOR COPY", " MONOCHROME", " NEGATIVE", " BRIGHTNESS",
	" RGB", " INITIALIZE", " SELECT", " EXIT",
} ;

/* the tools started, the first chosen */
static void ce_tool_start( void )
{
	omakeram_set() ;
	Sys->timer1 = 0 ;
	ce_w.copy_no = 0 ;
	ce_w.rgb = 0 ;
	ce_w.tool = 0 ;
	ce_w.add_r = 0 ;
	ce_w.add_g = 0 ;
	ce_w.add_b = 0 ;
	ce_w.tool_mask = 0 ;
	ce_w.flag_keep = ce_w.flag ;
	ce_tool_set() ;
}

/* the tools: one chosen with the stick and run, or leave */
static void omake_select( void )
{
	Uint16 sw ;

	omake_window() ;
	sw = menu_sw() ;
	if( !sw ) return ;
	if( !Sys->timer1 ){
		if( ( sw & KEY_UP ) == KEY_UP ){
			menu_se_cursor( 0 ) ;
			ce_w.tool = ( ce_w.tool + 8 ) % 9 ;
			ce_tool_set() ;
		} else if( ( sw & KEY_DOWN ) == KEY_DOWN ){
			menu_se_cursor( 0 ) ;
			ce_w.tool = ( ce_w.tool + 1 ) % 9 ;
			ce_tool_set() ;
		}
		if( sw_cancel_ck( ce_w.side ) ){
			if( ce_w.tool == 8 ) return ;
			menu_se_cancel( 0 ) ;
			ce_w.tool = 8 ;
			ce_tool_set() ;
		} else if( sw_decide_ck( ce_w.side ) && ce_w.tool == 8 ){
			menu_se_decide( 0 ) ;
			cs_c_edit_plt_backup() ;
			ce_tool_end() ;
			Sys->routine_3 = 0 ;
			return ;
		} else if( ( sw & KEY_START ) == KEY_START ){
			menu_se_decide( 0 ) ;
			cs_c_edit_plt_backup() ;
			ce_tool_end() ;
			Sys->routine_3 = 0 ;
			return ;
		}
	}
	if( ce_w.tool != 8 ) ce_tool_run() ;
}

/* the tools left */
static void ce_tool_end( void )
{
	ce_w.copy_no = 0 ;
	ce_w.rgb = 0 ;
	ce_w.tool_mask = 0 ;
	ce_w.yes = 0 ;
	Sys->timer1 = 0 ;
}

/* a tool chosen: set up for it */
static void ce_tool_set( void )
{
	static void ( *ce_tool_set_jmp[] )( void ) = {
		omake_set00ini, omake_set00ini, omake_setxxini, omake_setxxini,
		omake_setxxini, omake_set05ini, omake_setxxini, omake_setxxini,
	} ;

	ce_tool_set_jmp[ce_w.tool]() ;
	omakeram_set() ;
}

/* the copies start on the character's own */
static void omake_set00ini( void )
{
	ce_w.yes = ce_w.pl_type ;
}

/* the parts' levels from 0 */
static void omake_set05ini( void )
{
	ce_w.yes = 0 ;
	ce_w.rgb = 0 ;
	ce_w.add_r = ce_w.add_g = ce_w.add_b = 0 ;
}

/* the others start on their first choice */
static void omake_setxxini( void )
{
	ce_w.yes = 0 ;
}

/* the tool chosen run */
static void ce_tool_run( void )
{
	static void ( *ce_tool_jmp[] )( void ) = {
		omake_set00, omake_set01, omake_set02, omake_set03,
		omake_set04, omake_set05, omake_setxx, omake_set07,
	} ;

	ce_tool_jmp[ce_w.tool]() ;
}

/* the name copy: the name of a character chosen with the stick */
static void omake_set00( void )
{
	Uint16 sw ;
	Sint8 old ;

	sw = menu_sw() & ( KEY_LEFT | KEY_RIGHT ) ;
	if( !sw ) return ;
	old = ce_w.yes ;
	if( sw & KEY_LEFT ){
		ce_w.yes = ( ce_w.yes + 47 ) % 48 ;
		if( !SEL_BIT( Sys->char_enable, ce_w.yes ) ){
			ce_w.yes = ( ce_w.yes + 47 ) % 48 ;
			if( !SEL_BIT( Sys->char_enable, ce_w.yes ) ) ce_w.yes = ( ce_w.yes + 47 ) % 48 ;
		}
		menu_se_chg( 0 ) ;
	} else {
		ce_w.yes = ( ce_w.yes + 1 ) % 48 ;
		if( !SEL_BIT( Sys->char_enable, ce_w.yes ) ){
			ce_w.yes = ( ce_w.yes + 1 ) % 48 ;
			if( !SEL_BIT( Sys->char_enable, ce_w.yes ) ) ce_w.yes = ( ce_w.yes + 1 ) % 48 ;
		}
		menu_se_chg( 0 ) ;
	}
	if( old != ce_w.yes ){
		memcpy( ce_w.name, col_edit_name[ce_w.yes], 8 ) ;
		ce_w.flag |= 2 ;
	}
}

/* the colour copy: the line of a character chosen with the stick, its own as it was */
static void omake_set01( void )
{
	Uint16 sw ;
	Sint8 old ;

	sw = menu_sw() & ( KEY_LEFT | KEY_RIGHT ) ;
	if( !sw ) return ;
	old = ce_w.yes ;
	if( sw & KEY_LEFT ){
		ce_w.yes = ( ce_w.yes + 47 ) % 48 ;
		if( !SEL_BIT( Sys->char_enable, ce_w.yes ) ){
			ce_w.yes = ( ce_w.yes + 47 ) % 48 ;
			if( !SEL_BIT( Sys->char_enable, ce_w.yes ) ) ce_w.yes = ( ce_w.yes + 47 ) % 48 ;
		}
		menu_se_chg( 0 ) ;
	} else {
		ce_w.yes = ( ce_w.yes + 1 ) % 48 ;
		if( !SEL_BIT( Sys->char_enable, ce_w.yes ) ){
			ce_w.yes = ( ce_w.yes + 1 ) % 48 ;
			if( !SEL_BIT( Sys->char_enable, ce_w.yes ) ) ce_w.yes = ( ce_w.yes + 1 ) % 48 ;
		}
		menu_se_chg( 0 ) ;
	}
	if( old != ce_w.yes ){
		col_work[0].trans_flag = 1 ;
		if( ce_w.pl_type == ce_w.yes ) memcpy( col_work[0].col, col_work[5].col, sizeof( col_work[0].col ) ) ;
		else {
			memcpy( col_work[0].col, col_edit_pal[ce_w.yes], sizeof( col_work[0].col ) ) ;
			ce_w.flag |= 1 ;
		}
	}
}

/* the monochrome: on or off */
static void omake_set02( void )
{
	Uint16 sw ;
	int i ;

	sw = menu_sw() & ( KEY_LEFT | KEY_RIGHT ) ;
	if( !sw ) return ;
	if( sw & KEY_LEFT ) ce_w.yes = ( ce_w.yes + 1 ) % 2 ;
	else ce_w.yes = ( ce_w.yes + 1 ) % 2 ;
	menu_se_chg( 0 ) ;
	col_work[0].trans_flag = 1 ;
	if( ce_w.yes ){
		ce_w.flag |= 1 ;
		for( i = 1 ; i < 16 ; i ++ ){
			if( !ce_w.tool_mask || ce_w.tool_mask & 1 << i ) col_work[0].col[i] = ce_col_gray( col_work[0].col[i] ) ;
		}
	} else memcpy( col_work[0].col, col_work[5].col, sizeof( col_work[0].col ) ) ;
}

/* the negative: on or off */
static void omake_set03( void )
{
	Uint16 sw ;
	int i ;

	sw = menu_sw() & ( KEY_LEFT | KEY_RIGHT ) ;
	if( !sw ) return ;
	if( sw & KEY_LEFT ) ce_w.yes = ( ce_w.yes + 1 ) % 2 ;
	else ce_w.yes = ( ce_w.yes + 1 ) % 2 ;
	menu_se_chg( 0 ) ;
	col_work[0].trans_flag = 1 ;
	if( ce_w.yes ){
		ce_w.flag |= 1 ;
		for( i = 1 ; i < 16 ; i ++ ){
			if( !ce_w.tool_mask || ce_w.tool_mask & 1 << i ) col_work[0].col[i] = ce_col_neg( col_work[0].col[i] ) ;
		}
	} else memcpy( col_work[0].col, col_work[5].col, sizeof( col_work[0].col ) ) ;
}

/* the brightness: -31 to 31, the same for each part */
static void omake_set04( void )
{
	Uint16 sw ;
	int i ;
	Uint16 *col ;

	sw = menu_sw() & ( KEY_LEFT | KEY_RIGHT ) ;
	if( !sw ) return ;
	if( ( sw & KEY_LEFT ) && ce_w.yes > -31 ){
		ce_w.yes -- ;
		menu_se_chg( 0 ) ;
		ce_w.flag |= 1 ;
	} else if( ( sw & KEY_RIGHT ) && ce_w.yes < 31 ){
		ce_w.yes ++ ;
		menu_se_chg( 0 ) ;
		ce_w.flag |= 1 ;
	}
	col = col_work[0].col ;
	col_work[0].trans_flag = 1 ;
	ce_w.add_r = ce_w.add_g = ce_w.add_b = ce_w.yes ;
	for( i = 1 ; i < 16 ; i ++ ){
		if( !ce_w.tool_mask || ce_w.tool_mask & 1 << i ) col[i] = ce_col_bright( col_work[5].col[i] ) ;
	}
}

/* the RGB: a part chosen, then its level, -31 to 31 */
static void omake_set05( void )
{
	Uint16 sw ;
	Sint8 chg ;
	int i ;
	Uint16 *col ;

	if( sw_decide_ck( ce_w.side ) || sw_cancel_ck( ce_w.side ) ){
		if( !Sys->timer1 ) Sys->timer1 = 1 ;
		else Sys->timer1 = 0 ;
		if( sw_decide_ck( ce_w.side ) ) menu_se_decide( 0 ) ;
		else if( sw_cancel_ck( ce_w.side ) ) menu_se_cancel( 0 ) ;
		return ;
	}
	sw = menu_sw() ;
	if( Sys->timer1 ){
		if( ( sw & KEY_UP ) == KEY_UP ){
			ce_w.rgb = ( ce_w.rgb + 2 ) % 3 ;
			menu_se_cursor( 0 ) ;
			ce_w.flag |= 1 ;
		} else if( ( sw & KEY_DOWN ) == KEY_DOWN ){
			ce_w.rgb = ( ce_w.rgb + 1 ) % 3 ;
			menu_se_cursor( 0 ) ;
			ce_w.flag |= 1 ;
		}
	}
	sw &= 12 ;
	if( !sw ) return ;
	if( sw & ( KEY_LEFT | KEY_RIGHT ) ) Sys->timer1 = 1 ;
	chg = 0 ;
	if( sw & KEY_LEFT ){
		if( ce_w.rgb == 0 && ce_w.add_r > -31 ){
			ce_w.add_r -- ;
			chg = 1 ;
		} else if( ce_w.rgb == 1 && ce_w.add_g > -31 ){
			ce_w.add_g -- ;
			chg = 1 ;
		} else if( ce_w.rgb == 2 && ce_w.add_b > -31 ){
			ce_w.add_b -- ;
			chg = 1 ;
		}
	} else {
		if( ce_w.rgb == 0 && ce_w.add_r < 31 ){
			ce_w.add_r ++ ;
			chg = 1 ;
		} else if( ce_w.rgb == 1 && ce_w.add_g < 31 ){
			ce_w.add_g ++ ;
			chg = 1 ;
		} else if( ce_w.rgb == 2 && ce_w.add_b < 31 ){
			ce_w.add_b ++ ;
			chg = 1 ;
		}
	}
	if( chg ){
		menu_se_chg( 0 ) ;
		col = col_work[0].col ;
		col_work[0].trans_flag = 1 ;
		for( i = 1 ; i < 16 ; i ++ ){
			if( !ce_w.tool_mask || ce_w.tool_mask & 1 << i ) col[i] = ce_col_bright( col_work[5].col[i] ) ;
		}
	}
}

/* the initialize: the character's first line and name, or as it was */
static void omake_setxx( void )
{
	Uint16 sw ;

	sw = menu_sw() & ( KEY_LEFT | KEY_RIGHT ) ;
	if( !sw ) return ;
	if( sw & KEY_LEFT ) ce_w.yes = ( ce_w.yes + 1 ) % 2 ;
	else ce_w.yes = ( ce_w.yes + 1 ) % 2 ;
	menu_se_chg( 0 ) ;
	col_work[0].trans_flag = 1 ;
	if( ce_w.yes ){
		memcpy( col_work[0].col, col_work[4].col, sizeof( col_work[0].col ) ) ;
		if( !ce_w.flag_keep ) ce_w.flag = 0 ;
	} else memcpy( col_work[0].col, col_work[5].col, sizeof( col_work[0].col ) ) ;
	memcpy( ce_w.name, col_edit_name[ce_w.pl_type], 8 ) ;
	ce_w.rgb = 0 ;
	ce_w.add_r = ce_w.add_g = ce_w.add_b = 0 ;
}

/* the select: the colours the tools change, each marked or not */
static void omake_set07( void )
{
	Uint16 sw ;
	Sint8 old ;
	Sint8 no ;

	if( sw_cancel_ck( ce_w.side ) ){
		ce_w.tool_mask = 0 ;
		menu_se_cancel( 0 ) ;
	}
	sw = menu_sw() & ( KEY_LEFT | KEY_RIGHT | KEY_LP | KEY_MP ) ;
	old = ce_w.pal_no ;
	no = ce_w.pal_no - 1 ;
	if( sw & KEY_LEFT ) no = ( no + 14 ) % 15 ;
	else if( sw & KEY_RIGHT ) no = ( no + 1 ) % 15 ;
	ce_w.pal_no = no + 1 ;
	if( old != ce_w.pal_no ){
		menu_se_chg( 0 ) ;
		ce_col_mark() ;
	}
	if( sw_decide_ck( ce_w.side ) ){
		menu_se_decide( 0 ) ;
		ce_w.tool_mask ^= 1 << ce_w.pal_no ;
	} else if( ( sw & ( KEY_LP | KEY_MP ) ) && ce_w.tool_mask ){
		menu_se_decide( 0 ) ;
		ce_w.tool_mask = 0 ;
	}
}

/* a colour with ce_w.add_r, add_g and add_b added to its parts, each kept to 0 to 31 */
static Uint16 ce_col_bright( Uint16 c )
{
	Uint8 v[3] ;
	Uint8 out[3] ;
	Uint8 shift[4] = { 10, 5, 0 } ;
	Sint8 add[3] ;
	Uint16 n ;
	Sint16 i ;
	int x ;

	for( i = 0 ; i < 3 ; i ++ ) v[i] = c >> shift[i] & 31 ;
	add[0] = ce_w.add_r ;
	add[1] = ce_w.add_g ;
	add[2] = ce_w.add_b ;
	for( i = 0 ; i < 3 ; i ++ ){
		if( add[i] > 0 ) out[i] = ( x = v[i] + add[i] ) < 31 ? x : 31 ;
		else out[i] = ( x = v[i] + add[i] ) > 0 ? x : 0 ;
	}
	n = 0x8000 ;
	for( i = 0 ; i < 3 ; i ++ ) n |= out[i] << shift[i] ;
	return n ;
}

/* the line as it is now kept, for the tools to start from */
static void omakeram_set( void )
{
	memcpy( col_work[5].col, col_work[0].col, sizeof( col_work[5].col ) ) ;
}

/* the tools' names, the one chosen lit (marked while it is not in use), and its setting by it */
static void omake_window( void )
{
	Float x, y, x0, y0 ;
	Sint8 i ;

	x0 = x = 32.0f ;
	y = 80.0f ;
	y0 = y ;
	for( i = 0 ; i < 9 ; i ++, y += 20.0f ){
		if( ce_w.tool == i ){
			if( !Sys->timer1 ){
				font_col_set( FONT_RED ) ;
				font_print( x, y, 6.0f, "*" ) ;
			}
			font_col_set( FONT_YELLOW ) ;
		} else font_col_set( FONT_WHITE ) ;
		strlen( ce_tool_name[i] ) ;	/* (read and not used) */
		font_print( x, y, 6.0f, ce_tool_name[i] ) ;
		ce_tool_disp_sub( i, y ) ;
	}
	ce_box( x0 - 6.0f, y0 - 6.0f, 8.0f, 132.0f, 192.0f, 0xff000000 ) ;
	ce_box( x0 - 8.0f, y0 - 8.0f, 8.1f, 136.0f, 196.0f, 0xffffffff ) ;
}

/* the tool chosen's setting, on its line */
static void ce_tool_disp_sub( Sint8 no, Float y )
{
	static void ( *ce_tool_disp_jmp[] )( Float y ) = {
		ce_tool_disp_0, ce_tool_disp_0, omake_sub_mess02, omake_sub_mess02, omake_sub_mess04,
		omake_sub_mess05, omake_sub_mess02, ce_tool_disp_7, ce_tool_disp_7,
	} ;

	if( ce_w.tool != no ) return ;
	ce_tool_disp_jmp[ce_w.tool]( y ) ;
}

/* the copies: the character's name */
static void ce_tool_disp_0( Float y )
{
	char s[16] ;
	Float py ;
	Float x ;

	s[name_decode2( pl_name_code[ce_w.yes], s )] = 0 ;
	x = 152.0f ;
	py = y ;
	font_print( x, py, 3.0f, s ) ;
	ce_box( 146.0f, py - 2.0f, 5.0f, 92.0f, 24.0f, 0xff000000 ) ;
	ce_box( 144.0f, py - 4.0f, 5.1f, 96.0f, 28.0f, 0xffffffff ) ;
}

/* on or off */
static void omake_sub_mess02( Float y )
{
	if( ce_w.yes ) font_print( 152.0f, y, 3.0f, "ON" ) ;
	else font_print( 152.0f, y, 3.0f, "OFF" ) ;
	ce_box( 146.0f, y - 2.0f, 5.0f, 42.0f, 24.0f, 0xff000000 ) ;
	ce_box( 144.0f, y - 4.0f, 5.1f, 46.0f, 28.0f, 0xffffffff ) ;
}

/* the brightness */
static void omake_sub_mess04( Float y )
{
	char s[8] ;
	int n ;

	n = ce_w.yes ;
	if( !n ) sprintf( s, "% 3d", n ) ;
	else sprintf( s, "%+3d", n ) ;
	font_print( 152.0f, y, 3.0f, s ) ;
	ce_box( 146.0f, y - 2.0f, 5.0f, 42.0f, 24.0f, 0xff000000 ) ;
	ce_box( 144.0f, y - 4.0f, 5.1f, 46.0f, 28.0f, 0xffffffff ) ;
}

/* the RGB: each part's level, the one chosen lit (marked while it is changed) */
static void omake_sub_mess05( Float y )
{
	char s[8] ;
	char *str[3] = { "R", "G", "B" } ;
	Sint8 lv[3] ;
	register Float py ;
	Sint8 i ;

	lv[0] = ce_w.add_r ;
	lv[1] = ce_w.add_g ;
	lv[2] = ce_w.add_b ;
	py = y ;
	font_col_set( FONT_WHITE ) ;
	for( i = 0 ; i < 3 ; i ++, py += 20.0f ){
		if( lv[i] == 0 ) sprintf( s, " %s% 3d", str[i], lv[i] ) ;
		else sprintf( s, " %s%+3d", str[i], lv[i] ) ;
		if( i == ce_w.rgb ){
			if( Sys->timer1 ){
				font_col_set( FONT_RED ) ;
				font_print( 152.0f, py, 3.0f, "*" ) ;
			}
			font_col_set( FONT_YELLOW ) ;
		}
		font_print( 152.0f, py, 3.0f, s ) ;
		font_col_set( FONT_WHITE ) ;
	}
	ce_box( 146.0f, y - 2.0f, 5.0f, 62.0f, 64.0f, 0xff000000 ) ;
	ce_box( 144.0f, y - 4.0f, 5.1f, 66.0f, 68.0f, 0xffffffff ) ;
}

/* nothing */
static void ce_tool_disp_7( Float y )
{
}
