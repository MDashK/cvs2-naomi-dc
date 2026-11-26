/* The fighters' shared actions: the throws' checks and holds, the gauge's checks, the special moves
   and super combos started, the attacks, the landings and the moves by speed. */
#include "player.h"

extern Sint16 total_damage[2] ;

/* the state of the one thrown when it was grabbed, for the score */
static HIT_ST catch_hit_st ;

static int jcatch_ck( PLAYER_WORK *w, PLAYER_WORK *em, int no ) ;
static int catch_hit_ck( PLAYER_WORK *w, PLAYER_WORK *em, int no ) ;
static int jcatch_hit_ck( PLAYER_WORK *w, PLAYER_WORK *em, int no ) ;
static int catch_area_ck( PLAYER_WORK *w, PLAYER_WORK *em, int no, HIT_BOX *box ) ;
static int jcatch_area_ck( PLAYER_WORK *w, PLAYER_WORK *em, int no, HIT_BOX *box ) ;
static void pl_sp_ok( PLAYER_WORK *w, int ground ) ;
static int pl_sp_ok_ck_1( PLAYER_WORK *w, int ground ) ;
static int pl_sp_ok_ck_2( PLAYER_WORK *w, int no, int sa ) ;
static int pl_oricom_ok_ck( PLAYER_WORK *w, int no, int sa ) ;
static int pl_max_start_ok_ck( PLAYER_WORK *w, int no, int sa ) ;
static void combo_last_ck( PLAYER_WORK *w, Uint8 lvl ) ;
static void rate_dash0( PLAYER_WORK *w ) ;
static void rate_dash1( PLAYER_WORK *w ) ;
static void rate_dash2( PLAYER_WORK *w ) ;
static void rate_dash3( PLAYER_WORK *w ) ;
static void rate_run0( PLAYER_WORK *w ) ;
static void rate_run1( PLAYER_WORK *w ) ;
static void rate_run2( PLAYER_WORK *w ) ;
static void auto_atck_ck( PLAYER_WORK *w, PLAYER_WORK *em, HIT_DATA *hd ) ;

/****************************************************************/
/*			The throws: the opponent grabbed if it can be		*/
/****************************************************************/
int pl_jcatch_ck( PLAYER_WORK *w, int no )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->jump_flag == 0 ) return 0 ;
	return jcatch_ck( w, em, no ) ;
}

/*==============================================================*/
int pl_catch_stand_ck( PLAYER_WORK *w, int no )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->stand_flag ) return 0 ;
	return jcatch_ck( w, em, no ) ;
}

/*==============================================================*/
int pl_jcatch3_ck( PLAYER_WORK *w, int no )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->jump_flag ) return 0 ;
	return jcatch_ck( w, em, no ) ;
}

/*==============================================================*/
int pl_jcatch2_ck( PLAYER_WORK *w, int no )
{
	PLAYER_WORK *em = w->em_w ;

	return jcatch_ck( w, em, no ) ;
}

/*==============================================================*/
static int jcatch_ck( PLAYER_WORK *w, PLAYER_WORK *em, int no )
{
	if( em->catch_ng_timer || em->muteki_timer || em->muteki_flag || em->cc_muteki_timer || em->catch_flag || Sys->fight_stop ) return 0 ;
	if( em->routine_0 == 1 ){
		int act = em->routine_1 ;

		if( act == 0 || act == 2 ) return jcatch_hit_ck( w, em, no ) ;
	}
	if( em->guard_break_timer ) return jcatch_hit_ck( w, em, no ) ;
	if( em->routine_1 != 1 || ( em->dam_r_no != 6 && ( !w->orig_combo_timer || em->dam_type == -1 ) ) ) return 0 ;
	return jcatch_hit_ck( w, em, no ) ;
}

/*==============================================================*/
int pl_catch_ck( PLAYER_WORK *w, int no )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->catch_ng_timer || em->muteki_timer || em->muteki_flag || em->cc_muteki_timer || em->catch_flag || em->jump_flag || Sys->fight_stop ) return 0 ;
	if( em->routine_0 == 1 ){
		int act = em->routine_1 ;

		if( act == 0 || act == 2 ) return catch_hit_ck( w, em, no ) ;
	}
	if( em->guard_break_timer ) return catch_hit_ck( w, em, no ) ;
	if( em->routine_1 != 1 || ( em->dam_r_no != 6 && ( !w->orig_combo_timer || em->dam_type == -1 ) ) ) return 0 ;
	return catch_hit_ck( w, em, no ) ;
}

/*==============================================================*/
int pl_catch2_ck( PLAYER_WORK *w, int no )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->cg_adrs->guard ) return 0 ;
	if( !em->frame_box->catch_box || em->dizzy_flag ) return 0 ;
	if( em->catch_ng_timer || em->muteki_timer || em->muteki_flag || em->cc_muteki_timer || em->catch_flag || em->jump_flag || Sys->fight_stop ) return 0 ;
	return catch_hit_ck( w, em, no ) ;
}

/*==============================================================*/
int pl_jcatch4_ck( PLAYER_WORK *w, int no )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->cg_adrs->guard ) return 0 ;
	if( !em->frame_box->catch_box || em->dizzy_flag ) return 0 ;
	if( em->catch_ng_timer || em->muteki_timer || em->muteki_flag || em->cc_muteki_timer || em->catch_flag || Sys->fight_stop ) return 0 ;
	return jcatch_hit_ck( w, em, no ) ;
}

/*==============================================================*/
/*	the throw's box against the opponent's grab box (its body	*/
/*	box 4): across, and for one in the air up and down too		*/
/*==============================================================*/
static int catch_hit_ck( register PLAYER_WORK *w, register PLAYER_WORK *em, int no )
{
	Uint8 n = em->frame_box->catch_box ;
	HIT_BOX *pb = &em->push_box_tbl[n] ;
	FRAME_BOX *box = em->frame_box ;	/* not used */

	if( n == 0 ) return 0 ;
	if( catch_area_ck( w, em, no, pb ) == 0 ) return 0 ;
	return 1 ;
}

/*==============================================================*/
static int jcatch_hit_ck( register PLAYER_WORK *w, register PLAYER_WORK *em, int no )
{
	Uint8 n = em->frame_box->catch_box ;
	HIT_BOX *pb = &em->push_box_tbl[n] ;
	FRAME_BOX *box = em->frame_box ;	/* not used */

	if( n == 0 ) return 0 ;
	if( jcatch_area_ck( w, em, no, pb ) == 0 ) return 0 ;
	return 1 ;
}

/*==============================================================*/
static int catch_area_ck( PLAYER_WORK *w, PLAYER_WORK *em, int no, HIT_BOX *box )
{
	HIT_DATA *hd = &w->hit_data_tbl[no] ;
	Sint16 x1 = hd->box.x, x2 = box->x ;
	Uint16 size ;

	if( w->rl_flag ) x1 = -x1 ;
	if( em->rl_flag ) x2 = -x2 ;
	x1 = x1 + w->xyz.x.w.h ;
	x2 += em->xyz.x.w.h ;
	x2 -= x1 ;
	if( x2 < 0 ) x2 = -x2 ;
	size = hd->box.w + box->w ;
	if( size >= ( Uint16 )x2 ) return 1 ;
	return 0 ;
}

/*==============================================================*/
static int jcatch_area_ck( PLAYER_WORK *w, PLAYER_WORK *em, int no, HIT_BOX *box )
{
	HIT_DATA *hd = &w->hit_data_tbl[no] ;
	Sint16 x1 = hd->box.x, x2 = box->x ;
	Uint16 size ;

	if( w->rl_flag ) x1 = -x1 ;
	if( em->rl_flag ) x2 = -x2 ;
	x1 = x1 + w->xyz.x.w.h ;
	x2 += em->xyz.x.w.h ;
	x2 -= x1 ;
	if( x2 < 0 ) x2 = -x2 ;
	size = hd->box.w + box->w ;
	if( size < ( Uint16 )x2 ) return 0 ;
	x1 = hd->box.y ;
	x2 = box->y ;
	x1 += w->xyz.y.w.h ;
	x2 += em->xyz.y.w.h ;
	x2 -= x1 ;
	if( x2 < 0 ) x2 = -x2 ;
	size = hd->box.h + box->h ;
	if( size < ( Uint16 )x2 ) return 0 ;
	return 1 ;
}

