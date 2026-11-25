/* The home game's survival: the screen between its fights, with the faces beaten and the next,
   the fighters it picks, and its end, with the time and the score. */
#include "dc.h"
#include "scr.h"
#include "player.h"

/* a colour, without its alpha */
typedef struct SURV_COL {
	Float	r, g, b;
} SURV_COL;

extern void sel_back_set( void ) ;
extern int groove_snk_ck( int side, int groove ) ;	/* 1 for the S, N and K grooves, and for a side's edited one like them */
extern Sint8 cpu_color_get( int side, int no ) ;	/* a member's colour */
extern int sprintf( char *s, const char *format, ... ) ;
extern void *memset( void *s, int c, unsigned long n ) ;

void surv_next_task( void ) ;
void surv_end_task( void ) ;
void surv_enemy_set( PLAYER_WORK *pl ) ;
static void surv_next_obj_set( void ) ;
static void surv_end_obj_set( void ) ;
void surv_obj_main( PLAYER_WORK *w ) ;
void surv_obj_0( PLAYER_WORK *w ) ;
void surv_obj_1( PLAYER_WORK *w ) ;
void surv_obj_2( PLAYER_WORK *w ) ;
void surv_obj_3( PLAYER_WORK *w ) ;
void surv_obj_4( PLAYER_WORK *w ) ;
static void surv_face_set( PLAYER_WORK *w, PLAYER_WORK *pl ) ;
void surv_obj_8( PLAYER_WORK *w ) ;
void surv_obj_9( PLAYER_WORK *w ) ;
void surv_obj_10( PLAYER_WORK *w ) ;
void surv_obj_11( PLAYER_WORK *w ) ;
void surv_obj_12( PLAYER_WORK *w ) ;
void surv_obj_13( PLAYER_WORK *w ) ;

/* the characters a ten's fighters are picked from, and its last one's */
Sint8 surv_chr_tbl[40] = {
	0, 1, 2, 3, 4, 5, 6, 7, 8, 9,
	11, 12, 14, 16, 17, 18, 19, 20, 21, 23,
	24, 26, 27, 28, 29, 30, 32, 33, 34, 35,
	36, 37, 38, 39, 40, 41, 42, 43, 44, 47,
} ;
Sint8 surv_boss_tbl[8] = {
	15, 31, 13, 25, 22, 10, 45, 46,
} ;

/* the ratio match's fighters, in turn: 48 for each of four orders */
Sint8 surv_enemy_tbl[4 * 48] = {
	40, 36, 27, 33, 28, 12, 19, 15, 7, 41, 11, 23, 1, 21, 14, 25,
	26, 5, 24, 35, 39, 4, 29, 13, 3, 34, 2, 30, 6, 43, 32, 22,
	38, 8, 17, 44, 20, 0, 18, 10, 47, 42, 37, 31, 9, 16, 45, 46,
	35, 38, 7, 34, 11, 26, 32, 31, 27, 37, 28, 8, 17, 6, 30, 13,
	12, 29, 4, 40, 47, 24, 5, 25, 18, 33, 20, 14, 21, 9, 19, 10,
	36, 23, 1, 42, 2, 16, 3, 22, 39, 44, 41, 15, 43, 0, 46, 45,
	34, 11, 27, 5, 26, 47, 20, 35, 21, 2, 38, 4, 40, 1, 14, 36,
	17, 3, 18, 0, 24, 6, 19, 37, 28, 7, 39, 12, 29, 33, 16, 44,
	42, 32, 30, 8, 31, 9, 43, 10, 23, 13, 25, 41, 22, 15, 46, 45,
	33, 28, 7, 29, 12, 39, 2, 40, 6, 20, 36, 24, 35, 17, 30, 38,
	1, 18, 3, 16, 4, 21, 32, 41, 11, 27, 47, 26, 5, 34, 0, 42,
	44, 19, 14, 23, 15, 25, 13, 22, 8, 43, 9, 37, 10, 31, 45, 46,
} ;

Sint8 surv_list[10] ;	/* the ten's fighters, in turn */
Sint8 surv_old[10] ;	/* the ten before */
Sint8 unk_8C26526C[10] ;
Sint8 surv_prize_flag ;	/* set once survival is over with a prize: the screen darkens behind it */
char surv_str[16] ;	/* the time, then the score, as digits */

/****************************************************************/
/*			Between survival's fights							*/
/****************************************************************/
void surv_next_task( void )
{
	PLAYER_WORK *pl ;

	switch( Sys->routine_1 ){
	case 0:
		if( load_ck() ) return ;
		fade_set( -1, 16, 5 ) ;
		Palette_Init() ;
		Texture_Init() ;
		work_init() ;
		cam_init( 0 ) ;
		back_color_set( 0 ) ;
		light_set( 0 ) ;
		fog_set( 0 ) ;
		if( Sys->low_mem ){
			pl_file_load( 3 - Sys->pause_side ) ;
			scene_load( SCENE_SURVIVAL ) ;
			scene_load( SCENE_COMMON ) ;
			scene_file_req( SCENE_STAGE ) ;
			if( Sys->pause_side & 1 ){
				pl_data_req( &pl_work[1], pl_work[1].team_pl_type[0], 0 ) ;
				if( !pl_work[0].surv_win_cnt ) pl_data_req( &pl_work[0], pl_work[0].team_pl_type[0], 0 ) ;
			}
			if( Sys->pause_side & 2 ){
				pl_data_req( &pl_work[0], pl_work[0].team_pl_type[0], 0 ) ;
				if( !pl_work[1].surv_win_cnt ) pl_data_req( &pl_work[1], pl_work[1].team_pl_type[0], 0 ) ;
			}
		} else {
			scene_file_set( SCENE_SURVIVAL ) ;
			scene_load( SCENE_COMMON ) ;
		}
		stg_sound_load() ;
		Sys->routine_1 ++ ;
		Sys->routine_2 = 0 ;
		Sys->routine_3 = 0 ;
		Sys->exit_flag = 0 ;
		Sys->timer3 = 0 ;
		Sys->timer4 = 0 ;
		Sys->timer5 = 0 ;
		Sys->timer6 = 0 ;
		Sys->timer7 = 0 ;
		if( Sys->battle_type ){
			pl = ( Sys->play_side == 1 ) ? &pl_work[0] : &pl_work[1] ;
			if( pl->game_flag & 8 ){
				if( pl->stage_cnt % 10 == 0 ) Sys->timer7 = 1 ;
			} else pl->game_flag |= 8 ;
		}
		se_req( 123, 8 ) ;
		bgm_load( BGM_VS ) ;
		surv_next_obj_set() ;
		break ;
	case 1:
		if( fade_cnt() ) break ;
		Sys->routine_1 ++ ;
		Sys->timer3 = 600 ;
	case 2:
		if( any_sw_ck() && !load_ck() ) Sys->routine_1 = 3 ;
		if( -- Sys->timer3 < 0 ) Sys->routine_1 = 3 ;
		break ;
	case 3:
		fade_set( 0, 32, 6 ) ;
		Sys->routine_1 ++ ;
		break ;
	case 4:
		if( fade_cnt() ) break ;
		pl = &pl_work[0] ;
		pl->load_pl_type = pl->team_pl_type[pl->team_order[0]] ;
		pl->load_color = pl->team_color[pl->team_order[0]] ;
		pl->load_dm_rate = pl->team_ratio[pl->team_order[0]] ;
		pl = &pl_work[1] ;
		pl->load_pl_type = pl->team_pl_type[pl->team_order[0]] ;
		pl->load_color = pl->team_color[pl->team_order[0]] ;
		pl->load_dm_rate = pl->team_ratio[pl->team_order[0]] ;
		work_init() ;
		Sys->routine_0 ++ ;
		Sys->routine_1 = 0 ;
		stream_stop() ;
	case 5:
	case 6:
		break ;
	}
	work_list_move( 5 ) ;
	SysTransSet( scene_disp_e ) ;
}

