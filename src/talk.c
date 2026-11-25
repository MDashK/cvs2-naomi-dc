/* The talk before a fight: the two sides' pictures, which slide and swell in by their keys, and
   each one's line by its character, while the camera moves by its own keys. Start skips it. */
#include "system.h"
#include "nl.h"
#include "work.h"
#include "scr.h"
#include "font.h"
#include "player.h"

/* a key of the camera: its frames, its place, the point it looks at, its field of view; set at
   once or moved to from the key before; the screen fades as it starts */
typedef struct {
	Sint16	time ;		/* 000: -1 ends the talk */
	Sint8	pos ;		/* 002 */
	Sint8	tgt ;		/* 003 */
	Sint8	fov ;		/* 004 */
	Sint8	jump ;		/* 005 */
	Sint8	fade ;		/* 006 */
} TALK_CAM_KEY ;

/* a key of a model: its frames, its place, size and turn, set at once or moved to from the key
   before, and whether it is shown */
typedef struct {
	Sint16	time ;		/* 000: -1 ends the model */
	Sint8	pos ;		/* 002 */
	Sint8	scale ;		/* 003 */
	Sint8	rot ;		/* 004 */
	Sint8	unk_05 ;	/* 005 */
	Sint8	jump ;		/* 006 */
	Sint8	disp ;		/* 007 */
} TALK_KEY ;

/* a model of the talk: its model in the scene, its keys, and its list */
typedef struct {
	Sint8	obj ;		/* 000: -1 after the last */
	Sint8	key ;		/* 001 */
	Sint8	unk_02 ;	/* 002 */
	Sint8	list ;		/* 003 */
} TALK_OBJ ;

/* a line of the talk: its frames, its line and the side that says it */
typedef struct {
	Sint16	time ;		/* 000: -1 after the last */
	Sint8	no ;		/* 002 */
	Sint8	side ;		/* 003: -1 none */
} TALK_MSG ;

extern const Uint8 pl_sex_tbl[] ;	/* by character: 1 a woman; picks the line's size */
#ifdef TARGET_DC
extern void mes_req_clear( void ) ;	/* no line to draw */
extern void mes_req_set( Sint32 no, Sint32 pos, Sint32 col ) ;	/* a character's line, drawn later */
extern void mes_req_put( void ) ;	/* draws it */
#else
extern void mes_pos_put( Sint32 no, Sint32 pos, Sint32 col ) ;	/* a character's line */
#endif
extern void s3l_fade_out_set( Uint16 time ) ;

static void talk_init( void ) ;
static void talk_init2( void ) ;
static void talk_move( void ) ;
static void talk_wait( void ) ;
static void talk_end( void ) ;
static void talk_cam_init( void ) ;
static void talk_cam_move( void ) ;
static void talk_msg_init( void ) ;
static void talk_msg_move( void ) ;
static void talk_obj_set( void ) ;
static void talk_obj_key_set( PLAYER_WORK *ew ) ;
static void talk_obj_move( PLAYER_WORK *ew ) ;
static void talk_obj0( PLAYER_WORK *ew ) ;
static void talk_obj1( PLAYER_WORK *ew ) ;
static void talk_obj_key_move( PLAYER_WORK *ew ) ;
static VEC3 talk_vec_move( VEC3 *from, VEC3 *to, Sint32 n, Sint32 t ) ;
Sint32 talk_skip_ck( Sint32 mode ) ;

static VEC3 talk_cam_pos[] = {
	{ 0.0f, 180.0f, -1200.0f }, { 0.0f, 14.6f, 81.2f },
} ;

static VEC3 talk_cam_tgt[] = {
	{ 0.0f, 370.0f, -2000.0f }, { 0.0f, 18.6f, 0.0f },
} ;

static float talk_cam_fov[] = { 43.0f } ;