/****************************************************************/
/*			The opponent grabbed and held						*/
/****************************************************************/
void ok_catch( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	int act ;

	em->guard_flag = 0 ;
	act = em->routine_1 ;
	if( act != 1 && act != 3 ){
		catch_hit_st.routine_1 = em->routine_1 ;
		catch_hit_st.routine_2 = em->routine_2 ;
		catch_hit_st.routine_3 = em->routine_3 ;
		catch_hit_st.atck_level = em->atck_level ;
		catch_hit_st.atck_no = em->cg_adrs->atck_no ;
		catch_hit_st.guard_flag = em->guard_flag ;
	} else if( em->pl_index == 0 ) catch_hit_st = hit_st0 ;
	else catch_hit_st = hit_st1 ;
	em->dm_hit_w = w ;
	if( em->combo_dm_cnt == 0 ) total_damage[em->pl_index] = 0 ;
	em->dizzy_flag = 0 ;
	em->counter_hit = 0 ;
	pl_dm_to_clr( em ) ;
	em->routine_0 = 1 ;
	em->routine_1 = 3 ;
	em->routine_2 = 0 ;
	em->routine_3 = 0 ;
	em->hit_stop = 0 ;
	w->hit_stop = 0 ;
	em->hit_stop2 = 0 ;
	w->hit_stop2 = 0 ;
	em->catch_flag = -1 ;
	w->catch_flag = 1 ;
	em->down_flag = 1 ;
	em->damage_flag = 1 ;
	em->stand_flag = 0 ;
	em->atck_flag = 0 ;
	w->atck_flag = 0 ;
	em->yoke_flag = 0 ;
	w->yoke_flag = 0 ;
}

/*==============================================================*/
/*	The throw takes: the opponent held, its damage, the combo	*/
/*	and its cry													*/
/*==============================================================*/
void catch_out( PLAYER_WORK *w, int no )
{
	PLAYER_WORK *em = w->em_w ;
	HIT_DATA *hd = &w->hit_data_tbl[no] ;

	w->catch_set_flag = 1 ;
	em->guard_flag = 0 ;
	em->routine_1 = em->routine_0 = 1 ;
	em->routine_3 = em->routine_2 = 0 ;
	em->escape_ng = 0 ;
	em->ukemi_ng = hd->ukemi_ng ;
	if( hd->quake_no >= 0 ) quake_set( hd->quake_no ) ;
	if( hd->hit_se != -1 ) dm_se_req( em, hd->hit_se ) ;
	em->dm_hit_w = w ;
	em->hit_data_adrs = hd ;
	em->damage_vec = hd->damage_vec ;
	em->back_no = hd->back_no ;
	em->dam_type = hd->reaction ;
	em->down_timer = hd->down_timer ;
	em->rl_flag &= ~2 ;
	em->catch_ang = 0 ;
	em->disp_ang = 0 ;
	em->caught_flag = 1 ;
	em->down_flag = 1 ;
	if( Sys->first_attack == 0 ){
		Sys->first_attack = em->master_id + 1 ;
		if( w->cpu_flag ) em->first_dm_cnt ++ ;
	}
	if( hd->atck_pow & 0x7f ) dm_cnt_calc( w, em ) ;
	dm_dir_set( w, em ) ;
	damage_point_set( em ) ;
	dm_calc( w, em ) ;
	hit_dummy( em ) ;
	if( em->vitality < 0 ){
		if( em->dam_type == 33 ) em->dam_type = 34 ;
		em->vitality = -1 ;
		em->down_flag = 1 ;
		if( em->ko_flag == 0 ) dm_cry_req( em ) ;
	} else if( em->ko_flag == 0 ){
		pl_sound54_set( em ) ;
		pl_sound_set( em, ( Rnd() & 1 ) + 2 ) ;
	}
	if( hd->kind_of_waza == WAZA_SUPER ){
		em->escape_ng = 1 ;
		em->ukemi_ng = 1 ;
	}
	if( hd->kind_of_waza == WAZA_NORMAL ){
		em->muteki_flag = 1 ;
		em->muteki_keep_flag = 1 ;
	}
	if( hd->atck_pow & 0x7f ){
		gp_at_checker( w, em, &catch_hit_st ) ;
		em->damage_flag = 0 ;
		if( hd->kind_of_waza == WAZA_SUPER ) Vib_req( em->pl_index, 5 ) ;
		if( hd->kind_of_waza == WAZA_SPECIAL ) Vib_req( em->pl_index, 4 ) ;
		if( hd->kind_of_waza == WAZA_NODEATH ) Vib_req( em->pl_index, 4 ) ;
		if( hd->kind_of_waza == WAZA_NORMAL ) Vib_req( em->pl_index, 3 ) ;
	}
	w->catch_flag = 0 ;
	em->catch_flag = 0 ;
	em->disp_ang = 0 ;
}

/*==============================================================*/
/*	The throw's last hit: the opponent let go and knocked down	*/
/*==============================================================*/
void catch_out2( PLAYER_WORK *w, int no )
{
	PLAYER_WORK *em = w->em_w ;
	HIT_DATA *hd = &w->hit_data_tbl[no] ;

	w->catch_set_flag = 1 ;
	em->guard_flag = 0 ;
	em->dam_type = 0 ;
	em->routine_0 = 1 ;
	em->routine_1 = 1 ;
	em->routine_2 = 1 ;
	em->routine_3 = 1 ;
	em->escape_ng = 0 ;
	em->ukemi_ng = hd->ukemi_ng ;
	if( hd->quake_no >= 0 ) quake_set( hd->quake_no ) ;
	if( hd->hit_se != -1 ) dm_se_req( em, hd->hit_se ) ;
	em->dm_hit_w = w ;
	em->hit_data_adrs = hd ;
	em->dam_r_no = 7 ;
	em->dam_type = 32 ;
	em->caught_flag = 1 ;
	em->timer0 = 40 ;
	em->down_timer = hd->down_timer ;
	em->jump_flag = 0 ;
	em->down_flag = 1 ;
	if( Sys->first_attack == 0 ){
		Sys->first_attack = em->master_id + 1 ;
		if( w->cpu_flag ) em->first_dm_cnt ++ ;
	}
	if( hd->atck_pow & 0x7f ) dm_cnt_calc( w, em ) ;
	damage_point_set( em ) ;
	dm_calc( w, em ) ;
	hit_dummy( em ) ;
	if( em->vitality < 0 ){
		em->vitality = -1 ;
		em->down_flag = 1 ;
		dm_cry_req( em ) ;
	}
	if( hd->kind_of_waza == WAZA_SUPER ){
		em->escape_ng = 1 ;
		em->ukemi_ng = 1 ;
	}
	if( hd->atck_pow & 0x7f ){
		gp_at_checker( w, em, &catch_hit_st ) ;
		em->damage_flag = 0 ;
		if( hd->kind_of_waza == WAZA_SUPER ) Vib_req( em->pl_index, 5 ) ;
		if( hd->kind_of_waza == WAZA_SPECIAL ) Vib_req( em->pl_index, 4 ) ;
		if( hd->kind_of_waza == WAZA_NODEATH ) Vib_req( em->pl_index, 4 ) ;
		if( hd->kind_of_waza == WAZA_NORMAL ) Vib_req( em->pl_index, 3 ) ;
	}
	w->catch_flag = 0 ;
	em->catch_flag = 0 ;
	em->dm_rl = w->rl_flag ;
	em->disp_ang = 0 ;
	pl_char_set( em, 1, 27 ) ;
}

/*==============================================================*/
/*	A throw's hit on the one held; 1 once it is beaten or the	*/
/*	round is over												*/
/*==============================================================*/
int catch_dm_calc( PLAYER_WORK *w, int no )
{
	PLAYER_WORK *em = w->em_w ;
	HIT_DATA *hd = &w->hit_data_tbl[no] ;

	em->guard_flag = 0 ;
	if( hd->quake_no >= 0 ) quake_set( hd->quake_no ) ;
	em->dam_type = hd->reaction ;
	if( hd->hit_se != -1 ) dm_se_req( em, hd->hit_se ) ;
	em->dm_hit_w = w ;
	em->hit_data_adrs = hd ;
	if( hd->atck_pow & 0x7f ) dm_cnt_calc( w, em ) ;
	damage_point_set( em ) ;
	dm_calc( w, em ) ;
	hit_dummy( em ) ;
	if( em->vitality < 0 ){
		em->vitality = -1 ;
		em->down_flag = 1 ;
		dm_cry_req( em ) ;
	}
	if( hd->atck_pow & 0x7f ){
		gp_at_checker( w, em, &catch_hit_st ) ;
		em->damage_flag = 0 ;
		if( hd->kind_of_waza == WAZA_SUPER ) Vib_req( em->pl_index, 5 ) ;
		if( hd->kind_of_waza == WAZA_SPECIAL ) Vib_req( em->pl_index, 4 ) ;
		if( hd->kind_of_waza == WAZA_NODEATH ) Vib_req( em->pl_index, 4 ) ;
		if( hd->kind_of_waza == WAZA_NORMAL ) Vib_req( em->pl_index, 3 ) ;
	}
	if( em->vitality < 0 ) return 1 ;
	else if( Sys->time_over || Sys->fight_stop || Sys->join_flag ) return 1 ;
	return 0 ;
}

