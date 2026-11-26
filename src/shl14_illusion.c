/* The Darkness Illusion's double: Morrigan's mirror image on the opponent's other side, drawn
   with her frames, which fades in and out while her move holds the opponent. */
#include "player.h"
#include "pl0e_def.h"

static void illusion_main( PLAYER_WORK *ew ) ;
static void illusion_init( PLAYER_WORK *ew ) ;
static void illusion_move( PLAYER_WORK *ew ) ;
static void illusion_pos( PLAYER_WORK *ew ) ;
static void illusion_end( PLAYER_WORK *ew ) ;
static void illusion_free( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			The Darkness Illusion's double set					*/
/****************************************************************/
void shl14_illusion_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( 0, W_SHOT, 0 ) ) ){
		ew->work_func = illusion_main ;
		ew->master_w = w ;
		ew->master_id = w->master_id ;
		ew->orig_combo_timer = w->orig_combo_timer ;
		ew->dm_rate = w->dm_rate ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 1 ;
		ew->pl_type = w->pl_type ;
		ew->be_flag = 1 ;
		ew->shot_keep_flag = 1 ;
		ew->prio = 2 ;
	}
}

/*==============================================================*/
/*			Each frame, while her move goes on; her frame's		*/
/*			boxes as its own									*/
/*==============================================================*/
static void illusion_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		illusion_init,
		illusion_move,
		illusion_end,
		illusion_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type || w->routine_2 != 8 || w->pl_sp_kind != 6 ) Push_hitck( ew ) ;
	else {
		tbl[ew->routine_0]( ew ) ;
		ew->frame_box = ew->frame_box_tbl ;
	}
}

/*--------------------------------------------------------------*/
/*			Her data and frame, unseen at first					*/
/*--------------------------------------------------------------*/
static void illusion_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_0 ++ ;
	ew->rl_flag = w->rl_flag ;
	ew->pl_adrs = w->pl_adrs ;
	ew->cg_adrs = w->cg_adrs ;
	ew->spr_no = w->spr_no ;
	pshl_tbl_set( ew, 1 ) ;
	ew->dir = ew->cg_adrs->atck_no ;
	illusion_pos( ew ) ;
	ew->obj_flag = 0 ;
	ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->col.a = 0.0f ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 16 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
}

/*--------------------------------------------------------------*/
/*			Faded in, her bats sent off once her frame says, and	*/
/*			faded out once the hold ends; its attack again at	*/
/*			each new one of her frame's							*/
/*--------------------------------------------------------------*/
static void illusion_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL0E_LOCAL *lw = PL0E_LW( w ) ;

	ew->hit_end_flag = 0 ;
	switch( ew->routine_2 ){
	case 0 :
		ew->routine_2 ++ ;
		ew->timer1 = 0 ;
		ew->disp_flag = 1 ;
		/* fall through */
	case 1 :
		ew->obj_flag = OBJ_TRNSL ;
		ew->col.a = ew->timer1 / 40.0f * 1.0f ;
		ew->timer1 ++ ;
		if( ew->timer1 >= 40 ) ew->routine_2 ++ ;
		break ;
	case 2 :
		if( w->cg_prm ){
			ew->routine_2 ++ ;
			if( lw->illusion_char == 29 ) darkness_eff_set( ew, w, 0 ) ;
			else darkness_eff_set( ew, w, 1 ) ;
		}
		break ;
	case 3 :
		if( lw->hold_flag == 0 ){
			ew->routine_2 ++ ;
			ew->timer1 = 20 ;
		}
		break ;
	case 4 :
		ew->obj_flag = OBJ_TRNSL ;
		ew->col.a = ew->timer1 / 20.0f * 1.0f ;
		ew->timer1 -- ;
		if( ew->timer1 <= 0 ){
			ew->disp_flag = 0 ;
			ew->routine_0 ++ ;
		}
		break ;
	}
	ew->cg_adrs = w->cg_adrs ;
	ew->spr_no = w->spr_no ;
	illusion_pos( ew ) ;
	if( ew->dir != ew->cg_adrs->atck_no ){
		ew->be_flag = 1 ;
		ew->dir = ew->cg_adrs->atck_no ;
	}
}

/*--------------------------------------------------------------*/
/*			Facing her, as far past the opponent as she is		*/
/*			before it											*/
/*--------------------------------------------------------------*/
static void illusion_pos( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;
	Sint16 dx ;

	ew->rl_flag = w->rl_flag ^ 1 ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
	dx = w->xyz.x.w.h - em->xyz.x.w.h ;
	ew->xyz.x.w.h = em->xyz.x.w.h - dx ;
}

/*--------------------------------------------------------------*/
static void illusion_end( PLAYER_WORK *ew )
{
	ew->disp_flag = 0 ;
	ew->routine_0 ++ ;
}

/*--------------------------------------------------------------*/
static void illusion_free( PLAYER_WORK *ew )
{
	Push_hitck( ew ) ;
}
