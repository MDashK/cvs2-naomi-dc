/* The ending's scenes and the staff roll: by the ending reached, a talk or the narrated pictures
   with their lines, then the staff's names, a page at a time, and on to the next scene. Also the
   messages of the country's file, put on the screen line by line. */
#include "system.h"
#include "work.h"
#include "player.h"
#include "scr.h"
#include "font.h"

extern char *strcpy( char *s1, const char *s2 ) ;
extern char *strncpy( char *s1, const char *s2, unsigned long n ) ;
extern char *strcat( char *s1, const char *s2 ) ;
extern int strncmp( const char *s1, const char *s2, unsigned long n ) ;
extern unsigned long strlen( const char *s ) ;
extern Sint32 end_talk_main( void ) ;	/* the endings' talks, each 0 until it is done */
extern Sint32 end_na_main( void ) ;
extern Sint32 talk3_main( void ) ;
extern void StaffrollMain( void ) ;	/* the staff roll (credit.c) */
extern char pl_name_jpn_mes[][12] ;	/* each character's name in Japan, for the lines */
extern char pl_name_etc[][8] ;	/* and elsewhere */
#ifdef TARGET_DC
#endif
extern const Uint8 pl_sex_tbl[] ;	/* by character: 1 a woman; picks the line's colour */

/* the country's file of messages (country_file2_load's); its head is a table of offsets from
   the file's start: [0] the messages' table of their lines, [1] their counts of lines */
#ifdef CVS2_REV2
#define MES_ADRS	RAM_ADRS( 0x0c9d8000 )
#else
#define MES_ADRS	RAM_ADRS( 0x0c8b0000 )
#endif
#define MES_TBL	( ( Sint32 * )MES_ADRS )

#ifdef TARGET_DC
/* a message asked for at one of dm_mes_put00's places */
typedef struct {
	Uint8	no ;	/* the message */
	Sint8	pos ;	/* its place */
	Sint8	col ;	/* its colour */
	Uint8	flag ;	/* 1 till it is put on */
} MES_REQ ;
#endif

/* the frames waited for the last fade: one more on the Dreamcast */
#ifdef CVS2_REV2
#define FADE_WAIT	31
#else
#define FADE_WAIT	30
#endif

/* the colour of the fourth ending's lines: 5 on the Dreamcast */
#ifdef TARGET_DC
#define END4_COL	5
#else
#define END4_COL	2
#endif

void EndingMainMove( void ) ;
static void ending_init( void ) ;
static void ending_move( void ) ;
static void nmnm_ending( void ) ;
static void nmbs_ending( void ) ;
static void exbs_g_ending( void ) ;
static void exbs_r_ending( void ) ;
static int second_ending( void ) ;
static void ending_camera_shake( void ) ;
static void ending_camera_shake_set( Sint16 no ) ;
void ending_sl_vo_work_init( void ) ;
void ending_sl_vo_init( Sint8 in, Uint8 no, Sint16 time ) ;
void ending_sl_vo_move( void ) ;
static void ending_cut_sub( void ) ;
static void exbs_set_move( PLAYER_WORK *ew ) ;
static void end_comm00( PLAYER_WORK *ew ) ;
static void exbs_set_move01( PLAYER_WORK *ew ) ;
static void exbs_set_move02( PLAYER_WORK *ew ) ;
static void exbs_set_move03( PLAYER_WORK *ew ) ;
static void uvset04( PLAYER_WORK *ew ) ;
static void exbs_set_move04( PLAYER_WORK *ew ) ;
static void exbs_set_move05( PLAYER_WORK *ew ) ;
static void exbs_set_move06( PLAYER_WORK *ew ) ;
static void exbs_set_move07( PLAYER_WORK *ew ) ;
static void exbs_set_move08( PLAYER_WORK *ew ) ;
static void exbs_set_move09( PLAYER_WORK *ew ) ;
static void exbs_set_move0a( PLAYER_WORK *ew ) ;
static void exbs_set_move0b( PLAYER_WORK *ew ) ;
static void exbs_set_move0c( PLAYER_WORK *ew ) ;
static void exbs_set_move0d( PLAYER_WORK *ew ) ;
static void exbs_set_move0e( PLAYER_WORK *ew ) ;
static void exbs_set_move0f( PLAYER_WORK *ew ) ;
static void exbs_set_move10( PLAYER_WORK *ew ) ;
static void exbs_set_move11( PLAYER_WORK *ew ) ;
static void exbs_set_move12( PLAYER_WORK *ew ) ;
static void exbs_set_move13( PLAYER_WORK *ew ) ;
static void exbs_set_move13_sub( PLAYER_WORK *ew ) ;
static void exbs_set_move14( PLAYER_WORK *ew ) ;
static Sint8 comn_dead_ck( PLAYER_WORK *ew ) ;
static void ending_set_sub( Sint8 *p, int n ) ;
static void ending_set_sub2( Sint8 *p, int n ) ;
static void ending_set_sub3( Sint8 *p, int n ) ;
static void exbs_set00( void ) ;
static void staff_end3_set2( void ) ;
static void staff_end3_set3( void ) ;
static void staff_end3_set4( void ) ;
static void exbs_set05( Sint16 no ) ;
static void exbs_set06( void ) ;
static void staff_end3_set5( void ) ;
static void bs2_set00( void ) ;
static void exbs_set10( void ) ;
static void exbs_set11( void ) ;
static void exbs_set12( void ) ;
static void exbs_set13( void ) ;
static void exbs_set14( void ) ;
static void to_staff_init( void ) ;
static void ending_stuf( void ) ;
static void ending_exit( void ) ;
static void staff_mes_set( Sint32 no, Sint32 col, Sint8 pos ) ;
static void staff_roll_mes( Sint8 page ) ;
void dm_mes_put( Sint32 no, Sint32 col, VEC3 *pos ) ;
void dm_mes_put00( Sint32 no, Sint32 pos, Sint32 col ) ;
#ifdef TARGET_DC
void mes_req_clear( void ) ;
void mes_req_set( Sint32 no, Sint32 pos, Sint32 col ) ;
void mes_req_put( void ) ;
#else
void mes_dummy( void ) ;
#endif
static void mes_name_set( char *str, Sint32 x, Sint32 y ) ;
static void mes_col_set( Sint16 no, Sint16 line ) ;

static Sint8 staff_line ;	/* the narrator's line in turn; the line of a page of the roll */
static Uint8 staff_mes_flag ;	/* the lines are left on */
static Sint16 staff_na_timer ;	/* the narrator's fade: its frames left, */
static Uint8 staff_na_vol ;	/* its volume, */
static Float staff_na_step ;	/* the volume's step, */
static Uint8 staff_na_no ;	/* and the line faded */
static Sint32 staff_mes_no ;	/* the lines shown, -1 none */
#ifdef TARGET_DC
static MES_REQ mes_req ;	/* the message asked for, put on in the frame's drawing */
#endif

/* the models' places, turns and sizes, by number */
static VEC3 staff_pos[11] = {
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, -30.0f }, { -6.789f, 23.147f, -29.0f },
	{ 0.0f, 0.0f, -40.0f }, { 0.0f, 2.5f, -35.0f }, { 0.0f, 3.0f, -5.1f },
	{ 0.0f, 3.0f, -5.2f }, { 0.0f, -2.5f, 0.0f }, { 0.0f, 0.0f, -50.0f },
	{ 0.0f, 0.0f, -49.5f }, { 0.0f, 0.0f, -25.625f },
} ;
static VEC3 staff_rot[2] = {
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 90.0f, 0.0f },
} ;
static VEC3 staff_scale[1] = {
	{ 1.0f, 1.0f, 1.0f },
} ;

/****************************************************************/
/*			The ending's scene, run each frame					*/
/****************************************************************/
void EndingMainMove( void )
{
	static void ( *staff_jmp[4] )( void ) = {
		ending_init, ending_move, ending_stuf, ending_exit,
	} ;

	staff_jmp[Sys->routine_0]() ;
}

/*==============================================================*/
/*			The start, with the ending's files					*/
/*==============================================================*/
static void ending_init( void )
{
	if( LoadBusyCheck() ) return ;
	if( Sys->code_flag ){
		Sys->routine_0 = 2 ;
		Sys->ending_type = 0 ;
		to_staff_init() ;
#ifdef TARGET_DC
		if( !option_w.side_open ) Sys->new_open |= 8 ;
#endif
		return ;
	}
	Sys->routine_0 ++ ;
	Sys->routine_1 = Sys->routine_2 = Sys->routine_3 = Sys->exit_flag = 0 ;
	Sys->timer0 = Sys->timer1 = Sys->timer2 = Sys->timer3 = Sys->timer4 = Sys->timer5 = Sys->timer6 = Sys->timer7 = 0 ;
	Sys->entry_stop = 1 ;
	Sys->name_stop = 1 ;
	Palette_Init() ;
	Texture_Init() ;
	Work_init_all() ;
	load_init() ;
	cam_init( 0 ) ;
	back_color_set( 0 ) ;
	fog_init( 0 ) ;
	light_set( 0 ) ;
	Sys->timer7 = Sys->ending_type % 5 ;
	switch( Sys->ending_type ){
	case 4 :
		scene_file_set( SCENE_STAFF_1 ) ;
		Sys->timer7 = 4 ;
		scene_sound_load( 3 ) ;
		break ;
	case 3 :
		scene_file_set( SCENE_STAFF_2 ) ;
		Sys->timer7 = 3 ;
		scene_sound_load( 2 ) ;
		break ;
	default :
		break ;
	}
	nfInit( 0 ) ;
	country_file2_load() ;
	staff_mes_flag = 0 ;
	Work_move( 5 ) ;
	Work_move( 3 ) ;
	Work_move( 6 ) ;
	SysTransSet( scene_disp_c ) ;
	staff_na_timer = 0 ;
	staff_na_vol = 0 ;
	staff_na_step = 0.0f ;
	staff_na_no = 0 ;
	staff_mes_no = -1 ;
}

/*==============================================================*/
/*			The ending, by the one reached						*/
/*==============================================================*/
static void ending_move( void )
{
	static void ( *staff_end_jmp[5] )( void ) = {
		nmnm_ending, nmbs_ending, nmbs_ending, exbs_g_ending, exbs_r_ending,
	} ;

	staff_end_jmp[Sys->timer7]() ;
}

