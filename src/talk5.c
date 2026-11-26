/* The fifth talk: its models, each moved by its keys and its own way of moving (one growing and
   flickering, one through eight models, one swinging), its steps and its lines; Start skips it. */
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
} TALK5_STEP ;

/* a key of a model: its frames, its place and colour, set at once or moved to from the key
   before, and whether it is shown */
typedef struct {
	Sint16	time ;		/* 000: -1 ends the model */
	Sint8	pos ;		/* 002 */
	Sint8	unk_03 ;	/* 003 */
	Sint8	unk_04 ;	/* 004 */
	Sint8	col ;		/* 005 */
	Sint8	jump ;		/* 006 */
	Sint8	disp ;		/* 007 */
} TALK5_KEY ;

/* a model of the talk: its model, its keys, how it moves, and its list (5, or 6 if set) */
typedef struct {
	Sint8	obj ;		/* 000: -1 after the last */
	Sint8	key ;		/* 001 */
	Sint8	kind ;		/* 002 */
	Sint8	list ;		/* 003 */
} TALK5_OBJ ;

/* a line: its frames, its line (from the 26th), and whether it is shown (-1 not) */
typedef struct {
	Sint16	time ;		/* 000: -1 after the last */
	Uint8	no ;		/* 002 */
	Sint8	pos ;		/* 003 */
} TALK5_MSG ;

extern Sint32 CheckDemoCut( Sint32 mode ) ;
extern void ending_sl_vo_work_init( void ) ;
extern void ending_sl_vo_init( Sint8 in, Uint8 no, Sint16 time ) ;
extern void ending_sl_vo_move( void ) ;
extern void dm_mes_put00( Sint32 no, Sint32 pos, Sint32 col ) ;

static void talk5_init( void ) ;
static void talk5_init2( void ) ;
static void talk5_move( void ) ;
static void talk5_end( void ) ;
static void talk5_msg_init( void ) ;
static void talk5_msg_move( void ) ;
static void talk5_obj_set( void ) ;
static void talk5_obj_init( PLAYER_WORK *ew ) ;
static void talk5_obj_move( PLAYER_WORK *ew ) ;
static void talk5_obj_still( PLAYER_WORK *ew ) ;
static void talk5_obj_grow( PLAYER_WORK *ew ) ;
static void talk5_obj_anim( PLAYER_WORK *ew ) ;
static void talk5_obj_swing( PLAYER_WORK *ew ) ;
static void talk5_obj_key( PLAYER_WORK *ew ) ;
static void talk5_obj_free( PLAYER_WORK *ew ) ;
static void talk5_obj_key_move( PLAYER_WORK *ew ) ;
static VEC3 talk5_vec_move( VEC3 *from, VEC3 *to, Sint32 n, Sint32 t ) ;
static float talk5_float_move( float from, float to, Sint32 n, Sint32 t ) ;

