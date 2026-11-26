/* A talk without a camera's keys: its models, each moved by its keys and its own way of moving,
   its steps (the narrator's lines and the fade out) and its lines; Start skips it. */
#include "system.h"
#include "nl.h"
#include "work.h"
#include "scr.h"
#include "font.h"
#include "player.h"

/* a step of the talk: its frames, the screen faded as it starts, and the narrator's line (-1
   none) */
typedef struct {
	Sint16	time ;		/* 000: -1 ends the talk */
	Sint8	fade ;		/* 002 */
	Sint8	na ;		/* 003 */
} TALK4_STEP ;

/* a key of a model: its frames, its place, size and colour, set at once or moved to from the key
   before, and whether it is shown */
typedef struct {
	Sint16	time ;		/* 000: -1 ends the model */
	Sint8	pos ;		/* 002 */
	Sint8	scale ;		/* 003 */
	Sint8	unk_04 ;	/* 004 */
	Sint8	col ;		/* 005 */
	Sint8	jump ;		/* 006 */
	Sint8	disp ;		/* 007 */
} TALK4_KEY ;

/* a model of the talk: its model, its keys, how it moves, and its turn */
typedef struct {
	Sint8	obj ;		/* 000: -1 after the last */
	Sint8	key ;		/* 001 */
	Sint8	kind ;		/* 002 */
	Sint8	no ;		/* 003 */
} TALK4_OBJ ;

/* a line: its frames, its line (from the 15th), and where it is shown (13 at the top; -1 none) */
typedef struct {
	Sint16	time ;		/* 000: -1 after the last */
	Uint8	no ;		/* 002 */
	Sint8	pos ;		/* 003 */
} TALK4_MSG ;

extern Sint32 CheckDemoCut( Sint32 mode ) ;
extern void ending_sl_vo_work_init( void ) ;
extern void ending_sl_vo_init( Sint8 in, Uint8 no, Sint16 time ) ;
extern void ending_sl_vo_move( void ) ;
extern void dm_mes_put00( Sint32 no, Sint32 pos, Sint32 col ) ;

static void dm24_init( void ) ;
static void dm24_wait( void ) ;
static void dm24_move( void ) ;
static void dm24_exit( void ) ;
static void dm24_mes_init( void ) ;
static void dm24_mes_move( void ) ;
static void dm24_work_set( void ) ;
static void dm24_work_ini( PLAYER_WORK *ew ) ;
static void dm24_work_move( PLAYER_WORK *ew ) ;
static void dm24_work_mov00( PLAYER_WORK *ew ) ;
static void dm24_work_mov01( PLAYER_WORK *ew ) ;
static void dm24_work_mov02( PLAYER_WORK *ew ) ;
static void dm24_work_mov03( PLAYER_WORK *ew ) ;
static void dm24_work_mov04( PLAYER_WORK *ew ) ;
static void dm24_work_mov05( PLAYER_WORK *ew ) ;
static void dm24_work_mov06( PLAYER_WORK *ew ) ;
static void talk4_obj_key( PLAYER_WORK *ew ) ;
static void talk4_obj_free( PLAYER_WORK *ew ) ;
static void dm24_work_calc( PLAYER_WORK *ew ) ;
static VEC3 talk4_vec_move( VEC3 *from, VEC3 *to, Sint32 n, Sint32 t ) ;
static NLCOLOR talk4_col_move( NLCOLOR *from, NLCOLOR *to, Sint32 n, Sint32 t ) ;
static float talk4_float_move( float from, float to, Sint32 n, Sint32 t ) ;

