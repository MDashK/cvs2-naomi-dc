/* Dhalsim's shots: the Yoga Fire (0), the Yoga Flame (1) and Blast (2), held at his mouth while
   his move lasts, and his supers' three (3 to 5), which take hits and pause between theirs. */
#include "player.h"
#include "ef_char.h"

static void pshl05_move( PLAYER_WORK *ew ) ;
static void fire0_main( PLAYER_WORK *ew ) ;
static void type00_int( PLAYER_WORK *ew ) ;
static void type00_mov( PLAYER_WORK *ew ) ;
static void type01_move( PLAYER_WORK *ew ) ;
static void fire1_init( PLAYER_WORK *ew ) ;
static void fire1_move( PLAYER_WORK *ew ) ;
static void fire2_main( PLAYER_WORK *ew ) ;
static void fire2_init( PLAYER_WORK *ew ) ;
static void fire2_move( PLAYER_WORK *ew ) ;
static void fire3_main( PLAYER_WORK *ew ) ;
static void fire3_init( PLAYER_WORK *ew ) ;
static void fire3_move( PLAYER_WORK *ew ) ;
static void type04_move( PLAYER_WORK *ew ) ;
static void fire4_init( PLAYER_WORK *ew ) ;
static void fire4_move( PLAYER_WORK *ew ) ;
static void type05_move( PLAYER_WORK *ew ) ;
static void fire5_init( PLAYER_WORK *ew ) ;
static void fire5_move( PLAYER_WORK *ew ) ;
static void pshl05_die( PLAYER_WORK *ew ) ;
static void pshl05_die_int( PLAYER_WORK *ew ) ;
static void pshl05_die_mov( PLAYER_WORK *ew ) ;
static void fire1_hit( PLAYER_WORK *ew ) ;
static void type01_die_int( PLAYER_WORK *ew ) ;
static void pshl05_ers( PLAYER_WORK *ew ) ;
static void fire1_pos( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void fire2_pos( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void fire3_pos( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void fire4_pos( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void fire5_pos( PLAYER_WORK *ew, PLAYER_WORK *w ) ;

/****************************************************************/
/*			A shot of Dhalsim's set, by type					*/
/****************************************************************/
PLAYER_WORK *pshl05_set( PLAYER_WORK *w, Uint8 type, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( 0, W_SHOT, 0 ) ) ){
		ew->work_func = pshl05_move ;
		ew->type = type ;
		ew->sub_type = no ;
		ew->atck_level = w->atck_level ;
		ew->spr_x1_flag = 0 ;
		w->shot_out_cnt ++ ;
		w->ef_w = ew ;
		ew->master_w = w ;
		ew->master_id = w->master_id ;
		ew->orig_combo_timer = w->orig_combo_timer ;
		ew->dm_rate = w->dm_rate ;
		ew->char_side = w->pl_index ;
		ew->pl_type = w->pl_type ;
		ew->be_flag = 1 ;
		ew->prio = 2 ;
	}
	w->shot_w = ew ;
	return ew ;
}

/*==============================================================*/
/*			Each frame, by type; gone once his work is another	*/
/*			fighter's											*/
/*==============================================================*/
static void pshl05_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		fire0_main,
		type01_move,
		fire2_main,
		fire3_main,
		type04_move,
		type05_move
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			The Yoga Fire										*/
/*==============================================================*/
static void fire0_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type00_int,
		type00_mov,
		pshl05_die,
		pshl05_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its boxes, its picture, its speed by strength, and	*/
/*			its place before his mouth, flattened				*/
/*--------------------------------------------------------------*/
static void type00_int( PLAYER_WORK *ew )
{
	static const Sint32 spd_tbl[3] = { -0x30000, -0x40000, -0x50000 } ;
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	pshl_tbl_set( ew, 0 ) ;
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
	ew->repel_ok = 1 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	shell_char_set( ew, tbl, ew->atck_level ) ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->scale.y *= 0.6f ;
	if( w->rl_flag == 0 ) ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 89.0f * w->scale.x ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 89.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 54.0f * w->scale.y ) ;
	ew->rate_x = spd_tbl[ew->atck_level] ;
	ew->rate_gx = 0 ;
	if( ew->rl_flag ) ew->rate_x = -ew->rate_x ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	ew->timer1 = 0 ;
}

/*--------------------------------------------------------------*/
/*			Its flight, till it leaves the screen				*/
/*--------------------------------------------------------------*/
static void type00_mov( PLAYER_WORK *ew )
{
	shell_char_move( ew ) ;
	pl_rate_add_x( ew ) ;
	if( !screen_lr_ck( ew ) ){
		ew->disp_flag = 0 ;
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->be_flag = 2 ;
	}
}

/*==============================================================*/
/*			The Yoga Flame										*/
/*==============================================================*/
static void type01_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		fire1_init,
		fire1_move,
		fire1_hit,
		pshl05_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its boxes, its picture, and its time by strength	*/
/*--------------------------------------------------------------*/
static void fire1_init( PLAYER_WORK *ew )
{
	static const Uint8 time_tbl[3] = { 30, 45, 60 } ;
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	pshl_tbl_set( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	shell_char_set( ew, tbl, ew->atck_level + 4 ) ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->timer0 = time_tbl[ew->atck_level] ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	ew->timer1 = 0 ;
	fire1_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Held at his mouth while his move lasts and its time	*/
/*			is not up											*/
/*--------------------------------------------------------------*/
static void fire1_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	shell_char_move( ew ) ;
	fire1_pos( ew, w ) ;
	/* out of his move, or damage_flag set: the shot stops */
	if( w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 != 7 ) goto stop ;
	if( w->damage_flag ){
stop :
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->be_flag = 2 ;
		ew->timer1 = 1 ;
		ew->disp_flag = 0 ;
	}
	else if( ew->timer0 -- == 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->be_flag = 2 ;
		ew->timer1 = 1 ;
	}
}

/*==============================================================*/
/*			The Yoga Blast										*/
/*==============================================================*/
static void fire2_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		fire2_init,
		fire2_move,
		pshl05_die,
		pshl05_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
static void fire2_init( PLAYER_WORK *ew )
{
	static const Uint8 time_tbl[3] = { 16, 24, 32 } ;
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	pshl_tbl_set( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	shell_char_set( ew, tbl, ew->atck_level + 8 ) ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->timer0 = time_tbl[ew->atck_level] ;
	ew->timer1 = 0 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	fire2_move( ew ) ;
}

/*--------------------------------------------------------------*/
static void fire2_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	shell_char_move( ew ) ;
	fire2_pos( ew, w ) ;
	if( w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 != 7 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->be_flag = 2 ;
		ew->disp_flag = 0 ;
		return ;
	}
	if( w->damage_flag ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->be_flag = 2 ;
		ew->timer1 = 1 ;
		ew->disp_flag = 0 ;
	}
	else if( ew->timer0 -- == 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->timer1 = 1 ;
		ew->be_flag = 2 ;
	}
}

/*==============================================================*/
/*			The supers' shots, with vitality by strength		*/
/*==============================================================*/
static void fire3_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		fire3_init,
		fire3_move,
		pshl05_die,
		pshl05_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its time and vitality by strength					*/
/*--------------------------------------------------------------*/
static void fire3_init( PLAYER_WORK *ew )
{
	static const Uint8 time_tbl[4] = { 30, 60, 90, 0 } ;
	static const Uint8 vital_tbl[4] = { 2, 3, 4, 0 } ;
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->vitality = vital_tbl[ew->atck_level] ;
	ew->vital_old = ew->vitality ;
	pshl_tbl_set( ew, ew->atck_level + 1 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	shell_char_set( ew, tbl, ew->atck_level + 12 ) ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->timer0 = time_tbl[ew->atck_level] ;
	ew->timer1 = 0 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	fire3_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Held at him while his move lasts and its time is	*/
/*			not up; a pause between its hits					*/
/*--------------------------------------------------------------*/
static void fire3_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	fire3_pos( ew, w ) ;
	if( pshl_hit_stop_ck( ew ) ) return ;
	shell_char_move( ew ) ;
	if( w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 != 8 ){
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
		ew->disp_flag = 0 ;
		return ;
	}
	if( w->damage_flag ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->be_flag = 2 ;
		ew->timer1 = 1 ;
		ew->disp_flag = 0 ;
		return ;
	}
	if( ew->timer0 -- == 0 ){
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
		ew->timer1 = 1 ;
		return ;
	}
	if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->timer2 = 8 ;
		}
		else if( -- ew->timer2 == 0 ){
			ew->be_flag = 1 ;
			ew->routine_1 = 0 ;
			ew->routine_2 = 0 ;
			pshl_tbl_set( ew, ew->atck_level + 1 ) ;
		}
	}
}

/*==============================================================*/
static void type04_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		fire4_init,
		fire4_move,
		pshl05_die,
		pshl05_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
static void fire4_init( PLAYER_WORK *ew )
{
	static const Uint8 time_tbl[4] = { 30, 60, 90, 0 } ;
	static const Uint8 vital_tbl[4] = { 2, 3, 4, 0 } ;
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->vitality = vital_tbl[ew->atck_level] ;
	ew->vital_old = ew->vitality ;
	pshl_tbl_set( ew, ew->atck_level + 1 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	shell_char_set( ew, tbl, ew->atck_level + 16 ) ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->timer0 = time_tbl[ew->atck_level] ;
	ew->timer1 = 0 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	fire4_move( ew ) ;
}

/*--------------------------------------------------------------*/
static void fire4_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	fire4_pos( ew, w ) ;
	if( pshl_hit_stop_ck( ew ) ) return ;
	shell_char_move( ew ) ;
	if( w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 != 8 ){
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
		ew->disp_flag = 0 ;
		return ;
	}
	if( w->damage_flag ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->be_flag = 2 ;
		ew->timer1 = 1 ;
		ew->disp_flag = 0 ;
		return ;
	}
	if( ew->timer0 -- == 0 ){
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
		ew->timer1 = 1 ;
		return ;
	}
	if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->timer2 = 8 ;
		}
		else if( -- ew->timer2 == 0 ){
			ew->be_flag = 1 ;
			ew->routine_1 = 0 ;
			ew->routine_2 = 0 ;
			pshl_tbl_set( ew, ew->atck_level + 1 ) ;
		}
	}
}