static VEC3 talk_pos[] = {
	{ 0.0f, 0.0f, 0.0f }, { -0.1f, 1.4f, -3.48f }, { 0.1f, 1.4f, -3.48f },
	{ 0.0f, 1.4f, -3.49f }, { 0.0f, -1.4f, -3.49f }, { -2.1f, 1.2924f, -2.95f },
	{ 2.1f, -1.25f, -2.95f }, { 0.0f, 1.8f, -3.0f }, { 0.0f, -0.8f, -3.0f },
	{ 0.0f, 0.0f, -3.5f }, { 0.0f, 0.0f, -3.5f }, { -4.5f, 1.4f, -3.48f },
	{ -4.5f, 1.4f, -3.48f }, { 6.0f, -1.4f, -3.49f },
} ;

static VEC3 talk_scale[] = {
	{ 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f }, { 0.01f, 1.0f, 1.0f },
	{ 0.3f, 1.0f, 1.0f }, { 0.7f, 1.0f, 1.0f }, { 1.05f, 1.05f, 1.05f },
	{ 1.1f, 1.1f, 1.1f }, { 1.0f, 0.01f, 1.0f }, { 1.0f, 0.3f, 1.0f },
	{ 1.0f, 0.7f, 1.0f }, { 0.0f, 1.0f, 1.0f }, { 0.25f, 1.0f, 1.0f },
	{ 0.65f, 1.0f, 1.0f }, { 1.0f, 0.0f, 1.0f }, { 1.0f, 0.25f, 1.0f },
	{ 1.0f, 0.65f, 1.0f }, { 2.7f, 2.7f, 1.0f },
} ;

static VEC3 talk_rot[] = {
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
} ;

static TALK_CAM_KEY talk_cam_key[] = {
	{ 180, 0, 0, 0, 1, 0 },
	{ 400, 1, 1, 0, 0, 0 },
	{ 40, 1, 1, 0, 1, 1 },
	{ -1, 0, 0, 0, 0, 0 },
} ;

