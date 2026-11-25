/* The attract's ranking: the lines of a match kind's ranking drawn from the bottom up, a pause on
   the newest entries' five, then the wait and the end; and the rankings put back to their defaults. */
#include "system.h"
#include "work.h"
#include "scr.h"
#include "pl_work.h"
#include "rank.h"

extern void *memcpy( void *s1, const void *s2, unsigned long n ) ;
extern void s3l_fade_out_set( Uint16 time ) ;

extern RANK_DATA rank_def[8][11] ;	/* the rankings' defaults */

/* the name entry's letter for each ASCII character from the space; nothing reads it */
static Uint8 rank_chr_tbl[0x70] = {
	0x2a, 0x26, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x1b, 0x28, 0x1a, 0x2a,
	0x1c, 0x1d, 0x1e, 0x1f, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x27,
	0x2a, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e,
	0x0f, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x2a, 0x2a, 0x2a, 0x2a, 0x2b,
	0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a,
	0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2c, 0x2a, 0x2a,
	0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2d, 0x2e, 0x2f, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a, 0x2a
} ;

static void ranking_init( void ) ;
static Sint8 rank_new_get( RANK_DATA *rd ) ;
static void ranking_move( void ) ;
static void ranking_wait( void ) ;
static void ranking_end( void ) ;

/****************************************************************/
/*			The attract's ranking, each frame by Sys->scene_no	*/
/****************************************************************/
void ranking_main( void )
{
	static void ( *ranking_jmp[] )( void ) = {
		ranking_init, ranking_move, ranking_wait, ranking_end,
	} ;

	ranking_jmp[Sys->scene_no]() ;
	work_list_move( 5 ) ;
	SysTransSet( scene_disp_e ) ;
}

/*--------------------------------------------------------------*/
/*			The scene's files, models and music; in the demo's	*/
/*			turn, its two fighters' files too					*/
/*--------------------------------------------------------------*/
static void ranking_init( void )
{
	int i ;

	load_init() ;
	if( Sys->demo_no & 1 ){
		demo_pl_set() ;
		scene_file_req( SCENE_STAGE ) ;
		pl_data_req( &pl_work[0], pl_work[0].load_pl_type, 0 ) ;
		pl_data_req( &pl_work[1], pl_work[1].load_pl_type, 0 ) ;
		if( Sys->attract_load == 1 ){
			Sys->attract_load = 2 ;
			scene_file_req( SCENE_EFFECT ) ;
			scene_file_req( SCENE_TITLE_SPR ) ;
		}
	} else scene_file_req( SCENE_RANKING_2 ) ;
	Palette_Init() ;
	Texture_Init() ;
	work_init() ;
	cam_init( 0 ) ;
	scene_load( SCENE_RANKING ) ;
	scene_load( SCENE_COMMON ) ;
	Sys->scene_no ++ ;
	Sys->routine_0 = Sys->routine_1 = Sys->routine_2 = Sys->routine_3 = Sys->exit_flag = 0 ;
	Sys->timer0 = 180 ;
	Sys->timer3 = 0 ;
	Sys->timer4 = 0 ;
	Sys->timer5 = 10 ;
	Sys->timer6 = 10 ;
	rank_obj_set() ;
	for( i = 0 ; i < 8 ; i ++ ) rank_data[i][10].new_flag = 0 ;
#ifdef TARGET_DC
	bgm_load( BGM_RANK ) ;
#else
	bgm_req( BGM_RANK ) ;
#endif
}

/*--------------------------------------------------------------*/
/*			The place of the lowest new entry, counted from the	*/
/*			last, rd; 0 for none								*/
/*--------------------------------------------------------------*/
static Sint8 rank_new_get( RANK_DATA *rd )
{
	int i ;

	for( i = 10 ; i > 0 ; i -- ){
		if( rd->new_flag ) return i ;
		rd -- ;
	}
	return 0 ;
}

/*--------------------------------------------------------------*/
/*			A line every 32 frames from the bottom up; a pause	*/
/*			on the five lines that hold the newest entry		*/
/*--------------------------------------------------------------*/
static void ranking_move( void )
{
	RANK_DATA *rd ;
	int no ;
	int i ;

#ifdef TARGET_DC
	if( !( Sys->demo_no & 1 ) ) rd = &rank_data[Sys->rank_kind][10] ;
	else rd = &rank_data[Sys->rank_kind + 3][10] ;
#else
	if( !( Sys->demo_no & 1 ) ) rd = &rank_data[Sys->battle_type][10] ;
	else rd = &rank_data[Sys->battle_type + 3][10] ;
#endif
	if( !Sys->routine_2 ){
		Sys->timer3 -- ;
		if( Sys->timer3 == 15 ) Sys->timer6 -- ;
		if( Sys->timer3 <= 0 ){
			Sys->timer3 = 32 ;
			if( Sys->timer5 > 0 ) rank_line_set( Sys->timer5 ) ;
			Sys->timer5 -- ;
			no = rank_new_get( rd ) ;
			no = no / 5 * 5 ;
			if( Sys->timer5 == no - 3 ){
				Sys->routine_2 = 1 ;
				Sys->timer4 = 120 ;
				rank_member_set( rd, no ) ;
				rd -= 10 - no ;
				for( i = 0 ; i < 5 ; i ++ , rd ++ ) rd->new_flag = 0 ;
			}
			if( Sys->timer5 == -3 ) Sys->routine_2 = -1 ;
		}
	} else {
		if( -- Sys->timer4 < 0 ){
			if( Sys->routine_2 >= 0 ) Sys->routine_2 = 0 ;
			else {
				Sys->scene_no ++ ;
				Sys->timer0 = 780 ;
			}
			Sys->timer4 = 0 ;
		}
	}
}

/*--------------------------------------------------------------*/
/*			The wait, the music fading for its last second		*/
/*--------------------------------------------------------------*/
static void ranking_wait( void )
{
	if( -- Sys->timer0 == 0 ) Sys->scene_no ++ ;
	if( Sys->timer0 == 60 ) s3l_fade_out_set( 30 ) ;
}

/*--------------------------------------------------------------*/
/*			The end: the attract's next scene, and the next		*/
/*			match kind's ranking for the next time				*/
/*--------------------------------------------------------------*/
static void ranking_end( void )
{
#ifdef CVS2_REV2
	static Sint8 kind_tbl[] = { 0, 2, 1, } ;	/* the match kinds in the ranking's turn */
#endif

	stream_stop() ;
	work_init() ;
	Sys->task_step ++ ;
	Sys->scene_no = Sys->routine_0 = Sys->routine_1 = Sys->routine_2 = Sys->routine_3 = Sys->exit_flag = 0 ;
	Sys->demo_no ++ ;
	if( !( Sys->demo_no & 1 ) ){
#ifdef CVS2_REV2
		Sys->rank_turn ++ ;
		if( Sys->rank_turn > 2 ) Sys->rank_turn = 0 ;
		Sys->rank_kind = kind_tbl[Sys->rank_turn] ;
#else
		Sys->rank_kind ++ ;
		if( Sys->rank_kind > 2 ) Sys->rank_kind = 0 ;
#endif
	}
}

/****************************************************************/
/*			The rankings put back to their defaults				*/
/****************************************************************/
void rank_data_init( void )
{
	int i ;

	for( i = 0 ; i < 8 ; i ++ ) memcpy( rank_data[i], rank_def[i], sizeof( rank_data[0] ) ) ;
}
