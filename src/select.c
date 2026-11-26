/* The arcade's character select: each side that joined chooses its groove, then its team's members
   and their colours on the grid, then the select ends; the test's dip switch gives a debug select.
   Each side's cursor moves on the panel's picture, and sets its cell on the grid. */
#include "system.h"
#include "work.h"
#include "scr.h"
#include "player.h"
#include "select.h"

extern Sint8 dbg_flag_ck( int a, int b ) ;
extern void ex_sound_load( void ) ;
extern void scene_file_set( int no ) ;	/* a scene's files read, then its data set */
extern void load_player_face( int side ) ;	/* the fighters' files, by their sides' bits */
extern void sel_item00_set( void ) ;
extern void sel_item01_set( void ) ;
extern void sel_item02_set( void ) ;
extern void sel_item03_set( void ) ;
extern void sel_item04_set( void ) ;
extern void sel_item10_set( void ) ;
extern void sel_item14_set( void ) ;
extern void sel_item05_set( void ) ;
extern void sel_end_move( void ) ;
extern void next_stage_set( PLAYER_WORK *w ) ;
extern void sel_join_set( void ) ;
#ifdef CVS2_REV2
extern int groove_snk_ck( int side, int groove ) ;	/* 1 for the S, N and K grooves, and for a side's edited one like them */
#else
extern int groove_snk_ck( int groove ) ;	/* 1 for the S, N and K grooves */
#endif
extern Sint8 cpu_color_get( int side, int no ) ;

/* the characters of the grid, 0x80 those that may not be chosen */
static Sint8 sel_char_grid[8][16] ;
/* the keys each side had the frame before */
static SW_WORK sel_sw[2] ;
/* each side's cursor's place, x then y: on the arcade's panel, in pixels; on the Dreamcast's grid, within its
   cell, 0 to 47 */
Sint32 sel_cur_pos[2][2] ;
/* the panel's picture: the character of each cell, and the cell's shape */
static Uint8 sel_panel_chr[18][20] ;
static Uint8 sel_panel_type[18][20] ;

static void sel_init( void ) ;
static void sel_main( void ) ;
static void sel_exit( void ) ;
static void gr_sel_init( void ) ;
static void gr_sel_demo( void ) ;
static void gr_sel_main( void ) ;
static void gr_sel_wait( void ) ;
static void pl_sel_init1( void ) ;
static void pl_sel_init2( void ) ;
static void pl_sel_demo( void ) ;
static void pl_sel_main( void ) ;
static void pl_sel_wait( void ) ;
static void rs_sel_init( void ) ;
static void rs_sel_main( void ) ;
static void rs_sel_end( void ) ;
static void sel_groove_move( PLAYER_WORK *w ) ;
static void pl_sel_sub_grv_ck( PLAYER_WORK *w ) ;
static void pl_sel_sub_grb( PLAYER_WORK *w ) ;
static void pl_sel_sub_grv_end( PLAYER_WORK *w ) ;
static void pl_select_pl_sub( PLAYER_WORK *w ) ;
static void pl_sel_sub_ck( PLAYER_WORK *w ) ;
static void pl_sel_sub_pl( PLAYER_WORK *w ) ;
static void pl_sel_sub_end( PLAYER_WORK *w ) ;
static void pl_sel_sub_wait1( PLAYER_WORK *w ) ;
static void sel_next_player_set( PLAYER_WORK *w ) ;
static void sel_char_4( PLAYER_WORK *w ) ;
static void sel_dummy( PLAYER_WORK *w ) ;
static void pl_sel_sub_time_over( PLAYER_WORK *w ) ;
static void cursor_ck2( PLAYER_WORK *w ) ;
static Sint8 sel_color_set( int side, int no, int col ) ;
static Uint8 pl_color_ck( int side, int no, int ch, int col ) ;
static void TextSelect( void ) ;
static void tex_select_sub( PLAYER_WORK *w ) ;
static void tex_sel_sub_ck( PLAYER_WORK *w ) ;
static void tex_sel_sub_grb( PLAYER_WORK *w ) ;
static void tex_sel_sub_pl( PLAYER_WORK *w ) ;
static void tex_sel_sub_col( PLAYER_WORK *w ) ;
static void tex_sel_sub_end( PLAYER_WORK *w ) ;
static void tex_sel_sub_check( PLAYER_WORK *w ) ;
static void tex_sel_sub_end_ck( PLAYER_WORK *w ) ;
static void sel_dbg_dummy( PLAYER_WORK *w ) ;
static void pl_sel_disp( PLAYER_WORK *w ) ;
static void sel_stage( void ) ;
static void point_hosei( PLAYER_WORK *w, Uint8 dir ) ;
static Uint8 point_lever_ck( PLAYER_WORK *w ) ;
static Sint8 cursor_sub( PLAYER_WORK *w ) ;
static Sint8 same_char_ck( PLAYER_WORK *w, Uint8 ch ) ;
Sint8 point2id( PLAYER_WORK *w ) ;
void cursor_sub2( PLAYER_WORK *w ) ;

