/* Stage 4's models: kind 1's boat, which comes in, waits and sails off along its keys with its
   sound, its two parts and the models that light when it is in, and the ones shown or dropped by
   the stage's other look (Sys's round_no). */
#include "system.h"
#include "work.h"
#include "player.h"
#include "scr.h"

static void st04_00_move( PLAYER_WORK *ew ) ;
static void st04_01_move( PLAYER_WORK *ew ) ;
static void st04_02_move( PLAYER_WORK *ew ) ;
static void st04_03_move( PLAYER_WORK *ew ) ;
static void st04_04_move( PLAYER_WORK *ew ) ;
static void st04_05_move( PLAYER_WORK *ew ) ;
static void st04_06_move( PLAYER_WORK *ew ) ;
static void st04_07_move( PLAYER_WORK *ew ) ;
static void st04_08_move( PLAYER_WORK *ew ) ;
static void st04_09_move( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A stage 4 model's frame, by its kind				*/
/****************************************************************/
void st04_wk_move( PLAYER_WORK *ew )
{
	static void ( *stg4_ef_tbl[10] )( PLAYER_WORK *ew ) = {
		st04_00_move, st04_01_move, st04_02_move, st04_03_move, st04_04_move,
		st04_05_move, st04_06_move, st04_07_move, st04_08_move, st04_09_move,
	} ;

	ew->disp_flag = 1 ;
	/* a stage effect's bytes: type its routine (stg4_ef_tbl), sub_no its first model; dir and sub_type its routine's own */
	stg4_ef_tbl[ew->type]( ew ) ;
}

/* the boat's way off, over 1600 frames: its turn on y, and its place in x and z */
static Float stg4_ry[16] = {
	180.0f, 180.0f, 178.0f, 175.0f, 160.0f, 140.0f, 110.0f, 110.0f,
	110.0f, 110.0f, 110.0f, 80.0f, 50.0f, 20.0f, 20.0f, 20.0f,
} ;
static Float stg4_x[16] = {
	144.0f, 64.0f, 24.0f, -16.0f, -56.0f, -86.25f, -109.7f, -137.0f,
	-178.0f, -212.0f, -242.0f, -242.0f, -222.0f, -182.0f, -102.0f, -102.0f,
} ;
static Float stg4_z[16] = {
	-19.0f, -19.0f, -20.0f, -22.0f, -38.0f, -64.5f, -112.3f, -184.0f,
	-287.0f, -382.0f, -464.0f, -508.0f, -548.0f, -568.0f, -603.0f, -603.0f,
} ;

/* where the boat's two parts sit on it, and their turn */
static VEC3 stg4_part_pos[2] = {
	{ 44.0f, 3.5f, 0.0f },
	{ -25.6f, 3.5f, 0.0f },
} ;
static VEC3 stg4_part_rot = { 0.0f, 90.0f, 0.0f } ;

/* the boat's work, once it is set */
static PLAYER_WORK *stg4_w ;

/*==============================================================*/
/*			Kind 0: still										*/
/*==============================================================*/
static void st04_00_move( PLAYER_WORK *ew )
{
	ew->obj_flag = OBJ_ML ;
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
	case 1 :
		break ;
	}
}

/*==============================================================*/
/*			A part of the boat, on it							*/
/*==============================================================*/
static void st04_01_pull_sub( PLAYER_WORK *ew, int no )
{
	PLAYER_WORK *nw ;

	if( ( nw = Pull_work( ew, 7, 2 ) ) == 0 ) return ;
	nw->work_func = stg_ef_main ;
	nw->sub_no = no + 26 ;
	nw->obj_no = nw->sub_no ;
	nw->obj = stage_head->obj[nw->sub_no] ;
	nw->type = 5 ;
	nw->pos = nw->spd = stg4_part_pos[no] ;
	nw->rot = nw->acc = stg4_part_rot ;
	nw->obj_flag = OBJ_POS | OBJ_ROT_X | OBJ_ROT_Y | OBJ_BASE_MTX | OBJ_ML ;
	nw->base_mtx = &ew->obj_mtx ;
	nw->master_w = ew ;
}