/*==============================================================*/
static void type05_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		fire5_init,
		fire5_move,
		pshl05_die,
		pshl05_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
static void fire5_init( PLAYER_WORK *ew )
{
	static const Uint8 time_tbl[4] = { 30, 60, 90, 0 } ;
	static const Uint8 vital_tbl[4] = { 2, 3, 4, 0 } ;
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->vitality = vital_tbl[ew->atck_level] ;
	ew->vital_old = ew->vitality ;
	pshl_tbl_set( ew, ew->atck_level + 1 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	shell_char_set( ew, tbl, ew->atck_level + 20 ) ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->timer0 = time_tbl[ew->atck_level] ;
	ew->timer1 = 0 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	fire5_move( ew ) ;
}

/*--------------------------------------------------------------*/
static void fire5_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	fire5_pos( ew, w ) ;
	if( pshl_hit_stop_ck( ew ) ) return ;
	shell_char_move( ew ) ;
	if( w->damage_flag == 0 ){
		if( ew->routine_1 ){
			if( ew->routine_2 == 0 ){
				ew->routine_2 ++ ;
				ew->timer2 = 8 ;
			}
			else if( -- ew->timer2 == 0 ){
				ew->be_flag = 1 ;
				ew->routine_1 = 0 ;
				ew->routine_2 = 0 ;
				pshl_tbl_set( ew, ew->atck_level + 1 ) ;
			}
			return ;
		}
		if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 8 ) goto time ;
	}
	ew->routine_0 ++ ;
	ew->be_flag = 2 ;
	ew->disp_flag = 0 ;
	return ;
