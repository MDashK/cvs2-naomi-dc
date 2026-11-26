/* A talk of two cameras, by the talk's kind (Sys->talk_no): its models shown by their keys, drops
   that fall across it, and two lines; Start skips it. */
#include "system.h"
#include "nl.h"
#include "work.h"
#include "scr.h"
#include "font.h"
#include "player.h"

/* a key of the cameras: its frames, their places and the points they look at, the narrator's line
   (-1 none), set at once or moved to from the key before, and the screen faded as it starts */
typedef struct {
	Sint16	time ;		/* 000: -1 ends the talk */
	Sint8	pos ;		/* 002 */
	Sint8	tgt ;		/* 003 */
	Sint8	na ;		/* 004 */
	Sint8	jump ;		/* 005 */
	Sint8	fade ;		/* 006 */
	Sint8	unk_07 ;	/* 007 */
} TALK2_CAM_KEY ;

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
} TALK2_KEY ;

/* a model of the talk: its model, its keys, the talk's kinds it is in (a bit each), and its list */
typedef struct {
	Sint8	obj ;		/* 000: -1 after the last */
	Sint8	key ;		/* 001 */
	Sint8	set ;		/* 002 */
	Sint8	list ;		/* 003 */
} TALK2_OBJ ;

/* a line: its frames, its line, and the place it is shown at (the low four bits; -1 none) */
typedef struct {
	Sint16	time ;		/* 000: -1 after the last */
	Uint8	no ;		/* 002 */
	Sint8	pos ;		/* 003 */
} TALK2_MSG ;

extern Sint32 CheckDemoCut( Sint32 mode ) ;
extern void ending_sl_vo_work_init( void ) ;
extern void ending_sl_vo_init( Sint8 in, Uint8 no, Sint16 time ) ;
extern void ending_sl_vo_move( void ) ;
extern void dm_mes_put00( Sint32 no, Sint32 pos, Sint32 col ) ;

static void dm22_init( void ) ;
static void dm22_wait( void ) ;
static void dm22_move( void ) ;
static void dm22_exit( void ) ;
static void dm22_cam_init( void ) ;
static void dm22_cam_move( void ) ;
static void dm22_mes_init( void ) ;
static void dm22_mes_move( void ) ;
static void dm22_work_set( int no ) ;
static void dm22_work_ini( PLAYER_WORK *ew ) ;
static void dm22_work_move( PLAYER_WORK *ew ) ;
static void dm22_work_mov00( PLAYER_WORK *ew ) ;
static void dm22_work_mov01( PLAYER_WORK *ew ) ;
static void dm22_work_mov( PLAYER_WORK *ew ) ;
static void dm22_work_flash( PLAYER_WORK *ew ) ;
static VEC3 dm22_calc_point3( VEC3 *from, VEC3 *to, Sint32 n, Sint32 t ) ;
static float dm22_calc_point( float from, float to, Sint32 n, Sint32 t ) ;
static void st08_01_set( void ) ;
static void talk2_drop_move( PLAYER_WORK *ew ) ;