/*==============================================================*/
/*			Kind 1: the boat: in, a wait as its sound rises,	*/
/*			and off along its keys, its sound fading with its	*/
/*			distance											*/
/*==============================================================*/
static void st04_01_move( PLAYER_WORK *ew )
{
	Float vol ;

	if( Sys->round_no ){
		ew->sub_no = 12 ;
		ew->obj_no = ew->sub_no ;
		ew->obj = stage_head->obj[ew->sub_no] ;
	}
	stg4_w = ew ;
	if( ew->rate_x != Sys->round_no ){
		ew->rate_x = Sys->round_no ;
		CpSnd_sw_vo_Req( ew, 8 ) ;
		stg_se_vol_req( ew, 8, 0 ) ;
	}
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->obj_flag = OBJ_POS | OBJ_ROT_Y | OBJ_ML ;
		ew->pos.y = 2.5f ;
		ew->pos.x = 144.0f ;
		ew->pos.z = -19.0f ;
		if( 0 ) ew->rot.y = 180.0f ;	/* left out of the build */
		ew->rot.y = 180.0f ;
		ew->rate_x = -1 ;
		st04_01_pull_sub( ew, 0 ) ;
		st04_01_pull_sub( ew, 1 ) ;
		break ;
	case 1 :
		ew->routine_0 ++ ;
		ew->timer0 = 240 ;
		ew->dir = 0 ;
		ew->pos.x = 144.0f ;
		ew->pos.z = -19.0f ;
		ew->rot.y = 180.0f ;
		ew->timer2 = 0 ;
		if( ew->rate_x != Sys->round_no ){
			ew->rate_x = Sys->round_no ;
			CpSnd_sw_vo_Req( ew, 8 ) ;
			stg_se_vol_req( ew, 8, 0 ) ;
		}
	case 2 :
		ew->timer0 -- ;
		if( ew->timer0 == 0 ){
			ew->routine_0 ++ ;
			ew->timer2 = 8 ;
			break ;
		}
		if( ( ew->timer0 & 3 ) == 0 ){
			ew->timer2 += 2 ;
			stg_se_vol_req( ew, 8, ew->timer2 ) ;
		}
		if( ( ew->timer0 & 31 ) == 0 ) stg_se_pan_req( ew, 8, 16 - ( ew->timer2 >> 4 ) ) ;
		break ;
	case 3 :
		if( ++ ew->timer0 >= 360 ) ew->timer0 = 0 ;
		if( ++ ew->timer1 >= 1500 ){
			ew->timer1 = 0 ;
			ew->dir = 0 ;
			ew->routine_0 = 1 ;
		} else {
			ew->dir = 1 ;
			ew->pos.x = key_curve( stg4_x, 1600, ew->timer1, 16 ) ;
			ew->pos.z = key_curve( stg4_z, 1600, ew->timer1, 16 ) ;
			ew->rot.y = key_curve( stg4_ry, 1600, ew->timer1, 16 ) ;
		}
		if( ( ew->timer1 & 7 ) == 0 ){
			if( ew->pos.z >= -512.0f ){
				vol = -ew->pos.z ;
				vol = ( 512.0f - vol ) / 4.0f ;
			}
			else vol = 0.0f ;
			stg_se_vol_req( ew, 8, vol ) ;
		}
		if( ( ew->timer1 & 15 ) == 0 ){
			if( ew->timer1 >= 350 && ew->timer1 <= 862 ){
				ew->timer2 -- ;
				if( ew->timer2 & 0x80 ) ew->timer2 = 0 ;
			}
			stg_se_pan_req( ew, 8, ew->timer2 ) ;
		}
		break ;
	}
}

