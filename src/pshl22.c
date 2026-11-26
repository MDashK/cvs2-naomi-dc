/* Joe Higashi's tornados: the Hurricane Upper's (0, 7) and his second super combo's (8, 9), the
   Screw Upper's, first held at him (1 to 3) and then thrown (4 to 6, with a vitality), and a great
   one held at him (11, 12); each with effects of its own (pls22_set2). */
#include "player.h"
#include "ef_char.h"

static void pshl22_00_move( PLAYER_WORK *ew ) ;
static void pshl22_00_int( PLAYER_WORK *ew ) ;
static void pshl22_00_mov( PLAYER_WORK *ew ) ;
static void pshl22_01_move( PLAYER_WORK *ew ) ;
static void pshl22_01_int( PLAYER_WORK *ew ) ;
static void pshl22_01_mov( PLAYER_WORK *ew ) ;
static void pshl22_02_move( PLAYER_WORK *ew ) ;
static void pshl22_02_int( PLAYER_WORK *ew ) ;
static void pshl22_02_mov( PLAYER_WORK *ew ) ;
static void pshl22_03_move( PLAYER_WORK *ew ) ;
static void pshl22_03_int( PLAYER_WORK *ew ) ;
static void pshl22_03_mov( PLAYER_WORK *ew ) ;
static void pshl22_00_die( PLAYER_WORK *ew ) ;
static void pshl22_00_die0( PLAYER_WORK *ew ) ;
static void pshl22_00_die1( PLAYER_WORK *ew ) ;
static void pshl22_00_ers( PLAYER_WORK *ew ) ;
static void joe_char_set( PLAYER_WORK *ew, Uint32 no ) ;
static void joe_init( PLAYER_WORK *ew, PLAYER_WORK *w ) ;

/****************************************************************/
/*			A tornado of Joe's set, by the move					*/
/****************************************************************/
PLAYER_WORK *pshl22_set( PLAYER_WORK *w, Uint8 type )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl22_00_move,
		pshl22_01_move,
		pshl22_01_move,
		pshl22_01_move,
		pshl22_02_move,
		pshl22_02_move,
		pshl22_02_move,
		pshl22_00_move,
		pshl22_00_move,
		pshl22_00_move,
		pshl22_00_move,
		pshl22_03_move,
		pshl22_03_move
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( 0, W_SHOT, 0 ) ) ){
		ew->be_flag = 1 ;
		ew->work_func = tbl[type] ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->type = type ;
		ew->atck_level = w->atck_level ;
		ew->master_id = w->master_id ;
		ew->dm_rate = w->dm_rate ;
		ew->orig_combo_timer = w->orig_combo_timer ;
		ew->prio = 2 ;
		ew->sub_prio = w->sub_prio - 1 ;
	}
	w->shot_w = ew ;
	return ew ;
}

/*==============================================================*/
/*			The Hurricane Upper's tornado, by step; gone once	*/
/*			his work is another fighter's						*/
/*==============================================================*/
static void pshl22_00_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl22_00_int,
		pshl22_00_mov,
		pshl22_00_die,
		pshl22_00_ers
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before him, its picture, speed and time by the move	*/
/*			and strength										*/
/*--------------------------------------------------------------*/
static void pshl22_00_int( PLAYER_WORK *ew )
{
	static const Sint32 spd_tbl[3] = { 0x30000, 0x40000, 0x50000 } ;
	static Sint16 time_tbl[3] = { 32, 32, 240 } ;
	PLAYER_WORK *w = ew->master_w ;
	Uint32 no ;

	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	ew->pl_adrs = w->pl_adrs ;
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
	ew->repel_ok = 1 ;
	ew->vitality = ew->vital_old = 0 ;
	pshl_tbl_set( ew, 0 ) ;
	switch( ew->type ){
	case 0 :
	case 7 :
		if( w->atck_level != 2 ) no = ew->atck_level ;
		else no = 9 ;
		break ;
	case 8 :
	case 9 :
		no = ew->atck_level + 11 ;
		break ;
	default :
		no = 0 ;
		break ;
	}
	joe_char_set( ew, no ) ;
	ew->rate_x = spd_tbl[ew->atck_level] ;
	ew->timer0 = time_tbl[ew->atck_level] ;
	ew->rl_flag = w->rl_flag ;
	if( ew->rl_flag == 0 ) ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 64.0f * w->scale.x ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 64.0f * w->scale.x ) ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	joe_init( ew, w ) ;
	pls22_set2( ew, 0 ) ;
	pls22_set2( ew, 2 ) ;
}

/*--------------------------------------------------------------*/
/*			Across till it leaves the screen or its time ends	*/
/*--------------------------------------------------------------*/
static void pshl22_00_mov( PLAYER_WORK *ew )
{
	if( pshl_hit_stop_ck( ew ) ) return ;
	if( !screen_lr_ck( ew ) ){
		ew->disp_flag = 0 ;
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	else if( ew->timer0 -- <= 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	shell_char_move( ew ) ;
	ew->xyz.x.l += ew->rate_x ;
}

/*==============================================================*/
/*			The Screw Upper's first tornado, by step			*/
/*==============================================================*/
static void pshl22_01_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl22_01_int,
		pshl22_01_mov,
		pshl22_00_die,
		pshl22_00_ers
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before him for 20 frames, its box and picture by	*/
/*			strength											*/
/*--------------------------------------------------------------*/
static void pshl22_01_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	ew->pl_adrs = w->pl_adrs ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->vitality = ew->vital_old = 0 ;
	pshl_tbl_set( ew, ew->atck_level + 1 ) ;
	joe_char_set( ew, ew->atck_level + 3 ) ;
	ew->rate_x = 0 ;
	ew->rl_flag = w->rl_flag ;
	if( ew->rl_flag == 0 ) ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 80.0f * w->scale.x ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 80.0f * w->scale.x ) ;
	ew->timer0 = 20 ;
	joe_init( ew, w ) ;
	pls22_set2( ew, 0 ) ;
	pls22_set2( ew, 2 ) ;
}