/****************************************************************/
/*			Survival's end										*/
/****************************************************************/
void surv_end_task( void )
{
	PLAYER_WORK *pl ;

	pl = ( Sys->entry_side == 1 ) ? &pl_work[0] : &pl_work[1] ;
	switch( Sys->routine_1 ){
	case 0:
		if( load_ck() ) return ;
		surv_prize_flag = 0 ;
		if( Sys->play_side && !Sys->ending_flag ){
			work_init() ;
			Sys->routine_0 = 0 ;
			Sys->routine_1 = 0 ;
			Sys->routine_2 = 0 ;
			Sys->timer3 = 0 ;
			Sys->timer4 = 0 ;
			Sys->timer5 = 0 ;
			Sys->entry_stop = 1 ;
			stream_stop() ;
			break ;
		}
		Sys->routine_1 ++ ;
		Sys->name_stop = 1 ;
		fade_set( -1, 16, 5 ) ;
		Palette_Init() ;
		Texture_Init() ;
		work_init() ;
		cam_init( 0 ) ;
		back_color_set( 0 ) ;
		light_set( 0 ) ;
		fog_set( 0 ) ;
		stg_sound_load() ;
		if( Sys->low_mem ){
			scene_load( SCENE_SURVIVAL ) ;
			scene_load( SCENE_COMMON ) ;
			scene_file_req( SCENE_RESULT_1 ) ;
			scene_file_req( SCENE_RESULT_2 ) ;
		} else {
			scene_file_set( SCENE_SURVIVAL ) ;
			scene_load( SCENE_COMMON ) ;
		}
		surv_end_obj_set() ;
		bgm_load( BGM_WIN5 ) ;
		if( Sys->battle_type != BATTLE_SINGLE && Sys->ending_flag && !option_w.point_free ){
			if( option_w.edit_open ) Sys->new_open |= 0x10 ;
			else {
				option_w.point_free = 1 ;
				Sys->new_open &= ~0x10 ;
			}
		}
		break ;
	case 1:
		if( fade_cnt() ) break ;
		Sys->routine_1 ++ ;
		Sys->timer3 = 600 ;
	case 2:
		if( Sys->timer6 ){
			Sys->routine_1 ++ ;
			Sys->timer7 = 16 ;
		}
		break ;
	case 3:
		if( -- Sys->timer7 < 0 ){
			Sys->timer6 = 2 ;
			Sys->routine_1 ++ ;
			if( Sys->ending_flag || Sys->battle_type && pl->surv_win_cnt > 99 ) surv_prize_flag = 1 ;
		}
		break ;
	case 4:
		if( entry_sw_ck() && !load_ck() ) Sys->routine_1 ++ ;
		break ;
	case 5:
		work_init() ;
		Sys->scene_no = 5 ;
		Sys->routine_0 = Sys->routine_1 = 0 ;
		break ;
	}
	work_list_move( 5 ) ;
	work_list_move( 6 ) ;
	SysTransSet( scene_disp_c ) ;
}

/* the next fighter for pl's opponent: from the ratio match's order, or from a ten picked at random,
   with the stage */
void surv_enemy_set( PLAYER_WORK *pl )
{
	PLAYER_WORK *em ;
	int old, chr ;
	int i, j, flag ;

	em = pl->em_w ;
	if( Sys->battle_type == BATTLE_RATIO ){
		old = stage_no ;
		do {
			stage_no = random() % 7 ;
		} while( stage_no == old ) ;
		chr = surv_enemy_tbl[( pl->com_team_no & 3 ) * 48 + pl->stage_cnt] ;
	} else {
		if( pl->stage_cnt == 50 ) pl->stage_cnt = 0 ;
		if( pl->stage_cnt % 10 == 0 ){
			if( pl->stage_cnt ){
				for( i = 0 ; i < 10 ; i ++ ) surv_old[i] = surv_list[i] ;
			}
			for( i = 0 ; i < 9 ; i ++ ){
				chr = surv_chr_tbl[random() % 40] ;
				while( 1 ){
					flag = 0 ;
					for( j = 0 ; j < i ; j ++ ){
						if( surv_list[j] == chr ) flag = 1 ;
					}
					if( !flag ) break ;
					chr = surv_chr_tbl[random() % 40] ;
				}
				surv_list[i] = chr ;
			}
			if( pl->stage_cnt == 40 ) surv_list[9] = ( random() & 1 ) ? 45 : 46 ;
			else surv_list[9] = surv_boss_tbl[random() % 6] ;
		}
		chr = surv_list[pl->stage_cnt % 10] ;
		old = stage_no ;
		while( 1 ){
			stage_no = random() % 7 ;
			if( stage_no != old ) break ;
		}
	}
	switch( chr ){
	case 15:
	case 31:
		stage_no = 8 ;
		break ;
	case 45:
	case 46:
		stage_no = 9 ;
		break ;
	}
	em->team_cnt = 1 ;
	em->groove = random() % 6 ;
	em->snk_groove = groove_snk_ck( em->pl_index, em->groove ) ;
	em->team_pl_type[0] = chr ;
	em->team_order[0] = 0 ;
	em->team_color[0] = cpu_color_get( em->pl_index, 0 ) ;
	em->team_ratio[0] = 1 ;
	for( i = 1 ; i < 3 ; i ++ ){
		em->team_pl_type[i] = -1 ;
		em->team_order[i] = -1 ;
		em->team_color[i] = -1 ;
		em->team_ratio[i] = -1 ;
	}
	if( 0 ) em->team_pl_type[0] = surv_chr_tbl[0] ;	/* left out of the build */
}

