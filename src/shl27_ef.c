/* Benimaru's effects: works drawn from his pictures, each kind by its own routines, that follow his
   frames or fly from him; and against Kyo on stages 1 and 2, someone watching in the stage, with a
   shadow, who turns to follow the fight. */
#include "player.h"

static void shl27_put( PLAYER_WORK *w, Uint8 no, Uint8 kind, Uint8 pos ) ;
static PLAYER_WORK *shl27_put2( PLAYER_WORK *w, Uint8 no, Uint8 kind, Uint8 pos ) ;
static PLAYER_WORK *shl27_pair_put( PLAYER_WORK *w, Uint8 no, Uint8 kind, Uint8 pos ) ;
static void shl27_00_main( PLAYER_WORK *ew ) ;
static void shl27_00_init( PLAYER_WORK *ew ) ;
static void shl27_00_move( PLAYER_WORK *ew ) ;
static void shl27_01_main( PLAYER_WORK *ew ) ;
static void shl27_01_init( PLAYER_WORK *ew ) ;
static void shl27_02_main( PLAYER_WORK *ew ) ;
static void shl27_02_move( PLAYER_WORK *ew ) ;
static void shl27_08_main( PLAYER_WORK *ew ) ;
static void shl27_08_move( PLAYER_WORK *ew ) ;
static void shl27_03_main( PLAYER_WORK *ew ) ;
static void shl27_03_move( PLAYER_WORK *ew ) ;
static void shl27_03_move0( PLAYER_WORK *ew ) ;
static void shl27_03_move1( PLAYER_WORK *ew ) ;
static void shl27_04_main( PLAYER_WORK *ew ) ;
static void shl27_04_init( PLAYER_WORK *ew ) ;
static void shl27_04_move( PLAYER_WORK *ew ) ;
static void shl27_05_main( PLAYER_WORK *ew ) ;
static void shl27_05_init( PLAYER_WORK *ew ) ;
static void shl27_09_main( PLAYER_WORK *ew ) ;
static void shl27_09_init( PLAYER_WORK *ew ) ;
static void shl27_09_move( PLAYER_WORK *ew ) ;
static void shl27_10_main( PLAYER_WORK *ew ) ;
static void shl27_10_init( PLAYER_WORK *ew ) ;
static void shl27_10_move( PLAYER_WORK *ew ) ;
static void shl27_10_move0( PLAYER_WORK *ew ) ;
static void shl27_10_move1( PLAYER_WORK *ew ) ;
static void shl27_10_turn( PLAYER_WORK *ew ) ;
static void shl27_10_move3( PLAYER_WORK *ew ) ;
static void shl27_10_move4( PLAYER_WORK *ew ) ;
static void shl27_10_move6( PLAYER_WORK *ew ) ;
static void shl27_10_watch( PLAYER_WORK *ew, PLAYER_WORK *pw, PLAYER_WORK *ow ) ;
static void shl27_10_char_r( PLAYER_WORK *ew ) ;
static void shl27_10_char_l( PLAYER_WORK *ew ) ;
static int shl27_10_side_ck( PLAYER_WORK *ew ) ;
static void shl27_06_main( PLAYER_WORK *ew ) ;
static void shl27_06_init( PLAYER_WORK *ew ) ;
static void shl27_06_move( PLAYER_WORK *ew ) ;
static void shl27_07_main( PLAYER_WORK *ew ) ;
static void shl27_07_init( PLAYER_WORK *ew ) ;
static void shl27_07_move( PLAYER_WORK *ew ) ;
static void shl27_07_pos( PLAYER_WORK *ew ) ;
static void shl27_die( PLAYER_WORK *ew ) ;
static void shl27_free( PLAYER_WORK *ew ) ;
static void shl27_pos_set( PLAYER_WORK *ew ) ;
static void shl27_stage_pos( PLAYER_WORK *ew ) ;
static void shl27_scr_pos( PLAYER_WORK *ew ) ;

/* where each place puts a work from him, x and y, by his size */
static const Sint16 pos_tbl[22] = {
	0, 16, 0, 54, 0, 22, 0, 26, 56, 60, -24, 256, -48, 0, 0, 22, 80, 16, 0, 0, 16, 0,
} ;

