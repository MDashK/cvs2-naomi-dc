/* The hit check: each fighter's attack boxes against the other's body boxes, and what a hit does
   to the fighter struck; its damage and gauge (Just Defend, the damage and its rates, the vitality
   and the KO, the super combo gauge); the fighters pushed apart, the shots against each other and
   the fighters, the boxes met, and whether an attack would beat the opponent. */
#include "player.h"
#include "pl08_def.h"

extern Sint8 dbg_flag_ck( Sint8 col, Sint8 row ) ;
extern Sint8 gp_g_timer[] ;
extern const Sint16 pl_stun_reset_tbl[] ;
extern void jd_ef_set( PLAYER_WORK *w ) ;	/* jd_ef.c's, called without its place */
extern const Uint8 dm_pow_tbl[] ;	/* the damage of an attack, by its unk_08 and the attacker's cpu_level */

/* the frames the attacker and the fighter hit stop for, by the attack's unk_10 */
Uint8 hit_stop_tbl[32][2][2] = {
	{ { 0, 0 }, { 0, 0 } },
	{ { 1, 1 }, { 1, 1 } },
	{ { 2, 2 }, { 2, 2 } },
	{ { 3, 3 }, { 3, 3 } },
	{ { 4, 4 }, { 4, 4 } },
	{ { 5, 5 }, { 5, 5 } },
	{ { 6, 6 }, { 6, 6 } },
	{ { 7, 7 }, { 7, 7 } },
	{ { 8, 8 }, { 8, 8 } },
	{ { 9, 9 }, { 9, 9 } },
	{ { 10, 10 }, { 10, 10 } },
	{ { 11, 11 }, { 11, 11 } },
	{ { 12, 12 }, { 12, 12 } },
	{ { 13, 13 }, { 13, 13 } },
	{ { 14, 14 }, { 14, 14 } },
	{ { 15, 15 }, { 15, 15 } },
	{ { 16, 16 }, { 16, 16 } },
	{ { 17, 17 }, { 17, 17 } },
	{ { 18, 18 }, { 18, 18 } },
	{ { 19, 19 }, { 19, 19 } },
	{ { 20, 20 }, { 20, 20 } },
	{ { 21, 21 }, { 21, 21 } },
	{ { 22, 22 }, { 22, 22 } },
	{ { 23, 23 }, { 23, 23 } },
	{ { 24, 24 }, { 24, 24 } },
	{ { 25, 25 }, { 25, 25 } },
	{ { 26, 26 }, { 26, 26 } },
	{ { 27, 27 }, { 27, 27 } },
	{ { 28, 28 }, { 28, 28 } },
	{ { 29, 29 }, { 29, 29 } },
	{ { 30, 30 }, { 30, 30 } },
	{ { 31, 31 }, { 31, 31 } },
} ;
Uint8 hit_dummy_0[12] = { 2, 2, 4, 4, 0, 0, 31, 31, 0, 12, 0, 12 } ;
#ifndef CVS2_REV2	/* the Dreamcast's program has no copy */
Sint32 hit_dummy_1[32] = {
	0, 100, 100, 100, 100, 200, 200, 200, 300, 300, 300, 400, 400, 400, 400, 500,
	500, 500, 500, 1000, 1000, 1000, 1000, 1500, 1500, 1500, 1500, 2000, 2000, 2000, 2000, 3000,
} ;
#endif

HIT_ST hit_st0, hit_st1 ;
Sint8 auto_guard[2] ;
Sint8 no_dm_cnt ;	/* the hits that did something of their own */
Sint8 unk_0C25C8C3 ;	/* set once a hit's damage is made */
Sint16 dm_val ;	/* the damage of the hit being made */
Sint16 hit_damage[2] ;	/* the damage of each side's last hit */
Sint16 total_damage[2] ;	/* the damage of each side's combo */
HIT_DATA *hit_data_p[2] ;	/* the attack that hit each fighter */
Sint16 guard_adj ;	/* the guard's damage */
Sint16 guard_org ;	/* and before its changes */

/* the points of a finishing hit, by its kind and the attack */
static const Sint32 fin_pts_tbl[6][6] = {
	{ 2000, 5000, 10000, 2000, 20000, 40000 },
	{ 5000, 10000, 20000, 5000, 40000, 70001 },
	{ 10000, 20000, 40000, 50001, 80001, 90001 },
	{ 10000, 20000, 40000, 50001, 80001, 90001 },
	{ 10000, 20000, 40000, 50001, 80001, 90001 },
	{ 20000, 40000, 50001, 60001, 90001, 100001 },
} ;

/* the points of a hit, for the attacker */
static const Sint32 at_pts_tbl[8][3] = {
	{ -50, 500, 1001 }, { -50, 500, 1001 }, { -50, 500, 1001 }, { -30, 500, 3001 },
	{ -20, 500, 5001 }, { -20, 500, 5001 }, { -20, 500, 5001 }, { -20, 500, 5001 },
} ;

/* and for the fighter hit */
static const Sint32 dm_pts_tbl[7][3] = {
	{ -500, 50, 101 }, { -500, 50, 101 }, { -500, 50, 101 }, { -300, 50, 201 },
	{ -200, 50, 301 }, { -200, 50, 301 }, { -200, 50, 301 },
} ;


static Sint8 pl_na_check( PLAYER_WORK *w ) ;
static void player_check( void ) ;
static void dist_init( PLAYER_WORK *w ) ;
static void hit_check_sub( PLAYER_WORK *p1, PLAYER_WORK *p2 ) ;
static void hit_checker( PLAYER_WORK *p1, PLAYER_WORK *p2 ) ;
static Sint32 gp_at_sub( PLAYER_WORK *at_w, HIT_DATA *hd, HIT_ST *st ) ;
static Sint32 gp_dm_sub( PLAYER_WORK *at_w, HIT_DATA *hd, PLAYER_WORK *dm_w ) ;
static Sint32 gp_fko_sub( PLAYER_WORK *at_w, HIT_DATA *hd, HIT_ST *st ) ;
static Sint32 gp_at_calc( PLAYER_WORK *w, HIT_ST *st, int k ) ;
static Sint32 gp_dm_calc( PLAYER_WORK *w, int k ) ;
static Sint32 gp_fko_calc( HIT_ST *st, int k ) ;
static void score_add2( PLAYER_WORK *w, Sint32 pts ) ;
static void fko_mark_add( PLAYER_WORK *at_w, HIT_DATA *hd, Sint32 pts ) ;
static void hit_pos_sel( PLAYER_WORK *w ) ;
static void hit_pos_0( PLAYER_WORK *w ) ;
static void hit_pos_1( PLAYER_WORK *w ) ;
static void hit_pos_2( PLAYER_WORK *w ) ;
static void hit_mark_sub( PLAYER_WORK *w ) ;
static void hit_dir_set( PLAYER_WORK *at_w, PLAYER_WORK *dm_w ) ;
static void hit_dir_set2( PLAYER_WORK *at_w, PLAYER_WORK *dm_w ) ;
static void hit_set2( PLAYER_WORK *at_w, PLAYER_WORK *dm_w ) ;
static void hs_timer_set( PLAYER_WORK *at_w, PLAYER_WORK *dm_w ) ;
static void dm_hit_sel( PLAYER_WORK *w ) ;
static void dm_kind_3( PLAYER_WORK *w ) ;
static void dm_kind_4( PLAYER_WORK *w ) ;
static void dm_kind_5( PLAYER_WORK *w ) ;
static void dm_kind_6( PLAYER_WORK *w ) ;
static void dm_kind_7( PLAYER_WORK *w ) ;
static void dm_kind_8( PLAYER_WORK *w ) ;
static void dm_kind_9( PLAYER_WORK *w ) ;
static void dm_kind_10( PLAYER_WORK *w ) ;
static void dm_kind_11( PLAYER_WORK *w ) ;
static void dm_kind_12( PLAYER_WORK *w ) ;
static void dm_kind_13( PLAYER_WORK *w ) ;
static void dm_kind_hd( PLAYER_WORK *w ) ;
static void dm_kind_hd2( PLAYER_WORK *w ) ;
static void dm_kind_5b( PLAYER_WORK *w ) ;
static void dm_kind_49( PLAYER_WORK *w ) ;
static void dm_kind_8b( PLAYER_WORK *w ) ;
static void dm_kind_hd3( PLAYER_WORK *w ) ;
static void dm_kind_hd4( PLAYER_WORK *w ) ;
static void dm_set_guru( PLAYER_WORK *w ) ;
static void dm_kind_hd5( PLAYER_WORK *w ) ;
static void dm_kind_21( PLAYER_WORK *w ) ;
static void dm_kind_24( PLAYER_WORK *w ) ;
static void dm_kind_27( PLAYER_WORK *w ) ;
static void dm_kind_42( PLAYER_WORK *w ) ;
static void dm_kind_13b( PLAYER_WORK *w ) ;
static void dm_kind_30( PLAYER_WORK *w ) ;
static void dm_kind_32( PLAYER_WORK *w ) ;
static void dm_kind_33( PLAYER_WORK *w ) ;
static void dm_kind_hd6( PLAYER_WORK *w ) ;
static void dm_set_land( PLAYER_WORK *w ) ;
static void stun_add( PLAYER_WORK *w ) ;
static void damage_set( PLAYER_WORK *at_w, PLAYER_WORK *dm_w ) ;
static void hit_body4_set( PLAYER_WORK *at_w, PLAYER_WORK *dm_w ) ;
static int grd_enable_ck( PLAYER_WORK *dm_w, PLAYER_WORK *at_w, HIT_DATA *hd ) ;
static void total_calc( PLAYER_WORK *dm_w, HIT_DATA *hd ) ;
static void dm_ko_set( PLAYER_WORK *at_w, PLAYER_WORK *dm_w ) ;
static void pshl_vs_sub( PLAYER_WORK *w1, PLAYER_WORK *w2 ) ;
static void pshl_damage( PLAYER_WORK *w ) ;
static void pshl_pl_hit( PLAYER_WORK *w, PLAYER_WORK *em ) ;
static void oshi_check( PLAYER_WORK *w1, PLAYER_WORK *w2 ) ;
static void kabe_oshi_set( PLAYER_WORK *w1, PLAYER_WORK *w2, Sint16 len ) ;
static void oshi_set( PLAYER_WORK *w1, PLAYER_WORK *w2, Sint16 len, Uint8 dir ) ;
static int hit_range_ck2( PLAYER_WORK *at_w, PLAYER_WORK *dm_w, HIT_BOX *at, HIT_BOX *dm ) ;

/****************************************************************/
/*			The hit check, each frame of the fight				*/
/****************************************************************/
void hit_ck0( void )
{
	pl_work[0].hit_data_adrs = 0 ;
	pl_work[1].hit_data_adrs = 0 ;
	pl_work[0].dm_hit_w = 0 ;
	pl_work[1].dm_hit_w = 0 ;
	pl_work[0].counter_hit = 0 ;
	pl_work[1].counter_hit = 0 ;
	pl_work[0].shot_dm_flag = 0 ;
	pl_work[1].shot_dm_flag = 0 ;
	pl_work[0].no_dm_flag = 0 ;
	pl_work[1].no_dm_flag = 0 ;
#ifdef TARGET_DC
	if( !Sys->dummy_guard[0] ) auto_guard[0] = 0 ;	/* the Dreamcast's keeps them for the other settings */
	if( !Sys->dummy_guard[1] ) auto_guard[1] = 0 ;
#else
	auto_guard[0] = 0 ;
	auto_guard[1] = 0 ;
#endif
	if( pl_work[0].sa_stop_flag == 0 && pl_work[1].sa_stop_flag == 0 ){
		if( Sys->dummy_guard[0] == 2 ) auto_guard[0] = 2 ;
		if( Sys->dummy_guard[1] == 2 ) auto_guard[1] = 2 ;
		if( auto_guard[0] != 0 ) auto_guard[0] -- ;
		if( auto_guard[1] != 0 ) auto_guard[1] -- ;
		dist_init( &pl_work[0] ) ;
		dist_init( &pl_work[1] ) ;
		pshl_pshl_check() ;
		dist_init( &pl_work[0] ) ;
		dist_init( &pl_work[1] ) ;
		player_check() ;
		dist_init( &pl_work[0] ) ;
		dist_init( &pl_work[1] ) ;
		pshl_pl_check() ;
	}
	if( Sys->hit_se_timer ){
		Sys->hit_se_timer -- ;
	} else if( Sys->play_timer == 300 && Sys->first_attack == 0 ){
		Sys->hit_se_timer = 300 ;
		if( Sys->play_mode != PLAY_DEMO ){
			if( pl_work[0].ko_flag == 0 && pl_work[1].ko_flag == 0 ){
				if( na_check() == 1 ) CpSnd_na_vo_Req( 0x8c, 8 ) ;
			}
		}
	}
}

/*==============================================================*/
Sint8 na_check( void )
{
	if( !pl_na_check( &pl_work[0] ) || !pl_na_check( &pl_work[1] ) ) return 0 ;
	return 1 ;
}

/*==============================================================*/
static Sint8 pl_na_check( PLAYER_WORK *w )
{
	if( w->cpu_flag ){
		if( w->pl_type == PL_AKUMA || w->pl_type == PL_RUGAL || w->pl_type == PL_SHIN_GOUKI || w->pl_type == PL_GOD_RUGAL ) return 0 ;
	}
	return 1 ;
}

/*==============================================================*/
static void player_check( void )
{
	pl_ck_sub( &pl_work[0], &pl_work[1] ) ;
	pl_ck_sub( &pl_work[1], &pl_work[0] ) ;
	hit_checker( &pl_work[0], &pl_work[1] ) ;
}

/*==============================================================*/
/*	at_w's attack against dm_w's three body boxes				*/
/*==============================================================*/
void pl_ck_sub( PLAYER_WORK *at_w, PLAYER_WORK *dm_w )
{
	HIT_DATA *hd ;
	Sint16 len ;

	hd = &at_w->hit_data_tbl[at_w->cg_adrs->atck_no] ;
	at_w->hit_box_bit = 0 ;
	if( dm_w->jump_flag != 0 && dm_w->juggle_timer == 0 && hd->max_combo < dm_w->tobi_cnt && at_w->orig_combo_timer == 0 ) return ;
	if( at_w->be_flag != 1 ) return ;
	if( at_w->hit_end_flag != 0 ) return ;
	if( at_w->catch_flag != 0 ) return ;
	if( vs_no_hit_ck( dm_w ) != 1 ) return ;
	if( at_w->all_hit_ok == 0 && dm_w->cg_adrs->guard == -1 ) return ;
	if( at_w->cg_adrs->atck_no != 0 ){
		if( effect_ck( at_w ) == 1 || dm_w->dm_atck_type != hd->atck_type ){
			if( dm_w->frame_box->body_box0 ){
				if( hit_range_ck( at_w, dm_w, &hd->box, &dm_w->body_box_tbl0[dm_w->frame_box->body_box0] ) == 1 ){
					at_w->hit_box_bit += 1 ;
					dm_w->hit_box_pos[0][0] = dm_w->hit_at_x ;
					dm_w->hit_box_pos[0][2] = dm_w->hit_dm_x ;
					len = dm_w->hit_at_x - dm_w->hit_dm_x ;
					if( len < 0 ) len = -len ;
					dm_w->hit_box_len0 = len ;
					dm_w->hit_box_pos[0][1] = dm_w->hit_at_y ;
					dm_w->hit_box_pos[0][3] = dm_w->hit_dm_y ;
					len = dm_w->hit_at_y - dm_w->hit_dm_y ;
					if( len < 0 ) len = -len ;
					dm_w->hit_box_len0 = len + dm_w->hit_box_len0 ;
				}
			}
			if( dm_w->frame_box->body_box1 ){
				if( hit_range_ck( at_w, dm_w, &hd->box, &dm_w->body_box_tbl1[dm_w->frame_box->body_box1] ) == 1 ){
					at_w->hit_box_bit += 2 ;
					dm_w->hit_box_pos[1][0] = dm_w->hit_at_x ;
					dm_w->hit_box_pos[1][2] = dm_w->hit_dm_x ;
					len = dm_w->hit_at_x - dm_w->hit_dm_x ;
					if( len < 0 ) len = -len ;
					dm_w->hit_box_len1 = len ;
					dm_w->hit_box_pos[1][1] = dm_w->hit_at_y ;
					dm_w->hit_box_pos[1][3] = dm_w->hit_dm_y ;
					len = dm_w->hit_at_y - dm_w->hit_dm_y ;
					if( len < 0 ) len = -len ;
					dm_w->hit_box_len1 = len + dm_w->hit_box_len1 ;
				}
			}
			if( dm_w->frame_box->body_box2 ){
				if( hit_range_ck( at_w, dm_w, &hd->box, &dm_w->body_box_tbl2[dm_w->frame_box->body_box2] ) == 1 ){
					at_w->hit_box_bit += 4 ;
					dm_w->hit_box_pos[2][0] = dm_w->hit_at_x ;
					dm_w->hit_box_pos[2][2] = dm_w->hit_dm_x ;
					len = dm_w->hit_at_x - dm_w->hit_dm_x ;
					if( len < 0 ) len = -len ;
					dm_w->hit_box_len2 = len ;
					dm_w->hit_box_pos[2][1] = dm_w->hit_at_y ;
					dm_w->hit_box_pos[2][3] = dm_w->hit_dm_y ;
					len = dm_w->hit_at_y - dm_w->hit_dm_y ;
					if( len < 0 ) len = -len ;
					dm_w->hit_box_len2 = len + dm_w->hit_box_len2 ;
				}
			}
			if( at_w->hit_box_bit ){
				dm_w->hit_data_adrs = hd ;
				dm_w->dm_hit_w = at_w ;
			}
		}
	}
	if( dbg_flag_ck( 0, 6 ) ){
		at_w->hit_box_bit ++ ;
		dm_w->vitality = 0 ;
		hd = &at_w->hit_data_tbl[1] ;
		dm_w->hit_data_adrs = hd ;
		dm_w->dm_hit_w = at_w ;
	}
}

