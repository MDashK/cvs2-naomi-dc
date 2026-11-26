/* The ending's second scene, after the talk: the narrator's lines over a camera that moves by keys,
   and models shown by their own keys, picked at random from two sets. */
#include "system.h"
#include "nl.h"
#include "work.h"
#include "scr.h"
#include "font.h"
#include "player.h"

/* a key of the camera: its frames, its place, the point it looks at, set at once or moved to from
   the key before, the screen faded as it starts, and the narrator's line (-1 none) */
typedef struct {
	Sint16	time ;		/* 000: -1 ends the scene */
	Sint8	pos ;		/* 002 */
	Sint8	tgt ;		/* 003 */
	Sint8	unk_04 ;	/* 004 */
	Sint8	jump ;		/* 005 */
	Sint8	fade ;		/* 006 */
	Sint8	na ;		/* 007 */
} END_NA_CAM_KEY ;

/* a key of a model: its frames, its place, and whether it is shown */
typedef struct {
	Sint16	time ;		/* 000: -1 ends the model */
	Sint8	pos ;		/* 002 */
	Sint8	scale ;		/* 003 */
	Sint8	unk_04 ;	/* 004 */
	Sint8	col ;		/* 005 */
	Sint8	jump ;		/* 006 */
	Sint8	disp ;		/* 007 */
} END_NA_KEY ;

/* a model of the scene: its model, its keys, and the sets it is in, a bit each */
typedef struct {
	Sint8	obj ;		/* 000: -1 after the last */
	Sint8	key ;		/* 001 */
	Sint8	set ;		/* 002 */
	Sint8	unk_03 ;	/* 003 */
} END_NA_OBJ ;

/* a line: its frames and its line (member -1 none) */
typedef struct {
	Sint16	time ;		/* 000: -1 after the last */
	Uint8	no ;		/* 002 */
	Sint8	member ;	/* 003 */
} END_NA_MSG ;

extern void ending_sl_vo_work_init( void ) ;
extern void ending_sl_vo_init( Sint8 in, Uint8 no, Sint16 time ) ;
extern void ending_sl_vo_move( void ) ;
extern void dm_mes_put00( Sint32 no, Sint32 pos, Sint32 col ) ;

static void end_na_init( void ) ;
static void end_na_init2( void ) ;
static void end_na_move( void ) ;
static void end_na_end( void ) ;
static void end_na_cam_init( void ) ;
static void end_na_cam_move( void ) ;
static void end_na_msg_init( void ) ;
static void end_na_msg_move( void ) ;
static void end_na_obj_set( void ) ;
static void end_na_obj_init( PLAYER_WORK *ew ) ;
static void end_na_obj_move( PLAYER_WORK *ew ) ;
static void end_na_obj_disp( PLAYER_WORK *ew ) ;
static void end_na_obj_free( PLAYER_WORK *ew ) ;
static VEC3 end_na_vec_move( VEC3 *from, VEC3 *to, Sint32 n, Sint32 t ) ;