/* the grid, as the select starts it: below 0 no cell, then the characters and the SEL_ cells */
static const Sint8 sel_grid_tbl[8][16] = {
	{ -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
	{ -1, -1, -1, -1, -1, -1, -1, -1, 25, 22, 34, 51, 50, 46, 31, -1 },
	{ -1, -1, -1, -1, -1, -1, 27, 23, 29, 39, 38, 40, 41, 18, 16, -1 },
	{ -1, -1, -1, -1, 24, 21, 28, 26, 30, 42, 20, 43, 19, 17, -1, -1 },
	{ -1, -1, 9, 3, 35, 2, 36, 14, 12, 11, 5, 4, -1, -1, -1, -1 },
	{ -1, 0, 1, 44, 47, 37, 6, 8, 32, 7, -1, -1, -1, -1, -1, -1 },
	{ -1, 15, 45, 48, 49, 33, 10, 13, -1, -1, -1, -1, -1, -1, -1, -1 },
	{ -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
} ;

/* the first column of each row of the grid */
static const Sint8 sel_row_left[8] = { 0, 11, 10, 8, 7, 5, 4, 0 } ;

/* the order the random cells go through the characters */
static const Sint8 sel_random_tbl[PL_MAX] = {
	22, 34, 40, 41, 17, 25, 39, 38, 43, 19, 18, 16, 23, 29, 42, 20,
	4, 27, 26, 30, 11, 5, 46, 31, 21, 28, 14, 12, 7, 24, 2, 36,
	8, 32, 0, 1, 3, 35, 37, 6, 13, 9, 44, 47, 33, 10, 15, 45,
} ;

/* the panel's cells' shapes and characters, as the select starts them (below) */
static const Uint8 sel_panel_type_tbl[18][20] ;
static const Uint8 sel_panel_chr_tbl[18][20] ;

/****************************************************************/
/*			The select's task									*/
/****************************************************************/
void task_select( void )
{
	static void ( *select_jmp[] )( void ) = {
		sel_init,
		sel_main,
		sel_exit,
	} ;

	select_jmp[Sys->routine_0]() ;
}

/*==============================================================*/
/*			Set up: the sides that joined, their teams			*/
/*==============================================================*/
static void sel_init( void )
{
	PLAYER_WORK *pl ;
	Sint8 *p ;
	int i, j ;

	Work_init_all() ;
	Palette_Init() ;
	Texture_Init() ;
	sdStreamStopN() ;
	CpSnd_na_vo_Req( 123, 8 ) ;
	light_set( 1 ) ;
	cam_init( 0 ) ;
	if( dbg_flag_ck( 1, 13 ) ) back_color_set( 0 ) ;
	else back_color_set( 1 ) ;
	screen_init() ;
	scene_file_set( SCENE_SEL_GROOVE ) ;
	scene_load( SCENE_COMMON ) ;
	ex_sound_load() ;
	switch( Sys->new_side ){
	case 1:
		pl = &pl_work[0] ;
		sel_w.char_no[0] = 0 ;
		pl->team_cnt = 0 ;
		pl->groove = 0 ;
		pl->snk_groove = 0 ;
		for( i = 0 ; i < 3 ; i ++ ){
			pl->team_pl_type[i] = 0 ;
			pl->team_ratio[i] = 1 ;
			pl->team_color[i] = -1 ;
			pl->team_order[i] = i ;
		}
		pl->team_pl_type[i] = -1 ;
		pl->team_order[i] = -1 ;
		pl->pl_type = 0 ;
		sel_w.ratio_sel[0] = 0 ;
		break ;
	case 2:
		pl = &pl_work[1] ;
		sel_w.char_no[1] = 0 ;
		pl->team_cnt = 0 ;
		pl->groove = 0 ;
		pl->snk_groove = 0 ;
		for( i = 0 ; i < 3 ; i ++ ){
			pl->team_pl_type[i] = 0 ;
			pl->team_ratio[i] = 1 ;
			pl->team_color[i] = -1 ;
			pl->team_order[i] = i ;
		}
		pl->team_pl_type[i] = -1 ;
		pl->team_order[i] = -1 ;
		pl->team_pl_type[0] = 16 ;
		pl->pl_type = 16 ;
		sel_w.ratio_sel[1] = 0 ;
		break ;
	case 3:
		for( j = 0 ; j < 2 ; j ++ ){
			pl = &pl_work[j] ;
			sel_w.char_no[j] = 0 ;
			pl->team_cnt = 1 ;
			if( sel_w.end_flag != 1 || !( sel_w.side_flag & ( 1 << pl->pl_index ) ) ) pl->groove = 0 ;
			pl->snk_groove = 0 ;
			for( i = 0 ; i < 3 ; i ++ ){
				pl->team_pl_type[i] = 0 ;
				pl->team_ratio[i] = 1 ;
				pl->team_color[i] = -1 ;
				pl->team_order[i] = i ;
			}
			pl->team_pl_type[i] = -1 ;
			pl->team_order[i] = -1 ;
		}
		pl_work[0].pl_type = 0 ;
		pl_work[1].pl_type = 16 ;
		pl_work[0].team_pl_type[0] = 0 ;
		pl_work[1].team_pl_type[0] = 16 ;
		sel_w.ratio_sel[0] = 0 ;
		sel_w.ratio_sel[1] = 0 ;
		break ;
	default:
		while( 1 ) ;
		break ;
	}
	if( dbg_flag_ck( 1, 13 ) ){
		sel_w.char_no[0] = 0 ;
		sel_w.char_no[1] = 0 ;
		pl_work[0].team_cnt = 1 ;
		pl_work[1].team_cnt = 1 ;
		pl_work[0].team_color[0] = 0 ;
		pl_work[1].team_color[0] = 0 ;
	}
	sel_w.end_side = 0 ;
	sel_w.side_step[0] = 0 ;
	sel_w.side_step[1] = 0 ;
	sel_w.routine_no[0] = 0 ;
	sel_w.timer = 0 ;
	sel_w.team_side = 0 ;
	sel_w.end_flag = 0 ;
	sel_w.side_flag = Sys->new_side ;
	sel_sw[0] = *pl_work[0].side_sw ;
	sel_sw[1] = *pl_work[1].side_sw ;
	switch( Sys->new_side | Sys->play_side ){
	case 1:
		next_stage_set( &pl_work[0] ) ;
		for( i = 0 ; i < 3 ; i ++ ) pl_work[1].team_color[i] = -1 ;
		break ;
	case 2:
		next_stage_set( &pl_work[1] ) ;
		for( i = 0 ; i < 3 ; i ++ ) pl_work[0].team_color[i] = -1 ;
		break ;
	default:
#ifdef TARGET_DC
		if( Sys->home_mode == HOME_NETWORK ) stage_no = 0 ;
		else if( Sys->home_mode == HOME_TRAINING ) stage_no = 10 ;
		else stage_no = Rnd() % 7 ;
#elif defined( CVS2_REV2 )
		stage_no = Rnd() % 7 ;	/* one stage more */
#else
		stage_no = Rnd() % 6 ;
#endif
		break ;
	}
	Sys->routine_0 ++ ;
	if( Sys->low_mem ){
		load_init() ;
		scene_file_req( SCENE_SEL_GRID ) ;
		if( !Sys->battle_type ) scene_file_req( SCENE_SEL_ORDER ) ;
		scene_file_req( SCENE_STAGE ) ;
		scene_file_req( SCENE_EFFECT ) ;
		scene_file_req( SCENE_FIGHT_1 ) ;
		scene_file_req( SCENE_FIGHT_2 ) ;
#ifdef CVS2_REV2
		load_req_player_face( 3 ) ;
#endif
	}
}

/*==============================================================*/
/*			Each frame: the select's step, or a new side		*/
/*==============================================================*/
static void sel_main( void )
{
	static void ( *sel_jmp[] )( void ) = {
		gr_sel_init,
		gr_sel_demo,
		gr_sel_main,
		gr_sel_wait,
		pl_sel_init1,
		pl_sel_init2,
		pl_sel_demo,
		pl_sel_main,
		pl_sel_wait,
		rs_sel_init,
		rs_sel_main,
		rs_sel_end,
	} ;

	if( Sys->new_side != sel_w.side_flag ){
		sel_join_set() ;
		SysTransSet( scene_disp_e ) ;
		Work_move( 8 ) ;
		SysTransSet( scene_disp_f ) ;
		return ;
	}
	if( dbg_flag_ck( 1, 13 ) ) TextSelect() ;
	else sel_jmp[sel_w.routine_no[0]]() ;
	sel_sw[0] = *pl_work[0].side_sw ;
	sel_sw[1] = *pl_work[1].side_sw ;
}

/*--------------------------------------------------------------*/
/*			The groove's screen: set up							*/
/*--------------------------------------------------------------*/
static void gr_sel_init( void )
{
	sel_item00_set() ;
	sel_item01_set() ;
	sel_item02_set() ;
	sel_item03_set() ;
	sel_item04_set() ;
	sel_item05_set() ;
	sel_w.timer = 0 ;
	sel_w.team_side = 1 ;
	tex_req_no = 7 ;
#ifdef TARGET_DC
	bgm_load( BGM_GRV ) ;
#else
	bgm_req( BGM_GRV ) ;
#endif
	Sys->timer3 = 1200 ;
	fade_set( -1, 10, 0 ) ;
	Sys->entry_stop = 0 ;
	sel_w.routine_no[0] ++ ;
}

/*--------------------------------------------------------------*/
/*			A wait before the grooves are chosen				*/
/*--------------------------------------------------------------*/
static void gr_sel_demo( void )
{
	if( sel_w.timer > 150 ) sel_w.routine_no[0] ++ ;
	sel_w.timer ++ ;
	Work_move( 5 ) ;
	SysTransSet( scene_disp_e ) ;
}

/*--------------------------------------------------------------*/
/*			Each side chooses its groove						*/
/*--------------------------------------------------------------*/
static void gr_sel_main( void )
{
	int i ;

	if( Sys->timer3 > 0 ) Sys->timer3 -- ;
	switch( sel_w.end_side ){
	case 0:
	case 1:
	case 2:
		for( i = 0 ; i < 2 ; i ++ ) sel_groove_move( &pl_work[i] ) ;
		break ;
	case 3:
		sel_w.routine_no[0] ++ ;
		sel_w.wait_timer = 60 ;
		Sys->entry_stop = 1 ;
		sel_w.end_flag = 1 ;
		break ;
	}
	Work_move( 5 ) ;
	sel_w.timer ++ ;
	SysTransSet( scene_disp_e ) ;
}

/*--------------------------------------------------------------*/
/*			The grooves chosen: the fade out					*/
/*--------------------------------------------------------------*/
static void gr_sel_wait( void )
{
	if( -- sel_w.wait_timer <= 0 ){
		CpSnd_na_vo_Req( 124, 8 ) ;
		CpSnd_sl_vo_Req( 8, 8, 0 ) ;
		sdStreamStopN() ;
		sel_w.routine_no[0] ++ ;
		sel_w.wait_timer = 12 ;
		fade_set( -1, 10, 1 ) ;
		sel_w.end_flag = 1 ;
	}
	Work_move( 5 ) ;
	sel_w.timer ++ ;
	SysTransSet( scene_disp_e ) ;
}

/*--------------------------------------------------------------*/
/*			The grid's screen loaded							*/
/*--------------------------------------------------------------*/
static void pl_sel_init1( void )
{
	if( -- sel_w.wait_timer <= 0 ){
		sel_w.wait_timer = 1 ;
		if( load_req_ck( 14 ) ) goto disp ;
		Work_init_all() ;
		Palette_Init() ;
		Texture_Init() ;
		cam_init( 0 ) ;
		back_color_set( 0 ) ;
		if( Sys->low_mem ){
			scene_load( SCENE_SEL_GRID ) ;
			scene_load( SCENE_COMMON ) ;
			scene_file_req( SCENE_VS ) ;
		} else {
			scene_file_set( SCENE_SEL_GRID ) ;
			scene_load( SCENE_COMMON ) ;
		}
#ifdef TARGET_DC
		if( Rnd() & 1 ) bgm_load( BGM_SEL1 ) ;
		else bgm_load( BGM_SEL2 ) ;
#else
		if( Rnd() & 1 ) bgm_req( BGM_SEL1 ) ;
		else bgm_req( BGM_SEL2 ) ;
#endif
		CpSnd_na_vo_Req( 123, 8 ) ;
		sel_w.team_side = 0 ;
		sel_w.timer = 0 ;
		sel_w.routine_no[0] ++ ;
	} else {
	disp :
		Work_move( 5 ) ;
		sel_w.timer ++ ;
		SysTransSet( scene_disp_e ) ;
	}
}

/*--------------------------------------------------------------*/
/*			The grid set up: its characters, and the panel		*/
/*			with the hidden ones covered						*/
/*--------------------------------------------------------------*/
static void pl_sel_init2( void )
{
	const Sint8 *s ;
	Sint8 *d ;
	const Uint8 *ps ;
	Uint8 *pd ;
	int i ;

	sel_item00_set() ;
	sel_item10_set() ;
	sel_item14_set() ;
	sel_item05_set() ;
	sel_w.side_step[0] = 0 ;
	sel_w.side_step[1] = 0 ;
	sel_w.end_side = 0 ;
	Sys->timer4 = 140 ;
	if( Sys->new_side & 1 ){
		sel_w.cur[0][0] = 1 ;
		sel_w.cur[0][1] = 5 ;
		sel_w.char_no[0] = 0 ;
		sel_w.groove_cur[0] = 0 ;
		sel_w.side_timer[0] = 4 ;
		sel_w.random_char[0] = 0 ;
		sel_w.cur_state[0] = 0xff ;
	}
	if( Sys->new_side & 2 ){
		sel_w.cur[1][0] = 14 ;
		sel_w.cur[1][1] = 2 ;
		sel_w.char_no[1] = 0 ;
		sel_w.groove_cur[1] = 0 ;
		sel_w.side_timer[1] = 4 ;
		sel_w.random_char[1] = 0 ;
		sel_w.cur_state[1] = 0xff ;
	}
	pl_work[0].pl_type = pl_work[0].team_pl_type[0] ;
	pl_work[1].pl_type = pl_work[1].team_pl_type[0] ;
	sel_cur_pos[0][0] = 96 ;
	sel_cur_pos[0][1] = 224 ;
	sel_cur_pos[1][0] = 512 ;
	sel_cur_pos[1][1] = 384 ;
	Sys->entry_stop = 0 ;
	Sys->timer3 = 3600 ;
	fade_set( -1, 10, 0 ) ;
	tex_req_no = 3 ;
	s = sel_grid_tbl[0] ;
	d = sel_char_grid[0] ;
	for( i = 128 ; i ; i -- ){
		if( *s >= 0 && *s < PL_MAX ){
			if( SEL_BIT( Sys->char_enable, *s ) ) *d ++ = *s ++ ;
			else {
				*d ++ = 0x80 ;
				s ++ ;
			}
		} else if( ( Sys->battle_type == BATTLE_SINGLE || Sys->member_num ) && ( *s == SEL_END_C || *s == SEL_END_S ) ){
			*d ++ = 0x80 ;
			s ++ ;
		} else *d ++ = *s ++ ;
	}
	ps = sel_panel_chr_tbl[0] ;
	pd = sel_panel_chr[0] ;
	for( i = 0x168 ; i ; i -- ) *pd ++ = *ps ++ ;
	ps = sel_panel_type_tbl[0] ;
	pd = sel_panel_type[0] ;
	for( i = 0x168 ; i ; i -- ) *pd ++ = *ps ++ ;
	if( !SEL_BIT( Sys->char_enable, PL_EVIL_RYU ) && !SEL_BIT( Sys->char_enable, PL_SHIN_GOUKI ) ){
		sel_panel_chr[4][2] = 128 ;
		sel_panel_chr[5][2] = 128 ;
		sel_panel_chr[3][3] = 128 ;
		sel_panel_chr[4][3] = 128 ;
		sel_panel_chr[5][3] = 1 ;
		sel_panel_chr[3][4] = 128 ;
		sel_panel_chr[4][4] = SEL_RANDOM_C ;
		sel_panel_type[4][2] = 1 ;
		sel_panel_type[5][2] = 1 ;
		sel_panel_type[3][3] = 3 ;
		sel_panel_type[4][3] = 3 ;
		sel_panel_type[5][3] = 10 ;
		sel_panel_type[3][4] = 3 ;
		sel_panel_type[4][4] = 10 ;
	} else if( !SEL_BIT( Sys->char_enable, PL_EVIL_RYU ) ){
		sel_panel_chr[4][2] = 128 ;
		sel_panel_chr[5][2] = 128 ;
		sel_panel_chr[4][3] = 45 ;
		sel_panel_chr[5][3] = 1 ;
		sel_panel_type[4][2] = 1 ;
		sel_panel_type[5][2] = 1 ;
		sel_panel_type[4][3] = 9 ;
		sel_panel_type[5][3] = 10 ;
	} else if( !SEL_BIT( Sys->char_enable, PL_SHIN_GOUKI ) ){
		sel_panel_chr[3][3] = 128 ;
		sel_panel_chr[4][3] = 15 ;
		sel_panel_chr[3][4] = 128 ;
		sel_panel_chr[4][4] = SEL_RANDOM_C ;
		sel_panel_type[3][3] = 3 ;
		sel_panel_type[4][3] = 11 ;
		sel_panel_type[3][4] = 3 ;
		sel_panel_type[4][4] = 10 ;
	}
	if( !SEL_BIT( Sys->char_enable, PL_OROCHI_IORI ) && !SEL_BIT( Sys->char_enable, PL_GOD_RUGAL ) ){
		sel_panel_chr[14][14] = SEL_RANDOM_S ;
		sel_panel_chr[15][14] = 128 ;
		sel_panel_chr[13][15] = 18 ;
		sel_panel_chr[14][15] = 128 ;
		sel_panel_chr[15][15] = 128 ;
		sel_panel_chr[13][16] = 128 ;
		sel_panel_chr[14][16] = 128 ;
		sel_panel_type[14][14] = 12 ;
		sel_panel_type[15][14] = 4 ;
		sel_panel_type[13][15] = 9 ;
		sel_panel_type[14][15] = 2 ;
		sel_panel_type[15][15] = 4 ;
		sel_panel_type[13][16] = 2 ;
		sel_panel_type[14][16] = 2 ;
	} else if( !SEL_BIT( Sys->char_enable, PL_OROCHI_IORI ) ){
		sel_panel_chr[13][15] = 18 ;
		sel_panel_chr[14][15] = 46 ;
		sel_panel_chr[13][16] = 128 ;
		sel_panel_chr[14][16] = 128 ;
		sel_panel_type[13][15] = 9 ;
		sel_panel_type[14][15] = 12 ;
		sel_panel_type[13][16] = 2 ;
		sel_panel_type[14][16] = 2 ;
	} else if( !SEL_BIT( Sys->char_enable, PL_GOD_RUGAL ) ){
		sel_panel_chr[14][14] = SEL_RANDOM_S ;
		sel_panel_chr[15][14] = 128 ;
		sel_panel_chr[14][15] = 31 ;
		sel_panel_chr[15][15] = 128 ;
		sel_panel_type[14][14] = 12 ;
		sel_panel_type[15][14] = 4 ;
		sel_panel_type[14][15] = 9 ;
		sel_panel_type[15][15] = 4 ;
	}
	if( Sys->battle_type == BATTLE_SINGLE || Sys->member_num != 0 ){
		sel_panel_chr[3][5] = 128 ;
		sel_panel_chr[4][5] = SEL_RANDOM_C ;
		sel_panel_chr[3][6] = 128 ;
		sel_panel_chr[4][6] = 33 ;
		sel_panel_type[3][5] = 3 ;
		sel_panel_type[4][5] = 11 ;
		sel_panel_type[3][6] = 3 ;
		sel_panel_type[4][6] = 10 ;
		sel_panel_chr[14][12] = 34 ;
		sel_panel_chr[15][12] = 128 ;
		sel_panel_chr[14][13] = SEL_RANDOM_S ;
		sel_panel_chr[15][13] = 128 ;
		sel_panel_type[14][12] = 12 ;
		sel_panel_type[15][12] = 4 ;
		sel_panel_type[14][13] = 9 ;
		sel_panel_type[15][13] = 4 ;
	}
	sel_w.routine_no[0] ++ ;
}

/*--------------------------------------------------------------*/
/*			A wait before the grid's cursors move				*/
/*--------------------------------------------------------------*/
static void pl_sel_demo( void )
{
	if( -- Sys->timer4 < 0 ){
		sel_w.cur_state[0] = 0 ;
		sel_w.cur_state[1] = 0 ;
		Sys->timer3 = 3600 ;
		sel_w.routine_no[0] ++ ;
	}
	sel_w.timer ++ ;
	Work_move( 5 ) ;
	SysTransSet( scene_disp_e ) ;
}

/*--------------------------------------------------------------*/
/*			Each side chooses its team							*/
/*--------------------------------------------------------------*/
static void pl_sel_main( void )
{
	int i ;

	if( Sys->timer3 > 0 ) Sys->timer3 -- ;
	switch( sel_w.end_side ){
	case 0:
	case 1:
	case 2:
		for( i = 0 ; i < 2 ; i ++ ) pl_select_pl_sub( &pl_work[i] ) ;
		break ;
	case 3:
		sel_w.routine_no[0] ++ ;
		sel_w.wait_timer = 60 ;
		Sys->entry_stop = 1 ;
		break ;
	}
	Work_move( 5 ) ;
	sel_w.timer ++ ;
	SysTransSet( scene_disp_e ) ;
}

/*--------------------------------------------------------------*/
/*			The teams chosen: the fade out						*/
/*--------------------------------------------------------------*/
static void pl_sel_wait( void )
{
	if( -- sel_w.wait_timer <= 0 ){
		if( Sys->member_num == 0 ) sel_w.routine_no[0] ++ ;
		else sel_w.routine_no[0] = 11 ;
		sel_w.wait_timer = 12 ;
		fade_set( -1, 10, 1 ) ;
	}
	Work_move( 5 ) ;
	sel_w.timer ++ ;
	SysTransSet( scene_disp_e ) ;
}

/*--------------------------------------------------------------*/
/*			The order's screen loaded							*/
/*--------------------------------------------------------------*/
static void rs_sel_init( void )
{
	if( -- sel_w.wait_timer <= 0 ){
		sel_w.wait_timer = 1 ;
#ifdef CVS2_REV2
		if( LoadBusyCheck() ) goto disp ;
#else
		if( load_req_ck( 205 ) ) goto disp ;
#endif
		sel_w.routine_no[0] ++ ;
		Work_init_all() ;
		Palette_Init() ;
		Texture_Init() ;
		cam_init( 0 ) ;
		back_color_set( 0 ) ;
#ifdef CVS2_REV2
		if( Sys->low_mem ) scene_load( SCENE_SEL_ORDER ) ;
		else {
			load_player_face( 3 ) ;
			scene_file_set( SCENE_SEL_ORDER ) ;
		}
#else
		load_player_face( 3 ) ;
		if( Sys->low_mem ) scene_load( SCENE_SEL_ORDER ) ;
		else scene_file_set( SCENE_SEL_ORDER ) ;
#endif
		scene_load( SCENE_COMMON ) ;
		sel_w.timer = 0 ;
		sel_w.routine_no[2] = 0 ;
		sel_w.routine_no[3] = 0 ;
		sel_w.ratio_side = 0 ;
		sel_w.side_timer[0] = 0 ;
		sel_w.side_timer[1] = 0 ;
		sel_w.side_step[0] = 0 ;
		sel_w.side_step[1] = 0 ;
		CpSnd_na_vo_Req( 123, 8 ) ;
#ifdef TARGET_DC
		bgm_load( BGM_RATO ) ;
#else
		bgm_req( BGM_RATO ) ;
#endif
		Sys->entry_stop = 0 ;
		fade_set( -1, 10, 0 ) ;
		return ;
	} else if( sel_w.wait_timer == 1 ){
		CpSnd_na_vo_Req( 124, 8 ) ;
		CpSnd_sl_vo_Req( 9, 8, 0 ) ;
		sdStreamStopN() ;
	}
disp :
	Work_move( 5 ) ;
	sel_w.timer ++ ;
	SysTransSet( scene_disp_e ) ;
}

/*--------------------------------------------------------------*/
/*			The order of each team's members					*/
/*--------------------------------------------------------------*/
static void rs_sel_main( void )
{
	if( sel_w.ratio_side != 48 ) sel_end_move() ;
	else {
		sel_w.routine_no[0] ++ ;
		sel_w.wait_timer = 40 ;
		Sys->entry_stop = 1 ;
	}
	Work_move( 5 ) ;
	sel_w.timer ++ ;
	SysTransSet( scene_disp_e ) ;
}

/*--------------------------------------------------------------*/
/*			The select over										*/
/*--------------------------------------------------------------*/
static void rs_sel_end( void )
{
	if( -- sel_w.wait_timer <= 0 ){
		Sys->routine_0 ++ ;
		CpSnd_na_vo_Req( 124, 8 ) ;
		CpSnd_na_vo_Req( 125, 8 ) ;
		sdStreamStopN() ;
		Sys->entry_stop = 1 ;
		sel_w.end_flag = 0xff ;
	}
	Work_move( 5 ) ;
	sel_w.timer ++ ;
	SysTransSet( scene_disp_e ) ;
}

/*==============================================================*/
/*			The select over: the teams' orders and colours,		*/
/*			then the vs scene									*/
/*==============================================================*/
static void sel_exit( void )
{
	int i, j, side ;

	for( i = 0 ; i < 3 ; i ++ ){
		pl_work[0].team_order[i] = i ;
		pl_work[1].team_order[i] = i ;
	}
	pl_work[0].team_order[3] = -1 ;
	pl_work[1].team_order[3] = -1 ;
	pl_work[0].team_no = 0 ;
	pl_work[1].team_no = 0 ;
	Sys->scene_no = 2 ;
	Sys->routine_0 = 0 ;
	Sys->routine_1 = 0 ;
	Sys->routine_2 = 0 ;
	Sys->routine_3 = 0 ;
	Sys->exit_flag = 0 ;
	Sys->play_side |= Sys->new_side ;
	Sys->new_side = 0 ;
	Sys->join_flag = 0 ;
	if( Sys->play_side != 3 ){
		side = ( Sys->play_side & 1 ) ? 1 : 0 ;
		for( i = 0 ; i < 3 ; i ++ ) pl_work[side].team_color[i] = cpu_color_get( side, i ) ;
	}
#ifdef CVS2_REV2
	if( Sys->member_num != 0 && !Sys->low_mem ) load_player_face( 3 ) ;
#else
	if( Sys->member_num ) load_player_face( 3 ) ;
#endif
	switch( Sys->member_num ){
	case 0:
		break ;
	case 1:
		if( !Sys->round_win_max ){
			pl_work[0].team_ratio[0] = 1 ;
			pl_work[1].team_ratio[0] = 1 ;
		} else {
			for( i = 0 ; i < 2 ; i ++ ){
				for( j = 0 ; j < Sys->round_win_max ; j ++ ){
					pl_work[i].team_pl_type[j] = pl_work[i].team_pl_type[0] ;
					pl_work[i].team_color[j] = pl_work[i].team_color[0] ;
					pl_work[i].team_ratio[j] = 1 ;
				}
			}
		}
		break ;
	case 2:
		for( i = 0 ; i < 2 ; i ++ ){
			for( j = 0 ; j < pl_work[i].team_cnt ; j ++ ){
				pl_work[i].team_ratio[j] = 1 ;
				if( pl_work[i].team_pl_type[j] == 0xff ) break ;
			}
		}
		break ;
	case 3:
		for( i = 0 ; i < 2 ; i ++ ){
			for( j = 0 ; j < pl_work[i].team_cnt ; j ++ ){
				pl_work[i].team_ratio[j] = 1 ;
				if( pl_work[i].team_pl_type[j] == 0xff ) break ;
			}
		}
		break ;
	}
}

/*--------------------------------------------------------------*/
/*			A side's groove: its step							*/
/*--------------------------------------------------------------*/
static void sel_groove_move( PLAYER_WORK *w )
{
	static void ( *groove_jmp[] )( PLAYER_WORK *w ) = {
		pl_sel_sub_grv_ck,
		pl_sel_sub_grb,
		pl_sel_sub_grv_end,
		sel_dummy,
	} ;

	groove_jmp[sel_w.side_step[w->pl_index]]( w ) ;
}

/*--------------------------------------------------------------*/
/*			A side that has not joined waits; one that played	*/
/*			on keeps its groove									*/
/*--------------------------------------------------------------*/
static void pl_sel_sub_grv_ck( PLAYER_WORK *w )
{
	if( Sys->new_side & ( 1 << w->pl_index ) ) sel_w.side_step[w->pl_index] ++ ;
	else {
		sel_w.side_step[w->pl_index] = 2 ;
#ifdef CVS2_REV2
		if( Sys->play_side & ( 1 << w->pl_index ) ) w->snk_groove = groove_snk_ck( w->pl_index, w->groove ) ;
#else
		if( Sys->play_side & ( 1 << w->pl_index ) ) w->snk_groove = groove_snk_ck( w->groove ) ;
#endif
	}
}

/*--------------------------------------------------------------*/
/*			The groove moved up and down, and chosen			*/
/*--------------------------------------------------------------*/
static void pl_sel_sub_grb( PLAYER_WORK *w )
{
	int old ;

	old = w->groove ;
	if( ( w->side_sw->on | w->side_sw->rep ) & KEY_UP ) w->groove -- ;
	else if( ( w->side_sw->on | w->side_sw->rep ) & KEY_DOWN ) w->groove ++ ;
#ifdef TARGET_DC
	if( Sys->edit_groove_flag == 0 ){
		if( w->groove < 0 ) w->groove += 6 ;
		if( w->groove >= 6 ) w->groove -= 6 ;
	} else {
		if( w->groove < 0 ) w->groove += 8 ;
		if( w->groove >= 8 ) w->groove -= 8 ;
	}
#else
	if( w->groove < 0 ) w->groove += 6 ;
	if( w->groove >= 6 ) w->groove -= 6 ;
#endif
	if( w->groove != old ){
		tex_req_no |= w->side_bit + 4 ;
		CpSnd_sl_vo_Req( w->pl_index << 2, 8, 0 ) ;
	}
	if( !( w->side_sw->on & ( KEY_START | KEY_BUTTON ) ) && ( Sys->timer3 > 0 || dbg_flag_ck( 1, 13 ) ) ) return ;
#ifdef CVS2_REV2
	w->snk_groove = groove_snk_ck( w->pl_index, w->groove ) ;
#else
	w->snk_groove = groove_snk_ck( w->groove ) ;
#endif
	sel_w.side_step[w->pl_index] ++ ;
	CpSnd_sl_vo_Req( w->pl_index * 4 + 1, 8, 0 ) ;
}

/*--------------------------------------------------------------*/
/*			The side done										*/
/*--------------------------------------------------------------*/
static void pl_sel_sub_grv_end( PLAYER_WORK *w )
{
	sel_w.end_side |= 1 << w->pl_index ;
	sel_w.side_step[w->pl_index] = 3 ;
}

/*--------------------------------------------------------------*/
/*			A side's team: its step								*/
/*--------------------------------------------------------------*/
static void pl_select_pl_sub( PLAYER_WORK *w )
{
	static void ( *char_jmp[] )( PLAYER_WORK *w ) = {
		pl_sel_sub_ck,
		pl_sel_sub_pl,
		pl_sel_sub_end,
		pl_sel_sub_wait1,
		pl_sel_sub_pl,
		pl_sel_sub_end,
		pl_sel_sub_wait1,
		pl_sel_sub_pl,
		pl_sel_sub_end,
		pl_sel_sub_wait1,
		sel_char_4,
		sel_dummy,
		pl_sel_sub_time_over,
	} ;

	char_jmp[sel_w.side_step[w->pl_index]]( w ) ;
}

/*--------------------------------------------------------------*/
/*			The team's size, by the rules						*/
/*--------------------------------------------------------------*/
static void pl_sel_sub_ck( PLAYER_WORK *w )
{
	if( Sys->new_side & ( 1 << w->pl_index ) ){
		if( Sys->battle_type != BATTLE_SINGLE ){
			switch( Sys->member_num ){
			case 0:
				sel_w.side_step[w->pl_index] ++ ;
				break ;
			case 1:
				sel_w.side_step[w->pl_index] = 7 ;
				break ;
			case 2:
				sel_w.side_step[w->pl_index] = 4 ;
				break ;
			case 3:
				sel_w.side_step[w->pl_index] ++ ;
				break ;
			}
		} else sel_w.side_step[w->pl_index] = 7 ;
	} else sel_w.side_step[w->pl_index] = 10 ;
}

/*--------------------------------------------------------------*/
/*			A member chosen on the grid, and its colour by		*/
/*			the button											*/
/*--------------------------------------------------------------*/
static void pl_sel_sub_pl( PLAYER_WORK *w )
{
	Sint8 x, y, i ;

	if( sel_w.cur_state[w->pl_index] ) return ;
	x = sel_w.cur[w->pl_index][0] ;
	y = sel_w.cur[w->pl_index][1] ;
	cursor_sub2( w ) ;
	if( ( sel_char_grid[sel_w.cur[w->pl_index][1]][sel_w.cur[w->pl_index][0]] == SEL_END_C
	 || sel_char_grid[sel_w.cur[w->pl_index][1]][sel_w.cur[w->pl_index][0]] == SEL_END_S )
	 && sel_w.char_no[w->pl_index] == 0 ){
		sel_w.cur[w->pl_index][0] = x ;
		sel_w.cur[w->pl_index][1] = y ;
	}
	w->pl_type = sel_char_grid[sel_w.cur[w->pl_index][1]][sel_w.cur[w->pl_index][0]] ;
	if( w->pl_type == SEL_RANDOM_C || w->pl_type == SEL_RANDOM_S ){
		if( !( ( w->side_sw->on | sel_sw[w->pl_index].on ) & ( KEY_START | KEY_BUTTON ) ) ){
			if( -- sel_w.side_timer[w->pl_index] <= 0 ){
				sel_w.side_timer[w->pl_index] = 3 ;
			next:
				if( ++ sel_w.random_char[w->pl_index] >= sizeof( sel_random_tbl ) ) sel_w.random_char[w->pl_index] = 0 ;
				if( !SEL_BIT( Sys->char_enable, sel_random_tbl[sel_w.random_char[w->pl_index]] ) ) goto next ;
				if( Sys->same_char == 0 ){
					for( i = 0 ; i < sel_w.char_no[w->pl_index] ; i ++ ){
						if( w->team_pl_type[i] == sel_random_tbl[sel_w.random_char[w->pl_index]] ) goto next ;
					}
				}
			}
		}
		w->pl_type = sel_random_tbl[sel_w.random_char[w->pl_index]] ;
	}
	if( w->pl_type != w->team_pl_type[sel_w.char_no[w->pl_index]] ){
		if( w->pl_type < PL_MAX ) tex_req_no |= w->side_bit ;
		CpSnd_sl_vo_Req( w->pl_index * 4 + 2, 8, 0 ) ;
	}
	w->team_pl_type[sel_w.char_no[w->pl_index]] = w->pl_type ;
	if( ( w->side_sw->on | sel_sw[w->pl_index].on ) & ( KEY_START | KEY_BUTTON ) ){
		if( w->pl_type == SEL_END_C || w->pl_type == SEL_END_S ){
			sel_w.side_step[w->pl_index] = 10 ;
			sel_w.team_side |= 1 << w->pl_index ;
			CpSnd_sl_vo_Req( w->pl_index * 4 + 3, 8, 0 ) ;
			return ;
		}
		tex_req_no |= w->side_bit ;
		switch( ( w->side_sw->on | sel_sw[w->pl_index].on ) & ( KEY_START | KEY_BUTTON ) ){
		case KEY_LP:
			w->team_color[sel_w.char_no[w->pl_index]] = sel_color_set( w->pl_index, sel_w.char_no[w->pl_index], 0 ) ;
			break ;
		case KEY_MP:
			w->team_color[sel_w.char_no[w->pl_index]] = sel_color_set( w->pl_index, sel_w.char_no[w->pl_index], 1 ) ;
			break ;
		case KEY_HP:
			w->team_color[sel_w.char_no[w->pl_index]] = sel_color_set( w->pl_index, sel_w.char_no[w->pl_index], 2 ) ;
			break ;
		case KEY_LK:
			w->team_color[sel_w.char_no[w->pl_index]] = sel_color_set( w->pl_index, sel_w.char_no[w->pl_index], 3 ) ;
			break ;
		case KEY_MK:
			w->team_color[sel_w.char_no[w->pl_index]] = sel_color_set( w->pl_index, sel_w.char_no[w->pl_index], 4 ) ;
			break ;
		case KEY_HK:
			w->team_color[sel_w.char_no[w->pl_index]] = sel_color_set( w->pl_index, sel_w.char_no[w->pl_index], 5 ) ;
			break ;
		case KEY_PUNCH:
			w->team_color[sel_w.char_no[w->pl_index]] = sel_color_set( w->pl_index, sel_w.char_no[w->pl_index], 6 ) ;
			break ;
		case KEY_KICK:
			w->team_color[sel_w.char_no[w->pl_index]] = sel_color_set( w->pl_index, sel_w.char_no[w->pl_index], 7 ) ;
			break ;
		case KEY_START:
			if( Sys->ex_col_flag != 0 && SEL_BIT( Sys->ex_col_enable, w->pl_type ) ){
				w->team_color[sel_w.char_no[w->pl_index]] = sel_color_set( w->pl_index, sel_w.char_no[w->pl_index], 8 ) ;
			} else w->team_color[sel_w.char_no[w->pl_index]] = sel_color_set( w->pl_index, sel_w.char_no[w->pl_index], 0 ) ;
			break ;
		default:
			w->team_color[sel_w.char_no[w->pl_index]] = sel_color_set( w->pl_index, sel_w.char_no[w->pl_index], 0 ) ;
			break ;
		}
		if( sel_w.char_no[w->pl_index] <= 3 ){
			if( Sys->battle_type == BATTLE_SINGLE ) sel_w.team_side |= 1 << w->pl_index ;
			else if( Sys->member_num == 1 ) sel_w.team_side |= 1 << w->pl_index ;
			else if( Sys->member_num == 2 && sel_w.char_no[w->pl_index] >= 2 ) sel_w.team_side |= 1 << w->pl_index ;
			else w->team_pl_type[sel_w.char_no[w->pl_index]] = w->pl_type ;
		} else sel_w.team_side |= 1 << w->pl_index ;
		w->timer0 = 32 ;
		sel_w.side_step[w->pl_index] ++ ;
		CpSnd_sl_vo_Req( w->pl_index * 4 + 3, 8, 0 ) ;
		sel_w.cur_state[w->pl_index] = 1 ;
	} else if( Sys->timer3 <= 0 ){
		w->team_color[sel_w.char_no[w->pl_index]] = sel_color_set( w->pl_index, sel_w.char_no[w->pl_index], 0 ) ;
		CpSnd_sl_vo_Req( w->pl_index * 4 + 3, 8, 0 ) ;
		sel_w.side_step[w->pl_index] = 10 ;
	}
}

/*--------------------------------------------------------------*/
/*			The member chosen: a wait, then the next			*/
/*--------------------------------------------------------------*/
static void pl_sel_sub_end( PLAYER_WORK *w )
{
	if( w->timer0 == 28 ){
#ifdef CVS2_REV2
		if( Sys->low_mem ) load_req_player_face_once( w, sel_w.char_no[w->pl_index] ) ;
#endif
		sel_w.char_no[w->pl_index] ++ ;
		sel_w.cur_state[w->pl_index] = 3 ;
	}
	if( -- w->timer0 < 0 ){
		if( sel_w.char_no[w->pl_index] >= 3 ) sel_w.side_step[w->pl_index] = 10 ;
		else {
			sel_w.side_step[w->pl_index] ++ ;
			if( !( sel_w.team_side & ( 1 << w->pl_index ) ) ) sel_next_player_set( w ) ;
		}
		sel_w.cur_state[w->pl_index] = 2 ;
		w->timer0 = 4 ;
	}
}

/*--------------------------------------------------------------*/
/*			The cursor's look back to normal					*/
/*--------------------------------------------------------------*/
static void pl_sel_sub_wait1( PLAYER_WORK *w )
{
	if( -- w->timer0 < 0 ){
		sel_w.side_step[w->pl_index] ++ ;
		sel_w.cur_state[w->pl_index] = 0 ;
	}
}

/*--------------------------------------------------------------*/
/*			The next member starts on the cursor's character	*/
/*--------------------------------------------------------------*/
static void sel_next_player_set( PLAYER_WORK *w )
{
	int i ;

	cursor_ck2( w ) ;
	w->pl_type = sel_char_grid[sel_w.cur[w->pl_index][1]][sel_w.cur[w->pl_index][0]] ;
	if( w->pl_type == SEL_RANDOM_C || w->pl_type == SEL_RANDOM_S ){
		sel_w.side_timer[w->pl_index] = 3 ;
		sel_w.random_char[w->pl_index] += 3 ;
		sel_w.random_char[w->pl_index] *= 7 ;
		sel_w.random_char[w->pl_index] = sel_w.random_char[w->pl_index] % sizeof( sel_random_tbl ) ;
	next:
		if( ++ sel_w.random_char[w->pl_index] >= sizeof( sel_random_tbl ) ) sel_w.random_char[w->pl_index] = 0 ;
		if( !SEL_BIT( Sys->char_enable, sel_random_tbl[sel_w.random_char[w->pl_index]] ) ) goto next ;
		if( Sys->same_char == 0 ){
			for( i = 0 ; i < sel_w.char_no[w->pl_index] ; i ++ ){
				if( w->team_pl_type[i] == sel_random_tbl[sel_w.random_char[w->pl_index]] ) goto next ;
			}
		}
		w->pl_type = sel_random_tbl[sel_w.random_char[w->pl_index]] ;
	}
	w->team_pl_type[sel_w.char_no[w->pl_index]] = w->pl_type ;
	tex_req_no |= w->side_bit ;
}

/*--------------------------------------------------------------*/
/*			The team chosen: the side done						*/
/*--------------------------------------------------------------*/
static void sel_char_4( PLAYER_WORK *w )
{
#ifdef CVS2_REV2
	if( Sys->member_num ){
		if( Sys->timer3 <= 0 ){
			sel_w.side_step[w->pl_index] = 12 ;
			w->timer1 = 0 ;
			return ;
		}
	} else if( Sys->timer3 <= 0 && sel_w.char_no[w->pl_index] == 0 ){
		sel_w.side_step[w->pl_index] = 12 ;
		w->team_pl_type[sel_w.char_no[w->pl_index]] = w->pl_type ;
		w->team_color[sel_w.char_no[w->pl_index]] = sel_color_set( w->pl_index, sel_w.char_no[w->pl_index], 0 ) ;
		sel_w.cur_state[w->pl_index] = 1 ;
		tex_req_no |= w->side_bit ;
		sel_w.team_side |= 1 << w->pl_index ;
		w->timer1 = 32 ;
		return ;
	}
#else
	if( Sys->member_num && Sys->timer3 <= 0 ){
		sel_w.side_step[w->pl_index] = 12 ;
		w->timer1 = 0 ;
		return ;
	}
#endif
	sel_w.end_side |= 1 << w->pl_index ;
	sel_w.side_step[w->pl_index] ++ ;
	if( Sys->new_side & w->side_bit ){
		if( !sel_w.char_no[w->pl_index] ) w->team_cnt = 1 ;
		else w->team_cnt = sel_w.char_no[w->pl_index] ;
	}
}

static void sel_dummy( PLAYER_WORK *w )
{
}

/*--------------------------------------------------------------*/
/*			The time up: the rest of the team chosen as the		*/
/*			cursor stands										*/
/*--------------------------------------------------------------*/
static void pl_sel_sub_time_over( PLAYER_WORK *w )
{
	if( w->timer1 == 0 ){
		if( Sys->new_side & w->side_bit ){
			if( sel_w.char_no[w->pl_index] < Sys->member_num ){
				w->team_pl_type[sel_w.char_no[w->pl_index]] = w->pl_type ;
				w->team_color[sel_w.char_no[w->pl_index]] = sel_color_set( w->pl_index, sel_w.char_no[w->pl_index], 0 ) ;
				tex_req_no |= w->side_bit ;
				sel_w.cur_state[w->pl_index] = 1 ;
				if( sel_w.char_no[w->pl_index] >= Sys->member_num - 1 ) sel_w.team_side |= 1 << w->pl_index ;
				w->timer1 = 32 ;
			} else {
				sel_w.end_side |= 1 << w->pl_index ;
				sel_w.side_step[w->pl_index] = 11 ;
				if( Sys->new_side & w->side_bit ){
					if( !sel_w.char_no[w->pl_index] ) w->team_cnt = 1 ;
					else w->team_cnt = sel_w.char_no[w->pl_index] ;
				}
			}
		}
	} else if( -- w->timer1 == 28 ){
#ifdef CVS2_REV2
		if( sel_w.char_no[w->pl_index] <= Sys->member_num - 1 || ( Sys->member_num == 0 && sel_w.char_no[w->pl_index] == 0 ) ){
			if( Sys->low_mem ) load_req_player_face_once( w, sel_w.char_no[w->pl_index] ) ;
#else
		if( sel_w.char_no[w->pl_index] <= Sys->member_num - 1 ){
#endif
			sel_w.cur_state[w->pl_index] = 3 ;
			sel_w.char_no[w->pl_index] ++ ;
		}
	} else if( w->timer1 == 8 ){
		if( sel_w.char_no[w->pl_index] <= Sys->member_num - 1 ){
			sel_w.cur_state[w->pl_index] = 2 ;
			if( sel_w.char_no[w->pl_index] < Sys->member_num ) sel_next_player_set( w ) ;
		}
	} else if( w->timer1 == 1 ){
		sel_w.cur_state[w->pl_index] = 0 ;
	}
}

/*--------------------------------------------------------------*/
/*			The cursor moved along its row off a cell that		*/
/*			may not be chosen									*/
/*--------------------------------------------------------------*/
static void cursor_ck2( PLAYER_WORK *w )
{
	Sint8 x, i ;

	if( Sys->same_char != 0 ) return ;
	if( sel_char_grid[sel_w.cur[w->pl_index][1]][sel_w.cur[w->pl_index][0]] == SEL_RANDOM_C
	 || sel_char_grid[sel_w.cur[w->pl_index][1]][sel_w.cur[w->pl_index][0]] == SEL_RANDOM_S ) return ;
	x = sel_w.cur[w->pl_index][0] ;
next:
	if( x < sel_row_left[sel_w.cur[w->pl_index][1]] ){
		sel_w.cur[w->pl_index][0] ++ ;
		if( sel_w.cur[w->pl_index][0] >= 16 ) sel_w.cur[w->pl_index][0] -= 16 ;
	} else {
		sel_w.cur[w->pl_index][0] -- ;
		if( sel_w.cur[w->pl_index][0] < 0 ) sel_w.cur[w->pl_index][0] += 16 ;
	}
	if( sel_char_grid[sel_w.cur[w->pl_index][1]][sel_w.cur[w->pl_index][0]] < 0 ) goto next ;
	if( Sys->same_char != 0 ) return ;
	for( i = 0 ; i < sel_w.char_no[w->pl_index] ; i ++ ){
		if( w->team_pl_type[i] == sel_char_grid[sel_w.cur[w->pl_index][1]][sel_w.cur[w->pl_index][0]] ) goto next ;
	}
}

/*--------------------------------------------------------------*/
/*			A member's colour: col, or the next one no other	*/
/*			fighter of the same character has					*/
/*--------------------------------------------------------------*/
static Sint8 sel_color_set( int side, int no, int col )
{
	int ch ;

	ch = pl_work[side].team_pl_type[no] ;
	if( ch == -1 ) return 0 ;
	while( pl_color_ck( side, no, ch, col ) ){
		col ++ ;
		if( Sys->ex_col_flag != 0 && SEL_BIT( Sys->ex_col_enable, ch ) ) col = col % 9 ;
		else col = col % 8 ;
	}
	return col ;
}

/*--------------------------------------------------------------*/
/*			0xff if character ch in colour col is taken: by		*/
/*			the side's members before no, or by the other side	*/
/*--------------------------------------------------------------*/
static Uint8 pl_color_ck( int side, int no, int ch, int col )
{
	Sint8 *type, *color ;
	int i, other ;

	i = 0 ;
	other = side ^ 1 ;
	color = &pl_work[side].team_color[0] ;
	type = &pl_work[side].team_pl_type[0] ;
	for( ; i < no ; i ++ ){
		if( *type == ch && *color == col ) return 0xff ;
		color ++ ;
		type = type + 1 ;	/* type stepped as a sum */
	}
	color = &pl_work[other].team_color[0] ;
	type = &pl_work[other].team_pl_type[0] ;
	for( i = 0 ; i < 3 ; i ++ ){
		if( *type == ch && *color == col ) return 0xff ;
		color ++ ;
		type = type + 1 ;
	}
	return 0 ;
}

/*==============================================================*/
/*			The debug select: each side's groove, character		*/
/*			and colour by number, then the stage				*/
/*==============================================================*/
static void TextSelect( void )
{
	PLAYER_WORK *w ;
	int i ;

	switch( sel_w.end_side ){
	case 0:
	case 1:
	case 2:
		for( i = 0 ; i < 2 ; i ++ ){
			w = &pl_work[i] ;
			tex_select_sub( w ) ;
		}
		break ;
	case 3:
		sel_stage() ;
		break ;
	default:
		Sys->routine_0 ++ ;
		load_player_face( 3 ) ;
#ifdef CVS2_REV2
		if( Sys->low_mem ){
			scene_file_req( SCENE_VS ) ;
			scene_file_req( SCENE_STAGE ) ;
		}
#endif
		break ;
	}
	for( i = 0 ; i < 2 ; i ++ ){
		w = &pl_work[i] ;
		pl_sel_disp( w ) ;
	}
	sel_sw[0] = *pl_work[0].side_sw ;
	sel_sw[1] = *pl_work[1].side_sw ;
}

static void tex_select_sub( PLAYER_WORK *w )
{
	static void ( *dbg_jmp[] )( PLAYER_WORK *w ) = {
		tex_sel_sub_ck,
		tex_sel_sub_grb,
		tex_sel_sub_pl,
		tex_sel_sub_col,
		tex_sel_sub_end,
		tex_sel_sub_check,
		tex_sel_sub_pl,
		tex_sel_sub_col,
		tex_sel_sub_end,
		tex_sel_sub_check,
		tex_sel_sub_pl,
		tex_sel_sub_col,
		tex_sel_sub_end,
		tex_sel_sub_check,
		tex_sel_sub_end_ck,
		sel_dbg_dummy,
	} ;

	dbg_jmp[sel_w.side_step[w->pl_index]]( w ) ;
}

static void tex_sel_sub_ck( PLAYER_WORK *w )
{
	sel_w.side_step[w->pl_index] ++ ;
}

/*--------------------------------------------------------------*/
/*			The groove											*/
/*--------------------------------------------------------------*/
static void tex_sel_sub_grb( PLAYER_WORK *w )
{
	int old ;

	old = w->groove ;
	if( ( w->side_sw->on | w->side_sw->rep ) & KEY_LEFT ) w->groove -- ;
	else if( ( w->side_sw->on | w->side_sw->rep ) & KEY_RIGHT ) w->groove ++ ;
	if( w->groove < 0 ) w->groove += 8 ;
	if( w->groove >= 8 ) w->groove -= 8 ;
	if( w->groove != old ){
		tex_req_no |= w->side_bit + 4 ;
		CpSnd_sl_vo_Req( w->pl_index << 2, 8, 0 ) ;
	}
	if( w->side_sw->on & ( KEY_START | KEY_BUTTON ) ){
#ifdef CVS2_REV2
		w->snk_groove = groove_snk_ck( w->pl_index, w->groove ) ;
#else
		w->snk_groove = groove_snk_ck( w->groove ) ;
#endif
		sel_w.side_step[w->pl_index] ++ ;
		CpSnd_sl_vo_Req( w->pl_index * 4 + 1, 8, 0 ) ;
	}
}

/*--------------------------------------------------------------*/
/*			A member's character								*/
/*--------------------------------------------------------------*/
static void tex_sel_sub_pl( PLAYER_WORK *w )
{
	if( ( w->side_sw->on | w->side_sw->rep ) & KEY_LEFT ) w->team_pl_type[sel_w.char_no[w->pl_index]] -- ;
	else if( ( w->side_sw->on | w->side_sw->rep ) & KEY_RIGHT ) w->team_pl_type[sel_w.char_no[w->pl_index]] ++ ;
	else if( ( w->side_sw->on | w->side_sw->rep ) & KEY_UP ) w->team_pl_type[sel_w.char_no[w->pl_index]] -= 16 ;
	else if( ( w->side_sw->on | w->side_sw->rep ) & KEY_DOWN ) w->team_pl_type[sel_w.char_no[w->pl_index]] += 16 ;
	if( w->team_pl_type[sel_w.char_no[w->pl_index]] >= PL_MAX ) w->team_pl_type[sel_w.char_no[w->pl_index]] -= PL_MAX ;
	if( w->team_pl_type[sel_w.char_no[w->pl_index]] < 0 ) w->team_pl_type[sel_w.char_no[w->pl_index]] += PL_MAX ;
	if( w->side_sw->on & ( KEY_START | KEY_BUTTON ) ) sel_w.side_step[w->pl_index] ++ ;
}

/*--------------------------------------------------------------*/
/*			Its colour											*/
/*--------------------------------------------------------------*/
static void tex_sel_sub_col( PLAYER_WORK *w )
{
	if( ( w->side_sw->on | w->side_sw->rep ) & KEY_LEFT ) w->team_color[sel_w.char_no[w->pl_index]] -- ;
	else if( ( w->side_sw->on | w->side_sw->rep ) & KEY_RIGHT ) w->team_color[sel_w.char_no[w->pl_index]] ++ ;
	if( w->team_color[sel_w.char_no[w->pl_index]] >= 8 ) w->team_color[sel_w.char_no[w->pl_index]] = 0 ;
	if( w->team_color[sel_w.char_no[w->pl_index]] >= 64 ) w->team_color[sel_w.char_no[w->pl_index]] = 7 ;
	if( w->side_sw->on & ( KEY_START | KEY_BUTTON ) ){
		sel_w.side_step[w->pl_index] ++ ;
		sel_w.char_no[w->pl_index] ++ ;
	}
}

static void tex_sel_sub_end( PLAYER_WORK *w )
{
	sel_w.side_step[w->pl_index] = 14 ;
	sel_w.groove_cur[w->pl_index] = 0 ;
}

static void tex_sel_sub_check( PLAYER_WORK *w )
{
	sel_w.side_step[w->pl_index] ++ ;
}

/*--------------------------------------------------------------*/
/*			The side done										*/
/*--------------------------------------------------------------*/
static void tex_sel_sub_end_ck( PLAYER_WORK *w )
{
	sel_w.end_side |= 1 << w->pl_index ;
	sel_w.side_step[w->pl_index] ++ ;
	if( Sys->new_side & w->side_bit ){
		if( !sel_w.char_no[w->pl_index] ) w->team_cnt = 1 ;
		else w->team_cnt = sel_w.char_no[w->pl_index] ;
	}
}

static void sel_dbg_dummy( PLAYER_WORK *w )
{
}

/*--------------------------------------------------------------*/
/*			The side's choices printed							*/
/*--------------------------------------------------------------*/
static void pl_sel_disp( PLAYER_WORK *w )
{
	GTrPrint( ( w->pl_index * 100 + 6 ) * 4, 40, 9, "%2dP", w->pl_index + 1 ) ;
	if( w->groove == 0 ) GTrPrint( ( w->pl_index * 100 + 6 ) * 4, 72, 9, "GROOVE  :  C-GROOVE " ) ;
	else if( w->groove == 1 ) GTrPrint( ( w->pl_index * 100 + 6 ) * 4, 72, 9, "GROOVE  :  A-GROOVE " ) ;
	else if( w->groove == 2 ) GTrPrint( ( w->pl_index * 100 + 6 ) * 4, 72, 9, "GROOVE  :  P-GROOVE " ) ;
	else if( w->groove == 3 ) GTrPrint( ( w->pl_index * 100 + 6 ) * 4, 72, 9, "GROOVE  :  S-GROOVE " ) ;
	else if( w->groove == 4 ) GTrPrint( ( w->pl_index * 100 + 6 ) * 4, 72, 9, "GROOVE  :  N-GROOVE " ) ;
	else if( w->groove == 5 ) GTrPrint( ( w->pl_index * 100 + 6 ) * 4, 72, 9, "GROOVE  :  K-GROOVE " ) ;
	else if( w->groove == 6 ) GTrPrint( ( w->pl_index * 100 + 6 ) * 4, 72, 9, "GROOVE  :  o1-GROOVE" ) ;
	else if( w->groove == 7 ) GTrPrint( ( w->pl_index * 100 + 6 ) * 4, 72, 9, "GROOVE  :  o2-GROOVE" ) ;
	if( sel_w.side_step[w->pl_index] >= 2 ) GTrPrint( ( w->pl_index * 100 + 6 ) * 4, 104, 9, "TYPE  :  %02X", w->team_pl_type[0] ) ;
	if( sel_w.side_step[w->pl_index] >= 3 ) GTrPrint( ( w->pl_index * 100 + 6 ) * 4, 136, 9, "COLOR :  %02X", w->team_color[0] ) ;
	if( w->pl_index == 0 && sel_w.end_side >= 3 ) GTrPrint( 200, 264, 9, "STAGE :  %02X", stage_no ) ;
}

/*--------------------------------------------------------------*/
/*			The stage, by either side's stick					*/
/*--------------------------------------------------------------*/
static void sel_stage( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		w = &pl_work[i] ;
		if( ( w->side_sw->on | w->side_sw->rep ) & KEY_LEFT ) stage_no -- ;
		else if( ( w->side_sw->on | w->side_sw->rep ) & KEY_RIGHT ) stage_no ++ ;
	}
	if( stage_no >= 11 ) stage_no = 0 ;
	if( stage_no < 0 ) stage_no = 10 ;
	if( ( pl_work[0].side_sw->on | pl_work[1].side_sw->on ) & ( KEY_START | KEY_BUTTON ) ) sel_w.end_side ++ ;
}

/* the panel's cells' shapes and characters, as the select starts them */
static const Uint8 sel_panel_type_tbl[18][20] = {
	{ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
	{ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
	{ 0, 1, 3, 3, 3, 3, 3, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
	{ 0, 1, 1, 10, 11, 10, 11, 10, 11, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
	{ 0, 1, 10, 13, 14, 13, 14, 13, 14, 11, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
	{ 0, 1, 9, 14, 13, 14, 13, 14, 13, 14, 11, 7, 0, 0, 0, 0, 0, 0, 0, 0 },
	{ 0, 1, 10, 13, 14, 13, 14, 13, 14, 13, 14, 11, 7, 0, 0, 0, 0, 0, 0, 0 },
	{ 0, 1, 9, 14, 13, 14, 13, 14, 13, 14, 13, 14, 11, 7, 0, 0, 0, 0, 0, 0 },
	{ 0, 1, 5, 9, 14, 13, 14, 13, 14, 13, 14, 13, 14, 11, 7, 0, 0, 0, 0, 0 },
	{ 0, 0, 0, 5, 9, 14, 13, 14, 13, 14, 13, 14, 13, 14, 11, 7, 0, 0, 0, 0 },
	{ 0, 0, 0, 0, 5, 9, 14, 13, 14, 13, 14, 13, 14, 13, 14, 11, 7, 2, 0, 0 },
	{ 0, 0, 0, 0, 0, 5, 9, 14, 13, 14, 13, 14, 13, 14, 13, 14, 11, 2, 0, 0 },
	{ 0, 0, 0, 0, 0, 0, 5, 9, 14, 13, 14, 13, 14, 13, 14, 13, 12, 2, 0, 0 },
	{ 0, 0, 0, 0, 0, 0, 0, 5, 9, 14, 13, 14, 13, 14, 13, 14, 11, 2, 0, 0 },
	{ 0, 0, 0, 0, 0, 0, 0, 0, 5, 9, 14, 13, 14, 13, 14, 13, 12, 2, 0, 0 },
	{ 0, 0, 0, 0, 0, 0, 0, 0, 0, 5, 9, 12, 9, 12, 9, 12, 2, 2, 0, 0 },
	{ 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 4, 4, 4, 4, 4, 4, 4, 2, 0, 0 },
	{ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
} ;
static const Uint8 sel_panel_chr_tbl[18][20] = {
	{ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
	{ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
	{ 0, 0, 0, 3, 3, 3, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
	{ 0, 0, 6, 45, 45, 49, 49, 10, 10, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
	{ 0, 6, 15, 45, 48, 49, 33, 10, 13, 13, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
	{ 0, 5, 15, 1, 48, 47, 33, 6, 13, 32, 32, 7, 0, 0, 0, 0, 0, 0, 0, 0 },
	{ 0, 6, 0, 1, 44, 47, 37, 6, 8, 32, 7, 7, 7, 0, 0, 0, 0, 0, 0, 0 },
	{ 0, 5, 0, 9, 44, 35, 37, 36, 8, 12, 7, 5, 5, 7, 0, 0, 0, 0, 0, 0 },
	{ 0, 0, 5, 9, 3, 35, 2, 36, 14, 12, 11, 5, 4, 4, 7, 0, 0, 0, 0, 0 },
	{ 0, 0, 0, 5, 3, 24, 2, 28, 14, 30, 11, 20, 4, 19, 19, 7, 0, 0, 0, 0 },
	{ 0, 0, 0, 0, 5, 24, 21, 28, 26, 30, 42, 20, 43, 19, 17, 17, 7, 0, 0, 0 },
	{ 0, 0, 0, 0, 0, 5, 21, 27, 26, 29, 42, 38, 43, 41, 17, 16, 16, 7, 0, 0 },
	{ 0, 0, 0, 0, 0, 0, 5, 27, 23, 29, 39, 38, 40, 41, 18, 16, 16, 8, 0, 0 },
	{ 0, 0, 0, 0, 0, 0, 0, 5, 23, 25, 39, 34, 40, 50, 18, 31, 31, 7, 0, 0 },
	{ 0, 0, 0, 0, 0, 0, 0, 0, 5, 25, 22, 34, 51, 50, 46, 31, 31, 8, 0, 0 },
	{ 0, 0, 0, 0, 0, 0, 0, 0, 0, 5, 22, 22, 51, 51, 46, 46, 8, 0, 0, 0 },
	{ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 5, 8, 5, 8, 5, 8, 0, 0, 0, 0 },
	{ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
} ;

/* each character's cell in the grid */
static const SEL_CELL sel_char_cell[52] = {
	{  1, 5 }, {  2, 5 }, {  5, 4 }, {  3, 4 }, { 11, 4 }, { 10, 4 }, {  6, 5 }, {  9, 5 },
	{  7, 5 }, {  2, 4 }, {  6, 6 }, {  9, 4 }, {  8, 4 }, {  7, 6 }, {  7, 4 }, {  1, 6 },
	{ 14, 2 }, { 13, 3 }, { 13, 2 }, { 12, 3 }, { 10, 3 }, {  5, 3 }, {  9, 1 }, {  7, 2 },
	{  4, 3 }, {  8, 1 }, {  7, 3 }, {  6, 2 }, {  6, 3 }, {  8, 2 }, {  8, 3 }, { 14, 1 },
	{  8, 5 }, {  5, 6 }, { 10, 1 }, {  4, 4 }, {  6, 4 }, {  5, 5 }, { 10, 2 }, {  9, 2 },
	{ 11, 2 }, { 12, 2 }, {  9, 3 }, { 11, 3 }, {  3, 5 }, {  2, 6 }, { 13, 1 }, {  4, 5 },
	{  3, 6 }, {  4, 6 }, { 12, 1 }, { 11, 1 }
} ;

/*--------------------------------------------------------------*/
/*			The character of the panel's cell under a side's	*/
/*			cursor; a cell cut by a slope gives the one to		*/
/*			its left below the slope							*/
/*--------------------------------------------------------------*/
Sint8 point2id( PLAYER_WORK *w )
{
	int x, y, dx, dy ;

	x = sel_cur_pos[w->pl_index][0] ;
	y = sel_cur_pos[w->pl_index][1] ;
	dx = x & 31 ;
	dy = y & 31 ;
	switch( sel_panel_type[y / 32][x / 32] ){
	case 9:
	case 10:
	case 11:
	case 12:
		return sel_panel_chr[y / 32][x / 32] ;
	case 14:
		if( dx > 31 - dy ) return sel_panel_chr[y / 32][x / 32] ;
		return sel_panel_chr[y / 32][x / 32 - 1] ;
	case 13:
		if( dx > dy ) return sel_panel_chr[y / 32][x / 32] ;
		return sel_panel_chr[y / 32][x / 32 - 1] ;
	default:
		while( 1 ) ;
	}
}

/*--------------------------------------------------------------*/
/*			The cursor's place moved off the panel's edges and	*/
/*			corners, and onto a slope's side, by the way it		*/
/*			moved												*/
/*--------------------------------------------------------------*/
static void point_hosei( PLAYER_WORK *w, Uint8 dir )
{
	int x, y, cx, cy, dx, dy ;

	x = sel_cur_pos[w->pl_index][0] ;
	y = sel_cur_pos[w->pl_index][1] ;
next:
	cx = x & ~31 ;
	cy = y & ~31 ;
	dx = x & 31 ;
	dy = y & 31 ;
	switch( sel_panel_type[y / 32][x / 32] ){
	case 1:
		cx += 32 ;
		dx = 0 ;
		x = cx + dx ;
		y = cy + dy ;
		goto next ;
	case 2:
		cx -= 32 ;
		dx = 31 ;
		x = cx + dx ;
		y = cy + dy ;
		goto next ;
	case 3:
		cy += 32 ;
		dy = 0 ;
		x = cx + dx ;
		y = cy + dy ;
		goto next ;
	case 4:
		cy -= 32 ;
		dy = 31 ;
		x = cx + dx ;
		y = cy + dy ;
		goto next ;
	case 5:
		switch( dir ){
		case 1:
		case 2:
			cx += 32 ;
			dx = 0 ;
			break ;
		case 4:
		case 5:
			cy -= 32 ;
			dy = 31 ;
			break ;
		default:
			if( 31 - dx > dy ){
				cy -= 32 ;
				dy = 31 ;
			} else {
				cx += 32 ;
				dx = 0 ;
			}
			break ;
		}
		x = cx + dx ;
		y = cy + dy ;
		goto next ;
	case 6:
		if( dx > dy ){
			cy += 32 ;
			dy = 0 ;
		} else {
			cx += 32 ;
			dx = 0 ;
		}
		x = cx + dx ;
		y = cy + dy ;
		goto next ;
	case 7:
		switch( dir ){
		case 0:
		case 1:
			cy += 32 ;
			dy = 0 ;
			break ;
		case 5:
		case 6:
			cx -= 32 ;
			dx = 31 ;
			break ;
		default:
			if( 31 - dx < dy ){
				cy += 32 ;
				dy = 0 ;
			} else {
				cx -= 32 ;
				dx = 31 ;
			}
			break ;
		}
		x = cx + dx ;
		y = cy + dy ;
		goto next ;
	case 8:
		if( dx > dy ){
			cy -= 32 ;
			dy = 31 ;
		} else {
			cx -= 32 ;
			dx = 31 ;
		}
		x = cx + dx ;
		y = cy + dy ;
		goto next ;
	case 9:
		switch( dir ){
		case 1:
		case 2:
			if( dx < dy ){
				dx = dy + 1 ;
				if( dx > 31 ) dx = 31 ;
			}
			break ;
		case 4:
		case 5:
			if( dx < dy ){
				dy = dx - 1 ;
				if( dy < 0 ) dy = 0 ;
			}
			break ;
		default:
			if( dx < dy ){
				dx = ( dx + dy ) / 2 + 1 ;
				if( dx > 31 ) dx = 31 ;
				dy = dx - 1 ;
				if( dy < 0 ) dy = 0 ;
			}
			break ;
		}
		x = cx + dx ;
		y = cy + dy ;
		break ;
	case 10:
		switch( dir ){
		case 3:
		case 4:
			if( dx < 31 - dy ){
				dy = 32 - dx ;
				if( dy > 31 ) dy = 31 ;
			}
			break ;
		case 6:
		case 7:
			if( dx < 31 - dy ){
				dx = 30 - dy ;
				if( dx < 0 ) dx = 0 ;
			}
			break ;
		default:
			if( dx < 31 - dy ){
				dx = 31 - ( dy - dx + 31 ) / 2 ;
				if( dx < 0 ) dx = 0 ;
				dy = 32 - dx ;
				if( dy > 31 ) dy = 31 ;
			}
			break ;
		}
		x = cx + dx ;
		y = cy + dy ;
		break ;
	case 11:
		switch( dir ){
		case 0:
		case 1:
			if( dx > dy ){
				dy = dx + 1 ;
				if( dy > 31 ) dy = 31 ;
			}
			break ;
		case 5:
		case 6:
			if( dx > dy ){
				dx = dy - 1 ;
				if( dx < 0 ) dx = 0 ;
			}
			break ;
		default:
			if( dx > dy ){
				dx = ( dx + dy ) / 2 ;
				dy = dx - 1 ;
				if( dy < 0 ) dy = 0 ;
			}
			break ;
		}
		x = cx | dx ;
		y = cy | dy ;
		break ;
	case 12:
		switch( dir ){
		case 0:
		case 7:
			if( dx > 31 - dy ){
				dy = 30 - dx ;
				if( dy < 0 ) dy = 0 ;
			}
			break ;
		case 2:
		case 3:
			if( dx > 31 - dy ){
				dx = 32 - dy ;
				if( dx > 31 ) dx = 31 ;
			}
			break ;
		default:
			if( dx > 31 - dy ){
				dx = 31 - ( dy - dx + 31 ) / 2 ;
				if( dx < 0 ) dx = 0 ;
				dy = 30 - dx ;
				if( dy < 0 ) dy = 0 ;
			}
			break ;
		}
		x = cx | dx ;
		y = cy | dy ;
		break ;
	case 13:
	case 14:
		break ;
	default:
		for( ;; ) ;
	}
	sel_cur_pos[w->pl_index][0] = x ;
	sel_cur_pos[w->pl_index][1] = y ;
}

/*--------------------------------------------------------------*/
/*			The cursor moved by the stick: the way it went,		*/
/*			0xff none											*/
/*--------------------------------------------------------------*/
static Uint8 point_lever_ck( PLAYER_WORK *w )
{
	Uint8 dir ;

	dir = 0xff ;
	if( !( w->side_sw->now & ( KEY_UP | KEY_DOWN | KEY_LEFT | KEY_RIGHT ) ) ) return 0xff ;
	if( ( w->side_sw->now & ( KEY_UP | KEY_LEFT ) ) == ( KEY_UP | KEY_LEFT ) ){
		sel_cur_pos[w->pl_index][0] -= 4 ;
		sel_cur_pos[w->pl_index][1] += 4 ;
		dir = 3 ;
	} else if( ( w->side_sw->now & ( KEY_DOWN | KEY_LEFT ) ) == ( KEY_DOWN | KEY_LEFT ) ){
		sel_cur_pos[w->pl_index][0] -= 4 ;
		sel_cur_pos[w->pl_index][1] -= 4 ;
		dir = 5 ;
	} else if( ( w->side_sw->now & ( KEY_UP | KEY_RIGHT ) ) == ( KEY_UP | KEY_RIGHT ) ){
		sel_cur_pos[w->pl_index][0] += 4 ;
		sel_cur_pos[w->pl_index][1] += 4 ;
		dir = 1 ;
	} else if( ( w->side_sw->now & ( KEY_DOWN | KEY_RIGHT ) ) == ( KEY_DOWN | KEY_RIGHT ) ){
		sel_cur_pos[w->pl_index][0] += 4 ;
		sel_cur_pos[w->pl_index][1] -= 4 ;
		dir = 7 ;
	} else if( w->side_sw->now & KEY_LEFT ){
		sel_cur_pos[w->pl_index][0] -= 4 ;
		dir = 0 ;
	} else if( w->side_sw->now & KEY_RIGHT ){
		sel_cur_pos[w->pl_index][0] += 4 ;
		dir = 4 ;
	} else if( w->side_sw->now & KEY_UP ){
		sel_cur_pos[w->pl_index][1] += 4 ;
		dir = 2 ;
	} else if( w->side_sw->now & KEY_DOWN ){
		sel_cur_pos[w->pl_index][1] -= 4 ;
		dir = 6 ;
	}
	return dir ;
}

/*--------------------------------------------------------------*/
/*			The cursor moved: the character under it			*/
/*--------------------------------------------------------------*/
static Sint8 cursor_sub( PLAYER_WORK *w )
{
	Uint8 dir ;

	dir = point_lever_ck( w ) ;
	if( dir != 0xff ) point_hosei( w, dir ) ;
	return point2id( w ) ;
}

/*--------------------------------------------------------------*/
/*			1 if character ch is not yet in the side's team		*/
/*--------------------------------------------------------------*/
static Sint8 same_char_ck( PLAYER_WORK *w, Uint8 ch )
{
	int i ;

	if( Sys->same_char == 0 ){
		for( i = 0 ; i < sel_w.char_no[w->pl_index] ; i ++ ){
			if( w->team_pl_type[i] == ch ) return 0 ;
		}
	}
	return 1 ;
}

/*--------------------------------------------------------------*/
/*			A side's cursor moved on the panel, and its cell	*/
/*			on the grid set by the character under it			*/
/*--------------------------------------------------------------*/
void cursor_sub2( PLAYER_WORK *w )
{
	Uint8 ch ;

	ch = cursor_sub( w ) ;
	if( ( ch == SEL_END_C || ch == SEL_END_S ) && !sel_w.char_no[w->pl_index] ) return ;
	if( sel_char_grid[sel_char_cell[ch].y][sel_char_cell[ch].x] == -1 ) return ;
	if( sel_char_grid[sel_char_cell[ch].y][sel_char_cell[ch].x] == -128 ) return ;
	if( SEL_BIT( Sys->char_enable, ch ) && same_char_ck( w, ch ) ){
		sel_w.cur[w->pl_index][0] = sel_char_cell[ch].x ;
		sel_w.cur[w->pl_index][1] = sel_char_cell[ch].y ;
		if( sel_char_grid[sel_char_cell[ch].y][sel_char_cell[ch].x] != ch ) while( 1 ) ;
	} else if( ch == SEL_END_C || ch == SEL_END_S || ch == SEL_RANDOM_C || ch == SEL_RANDOM_S ){
		sel_w.cur[w->pl_index][0] = sel_char_cell[ch].x ;
		sel_w.cur[w->pl_index][1] = sel_char_cell[ch].y ;
	}
}

/* "select.c" End of File	*/
