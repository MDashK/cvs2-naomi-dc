/* Chun-Li's effects: the thing she throws up in one of her entrances, which lands, waits for her
   and flies off across the screen when she kicks it. */
#include "player.h"
#include "pl02_def.h"

static void pls02_move( PLAYER_WORK *ew ) ;
static void type00_move( PLAYER_WORK *ew ) ;
static void type00_int( PLAYER_WORK *ew ) ;
static void type00_mov( PLAYER_WORK *ew ) ;
static void ty00_m00( PLAYER_WORK *ew ) ;
static void ty00_m01( PLAYER_WORK *ew ) ;
static void ty00_m02( PLAYER_WORK *ew ) ;
static void ty00_m03( PLAYER_WORK *ew ) ;
static void prop_die( PLAYER_WORK *ew ) ;
static void prop_free( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of hers, by its type; its work returned	*/
/****************************************************************/
PLAYER_WORK *pls02_set( PLAYER_WORK *w, Uint8 type, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 0, 0 ) ) ){
		ew->work_func = pls02_move ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->type = type ;
		ew->sub_type = no ;
		ew->be_flag = 1 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each frame: drawn as she is, just behind her, and	*/
/*			its type run unless her opponent's sa_stop_flag is	*/
/*			set; gone once her work is another fighter's		*/
/*==============================================================*/
static void pls02_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type00_move
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio - 1 ;
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	if( em->sa_stop_flag == 0 ) tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			Type 0: the thing of her entrance, by its step		*/
/*==============================================================*/
static void type00_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type00_int,
		type00_mov,
		prop_die,
		prop_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first step: picture 0, set out from her hand,	*/
/*			thrown up and away									*/
/*==============================================================*/
static void type00_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, 0 ) ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->xyz = w->xyz ;
	if( ew->rl_flag ) ew->xyz.x.w.h -= ( int )( ew->scale.x * 128.0f ) ;
	else ew->xyz.x.w.h += ( int )( ew->scale.x * 128.0f ) ;
	ew->xyz.y.w.h += ( int )( ew->scale.y * 64.0f ) ;
	ew->rate_x = -0x70000 ;
	ew->rate_gx = 0x1000 ;
	ew->rate_y = 0x30000 ;
	ew->rate_gy = -0x5000 ;
	if( ew->rl_flag ){
		ew->rate_x = -ew->rate_x ;
		ew->rate_gx = -ew->rate_gx ;
	}
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
}

/*==============================================================*/
/*			Its moves, by its second step						*/
/*==============================================================*/
static void type00_mov( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ty00_m00,
		ty00_m01,
		ty00_m02,
		ty00_m03
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/* falling to the floor; picture 1 and her landing's sound there */
static void ty00_m00( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ef_char_move( ew ) ;
	pl_rate_add( ew ) ;
	if( ew->xyz.y.w.h < w->ground_y ){
		ew->routine_1 ++ ;
		hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
		tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
		ef_char_set( ew, tbl, 1 ) ;
		pl_land_sd( w ) ;
	}
}

/* on the floor until her timer1 is set; picture 3 then */
static void ty00_m01( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ef_char_move( ew ) ;
	if( w->timer1 ){
		ew->routine_1 ++ ;
		hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
		tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
		ef_char_set( ew, tbl, 3 ) ;
	}
}

/* kicked once her unk_3c5 is 1: picture 2, a hit's spark and sound, sent away fast */
static void ty00_m02( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ef_char_move( ew ) ;
	if( PL02_LW( w )->prop_kick_flag == 1 ){
		ew->routine_1 ++ ;
		hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
		tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
		ef_char_set( ew, tbl, 2 ) ;
		ef_phit_spe_set( ew, 0, 48 ) ;
		pl_punch1_sd( w ) ;
		ew->rate_x = 0x40000 ;
		ew->rate_gx = 0 ;
		ew->rate_y = 0 ;
		ew->rate_gy = 0 ;
		if( ew->rl_flag ){
			ew->rate_x = -ew->rate_x ;
			ew->rate_gx = -ew->rate_gx ;
		}
	}
}

/* flying off; hidden once it is off the screen */
static void ty00_m03( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	pl_rate_add( ew ) ;
	if( screen_lr_ck( ew ) == 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void prop_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	prop_free( ew ) ;
}

static void prop_free( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}