/* the screen's works: the grid of faces, or the ten's */
static void surv_next_obj_set( void )
{
	/* each: its model, kind, type, sub_type, place, rate_y and size */
	static Uint8 ratio_tbl[] = {
		0, 0, 0, 0, 0, 0, 0, 0,
		6, 1, 0, 0, 0, 0, 1, 0,
		6, 1, 0, 1, 1, 0, 1, 0,
		6, 1, 0, 2, 2, 0, 1, 0,
		6, 1, 0, 3, 3, 0, 1, 0,
		6, 1, 0, 4, 4, 0, 1, 0,
		6, 1, 0, 5, 5, 0, 1, 0,
		6, 1, 1, 0, 6, 0, 1, 0,
		6, 1, 1, 1, 7, 0, 1, 0,
		6, 1, 1, 2, 8, 0, 1, 0,
		6, 1, 1, 3, 9, 0, 1, 0,
		6, 1, 1, 4, 10, 0, 1, 0,
		6, 1, 1, 5, 11, 0, 1, 0,
		6, 1, 2, 0, 12, 0, 1, 0,
		6, 1, 2, 1, 13, 0, 1, 0,
		6, 1, 2, 2, 14, 0, 1, 0,
		6, 1, 2, 3, 15, 0, 1, 0,
		6, 1, 2, 4, 16, 0, 1, 0,
		6, 1, 2, 5, 17, 0, 1, 0,
		6, 1, 3, 0, 18, 0, 1, 0,
		6, 1, 3, 1, 19, 0, 1, 0,
		6, 1, 3, 2, 20, 0, 1, 0,
		6, 1, 3, 3, 21, 0, 1, 0,
		6, 1, 3, 4, 22, 0, 1, 0,
		6, 1, 3, 5, 23, 0, 1, 0,
		6, 1, 4, 0, 24, 0, 1, 0,
		6, 1, 4, 1, 25, 0, 1, 0,
		6, 1, 4, 2, 26, 0, 1, 0,
		6, 1, 4, 3, 27, 0, 1, 0,
		6, 1, 4, 4, 28, 0, 1, 0,
		6, 1, 4, 5, 29, 0, 1, 0,
		6, 1, 5, 0, 30, 0, 1, 0,
		6, 1, 5, 1, 31, 0, 1, 0,
		6, 1, 5, 2, 32, 0, 1, 0,
		6, 1, 5, 3, 33, 0, 1, 0,
		6, 1, 5, 4, 34, 0, 1, 0,
		6, 1, 5, 5, 35, 0, 1, 0,
		6, 1, 6, 0, 36, 0, 1, 0,
		6, 1, 6, 1, 37, 0, 1, 0,
		6, 1, 6, 2, 38, 0, 1, 0,
		6, 1, 6, 3, 39, 0, 1, 0,
		6, 1, 6, 4, 40, 0, 1, 0,
		6, 1, 6, 5, 41, 0, 1, 0,
		6, 1, 7, 0, 42, 0, 1, 0,
		6, 1, 7, 1, 43, 0, 1, 0,
		6, 1, 7, 2, 44, 0, 1, 0,
		6, 1, 7, 3, 45, 0, 1, 0,
		6, 1, 7, 4, 46, 0, 1, 0,
		6, 1, 7, 5, 47, 0, 1, 0,
		14, 1, 0, 0, 48, 0, 0, 0,
		15, 1, 1, 1, 49, 0, 0, 0,
		16, 1, 2, 2, 50, 0, 0, 0,
		17, 1, 3, 3, 51, 0, 0, 0,
		18, 1, 4, 4, 52, 0, 0, 0,
		19, 1, 5, 5, 53, 0, 0, 0,
		20, 1, 6, 6, 54, 0, 0, 0,
		21, 1, 7, 7, 55, 0, 0, 0,
		1, 2, 0, 0, 56, 0, 0, 0,
		2, 2, 1, 0, 69, 0, 0, 0,
		3, 2, 2, 0, 57, 0, 0, 0,
		4, 2, 3, 0, 58, 0, 0, 0,
		5, 2, 4, 0, 58, 0, 0, 0,
		12, 3, 0, 0, 0, 0, 0, 0,
		13, 3, 1, 0, 0, 0, 0, 0,
	} ;
	static Uint8 ten_tbl[] = {
		22, 0, 0, 0, 0, 0, 0, 0,
		1, 2, 0, 0, 56, 0, 0, 0,
		2, 2, 1, 0, 69, 0, 0, 0,
		3, 2, 2, 0, 57, 0, 0, 0,
		4, 2, 3, 0, 58, 0, 0, 0,
		5, 2, 4, 0, 58, 0, 0, 0,
		6, 4, 0, 0, 59, 0, 1, 0,
		6, 4, 0, 0, 60, 1, 1, 0,
		6, 4, 0, 0, 61, 2, 1, 0,
		6, 4, 1, 0, 62, 3, 1, 0,
		6, 4, 1, 0, 63, 4, 1, 0,
		6, 4, 1, 0, 64, 5, 1, 0,
		6, 4, 2, 0, 65, 6, 1, 0,
		6, 4, 2, 0, 66, 7, 1, 0,
		6, 4, 2, 0, 67, 8, 1, 0,
		6, 4, 2, 0, 68, 9, 1, 0,
		9, 4, 0, 1, 59, 0, 1, 0,
		9, 4, 0, 1, 60, 1, 1, 0,
		9, 4, 0, 1, 61, 2, 1, 0,
		9, 4, 1, 1, 62, 3, 1, 0,
		9, 4, 1, 1, 63, 4, 1, 0,
		9, 4, 1, 1, 64, 5, 1, 0,
		9, 4, 2, 1, 65, 6, 1, 0,
		9, 4, 2, 1, 66, 7, 1, 0,
		9, 4, 2, 1, 67, 8, 1, 0,
		9, 4, 2, 1, 68, 9, 1, 0,
		23, 4, 0, 0, 70, 0, 0, 0,
		24, 4, 0, 0, 71, 1, 0, 0,
		25, 4, 0, 0, 72, 2, 0, 0,
		26, 4, 1, 0, 73, 3, 0, 0,
		27, 4, 1, 0, 74, 4, 0, 0,
		28, 4, 1, 0, 75, 5, 0, 0,
		29, 4, 2, 0, 76, 6, 0, 0,
		30, 4, 2, 0, 77, 7, 0, 0,
		31, 4, 2, 0, 78, 8, 0, 0,
		32, 4, 2, 0, 79, 9, 0, 0,
		12, 3, 0, 0, 59, 0, 0, 0,
		13, 3, 1, 0, 59, 0, 0, 0,
	} ;
	PLAYER_WORK *w ;
	Uint8 *p ;
	int i, max ;

	sel_back_set() ;
	if( Sys->battle_type == BATTLE_RATIO ){
		p = ratio_tbl ;
		max = 64 ;
	} else {
		p = ten_tbl ;
		max = 38 ;
	}
	for( i = 0 ; i < max ; i ++, p ++ ){
		if( ( w = work_get( 0, 5, 0 ) ) == 0 ) return ;
		w->work_func = surv_obj_main ;
		w->disp_flag = 1 ;
		w->routine_3 = *p ++ ;
		w->obj_no = w->routine_3 ;
		w->obj = scene_head->obj[w->routine_3] ;
		w->sub_no = *p ++ ;
		w->type = *p ++ ;
		w->sub_type = *p ++ ;
		w->rate_x = *p ++ ;
		w->rate_y = *p ++ ;
		w->rate_gx = *p ++ ;
		w->ef_w = ( Sys->play_side == 1 ) ? &pl_work[0] : &pl_work[1] ;
	}
}