/*==============================================================*/
/*			Ending 0: its two talks								*/
/*==============================================================*/
static void nmnm_ending( void )
{
	if( start_sw_ck() ) ending_cut_sub() ;
	switch( Sys->routine_1 ){
	case 0 :
		Sys->routine_1 = 3 ;
		break ;
	case 1 :
		Sys->routine_1 = 2 ;
		Sys->timer0 = FADE_WAIT ;
		fade_set( -1, 30, 1 ) ;
		sdStreamFadeOutN( 30 ) ;
		sound_all_off() ;
		break ;
	case 2 :
		Sys->timer0 -- ;
		if( Sys->timer0 <= 0 ) Sys->routine_1 = 5 ;
		break ;
	case 3 :
		if( end_talk_main() ) Sys->routine_1 ++ ;
		break ;
	case 4 :
		if( end_na_main() ) Sys->routine_1 ++ ;
		break ;
	case 5 :
		Sys->routine_0 ++ ;
		to_staff_init() ;
		break ;
	}
}

/*==============================================================*/
/*			Endings 1 and 2: a talk								*/
/*==============================================================*/
static void nmbs_ending( void )
{
	if( start_sw_ck() ) ending_cut_sub() ;
	switch( Sys->routine_1 ){
	case 0 :
		Sys->routine_1 = 3 ;
		break ;
	case 1 :
		Sys->routine_1 = 2 ;
		Sys->timer0 = FADE_WAIT ;
		fade_set( -1, 30, 1 ) ;
		sdStreamFadeOutN( 30 ) ;
		sound_all_off() ;
		break ;
	case 2 :
		Sys->timer0 -- ;
		if( Sys->timer0 <= 0 ) Sys->routine_1 = 4 ;
		break ;
	case 3 :
		if( talk3_main() ) Sys->routine_1 ++ ;
		break ;
	case 4 :
		Sys->routine_0 ++ ;
		to_staff_init() ;
		break ;
	}
}

/*==============================================================*/
/*			Ending 3: the narrated pictures, then the roll		*/
/*==============================================================*/
static void exbs_g_ending( void )
{
	static Sint16 staff_na_time[7] = { 80, 120, 200, 260, 340, 420, 600 } ;

	if( start_sw_ck() ) ending_cut_sub() ;
	switch( Sys->routine_1 ){
	case 0 :
		Sys->routine_1 = 3 ;
		Sys->routine_2 = 0 ;
		Sys->timer0 = 0 ;
		Sys->timer1 = 0 ;
		Sys->timer6 = 0 ;
		exbs_set00() ;
		staff_line = 0 ;
#ifdef TARGET_DC
		bgm_load( BGM_END2 ) ;
#else
		bgm_req( BGM_END2 ) ;
#endif
		CpSnd_sl_vo_Req( 0, 8, 0 ) ;
		fade_set( 0xff000000, 10, 0 ) ;
		break ;
	case 1 :
		Sys->routine_1 = 2 ;
		Sys->timer0 = FADE_WAIT ;
		fade_set( -1, 30, 1 ) ;
		sdStreamFadeOutN( 30 ) ;
		sound_all_off() ;
		break ;
	case 2 :
		Sys->timer0 -- ;
		if( Sys->timer0 <= 0 ){
			Sys->routine_0 ++ ;
			to_staff_init() ;
		}
		break ;
	case 3 :
		Sys->timer0 ++ ;
		if( Sys->timer0 >= 600 ){
			Sys->routine_1 = 4 ;
			Sys->timer6 = 0 ;
			Sys->timer0 = 130 ;
			staff_line = 1 ;
			CpSnd_sl_vo_Req( 2, 8, 0 ) ;
			staff_end3_set5() ;
		} else if( Sys->timer0 >= staff_na_time[Sys->timer6] ){
			staff_line ^= 1 ;
			if( staff_line ){
				CpSnd_sl_vo_Req( 2, 8, 0 ) ;
				exbs_set05( Sys->timer6 ) ;
			} else {
				CpSnd_sl_vo_Req( 1, 8, 0 ) ;
			}
			Sys->timer6 ++ ;
		}
		staff_mes_set( 21, 0, 1 ) ;
		break ;
	case 4 :
		Sys->timer0 -- ;
		if( Sys->timer0 <= 0 ){
			Sys->routine_1 = 5 ;
			staff_end3_set2() ;
			Sys->timer1 = 0 ;
			staff_line = 0 ;
		}
		staff_mes_set( -1, 2, 0 ) ;
		break ;
	case 5 :
		if( Sys->timer1 ){
			Sys->routine_1 ++ ;
			Sys->timer0 = 1 ;
			fade_set( 0xff000000, Sys->timer0, 1 ) ;
		}
		break ;
	case 6 :
		Sys->timer0 -- ;
		if( Sys->timer0 <= 0 ){
			Sys->routine_1 = 8 ;
			Sys->timer0 = 30 ;
			fade_set( 0xff000000, Sys->timer0, 0 ) ;
		}
		break ;
	case 8 :
		Sys->timer0 -- ;
		if( Sys->timer0 <= 0 ){
			Sys->routine_1 = 9 ;
			Sys->timer0 = 60 ;
		}
		break ;
	case 9 :
		Sys->timer0 -- ;
		if( Sys->timer0 <= 0 ){
			Sys->routine_1 = 10 ;
			Sys->timer0 = 90 ;
			fade_set( -1, Sys->timer0, 1 ) ;
		}
		staff_mes_set( 22, 0, 1 ) ;
		break ;
	case 10 :
		Sys->timer0 -- ;
		if( Sys->timer0 <= 0 ){
			Sys->routine_1 = 11 ;
			Sys->timer0 = 90 ;
			fade_set( -1, Sys->timer0, 0 ) ;
		}
		break ;
	case 11 :
		Sys->timer0 -- ;
		if( Sys->timer0 <= 0 ){
			Sys->routine_1 = 12 ;
			Sys->timer0 = 90 ;
			staff_line = 1 ;
			CpSnd_sl_vo_Req( 2, 8, 0 ) ;
			exbs_set05( -1 ) ;
		}
		staff_mes_set( -1, 2, 0 ) ;
		break ;
	case 12 :
		Sys->timer0 -- ;
		if( Sys->timer0 <= 0 ){
			Sys->routine_1 = 13 ;
			Sys->timer0 = 300 ;
			staff_end3_set3() ;
			ending_camera_shake_set( 2 ) ;
			Sys->timer4 = 2 ;
			staff_line = 0 ;
			CpSnd_sl_vo_Req( 5, 8, 0 ) ;
		}
		staff_mes_set( -1, 2, 0 ) ;
		break ;
	case 13 :
		Sys->timer0 -- ;
		if( Sys->timer0 <= 0 ){
			Sys->routine_1 = 14 ;
			Sys->timer0 = 300 ;
			staff_end3_set4() ;
			ending_camera_shake_set( 1 ) ;
		}
		Sys->timer4 = 2 ;
		staff_mes_set( 23, 0, 1 ) ;
		break ;
	case 14 :
		Sys->timer0 -- ;
		if( Sys->timer0 <= 0 ){
			Sys->routine_1 = 15 ;
			Sys->timer0 = 360 ;
			ending_camera_shake_set( 2 ) ;
		}
		Sys->timer4 = 2 ;
		staff_mes_set( 24, 0, 1 ) ;
		break ;
	case 15 :
		Sys->timer0 -- ;
		if( Sys->timer0 <= 0 ){
			Sys->routine_1 = 16 ;
			Sys->timer0 = 90 ;
		}
		Sys->timer4 = 2 ;
		staff_mes_set( 25, 0, 1 ) ;
		break ;
	case 16 :
		Sys->timer0 -- ;
		if( Sys->timer0 <= 0 ){
			Sys->routine_1 = 17 ;
			Sys->timer0 = 60 ;
			fade_set( -1, Sys->timer0, 1 ) ;
		}
		Sys->timer4 = 2 ;
		staff_mes_set( 25, 0, 1 ) ;
		break ;
	case 17 :
		Sys->timer0 -- ;
		if( Sys->timer0 <= 0 ){
			Sys->routine_1 = 18 ;
			ending_sl_vo_init( 0, 5, 120 ) ;
			sdStreamFadeOutN( 60 ) ;
		}
		Sys->timer4 = 2 ;
		break ;
	case 18 :
		Sys->routine_2 = 1 ;
		if( second_ending() ){
			Sys->routine_0 ++ ;
			to_staff_init() ;
		}
		break ;
	}
	ending_camera_shake() ;
	ending_sl_vo_move() ;
	Work_move( 5 ) ;
	Work_move( 3 ) ;
	Work_move( 6 ) ;
	SysTransSet( scene_disp_c ) ;
}

