/* Kim's Haki Kyaku: the crack in the floor under his heel, which hits for a few frames while
   his kick goes on and then is seen to its end. */
#include "player.h"
#include "ef_char.h"
#include "pl15_def.h"

static void shot_main( PLAYER_WORK *ew ) ;
static void haki_main( PLAYER_WORK *ew ) ;
static void haki_init( PLAYER_WORK *ew ) ;
static void haki_move( PLAYER_WORK *ew ) ;
static void haki_move_0( PLAYER_WORK *ew ) ;
static void haki_move_1( PLAYER_WORK *ew ) ;
static void haki_hit( PLAYER_WORK *ew ) ;
static void haki_free( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			The Haki Kyaku's crack set							*/
/****************************************************************/
PLAYER_WORK *shl21_haki_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( 0, W_SHOT, 0 ) ) ){
		ew->work_func = shot_main ;
		ew->type = 0 ;
		ew->sub_type = 0 ;
		ew->atck_level = w->atck_level ;
		ew->spr_x1_flag = 0 ;
		ew->master_w = w ;
		ew->dm_rate = w->dm_rate ;
		ew->master_id = w->master_id ;
		ew->orig_combo_timer = w->orig_combo_timer ;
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
static void shot_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		haki_main
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			The crack, by step									*/
/*==============================================================*/
static void haki_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		haki_init,
		haki_move,
		haki_hit,
		haki_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At his place, unseen, for 4 frames					*/
/*--------------------------------------------------------------*/
static void haki_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->vitality = ew->vital_old = 0 ;
	pshl_tbl_set( ew, 0 ) ;
	ew->vitality = 255 ;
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
	ew->timer0 = 4 ;
	haki_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			By step: while it hits, and once it has hit			*/
/*--------------------------------------------------------------*/
static void haki_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		haki_move_0,
		haki_move_1,
		haki_move_1,
		haki_move_1
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			With him, till its time is up or his kick (special	*/
/*			move 7) is past										*/
/*--------------------------------------------------------------*/
static void haki_move_0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( -- ew->timer0 <= 0 || w->routine_0 != 1 || w->routine_1 || w->routine_2 != 7 ){
		ew->disp_flag = 0 ;
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
	}
	ew->xyz = w->xyz ;
}

/*--------------------------------------------------------------*/
/*			Once it has hit, ready to hit again					*/
/*--------------------------------------------------------------*/
static void haki_move_1( PLAYER_WORK *ew )
{
	ew->be_flag = 1 ;
	ew->vitality = 255 ;
	ew->routine_1 = 0 ;
}

/*--------------------------------------------------------------*/
/*			Its hit: no longer seen								*/
/*--------------------------------------------------------------*/
static void haki_hit( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ew->disp_flag = 0 ;
}

/*--------------------------------------------------------------*/
static void haki_free( PLAYER_WORK *ew )
{
	Push_hitck( ew ) ;
}