/* the same for kind 7, by his frame's own_prm from the work's place */
static const Sint16 pos2_tbl[24] = {
	46, 87, -98, 78, 9, 85, 53, 78, -71, 115, 11, 83,
	46, 87, -98, 78, 9, 85, 50, 75, -71, 111, 11, 83,
} ;

/****************************************************************/
/*			An effect of his, by its number						*/
/****************************************************************/
void shl27_ef_set( PLAYER_WORK *w, Uint8 no )
{
	switch( no ){
	case 0 :
		shl27_put( w, 10, 3, 0 ) ;
		break ;
	case 1 :
		shl27_put( w, 11, 0, 1 ) ;
		break ;
	case 2 :
		shl27_put( w, 20, 0, 7 ) ;
		shl27_put( w, 12, 0, 2 ) ;
		break ;
	case 3 :
		switch( random() & 3 ){
		case 0 :
			shl27_put( w, 13, 2, 4 ) ;
			break ;
		case 1 :
			shl27_put( w, 14, 2, 4 ) ;
			break ;
		case 2 :
			shl27_put( w, 15, 2, 4 ) ;
			break ;
		case 3 :
			shl27_put( w, 14, 2, 4 ) ;
			break ;
		}
		break ;
	case 4 :
		shl27_put( w, 1, 4, 5 ) ;
		break ;
	case 5 :
		shl27_put( w, 9, 5, 10 ) ;
		break ;
	case 6 :
		shl27_put( w, 2, 2, 6 ) ;
		break ;
	case 7 :
		shl27_pair_put( w, 21, 1, 8 ) ;
		break ;
	case 8 :
		shl27_put( w, 3, 6, 9 ) ;
		break ;
	case 9 :
		shl27_put( w, 54, 7, 0 ) ;
		break ;
	case 10 :
		shl27_put( w, 54, 7, 3 ) ;
		break ;
	case 11 :
		shl27_put( w, 55, 7, 6 ) ;
		break ;
	case 12 :
		shl27_put( w, 55, 7, 6 ) ;
		break ;
	case 13 :
		shl27_put( w, 56, 8, 6 ) ;
		break ;
	}
}

/*==============================================================*/
/*			A work of kind kind, drawn from his picture no at	*/
/*			place pos; behind him, and in front					*/
/*==============================================================*/
static void shl27_put( PLAYER_WORK *w, Uint8 no, Uint8 kind, Uint8 pos )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl27_00_main,
		shl27_01_main,
		shl27_02_main,
		shl27_03_main,
		shl27_04_main,
		shl27_05_main,
		shl27_06_main,
		shl27_07_main,
		shl27_08_main
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = work_get( 0, 0, 0 ) ) ){
		ew->work_func = tbl[kind] ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->type = no ;
		ew->be_flag = 1 ;
		ew->spr_x1_flag = 0 ;
		ew->sub_type = pos ;
	}
}

static PLAYER_WORK *shl27_put2( PLAYER_WORK *w, Uint8 no, Uint8 kind, Uint8 pos )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl27_00_main,
		shl27_09_main,
		shl27_10_main
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = work_get( 0, 1, 0 ) ) ){
		ew->work_func = tbl[kind] ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->type = no ;
		ew->be_flag = 1 ;
		ew->spr_x1_flag = 0 ;
		ew->sub_type = pos ;
		ew->prio = w->prio ;
		ew->sub_prio = 1 ;
	}
	return ew ;
}

/* the watcher's shadow, with the watcher, each the other's unk_14 */
static PLAYER_WORK *shl27_pair_put( PLAYER_WORK *w, Uint8 no, Uint8 kind, Uint8 pos )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl27_00_main,
		shl27_09_main,
		shl27_10_main
	} ;
	PLAYER_WORK *ew, *hw ;

	if( ( ew = work_get( 0, 1, 0 ) ) ){
		ew->work_func = tbl[kind] ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->type = no ;
		ew->be_flag = 1 ;
		ew->spr_x1_flag = 0 ;
		ew->sub_type = pos ;
		if( ( hw = shl27_put2( w, 21, 2, 8 ) ) ) hw->ef_w = ew ;
		ew->ef_w = hw ;
		ew->prio = w->prio ;
		ew->sub_prio = 1 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Kind 0: drawn as he is, wider and lower at place 2;	*/
/*			each step run unless the opponent's sa_stop_flag	*/
/*==============================================================*/
static void shl27_00_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl27_00_init,
		shl27_00_move,
		shl27_die,
		shl27_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
		return ;
	}
	ew->col.a = w->col.a ;
	ew->obj_flag = w->obj_flag | OBJ_TRNSL ;
	if( ew->sub_type == 2 ){
		ew->scale.x = w->scale.x * 1.375f ;
		ew->scale.y = w->scale.y * 0.75f ;
	}
	else {
		ew->scale.x = w->scale.x ;
		ew->scale.y = w->scale.y ;
	}
	ew->scale.z = w->scale.z ;
	ew->prio = w->prio ;
	ew->sub_prio = -1 ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

