/* The home game's character select: its steps, the fighters set up for it, and each side's cursor
   started on a character it may choose. */
#include "dc.h"
#include "scr.h"
#include "player.h"

extern Sint32 sel_cur_pos[2][2] ;	/* select.c: each side's cursor's place, x then y */

extern void scene_file_set( int no ) ;
extern void ex_sound_load( void ) ;
extern void load_player_face( int no ) ;
extern void sel_item00_set( void ) ;
extern void esel_work_set( void ) ;
extern void load_req_player_face( int side ) ;	/* the fighters' files queued, by their sides' bits */
extern void net_col_send( void ) ;
extern Sint8 cpu_color_get( int side, int no ) ;	/* a member's colour */
extern void next_stage_set( PLAYER_WORK *w ) ;
extern void bgm_load( Uint8 no ) ;
extern void scene_file_req( int no ) ;


void sel_side_0( PLAYER_WORK *w ) ;
void sel_side_1( PLAYER_WORK *w ) ;
void sel_side_2( PLAYER_WORK *w ) ;
void sel_side_3( PLAYER_WORK *w ) ;
void sel_side_4( PLAYER_WORK *w ) ;
void sel_side_5( PLAYER_WORK *w ) ;
void sel_side_6( PLAYER_WORK *w ) ;
void sel_side_7( PLAYER_WORK *w ) ;
void sel_side_8( PLAYER_WORK *w ) ;

int EasySelectMainMove( void ) ;
static void select_move( void ) ;
static void esel_init( void ) ;
static void esel_wait( void ) ;
static void esel_main( void ) ;
static void esel_exit( void ) ;
static void esel_ewait( void ) ;
static void esel_init_sub( void ) ;
static void sel_pl_init( PLAYER_WORK *w, int side ) ;
static void sel_cursor_init( Sint32 side ) ;
int sel_cursor_find( Sint8 side, Sint8 no ) ;
static int sel_cursor_step( int side, Sint8 dy, Sint8 dx ) ;
static void sel_side_move( PLAYER_WORK *w ) ;

/* the select's type, by Sys->home_mode */
static Sint8 sel_type_tbl[12] = { 0, 2, 1, 3, 0, 5, 4, 0 } ;

/* each side's steps, by the select's type */
static void ( *sel_side_0_tbl[] )( PLAYER_WORK *w ) = {
	sel_side_0, sel_side_1, sel_side_2, sel_side_8 } ;
static void ( *sel_side_1_tbl[] )( PLAYER_WORK *w ) = {
	sel_side_4, sel_side_0, sel_side_1, sel_side_2, sel_side_6, sel_side_8 } ;
static void ( *sel_side_2_tbl[] )( PLAYER_WORK *w ) = {
	sel_side_0, sel_side_1, sel_side_8 } ;
static void ( *sel_side_3_tbl[] )( PLAYER_WORK *w ) = {
	sel_side_4, sel_side_0, sel_side_1, sel_side_3, sel_side_7, sel_side_8 } ;
static void ( *sel_side_4_tbl[] )( PLAYER_WORK *w ) = {
	sel_side_1, sel_side_8 } ;
static void ( *sel_side_5_tbl[] )( PLAYER_WORK *w ) = {
	sel_side_5, sel_side_0, sel_side_1, sel_side_2, sel_side_8 } ;
static void ( **sel_side_tbl[] )( PLAYER_WORK *w ) = {
	sel_side_0_tbl, sel_side_1_tbl, sel_side_2_tbl, sel_side_3_tbl, sel_side_4_tbl, sel_side_5_tbl } ;

static void ( *select_tbl[] )( void ) = { esel_init, esel_wait, esel_main, esel_exit, esel_ewait } ;

const Sint8 sel_grid[12][12] = {
	{ 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52 },
	{ 52, 52, 52, 52,  0, 49, 52, 52, 52, 52, 52, 52 },
	{ 52, 52, 52,  2,  1, 11,  5, 52, 52, 52, 52, 52 },
	{ 52, 52, 10, 32, 12, 35,  7,  6, 52, 52, 52, 52 },
	{ 52, 45, 13,  8,  4, 44,  3, 47, 39, 52, 52, 52 },
	{ 52, 52, 15, 33, 36,  9, 43, 18, 40, 21, 52, 52 },
	{ 52, 52, 52, 14, 37, 48, 19, 38, 29, 28, 50, 52 },
	{ 52, 52, 52, 52, 52, 41, 42, 24, 26, 17, 16, 52 },
	{ 52, 52, 52, 52, 52, 30, 34, 27, 23, 20, 52, 52 },
	{ 52, 52, 52, 52, 52, 52, 31, 25, 22, 52, 52, 52 },
	{ 52, 52, 52, 52, 52, 52, 52, 46, 52, 52, 52, 52 },
	{ 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52, 52 },
} ;