static TALK_KEY talk_key1[] = {
	{ 1, 1, 2, 0, 0, 1, 1 },
	{ 9, 1, 3, 0, 0, 0, 1 },
	{ 10, 1, 4, 0, 0, 0, 1 },
	{ 10, 1, 1, 0, 0, 0, 1 },
	{ 10, 1, 5, 0, 0, 0, 1 },
	{ 10, 1, 6, 0, 0, 0, 1 },
	{ 10, 1, 5, 0, 0, 0, 1 },
	{ 10, 1, 1, 0, 0, 0, 1 },
	{ 60, 1, 1, 0, 0, 1, 1 },
	{ 30, 1, 1, 0, 0, 1, 1 },
	{ 20, 11, 1, 0, 0, 0, 1 },
	{ -1, 0, 0, 0, 0, 0, 0 },
} ;
static TALK_KEY talk_key2[] = {
	{ 1, 2, 2, 0, 0, 1, 1 },
	{ 9, 2, 3, 0, 0, 0, 1 },
	{ 10, 2, 4, 0, 0, 0, 1 },
	{ 10, 2, 1, 0, 0, 0, 1 },
	{ 10, 2, 5, 0, 0, 0, 1 },
	{ 10, 2, 6, 0, 0, 0, 1 },
	{ 10, 2, 5, 0, 0, 0, 1 },
	{ 10, 2, 1, 0, 0, 0, 1 },
	{ 60, 2, 1, 0, 0, 1, 1 },
	{ 30, 2, 1, 0, 0, 1, 1 },
	{ 20, 12, 1, 0, 0, 0, 1 },
	{ -1, 0, 0, 0, 0, 0, 0 },
} ;
static TALK_KEY talk_key3[] = {
	{ 30, 3, 1, 0, 0, 1, 0 },
	{ 10, 3, 5, 0, 0, 0, 1 },
	{ 10, 3, 6, 0, 0, 0, 1 },
	{ 10, 3, 5, 0, 0, 0, 1 },
	{ 10, 3, 1, 0, 0, 0, 1 },
	{ -1, 0, 0, 0, 0, 0, 0 },
} ;
static TALK_KEY talk_key4[] = {
	{ 70, 4, 7, 0, 0, 1, 0 },
	{ 20, 4, 8, 0, 0, 0, 1 },
	{ 20, 4, 9, 0, 0, 0, 1 },
	{ 20, 4, 1, 0, 0, 0, 1 },
	{ 30, 4, 1, 0, 0, 1, 1 },
	{ 20, 13, 1, 0, 0, 0, 1 },
	{ -1, 0, 0, 0, 0, 0, 0 },
} ;
static TALK_KEY talk_key5[] = {
	{ 180, 5, 10, 0, 0, 1, 0 },
	{ 10, 5, 10, 0, 0, 1, 0 },
	{ 5, 5, 11, 0, 0, 0, 1 },
	{ 10, 5, 12, 0, 0, 0, 1 },
	{ 15, 5, 1, 0, 0, 0, 1 },
	{ 120, 5, 1, 0, 0, 1, 1 },
	{ -1, 0, 0, 0, 0, 0, 0 },
} ;
static TALK_KEY talk_key6[] = {
	{ 180, 7, 13, 0, 0, 1, 0 },
	{ 10, 7, 13, 0, 0, 1, 0 },
	{ 15, 7, 13, 0, 0, 1, 0 },
	{ 5, 7, 14, 0, 0, 0, 1 },
	{ 10, 7, 15, 0, 0, 0, 1 },
	{ 15, 7, 1, 0, 0, 0, 1 },
	{ 105, 7, 1, 0, 0, 1, 1 },
	{ -1, 0, 0, 0, 0, 0, 0 },
} ;
static TALK_KEY talk_key7[] = {
	{ 360, 6, 10, 0, 0, 1, 0 },
	{ 5, 6, 10, 0, 0, 1, 1 },
	{ 10, 6, 11, 0, 0, 0, 1 },
	{ 15, 6, 1, 0, 0, 0, 1 },
	{ 120, 6, 1, 0, 0, 1, 1 },
	{ -1, 0, 0, 0, 0, 0, 0 },
} ;
static TALK_KEY talk_key8[] = {
	{ 360, 8, 13, 0, 0, 1, 0 },
	{ 15, 8, 13, 0, 0, 1, 0 },
	{ 5, 8, 14, 0, 0, 0, 1 },
	{ 10, 8, 15, 0, 0, 0, 1 },
	{ 15, 8, 1, 0, 0, 0, 1 },
	{ 105, 8, 1, 0, 0, 1, 1 },
	{ -1, 0, 0, 0, 0, 0, 0 },
} ;
static TALK_KEY talk_key0[] = {
	{ 520, 9, 1, 1, 0, 1, 1 },
	{ 80, 10, 16, 1, 0, 0, 1 },
	{ -1, 0, 0, 0, 0, 0, 0 },
} ;
static TALK_KEY *talk_key_tbl[] = {
	talk_key0, talk_key1, talk_key2, talk_key3, talk_key4, talk_key5, talk_key6, talk_key7, talk_key8,
} ;

static TALK_OBJ talk_obj[] = {
	{ 0, 0, 5, 1 },
	{ 1, 1, 5, 1 },
	{ 2, 2, 5, 1 },
	{ 3, 3, 1, 1 },
	{ 4, 4, 5, 1 },
	{ 5, 5, 5, 2 },
	{ 6, 6, 5, 2 },
	{ 7, 7, 5, 2 },
	{ 8, 8, 5, 2 },
	{ -1, 0, 0, 0 },
} ;

static TALK_MSG talk_msg0[] = {
	{ 235, 0, -1 },
	{ 105, 2, 0 },
	{ 20, 0, -1 },
	{ 35, 0, -1 },
	{ 105, 5, 1 },
	{ -1, 0, -1 },
} ;
static TALK_MSG talk_msg1[] = {
	{ 235, 0, -1 },
	{ 105, 2, 1 },
	{ 20, 0, -1 },
	{ 35, 0, -1 },
	{ 105, 5, 0 },
	{ -1, 0, -1 },
} ;
static TALK_MSG *talk_msg_tbl[] = { talk_msg0, talk_msg1, } ;