/*--------------------------------------------------------------*/
/*			Held till its time ends								*/
/*--------------------------------------------------------------*/
static void pshl22_01_mov( PLAYER_WORK *ew )
{
	if( pshl_hit_stop_ck( ew ) ) return ;
	if( !screen_lr_ck( ew ) ){
		ew->disp_flag = 0 ;
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	else if( ew->timer0 -- <= 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	shell_char_move( ew ) ;
}

/*==============================================================*/
/*			The Screw Upper's second tornado, by step			*/
/*==============================================================*/
static void pshl22_02_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl22_02_int,
		pshl22_02_mov,
		pshl22_00_die,
		pshl22_00_ers
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Further before him, its vitality, box, picture and	*/
/*			speed by strength									*/
/*--------------------------------------------------------------*/
static void pshl22_02_int( PLAYER_WORK *ew )
{
	static const Sint32 spd_tbl[3] = { 0, 0x14000, 0x30000 } ;
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	ew->pl_adrs = w->pl_adrs ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->vitality = ew->vital_old = w->atck_level + 2 ;
	pshl_tbl_set( ew, ew->atck_level + 4 ) ;
	joe_char_set( ew, ew->atck_level + 6 ) ;
	ew->rate_x = spd_tbl[ew->atck_level] ;
	ew->rl_flag = w->rl_flag ;
	if( w->rl_flag == 0 ) ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 96.0f * w->scale.x ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 96.0f * w->scale.x ) ;
	ew->timer0 = 60 ;
	joe_init( ew, w ) ;
	pls22_set2( ew, 1 ) ;
}

/*--------------------------------------------------------------*/
/*			Across, a pause between its hits					*/
/*--------------------------------------------------------------*/
static void pshl22_02_mov( PLAYER_WORK *ew )
{
	if( pshl_hit_stop_ck( ew ) ) return ;
	if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->timer2 = 3 ;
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
	else if( ew->timer0 -- <= 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	shell_char_move( ew ) ;
	ew->xyz.x.l += ew->rate_x ;
}

/*==============================================================*/
/*			The great tornado, by step							*/
/*==============================================================*/
static void pshl22_03_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl22_03_int,
		pshl22_03_mov,
		pshl22_00_die,
		pshl22_00_ers
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At him, drawn as he is								*/
/*--------------------------------------------------------------*/
static void pshl22_03_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	ew->pl_adrs = w->pl_adrs ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->vitality = ew->vital_old = 11 ;
	pshl_tbl_set( ew, 7 ) ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz = w->xyz ;
	ew->xyz.x.w.h += ( w->rl_flag == 0 ) ? -1 : 1 ;
	ew->rate_x = 0 ;
	ew->timer0 = 60 ;
	joe_init( ew, w ) ;
	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio ;
	joe_char_set( ew, 14 ) ;
	pls22_set2( ew, 5 ) ;
	pls22_set2( ew, 6 ) ;
}

/*--------------------------------------------------------------*/
/*			Held till its time ends or he is hit; a pause		*/
/*			between its hits									*/
/*--------------------------------------------------------------*/
static void pshl22_03_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	if( w->damage_flag ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
		return ;
	}
	if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->timer2 = 4 ;
			shell_char_move( ew ) ;
		}
		else if( -- ew->timer2 == 0 ){
			ew->be_flag = 1 ;
			ew->routine_0 = 1 ;
			ew->routine_1 = 0 ;
			ew->routine_2 = 0 ;
			ew->routine_3 = 0 ;
			pshl_tbl_set( ew, 7 ) ;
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
	else if( ew->timer0 -- <= 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit, by step									*/
/*--------------------------------------------------------------*/
static void pshl22_00_die( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl22_00_die0,
		pshl22_00_die1
	} ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its tornado no longer out, and its burst			*/
/*--------------------------------------------------------------*/
static void pshl22_00_die0( PLAYER_WORK *ew )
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
	joe_char_set( ew, 10 ) ;
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void pshl22_00_die1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
static void pshl22_00_ers( PLAYER_WORK *ew )
{
	Push_hitck( ew ) ;
}

/*--------------------------------------------------------------*/
/*			A picture of his effects'							*/
/*--------------------------------------------------------------*/
static void joe_char_set( PLAYER_WORK *ew, Uint32 no )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	shell_char_set( ew, tbl, no ) ;
}

/*--------------------------------------------------------------*/
/*			The rest of a tornado's start: at his height, its	*/
/*			speed by his facing, drawn as he is					*/
/*--------------------------------------------------------------*/
static void joe_init( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ew->xyz.y.w.h = w->xyz.y.w.h ;
	ew->rate_y = 0 ;
	if( ew->rl_flag == 0 ) ew->rate_x = -ew->rate_x ;
	ew->disp_flag = 1 ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}