/*==============================================================*/
/*	The same, with no combo, gauge or score						*/
/*==============================================================*/
int catch_dm_calc2( PLAYER_WORK *w, int no )
{
	PLAYER_WORK *em = w->em_w ;
	HIT_DATA *hd = &w->hit_data_tbl[no] ;

	em->guard_flag = 0 ;
	if( hd->quake_no >= 0 ) quake_set( hd->quake_no ) ;
	em->dam_type = hd->reaction ;
	if( hd->hit_se != -1 ) dm_se_req( em, hd->hit_se ) ;
	em->dm_hit_w = w ;
	em->hit_data_adrs = hd ;
	dm_calc( w, em ) ;
	hit_dummy( em ) ;
	if( em->vitality < 0 ){
		em->vitality = -1 ;
		em->down_flag = 1 ;
		dm_cry_req( em ) ;
	}
	if( hd->atck_pow & 0x7f ){
		em->damage_flag = 0 ;
		if( hd->kind_of_waza == WAZA_SUPER ) Vib_req( em->pl_index, 5 ) ;
		if( hd->kind_of_waza == WAZA_SPECIAL ) Vib_req( em->pl_index, 4 ) ;
		if( hd->kind_of_waza == WAZA_NODEATH ) Vib_req( em->pl_index, 4 ) ;
		if( hd->kind_of_waza == WAZA_NORMAL ) Vib_req( em->pl_index, 3 ) ;
	}
	if( em->vitality < 0 ) return 1 ;
	else if( Sys->time_over || Sys->fight_stop || Sys->join_flag ) return 1 ;
	return 0 ;
}

/*==============================================================*/
/*	The same with no gauge, for a hold							*/
/*==============================================================*/
int catch_dm_calc3( PLAYER_WORK *w, int no )
{
	PLAYER_WORK *em = w->em_w ;
	HIT_DATA *hd = &w->hit_data_tbl[no] ;

	em->guard_flag = 0 ;
	if( hd->quake_no >= 0 ) quake_set( hd->quake_no ) ;
	em->dam_type = hd->reaction ;
	if( hd->hit_se != -1 ) dm_se_req( em, hd->hit_se ) ;
	em->dm_hit_w = w ;
	em->hit_data_adrs = hd ;
	if( hd->atck_pow & 0x7f ) dm_cnt_calc( w, em ) ;
	dm_calc( w, em ) ;
	hit_dummy( em ) ;
	if( em->vitality < 0 ){
		em->vitality = -1 ;
		em->down_flag = 1 ;
		dm_cry_req( em ) ;
	}
	if( hd->atck_pow & 0x7f ){
		gp_at_checker( w, em, &catch_hit_st ) ;
		em->damage_flag = 0 ;
		if( hd->kind_of_waza == WAZA_SUPER ) Vib_req( em->pl_index, 5 ) ;
		if( hd->kind_of_waza == WAZA_SPECIAL ) Vib_req( em->pl_index, 4 ) ;
		if( hd->kind_of_waza == WAZA_NODEATH ) Vib_req( em->pl_index, 4 ) ;
		if( hd->kind_of_waza == WAZA_NORMAL ) Vib_req( em->pl_index, 3 ) ;
	}
	if( em->vitality < 0 ) return 1 ;
	else if( Sys->time_over || Sys->fight_stop || Sys->join_flag ) return 1 ;
	return 0 ;
}

/*==============================================================*/
/*	A hold sped up by the stick and buttons						*/
/*==============================================================*/
void pl_furi_check( PLAYER_WORK *w )
{
	if( w->pl_sw.chg ){
		if( w->pl_sw.chg & KEY_LEVER ) pl_char_move( w ) ;
		if( w->pl_sw.chg & KEY_BUTTON ) pl_char_move( w ) ;
	}
}

/*==============================================================*/
/*	The one held, em, works its way out: the player by the		*/
/*	stick and buttons, the computer by chance; 1 once it is out	*/
/*==============================================================*/
int pl_nige_check( PLAYER_WORK *w, PLAYER_WORK *em )
{
	if( Sys->time_over == 0 ){
		if( em->vitality < 0 ) return 0 ;
		if( !em->cpu_flag ){
			if( em->pl_sw.chg != 0 ){
				em->dm_quake = 2 ;
				if( em->pl_sw.chg & KEY_LEVER ) w->timer -= 3 ;
				if( em->pl_sw.chg & KEY_BUTTON ) w->timer -= 1 ;
			}
		} else if( ( Rnd() & 0x7f ) < em->cpu_level ){
			em->dm_quake = 2 ;
			if( ( Rnd() & 0x7f ) < em->cpu_level ) w->timer -= 3 ;
			if( ( Rnd() & 0x3f ) < em->cpu_level ) w->timer -= 1 ;
		}
		w->timer -= 1 ;
		if( w->timer >= 0 ) return 0 ;
	}
	w->timer = 0 ;
	return 1 ;
}

/*==============================================================*/
/*	The one thrown held where the thrower's frame puts it		*/
/*==============================================================*/
void catch_hosei0( PLAYER_WORK *w )
{
	PLAYER_WORK *em ;
	PL_DATA_HEAD *hd ;
	Sint32 *tbl ;
	CATCH_POS *cp ;
	Sint16 x, y ;

	hd = ( PL_DATA_HEAD * )w->pl_adrs->data_adrs ;
	em = w->em_w ;
	tbl = ( Sint32 * )( hd->catch_pos_tbl + w->pl_adrs->data_adrs ) ;
	cp = ( CATCH_POS * )( tbl[em->pl_type] + w->pl_adrs->data_adrs ) ;
	cp += w->cg_adrs->catch_pos ;
	x = cp->x ;
	y = cp->y ;
	if( w->catch_flag == 0 ) return ;
	if( w->rl_flag != 0 ) x = -x ;
	em->xyz.x.w.h = x + w->xyz.x.w.h ;
	em->xyz.y.w.h = y + w->xyz.y.w.h ;
	em->rl_flag = w->rl_flag ^ cp->rl_flag ;
	em->catch_ang = cp->angle << 8 ;
	em->disp_ang = em->catch_ang & 0x8000 ;
	if( cp->front_flag == 0 ) em->catch_front_flag = 0 ;
	else em->catch_front_flag = 1 ;
	catch_char_set( em, cp->no ) ;
}

/*==============================================================*/
/*	The thrower placed by the one it holds, the other way round	*/
/*==============================================================*/
void catch_hosei1( PLAYER_WORK *w )
{
	PLAYER_WORK *em ;
	PL_DATA_HEAD *hd ;
	Sint32 *tbl ;
	CATCH_POS *cp ;
	Sint16 x, y ;

	hd = ( PL_DATA_HEAD * )w->pl_adrs->data_adrs ;
	em = w->em_w ;
	tbl = ( Sint32 * )( hd->catch_pos_tbl + w->pl_adrs->data_adrs ) ;
	cp = ( CATCH_POS * )( tbl[em->pl_type] + w->pl_adrs->data_adrs ) ;
	cp += w->cg_adrs->catch_pos ;
	x = -cp->x ;
	y = -cp->y ;
	if( w->catch_flag == 0 ) return ;
	if( w->rl_flag != 0 ) x = -x ;
	w->xyz.x.w.h = x + em->xyz.x.w.h ;
	w->xyz.y.w.h = y + em->xyz.y.w.h ;
	em->rl_flag = w->rl_flag ^ cp->rl_flag ;
	em->catch_ang = cp->angle << 8 ;
	em->disp_ang = em->catch_ang & 0x8000 ;
	if( cp->front_flag == 0 ) em->catch_front_flag = 0 ;
	else em->catch_front_flag = 1 ;
	catch_char_set( em, cp->no ) ;
}

/****************************************************************/
/*			The super combo gauge: enough for the groove's		*/
/****************************************************************/
int super3_ck( PLAYER_WORK *w )
{
	switch( w->groove_type ){
	case 0 :
		if( w->gauge == 168 ) return 1 ;
		else
			break ;
	case 1 :
		break ;
	case 2 :
		if( w->gauge == 192 ) return 1 ;
		break ;
	case 3 :
		if( w->vitality <= w->pinch_vital && w->max_timer ) return 1 ;
		else
			break ;
	case 4 :
		if( w->gauge >= 72 && w->max_timer ) return 1 ;
		else
			break ;
	case 5 :
		if( w->max_timer ) return 1 ;
		break ;
	case -1 :
		break ;
	}
	return 0 ;
}

/*==============================================================*/
int pl_gauge3_cancel_ck( PLAYER_WORK *w )
{
	return super3_ck( w ) ;
}

/*==============================================================*/
int super_ck( PLAYER_WORK *w )
{
	switch( w->groove_type ){
	case 0 :
		if( w->gauge >= 56 ) return 1 ;
		else break ;
	case 1 :
		if( w->gauge >= 72 ) return 1 ;
		if( w->orig_combo_timer > 1 ) return 1 ;
		break ;
	case 2 :
		if( w->gauge == 192 ) return 1 ;
		break ;
	case 3 :
		if( w->vitality <= w->pinch_vital ) return 1 ;
		else {
			if( w->max_timer != 0 ) return 1 ;
			break ;
		}
	case 4 :
		if( w->gauge >= 72 ) return 1 ;
		break ;
	case 5 :
		if( w->max_timer ) return 1 ;
		break ;
	case -1 :
		break ;
	}
	return 0 ;
}