static VEC3 talk4_pos[] = {
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, -2.99f, 0.0f },
	{ 0.0f, -7.15f, -7.9975f },
	{ 0.0f, -10.4243f, 0.0f },
	{ 0.0f, -0.3f, 0.0f },
	{ 0.0f, 0.2f, 0.0f },
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.1f, 0.0f },
	{ -3.1f, -0.6147f, 0.0f },
	{ -3.1f, -9.4243f, 0.0f },
	{ 0.0f, 8.0f, -6.9916f },
	{ -0.25f, -4.4f, -6.84f },
	{ -0.25f, 1.6f, -6.84f },
	{ 0.0f, -5.85f, -6.7915f },
	{ -0.15f, 0.0f, -8.2136f },
	{ 0.0f, 2.0f, -6.9916f },
	{ -0.8f, 2.1675f, -6.8949f },
	{ -0.8f, -3.8325f, -6.8949f },
	{ 0.0f, -1.15f, -7.9975f },
	{ 0.0f, -1.0f, 0.0f },
	{ 0.0f, -6.0f, -7.2475f },
	{ 0.0f, 0.0f, -7.2475f },
	{ 0.0f, 0.0f, -7.8088f },
	{ 0.0f, 0.0f, -6.4913f },
	{ 0.0f, 0.0f, -6.4923f },
	{ 0.0f, 0.0f, -0.01f },
} ;
static NLCOLOR talk4_col[] = {
	{ 1.0f, 1.0f, 1.0f, 1.0f },
	{ 0.0f, 1.0f, 1.0f, 1.0f },
	{ 0.5f, 1.0f, 1.0f, 1.0f },
	{ 1.0f, 0.0f, 0.0f, 0.0f },
	{ 1.0f, 0.4f, 0.4f, 0.4f },
	{ 1.0f, 0.7f, 0.7f, 0.7f },
	{ 1.0f, 1.0f, 1.0f, 1.0f },
	{ 1.0f, 0.7f, 0.7f, 0.7f },
} ;
static VEC3 talk4_scale[] = {
	{ 1.0f, 1.0f, 1.0f },
	{ 5.0f, 1.0f, 1.0f },
	{ 1.0f, 1.0f, 1.0f },
	{ 1.2f, 1.1f, 1.0f },
	{ 1.1f, 1.1f, 1.0f },
	{ 1.2f, 1.1f, 1.0f },
	{ 1.0f, 0.9f, 1.0f },
} ;
static TALK4_STEP talk4_step[] = {
	{     1,   0,   0 },
	{   664,   0,  -1 },
	{    50,   0,   1 },
	{   150,   0,   2 },
	{   160,   0,   4 },
	{    60,   1,  -1 },
	{    -1,   0,  -1 },
} ;
static TALK4_KEY talk4_key0[] = {
	{   150,   0,   0,   0,   0,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK4_KEY talk4_key1[] = {
	{   150,  23,   0,   0,   0,   1,   0 },
	{   360,  23,   0,   0,   0,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK4_KEY talk4_key2[] = {
	{   510,  18,   6,   0,   0,   1,   0 },
	{   205,  18,   6,   0,   0,   1,   1 },
	{   120,   2,   6,   0,   0,   0,   1 },
	{   250,   2,   6,   0,   0,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK4_KEY talk4_key3[] = {
	{   510,  10,   0,   0,   0,   1,   0 },
	{   205,  10,   0,   0,   0,   1,   1 },
	{   120,  15,   0,   0,   0,   0,   1 },
	{   250,  15,   0,   0,   0,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK4_KEY talk4_key4[] = {
	{   835,  13,   0,   0,   1,   1,   0 },
	{    30,  13,   0,   0,   1,   1,   0 },
	{   160,  13,   0,   0,   0,   0,   1 },
	{    60,  13,   0,   0,   0,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK4_KEY talk4_key5[] = {
	{   510,  19,   0,   0,   0,   1,   0 },
	{    90,  19,   0,   0,   0,   1,   1 },
	{    60,  19,   0,   0,   0,   1,   1 },
	{     5,   1,   0,   0,   0,   0,   1 },
	{    50,   1,   0,   0,   0,   1,   1 },
	{    80,   3,   0,   0,   0,   0,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK4_KEY talk4_key6[] = {
	{   660,  25,   0,   0,   0,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK4_KEY talk4_key7[] = {
	{   510,  12,   0,   0,   0,   1,   0 },
	{   205,  12,   0,   0,   0,   1,   1 },
	{   120,  11,   0,   0,   0,   0,   1 },
	{   250,  11,   0,   0,   0,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK4_KEY talk4_key8[] = {
	{   150,  14,   0,   0,   0,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK4_KEY talk4_key9[] = {
	{   510,   0,   0,   0,   0,   1,   0 },
	{    90,   0,   0,   0,   0,   1,   1 },
	{    60,   0,   0,   0,   0,   1,   1 },
	{     5,   0,   1,   0,   0,   0,   1 },
	{    50,   0,   1,   0,   0,   1,   1 },
	{    80,   3,   1,   0,   0,   0,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK4_KEY talk4_key10[] = {
	{   510,  16,   0,   0,   0,   1,   0 },
	{   205,  16,   0,   0,   0,   1,   1 },
	{   120,  17,   0,   0,   0,   0,   1 },
	{   250,  17,   0,   0,   0,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK4_KEY talk4_key11[] = {
	{   510,  21,   0,   0,   2,   1,   0 },
	{   205,  21,   0,   0,   2,   1,   1 },
	{   120,  20,   0,   0,   2,   0,   1 },
	{   250,  20,   0,   0,   2,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK4_KEY talk4_key12[] = {
	{   150,   0,   0,   0,   0,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK4_KEY talk4_key13[] = {
	{   150,   0,   0,   0,   0,   1,   0 },
	{   510,   0,   0,   0,   0,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK4_KEY talk4_key14[] = {
	{   150,  22,   0,   0,   0,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK4_KEY talk4_key15[] = {
	{   150,  24,   0,   0,   0,   1,   0 },
	{   360,  24,   0,   0,   0,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK4_KEY *talk4_key_tbl[] = {
	talk4_key0, talk4_key1, talk4_key2, talk4_key3, talk4_key4,
	talk4_key5, talk4_key6, talk4_key7, talk4_key8, talk4_key9,
	talk4_key10, talk4_key11, talk4_key12, talk4_key13, talk4_key14,
	talk4_key15,
} ;
static TALK4_OBJ talk4_obj[] = {
	{   2,   8,   6,   0 },
	{  13,  14,   0,   0 },
	{   0,   1,   0,   0 },
	{   1,  15,   0,   0 },
	{   7,   2,   5,   0 },
	{   5,   3,   2,   0 },
	{  14,   7,   3,   0 },
	{  14,   7,   3,   1 },
	{  12,  10,   4,   0 },
	{   6,   4,   2,   0 },
	{   4,   5,   1,   0 },
	{  16,  11,   0,   0 },
	{   8,  12,   0,   0 },
	{   9,  13,   0,   0 },
	{  10,   6,   0,   0 },
	{  -1,   0,   0,   0 },
} ;
static TALK4_MSG talk4_msg[] = {
	{   150,   2, 13 },
	{   180,   3, 25 },
	{   180,   4, 25 },
	{   150,   5, 25 },
	{    -1,   0, -1 },
} ;

/****************************************************************/
/*			The talk: 1 once it has ended						*/
/****************************************************************/
Sint32 Dm24_set( void )
{
	static void ( *talk4_jmp[] )( void ) = {
		dm24_init, dm24_wait, dm24_move, dm24_exit,
	} ;

	talk4_jmp[Sys->exit_flag]() ;
	if( Sys->exit_flag == 0 ) return 1 ;
	if( CheckDemoCut( 1 ) ) Sys->exit_flag = 3 ;
	if( !Sys->talk_skip ) Work_move( 5 ) ;
	SysTransSet( scene_disp_c ) ;
	return 0 ;
}

/* the lines and the files; none once skipped */
static void dm24_init( void )
{
	if( Sys->talk_skip ){
		Sys->exit_flag = 0 ;
		Sys->talk_skip = 0 ;
		return ;
	}
	Sys->exit_flag ++ ;
	Sys->timer2 = Sys->timer6 = Sys->timer5 = Sys->timer4 = Sys->timer3 = 0 ;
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
	dm24_mes_init() ;
	ending_sl_vo_work_init() ;
	scene_file_set( SCENE_TALK_4 ) ;
	country_file2_load() ;
	scene_sound_load( 1 ) ;
	Sys->timer6 = talk4_step[Sys->timer3].time ;
}

/* once the files are in: the models, the fade in, the song and the narrator */
static void dm24_wait( void )
{
	if( LoadBusyCheck() ) return ;
	Sys->exit_flag ++ ;
	dm24_work_set() ;
	fade_set( 0xffff0000, 20, 0 ) ;
	sdStreamStopN() ;
#ifdef TARGET_DC
	bgm_load( BGM_DM02 ) ;
#else
	bgm_req( BGM_DM02 ) ;
#endif
	Sys->timer2 = 1 ;
	if( talk4_step[Sys->timer3].na >= 0 ){
		CpSnd_sl_vo_Req( talk4_step[Sys->timer3].na, 8, 0 ) ;
	}
}

/* the steps, to the last */
static void dm24_move( void )
{
	if( -- Sys->timer6 <= 0 ){
		Sys->timer3 ++ ;
		Sys->timer6 = talk4_step[Sys->timer3].time ;
		if( talk4_step[Sys->timer3].fade != 0 ){
			fade_set( 0xff101010, 60, 1 ) ;
			ending_sl_vo_init( 0, 2, 60 ) ;
		}
		if( talk4_step[Sys->timer3].na >= 0 ){
			CpSnd_sl_vo_Req( talk4_step[Sys->timer3].na, 8, 0 ) ;
		}
		if( Sys->timer6 == -1 ){
			Sys->exit_flag ++ ;
			return ;
		}
	}
	ending_sl_vo_move() ;
	dm24_mes_move() ;
}

/* the fade out: the talk marked seen once its files were in, the narrator stopped, the music
   too otherwise, and the models freed */
static void dm24_exit( void )
{
	if( fade_cnt() ) return ;
	Sys->exit_flag = 0 ;
	Sys->timer6 = Sys->timer5 = Sys->timer4 = Sys->timer3 = 0 ;
	Sys->talk_bgm_flag = 0 ;
	if( Sys->timer2 ) Sys->talk_bgm_flag = 1 ;
	CpSnd_sl_vo_Req( 3, 8, 0 ) ;
	if( !Sys->talk_bgm_flag ) sdStreamStopN() ;
	Sys->talk_skip = 0 ;
	Work_chain_init( 5 ) ;
}

/****************************************************************/
/*			The lines											*/
/****************************************************************/
static void dm24_mes_init( void )
{
	Sys->timer5 = 0 ;
	Sys->timer4 = talk4_msg[Sys->timer5].time ;
	nfInit( 0 ) ;
}

static void dm24_mes_move( void )
{
	Sint16 line ;

	if( Sys->timer4 < 0 ) return ;
	if( -- Sys->timer4 == 0 ){
		Sys->timer5 ++ ;
		Sys->timer4 = talk4_msg[Sys->timer5].time ;
		if( Sys->timer4 < 0 ) return ;
	}
	if( talk4_msg[Sys->timer5].pos >= 0 ){
		line = talk4_msg[Sys->timer5].no + 15 ;
		if( talk4_msg[Sys->timer5].pos == 13 ) dm_mes_put00( line, 2, 3 ) ;
		else dm_mes_put00( line, 4, 10 ) ;
	}
}

/****************************************************************/
/*			The models											*/
/****************************************************************/
static void dm24_work_set( void )
{
	PLAYER_WORK *ew ;
	int i ;

	for( i = 0 ; ; i ++ ){
		if( talk4_obj[i].obj < 0 ) return ;
		if( ( ew = Pull_work( 0, 5, 0 ) ) == 0 ) break ;
		ew->work_func = dm24_work_move ;
		ew->rate_y = i ;
		dm24_work_ini( ew ) ;
	}
}

/* at its first key */
static void dm24_work_ini( PLAYER_WORK *ew )
{
	TALK4_OBJ *obj ;
	TALK4_KEY *key ;

	ew->rate_x = 0 ;
	obj = &talk4_obj[ew->rate_y] ;
	key = &talk4_key_tbl[obj->key][ew->rate_x] ;
	ew->obj_flag = OBJ_POS | OBJ_TRNSL | OBJ_FADE ;
	ew->pos = talk4_pos[key->pos] ;
	ew->spd = ew->pos ;
	ew->col = talk4_col[key->col] ;
	/* type: its routine (talk4_obj_jmp); sub_no its number */
	ew->type = obj->kind ;
	ew->sub_no = obj->no ;
	ew->obj_no = obj->obj ;
	ew->obj = scene_head->obj[obj->obj] ;
	ew->timer0 = key->time ;
	ew->disp_flag = key->disp ;
}

/* its keys, then by how it moves */
static void dm24_work_move( PLAYER_WORK *ew )
{
	static void ( *talk4_obj_jmp[] )( PLAYER_WORK *ew ) = {
		dm24_work_mov00, dm24_work_mov01, dm24_work_mov02, dm24_work_mov03, dm24_work_mov04,
		dm24_work_mov05, dm24_work_mov06,
	} ;

	talk4_obj_key( ew ) ;
	talk4_obj_jmp[ew->type]( ew ) ;
}

/* by its keys alone */
static void dm24_work_mov00( PLAYER_WORK *ew )
{
	dm24_work_calc( ew ) ;
}

/* bobbing up and down from its place through its second key */
static void dm24_work_mov01( PLAYER_WORK *ew )
{
	Sint8 tbl[8] = { -15, 10, 0, 10, 0, 0, 8, 15 } ;
	Sint8 n ;
	float f ;

	if( ew->rate_x == 1 ){
		n = ( ew->timer0 / 2 ) % 8 ;
		f = tbl[n] * 0.01f ;
		ew->pos.y = ew->spd.y + f ;
	} else {
		dm24_work_calc( ew ) ;
	}
}

/* swaying from side to side, a step for so many frames each, from its third key */
static void dm24_work_mov02( PLAYER_WORK *ew )
{
	Sint8 x_tbl[8] = { 30, -40, 60, 0, -20, 40, -80, 0 } ;
	Sint8 time[8] = { 2, 1, 1, 2, 3, 1, 2, 1 } ;

	if( ew->routine_0 == 0 ){
		ew->routine_0 ++ ;
		ew->spd = ew->pos ;
		ew->acc = talk4_scale[0] ;
		ew->rate_gx = 0 ;
		ew->timer1 = time[ew->rate_gx] ;
	}
	if( -- ew->timer1 <= 0 ){
		ew->rate_gx = ( ew->rate_gx + 1 ) % 8 ;
		ew->timer1 = time[ew->rate_gx] ;
	}
	switch( ew->rate_x ){
	case 0:
	case 1:
		dm24_work_calc( ew ) ;
		break ;
	case 2:
		dm24_work_calc( ew ) ;
	default:
		ew->pos.x = x_tbl[ew->rate_gx] * 0.001f + ew->spd.x ;
		break ;
	}
}

/* from its third key, after a wait by its turn, glowing: swelling every 60 frames, and darkened
   and lit again */
static void dm24_work_mov03( PLAYER_WORK *ew )
{
	if( ew->routine_0 == 0 ){
		ew->routine_0 ++ ;
		ew->obj_flag = OBJ_POS | OBJ_SCALE | OBJ_TRNSL_MODE | OBJ_FADE ;
		ew->trnsl_src = 4 ;
		ew->trnsl_dst = 1 ;
		ew->col = talk4_col[3] ;
		ew->scale = talk4_scale[2] ;
		ew->timer1 = 60 ;
		ew->rate_gx = 20 ;
		ew->rate_gy = ew->sub_no * 30 ;
	}
	switch( ew->rate_x ){
	case 0:
	case 1:
		break ;
	case 2:
		dm24_work_calc( ew ) ;
	default:
		if( -- ew->rate_gy > 0 ) return ;
		ew->rate_gy = 0 ;
		if( -- ew->timer1 <= 0 ){
			ew->timer1 = 60 ;
			ew->scale = talk4_scale[2] ;
		} else {
			ew->scale = talk4_vec_move( &talk4_scale[2], &talk4_scale[3], 60, 60 - ew->timer1 ) ;
		}
		switch( ew->routine_1 ){
		case 0:
			if( -- ew->rate_gx <= 0 ){
				ew->routine_1 ++ ;
				ew->rate_gx = 10 ;
				ew->col = talk4_col[0] ;
				break ;
			}
			ew->col = talk4_col_move( &talk4_col[3], &talk4_col[0], 20, 20 - ew->rate_gx ) ;
			break ;
		case 1:
			if( -- ew->rate_gx <= 0 ){
				ew->routine_1 ++ ;
				ew->rate_gx = 30 ;
			}
			break ;
		case 2:
			if( -- ew->rate_gx <= 0 ){
				ew->routine_1 = 0 ;
				ew->rate_gx = 20 ;
				ew->col = talk4_col[3] ;
				break ;
			}
			ew->col = talk4_col_move( &talk4_col[0], &talk4_col[3], 30, 30 - ew->rate_gx ) ;
			break ;
		}
		break ;
	}
}

/* the same, the first swell and glow twice as slow */
static void dm24_work_mov04( PLAYER_WORK *ew )
{
	Sint16 dark, light, wait, size ;
	Sint32 n ;

	if( ew->routine_1 == 0 ) n = 2 ;
	else n = 1 ;
	dark = n * 26 ;
	light = n * 30 ;
	wait = n * 4 ;
	size = n * 60 ;
	if( ew->routine_0 == 0 ){
		ew->routine_0 ++ ;
		ew->obj_flag = OBJ_POS | OBJ_SCALE | OBJ_TRNSL_MODE | OBJ_FADE ;
		ew->trnsl_src = 4 ;
		ew->trnsl_dst = 1 ;
		ew->col = talk4_col[3] ;
		ew->scale = talk4_scale[2] ;
		ew->timer1 = size ;
		ew->rate_gx = dark ;
		ew->rate_gy = 30 ;
	}
	switch( ew->rate_x ){
	case 0:
	case 1:
		break ;
	case 2:
		dm24_work_calc( ew ) ;
	default:
		if( -- ew->rate_gy > 0 ) return ;
		ew->rate_gy = 0 ;
		if( -- ew->timer1 <= 0 ){
			ew->routine_1 ++ ;
			ew->timer1 = 60 ;
			ew->scale = talk4_scale[2] ;
		} else {
			ew->scale = talk4_vec_move( &talk4_scale[2], &talk4_scale[4], size, size - ew->timer1 ) ;
		}
		switch( ew->routine_2 ){
		case 0:
			if( -- ew->rate_gx <= 0 ){
				ew->routine_2 ++ ;
				ew->rate_gx = wait ;
				ew->col = talk4_col[0] ;
				break ;
			}
			ew->col = talk4_col_move( &talk4_col[3], &talk4_col[0], dark, dark - ew->rate_gx ) ;
			break ;
		case 1:
			if( -- ew->rate_gx <= 0 ){
				ew->routine_2 ++ ;
				ew->rate_gx = light ;
			}
			break ;
		case 2:
			if( -- ew->rate_gx <= 0 ){
				ew->routine_2 = 0 ;
				ew->rate_gx = 26 ;
				ew->col = talk4_col[3] ;
				break ;
			}
			ew->col = talk4_col_move( &talk4_col[0], &talk4_col[3], light, light - ew->rate_gx ) ;
			break ;
		}
		break ;
	}
}

/* flashing between two colours every 30 frames from its second key, and shaking from side to
   side from its third */
static void dm24_work_mov05( PLAYER_WORK *ew )
{
	Sint8 n ;

	if( ew->routine_0 == 0 ){
		ew->routine_0 ++ ;
		ew->obj_flag = OBJ_POS | OBJ_SCALE | OBJ_FADE ;
		ew->spd = ew->pos ;
		ew->rate_gx = 0 ;
		ew->timer1 = 30 ;
		ew->col = talk4_col[6] ;
		ew->scale = talk4_scale[6] ;
	}
	switch( ew->rate_x ){
	case 0:
		ew->col = talk4_col[5] ;
		break ;
	case 1:
	case 2:
		dm24_work_calc( ew ) ;
	default:
		if( -- ew->timer1 <= 0 ){
			ew->timer1 = 30 ;
			ew->rate_gx ^= 1 ;
		}
		if( ew->rate_gx == 0 ){
			ew->col = talk4_col_move( &talk4_col[6], &talk4_col[7], 30, 30 - ew->timer1 ) ;
		} else {
			ew->col = talk4_col_move( &talk4_col[7], &talk4_col[6], 30, 30 - ew->timer1 ) ;
		}
		if( ew->rate_x > 1 ){
			n = ( ew->timer1 / 2 ) % 2 ;
			ew->pos.x = n * 0.2f + ew->spd.x ;
		}
		break ;
	}
}

/* shaking up and down for 30 frames */
static void dm24_work_mov06( PLAYER_WORK *ew )
{
	Sint8 n ;

	if( ew->routine_1 == 0 ){
		ew->routine_1 ++ ;
		ew->spd = ew->pos ;
		ew->timer1 = 30 ;
	}
	if( -- ew->timer1 > 0 ){
		n = ( ew->timer1 / 2 ) % 2 ;
		ew->pos.y = n * 0.2f + ew->spd.y ;
	} else {
		ew->timer1 = 0 ;
	}
}

/* its keys while the talk runs, then freed */
static void talk4_obj_key( PLAYER_WORK *ew )
{
	TALK4_OBJ *obj ;
	TALK4_KEY *key ;

	if( Sys->exit_flag == 0 ){
		ew->disp_flag = 0 ;
		talk4_obj_free( ew ) ;
		return ;
	}
	obj = &talk4_obj[ew->rate_y] ;
	if( -- ew->timer0 <= 0 ){
		ew->rate_x ++ ;
		key = &talk4_key_tbl[obj->key][ew->rate_x] ;
		ew->timer0 = key->time ;
		ew->disp_flag = key->disp ;
		if( ew->timer0 < 0 ){
			ew->disp_flag = 0 ;
			talk4_obj_free( ew ) ;
		}
	}
}

static void talk4_obj_free( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/* at its key, or moved to its place, colour and size from the key before */
static void dm24_work_calc( PLAYER_WORK *ew )
{
	TALK4_OBJ *obj ;
	TALK4_KEY *key, *old ;
	Sint32 n, t ;
	VEC3 *tbl ;

	obj = &talk4_obj[ew->rate_y] ;
	key = &talk4_key_tbl[obj->key][ew->rate_x] ;
	if( key->jump ){
		ew->pos = talk4_pos[key->pos] ;
		ew->col = talk4_col[key->col] ;
		ew->scale = talk4_scale[key->scale] ;
		return ;
	}
	key = &talk4_key_tbl[obj->key][ew->rate_x] ;
	old = &talk4_key_tbl[obj->key][ew->rate_x - 1] ;
	t = n = key->time ;
	t -= ew->timer0 ;
	if( old->pos != key->pos ){
		ew->pos = talk4_vec_move( &talk4_pos[old->pos], &talk4_pos[key->pos], n, t ) ;
	}
	if( old->col != key->col ){
		ew->col.a = talk4_float_move( talk4_col[old->col].a, talk4_col[key->col].a, n, t ) ;
		ew->col.r = talk4_float_move( talk4_col[old->col].r, talk4_col[key->col].r, n, t ) ;
		ew->col.g = talk4_float_move( talk4_col[old->col].g, talk4_col[key->col].g, n, t ) ;
		ew->col.b = talk4_float_move( talk4_col[old->col].b, talk4_col[key->col].b, n, t ) ;
	}
	if( old->scale != key->scale ){
		tbl = talk4_scale ;
		ew->scale = talk4_vec_move( &tbl[old->scale], &tbl[key->scale], n, t ) ;
	}
}

/* the place t frames of n from one place to another */
static VEC3 talk4_vec_move( VEC3 *from, VEC3 *to, Sint32 n, Sint32 t )
{
	VEC3 v ;

	v.x = talk4_float_move( from->x, to->x, n, t ) ;
	v.y = talk4_float_move( from->y, to->y, n, t ) ;
	v.z = talk4_float_move( from->z, to->z, n, t ) ;
	return v ;
}

/* a colour */
static NLCOLOR talk4_col_move( NLCOLOR *from, NLCOLOR *to, Sint32 n, Sint32 t )
{
	NLCOLOR c ;

	c.a = talk4_float_move( from->a, to->a, n, t ) ;
	c.r = talk4_float_move( from->r, to->r, n, t ) ;
	c.g = talk4_float_move( from->g, to->g, n, t ) ;
	c.b = talk4_float_move( from->b, to->b, n, t ) ;
	return c ;
}

/* and a value */
static float talk4_float_move( float from, float to, Sint32 n, Sint32 t )
{
	return ( to - from ) / n * t + from ;
}
