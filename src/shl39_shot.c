/* Chang's shots: his iron ball (0), out from the start, which follows him and goes out by the
   ball's step his frames pick (their front_char), and the shot of his move with the punches pressed
   fast (1), circling him. */
#include "player.h"
#include "ef_char.h"

static void shot_main( PLAYER_WORK *ew ) ;
static void ball_main( PLAYER_WORK *ew ) ;
static void ball_init( PLAYER_WORK *ew ) ;
static void ball_move( PLAYER_WORK *ew ) ;
static void ball_00( PLAYER_WORK *ew ) ;
static void ball_00_0( PLAYER_WORK *ew ) ;
static void ball_00_1( PLAYER_WORK *ew ) ;
static void ball_01( PLAYER_WORK *ew ) ;
static void ball_02( PLAYER_WORK *ew ) ;
static void ball_03( PLAYER_WORK *ew ) ;
static void ball_03_0( PLAYER_WORK *ew ) ;
static void ball_03_1( PLAYER_WORK *ew ) ;
static void ball_03_2( PLAYER_WORK *ew ) ;
static void ball_03_3( PLAYER_WORK *ew ) ;
static void ball_03_4( PLAYER_WORK *ew ) ;
static void ball_04( PLAYER_WORK *ew ) ;
static void ball_04_0( PLAYER_WORK *ew ) ;
static void ball_04_1( PLAYER_WORK *ew ) ;
static void ball_04_2( PLAYER_WORK *ew ) ;
static void ball_04_3( PLAYER_WORK *ew ) ;
static void ball_04_4( PLAYER_WORK *ew ) ;
static void ball_04_5( PLAYER_WORK *ew ) ;
static void ball_04_6( PLAYER_WORK *ew ) ;
static void ball_05( PLAYER_WORK *ew ) ;
static void ball_05_0( PLAYER_WORK *ew ) ;
static void ball_05_1( PLAYER_WORK *ew ) ;
static void ball_05_2( PLAYER_WORK *ew ) ;
static void ball_05_3( PLAYER_WORK *ew ) ;
static void ball_05_4( PLAYER_WORK *ew ) ;
static void ball_06( PLAYER_WORK *ew ) ;
static void ball_06_0( PLAYER_WORK *ew ) ;
static void ball_06_1( PLAYER_WORK *ew ) ;
static void ball_06_2( PLAYER_WORK *ew ) ;
static void ball_06_3( PLAYER_WORK *ew ) ;
static void ball_06_4( PLAYER_WORK *ew ) ;
static void ball_07( PLAYER_WORK *ew ) ;
static void ball_07_0( PLAYER_WORK *ew ) ;
static void ball_07_1( PLAYER_WORK *ew ) ;
static void ball_08( PLAYER_WORK *ew ) ;
static void ball_08_0( PLAYER_WORK *ew ) ;
static void ball_08_1( PLAYER_WORK *ew ) ;
static void ball_08_2( PLAYER_WORK *ew ) ;
static void ball_09( PLAYER_WORK *ew ) ;
static void ball_09_0( PLAYER_WORK *ew ) ;
static void ball_09_1( PLAYER_WORK *ew ) ;
static void ball_09_2( PLAYER_WORK *ew ) ;
static void ball_09_3( PLAYER_WORK *ew ) ;
static void ball_09_4( PLAYER_WORK *ew ) ;
static void ball_10( PLAYER_WORK *ew ) ;
static void ball_11( PLAYER_WORK *ew ) ;
static void ball_12( PLAYER_WORK *ew ) ;
static void ball_13( PLAYER_WORK *ew ) ;
static void ball_14( PLAYER_WORK *ew ) ;
static void ball_15( PLAYER_WORK *ew ) ;
static void ball_15_0( PLAYER_WORK *ew ) ;
static void ball_15_1( PLAYER_WORK *ew ) ;
static void ball_15_2( PLAYER_WORK *ew ) ;
static void ball_16( PLAYER_WORK *ew ) ;
static void ball_17( PLAYER_WORK *ew ) ;
static Uint8 ball_follow_ck( PLAYER_WORK *ew ) ;
static Uint8 ball_far_ck( PLAYER_WORK *ew ) ;
static Uint8 ball_turn_ck( PLAYER_WORK *ew ) ;
static Uint8 ball_hit_ck( PLAYER_WORK *ew ) ;
static Uint8 ball_act_ck( PLAYER_WORK *ew ) ;
static Uint8 ball_act3_ck( PLAYER_WORK *ew ) ;
static Uint8 ball_act4_ck( PLAYER_WORK *ew ) ;
static Uint8 ball_act5_ck( PLAYER_WORK *ew ) ;
static Uint8 ball_act6_ck( PLAYER_WORK *ew ) ;
static Uint8 ball_act9_ck( PLAYER_WORK *ew ) ;
static void ball_catch_pos( PLAYER_WORK *ew ) ;
static void ball_hit( PLAYER_WORK *ew ) ;
static void ball_hit_0( PLAYER_WORK *ew ) ;
static void ball_hit_1( PLAYER_WORK *ew ) ;
static void renda_main( PLAYER_WORK *ew ) ;
static void renda_init( PLAYER_WORK *ew ) ;
static void renda_move( PLAYER_WORK *ew ) ;
static void renda_hit( PLAYER_WORK *ew ) ;
static void chang_free( PLAYER_WORK *ew ) ;
static void ball_char_set( PLAYER_WORK *ew, Uint32 no ) ;
static Sint8 ball_at_ck( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A shot of Chang's set, by its type; his ball is		*/
/*			his shot_w											*/
/****************************************************************/
PLAYER_WORK *shl39_shot_set( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = shot_get( 0, W_SHOT, 0 ) ) ){
		ew->work_func = shot_main ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->type = type ;
		ew->atck_level = w->atck_level ;
		ew->master_id = w->master_id ;
		ew->orig_combo_timer = w->orig_combo_timer ;
		ew->dm_rate = w->dm_rate ;
	}
	if( !type ) w->shot_w = ew ;
	return ew ;
}