/*==============================================================*/
static void dist_init( PLAYER_WORK *w )
{
	w->hit_box_len0 = 0xffff ;
	w->hit_box_len1 = 0xffff ;
	w->hit_box_len2 = 0xffff ;
	w->hit_box_pos[0][0] = 0xffff ;
	w->hit_box_pos[0][1] = 0xffff ;
	w->hit_box_pos[1][0] = 0xffff ;
	w->hit_box_pos[1][1] = 0xffff ;
	w->hit_box_pos[2][0] = 0xffff ;
	w->hit_box_pos[2][1] = 0xffff ;
}

/*==============================================================*/
int vs_no_hit_ck( PLAYER_WORK *w )
{
	if( w->be_flag == 1 && w->catch_flag == 0 && w->muteki_flag == 0 && w->cc_muteki_timer == 0 && w->muteki_timer == 0 && w->roll_muteki_timer == 0
	 && w->dizzy_flag == 0 && w->cg_adrs->hit_no ) return 1 ;
	return 0 ;
}

/*==============================================================*/
/*	Each side's state before the hits are taken					*/
/*==============================================================*/
static void hit_check_sub( PLAYER_WORK *p1, PLAYER_WORK *p2 )
{
	if( p1->routine_1 != 1 && p1->routine_1 != 3 ){
		hit_st0.routine_1 = p1->routine_1 ;
		hit_st0.routine_2 = p1->routine_2 ;
		hit_st0.routine_3 = p1->routine_3 ;
		hit_st0.atck_level = p1->atck_level ;
		hit_st0.atck_no = p1->cg_adrs->atck_no ;
	}
	if( p2->routine_1 != 1 && p2->routine_1 != 3 ){
		hit_st1.routine_1 = p2->routine_1 ;
		hit_st1.routine_2 = p2->routine_2 ;
		hit_st1.routine_3 = p2->routine_3 ;
		hit_st1.atck_level = p2->atck_level ;
		hit_st1.atck_no = p2->cg_adrs->atck_no ;
	}
}

/*==============================================================*/
/*	The hits taken, and their points							*/
/*==============================================================*/
static void hit_checker( PLAYER_WORK *p1, PLAYER_WORK *p2 )
{
	hit_check_sub( p1, p2 ) ;
	if( p1->be_flag == 1 && p2->be_flag == 1 ){
		if( p1->hit_data_adrs ){
			if( p2->hit_data_adrs ){
				dm_data_set( p1, p2 ) ;
				dm_data_set( p2, p1 ) ;
				gp_at_checker( p1, p2, &hit_st1 ) ;
			} else {
				dm_data_set( p2, p1 ) ;
			}
			gp_at_checker( p2, p1, &hit_st0 ) ;
			return ;
		}
		if( p2->hit_data_adrs ){
			dm_data_set( p1, p2 ) ;
			gp_at_checker( p1, p2, &hit_st1 ) ;
		}
	}
}

/*==============================================================*/
void gp_at_checker( PLAYER_WORK *at_w, PLAYER_WORK *dm_w, HIT_ST *st )
{
	if( dm_w->no_dm_flag ) return ;
	if( dm_w->vitality >= 0 ){
		score_add2( at_w, gp_at_sub( at_w, dm_w->hit_data_adrs, st ) ) ;
	} else if( dm_w->ko_flag == 1 ){
		dm_w->ko_flag = 2 ;
		fko_mark_add( at_w, dm_w->hit_data_adrs, gp_fko_sub( at_w, dm_w->hit_data_adrs, st ) ) ;
	}
	if( dm_w->routine_1 == 1 || dm_w->routine_1 == 3 ){
		if( at_w->routine_1 != 2 || ( dm_w->damage_flag && dm_w->combo_dm_cnt == 1 ) ){
			score_add2( dm_w, gp_dm_sub( at_w, dm_w->hit_data_adrs, dm_w ) ) ;
		}
	}
}

/*==============================================================*/
static Sint32 gp_at_sub( PLAYER_WORK *at_w, HIT_DATA *hd, HIT_ST *st )
{
	if( at_w->orig_combo_timer ) return gp_at_calc( at_w, st, 6 ) ;
	if( hd->kind_of_waza == WAZA_SUPER ){
		switch( at_w->atck_level ){
		case 0 :
		default :
			return gp_at_calc( at_w, st, 4 ) ;
			break ;
		case 1 :
			return gp_at_calc( at_w, st, 5 ) ;
			break ;
		case 2 :
			return gp_at_calc( at_w, st, 7 ) ;
		}
	}
	if( hd->kind_of_waza == WAZA_SPECIAL ) return gp_at_calc( at_w, st, 3 ) ;
	if( hd->kind_of_waza == WAZA_NODEATH ) return gp_at_calc( at_w, st, 3 ) ;
	switch( at_w->atck_level ){
	case 0 :
	default :
		return gp_at_calc( at_w, st, 0 ) ;
		break ;
	case 1 :
		return gp_at_calc( at_w, st, 1 ) ;
		break ;
	case 2 :
		return gp_at_calc( at_w, st, 2 ) ;
	}
}

/*==============================================================*/
static Sint32 gp_dm_sub( PLAYER_WORK *at_w, HIT_DATA *hd, PLAYER_WORK *dm_w )
{
	if( at_w->orig_combo_timer ) return gp_dm_calc( dm_w, 5 ) ;
	if( hd->kind_of_waza == WAZA_SUPER ){
		switch( at_w->atck_level ){
		case 0 :
		default :
			return gp_dm_calc( dm_w, 4 ) ;
			break ;
		case 1 :
			return gp_dm_calc( dm_w, 5 ) ;
			break ;
		case 2 :
			return gp_dm_calc( dm_w, 6 ) ;
		}
	}
	if( hd->kind_of_waza == WAZA_SPECIAL ) return gp_dm_calc( dm_w, 3 ) ;
	if( hd->kind_of_waza == WAZA_NODEATH ) return gp_dm_calc( dm_w, 3 ) ;
	switch( at_w->atck_level ){
	case 0 :
	default :
		return gp_dm_calc( dm_w, 0 ) ;
		break ;
	case 1 :
		return gp_dm_calc( dm_w, 1 ) ;
		break ;
	case 2 :
		return gp_dm_calc( dm_w, 2 ) ;
	}
}

/*==============================================================*/
static Sint32 gp_fko_sub( PLAYER_WORK *at_w, HIT_DATA *hd, HIT_ST *st )
{
	if( at_w->orig_combo_timer ) return gp_fko_calc( st, 4 ) ;
	if( hd->kind_of_waza == WAZA_SUPER ){
		switch( at_w->atck_level ){
		case 0 :
		default :
			return gp_fko_calc( st, 2 ) ;
			break ;
		case 1 :
			return gp_fko_calc( st, 3 ) ;
			break ;
		case 2 :
			return gp_fko_calc( st, 5 ) ;
		}
	}
	if( hd->kind_of_waza == WAZA_SPECIAL ) return gp_fko_calc( st, 1 ) ;
	if( hd->kind_of_waza == WAZA_NODEATH ) return gp_fko_calc( st, 1 ) ;
	else
		return gp_fko_calc( st, 0 ) ;
}

/*==============================================================*/
static Sint32 gp_at_calc( PLAYER_WORK *w, HIT_ST *st, int k )
{
	PLAYER_WORK *em = w->em_w ;
	int i ;

	if( em->guard_break_timer != 0 || em->guard_break_flag != 0 ){
#ifdef CVS2_REV2
		st->routine_1 = em->routine_1 ;	/* the Dreamcast's keeps the state the fighter is in */
		st->routine_2 = em->routine_2 ;
		st->routine_3 = em->routine_3 ;
		st->atck_level = 0 ;
		st->atck_no = 0 ;
		st->guard_flag = 0 ;
#endif
		goto other ;
	}
	if( ( st->guard_flag || st->routine_2 == 13 || st->routine_2 == 18 || ( st->routine_1 == 0 && st->routine_2 == 6 ) )
	 && em->routine_1 != 3 ){
		i = 0 ;
		gp_judge( w, 2 ) ;
	} else if( st->atck_no ){
		i = 2 ;
		gp_judge( w, 0 ) ;
	} else {
other :
		i = 1 ;
		gp_judge( w, 1 ) ;
	}
	return at_pts_tbl[k][i] ;
}

/*==============================================================*/
static Sint32 gp_dm_calc( PLAYER_WORK *w, int k )
{
	int i ;

	if( w->dam_type == -1 && w->routine_1 != 3 && w->vitality >= 0 && w->guard_break_timer == 0 && w->guard_break_flag == 0 ){
		if( gp_g_timer[w->pl_index] <= 8 ){
			i = 2 ;
			gp_judge( w, 0 ) ;
		} else {
			i = 1 ;
			gp_judge( w, 1 ) ;
		}
	} else {
		i = 0 ;
		gp_judge( w, 2 ) ;
	}
	return dm_pts_tbl[k][i] ;
}

/*==============================================================*/
static Sint32 gp_fko_calc( HIT_ST *st, int k )
{
	int i ;

	if( st->routine_2 == 8 ){
		if( st->atck_no ) i = 5 ;
		else i = 4 ;
	} else if( st->routine_2 == 7 ){
		i = 2 ;
	} else if( st->routine_2 == 5 || ( st->routine_2 == 3 && st->routine_3 == 3 ) ){
		i = 1 ;
	} else {
		i = 0 ;
	}
	return fin_pts_tbl[k][i] ;
}

/*==============================================================*/
static void score_add2( PLAYER_WORK *w, Sint32 pts )
{
	pl_gp_calc( w, pts, -1 ) ;
}

/*==============================================================*/
/*	The points of a finishing hit								*/
/*==============================================================*/
static void fko_mark_add( PLAYER_WORK *at_w, HIT_DATA *hd, Sint32 pts )
{
	PLAYER_WORK *em = at_w->em_w ;
	PLAYER_WORK *aw = em->dm_hit_w ;

	Sys->finish_type = 0 ;
	if( at_w->vitality >= 0 && em->vitality < 0 ){
		if( at_w->cpu_flag == 0 ) bonus_finish_set( at_w, pts ) ;
		else pl_gp_calc( em, -pts, -1 ) ;
		at_w->finish_kind = hd->kind_of_waza ;
		if( at_w->finish_kind == 3 ) at_w->finish_kind = 1 ;
		if( at_w->finish_kind == 2 ) Sys->finish_type = at_w->snk_groove + 2 ;
		if( aw->orig_combo_timer ){
			at_w->finish_kind = 4 ;
			Sys->finish_type = at_w->snk_groove + 2 ;
		}
		if( pts > 50000 ){
			at_w->finish_kind = 5 ;
			Sys->finish_type = 1 ;
		}
		if( at_w->pl_type == PL_AKUMA && at_w->pl_sp_kind == 11 && at_w->routine_2 == 8 && at_w->routine_3 == 6 ) Sys->finish_type = 4 ;
		if( at_w->pl_type == PL_SHIN_GOUKI && at_w->pl_sp_kind == 11 && at_w->routine_2 == 8 && at_w->routine_3 == 6 ) Sys->finish_type = 4 ;
		if( at_w->pl_type == PL_EVIL_RYU && at_w->pl_sp_kind == 7 && at_w->routine_2 == 8 && at_w->routine_3 == 6 ) Sys->finish_type = 4 ;
		if( at_w->pl_type == PL_GOD_RUGAL && at_w->pl_sp_kind == 12 && at_w->routine_2 == 8 && at_w->routine_3 == 6 ) Sys->finish_type = 4 ;
	}
}

/*==============================================================*/
/*	at_w's attack has hit dm_w									*/
/*==============================================================*/
void dm_data_set( PLAYER_WORK *at_w, PLAYER_WORK *dm_w )
{
	no_dm_cnt = 0 ;
	damage_set( at_w, dm_w ) ;
#ifndef CVS2_REV2
	sp_point_set( dm_w ) ;
#endif
	if( no_dm_cnt == 0 ){
		dm_calc( at_w, dm_w ) ;
		hs_timer_set( at_w, dm_w ) ;
		hit_dir_set( at_w, dm_w ) ;
		dm_dir_set( at_w, dm_w ) ;
		hit_pos_sel( dm_w ) ;
		hit_dir_set2( at_w, dm_w ) ;
		hit_dummy( dm_w ) ;
	}
#ifdef CVS2_REV2
	sp_point_set( dm_w ) ;	/* on the Dreamcast, last */
#endif
}

/*==============================================================*/
void hit_dummy( PLAYER_WORK *w )
{
#ifndef CVS2_REV2
	HIT_DATA *hd = w->hit_data_adrs ;

	if( 0 ){	/* left out */
		hd->atck_type = 0 ;
	}
#endif
}

/*==============================================================*/
/*	The hit's place, from the body box it hit nearest			*/
/*==============================================================*/
static void hit_pos_sel( PLAYER_WORK *w )
{
	if( w->hit_box_len1 > w->hit_box_len0 ){
		if( w->hit_box_len2 > w->hit_box_len0 ) hit_pos_0( w ) ;
		else hit_pos_2( w ) ;
	} else if( w->hit_box_len1 < w->hit_box_len2 ){
		hit_pos_1( w ) ;
	} else {
		hit_pos_2( w ) ;
	}
	w->hit_pos_cnt ++ ;
}

/*==============================================================*/
static void hit_pos_0( PLAYER_WORK *w )
{
	w->hit_at_x = w->hit_box_pos[0][0] ;
	w->hit_dm_x = w->hit_box_pos[0][2] ;
	w->hit_at_y = w->hit_box_pos[0][1] ;
	w->hit_dm_y = w->hit_box_pos[0][3] ;
	hit_mark_sub( w ) ;
}

/*==============================================================*/
static void hit_pos_1( PLAYER_WORK *w )
{
	w->hit_at_x = w->hit_box_pos[1][0] ;
	w->hit_dm_x = w->hit_box_pos[1][2] ;
	w->hit_at_y = w->hit_box_pos[1][1] ;
	w->hit_dm_y = w->hit_box_pos[1][3] ;
	hit_mark_sub( w ) ;
}

/*==============================================================*/
static void hit_pos_2( PLAYER_WORK *w )
{
	w->hit_at_x = w->hit_box_pos[2][0] ;
	w->hit_dm_x = w->hit_box_pos[2][2] ;
	w->hit_at_y = w->hit_box_pos[2][1] ;
	w->hit_dm_y = w->hit_box_pos[2][3] ;
	hit_mark_sub( w ) ;
}

/*==============================================================*/
/*	The hit's sound and its mark, half way between the boxes	*/
/*==============================================================*/
static void hit_mark_sub( PLAYER_WORK *w )
{
	HIT_DATA *hd = w->hit_data_adrs ;
	Sint16 x, y ;

	if( hd->quake_no >= 0 ) quake_set( hd->quake_no ) ;
	x = ( w->hit_at_x - w->hit_dm_x ) / 2 + w->hit_dm_x ;
	y = ( w->hit_at_y - w->hit_dm_y ) / 2 + w->hit_dm_y ;
	w->hit_mark_x = x ;
	w->hit_mark_y = y ;
	if( w->dam_type < 0 ){
		if( w->guard_break_flag == 0 ){
			if( hd->hit_mark >= 0 ) ef_guard_set( w ) ;
			pl_guard_sd( w ) ;
		} else {
			ef_gcrush_set( w ) ;
		}
	} else {
		if( hd->hit_mark >= 0 ) ef_hit_set( w ) ;
		if( hd->hit_se != -1 ) dm_se_req( w, hd->hit_se ) ;
	}
}

/*==============================================================*/
static void hit_dir_set( PLAYER_WORK *at_w, PLAYER_WORK *dm_w )
{
	PLAYER_WORK *mw = at_w->master_w ;
	HIT_DATA *hd = dm_w->hit_data_adrs ;

	if( effect_ck( at_w ) == 1 ){
		dm_w->shot_dm_flag = 1 ;
		if( hd->kind_of_waza == WAZA_SUPER ){
			mw->shot_hit_ok = 2 ;
			dm_w->shot_hit_ok = -2 ;
		} else {
			mw->shot_hit_ok = 1 ;
			dm_w->shot_hit_ok = -1 ;
		}
	}
}

/*==============================================================*/
static void hit_dir_set2( PLAYER_WORK *at_w, PLAYER_WORK *dm_w )
{
	PLAYER_WORK *mw = at_w->master_w ;
	HIT_DATA *hd = dm_w->hit_data_adrs ;

	if( dm_w->dam_type == -1 ){
		at_w->att_hit_ok = -1 ;
		if( effect_ck( at_w ) == 1 ){
			if( hd->kind_of_waza == WAZA_SUPER ) mw->shot_hit_ok = -2 ;
			else mw->shot_hit_ok = -1 ;
		}
	}
}

/*==============================================================*/
static void hit_set2( PLAYER_WORK *at_w, PLAYER_WORK *dm_w )
{
	no_guard_set( at_w, dm_w ) ;
	hit_dir_set( at_w, dm_w ) ;
	dm_dir_set( at_w, dm_w ) ;
	hit_dir_set2( at_w, dm_w ) ;
}