/****************************************************************/
/*			The talk: 1 once it has ended						*/
/****************************************************************/
Sint32 talk_main( void )
{
	static void ( *talk_jmp[] )( void ) = {
		talk_init, talk_init2, talk_move, talk_wait, talk_end,
	} ;

	if( !Sys->join_flag || !Sys->exit_flag ){
		talk_jmp[Sys->exit_flag]() ;
#ifdef TARGET_DC
		if( Sys->exit_flag == -1 ){	/* on the Dreamcast, the end comes back as -1 */
			Sys->exit_flag = 0 ;
			return 1 ;
		}
#else
		if( Sys->exit_flag == 0 ) return 1 ;
#endif
		if( talk_skip_ck( 0 ) ){
			fade_set( -1, 40, 6 ) ;
			Sys->exit_flag = 3 ;
		}
		if( !Sys->talk_skip ){
			work_list_move( 5 ) ;
			work_list_move( 7 ) ;
			work_list_move( 6 ) ;
		}
	}
	SysTransSet( scene_disp_d ) ;
	return 0 ;
}

/* its files, once the last load is done, then the rest of its set-up */
static void talk_init( void )
{
	if( load_ck() ) return ;
	Sys->exit_flag ++ ;
	Sys->talk_skip = 0 ;
	Sys->timer4 = Sys->timer5 = Sys->timer6 = 0 ;
	Palette_Init() ;
	Texture_Init() ;
	work_init() ;
	load_init() ;
	stage_no = 7 ;
	cam_init( 1 ) ;
	back_color_set( 0 ) ;
	stg_fog_set() ;
	stg_light_set() ;
	talk_cam_init() ;
	scene_file_set( SCENE_TALK ) ;
	scene_file_set( SCENE_STAGE ) ;
	country_file2_load() ;
	talk_init2() ;
}

/* its models and lines, the fade in and its song */
static void talk_init2( void )
{
	Sys->exit_flag ++ ;
	fade_init() ;
	stg_ef_set() ;
	talk_msg_init() ;
	talk_obj_set() ;
	fade_set( -1, 40, 5 ) ;
	stream_stop() ;
#ifdef TARGET_DC
	bgm_load( BGM_FNAL ) ;
#else
	bgm_req( BGM_FNAL ) ;
#endif
}

/* the camera's keys, to the last */
static void talk_move( void )
{
	if( -- Sys->timer4 <= 0 ){
		Sys->timer5 ++ ;
		Sys->timer4 = talk_cam_key[Sys->timer5].time ;
		if( talk_cam_key[Sys->timer5].fade == 1 ) fade_set( -1, 40, 6 ) ;
		if( Sys->timer4 == -1 ){
			Sys->exit_flag ++ ;
			return ;
		}
	}
	talk_cam_move() ;
	talk_msg_move() ;
}

/* the fade out */
static void talk_wait( void )
{
	if( !fade_cnt() ) Sys->exit_flag ++ ;
}

static void talk_end( void )
{
#ifdef TARGET_DC
	Sys->exit_flag = -1 ;
#else
	Sys->exit_flag = 0 ;
#endif
	Sys->timer3 = Sys->timer2 = Sys->timer4 = Sys->timer5 = Sys->timer6 = 0 ;
	Sys->talk_skip = 0 ;
	stream_stop() ;
}

/****************************************************************/
/*			The camera											*/
/****************************************************************/
static void talk_cam_init( void )
{
	int pos, tgt, fov, time ;

	Sys->timer5 = 0 ;
	pos = talk_cam_key[Sys->timer5].pos ;
	tgt = talk_cam_key[Sys->timer5].tgt ;
	time = talk_cam_key[Sys->timer5].time ;
	fov = talk_cam_key[Sys->timer5].fov ;
	cam_work[0].eye = talk_cam_pos[pos] ;
	cam_work[0].target = talk_cam_tgt[tgt] ;
	cam_work[0].fov = talk_cam_fov[fov] ;
	cam_work[0].shift_y = 0.0f ;
	Sys->timer4 = time ;
}