time :
	if( ew->timer0 -- == 0 ){
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
		ew->timer1 = 1 ;
	}
}

/*==============================================================*/
/*			Its hit, or its end, by step						*/
/*==============================================================*/
static void pshl05_die( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl05_die_int,
		pshl05_die_mov
	} ;

	tbl[ew->routine_3]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst, by type and	*/
/*			whether its time ran out							*/
/*--------------------------------------------------------------*/
static void pshl05_die_int( PLAYER_WORK *ew )
{
	static Uint8 char_tbl[6 * 2] = { 24, 3, 7, 7, 11, 11, 15, 15, 19, 19, 23, 23 } ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_3 ++ ;
	if( ew->refrect_flag ){
		em->shot_out_cnt -- ;
		if( em->shot_w == ew ) em->shot_w = 0 ;
	}
	else {
		w->shot_out_cnt -- ;
		w->shot_w = 0 ;
	}
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	shell_char_set( ew, tbl, char_tbl[ew->type * 2 + ew->timer1] ) ;
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void pshl05_die_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		if( ew == w->ef_w ) w->ef_w = 0 ;
	}
	shell_char_move( ew ) ;
}

/*==============================================================*/
/*			The Yoga Flame's hit								*/
/*==============================================================*/
static void fire1_hit( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type01_die_int,
		pshl05_die_mov
	} ;

	tbl[ew->routine_3]( ew ) ;
}

/*--------------------------------------------------------------*/
static void type01_die_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_3 ++ ;
	if( ew->refrect_flag ){
		em->shot_out_cnt -- ;
		if( em->shot_w == ew ) em->shot_w = 0 ;
	}
	else {
		w->shot_out_cnt -- ;
		w->shot_w = 0 ;
	}
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	shell_char_set( ew, tbl, 7 ) ;
}

/*--------------------------------------------------------------*/
static void pshl05_ers( PLAYER_WORK *ew )
{
	ew->disp_flag = 0 ;
	Push_hitck( ew ) ;
}

/*==============================================================*/
/*			Each held shot's place at him						*/
/*==============================================================*/
static void fire1_pos( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( w->rl_flag == 0 ) ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 112.0f * w->scale.x ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 112.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 54.0f * w->scale.y ) ;
}

static void fire2_pos( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( w->rl_flag == 0 ) ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 82.0f * w->scale.x ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 82.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 115.0f * w->scale.y ) ;
}

static void fire3_pos( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( w->rl_flag == 0 ) ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 64.0f * w->scale.x ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 64.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
}

static void fire4_pos( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( w->rl_flag == 0 ) ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 82.0f * w->scale.x ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 82.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 115.0f * w->scale.y ) ;
}

static void fire5_pos( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( w->rl_flag == 0 ) ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 124.0f * w->scale.x ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 124.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 54.0f * w->scale.y ) ;
}