/*==============================================================*/
/*	The select, a step of its scene: 1 once it is over			*/
/*==============================================================*/
int EasySelectMainMove( void )
{
	switch( Sys->routine_0 ){
	case 0 :
		Sys->routine_0 ++ ;
		Sys->attract_load = 0 ;
		sel_w.routine_no[0] = sel_w.routine_no[1] = sel_w.routine_no[2] = sel_w.routine_no[3] = 0 ;
		sel_w.side_step[0] = sel_w.side_step[1] = 0 ;
		Sys->char_enable[0] &= 0xffffffff ;	/* the characters masked to the first 48, a word at a time */
		Sys->char_enable[1] &= 0xffff ;
		sel_w.type = sel_type_tbl[Sys->home_mode] ;
		return 0 ;
	case 1 :
		select_move() ;
		return 0 ;
	}
	if( Sys->scene_no == 1 ) Sys->scene_no = 2 ;
	Sys->routine_0 = 0 ;
	if( sel_w.type != 4 ){
		if( !Sys->low_mem ) load_player_face( 3 ) ;
	}
	return 1 ;
}

static void select_move( void )
{
	select_tbl[sel_w.routine_no[0]]() ;
}

/* the scene set up, and the fighters */
static void esel_init( void )
{
	sel_w.routine_no[0] ++ ;
	Sys->entry_stop = 1 ;
	Work_init_all() ;
	Palette_Init() ;
	Texture_Init() ;
	load_init() ;
	cam_init( 0 ) ;
	back_color_set( 0 ) ;
	fog_init( 0 ) ;
	light_set( 0 ) ;
	scene_file_set( SCENE_DC_SELECT ) ;
	scene_load( SCENE_COMMON ) ;
	if( sel_w.type != 4 ){
		sdStreamStopN() ;
		ex_sound_load() ;
		CpSnd_na_vo_Req( 123, 8 ) ;
	}
	esel_init_sub() ;
}

/* once its files are in, the fade in, the music and the next scene's files */
static void esel_wait( void )
{
	if( LoadBusyCheck() ) return ;
	sel_w.routine_no[0] ++ ;
	if( sel_w.type == 0 ) Sys->entry_stop = 0 ;
	sel_item00_set() ;
	esel_work_set() ;
	Sys->timer4 = 30 ;
	fade_set( -1, Sys->timer4, 0 ) ;
	if( sel_w.type != 4 ){
		if( Sys->game_timer & 1 ) bgm_load( BGM_SEL1 ) ;
		else bgm_load( BGM_SEL2 ) ;
	}
	if( Sys->low_mem ){
		load_init() ;
		if( Sys->home_mode == HOME_SURVIVAL ) scene_file_req( SCENE_SURVIVAL ) ;
		else scene_file_req( SCENE_VS ) ;
		scene_file_req( SCENE_EFFECT ) ;
		scene_file_req( SCENE_FIGHT_1 ) ;
		scene_file_req( SCENE_FIGHT_2 ) ;
		load_req_player_face( 3 ) ;
		if( !Sys->home_mode ) scene_file_req( SCENE_STAGE ) ;
	}
	if( Sys->home_mode == HOME_NETWORK ) net_flag_set( 0 ) ;
	Work_move( 5 ) ;
	SysTransSet( scene_disp_e ) ;
}

/* each side choosing; a side that comes in joins */
static void esel_main( void )
{
	if( Sys->home_mode == HOME_NETWORK ){
		switch( match_IO_read() ){
		case 1 :
			match_IO_get() ;
			break ;
		case 0 :
			SysTransSet( scene_disp_e ) ;
			return ;
		case -1 :
			ret_lobby_init( 0 ) ;
			return ;
		}
	}
	Sys->game_timer ++ ;
	if( sel_w.timer > 0 && sel_w.type == 5 ) sel_w.timer -- ;
	if( sel_w.side_flag & 1 ) sel_side_move( &pl_work[0] ) ;
	if( sel_w.side_flag & 2 ) sel_side_move( &pl_work[1] ) ;
	if( sel_w.type == 0 && sel_w.side_flag != Sys->new_side ){
		if( sel_w.side_flag & 1 ){
			sel_pl_init( &pl_work[1], 1 ) ;
			menu_se_decide_side( 1 ) ;
		} else if( sel_w.side_flag & 2 ){
			sel_pl_init( &pl_work[0], 0 ) ;
			menu_se_decide_side( 0 ) ;
		}
		sel_w.side_flag |= Sys->new_side ;
	}
	Work_move( 5 ) ;
	SysTransSet( scene_disp_e ) ;
}

