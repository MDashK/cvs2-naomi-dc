/* Benimaru's shots: special move 0's (0), special move 1's upward (1) and super combos 3's and
   4's (2 and 3), each held at his hands (pls1b_pos_set) while his move goes on, a pause between its
   hits. His unk_14 holds the one that is out. */
#include "player.h"
#include "ef_char.h"
#include "pl1b_def.h"

static void pshl1b_00_move( PLAYER_WORK *ew ) ;
static void pshl1b_00_int( PLAYER_WORK *ew ) ;
static void pshl1b_00_mov( PLAYER_WORK *ew ) ;
static void pshl1b_01_move( PLAYER_WORK *ew ) ;
static void pshl1b_01_int( PLAYER_WORK *ew ) ;
static void pshl1b_01_mov( PLAYER_WORK *ew ) ;
static void pshl1b_02_move( PLAYER_WORK *ew ) ;
static void pshl1b_02_int( PLAYER_WORK *ew ) ;
static void pshl1b_02_mov( PLAYER_WORK *ew ) ;
static void pshl1b_00_die( PLAYER_WORK *ew ) ;
static void pshl1b_00_die0( PLAYER_WORK *ew ) ;
static void pshl1b_00_die1( PLAYER_WORK *ew ) ;
static void pshl1b_00_ers( PLAYER_WORK *ew ) ;
static void pls1b_pos_set( PLAYER_WORK *ew ) ;

static const Sint32 spd_tbl[3] = { 0x30000, 0x40000, 0x50000 } ;

/****************************************************************/
/*			A shot of Benimaru's set, by the move				*/
/****************************************************************/
PLAYER_WORK *pshl1b_set( PLAYER_WORK *w, Uint8 no )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl1b_02_move,
		pshl1b_00_move,
		pshl1b_01_move,
		pshl1b_01_move,
		pshl1b_02_move
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( 0, W_SHOT, 0 ) ) ){
		ew->work_func = tbl[no] ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->type = no ;
		ew->atck_level = w->atck_level ;
		ew->dm_rate = w->dm_rate ;
		ew->master_id = w->master_id ;
		ew->orig_combo_timer = w->orig_combo_timer ;
		ew->be_flag = 1 ;
		ew->prio = 2 ;
		w->ef_w = ew ;
		w->shot_out_cnt ++ ;
	}
	w->shot_w = ew ;
	return ew ;
}

/*==============================================================*/
/*			Special move 1's shot, by step; gone once his work	*/
/*			is another fighter's								*/
/*==============================================================*/
static void pshl1b_00_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl1b_00_int,
		pshl1b_00_mov,
		pshl1b_00_die,
		pshl1b_00_ers
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At his hands, its speed and time by strength		*/
/*--------------------------------------------------------------*/
static void pshl1b_00_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	pshl_tbl_set( ew, 9 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	if( !ew->type ) shell_char_set( ew, tbl, ew->atck_level + 3 ) ;
	else shell_char_set( ew, tbl, ew->atck_level + 6 ) ;
	ew->rate_x = w->rl_flag ? spd_tbl[ew->atck_level] : -spd_tbl[ew->atck_level] ;
	ew->rate_y = 0 ;
	pls1b_pos_set( ew ) ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->timer0 = ew->atck_level * 2 + 10 ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/*--------------------------------------------------------------*/
/*			At his hands while his move (special 7) goes on and	*/
/*			its frame says so (his cg_type -1); a pause between	*/
/*			its hits											*/
/*--------------------------------------------------------------*/
static void pshl1b_00_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->timer2 = 2 ;
			shell_char_move( ew ) ;
			return ;
		}
		else {
			if( -- ew->timer2 == 0 ){
				ew->be_flag = 1 ;
				ew->routine_0 = 1 ;
				ew->routine_1 = 0 ;
				ew->routine_2 = 0 ;
				ew->routine_3 = 0 ;
				pshl_tbl_set( ew, 9 ) ;
				return ;
			}
			else return ;
		}
	}
	else {
		if( w->damage_flag ){
			ew->routine_0 ++ ;
			ew->routine_1 = 0 ;
			ew->routine_2 = 0 ;
			ew->routine_3 = 0 ;
			ew->disp_flag = 0 ;
			ew->be_flag = 2 ;
		}
		else if( -- ew->timer0 <= 0 || w->routine_2 != 7 || w->cg_type != -1 ){
			ew->routine_0 ++ ;
			ew->routine_1 = 0 ;
			ew->routine_2 = 0 ;
			ew->routine_3 = 0 ;
		}
		pls1b_pos_set( ew ) ;
	}
	shell_char_move( ew ) ;
}

