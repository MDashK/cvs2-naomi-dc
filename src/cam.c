/* The cameras of the 3D scenes: set up for a scene, the fight's camera following the screen,
   and the screen's shake. */
#include "system.h"
#include "nl.h"
#include "work.h"
#include "scr.h"
#include "player.h"

static void quake_move( void ) ;

static const VEC3 cam_eye_init = { 0.0f, 0.0f, 0.0f } ;
static const VEC3 cam_target_init = { 0.0f, 0.0f, -1.0f } ;

/* the shakes' steps, the screen's offset in each, to -1 */
static const Sint8 quake_data0[11] = { 4, 0, 3, 0, 2, 0, 1, 0, 1, 0, -1 } ;
static const Sint8 quake_data1[15] = { 8, 0, 6, 0, 4, 0, 4, 0, 4, 0, 3, 0, 3, 0, -1 } ;

/* each shake's frames a step: 0, 1, 4 and 5 shake up and down, 2 and 3 side to side */
static const Sint8 quake_time_tbl[6] = { 2, 2, 2, 2, 4, 4 } ;
static const Sint8 *quake_tbl[6] = {
	quake_data0, quake_data1, quake_data0, quake_data1, quake_data0, quake_data1,
} ;


/****************************************************************/
/*			The four cameras set up, and the first ones for		*/
/*			the scene: 1 the fight, 2 the select				*/
/****************************************************************/
void cam_init( int mode )
{
	CAM_WORK *cw = cam_work ;
	CAM_WORK *cam ;
	int i ;

	for( i = 0 ; i < 4 ; i ++ ){
		cam = &cw[i] ;
		cam->eye = cam_eye_init ;
		cam->target = cam_target_init ;
		cam->bob = cam_eye_init ;
		cam->fov_tan = 0.0f ;
		cam->fov = 90.0f ;
		cam->fov_tan = nlTan( DEG_ANG( cam->fov / 2.0f ) ) ;
		if( 1 ) cam->shift_y = 0.0f ;	/* always run */
		cam->roll = 0 ;
		cam->unk_3c = 0 ;
		cam->unk_3d = 0 ;
		cam->timer = 0 ;
		cam->unk_40 = 0 ;
	}
	scr_work.quake_no = 0xff ;
	cam = cw ;
	switch( mode ){
	case 1 :
		cam->fov = stg_fov_tbl[stage_no] ;
		cam->fov_tan = nlTan( DEG_ANG( cam->fov / 2.0f ) ) ;
		cam->eye.y = cam->target.y = 95.0f ;
		cam->eye.z = 320.0f / nlTan( DEG_ANG( cam->fov / 2.0f ) ) ;
		cam->shift_y = -0.41f ;
		break ;
	case 2 :
		cam->fov = 70.0f ;
		cam->fov_tan = nlTan( DEG_ANG( cam->fov / 2.0f ) ) ;
		cam->eye.x = 0.0f ;
		cam->eye.y = 267.94f ;
		cam->eye.z = -44.73f ;
		cam->target.x = 0.0f ;
		cam->target.y = 306.37f ;
		cam->target.z = -177.61f ;
		if( 1 ) cam = &cw[1] ;	/* always run */
		cam->fov = 55.0f ;
		cam->fov_tan = nlTan( DEG_ANG( cam->fov / 2.0f ) ) ;
		cam->eye.x = 0.0f ;
		cam->eye.y = 0.0f ;
		cam->eye.z = 81.2f ;
		cam->target.x = 0.0f ;
		cam->target.y = 0.0f ;
		cam->target.z = 0.0f ;
		break ;
	case 3 :
		cam->target.y = cam->eye.y = 60.0f ;
		break ;
	case 4 :
		cam->target.y = cam->eye.y = 4.0f ;
		break ;
	case 0 :
		break ;
	}
}

/****************************************************************/
/*			The camera's frame: in the fight, it follows the	*/
/*			screen's middle and its shake						*/
/****************************************************************/
void cam_move( int mode )
{
	CAM_WORK *cam ;

	switch( mode ){
	case 1 :
		quake_move() ;
		cam = cam_work ;
		cam->eye.x = cam->target.x = ( scr_work.center_x.w.h + scr_work.quake_x ) * 1.625f ;
		cam->eye.y = cam->target.y = ( scr_work.center_y.w.h + scr_work.quake_y ) + 95.0f ;
		break ;
	case 2 :
		break ;
	case 0 :
		break ;
	}
}

/****************************************************************/
/*			The screen shaken: shake no						*/
/****************************************************************/
void quake_set( Uint8 no )
{
	scr_work.quake_no = no ;
	scr_work.quake_index = 0 ;
	scr_work.quake_timer = quake_time_tbl[no] ;
	scr_work.quake_time = quake_time_tbl[no] ;
}

/*==============================================================*/
/*			The shake's frame: its step's offset, till its		*/
/*			table's end											*/
/*==============================================================*/
static void quake_move( void )
{
	if( scr_work.quake_no == 0xff ) return ;
	if( -- scr_work.quake_timer <= 0 ){
		scr_work.quake_timer = scr_work.quake_time ;
		scr_work.quake_index ++ ;
		if( quake_tbl[scr_work.quake_no][scr_work.quake_index] == -1 ){
			scr_work.quake_no = 0xff ;
			scr_work.quake_index = 0 ;
			scr_work.quake_x = 0 ;
			scr_work.quake_y = 0 ;
			return ;
		}
	}
	switch( scr_work.quake_no ){
	case 0 :
	case 1 :
	case 4 :
	case 5 :
		if( scr_work.center_y.w.h < 16 ) scr_work.quake_y = quake_tbl[scr_work.quake_no][scr_work.quake_index] * 2 ;
		else scr_work.quake_y = -( quake_tbl[scr_work.quake_no][scr_work.quake_index] * 2 ) ;
		break ;
	case 2 :
	case 3 :
		if( scr_work.center_x.w.h < 0 ) scr_work.quake_x = quake_tbl[scr_work.quake_no][scr_work.quake_index] ;
		else scr_work.quake_x = -quake_tbl[scr_work.quake_no][scr_work.quake_index] ;
		break ;
	}
}
