/* Todoh's waves: the Kuuga (0), upward (1), in the air (2) and the super combo's (3), each set
   as pieces by number, laid out from him. */
#include "player.h"
#include "ef_char.h"

static void pshl28_move( PLAYER_WORK *ew ) ;
static void pshl28_00_move( PLAYER_WORK *ew ) ;
static void pshl28_00_int( PLAYER_WORK *ew ) ;
static void pshl28_01_move( PLAYER_WORK *ew ) ;
static void pshl28_01_int( PLAYER_WORK *ew ) ;
static void pshl28_02_move( PLAYER_WORK *ew ) ;
static void pshl28_02_int( PLAYER_WORK *ew ) ;
static void pshl28_00_mov( PLAYER_WORK *ew ) ;
static void pshl28_00_die( PLAYER_WORK *ew ) ;
static void pshl28_00_die0( PLAYER_WORK *ew ) ;
static void pshl28_00_die1( PLAYER_WORK *ew ) ;
static void pshl28_03_move( PLAYER_WORK *ew ) ;
static void pshl28_03_int( PLAYER_WORK *ew ) ;
static void pshl28_03_mov( PLAYER_WORK *ew ) ;
static void pshl28_03_die( PLAYER_WORK *ew ) ;
static void pshl28_03_die0( PLAYER_WORK *ew ) ;
static void pshl28_03_die1( PLAYER_WORK *ew ) ;
static void pshl28_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A piece of one of Todoh's waves set, by its type	*/
/*			and number; the last set is his shot_w				*/
/****************************************************************/
PLAYER_WORK *pshl28_set( PLAYER_WORK *w, Uint8 type, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( 0, W_SHOT, 0 ) ) ){
		ew->work_func = pshl28_move ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->type = type ;
		ew->sub_type = no ;
		ew->atck_level = w->atck_level ;
		ew->dm_rate = w->dm_rate ;
		ew->master_id = w->master_id ;
		ew->orig_combo_timer = w->orig_combo_timer ;
		ew->be_flag = 1 ;
		ew->prio = w->prio ;
		w->shot_out_cnt ++ ;
	}
	w->shot_w = ew ;
	return ew ;
}

/*==============================================================*/
/*			A piece, by its type								*/
/*==============================================================*/
static void pshl28_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl28_00_move,
		pshl28_01_move,
		pshl28_02_move,
		pshl28_03_move
	} ;

	tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			The Kuuga, by step; gone once his work is another	*/
/*			fighter's											*/
/*==============================================================*/
static void pshl28_00_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl28_00_int,
		pshl28_00_mov,
		pshl28_00_die,
		pshl28_ers
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ){
		Push_hitck( ew ) ;
		return ;
	}
	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its pieces one behind another before him, by his	*/