/*==============================================================*/
/*	The frames each side stops for at the hit					*/
/*==============================================================*/
static void hs_timer_set( PLAYER_WORK *at_w, PLAYER_WORK *dm_w )
{
	HIT_DATA *hd = dm_w->hit_data_adrs ;
	Uint8 *p ;
	Uint8 at, dm ;

	if( hd->hit_stop_no >= 0 ){
		if( dm_w->dam_type != -1 ) p = hit_stop_tbl[hd->hit_stop_no][0] ;
		else p = hit_stop_tbl[hd->hit_stop_no][1] ;
		at = p[0] ;
		dm = p[1] ;
		if( dm_w->guard_break_flag ){
			if( at < 16 ) at = 16 ;
			if( dm < 16 ) dm = 16 ;
		}
		at_w->hit_stop = at ;
		dm_w->hit_stop = dm ;
	} else {
		at_w->hit_stop = 0 ;
		dm_w->hit_stop = 0 ;
	}
	if( at_w->orig_combo_timer != 0 ){
		at_w->hit_stop = at_w->hit_stop / 2 ;
		dm_w->hit_stop = dm_w->hit_stop / 2 ;
	}
}

/*==============================================================*/
/*	dm_w takes the hit: its reaction, its stun and the combo	*/
/*==============================================================*/
void no_guard_set( PLAYER_WORK *at_w, PLAYER_WORK *dm_w )
{
	static void ( *dm_jmp[] )( PLAYER_WORK *w, HIT_DATA *hd ) = {
		dm_hit_sel, dm_hit_sel, dm_hit_sel, dm_kind_3, dm_kind_4,
		dm_kind_5, dm_kind_6, dm_kind_7, dm_kind_8, dm_kind_9,
		dm_kind_10, dm_kind_11, dm_kind_12, dm_kind_13, dm_kind_hd2,
		dm_kind_hd5, dm_kind_5b, dm_kind_8b, dm_kind_hd5, dm_kind_hd3,
		dm_kind_hd3, dm_kind_21, dm_kind_hd3, dm_kind_hd3, dm_kind_24,
		dm_kind_hd5, dm_set_guru, dm_kind_hd5, dm_kind_hd5, dm_kind_hd5,
		dm_kind_30, dm_kind_hd5, dm_kind_32, dm_kind_33, dm_kind_33,
		dm_kind_hd3, dm_kind_hd3, dm_kind_hd4, dm_hit_sel, dm_kind_hd6,
		dm_kind_hd3, dm_kind_hd3, dm_kind_42, dm_kind_hd, dm_kind_hd,
		dm_kind_hd, dm_kind_hd, dm_kind_hd, dm_set_land, dm_kind_49
	} ;
	static void ( *dm_piyo_jmp[] )( PLAYER_WORK *w, HIT_DATA *hd ) = {
		dm_kind_12, dm_kind_12, dm_kind_12, dm_kind_12, dm_kind_12,
		dm_kind_12, dm_kind_12, dm_kind_12, dm_kind_12, dm_kind_12,
		dm_kind_12, dm_kind_12, dm_kind_12, dm_kind_13, dm_kind_hd2,
		dm_kind_13, dm_kind_13, dm_kind_13, dm_kind_hd5, dm_kind_21,
		dm_kind_21, dm_kind_21, dm_kind_24, dm_kind_24, dm_kind_24,
		dm_kind_hd5, dm_set_guru, dm_kind_27, dm_kind_hd5, dm_kind_13,
		dm_kind_30, dm_kind_hd5, dm_kind_32, dm_kind_13, dm_kind_13,
		dm_kind_27, dm_kind_27, dm_kind_hd4, dm_kind_13, dm_kind_hd6,
		dm_kind_42, dm_kind_42, dm_kind_42, dm_kind_hd, dm_kind_hd,
		dm_kind_hd, dm_kind_hd, dm_kind_hd, dm_set_land, dm_set_guru
	} ;
	PLAYER_WORK *w = at_w ;
	HIT_DATA *hd = dm_w->hit_data_adrs ;

	if( effect_ck( at_w ) == 1 ) w = at_w->master_w ;
	if( !Sys->first_attack ){
		Sys->first_attack = dm_w->master_id + 1 ;
		if( w->cpu_flag ) w->em_w->first_dm_cnt ++ ;
	}
	dm_cnt_calc( w, dm_w ) ;
	dm_w->damage_flag = 1 ;
	dm_w->reversal_ok = 0 ;
	if( dm_w->atck_flag != 0 && dm_w->frame_act->yoke_no >= 0 ){
		dm_w->counter_hit = 1 ;
		dm_w->counter_bonus = 1 ;
		pl_se72_set( dm_w ) ;
	}
	if( dm_w->dm_routine_1 == 0 && dm_w->dm_routine_2 == 16 ){
		dm_w->counter_hit = 1 ;
		dm_w->counter_bonus = 1 ;
		pl_se72_set( dm_w ) ;
	}
#ifdef TARGET_DC
	if( dm_w->counter_hit == 0 ){
		switch( Sys->counter_mode[dm_w->pl_index] ){
		case 2 :
			if( Rnd() & 1 ) break ;
		case 1 :
			if( dm_w->dm_routine_1 == 1 || dm_w->dm_routine_1 == 3 ) break ;
			dm_w->counter_hit = 1 ;
			dm_w->counter_bonus = 1 ;
			pl_se72_set( dm_w ) ;
		case 0 :
			break ;
		}
	}
#endif
	stun_add( dm_w ) ;
	if( dm_w->vitality < 0 ){
		dm_calc_die( dm_w ) ;
		return ;
	} else if( Sys->play_timer < 300 && Sys->hit_se_timer == 0 && ( hd->kind_of_waza != WAZA_NORMAL || at_w->orig_combo_timer ) ){
		Sys->hit_se_timer = 300 ;
		if( Sys->play_mode != PLAY_DEMO ){
			if( pl_work[0].ko_flag == 0 && pl_work[1].ko_flag == 0 ){
				if( na_check() == 1 ) CpSnd_na_vo_Req( 0x8d, 8 ) ;
			}
		}
	}
	dm_w->ukemi_ng = hd->ukemi_ng ;
	if( hd->slow_no ) dm_slow_set( dm_w, hd->slow_no ) ;
	if( hd->kind_of_waza == WAZA_SUPER ){
		dm_w->ukemi_ng = 1 ;
		Vib_req( dm_w->pl_index, 5 ) ;
	}
	if( hd->kind_of_waza == WAZA_SPECIAL ) Vib_req( dm_w->pl_index, 4 ) ;
	if( hd->kind_of_waza == WAZA_NODEATH ) Vib_req( dm_w->pl_index, 4 ) ;
#ifdef CVS2_REV2
	if( hd->kind_of_waza == WAZA_NORMAL ) Vib_req( dm_w->pl_index, 3 ) ;
#else
	if( hd->kind_of_waza == WAZA_NORMAL && at_w->atck_level ) Vib_req( dm_w->pl_index, 3 ) ;
#endif
	if( dm_w->dizzy_flag != 0 || dm_w->jump_flag ) dm_piyo_jmp[hd->reaction]( dm_w, hd ) ;
	else dm_jmp[hd->reaction]( dm_w, hd ) ;
	if( dm_w->dam_type == 12 ){
		if( dm_w->ko_flag == 0 ){
			pl_sound54_set( dm_w ) ;
			pl_sound_set( dm_w, ( Rnd() & 1 ) + 2 ) ;
		}
	} else if( dm_w->down_flag != 0 ){
		if( dm_w->ko_flag == 0 ){
			pl_sound54_set( dm_w ) ;
			pl_sound_set( dm_w, ( Rnd() & 1 ) + 2 ) ;
		}
	} else {
		dm_hit_voice_req( dm_w ) ;
	}
}

/*==============================================================*/
/*	The hit has beaten dm_w, or caught it in the air			*/
/*==============================================================*/
void dm_calc_die( PLAYER_WORK *dm_w )
{
	static void ( *dm_air_jmp[] )( PLAYER_WORK *w ) = {
		dm_kind_13b, dm_kind_13b, dm_kind_13b, dm_kind_13b, dm_kind_13b,
		dm_kind_13b, dm_kind_13b, dm_kind_13b, dm_kind_13b, dm_kind_13b,
		dm_kind_13b, dm_kind_13b, dm_kind_13b, dm_kind_13b, dm_kind_13b,
		dm_kind_13b, dm_kind_13b, dm_kind_13b, dm_kind_hd5, dm_kind_21,
		dm_kind_21, dm_kind_21, dm_kind_24, dm_kind_24, dm_kind_24,
		dm_kind_hd5, dm_set_guru, dm_kind_27, dm_kind_hd5, dm_kind_hd5,
		dm_kind_30, dm_kind_hd5, dm_kind_32, dm_kind_13b, dm_kind_13b,
		dm_kind_27, dm_kind_27, dm_kind_24, dm_kind_13, dm_kind_13,
		dm_kind_42, dm_kind_42, dm_kind_42, dm_kind_hd, dm_kind_hd,
		dm_kind_hd, dm_kind_hd, dm_kind_hd, dm_kind_13b, dm_kind_49
	} ;
	HIT_DATA *hd = dm_w->hit_data_adrs ;

	Vib_req( dm_w->pl_index, 5 ) ;
	if( dm_w->jump_flag == 0 && ( dm_w->guard_flag || hd->reaction == 33 || hd->reaction == 34 ) ){
		dm_w->stand_flag = 0 ;
		dm_w->down_flag = 1 ;
		dm_w->muteki_flag = 1 ;
		dm_w->dam_type = 34 ;
		dm_sub_set( dm_w ) ;
		dm_cry2_req( dm_w ) ;
		if( hd->slow_no ) dm_slow_set( dm_w, hd->slow_no ) ;
	} else {
		dm_w->down_flag = 1 ;
		dm_w->damage_flag = 1 ;
		dm_w->guard_break_flag = 0 ;
		dm_w->dam_type = hd->reaction ;
		if( hd->slow_no ) dm_slow_set( dm_w, hd->slow_no ) ;
		dm_air_jmp[hd->reaction]( dm_w ) ;
		dm_cry_req( dm_w ) ;
	}
}

/*==============================================================*/
/*	The reactions, by the hit's unk_0d							*/
/*==============================================================*/
static void dm_hit_sel( PLAYER_WORK *w )
{
	HIT_DATA *hd = w->hit_data_adrs ;

	if( w->hit_box_len0 < w->hit_box_len1 ){
		if( hd->reaction == 0 ) dm_kind_3( w ) ;
		else if( hd->reaction == 1 ) dm_kind_4( w ) ;
		else dm_kind_5( w ) ;
	} else {
		if( hd->reaction == 0 ) dm_kind_6( w ) ;
		else if( hd->reaction == 1 ) dm_kind_7( w ) ;
		else dm_kind_8( w ) ;
	}
}

/*==============================================================*/
static void dm_kind_3( PLAYER_WORK *w )
{
	if( w->stand_flag == 0 ){
		w->dam_type = 3 ;
		dm_sub_set( w ) ;
	} else {
		dm_kind_9( w ) ;
	}
}

/*==============================================================*/
static void dm_kind_4( PLAYER_WORK *w )
{
	if( w->stand_flag == 0 ){
		w->dam_type = 4 ;
		dm_sub_set( w ) ;
	} else {
		dm_kind_10( w ) ;
	}
}

/*==============================================================*/
static void dm_kind_5( PLAYER_WORK *w )
{
	if( w->stand_flag == 0 ){
		w->dam_type = 5 ;
		dm_sub_set( w ) ;
	} else {
		dm_kind_11( w ) ;
	}
}

/*==============================================================*/
static void dm_kind_6( PLAYER_WORK *w )
{
	if( w->stand_flag == 0 ){
		w->dam_type = 6 ;
		dm_sub_set( w ) ;
	} else {
		dm_kind_9( w ) ;
	}
}

/*==============================================================*/
static void dm_kind_7( PLAYER_WORK *w )
{
	if( w->stand_flag == 0 ){
		w->dam_type = 7 ;
		dm_sub_set( w ) ;
	} else {
		dm_kind_10( w ) ;
	}
}

/*==============================================================*/
static void dm_kind_8( PLAYER_WORK *w )
{
	if( w->stand_flag == 0 ){
		w->dam_type = 8 ;
		dm_sub_set( w ) ;
	} else {
		dm_kind_11( w ) ;
	}
}

/*==============================================================*/
static void dm_kind_9( PLAYER_WORK *w )
{
	w->dam_type = 9 ;
	dm_sub_set( w ) ;
}

/*==============================================================*/
static void dm_kind_10( PLAYER_WORK *w )
{
	w->dam_type = 10 ;
	dm_sub_set( w ) ;
}

/*==============================================================*/
static void dm_kind_11( PLAYER_WORK *w )
{
	w->dam_type = 11 ;
	dm_sub_set( w ) ;
}

/*==============================================================*/
static void dm_kind_12( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	HIT_DATA *hd = w->hit_data_adrs ;

	if( em->orig_combo_timer == 0 ) w->down_flag = 0 ;
	if( w->dizzy_flag != 0 || hd->kind_of_waza != WAZA_NORMAL || w->vitality < 0 || w->down_flag != 0 ) dm_kind_13( w ) ;
	else w->dam_type = 12 ;
}

/*==============================================================*/
static void dm_kind_13( PLAYER_WORK *w )
{
	w->down_flag = 1 ;
	w->dam_type = 13 ;
}

/*==============================================================*/
static void dm_kind_hd( PLAYER_WORK *w )
{
	HIT_DATA *hd = w->hit_data_adrs ;

	w->down_flag = 1 ;
	w->dam_type = hd->reaction ;
}

/*==============================================================*/
static void dm_kind_hd2( PLAYER_WORK *w )
{
	HIT_DATA *hd = w->hit_data_adrs ;

	w->down_flag = 1 ;
	w->dam_type = hd->reaction ;
}

/*==============================================================*/
static void dm_kind_5b( PLAYER_WORK *w )
{
	w->stand_flag = 0 ;
	w->dam_type = 5 ;
}

/*==============================================================*/
static void dm_kind_49( PLAYER_WORK *w )
{
	w->stand_flag = 0 ;
	w->dam_type = 49 ;
}

/*==============================================================*/
static void dm_kind_8b( PLAYER_WORK *w )
{
	w->stand_flag = 0 ;
	w->dam_type = 8 ;
}

/*==============================================================*/
static void dm_kind_hd3( PLAYER_WORK *w )
{
	HIT_DATA *hd = w->hit_data_adrs ;

	w->dam_type = hd->reaction ;
}

/*==============================================================*/
static void dm_kind_hd4( PLAYER_WORK *w )
{
	HIT_DATA *hd = w->hit_data_adrs ;

	w->stand_flag = 0 ;
	w->dm_hold_flag = 1 ;
	w->muteki_timer = 2 ;
	w->tobi_cnt = 0 ;
	w->dam_type = hd->reaction ;
}

/*==============================================================*/
static void dm_set_guru( PLAYER_WORK *w )
{
	pl_down_se_set( w ) ;
	dm_kind_hd5( w ) ;
	w->dam_type = 26 ;
}

/*==============================================================*/
static void dm_kind_hd5( PLAYER_WORK *w )
{
	HIT_DATA *hd = w->hit_data_adrs ;

	w->down_flag = 1 ;
	w->dam_type = hd->reaction ;
}

/*==============================================================*/
static void dm_kind_21( PLAYER_WORK *w )
{
	w->down_flag = 1 ;
	w->dam_type = 21 ;
}

/*==============================================================*/
static void dm_kind_24( PLAYER_WORK *w )
{
	w->down_flag = 1 ;
	w->dam_type = 24 ;
}

/*==============================================================*/
static void dm_kind_27( PLAYER_WORK *w )
{
	w->down_flag = 1 ;
	w->dam_type = 27 ;
}

/*==============================================================*/
static void dm_kind_42( PLAYER_WORK *w )
{
	w->down_flag = 1 ;
	w->dam_type = 42 ;
}

/*==============================================================*/
static void dm_kind_13b( PLAYER_WORK *w )
{
	w->down_flag = 1 ;
	w->dam_type = 13 ;
}

/*==============================================================*/
static void dm_kind_30( PLAYER_WORK *w )
{
	w->dam_type = 30 ;
	w->jump_flag = 0 ;
	w->down_flag = 1 ;
	land_pos_set( w ) ;
}

/*==============================================================*/
static void dm_kind_32( PLAYER_WORK *w )
{
	w->dam_type = 32 ;
	w->jump_flag = 0 ;
	w->down_flag = 1 ;
	land_pos_set( w ) ;
}

/*==============================================================*/
static void dm_kind_33( PLAYER_WORK *w )
{
	w->dam_type = 33 ;
	w->muteki_flag = 1 ;
	w->back_no = 0 ;
}

/*==============================================================*/
static void dm_kind_hd6( PLAYER_WORK *w )
{
	HIT_DATA *hd = w->hit_data_adrs ;

	w->dam_type = hd->reaction ;
}

/*==============================================================*/
static void dm_set_land( PLAYER_WORK *w )
{
	w->jump_flag = 0 ;
	w->stand_flag = 0 ;
	w->down_flag = 0 ;
	land_pos_set( w ) ;
	w->dam_type = 8 ;
	dm_sub_set( w ) ;
}

/*==============================================================*/
/*	The reaction's strength, from the attack's					*/
/*==============================================================*/
void dm_sub_set( PLAYER_WORK *w )
{
	HIT_DATA *hd = w->hit_data_adrs ;
	PLAYER_WORK *em = w->em_w ;

	if( w->back_no < 3 ){
		if( hd->kind_of_waza == WAZA_NORMAL ){
			if( em->jump_flag ) w->back_no = ( em->atck_level == 0 ) ? 32 : 0 ;
			if( w->counter_hit ){
				switch( w->back_no ){
				case 0 :
					w->back_no = 34 ;
					break ;
				case 1 :
					w->back_no = 35 ;
					break ;
				case 2 :
					w->back_no = 36 ;
					break ;
				}
			}
		}
	}
}