/*==============================================================*/
/*			A shot, by its type									*/
/*==============================================================*/
static void shot_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ball_main,
		renda_main
	} ;

	tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			His ball, by step, shown as he is; gone once his	*/
/*			work is another fighter's, still while the other	*/
/*			fighter's sa_stop_flag is set						*/
/*==============================================================*/
static void ball_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ball_init,
		ball_move,
		ball_hit,
		chang_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		shot_free( ew ) ;
		return ;
	}
	ew->disp_flag = w->disp_flag ;
	ew->orig_combo_timer = w->orig_combo_timer ;
	if( w->elem_disp == 5 ) ew->disp_flag = 0 ;
	if( !em->sa_stop_flag ) tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before him, or behind him when his front_char		*/
/*			is 16; at rest (dir 0)								*/
/*--------------------------------------------------------------*/
static void ball_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->be_flag = 1 ;
	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->vitality = 0 ;
	ew->vital_old = ew->vitality ;
	ew->shot_keep_flag = 1 ;
	pl_box_change( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, ew->atck_level ) ;
	if( w->rl_flag == 0 ) ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 64.0f * w->scale.x ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 64.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
	if( w->cg_adrs->front_char == 16 ){
		if( w->rl_flag ) ew->xyz.x.w.h -= 112 ;
		else {
			ew->rate_x = -ew->rate_x ;
			ew->xyz.x.w.h += 112 ;
		}
	}
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale.x = ew->scale.y = ew->scale.z = 1.0f ;
	ew->prio = 3 ;
	ew->sub_prio = -1 ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->be_flag = 2 ;
	ew->disp_flag = 0 ;
	ew->dir = 0 ;
	ew->routine_3 = 0 ;
	ew->size_top = ew->size_bottom = 64 ;
	ew->size_right = ew->size_left = 0x80 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
}

/*--------------------------------------------------------------*/
/*			By its step (dir), drawn at his priority; a			*/
/*			fighter it holds (step 17) kept on it				*/
/*--------------------------------------------------------------*/
static void ball_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ball_00,
		ball_01,
		ball_02,
		ball_03,
		ball_04,
		ball_05,
		ball_06,
		ball_07,
		ball_08,
		ball_09,
		ball_10,
		ball_11,
		ball_12,
		ball_13,
		ball_14,
		ball_15,
		ball_16,
		ball_17
	} ;
	PLAYER_WORK *w = ew->master_w ;

	ew->prio = w->prio ;
	if( ew->dir == 17 && ew->att_hit_ok ){
		ew->att_hit_ok = 0 ;
		ball_catch_pos( ew ) ;
	}
	if( !pl_hitstop_ck( ew ) ) tbl[ew->dir]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Step 0: at rest by him, till his frames move it		*/
/*--------------------------------------------------------------*/
static void ball_00( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ball_00_0,
		ball_00_1
	} ;

	tbl[ew->routine_3]( ew ) ;
}

static void ball_00_0( PLAYER_WORK *ew )
{
	ew->routine_3 ++ ;
	ew->disp_flag = 1 ;
	ew->be_flag = 2 ;
	ball_char_set( ew, 0 ) ;
	ball_00_1( ew ) ;
}

static void ball_00_1( PLAYER_WORK *ew )
{
	if( ball_act6_ck( ew ) ) return ;
	if( ball_act9_ck( ew ) ) return ;
	if( ball_act3_ck( ew ) ) return ;
	if( ball_act5_ck( ew ) ) return ;
	if( ball_act4_ck( ew ) ) return ;
	if( ball_act_ck( ew ) ) return ;
	if( ball_turn_ck( ew ) ) return ;
	if( ball_far_ck( ew ) ) return ;
	if( ball_follow_ck( ew ) ) return ;
	ef_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Step 1: following him								*/
/*--------------------------------------------------------------*/
static void ball_01( PLAYER_WORK *ew )
{
	if( ball_act6_ck( ew ) ) return ;
	if( ball_act9_ck( ew ) ) return ;
	if( ball_act3_ck( ew ) ) return ;
	if( ball_act5_ck( ew ) ) return ;
	if( ball_act4_ck( ew ) ) return ;
	if( ball_act_ck( ew ) ) return ;
	if( ball_turn_ck( ew ) ) return ;
	if( ball_far_ck( ew ) ) return ;
	if( !ball_follow_ck( ew ) ) return ;
	ew->xyz.x.l += ew->rate_x ;
	ef_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Step 2: an animation of his, then at rest			*/
/*--------------------------------------------------------------*/
static void ball_02( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->dir = 0 ;
		ew->routine_3 = 0 ;
	}
}

/*--------------------------------------------------------------*/
/*			Step 3: rolled at the other fighter, then thrown up	*/
/*--------------------------------------------------------------*/
static void ball_03( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ball_03_0,
		ball_03_1,
		ball_03_2,
		ball_03_3,
		ball_03_4
	} ;

	tbl[ew->routine_3]( ew ) ;
}

static void ball_03_0( PLAYER_WORK *ew )
{
#ifdef CVS2_REV2
	ew->routine_3 ++ ;
	ew->be_flag = 1 ;
	ew->hit_end_flag = 0 ;
	ew->att_hit_ok = 0 ;
#else
	if( ball_hit_ck( ew ) ) return ;
	ew->routine_3 ++ ;
#endif
	switch( ew->atck_level ){
	case 0 :
		ew->timer0 = 16 ;
		break ;
	case 1 :
		ew->timer0 = 32 ;
		break ;
	case 2 :
		ew->timer0 = 48 ;
		break ;
	}
	ew->rate_x = 0x60000 ;
	if( !ew->rl_flag ) ew->rate_x = -ew->rate_x ;
#ifndef CVS2_REV2
	ew->be_flag = 1 ;
	ew->hit_end_flag = 0 ;
#endif
	ball_char_set( ew, 10 ) ;
}