/* the teams set from the choices, and the fade out */
static void esel_exit( void )
{
	PLAYER_WORK *w ;
	Sint16 i ;
	Sint16 j ;

	sel_w.routine_no[0] ++ ;
	training_work.pad_swap = 0 ;
	for( i = 0 ; i < 2 ; i ++ ){
		w = &pl_work[i] ;
		if( sel_w.side_flag & w->side_bit ){
		w->load_pl_type = w->pl_type = w->team_pl_type[0] ;
		w->load_color = w->pl_color = w->team_color[0] ;
		if( Sys->member_num == 1 && Sys->round_win_max > 1 ){
			for( j = 1 ; j < Sys->round_win_max ; j ++ ){
				w->team_pl_type[j] = w->team_pl_type[0] ;
				w->team_ratio[j] = w->team_ratio[0] ;
				w->team_color[j] = w->team_color[0] ;
			}
			w->team_pl_type[j] = -1 ;
			w->team_order[j] = -1 ;
		}
		}
	}
	net_col_send() ;
	Sys->timer4 = 40 ;
	if( sel_w.type == 4 ) fade_set( -1, Sys->timer4, 1 ) ;
	else fade_set( -1, Sys->timer4, 6 ) ;
	Work_move( 5 ) ;
	SysTransSet( scene_disp_e ) ;
}

/* once the fade is over, the fighters made ready for the fight */
static void esel_ewait( void )
{
	PLAYER_WORK *w ;
	Sint16 side ;
	Sint16 i ;
	Sint16 j ;

	if( sel_w.type != 4 && -- Sys->timer4 == 0 ){
		Sys->timer4 = 0 ;
		sdStreamStopN() ;
	}
	if( fade_cnt() ){
		Work_move( 5 ) ;
		SysTransSet( scene_disp_e ) ;
		return ;
	}
	Sys->routine_0 ++ ;
	sel_w.routine_no[0] = 0 ;
	sel_w.side_flag = 0 ;
	Sys->play_side |= Sys->new_side ;
	Sys->new_side = 0 ;
	if( Sys->play_side != 3 && Sys->home_mode != HOME_TRAINING ){
		side = ( Sys->play_side & 1 ) ? 1 : 0 ;
		for( i = 0 ; i < 3 ; i ++ ) pl_work[side].team_color[i] = cpu_color_get( side, i ) ;
	}
	for( j = 0 ; j < 2 ; j ++ ){
		w = &pl_work[j] ;
		w->routine_0 = w->routine_1 = w->routine_2 = w->routine_3 = 0 ;
		w->rate_gy = w->rate_gx = w->rate_y = 0 ;
		for( i = 0 ; i < 3 ; i ++ ) w->team_order[i] = i ;
		w->team_order[i] = -1 ;
		w->team_no = 0 ;
		sel_w.ratio_sel[w->pl_index] = 0 ;
	}
	Work_chain_init( 5 ) ;
}

/* the select's work, the sides that choose and their fighters */
static void esel_init_sub( void )
{
	SEL_WORK *sw = &sel_w ;
	int side ;
	PLAYER_WORK *w ;

	sw->ratio_side = Sys->member_num ;
	sw->side_flag = 0 ;
	training_work.pad_swap = 0 ;
	if( sw->type == 1 || sw->type == 5 ){
		Sys->new_side = 3 ;
	} else if( sw->type == 4 || sw->type == 3 || sw->type == 2 ){
		Sys->new_side = Sys->pause_side ;
		sw->ratio_side = 1 ;
	}
	sw->side_flag |= Sys->new_side ;
	stage_no = 0 ;
	pl_work[0].em_w = &pl_work[1] ;
	pl_work[1].em_w = &pl_work[0] ;
	pl_work[0].side_bit = 1 ;
	pl_work[1].side_bit = 2 ;
	pl_work[0].pl_index = 0 ;
	pl_work[1].pl_index = 1 ;
	if( sel_w.type == 4 ){
		pl_work[0].side_sw = &sw_work[0] ;
		pl_work[1].side_sw = &sw_work[1] ;
	}
	sw->timer = 0xffff ;
	if( sel_w.type == 5 ) sw->timer = 600 ;
	for( side = 0 ; side < 2 ; side ++ ){
		w = &pl_work[side] ;
		if( ( Sys->new_side & w->side_bit ) || sw->type == 3 ){
			sel_pl_init( w, side ) ;
			if( ( sw->side_flag | Sys->play_side ) != 3 && sw->type != 3 ) next_stage_set( &pl_work[side] ) ;
		}
	}
	if( sw->type == 0 && Sys->play_side ){
		if( Sys->play_side & 1 ) side = 0 ;
		else side = 1 ;
		pl_work[side].rate_y = 6 ;
		pl_work[side].routine_0 = 0 ;
		sw->side_step[side] = 3 ;
		stage_no = Rnd() % 7 ;
	}
}