/* survival's end's works: the time and the score in digits, and the rest */
static void surv_end_obj_set( void )
{
	static Uint8 end_tbl[] = {
		33, 0, 0, 0, 0, 0, 0, 0,
		34, 12, 0, 0, 80, 0, 0, 0,
		37, 12, 0, 0, 81, 0, 0, 0,
		40, 12, 0, 0, 82, 0, 0, 0,
		35, 8, 0, 0, 1, 0, 0, 0,
		36, 8, 1, 1, 1, 0, 0, 0,
		38, 8, 0, 2, 0, 0, 0, 0,
		38, 8, 1, 3, 0, 0, 0, 0,
		41, 9, 0, 0, 0, 0, 0, 0,
		41, 9, 1, 0, 0, 0, 0, 0,
		41, 9, 2, 0, 0, 0, 0, 0,
		51, 9, 3, 0, 0, 0, 0, 0,
		52, 9, 4, 0, 0, 0, 0, 0,
		39, 9, 5, 0, 0, 0, 0, 0,
		71, 11, 0, 0, 0, 0, 0, 0,
		73, 10, 0, 0, 0, 0, 0, 0,
		74, 10, 1, 0, 0, 0, 0, 0,
		75, 11, 2, 0, 0, 0, 0, 0,
		72, 11, 1, 0, 0, 0, 0, 0,
	} ;
	PLAYER_WORK *w, *pl ;
	Uint8 *p ;
	int i, h, m, cs, time, num ;
	Sint16 no ;
	char *str ;
	int flag ;

	pl = ( Sys->entry_side == 1 ) ? &pl_work[0] : &pl_work[1] ;
	Sys->timer4 = pl->surv_win_cnt ;
	Sys->timer5 = 0 ;
	Sys->timer6 = 0 ;
	sel_back_set() ;
	time = Sys->surv_time ;
	h = time / 3600 ;
	m = ( time - h * 3600 ) / 60 ;
	cs = time - h * 3600 - m * 60 ;
	cs = cs / 60.0f * 100.0f ;
	if( h > 99 ){
		h = 99 ;
		m = 59 ;
		cs = 99 ;
	}
	sprintf( surv_str, "%03d%02d%02d", h, m, cs ) ;
	for( i = 0 ; i < 9 ; i ++ ){
		if( ( w = work_get( 0, 5, 0 ) ) == 0 ) return ;
		w->work_func = surv_obj_main ;
		w->disp_flag = 1 ;
		w->sub_no = 0 ;
		w->type = i ;
		w->obj_flag |= OBJ_POS ;
		w->pos.z = -9.22f ;
		w->obj_no = no = i + 53 ;
		w->obj = scene_head->obj[no] ;
		if( i < 7 ){
			w->obj_flag |= OBJ_UV_SCROLL ;
			w->scroll_u = ( surv_str[i] - '0' ) * 0.09375f ;
		}
	}
	memset( surv_str, 0, sizeof( surv_str ) ) ;
	sprintf( surv_str, "%08d", pl->gp_point ) ;
	flag = 0 ;
	str = &surv_str[0] ;
	for( i = 0 ; i < 9 ; i ++ ){
		if( ( w = work_get( 0, 5, 0 ) ) == 0 ) return ;
		w->work_func = surv_obj_main ;
		w->disp_flag = 1 ;
		w->sub_no = 0 ;
		w->type = i ;
		w->obj_flag |= OBJ_POS ;
		w->pos.z = -9.3f ;
		w->obj_no = no = i + 62 ;
		w->obj = scene_head->obj[no] ;
		switch( i ){
		case 0:
			if( str[0] != '-' ) w->disp_flag = 0 ;
			break ;
		case 8:
			break ;
		default:
			w->obj_flag |= OBJ_UV_SCROLL ;
			if( !flag ){
				if( surv_str[i] - '0' ) flag = 1 ;
				else w->disp_flag = 0 ;
			}
			w->scroll_u = ( surv_str[i] - '0' ) * 0.0546875f ;
			break ;
		}
	}
	p = end_tbl ;
	num = 19 ;	/* its rows */
	for( i = 0 ; i < num ; i ++, p ++ ){
		if( ( w = work_get( 0, 5, 1 ) ) == 0 ) return ;
		w->work_func = surv_obj_main ;
		w->disp_flag = 1 ;
		w->routine_3 = *p ++ ;
		w->sub_no = *p ++ ;
		w->type = *p ++ ;
		w->sub_type = *p ++ ;
		w->rate_x = *p ++ ;
		w->rate_y = *p ++ ;
		w->rate_gx = *p ++ ;
		if( w->sub_no != 13 ){
			w->obj_no = w->routine_3 ;
			w->obj = scene_head->obj[w->routine_3] ;
		} else w->disp_flag = 0 ;
		w->ef_w = pl ;
	}
	if( ( w = work_get( 0, 5, 1 ) ) == 0 ) return ;
	w->work_func = surv_obj_main ;
	w->disp_flag = 1 ;
	w->sub_no = 13 ;
	w->obj_flag = OBJ_POS | OBJ_TRNSL | OBJ_FADE | OBJ_BOX_R ;
	w->pos.z = -8.9f ;
	w->col.a = 0.5f ;
	w->col.r = 0.0f ;
	w->col.g = 0.0f ;
	w->col.b = 0.0f ;
}