static void ball_03_1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;
	Sint16 dx ;

	if( ball_hit_ck( ew ) ) return ;
	ef_char_move( ew ) ;
	if( !ew->cg_type ){
		ew->xyz.x.l += ew->rate_x ;
		if( !( ew->timer0 & 7 ) ) shl39_ef_set( w, 5, 0 ) ;
	}
	dx = em->xyz.x.w.h - ew->xyz.x.w.h ;
	if( -- ew->timer0 == 0 || ( dx < 32 && dx > -32 ) ){
		ew->routine_3 ++ ;
		ball_char_set( ew, ew->atck_level + 11 ) ;
		shl39_ef_set( w, 3, 0 ) ;
		shl39_ef_set( w, 3, 1 ) ;
		shl39_ef_set( w, 3, 2 ) ;
	}
}

static void ball_03_2( PLAYER_WORK *ew )
{
	if( ball_hit_ck( ew ) ) return ;
	ef_char_move( ew ) ;
	if( ew->cg_type ) return ;
	ew->routine_3 ++ ;
	ew->rate_gx = -0x2000 ;
	ew->rate_gy = -0x6000 ;
	switch( ew->atck_level ){
	case 0 :
		ew->rate_x = 0x40000 ;
		ew->rate_y = 0x80000 ;
		break ;
	case 1 :
		ew->rate_x = 0x48000 ;
		ew->rate_y = 0x90000 ;
		break ;
	case 2 :
		ew->rate_x = 0x50000 ;
		ew->rate_y = 0xa0000 ;
		break ;
	}
}

static void ball_03_3( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( ball_hit_ck( ew ) ) return ;
	ef_char_move( ew ) ;
	ew->xyz.y.l += ew->rate_y ;
	ew->rate_y += ew->rate_gy ;
	if( ew->rl_flag != 0 ) ew->xyz.x.l += ew->rate_x ;
	else ew->xyz.x.l -= ew->rate_x ;
	ew->rate_x += ew->rate_gx ;
	if( ew->rate_x < 0 || ew->rate_y < 0 ){
		ew->rate_gx = 0 ;
		ew->rate_x = 0 ;
	}
	if( w->ground_y > ew->xyz.y.w.h ){
		ew->routine_3 ++ ;
		ew->xyz.y.w.h = w->ground_y ;
		ew->xyz.y.w.l = 0 ;
		ball_char_set( ew, 14 ) ;
	}
}

static void ball_03_4( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->dir = 7 ;
		ew->routine_3 = 0 ;
	}
}

/*--------------------------------------------------------------*/
/*			Step 4: thrown off the screen's side, then rolled	*/
/*			back												*/
/*--------------------------------------------------------------*/
static void ball_04( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ball_04_0,
		ball_04_1,
		ball_04_2,
		ball_04_3,
		ball_04_4,
		ball_04_5,
		ball_04_6
	} ;

	tbl[ew->routine_3]( ew ) ;
}

static void ball_04_0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

#ifdef CVS2_REV2
	ew->routine_3 ++ ;
	ew->be_flag = 1 ;
	ew->hit_end_flag = 0 ;
	ew->att_hit_ok = 0 ;
#else
	if( ball_hit_ck( ew ) ) return ;
	ew->routine_3 ++ ;
	ew->be_flag = 1 ;
	ew->hit_end_flag = 0 ;
#endif
	ew->rl_flag = w->rl_flag ;
	ball_char_set( ew, 15 ) ;
}

static void ball_04_1( PLAYER_WORK *ew )
{
	if( ball_hit_ck( ew ) ) return ;
	ef_char_move( ew ) ;
	if( ew->cg_type ) return ;
	ew->routine_3 ++ ;
	ew->rate_y = 0x80000 ;
	ew->rate_gy = -0x6000 ;
	ew->timer0 = 16 ;
	if( ew->rl_flag ) ew->rate_x = ( scr_work.center_x.l - ew->xyz.x.l - 0xe00000 ) / 20 ;
	else ew->rate_x = ( scr_work.center_x.l - ew->xyz.x.l + 0xe00000 ) / 20 ;
}

static void ball_04_2( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( ball_hit_ck( ew ) ) return ;
	ef_char_move( ew ) ;
	ew->xyz.y.l += ew->rate_y ;
	ew->rate_y += ew->rate_gy ;
	ew->xyz.x.l += ew->rate_x ;
	if( w->ground_y > ew->xyz.y.w.h ){
		ew->routine_3 = 6 ;
		ew->xyz.y.w.h = w->ground_y ;
		ew->xyz.y.w.l = 0 ;
		ball_char_set( ew, 20 ) ;
	}
	else if( !ew->timer0 ){
		if( ew->rl_flag ){
			if( ew->xyz.x.l < scr_work.center_x.l - 0xc00000 ){
				ew->routine_3 ++ ;
				ball_char_set( ew, ew->atck_level + 16 ) ;
			}
		}
		else if( ew->xyz.x.l > scr_work.center_x.l + 0xc00000 ){
			ew->routine_3 ++ ;
			ball_char_set( ew, ew->atck_level + 16 ) ;
		}
	}
	else ew->timer0 -- ;
}

static void ball_04_3( PLAYER_WORK *ew )
{
	if( ball_hit_ck( ew ) ) return ;
	ef_char_move( ew ) ;
	if( ew->cg_type ) return ;
	ew->routine_3 ++ ;
	switch( ew->atck_level ){
	case 0 :
		ew->timer0 = 10 ;
		break ;
	case 1 :
		ew->timer0 = 20 ;
		break ;
	case 2 :
		ew->timer0 = 30 ;
		break ;
	}
	ew->timer1 = 4 ;
	ew->rate_x = 0x80000 ;
	if( !ew->rl_flag ) ew->rate_x = -ew->rate_x ;
}

static void ball_04_4( PLAYER_WORK *ew )
{
	if( ball_hit_ck( ew ) ) return ;
	ew->xyz.x.l += ew->rate_x ;
	ef_char_move( ew ) ;
	if( -- ew->timer0 == 0 ){
		ew->routine_3 ++ ;
		ew->rate_y = 0 ;
		ew->rate_gy = -0x6000 ;
	}
}