static void talk_cam_move( void )
{
	TALK_CAM_KEY *key, *old ;
	Sint32 n, t ;
	int j, i ;
	VEC3 *tbl ;

	key = &talk_cam_key[Sys->timer5] ;
	if( key->jump ){
		cam_work[0].eye = talk_cam_pos[key->pos] ;
		cam_work[0].target = talk_cam_tgt[key->tgt] ;
		return ;
	}
	old = &talk_cam_key[Sys->timer5 - 1] ;
	key = &talk_cam_key[Sys->timer5] ;
	n = key->time ;
	t = key->time - Sys->timer4 ;
	if( old->pos != key->pos ){
		i = old->pos ;
		j = key->pos ;
		tbl = talk_cam_pos ;
		cam_work[0].eye = talk_vec_move( &tbl[i], &tbl[j], n, t ) ;
	}
	if( old->tgt != key->tgt ){
		i = old->tgt ;
		j = key->tgt ;
		tbl = talk_cam_tgt ;
		cam_work[0].target = talk_vec_move( &tbl[i], &tbl[j], n, t ) ;
	}
}

/****************************************************************/
/*			The lines: the sides' turns swapped by unk_103		*/
/****************************************************************/
static void talk_msg_init( void )
{
	int no ;

	if( Sys->play_side == 1 ) no = 0 ;
	else no = 1 ;
	Sys->timer3 = 0 ;
	Sys->timer2 = talk_msg_tbl[no][Sys->timer3].time ;
	font_mode_set( 0 ) ;
#ifdef TARGET_DC
	mes_req_clear() ;
#endif
}

static void talk_msg_move( void )
{
	Sint16 size[2] = { 6, 8 } ;
	Sint8 no ;
	Sint8 chr, line, side ;
	Sint16 name ;

	if( Sys->timer2 < 0 ) return ;
	if( Sys->play_side == 1 ) no = 0 ;
	else no = 1 ;
	if( -- Sys->timer2 == 0 ){
		Sys->timer3 ++ ;
		Sys->timer2 = talk_msg_tbl[no][Sys->timer3].time ;
	}
	if( talk_msg_tbl[no][Sys->timer3].side < 0 ) return ;
	side = talk_msg_tbl[no][Sys->timer3].side ;
	line = talk_msg_tbl[no][Sys->timer3].no ;
	chr = pl_work[side].team_pl_type[0] ;
	name = chr + 192 ;
#ifdef TARGET_DC
	mes_req_set( name, line, size[pl_sex_tbl[chr]] ) ;
	SysTransSet( mes_req_put ) ;
#else
	mes_pos_put( name, line, size[pl_sex_tbl[chr]] ) ;
#endif
}

/****************************************************************/
/*			The models											*/
/****************************************************************/
static void talk_obj_set( void )
{
	Sint8 list[4] = { 3, 5, 6, 6 } ;
	PLAYER_WORK *ew ;
	TALK_OBJ *obj ;
	int i ;

	for( i = 0 ; ; i ++ ){
		obj = &talk_obj[i] ;
		if( obj->obj < 0 ) return ;
		if( ( ew = work_get( 0, list[obj->list], 0 ) ) == 0 ) return ;
		ew->work_func = talk_obj_move ;
		/* sub_no: its row of talk_obj */
		ew->sub_no = i ;
		ew->disp_flag = 0 ;
		talk_obj_key_set( ew ) ;
	}
}

/* a model at its first key */
static void talk_obj_key_set( PLAYER_WORK *ew )
{
	TALK_OBJ *obj ;
	TALK_KEY *key ;

	ew->rate_x = 0 ;
	obj = &talk_obj[ew->sub_no] ;
	key = &talk_key_tbl[obj->key][ew->rate_x] ;
	ew->pos = talk_pos[key->pos] ;
	ew->scale = talk_scale[key->scale] ;
	ew->rot = talk_rot[key->rot] ;
	ew->obj_flag = OBJ_POS | OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z | OBJ_SCALE ;
	ew->obj_no = obj->obj ;
	ew->obj = scene_head->obj[obj->obj] ;
	ew->timer0 = key->time ;
	ew->disp_flag = key->disp ;
}