/*==============================================================*/
/*	The slow motion at a heavy hit							*/
/*==============================================================*/
void dm_slow_set( PLAYER_WORK *w, Sint8 no )
{
	switch( no ){
	case 0 :
		if( w->guard_flag == 0 ){
			Sys->slow_cnt = 30 ;
			Sys->slow_timer = 60 ;
			Sys->slow_wait = 5 ;
		} else {
			Sys->slow_cnt = 30 ;
			Sys->slow_timer = 5 ;
			Sys->slow_wait = 5 ;
		}
		break ;
	case 1 :
		Sys->slow_cnt = 20 ;
		Sys->slow_timer = 3 ;
		Sys->slow_wait = 3 ;
		break ;
	}
}

/*==============================================================*/
/*	The hit's stun: enough of it dizzies the fighter			*/
/*==============================================================*/
static void stun_add( PLAYER_WORK *w )
{
	HIT_DATA *hd = w->hit_data_adrs ;
	PLAYER_WORK *em = w->em_w ;
	Uint8 stun ;

	if( hd->piyo_pnt == -1 ) return ;
	if( w->vitality < 0 ) return ;
	stun = hd->piyo_pnt ;
	if( stun == 0 && ( hd->atck_pow & 0x80 ) == 0 ){
		switch( hd->kind_of_waza ){
		case WAZA_NORMAL :
		case WAZA_SPECIAL :
			stun = hd->atck_pow & 0x7f ;
			break ;
		case WAZA_NODEATH :
		case WAZA_SUPER :
			stun = 0 ;
			break ;
		}
	}
	if( w->counter_hit ) stun = stun * 120 / 100 ;
	if( em->orig_combo_timer == 0 && em->no_stun_flag == 0 && em->chain_flag == 0 && w->stun_ng_flag == 0 ){
		w->stun_point = stun + w->stun_point ;
		if( w->stun_point >= w->stun_max ){
			w->dizzy_flag = 1 ;
			w->stun_max += 3 ;
			if( w->stun_max > 150 ) w->stun_max = 150 ;
			w->stun_reset_timer = 0 ;
			w->stun_point = 0 ;
			w->escape_ng = 1 ;
			w->ukemi_ng = 1 ;
			w->stun_ng_flag = 1 ;
		}
	}
}

/*==============================================================*/
/*	One more hit of w's combo on dm_w							*/
/*==============================================================*/
void dm_cnt_calc( PLAYER_WORK *w, PLAYER_WORK *dm_w )
{
	if( dm_w->combo_dm_cnt == 100 ) return ;
#ifdef CVS2_REV2
	if( dm_w->combo_dm_cnt == 0 || dm_w->dam_type == -1 ) total_damage[dm_w->pl_index] = 0 ;	/* a new combo */
#endif
	dm_w->combo_dm_cnt ++ ;
	combo_nando( dm_w ) ;
	if( w->combo_cnt_max < dm_w->combo_dm_cnt ){
		w->combo_cnt_max = dm_w->combo_dm_cnt ;
		if( dm_w->combo_dm_cnt > 4 ){
			if( Sys->hit_se_timer == 0 ){
				if( Sys->play_timer > 300 ){
					Sys->hit_se_timer = 300 ;
					if( Sys->play_mode != PLAY_DEMO ){
						if( pl_work[0].ko_flag == 0 && pl_work[1].ko_flag == 0 ){
							if( na_check() == 1 ) CpSnd_na_vo_Req( 0x8f, 8 ) ;
						}
					}
				}
			}
		}
	}
}

/*==============================================================*/
/*	What the hit does to dm_w, by the kind of body it struck		*/
/*==============================================================*/
static void damage_set( PLAYER_WORK *at_w, PLAYER_WORK *dm_w )
{
	HIT_DATA *hd = dm_w->hit_data_adrs ;
	PLAYER_WORK *pw = at_w ;
	Sint8 rc ;
	Sint16 dmg ;
	int kind ;

	dm_w->guard_flag = 0 ;
	if( dm_w->pl_index == 0 ) hit_st0.guard_flag = 0 ;
	else hit_st1.guard_flag = 0 ;
	dm_w->reversal_ok = 0 ;
	guard_adj = 0 ;
	guard_org = 0 ;
	hit_data_p[dm_w->master_id] = hd ;
	if( effect_ck( at_w ) == 0 ) dm_w->dm_atck_type = hd->atck_type & 0x7f ;
	else pw = at_w->master_w ;
	dm_w->dm_routine_1 = dm_w->routine_1 ;
	dm_w->dm_routine_2 = dm_w->routine_2 ;
	dm_w->dm_routine_3 = dm_w->routine_3 ;
	rc = blocking_ok_ck( dm_w, hd ) ;
	if( rc != 0 ){
		blocking_set( dm_w, at_w, rc ) ;
		return ;
	}
	rc = jd_ok_ck( dm_w, hd ) ;
	if( rc != 0 ){
		jd_set( dm_w, at_w, rc, hd ) ;
		return ;
	}
	if( pw->atemi_ng == 0 ){
		switch( dm_w->cg_adrs->guard ){
		case 4 :
			if( dm_w->rl_flag == dm_w->rl_waza ){
				if( ( at_w->hit_box_bit & 1 ) && hd->kind_of_waza != WAZA_SUPER ){
					hit_body4_set( at_w, dm_w ) ;
					return ;
				}
			}
			break ;
		case 5 :
			if( effect_ck( at_w ) == 0 && dm_w->rl_flag == dm_w->rl_waza ){
				if( ( at_w->hit_box_bit & 1 ) && hd->kind_of_waza != WAZA_SUPER ){
					no_dm_cnt ++ ;
					dm_w->no_dm_flag = 1 ;
					dm_w->atemi_bonus = 1 ;
					pl17_sado_set( dm_w ) ;
					if( hd->hit_se != -1 ) dm_se_req( dm_w, hd->hit_se ) ;
					return ;
				}
			}
			break ;
		case 6 :
			if( dm_w->rl_flag != at_w->rl_flag && effect_ck( at_w ) == 1 && at_w->hit_box_bit && at_w->baigaeshi_ok == 1 ){
				no_dm_cnt ++ ;
				dm_w->no_dm_flag = 1 ;
				dm_w->atemi_bonus = -1 ;
				pl17_kaesi_set( dm_w, at_w ) ;
				return ;
			}
			break ;
		case 7 :
			if( dm_w->rl_flag != dm_w->rl_waza || at_w->hit_box_bit == 0 || at_w != dm_w->em_w ) break ;
			else if( at_w->jump_flag || hd->kind_of_waza == WAZA_SUPER || hd->kind_of_waza == WAZA_SPECIAL || hd->kind_of_waza == WAZA_NODEATH ){
				no_dm_cnt ++ ;
				dm_w->no_dm_flag = 1 ;
				dm_w->atemi_bonus = 1 ;
				dm_w->muteki_flag = 1 ;
				pl16_atemi_set( dm_w ) ;
				return ;
			}
			break ;
		case 8 :
			if( dm_w->rl_flag != dm_w->rl_waza || at_w->hit_box_bit == 0 || at_w != dm_w->em_w ) break ;
			else if( ( hd->guard_ng & 1 ) == 0 && at_w->jump_flag == 0 && hd->kind_of_waza == WAZA_NORMAL ){
				no_dm_cnt ++ ;
				dm_w->no_dm_flag = 1 ;
				dm_w->atemi_bonus = 1 ;
				dm_w->muteki_flag = 1 ;
				pl16_atemi_set( dm_w ) ;
				return ;
			}
			break ;
		case 9 :
			if( dm_w->rl_flag != dm_w->rl_waza || at_w->hit_box_bit == 0 || at_w != dm_w->em_w ) break ;
			else if( ( hd->guard_ng & 1 ) && at_w->jump_flag == 0 && hd->kind_of_waza == WAZA_NORMAL ){
				no_dm_cnt ++ ;
				dm_w->no_dm_flag = 1 ;
				dm_w->atemi_bonus = 1 ;
				dm_w->muteki_flag = 1 ;
				pl16_atemi_set( dm_w ) ;
				return ;
			}
			break ;
		case 10 :
			if( dm_w->rl_flag != dm_w->rl_waza || at_w != dm_w->em_w ) break ;
			else if( ( at_w->hit_box_bit & ( 1 << dm_w->atck_level ) ) && hd->kind_of_waza != WAZA_SUPER ){
				no_dm_cnt ++ ;
				dm_w->muteki_flag = 1 ;
				pl23_gatck_set( dm_w ) ;
				return ;
			}
			break ;
		case 11 :
			if( dm_w->rl_flag == dm_w->rl_waza && effect_ck( at_w ) == 1 && at_w->hit_box_bit && at_w->repel_ok == 1 ){
				no_dm_cnt ++ ;
				dm_w->atemi_bonus = -1 ;
				dm_w->no_dm_flag = 1 ;
				pl23_golf_set( dm_w, at_w ) ;
				return ;
			}
			break ;
		case 12 :
			if( dm_w->rl_flag != dm_w->rl_waza || at_w->hit_box_bit == 0 || at_w != dm_w->em_w ) break ;
			else if( hd->kind_of_waza == WAZA_NORMAL || hd->kind_of_waza == WAZA_SUPER || hd->kind_of_waza == WAZA_SPECIAL || hd->kind_of_waza == WAZA_NODEATH ){
				no_dm_cnt ++ ;
				dm_w->no_dm_flag = 1 ;
				dm_w->atemi_bonus = 1 ;
				dm_w->routine_3 ++ ;
				dm_w->muteki_flag = 1 ;
				at_w->hit_stop2 = 16 ;
				dm_w->hit_stop2 = 8 ;
				pl_guard_sd( at_w ) ;
				return ;
			}
			break ;
		case 13 :
			if( dm_w->rl_flag != dm_w->rl_waza || at_w->hit_box_bit == 0 || at_w != dm_w->em_w ) break ;
			else if( ( hd->guard_ng & 1 ) == 0 ){
				if( hd->kind_of_waza == WAZA_NORMAL || hd->kind_of_waza == WAZA_SPECIAL || hd->kind_of_waza == WAZA_NODEATH ){
					no_dm_cnt ++ ;
					dm_w->no_dm_flag = 1 ;
					dm_w->atemi_bonus = 1 ;
					dm_w->routine_3 ++ ;
					dm_w->muteki_flag = 1 ;
					at_w->hit_stop2 = 16 ;
					dm_w->hit_stop2 = 0 ;
					pl_atemi_sd( at_w ) ;
					return ;
				}
			}
			break ;
		case 14 :
			if( dm_w->rl_flag == dm_w->rl_waza && at_w->hit_box_bit != 0 && at_w == dm_w->em_w && hd->kind_of_waza != WAZA_SUPER
			 && ( at_w->jump_flag || hd->kind_of_waza == WAZA_SPECIAL || hd->kind_of_waza == WAZA_NODEATH ) ){
				no_dm_cnt ++ ;
				dm_w->no_dm_flag = 1 ;
				dm_w->atemi_bonus = 1 ;
				dm_w->muteki_flag = 1 ;
				pl29_crack_set( dm_w ) ;
				return ;
			}
			break ;
		case 15 :
			if( dm_w->rl_flag != dm_w->rl_waza || at_w->hit_box_bit == 0 || at_w != dm_w->em_w ) break ;
			else if( ( hd->guard_ng & 1 ) == 0 && at_w->jump_flag == 0 && hd->kind_of_waza == WAZA_NORMAL ){
				no_dm_cnt ++ ;
				dm_w->no_dm_flag = 1 ;
				dm_w->atemi_bonus = 1 ;
				dm_w->muteki_flag = 1 ;
				pl29_crack_set( dm_w ) ;
				return ;
			}
			break ;
		case 16 :
			if( dm_w->rl_flag != dm_w->rl_waza || at_w->hit_box_bit == 0 || at_w != dm_w->em_w ) break ;
			else if( ( hd->guard_ng & 1 ) && at_w->jump_flag == 0 && hd->kind_of_waza == WAZA_NORMAL ){
				no_dm_cnt ++ ;
				dm_w->no_dm_flag = 1 ;
				dm_w->atemi_bonus = 1 ;
				dm_w->muteki_flag = 1 ;
				pl29_crack_set( dm_w ) ;
				return ;
			}
			break ;
		case 17 :
			if( dm_w->rl_flag != dm_w->rl_waza || at_w->hit_box_bit == 0 || at_w != dm_w->em_w ) break ;
			else if( ( hd->guard_ng & 1 ) == 0 ){
				no_dm_cnt ++ ;
				dm_w->no_dm_flag = 1 ;
				dm_w->atemi_bonus = 1 ;
				dm_w->routine_3 ++ ;
				dm_w->muteki_flag = 1 ;
				pl_guard_sd( dm_w ) ;
				return ;
			}
			break ;
		case 18 :
			if( dm_w->rl_flag != dm_w->rl_waza || at_w->hit_box_bit == 0 || at_w != dm_w->em_w ) break ;
			else if( hd->guard_ng & 1 ){
				no_dm_cnt ++ ;
				dm_w->no_dm_flag = 1 ;
				dm_w->atemi_bonus = 1 ;
				dm_w->routine_3 ++ ;
				dm_w->muteki_flag = 1 ;
				pl_guard_sd( dm_w ) ;
				return ;
			}
			break ;
		}
	}
	at_w->att_hit_ok = 1 ;
	dm_w->shot_hit_ok = 0 ;
	dm_w->guard_flag = 0 ;
	if( dm_w->pl_index == 0 ) hit_st0.guard_flag = 0 ;
	else hit_st1.guard_flag = 0 ;
	dm_w->stun_reset_timer = pl_stun_reset_tbl[dm_w->pl_type] ;	/* set twice, as the arcade's code does */
	dm_w->stun_reset_timer = 180 ;
	dm_w->caught_flag = 0 ;
	dm_w->guard_rec_wait = 120 ;
	if( dm_w->dizzy_flag ) dm_w->dizzy_flag = 0 ;
	dm_w->damage_vec = hd->damage_vec ;
	dm_w->down_timer = hd->down_timer ;
	dm_w->back_no = hd->back_no ;
	dm_w->juggle_timer = hd->juggle_timer ;
	dm_w->routine_0 = 1 ;
	dm_w->routine_1 = 1 ;
	dm_w->routine_2 = 0 ;
	dm_w->routine_3 = 0 ;
	kind = dm_w->cg_adrs->guard ;
	if( kind >= 0 && kind <= 3 && dm_w->guard_break_timer == 0 && dm_w->guard_break_flag == 0 ){
		if( grd_enable_ck( dm_w, at_w, hd ) == 1 ){
			guard_mark_set( dm_w ) ;
#ifdef CVS2_REV2
			total_damage[dm_w->pl_index] = 0 ;
#endif
			Vib_req( dm_w->pl_index, 2 ) ;
			dm_w->guard_flag = 1 ;
			if( dm_w->pl_index == 0 ) hit_st0.guard_flag = 1 ;
			else hit_st1.guard_flag = 1 ;
			dm_w->dam_type = -1 ;
			if( hd->guard_pow == 0 ) dmg = hd->atck_pow & 0x7f ;
			else if( hd->guard_pow > 0 ) dmg = hd->guard_pow ;
			else return ;
			dmg &= 0x7f ;
			guard_org = dmg ;
			switch( pw->groove_type ){
			case 0 :
				if( pw->gauge >= PL_GAUGE_LV ){
					if( pw->gauge >= PL_GAUGE_LV * 2 ){
						if( pw->gauge == PL_GAUGE_LV * 3 ) dmg = dmg * 105 / 100 ;
						else dmg = dmg * 102 / 100 ;
					} else {
						dmg = dmg * 101 / 100 ;
					}
				}
				break ;
			case 1 :
				break ;
			case 2 :
				break ;
			case 3 :
				if( pw->max_timer ) dmg = dmg * 115 / 100 ;
				break ;
			case 4 :
				if( pw->max_timer ) dmg = dmg * 120 / 100 ;
				break ;
			case 5 :
				if( pw->max_timer ){
					switch( hd->kind_of_waza ){
					case WAZA_NORMAL :
						dmg = dmg * 135 / 100 ;
						break ;
					case WAZA_SPECIAL :
						dmg = dmg * 130 / 100 ;
						break ;
					case WAZA_SUPER :
#ifndef CVS2_REV2
						dmg = dmg * 110 / 100 ;
#endif
						break ;
					}
				}
#ifdef CVS2_REV2
				if( hd->kind_of_waza == WAZA_SUPER ) dmg = dmg * 110 / 100 ;	/* in the second version, with the gauge at its max or not */
#endif
				break ;
			case -1 :
				break ;
			}
			dmg &= 0x7f ;
			if( dm_w->jump_flag ) dmg = dmg * 150 / 100 ;
			dmg &= 0x7f ;
			dmg -= dmg * 100 / 2 / 100 ;
			dmg &= 0x7f ;
			if( at_w->orig_combo_timer ) dmg = dmg / 4 ;
			if( hd->kind_of_waza == WAZA_SUPER ) dmg = dmg / 4 ;
			if( at_w->chain_flag != 0 ) dmg = dmg / 2 ;
			if( dmg == 0 ) dmg = 1 ;
			guard_adj = dmg ;
#ifdef TARGET_DC
			switch( Sys->guard_gauge_mode[dm_w->pl_index] ){
			case 2 :
				dmg = 0 ;	/* the guard isn't broken */
				break ;
			case 0 :
			case 3 :
			case 1 :
				break ;
			default :
				break ;
			}
#endif
			dm_w->guard_point -= dmg ;
			if( dm_w->guard_point < 0 ){
				dm_w->guard_break_flag = 1 ;
				dm_w->muteki_timer = 2 ;
#ifdef CVS2_REV2
				dm_w->guard_flag = 0 ;
#endif
			} else {
				pl_guard_lv_set( dm_w ) ;
			}
			return ;
		}
		hit_set2( at_w, dm_w ) ;
		return ;
	}
	hit_set2( at_w, dm_w ) ;
}