static void ball_04_5( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( ball_hit_ck( ew ) ) return ;
	ef_char_move( ew ) ;
	ew->xyz.x.l += ew->rate_x ;
	ew->xyz.y.l += ew->rate_y ;
	ew->rate_y += ew->rate_gy ;
	if( w->ground_y > ew->xyz.y.w.h ){
		ew->routine_3 ++ ;
		ew->xyz.y.w.h = w->ground_y ;
		ew->xyz.y.w.l = 0 ;
		ball_char_set( ew, 20 ) ;
	}
}

static void ball_04_6( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->dir = 7 ;
		ew->routine_3 = 0 ;
	}
}

/*--------------------------------------------------------------*/
/*			Step 5: rolled ahead, a hit at a time, then up and	*/
/*			down; still for hit_stop's frames					*/
/*--------------------------------------------------------------*/
static void ball_05( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ball_05_0,
		ball_05_1,
		ball_05_2,
		ball_05_3,
		ball_05_4
	} ;

	if( ew->hit_stop ){
		ew->hit_stop -- ;
		return ;
	}
	tbl[ew->routine_3]( ew ) ;
	if( ew->cg_type && ew->att_hit_ok && ew->timer1 ){
		ew->be_flag = 1 ;
		ew->hit_end_flag = 0 ;
		ew->att_hit_ok = 0 ;
		ew->cg_prm = 0 ;
		ew->timer1 -- ;
	}
}

static void ball_05_0( PLAYER_WORK *ew )
{
#ifdef CVS2_REV2
	ew->routine_3 ++ ;
	ew->be_flag = 1 ;
	ew->hit_end_flag = 0 ;
	ew->att_hit_ok = 0 ;
#else
	if( ball_hit_ck( ew ) ) return ;
	ew->routine_3 ++ ;
#endif
	switch( ew->atck_level ){
	case 0 :
		ew->timer0 = 30 ;
		ew->timer1 = 1 ;
		break ;
	case 1 :
		ew->timer0 = 40 ;
		ew->timer1 = 2 ;
		break ;
	case 2 :
		ew->timer0 = 50 ;
		ew->timer1 = 3 ;
		break ;
	}
	ew->rate_x = 0x40000 ;
	if( !ew->rl_flag ) ew->rate_x = -ew->rate_x ;
#ifndef CVS2_REV2
	ew->be_flag = 1 ;
	ew->hit_end_flag = 0 ;
#endif
	ball_char_set( ew, ew->atck_level + 21 ) ;
}

static void ball_05_1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( ball_hit_ck( ew ) ) return ;
	ef_char_move( ew ) ;
	if( !ew->cg_type ) ew->xyz.x.l += ew->rate_x ;
	if( -- ew->timer0 == 0 || ew->att_hit_ok ){
		ew->routine_3 ++ ;
		ew->rate_x = 0x30000 ;
		ew->rate_gx = -0x1000 ;
		ew->rate_y = 0x60000 ;
		ew->rate_gy = -0x2000 ;
		if( !w->rl_flag ){
			ew->rate_x = -ew->rate_x ;
			ew->rate_gx = -ew->rate_gx ;
		}
		shl39_ef_set( w, 1, 0 ) ;
		ef_se_set( ew, 84 ) ;
	}
}

static void ball_05_2( PLAYER_WORK *ew )
{
	if( ball_hit_ck( ew ) ) return ;
	ef_char_move( ew ) ;
	ew->xyz.x.l += ew->rate_x ;
	ew->rate_x += ew->rate_gx ;
	ew->xyz.y.l += ew->rate_y ;
	ew->rate_y += ew->rate_gy ;
	if( ew->rate_y < 0 ){
		ew->routine_3 ++ ;
		ew->rate_gy = -0x4000 ;
		ball_char_set( ew, 24 ) ;
	}
}

static void ball_05_3( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( ball_hit_ck( ew ) ) return ;
	ef_char_move( ew ) ;
	ew->xyz.y.l += ew->rate_y ;
	ew->rate_y += ew->rate_gy ;
	if( w->ground_y > ew->xyz.y.w.h ){
		ew->routine_3 ++ ;
		ew->xyz.y.w.h = w->ground_y ;
		ew->xyz.y.w.l = 0 ;
		ball_char_set( ew, 25 ) ;
	}
}

static void ball_05_4( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->dir = 7 ;
		ew->routine_3 = 0 ;
	}
}

/*--------------------------------------------------------------*/
/*			Step 6: rolled ahead, then spun for its time, a		*/
/*			hit at a time										*/
/*--------------------------------------------------------------*/
static void ball_06( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ball_06_0,
		ball_06_1,
		ball_06_2,
		ball_06_3,
		ball_06_4
	} ;

	tbl[ew->routine_3]( ew ) ;
}

static void ball_06_0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

#ifdef CVS2_REV2
	ew->routine_3 ++ ;
	ew->be_flag = 2 ;
	ew->hit_end_flag = 0 ;
	ew->att_hit_ok = 0 ;
#else
	if( ball_hit_ck( ew ) ) return ;
	ew->routine_3 ++ ;
#endif
	switch( ew->atck_level ){
	case 0 :
		ew->timer0 = 32 ;
		ew->timer1 = 3 ;
		break ;
	case 1 :
		ew->timer0 = 32 ;
		ew->timer1 = 5 ;
		break ;
	case 2 :
		ew->timer0 = 32 ;
		ew->timer1 = 7 ;
		break ;
	}
#ifndef CVS2_REV2
	ew->be_flag = 2 ;
	ew->hit_end_flag = 0 ;
	ew->att_hit_ok = 0 ;
#endif
	ew->rate_x = 0x40000 ;
	if( !w->rl_flag ) ew->rate_x = -ew->rate_x ;
	ball_char_set( ew, ew->atck_level + 26 ) ;
}