/* the first step: his data and colours, its picture, and its place by him */
static void shl27_00_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, ew->type ) ;
	ew->spd.x = 0.0f ;
	ew->spd.y = 0.0f ;
	shl27_pos_set( ew ) ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 1 ;
	ew->timer0 = w->char_index ;
}

/* by him while he holds the frame he set it in, in the steps of his move 7 or 8 */
static void shl27_00_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( ew->timer0 == w->char_index && w->now_koc == 2 && ew->cg_end_flag >= 0 && w->routine_0 == 1
	 && w->routine_1 == 0 && ( w->routine_2 == 7 || w->routine_2 == 8 ) ){
		shl27_pos_set( ew ) ;
		ef_char_move2( ew ) ;
		return ;
	}
	ew->routine_0 ++ ;
	ew->disp_flag = 0 ;
}

/*==============================================================*/
/*			Kind 1: as kind 0 at his size, turned the other way	*/
/*==============================================================*/
static void shl27_01_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl27_01_init,
		shl27_00_move,
		shl27_die,
		shl27_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
		return ;
	}
	ew->col.a = w->col.a ;
	ew->obj_flag = w->obj_flag | OBJ_TRNSL ;
	ew->scale = w->scale ;
	ew->prio = w->prio ;
	ew->sub_prio = -1 ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

static void shl27_01_init( PLAYER_WORK *ew )
{
	shl27_00_init( ew ) ;
	ew->disp_ang = 180 ;
	ew->rl_flag = ew->rl_flag ^ 1 ;
}

/*==============================================================*/
/*			Kind 2: its animation, while his move 7 or 8 lasts;	*/
/*			still while he stops at a hit						*/
/*==============================================================*/
static void shl27_02_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl27_00_init,
		shl27_02_move,
		shl27_die,
		shl27_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		shl27_free( ew ) ;
		return ;
	}
	ew->col.a = w->col.a ;
	ew->obj_flag = w->obj_flag | OBJ_TRNSL ;
	ew->scale = w->scale ;
	ew->prio = w->prio ;
	ew->sub_prio = -1 ;
	if( w->hit_stop2 == 0 && em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

static void shl27_02_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( ew->cg_end_flag >= 0 && w->routine_0 == 1 && w->routine_1 == 0 && ( w->routine_2 == 7 || w->routine_2 == 8 ) ){
		ef_char_move2( ew ) ;
		return ;
	}
	ew->routine_0 ++ ;
	ew->disp_flag = 0 ;
}

/*==============================================================*/
/*			Kind 8: at priority 2, on the opponent's x while	*/
/*			his catch_flag is set									*/
/*==============================================================*/
static void shl27_08_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl27_00_init,
		shl27_08_move,
		shl27_die,
		shl27_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		shl27_free( ew ) ;
		return ;
	}
	ew->col.a = w->col.a ;
	ew->obj_flag = w->obj_flag | OBJ_TRNSL ;
	ew->scale = w->scale ;
	ew->prio = 2 ;
	ew->sub_prio = -1 ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

static void shl27_08_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( w->catch_flag != 0 ) ef_char_move2( ew ) ;
	else {
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	ew->xyz.x.w.h = em->xyz.x.w.h ;
}

/*==============================================================*/
/*			Kind 3: its animation until his cg_prm is set and	*/
/*			cleared again										*/
/*==============================================================*/
static void shl27_03_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl27_00_init,
		shl27_03_move,
		shl27_die,
		shl27_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
		return ;
	}
	ew->col.a = w->col.a ;
	ew->obj_flag = w->obj_flag | OBJ_TRNSL ;
	ew->scale = w->scale ;
	ew->prio = w->prio ;
	ew->sub_prio = -1 ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