/*==============================================================*/
/*	A hit on a body of kind 4: only its mark					*/
/*==============================================================*/
static void hit_body4_set( PLAYER_WORK *at_w, PLAYER_WORK *dm_w )
{
	no_dm_cnt ++ ;
	dm_w->hit_mark_x = ( dm_w->hit_at_x - dm_w->hit_dm_x ) / 2 + dm_w->hit_dm_x ;
	dm_w->hit_mark_y = ( dm_w->hit_at_y - dm_w->hit_dm_y ) / 2 + dm_w->hit_dm_y ;
	ef_hit_mark_set( dm_w ) ;
	dm_w->hit_stop = 0 ;
	dm_w->att_hit_ok = -1 ;
	at_w->hit_stop2 = 16 ;
}

/*==============================================================*/
void guard_mark_set( PLAYER_WORK *w )
{
	if( Sys->dummy_guard[w->pl_index] == 1 ) auto_guard[w->master_id] = 60 ;
}

/*==============================================================*/
/*	1 if dm_w guards the hit									*/
/*==============================================================*/
static int grd_enable_ck( PLAYER_WORK *dm_w, PLAYER_WORK *at_w, HIT_DATA *hd )
{
	Sint8 kind = dm_w->cg_adrs->guard ;
	Sint8 flag = hd->guard_ng ;

	if( dm_w->guard_break_timer || dm_w->guard_break_flag ) return 0 ;
	if( dm_w->orig_combo_timer ) return 0 ;
#ifdef CVS2_REV2
	if( Sys->dummy_guard[dm_w->pl_index] == 13 ) return 0 ;
	dm_w->gc_1st = 0 ;
	if( Sys->dummy_guard[dm_w->pl_index] ){	/* on the Dreamcast, a side that doesn't guard by its setting guards as it would */
		if( dm_w->jump_flag ){
			if( ( dm_w->dm_routine_1 == 0 && dm_w->dm_routine_2 == 3 && dm_w->sjump_flag != -1
			   && ( dm_w->dm_routine_3 == 1 || dm_w->dm_routine_3 == 4 || dm_w->dm_routine_3 == 5 || dm_w->dm_routine_3 == 6 ) )
			 || dm_w->dm_routine_2 == 13 || ( dm_w->dm_routine_1 == 1 && dm_w->dam_type == -1 ) ){
				if( dm_w->air_guard_ok == 0 ) return 0 ;
				if( hd->kind_of_waza == WAZA_SUPER ) return 0 ;
				if( hd->air_guard_ng ) return 0 ;
				if( effect_ck( at_w ) == 0 && at_w->jump_flag == 0 ) return 0 ;
				switch( Sys->dummy_guard[dm_w->pl_index] ){
				case 0 :
				case 4 :
				case 5 :
				case 6 :
				case 7 :
					break ;
				case 3 :
					if( Rnd() & 1 ) break ;
				case 8 :
				case 9 :
				case 10 :
				case 11 :
				case 12 :
					auto_guard[dm_w->pl_index] = 1 ;
				case 1 :
				case 2 :
					break ;
				}
				if( auto_guard[dm_w->master_id] ) return 1 ;
			}
		} else if( ( dm_w->dm_routine_1 == 0 && ( dm_w->dm_routine_2 == 0 || dm_w->dm_routine_2 == 1 || dm_w->dm_routine_2 == 2
		   || dm_w->dm_routine_2 == 4 || dm_w->dm_routine_2 == 13 || dm_w->dm_routine_2 == 6 ) )
		 || ( dm_w->dm_routine_1 == 1 && dm_w->dam_type == -1 ) || ( dm_w->dm_routine_1 == 1 && dm_w->dm_routine_2 == 2 ) ){
			switch( Sys->dummy_guard[dm_w->pl_index] ){
			case 0 :
			case 4 :
			case 5 :
			case 6 :
			case 7 :
				break ;
			case 3 :
				if( Rnd() & 1 ) break ;
			case 8 :
			case 9 :
			case 10 :
			case 11 :
			case 12 :
				auto_guard[dm_w->pl_index] = 1 ;
			case 1 :
			case 2 :
				break ;
			}
			if( auto_guard[dm_w->master_id] ){
				if( ( flag & 1 ) == 0 ){
					dm_w->stand_flag = 0 ;
					pl_char_set( dm_w, 1, 12 ) ;
					return 1 ;
				}
				if( ( flag & 2 ) == 0 ){
					dm_w->stand_flag = 1 ;
					pl_char_set( dm_w, 1, 15 ) ;
					return 1 ;
				}
			}
		}
	}
#else
	if( Sys->dummy_guard[dm_w->pl_index] == 12 ) return 0 ;
	if( Sys->dummy_guard[dm_w->pl_index] ){
		if( dm_w->jump_flag ){
			if( ( dm_w->dm_routine_1 == 0 && dm_w->dm_routine_2 == 3 && dm_w->sjump_flag != -1
			   && ( dm_w->dm_routine_3 == 1 || dm_w->dm_routine_3 == 4 || dm_w->dm_routine_3 == 5 || dm_w->dm_routine_3 == 6 ) )
			 || dm_w->dm_routine_2 == 13 || ( dm_w->dm_routine_1 == 1 && dm_w->dam_type == -1 ) ){
				if( dm_w->air_guard_ok == 0 ) return 0 ;
				if( hd->kind_of_waza == WAZA_SUPER ) return 0 ;
				if( hd->air_guard_ng ) return 0 ;
				if( effect_ck( at_w ) == 0 && at_w->jump_flag == 0 ) return 0 ;
				switch( Sys->dummy_guard[dm_w->pl_index] ){
				case 0 :
				case 4 :
				case 5 :
				case 6 :
				case 7 :
					return 0 ;
					break ;
				case 3 :
					if( Rnd() & 1 ) return 0 ;
					else auto_guard[dm_w->pl_index] = 1 ;
					break ;
				case 1 :
				case 2 :
					break ;
				case 8 :
				case 9 :
				case 10 :
				case 11 :
					auto_guard[dm_w->pl_index] = 1 ;
					break ;
				}
				if( auto_guard[dm_w->master_id] != 0 ) return 1 ;
				return 0 ;
			}
			return 0 ;
		} else if( ( dm_w->dm_routine_1 == 0 && ( dm_w->dm_routine_2 == 0 || dm_w->dm_routine_2 == 1 || dm_w->dm_routine_2 == 2
		   || dm_w->dm_routine_2 == 4 || dm_w->dm_routine_2 == 13 || dm_w->dm_routine_2 == 6 ) )
		 || ( dm_w->dm_routine_1 == 1 && dm_w->dam_type == -1 ) || ( dm_w->dm_routine_1 == 1 && dm_w->dm_routine_2 == 2 ) ){
			switch( Sys->dummy_guard[dm_w->pl_index] ){
			case 0 :
			case 4 :
			case 5 :
			case 6 :
			case 7 :
				return 0 ;
				break ;
			case 3 :
				if( Rnd() & 1 ) return 0 ;
				else auto_guard[dm_w->pl_index] = 1 ;
				break ;
			case 1 :
			case 2 :
				break ;
			case 8 :
			case 9 :
			case 10 :
			case 11 :
				auto_guard[dm_w->pl_index] = 1 ;
				break ;
			}
			if( auto_guard[dm_w->master_id] == 0 ) return 0 ;
			if( ( flag & 1 ) == 0 ){
				dm_w->stand_flag = 0 ;
				pl_char_set( dm_w, 1, 12 ) ;
				return 1 ;
			} else {
				if( flag & 2 ) return 0 ;
				dm_w->stand_flag = 1 ;
				pl_char_set( dm_w, 1, 15 ) ;
			}
			return 1 ;
		}
		return 0 ;
	}
#endif
	switch( kind ){
	case 0 :
		if( dm_w->jump_flag == 0 ) return 0 ;
		if( ( dm_w->dm_routine_1 == 0 && dm_w->dm_routine_2 == 3 && dm_w->sjump_flag != -1
		   && ( dm_w->dm_routine_3 == 1 || dm_w->dm_routine_3 == 4 || dm_w->dm_routine_3 == 5 || dm_w->dm_routine_3 == 6 ) )
		 || ( dm_w->dm_routine_1 == 1 && dm_w->dam_type == -1 ) ){
			if( dm_w->cpu_flag == 0 ){
				if( ( dm_w->rl_sw.now & KEY_BACK ) == 0 ) return 0 ;
			} else {
				if( ( Rnd() & 63 ) >= dm_w->cpu_level ) return 0 ;
			}
			if( dm_w->air_guard_ok == 0 ) return 0 ;
			if( hd->kind_of_waza == WAZA_SUPER ) return 0 ;
			if( hd->air_guard_ng ) return 0 ;
			if( effect_ck( at_w ) == 0 && at_w->jump_flag == 0 ) return 0 ;
			break ;
		}
		return 0 ;
	case 1 :
		if( flag & 1 ) return 0 ;
		break ;
	case 2 :
		if( flag & 2 ) return 0 ;
		break ;
	case 3 :
		if( dm_w->air_guard_ok == 0 ) return 0 ;
		if( dm_w->jump_flag == 0 ) return 0 ;
		if( hd->kind_of_waza == WAZA_SUPER ) return 0 ;
		if( hd->air_guard_ng ) return 0 ;
		if( effect_ck( at_w ) == 1 ) break ;
		if( at_w->jump_flag ) break ;
		return 0 ;
	default :
		return 0 ;
	}
	return 1 ;
}

/*==============================================================*/
/*	The parry dm_w makes of the hit: 1 high, 2 low, 3 in the air; 0 none	*/
/*==============================================================*/
#ifdef CVS2_REV2
Sint8 blocking_ok_ck( PLAYER_WORK *w, HIT_DATA *hd )
{
	Sint8 ng = hd->block_ng ;
	PLAYER_WORK *em = w->em_w ;

	/* the tests that fail are joined into few returns */
	if( w->routine_0 != 1 || w->routine_1 || w->routine_2 == 5 || w->routine_2 == 7 || w->routine_2 == 8 || w->routine_2 == 9 || w->routine_2 == 19
	 || w->routine_2 == 16 || w->routine_2 == 10 || w->routine_2 == 14 || w->routine_2 == 17 || w->routine_2 == 11
	 || w->routine_2 == 12 ) return 0 ;
	w->gc_1st = 0 ;
	if( w->blocking_ok == 1 ){
		switch( Sys->dummy_guard[w->pl_index] ){
		case 4 :
			w->auto_block_timer = 1 ;
			break ;
		case 5 :
			if( Rnd() & 1 ) w->auto_block_timer = 1 ;
			break ;
		case 0 :
		case 1 :
		case 2 :
		case 3 :
		case 6 :
		case 7 :
		case 8 :
		case 9 :
		case 10 :
		case 11 :
		case 12 :
		case 13 :
			break ;
		}
	}
	if( w->orig_combo_timer != 0 ) return 0 ;
	if( Sys->fight_stop || Sys->time_over || w->win_flag || w->ko_flag || em->ko_flag != 0 || w->orig_combo_timer || Sys->join_flag ) return 0 ;
	else if( w->auto_block_timer ){
		if( w->jump_flag == 0 ){
			if( w->dm_routine_1 == 0 && w->dm_routine_2 == 3 && ( w->dm_routine_3 != 2 || w->timer ) ) return 0 ;
			if( ( ng & 1 ) == 0 ) return 1 ;
			if( ( ng & 2 ) == 0 ) return 2 ;
		} else if( w->dm_routine_1 == 0 ){
			if( w->dm_routine_2 == 3 && ( w->dm_routine_3 == 1 || w->dm_routine_3 == 4 || w->dm_routine_3 == 5 || w->dm_routine_3 == 6 ) ){
				if( w->sjump_flag != -1 ){
					if( ( ng & 4 ) == 0 ) return 3 ;
				}
			} else if( w->dm_routine_1 == 0 && w->dm_routine_2 == 13 ){
				if( ( ng & 4 ) == 0 ) return 3 ;
			}
		}
	}
	if( w->blocking_ok == 0 ) return 0 ;
	if( w->cpu_flag ){
		if( hd->kind_of_waza == WAZA_SUPER || ( Rnd() & 127 ) >= w->cpu_level ) return 0 ;
		else if( w->jump_flag == 0 ){
			if( w->jump_flag || ( w->dm_routine_1 == 0 && w->dm_routine_2 == 3 && ( w->dm_routine_3 != 2 || w->timer ) ) ) return 0 ;	/* 15b tested again */
			else if( ( ng & 1 ) == 0 ) return 1 ;
			if( ng & 2 ) return 0 ;
			return 2 ;
		}
		if( w->dm_routine_1 ) return 0 ;
		if( w->dm_routine_2 == 3 && ( w->dm_routine_3 == 1 || w->dm_routine_3 == 4 || w->dm_routine_3 == 5 || w->dm_routine_3 == 6 ) ){
			if( w->sjump_flag != -1 ){
				if( ( ng & 4 ) == 0 ) return 3 ;
				else return 0 ;	/* each test its own return 0 */
			}
		} else if( w->dm_routine_1 == 0 && w->dm_routine_2 == 13 ){
			if( ( ng & 4 ) == 0 ) return 3 ;
			else return 0 ;
		}
		return 0 ;
	}
	if( w->jump_flag == 0 ){
		if( w->dm_routine_1 == 0 && w->dm_routine_2 == 3 && ( w->dm_routine_3 != 2 || w->timer != 0 ) ) return 0 ;
		if( w->block_nml != 0 ){
			if( ( ng & 1 ) == 0 ) return 1 ;
		}
		if( w->block_sit == 0 ) return 0 ;
		if( ng & 2 ) return 0 ;
		else return 2 ;
	}
	if( w->block_jmp != 0 ){
		if( w->dm_routine_1 == 0 && w->dm_routine_2 == 3 && ( w->dm_routine_3 == 1 || w->dm_routine_3 == 4 || w->dm_routine_3 == 5 || w->dm_routine_3 == 6 ) ){
			if( w->sjump_flag != -1 ){
				if( ( ng & 4 ) == 0 ) return 3 ;
				else return 0 ;
			}
		} else if( w->dm_routine_1 == 0 && w->dm_routine_2 == 13 ){
			if( ( ng & 4 ) == 0 ) return 3 ;
		}
	}
	return 0 ;
}
#else
Sint8 blocking_ok_ck( PLAYER_WORK *w, HIT_DATA *hd )
{
	Sint8 ng = hd->block_ng ;

	/* the tests that fail are joined into few returns */
	if( w->routine_0 != 1 || w->routine_1 || w->routine_2 == 5 || w->routine_2 == 7 || w->routine_2 == 8 || w->routine_2 == 9 || w->routine_2 == 19
	 || w->routine_2 == 16 || w->routine_2 == 10 || w->routine_2 == 14 || w->routine_2 == 17 || w->routine_2 == 11
	 || w->routine_2 == 12 ) return 0 ;
	if( w->blocking_ok == 1 ){
		switch( Sys->dummy_guard[w->pl_index] ){
		case 4 :
			w->auto_block_timer = 1 ;
			break ;
		case 5 :
			if( Rnd() & 1 ) w->auto_block_timer = 1 ;
			break ;
		case 0 :
		case 1 :
		case 2 :
		case 3 :
		case 6 :
		case 7 :
		case 8 :
		case 9 :
		case 10 :
		case 11 :
		case 12 :
			break ;
		}
	}
	if( w->orig_combo_timer ) return 0 ;
	if( w->auto_block_timer ){
		if( w->jump_flag == 0 ){
			if( w->dm_routine_1 == 0 && w->dm_routine_2 == 3 && ( w->dm_routine_3 != 2 || w->timer ) ) return 0 ;
			if( ( ng & 1 ) == 0 ) return 1 ;
			if( ( ng & 2 ) == 0 ) return 2 ;
		} else if( w->dm_routine_1 == 0 ){
			if( w->dm_routine_2 == 3 && ( w->dm_routine_3 == 1 || w->dm_routine_3 == 4 || w->dm_routine_3 == 5 || w->dm_routine_3 == 6 ) ){
				if( w->sjump_flag != -1 ){
					if( ( ng & 4 ) == 0 ) return 3 ;
				}
			} else if( w->dm_routine_1 == 0 && w->dm_routine_2 == 13 ){
				if( ( ng & 4 ) == 0 ) return 3 ;
			}
		}
	}
	if( w->blocking_ok == 0 ) return 0 ;
	if( w->cpu_flag ){
		if( hd->kind_of_waza == WAZA_SUPER || ( Rnd() & 127 ) >= w->cpu_level ) return 0 ;
		else if( w->jump_flag == 0 ){
			if( w->jump_flag || ( w->dm_routine_1 == 0 && w->dm_routine_2 == 3 && ( w->dm_routine_3 != 2 || w->timer ) ) ) return 0 ;	/* 15b tested again */
			else if( ( ng & 1 ) == 0 ) return 1 ;
			if( ng & 2 ) return 0 ;
			return 2 ;
		}
		if( w->dm_routine_1 ) return 0 ;
		if( w->dm_routine_2 == 3 && ( w->dm_routine_3 == 1 || w->dm_routine_3 == 4 || w->dm_routine_3 == 5 || w->dm_routine_3 == 6 ) ){
			if( w->sjump_flag != -1 ){
				if( ( ng & 4 ) == 0 ) return 3 ;
				else return 0 ;	/* each test its own return 0 */
			}
		} else if( w->dm_routine_1 == 0 && w->dm_routine_2 == 13 ){
			if( ( ng & 4 ) == 0 ) return 3 ;
			else return 0 ;
		}
		return 0 ;
	}
	if( w->jump_flag == 0 ){
		if( w->dm_routine_1 == 0 && w->dm_routine_2 == 3 && ( w->dm_routine_3 != 2 || w->timer != 0 ) ) return 0 ;
		if( w->block_nml != 0 ){
			if( ( ng & 1 ) == 0 ) return 1 ;
		}
		if( w->block_sit == 0 ) return 0 ;
		if( ng & 2 ) return 0 ;
		else return 2 ;
	}
	if( w->block_jmp != 0 ){
		if( w->dm_routine_1 == 0 && w->dm_routine_2 == 3 && ( w->dm_routine_3 == 1 || w->dm_routine_3 == 4 || w->dm_routine_3 == 5 || w->dm_routine_3 == 6 ) ){
			if( w->sjump_flag != -1 ){
				if( ( ng & 4 ) == 0 ) return 3 ;
				else return 0 ;
			}
		} else if( w->dm_routine_1 == 0 && w->dm_routine_2 == 13 ){
			if( ( ng & 4 ) == 0 ) return 3 ;
		}
	}
	return 0 ;
}
#endif