static void ball_06_1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( ball_hit_ck( ew ) ) return ;
	if( !ew->cg_type ) ew->xyz.x.l += ew->rate_x ;
	ef_char_move( ew ) ;
	if( ew->cg_type ) return ;
	if( -- ew->timer0 ) return ;
	ew->routine_3 ++ ;
	ew->be_flag = 1 ;
	ew->timer0 = 120 ;
	switch( ew->atck_level ){
	case 0 :
		ew->rate_x = 0 ;
		ew->rate_gx = 0 ;
		break ;
	case 1 :
		ew->rate_x = 0x8000 ;
		ew->rate_gx = 0 ;
		break ;
	case 2 :
		ew->rate_x = 0x10000 ;
		ew->rate_gx = 0 ;
		break ;
	}
	if( !w->rl_flag ) ew->rate_x = -ew->rate_x ;
	pl_sound_set( w, 42 ) ;
	shl39_ef_set( w, 2, 0 ) ;
}

static void ball_06_2( PLAYER_WORK *ew )
{
	if( ball_hit_ck( ew ) ) return ;
	if( ew->att_hit_ok && !ew->cg_adrs->atck_no && -- ew->timer1 ){
		ew->be_flag = 1 ;
		ew->hit_end_flag = 0 ;
		ew->att_hit_ok = 0 ;
	}
	ef_char_move( ew ) ;
	if( ew->rl_flag ){
		if( ew->xyz.x.l > scr_work.center_x.l - 0xa00000 ) ew->xyz.x.l += ew->rate_x ;
	}
	else if( ew->xyz.x.l < scr_work.center_x.l + 0xa00000 ) ew->xyz.x.l += ew->rate_x ;
	if( -- ew->timer0 == 0 ){
		ew->routine_3 ++ ;
		ball_char_set( ew, 29 ) ;
	}
}

static void ball_06_3( PLAYER_WORK *ew )
{
	if( ball_hit_ck( ew ) ) return ;
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_3 ++ ;
		ball_char_set( ew, 30 ) ;
	}
}

static void ball_06_4( PLAYER_WORK *ew )
{
#ifdef CVS2_REV2
	if( ball_hit_ck( ew ) ) return ;
#endif
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->dir = 7 ;
		ew->routine_3 = 0 ;
	}
}

/*--------------------------------------------------------------*/
/*			Step 7: rolled back to him, then at rest			*/
/*--------------------------------------------------------------*/
static void ball_07( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ball_07_0,
		ball_07_1
	} ;

	tbl[ew->routine_3]( ew ) ;
}

static void ball_07_0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	Sint16 dx ;

	ew->rate_x = 0x40000 ;
	if( w->rl_flag ) dx = w->xyz.x.w.h - ew->xyz.x.w.h - 64 ;
	else dx = w->xyz.x.w.h - ew->xyz.x.w.h + 64 ;
	ew->rl_flag = 1 ;
	if( dx < 0 ){
		ew->rl_flag = 0 ;
		ew->rate_x = -ew->rate_x ;
	}
	ew->routine_3 ++ ;
	ew->be_flag = 2 ;
	ew->timer0 = 0 ;
	ball_char_set( ew, 7 ) ;
}

static void ball_07_1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	Sint16 dx ;

	if( w->rl_flag ) dx = w->xyz.x.w.h - ew->xyz.x.w.h - 64 ;
	else dx = w->xyz.x.w.h - ew->xyz.x.w.h + 64 ;
	if( dx < 16 && dx > -16 ){
		if( ew->dir ){
			ew->dir = 0 ;
			ew->routine_3 = 0 ;
			ew->rate_x = 0 ;
			ew->rl_flag = w->rl_flag ;
		}
	}
	else if( ( dx < 0 && ew->rate_x > 0 ) || ( dx > 0 && ew->rate_x < 0 ) ) ew->routine_3 = 0 ;
	ew->xyz.x.l += ew->rate_x ;
	ef_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Step 8: knocked away, back up and down to the floor	*/
/*--------------------------------------------------------------*/
static void ball_08( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ball_08_0,
		ball_08_1,
		ball_08_2
	} ;

	tbl[ew->routine_3]( ew ) ;
}

static void ball_08_0( PLAYER_WORK *ew )
{
	ew->routine_3 ++ ;
	ef_sound_set( ew, ( random() & 1 ) + 35 ) ;
	ef_sound_set( ew, 37 ) ;
	ew->rate_x = 0x40000 ;
	ew->rate_y = 0x60000 ;
	ew->rate_gy = -0x6000 ;
	if( ew->rl_flag ) ew->rate_x = -ew->rate_x ;
	ew->be_flag = 2 ;
	ball_char_set( ew, 8 ) ;
}

static void ball_08_1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ef_char_move( ew ) ;
	ew->xyz.y.l += ew->rate_y ;
	ew->rate_y += ew->rate_gy ;
	ew->xyz.x.l += ew->rate_x ;
	if( w->ground_y > ew->xyz.y.w.h ){
		ew->routine_3 ++ ;
		ew->xyz.y.w.h = w->ground_y ;
		ew->xyz.y.w.l = 0 ;
		ball_char_set( ew, 9 ) ;
	}
}

static void ball_08_2( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->dir = 7 ;
		ew->routine_3 = 0 ;
	}
}

/*--------------------------------------------------------------*/
/*			Step 9: rolled at the other fighter for its time,	*/
/*			then thrown up										*/
/*--------------------------------------------------------------*/
static void ball_09( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ball_09_0,
		ball_09_1,
		ball_09_2,
		ball_09_3,
		ball_09_4
	} ;

	tbl[ew->routine_3]( ew ) ;
}

static void ball_09_0( PLAYER_WORK *ew )
{
#ifdef CVS2_REV2
	ew->routine_3 ++ ;
	ew->be_flag = 1 ;
	ew->hit_end_flag = 0 ;
	ew->att_hit_ok = 0 ;
#else
	if( ball_hit_ck( ew ) ) return ;
	ew->routine_3 ++ ;
#endif
	ew->rate_x = 0x60000 ;
	if( !ew->rl_flag ) ew->rate_x = -ew->rate_x ;
	ew->timer0 = 60 ;
#ifndef CVS2_REV2
	ew->be_flag = 1 ;
	ew->hit_end_flag = 0 ;
#endif
	ball_char_set( ew, 31 ) ;
}