/*==============================================================*/
/*			Ending 4: the narrated pictures, then the roll		*/
/*==============================================================*/
static void exbs_r_ending( void )
{
	if( start_sw_ck() ) ending_cut_sub() ;
	switch( Sys->routine_1 ){
	case 0 :
		Sys->routine_1 = 3 ;
		Sys->routine_2 = 0 ;
		Sys->timer0 = 0 ;
		Sys->timer4 = 0 ;
		exbs_set10() ;
		CpSnd_sl_vo_Req( 0, 8, 0 ) ;
#ifdef TARGET_DC
		bgm_load( BGM_END2 ) ;
#else
		bgm_req( BGM_END2 ) ;
#endif
		fade_set( 0xffff0000, 10, 0 ) ;
		break ;
	case 1 :
		Sys->routine_1 = 2 ;
		Sys->timer0 = FADE_WAIT ;
		fade_set( -1, 30, 1 ) ;
		sdStreamFadeOutN( 30 ) ;
		sound_all_off() ;
		break ;
	case 2 :
		Sys->timer0 -- ;
		if( Sys->timer0 <= 0 ){
			Sys->routine_0 ++ ;
			to_staff_init() ;
		}
		break ;
	case 3 :
		Sys->timer0 ++ ;
		if( Sys->timer0 >= 480 ){
			Sys->routine_1 = 4 ;
			Sys->timer0 = 600 ;
			exbs_set11() ;
			ending_camera_shake_set( 3 ) ;
			CpSnd_sl_vo_Req( 2, 8, 0 ) ;
		}
		if( Sys->timer0 >= 240 ) staff_mes_set( 32, 3, 5 ) ;
		else staff_mes_set( 31, 3, 5 ) ;
		break ;
	case 4 :
		Sys->timer0 -- ;
		if( Sys->timer0 <= 0 ){
			Sys->routine_1 ++ ;
			Sys->timer0 = 60 ;
			fade_set( 0xffff0000, Sys->timer0, 1 ) ;
		}
		Sys->timer4 = 2 ;
		break ;
	case 5 :
		Sys->timer0 -- ;
		if( Sys->timer0 <= 0 ){
			Sys->routine_1 ++ ;
			Sys->timer0 = 60 ;
			exbs_set12() ;
			fade_set( 0xffff0000, Sys->timer0, 0 ) ;
			Sys->timer4 = 0 ;
			CpSnd_sl_vo_Req( 4, 8, 0 ) ;
			break ;
		}
		Sys->timer4 = 2 ;
		break ;
	case 6 :
		Sys->timer0 -- ;
		if( Sys->timer0 <= 0 ){
			Sys->routine_1 = 7 ;
			Sys->timer0 = 160 ;
		}
		break ;
	case 7 :
		Sys->timer0 -- ;
		if( Sys->timer0 <= 0 ){
			Sys->routine_1 ++ ;
			Sys->timer0 = 1 ;
		}
		if( Sys->timer0 == 70 ) fade_set( 0xffff0000, 30, 1 ) ;
		staff_mes_set( 36, END4_COL, 1 ) ;
		break ;
	case 8 :
		Sys->timer0 -- ;
		if( Sys->timer0 <= 0 ){
			Sys->routine_1 = 9 ;
			Sys->timer0 = 30 ;
			exbs_set13() ;
			CpSnd_sl_vo_Req( 5, 8, 0 ) ;
			fade_set( 0xffff0000, Sys->timer0, 0 ) ;
		}
		break ;
	case 9 :
		Sys->timer0 -- ;
		if( Sys->timer0 <= 0 ){
			Sys->routine_1 = 10 ;
			Sys->timer0 = 360 ;
		}
		staff_mes_set( -1, 2, 0 ) ;
		break ;
	case 10 :
		Sys->timer0 -- ;
		if( Sys->timer0 <= 0 ){
			Sys->routine_1 = 11 ;
			Sys->timer0 = 360 ;
			exbs_set14() ;
		}
		staff_mes_set( -1, 2, 0 ) ;
		break ;
	case 11 :
		Sys->timer0 -- ;
		if( Sys->timer0 <= 0 ){
			Sys->routine_1 = 12 ;
			Sys->timer0 = 90 ;
		}
		staff_mes_set( 37, END4_COL, 0 ) ;
		break ;
	case 12 :
		Sys->timer0 -- ;
		if( Sys->timer0 <= 0 ){
			Sys->routine_1 = 13 ;
			Sys->timer0 = 60 ;
			fade_set( -1, Sys->timer0, 1 ) ;
		}
		staff_mes_set( 37, END4_COL, 0 ) ;
		break ;
	case 13 :
		Sys->timer0 -- ;
		if( Sys->timer0 <= 0 ){
			Sys->routine_1 = 14 ;
			ending_sl_vo_init( 0, 5, 120 ) ;
			sdStreamFadeOutN( 60 ) ;
		}
		staff_mes_set( 37, END4_COL, 0 ) ;
		break ;
	case 14 :
		Sys->routine_2 = 1 ;
		if( second_ending() ){
			Sys->routine_0 ++ ;
			to_staff_init() ;
		}
		break ;
	}
	ending_camera_shake() ;
	ending_sl_vo_move() ;
	Work_move( 5 ) ;
	Work_move( 3 ) ;
	Work_move( 6 ) ;
	SysTransSet( scene_disp_c ) ;
}

/*==============================================================*/
/*			The staff roll, a page at a time: 1 once it is done	*/
/*==============================================================*/
static int second_ending( void )
{
	static Sint16 staff_roll_time[5] = { 480, 480, 480, 600, 90 } ;
	int ret = 0 ;

	switch( Sys->routine_3 ){
	case 0 :
		if( LoadBusyCheck() ) return 0 ;
		Sys->routine_3 ++ ;
		Palette_Init() ;
		Texture_Init() ;
		Work_init_all() ;
		load_init() ;
		cam_init( 0 ) ;
		back_color_set( 0 ) ;
		fog_init( 0 ) ;
		light_set( 0 ) ;
		nfInit( 0 ) ;
		scene_file_set( SCENE_STAFF_3 ) ;
		Sys->timer0 = 90 ;
		fade_set( -1, Sys->timer0, 0 ) ;
#ifdef TARGET_DC
		bgm_load( BGM_NEWS ) ;
#else
		bgm_req( BGM_NEWS ) ;
#endif
		staff_line = 0 ;
		bs2_set00() ;
	case 1 :
		Sys->timer0 -- ;
		if( Sys->timer0 <= 0 ){
			Sys->routine_3 = 2 ;
			Sys->timer0 = 0 ;
			staff_line = 0 ;
		}
		break ;
	case 2 :
	case 3 :
	case 4 :
		Sys->timer0 ++ ;
		if( Sys->timer0 >= staff_roll_time[Sys->routine_3 - 2] ){
			Sys->routine_3 ++ ;
			Sys->timer0 = 0 ;
			staff_line = 0 ;
		}
		staff_roll_mes( Sys->routine_3 - 2 ) ;
		break ;
	case 5 :
		Sys->timer0 ++ ;
		if( Sys->timer0 >= staff_roll_time[Sys->routine_3 - 2] ){
			Sys->routine_3 ++ ;
			Sys->timer0 = FADE_WAIT ;
			staff_line = 0 ;
			fade_set( -1, 30, 1 ) ;
			sdStreamFadeOutN( 60 ) ;
			break ;
		}
		staff_roll_mes( Sys->routine_3 - 2 ) ;
		break ;
	case 6 :
		Sys->timer0 -- ;
		if( Sys->timer0 <= 0 ) Sys->routine_3 = 7 ;
		break ;
	case 7 :
		ret = 1 ;
		Sys->timer4 = 0 ;
		break ;
	}
	return ret ;
}

/*==============================================================*/
/*			The camera's shake, by its table					*/
/*==============================================================*/
typedef struct {
	Sint16	time ;	/* its frames */
	VEC3	ofs ;	/* the camera's target */
} STAFF_SHAKE ;

static STAFF_SHAKE staff_shake_0[10] = {
	{ 2, { 0.0f, 0.08f, -1.0f } }, { 2, { 0.0f, -0.08f, -1.0f } },
	{ 2, { 0.0f, 0.06f, -1.0f } }, { 2, { 0.0f, -0.06f, -1.0f } },
	{ 2, { 0.0f, 0.04f, -1.0f } }, { 2, { 0.0f, -0.04f, -1.0f } },
	{ 2, { 0.0f, 0.02f, -1.0f } }, { 2, { 0.0f, -0.02f, -1.0f } },
	{ 2, { 0.0f, 0.01f, -1.0f } }, { 2, { 0.0f, -0.01f, -1.0f } },
} ;
static STAFF_SHAKE staff_shake_1[2] = {
	{ 3, { 0.0f, 0.05f, -1.0f } }, { 3, { 0.0f, -0.05f, -1.0f } },
} ;
static STAFF_SHAKE staff_shake_2[2] = {
	{ 2, { 0.0f, 0.02f, -1.0f } }, { 2, { 0.0f, -0.02f, -1.0f } },
} ;
static STAFF_SHAKE staff_shake_3[2] = {
	{ 3, { 0.0f, 0.01f, -1.0f } }, { 3, { 0.0f, -0.01f, -1.0f } },
} ;

static void ending_camera_shake( void )
{
	static STAFF_SHAKE *staff_shake_tbl[4] = {
		staff_shake_0, staff_shake_1, staff_shake_2, staff_shake_3,
	} ;
	static Sint16 staff_shake_max[4] = { 10, 2, 2, 2 } ;

	if( Sys->timer4 ){
		Sys->timer4 -- ;
		Sys->timer5 ++ ;
		if( Sys->timer5 >= staff_shake_tbl[Sys->timer3][Sys->timer2].time ){
			Sys->timer5 = 0 ;
			Sys->timer2 ++ ;
			if( Sys->timer2 >= staff_shake_max[Sys->timer3] ) Sys->timer2 = 0 ;
		}
		cam_work[0].target = staff_shake_tbl[Sys->timer3][Sys->timer2].ofs ;
	} else {
		cam_work[0].target.x = cam_work[0].target.y = 0.0f ;
	}
}

static void ending_camera_shake_set( Sint16 no )
{
	Sys->timer2 = 0 ;
	Sys->timer3 = no ;
	Sys->timer4 = 0 ;
	Sys->timer5 = 0 ;
}

/*==============================================================*/
/*			The narrator's line faded in or out					*/
/*==============================================================*/
void ending_sl_vo_work_init( void )
{
	staff_na_timer = 0 ;
	staff_na_vol = 0 ;
	staff_na_step = 0.0f ;
	staff_na_no = 0 ;
}

void ending_sl_vo_init( Sint8 in, Uint8 no, Sint16 time )
{
	staff_na_timer = time ;
	if( !in ){
		staff_na_vol = 127 ;
		staff_na_step = -( 127.0f / time ) ;
	} else {
		staff_na_vol = 0 ;
		staff_na_step = 127.0f / time ;
	}
	staff_na_no = no ;
}

void ending_sl_vo_move( void )
{
	Float vol ;

	if( !staff_na_timer ) return ;
	staff_na_timer -- ;
	if( staff_na_timer > 0 ){
		vol = staff_na_vol + staff_na_step ;
		staff_na_vol = vol ;
		if( ( Sint8 )staff_na_vol >= 0 && staff_na_vol < 0x80 ) na_vol_req( staff_na_no, staff_na_vol ) ;
	} else {
		staff_na_timer = 0 ;
		staff_na_vol = 0 ;
		staff_na_step = 0.0f ;
		staff_na_no = 0 ;
	}
}

/*==============================================================*/
/*			Start pressed: the ending is cut short				*/
/*==============================================================*/
static void ending_cut_sub( void )
{
	if( fade_cnt() ) return ;
	if( Sys->routine_1 != 1 && Sys->routine_1 != 2 ) Sys->routine_1 = 1 ;
}

/****************************************************************/
/*			The ending's models, by their kinds					*/
/****************************************************************/
static void exbs_set_move( PLAYER_WORK *ew )
{
	static void ( *staff_ef_tbl[21] )( PLAYER_WORK *ew ) = {
		end_comm00, exbs_set_move01, exbs_set_move02, exbs_set_move03, exbs_set_move04, exbs_set_move05, exbs_set_move06,
		exbs_set_move07, exbs_set_move08, exbs_set_move09, exbs_set_move0a, exbs_set_move0b, exbs_set_move0c, exbs_set_move0d,
		exbs_set_move0e, exbs_set_move0f, exbs_set_move10, exbs_set_move11, exbs_set_move12, exbs_set_move13, exbs_set_move14,
	} ;

	staff_ef_tbl[ew->sub_no]( ew ) ;
}