/* the places of the faces and digits, and their sizes */
VEC3 surv_pos[83] = {
	{ -7.4779f, 11.6357f, -9.05f },	/* 0 */
	{ -5.7798f, 11.6357f, -9.05f },	/* 1 */
	{ -4.0817f, 11.6357f, -9.05f },	/* 2 */
	{ -2.3836f, 11.6357f, -9.05f },	/* 3 */
	{ -0.6885f, 11.6357f, -9.05f },	/* 4 */
	{ 1.0126f, 11.6357f, -9.05f },	/* 5 */
	{ -6.6249f, 10.7797f, -9.05f },	/* 6 */
	{ -4.9268f, 10.7797f, -9.05f },	/* 7 */
	{ -3.2287f, 10.7797f, -9.05f },	/* 8 */
	{ -1.5306f, 10.7797f, -9.05f },	/* 9 */
	{ 0.1675f, 10.7797f, -9.05f },	/* 10 */
	{ 1.8656f, 10.7797f, -9.05f },	/* 11 */
	{ -5.7716f, 9.9247f, -9.05f },	/* 12 */
	{ -4.0735f, 9.9247f, -9.05f },	/* 13 */
	{ -2.3754f, 9.9247f, -9.05f },	/* 14 */
	{ -0.6773f, 9.9247f, -9.05f },	/* 15 */
	{ 1.0208f, 9.9247f, -9.05f },	/* 16 */
	{ 2.7189f, 9.9247f, -9.05f },	/* 17 */
	{ -4.9286f, 9.0779f, -9.05f },	/* 18 */
	{ -3.2205f, 9.0779f, -9.05f },	/* 19 */
	{ -1.5224f, 9.0779f, -9.05f },	/* 20 */
	{ 0.1757f, 9.0779f, -9.05f },	/* 21 */
	{ 1.8739f, 9.0779f, -9.05f },	/* 22 */
	{ 3.572f, 9.0779f, -9.05f },	/* 23 */
	{ -4.0651f, -11.7783f, -9.05f },	/* 24 */
	{ -2.367f, -11.7783f, -9.05f },	/* 25 */
	{ -0.6689f, -11.7783f, -9.05f },	/* 26 */
	{ 1.0292f, -11.7783f, -9.05f },	/* 27 */
	{ 2.7273f, -11.7783f, -9.05f },	/* 28 */
	{ 4.4254f, -11.7783f, -9.05f },	/* 29 */
	{ -3.2122f, -12.624f, -9.05f },	/* 30 */
	{ -1.5141f, -12.624f, -9.05f },	/* 31 */
	{ 0.184f, -12.624f, -9.05f },	/* 32 */
	{ 1.8821f, -12.624f, -9.05f },	/* 33 */
	{ 3.5803f, -12.624f, -9.05f },	/* 34 */
	{ 5.2784f, -12.624f, -9.05f },	/* 35 */
	{ -2.3591f, -13.4799f, -9.05f },	/* 36 */
	{ -0.661f, -13.4799f, -9.05f },	/* 37 */
	{ 1.0371f, -13.4799f, -9.05f },	/* 38 */
	{ 2.7352f, -13.4799f, -9.05f },	/* 39 */
	{ 4.4333f, -13.4799f, -9.05f },	/* 40 */
	{ 6.1314f, -13.4799f, -9.05f },	/* 41 */
	{ -1.5064f, -14.3365f, -9.05f },	/* 42 */
	{ 0.1917f, -14.3365f, -9.05f },	/* 43 */
	{ 1.8898f, -14.3365f, -9.05f },	/* 44 */
	{ 3.5879f, -14.3365f, -9.05f },	/* 45 */
	{ 5.286f, -14.3365f, -9.05f },	/* 46 */
	{ 6.9841f, -14.3365f, -9.05f },	/* 47 */
	{ -3.252f, 11.792f, -9.05f },	/* 48 */
	{ -2.404f, 10.944f, -9.05f },	/* 49 */
	{ -1.536f, 10.076f, -9.05f },	/* 50 */
	{ -0.688f, 9.224f, -9.05f },	/* 51 */
	{ 0.164f, -11.632f, -9.05f },	/* 52 */
	{ 1.02f, -12.492f, -9.05f },	/* 53 */
	{ 1.868f, -13.344f, -9.05f },	/* 54 */
	{ 2.754f, -14.23f, -9.05f },	/* 55 */
	{ -16.0f, 0.0f, 0.0f },	/* 56 */
	{ 4.0f, 0.0f, 0.0f },	/* 57 */
	{ 8.0f, 0.0f, 0.0f },	/* 58 */
	{ -6.7353f, 13.3517f, -9.05f },	/* 59 */
	{ -3.3403f, 13.3517f, -9.05f },	/* 60 */
	{ 0.0547f, 13.3517f, -9.05f },	/* 61 */
	{ -5.0403f, 11.6563f, -9.05f },	/* 62 */
	{ -1.6423f, 11.6563f, -9.05f },	/* 63 */
	{ 1.7547f, 11.6563f, -9.05f },	/* 64 */
	{ -3.3443f, 9.9613f, -9.05f },	/* 65 */
	{ 0.0527f, 9.9613f, -9.05f },	/* 66 */
	{ 3.4537f, 9.9613f, -9.05f },	/* 67 */
	{ 6.8387f, 9.9613f, -9.05f },	/* 68 */
	{ 5.0f, 0.0f, 0.0f },	/* 69 */
	{ -6.7653f, 13.3517f, -9.05f },	/* 70 */
	{ -3.3573f, 13.3517f, -9.05f },	/* 71 */
	{ 0.0427f, 13.3517f, -9.05f },	/* 72 */
	{ -5.0693f, 11.6563f, -9.05f },	/* 73 */
	{ -1.6543f, 11.6563f, -9.05f },	/* 74 */
	{ 1.7437f, 11.6563f, -9.05f },	/* 75 */
	{ -3.3733f, 9.9613f, -9.05f },	/* 76 */
	{ 0.0497f, 9.9613f, -9.05f },	/* 77 */
	{ 3.4577f, 9.9613f, -9.05f },	/* 78 */
	{ 6.8717f, 9.9613f, -9.05f },	/* 79 */
	{ 0.0f, 0.0f, -9.12f },	/* 80 */
	{ 0.0f, 0.0f, -9.15f },	/* 81 */
	{ 0.0f, 0.0f, -9.4f },	/* 82 */
} ;
VEC3 surv_scale[3] = {
	{ 1.0f, 1.0f, 1.0f },
	{ 0.503f, 0.503f, 1.0f },
	{ 0.0f, 1.8e+02f, 0.0f },
} ;