/*==============================================================*/
/*	The gauge an EX move takes										*/
/*==============================================================*/
int gc_ck( PLAYER_WORK *w )
{
	switch( w->groove_type ){
	case 0 :
		if( w->gauge >= 56 ) return 1 ;
		break ;
	case 1 :
		if( w->gauge >= 72 ) return 1 ;
		break ;
	case 2 :
		if( w->gauge == 192 ) return 1 ;
		break ;
	case 3 :
		if( w->max_timer ) return 1 ;
		else break ;
	case 4 :
		if( w->gauge >= 72 ) return 1 ;
		break ;
	case 5 :
#ifdef CVS2_REV2
		if( w->max_timer == 0 ){
			if( w->gauge >= 36 ) return 1 ;
		} else return 1 ;	/* in its MAX */
#else
		if( w->gauge >= 36 ) return 1 ;
#endif
		break ;
	case -1 :
		break ;
	}
	return 0 ;
}

/*==============================================================*/
/*	The same as super_ck, the super's level then set by it	*/
/*==============================================================*/
int em_super_ck( PLAYER_WORK *w )
{
	switch( w->groove_type ){
	case 0 :
		if( w->gauge >= 56 ){
			combo_last_ck( w, w->atck_level ) ;
			return 1 ;
		}
		break ;
	case 1 :
		if( w->gauge >= 72 ){
			combo_last_ck( w, w->atck_level ) ;
			return 1 ;
		}
		break ;
	case 2 :
		if( w->gauge == 192 ){
			combo_last_ck( w, w->atck_level ) ;
			return 1 ;
		}
		break ;
	case 3 :
		if( w->vitality <= w->pinch_vital || w->max_timer != 0 ){
			combo_last_ck( w, w->atck_level ) ;
			return 1 ;
		}
		break ;
	case 4 :
		if( w->gauge >= 72 ){
			combo_last_ck( w, w->atck_level ) ;
			return 1 ;
		}
		break ;
	case 5 :
		if( w->max_timer != 0 ){
			combo_last_ck( w, w->atck_level ) ;
			return 1 ;
		}
		break ;
	case -1 :
	default :
		break ;
	}
	return 0 ;
}

/****************************************************************/
/*			The supers and specials: can one start now			*/
/****************************************************************/
int oricom_ok_ck( PLAYER_WORK *w )
{
	int ground ;

	if( w->orig_combo_timer > 1 ) return 0 ;
	if( w->jump_flag == 0 ){
		ground = 0 ;
		if( w->reversal_ok == 0 ){
			ground = 1 ;
			if( pl_oricom_ok_ck( w, 1, 1 ) == 0 ) return 0 ;
		}
		return pl_sp_ok_ck_1( w, ground ) ;
	}
	if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 3 && w->routine_3 == 2 ) return 0 ;
	if( w->sjump_flag == -1 ) return 0 ;
	if( pl_oricom_ok_ck( w, 1, 1 ) == 0 ) return 0 ;
	return pl_sp_ok_ck_1( w, 1 ) ;
}

/*==============================================================*/
int max_start_ok_ck( PLAYER_WORK *w )
{
	int ground ;

	if( !w->max_timer && w->jump_flag == 0 ){
		ground = 0 ;
		if( w->reversal_ok == 0 ){
			ground = 1 ;
			if( pl_max_start_ok_ck( w, 1, 1 ) == 0 ) return 0 ;
		}
		return pl_sp_ok_ck_1( w, ground ) ;
	}
	return 0 ;
}

/*==============================================================*/
int super_ok_ck( PLAYER_WORK *w )
{
	int ground = 0 ;

	if( w->reversal_ok == 0 ){
		ground = 1 ;
		if( w->jump_flag || pl_sp_ok_ck_2( w, 1, 1 ) == 0 ) return 0 ;
	}
	return pl_sp_ok_ck_1( w, ground ) ;
}

/*==============================================================*/
int super_ok_ck2( PLAYER_WORK *w )
{
	if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 3 && w->routine_3 == 2 ) return 0 ;
	if( w->jump_flag == 0 || w->sjump_flag == -1 || pl_sp_ok_ck_2( w, 1, 1 ) == 0 ) return 0 ;
	return pl_sp_ok_ck_1( w, 1 ) ;
}

/*==============================================================*/
int pl_sp_ok_ck( PLAYER_WORK *w )
{
	int ground = 0 ;

	if( w->reversal_ok == 0 ){
		ground = 1 ;
		if( w->jump_flag || pl_sp_ok_ck_2( w, 1, 0 ) == 0 ) return 0 ;
	}
	return pl_sp_ok_ck_1( w, ground ) ;
}

/*==============================================================*/
int pl_sp_ok_ck2( PLAYER_WORK *w )
{
	if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 3 && w->routine_3 == 2 ) return 0 ;
	if( w->jump_flag == 0 || w->sjump_flag == -1 || pl_sp_ok_ck_2( w, 1, 0 ) == 0 ) return 0 ;
	return pl_sp_ok_ck_1( w, 1 ) ;
}

/*==============================================================*/
/*	An EX move: the gauge for it, standing free on the ground	*/
/*==============================================================*/
int pl_sp_ok_ck3( PLAYER_WORK *w )
{
	if( gc_ck( w ) && w->guard_break_timer == 0 && w->guard_break_flag == 0 && w->routine_0 == 1 && w->routine_1 == 1
	 && w->dam_r_no == 1 && w->dam_type == -1 && w->jump_flag == 0 && Sys->time_over == 0 && Sys->fight_stop == 0
	 && Sys->join_flag == 0 && w->win_flag == 0 && w->back_cnt < 6 ) goto ok ;
	return 0 ;
ok :
	pl_sp_ok( w, 0 ) ;
	return 1 ;
}

/*==============================================================*/
int pl_btn_ck( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	int ground = 0 ;
	HIT_DATA *hd = &w->hit_data_tbl[w->cg_adrs->atck_no] ;

	if( w->reversal_ok == 0 ){
		ground = 1 ;
		if( w->jump_flag ) return 0 ;
#ifdef CVS2_REV2
		if( w->routine_0 != 1 || w->routine_1 != 0 ) return 0 ;
		if( w->super_cancel_ok == 1 && ( w->att_hit_ok != 0 || w->shot_hit_ok != 0 ) && w->catch_flag == 0 && em->catch_flag == 0
		 && w->routine_2 == 7 ) return 1 ;
#else
		if( w->super_cancel_ok == 1 && ( w->att_hit_ok != 0 || w->shot_hit_ok != 0 ) && w->catch_flag == 0 && em->catch_flag == 0 ){
			if( w->routine_2 != 15 && w->routine_2 != 8 ) return 1 ;
		}
#endif
		if( w->groove_type == 0 && w->routine_2 == 8 && w->atck_level == 1 && ( w->att_hit_ok == 1 || w->shot_hit_ok == 2 )
		 && w->catch_flag == 0 && em->catch_flag == 0 ){
			w->sa_cancel_flag = 1 ;
			return 1 ;
		}
		if( hd->cancel_ok == 1 ) return 1 ;
		if( w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 == 7 || w->routine_2 == 8 || w->routine_2 == 9
		 || w->routine_2 == 10 || w->routine_2 == 12 || w->routine_2 == 13 || w->routine_2 == 14 || w->routine_2 == 15
		 || w->routine_2 == 17 || w->routine_2 == 18 || w->routine_2 == 19 || w->dizzy_flag ) return 0 ;
	}
	return pl_sp_ok_ck_1( w, ground ) ;
}

/*==============================================================*/
int pl_btn_ck2( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	int ground = 0 ;
	HIT_DATA *hd = &w->hit_data_tbl[w->cg_adrs->atck_no] ;

	if( w->reversal_ok == 0 ){
		ground = 1 ;
#ifdef CVS2_REV2
		if( w->routine_0 != 1 || w->routine_1 != 0 ) return 0 ;
#endif
		if( w->jump_flag == 0 ) return 0 ;
		if( w->sjump_flag == -1 ) return 0 ;
#ifdef CVS2_REV2
		if( w->super_cancel_ok == 1 && ( w->att_hit_ok != 0 || w->shot_hit_ok != 0 ) && w->catch_flag == 0 && em->catch_flag == 0
		 && w->routine_2 == 7 ) return 1 ;
#else
		if( w->super_cancel_ok == 1 && ( w->att_hit_ok != 0 || w->shot_hit_ok != 0 ) && w->catch_flag == 0 && em->catch_flag == 0 ){
			if( w->routine_2 != 15 && w->routine_2 != 8 ) return 1 ;
		}
#endif
		if( w->groove_type == 0 && w->routine_2 == 8 && w->atck_level == 1 && ( w->att_hit_ok == 1 || w->shot_hit_ok == 2 )
		 && w->catch_flag == 0 && em->catch_flag == 0 ){
			w->sa_cancel_flag = 1 ;
			return 1 ;
		}
		if( hd->cancel_ok == 1 ) return 1 ;
		if( w->jump_flag == 0 || w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 == 7 || w->routine_2 == 8
		 || w->routine_2 == 9 || w->routine_2 == 10 || w->routine_2 == 12 || w->routine_2 == 13 || w->routine_2 == 14
		 || w->routine_2 == 15 || w->routine_2 == 17 || w->routine_2 == 18 || w->routine_2 == 19 || w->dizzy_flag ) return 0 ;
	}
	return pl_sp_ok_ck_1( w, ground ) ;
}