static void shl27_03_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl27_03_move0,
		shl27_03_move1
	} ;

	tbl[ew->routine_1]( ew ) ;
}

static void shl27_03_move0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ef_char_move2( ew ) ;
	if( w->cg_prm ) ew->routine_1 ++ ;
}

static void shl27_03_move1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ef_char_move2( ew ) ;
	if( w->cg_prm == 0 ) ew->routine_0 ++ ;
}

/*==============================================================*/
/*			Kind 4: flies from its place to his hand in 20		*/
/*			frames												*/
/*==============================================================*/
static void shl27_04_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl27_04_init,
		shl27_04_move,
		shl27_die,
		shl27_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
		return ;
	}
	ew->col.a = w->col.a ;
	ew->obj_flag = w->obj_flag | OBJ_TRNSL ;
	ew->scale = w->scale ;
	ew->prio = w->prio ;
	ew->sub_prio = -1 ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

static void shl27_04_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	shl27_00_init( ew ) ;
	ew->timer1 = 20 ;
	ew->rate_x = w->rl_flag ? ( ( w->xyz.x.l - ew->xyz.x.l - 0x130000 ) / ew->timer1 ) << 16
			: ( ( w->xyz.x.l - ew->xyz.x.l + 0x130000 ) / ew->timer1 ) << 16 ;
	ew->rate_gx = 0 ;
	ew->rate_y = ( ( w->xyz.y.l - ew->xyz.y.l + 0x860000 ) / ew->timer1 ) << 16 ;
	ew->rate_gy = 0 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
}

static void shl27_04_move( PLAYER_WORK *ew )
{
	ef_char_move2( ew ) ;
	pl_move( ew ) ;
	if( -- ew->timer1 <= 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			Kind 5: set once at its place by him, its			*/
/*			animation while his move 7 or 8 lasts				*/
/*==============================================================*/
static void shl27_05_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl27_05_init,
		shl27_02_move,
		shl27_die,
		shl27_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
		return ;
	}
	ew->col.a = w->col.a ;
	ew->obj_flag = w->obj_flag | OBJ_TRNSL ;
	ew->scale = w->scale ;
	ew->prio = w->prio ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

static void shl27_05_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w ;
	Sint16 x, y ;

	shl27_00_init( ew ) ;
	w = ew->master_w ;
	x = pos_tbl[ew->sub_type * 2] * w->scale.x ;
	y = pos_tbl[ew->sub_type * 2 + 1] * w->scale.y ;
	ew->xyz = w->xyz ;
	ew->xyz.x.w.h += !w->rl_flag ? x : -x ;
	ew->xyz.y.w.h += y ;
	ew->sub_prio = -1 ;
}

/*==============================================================*/
/*			The watcher's shadow: faint, flat, under the		*/
/*			watcher, in its picture								*/
/*==============================================================*/
static void shl27_09_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl27_09_init,
		shl27_09_move,
		shl27_die,
		shl27_free
	} ;
	PLAYER_WORK *w = ew->master_w ;

	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
		return ;
	}
	ew->col.a = w->col.a * 0.4f ;
	ew->obj_flag = w->obj_flag | ( OBJ_TRNSL | OBJ_FADE ) ;
	ew->scale.x = 0.74f ;
	ew->scale.y = -0.06f ;
	ew->scale.z = w->scale.z ;
	ew->prio = 7 ;
	ew->sub_prio = 1 ;
	if( pl_sa_freeze_ck() == 0 ) tbl[ew->routine_0]( ew ) ;
}

static void shl27_09_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	shl27_00_init( ew ) ;
	ew->rl_flag = 0 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
	ew->col.r = 0.0f ;
	ew->col.g = 0.0f ;
	ew->col.b = 0.0f ;
	ew->routine_3 = 22 ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set2( ew, tbl, ew->routine_3 ) ;
	shl27_stage_pos( ew ) ;
	shl27_scr_pos( ew ) ;
	ew->disp_flag = w->disp_flag ;
}