/* survival's works, by sub_no */
void surv_obj_main( PLAYER_WORK *w )
{
	static void ( *surv_obj_jmp[] )( PLAYER_WORK *w ) = {
		surv_obj_0, surv_obj_1, surv_obj_2, surv_obj_3, surv_obj_4, surv_obj_0, surv_obj_0, surv_obj_0,
		surv_obj_8, surv_obj_9, surv_obj_10, surv_obj_11, surv_obj_12, surv_obj_13,
	} ;

	/* a model's bytes: sub_no its routine (surv_obj_jmp), type and sub_type its own from the table, dir its row of flash colours */
	surv_obj_jmp[w->sub_no]( w ) ;
}

/* nothing */
void surv_obj_0( PLAYER_WORK *w )
{
}

/* a face of the grid (rate_x its place): grey once beaten, dropped in turn by type */
void surv_obj_1( PLAYER_WORK *w )
{
	static Sint16 drop_tbl[] = { 48, 32, 16, 0, 0, 16, 32, 48, 0 } ;
	PLAYER_WORK *pl ;
	int n ;

	pl = w->ef_w ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->pos = surv_pos[w->rate_x] ;
		w->scale = surv_scale[w->rate_gx] ;
		if( w->type < 4 ) w->spd.y = ( w->pos.y + -10.0f - w->pos.y ) / 60.0f ;
		else w->spd.y = ( w->pos.y + 10.0f - w->pos.y ) / 60.0f ;
		w->timer0 = 60 ;
		w->timer1 = drop_tbl[w->type] ;
		w->obj_flag |= OBJ_POS | OBJ_SCALE | OBJ_FADE ;
		if( w->rate_x >= pl->stage_cnt ) w->col.r = w->col.g = w->col.b = 1.0f ;
		else w->col.r = w->col.g = w->col.b = 0.6f ;
		if( !w->rate_gx ) break ;
		/* the last two places show picture 76 until they are reached */
		if( w->rate_x == 46 && pl->stage_cnt < 46 ){
			w->routine_3 = 76 ;
			w->obj_no = w->routine_3 ;
			w->obj = scene_head->obj[w->routine_3] ;
			break ;
		}
		if( w->rate_x == 47 && pl->stage_cnt < 47 ) w->routine_3 = 76 ;
		else {
			w->obj_flag |= OBJ_UV_SCROLL ;
			n = surv_enemy_tbl[( pl->com_team_no & 3 ) * 48 + w->rate_x] % 16 % 4 ;
			w->scroll_u = n * 0.25f ;
			n = surv_enemy_tbl[( pl->com_team_no & 3 ) * 48 + w->rate_x] % 16 / 4 ;
			w->scroll_v = n * 0.25f ;
			w->routine_3 = surv_enemy_tbl[( pl->com_team_no & 3 ) * 48 + w->rate_x] / 16 + 6 ;
			w->obj_no = w->routine_3 ;
			w->obj = scene_head->obj[w->routine_3] ;
			break ;
		}
		w->obj_no = w->routine_3 ;
		w->obj = scene_head->obj[w->routine_3] ;
		break ;
	case 1:
		if( -- w->timer1 < 0 ) w->routine_0 ++ ;
		break ;
	case 2:
		w->pos.y += w->spd.y ;
		if( -- w->timer0 <= 0 ) w->routine_0 ++ ;
		break ;
	case 3:
		break ;
	}
}

/* a name slid in from the side (type its line); the third is the next fighter's */
void surv_obj_2( PLAYER_WORK *w )
{
	static Sint16 wait_tbl[] = { 108, 123, 123, 123, 123 } ;
	static Sint16 time_tbl[] = { 30, 15, 15, 15, 15 } ;
	PLAYER_WORK *pl ;
	int n ;

	pl = w->ef_w ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->pos = surv_pos[w->rate_x] ;
		w->timer0 = time_tbl[w->type] ;
		w->spd.x = ( 0.0f - w->pos.x ) / w->timer0 ;
		w->timer1 = wait_tbl[w->type] ;
		w->obj_flag |= OBJ_POS ;
		if( w->type != 2 ) break ;
		else {
			w->obj_flag |= OBJ_UV_SCROLL ;
			if( Sys->battle_type == BATTLE_RATIO ){
				n = sel_name_tbl[surv_enemy_tbl[( pl->com_team_no & 3 ) * 48 + pl->stage_cnt]] % 16 ;
				w->scroll_v = n * 0.0625f ;
				n = sel_name_tbl[surv_enemy_tbl[( pl->com_team_no & 3 ) * 48 + pl->stage_cnt]] / 16 ;
			} else {
				n = sel_name_tbl[surv_list[pl->stage_cnt % 10]] % 16 ;
				w->scroll_v = n * 0.0625f ;
				n = sel_name_tbl[surv_list[pl->stage_cnt % 10]] / 16 ;
			}
			w->scroll_u = n * 0.33203125f ;
			break ;
		}
	case 1:
		if( Sys->timer7 ) break ;
		if( -- w->timer1 < 0 ) w->routine_0 ++ ;
		break ;
	case 2:
		w->pos.x += w->spd.x ;
		if( -- w->timer0 <= 0 ) w->routine_0 ++ ;
		break ;
	case 3:
		break ;
	}
}

/* the cursor on the next face, shown late and pulsing */
void surv_obj_3( PLAYER_WORK *w )
{
	PLAYER_WORK *pl ;

	pl = w->ef_w ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 0 ;
		w->obj_flag |= OBJ_POS | OBJ_SCALE ;
		w->timer1 = 138 ;
		w->timer0 = 30 ;
		w->spd.x = 1.0f / 30.0f ;
		w->col.r = w->col.g = w->col.b = 0.0f ;
		break ;
	case 1:
		if( -- w->timer1 >= 0 ) break ;
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		if( Sys->battle_type == BATTLE_RATIO ){
			w->pos = surv_pos[pl->stage_cnt] ;
			w->scale = surv_scale[1] ;
			if( pl->stage_cnt / 24 ) w->pos.y += 10.0f ;
			else w->pos.y -= 10.0f ;
		} else {
			w->pos = surv_pos[59 + pl->stage_cnt % 10] ;
			w->scale = surv_scale[0] ;
			w->pos.y -= 13.0f ;
		}
		if( w->type ){
			w->obj_flag |= OBJ_FADE ;
			w->pos.z = -8.955f ;
		} else w->pos.z = -8.95f ;
		break ;
	case 2:
		if( -- w->timer0 < 0 ){
			w->timer0 = 30 ;
			w->spd.x = -w->spd.x ;
		} else {
			w->col.r = w->col.r + w->spd.x ;
			w->col.g = w->col.b = w->col.r ;
		}
		break ;
	}
}

/* a face of the ten (rate_y its place), dropped in turn by type; turned over to the ten before
   while Sys's timer7 is set */