/*==============================================================*/
/*	w parries at_w's attack: no is blocking_ok_ck's					*/
/*==============================================================*/
void blocking_set( PLAYER_WORK *w, PLAYER_WORK *at_w, Uint8 no )
{
	Sint16 x1, x2, y1, y2 ;

	no_dm_cnt ++ ;
	w->no_dm_flag = 1 ;
	w->block_flag = 1 ;
	w->com_clear_flag = 1 ;
	w->rl_flag = w->rl_waza ;
	if( w->routine_1 == 0 && w->routine_2 == 3 && w->jump_flag && w->rate_y < 0 ){
		w->rate_y = -w->rate_y ;
		w->rate_y = w->rate_y / 10 * 3 ;
	}
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 13 ;
	w->routine_3 = 0 ;
	w->block_nml = 0 ;
	w->block_sit = 0 ;
	w->block_jmp = 0 ;
	w->block_nml_ng = 0 ;
	w->block_sit_ng = 0 ;
	w->block_jmp_ng = 0 ;
	w->jd_nml = 0 ;
	w->jd_sit = 0 ;
	w->jd_jmp = 0 ;
	w->jd_nml_ng = 0 ;
	w->jd_sit_ng = 0 ;
	w->jd_jmp_ng = 0 ;
	w->dash_req_f = 0 ;
	w->dash_req_b = 0 ;
	pl_com_clr( &w->sys_com_w[0] ) ;
	pl_com_clr( &w->sys_com_w[1] ) ;
	w->auto_block_timer = 6 ;
	w->chain_sw = 0 ;
	w->dam_type = 0 ;
	at_w->att_hit_ok = -2 ;
	at_w->shot_hit_ok = -1 ;
	if( effect_ck( at_w ) == 1 ) w->shot_hit_ok = -1 ;
	w->timer = 18 ;
	at_w->hit_stop2 = 17 ;
#ifdef CVS2_REV2	/* the Dreamcast's parry gives more of the gauge */
	switch( w->groove_type ){
	case 0 :
		super_calc( w, 5 ) ;
		break ;
	case 1 :
		if( !w->orig_combo_timer ) super_calc( w, 5 ) ;
		break ;
	case 2 :
		super_calc( w, 5 ) ;
		break ;
	case 3 :
	case 4 :
	case 5 :
		if( w->max_timer == 0 ) super_calc( w, 5 ) ;
		break ;
	}
#else
	switch( w->groove_type ){
	case 0 :
		super_add( w, 3 ) ;
		break ;
	case 1 :
		if( !w->orig_combo_timer ) super_add( w, 3 ) ;
		break ;
	case 2 :
		super_add( w, 3 ) ;
		break ;
	case 3 :
	case 4 :
	case 5 :
		if( w->max_timer == 0 ) super_add( w, 3 ) ;
		break ;
	}
#endif
	pl_sound65_set( w ) ;
	pl_se73_set( w ) ;
	pl_char_set( w, 0, no + 63 ) ;
	if( no == 2 ) w->stand_flag = 1 ;
	else w->stand_flag = 0 ;
	x1 = w->hit_at_x ;
	x2 = w->hit_dm_x ;
	x1 = ( x1 - x2 ) / 2 + x2 ;
	y1 = w->hit_at_y ;
	y2 = w->hit_dm_y ;
	y1 = ( y1 - y2 ) / 2 ;
	y1 += y2 ;
	w->hit_mark_x = x1 ;
	w->hit_mark_y = y1 ;
	ef_blocking_set( w ) ;
}

/*==============================================================*/
/*	The Just Defend w makes of the hit: 1 high, 2 low, 3 in the air; 0 none	*/
/*==============================================================*/
Sint8 jd_ok_ck( PLAYER_WORK *w, HIT_DATA *hd )
{
	Sint8 ng = hd->guard_ng ;
#ifdef CVS2_REV2
	PLAYER_WORK *em = w->em_w ;
#endif

	/* the tests that fail are joined into few returns */
	if( w->routine_0 != 1 || w->routine_1 || w->routine_2 == 5 || w->routine_2 == 7 || w->routine_2 == 8 || w->routine_2 == 9 || w->routine_2 == 19
	 || w->routine_2 == 16 || w->routine_2 == 10 || w->routine_2 == 14 || w->routine_2 == 17 || w->routine_2 == 11
	 || w->routine_2 == 12 ) return 0 ;
#ifdef CVS2_REV2
	w->gc_1st = 0 ;
#endif
	if( w->just_defence_ok == 1 ){
		switch( Sys->dummy_guard[w->pl_index] ){
		case 6 :
			w->auto_jd_timer = 1 ;
			break ;
		case 7 :
			if( Rnd() & 1 ) w->auto_jd_timer = 1 ;
			break ;
		case 0 :
		case 1 :
		case 2 :
		case 3 :
		case 4 :
		case 5 :
		case 8 :
		case 9 :
		case 10 :
		case 11 :
		case 12 :
#ifdef CVS2_REV2
		case 13 :
#endif
			break ;
		}
	}
	if( w->orig_combo_timer != 0 ) return 0 ;
#ifdef CVS2_REV2
	if( Sys->fight_stop || Sys->time_over || w->win_flag || w->ko_flag || em->ko_flag != 0 || w->orig_combo_timer || Sys->join_flag ) return 0 ;
#endif
	if( w->auto_jd_timer ){
		if( w->jump_flag == 0 ){
			if( w->dm_routine_1 == 0 && w->dm_routine_2 == 3 && ( w->dm_routine_3 != 2 || w->timer ) ) return 0 ;
			if( ( ng & 1 ) == 0 ) return 1 ;
			if( ( ng & 2 ) == 0 ) return 2 ;
		} else if( ( w->dm_routine_1 == 0 && w->dm_routine_2 == 3 && w->dm_routine_3 == 1 ) || w->dm_routine_3 == 4 || w->dm_routine_3 == 5
		 || w->dm_routine_3 == 6 ){
			if( w->sjump_flag != -1 ) return 3 ;
		} else if( w->dm_routine_1 == 0 && w->dm_routine_2 == 18 ){
			return 3 ;
		}
	}
	if( w->just_defence_ok == 0 ) return 0 ;
	if( w->cpu_flag ){
		if( hd->kind_of_waza == WAZA_SUPER || ( Rnd() & 127 ) >= w->cpu_level ) return 0 ;
		else {
			if( w->jump_flag == 0 ){
				if( w->dm_routine_1 == 0 && w->dm_routine_2 == 3 && ( w->dm_routine_3 != 2 || w->timer ) ) return 0 ;
				if( ( ng & 1 ) == 0 ) return 1 ;
				if( ng & 2 ) return 0 ;
				return 2 ;
			}
			if( ( w->dm_routine_1 == 0 && w->dm_routine_2 == 3 && w->dm_routine_3 == 1 ) || w->dm_routine_3 == 4 || w->dm_routine_3 == 5
			 || w->dm_routine_3 == 6 ){
				if( w->sjump_flag != -1 ) return 3 ;
			} else if( w->dm_routine_1 == 0 && w->dm_routine_2 == 18 ) return 3 ;
			return 0 ;
		}
	}
	if( w->jump_flag == 0 ){
		if( w->dm_routine_1 == 0 && w->dm_routine_2 == 3 && ( w->dm_routine_3 != 2 || w->timer ) ) return 0 ;
		if( w->jd_nml != 0 ){
			if( ( ng & 1 ) == 0 ) return 1 ;
		}
		if( w->jd_sit != 0 ){
			if( ng & 2 ) return 0 ;
			return 2 ;
		}
		return 0 ;
	}
	if( w->jd_jmp != 0 ){
		if( ( w->dm_routine_1 == 0 && w->dm_routine_2 == 3 && w->dm_routine_3 == 1 ) || w->dm_routine_3 == 4 || w->dm_routine_3 == 5
		 || w->dm_routine_3 == 6 ){
			if( w->sjump_flag != -1 ) return 3 ;
		}
	} else if( w->dm_routine_1 == 0 && w->dm_routine_2 == 18 ) return 3 ;
	return 0 ;
}

/*==============================================================*/
/*	w makes a Just Defend of at_w's attack hd: no is jd_ok_ck's	*/
/*==============================================================*/
void jd_set( PLAYER_WORK *w, PLAYER_WORK *at_w, Uint8 no, HIT_DATA *hd )
{
	Uint8 *p ;
	Sint16 x1, x2, y1, y2 ;

	no_dm_cnt ++ ;
	w->no_dm_flag = 1 ;
	w->block_flag = -1 ;
	w->back_stop = 127 ;
	w->rl_flag = w->rl_waza ;
	w->dam_type = 0 ;
#ifdef CVS2_REV2
	if( Sys->fight_stop == 0 && Sys->time_over == 0 && at_w->ko_flag == 0 && w->ko_flag == 0 && at_w->orig_combo_timer == 0 && Sys->join_flag == 0 ){
		w->vitality += ( ( hd->atck_pow & 127 ) / 16 + 1 ) * 100 ;
#ifdef TARGET_DC
		if( Sys->home_mode == HOME_VERSUS || Sys->home_mode == HOME_REPLAY ){
			if( w->vitality > w->hdcp_vital_max ) w->vitality = w->hdcp_vital_max ;
		} else
#endif
		if( w->vitality > w->vital_max ) w->vitality = w->vital_max ;
	}
#else
	w->vitality += ( ( hd->atck_pow & 127 ) / 16 + 1 ) * 100 ;
	if( w->vitality > w->vital_max ) w->vitality = w->vital_max ;
#endif
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 18 ;
	w->routine_3 = 0 ;
	w->jd_nml = 0 ;
	w->jd_sit = 0 ;
	w->jd_jmp = 0 ;
	w->jd_nml_ng = 0 ;
	w->jd_sit_ng = 0 ;
	w->jd_jmp_ng = 0 ;
	w->block_nml = 0 ;
	w->block_sit = 0 ;
	w->block_jmp = 0 ;
	w->block_nml_ng = 0 ;
	w->block_sit_ng = 0 ;
	w->block_jmp_ng = 0 ;
	w->dash_req_f = 0 ;
	w->dash_req_b = 0 ;
	pl_com_clr( &w->sys_com_w[0] ) ;
	pl_com_clr( &w->sys_com_w[1] ) ;
	at_w->att_hit_ok = -1 ;
	at_w->shot_hit_ok = -1 ;
	if( effect_ck( at_w ) == 1 ) w->shot_hit_ok = -1 ;
	w->back_no = hd->back_no ;
	w->damage_vec = hd->damage_vec ;
	dm_dir_set( at_w, w ) ;
	if( w->jump_flag != 0 ){
		dm_rate_set( w, 0 ) ;
		w->rate_x /= 4 ;
		w->rate_gx /= 4 ;
	} else {
		dm_sub_set( w ) ;
	}
	w->back_cnt = 0 ;
	w->dm_elem = 0 ;
	if( hd->hit_stop_no >= 0 ){
		p = hit_stop_tbl[hd->hit_stop_no][1] ;
		at_w->hit_stop2 = p[0] ;
		w->hit_stop2 = p[1] ;
	} else {
		at_w->hit_stop2 = 0 ;
		w->hit_stop2 = 0 ;
	}
	at_w->hit_stop2 = at_w->hit_stop2 + 3 ;
	switch( w->groove_type ){
	case 0 :
		super_calc( w, 6 ) ;
		break ;
	case 1 :
		if( w->orig_combo_timer == 0 ) super_calc( w, 6 ) ;
		break ;
	case 2 :
		super_calc( w, 6 ) ;
		break ;
	case 3 :
	case 4 :
	case 5 :
		if( w->max_timer == 0 ) super_calc( w, 6 ) ;
		break ;
	}
	if( no == 2 ) w->stand_flag = 1 ;
	else w->stand_flag = 0 ;
	pl_char_set( w, 0, ( no - 1 ) * 3 + 22 ) ;
	pl_guard_sd( w ) ;
	pl_se77_set( w ) ;
	pl_sound65_set( w ) ;
	x1 = w->hit_at_x ;
	x2 = w->hit_dm_x ;
	x1 = ( x1 - x2 ) / 2 + x2 ;
	y1 = w->hit_at_y ;
	y2 = w->hit_dm_y ;
	w->hit_mark_x = x1 ;
	w->hit_mark_y = ( y1 - y2 ) / 2 + y2 ;
	jd_ef_set( w ) ;
}

/*==============================================================*/
/*	The way dm_w is knocked, from at_w's and the attack's		*/
/*==============================================================*/
void dm_dir_set( PLAYER_WORK *at_w, PLAYER_WORK *dm_w )
{
	dm_w->dm_rl = at_w->rl_flag ;
	if( dm_w->hit_data_adrs->dm_rl == 4 ){
		if( at_w->em_dist > 24 ) dm_w->damage_vec = 5 ;
		if( at_w->xyz.x.w.h > dm_w->xyz.x.w.h ) dm_w->dm_rl = 0 ;
		else dm_w->dm_rl = 1 ;
	} else if( dm_w->hit_data_adrs->dm_rl == 3 ){
		if( at_w->xyz.x.w.h < dm_w->xyz.x.w.h ) dm_w->dm_rl = 0 ;
		else dm_w->dm_rl = 1 ;
	} else if( dm_w->hit_data_adrs->dm_rl >= 0 ){
		dm_w->dm_rl ^= dm_w->hit_data_adrs->dm_rl ;
	} else {
		if( at_w->xyz.x.w.h > dm_w->xyz.x.w.h ) dm_w->dm_rl = 0 ;
		else dm_w->dm_rl = 1 ;
	}
}

/*==============================================================*/
/*	The damage at_w's hit does dm_w, by the attack, the grooves and	*/
/*	the vitality left, taken from dm_w's vitality					*/
/*==============================================================*/
void dm_calc( PLAYER_WORK *at_w, PLAYER_WORK *dm_w )
{
	PLAYER_WORK *w = at_w ;
	HIT_DATA *hd = dm_w->hit_data_adrs ;
	Sint16 no ;

	if( Sys->time_over || Sys->fight_stop || Sys->join_flag != 0 ) return ;
	if( dm_w->vitality < 0 ) return ;
	hit_damage[dm_w->pl_index] = 0 ;
	unk_0C25C8C3 = 1 ;
	dm_val = 0 ;
	if( effect_ck( at_w ) == 1 ) w = at_w->master_w ;
	no = ( hd->atck_pow & 127 ) * 32 + w->cpu_level ;
	no = dm_pow_tbl[no] ;
	dm_val = no * 100 ;
	if( hd->kind_of_waza != WAZA_SUPER ){
		if( dm_val ){
			if( at_w->orig_combo_timer ){
				if( hd->kind_of_waza == WAZA_NORMAL ){
					dm_val = dm_val * ( 10 - dm_w->combo_dm_cnt ) / 10 ;
					if( dm_val <= 100 ) dm_val = 100 ;
				} else {
					dm_val = dm_val * ( 10 - dm_w->combo_dm_cnt ) / 10 ;
					if( dm_val <= 100 ) dm_val = 100 ;
				}
			} else if( dm_w->combo_dm_cnt > 5 ){
				dm_val = dm_val * ( 29 - dm_w->combo_dm_cnt ) / 24 ;
				if( dm_val <= 100 ) dm_val = 100 ;
			}
		}
	}
	if( dm_w->counter_hit ) dm_val = dm_val * 120 / 100 ;
	switch( w->groove_type ){
	case 0 :
		if( w->gauge >= PL_GAUGE_LV ){
			if( w->gauge >= PL_GAUGE_LV * 2 ){
				if( w->gauge == PL_GAUGE_LV * 3 ) dm_val = dm_val * 105 / 100 ;
				else dm_val = dm_val * 102 / 100 ;
			} else {
				dm_val = dm_val * 101 / 100 ;
			}
		}
		break ;
	case 1 :
		break ;
	case 2 :
		break ;
	case 3 :
		if( w->max_timer ) dm_val = dm_val * 115 / 100 ;
		break ;
	case 4 :
		if( w->max_timer ) dm_val = dm_val * 120 / 100 ;
		break ;
	case 5 :
		if( w->max_timer ){
			switch( hd->kind_of_waza ){
			case WAZA_NORMAL :
				dm_val = dm_val * 135 / 100 ;
				break ;
			case WAZA_SPECIAL :
				dm_val = dm_val * 130 / 100 ;
				break ;
#ifdef CVS2_REV2
			case WAZA_SUPER :
				break ;
#endif
			}
		}
		if( hd->kind_of_waza == WAZA_SUPER ) dm_val = dm_val * 110 / 100 ;
		break ;
	case -1 :
		break ;
	}
	if( dm_val ){
		if( dm_w->groove_type == 5 && dm_w->max_timer ){
			dm_val -= dm_val / 8 ;
			if( dm_val <= 100 ) dm_val = 100 ;
		}
		at_rate_calc( w ) ;
		dm_rate_calc( dm_w ) ;
		if( dm_w->dam_type == -1 ) guard_rate_calc( w, hd ) ;
	}
	hit_damage[dm_w->pl_index] = dm_val ;
	total_calc( dm_w, hd ) ;
	if( dm_w->vitality < 0 && dm_w->catch_flag == 0 ) dm_ko_set( w, dm_w ) ;
}