static void talk_obj_move( PLAYER_WORK *ew )
{
	static void ( *talk_obj_jmp[] )( PLAYER_WORK *ew ) = { talk_obj0, talk_obj1, } ;

	talk_obj_jmp[ew->routine_0]( ew ) ;
}

/* its keys, while the talk runs */
static void talk_obj0( PLAYER_WORK *ew )
{
	TALK_OBJ *obj ;
	TALK_KEY *key ;

	if( Sys->exit_flag != 2 ){
		ew->disp_flag = 0 ;
		ew->routine_0 ++ ;
		return ;
	}
	obj = &talk_obj[ew->sub_no] ;
	if( -- ew->timer0 <= 0 ){
		ew->rate_x ++ ;
		key = &talk_key_tbl[obj->key][ew->rate_x] ;
		ew->timer0 = key->time ;
		if( ew->timer0 < 0 ){
			ew->disp_flag = 0 ;
			ew->routine_0 ++ ;
			return ;
		}
	}
	talk_obj_key_move( ew ) ;
	key = &talk_key_tbl[obj->key][ew->rate_x] ;
	ew->disp_flag = key->disp ;
}

static void talk_obj1( PLAYER_WORK *ew )
{
	work_free( ew ) ;
}

/* its place, size and turn: at the key, or moved to it from the key before */
static void talk_obj_key_move( PLAYER_WORK *ew )
{
	TALK_OBJ *obj ;
	TALK_KEY *key, *old ;
	Sint32 n, t ;
	VEC3 *tbl ;

	obj = &talk_obj[ew->sub_no] ;
	key = &talk_key_tbl[obj->key][ew->rate_x] ;
	if( key->jump ){
		ew->pos = talk_pos[key->pos] ;
		ew->scale = talk_scale[key->scale] ;
		ew->rot = talk_rot[key->rot] ;
		return ;
	}
	key = &talk_key_tbl[obj->key][ew->rate_x] ;
	old = &talk_key_tbl[obj->key][ew->rate_x - 1] ;
	n = key->time ;
	t = key->time - ew->timer0 ;
	if( old->pos != key->pos ){
		tbl = talk_pos ;
		ew->pos = talk_vec_move( &tbl[old->pos], &tbl[key->pos], n, t ) ;
	}
	if( old->scale != key->scale ){
		tbl = talk_scale ;
		ew->scale = talk_vec_move( &tbl[old->scale], &tbl[key->scale], n, t ) ;
	}
	if( old->rot != key->rot ){
		tbl = talk_rot ;
		ew->rot = talk_vec_move( &tbl[old->rot], &tbl[key->rot], n, t ) ;
	}
}

/* the place t frames of n from one place to another */
static VEC3 talk_vec_move( VEC3 *from, VEC3 *to, Sint32 n, Sint32 t )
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

/****************************************************************/
/*			Start pressed: the scene skipped, with its fade		*/
/*			(mode set) and its music faded (mode's 2)			*/
/****************************************************************/
Sint32 talk_skip_ck( Sint32 mode )
{
	if( Sys->talk_skip ) return 0 ;
	if( fade_cnt() ) return 0 ;
	if( start_sw_ck() ){
		Sys->talk_skip = 1 ;
		if( mode ){
			if( Sys->ending_flag ) fade_set( -1, 20, 1 ) ;
			else if( Sys->talk_no < 2 ) fade_set( 0xffff0000, 20, 1 ) ;
			else fade_set( 0xff101010, 20, 1 ) ;
			if( mode & 2 ){
				s3l_fade_out_set( 40 ) ;
				Sys->talk_bgm_flag = 0 ;
			}
			sound_all_off() ;
		}
		return 1 ;
	}
	return 0 ;
}