void surv_obj_4( PLAYER_WORK *w )
{
	static Sint16 drop4_tbl[] = { 32, 16, 0 } ;
	PLAYER_WORK *pl ;
	Sint8 chr ;
	int n ;

	pl = w->ef_w ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->pos = surv_pos[w->rate_x] ;
		w->spd.y = ( w->pos.y + -13.0f - w->pos.y ) / 60.0f ;
		w->timer0 = 60 ;
		w->timer1 = drop4_tbl[w->type] ;
		w->obj_flag |= OBJ_POS | OBJ_FADE ;
		w->col.r = w->col.g = w->col.b = 1.0f ;
		if( w->rate_y < pl->stage_cnt % 10 && w->rate_gx ) w->col.r = w->col.g = w->col.b = 0.6f ;
		w->obj_flag |= OBJ_ROT_Y ;
		if( !w->sub_type ) w->rot.y = 0.0f ;
		else w->rot.y = 180.0f ;
		if( !w->rate_gx ) break ;
		w->obj_flag |= OBJ_UV_SCROLL ;
		if( !Sys->timer7 ) chr = surv_list[w->rate_y] ;
		else if( !w->sub_type ) chr = surv_old[w->rate_y] ;
		else chr = surv_list[w->rate_y] ;
		n = chr % 16 % 4 ;
		w->scroll_u = n * 0.25f ;
		n = chr % 16 / 4 ;
		w->scroll_v = n * 0.25f ;
		if( !w->sub_type ) w->routine_3 = chr / 16 + 6 ;
		else w->routine_3 = chr / 16 + 9 ;
		w->obj_no = w->routine_3 ;
		w->obj = scene_head->obj[w->routine_3] ;
		break ;
	case 1:
		if( -- w->timer1 < 0 ) w->routine_0 ++ ;
		break ;
	case 2:
		w->pos.y += w->spd.y ;
		if( -- w->timer0 <= 0 ) w->routine_0 ++ ;
		break ;
	case 3:
		if( Sys->timer7 ){
			w->routine_0 ++ ;
			w->timer0 = 32 ;
			w->timer1 = w->rate_y * 4 ;
			w->spd.y = 180.0f / w->timer0 ;
		} else w->routine_0 = 6 ;
		break ;
	case 4:
		if( -- w->timer1 < 0 ) w->routine_0 ++ ;
		break ;
	case 5:
		w->rot.y += w->spd.y ;
		if( -- w->timer0 > 0 ) break ;
		if( w->rot.y >= 360.0f ) w->rot.y = 0.0f ;
		w->routine_0 ++ ;
		Sys->timer7 = 0 ;
		break ;
	case 6:
		break ;
	}
}

/* the face on a card of the end (type its side), of the fighter timer1 beat */
static void surv_face_set( PLAYER_WORK *w, PLAYER_WORK *pl )
{
	static Uint8 face_model_tbl[6] = { 35, 36, 77, 79, 78, 80 } ;
	int chr, n ;

	if( !w->rate_x ) return ;
	if( w->timer1 >= 0 ){
		w->disp_flag = 1 ;
		if( Sys->battle_type == BATTLE_RATIO ) chr = surv_enemy_tbl[( pl->com_team_no & 3 ) * 48 + w->timer1] ;
		else chr = surv_list[w->timer1 % 10] ;
		n = chr % 16 % 4 ;
		w->scroll_u = n * 0.25f ;
		n = chr % 16 / 4 ;
		w->scroll_v = n * 0.25f ;
		w->routine_3 = face_model_tbl[w->type + chr / 16 * 2] ;
		w->obj_no = ( Uint8 )w->routine_3 ;	/* the model read back unsigned */
		w->obj = scene_head->obj[( Uint8 )w->routine_3] ;
	} else w->disp_flag = 0 ;
}

/* a card of the end, turned over once for each fighter beaten (sub_type 3 counts them) */
void surv_obj_8( PLAYER_WORK *w )
{
	static VEC3 card_pos = { 3.5618f, -1.0381f, -9.0f } ;
	PLAYER_WORK *pl ;

	pl = w->ef_w ;
	switch( w->routine_0 ){
	case 0:
		if( !Sys->timer3 ) break ;
		if( Sys->battle_type ) Sys->timer5 = Sys->timer4 ;
		else if( Sys->timer4 ){
			w->routine_0 ++ ;
			w->obj_flag |= OBJ_POS | OBJ_ROT_Y | OBJ_SCALE ;
			if( !w->type ){
				w->timer1 = 0 ;
				w->rot.y = 180.0f ;
			} else {
				w->timer1 = -1 ;
				w->rot.y = 0.0f ;
			}
			if( w->rate_x ){
				w->obj_flag |= OBJ_UV_SCROLL ;
				surv_face_set( w, pl ) ;
			}
			w->timer0 = 10 ;
			w->scale.x = w->scale.y = w->scale.z = 1.0f ;
			w->pos = card_pos ;
			break ;
		}
		Sys->timer6 = 1 ;
		work_free( w ) ;
		break ;
	case 1:
		if( -- w->timer0 >= 0 ) break ;
		w->routine_0 ++ ;
		w->timer0 = 8 ;
		w->spd.y = 180.0f / w->timer0 ;
		break ;
	case 2:
		w->rot.y += w->spd.y ;
		if( -- w->timer0 > 0 ) break ;
		if( w->rot.y >= 360.0f ) w->rot.y = 0.0f ;
		if( w->sub_type == 3 ) Sys->timer5 ++ ;
		if( Sys->timer5 >= Sys->timer4 - 1 ){
			if( w->sub_type == 3 ) Sys->timer5 = Sys->timer4 ;
			w->routine_0 ++ ;
			w->timer0 = 16 ;
			w->spd.x = -0.0625f ;
			break ;
		}
		w->routine_0 = w->timer0 = 1 ;
		if( !w->rate_x ) break ;
		if( w->rot.y < 180.0f ) break ;
		w->timer1 += 2 ;
		surv_face_set( w, pl ) ;
		break ;
	case 3:
		w->scale.x += w->spd.x ;
		w->scale.y += w->spd.x ;
		if( -- w->timer0 <= 0 ){
			Sys->timer6 = 1 ;
			work_free( w ) ;
		}
		break ;
	}
}

