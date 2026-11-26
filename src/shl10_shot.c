/* M. Bison's Psycho Shot: a shot held on him while his move's frame lasts. */
#include "player.h"
#include "ef_char.h"

static void pshl0a_move( PLAYER_WORK *ew ) ;
static void psycho_init( PLAYER_WORK *ew ) ;
static void psycho_move( PLAYER_WORK *ew ) ;
static void psycho_end( PLAYER_WORK *ew ) ;
static void psycho_free( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			The Psycho Shot's shot set							*/
/****************************************************************/
PLAYER_WORK *pshl0a_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( 0, W_SHOT, 0 ) ) ){
		ew->work_func = pshl0a_move ;
		ew->type = 0 ;
		ew->sub_type = 0 ;
		ew->atck_level = w->atck_level ;
		ew->spr_x1_flag = 0 ;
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
/*			Each frame; gone once his work is another fighter's	*/
/*==============================================================*/
static void pshl0a_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		psycho_init,
		psycho_move,
		psycho_end,
		psycho_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its boxes and its picture		*/
/*--------------------------------------------------------------*/
static void psycho_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->vitality = ew->vital_old = 0 ;
	pshl_tbl_set( ew, 0 ) ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	shell_char_set( ew, tbl, 0 ) ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 0 ;
	ew->size_right = ew->size_left = 0 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	psycho_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Held on him while his move's frame lasts			*/
/*--------------------------------------------------------------*/
static void psycho_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 != 7 ){
		ew->disp_flag = 0 ;
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
		return ;
	}
	if( w->cg_type != 1 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		ew->be_flag = 2 ;
		return ;
	}
	ew->xyz = w->xyz ;
}

/*--------------------------------------------------------------*/
static void psycho_end( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ew->disp_flag = 0 ;
}

/*--------------------------------------------------------------*/
static void psycho_free( PLAYER_WORK *ew )
{
	Push_hitck( ew ) ;
}