static VEC3 talk5_pos[] = {
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, -7.5f },
	{ -2.0f, 23.7f, 0.0f },
	{ 0.0f, -2.56f, 0.0f },
	{ 0.0f, -3.9f, -6.4117f },
	{ -2.0f, 19.7f, 0.0f },
	{ 1.6f, 1.9f, -6.41f },
	{ 0.0f, 0.0f, -6.4117f },
	{ 0.0f, 0.0f, -6.4116f },
	{ 0.0f, 0.0f, -13.5f },
	{ 0.0f, 0.0f, -6.4f },
	{ 0.0f, 0.0f, -0.01f },
} ;
static NLCOLOR talk5_col[] = {
	{ 1.0f, 1.0f, 1.0f, 1.0f },
	{ 1.0f, 0.0f, 0.0f, 0.0f },
	{ 1.0f, 0.8545f, 0.8545f, 0.8545f },
} ;
static TALK5_STEP talk5_step[] = {
	{     1,   0,   5 },
	{   591,   0,  -1 },
	{   168,   0,   7 },
	{    20,   1,  -1 },
	{    -1,   0,  -1 },
} ;
static TALK5_KEY talk5_key0[] = {
	{   240,   9,   0,   0,   0,   1,   1 },
	{   540,   1,   0,   0,   0,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK5_KEY talk5_key1[] = {
	{   240,  10,   0,   0,   0,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK5_KEY talk5_key2[] = {
	{   240,   7,   0,   0,   0,   1,   0 },
	{   240,   4,   0,   0,   0,   0,   1 },
	{   110,   4,   0,   0,   0,   1,   1 },
	{   190,   4,   0,   0,   0,   1,   0 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK5_KEY talk5_key3[] = {
	{   240,   8,   0,   0,   0,   1,   0 },
	{   350,   8,   0,   0,   0,   1,   0 },
	{   190,   8,   0,   0,   0,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK5_KEY talk5_key5[] = {
	{   240,   6,   0,   0,   1,   1,   0 },
	{   350,   6,   0,   0,   1,   1,   0 },
	{     2,   6,   0,   0,   1,   1,   0 },
	{     8,   6,   0,   0,   0,   0,   1 },
	{   180,   6,   0,   0,   0,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK5_KEY talk5_key4[] = {
	{   240,   2,   0,   0,   0,   1,   0 },
	{   240,   5,   0,   0,   0,   0,   1 },
	{   110,   5,   0,   0,   0,   1,   1 },
	{   190,   5,   0,   0,   0,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK5_KEY talk5_key6[] = {
	{   780,   0,   0,   0,   0,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK5_KEY talk5_key7[] = {
	{   240,  11,   0,   0,   0,   1,   1 },
	{   240,  11,   0,   0,   0,   1,   1 },
	{   240,  11,   0,   0,   0,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK5_KEY talk5_key8[] = {
	{   240,   3,   0,   0,   0,   1,   1 },
	{   240,   3,   0,   0,   0,   1,   1 },
	{   240,   3,   0,   0,   0,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK5_KEY talk5_key9[] = {
	{   240,   0,   0,   0,   2,   1,   0 },
	{   540,   0,   0,   0,   2,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK5_KEY talk5_key10[] = {
	{   240,   0,   0,   0,   2,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK5_KEY *talk5_key_tbl[] = {
	talk5_key0, talk5_key1, talk5_key2, talk5_key3, talk5_key4,
	talk5_key5, talk5_key6, talk5_key7, talk5_key8, talk5_key9,
	talk5_key10,
} ;
static TALK5_OBJ talk5_obj[] = {
	{   0,   0,   2,   0 },
	{   8,   1,   0,   0 },
	{   9,   2,   0,   0 },
	{  10,   3,   0,   0 },
	{  11,   4,   3,   0 },
	{  16,   5,   1,   0 },
	{  14,   7,   0,   1 },
	{  13,   8,   0,   1 },
	{  -1,   0,   0,   0 },
} ;
static TALK5_MSG talk5_msg[] = {
	{   240,   2,  2 },
	{   240,   3,  2 },
	{   240,   4,  2 },
	{    -1,   0,  0 },
} ;

/****************************************************************/
/*			The talk: 1 once it has ended						*/
/****************************************************************/
Sint32 talk5_main( void )
{
	static void ( *talk5_jmp[] )( void ) = {
		talk5_init, talk5_init2, talk5_move, talk5_end,
	} ;

	talk5_jmp[Sys->exit_flag]() ;
	if( Sys->exit_flag == 0 ) return 1 ;
	if( CheckDemoCut( 1 ) ) Sys->exit_flag = 3 ;
	if( !Sys->talk_skip ){
		Work_move( 5 ) ;
		Work_move( 6 ) ;
	}
	SysTransSet( scene_disp_c ) ;
	return 0 ;
}

/* the lines and the files; none once skipped */
static void talk5_init( void )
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
	talk5_msg_init() ;
	ending_sl_vo_work_init() ;
	scene_file_set( SCENE_TALK_5 ) ;
	country_file2_load() ;
	scene_sound_load( 1 ) ;
	Sys->timer6 = talk5_step[Sys->timer3].time ;
}

/* once the files are in: the models, the fade in, the song and the narrator */
static void talk5_init2( void )
{
	if( LoadBusyCheck() ) return ;
	Sys->exit_flag ++ ;
	talk5_obj_set() ;
	fade_set( 0xffff0000, 20, 0 ) ;
	sdStreamStopN() ;
#ifdef TARGET_DC
	bgm_load( BGM_DM02 ) ;
#else
	bgm_req( BGM_DM02 ) ;
#endif
	Sys->timer2 = 1 ;
	if( talk5_step[Sys->timer3].na >= 0 ){
		CpSnd_sl_vo_Req( talk5_step[Sys->timer3].na, 8, 0 ) ;
	}
}

/* the steps, to the last */
static void talk5_move( void )
{
	if( -- Sys->timer6 <= 0 ){
		Sys->timer3 ++ ;
		Sys->timer6 = talk5_step[Sys->timer3].time ;
		if( talk5_step[Sys->timer3].fade != 0 ){
			fade_set( 0xff101010, 20, 1 ) ;
			ending_sl_vo_init( 0, 5, 20 ) ;
		}
		if( talk5_step[Sys->timer3].na >= 0 ){
			CpSnd_sl_vo_Req( talk5_step[Sys->timer3].na, 8, 0 ) ;
		}
		if( Sys->timer6 == -1 ){
			Sys->exit_flag ++ ;
			return ;
		}
	}
	ending_sl_vo_move() ;
	talk5_msg_move() ;
}

/* the fade out: the talk marked seen once its files were in, the narrator stopped, the music
   too otherwise, and the models freed */
static void talk5_end( void )
{
	if( fade_cnt() ) return ;
	Sys->exit_flag = 0 ;
	Sys->timer6 = Sys->timer5 = Sys->timer4 = Sys->timer3 = 0 ;
	Sys->talk_bgm_flag = 0 ;
	if( Sys->timer2 ) Sys->talk_bgm_flag = 1 ;
	CpSnd_sl_vo_Req( 6, 8, 0 ) ;
	if( !Sys->talk_bgm_flag ) sdStreamStopN() ;
	Sys->talk_skip = 0 ;
	Work_chain_init( 5 ) ;
}

/****************************************************************/
/*			The lines											*/
/****************************************************************/
static void talk5_msg_init( void )
{
	Sys->timer5 = 0 ;
	Sys->timer4 = talk5_msg[Sys->timer5].time ;
	nfInit( 0 ) ;
}

static void talk5_msg_move( void )
{
	Sint16 line ;

	if( Sys->timer4 < 0 ) return ;
	if( -- Sys->timer4 == 0 ){
		Sys->timer5 ++ ;
		Sys->timer4 = talk5_msg[Sys->timer5].time ;
		if( Sys->timer4 < 0 ) return ;
	}
	if( talk5_msg[Sys->timer5].pos >= 0 ){
		line = talk5_msg[Sys->timer5].no + 26 ;
		dm_mes_put00( line, 5, 3 ) ;
	}
}

/****************************************************************/
/*			The models											*/
/****************************************************************/
static void talk5_obj_set( void )
{
	PLAYER_WORK *ew ;
	int i ;

	for( i = 0 ; ; i ++ ){
		if( talk5_obj[i].obj < 0 ) return ;
		if( talk5_obj[i].list ){
			if( ( ew = Pull_work( 0, 6, 0 ) ) == 0 ) return ;
		} else {
			if( ( ew = Pull_work( 0, 5, 0 ) ) == 0 ) break ;
		}
		ew->work_func = talk5_obj_move ;
		/* sub_no: its row of talk5_obj; type its routine (talk5_obj_jmp) */
		ew->sub_no = i ;
		talk5_obj_init( ew ) ;
	}
}

/* at its first key */
static void talk5_obj_init( PLAYER_WORK *ew )
{
	TALK5_OBJ *obj ;
	TALK5_KEY *key ;

	ew->rate_x = 0 ;
	obj = &talk5_obj[ew->sub_no] ;
	key = &talk5_key_tbl[obj->key][ew->rate_x] ;
	ew->obj_flag = OBJ_POS | OBJ_TRNSL | OBJ_FADE ;
	ew->pos = talk5_pos[key->pos] ;
	ew->col = talk5_col[key->col] ;
	ew->obj_no = obj->obj ;
	ew->obj = scene_head->obj[obj->obj] ;
	ew->type = obj->kind ;
	ew->timer0 = key->time ;
	ew->disp_flag = key->disp ;
}

/* by how it moves */
static void talk5_obj_move( PLAYER_WORK *ew )
{
	static void ( *talk5_obj_jmp[] )( PLAYER_WORK *ew ) = {
		talk5_obj_still, talk5_obj_grow, talk5_obj_anim, talk5_obj_swing,
	} ;

	talk5_obj_jmp[ew->type]( ew ) ;
}

/* by its keys alone */
static void talk5_obj_still( PLAYER_WORK *ew )
{
	talk5_obj_key( ew ) ;
}

/* growing from nothing at its fourth key, then flickering */
static void talk5_obj_grow( PLAYER_WORK *ew )
{
	TALK5_OBJ *obj ;

	obj = &talk5_obj[ew->sub_no] ;
	if( 0 ) obj->obj = 0 ;	/* left out of the build */
	talk5_obj_key( ew ) ;
	if( ew->routine_1 == 0 ){
		ew->routine_1 ++ ;
		ew->obj_flag |= OBJ_SCALE ;
		ew->scale.x = 0.0f ;
		ew->scale.y = 0.0f ;
		ew->scale.z = 1.0f ;
		ew->acc.x = ew->acc.y = 0.125f ;
	}
	switch( ew->rate_x ){
	case 0:
	case 1:
	case 2:
		break ;
	case 3:
		ew->scale.x = ew->scale.x + ew->acc.x ;
		ew->scale.y = ew->scale.y + ew->acc.y ;
		if( ew->timer0 <= 1 ) ew->col.b = 0.0f ;
		break ;
	default:
		ew->col.b = 0.0f ;
		if( ew->timer0 % 2 ) ew->col.r = ew->col.g = 1.0f ;
		else ew->col.r = ew->col.g = 0.9f ;
		ew->col.g = ew->col.g * 0.18f ;
		break ;
	}
}

/* through eight models from its own, one every other two frames */
static void talk5_obj_anim( PLAYER_WORK *ew )
{
	talk5_obj_key( ew ) ;
	if( ( ew->timer0 / 2 ) % 2 == 0 ){
		ew->rate_gx = ( ew->rate_gx + 1 ) % 8 ;
		ew->obj_no = ew->rate_y + ew->rate_gx ;
		ew->obj = scene_head->obj[( Sint16 )( ew->rate_y + ew->rate_gx )] ;
	}
}

/* swinging about x and z, the way turned every 180 frames */
static void talk5_obj_swing( PLAYER_WORK *ew )
{
	float f, z ;

	talk5_obj_key( ew ) ;
	switch( ew->routine_0 ){
	case 0:
		ew->routine_0 ++ ;
		ew->obj_flag |= OBJ_ROT_X | OBJ_ROT_Z ;
		ew->timer1 = 0 ;
		ew->acc.x = 1.0f ;
		ew->acc.z = 1.0f ;
	case 1:
		if( ++ ew->timer1 == 180 ){
			ew->timer1 = 0 ;
			ew->acc.x *= -1.0f ;
			ew->acc.z *= -1.0f ;
		}
		f = nlSin( DEG_ANG( ew->timer1 ) ) ;
		z = f * ew->acc.z ;	/* the z swing kept in a local of its own */
		ew->rot.z = z ;
		ew->rot.x = f * ew->acc.x ;
		break ;
	}
}

/* its keys while the talk runs, then freed */
static void talk5_obj_key( PLAYER_WORK *ew )
{
	TALK5_OBJ *obj ;
	TALK5_KEY *key ;

	if( Sys->exit_flag == 1 ) return ;
	if( Sys->exit_flag == 0 || Sys->exit_flag == 3 ){
		ew->disp_flag = 0 ;
		talk5_obj_free( ew ) ;
		return ;
	}
	obj = &talk5_obj[ew->sub_no] ;
	if( -- ew->timer0 <= 0 ){
		ew->rate_x ++ ;
		key = &talk5_key_tbl[obj->key][ew->rate_x] ;
		ew->timer0 = key->time ;
		ew->disp_flag = key->disp ;
		if( ew->timer0 < 0 ){
			ew->disp_flag = 0 ;
			talk5_obj_free( ew ) ;
			return ;
		}
	}
	talk5_obj_key_move( ew ) ;
}

static void talk5_obj_free( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/* at its key, or moved to its place and colour from the key before */
static void talk5_obj_key_move( PLAYER_WORK *ew )
{
	TALK5_OBJ *obj ;
	TALK5_KEY *key, *old ;
	Sint32 n, t ;
	VEC3 *tbl ;

	obj = &talk5_obj[ew->sub_no] ;
	key = &talk5_key_tbl[obj->key][ew->rate_x] ;
	if( key->jump ){
		ew->pos = talk5_pos[key->pos] ;
		ew->col = talk5_col[key->col] ;
		return ;
	}
	key = &talk5_key_tbl[obj->key][ew->rate_x] ;
	old = &talk5_key_tbl[obj->key][ew->rate_x - 1] ;
	n = key->time ;
	t = key->time - ew->timer0 ;
	if( old->pos != key->pos ){
		tbl = talk5_pos ;
		ew->pos = talk5_vec_move( &tbl[old->pos], &tbl[key->pos], n, t ) ;
	}
	if( old->col != key->col ){
		ew->col.a = talk5_float_move( talk5_col[old->col].a, talk5_col[key->col].a, n, t ) ;
		ew->col.r = talk5_float_move( talk5_col[old->col].r, talk5_col[key->col].r, n, t ) ;
		ew->col.g = talk5_float_move( talk5_col[old->col].g, talk5_col[key->col].g, n, t ) ;
		ew->col.b = talk5_float_move( talk5_col[old->col].b, talk5_col[key->col].b, n, t ) ;
	}
}

/* the place t frames of n from one place to another */
static VEC3 talk5_vec_move( VEC3 *from, VEC3 *to, Sint32 n, Sint32 t )
{
	VEC3 v ;

	v.x = talk5_float_move( from->x, to->x, n, t ) ;
	v.y = talk5_float_move( from->y, to->y, n, t ) ;
	v.z = talk5_float_move( from->z, to->z, n, t ) ;
	return v ;
}

/* and a value */
static float talk5_float_move( float from, float to, Sint32 n, Sint32 t )
{
	return ( to - from ) / n * t + from ;
}