/* gone unless he is against Kyo; the watcher's picture taken when it changes */
static void shl27_09_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;
	PLAYER_WORK *hw ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	if( ew->pl_type != w->pl_type || em->pl_type != PL_KYO ){
		work_free( ew ) ;
		return ;
	}
	if( ( hw = ew->ef_w ) ){
		if( ew->routine_3 != hw->routine_3 ){
			ew->routine_3 = hw->routine_3 ;
			hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
			tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
			ef_char_set2( ew, tbl, ew->routine_3 ) ;
		}
		ew->disp_flag = w->disp_flag ;
		ef_char_move2( ew ) ;
		shl27_scr_pos( ew ) ;
		ew->disp_flag = Sys->finish_timer == 0 ;
	}
}

/*==============================================================*/
/*			The watcher: at its place in the stage, moved with	*/
/*			the screen; hidden while Sys's finish_timer is set		*/
/*==============================================================*/
static void shl27_10_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl27_10_init,
		shl27_10_move,
		shl27_die,
		shl27_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type || em->pl_type != PL_KYO ){
		work_free( ew ) ;
		return ;
	}
	ew->col.a = w->col.a ;
	ew->obj_flag = w->obj_flag | OBJ_TRNSL ;
	ew->scale.x = 0.74f ;
	ew->scale.y = 0.74f ;
	ew->scale.z = w->scale.z ;
	ew->disp_flag = w->disp_flag ;
	ew->prio = 7 ;
	ew->sub_prio = 0 ;
	if( pl_sa_freeze_ck() == 0 ) tbl[ew->routine_0]( ew ) ;
	ew->disp_flag = Sys->finish_timer == 0 ;
}

static void shl27_10_init( PLAYER_WORK *ew )
{
	shl27_00_init( ew ) ;
	ew->rl_flag = 0 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
	ew->routine_1 = 1 ;
	ew->sub_type = 0 ;
	ew->type = 0 ;
	ew->timer0 = 180 ;
	ew->timer1 = 1 ;
	shl27_10_char_r( ew ) ;
	shl27_stage_pos( ew ) ;
	shl27_scr_pos( ew ) ;
	ew->col.r = ew->col.g = ew->col.b = 1.0f ;
}

static void shl27_10_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl27_10_move0,
		shl27_10_move1,
		shl27_10_turn,
		shl27_10_move3,
		shl27_10_move4,
		shl27_10_turn,
		shl27_10_move6
	} ;

	shl27_scr_pos( ew ) ;
	tbl[ew->routine_1]( ew ) ;
}

/* its pictures 21 to 46 in turn */
static void shl27_10_move0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	if( ew->cg_end_flag < 0 ){
		if( ++ ew->type > 46 ) ew->type = 21 ;
		hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
		tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
		ef_char_set2( ew, tbl, ew->type ) ;
	}
	ef_char_move2( ew ) ;
}

/* facing right, watching him; facing left (move4), watching the opponent */
static void shl27_10_move1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	shl27_10_watch( ew, w, em ) ;
}

/* a turn's animation ended: back to its look at that side */
static void shl27_10_turn( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->type = 0 ;
		if( ew->routine_1 == 2 ) shl27_10_char_r( ew ) ;
		else shl27_10_char_l( ew ) ;
		ew->routine_1 -- ;
	}
	ef_char_move2( ew ) ;
}

/* a turn to the left ended */
static void shl27_10_move3( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_1 = 4 ;
		ew->routine_2 = 0 ;
		ew->type = 0 ;
		shl27_10_char_l( ew ) ;
	}
	ef_char_move2( ew ) ;
}

static void shl27_10_move4( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	shl27_10_watch( ew, em, w ) ;
}

/* a turn to the right ended */
static void shl27_10_move6( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_1 = 1 ;
		ew->routine_2 = 0 ;
		ew->type = 0 ;
		shl27_10_char_r( ew ) ;
	}
	ef_char_move2( ew ) ;
}

/* a look 2 when pw starts a move of kind 1, 1 when it starts move 7 while ow is in one, 3 at its
   move 3; else, now and then, a turn (4) to the other side, and every 15 frames its look by
   where the fighters are */