/* a digit of the count of fighters beaten (type which), slid down once the cards are done */
void surv_obj_9( PLAYER_WORK *w )
{
	static Float cnt_z_tbl[6] = { -9.02f, -9.02f, -9.02f, -9.02f, -9.02f, -9.08f } ;
	int n ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->obj_flag |= OBJ_POS ;
		if( w->type == 1 ) w->pos.x = -1.868f ;
		if( w->type == 2 ) w->pos.x = -3.736f ;
		w->pos.z = cnt_z_tbl[w->type] ;
		w->timer0 = 20 ;
		w->spd.y = ( w->pos.y + -3.5f - w->pos.y ) / 20.0f ;
		break ;
	case 1:
		if( !Sys->timer6 ) break ;
		w->routine_0 ++ ;
	case 2:
		w->pos.y += w->spd.y ;
		if( -- w->timer0 <= 0 ) w->routine_0 ++ ;
		break ;
	case 3:
		break ;
	}
	switch( w->type ){
	case 0:
		n = Sys->timer5 % 10 ;
		w->obj_no = n + 41 ;
		w->obj = scene_head->obj[( Sint16 )( n + 41 )] ;	/* the index is the short value stored */
		break ;
	case 1:
		if( Sys->timer5 < 10 ) w->disp_flag = 0 ;
		else w->disp_flag = 1 ;
		n = Sys->timer5 % 100 / 10 ;
		w->obj_no = n + 41 ;
		w->obj = scene_head->obj[( Sint16 )( n + 41 )] ;	/* the index is the short value stored */
		break ;
	case 2:
		if( Sys->timer5 < 100 ) w->disp_flag = 0 ;
		else w->disp_flag = 1 ;
		n = Sys->timer5 / 100 ;
		w->obj_no = n + 41 ;
		w->obj = scene_head->obj[( Sint16 )( n + 41 )] ;	/* the index is the short value stored */
		break ;
	case 4:
		if( Sys->timer5 < 2 ) w->disp_flag = 0 ;
		else w->disp_flag = 1 ;
		break ;
	}
}

/* a bar slid in from above or below (type) once the count is down, when survival gave a prize */
void surv_obj_10( PLAYER_WORK *w )
{
	PLAYER_WORK *pl ;

	pl = w->ef_w ;
	if( !Sys->battle_type && !Sys->ending_flag || Sys->battle_type && pl->surv_win_cnt <= 99 ){
		work_free( w ) ;
		return ;
	}
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 0 ;
		w->obj_flag |= OBJ_POS ;
		w->timer0 = 10 ;
		w->pos.y = ( w->type ) ? -8.0f : 8.0f ;
		w->pos.z = -8.85f ;
		w->spd.y = -8.0f / w->timer0 ;
		if( w->type ) w->spd.y = -w->spd.y ;
		break ;
	case 1:
		if( Sys->timer6 != 2 ) break ;
		w->disp_flag = 1 ;
		w->pos.y += w->spd.y ;
		if( -- w->timer0 <= 0 ) w->routine_0 ++ ;
		break ;
	case 2:
		break ;
	}
}

/* the prize's message (type 0) and its frame (1): shown, then flashing through colours */
void surv_obj_11( PLAYER_WORK *w )
{
	static SURV_COL flash_col_tbl[6] = {
		{ 1.0f, 1.0f, 0.5f }, { 1.0f, 0.2f, 0.0f }, { 1.0f, 1.0f, 0.5f },
		{ 0.0f, 0.7f, 1.0f }, { 1.0f, 1.0f, 0.5f }, { 0.2f, 0.85f, 0.2f },
	} ;
	static SURV_COL frame_col_tbl[2] = { { 1.0f, 1.0f, 1.0f }, { 0.0f, 0.0f, 0.0f } } ;
	PLAYER_WORK *pl ;

	pl = w->ef_w ;
	if( !Sys->battle_type && !Sys->ending_flag || Sys->battle_type && pl->surv_win_cnt <= 99 ){
		work_free( w ) ;
		return ;
	}
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 0 ;
		w->obj_flag |= OBJ_POS | OBJ_SCALE ;
		w->obj_flag |= OBJ_FADE ;
		w->col.r = w->col.g = w->col.b = 1.0f ;
		w->dir = 0 ;
		w->timer0 = 32 ;
		w->timer1 = ( w->type ) ? 52 : 20 ;
		w->pos.z = ( !w->type ) ? 0.0f : -8.79f ;
		w->spd.z = -8.8f / w->timer0 ;
		w->acc.z = -1.0f / w->timer0 ;
		w->scale.x = w->scale.y = w->scale.z = 1.0f ;
		break ;
	case 1:
		if( Sys->timer6 != 2 ) break ;
		if( -- w->timer1 > 0 ) break ;
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		break ;
	case 2:
		if( !w->type ) w->pos.z += w->spd.z ;
		else if( w->type == 1 ) w->scale.z += w->acc.z ;
		if( -- w->timer0 > 0 ) break ;
		w->routine_0 ++ ;
		if( w->type == 1 ) work_free( w ) ;
		break ;
	case 3:
		if( !w->type ){
			w->timer0 = 20 ;
			w->spd.x = ( flash_col_tbl[w->dir].r - w->col.r ) / w->timer0 ;
			w->spd.y = ( flash_col_tbl[w->dir].g - w->col.g ) / w->timer0 ;
			w->spd.z = ( flash_col_tbl[w->dir].b - w->col.b ) / w->timer0 ;
		} else {
			w->timer0 = 20 ;
			w->acc.x = ( frame_col_tbl[w->dir & 1].r - w->col.r ) / w->timer0 ;
			w->acc.y = ( frame_col_tbl[w->dir & 1].g - w->col.g ) / w->timer0 ;
			w->acc.z = ( frame_col_tbl[w->dir & 1].b - w->col.b ) / w->timer0 ;
		}
		w->routine_0 ++ ;
	case 4:
		if( !w->type ){
			w->col.r += w->spd.x ;
			w->col.g += w->spd.y ;
			w->col.b += w->spd.z ;
		} else {
			w->col.r += w->acc.x ;
			w->col.g += w->acc.y ;
			w->col.b += w->acc.z ;
		}
		if( -- w->timer0 > 0 ) break ;
		w->routine_0 = 3 ;
		w->dir = ( w->dir + 1 ) % 6 ;
		break ;
	}
}

/* a work placed at surv_pos[rate_x] */
void surv_obj_12( PLAYER_WORK *w )
{
	if( w->routine_0 == 0 ){
		w->routine_0 ++ ;
		w->obj_flag |= OBJ_POS ;
		w->pos = surv_pos[w->rate_x] ;
	}
}

/* the screen darkened behind the prize */
void surv_obj_13( PLAYER_WORK *w )
{
	if( w->routine_0 == 0 ){
		w->disp_flag = 0 ;
		if( surv_prize_flag ){
			w->routine_0 ++ ;
			w->disp_flag = 1 ;
			w->obj_flag = OBJ_POS | OBJ_TRNSL | OBJ_FADE | OBJ_BOX_R ;
			w->pos.z = -8.9f ;
			w->col.a = 0.5f ;
			w->col.r = 0.0f ;
			w->col.g = 0.0f ;
			w->col.b = 0.0f ;
		}
	}
}