/*==============================================================*/
/*	A move started: what holds the fighter cleared				*/
/*==============================================================*/
static void pl_sp_ok( PLAYER_WORK *w, int ground )
{
	if( ground == 0 ){
		w->reversal_flag = 1 ;
		w->reversal_ok = 0 ;
	}
	w->stand_flag = 0 ;
	w->muteki_flag = 0 ;
	w->low_atck_flag = 0 ;
}

/*==============================================================*/
/*	The last checks for a move to start, the same for all		*/
/*==============================================================*/
static int pl_sp_ok_ck_1( PLAYER_WORK *w, int ground )
{
	w->tobi_cnt = 0 ;
	w->combo_dm_cnt = 0 ;
	if( w->sjump_flag == -1 ) return 0 ;
	if( Sys->time_over || Sys->fight_stop || Sys->join_flag || w->win_flag ) return 0 ;
	pl_sp_ok( w, ground ) ;
	return 1 ;
}

/*==============================================================*/
/*	The move w is in can be cancelled into a special (sa 0) or	*/
/*	a super combo (sa 1)										*/
/*==============================================================*/
static int pl_sp_ok_ck_2( PLAYER_WORK *w, int no, int sa )
{
	PLAYER_WORK *em = w->em_w ;
	HIT_DATA *hd = &w->hit_data_tbl[w->cg_adrs->atck_no] ;
	int act ;

	if( w->routine_0 == 1 && w->routine_1 == 0 && w->sjump_flag != -1 ) goto ok ;
	return 0 ;
ok :
	if( w->orig_combo_timer > 1 && w->orig_cancel_ng == 0 && pl_sa_freeze_ck() == 0 && w->col.a == 1.0f && w->routine_2 != 9
	 && w->catch_flag == 0 && em->catch_flag == 0 && w->routine_2 != 15 ){
		if( w->att_hit_ok != 0 || w->shot_hit_ok != 0 ) return 1 ;
		if( w->routine_2 == 5 ) return 1 ;
	}
	if( sa && w->super_cancel_ok == 1 && ( w->att_hit_ok != 0 || w->shot_hit_ok != 0 ) && w->catch_flag == 0 && em->catch_flag == 0 ){
		int no = w->routine_2 ;

		if( no != 15 && no != 8 ){
#ifdef CVS2_REV2
			if( w->routine_2 == 7 ){
				w->sa_cancel_flag = 2 ;
				return 1 ;
			}
#else
			if( w->routine_2 == 7 ) w->sa_cancel_flag = 1 ;
			return 1 ;
#endif
		}
	}
	if( w->groove_type == 0 && w->routine_2 == 8 && w->atck_level == 1 && ( w->att_hit_ok == 1 || w->shot_hit_ok == 2 )
	 && w->catch_flag == 0 && em->catch_flag == 0 ){
		w->sa_cancel_flag = 1 ;
		return 1 ;
	}
	if( w->all_cancel_ok == 1 && w->att_hit_ok != 0 && w->catch_flag == 0 && em->catch_flag == 0 ){
		if( w->routine_2 == 5 || ( w->routine_2 == 3 && w->routine_3 == 3 ) ) return 1 ;
#ifdef CVS2_REV2
		if( w->routine_2 == 14 && w->routine_3 == 4 ) return 1 ;
#endif
	}
	if( hd->cancel_ok == 1 ) return 1 ;
	act = w->routine_2 ;
	if( act == 7 || act == 8 || act == 9 || act == 11 || act == 12 || act == 13 || act == 15 || act == 19
	 || act == 14 || act == 17 || act == 18 ) return 0 ;
	act = w->routine_2 ;
	if( act == 5 || act == 10 || ( act == 3 && w->routine_3 == 3 ) ){
		if( w->sjump_flag != -1 ){
			if( sa ){
				if( w->sp_cancel_flag == 0 ) return 0 ;
			} else if( w->cancel_flag == 0 ) return 0 ;
		}
		else return 0 ;
	}
	if( w->dizzy_flag ) return 0 ;
	return 1 ;
}

/*==============================================================*/
/*	The same for a custom combo									*/
/*==============================================================*/
static int pl_oricom_ok_ck( PLAYER_WORK *w, int no, int sa )
{
	if( w->routine_0 != 1 || w->routine_1 || w->dizzy_flag ) return 0 ;
	if( w->routine_2 == 5 && w->cancel_timer ) return 1 ;
	if( w->routine_2 == 5 || w->routine_2 == 19 || w->routine_2 == 6 || w->routine_2 == 7 || w->routine_2 == 8
	 || w->routine_2 == 9 || w->routine_2 == 10 || w->routine_2 == 11 || w->routine_2 == 12 || w->routine_2 == 13
	 || w->routine_2 == 14 || w->routine_2 == 15 || w->routine_2 == 17 || w->routine_2 == 18
	 || ( w->routine_2 == 3 && w->routine_3 == 3 ) ) return 0 ;
	return 1 ;
}

/*==============================================================*/
/*	The same for the max mode									*/
/*==============================================================*/
static int pl_max_start_ok_ck( PLAYER_WORK *w, int no, int sa )
{
	if( w->routine_0 != 1 || w->routine_1 || w->dizzy_flag ) return 0 ;
	if( w->routine_2 == 5 && w->cancel_timer ) return 1 ;
	if( w->routine_2 == 3 || w->routine_2 == 5 || w->routine_2 == 6 || w->routine_2 == 7 || w->routine_2 == 8
	 || w->routine_2 == 9 || w->routine_2 == 10 || w->routine_2 == 11 || w->routine_2 == 12 || w->routine_2 == 13
	 || w->routine_2 == 14 || w->routine_2 == 15 || w->routine_2 == 17 || w->routine_2 == 18 || w->routine_2 == 19
	 || ( w->routine_2 == 3 && w->routine_3 == 3 ) ) return 0 ;
	return 1 ;
}

/****************************************************************/
/*			The specials and supers started, their strength		*/
/*			from the buttons									*/
/****************************************************************/
void pl_sp_punch( PLAYER_WORK *w, COM_WORK *cw )
{
	Uint16 sw = cw->sw ;

	if( sw & KEY_HP ) w->atck_level = 2 ;
	else if( sw & KEY_MP ) w->atck_level = 1 ;
	else w->atck_level = 0 ;
	pl_com_all_clr( w ) ;
}

/*==============================================================*/
void pl_sp_kick( PLAYER_WORK *w, COM_WORK *cw )
{
	Uint16 sw = cw->sw ;

	if( sw & KEY_HK ) w->atck_level = 2 ;
	else if( sw & KEY_MK ) w->atck_level = 1 ;
	else w->atck_level = 0 ;
	pl_com_all_clr( w ) ;
}

/*==============================================================*/
void combo_punch( PLAYER_WORK *w, COM_WORK *cw )
{
	Uint16 sw = cw->sw & KEY_PUNCH ;
	Uint8 lvl ;

	if( sw & KEY_HP ) lvl = 2 ;
	else if( sw & KEY_MP ) lvl = 1 ;
	else lvl = 0 ;
	combo_last_ck( w, lvl ) ;
	pl_com_all_clr( w ) ;
}

/*==============================================================*/
void combo_kick( PLAYER_WORK *w, COM_WORK *cw )
{
	Uint16 sw = cw->sw & KEY_KICK ;
	Uint8 lvl ;

	if( sw & KEY_HK ) lvl = 2 ;
	else if( sw & KEY_MK ) lvl = 1 ;
	else lvl = 0 ;
	combo_last_ck( w, lvl ) ;
	pl_com_all_clr( w ) ;
}