/*			strength											*/
/*--------------------------------------------------------------*/
static void pshl28_00_int( PLAYER_WORK *ew )
{
	static Sint16 x_tbl[3] = { 8, -16, -40 } ;
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->vitality = 0 ;
	ew->vital_old = ew->vitality ;
	pshl_tbl_set( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	shell_char_set( ew, tbl, ew->atck_level * 3 + ew->sub_type ) ;
	ew->xyz = w->xyz ;
	if( w->rl_flag == 0 ) ew->xyz.x.w.h -= ( Sint16 )( w->scale.x * ew->sub_type * 16.0f - x_tbl[ew->atck_level] * w->scale.x ) ;
	else ew->xyz.x.w.h += ( Sint16 )( w->scale.x * ew->sub_type * 16.0f - x_tbl[ew->atck_level] * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h - ( Sint16 )( w->scale.y * ew->sub_type * 8.0f ) ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale.x = ew->scale.y = ew->scale.z = 1.0f ;
	switch( ew->sub_type ){
	case 0 :
		ew->sub_prio = -3 ;
		break ;
	case 1 :
		ew->sub_prio = -2 ;
		break ;
	case 2 :
		ew->sub_prio = -1 ;
		break ;
	}
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/*==============================================================*/
/*			The wave upward, by step							*/
/*==============================================================*/
static void pshl28_01_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl28_01_int,
		pshl28_00_mov,
		pshl28_00_die,
		pshl28_ers
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ){
		Push_hitck( ew ) ;
		return ;
	}
	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its pieces one over another before him				*/
/*--------------------------------------------------------------*/
static void pshl28_01_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;
	Sint16 x, y ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->vitality = 0 ;
	ew->vital_old = ew->vitality ;
	pshl_tbl_set( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	shell_char_set( ew, tbl, ew->atck_level + 9 ) ;
	switch( ew->sub_type ){
	case 0 :
		x = 13 ;
		y = 110 ;
		break ;
	case 1 :
		x = 29 ;
		y = 106 ;
		break ;
	case 2 :
		x = 45 ;
		y = 102 ;
		break ;
	}
	if( !w->rl_flag ) ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( x * w->scale.x ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( x * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( y * w->scale.y ) ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale.x = ew->scale.y = ew->scale.z = 1.0f ;
	ew->scale.x = ew->scale.y = 0.75f ;
	ew->sub_prio = -1 ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	ew->cg_ctr += ew->atck_level + ew->sub_type ;
}

/*==============================================================*/
/*			The wave in the air, by step						*/
/*==============================================================*/
static void pshl28_02_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl28_02_int,
		pshl28_00_mov,
		pshl28_00_die,
		pshl28_ers
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ){
		Push_hitck( ew ) ;
		return ;
	}
	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its pieces before him and over him, by his strength	*/
/*--------------------------------------------------------------*/
static void pshl28_02_int( PLAYER_WORK *ew )
{
	static Sint16 x_tbl[3] = { 32, 56, 80 } ;
	static Sint16 y_tbl[3] = { 40, 48, 56 } ;
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;
	Sint16 x, y ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->vitality = 0 ;
	ew->vital_old = ew->vitality ;
	pshl_tbl_set( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	shell_char_set( ew, tbl, ew->atck_level + 12 ) ;
	x = x_tbl[ew->atck_level] ;
	y = y_tbl[ew->atck_level] ;
	switch( ew->sub_type ){
	case 0 :
		break ;
	case 1 :
		x += 16 ;
		y -= 8 ;
		break ;
	case 2 :
		x += 32 ;
		y -= 16 ;
		break ;
	}
	ew->xyz = w->xyz ;
	if( !w->rl_flag ) ew->xyz.x.w.h -= ( Sint16 )( x * w->scale.x ) ;
	else ew->xyz.x.w.h += ( Sint16 )( x * w->scale.x ) ;
	ew->xyz.y.w.h += ( Sint16 )( y * w->scale.y ) ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale.x = ew->scale.y = ew->scale.z = 1.0f ;
	ew->sub_prio = -1 ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	ew->cg_ctr += ew->sub_type ;
}

/*--------------------------------------------------------------*/
/*			Its animation, gone at its end or off the screen;	*/
/*			after a hit (routine_1) set out again two frames	*/
/*			later												*/
/*--------------------------------------------------------------*/
static void pshl28_00_mov( PLAYER_WORK *ew )
{
	if( pshl_hit_stop_ck( ew ) ) return ;
	if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->timer2 = 2 ;
		}
		else if( -- ew->timer2 == 0 ){
			ew->be_flag = 1 ;
			ew->routine_0 = 1 ;
			ew->routine_1 = 0 ;
			ew->routine_2 = 0 ;
			ew->routine_3 = 0 ;
			pshl_tbl_set( ew, ew->type ) ;
			return ;
		}
		else return ;
	}
	else if( !screen_lr_ck( ew ) ){
		ew->disp_flag = 0 ;
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	else if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	shell_char_move( ew ) ;
}

/*==============================================================*/
/*			Its hit, by step									*/
/*==============================================================*/
static void pshl28_00_die( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl28_00_die0,
		pshl28_00_die1
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			No longer out										*/
/*--------------------------------------------------------------*/
static void pshl28_00_die0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	ew->routine_1 ++ ;
	if( ew->refrect_flag ){
		em->shot_out_cnt -- ;
		if( em->shot_w == ew ) em->shot_w = 0 ;
	}
	else {
		w->shot_out_cnt -- ;
		w->shot_w = 0 ;
	}
}

/*--------------------------------------------------------------*/
/*			Its animation, till it ends							*/
/*--------------------------------------------------------------*/
static void pshl28_00_die1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	shell_char_move( ew ) ;
}

/*==============================================================*/
/*			The super combo's wave, by step						*/
/*==============================================================*/
static void pshl28_03_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl28_03_int,
		pshl28_03_mov,
		pshl28_03_die,
		pshl28_ers
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ){
		Push_hitck( ew ) ;
		return ;
	}
	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its six pieces on the floor before him, 32 apart,	*/
/*			each set out his strength plus one times			*/
/*--------------------------------------------------------------*/
static void pshl28_03_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;
	Sint16 x ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->shot_keep_flag = 1 ;
	ew->vitality = 0 ;
	ew->vital_old = ew->vitality ;
	pshl_tbl_set( ew, ( ew->sub_type & 1 ) + 1 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	shell_char_set( ew, tbl, ew->atck_level + 15 ) ;
	switch( ew->sub_type ){
	case 0 :
		x = 96 ;
		break ;
	case 1 :
		x = 128 ;
		break ;
	case 2 :
		x = 160 ;
		break ;
	case 3 :
		x = 192 ;
		break ;
	case 4 :
		x = 224 ;
		break ;
	case 5 :
		x = 256 ;
		break ;
	}
	if( !w->rl_flag ) ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( x * w->scale.x ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( x * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale.x = ew->scale.y = ew->scale.z = 1.0f ;
	ew->prio = 2 ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->timer0 = ew->atck_level + 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 64 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	ew->cg_ctr += ew->sub_type * 6 + 1 ;
}

/*--------------------------------------------------------------*/
/*			On his floor; at its animation's end set again 192	*/
/*			further on, till timer0 runs out					*/
/*--------------------------------------------------------------*/
static void pshl28_03_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->timer2 = 2 ;
			shell_char_move( ew ) ;
		}
		else if( -- ew->timer2 == 0 ){
			ew->be_flag = 1 ;
			ew->routine_0 = 1 ;
			ew->routine_1 = 0 ;
			ew->routine_2 = 0 ;
			ew->routine_3 = 0 ;
			pshl_tbl_set( ew, ew->type ) ;
		}
		return ;
	}
	if( !screen_lr_ck( ew ) ){
		ew->disp_flag = 0 ;
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	else if( ew->cg_end_flag < 0 ){
		if( -- ew->timer0 == 0 ){
			ew->routine_0 ++ ;
			ew->routine_1 = 0 ;
			ew->routine_2 = 0 ;
			ew->routine_3 = 0 ;
		}
		else {
			hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
			tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
			shell_char_set( ew, tbl, ew->atck_level + 15 ) ;
			ew->be_flag = 1 ;
			ew->hit_end_flag = 0 ;
			if( ew->rl_flag ) ew->xyz.x.w.h += 192 ;
			else ew->xyz.x.w.h -= 192 ;
		}
	}
	shell_char_move( ew ) ;
	ew->xyz.y.w.h = w->ground_y ;
}

/*==============================================================*/
/*			Its hit, by step									*/
/*==============================================================*/
static void pshl28_03_die( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl28_03_die0,
		pshl28_03_die1
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			No longer out										*/
/*--------------------------------------------------------------*/
static void pshl28_03_die0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	ew->routine_1 ++ ;
	if( ew->refrect_flag ){
		em->shot_out_cnt -- ;
		if( em->shot_w == ew ) em->shot_w = 0 ;
	}
	else {
		w->shot_out_cnt -- ;
		w->shot_w = 0 ;
	}
}

/*--------------------------------------------------------------*/
/*			Its animation, till it ends							*/
/*--------------------------------------------------------------*/
static void pshl28_03_die1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
static void pshl28_ers( PLAYER_WORK *ew )
{
	Push_hitck( ew ) ;
}