static void ball_09_1( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;
	Sint16 dx ;

	if( ball_hit_ck( ew ) ) return ;
	ef_char_move( ew ) ;
	if( !ew->cg_type ){
		ew->xyz.x.l += ew->rate_x ;
		if( !( ew->timer0 & 7 ) ) shl39_ef_set( w, 5, 0 ) ;
	}
	dx = em->xyz.x.w.h - ew->xyz.x.w.h ;
	if( -- ew->timer0 == 0 || ( dx < 64 && dx > -64 ) ){
		ew->routine_3 ++ ;
		ball_char_set( ew, 32 ) ;
		shl39_ef_set( w, 3, 0 ) ;
		shl39_ef_set( w, 3, 1 ) ;
		shl39_ef_set( w, 3, 2 ) ;
	}
}

static void ball_09_2( PLAYER_WORK *ew )
{
	if( ball_hit_ck( ew ) ) return ;
	ef_char_move( ew ) ;
	if( ew->cg_type ) return ;
	ew->routine_3 ++ ;
	ew->rate_gx = -0x2000 ;
	ew->rate_gy = -0x6000 ;
	ew->rate_x = 0x30000 ;
	ew->rate_y = 0x90000 ;
}

static void ball_09_3( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ef_char_move( ew ) ;
	ew->xyz.y.l += ew->rate_y ;
	ew->rate_y += ew->rate_gy ;
	if( ew->rl_flag != 0 ) ew->xyz.x.l += ew->rate_x ;
	else ew->xyz.x.l -= ew->rate_x ;
	ew->rate_x += ew->rate_gx ;
	if( ew->rate_x < 0 || ew->rate_y < 0 ){
		ew->rate_gx = 0 ;
		ew->rate_x = 0 ;
	}
	if( w->ground_y > ew->xyz.y.w.h ){
		ew->routine_3 ++ ;
		ew->xyz.y.w.h = w->ground_y ;
		ew->xyz.y.w.l = 0 ;
		ball_char_set( ew, 33 ) ;
	}
}

static void ball_09_4( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->dir = 7 ;
		ew->routine_3 = 0 ;
	}
}

/*--------------------------------------------------------------*/
/*			Steps 10 to 14 and 16: an animation of his, back	*/
/*			to him once his frame's front_char is other			*/
/*--------------------------------------------------------------*/
static void ball_10( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ef_char_move( ew ) ;
	if( w->cg_adrs->front_char != 11 ){
		ew->dir = 7 ;
		ew->routine_3 = 0 ;
	}
}

static void ball_11( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ef_char_move( ew ) ;
	if( w->cg_adrs->front_char != 12 ){
		ew->dir = 7 ;
		ew->routine_3 = 0 ;
	}
}

static void ball_12( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ef_char_move( ew ) ;
	if( w->cg_adrs->front_char != 13 ){
		ew->dir = 7 ;
		ew->routine_3 = 0 ;
	}
}

static void ball_13( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ef_char_move( ew ) ;
	if( w->cg_adrs->front_char != 14 ){
		ew->dir = 7 ;
		ew->routine_3 = 0 ;
	}
}

static void ball_14( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ef_char_move( ew ) ;
	if( w->cg_adrs->front_char != 15 ){
		ew->dir = 7 ;
		ew->routine_3 = 0 ;
	}
}

/*--------------------------------------------------------------*/
/*			Step 15: from behind him, rolled on for its time	*/
/*--------------------------------------------------------------*/
static void ball_15( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ball_15_0,
		ball_15_1,
		ball_15_2
	} ;

	tbl[ew->routine_3]( ew ) ;
}

static void ball_15_0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_3 ++ ;
	ew->xyz = w->xyz ;
	ew->rate_x = 0x10000 ;
	if( w->rl_flag ) ew->xyz.x.w.h -= 112 ;
	else {
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h += 112 ;
	}
	ew->timer0 = 48 ;
	ball_char_set( ew, 38 ) ;
}

static void ball_15_1( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	ew->xyz.x.l += ew->rate_x ;
	if( -- ew->timer0 == 0 ){
		ew->routine_3 ++ ;
		ball_char_set( ew, 46 ) ;
	}
}

static void ball_15_2( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->dir = 0 ;
		ew->routine_3 = 0 ;
	}
}

static void ball_16( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ef_char_move( ew ) ;
	if( w->cg_adrs->front_char != 17 ){
		ew->dir = 7 ;
		ew->routine_3 = 0 ;
	}
}

/*--------------------------------------------------------------*/
/*			Step 17: holding the other fighter, then at rest	*/
/*--------------------------------------------------------------*/
static void ball_17( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->dir = 0 ;
		ew->routine_3 = 0 ;
	}
}

/*--------------------------------------------------------------*/
/*			1 while it follows him: rolled to his side (step	*/
/*			1) once it is out of reach, at rest once in it		*/
/*--------------------------------------------------------------*/
static Uint8 ball_follow_ck( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	Sint16 dist, dx ;

	if( !ew->dir ) dist = 48 ;
	else dist = 32 ;
	if( w->rl_flag ) dx = w->xyz.x.w.h - ew->xyz.x.w.h - 64 ;
	else dx = w->xyz.x.w.h - ew->xyz.x.w.h + 64 ;
	if( dx < dist && dx > -dist ){
		if( ew->dir ){
			ew->dir = 0 ;
			ew->routine_3 = 0 ;
			ew->rate_x = 0 ;
		}
		return 0 ;
	}
	if( ew->dir == 1 ){
		if( ( ew->rate_x < 0 && dx > 0 ) || ( ew->rate_x > 0 && dx < 0 ) ){
			ew->rate_x = 0x18000 ;
			if( dx < 0 ) ew->rate_x = -ew->rate_x ;
			if( ( ew->rl_flag && ew->rate_x > 0 ) || ( !ew->rl_flag && ew->rate_x < 0 ) ) ball_char_set( ew, 1 ) ;
			else ball_char_set( ew, 2 ) ;
			return 1 ;
		}
	}
	else {
		ew->dir = 1 ;
		ew->routine_3 = 0 ;
		ew->rate_x = 0x18000 ;
		if( dx < 0 ) ew->rate_x = -ew->rate_x ;
		if( ( ew->rl_flag && ew->rate_x > 0 ) || ( !ew->rl_flag && ew->rate_x < 0 ) ) ball_char_set( ew, 1 ) ;
		else ball_char_set( ew, 2 ) ;
		return 1 ;
	}
	return 1 ;
}