/*==============================================================*/
/*	A super's level: the one asked for, as the groove allows	*/
/*==============================================================*/
static void combo_last_ck( PLAYER_WORK *w, Uint8 lvl )
{
	switch( w->groove_type ){
	case 0 :
		if( lvl == 2 && w->gauge < 168 ) lvl = 1 ;
		if( lvl == 1 && w->gauge < 112 ) lvl = 0 ;
		break ;
	case 1 :
		lvl = 0 ;
		break ;
	case 2 :
		lvl = 2 ;
		break ;
	case 3 :
		lvl = 0 ;
		if( w->vitality <= w->pinch_vital && w->max_timer != 0 ) lvl = 2 ;
		break ;
	case 4 :
		lvl = 0 ;
		if( w->max_timer ) lvl = 2 ;
		break ;
	case 5 :
		lvl = 2 ;
		break ;
	case -1 :
		break ;
	}
	w->atck_level = lvl ;
}

/****************************************************************/
/*			A super combo's stop: the gauge it takes			*/
/****************************************************************/
void combo_calc( PLAYER_WORK *w )
{
	Sint16 add ;

	w->muteki_timer = 2 ;
#ifdef TARGET_DC
	if( Sys->gauge_mode[w->pl_index] == 3 ) return ;
#endif
	switch( w->groove_type ){
	case 0 :
		add = -( ( w->atck_level + 1 ) * 56 ) ;
		super_calc( w, add ) ;
		break ;
	case 1 :
		if( w->orig_combo_timer ){
			w->orig_combo_timer = 1 ;
			w->gauge = 0 ;
			break ;
		}
		super_calc( w, -72 ) ;
		break ;
	case 2 :
		add = -192 ;
		super_calc( w, add ) ;
		break ;
	case 3 :
		if( w->max_timer ){
			w->max_timer = 0 ;
			w->gauge = 0 ;
		}
		break ;
	case 4 :
		if( w->max_timer ) w->max_timer = 0 ;
		super_calc( w, -72 ) ;
		break ;
	case 5 :
		if( w->max_timer ){
			w->max_timer = 0 ;
			w->gauge = 0 ;
		}
		break ;
	case -1 :
		break ;
	}
}

/*==============================================================*/
/*	The gauge an EX move takes, by the groove					*/
/*==============================================================*/
void gc_calc( PLAYER_WORK *w )
{
	Sint16 add ;

	switch( w->groove_type ){
	case 0 :
		super_calc( w, -56 ) ;
		break ;
	case 1 :
		goto sub72 ;	/* the same as case 4 */
		break ;		/* not reached */
	case 2 :
		add = -192 ;
		super_calc( w, add ) ;
		break ;
	case 3 :
		w->max_timer = 0 ;
		w->gauge = 0 ;
		break ;
	case 4 :
sub72 :
		super_calc( w, -72 ) ;
		break ;
	case 5 :
#ifdef CVS2_REV2
		if( !w->max_timer ){
			super_calc( w, -36 ) ;
			break ;
		}
		w->max_timer = 0 ;
		w->gauge = 0 ;
#else
		super_calc( w, -36 ) ;
#endif
		break ;
	case -1 :
		break ;
	}
}

/*==============================================================*/
/*	A super's hit stop, by its level: the opponent's, then its	*/
/*	own															*/
/*==============================================================*/
void super_time_set( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	switch( w->atck_level ){
	case 0 :
		em->hit_stop = 2 ;
		w->muteki_timer = 4 ;
		break ;
	case 1 :
		em->hit_stop = 4 ;
		w->muteki_timer = 10 ;
		break ;
	case 2 :
		em->hit_stop = 6 ;
		w->muteki_timer = 18 ;
		break ;
	}
}

/*==============================================================*/
void shl_super_time_set( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	switch( w->atck_level ){
	case 0 :
		em->hit_stop = 2 ;
		w->muteki_timer = 3 ;
		break ;
	case 1 :
		em->hit_stop = 4 ;
		w->muteki_timer = 8 ;
		break ;
	case 2 :
		em->hit_stop = 6 ;
		w->muteki_timer = 15 ;
		break ;
	}
}

/****************************************************************/
/*			The normal attacks									*/
/****************************************************************/
void pl_atck_nml( PLAYER_WORK *w, int no )
{
	/* the frames a special, then a super, can cancel the attack in, two by its frame's flags */
	static const Uint8 atck_cancel_tbl[32] = {
		5, 8, 8, 9, 15, 16, 7, 8, 6, 8, 9, 10, 2, 8, 2, 2,
		23, 24, 10, 11, 4, 8, 3, 8, 5, 6, 5, 7, 15, 15, 0, 0,
	} ;
	PLAYER_WORK *em = w->em_w ;

	pl_char_set( w, 3, no ) ;
	w->chain_sw = 0 ;
	if( w->pl_type == PL_BLANKA ) pl_sound53_set( w ) ;
	w->att_hit_ok = 0 ;
	w->shot_hit_ok = 0 ;
	w->atck_flag = 1 ;
	w->escape_ng = 0 ;
	w->low_atck_flag = 0 ;
	w->atemi_ng = 0 ;
	w->catch_ng_timer = 0 ;
	w->obj_flag = 0 ;
	w->col.a = 1.0f ;
	if( w->chain_flag == 0 || w->hit_jump_flag ){
		w->cancel_flag = atck_cancel_tbl[( Sint32 )( w->cg_end_flag & 15 ) * 2] ;
		w->sp_cancel_flag = atck_cancel_tbl[( Sint32 )( w->cg_end_flag & 15 ) * 2 + 1] ;
	}
	if( w->pl_type == PL_KYOSUKE && w->hit_jump_flag == 0 ) em->juggle_timer = 0 ;
	pl_at_mv_x( w ) ;
}

/*==============================================================*/
void pl_atck_move( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ){
		if( w->atck_type == 0 ) pl_to_normal( w ) ;
		else pl_to_sit( w ) ;
	} else if( w->cg_type < 0 && pl_rensya( w ) == 1 ){
		w->routine_3 = 0 ;
	}
	pl_char_move( w ) ;
	pl_at_mv_x( w ) ;
}

/*==============================================================*/
/*	The fighter moved by its frame's step, the way it faces		*/
/*==============================================================*/
void pl_at_mv_x( PLAYER_WORK *w )
{
	if( w->cg_prm != 0 ){
		if( w->rl_flag == 0 ) w->xyz.x.w.h -= w->cg_prm ;
		else w->xyz.x.w.h += w->cg_prm ;
		w->cg_prm = 0 ;
	}
}

/*==============================================================*/
/*	An attack chained into the next, in the grooves that chain	*/
/*==============================================================*/
int pl_touroku( PLAYER_WORK *w )
{
	Sint16 sw ;

	if( w->jump_flag == 0 ){
		if( w->chain_combo_ok == 0 ) return 0 ;
	} else if( w->air_chain_ok == 0 && w->hit_jump_flag == 0 ) return 0 ;
	if( w->chain_sw != 0 ){
		w->chain_sw = w->chain_sw | w->pl_sw.on ;
		sw = w->chain_sw ;
		if( w->cpu_flag || w->att_hit_ok == 0 ) return 0 ;
		switch( w->atck_level * 2 + w->atck_pk ){
		case 0 :
			if( ( sw & KEY_BUTTON ) == KEY_LK || ( sw & KEY_BUTTON ) == KEY_MP || ( sw & KEY_BUTTON ) == KEY_MK || ( sw & KEY_BUTTON ) == KEY_HP
			 || ( sw & KEY_BUTTON ) == KEY_HK ) return 1 ;
			break ;
		case 1 :
			if( ( sw & KEY_BUTTON ) == KEY_MP || ( sw & KEY_BUTTON ) == KEY_MK || ( sw & KEY_BUTTON ) == KEY_HP || ( sw & KEY_BUTTON ) == KEY_HK ) return 1 ;
			break ;
		case 2 :
			if( ( sw & KEY_BUTTON ) == KEY_MK || ( sw & KEY_BUTTON ) == KEY_HP || ( sw & KEY_BUTTON ) == KEY_HK ) return 1 ;
			break ;
		case 3 :
			if( ( sw & KEY_BUTTON ) == KEY_HP || ( sw & KEY_BUTTON ) == KEY_HK ) return 1 ;
			break ;
		case 4 :
			if( ( sw & KEY_BUTTON ) == KEY_HK ) return 1 ;
			break ;
		case 5 :
			break ;
		}
	}
	return 0 ;
}

/*==============================================================*/
void cancel_time_set( PLAYER_WORK *w )
{
	if( w->chain_flag == 0 ) w->cancel_timer = 2 ;
}

/*==============================================================*/
/*	A normal attack started by a light button: the way it faces,*/
/*	a punch or a kick, standing or crouching					*/
/*==============================================================*/
int pl_rensya( register PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( Sys->time_over == 0 && Sys->join_flag == 0 && em->ko_flag == 0 ){
		if( w->pl_sw.on & ( KEY_LP | KEY_LK ) ){
			w->rl_flag = w->rl_waza ;
			if( w->pl_sw.on & KEY_LP ) w->atck_pk = 0 ;
			else w->atck_pk = 1 ;
			if( !( w->pl_sw.now & KEY_DOWN ) ) w->atck_type = 0 ;
			else w->atck_type = 1 ;
			w->yoke_ng_flag = 1 ;
			return 1 ;
		}
	}
	w->yoke_ng_flag = 0 ;
	return 0 ;
}