static void shl27_10_watch( PLAYER_WORK *ew, PLAYER_WORK *pw, PLAYER_WORK *ow )
{
	static const Sint16 time_tbl[4] = { 60, 180, 300, 420 } ;

	if( pw->routine_2 == 0 ) ew->routine_2 = 0 ;
	if( pw->routine_1 == 1 ){
		if( ew->routine_2 != pw->routine_1 ){
			ew->routine_2 = pw->routine_1 ;
			ew->type = 2 ;
			if( ew->routine_1 == 1 ) shl27_10_char_r( ew ) ;
			else shl27_10_char_l( ew ) ;
			ew->routine_1 ++ ;
			return ;
		}
	}
	if( pw->routine_1 == 0 ){
		if( pw->routine_2 == 7 ){
			if( ew->routine_2 != pw->routine_2 && ow->routine_1 == 1 ){
				ew->routine_2 = pw->routine_2 ;
				ew->type = 1 ;
				if( ew->routine_1 == 1 ) shl27_10_char_r( ew ) ;
				else shl27_10_char_l( ew ) ;
				ew->routine_1 ++ ;
				return ;
			}
		}
		if( pw->routine_2 == 3 ){
			if( ew->routine_2 != pw->routine_2 ){
				ew->routine_2 = pw->routine_2 ;
				ew->type = 3 ;
				if( ew->routine_1 == 1 ) shl27_10_char_r( ew ) ;
				else shl27_10_char_l( ew ) ;
				ew->routine_1 ++ ;
				return ;
			}
		}
	}
	if( -- ew->timer0 <= 0 ){
		ew->timer0 = time_tbl[random() & 3] ;
		if( random() & 1 ){
			ew->type = 4 ;
			if( ew->routine_1 == 1 ) shl27_10_char_r( ew ) ;
			else shl27_10_char_l( ew ) ;
			ew->routine_1 += 2 ;
		}
		return ;
	}
	if( -- ew->timer1 <= 0 ){
		ew->timer1 = 15 ;
		if( shl27_10_side_ck( ew ) ){
			ew->type = 0 ;
			if( ew->routine_1 == 1 ) shl27_10_char_r( ew ) ;
			else shl27_10_char_l( ew ) ;
		}
	}
	ef_char_move2( ew ) ;
}

/* its picture by its look and side: facing right, and left */
static void shl27_10_char_r( PLAYER_WORK *ew )
{
	static const Sint32 char_tbl[5][3] = {
		{ 22, 23, 21 }, { 28, 29, 27 }, { 42, 43, 41 }, { 36, 37, 35 }, { 33, 33, 33 },
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ew->routine_3 = char_tbl[ew->type][ew->sub_type] ;
	ef_char_set2( ew, tbl, ew->routine_3 ) ;
}

static void shl27_10_char_l( PLAYER_WORK *ew )
{
	static const Sint32 char_tbl[5][3] = {
		{ 25, 26, 24 }, { 31, 32, 30 }, { 45, 46, 44 }, { 39, 40, 38 }, { 34, 34, 34 },
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	ew->routine_3 = char_tbl[ew->type][ew->sub_type] ;
	ef_char_set2( ew, tbl, ew->routine_3 ) ;
}

/* its side of the fighters' middle: 0 near, 1 right of it, 2 left; 1 if that changed */
static int shl27_10_side_ck( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;
	Sint16 x ;
	Sint16 d ;

	ew->sub_no = ew->sub_type ;
	d = ( w->xyz.x.w.h - em->xyz.x.w.h ) / 2 ;
	x = w->xyz.x.w.h - d ;
	ew->sub_type = 1 ;
	x = x - ew->xyz.x.w.h ;
	if( x < 0 ){
		x = -x ;
		ew->sub_type = 2 ;
	}
	if( x <= 0x400000 ) ew->sub_type = 0 ;
	if( ew->sub_type == ew->sub_no ) return 0 ;
	return 1 ;
}

/*==============================================================*/
/*			Kind 6: by him at priority -20 until its			*/
/*			animation ends										*/
/*==============================================================*/
static void shl27_06_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl27_06_init,
		shl27_06_move,
		shl27_die,
		shl27_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
		return ;
	}
	ew->col.a = w->col.a ;
	ew->obj_flag = w->obj_flag | OBJ_TRNSL ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	ew->prio = w->prio ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

static void shl27_06_init( PLAYER_WORK *ew )
{
	shl27_00_init( ew ) ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
	ew->sub_prio = -20 ;
}

static void shl27_06_move( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
	shl27_pos_set( ew ) ;
	ef_char_move2( ew ) ;
}

/*==============================================================*/
/*			Kind 7: at the place his frames name, while his		*/
/*			move 7 or 8 lasts									*/
/*==============================================================*/
static void shl27_07_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shl27_07_init,
		shl27_07_move,
		shl27_die,
		shl27_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		work_free( ew ) ;
		return ;
	}
	ew->col.a = w->col.a ;
	ew->obj_flag = w->obj_flag | OBJ_TRNSL ;
	ew->scale = w->scale ;
	ew->prio = w->prio ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew ) ;
}

