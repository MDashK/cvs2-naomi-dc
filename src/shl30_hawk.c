/* Mamahaha, Nakoruru's hawk: a work that follows her about and does what her moves ask of it, by
   act: flies at the opponent, dives, carries her, perches on her arm and waits by her.  It keeps
   the strength of the move that sent it in its pl_color byte, which picks its speeds and times. */
#include "player.h"
#include "pl1e_def.h"

static void shl30_hawk_main( PLAYER_WORK *ew ) ;
static void hawk_init( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void hawk_move( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void hawk_00( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv00_01( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void hawk_00_1( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void hawk_01( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv01_00( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void hawk_01_1( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void hawk_02( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv02_01( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void hawk_02_1( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void hawk_03( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void hawk_03_0( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void hawk_03_1( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv03_02( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void hawk_04( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv04_01( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void hawk_04_1( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv04_02( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void hawk_05( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv05_01( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void hawk_05_1( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv05_02( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void hawk_06( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void hawk_06_0( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void hawk_06_1( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv06_02( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void hawk_07( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv07_01( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void hawk_07_1( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv07_02( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void hawk_07_3( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void hawk_08( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv08_01( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void hawk_08_1( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv08_02( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void hawk_08_3( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void hawk_09( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv09_00( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv09_01( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv09_02( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void hawk_10( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv0a_01( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void hawk_10_1( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv0a_02( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv0a_03( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void hawk_11( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv0b_00( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void hawk_11_1( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void hawk_12( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv0c_01( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void hawk_12_1( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void mv0c_02( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void hawk_12_3( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void hawk_die( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void hawk_free( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static int hawk_11_ck( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static int hawk_01_ck( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static int hawk_03_ck( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static int hawk_04_ck( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static int hawk_01_ck2( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static int hawk_05_ck( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static int hawk_06_ck( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static int hawk_07_ck( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static int hawk_12_ck( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static int hawk_08_ck( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static int hawk_09_ck( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static int hawk_10_ck( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void pet1e_char_set( PLAYER_WORK *ew, Sint8 no ) ;
static void hawk_char_set2( PLAYER_WORK *ew, Sint8 no ) ;
static void hawk_act_set( PLAYER_WORK *ew, Sint8 no ) ;
static int basho_ck( PLAYER_WORK *ew, PLAYER_WORK *w, Uint8 no ) ;
static int hawk_near_ck( PLAYER_WORK *ew, Sint16 x, Sint16 y ) ;
static int hawk_win_ck( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void hawk_side_set( PLAYER_WORK *ew, PLAYER_WORK *w, Uint8 front ) ;
static void pet1e_pos_set( PLAYER_WORK *ew, PLAYER_WORK *w, XYZ *pos, int no ) ;
static int hawk_shot_hit_ck( PLAYER_WORK *ew ) ;
static int hawk_shot_ck( PLAYER_WORK *ew ) ;

/* the places about her it flies to, by the step that asks: x and y from her feet */
static Sint16 hawk_pos_tbl[10] = { 8, 58, -4, 31, 0, 144, 8, 68, 3, 60 } ;

/****************************************************************/
/*			Mamahaha set up to follow her						*/
/****************************************************************/
void shl30_hawk_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 0, 0 ) ) ){
		ew->work_func = shl30_hawk_main ;
		ew->master_w = w ;
		w->ef_w = ew ;
		ew->pl_type = w->pl_type ;
		ew->be_flag = -1 ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = 0 ;
		ew->prio = w->prio ;
		ew->sub_prio = w->sub_prio + 1 ;
		ew->obj_flag = w->obj_flag ;
		ew->col = w->col ;
		ew->scale = w->scale ;
	}
}

/*==============================================================*/
/*			Each frame, drawn as she is; still while the		*/
/*			opponent's hit stops him							*/
/*==============================================================*/
static void shl30_hawk_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew, PLAYER_WORK *w ) = {
		hawk_init,
		hawk_move,
		hawk_die,
		hawk_free
	} ;
	PLAYER_WORK *w = ew->master_w ;
	PLAYER_WORK *em = w->em_w ;

	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	if( em->sa_stop_flag == 0 ) tbl[ew->routine_0]( ew, w ) ;
}

/*==============================================================*/
/*			The first step: her data, its picture, and its		*/
/*			place over her head									*/
/*==============================================================*/
static void hawk_init( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ew->routine_0 ++ ;
	ew->pl_adrs = w->pl_adrs ;
	ew->dir = 0 ;
	hawk_char_set2( ew, 3 ) ;
	ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->xyz = w->xyz ;
	ew->xyz.y.w.h += ( Sint16 )( 128.0f * ew->scale.y ) ;
	ew->disp_flag = 1 ;
	ew->size_top = ew->size_bottom = 16 ;
	ew->size_right = ew->size_left = 32 ;
	ew->trnsl_src = 4 ;
	ew->trnsl_dst = 5 ;
	PL1E_LW( w )->idle_timer = 0 ;
	hawk_move( ew, w ) ;
}

/*==============================================================*/
/*			Its act; gone once her work is another fighter's,	*/
/*			still while a super stops the screen				*/
/*==============================================================*/
static void hawk_move( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *ew, PLAYER_WORK *w ) = {
		hawk_00,
		hawk_01,
		hawk_02,
		hawk_03,
		hawk_04,
		hawk_05,
		hawk_06,
		hawk_07,
		hawk_08,
		hawk_09,
		hawk_10,
		hawk_11,
		hawk_12
	} ;

	if( ew->pl_type != w->pl_type ){
		ew->disp_flag = 0 ;
		hawk_free( ew, w ) ;
		return ;
	}
	if( ew->routine_1 != 6 && pl_sa_freeze_ck() == 1 ) return ;
	ew->disp_flag = w->disp_flag ;
	if( w->elem_disp == 5 ) ew->disp_flag = 0 ;
	ew->obj_flag = w->obj_flag ;
	ew->col = w->col ;
	ew->prio = w->prio ;
	tbl[ew->routine_1]( ew, w ) ;
}

/*==============================================================*/
/*			0: by her, waiting for what her moves ask			*/
/*==============================================================*/
static void hawk_00( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *ew, PLAYER_WORK *w ) = {
		mv00_01,
		hawk_00_1
	} ;

	tbl[ew->routine_2]( ew, w ) ;
}

static void mv00_01( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ew->routine_2 ++ ;
	PL1E_LW( w )->hawk_flag = 1 ;
	PL1E_LW( w )->hawk_act_no = 0 ;
	ew->rl_flag = w->rl_flag ;
	pet1e_char_set( ew, 3 ) ;
	hawk_side_set( ew, w, 1 ) ;
	hawk_00_1( ew, w ) ;
}

static void hawk_00_1( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	XYZ pos ;
	int dx ;

	ew->rl_flag = w->rl_flag ;
	if( w->routine_1 == 4 && w->win_no == 3 ) ew->rl_flag = w->rl_flag ^ 1 ;
	ef_char_move( ew ) ;
	if( hawk_09_ck( ew, w ) ) return ;
	if( hawk_07_ck( ew, w ) ) return ;
	if( hawk_12_ck( ew, w ) ) return ;
	if( hawk_08_ck( ew, w ) ) return ;
	if( hawk_11_ck( ew, w ) ) return ;
	if( hawk_01_ck( ew, w ) ) return ;
	if( hawk_03_ck( ew, w ) ) return ;
	if( hawk_04_ck( ew, w ) ) return ;
	if( hawk_05_ck( ew, w ) ) return ;
	if( hawk_06_ck( ew, w ) ) return ;
	if( hawk_10_ck( ew, w ) ) return ;
	if( basho_ck( ew, w, 4 ) == 0 ){
		pet1e_pos_set( ew, w, &pos, 4 ) ;
		ew->dir = pl30_dir_get( &ew->xyz, &pos ) ;
		pl1e_rate_sub( ew, 120 ) ;
	}
	dx = ew->xyz.x.w.h - w->xyz.x.w.h ;
	if( dx > ( Sint16 )( ew->scale.x * 96.0f ) || dx < ( Sint16 )-( ew->scale.x * 96.0f ) ){
		hawk_act_set( ew, 2 ) ;
		PL1E_LW( w )->hawk_flag = 0 ;
	}
}

/*==============================================================*/
/*			1: flown at the opponent							*/
/*==============================================================*/
static void hawk_01( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *ew, PLAYER_WORK *w ) = {
		mv01_00,
		hawk_01_1
	} ;

	tbl[ew->routine_2]( ew, w ) ;
}

static void mv01_00( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static Sint32 spd_tbl[3 * 2] = {	/* x and y, by the strength */
		-0x40000, -0x40000,
		-0x50000, -0x38000,
		-0x60000, -0x30000
	} ;
	PLAYER_WORK *sw ;

	ew->routine_2 ++ ;
	ew->rl_flag = w->rl_flag ;
	pet1e_char_set( ew, 11 ) ;
	sw = pshl1e_set( ew, 0, 0 ) ;
	ew->ef_w = sw ;
	pl_sound_set( w, 41 ) ;
	pl_rate_clr( ew ) ;
	ew->rate_x = spd_tbl[ew->pl_color * 2] ;
	ew->rate_y = spd_tbl[ew->pl_color * 2 + 1] ;
	if( ew->rl_flag ) ew->rate_x = -ew->rate_x ;
	hawk_01_1( ew, w ) ;
}

static void hawk_01_1( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( hawk_shot_hit_ck( ew ) ) return ;
	ef_char_move( ew ) ;
	pl_rate_add( ew ) ;
	if( w->ground_y >= ew->xyz.y.w.h ){
		ew->xyz.y.w.h = w->ground_y ;
		hawk_act_set( ew, 2 ) ;
	}
}

/*==============================================================*/
/*			2: back to her										*/
/*==============================================================*/
static void hawk_02( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *ew, PLAYER_WORK *w ) = {
		mv02_01,
		hawk_02_1
	} ;

	if( hawk_11_ck( ew, w ) == 0 ) tbl[ew->routine_2]( ew, w ) ;
}

static void mv02_01( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ew->routine_2 ++ ;
	pet1e_char_set( ew, 3 ) ;
	PL1E_LW( w )->hawk_turn_flag = 0 ;
	hawk_02_1( ew, w ) ;
}

static void hawk_02_1( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	XYZ pos ;
	int dx ;

	ef_char_move( ew ) ;
	pet1e_pos_set( ew, w, &pos, 4 ) ;
	ew->dir = pl30_dir_get( &ew->xyz, &pos ) ;
	if( PL1E_LW( w )->hawk_turn_flag == 0 ) pl1e_rate_sub( ew, 120 ) ;
	else pl1e_rate_sub( ew, 300 ) ;
	if( PL1E_LW( w )->hawk_turn_flag == 0 ){
		dx = ew->xyz.x.w.h - w->xyz.x.w.h ;
		if( dx > ( Sint16 )( ew->scale.x * 80.0f ) || dx < ( Sint16 )-( ew->scale.x * 80.0f ) ){
			PL1E_LW( w )->hawk_turn_flag = 1 ;
			pet1e_char_set( ew, 6 ) ;
			if( ew->dir - 16 > 0 ) ew->rl_flag = 0 ;
			else ew->rl_flag = 1 ;
		}
	}
	if( basho_ck( ew, w, 4 ) ) hawk_act_set( ew, 0 ) ;
}

/*==============================================================*/
/*			3: flown up at the opponent, then round him,		*/
/*			shooting											*/
/*==============================================================*/
static void hawk_03( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *ew, PLAYER_WORK *w ) = {
		hawk_03_0,
		hawk_03_1,
		mv03_02
	} ;

	tbl[ew->routine_2]( ew, w ) ;
}

static void hawk_03_0( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static Sint32 spd_tbl[3 * 4] = {	/* x's speed and its change, y's, by the strength */
		-0x90000, 0x2000, -0x50000, 0x2000,
		-0x90000, 0x2000, -0x50000, 0x2000,
		-0x90000, 0x2000, -0x50000, 0x2000
	} ;
	PLAYER_WORK *sw ;

	ew->routine_2 ++ ;
	ew->rl_flag = w->rl_flag ;
	pet1e_char_set( ew, 9 ) ;
	ew->rate_x = spd_tbl[ew->pl_color * 4] ;
	ew->rate_gx = spd_tbl[ew->pl_color * 4 + 1] ;
	ew->rate_y = spd_tbl[ew->pl_color * 4 + 2] ;
	ew->rate_gy = spd_tbl[ew->pl_color * 4 + 3] ;
	if( ew->rl_flag ){
		ew->rate_x = -ew->rate_x ;
		ew->rate_gx = -ew->rate_gx ;
	}
	ew->sub_type = ew->pl_color ;
	sw = pshl1e_set( ew, 1, 0 ) ;
	ew->ef_w = sw ;
	CpSnd_wk_vo_Req( ew, 42 ) ;
	CpSnd_wk_vo_Req( ew, 43 ) ;
	hawk_03_1( ew, w ) ;
}

static void hawk_03_1( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static Uint8 time_tbl[3] = { 40, 60, 80 } ;	/* the frames round him, by the strength */

	ef_char_move( ew ) ;
	pl_rate_add( ew ) ;
	if( hawk_shot_ck( ew ) == 1 ){
		ew->routine_2 ++ ;
		pet1e_char_set( ew, 10 ) ;
		pl_rate_clr( ew ) ;
		if( !ew->rl_flag ) ew->dir = 4 ;
		else ew->dir = 28 ;
		ew->timer0 = time_tbl[ew->pl_color] ;
		ew->timer1 = 20 ;
		PL1E_LW( w )->shot_timer = 20 ;
		return ;
	}
	if( hawk_shot_ck( ew ) == -1 ) hawk_act_set( ew, 2 ) ;
	if( ew->rate_y >= 0 ) hawk_act_set( ew, 2 ) ;
}

static void mv03_02( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	PLAYER_WORK *sw ;
	Sint8 dir = 0 ;
	Sint8 d ;
	XYZ pos ;

	ef_char_move( ew ) ;
	if( ew->timer1 -- == 0 ){
		ew->timer1 = 1 ;
		pos = em->xyz ;
		pos.y.w.h += ( Sint16 )( 64.0f * ew->scale.y ) ;
		ew->dir = pl30_dir_get( &ew->xyz, &pos ) ;
		d = ( dir - ew->dir ) & 31 ;
		if( d - 16 < 0 ) ew->dir ++ ;
		else ew->dir -- ;
	}
	pl1e_rate_sub( ew, 120 ) ;
	if( hawk_shot_ck( ew ) ){
		ew->timer1 = 20 ;
		PL1E_LW( w )->shot_timer = 20 ;
		if( !ew->rl_flag ) ew->dir = 4 ;
		else ew->dir = 28 ;
	}
	switch( PL1E_LW( w )->shot_timer ){
	case 0 :
		break ;
	case 1 :
		if( ew->sub_type ){
			if( em->vitality < 0 ){
				hawk_act_set( ew, 2 ) ;
				return ;
			}
			ew->sub_type -- ;
			sw = pshl1e_set( ew, 1, 1 ) ;
	ew->ef_w = sw ;
			CpSnd_wk_vo_Req( ew, 43 ) ;
		}
	default :
		PL1E_LW( w )->shot_timer -- ;
	}
	if( ew->timer0 -- == 0 ) hawk_act_set( ew, 2 ) ;
}

/*==============================================================*/
/*			4: flown up over her and held there while she		*/
/*			stands												*/
/*==============================================================*/
static void hawk_04( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *ew, PLAYER_WORK *w ) = {
		mv04_01,
		hawk_04_1,
		mv04_02
	} ;

	if( w->routine_0 != 1 || w->routine_1 != 0 ) hawk_act_set( ew, 2 ) ;
	else tbl[ew->routine_2]( ew, w ) ;
}

static void mv04_01( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ew->routine_2 ++ ;
	hawk_side_set( ew, w, 0 ) ;
	ew->rl_flag = w->rl_flag ;
	hawk_04_1( ew, w ) ;
}

static void hawk_04_1( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	XYZ pos ;

	ef_char_move( ew ) ;
	pos = w->xyz ;
	if( !hawk_near_ck( ew, pos.x.w.h + hawk_pos_tbl[4] * ew->scale.x, w->ground_y + hawk_pos_tbl[5] * ew->scale.x ) ){
		pet1e_pos_set( ew, w, &pos, 4 ) ;
		pos.y.w.h = w->ground_y + ( Sint16 )( hawk_pos_tbl[5] * ew->scale.y ) ;
		ew->dir = pl30_dir_get( &ew->xyz, &pos ) ;
		pl1e_rate_sub( ew, 380 ) ;
	}
	if( PL1E_LW( w )->ride_flag ){
		ew->routine_2 ++ ;
		pet1e_char_set( ew, 7 ) ;
	}
}

static void mv04_02( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ef_char_move( ew ) ;
	ew->rl_flag = w->rl_waza ;
	if( hawk_01_ck2( ew, w ) ) return ;
	if( PL1E_LW( w )->ride_flag == 0 ){
		hawk_side_set( ew, w, 1 ) ;
		hawk_act_set( ew, 2 ) ;
		return ;
	}
	ew->xyz.x.w.h = w->xyz.x.w.h ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 88.0f * ew->scale.y ) ;
}

/*==============================================================*/
/*			5: a dive down to the floor and along it			*/
/*==============================================================*/
static void hawk_05( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *ew, PLAYER_WORK *w ) = {
		mv05_01,
		hawk_05_1,
		mv05_02
	} ;

	if( w->routine_0 != 1 || w->routine_1 != 0 ) hawk_act_set( ew, 2 ) ;
	else tbl[ew->routine_2]( ew, w ) ;
}

static void mv05_01( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ew->routine_2 ++ ;
	hawk_side_set( ew, w, 0 ) ;
	ew->rl_flag = w->rl_flag ;
	ew->pl_color = w->atck_level ;
	ew->rate_x = 0xc0000 ;
	ew->rate_gx = -0x20000 ;
	ew->rate_y = -0x48000 ;
	ew->rate_gy = 0 ;
	ew->rate_y = -( ( ( ew->xyz.y.w.h - ( Sint16 )( w->ground_y + 64.0f * ew->scale.y ) ) / 10 ) << 16 ) ;
	if( ew->rl_flag ){
		ew->rate_x = -ew->rate_x ;
		ew->rate_gx = -ew->rate_gx ;
	}
	hawk_05_1( ew, w ) ;
}

static void hawk_05_1( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static Sint32 spd_tbl[3] = { -0x60000, -0x60000, -0x60000 } ;	/* along the floor, by the strength */
	static Sint16 time_tbl[3] = { 23, 24, 25 } ;	/* and for how long */
	PLAYER_WORK *sw ;

	ef_char_move( ew ) ;
	pl_rate_add( ew ) ;
	if( ew->xyz.y.w.h <= w->ground_y + 64.0f * ew->scale.y ){
		ew->xyz.y.w.h = w->ground_y + ( Sint16 )( 48.0f * ew->scale.y ) ;
		ew->routine_2 ++ ;
		pet1e_char_set( ew, 15 ) ;
		pl_rate_clr( w ) ;
		ew->rate_x = spd_tbl[ew->pl_color] ;
		if( ew->rl_flag ) ew->rate_x = -ew->rate_x ;
		ew->timer0 = time_tbl[ew->pl_color] ;
		sw = pshl1e_set( ew, 2, 0 ) ;
	ew->ef_w = sw ;
		CpSnd_wk_vo_Req( ew, 41 ) ;
		ew->timer2 = 0 ;
	}
}

static void mv05_02( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( hawk_shot_hit_ck( ew ) ) return ;
	ef_char_move( ew ) ;
	if( ew->timer2 != 0 ){
		ew->timer2 -- ;
		return ;
	}
	pl_rate_add_x( ew ) ;
	if( ew->timer0 -- == 0 ){
		pl_rate_clr( ew ) ;
		hawk_side_set( ew, w, 1 ) ;
		hawk_act_set( ew, 2 ) ;
	}
}

/*==============================================================*/
/*			6: flown up off the screen while her prayer lasts	*/
/*==============================================================*/
static void hawk_06( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *ew, PLAYER_WORK *w ) = {
		hawk_06_0,
		hawk_06_1,
		mv06_02
	} ;

	if( w->routine_0 != 1 || w->routine_1 != 0 ){
		hawk_act_set( ew, 2 ) ;
		ew->disp_flag = 1 ;
		return ;
	}
	tbl[ew->routine_2]( ew, w ) ;
}

static void hawk_06_0( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ew->routine_2 ++ ;
	ew->rl_flag = w->rl_flag ;
	pet1e_char_set( ew, 3 ) ;
	pl_rate_clr( ew ) ;
	ew->rate_y = 0x60000 ;
	hawk_06_1( ew, w ) ;
}

static void hawk_06_1( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ef_char_move( ew ) ;
	pl_rate_add_y( ew ) ;
	if( w->ground_y + 192.0f * ew->scale.y <= ew->xyz.y.w.h ){
		ew->xyz.y.w.h = w->ground_y + ( Sint16 )( 208.0f * ew->scale.y ) ;
		ew->routine_2 ++ ;
		ew->disp_flag = 0 ;
	}
}

static void mv06_02( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ef_char_move( ew ) ;
	if( PL1E_LW( w )->pray_timer == 0 ){
		hawk_act_set( ew, 2 ) ;
		ew->disp_flag = 1 ;
	}
}

/*==============================================================*/
/*			7: to her hand, for her to hold on to				*/
/*==============================================================*/
static void hawk_07( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *ew, PLAYER_WORK *w ) = {
		mv07_01,
		hawk_07_1,
		mv07_02,
		hawk_07_3
	} ;

	tbl[ew->routine_2]( ew, w ) ;
}

static void mv07_01( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ew->routine_2 ++ ;
	pet1e_char_set( ew, 3 ) ;
	hawk_side_set( ew, w, 0 ) ;
	hawk_07_1( ew, w ) ;
}

static void hawk_07_1( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	XYZ pos ;

	ef_char_move( ew ) ;
	pet1e_pos_set( ew, w, &pos, 0 ) ;
	ew->dir = pl30_dir_get( &ew->xyz, &pos ) ;
	pl1e_rate_sub( ew, 100 ) ;
	if( basho_ck( ew, w, 0 ) ){
		ew->routine_2 ++ ;
		pet1e_char_set( ew, 12 ) ;
	}
}

static void mv07_02( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_2 ++ ;
		pet1e_char_set( ew, 14 ) ;
	}
}

static void hawk_07_3( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ef_char_move( ew ) ;
}

/*==============================================================*/
/*			8: to her other hand								*/
/*==============================================================*/
static void hawk_08( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *ew, PLAYER_WORK *w ) = {
		mv08_01,
		hawk_08_1,
		mv08_02,
		hawk_08_3
	} ;

	tbl[ew->routine_2]( ew, w ) ;
}

static void mv08_01( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ew->routine_2 ++ ;
	pet1e_char_set( ew, 3 ) ;
	hawk_side_set( ew, w, 1 ) ;
	hawk_08_1( ew, w ) ;
}

static void hawk_08_1( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	XYZ pos ;

	ef_char_move( ew ) ;
	pet1e_pos_set( ew, w, &pos, 2 ) ;
	ew->dir = pl30_dir_get( &ew->xyz, &pos ) ;
	pl1e_rate_sub( ew, 100 ) ;
	if( basho_ck( ew, w, 2 ) ){
		ew->routine_2 ++ ;
		pet1e_char_set( ew, 12 ) ;
	}
}

static void mv08_02( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_2 ++ ;
		pet1e_char_set( ew, 13 ) ;
	}
}

static void hawk_08_3( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ef_char_move( ew ) ;
}

/*==============================================================*/
/*			9: held by her, from the start of her move			*/
/*==============================================================*/
static void hawk_09( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *ew, PLAYER_WORK *w ) = {
		mv09_00,
		mv09_01,
		mv09_02
	} ;

	tbl[ew->routine_2]( ew, w ) ;
}

static void mv09_00( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	XYZ pos ;

	ew->routine_2 ++ ;
	ew->rl_flag = w->rl_flag ;
	pet1e_char_set( ew, 14 ) ;
	hawk_side_set( ew, w, 1 ) ;
	pet1e_pos_set( ew, w, &pos, 6 ) ;
	ew->xyz = pos ;
	mv09_01( ew, w ) ;
}

static void mv09_01( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( !Sys->move_stop ){
		ef_char_move( ew ) ;
		if( !w->cg_type == 1 ){
			ew->routine_2 ++ ;
			pet1e_char_set( ew, 16 ) ;
		}
	}
}

static void mv09_02( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ef_char_move( ew ) ;
	if( w->cg_type == 2 ) hawk_act_set( ew, 2 ) ;
}

/*==============================================================*/
/*			10: perched on her arm while she stands idle		*/
/*==============================================================*/
static void hawk_10( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *ew, PLAYER_WORK *w ) = {
		mv0a_01,
		hawk_10_1,
		mv0a_02,
		mv0a_03
	} ;

	if( w->routine_0 != 1 || w->routine_1 || w->routine_2 != 0 || w->stand_flag ){
		PL1E_LW( w )->idle_timer = 0 ;
		hawk_act_set( ew, 2 ) ;
	}
	else tbl[ew->routine_2]( ew, w ) ;
}

static void mv0a_01( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ew->routine_2 ++ ;
	pet1e_char_set( ew, 3 ) ;
	hawk_side_set( ew, w, 1 ) ;
	hawk_10_1( ew, w ) ;
}

static void hawk_10_1( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	XYZ pos ;

	ef_char_move( ew ) ;
	pet1e_pos_set( ew, w, &pos, 8 ) ;
	ew->dir = pl30_dir_get( &ew->xyz, &pos ) ;
	pl1e_rate_sub( ew, 80 ) ;
	if( basho_ck( ew, w, 8 ) ){
		ew->routine_2 ++ ;
		pet1e_char_set( ew, 12 ) ;
	}
}

/* its place on her arm by her idle frame, x and y */
static Sint8 hawk_arm_tbl[7 * 2] = {
	3, 60, 3, 62, 3, 63, 3, 64, 3, 63, 3, 61, 3, 60
} ;

static void mv0a_02( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ef_char_move( ew ) ;
	if( ew->rl_flag == 0 ) ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( hawk_arm_tbl[w->cg_prm * 2] * ew->scale.x ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( hawk_arm_tbl[w->cg_prm * 2] * ew->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( hawk_arm_tbl[w->cg_prm * 2 + 1] * ew->scale.y ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_2 ++ ;
		pet1e_char_set( ew, 8 ) ;
	}
}

static void mv0a_03( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static Uint8 rnd_tbl[32] = {	/* the next picture at random: mostly the same, now and then another */
		1, 1, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0,
		3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	} ;
	Uint8 i ;

	ef_char_move( ew ) ;
	ew->xyz = w->xyz ;
	if( ew->rl_flag == 0 ) ew->xyz.x.w.h += ( Sint16 )( hawk_arm_tbl[w->cg_prm * 2] * ew->scale.x ) ;
	else ew->xyz.x.w.h -= ( Sint16 )( hawk_arm_tbl[w->cg_prm * 2] * ew->scale.x ) ;
	ew->xyz.y.w.h += ( Sint16 )( hawk_arm_tbl[w->cg_prm * 2 + 1] * ew->scale.y ) ;
	if( ew->cg_end_flag < 0 ){
		i = Rnd() & 31 ;
		switch( rnd_tbl[i] ){
		case 0 :
			hawk_char_set2( ew, 8 ) ;
			break ;
		case 1 :
			hawk_char_set2( ew, 17 ) ;
			break ;
		case 2 :
			hawk_char_set2( ew, 14 ) ;
			break ;
		case 3 :
			hawk_char_set2( ew, 18 ) ;
			break ;
		}
	}
}

/*==============================================================*/
/*			11: flown at the opponent from her super combo 9	*/
/*==============================================================*/
static void hawk_11( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *ew, PLAYER_WORK *w ) = {
		mv0b_00,
		hawk_11_1
	} ;

	tbl[ew->routine_2]( ew, w ) ;
}

static void mv0b_00( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static Sint32 spd_tbl[3 * 2] = {	/* x and y, by the strength */
		-0x90000, -0x50000,
		-0x90000, -0x50000,
		-0x90000, -0x50000
	} ;
	PLAYER_WORK *sw ;

	ew->routine_2 ++ ;
	ew->timer2 = 0 ;
	ew->rl_flag = w->rl_flag ;
	pet1e_char_set( ew, 11 ) ;
	sw = pshl1e_set( ew, 4, 0 ) ;
	ew->ef_w = sw ;
	pl_sound_set( w, 41 ) ;
	pl_rate_clr( ew ) ;
	ew->rate_x = spd_tbl[ew->pl_color * 2] ;
	ew->rate_y = spd_tbl[ew->pl_color * 2 + 1] ;
	if( ew->rl_flag ) ew->rate_x = -ew->rate_x ;
	hawk_11_1( ew, w ) ;
}

static void hawk_11_1( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( hawk_shot_hit_ck( ew ) ) return ;
	ef_char_move( ew ) ;
	if( ew->timer2 != 0 ){
		ew->timer2 -- ;
		return ;
	}
	pl_rate_add( ew ) ;
	if( w->ground_y >= ew->xyz.y.w.h ){
		ew->xyz.y.w.h = w->ground_y ;
		ew->ef_w = 0 ;
		hawk_act_set( ew, 2 ) ;
	}
}

/*==============================================================*/
/*			12: to the effect of her third win pose				*/
/*==============================================================*/
static void hawk_12( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	static void ( *tbl[] )( PLAYER_WORK *ew, PLAYER_WORK *w ) = {
		mv0c_01,
		hawk_12_1,
		mv0c_02,
		hawk_12_3
	} ;

	tbl[ew->routine_2]( ew, w ) ;
}

static void mv0c_01( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ew->routine_2 ++ ;
	pet1e_char_set( ew, 3 ) ;
	hawk_side_set( ew, w, 1 ) ;
	hawk_12_1( ew, w ) ;
}

static void hawk_12_1( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	PLAYER_WORK *ef = PL1E_LW( w )->win_ef_w ;
	XYZ pos ;
	int ck ;

	ef_char_move( ew ) ;
	pos = ef->xyz ;
	if( ef->rl_flag == 0 ) pos.x.w.h += ( Sint16 )( 6.0f * ef->scale.x ) ;
	else pos.x.w.h -= ( Sint16 )( 6.0f * ef->scale.x ) ;
	pos.y.w.h += ( Sint16 )( 52.0f * ef->scale.y ) ;
	ew->dir = pl30_dir_get( &ew->xyz, &pos ) ;
	pl1e_rate_sub( ew, 200 ) ;
	ck = hawk_win_ck( ew, w ) ;
	if( ck == 0 ) ew->rl_flag = w->rl_flag ^ 1 ;
	else {
		ew->rl_flag = w->rl_flag ;
		if( ck == 1 ){
			ew->routine_2 ++ ;
			pet1e_char_set( ew, 12 ) ;
		}
	}
}

static void mv0c_02( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_2 ++ ;
		hawk_char_set2( ew, 14 ) ;
	}
}

static void hawk_12_3( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ef_char_move( ew ) ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void hawk_die( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ew->routine_0 ++ ;
	ew->disp_flag = 0 ;
	hawk_free( ew, w ) ;
}

static void hawk_free( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	Push_work( ew ) ;
}

/*==============================================================*/
/*			What her moves ask of it, each to its act: 1 if		*/
/*			asked												*/
/*==============================================================*/
static int hawk_11_ck( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( PL1E_LW( w )->hawk_act_no == 9 ){
		PL1E_LW( w )->hawk_act_no = 0 ;
		PL1E_LW( w )->hawk_flag = 0 ;
		hawk_act_set( ew, 11 ) ;
		ew->pl_color = w->atck_level ;
		return 1 ;
	}
	return 0 ;
}

static int hawk_01_ck( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( PL1E_LW( w )->hawk_act_no == 1 ){
		PL1E_LW( w )->hawk_act_no = 0 ;
		PL1E_LW( w )->hawk_flag = 0 ;
		hawk_act_set( ew, 1 ) ;
		ew->pl_color = w->atck_level ;
		return 1 ;
	}
	return 0 ;
}

static int hawk_03_ck( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( PL1E_LW( w )->hawk_act_no == 2 ){
		PL1E_LW( w )->hawk_act_no = 0 ;
		PL1E_LW( w )->hawk_flag = 0 ;
		hawk_act_set( ew, 3 ) ;
		ew->pl_color = w->atck_level ;
		return 1 ;
	}
	return 0 ;
}

static int hawk_04_ck( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( PL1E_LW( w )->hawk_act_no == 3 ){
		PL1E_LW( w )->hawk_act_no = 0 ;
		PL1E_LW( w )->hawk_flag = 0 ;
		hawk_act_set( ew, 4 ) ;
		ew->pl_color = w->atck_level ;
		return 1 ;
	}
	return 0 ;
}

static int hawk_01_ck2( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( PL1E_LW( w )->hawk_act_no == 1 ){
		PL1E_LW( w )->hawk_act_no = 0 ;
		PL1E_LW( w )->hawk_flag = 0 ;
		hawk_act_set( ew, 1 ) ;
		ew->pl_color = w->atck_level ;
		return 1 ;
	}
	return 0 ;
}

static int hawk_05_ck( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( PL1E_LW( w )->hawk_act_no == 4 ){
		PL1E_LW( w )->hawk_act_no = 0 ;
		PL1E_LW( w )->hawk_flag = 0 ;
		hawk_act_set( ew, 5 ) ;
		ew->pl_color = w->atck_level ;
		return 1 ;
	}
	return 0 ;
}

static int hawk_06_ck( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( PL1E_LW( w )->hawk_act_no == 5 ){
		PL1E_LW( w )->hawk_act_no = 0 ;
		PL1E_LW( w )->hawk_flag = 0 ;
		hawk_act_set( ew, 6 ) ;
		ew->pl_color = w->atck_level ;
		return 1 ;
	}
	return 0 ;
}

static int hawk_07_ck( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( PL1E_LW( w )->hawk_act_no == 6 ){
		PL1E_LW( w )->hawk_act_no = 0 ;
		PL1E_LW( w )->hawk_flag = 0 ;
		hawk_act_set( ew, 7 ) ;
		ew->pl_color = w->atck_level ;
		return 1 ;
	}
	return 0 ;
}

static int hawk_12_ck( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	PL1E_LOCAL *lw = PL1E_LW( w ) ;

	if( lw->hawk_act_no == 10 && lw->win_ef_w && lw->win_ef_step == 2 ){
		PL1E_LW( w )->hawk_act_no = 0 ;
		PL1E_LW( w )->hawk_flag = 0 ;
		hawk_act_set( ew, 12 ) ;
		ew->pl_color = w->atck_level ;
		return 1 ;
	}
	return 0 ;
}

static int hawk_08_ck( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( w->routine_0 == 1 && w->routine_1 == 5 ){
		PL1E_LW( w )->hawk_flag = 0 ;
		hawk_act_set( ew, 8 ) ;
		ew->pl_color = w->atck_level ;
		return 1 ;
	}
	return 0 ;
}

static int hawk_09_ck( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( PL1E_LW( w )->hawk_act_no == 7 ){
		PL1E_LW( w )->hawk_act_no = 0 ;
		PL1E_LW( w )->hawk_flag = 0 ;
		hawk_act_set( ew, 9 ) ;
		ew->pl_color = w->atck_level ;
		return 1 ;
	}
	return 0 ;
}

static int hawk_10_ck( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 0 && !w->stand_flag ){
		if( PL1E_LW( w )->idle_timer ++ > 300 ) PL1E_LW( w )->hawk_act_no = 8 ;
	}
	else PL1E_LW( w )->idle_timer = 0 ;
	if( PL1E_LW( w )->hawk_act_no == 8 ){
		PL1E_LW( w )->hawk_act_no = 0 ;
		PL1E_LW( w )->hawk_flag = 0 ;
		PL1E_LW( w )->idle_timer = 0 ;
		hawk_act_set( ew, 10 ) ;
		ew->pl_color = w->atck_level ;
		return 1 ;
	}
	return 0 ;
}

/*==============================================================*/
/*			Its picture of her data started, unless it is the	*/
/*			one on already; and started again whatever			*/
/*==============================================================*/
static void pet1e_char_set( PLAYER_WORK *ew, Sint8 no )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	if( PL1E_LW( w )->hawk_char_no != no ){
		PL1E_LW( w )->hawk_char_no = no ;
		ef_char_set( ew, tbl, no ) ;
	}
}

static void hawk_char_set2( PLAYER_WORK *ew, Sint8 no )
{
	PLAYER_WORK *w = ew->master_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->pl_adrs->char_adrs ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->pl_adrs->char_adrs ) ;
	PL1E_LW( w )->hawk_char_no = no ;
	ef_char_set( ew, tbl, no ) ;
}

/*==============================================================*/
/*			An act started from its first step					*/
/*==============================================================*/
static void hawk_act_set( PLAYER_WORK *ew, Sint8 no )
{
	ew->routine_1 = no ;
	ew->routine_2 = ew->routine_3 = 0 ;
	ew->ef_w = 0 ;
}

/*==============================================================*/
/*			1 once it is at a place about her					*/
/*==============================================================*/
static int basho_ck( PLAYER_WORK *ew, PLAYER_WORK *w, Uint8 no )
{
	FIXED x, y ;

	if( w->rl_flag == 0 ) x.w.h = w->xyz.x.w.h + ( Sint16 )( hawk_pos_tbl[no] * ew->scale.x ) ;
	else x.w.h = w->xyz.x.w.h - ( Sint16 )( hawk_pos_tbl[no] * ew->scale.x ) ;
	y.w.h = w->xyz.y.w.h + ( Sint16 )( hawk_pos_tbl[no + 1] * ew->scale.y ) ;
	if( ew->xyz.x.w.h - x.w.h < 3 && ew->xyz.x.w.h - x.w.h > -3 ){
		if( ew->xyz.y.w.h - y.w.h < 3 && ew->xyz.y.w.h - y.w.h > -3 ) return 1 ;
	}
	return 0 ;
}

/*==============================================================*/
/*			1 once it is at x and y								*/
/*==============================================================*/
static int hawk_near_ck( PLAYER_WORK *ew, Sint16 x, Sint16 y )
{
	if( ew->xyz.x.w.h - x < 3 && ew->xyz.x.w.h - x > -3 ){
		if( ew->xyz.y.w.h - y < 3 && ew->xyz.y.w.h - y > -3 ) return 1 ;
	}
	return 0 ;
}

/*==============================================================*/
/*			How near it is to her win pose's effect: 1 there,	*/
/*			2 close, 0 not										*/
/*==============================================================*/
static int hawk_win_ck( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	PLAYER_WORK *ef = PL1E_LW( w )->win_ef_w ;
	FIXED x, y ;

	if( ef->rl_flag == 0 ) x.w.h = ef->xyz.x.w.h + ( Sint16 )( 6.0f * ef->scale.x ) ;
	else x.w.h = ef->xyz.x.w.h - ( Sint16 )( 6.0f * ef->scale.x ) ;
	y.w.h = ef->xyz.y.w.h + ( Sint16 )( 52.0f * ef->scale.y ) ;
	if( ew->xyz.x.w.h - x.w.h < 3 && ew->xyz.x.w.h - x.w.h > -3
	 && ew->xyz.y.w.h - y.w.h < 3 && ew->xyz.y.w.h - y.w.h > -3 ) return 1 ;
	if( ew->xyz.x.w.h - x.w.h < 16 && ew->xyz.x.w.h - x.w.h > -16
	 && ew->xyz.y.w.h - y.w.h < 16 && ew->xyz.y.w.h - y.w.h > -16 ) return 2 ;
	return 0 ;
}

/*==============================================================*/
/*			Drawn in front of her (1) or behind					*/
/*==============================================================*/
static void hawk_side_set( PLAYER_WORK *ew, PLAYER_WORK *w, Uint8 front )
{
	if( front == 0 ) ew->sub_prio = -1 ;
	else ew->sub_prio = 1 ;
}

/*==============================================================*/
/*			A place about her, no's of hawk_pos_tbl				*/
/*==============================================================*/
static void pet1e_pos_set( PLAYER_WORK *ew, PLAYER_WORK *w, XYZ *pos, int no )
{
	*pos = w->xyz ;
	if( w->rl_flag == 0 ) pos->x.w.h += ( Sint16 )( hawk_pos_tbl[no] * ew->scale.x ) ;
	else pos->x.w.h -= ( Sint16 )( hawk_pos_tbl[no] * ew->scale.x ) ;
	pos->y.w.h += ( Sint16 )( hawk_pos_tbl[++ no] * ew->scale.y ) ;
}

/*==============================================================*/
/*			1 while its shot's hit stops it						*/
/*==============================================================*/
static int hawk_shot_hit_ck( PLAYER_WORK *ew )
{
	PLAYER_WORK *sw = ew->ef_w ;

	if( sw && sw->be_flag && sw->routine_0 == 1 && sw->pl_type == ew->pl_type && sw->char_side == ew->char_side
	 && ew == sw->ef_w && sw->hit_stop2 ) return 1 ;
	return 0 ;
}

/*==============================================================*/
/*			Its shot: -1 once it has ended, its hit's number	*/
/*			once it hits, 0 else								*/
/*==============================================================*/
static int hawk_shot_ck( PLAYER_WORK *ew )
{
	PLAYER_WORK *sw = ew->ef_w ;

	if( sw && sw->be_flag && sw->pl_type == ew->pl_type && sw->char_side == ew->char_side && ew == sw->ef_w ){
		if( sw->routine_0 >= 2 ) return -1 ;
		if( sw->routine_0 == 1 && sw->att_hit_ok ) return sw->att_hit_ok ;
	}
	return 0 ;
}