/*==============================================================*/
/*	A guard broken (guard_break_flag): both cleared 15 frames on			*/
/*==============================================================*/
void pl_guard_break_clear( void )
{
	if( pl_work[0].guard_break_flag != 0 || pl_work[1].guard_break_flag != 0 ){
		if( Sys->guard_break_timer == 0 ) Sys->guard_break_timer = 15 ;
		if( -- Sys->guard_break_timer == 0 ){
			Sys->guard_break_timer = 0 ;
			pl_work[0].guard_break_flag = 0 ;
			pl_work[1].guard_break_flag = 0 ;
		}
	}
}

/*==============================================================*/
/*	Another set of boxes and attacks, from the data's form no,	*/
/*	by the fighter's vitality									*/
/*==============================================================*/
void pshl_tbl_set( PLAYER_WORK *w, Uint8 no )
{
	PL_DATA_HEAD *hd ;
	Sint32 *ofs ;
	Sint32 (*tbl)[3] ;

	hd = ( PL_DATA_HEAD * )w->pl_adrs->data_adrs ;
	ofs = ( Sint32 * )( hd->box_set_tbl + w->pl_adrs->data_adrs ) ;
	tbl = ( Sint32 (*)[3] )( ofs[no] + w->pl_adrs->data_adrs ) ;
	w->frame_box_tbl = ( FRAME_BOX * )( tbl[w->vitality][0] + w->pl_adrs->data_adrs ) ;
	w->body_box_tbl0 = ( void * )( tbl[w->vitality][1] + w->pl_adrs->data_adrs ) ;
	w->hit_data_tbl = ( void * )( tbl[w->vitality][2] + w->pl_adrs->data_adrs ) ;
}

/*==============================================================*/
/*	The same from the data's form no's first set				*/
/*==============================================================*/
void pshl_tbl_set2( PLAYER_WORK *w, Uint8 no )
{
	PL_DATA_HEAD *hd ;
	Sint32 *ofs ;
	Sint32 *tbl ;

	hd = ( PL_DATA_HEAD * )w->pl_adrs->data_adrs ;
	ofs = ( Sint32 * )( hd->box_set_tbl + w->pl_adrs->data_adrs ) ;
	tbl = ( Sint32 * )( ofs[no] + w->pl_adrs->data_adrs ) ;
	w->frame_box_tbl = ( FRAME_BOX * )( tbl[0] + w->pl_adrs->data_adrs ) ;
	w->body_box_tbl0 = ( void * )( tbl[1] + w->pl_adrs->data_adrs ) ;
	w->hit_data_tbl = ( void * )( tbl[2] + w->pl_adrs->data_adrs ) ;
}

/*==============================================================*/
/*	The frames its attacker stops for counted down: 1 while		*/
/*	they last													*/
/*==============================================================*/
int pshl_hit_stop_ck( PLAYER_WORK *w )
{
	if( w->hit_stop2 ){
		w->hit_stop2 -- ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			The dash: a hop forward (dir 1) or back				*/
/****************************************************************/
void rate_dash( PLAYER_WORK *w )
{
	static void ( *dash_tbl[] )( PLAYER_WORK *w ) = { rate_dash0, rate_dash1, rate_dash2, rate_dash3 } ;

	dash_tbl[w->routine_3]( w ) ;
}

/*==============================================================*/
static void rate_dash0( PLAYER_WORK *w )
{
	w->routine_3 ++ ;
	w->stand_flag = 0 ;
	w->jump_flag = 0 ;
	if( w->dir == 1 ) w->timer0 = 2 ;
	else w->timer0 = 3 ;
}

/*==============================================================*/
/*	Off the floor, at the speeds for the way					*/
/*==============================================================*/
static void rate_dash1( PLAYER_WORK *w )
{
	if( -- w->timer0 <= 0 ){
		w->routine_3 ++ ;
		w->jump_flag = 1 ;
		if( w->dir == 1 ){
			w->rate_x = w->dash_spd_tbl[0] ;
			w->rate_y = w->dash_spd_tbl[1] ;
			w->rate_gx = w->dash_spd_tbl[2] ;
			w->rate_gy = w->dash_spd_tbl[3] ;
			pl_fstep_sd( w ) ;
		} else {
			w->rate_x = w->dash_spd_tbl[4] ;
			w->rate_y = w->dash_spd_tbl[5] ;
			w->rate_gx = w->dash_spd_tbl[6] ;
			w->rate_gy = w->dash_spd_tbl[7] ;
			pl_bstep_sd( w ) ;
		}
		rate_x_dir( w ) ;
	}
	pl_char_move( w ) ;
}

/*==============================================================*/
/*	In the air, to the floor									*/
/*==============================================================*/
static void rate_dash2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_prm != 0 ){
		if( w->rl_flag == 0 ) w->xyz.x.w.h -= w->cg_prm ;
		else w->xyz.x.w.h += w->cg_prm ;
		w->cg_prm = 0 ;
	}
	pl_rate_add( w ) ;
	if( w->ground_y >= w->xyz.y.w.h ){
		if( w->cg_end_flag < 0 ){
			land_pos_set( w ) ;
			pl_land_ef_set( w, 0, 0 ) ;
			w->jump_flag = 0 ;
			w->muteki_flag = 0 ;
			if( w->dir == 1 ){
				pl_to_normal( w ) ;
				w->routine_3 ++ ;
				pl_fstepe_sd( w ) ;
				pl_char_set( w, 0, 34 ) ;
			} else {
				w->routine_3 ++ ;
				w->timer0 = 3 ;
				pl_bstepe_sd( w ) ;
				pl_char_set( w, 0, 35 ) ;
			}
		}
		else {
			w->xyz.y.w.h = w->ground_y ;
			w->xyz.y.w.l = 0 ;
		}
	}
}

/*==============================================================*/
/*	Landed: back to standing									*/
/*==============================================================*/
static void rate_dash3( PLAYER_WORK *w )
{
	if( -- w->timer0 <= 0 ){
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
		pl_to_clr( w ) ;
		w->stand_flag = 0 ;
		w->routine_3 ++ ;
	}
}

/****************************************************************/
/*			The run, in the grooves that run					*/
/****************************************************************/
void pl_run( PLAYER_WORK *w )
{
	static void ( *run_tbl[] )( PLAYER_WORK *w ) = { rate_run0, rate_run1, rate_run2 } ;

	run_tbl[w->routine_3]( w ) ;
}

/*==============================================================*/
static void rate_run0( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type == 0 ){
		w->stand_flag = 0 ;
		w->routine_3 ++ ;
		w->rate_x = w->run_spd_tbl[0] ;
		w->rate_gx = 0 ;
		w->rate_y = 0 ;
		w->rate_gy = 0 ;
		w->timer0 = 0 ;
		rate_x_dir( w ) ;
		pl_fstep_sd( w ) ;
		pl_char_set( w, 0, 37 ) ;
	}
}

/*==============================================================*/
/*	Running while the stick is held forward						*/
/*==============================================================*/
static void rate_run1( PLAYER_WORK *w )
{
	pl_rate_add_x( w ) ;
	if( w->cpu_flag ){
		if( w->timer0 == 0 ){
			w->routine_3 ++ ;
			w->rate_gx = -( w->rate_x / 12 ) ;
			pl_rune_sd( w ) ;
			pl_char_set( w, 0, 38 ) ;
			return ;
		}
		w->timer0 -- ;
		pl_char_move( w ) ;
	} else {
		if( w->timer0 == 0 ){
			if( ( w->rl_sw.now & KEY_FORWARD ) != KEY_FORWARD ){
				w->routine_3 ++ ;
				w->rate_gx = -( w->rate_x / 12 ) ;
				pl_rune_sd( w ) ;
				pl_char_set( w, 0, 38 ) ;
			}
		} else w->timer0 -- ;
		if( pl_escape_ck( w ) == 1 ){
			pl_escape_set( w ) ;
			return ;
		} else if( sp_gauge_up_ck( w ) == 1 ){
			sp_gauge_up_set( w ) ;
			return ;
		} else if( pl_nml_atck_ck( w ) == 1 ){
			pl_atck_set( w ) ;
			return ;
		} else if( pl_jump_ck( w ) == 1 ){
			w->sjump_flag = 1 ;
			pl_jump_set( w ) ;
			return ;
		} else pl_char_move( w ) ;
	}
}