static void shl27_07_init( PLAYER_WORK *ew )
{
	shl27_00_init( ew ) ;
	shl27_07_pos( ew ) ;
}

static void shl27_07_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( w->routine_1 != 0 || w->routine_2 != 7 && w->routine_2 != 8 ){
		ew->disp_flag = 0 ;
		ew->routine_0 ++ ;
	}
	else {
		shl27_07_pos( ew ) ;
		ef_char_move2( ew ) ;
	}
}

/* its place by his frame's own_prm: none hides it, 0xff ends it */
static void shl27_07_pos( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	Uint8 no = w->cg_adrs->own_prm ;
	Sint16 x, y ;

	if( no == 0xff ){
		ew->routine_0 ++ ;
		ew->timer0 = 8 ;
		return ;
	}
	if( no == 0 ) ew->disp_flag = 0 ;
	else {
		x = pos2_tbl[( ew->sub_type + no - 1 ) * 2] * w->scale.x ;
		y = pos2_tbl[( ew->sub_type + no - 1 ) * 2 + 1] * w->scale.y ;
		ew->xyz = w->xyz ;
		ew->xyz.x.w.h += !w->rl_flag ? x : -x ;
		ew->xyz.y.w.h += y ;
		ew->sub_prio = -1 ;
		ew->disp_flag = 1 ;
	}
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void shl27_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ew->rot.z = 0.0f ;
	shl27_free( ew ) ;
}

static void shl27_free( PLAYER_WORK *ew )
{
	work_free( ew ) ;
}

/*==============================================================*/
/*			Its place by him, at its place's offset				*/
/*==============================================================*/
static void shl27_pos_set( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	Sint16 x, y ;

	ew->xyz = w->xyz ;
	x = pos_tbl[ew->sub_type * 2] * w->scale.x ;
	y = pos_tbl[ew->sub_type * 2 + 1] * w->scale.y ;
	ew->xyz.y.w.h += y ;
	if( w->rl_flag == 0 ) ew->xyz.x.w.h += x ;
	else ew->xyz.x.w.h -= x ;
}

/* the watcher's place in the stage: by his side's start, the stage's offset (stage 2 on the left) */
static void shl27_stage_pos( PLAYER_WORK *ew )
{
	static Sint16 stg_tbl[16][2] = {
		{ -80, 16 }, { 28, 16 }, { -29, 9 }, { 160, 16 }, { 80, 16 }, { -80, 16 }, { 80, 8 }, { 80, 16 },
		{ 80, 16 }, { -80, 16 }, { 80, 16 }, { 80, 16 }, { 80, 16 }, { 80, 16 }, { 80, 16 }, { 80, 16 },
	} ;
	PLAYER_WORK *w = ew->master_w ;
	Sint16 x ;

	ew->xyz = w->xyz ;
	x = stg_tbl[stage_no & 15][0] ;
	if( w->pl_index == 0 || stage_no == 2 ) ew->xyz.x.w.h = pl_start_pos[0].x.w.h - x ;
	else ew->xyz.x.w.h = pl_start_pos[1].x.w.h + x ;
	ew->spd.x = ew->xyz.x.w.h ;
	ew->xyz.y.w.h += stg_tbl[stage_no & 15][1] ;
}

/* moved with the screen, slower than it: by its edge on stage 1, its left edge elsewhere */
static void shl27_scr_pos( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	SCR_WORK *scr = &scr_work ;

	if( stage_no == 1 ){
		if( w->pl_index == 0 ) ew->xyz.x.w.h = ew->spd.x + ( ( Float )scr->center_x.w.h - ( Float )scr->scr_left ) / 3.65f ;
		else ew->xyz.x.w.h = ew->spd.x + ( ( Float )scr->center_x.w.h - ( Float )scr->scr_right ) / 3.65f ;
	}
	else ew->xyz.x.w.h = ew->spd.x + ( ( Float )scr->center_x.w.h - ( Float )scr->scr_left ) / 5.81f ;
}