/* a side's fighter and cursor, before it chooses */
static void sel_pl_init( PLAYER_WORK *w, int side )
{
	SEL_WORK *sw = &sel_w ;
	Sint16 i ;

	sel_cursor_init( side ) ;
	sw->random_char[side] = 0 ;
	sw->ratio_sel[side] = 0 ;
	sw->side_timer[side] = 4 ;
	sw->cur_state[side] = 0 ;
	Sys->handicap[side] = 8 ;
	sel_cur_pos[side][1] = 24 ;
	sel_cur_pos[side][0] = 24 ;
	w->pl_index = side ;
	w->side_bit = 1 << side ;
	w->routine_0 = w->routine_1 = w->routine_2 = w->routine_3 = 0 ;
	w->groove = 0 ;
	w->unk_53d = 0 ;
	w->team_cnt = 0 ;
	w->snk_groove = 0 ;
	w->rate_gx = 0 ;
	w->rate_gy = 0 ;
	w->rate_y = 7 ;
	for( i = 0 ; i < 3 ; i ++ ){
		w->team_pl_type[i] = -1 ;
		w->team_ratio[i] = 3 ;
		w->team_ratio[i] = 1 ;
		w->team_color[i] = -1 ;
		w->team_order[i] = i ;
	}
	w->team_pl_type[i] = -1 ;
	w->team_order[i] = -1 ;
	w->pl_type = w->team_pl_type[0] = sw->char_no[side] ;
	Sys->join_flag = 0 ;
	Sys->pl_stop = 0 ;
}

/* a side's cursor, on its character if it has one, else on its start or the nearest it may
   choose */
static void sel_cursor_init( Sint32 side )
{
	Uint32 mask[2] ;
	Sint8 pos[4] = { 1, 4, 7, 10 } ;
	Sint8 no ;
	Sint8 y, x ;
	Sint8 dy, dx ;
	int i ;

	if( Sys->start_char[side] >= 0 ){
		sel_cursor_find( side, Sys->start_char[side] ) ;
		return ;
	}
	y = sel_w.cur[side][1] = pos[side * 2] ;
	x = sel_w.cur[side][0] = pos[side * 2 + 1] ;
	no = sel_grid[y][x] ;
	sel_w.char_no[side] = no ;
	if( Sys->char_enable[no / 32] & ( 1 << ( no % 32 ) ) ) return ;
	dy = dx = ( side == 0 ) ? 1 : -1 ;
	if( sel_cursor_step( side, dy, dx ) ) return ;
	if( sel_cursor_step( side, 1, -1 ) ) return ;
	if( !side ){
		mask[0] = Sys->char_enable[0] & 0xffff ;
		mask[1] = Sys->char_enable[1] & 0xb03b ;
	} else {
		mask[0] = Sys->char_enable[0] & 0xffff0000 ;
		mask[1] = Sys->char_enable[1] & 0x4fc4 ;
	}
	for( i = 0 ; i < 48 ; i ++ ){
		if( ( mask[i / 32] & ( 1 << ( i % 32 ) ) ) && sel_cursor_find( side, i ) ) return ;
	}
	for( i = 0 ; i < 48 ; i ++ ){
		if( ( Sys->char_enable[i / 32] & ( 1 << ( i % 32 ) ) ) && sel_cursor_find( side, i ) ) return ;
	}
}

/* a side's cursor put on a character: 0 if the grid has it nowhere */
int sel_cursor_find( Sint8 side, Sint8 no )
{
	Sint8 y ;
	Sint8 x ;

	for( y = 0 ; y < 12 ; y ++ ){
		for( x = 0 ; x < 12 ; x ++ ){
			if( sel_grid[y][x] == no ){
				sel_w.cur[side][1] = y ;
				sel_w.cur[side][0] = x ;
				sel_w.char_no[side] = no ;
				return 1 ;
			}
		}
	}
	return 0 ;
}

/* a side's cursor moved a step at a time until it is on a character it may choose: 0 if it runs off
   the grid's characters first */
static int sel_cursor_step( int side, Sint8 dy, Sint8 dx )
{
	Sint8 y ;
	Sint8 x ;
	Sint8 no ;
	int i ;

	y = sel_w.cur[side][1] ;
	x = sel_w.cur[side][0] ;
	for( i = 0 ; i < 12 ; i ++ ){
		y += dy ;
		x += dx ;
		no = sel_grid[y][x] ;
		if( no == SEL_DC_NONE ) return 0 ;
		if( Sys->char_enable[no / 32] & ( 1 << ( no % 32 ) ) ){
			sel_w.cur[side][1] = y ;
			sel_w.cur[side][0] = x ;
			sel_w.char_no[side] = no ;
			return 1 ;
		}
	}
	return 0 ;
}

/* a side's step, by the select's type */
static void sel_side_move( PLAYER_WORK *w )
{
	sel_side_tbl[sel_w.type][sel_w.side_step[w->pl_index]]( w ) ;
}