/*==============================================================*/
/*			A super combo's shot, by step						*/
/*==============================================================*/
static void pshl1b_01_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl1b_01_int,
		pshl1b_01_mov,
		pshl1b_00_die,
		pshl1b_00_ers
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At his hands, its vitality and speed by strength	*/
/*--------------------------------------------------------------*/
static void pshl1b_01_int( PLAYER_WORK *ew )
{
	static const Sint32 vit_tbl[3] = { 4, 6, 9 } ;
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->vitality = vit_tbl[ew->atck_level] ;
	ew->vital_old = ew->vitality ;
	if( ew->type == 2 ) pshl_tbl_set( ew, ew->atck_level ) ;
	else pshl_tbl_set( ew, ew->atck_level + 3 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	shell_char_set( ew, tbl, w->atck_level ) ;
	ew->rate_x = w->rl_flag ? spd_tbl[ew->atck_level] : -spd_tbl[ew->atck_level] ;
	ew->rate_y = 0 ;
	pls1b_pos_set( ew ) ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->timer0 = 60 ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/*--------------------------------------------------------------*/
/*			At his hands while his move (special 8, 3 or 4)		*/
/*			goes on and its frame says so; a pause between its	*/
/*			hits												*/
/*--------------------------------------------------------------*/
static void pshl1b_01_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	pls1b_pos_set( ew ) ;
	if( w->damage_flag ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
		ew->disp_flag = 0 ;
		ew->be_flag = 2 ;
	}
	else if( -- ew->timer0 <= 0 || w->routine_2 != 8 || ( w->pl_sp_kind != 3 && w->pl_sp_kind != 4 ) || w->cg_type != -1 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	else if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->timer2 = 2 ;
			shell_char_move( ew ) ;
			return ;
		}
		else {
			if( -- ew->timer2 == 0 ){
				ew->be_flag = 1 ;
				ew->routine_0 = 1 ;
				ew->routine_1 = 0 ;
				ew->routine_2 = 0 ;
				ew->routine_3 = 0 ;
				if( ew->type == 2 ) pshl_tbl_set( ew, ew->atck_level ) ;
				else pshl_tbl_set( ew, ew->atck_level + 3 ) ;
			}
			return ;
		}
	}
	shell_char_move( ew ) ;
}

/*==============================================================*/
/*			Special move 0's shot, by step						*/
/*==============================================================*/
static void pshl1b_02_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl1b_02_int,
		pshl1b_02_mov,
		pshl1b_00_die,
		pshl1b_00_ers
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At his hands, its vitality, box, speed and time by	*/
/*			strength											*/
/*--------------------------------------------------------------*/
static void pshl1b_02_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->vitality = ew->atck_level ;
	ew->vital_old = ew->vitality ;
	pshl_tbl_set( ew, ew->atck_level + 6 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	shell_char_set( ew, tbl, ew->atck_level + 3 ) ;
	ew->rate_x = w->rl_flag ? spd_tbl[ew->atck_level] : -spd_tbl[ew->atck_level] ;
	ew->rate_y = 0 ;
	pls1b_pos_set( ew ) ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->timer0 = ew->atck_level * 2 + 10 ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/*--------------------------------------------------------------*/
/*			At his hands while his move (special 7) goes on and	*/
/*			its frame says so; a pause between its hits			*/
/*--------------------------------------------------------------*/
static void pshl1b_02_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->timer2 = 4 ;
			shell_char_move( ew ) ;
		}
		else {
			if( -- ew->timer2 == 0 ){
				ew->be_flag = 1 ;
				ew->routine_0 = 1 ;
				ew->routine_1 = 0 ;
				ew->routine_2 = 0 ;
				ew->routine_3 = 0 ;
				pshl_tbl_set( ew, ew->atck_level + 6 ) ;
			}
		}
		return ;
	}
	if( w->damage_flag ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
		ew->disp_flag = 0 ;
		ew->be_flag = 2 ;
		return ;
	}
	if( -- ew->timer0 <= 0 || w->routine_2 != 7 || w->cg_type != -1 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	shell_char_move( ew ) ;
	pls1b_pos_set( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit, by step									*/
/*--------------------------------------------------------------*/
static void pshl1b_00_die( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pshl1b_00_die0,
		pshl1b_00_die1
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst				*/
/*--------------------------------------------------------------*/
static void pshl1b_00_die0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_1 ++ ;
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
	if( ew->type == 2 || ew->type == 3 ) shell_char_set( ew, tbl, 9 ) ;
	else shell_char_set( ew, tbl, 10 ) ;
	if( ew == w->ef_w ) w->ef_w = 0 ;
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void pshl1b_00_die1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
static void pshl1b_00_ers( PLAYER_WORK *ew )
{
	ew->hit_end_flag = 0 ;
	Push_hitck( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At his hands, by the move							*/
/*--------------------------------------------------------------*/
static void pls1b_pos_set( PLAYER_WORK *ew )
{
	static const Sint16 pos_tbl[10] = {
		98, 78,
		62, 111,
		98, 78,
		62, 111,
		98, 78
	} ;
	PLAYER_WORK *w = ew->master_w ;

	ew->xyz = w->xyz ;
	ew->xyz.x.w.h += w->rl_flag ? ( Sint16 )( pos_tbl[ew->type * 2] * w->scale.x ) : -( Sint16 )( pos_tbl[ew->type * 2] * w->scale.x ) ;
	ew->xyz.y.w.h += ( Sint16 )( pos_tbl[ew->type * 2 + 1] * w->scale.y ) ;
}