/*==============================================================*/
/*			Kind 2: a light by the boat's way, by sub_type: lit	*/
/*			as the boat comes in, and the last one kept as it	*/
/*			leaves												*/
/*==============================================================*/
static void st04_02_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w ;

	if( Sys->round_no ){
		ew->disp_flag = 0 ;
		Push_work( ew ) ;
		return ;
	}
	w = ew->master_w ;
	switch( ew->routine_0 ){
	case 0 :
		if( w->dir && w->pos.x <= 0.77f ) ew->routine_0 ++ ;
		break ;
	case 1 :
		if( w->dir == 0 ) ew->routine_0 ++ ;
		break ;
	case 2 :
		if( ew->sub_type == 3 ){
			if( w->dir == 0 ) break ;
			if( w->pos.x > 25.0f ) break ;
			ew->routine_0 = 6 ;
		} else {
			if( w->dir == 0 ) break ;
			if( w->pos.x > -5.0f ) break ;
			ew->routine_0 ++ ;
			ew->obj_flag |= OBJ_TRNSL ;
			ew->timer0 = 10 ;
			ew->acc.x = 1.0f / ew->timer0 ;
		}
		break ;
	case 3 :
		ew->timer0 -- ;
		if( ew->timer0 <= 0 ){
			ew->col.a = 0.0f ;
			ew->routine_0 ++ ;
			ew->timer0 = 10 ;
			ew->sub_no = ew->sub_type + 13 ;
			ew->obj_no = ew->sub_no ;
			ew->obj = stage_head->obj[ew->sub_no] ;
		} else {
			ew->col.a = ew->col.a - ew->acc.x ;
		}
		break ;
	case 4 :
		ew->timer0 -- ;
		if( ew->timer0 <= 0 ){
			ew->routine_0 ++ ;
			ew->col.a = 1.0f ;
			ew->obj_flag &= ~OBJ_TRNSL ;
		} else {
			ew->col.a = ew->col.a + ew->acc.x ;
		}
		break ;
	case 5 :
		break ;
	case 6 :
		ew->disp_flag = 0 ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 3: shown only in the other look				*/
/*==============================================================*/
static void st04_03_move( PLAYER_WORK *ew )
{
	if( Sys->round_no == 0 ) ew->disp_flag = 0 ;
	else ew->obj_flag = OBJ_ML ;
}

/*==============================================================*/
/*			Kind 4: through its two models; with dir 0, gone	*/
/*			in the other look									*/
/*==============================================================*/
static void st04_04_move( PLAYER_WORK *ew )
{
	if( !ew->dir && Sys->round_no ){
		ew->disp_flag = 0 ;
		Push_work( ew ) ;
		return ;
	}
	ew->obj_flag = OBJ_ML ;
	if( ++ ew->timer0 >= 32 ) ew->timer0 = 0 ;
	ew->obj_no = ew->sub_no + ew->timer0 / 16 ;
	ew->obj = stage_head->obj[ew->sub_no + ew->timer0 / 16] ;
}

/*==============================================================*/
/*			Kind 5: a part of the boat, its wheel turning		*/
/*==============================================================*/
static void st04_05_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->rot.x = w->timer0 * 4.0f ;
}

/*==============================================================*/
/*			Kind 6: kind 3's twin								*/
/*==============================================================*/
static void st04_06_move( PLAYER_WORK *ew )
{
	if( Sys->round_no == 0 ) ew->disp_flag = 0 ;
	else ew->obj_flag = OBJ_ML ;
}

/*==============================================================*/
/*			Kind 7: gone in the other look						*/
/*==============================================================*/
static void st04_07_move( PLAYER_WORK *ew )
{
	if( Sys->round_no ){
		ew->disp_flag = 0 ;
		Push_work( ew ) ;
	} else {
		ew->obj_flag = OBJ_ML ;
	}
}

/*==============================================================*/
/*			The four lights by the boat's way					*/
/*==============================================================*/
static void st04_08_pull_sub2( PLAYER_WORK *ew )
{
	PLAYER_WORK *nw ;
	Uint8 i ;

	for( i = 0 ; i < 4 ; i ++ ){
		if( ( nw = Pull_work( ew, 7, 2 ) ) == 0 ) return ;
		nw->work_func = stg_ef_main ;
		nw->sub_no = i + 5 ;
		nw->obj_no = nw->sub_no ;
		nw->obj = stage_head->obj[nw->sub_no] ;
		nw->type = 2 ;
		nw->sub_type = i ;
		nw->dir = 0 ;
		nw->pos.x = 0.0f ;
		nw->pos.y = 0.0f ;
		nw->pos.z = 0.0f ;
		nw->obj_flag = OBJ_POS | OBJ_TRNSL | OBJ_ML ;
		nw->col.a = 1.0f ;
		nw->master_w = stg4_w ;
	}
}

/*==============================================================*/
/*			Kind 8: sets the lights once the boat is in			*/
/*==============================================================*/
static void st04_08_move( PLAYER_WORK *ew )
{
	ew->disp_flag = 0 ;
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		stg4_w = 0 ;
		break ;
	case 1 :
		if( stg4_w ){
			st04_08_pull_sub2( ew ) ;
			Push_work( ew ) ;
		}
		break ;
	}
}

/*==============================================================*/
/*			Kind 9: hidden until the boat comes in, or in the	*/
/*			other look											*/
/*==============================================================*/
static void st04_09_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w ;

	switch( ew->routine_0 ){
	case 0 :
		ew->disp_flag = 0 ;
		if( !Sys->round_no ){
			w = stg4_w ;
			if( w == 0 || w->dir == 0 || w->pos.x > 0.77f ) break ;
		}
		ew->routine_0 ++ ;
		ew->disp_flag = 1 ;
		break ;
	case 1 :
		break ;
	}
}
