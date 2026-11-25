/* Kyosuke's effects: works drawn from his pictures at his size and colour, each kind by its own
   steps: picture no following him (0) or left where it was set (1), and one on the floor under the
   opponent, shown with a sound once his hop's att_hit_ok is set (2). */
#include "player.h"

static void shl37_main( PLAYER_WORK *ew ) ;
static void shl37_00_main( PLAYER_WORK *ew ) ;
static void shl37_init( PLAYER_WORK *ew ) ;
static void shl37_00_move( PLAYER_WORK *ew ) ;
static void shl37_01_main( PLAYER_WORK *ew ) ;
static void shl37_01_move( PLAYER_WORK *ew ) ;
static void shl37_02_main( PLAYER_WORK *ew ) ;
static void shl37_02_init( PLAYER_WORK *ew ) ;
static void shl37_02_move( PLAYER_WORK *ew ) ;
static void shl37_die( PLAYER_WORK *ew ) ;
static void shl37_free( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his, of kind type, his picture no		*/
/****************************************************************/
PLAYER_WORK *shl37_ef_set( PLAYER_WORK *w, Uint8 type, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = work_get( 0, 0, 0 ) ) ){
		ew->work_func = shl37_main ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->type = type ;
		ew->sub_type = no ;
		ew->be_flag = 1 ;
		ew->xyz = w->xyz ;
	}
	return ew ;
}

/* gone with his work or his damage_flag; its steps wait while the opponent's sa_stop_flag is set */
static void shl37_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl37_00_main,
		shl37_01_main,
		shl37_02_main
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type || w->damage_flag ){
		work_free( ew ) ;
		return ;
	}
	if( em->sa_stop_flag == 0 ) tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			Kind 0: following him till its animation ends		*/
/*==============================================================*/
static void shl37_00_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl37_init,
		shl37_00_move,
		shl37_die,
		shl37_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/* kinds 0 and 1: his picture no at his place, his size and colour */
static void shl37_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, ew->sub_type ) ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	ew->col = w->col ;
	ew->obj_flag = w->obj_flag ;
	ew->prio = 2 ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->xyz = w->xyz ;
	ew->xyz.y.w.h += ( Sint16 )( ew->scale.y * 0.0f ) ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

static void shl37_00_move( PLAYER_WORK *ew )
{
	ew->xyz = ew->master_w->xyz ;
	ef_char_move2( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			Kind 1: where it was set, till its animation ends	*/
/*==============================================================*/
static void shl37_01_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl37_init,
		shl37_01_move,
		shl37_die,
		shl37_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void shl37_01_move( PLAYER_WORK *ew )
{
	ef_char_move2( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			Kind 2: picture 25 on the floor under the opponent	*/
/*==============================================================*/
static void shl37_02_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl37_02_init,
		shl37_02_move,
		shl37_die,
		shl37_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/* unseen till his hop sets it off */
static void shl37_02_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->routine_3 = 0 ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, 25 ) ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	ew->col = w->col ;
	ew->obj_flag = w->obj_flag ;
	ew->prio = 2 ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 0 ;
	ew->xyz = em->xyz ;
	ew->xyz.y.w.h = w->ground_y ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
}

/* while his jump_flag is 1: shown with sound 42 once his att_hit_ok is set, till its animation ends */
static void shl37_02_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
#ifdef CVS2_REV2
	PLAYER_WORK *em = w->em_w ;
#endif

	if( ew->routine_3 == 0 ){
		if( w->jump_flag == 1 ){
			if( w->att_hit_ok ){
#ifdef CVS2_REV2
				/* the Dreamcast's puts it under the opponent again as it is shown */
				ew->routine_3 ++ ;
				ew->disp_flag = 1 ;
				ew->xyz = em->xyz ;
				ew->xyz.y.w.h = w->ground_y ;
#else
				ew->disp_flag = 1 ;
				ew->routine_3 ++ ;
#endif
				ef_sound_set( ew, 42 ) ;
			}
		}
		else {
			ew->routine_0 ++ ;
			ew->routine_3 = 0 ;
			ew->disp_flag = 0 ;
		}
	}
	else {
		ef_char_move2( ew ) ;
		if( ew->cg_end_flag < 0 ){
			ew->routine_0 ++ ;
			ew->routine_3 = 0 ;
			ew->disp_flag = 0 ;
		}
	}
}

static void shl37_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	shl37_free( ew ) ;
}

static void shl37_free( PLAYER_WORK *ew )
{
	work_free( ew ) ;
}
