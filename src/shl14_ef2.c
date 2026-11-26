/* Morrigan's bats as she leaves the Darkness Illusion: a work drawn from her pictures at her place,
   turned over and raised for its second type, gone once its animation ends. */
#include "player.h"

static void darkness_eff_main( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			Set for work w, drawn as fighter pw, of type type;	*/
/*			its work returned									*/
/****************************************************************/
PLAYER_WORK *darkness_eff_set( PLAYER_WORK *w, PLAYER_WORK *pw, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 0, 0 ) ) ){
		ew->work_func = darkness_eff_main ;
		ew->master_w = pw ;
		ew->pl_type = pw->pl_type ;
		ew->char_side = pw->pl_index ;
		ew->spr_x1_flag = 1 ;
		ew->prio = pw->prio ;
		ew->sub_prio = pw->sub_prio - 1 ;
		ew->ef_w = w ;
		ew->type = type ;
		ew->sub_no = pw->pl_index ;
		ew->be_flag = 1 ;
		ew->xyz = w->xyz ;
		ew->rl_flag = w->rl_flag ;
		ew->pl_adrs = w->pl_adrs ;
		ew->disp_ang = 0 ;
		if( ew->type ){
			ew->disp_ang = 0x8000 ;
			ew->xyz.y.w.h += ( int )( ew->scale.y * 128.0f ) ;
		}
		ew->col_flag = 1 ;
		ew->col_no = w->col_no ;
		ew->trnsl_src = 4 ;
		ew->trnsl_dst = 5 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each frame: gone once its fighter's work is			*/
/*			another's; else drawn as the fighter, at w's place,	*/
/*			with its animation run to its end					*/
/*==============================================================*/
static void darkness_eff_main( PLAYER_WORK *ew )
{
	PLAYER_WORK *mw = ew->ef_w ;
	PLAYER_WORK *w = ew->master_w ;
	Sint32 *tbl ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio - 1 ;
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	if( pl_sa_freeze_ck() ) return ;
	ew->xyz = mw->xyz ;
	if( ew->type ) ew->xyz.y.w.h += ( int )( ew->scale.y * 128.0f ) ;
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->disp_flag = 1 ;
		tbl = ( Sint32 * )ew->pl_adrs->char_adrs ;
		tbl = ( Sint32 * )( tbl[3] + ew->pl_adrs->char_adrs ) ;
		ef_char_set( ew, tbl, 6 ) ;
		break ;
	case 1 :
		ef_char_move( ew ) ;
		if( ew->cg_end_flag < 0 ){
			ew->routine_0 ++ ;
			ew->disp_flag = 0 ;
		}
		break ;
	case 2 :
		Push_work( ew ) ;
		break ;
	}
}