static VEC3 talk2_cam_pos[] = {
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, 21.354f, 27.82f },
	{ 0.0f, 0.0f, -1.872f },
	{ 0.0f, 21.354f, 25.031f },
} ;
static VEC3 talk2_cam_tgt[] = {
	{ 0.0f, 0.0f, -1.0f },
	{ 0.0f, 21.354f, 26.821f },
	{ 0.0f, 0.0f, -2.872f },
	{ 0.0f, 21.354f, 24.032f },
} ;
static float talk2_cam_fov[] = { 90.0f, 59.0f } ;	/* not used */
static VEC3 talk2_pos[] = {
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, -2.56f, 0.0f },
	{ 0.0f, 0.0f, -305.65f },
	{ 0.0f, 0.0f, -8.17f },
	{ 0.0f, 0.0f, -165.88f },
	{ 0.0f, 0.0f, -165.78f },
	{ 0.0f, 0.0f, -166.28f },
	{ 0.0f, 0.0f, -165.68f },
} ;
static VEC3 talk2_scale[] = {
	{ 1.0f, 1.0f, 1.0f },
	{ 1.95f, 1.95f, 1.0f },
} ;
static NLCOLOR talk2_col[] = {
	{ 1.0f, 1.0f, 1.0f, 1.0f },
	{ 0.0f, 1.0f, 1.0f, 1.0f },
} ;
static TALK2_CAM_KEY talk2_cam_key[] = {
	{   276,   0,   0,  -1,   1,   0,   0 },
	{    84,   0,   0,  10,   1,   0,   0 },
	{    20,   0,   0,  -1,   1,   0,   0 },
	{    20,   0,   0,  -1,   1,   1,   0 },
	{    -1,   0,   0,  -1,   1,   0,   0 },
} ;
static TALK2_KEY talk2_key0[] = {
	{   400,   0,   0,   0,   0,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK2_KEY talk2_key1[] = {
	{   360,   0,   0,   0,   0,   1,   1 },
	{    40,   0,   1,   0,   0,   0,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK2_KEY talk2_key2[] = {
	{   280,   3,   0,   0,   1,   1,   0 },
	{    20,   3,   0,   0,   0,   0,   1 },
	{   100,   3,   0,   0,   0,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK2_KEY talk2_key3[] = {
	{   400,   0,   0,   0,   0,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK2_KEY talk2_key4[] = {
	{   400,   1,   0,   0,   0,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK2_KEY talk2_key5[] = {
	{   400,   2,   0,   0,   0,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK2_KEY talk2_key6[] = {
	{   360,   4,   0,   0,   0,   1,   1 },
	{    40,   4,   1,   0,   0,   0,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK2_KEY talk2_key7[] = {
	{   360,   5,   0,   0,   0,   1,   1 },
	{    40,   5,   1,   0,   0,   0,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK2_KEY talk2_key8[] = {
	{   360,   6,   0,   0,   0,   1,   1 },
	{    40,   6,   1,   0,   0,   0,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK2_KEY talk2_key9[] = {
	{   360,   7,   0,   0,   0,   1,   1 },
	{    40,   7,   1,   0,   0,   0,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static TALK2_KEY *talk2_key_tbl[] = {
	talk2_key0, talk2_key1, talk2_key2, talk2_key3, talk2_key4,
	talk2_key5, talk2_key6, talk2_key7, talk2_key8, talk2_key9,
} ;
static TALK2_OBJ talk2_obj[] = {
	{   0,   9,   3,   0 },
	{   2,   9,  12,   0 },
	{   1,   7,   1,   0 },
	{   3,   8,   2,   0 },
	{  15,   6,  12,   0 },
	{   4,   5,  15,   0 },
	{  14,   2,  15,   0 },
	{   5,   0,   1,   1 },
	{   6,   0,   2,   1 },
	{   5,   4,   4,   1 },
	{   6,   4,   8,   1 },
	{   7,   0,  12,   1 },
	{   8,   0,   3,   1 },
	{  -1,   0,   0,   0 },
} ;
static TALK2_MSG talk2_msg0[] = {
	{   180,   1,  2 },
	{   220,   2,  2 },
	{    -1,   0,  0 },
} ;
static TALK2_MSG talk2_msg1[] = {
	{   180,   8, 20 },
	{   220,   9, 20 },
	{    -1,   0,  0 },
} ;
static TALK2_MSG talk2_msg2[] = {
	{   180,  15,  3 },
	{   220,  16,  3 },
	{    -1,   0,  0 },
} ;
static TALK2_MSG talk2_msg3[] = {
	{   180,  26, 21 },
	{   220,  27, 21 },
	{    -1,   0,  0 },
} ;
static TALK2_MSG *talk2_msg_tbl[] = { talk2_msg0, talk2_msg1, talk2_msg2, talk2_msg3, } ;

/****************************************************************/
/*			The talk: 1 once it has ended						*/
/****************************************************************/
Sint32 Dm22_set( void )
{
	static void ( *talk2_jmp[] )( void ) = {
		dm22_init, dm22_wait, dm22_move, dm22_exit,
	} ;

	talk2_jmp[Sys->exit_flag]() ;
	if( Sys->exit_flag == 0 ) return 1 ;
	if( CheckDemoCut( 1 ) ) Sys->exit_flag = 3 ;
	if( !Sys->talk_skip ){
		Work_move( 6 ) ;
		Work_move( 3 ) ;
		Work_move( 4 ) ;
	}
	SysTransSet( scene_disp_c ) ;
	return 0 ;
}

/* the talk by its kind, its cameras and lines, and its files; none once skipped */
static void dm22_init( void )
{
	if( Sys->talk_skip ){
		Sys->exit_flag = 0 ;
		if( Sys->talk_no < 2 ) Sys->talk_skip = 0 ;
		return ;
	}
	Sys->exit_flag ++ ;
	Sys->timer1 = Sys->timer6 = Sys->timer5 = Sys->timer4 = Sys->timer3 = Sys->timer2 = 0 ;
	Sys->timer5 = Sys->talk_no ;
	Sys->entry_stop = 1 ;
	Sys->name_stop = 1 ;
	Palette_Init() ;
	Texture_Init() ;
	Work_init_all() ;
	load_init() ;
	cam_init( 0 ) ;
	dm22_cam_init() ;
	ending_sl_vo_work_init() ;
	back_color_set( 0 ) ;
	fog_init( 0 ) ;
	light_set( 0 ) ;
	scene_file_set( SCENE_TALK_2 ) ;
	dm22_mes_init() ;
	country_file2_load() ;
	scene_sound_load( 0 ) ;
}

/* once the files are in: the models and drops, the fade in, the song and the narrator */
static void dm22_wait( void )
{
	if( LoadBusyCheck() ) return ;
	Sys->exit_flag ++ ;
	dm22_work_set( Sys->timer5 ) ;
	st08_01_set() ;
	fade_set( -1, 20, 0 ) ;
	sdStreamStopN() ;
#ifdef TARGET_DC
	bgm_load( BGM_DM01 ) ;
#else
	bgm_req( BGM_DM01 ) ;
#endif
	Sys->timer1 = 1 ;
	CpSnd_sl_vo_Req( 2, 8, 0 ) ;
	CpSnd_sl_vo_Req( 8, 8, 0 ) ;
}

/* the cameras' keys, to the last */
static void dm22_move( void )
{
	if( -- Sys->timer6 <= 0 ){
		Sys->timer4 ++ ;
		Sys->timer6 = talk2_cam_key[Sys->timer4].time ;
		if( talk2_cam_key[Sys->timer4].fade ){
			fade_set( 0xffff0000, 20, 1 ) ;
			if( Sys->timer5 > 1 ) ending_sl_vo_init( 0, 2, 20 ) ;
			ending_sl_vo_init( 0, 8, 20 ) ;
		}
		if( talk2_cam_key[Sys->timer4].na >= 0 ) CpSnd_sl_vo_Req( talk2_cam_key[Sys->timer4].na, 8, 0 ) ;
		if( Sys->timer6 == -1 ){
			Sys->exit_flag ++ ;
			return ;
		}
	}
	ending_sl_vo_move() ;
	dm22_cam_move() ;
	dm22_mes_move() ;
}

/* the fade out: the talk marked seen if it ran, the narrator stopped, the models freed */
static void dm22_exit( void )
{
	if( fade_cnt() ) return ;
	if( Sys->timer5 < 2 ){
		Sys->talk_skip = 0 ;
		if( Sys->timer1 ) Sys->talk_bgm_flag = 1 ;
	} else if( Sys->talk_skip && Sys->timer1 ) Sys->talk_bgm_flag = 1 ;
	Sys->exit_flag = 0 ;
	Sys->timer1 = Sys->timer6 = Sys->timer5 = Sys->timer4 = Sys->timer3 = Sys->timer2 = 0 ;
	CpSnd_sl_vo_Req( 3, 8, 0 ) ;
	CpSnd_sl_vo_Req( 9, 8, 0 ) ;
	Work_chain_init( 5 ) ;
	Work_chain_init( 3 ) ;
}

/****************************************************************/
/*			The cameras											*/
/****************************************************************/
static void dm22_cam_init( void )
{
	int pos, tgt, time ;

	Sys->timer4 = 0 ;
	pos = talk2_cam_key[Sys->timer4].pos ;
	tgt = talk2_cam_key[Sys->timer4].tgt ;
	time = talk2_cam_key[Sys->timer4].time ;
	cam_work[0].eye = talk2_cam_pos[pos] ;
	cam_work[0].target = talk2_cam_tgt[tgt] ;
	cam_work[1].eye = talk2_cam_pos[++ pos] ;
	cam_work[1].target = talk2_cam_tgt[++ tgt] ;
	Sys->timer6 = time ;
}

static void dm22_cam_move( void )
{
	TALK2_CAM_KEY *key, *old ;
	Sint32 n, t ;
	int j, i ;
	VEC3 *tbl ;

	key = &talk2_cam_key[Sys->timer4] ;
	if( key->jump ){
		tbl = talk2_cam_pos ;	/* the first place through the table pointer, as the moves below */
		cam_work[0].eye = tbl[key->pos] ;
		cam_work[0].target = talk2_cam_tgt[key->tgt] ;
		cam_work[1].eye = talk2_cam_pos[key->pos + 1] ;
		cam_work[1].target = talk2_cam_tgt[key->tgt + 1] ;
		return ;
	}
	old = &talk2_cam_key[Sys->timer4 - 1] ;
	key = &talk2_cam_key[Sys->timer4] ;
	n = key->time ;
	t = n - Sys->timer6 ;
	if( old->pos != key->pos ){
		i = old->pos ;
		j = key->pos ;
		tbl = talk2_cam_pos ;
		cam_work[0].eye = dm22_calc_point3( &tbl[i], &tbl[j], n, t ) ;
		cam_work[1].eye = dm22_calc_point3( &tbl[i + 1], &tbl[j + 1], n, t ) ;
	}
	if( old->tgt != key->tgt ){
		i = old->tgt ;
		j = key->tgt ;
		tbl = talk2_cam_tgt ;
		cam_work[0].target = dm22_calc_point3( &tbl[i], &tbl[j], n, t ) ;
		cam_work[1].target = dm22_calc_point3( &tbl[i + 1], &tbl[j + 1], n, t ) ;
	}
}

/****************************************************************/
/*			The lines, by the talk's kind						*/
/****************************************************************/
static void dm22_mes_init( void )
{
	Sys->timer3 = 0 ;
	Sys->timer2 = talk2_msg_tbl[Sys->timer5][Sys->timer3].time ;
	nfInit( 0 ) ;
}

static void dm22_mes_move( void )
{
	Sint16 line, pos ;

	if( Sys->timer2 < 0 ) return ;
	if( -- Sys->timer2 == 0 ){
		Sys->timer3 ++ ;
		Sys->timer2 = talk2_msg_tbl[Sys->timer5][Sys->timer3].time ;
		if( Sys->timer2 < 0 ) return ;
	}
	if( talk2_msg_tbl[Sys->timer5][Sys->timer3].pos >= 0 ){
		line = talk2_msg_tbl[Sys->timer5][Sys->timer3].no ;
		pos = talk2_msg_tbl[Sys->timer5][Sys->timer3].pos & 15 ;
		dm_mes_put00( line, pos, 3 ) ;
	}
}

/****************************************************************/
/*			The models											*/
/****************************************************************/
/* those of the talk's kind */
static void dm22_work_set( int no )
{
	Sint8 list[2] = { 3, 6 } ;
	PLAYER_WORK *ew ;
	int i, bit ;

	bit = 1 << no ;
	for( i = 0 ; ; i ++ ){
		if( talk2_obj[i].obj < 0 ) return ;
		if( talk2_obj[i].set & bit ){
			if( ( ew = Pull_work( 0, list[talk2_obj[i].list], 0 ) ) == 0 ) return ;
			ew->work_func = dm22_work_move ;
			/* sub_no: its row of talk2_obj */
			ew->sub_no = i ;
			ew->type = no ;
			dm22_work_ini( ew ) ;
		}
	}
}

/* at its first key */
static void dm22_work_ini( PLAYER_WORK *ew )
{
	TALK2_OBJ *obj ;
	TALK2_KEY *key ;

	ew->rate_x = 0 ;
	obj = &talk2_obj[ew->sub_no] ;
	key = &talk2_key_tbl[obj->key][ew->rate_x] ;
	ew->pos = talk2_pos[key->pos] ;
	ew->scale = talk2_scale[key->scale] ;
	ew->rate_gy = obj->obj ;
	ew->obj_flag = OBJ_POS | OBJ_SCALE | OBJ_TRNSL ;
	ew->obj_no = obj->obj ;
	ew->obj = scene_head->obj[obj->obj] ;
	ew->timer0 = key->time ;
	ew->disp_flag = key->disp ;
}

static void dm22_work_move( PLAYER_WORK *ew )
{
	static void ( *talk2_obj_jmp[] )( PLAYER_WORK *ew ) = {
		dm22_work_mov00, dm22_work_mov01,
	} ;

	talk2_obj_jmp[ew->routine_0]( ew ) ;
}

/* moved by its keys while the talk runs, then hidden and freed; the bird flaps */
static void dm22_work_mov00( PLAYER_WORK *ew )
{
	TALK2_OBJ *obj ;
	TALK2_KEY *key ;

	if( Sys->exit_flag == 0 ){
		ew->disp_flag = 0 ;
		ew->routine_0 ++ ;
		return ;
	}
	obj = &talk2_obj[ew->sub_no] ;
	if( -- ew->timer0 <= 0 ){
		ew->rate_x ++ ;
		key = &talk2_key_tbl[obj->key][ew->rate_x] ;
		ew->timer0 = key->time ;
		ew->disp_flag = key->disp ;
		if( ew->timer0 < 0 ){
			ew->disp_flag = 0 ;
			ew->routine_0 ++ ;
			return ;
		}
	}
	dm22_work_mov( ew ) ;
	if( obj->obj == 14 ) dm22_work_flash( ew ) ;
}

static void dm22_work_mov01( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/* at its key, or moved to its place, size and see-through from the key before */
static void dm22_work_mov( PLAYER_WORK *ew )
{
	TALK2_OBJ *obj ;
	TALK2_KEY *key, *old ;
	VEC3 *tbl ;
	Sint32 n, t ;

	obj = &talk2_obj[ew->sub_no] ;
	key = &talk2_key_tbl[obj->key][ew->rate_x] ;
	if( key->jump ){
		ew->pos = talk2_pos[key->pos] ;
		ew->scale = talk2_scale[key->scale] ;
		ew->col = talk2_col[key->col] ;
		return ;
	}
	key = &talk2_key_tbl[obj->key][ew->rate_x] ;
	old = &talk2_key_tbl[obj->key][ew->rate_x - 1] ;
	n = key->time ;
	t = key->time - ew->timer0 ;
	if( old->pos != key->pos ){
		tbl = talk2_pos ;
		ew->pos = dm22_calc_point3( &tbl[old->pos], &tbl[key->pos], n, t ) ;
	}
	if( old->scale != key->scale ){
		tbl = talk2_scale ;
		ew->scale = dm22_calc_point3( &tbl[old->scale], &tbl[key->scale], n, t ) ;
	}
	if( old->col != key->col ){
		ew->col.a = dm22_calc_point( talk2_col[old->col].a, talk2_col[key->col].a, n, t ) ;
	}
}

/* its wings beat: turned on z every other frame */
static void dm22_work_flash( PLAYER_WORK *ew )
{
	Sint8 n ;

	if( ew->routine_1 == 0 ){
		ew->routine_1 ++ ;
		ew->obj_flag |= OBJ_ROT_Z ;
	}
	ew->timer1 = ( ew->timer1 + 1 ) % 256 ;
	n = ( ew->timer1 / 2 ) % 2 ;
	ew->rot.z = n * 8.0f ;
}

/* the place t frames of n from one place to another */
static VEC3 dm22_calc_point3( VEC3 *from, VEC3 *to, Sint32 n, Sint32 t )
{
	VEC3 v ;

	v.x = dm22_calc_point( from->x, to->x, n, t ) ;
	v.y = dm22_calc_point( from->y, to->y, n, t ) ;
	v.z = dm22_calc_point( from->z, to->z, n, t ) ;
	return v ;
}

/* and a value */
static float dm22_calc_point( float from, float to, Sint32 n, Sint32 t )
{
	return ( to - from ) / n * t + from ;
}

/****************************************************************/
/*			The drops											*/
/****************************************************************/
static void st08_01_set( void )
{
	static const VEC3 talk2_drop_pos[] = {
		{ -70.0f, 50.0f, 10.0f },
		{ -60.0f, 30.0f, 9.0f },
		{ -50.0f, 10.0f, 8.0f },
		{ -40.0f, -10.0f, 7.0f },
		{ -30.0f, -30.0f, 6.0f },
		{ -20.0f, 50.0f, 10.0f },
		{ -10.0f, 30.0f, 9.0f },
		{ 0.0f, 10.0f, 8.0f },
		{ 10.0f, -10.0f, 7.0f },
		{ 20.0f, -30.0f, 6.0f },
		{ 30.0f, 50.0f, 10.0f },
		{ 40.0f, 30.0f, 9.0f },
		{ 50.0f, 10.0f, 8.0f },
		{ 60.0f, -10.0f, 7.0f },
		{ 70.0f, -30.0f, 6.0f },
	} ;
	PLAYER_WORK *ew ;
	int i ;

	for( i = 0 ; i < 15 ; i ++ ){
		if( ( ew = Pull_work( 0, 4, 1 ) ) == 0 ) return ;
		ew->work_func = talk2_drop_move ;
		ew->sub_no = i % 5 + 9 ;
		ew->obj_no = ( Uint8 )ew->sub_no ;
		ew->obj = scene_head->obj[( Uint8 )ew->sub_no] ;
		ew->sub_type = i ;
		ew->timer0 = 0 ;
		ew->pos = ew->spd = talk2_drop_pos[i] ;
		ew->obj_flag = OBJ_POS ;
		ew->disp_flag = 1 ;
	}
}

/* falling and drifting, back to the top once below; its model turns through five */
static void talk2_drop_move( PLAYER_WORK *ew )
{
	Sint16 n ;

	if( ew->pos.y <= -40.0f ){
		ew->pos.x = ew->spd.x ;
		ew->pos.y = 40.0f ;
	}
	ew->pos.x = 0.1f + ew->pos.x ;
	ew->pos.y = -2.0f + ew->pos.y ;
	n = ( ew->sub_no + ew->timer0 ) % 5 + 9 ;
	ew->obj_no = n ;
	ew->obj = scene_head->obj[n] ;
	if( ++ ew->timer0 >= 5 ) ew->timer0 = 0 ;
}