/*==============================================================*/
/*			Kind 0: shown until its step						*/
/*==============================================================*/
static void end_comm00( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->disp_flag = 1 ;
	case 1 :
		comn_dead_ck( ew ) ;
		break ;
	case 99 :
		Push_work( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 1: turned, raised and grown while the narrator	*/
/*			is quiet, then its pictures by the ending's step	*/
/*==============================================================*/
static void exbs_set_move01( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->obj_flag = OBJ_POS | OBJ_ROT_X | OBJ_ROT_Y | OBJ_SCALE ;
		ew->timer0 = 600 ;
		ew->spd.x = 180.0f / ew->timer0 ;
		ew->spd.y = 5.0f / ew->timer0 ;
		ew->spd.z = -0.3f / ew->timer0 ;
	case 1 :
		if( !staff_line ) ew->disp_flag = 1 ;
		else ew->disp_flag = 0 ;
		ew->timer0 -- ;
		if( ew->timer0 <= 0 ) ew->routine_0 ++ ;
		else {
			ew->rot.x = ew->rot.x + ew->spd.x ;
			ew->pos.y = ew->pos.y + ew->spd.y ;
			ew->scale.x = ew->scale.x + ew->spd.z ;
			ew->scale.y = ew->scale.z = ew->scale.x ;
		}
		break ;
	case 2 :
		if( !staff_line ){
			ew->disp_flag = 1 ;
			if( Sys->routine_1 >= 5 ){
				ew->routine_0 ++ ;
				ew->rate_x = 4 ;
				ew->obj_no = ew->rate_x ;
				ew->obj = scene_head->obj[( Sint16 )ew->rate_x] ;
			}
		} else ew->disp_flag = 0 ;
		break ;
	case 3 :
		if( Sys->routine_1 >= 8 ){
			ew->routine_0 ++ ;
			ew->rate_x = 3 ;
			ew->obj_no = ew->rate_x ;
			ew->obj = scene_head->obj[( Sint16 )ew->rate_x] ;
		}
		break ;
	case 4 :
		comn_dead_ck( ew ) ;
		break ;
	case 99 :
		Push_work( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 2: the flash that opens and shuts				*/
/*==============================================================*/
static void exbs_set_move02( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->disp_flag = 1 ;
		ew->obj_flag |= OBJ_SCALE | OBJ_TRNSL ;
		ew->col.a = 1.0f ;
		ew->scale.y = 0.0f ;
		ew->timer0 = 6 ;
		ew->spd.y = 1.0f / ew->timer0 ;
		CpSnd_sl_vo_Req( 4, 8, 0 ) ;
	case 1 :
		ew->timer0 -- ;
		if( ew->timer0 <= 0 ){
			ew->routine_0 ++ ;
			ending_camera_shake_set( 0 ) ;
			Sys->timer4 = 30 ;
			Sys->timer1 = 1 ;
			exbs_set06() ;
			ew->timer0 = 3 ;
			ew->scale.y = 1.0f ;
		} else {
			ew->scale.y = ew->scale.y + ew->spd.y ;
		}
		break ;
	case 2 :
	case 4 :
	case 6 :
		ew->timer0 -- ;
		if( ew->timer0 <= 0 ){
			ew->routine_0 ++ ;
			ew->timer0 = 3 ;
			ew->scale.y = 0.0f ;
			if( ew->routine_0 & 1 ) ew->rate_x = 10 ;
			else ew->rate_x = 8 ;
			ew->obj_no = ew->rate_x ;
			ew->obj = scene_head->obj[( Sint16 )ew->rate_x] ;
		} else {
			ew->scale.y = ew->scale.y - ew->spd.y ;
		}
		break ;
	case 3 :
	case 5 :
	case 7 :
		ew->timer0 -- ;
		if( ew->timer0 <= 0 ){
			ew->routine_0 ++ ;
			ew->timer0 = 3 ;
			ew->scale.y = 1.0f ;
		} else {
			ew->scale.y = ew->scale.y + ew->spd.y ;
		}
		break ;
	case 8 :
		ew->timer0 -- ;
		if( ew->timer0 <= 0 ){
			ew->routine_0 = 99 ;
			ew->disp_flag = 0 ;
		} else {
			ew->scale.y = ew->scale.y - ew->spd.y ;
		}
		break ;
	case 99 :
		Push_work( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 3: kind 1 darkened, then brightened again		*/
/*==============================================================*/
static void exbs_set_move03( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->disp_flag = 1 ;
		ew->obj_flag = OBJ_POS | OBJ_ROT_X | OBJ_ROT_Y | OBJ_SCALE | OBJ_FADE ;
		ew->col.r = 1.0f ;
		ew->col.g = 1.0f ;
		ew->col.b = 1.0f ;
		ew->timer0 = 600 ;
		ew->timer1 = 300 ;
		ew->spd.x = 180.0f / ew->timer0 ;
		ew->spd.y = 5.0f / ew->timer0 ;
		ew->spd.z = -0.3f / ew->timer0 ;
		ew->acc.x = -0.75f / ew->timer1 ;
	case 1 :
		if( !staff_line ) ew->disp_flag = 1 ;
		else ew->disp_flag = 0 ;
		ew->timer0 -- ;
		if( ew->timer0 <= 0 ){
			ew->routine_0 ++ ;
			break ;
		}
		ew->rot.x = ew->rot.x + ew->spd.x ;
		ew->pos.y = ew->pos.y + ew->spd.y ;
		ew->scale.x = ew->scale.x + ew->spd.z ;
		ew->scale.y = ew->scale.z = ew->scale.x ;
		ew->timer1 -- ;
		if( ew->timer1 > 0 ){
			ew->col.r = ew->col.r + ew->acc.x ;
			ew->col.g = ew->col.b = ew->col.r ;
		}
		break ;
	case 2 :
		if( !staff_line ) ew->disp_flag = 1 ;
		else ew->disp_flag = 0 ;
		if( Sys->timer1 ){
			ew->routine_0 ++ ;
			ew->rate_x = 2 ;
			ew->obj_no = ew->rate_x ;
			ew->obj = scene_head->obj[( Sint16 )ew->rate_x] ;
		}
		break ;
	case 3 :
		if( !staff_line ) ew->disp_flag = 1 ;
		else ew->disp_flag = 0 ;
		if( Sys->routine_1 >= 9 ){
			ew->routine_0 ++ ;
			ew->rate_x = 1 ;
			ew->obj_no = ew->rate_x ;
			ew->obj = scene_head->obj[( Sint16 )ew->rate_x] ;
			ew->timer0 = 90 ;
			ew->acc.x = ( 1.0f - ew->col.r ) / ew->timer0 ;
			ew->acc.y = ( 1.0f - ew->col.g ) / ew->timer0 ;
			ew->acc.z = ( 1.0f - ew->col.b ) / ew->timer0 ;
		}
		break ;
	case 4 :
		ew->timer0 -- ;
		if( ew->timer0 <= 0 ) ew->routine_0 ++ ;
		else {
			ew->col.r = ew->col.r + ew->acc.x ;
			ew->col.g = ew->col.g + ew->acc.y ;
			ew->col.b = ew->col.b + ew->acc.z ;
		}
		break ;
	case 5 :
		comn_dead_ck( ew ) ;
		break ;
	case 99 :
		Push_work( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			A model's texture scrolled round its eight places	*/
/*==============================================================*/
static void uvset04( PLAYER_WORK *ew )
{
	static const Float staff_scroll[8][2] = {
		{ 0.015625f, 0.015625f }, { 0.03125f, 0.03125f }, { 0.046875f, 0.046875f },
		{ 0.0625f, 0.0625f }, { 0.046875f, 0.046875f }, { 0.03125f, 0.03125f },
		{ 0.015625f, 0.015625f }, { 0.0f, 0.0f },
	} ;

	switch( ew->routine_1 ){
	case 0 :
		ew->routine_1 ++ ;
		ew->type = 0 ;
	case 1 :
		ew->type -- ;
		if( ew->type <= 0 ){
			ew->sub_type ++ ;
			ew->sub_type &= 7 ;
			ew->type = 40 ;
			ew->acc.x = ( staff_scroll[ew->sub_type][0] - ew->scroll_u ) / ew->type ;
			ew->acc.y = ( staff_scroll[ew->sub_type][1] - ew->scroll_v ) / ew->type ;
		}
		ew->scroll_u = ew->scroll_u + ew->acc.x ;
		ew->scroll_v = ew->scroll_v + ew->acc.y ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 4: the scrolled sea, fading in					*/
/*==============================================================*/
static void exbs_set_move04( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->disp_flag = 1 ;
		ew->obj_flag = OBJ_POS | OBJ_ROT_X | OBJ_ROT_Y | OBJ_SCALE | OBJ_TRNSL | OBJ_UV_SCROLL ;
		ew->col.a = 0.0f ;
		ew->timer0 = 600 ;
		ew->timer1 = 150 ;
		ew->spd.x = 360.0f / ew->timer0 ;
		ew->spd.z = 0.5f / ew->timer0 ;
		ew->acc.z = 1.0f / ew->timer1 ;
		ew->scroll_u = ew->scroll_v = 0.0f ;
		ew->routine_1 = 0 ;
		ew->type = 0 ;
		ew->sub_type = 0 ;
	case 1 :
		if( !staff_line ){
			ew->disp_flag = 1 ;
			if( Sys->timer1 ) ew->disp_flag = 0 ;
			else ew->disp_flag = 1 ;
		} else ew->disp_flag = 0 ;
		uvset04( ew ) ;
		if( ew->timer1 ){
			ew->timer1 -- ;
			ew->col.a = ew->col.a + ew->acc.z ;
		}
		ew->timer0 -- ;
		if( ew->timer0 <= 0 ) ew->routine_0 ++ ;
		else {
			ew->rot.x = ew->rot.x - ew->spd.x ;
			ew->scale.x = ew->scale.x + ew->spd.z ;
			ew->scale.y = ew->scale.z = ew->scale.x ;
		}
		break ;
	case 2 :
		if( !staff_line ){
			uvset04( ew ) ;
			if( Sys->timer1 ) ew->disp_flag = 0 ;
			else ew->disp_flag = 1 ;
			if( Sys->routine_1 >= 9 ){
				ew->routine_0 ++ ;
				ew->timer0 = 60 ;
				ew->spd.z = ew->scale.x / ew->timer0 ;
				ew->spd.x = ( 540.0f - ew->rot.x ) / ew->timer0 ;
			}
		} else ew->disp_flag = 0 ;
		break ;
	case 3 :
		uvset04( ew ) ;
		ew->timer0 -- ;
		if( ew->timer0 <= 0 ) ew->routine_0 ++ ;
		else {
			ew->rot.x = ew->rot.x - ew->spd.x ;
			ew->scale.x = ew->scale.x - ew->spd.z ;
			ew->scale.y = ew->scale.z = ew->scale.x ;
		}
		break ;
	case 4 :
		uvset04( ew ) ;
		comn_dead_ck( ew ) ;
		break ;
	case 99 :
		Push_work( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 5: one of three models, shown while the		*/
/*			narrator is quiet									*/
/*==============================================================*/
static void exbs_set_move05( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->disp_flag = 1 ;
		ew->dir = ew->dir % 3 ;
	case 1 :
		if( !staff_line ){
			ew->routine_0 ++ ;
			ew->disp_flag = 0 ;
		}
		break ;
	case 2 :
		Push_work( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 6: lowered from above, by the ending's steps	*/
/*==============================================================*/
static void exbs_set_move06( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->disp_flag = 1 ;
		ew->timer0 = 600 ;
		ew->pos.y = 75.0f ;
		ew->spd.y = ( 0.0f - ew->pos.y ) / ew->timer0 ;
	case 1 :
		ew->timer0 -- ;
		if( Sys->routine_1 >= 14 ) ew->routine_0 ++ ;
		else ew->pos.y = ew->pos.y + ew->spd.y ;
		break ;
	case 2 :
		ew->disp_flag = 0 ;
		if( Sys->routine_1 > 14 ) ew->routine_0 ++ ;
		break ;
	case 3 :
		ew->disp_flag = 1 ;
		ew->timer0 -- ;
		if( ew->timer0 <= 0 ) ew->routine_0 ++ ;
		else ew->pos.y = ew->pos.y + ew->spd.y ;
		break ;
	case 4 :
		comn_dead_ck( ew ) ;
		break ;
	case 99 :
		Push_work( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 7: moved to its place after a wait				*/
/*==============================================================*/
static void exbs_set_move07( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0 :
		ew->timer1 -- ;
		if( ew->timer1 > 0 ) break ;
		ew->routine_0 ++ ;
		ew->disp_flag = 1 ;
		ew->spd.x = ( ew->acc.x - ew->pos.x ) / ew->timer0 ;
		ew->spd.y = ( ew->acc.y - ew->pos.y ) / ew->timer0 ;
		ew->spd.z = ( ew->acc.z - ew->pos.z ) / ew->timer0 ;
	case 1 :
		ew->timer0 -- ;
		if( ew->timer0 <= 0 ) ew->routine_0 ++ ;
		else {
			ew->pos.x = ew->pos.x + ew->spd.x ;
			ew->pos.y = ew->pos.y + ew->spd.y ;
			ew->pos.z = ew->pos.z + ew->spd.z ;
		}
		break ;
	case 2 :
		comn_dead_ck( ew ) ;
		break ;
	case 99 :
		Push_work( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 8: an animation of its models, by the keys		*/
/*==============================================================*/
static void exbs_set_move08( PLAYER_WORK *ew )
{
	static Sint16 staff_ef8_key[11] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 } ;
	Sint16 no ;

	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->disp_flag = 1 ;
		ew->timer1 = ew->sub_type * ew->type ;
		ew->timer0 = 0 ;
	case 1 :
		if( comn_dead_ck( ew ) ) break ;
		if( ++ ew->timer0 >= ew->timer1 ) ew->timer0 = 0 ;
		no = key_get( staff_ef8_key, ew->timer1, ew->timer0, ew->type ) ;
		no = no + ew->rate_x ;
		ew->obj_no = no ;
		ew->obj = scene_head->obj[no] ;
		break ;
	case 99 :
		Push_work( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 9: the narrator's lines, and a model that		*/
/*			blinks faster and faster							*/
/*==============================================================*/
static void exbs_set_move09( PLAYER_WORK *ew )
{
	ew->timer1 ++ ;
	if( ew->timer1 >= 300 ) staff_mes_set( 35, END4_COL, 1 ) ;
	else if( ew->timer1 >= 180 ) staff_mes_set( 34, 3, 5 ) ;
	else staff_mes_set( 33, END4_COL, 1 ) ;
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->disp_flag = 1 ;
		ew->timer0 = 0 ;
		ew->timer2 = 30 ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->rate_gx = 8 ;
		ew->rate_gy = 0 ;
		break ;
	case 1 :
		if( comn_dead_ck( ew ) ) break ;
		ew->timer0 ++ ;
		if( ew->timer0 >= ew->timer2 ){
			ew->timer0 = 0 ;
			ew->rate_gy = 0 ;
			ew->routine_2 = 0 ;
			ew->routine_1 ^= 1 ;
			if( ew->timer2 > 3 ){
				ew->timer2 -- ;
				if( ew->routine_1 ){
					if( ew->rate_gx > 3 ) ew->rate_gx -- ;
				}
			} else ew->routine_0 ++ ;
		}
		if( ew->routine_1 ){
			ew->rate_gy ++ ;
			if( ew->rate_gy >= ew->rate_gx ){
				ew->rate_gy = 0 ;
				ew->routine_2 ^= 1 ;
			}
		} else ew->routine_2 = ew->routine_1 ;
		ew->obj_no = ew->rate_x + ew->routine_2 ;
		ew->obj = scene_head->obj[ew->rate_x + ew->routine_2] ;
		break ;
	case 2 :
		if( comn_dead_ck( ew ) ) break ;
		ew->timer0 ++ ;
		if( ew->timer0 >= ew->timer2 ){
			ew->timer0 = 0 ;
			ew->routine_1 ^= 1 ;
		}
		ew->obj_no = ew->rate_x + ew->routine_1 ;
		ew->obj = scene_head->obj[ew->rate_x + ew->routine_1] ;
		break ;
	case 99 :
		Push_work( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 10: kind 7, shown from its first wait			*/
/*==============================================================*/
static void exbs_set_move0a( PLAYER_WORK *ew )
{
	if( !ew->routine_0 ){
		ew->disp_flag = 1 ;
		ew->timer1 -- ;
		if( ew->timer1 <= 0 ){
			ew->routine_0 ++ ;
			ew->spd.x = ( ew->acc.x - ew->pos.x ) / ew->timer0 ;
			ew->spd.y = ( ew->acc.y - ew->pos.y ) / ew->timer0 ;
			ew->spd.z = ( ew->acc.z - ew->pos.z ) / ew->timer0 ;
		}
	} else if( !comn_dead_ck( ew ) ) exbs_set_move07( ew ) ;
}

/*==============================================================*/
/*			Kind 11: kind 7, then its picture changed by the	*/
/*			ending's step										*/
/*==============================================================*/
static void exbs_set_move0b( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0 :
	case 1 :
		exbs_set_move07( ew ) ;
		break ;
	case 2 :
		if( Sys->routine_1 < 11 ) break ;
		ew->routine_0 ++ ;
		ew->rate_x = 0 ;
		ew->obj_no = ew->rate_x ;
		ew->obj = scene_head->obj[( Sint16 )ew->rate_x] ;
		ew->pos.y = 0.0f ;
	case 3 :
		comn_dead_ck( ew ) ;
		break ;
	case 99 :
		Push_work( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 12: grown up, then faded out					*/
/*==============================================================*/
static void exbs_set_move0c( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->disp_flag = 1 ;
		ew->timer0 = 30 ;
		ew->obj_flag |= OBJ_ROT_Y | OBJ_SCALE ;
		ew->scale.x = ew->scale.y = ew->scale.z = 1.0f ;
		ew->rot.y = 90.0f ;
		ew->pos.z = -39.0f ;
		ew->spd.y = 15.0f / ew->timer0 ;
	case 1 :
		ew->timer0 -- ;
		if( ew->timer0 < 0 ){
			ew->routine_0 ++ ;
			ew->timer0 = 30 ;
			ew->obj_flag |= OBJ_TRNSL ;
			ew->col.a = 1.0f ;
			ew->spd.y = 1.0f / ew->timer0 ;
			Sys->timer1 = 0 ;
		} else {
			ew->scale.x = ew->scale.x + ew->spd.y ;
			ew->scale.y = ew->scale.z = ew->scale.x ;
		}
		break ;
	case 2 :
		ew->timer0 -- ;
		if( ew->timer0 <= 0 ){
			ew->routine_0 ++ ;
			ew->disp_flag = 0 ;
		} else {
			ew->col.a = ew->col.a - ew->spd.y ;
		}
		break ;
	case 3 :
		Push_work( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 13: moved across								*/
/*==============================================================*/
static void exbs_set_move0d( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->disp_flag = 1 ;
		ew->timer0 = 120 ;
		ew->spd.x = 55.0f / ew->timer0 ;
	case 1 :
		ew->timer0 -- ;
		if( ew->timer0 < 0 ) ew->routine_0 ++ ;
		else ew->pos.x = ew->pos.x + ew->spd.x ;
		break ;
	case 2 :
		comn_dead_ck( ew ) ;
		break ;
	case 99 :
		Push_work( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 14: one of four, moved across with its line	*/
/*==============================================================*/
static void exbs_set_move0e( PLAYER_WORK *ew )
{
	static Sint16 staff_ef14_time[4][2] = {
		{ 40, 22 }, { 60, 34 }, { 80, 48 }, { 45, 22 },
	} ;
	static Uint8 staff_ef14_na[4] = { 3, 9, 8, 3 } ;

	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->disp_flag = 1 ;
		ew->dir = ew->dir % 4 ;
		ew->timer0 = staff_ef14_time[ew->dir][0] ;
		ew->timer1 = staff_ef14_time[ew->dir][1] ;
		ew->spd.x = 45.0f / ew->timer0 ;
	case 1 :
		ew->timer0 -- ;
		if( ew->timer0 < 0 ){
			ew->routine_0 ++ ;
			ew->disp_flag = 0 ;
		} else {
			ew->pos.x = ew->pos.x + ew->spd.x ;
		}
		if( ew->timer1 == ew->timer0 ) CpSnd_sl_vo_Req( staff_ef14_na[ew->dir], 8, 0 ) ;
		break ;
	case 2 :
		Push_work( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 15: brightened from black, with a line			*/
/*==============================================================*/
static void exbs_set_move0f( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->disp_flag = 1 ;
		ew->obj_flag |= OBJ_FADE ;
		ew->col.r = ew->col.g = ew->col.b = 0.0f ;
		ew->timer0 = 60 ;
	case 1 :
		if( comn_dead_ck( ew ) ) break ;
		ew->timer0 -- ;
		if( ew->timer0 < 0 ){
			ew->routine_0 ++ ;
			ew->timer0 = 60 ;
			ew->spd.x = 1.0f / ew->timer0 ;
			CpSnd_sl_vo_Req( 7, 8, 0 ) ;
		}
		break ;
	case 2 :
		if( comn_dead_ck( ew ) ) break ;
		ew->timer0 -- ;
		if( ew->timer0 <= 0 ){
			ew->routine_0 ++ ;
			ew->col.r = ew->col.g = ew->col.b = 1.0f ;
		} else {
			ew->col.r = ew->col.r + ew->spd.x ;
			ew->col.g = ew->col.b = ew->col.r ;
		}
		break ;
	case 3 :
		comn_dead_ck( ew ) ;
		break ;
	case 99 :
		Push_work( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 16: two flashes								*/
/*==============================================================*/
static void exbs_set_move10( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->disp_flag = 1 ;
		ew->col.a = 0.9f ;
		ew->col.r = 0.0f ;
		ew->col.g = 0.0f ;
		ew->col.b = 0.0f ;
		ew->timer0 = 0 ;
		ew->timer1 = 2 ;
		ew->dir = 2 ;
	case 1 :
		ew->timer0 ++ ;
		if( ew->timer0 >= ew->timer1 ){
			ew->dir -- ;
			if( ew->dir < 0 ){
				ew->routine_0 ++ ;
				ew->disp_flag = 0 ;
			} else {
				ew->timer0 = 0 ;
				ew->col.r -= 1.0f ;
				if( ew->col.r < 0.0f ) ew->col.r = 1.0f ;
				ew->col.g = ew->col.b = ew->col.r ;
			}
		}
		break ;
	case 2 :
	case 99 :
		Push_work( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 17: the ending 4's picture, by its lines		*/
/*==============================================================*/
static void exbs_set_move11( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->disp_flag = 1 ;
	case 1 :
		comn_dead_ck( ew ) ;
		if( staff_mes_flag ){
			if( Sys->timer7 == 4 ){
				ew->obj_no = 18 ;
				ew->obj = scene_head->obj[18] ;
			}
		} else {
			if( Sys->timer7 == 4 ){
				ew->obj_no = 17 ;
				ew->obj = scene_head->obj[17] ;
			}
		}
		ew->disp_flag = staff_mes_no >= 0 ;
		break ;
	case 99 :
		Push_work( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 18: a page of the roll's picture, moved in,	*/
/*			held for its step, and moved out					*/
/*==============================================================*/
static void exbs_set_move12( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0 :
		ew->timer1 -- ;
		if( ew->timer1 > 0 ) break ;
		ew->routine_0 ++ ;
		ew->disp_flag = 1 ;
		ew->spd.y = ( ew->acc.y - ew->pos.y ) / ew->timer0 ;
	case 1 :
		ew->timer0 -- ;
		if( ew->timer0 <= 0 ) ew->routine_0 ++ ;
		else ew->pos.y = ew->pos.y + ew->spd.y ;
		break ;
	case 2 :
		if( Sys->routine_3 >= ew->routine_3 ){
			ew->routine_0 ++ ;
			ew->timer0 = 85 ;
		}
		break ;
	case 3 :
		ew->timer0 -- ;
		if( ew->timer0 <= 0 ){
			ew->routine_0 ++ ;
			ew->timer0 = 180 ;
			ew->spd.y = 45.0f / ew->timer0 ;
		}
		break ;
	case 4 :
		ew->timer0 -- ;
		if( ew->timer0 <= 0 ){
			ew->routine_0 ++ ;
			ew->disp_flag = 0 ;
		} else {
			ew->pos.y = ew->pos.y + ew->spd.y ;
		}
		break ;
	case 99 :
		Push_work( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 19: the roll's title, moved and grown in, and	*/
/*			glowing												*/
/*==============================================================*/
static void exbs_set_move13( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->disp_flag = 1 ;
		ew->timer1 = 0 ;
		ew->obj_flag = OBJ_POS | OBJ_ROT_X | OBJ_ROT_Y | OBJ_FADE ;
		ew->col.r = ew->col.g = ew->col.b = 0.0f ;
		ew->spd.y = ( ew->acc.y - ew->pos.y ) / ew->timer0 ;
		ew->acc.x = ( 1.0f - ew->scale.x ) / ew->timer0 ;
		ew->acc.y = ( 1.0f - ew->scale.y ) / ew->timer0 ;
	case 1 :
		ew->timer0 -- ;
		if( ew->timer0 <= 0 ) ew->routine_0 ++ ;
		else ew->pos.y = ew->pos.y + ew->spd.y ;
		exbs_set_move13_sub( ew ) ;
		break ;
	case 2 :
		if( !comn_dead_ck( ew ) ) exbs_set_move13_sub( ew ) ;
		break ;
	case 99 :
		Push_work( ew ) ;
		break ;
	}
}

/* turned, and its colour glowing up and down over timer2 frames */
static void exbs_set_move13_sub( PLAYER_WORK *ew )
{
	ew->rot.x = ew->rot.x + ew->acc.z ;
	ew->timer1 ++ ;
	if( ew->timer1 >= ew->timer2 ) ew->timer1 = 0 ;
	ew->col.r = nlSin( DEG_ANG( 180.0f / ew->timer2 * ew->timer1 ) ) * 0.5f ;
	ew->col.g = nlSin( DEG_ANG( 180.0f / ew->timer2 * ew->timer1 ) ) * 0.5f ;
	ew->col.b = nlSin( DEG_ANG( 180.0f / ew->timer2 * ew->timer1 ) ) * 0.5f ;
}

/*==============================================================*/
/*			Kind 20: the ending 3's picture, by its lines		*/
/*==============================================================*/
static void exbs_set_move14( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
	case 1 :
		if( comn_dead_ck( ew ) ) break ;
		switch( Sys->routine_1 ){
		case 3 :
			ew->disp_flag = 1 ;
			ew->obj_no = 16 ;
			ew->obj = scene_head->obj[16] ;
			break ;
		case 4 :
		case 5 :
			ew->disp_flag = 1 ;
			switch( staff_mes_no ){
			case 33 :
			case 35 :
				ew->disp_flag = 0 ;
				break ;
			case 34 :
				ew->disp_flag = 1 ;
				ew->obj_no = 16 ;
				ew->obj = scene_head->obj[16] ;
				break ;
			}
			break ;
		default :
			ew->disp_flag = 0 ;
			break ;
		}
		break ;
	case 99 :
		Push_work( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			Its step reached: 1 when it is ended				*/
/*==============================================================*/
static Sint8 comn_dead_ck( PLAYER_WORK *ew )
{
	Sint8 n ;

	if( Sys->routine_2 ) n = Sys->routine_3 ;
	else n = Sys->routine_1 ;
	if( n >= ew->routine_3 ){
		ew->routine_0 = 99 ;
		ew->disp_flag = 0 ;
		return 1 ;
	}
	return 0 ;
}

/*==============================================================*/
/*			Models set from records of six: kind, step,			*/
/*			place, turn, size and model; into lists 3, 5 and 6	*/
/*==============================================================*/
static void ending_set_sub( Sint8 *p, int n )
{
	PLAYER_WORK *ew ;
	int i ;

	for( i = 0 ; i < n ; i ++ ){
		if( ( ew = Pull_work( 0, 3, 0 ) ) != 0 ){
			ew->work_func = exbs_set_move ;
			ew->disp_flag = 0 ;
			/* an effect's bytes: sub_no its routine (staff_ef_tbl), dir its number in the set; some routines keep a step's frames in type and a scroll's row in sub_type */
			ew->dir = i ;
			ew->sub_no = *p ++ ;
			ew->routine_3 = *p ++ ;
			ew->pos = staff_pos[*p ++] ;
			ew->rot = staff_rot[*p ++] ;
			ew->scale = staff_scale[*p ++] ;
			ew->rate_x = *p ;
			p ++ ;
			ew->obj_no = ew->rate_x ;
			ew->obj = scene_head->obj[( Sint16 )ew->rate_x] ;
			ew->timer0 = 0 ;
			ew->timer1 = 0 ;
			ew->timer2 = 0 ;
			ew->obj_flag = OBJ_POS ;
			if( ew->rot.x ) ew->obj_flag |= OBJ_ROT_X ;
			if( ew->rot.y ) ew->obj_flag |= OBJ_ROT_Y ;
			if( ew->rot.z ) ew->obj_flag |= OBJ_ROT_Z ;
		} else break ;
	}
}

static void ending_set_sub2( Sint8 *p, int n )
{
	PLAYER_WORK *ew ;
	int i ;

	for( i = 0 ; i < n ; i ++ ){
		if( ( ew = Pull_work( 0, 5, 0 ) ) != 0 ){
			ew->work_func = exbs_set_move ;
			ew->disp_flag = 0 ;
			ew->dir = i ;
			ew->sub_no = *p ++ ;
			ew->routine_3 = *p ++ ;
			ew->pos = staff_pos[*p ++] ;
			ew->rot = staff_rot[*p ++] ;
			ew->scale = staff_scale[*p ++] ;
			ew->rate_x = *p ;
			p ++ ;
			ew->obj_no = ew->rate_x ;
			ew->obj = scene_head->obj[( Sint16 )ew->rate_x] ;
			ew->timer0 = 0 ;
			ew->timer1 = 0 ;
			ew->timer2 = 0 ;
			ew->obj_flag = OBJ_POS ;
			if( ew->rot.x ) ew->obj_flag |= OBJ_ROT_X ;
			if( ew->rot.y ) ew->obj_flag |= OBJ_ROT_Y ;
			if( ew->rot.z ) ew->obj_flag |= OBJ_ROT_Z ;
		} else break ;
	}
}

static void ending_set_sub3( Sint8 *p, int n )
{
	PLAYER_WORK *ew ;
	int i ;

	for( i = 0 ; i < n ; i ++ ){
		if( ( ew = Pull_work( 0, 6, 0 ) ) != 0 ){
			ew->work_func = exbs_set_move ;
			ew->disp_flag = 0 ;
			ew->dir = i ;
			ew->sub_no = *p ++ ;
			ew->routine_3 = *p ++ ;
			ew->pos = staff_pos[*p ++] ;
			ew->rot = staff_rot[*p ++] ;
			ew->scale = staff_scale[*p ++] ;
			ew->rate_x = *p ;
			p ++ ;
			ew->obj_no = ew->rate_x ;
			ew->obj = scene_head->obj[( Sint16 )ew->rate_x] ;
			ew->timer0 = 0 ;
			ew->timer1 = 0 ;
			ew->timer2 = 0 ;
			ew->obj_flag = OBJ_POS ;
			if( ew->rot.x ) ew->obj_flag |= OBJ_ROT_X ;
			if( ew->rot.y ) ew->obj_flag |= OBJ_ROT_Y ;
			if( ew->rot.z ) ew->obj_flag |= OBJ_ROT_Z ;
		} else break ;
	}
}

/*==============================================================*/
/*			Ending 3's models, step by step						*/
/*==============================================================*/
static void exbs_set00( void )
{
	static Sint8 staff_end3_ef0[] = {
		1, 11, 1, 1, 0, 3,
		3, 11, 3, 1, 0, 1,
		4, 11, 4, 1, 0, 7,
	} ;
	static Sint8 staff_end3_ef1[] = {
		17, 18, 0, 0, 0, 0,
	} ;

	ending_set_sub( staff_end3_ef0, 3 ) ;
	ending_set_sub3( staff_end3_ef1, 1 ) ;
}

static void staff_end3_set2( void )
{
	static Sint8 staff_end3_ef2[] = {
		2, 9, 2, 0, 0, 8, 0,
	} ;

	ending_set_sub( staff_end3_ef2, 1 ) ;
}

static void staff_end3_set3( void )
{
	static Sint8 staff_end3_ef3[] = {
		6, 18, 8, 0, 0, 6,
	} ;

	ending_set_sub( staff_end3_ef3, 1 ) ;
}

static void staff_end3_set4( void )
{
	static Sint8 staff_end3_ef4[] = {
		0, 15, 8, 0, 0, 5,
		15, 15, 9, 0, 0, 16,
	} ;

	ending_set_sub( staff_end3_ef4, 2 ) ;
}

/* a picture of the narrated ones, and its frame: no -1 for the last */
static void exbs_set05( Sint16 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 5, 0 ) ) == 0 ) return ;
	ew->work_func = exbs_set_move ;
	ew->disp_flag = 0 ;
	if( ew->dir < 0 ) ew->dir = no ;
	else ew->dir = no / 2 ;
	ew->sub_no = 14 ;
	ew->routine_3 = 13 ;
	ew->pos = staff_pos[0] ;
	ew->rot = staff_rot[0] ;
	ew->scale = staff_scale[0] ;
	ew->rate_x = 15 ;
	ew->obj_no = ew->rate_x ;
	ew->obj = scene_head->obj[( Sint16 )ew->rate_x] ;
	ew->timer1 = ew->timer0 = 0 ;
	ew->obj_flag = OBJ_POS ;
	if( ( ew = Pull_work( 0, 5, 0 ) ) == 0 ) return ;
	ew->work_func = exbs_set_move ;
	ew->disp_flag = 0 ;
	ew->dir = no ;
	ew->sub_no = 5 ;
	ew->routine_3 = 13 ;
	ew->pos = staff_pos[10] ;
	ew->rot = staff_rot[0] ;
	ew->scale = staff_scale[0] ;
	if( ew->dir < 0 ) ew->rate_x = 12 ;
	else ew->rate_x = no / 2 + 12 ;
	ew->obj_no = ew->rate_x ;
	ew->obj = scene_head->obj[( Sint16 )ew->rate_x] ;
	ew->timer1 = ew->timer0 = 0 ;
	ew->obj_flag = OBJ_POS ;
}

/* the flash's models, once it has shut */
static void exbs_set06( void )
{
	static Sint8 staff_end3_ef5[] = {
		12, 7, 0, 0, 0, 11,
	} ;
	PLAYER_WORK *ew ;

	ending_set_sub( staff_end3_ef5, 1 ) ;
	if( ( ew = Pull_work( 0, 5, 0 ) ) == 0 ) return ;
	ew->work_func = exbs_set_move ;
	ew->disp_flag = 0 ;
	ew->sub_no = 16 ;
	ew->routine_3 = 9 ;
	ew->pos.x = 0.0f ;
	ew->pos.y = 0.0f ;
	ew->pos.z = 20.0f ;
	ew->rot = staff_rot[0] ;
	ew->scale = staff_scale[0] ;
	ew->timer1 = ew->timer0 = 0 ;
	ew->obj_flag = OBJ_TRNSL | OBJ_FADE | OBJ_BOX ;
	ew->col.a = 0.0f ;
	ew->col.r = 1.0f ;
	ew->col.g = 1.0f ;
	ew->col.b = 1.0f ;
}

static void staff_end3_set5( void )
{
	static Sint8 staff_end3_ef6[] = {
		13, 5, 0, 0, 0, 9,
	} ;

	ending_set_sub( staff_end3_ef6, 1 ) ;
}

/*==============================================================*/
/*			The staff roll's pages and its picture				*/
/*==============================================================*/
static void bs2_set00( void )
{
	static Sint8 staff_roll_ef[] = {
		0, 7, 0, 0, 0, 0,
	} ;
	static Sint8 staff_roll_step[4] = { 3, 4, 5, 7 } ;
	PLAYER_WORK *ew ;
	Sint8 i ;

	ending_set_sub3( staff_roll_ef, 1 ) ;
	for( i = 0 ; i < 4 ; i ++ ){
		if( ( ew = Pull_work( 0, 5, 0 ) ) == 0 ) return ;
		ew->work_func = exbs_set_move ;
		ew->disp_flag = 0 ;
		ew->dir = i ;
		ew->sub_no = 18 ;
		ew->routine_3 = staff_roll_step[i] ;
		ew->pos = staff_pos[0] ;
		ew->rot = staff_rot[0] ;
		ew->scale = staff_scale[0] ;
		ew->acc = ew->pos ;
		ew->acc.y = 24.0f ;
		ew->rate_x = i + 1 ;
		ew->obj_no = ew->rate_x ;
		if( 0 ) ;	/* left out of the build */
		ew->obj = scene_head->obj[( Sint16 )ew->rate_x] ;
		ew->timer0 = 90 ;
		ew->timer1 = i * 480 + 90 ;
		ew->obj_flag = OBJ_POS ;
	}
	if( ( ew = Pull_work( 0, 3, 0 ) ) == 0 ) return ;
	ew->work_func = exbs_set_move ;
	ew->disp_flag = 0 ;
	ew->dir = 0 ;
	ew->sub_no = 0 ;
	ew->routine_3 = 7 ;
	ew->pos = staff_pos[0] ;
	ew->rot = staff_rot[0] ;
	ew->scale = staff_scale[0] ;
	if( Sys->ending_type == 3 ) ew->rate_x = 5 ;
	else ew->rate_x = 6 ;
	ew->obj_no = ew->rate_x ;
	ew->obj = scene_head->obj[( Sint16 )ew->rate_x] ;
	ew->timer1 = ew->timer0 = 0 ;
	ew->timer2 = 0 ;
	ew->col.r = ew->col.g = ew->col.b = 0.6f ;
	ew->obj_flag = OBJ_POS | OBJ_FADE ;
}

/*==============================================================*/
/*			Ending 4's models, step by step						*/
/*==============================================================*/
static void exbs_set10( void )
{
	static Sint8 staff_end4_ef0[] = {
		17, 14, 0, 0, 0, 17,
	} ;
	static Sint8 staff_end4_ef1[] = {
		20, 14, 7, 0, 0, 15,
	} ;
	static Float staff_end4_y[4] = { -4.262f, -4.2f, -1.5f, -1.5f } ;
	PLAYER_WORK *ew ;
	int i ;

	ending_set_sub3( staff_end4_ef0, 1 ) ;
	if( 0 ) ending_set_sub3( staff_end4_ef0, 1 ) ;	/* left out of the build */
	ending_set_sub2( staff_end4_ef1, 1 ) ;
	for( i = 0 ; i < 4 ; i ++ ){
		if( ( ew = Pull_work( 0, 3, 0 ) ) == 0 ) return ;
		ew->work_func = exbs_set_move ;
		ew->disp_flag = 0 ;
		ew->dir = i ;
		ew->routine_3 = 4 ;
		ew->scale = staff_scale[0] ;
		ew->timer1 = 0 ;
		switch( i ){
		case 0 :
		case 1 :
			ew->rate_x = i + 9 ;
			ew->sub_no = 7 ;
			ew->rot = staff_rot[0] ;
			ew->pos = staff_pos[0] ;
			if( i == 0 ) ew->pos.z = -5.5f ;
			else ew->pos.z = -5.45f ;
			ew->acc.z = ew->pos.z ;
			break ;
		case 2 :
			ew->rate_x = 31 ;
			ew->sub_no = 19 ;
			ew->rot = staff_rot[1] ;
			ew->pos = staff_pos[5] ;
			ew->acc.z = 1.0f ;
			ew->timer2 = 30 ;
			break ;
		case 3 :
			ew->rate_x = 31 ;
			ew->sub_no = 19 ;
			ew->rot = staff_rot[1] ;
			ew->pos = staff_pos[6] ;
			ew->acc.z = 0.5f ;
			ew->timer2 = 60 ;
			break ;
		}
		ew->acc.x = ew->pos.x ;
		ew->acc.y = staff_end4_y[i] ;
		ew->obj_no = ew->rate_x ;
		ew->obj = scene_head->obj[( Sint16 )ew->rate_x] ;
		ew->timer0 = 240 ;
		ew->obj_flag = OBJ_POS ;
	}
}

static void exbs_set11( void )
{
	static Sint8 staff_end4_ef2[] = {
		9, 6, 0, 0, 0, 11,
	} ;

	ending_set_sub( staff_end4_ef2, 1 ) ;
}

static void exbs_set12( void )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 3, 0 ) ) == 0 ) return ;
	ew->work_func = exbs_set_move ;
	ew->disp_flag = 0 ;
	ew->sub_no = 10 ;
	ew->routine_3 = 9 ;
	ew->pos = staff_pos[0] ;
	ew->rot = staff_rot[0] ;
	ew->scale = staff_scale[0] ;
	ew->acc = ew->pos ;
	ew->acc.y = -10.89f ;
	ew->rate_x = 13 ;
	ew->obj_no = ew->rate_x ;
	ew->obj = scene_head->obj[( Sint16 )ew->rate_x] ;
	ew->timer0 = 120 ;
	ew->timer1 = 40 ;
	ew->obj_flag = OBJ_POS ;
}

static void exbs_set13( void )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 3, 0 ) ) == 0 ) return ;
	ew->work_func = exbs_set_move ;
	ew->disp_flag = 0 ;
	ew->sub_no = 11 ;
	ew->routine_3 = 14 ;
	ew->pos = staff_pos[0] ;
	ew->rot = staff_rot[0] ;
	ew->scale = staff_scale[0] ;
	ew->acc = ew->pos ;
	ew->acc.y = -7.5f ;
	ew->rate_x = 14 ;
	ew->obj_no = ew->rate_x ;
	ew->obj = scene_head->obj[( Sint16 )ew->rate_x] ;
	ew->timer0 = 300 ;
	ew->timer1 = 0 ;
	ew->obj_flag = OBJ_POS ;
	if( ( ew = Pull_work( 0, 3, 0 ) ) == 0 ) return ;
	ew->work_func = exbs_set_move ;
	ew->disp_flag = 0 ;
	ew->sub_no = 8 ;
	ew->routine_3 = 11 ;
	ew->pos = staff_pos[0] ;
	ew->rot = staff_rot[0] ;
	ew->scale = staff_scale[0] ;
	ew->rate_x = 19 ;
	ew->obj_no = ew->rate_x ;
	ew->obj = scene_head->obj[( Sint16 )ew->rate_x] ;
	ew->type = 8 ;
	ew->sub_type = 6 ;
	ew->timer1 = ew->timer0 = 0 ;
	ew->obj_flag = OBJ_POS ;
}

static void exbs_set14( void )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 3, 0 ) ) == 0 ) return ;
	ew->work_func = exbs_set_move ;
	ew->disp_flag = 0 ;
	ew->sub_no = 8 ;
	ew->routine_3 = 14 ;
	ew->pos = staff_pos[0] ;
	ew->rot = staff_rot[0] ;
	ew->scale = staff_scale[0] ;
	ew->rate_x = 1 ;
	ew->obj_no = ew->rate_x ;
	ew->obj = scene_head->obj[( Sint16 )ew->rate_x] ;
	ew->type = 8 ;
	ew->sub_type = 6 ;
	ew->timer1 = ew->timer0 = 0 ;
	ew->obj_flag = OBJ_POS ;
}

/*==============================================================*/
/*			The scene's steps cleared							*/
/*==============================================================*/
static void to_staff_init( void )
{
	Sys->routine_1 = 0 ;
	Sys->routine_2 = 0 ;
	Sys->routine_3 = 0 ;
	Sys->exit_flag = 0 ;
	Sys->timer0 = 0 ;
	Sys->timer1 = 0 ;
	Sys->timer2 = 0 ;
	Sys->timer3 = 0 ;
	Sys->timer4 = 0 ;
	Sys->timer5 = 0 ;
	Sys->timer6 = 0 ;
}

/*==============================================================*/
/*			The ending done: on to the next scene				*/
/*==============================================================*/
static void ending_stuf( void )
{
	StaffrollMain() ;
}

static void ending_exit( void )
{
	Sys->scene_no = 5 ;
	Sys->routine_0 = 0 ;
	Sys->routine_1 = 0 ;
	Sys->routine_2 = 0 ;
	Sys->routine_3 = 0 ;
	Sys->exit_flag = 0 ;
	Sys->play_side = 0 ;
}

/*==============================================================*/
/*			The lines shown, in a colour at one of the places	*/
/*			dm_mes_put00 has: -1 for none						*/
/*==============================================================*/
static void staff_mes_set( Sint32 no, Sint32 col, Sint8 pos )
{
	staff_mes_no = no ;
	if( staff_mes_no < 0 ) return ;
	if( pos ) staff_mes_flag = 0 ;
	else staff_mes_flag = 1 ;
	dm_mes_put00( no, pos, col ) ;
}

/*==============================================================*/
/*			A page of the roll's lines, each from its time		*/
/*==============================================================*/
typedef struct {
	Sint8	no ;	/* the message */
	Sint16	time ;	/* the page's frame it is shown from */
	Sint32	col ;	/* its colour */
} STAFF_ROLL_MES ;

static void staff_roll_mes( Sint8 page )
{
	static STAFF_ROLL_MES staff_roll_mes0[] = { { 38, 240, 0 }, { 39, 480, 0 }, } ;
	static STAFF_ROLL_MES staff_roll_mes1[] = { { 40, 240, 0 }, { 41, 480, 0 }, } ;
	static STAFF_ROLL_MES staff_roll_mes2[] = { { 42, 240, 0 }, { 43, 480, 0 }, } ;
	static STAFF_ROLL_MES staff_roll_mes3[] = {
		{ 44, 100, 12 }, { 45, 200, 13 }, { 46, 300, 12 }, { 47, 400, 13 },
	} ;
	static STAFF_ROLL_MES *staff_roll_mes_tbl[4] = {
		staff_roll_mes0, staff_roll_mes1, staff_roll_mes2, staff_roll_mes3,
	} ;
	static Sint8 staff_roll_mes_max[4] = { 1, 1, 1, 3 } ;
	STAFF_ROLL_MES *mes ;

	mes = staff_roll_mes_tbl[page] ;
	mes += staff_line ;
	staff_mes_flag = 0 ;
	if( Sys->timer0 >= mes->time ){
		staff_line ++ ;
		if( staff_line > staff_roll_mes_max[page] ) staff_line = staff_roll_mes_max[page] ;
	}
	dm_mes_put00( mes->no, 1, mes->col ) ;
}

/****************************************************************/
/*			A message from the country's file, line by line,	*/
/*			centred in Japan (always on the Dreamcast)			*/
/****************************************************************/
void dm_mes_put( Sint32 no, Sint32 col, VEC3 *pos )
{
	char str[80] ;
	Sint16 lines ;
	Sint32 tbl, base ;	/* the message's table of lines: its address, as a number */
	Sint16 x, y, i ;
	Sint32 ofs ;
	Sint8 *cnt ;
	Sint32 *top ;
	char *ptr ;
	int len ;

	ofs = MES_TBL[1] ;
	cnt = ( Sint8 * )ofs ;
	cnt += MES_ADRS ;
	lines = cnt[no] ;
	ofs = MES_TBL[0] ;
	top = ( Sint32 * )( ofs + MES_ADRS ) ;
	ofs = top[no] ;
	ofs = ofs + MES_ADRS ;
	tbl = ofs ;
	font_col_set( col ) ;
	x = pos->x ;
	y = pos->y ;
	for( i = 0, base = tbl ; i < lines ; i ++ ){
		ptr = ( char * )( i * 4 ) ;	/* the line's place in the table, then the table's address added */
		ofs = *( Sint32 * )( ptr + base ) ;
		ofs += MES_ADRS ;
		strcpy( str, ( char * )ofs ) ;
		mes_name_set( str, x, y ) ;
		mes_col_set( no, i ) ;
#ifdef TARGET_DC
		len = strlen( str ) ;
		font_print( ( 40 - len ) * 5 + x, y, pos->z, str ) ;
#else
		if( Sys->country == 0 ){
			len = strlen( str ) ;
			font_print( ( 40 - len ) * 5 + x, y, pos->z, str ) ;
		}
		else font_print( x, y, pos->z, str ) ;
#endif
		y += 24 ;
	}
}

/****************************************************************/
/*			A message at one of six places						*/
/****************************************************************/
static Sint16 mes_pos[12] = { 120, 64, 120, 346, 180, 64, 180, 346, 60, 64, 60, 346 } ;

void dm_mes_put00( Sint32 no, Sint32 pos, Sint32 col )
{
	VEC3 p ;

	p.x = mes_pos[pos * 2] ;
	p.y = mes_pos[pos * 2 + 1] ;
	p.z = 2.0f ;
	dm_mes_put( no, col, &p ) ;
}

#ifdef TARGET_DC
/****************************************************************/
/*			A message at one of six places, asked for now and	*/
/*			put on the screen in the frame's drawing			*/
/****************************************************************/
void mes_req_clear( void )
{
	mes_req.no = 0 ;
	mes_req.pos = 0 ;
	mes_req.col = 0 ;
	mes_req.flag = 0 ;
}

void mes_req_set( Sint32 no, Sint32 pos, Sint32 col )
{
	mes_req.no = no ;
	mes_req.pos = pos ;
	mes_req.col = col ;
	mes_req.flag = 1 ;
}

void mes_req_put( void )
{
	VEC3 p ;
	Sint32 no, col ;

	if( mes_req.flag ){
		p.x = mes_pos[mes_req.pos * 2] ;
		p.y = mes_pos[mes_req.pos * 2 + 1] ;
		p.z = 2.0f ;
		col = mes_req.col ;
		no = mes_req.no ;
		dm_mes_put( no, col, &p ) ;
		mes_req.flag = 0 ;
	}
}
#endif
#ifndef CVS2_REV2
void mes_dummy( void )
{
}
#endif

/* a side's member's name put in for its mark in a line, and drawn in its colour */
static void mes_name_set( char *str, Sint32 x, Sint32 y )
{
#ifdef TARGET_DC
	char name[24] ;
	char col[2] = { 6, 8 } ;
	char code[16] ;
	PLAYER_WORK *pl ;
	int len ;
	Sint16 pos ;
	Sint8 i, no, chr ;
	Sint8 side, color ;
#elif defined( TARGET_US )
	char name[24] ;
	char col[2] = { 6, 8 } ;
	PLAYER_WORK *pl ;
	int len ;
	Sint16 pos ;
	Sint8 i, no, chr ;
	Sint8 side, color ;
#else
	PLAYER_WORK *pl ;
	Sint16 len ;
	char name[24] ;
	char col[2] = { 6, 8 } ;
	Sint8 i, no, chr ;
	Sint16 pos ;
	Sint8 side, color ;
#endif

	len = strlen( str ) ;
#ifdef TARGET_US
	if( 0 ) len = strlen( col ) ;	/* left out of the build */
#else
	if( 0 ) len = strlen( str ) ;	/* left out of the build */
#endif
	no = -1 ;
	for( i = 0 ; i < len ; i ++ ){
		if( !strncmp( str + i, "\x81\x9c", 2 ) ){
			no = 0 ;
			break ;
		}
		else if( !strncmp( str + i, "\x81\x9b", 2 ) ){
			no = 1 ;
			break ;
		}
		else if( !strncmp( str + i, "\x81\x9d", 2 ) ){
			no = 2 ;
			break ;
		}
	}
	if( no < 0 ) return ;
	side = Sys->winner ;
	pos = i ;
	chr = ( pl = &pl_work[side], pl->team_pl_type[no] ) ;	/* the winner's team, and its member's fighter from it */
	color = pl->team_color[no] ;	/* used on the DC only */
#ifdef TARGET_DC
	if( color > 7 ){
		code[name_decode2( col_edit_name[chr], code )] = 0 ;
		font_str_zen( code, name ) ;
	} else strcpy( name, pl_name_jpn_mes[chr] ) ;
#else
	if( Sys->country == 0 ) strcpy( name, pl_name_jpn_mes[chr] ) ;
	else {
		strncpy( name, pl_name_etc[chr], 8 ) ;
		name[8] = 0 ;
	}
#endif
	str[pos] = 0 ;
	strcat( str, name ) ;
	strcat( str, "!" ) ;
	len = strlen( str ) ;
	font_col_set( col[pl_sex_tbl[chr]] ) ;
#ifdef TARGET_DC
	font_print( ( 40 - len ) * 5 + x + ( float )( pos * 10 ), y, 1.0f, name ) ;
#else
	if( Sys->country == 0 ) font_print( ( 40 - len ) * 5 + pos * 10 + x, y, 1.0f, name ) ;
	else font_print( pos * 10 + x, y, 1.0f, name ) ;
#endif
	font_col_set( FONT_WHITE ) ;
}

/* message 231's second line in colour 10 */
static void mes_col_set( Sint16 no, Sint16 line )
{
	if( no == 231 && line == 1 ) font_col_set( 10 ) ;
}