static VEC3 end_na_cam_pos[] = {
	{ 0.0f, 0.0f, 0.0f },
	{ -50.0f, 0.0f, -140.0f },
} ;
static VEC3 end_na_cam_tgt[] = {
	{ 0.0f, 0.0f, -1.0f },
	{ -50.0f, 0.0f, -141.0f },
} ;
static VEC3 end_na_pos[] = {
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, -1.0f },
	{ 0.0f, 0.0f, -0.5f },
	{ 0.0f, 0.0f, 1.0f },
} ;
static END_NA_CAM_KEY end_na_cam_key[] = {
	{     1,   1,   1,   0,   1,   0,   2 },
	{   479,   0,   0,   0,   0,   0,  -1 },
	{   220,   0,   0,   0,   1,   0,   4 },
	{    20,   0,   0,   0,   1,   1,  -1 },
	{    -1,   0,   0,   0,   0,   0,  -1 },
} ;
static END_NA_KEY end_na_key0[] = {
	{   480,   2,   0,   0,   0,   1,   1 },
	{   240,   2,   0,   0,   0,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_NA_KEY end_na_key1[] = {
	{   480,   0,   0,   0,   0,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_NA_KEY end_na_key2[] = {
	{   480,   1,   0,   0,   0,   1,   1 },
	{   240,   1,   0,   0,   0,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_NA_KEY *end_na_key_tbl[] = { end_na_key0, end_na_key1, end_na_key2, } ;
static END_NA_OBJ end_na_obj[] = {
	{   4,   2,   3,   0 },
	{   1,   2,   3,   0 },
	{   2,   0,   2,   0 },
	{   3,   0,   1,   0 },
	{   0,   1,   3,   0 },
	{  -1,   0,   0,   0 },
} ;
static END_NA_MSG end_na_msg[] = {
	{   240, 248,  0 },
	{   240, 249,  0 },
	{    -1,   0,  0 },
} ;

/****************************************************************/
/*			The scene: 1 once it has ended						*/
/****************************************************************/
Sint32 end_na_main( void )
{
	static void ( *end_na_jmp[] )( void ) = {
		end_na_init, end_na_init2, end_na_move, end_na_end,
	} ;

	end_na_jmp[Sys->exit_flag]() ;
	if( Sys->exit_flag == 0 ) return 1 ;
	Work_move( 3 ) ;
	Work_move( 6 ) ;
	SysTransSet( scene_disp_c ) ;
	return 0 ;
}

/* once the files before are in: the set of models, the camera, the lines and the scene's files */
static void end_na_init( void )
{
	if( LoadBusyCheck() ) return ;
	Sys->exit_flag ++ ;
	Sys->timer6 = Sys->timer5 = Sys->timer4 = Sys->timer3 = Sys->timer2 = 0 ;
	Sys->timer4 = ( Rnd() & 1 ) + 1 ;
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
	ending_sl_vo_work_init() ;
	end_na_cam_init() ;
	end_na_msg_init() ;
	scene_file_set( SCENE_END_NA ) ;
	country_file2_load() ;
}

/* once they are in: the models, the fade in, the first key's line and the music faded out */
static void end_na_init2( void )
{
	if( LoadBusyCheck() ) return ;
	Sys->exit_flag ++ ;
	end_na_obj_set() ;
	fade_set( -1, 20, 0 ) ;
	if( end_na_cam_key[Sys->timer5].na >= 0 ) CpSnd_sl_vo_Req( end_na_cam_key[Sys->timer5].na, 8, 0 ) ;
	sdStreamFadeOutN( 480 ) ;
	ending_sl_vo_init( 0, 0, 480 ) ;
}

/* the camera's keys, to the last */
static void end_na_move( void )
{
	if( -- Sys->timer6 <= 0 ){
		Sys->timer5 ++ ;
		Sys->timer6 = end_na_cam_key[Sys->timer5].time ;
		if( end_na_cam_key[Sys->timer5].fade != 0 ){
			fade_set( -1, 20, 1 ) ;
			ending_sl_vo_init( 0, 2, 20 ) ;
		}
		if( end_na_cam_key[Sys->timer5].na >= 0 ) CpSnd_sl_vo_Req( end_na_cam_key[Sys->timer5].na, 8, 0 ) ;
		if( Sys->timer6 == -1 ){
			Sys->exit_flag ++ ;
			return ;
		}
	}
	ending_sl_vo_move() ;
	end_na_cam_move() ;
	end_na_msg_move() ;
}

/* the fade out: the narrator's last line, the models freed */
static void end_na_end( void )
{
	if( fade_cnt() ) return ;
	Sys->exit_flag = 0 ;
	Sys->timer6 = Sys->timer5 = Sys->timer4 = Sys->timer3 = Sys->timer2 = 0 ;
	CpSnd_sl_vo_Req( 3, 8, 0 ) ;
	Work_chain_init( 6 ) ;
	Work_chain_init( 3 ) ;
}

/****************************************************************/
/*			The camera											*/
/****************************************************************/
static void end_na_cam_init( void )
{
	END_NA_CAM_KEY *key ;
	int pos, tgt, time ;

	key = &end_na_cam_key[Sys->timer5] ;
	pos = key->pos ;
	time = key->time ;
	tgt = key->tgt ;
	cam_work[0].eye = end_na_cam_pos[pos] ;
	cam_work[0].target = end_na_cam_tgt[tgt] ;
	Sys->timer6 = time ;
}

static void end_na_cam_move( void )
{
	END_NA_CAM_KEY *key, *old ;
	Sint32 n, t ;
	int j, i ;
	VEC3 *tbl ;

	key = &end_na_cam_key[Sys->timer5] ;
	n = key->time ;
	t = key->time - Sys->timer6 ;
	if( key->jump ){
		cam_work[0].eye = end_na_cam_pos[key->pos] ;
		cam_work[0].target = end_na_cam_tgt[key->tgt] ;
		return ;
	}
	old = &end_na_cam_key[Sys->timer5 - 1] ;
	if( old->pos != key->pos ){
		tbl = end_na_cam_pos ;
		i = old->pos ;
		j = key->pos ;
		cam_work[0].eye = end_na_vec_move( &tbl[i], &tbl[j], n, t ) ;
	}
	if( old->tgt != key->tgt ){
		i = old->tgt ;
		j = key->tgt ;
		tbl = end_na_cam_tgt ;
		cam_work[0].target = end_na_vec_move( &tbl[i], &tbl[j], n, t ) ;
	}
}

/****************************************************************/
/*			The lines											*/
/****************************************************************/
static void end_na_msg_init( void )
{
	Sys->timer3 = 0 ;
	Sys->timer2 = end_na_msg[Sys->timer3].time ;
	nfInit( 0 ) ;
}

static void end_na_msg_move( void )
{
	Sint16 line ;

	if( Sys->timer2 < 0 ) return ;
	if( -- Sys->timer2 == 0 ){
		Sys->timer3 ++ ;
		Sys->timer2 = end_na_msg[Sys->timer3].time ;
		if( Sys->timer2 < 0 ) return ;
	}
	if( end_na_msg[Sys->timer3].member >= 0 ){
		line = end_na_msg[Sys->timer3].no ;
		dm_mes_put00( line, 1, 0 ) ;
	}
}

/****************************************************************/
/*			The models											*/
/****************************************************************/
/* those of the set picked (Sys->timer4) */
static void end_na_obj_set( void )
{
	PLAYER_WORK *ew ;
	int i ;

	for( i = 0 ; ; i ++ ){
		if( end_na_obj[i].obj < 0 ) break ;
		if( Sys->timer4 & end_na_obj[i].set ){
			if( end_na_obj[i].obj == 0 ){
				if( ( ew = Pull_work( 0, 6, 1 ) ) == 0 ) return ;
			} else {
				if( ( ew = Pull_work( 0, 3, 1 ) ) == 0 ) return ;
			}
			ew->work_func = end_na_obj_move ;
			/* sub_no: its row of end_na_obj */
			ew->sub_no = i ;
			ew->disp_flag = 0 ;
			end_na_obj_init( ew ) ;
		}
	}
}

/* at its first key */
static void end_na_obj_init( PLAYER_WORK *ew )
{
	END_NA_OBJ *obj ;
	END_NA_KEY *key ;

	ew->rate_x = 0 ;
	obj = &end_na_obj[ew->sub_no] ;
	key = &end_na_key_tbl[obj->key][ew->rate_x] ;
	ew->pos = end_na_pos[key->pos] ;
	ew->obj_flag = OBJ_POS ;
	ew->rate_gy = obj->obj ;
	ew->obj_no = ( Sint16 )ew->rate_gy ;
	ew->obj = scene_head->obj[( Sint16 )ew->rate_gy] ;
	ew->timer0 = key->time ;
	ew->disp_flag = key->disp ;
}

static void end_na_obj_move( PLAYER_WORK *ew )
{
	static void ( *end_na_obj_jmp[] )( PLAYER_WORK *ew ) = {
		end_na_obj_disp, end_na_obj_free,
	} ;

	end_na_obj_jmp[ew->routine_0]( ew ) ;
}

/* shown by its keys while the scene runs, then hidden and freed */
static void end_na_obj_disp( PLAYER_WORK *ew )
{
	END_NA_OBJ *obj ;
	END_NA_KEY *key ;

	if( Sys->exit_flag == 0 ){
		ew->disp_flag = 0 ;
		ew->routine_0 ++ ;
		return ;
	}
	obj = &end_na_obj[ew->sub_no] ;
	if( -- ew->timer0 <= 0 ){
		ew->rate_x ++ ;
		key = &end_na_key_tbl[obj->key][ew->rate_x] ;
		ew->timer0 = key->time ;
		if( ew->timer0 < 0 ){
			ew->disp_flag = 0 ;
			ew->routine_0 ++ ;
			return ;
		}
	}
	key = &end_na_key_tbl[obj->key][ew->rate_x] ;
	ew->disp_flag = key->disp ;
}

static void end_na_obj_free( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/* the place t frames of n from one place to another */
static VEC3 end_na_vec_move( VEC3 *from, VEC3 *to, Sint32 n, Sint32 t )
{
	VEC3 v ;
	float fn, ft ;

	fn = n ;
	ft = t ;
	v.x = ( to->x - from->x ) / fn * ft + from->x ;
	v.y = ( to->y - from->y ) / fn * ft + from->y ;
	v.z = ( to->z - from->z ) / fn * ft + from->z ;
	return v ;
}