/*==============================================================*/
/*	A guarded hit's damage, from at_w's attack hd				*/
/*==============================================================*/
void guard_rate_calc( PLAYER_WORK *at_w, HIT_DATA *hd )
{
	if( at_w->catch_flag == 0 ){
		if( hd->kezuri ){
			if( dm_val ){
				dm_val = dm_val / 8 ;
				if( dm_val <= 100 ) dm_val = 100 ;
			}
		} else {
			dm_val = 0 ;
		}
	}
}

/*==============================================================*/
/*	The damage by the vitality dm_w has left					*/
/*==============================================================*/
void dm_rate_calc( PLAYER_WORK *dm_w )
{
	if( dm_w->vitality <= (Sint16)( dm_w->vital_max * 15 / 100 ) ) dm_val = dm_val * 75 / 100 ;
	else if( dm_w->vitality <= (Sint16)( dm_w->vital_max * 30 / 100 ) ) dm_val = dm_val * 90 / 100 ;
	if( dm_val ){
		if( dm_val <= 100 ) dm_val = 100 ;
	}
}

/*==============================================================*/
/*	The damage by the attacker w: its character, its vitality left	*/
/*	and the damage's level										*/
/*==============================================================*/
void at_rate_calc( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	PL08_LOCAL *lw = PL08_LW( em ) ;

	switch( w->dm_rate ){
	case 0 :
		dm_val = dm_val * 82 / 100 ;
		break ;
	case 1 :
		break ;
	case 2 :
		dm_val = dm_val * 117 / 100 ;
		break ;
	case 3 :
		dm_val = dm_val * 130 / 100 ;
		if( em->dm_rate == 3 ) dm_val = dm_val * 80 / 100 ;
		break ;
	}
	if( em->pl_type == PL_VEGA && lw->mask_flag == 0 ) dm_val = dm_val * 125 / 100 ;
	if( w->pl_type == PL_VEGA && lw->mask_flag == 0 ) dm_val = dm_val * 105 / 100 ;
	if( ( w->pl_type == PL_SHIN_GOUKI || w->pl_type == PL_GOD_RUGAL ) && w->cpu_flag ) dm_val = dm_val * 150 / 100 ;
	if( w->vitality <= (Sint16)( w->vital_max * 15 / 100 ) ) dm_val = dm_val * 110 / 100 ;
	else if( w->vitality <= (Sint16)( w->vital_max * 30 / 100 ) ) dm_val = dm_val * 105 / 100 ;
	switch( Sys->damage_level ){
	case 0 :
		dm_val = dm_val * 80 / 100 ;
		break ;
	case 1 :
		dm_val = dm_val ;	/* left out of the build */
		break ;
	case 2 :
		dm_val = dm_val * 120 / 100 ;
		break ;
	case 3 :
		dm_val = dm_val * 140 / 100 ;
		break ;
	}
	if( w->orig_combo_timer ) dm_val = dm_val * 80 / 100 ;
	if( w->pl_type == PL_VEGA ) dm_val = dm_val * 95 / 100 ;
	if( dm_val ){
		if( dm_val <= 100 ) dm_val = 100 ;
	}
	if( dm_val > 0x7fff ) dm_val = 0x7fff ;
}

/*==============================================================*/
/*	The hit's damage taken from dm_w's vitality, and added to its	*/
/*	combo's															*/
/*==============================================================*/
static void total_calc( PLAYER_WORK *dm_w, HIT_DATA *hd )
{
	hit_damage[dm_w->pl_index] = dm_val ;
	if( Sys->play_mode != PLAY_DEMO ){
		if( Sys->vital_mode[dm_w->pl_index] != 3 ) dm_w->vitality = dm_w->vitality - hit_damage[dm_w->pl_index] ;
	}
#ifdef CVS2_REV2
	total_damage[dm_w->pl_index] = hit_damage[dm_w->pl_index] + total_damage[dm_w->pl_index] ;	/* the Dreamcast's doesn't start it again here */
#else
	if( dm_w->combo_dm_cnt == 1 || dm_w->dam_type == -1 ) total_damage[dm_w->pl_index] = 0 ;
	total_damage[dm_w->pl_index] = hit_damage[dm_w->pl_index] + total_damage[dm_w->pl_index] ;
#endif
	if( total_damage[dm_w->pl_index] >= 0x7fff || total_damage[dm_w->pl_index] < 0 ) total_damage[dm_w->pl_index] = 0x7fff ;
	if( total_damage[dm_w->pl_index] > dm_w->vital_max / 4 ){
		if( Sys->hit_se_timer == 0 ){
			Sys->hit_se_timer = 300 ;
			if( Sys->play_mode != PLAY_DEMO ){
				if( pl_work[0].ko_flag == 0 && pl_work[1].ko_flag == 0 ){
					if( na_check() == 1 ) CpSnd_na_vo_Req( 0x8e, 8 ) ;
				}
			}
		}
	}
#ifdef TARGET_DC
	if( ( ( hd->atck_pow & 128 ) || Sys->no_death_flag ) && dm_w->vitality < 0 ) dm_w->vitality = 0 ;
#else
	if( ( hd->atck_pow & 128 ) && dm_w->vitality < 0 ) dm_w->vitality = 0 ;
#endif
	switch( Sys->vital_mode[dm_w->pl_index] ){
	case 2 :
	case 3 :
	case 1 :
		if( dm_w->vitality < 0 ) dm_w->vitality = 0 ;
		break ;
	case 0 :
		dm_w->vitality = dm_w->vitality ;	/* left out of the build */
		break ;
	}
	if( hd->kind_of_waza == WAZA_NODEATH && dm_w->vitality < 0 ) dm_w->vitality = 0 ;
}

/*==============================================================*/
/*	dm_w is beaten												*/
/*==============================================================*/
static void dm_ko_set( PLAYER_WORK *at_w, PLAYER_WORK *dm_w )
{
	dm_w->vitality = -1 ;
	dm_w->vital_old = -1 ;
	dm_w->guard_break_flag = 0 ;
	dm_w->routine_0 = 1 ;
	dm_w->routine_1 = 1 ;
	dm_w->routine_2 = 0 ;
	dm_w->routine_3 = 0 ;
	if( dm_w->guard_flag == 0 ) dm_calc_die( dm_w ) ;
	else no_guard_set( at_w, dm_w ) ;
}

/*==============================================================*/
/*	The gauge a hit gives: the attacker's by the hit, then dm_w's	*/
/*==============================================================*/
void sp_point_set( PLAYER_WORK *dm_w )
{
	PLAYER_WORK *em = dm_w->em_w ;
	HIT_DATA *hd = dm_w->hit_data_adrs ;
	Sint16 no ;

	if( em->vitality < 0 || dm_w->vitality < 0 ) return ;
	no = hd->gauge_pnt ;
	if( no == 0 ){
		switch( hd->kind_of_waza ){
		case WAZA_NORMAL :
			if( dm_w->dam_type == -1 ) no = 1 ;
			else if( dm_w->combo_dm_cnt != 1 ) no = 2 ;
			else {
				switch( em->atck_level ){
				case 0 :
					no = 2 ;
					break ;
				case 1 :
					no = 4 ;
					break ;
				case 2 :
					no = 6 ;
					break ;
				}
			}
			break ;
		case WAZA_SPECIAL :
			if( dm_w->dam_type == -1 ) no = 1 ;
			else if( dm_w->combo_dm_cnt == 1 ) no = 4 ;
			else no = 2 ;
			break ;
		case WAZA_SUPER :
		case WAZA_NODEATH :
			no = 0 ;
			break ;
		}
	} else if( no == -1 ){
		no = 0 ;
	}
	no *= 2 ;
	super_add( em, no ) ;
	damage_point_set( dm_w ) ;
}

/*==============================================================*/
/*	The gauge dm_w takes from the hit, by its groove			*/
/*==============================================================*/
void damage_point_set( PLAYER_WORK *dm_w )
{
	HIT_DATA *hd = dm_w->hit_data_adrs ;
	Sint16 no ;

	if( dm_w->dam_type == -1 && dm_w->groove_type == 5 ) return ;
	if( dm_w->routine_2 == 18 ) return ;
#ifdef CVS2_REV2
	if( dm_w->routine_2 == 13 ) return ;
#endif
	if( hd->atck_pow & 127 ){
		if( dm_w->max_timer == 0 ){
			if( dm_w->groove_type == 5 ){
				no = hd->atck_pow & 127 ;
#ifdef CVS2_REV2
				if( no < 126 ) no = ( no + 2 ) & 127 ;	/* the Dreamcast's doesn't wrap */
#else
				no = ( no + 2 ) & 127 ;
#endif
				if( dm_w->vitality <= dm_w->vital_max / 2 ){
					if( dm_w->vitality <= dm_w->vital_max / 4 ) no = no * 125 / 100 ;
					else no = no * 110 / 100 ;
					no &= 127 ;
				}
				super_calc( dm_w, no ) ;
			} else {
				super_calc( dm_w, 2 ) ;
			}
		} else if( dm_w->groove_type == 4 && dm_w->max_timer == 0 ){
			super_calc( dm_w, 1 ) ;
		}
	}
	sp_gauge_up_sub( dm_w ) ;
}

/*==============================================================*/
/*	The taunt: its count, and the opponent's gauge by its groove	*/
/*==============================================================*/
void provoke_gauge_up( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	w->chouhatsu_flag = 1 ;
	if( Sys->vs_flag == 0 && w->cpu_flag == 0 ){
		w->chouhatsu_cnt ++ ;
		if( w->chouhatsu_cnt > 99 ) w->chouhatsu_cnt = 99 ;
	}
	switch( em->groove_type ){
	case 0 :
		super_calc( em, 21 ) ;
		break ;
	case 1 :
		if( em->orig_combo_timer == 0 ) super_calc( em, 18 ) ;
		break ;
	case 2 :
		super_calc( em, 24 ) ;
		break ;
	case 3 :
		if( em->max_timer == 0 ) super_calc( em, 12 ) ;
		break ;
	case 4 :
		if( em->max_timer == 0 ) super_calc( em, 27 ) ;
		break ;
	case 5 :
		if( em->max_timer == 0 ) super_calc( em, 9 ) ;
		break ;
	}
	sp_gauge_up_sub( em ) ;
}

/*==============================================================*/
/*	The super combo gauge added to (or taken from), by w's groove	*/
/*==============================================================*/
void super_calc( PLAYER_WORK *w, Sint16 no )
{
	PLAYER_WORK *em = w->em_w ;

#ifdef CVS2_REV2
	if( Sys->time_over != 0 || w->win_flag != 0 || w->ko_flag != 0 || em->ko_flag != 0 || w->orig_combo_timer != 0 || Sys->join_flag != 0 ) return ;
#else
	if( Sys->fight_stop && Sys->time_over && w->win_flag && w->ko_flag && em->ko_flag && w->orig_combo_timer && Sys->join_flag ) return ;
#endif
	if( no > 0 ){
		switch( w->groove_type ){
		case 0 :
			if( w->gauge >= 168 ) return ;
			if( no == 0 ) no = 1 ;
			if( w->gauge < 56 && w->gauge + no >= 56 ) pl_gauge_se_set( w ) ;
			if( w->gauge < 112 && w->gauge + no >= 112 ) pl_gauge_se_set( w ) ;
			w->gauge = no + w->gauge ;
			if( w->gauge < 168 ) return ;
			w->gauge = 168 ;
			pl_gauge_se_set( w ) ;
			break ;
		case 1 :
			if( w->orig_combo_timer != 0 ) return ;
			if( w->gauge >= 144 ) return ;
			if( no == 0 ) no = 1 ;
			if( w->gauge < 72 && w->gauge + no >= 72 ) pl_gauge_se_set( w ) ;
			w->gauge = no + w->gauge ;
			if( w->gauge < 144 ) return ;
			w->gauge = 144 ;
			pl_gauge_se_set( w ) ;
			break ;
		case 2 :
			if( w->gauge >= 192 ) return ;
			if( no == 0 ) no = 1 ;
			w->gauge = no + w->gauge ;
			if( w->gauge < 192 ) return ;
			w->gauge = 192 ;
			pl_gauge_se_set( w ) ;
			break ;
		case 3 :
			if( w->gauge >= 100 ) return ;
			if( no == 0 ) no = 1 ;
			w->gauge = no + w->gauge ;
			if( w->gauge < 100 ) return ;
			w->gauge = 100 ;
			sp_gauge_up_sub( w ) ;
			pl_gauge_se_set( w ) ;
			break ;
		case 4 :
			if( w->max_timer ) return ;
			if( w->gauge >= 216 ) return ;
			if( no == 0 ) no = 1 ;
			if( w->gauge < 72 && w->gauge + no >= 72 ) pl_gauge_se2_set( w ) ;
			if( w->gauge < 144 && w->gauge + no >= 144 ) pl_gauge_se2_set( w ) ;
			w->gauge = no + w->gauge ;
			if( w->gauge < 216 ) return ;
			w->gauge = 216 ;
			pl_gauge_se_set( w ) ;
			pl_gauge_se2_set( w ) ;
			break ;
		case 5 :
			if( w->gauge >= 72 ) return ;
			if( no == 0 ) no = 1 ;
			w->gauge = no + w->gauge ;
			if( w->gauge < 72 ) return ;
			w->gauge = 72 ;
			sp_gauge_up_sub( w ) ;
			pl_gauge_se_set( w ) ;
			break ;
		case -1 :
			break ;
		}
	} else {
		w->gauge = no + w->gauge ;
		if( w->gauge < 0 ) w->gauge = 0 ;
#ifdef TARGET_DC
		if( no ){
			if( Sys->gauge_mode[w->pl_index] ) w->gauge_fill_cnt = 120 ;
		}
#endif
	}
}

/*==============================================================*/
/*	The gauge an attack of w's gives: the same, but none in the	*/
/*	grooves whose gauges fill otherwise							*/
/*==============================================================*/
void super_add( PLAYER_WORK *w, Sint16 no )
{
	PLAYER_WORK *em = w->em_w ;

#ifdef CVS2_REV2
	if( Sys->time_over != 0 || w->win_flag != 0 || w->ko_flag != 0 || em->ko_flag != 0 || w->orig_combo_timer != 0 || Sys->join_flag != 0 ) return ;
#else
	if( Sys->fight_stop && Sys->time_over && w->win_flag && w->ko_flag && em->ko_flag && w->orig_combo_timer && Sys->join_flag ) return ;
#endif
	if( no > 0 ){
		switch( w->groove_type ){
		case 0 :
			if( w->gauge >= 168 ) return ;
			if( no == 0 ) no = 1 ;
			if( w->gauge < 56 && w->gauge + no >= 56 ) pl_gauge_se_set( w ) ;
			if( w->gauge < 112 && w->gauge + no >= 112 ) pl_gauge_se_set( w ) ;
			w->gauge = no + w->gauge ;
			if( w->gauge < 168 ) return ;
			w->gauge = 168 ;
			pl_gauge_se_set( w ) ;
			break ;
		case 1 :
			if( w->orig_combo_timer != 0 ) return ;
			if( w->gauge >= 144 ) return ;
			if( no == 0 ) no = 1 ;
			if( w->gauge < 72 && w->gauge + no >= 72 ) pl_gauge_se_set( w ) ;
			w->gauge = no + w->gauge ;
			if( w->gauge < 144 ) return ;
			w->gauge = 144 ;
			pl_gauge_se_set( w ) ;
			break ;
		case 2 :
			if( w->gauge >= 192 ) return ;
			if( no == 0 ) no = 1 ;
			w->gauge = no + w->gauge ;
			if( w->gauge < 192 ) return ;
			w->gauge = 192 ;
			pl_gauge_se_set( w ) ;
			break ;
		case 3 :
			break ;
		case 4 :
			if( w->max_timer ) return ;
			if( w->gauge >= 216 ) return ;
			if( no == 0 ) no = 1 ;
			if( w->gauge < 72 && w->gauge + no >= 72 ) pl_gauge_se2_set( w ) ;
			if( w->gauge < 144 && w->gauge + no >= 144 ) pl_gauge_se2_set( w ) ;
			w->gauge = no + w->gauge ;
			if( w->gauge < 216 ) return ;
			w->gauge = 216 ;
			pl_gauge_se_set( w ) ;
			pl_gauge_se2_set( w ) ;
			break ;
		case 5 :
			break ;
		case -1 :
			break ;
		}
	} else {
		w->gauge = no + w->gauge ;
		if( w->gauge < 0 ) w->gauge = 0 ;
#ifdef TARGET_DC
		if( no ){
			if( Sys->gauge_mode[w->pl_index] ) w->gauge_fill_cnt = 120 ;
		}
#endif
	}
}