/*--------------------------------------------------------------*/
/*			1 once it is far from him: rolled back (step 7)		*/
/*--------------------------------------------------------------*/
static Uint8 ball_far_ck( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	Sint16 dx ;

	if( w->rl_flag ) dx = w->xyz.x.w.h - ew->xyz.x.w.h - 64 ;
	else dx = w->xyz.x.w.h - ew->xyz.x.w.h + 64 ;
	if( dx < 64 && dx > -64 ) return 0 ;
	else {
		ew->dir = 7 ;
		ew->routine_3 = 0 ;
		return 1 ;
	}
}

/*--------------------------------------------------------------*/
/*			1 once he has turned: turned with him (step 2)		*/
/*--------------------------------------------------------------*/
static Uint8 ball_turn_ck( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	if( ew->rl_flag != w->rl_flag ){
		ew->rl_flag = w->rl_flag ;
		ew->dir = 2 ;
		ew->routine_3 = 0 ;
		hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
		tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
		ef_char_set( ew, tbl, 3 ) ;
		return 1 ;
	}
	return 0 ;
}

/*--------------------------------------------------------------*/
/*			1 once it is hit, or he is: knocked away (step 8)	*/
/*--------------------------------------------------------------*/
static Uint8 ball_hit_ck( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( ball_at_ck( ew ) ){
		ew->dir = 8 ;
		ew->routine_3 = 0 ;
#ifdef CVS2_REV2
		ew->att_hit_ok = 0 ;
#endif
		ef_at_set( ew, 0, 16 ) ;
		return 1 ;
	}
	if( ew->att_hit_ok == -3 ){
		ew->dir = 8 ;
		ew->routine_1 = 0 ;
		ew->routine_3 = 0 ;
		ew->att_hit_ok = 0 ;
		ef_at_set( ew, 0, 16 ) ;
		pl_se_set( ew, 22 ) ;
		return 1 ;
	}
	if( w->damage_flag ){
		ew->dir = 8 ;
		ew->routine_3 = 0 ;
		return 1 ;
	}
	return 0 ;
}

/*--------------------------------------------------------------*/
/*			1 when his front_char starts a step of his			*/
/*			moves' (the animations 2, the throws 10 to 16)		*/
/*--------------------------------------------------------------*/
static Uint8 ball_act_ck( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	switch( w->cg_adrs->front_char ){
	case 1 :
		ew->dir = 2 ;
		ew->routine_3 = 0 ;
		ball_char_set( ew, 4 ) ;
		return 1 ;
	case 2 :
		ew->dir = 2 ;
		ew->routine_3 = 0 ;
		if( em->pl_type == PL_KIM ) ball_char_set( ew, 40 ) ;
		else ball_char_set( ew, 5 ) ;
		return 1 ;
	case 7 :
		ew->dir = 2 ;
		ew->routine_3 = 0 ;
		ball_char_set( ew, 6 ) ;
		return 1 ;
	case 10 :
		ew->dir = 17 ;
		ew->routine_3 = 0 ;
		ew->be_flag = 1 ;
		ew->hit_end_flag = 0 ;
		ew->att_hit_ok = 0 ;
		ball_char_set( ew, 41 ) ;
		return 1 ;
	case 11 :
		ew->dir = 10 ;
		ew->routine_3 = 0 ;
		ball_char_set( ew, 42 ) ;
		return 1 ;
	case 12 :
		if( w->vitality >= 0 ) return 0 ;
		else {
			ew->dir = 11 ;
			ew->routine_3 = 0 ;
			ball_char_set( ew, 43 ) ;
			return 1 ;
		}
	case 13 :
		ew->dir = 12 ;
		ew->routine_3 = 0 ;
		ball_char_set( ew, 39 ) ;
		return 1 ;
	case 14 :
		ew->dir = 13 ;
		ew->routine_3 = 0 ;
		ball_char_set( ew, 44 ) ;
		return 1 ;
	case 15 :
		ew->dir = 14 ;
		ew->routine_3 = 0 ;
		ball_char_set( ew, 45 ) ;
		return 1 ;
	case 16 :
		ew->dir = 15 ;
		ew->routine_3 = 0 ;
		return 1 ;
	case 17 :
		ew->dir = 16 ;
		ew->routine_3 = 0 ;
		ball_char_set( ew, 47 ) ;
		return 1 ;
	}
	return 0 ;
}

/*--------------------------------------------------------------*/
/*			1 when his frame's front_char is 3, 4, 5, 6 or 9: the	*/
/*			step of that number, at his strength				*/
/*--------------------------------------------------------------*/
static Uint8 ball_act3_ck( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( w->cg_adrs->front_char == 3 ){
		ew->dir = 3 ;
		ew->routine_3 = 0 ;
		ew->atck_level = w->atck_level ;
		return 1 ;
	}
	return 0 ;
}

static Uint8 ball_act4_ck( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( w->cg_adrs->front_char == 4 ){
		ew->dir = 4 ;
		ew->routine_3 = 0 ;
		ew->atck_level = w->atck_level ;
		return 1 ;
	}
	return 0 ;
}

static Uint8 ball_act5_ck( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( w->cg_adrs->front_char == 5 ){
		ew->dir = 5 ;
		ew->routine_3 = 0 ;
		ew->atck_level = w->atck_level ;
		ew->att_hit_ok = 0 ;
		ew->hit_stop = 0 ;
		return 1 ;
	}
	return 0 ;
}