/*==============================================================*/
/*	Slowing to a stop											*/
/*==============================================================*/
static void rate_run2( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	pl_rate_add_x( w ) ;
	if( w->cpu_flag == 0 ){
		if( pl_escape_ck( w ) == 1 ){
			pl_escape_set( w ) ;
			return ;
		} else if( sp_gauge_up_ck( w ) == 1 ){
			sp_gauge_up_set( w ) ;
			return ;
		} else if( pl_nml_atck_ck( w ) == 1 ){
			pl_atck_set( w ) ;
			return ;
		} else if( pl_jump_ck( w ) == 1 ){
			pl_jump_set( w ) ;
			return ;
		}
	} else {
		/* the computer's: nothing to break off for */
	}
	if( w->rate_x <= 0 ){
		if( w->rate_gx > 0 ) return ;
		pl_to_normal( w ) ;
	} else {
		if( w->rate_gx < 0 ) return ;
		pl_to_normal( w ) ;
	}
}

/****************************************************************/
/*			The roll, in the grooves that roll					*/
/****************************************************************/
void rate_escape( PLAYER_WORK *w )
{
	static void ( *roll_tbl[] )( PLAYER_WORK *w ) = { rate_escape1, pl_roll_move } ;

	roll_tbl[w->routine_3]( w ) ;
}

/*==============================================================*/
/*	Its speed, by the way it rolls								*/
/*==============================================================*/
void rate_escape1( PLAYER_WORK *w )
{
	w->stand_flag = 0 ;
	w->routine_3 ++ ;
	if( w->dir == 1 ) w->rate_x = w->roll_spd_tbl[0] ;
	else w->rate_x = w->roll_spd_tbl[1] ;
	if( w->rl_flag != 0 ) w->rate_x = -w->rate_x ;
	pl_char_move( w ) ;
	pl_roll_move( w ) ;
}

/*==============================================================*/
void pl_roll_move( PLAYER_WORK *w )
{
	Sint16 step ;

	pl_char_move( w ) ;
	if( w->cg_end_flag < 0 ){
		pl_to_normal( w ) ;
		return ;
	} else if( w->cg_prm ){
		step = w->cg_prm ;
		w->cg_prm = 0 ;
		if( w->rl_flag ) step = -step ;
		if( w->dir == 1 ) w->xyz.x.w.h -= step ;
		else w->xyz.x.w.h += step ;
	}
	if( w->cg_type == 0 ) w->xyz.x.l += w->rate_x ;
}

/*==============================================================*/
/*	1 while either side's super combo stops the screen			*/
/*==============================================================*/
int pl_sa_freeze_ck( void )
{
	if( ( pl_work[0].sa_stop_flag | pl_work[1].sa_stop_flag ) == 0 ) return 0 ;
	return 1 ;
}

/*==============================================================*/
/*	An attack picked by how far and how high the opponent is:	*/
/*	0 when none reaches											*/
/*==============================================================*/
int pl0f_auto_atck( PLAYER_WORK *w )
{
	static Uint8 atck_tbl[24 * 4] = {
		0, 0, 0, 0,  0, 0, 1, 0,  0, 0, 2, 0,  1, 0, 0, 0,  1, 0, 1, 0,  1, 0, 2, 0,
		0, 1, 0, 0,  0, 1, 1, 0,  0, 1, 2, 0,  1, 1, 0, 0,  1, 1, 1, 0,  1, 1, 2, 0,
		0, 0, 0, 0,  0, 0, 1, 0,  0, 0, 2, 0,  1, 0, 0, 0,  1, 0, 1, 0,  1, 0, 2, 0,
		0, 1, 0, 0,  0, 1, 1, 0,  0, 1, 2, 0,  1, 1, 0, 0,  1, 1, 1, 0,  1, 1, 2, 0,
	} ;
	static Sint8 dist_atck_tbl[40] = {
		21, 22, 23, 11,  8,  1,  2,  3, 12, 12, 19,  0,  7,  7,  8,  5,
		12, 13, 13, 20,  7,  8, -1, -1, 13, 13, 20, -1, -1, -1, -1, -1,
		-1, -1, -1, -1, -1, -1, -1, -1,
	} ;
	PLAYER_WORK *em = w->em_w ;
	Sint16 dist, high, no ;
	Uint8 *atck ;

	dist = w->em_dist ;
	high = ( w->xyz.y.w.h - em->xyz.y.w.h < 0 ) ? em->xyz.y.w.h - w->xyz.y.w.h : w->xyz.y.w.h - em->xyz.y.w.h ;
	dist += 16 ;
	if( dist > 0x100 ) return 0 ;
	if( high >= 0x80 ) return 0 ;
	dist >>= 5 ;
	high >>= 4 ;
	high <<= 2 ;
	high += dist ;
	no = dist_atck_tbl[high] ;
	if( no < 0 ) return 0 ;
	else {
		no <<= 2 ;
		atck = &atck_tbl[no] ;
		w->atck_type = atck[0] ;
		w->atck_pk = atck[1] ;
		w->atck_level = atck[2] ;
		w->atck_sw = atck[3] << 8 ;
		return 1 ;
	}
}

/*==============================================================*/
/*	In the opponent's attack, the attack it is about to throw	*/
/*	copied: 0 when none is coming								*/
/*==============================================================*/
int auto_atck_set( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	FRAME_DATA *cg ;
	HIT_DATA *hd ;

	if( w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 != 5 ) return 0 ;
	for( cg = em->cg_adrs ; ; cg ++ ){
		if( cg->atck_no ){
			hd = &em->hit_data_tbl[em->cg_adrs->atck_no] ;
			auto_atck_ck( w, em, hd ) ;
			return 1 ;
		}
		if( cg->head.b.flag & ( FRAME_END | FRAME_LOOP ) ) return 0 ;
	}
}

/*==============================================================*/
static void auto_atck_ck( PLAYER_WORK *w, PLAYER_WORK *em, HIT_DATA *hd )
{
	w->atck_type = em->atck_type ;
	w->atck_pk = em->atck_pk ;
	w->atck_level = em->atck_level ;
	w->atck_sw = em->atck_sw ;
}

/*==============================================================*/
/*	Landed: its feet at or under the floor						*/
/*==============================================================*/
int land_pos_ck( PLAYER_WORK *w )
{
	Sint16 foot ;

	if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 5 ) foot = 0 ;
	else foot = w->cg_adrs->jphos ;
	if( w->ground_y > w->xyz.y.w.h + foot ) return 1 ;
	return 0 ;
}

/*==============================================================*/
int land_pos_ck2( PLAYER_WORK *w, int y )
{
	Sint16 foot ;

	if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 5 ) foot = y ;
	else foot = w->cg_adrs->jphos + y ;
	if( w->ground_y > w->xyz.y.w.h + foot ) return 1 ;
	return 0 ;
}

/*==============================================================*/
void land_pos_set( PLAYER_WORK *w )
{
	w->xyz.y.w.h = w->ground_y ;
	w->xyz.y.w.l = 0 ;
}

/*==============================================================*/
void pl_rate_clr( PLAYER_WORK *w )
{
	pl_spd_x_clear( w ) ;
	pl_rate_clr_y( w ) ;
}

/*==============================================================*/
void pl_spd_x_clear( PLAYER_WORK *w )
{
	w->rate_x = 0 ;
	w->rate_gx = 0 ;
}

/*==============================================================*/
void pl_rate_clr_y( PLAYER_WORK *w )
{
	w->rate_y = 0 ;
	w->rate_gy = 0 ;
}

/*==============================================================*/
void rate_x_dir( PLAYER_WORK *w )
{
	if( w->rl_flag == 0 ){
		w->rate_x = -w->rate_x ;
		w->rate_gx = -w->rate_gx ;
	}
}

/*==============================================================*/
void pl_rate_add( PLAYER_WORK *w )
{
	pl_rate_add_x( w ) ;
	pl_rate_add_y( w ) ;
}

/*==============================================================*/
void pl_rate_add_x( PLAYER_WORK *w )
{
	w->xyz.x.l += w->rate_x ;
	w->rate_x += w->rate_gx ;
}

/*==============================================================*/
void pl_rate_add_y( PLAYER_WORK *w )
{
	w->xyz.y.l += w->rate_y ;
	w->rate_y += w->rate_gy ;
}

/*==============================================================*/
void pl_rate_dir( PLAYER_WORK *w )
{
	pl_rate_dir_x( w ) ;
	pl_rate_add_y( w ) ;
}

/*==============================================================*/
void pl_rate_dir_x( PLAYER_WORK *w )
{
	if( w->rl_flag ) w->xyz.x.l += w->rate_x ;
	else w->xyz.x.l -= w->rate_x ;
	w->rate_x += w->rate_gx ;
}

/*==============================================================*/
void pl_suki_move( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_to_normal( w ) ;
	else pl_char_move( w ) ;
}

/*==============================================================*/
void score_wait_wait( PLAYER_WORK *w )
{
	if( w->cg_end_flag < 0 ) pl_win_end( w ) ;
	pl_char_move( w ) ;
}

/*==============================================================*/
void pl_win_end( PLAYER_WORK *w )
{
	if( Sys->finish_timer == 0 ){
		if( w->pl_index == 0 ) Sys->pose_end |= 1 ;
		else Sys->pose_end |= 2 ;
	}
}