/*==============================================================*/
/*	The two fighters pushed apart; the one whose push_prio_flag	*/
/*	or kabe_flag is set pushes the other						*/
/*==============================================================*/
void oshi_move( void )
{
	pl_work[0].push_flag = 0 ;
	pl_work[1].push_flag = 0 ;
	if( pl_work[0].push_prio_flag != 0 || pl_work[1].push_prio_flag != 0 ){
		if( pl_work[0].push_prio_flag ) oshi_check( &pl_work[1], &pl_work[0] ) ;
		else oshi_check( &pl_work[0], &pl_work[1] ) ;
		pl_work[0].push_prio_flag = 0 ;
		pl_work[1].push_prio_flag = 0 ;
	} else if( pl_work[0].kabe_flag ){
		if( pl_work[0].kabe_flag == 1 ){
			if( pl_work[0].rl_flag == 1 ) oshi_check( &pl_work[1], &pl_work[0] ) ;
			else oshi_check( &pl_work[0], &pl_work[1] ) ;
		} else if( pl_work[0].rl_flag == 0 ) oshi_check( &pl_work[1], &pl_work[0] ) ;
		else oshi_check( &pl_work[0], &pl_work[1] ) ;
	} else if( pl_work[1].kabe_flag ){
		if( pl_work[1].kabe_flag == 1 ){
			if( pl_work[1].rl_flag == 1 ) oshi_check( &pl_work[1], &pl_work[0] ) ;
			else oshi_check( &pl_work[0], &pl_work[1] ) ;
		} else if( pl_work[1].rl_flag == 0 ) oshi_check( &pl_work[1], &pl_work[0] ) ;
		else oshi_check( &pl_work[0], &pl_work[1] ) ;
	} else {
		oshi_check( &pl_work[0], &pl_work[1] ) ;
	}
}

/*==============================================================*/
/*	Each shot against each of the other side's					*/
/*==============================================================*/
void pshl_pshl_check( void )
{
	PLAYER_WORK *w1, *w2 ;

	w1 = shot_top[0] ;
	if( w1 ){
		do {
			if( w1->disp_flag ){
				w2 = shot_top[0] ;
				if( w2 ){
					do {
						if( w2->disp_flag && w1 != w2 && w1->master_id != w2->master_id && ( w1->muteki_flag == 0 || w2->muteki_flag == 0 )
						 && w1->be_flag == 1 && w2->be_flag == 1 && w1->routine_0 == 1 && w2->routine_0 == 1
						 && w1->frame_box->body_box0 != 0 && w2->frame_box->body_box0 ){
							HIT_BOX *box1 = &w1->body_box_tbl0[w1->frame_box->body_box0] ;
							HIT_BOX *box2 = &w2->body_box_tbl0[w2->frame_box->body_box0] ;

							if( hit_range_ck2( w1, w2, box1, box2 ) == 1 ) pshl_vs_sub( w1, w2 ) ;
						}
					} while( ( w2 = w2->behind_w ) ) ;
				}
			}
		} while( ( w1 = w1->behind_w ) ) ;
	}
}

/*==============================================================*/
/*	Two shots met: one that sends shots back turns the other	*/
/*	round to its own side; otherwise both are hit				*/
/*==============================================================*/
static void pshl_vs_sub( PLAYER_WORK *w1, PLAYER_WORK *w2 )
{
	PLAYER_WORK *pw, *em ;

	if( w1->shell_vs_refrect < 0 || w2->shell_vs_refrect < 0 ){
		if( w1->shell_vs_refrect < 0 && w2->shell_vs_refrect < 0 ) ;	/* both: they only clash */
		else if( w1->shell_vs_refrect < 0 ){
			if( w2->shell_vs_refrect == 1 ){
				pw = w1->master_w ;
				em = pw->em_w ;
				pw->shot_out_cnt ++ ;
				pw->atemi_bonus = -1 ;
				em->shot_out_cnt -- ;
				pw->shot_w = w2 ;
				if( em->shot_w == w2 ) em->shot_w = 0 ;
				w2->be_flag = 1 ;
				w2->shell_vs_refrect = 0 ;
				w2->routine_0 = 1 ;
				w2->routine_1 = 0 ;
				w2->routine_2 = 0 ;
				w2->routine_3 = 0 ;
				w2->rate_x = -( w2->rate_x * 15 / 10 ) ;
				w2->rate_gx = -w2->rate_gx ;
				w2->master_id = w1->master_id ;
				w2->rl_flag = w1->rl_flag ;
				w2->refrect_flag = 1 ;
				w2->orig_combo_timer = w1->orig_combo_timer ;
				if( pw->pl_type == PL_RUGAL ) pl_sound_set( pw, 43 ) ;
				else ef_se42_set( w1 ) ;
				pshl_damage( w1 ) ;
				return ;
			}
		} else if( w2->shell_vs_refrect < 0 ){
			if( w1->shell_vs_refrect == 1 ){
				pw = w2->master_w ;
				em = pw->em_w ;
				em->shot_out_cnt -- ;
				pw->atemi_bonus = -1 ;
				pw->shot_out_cnt ++ ;
				pw->shot_w = w1 ;
				if( em->shot_w == w1 ) em->shot_w = 0 ;
				w1->be_flag = 1 ;
				w1->shell_vs_refrect = 0 ;
				w1->routine_0 = 1 ;
				w1->routine_1 = 0 ;
				w1->routine_2 = 0 ;
				w1->routine_3 = 0 ;
				w1->rate_x = -( w1->rate_x * 15 / 10 ) ;
				w1->rate_gx = -w1->rate_gx ;
				w1->master_id = w2->master_id ;
				w1->rl_flag = w2->rl_flag ;
				w1->refrect_flag = 1 ;
				w1->orig_combo_timer = w2->orig_combo_timer ;
				if( pw->pl_type == PL_RUGAL ) pl_sound_set( pw, 43 ) ;
				else ef_se42_set( w2 ) ;
				pshl_damage( w2 ) ;
				return ;
			}
		} else {
			return ;
		}
	}
	pshl_damage( w1 ) ;
	pshl_damage( w2 ) ;
	ef_se42_set( w1 ) ;
}

/*==============================================================*/
/*	A shot's hit counted: it ends after its last				*/
/*==============================================================*/
static void pshl_damage( PLAYER_WORK *w )
{
	w->be_flag ++ ;
	if( w->shot_keep_flag == 0 ){
		w->routine_0 = 1 ;
		w->routine_1 = 1 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
		w->att_hit_ok = -2 ;
		if( -- w->vitality < 0 || w->shot_one_hit != 0 ){
			w->vitality = -1 ;
			w->routine_0 = 2 ;
			w->routine_1 = 0 ;
			w->shot_one_hit = 0 ;
		}
	} else {
		w->att_hit_ok = -3 ;
		w->hit_end_flag = 1 ;
	}
}

/*==============================================================*/
/*	Each shot against the other side's fighter					*/
/*==============================================================*/
void pshl_pl_check( void )
{
	PLAYER_WORK *w, *em ;

	w = shot_top[0] ;
	if( w ){
		do {
			if( w->disp_flag && w->be_flag == 1 && w->hit_end_flag == 0 && w->routine_0 == 1 ){
				if( w->master_id != 0 ) em = &pl_work[0] ;
				else em = &pl_work[1] ;
				if( em->master_id != w->master_id && vs_no_hit_ck( em ) == 1 && w->cg_adrs->atck_no ){
					w->hit_box_bit = 0 ;
					pl_ck_sub( w, em ) ;
					if( w->hit_box_bit ) pshl_pl_hit( w, em ) ;
				}
			}
		} while( ( w = w->behind_w ) ) ;
	}
}

/*==============================================================*/
/*	Shot w hits fighter em										*/
/*==============================================================*/
static void pshl_pl_hit( PLAYER_WORK *w, PLAYER_WORK *em )
{
	PLAYER_WORK *pw = em->em_w ;
#ifndef CVS2_REV2
	Sint32 unk[2] ;	/* not used: the arcade's frame has it */
#endif

	dm_data_set( w, em ) ;
	if( em->pl_index == 0 ) gp_at_checker( pw, em, &hit_st0 ) ;
	else gp_at_checker( pw, em, &hit_st1 ) ;
	w->be_flag ++ ;
	if( w->shot_keep_flag == 0 ){
		w->routine_0 = 1 ;
		w->routine_1 = 1 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
		if( -- w->vitality < 0 ){
			w->routine_0 = 2 ;
			w->routine_1 = 0 ;
		}
	} else {
		if( em->guard_flag == 0 ){
			if( em->block_flag == 1 ) w->att_hit_ok = -2 ;
			else if( em->block_flag != -1 ) w->att_hit_ok = 1 ;
			else w->att_hit_ok = -1 ;
		} else w->att_hit_ok = -1 ;
		w->hit_end_flag = 1 ;
	}
}

/*==============================================================*/
/*	w1's push box against w2's: w2 is pushed by the one whose	*/
/*	kabe_flag is set, or both half way						*/
/*==============================================================*/
static void oshi_check( PLAYER_WORK *w1, PLAYER_WORK *w2 )
{
	HIT_BOX b1, b2 ;
	Uint8 n1, n2 ;
	Sint16 p1, len, size ;	/* size: the two boxes' half sizes together */
	Uint8 dir ;

	n1 = w1->frame_box->push_box ;
	n2 = w2->frame_box->push_box ;
	b1 = w1->push_box_tbl[n1] ;
	b2 = w2->push_box_tbl[n2] ;
	if( n1 == 0 || n2 == 0 ) return ;
	if( w1->catch_flag != 0 || w2->catch_flag ) return ;
	if( w1->routine_0 == 1 && w1->routine_1 == 2 && w1->routine_2 == 3 ) return ;
	if( w2->routine_0 == 1 && w2->routine_1 == 2 && w2->routine_2 == 3 ) return ;
	p1 = w1->xyz.y.w.h + b1.y ;
	len = w2->xyz.y.w.h + b2.y ;
	len -= p1 ;
	if( len < 0 ) len = -len ;
	size = b1.h + b2.h ;
	len -= size ;
	if( len >= 0 ) return ;
	p1 = b1.x ;
	if( w1->rl_flag != 0 ) p1 = -p1 ;
	p1 += w1->xyz.x.w.h ;
	len = b2.x ;
	if( w2->rl_flag ) len = -len ;
	len += w2->xyz.x.w.h ;
	len -= p1 ;
	if( len < 0 ){
		len = -len ;
		dir = 1 ;
	} else {
		dir = 0 ;
	}
	size = b1.w + b2.w ;
	len -= size ;
	if( len > 0 ) return ;
	w1->push_flag = 1 ;
	w2->push_flag = 1 ;
	if( w1->kabe_flag != 0 ){
		if( w2->kabe_flag == 0 ) kabe_oshi_set( w1, w2, -len ) ;
		else kabe_oshi_set( w2, w1, -len ) ;
	} else if( w2->kabe_flag != 0 ){
		kabe_oshi_set( w2, w1, -len ) ;
	} else {
		oshi_set( w1, w2, -len, dir ) ;
	}
}

/*==============================================================*/
/*	w2 pushed by len, the way w1's kabe_flag says					*/
/*==============================================================*/
static void kabe_oshi_set( PLAYER_WORK *w1, PLAYER_WORK *w2, Sint16 len )
{
	if( w1->kabe_flag == 1 ) w2->xyz.x.w.h += len ;
	else w2->xyz.x.w.h -= len ;
}

/*==============================================================*/
/*	Both pushed half of len apart; dir is 1 when w2 is on w1's	*/
/*	left															*/
/*==============================================================*/
static void oshi_set( PLAYER_WORK *w1, PLAYER_WORK *w2, Sint16 len, Uint8 dir )
{
	Sint16 m1, m2 ;

	len = len / 2 ;
	m2 = len ;
	m1 = -m2 ;
	if( dir == 1 && w1->xyz.x.w.h >= w2->xyz.x.w.h ){
		m1 = -m1 ;
		m2 = -m2 ;
	}
	w1->xyz.x.w.h += m1 ;
	w2->xyz.x.w.h += m2 ;
}

/*==============================================================*/
/*	1 when box at of at_w's meets box dm of dm_w's; where they	*/
/*	are is kept in dm_w's hit_at_x to hit_dm_y					*/
/*==============================================================*/
int hit_range_ck( PLAYER_WORK *at_w, PLAYER_WORK *dm_w, HIT_BOX *at, HIT_BOX *dm )
{
	Sint16 ap, dp ;
	Uint16 len ;

	ap = at->x ;
	if( at_w->rl_flag ) ap = -ap ;
	dp = dm->x ;
	if( dm_w->rl_flag ) dp = -dp ;
	ap += at_w->xyz.x.w.h ;
	dp += dm_w->xyz.x.w.h ;
	dm_w->hit_at_x = ap ;
	dm_w->hit_dm_x = dp ;
	len = dp - ap ;
	if( ( Sint16 )len < 0 ) len = -len ;
	if( ( Uint16 )( at->w + dm->w ) >= len ){
		ap = at->y + at_w->xyz.y.w.h ;
		dp = dm->y + dm_w->xyz.y.w.h ;
		dm_w->hit_at_y = ap ;
		dm_w->hit_dm_y = dp ;
		dp -= ap ;
		len = dp ;
		if( ( Sint16 )len < 0 ) len = -len ;
		if( ( Uint16 )( at->h + dm->h ) >= len ) return 1 ;
	}
	return 0 ;
}

/*==============================================================*/
/*	The same, without keeping where they met					*/
/*==============================================================*/
static int hit_range_ck2( register PLAYER_WORK *at_w, PLAYER_WORK *dm_w, HIT_BOX *at, HIT_BOX *dm )
{
	Sint16 ax, ay ;
	Uint16 len ;

	ax = at->x ;
	if( at_w->rl_flag ) ax = -ax ;
	len = dm->x ;
	if( dm_w->rl_flag ) len = -len ;
	ax += at_w->xyz.x.w.h ;
	len += dm_w->xyz.x.w.h ;
	len = len - ax ;
	if( ( Sint16 )len < 0 ) len = -len ;
	/* each test made a Uint16 before it is tested */
	if( ( Uint16 )( at->w + dm->w >= len ) ){
		ay = at->y + at_w->xyz.y.w.h ;
		len = dm->y + dm_w->xyz.y.w.h ;
		len = len - ay ;
		if( ( Sint16 )len < 0 ) len = -len ;
		if( ( Uint16 )( at->h + dm->h >= len ) ) return 1 ;
	}
	return 0 ;
}

/*==============================================================*/
/*	1 for an effect's work, 0 for a fighter's					*/
/*==============================================================*/
int effect_ck( PLAYER_WORK *w )
{
	if( w->work_kind != W_PL ) return 1 ;
	return 0 ;
}

/*==============================================================*/
/*	1 when w's attack no would beat the opponent: its damage	*/
/*	worked out as dm_calc does									*/
/*==============================================================*/
int dm_ko_ck( PLAYER_WORK *w, int no )
{
	PLAYER_WORK *em = w->em_w ;
	HIT_DATA *hd = &w->hit_data_tbl[no] ;

	if( hd->atck_pow & 128 ) return 0 ;
	if( Sys->play_mode == PLAY_DEMO ) return 0 ;
	switch( Sys->vital_mode[w->pl_index] ){
	case 2 :
	case 3 :
	case 1 :
		return 0 ;
	case 0 :
		break ;
	}
	dm_val = dm_pow_tbl[( hd->atck_pow & 127 ) * 32 + w->cpu_level] * 100 ;
	if( hd->kind_of_waza != WAZA_SUPER && dm_val ){
		if( w->orig_combo_timer ){
			if( hd->kind_of_waza == WAZA_NORMAL ){
				dm_val = dm_val * ( 10 - em->combo_dm_cnt ) / 10 ;
				if( dm_val <= 100 ) dm_val = 100 ;
			} else {
				dm_val = dm_val * ( 10 - em->combo_dm_cnt ) / 10 ;
				if( dm_val <= 100 ) dm_val = 100 ;
			}
		} else if( em->combo_dm_cnt > 5 ){
			dm_val = dm_val * ( 29 - em->combo_dm_cnt ) / 24 ;
			if( dm_val <= 100 ) dm_val = 100 ;
		}
	}
	if( em->counter_hit ) dm_val = dm_val * 120 / 100 ;
	switch( w->groove_type ){
	case 0 :
		if( w->gauge >= PL_GAUGE_LV ){
			if( w->gauge >= PL_GAUGE_LV * 2 ){
				if( w->gauge == PL_GAUGE_LV * 3 ) dm_val = dm_val * 105 / 100 ;
				else dm_val = dm_val * 102 / 100 ;
			} else {
				dm_val = dm_val * 101 / 100 ;
			}
		}
		break ;
	case 1 :
		break ;
	case 2 :
		break ;
	case 3 :
		if( w->max_timer ) dm_val = dm_val * 115 / 100 ;
		break ;
	case 4 :
		if( w->max_timer ) dm_val = dm_val * 120 / 100 ;
		break ;
	case 5 :
		if( w->max_timer ){
			switch( hd->kind_of_waza ){
			case WAZA_NORMAL :
				dm_val = dm_val * 135 / 100 ;
				break ;
			case WAZA_SPECIAL :
				dm_val = dm_val * 130 / 100 ;
				break ;
			case WAZA_SUPER :
#ifndef CVS2_REV2
				dm_val = dm_val * 110 / 100 ;
#endif
				break ;
			}
		}
#ifdef CVS2_REV2
		if( hd->kind_of_waza == WAZA_SUPER ) dm_val = dm_val * 110 / 100 ;	/* the second version's, gauge or not */
#endif
		break ;
	case -1 :
		break ;
	}
	if( dm_val ){
		if( em->groove_type == 5 && em->max_timer ){
			dm_val -= dm_val / 8 ;
			if( dm_val <= 100 ) dm_val = 100 ;
		}
		at_rate_calc( w ) ;
		dm_rate_calc( em ) ;
		if( em->dam_type == -1 ) guard_rate_calc( w, hd ) ;
	}
	if( em->vitality < dm_val ) return 1 ;
	return 0 ;
}