static Uint8 ball_act6_ck( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( w->cg_adrs->front_char == 6 ){
		ew->dir = 6 ;
		ew->routine_3 = 0 ;
		ew->atck_level = w->atck_level ;
		return 1 ;
	}
	return 0 ;
}

static Uint8 ball_act9_ck( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( w->cg_adrs->front_char == 9 ){
		ew->dir = 9 ;
		ew->routine_3 = 0 ;
		ew->atck_level = w->atck_level ;
		return 1 ;
	}
	return 0 ;
}

/*--------------------------------------------------------------*/
/*			The other fighter held on it, by his character		*/
/*--------------------------------------------------------------*/
static void ball_catch_pos( PLAYER_WORK *ew )
{
	static Sint16 pos_tbl[PL_MAX][2] = {
		{ -66, 7 }, { -66, 7 }, { -62, 11 }, { -84, 11 }, { -88, 5 }, { -64, 1 }, { -89, 1 }, { -80, 15 },
		{ -86, 7 }, { -62, 0 }, { -63, 3 }, { -62, 16 }, { -61, 11 }, { -66, 7 }, { -57, 10 }, { -66, 7 },
		{ -60, 0 }, { -50, 0 }, { -61, 9 }, { -73, 11 }, { -56, 11 }, { -73, 5 }, { -59, 4 }, { -65, 0 },
		{ -52, 9 }, { -64, 0 }, { -70, 8 }, { -52, 0 }, { -66, 6 }, { -48, 0 }, { -44, 21 }, { -50, 0 },
		{ -80, 10 }, { -61, 15 }, { -61, 0 }, { -64, 0 }, { -51, 3 }, { -51, 0 }, { -59, 20 }, { -68, 0 },
		{ -57, 0 }, { -56, 0 }, { -73, 10 }, { -49, 12 }, { -53, 23 }, { -66, 7 }, { -64, 0 }, { -48, 5 }
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( !ew->rl_flag ) em->xyz.x.w.h = ew->xyz.x.w.h + pos_tbl[em->pl_type][0] ;
	else em->xyz.x.w.h = ew->xyz.x.w.h - pos_tbl[em->pl_type][0] ;
	em->xyz.y.w.h = ew->xyz.y.w.h - pos_tbl[em->pl_type][1] ;
}

/*==============================================================*/
/*			Its hit, by step									*/
/*==============================================================*/
static void ball_hit( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ball_hit_0,
		ball_hit_1
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			No longer out, see-through							*/
/*--------------------------------------------------------------*/
static void ball_hit_0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	ew->routine_1 ++ ;
	ew->obj_flag |= OBJ_TRNSL ;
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
static void ball_hit_1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	ef_char_move( ew ) ;
}

/*==============================================================*/
/*			The shot of his punches pressed fast, by step; gone	*/
/*			once his work is another fighter's, still while the	*/
/*			other fighter's sa_stop_flag is set					*/
/*==============================================================*/
static void renda_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		renda_init,
		renda_move,
		renda_hit,
		chang_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	if( ew->pl_type != w->pl_type ){
		shot_free( ew ) ;
		return ;
	}
	if( !em->sa_stop_flag ) tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Over him, its hits by strength						*/
/*--------------------------------------------------------------*/
static void renda_init( PLAYER_WORK *ew )
{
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
	ew->shot_keep_flag = 1 ;
	pl_box_change( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, ew->atck_level + 34 ) ;
	ew->obj_flag = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale.x = ew->scale.y = ew->scale.z = 1.0f ;
	ew->xyz = w->xyz ;
	ew->xyz.y.w.h += ( Sint16 )( ew->scale.y * 144.0f ) ;
	ew->prio = 2 ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 64 ;
	ew->size_right = ew->size_left = 0x80 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
}

/*--------------------------------------------------------------*/
/*			Its angle in timer0, a turn in 32 frames, while		*/
/*			his move goes on									*/
/*--------------------------------------------------------------*/
static void renda_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 7 && w->cg_prm < 0 && !w->damage_flag ){
		if( !ew->timer0 ){
			ew->be_flag = 1 ;
			ew->hit_end_flag = 0 ;
		}
		ew->timer0 += 0x800 ;
		ew->xyz = w->xyz ;
		if( w->rl_flag ) ew->xyz.x.l += get_sin( ew->timer0 ) * 112 ;
		else ew->xyz.x.l -= get_sin( ew->timer0 ) * 112 ;
		ew->xyz.y.l += ( Sint32 )( get_sin( 0x2000 - ew->timer0 ) * 48 + ew->scale.y * 0x800000 ) ;
	}
	else {
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/*--------------------------------------------------------------*/
/*			Its hit: on, gone									*/
/*--------------------------------------------------------------*/
static void renda_hit( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
}

/*--------------------------------------------------------------*/
static void chang_free( PLAYER_WORK *ew )
{
	shot_free( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its picture set from his table						*/
/*--------------------------------------------------------------*/
static void ball_char_set( PLAYER_WORK *ew, Uint32 no )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->pl_adrs->char_adrs ) ;
	ef_char_set( ew, tbl, no ) ;
}

/*--------------------------------------------------------------*/
/*			1 when the other fighter's attack meets it, its		*/
/*			sound played										*/
/*--------------------------------------------------------------*/
static Sint8 ball_at_ck( PLAYER_WORK *ew )
{
	static Uint8 se_tbl[20] = {
		0, 1, 2, 4, 5, 6, 8, 9, 10, 12, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;
	HIT_DATA *hd ;

	if( em->cg_adrs->atck_no ){
		HIT_BOX *at = &ew->body_box_tbl0[ew->frame_box->body_box0] ;

		hd = &em->hit_data_tbl[em->cg_adrs->atck_no] ;
		if( box_ck( ew, em, at, &hd->box ) == 1 ){
			if( hd->hit_se != -1 ) pl_se_set( ew, se_tbl[hd->hit_se] ) ;
			return 1 ;
		}
	}
	return 0 ;
}
