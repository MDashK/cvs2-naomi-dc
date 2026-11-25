/* The computer's play: the scripts of commands it runs, read a word or a byte at a time from its
   fighter's data, and the checks by which it answers the opponent. */
#include "player.h"
extern int abs( int x ) ;

extern const Uint8 wall_jump_tbl[] ;	/* 1 for each character that jumps off the walls */
extern int ( *cpu_sp_atck_tbl[] )( PLAYER_WORK *w ) ;	/* each character's plXX_cpu_sp_atck */
extern Sint32 cpu_jump_rate[] ;
extern Sint32 cpu_cmd_rate[] ;

/* a part's table of scripts picked at random: their numbers by chance and level, then their places */
typedef struct {
	Uint8	no[0x60] ;	/* the numbers picked from */
	Sint32	ofs[1] ;	/* each script's place in the part */
} CPU_PICK ;

static Uint16 *cpu_adrs ;	/* the script read */
static Uint16 cpu_ofs ;		/* the place in it, in bytes */
static Uint16 cpu_idx ;		/* in words */
static Uint16 cpu_odd ;		/* 1 at a word's second byte */
static Sint8 cpu_nest_dif ;
static Uint8 cpu_nest ;
static Uint8 cpu_err_no[2] ;
static Uint16 *cpu_ret_adrs[2] ;
static Uint8 unk_964 ;
static Uint8 cpu_sp_still ;		/* set while it stands still in a special move's free move */
static Sint16 cpu_err_cmd[2] ;	/* each side's script error */

static int cpu_chance_ck( PLAYER_WORK *w, Sint32 *tbl ) ;
static int em_body_atck_ck( PLAYER_WORK *w ) ;
static Sint16 atck_dist_get( PLAYER_WORK *w, PLAYER_WORK *sw ) ;
static void cpu_atck_set( PLAYER_WORK *w, Uint16 atck ) ;
static void cpu_error( PLAYER_WORK *w, int no ) ;
static void cpu_mode_0( PLAYER_WORK *w ) ;
static void cpu_mode_1( PLAYER_WORK *w ) ;
static void cpu_mode_2( PLAYER_WORK *w ) ;
static void cpu_mode_3( PLAYER_WORK *w ) ;
static void cpu_script_0_set( PLAYER_WORK *w ) ;
static void cpu_script_1_set( PLAYER_WORK *w ) ;
static void cpu_script_2_set( PLAYER_WORK *w ) ;
static void cpu_script_3_set( PLAYER_WORK *w ) ;
static int cpu_answer_0_ck( PLAYER_WORK *w ) ;
static int cpu_free_ck( PLAYER_WORK *w ) ;
static int cpu_answer_2_ck( PLAYER_WORK *w ) ;
static Sint16 cpu_read( Sint16 size ) ;
static Uint16 *cpu_adrs_get( void ) ;
static void cpu_skip( Sint16 size ) ;
static void cpu_read_init( void ) ;
static void cpu_script_start( PLAYER_WORK *w ) ;
static void cpu_cmd_next( PLAYER_WORK *w ) ;
static void cpu_jump( PLAYER_WORK *w ) ;
static void cpu_jump_0( PLAYER_WORK *w ) ;
static void cpu_jump_1( PLAYER_WORK *w ) ;
static void cpu_jump_2( PLAYER_WORK *w ) ;
static void cpu_cmd_00( PLAYER_WORK *w ) ;
static void cpu_stand_set( PLAYER_WORK *w ) ;
static void cmd_wait( PLAYER_WORK *w ) ;
static void cmd_stand_wait( PLAYER_WORK *w ) ;
static void cmd_crouch_wait( PLAYER_WORK *w ) ;
static void cmd_em_air_wait( PLAYER_WORK *w ) ;
static void cmd_em_high_wait( PLAYER_WORK *w ) ;
static void cmd_em_atck_copy( PLAYER_WORK *w ) ;
static void cmd_em_atck_wait( PLAYER_WORK *w ) ;
static void cmd_em_shot_wait( PLAYER_WORK *w ) ;
static void cmd_answer_wait( PLAYER_WORK *w ) ;
static void cmd_shot_out_wait( PLAYER_WORK *w ) ;
static void cmd_guard_wait( PLAYER_WORK *w ) ;
static void cmd_count_wait( PLAYER_WORK *w ) ;
static void cmd_one_wait( PLAYER_WORK *w ) ;
static void cmd_time_wait( PLAYER_WORK *w ) ;
static void cmd_near_wait( PLAYER_WORK *w ) ;
static void cmd_far_wait( PLAYER_WORK *w ) ;
static void cmd_em_free_wait( PLAYER_WORK *w ) ;
static void cmd_dist_atck( PLAYER_WORK *w ) ;
static void cmd_free_wait( PLAYER_WORK *w ) ;
static void cpu_cmd_01( PLAYER_WORK *w ) ;
static void cmd_walk_near( PLAYER_WORK *w ) ;
static void cmd_walk_far( PLAYER_WORK *w ) ;
static void cmd_walk_dist( PLAYER_WORK *w ) ;
static void cmd_walk_f_time( PLAYER_WORK *w ) ;
static void cmd_walk_b_time( PLAYER_WORK *w ) ;
static void cmd_walk_near_time( PLAYER_WORK *w ) ;
static void cmd_walk_far_time( PLAYER_WORK *w ) ;
static void cmd_walk_dist_time( PLAYER_WORK *w ) ;
static void cmd_roll( PLAYER_WORK *w ) ;
static void cmd_dash_f( PLAYER_WORK *w ) ;
static void cmd_dash_b( PLAYER_WORK *w ) ;
static void cmd_run_time( PLAYER_WORK *w ) ;
static void cmd_run_near( PLAYER_WORK *w ) ;
static void cpu_cmd_02( PLAYER_WORK *w ) ;
static void cmd_jump( PLAYER_WORK *w ) ;
static void cmd_jump_skip( PLAYER_WORK *w ) ;
static void cmd_jump_catch( PLAYER_WORK *w ) ;
static void cpu_cmd_03( PLAYER_WORK *w ) ;
static void cmd_atck( PLAYER_WORK *w ) ;
static void cmd_atck_req( PLAYER_WORK *w ) ;
static void cmd_charge( PLAYER_WORK *w ) ;
static void cmd_max( PLAYER_WORK *w ) ;
static void cpu_cmd_04( PLAYER_WORK *w ) ;
static void cpu_cmd_05( PLAYER_WORK *w ) ;
static void cmd_super( PLAYER_WORK *w ) ;
static void cmd_cc( PLAYER_WORK *w ) ;
static void cpu_cmd_06( PLAYER_WORK *w ) ;
static void cmd_if( PLAYER_WORK *w ) ;
static void if_near( PLAYER_WORK *w ) ;
static void if_far( PLAYER_WORK *w ) ;
static void if_random( PLAYER_WORK *w ) ;
static void if_gauge( PLAYER_WORK *w ) ;
static void if_em_air( PLAYER_WORK *w ) ;
static void if_em_1bb( PLAYER_WORK *w ) ;
static void if_em_down( PLAYER_WORK *w ) ;
static void if_em_shot( PLAYER_WORK *w ) ;
static void if_em_shot_far( PLAYER_WORK *w ) ;
static void if_em_shot_near( PLAYER_WORK *w ) ;
static void if_em_atck( PLAYER_WORK *w ) ;
static void if_em_jump_b( PLAYER_WORK *w ) ;
static void if_em_jump_v( PLAYER_WORK *w ) ;
static void if_em_jump_f( PLAYER_WORK *w ) ;
static void if_em_atck_out( PLAYER_WORK *w ) ;
static void if_level_le( PLAYER_WORK *w ) ;
static void if_level_ge( PLAYER_WORK *w ) ;
static void if_shot( PLAYER_WORK *w ) ;
static void if_em_life( PLAYER_WORK *w ) ;
static void if_em_life_low( PLAYER_WORK *w ) ;
static void if_em_rise( PLAYER_WORK *w ) ;
static void if_em_fall( PLAYER_WORK *w ) ;
static void if_em_low( PLAYER_WORK *w ) ;
static void if_em_high( PLAYER_WORK *w ) ;
static void if_none_24( PLAYER_WORK *w ) ;
static void if_none_25( PLAYER_WORK *w ) ;
static void if_life( PLAYER_WORK *w ) ;
static void if_random_4( PLAYER_WORK *w ) ;
static void if_em_char( PLAYER_WORK *w ) ;
static void if_char( PLAYER_WORK *w ) ;
static void if_hit( PLAYER_WORK *w ) ;
static void if_15e( PLAYER_WORK *w ) ;
static void if_none_39( PLAYER_WORK *w ) ;
static void if_groove( PLAYER_WORK *w ) ;
static void if_chance( PLAYER_WORK *w ) ;
static void if_max( PLAYER_WORK *w ) ;
static void if_tbl( PLAYER_WORK *w ) ;
static void cmd_else( PLAYER_WORK *w ) ;
static void cmd_endif( PLAYER_WORK *w ) ;
static void cpu_cmd_skip( PLAYER_WORK *w ) ;
static void skip_00( PLAYER_WORK *w ) ;
static void skip_01( PLAYER_WORK *w ) ;
static void skip_02( PLAYER_WORK *w ) ;
static void skip_word( PLAYER_WORK *w ) ;
static void skip_06( PLAYER_WORK *w ) ;
static void skip_if( PLAYER_WORK *w ) ;
static void skip_else( PLAYER_WORK *w ) ;
static void skip_endif( PLAYER_WORK *w ) ;
static void skip_byte( PLAYER_WORK *w ) ;
static void skip_09( PLAYER_WORK *w ) ;
static void skip_10( PLAYER_WORK *w ) ;
static void skip_cond( PLAYER_WORK *w ) ;
static void skip_none( PLAYER_WORK *w ) ;
static void skip_12( PLAYER_WORK *w ) ;
static void cpu_cmd_07( PLAYER_WORK *w ) ;
static void cmd_script_1( PLAYER_WORK *w ) ;
static void cmd_script_1_random( PLAYER_WORK *w ) ;
static void cpu_cmd_08( PLAYER_WORK *w ) ;
static void cpu_cmd_09( PLAYER_WORK *w ) ;
static void cmd_answer_on( PLAYER_WORK *w ) ;
static void cmd_answer_off( PLAYER_WORK *w ) ;
static void cmd_answer_start( PLAYER_WORK *w ) ;
static void cmd_answer_stop( PLAYER_WORK *w ) ;
static void cpu_cmd_10( PLAYER_WORK *w ) ;
static void cmd_sel( PLAYER_WORK *w ) ;
static void cmd_case( PLAYER_WORK *w ) ;
static void case_near( PLAYER_WORK *w ) ;
static void case_far( PLAYER_WORK *w ) ;
static void case_random( PLAYER_WORK *w ) ;
static void case_gauge( PLAYER_WORK *w ) ;
static void case_em_air( PLAYER_WORK *w ) ;
static void case_em_1bb( PLAYER_WORK *w ) ;
static void case_em_1d6( PLAYER_WORK *w ) ;
static void case_em_shot( PLAYER_WORK *w ) ;
static void case_em_shot_far( PLAYER_WORK *w ) ;
static void case_em_shot_near( PLAYER_WORK *w ) ;
static void case_em_atck( PLAYER_WORK *w ) ;
static void case_jump_b( PLAYER_WORK *w ) ;
static void case_jump_v( PLAYER_WORK *w ) ;
static void case_jump_f( PLAYER_WORK *w ) ;
static void case_em_atck_out( PLAYER_WORK *w ) ;
static void case_level_le( PLAYER_WORK *w ) ;
static void case_level_ge( PLAYER_WORK *w ) ;
static void case_shot( PLAYER_WORK *w ) ;
static void case_em_life( PLAYER_WORK *w ) ;
static void case_em_life_low( PLAYER_WORK *w ) ;
static void case_rise( PLAYER_WORK *w ) ;
static void case_fall( PLAYER_WORK *w ) ;
static void case_em_low( PLAYER_WORK *w ) ;
static void case_em_high( PLAYER_WORK *w ) ;
static void case_none_24( PLAYER_WORK *w ) ;
static void case_none_25( PLAYER_WORK *w ) ;
static void case_life( PLAYER_WORK *w ) ;
static void case_random_4( PLAYER_WORK *w ) ;
static void case_em_char( PLAYER_WORK *w ) ;
static void case_char( PLAYER_WORK *w ) ;
static void case_hit( PLAYER_WORK *w ) ;
static void cmd_sel_else( PLAYER_WORK *w ) ;
static void cmd_sel_break( PLAYER_WORK *w ) ;
static void cmd_sel_end( PLAYER_WORK *w ) ;
static void cpu_cmd_11( PLAYER_WORK *w ) ;
static void cpu_cmd_12( PLAYER_WORK *w ) ;
static void case_false( PLAYER_WORK *w ) ;
static void sel_break( PLAYER_WORK *w ) ;
static void sel_skip( PLAYER_WORK *w ) ;
static void sel_skip_00( PLAYER_WORK *w ) ;
static void sel_skip_01( PLAYER_WORK *w ) ;
static void sel_skip_02( PLAYER_WORK *w ) ;
static void sel_skip_word( PLAYER_WORK *w ) ;
static void sel_skip_06( PLAYER_WORK *w ) ;
static void sel_skip_byte( PLAYER_WORK *w ) ;
static void sel_skip_09( PLAYER_WORK *w ) ;
static void sel_skip_10( PLAYER_WORK *w ) ;
static void brk_skip( PLAYER_WORK *w ) ;
static void brk_skip_00( PLAYER_WORK *w ) ;
static void brk_skip_01( PLAYER_WORK *w ) ;
static void brk_skip_02( PLAYER_WORK *w ) ;
static void brk_skip_word( PLAYER_WORK *w ) ;
static void brk_skip_06( PLAYER_WORK *w ) ;
static void brk_skip_byte( PLAYER_WORK *w ) ;
static void brk_skip_09( PLAYER_WORK *w ) ;
static void brk_skip_10( PLAYER_WORK *w ) ;
static void cpu_wait( PLAYER_WORK *w ) ;
static void move_wait( PLAYER_WORK *w ) ;
static void wait_count( PLAYER_WORK *w ) ;
static void wait_stand( PLAYER_WORK *w ) ;
static void wait_crouch( PLAYER_WORK *w ) ;
static void wait_em_air( PLAYER_WORK *w ) ;
static void wait_em_high( PLAYER_WORK *w ) ;
static void wait_free( PLAYER_WORK *w ) ;
static void wait_em_atck( PLAYER_WORK *w ) ;
static void wait_em_shot( PLAYER_WORK *w ) ;
static void wait_time( PLAYER_WORK *w ) ;
static void wait_shot_out( PLAYER_WORK *w ) ;
static void wait_guard( PLAYER_WORK *w ) ;
static void wait_near( PLAYER_WORK *w ) ;
static void wait_far( PLAYER_WORK *w ) ;
static void wait_em_free( PLAYER_WORK *w ) ;
static void walk_wait( PLAYER_WORK *w ) ;
static int walk_wall_ck( PLAYER_WORK *w ) ;
static void walk_near( PLAYER_WORK *w ) ;
static void walk_far( PLAYER_WORK *w ) ;
static void walk_dist( PLAYER_WORK *w ) ;
static void walk_time( PLAYER_WORK *w ) ;
static void walk_near_time( PLAYER_WORK *w ) ;
static void walk_far_time( PLAYER_WORK *w ) ;
static void walk_dist_time( PLAYER_WORK *w ) ;
static void walk_roll( PLAYER_WORK *w ) ;
static void run_time( PLAYER_WORK *w ) ;
static void run_near( PLAYER_WORK *w ) ;
static void jump_wait( PLAYER_WORK *w ) ;
static void atck_wait( PLAYER_WORK *w ) ;
static void atck_end( PLAYER_WORK *w ) ;
static void atck_req_end( PLAYER_WORK *w ) ;
static void charge_end( PLAYER_WORK *w ) ;
static void max_end( PLAYER_WORK *w ) ;
static void special_wait( PLAYER_WORK *w ) ;
static void super_wait( PLAYER_WORK *w ) ;
static void guard_wait( PLAYER_WORK *w ) ;
static void throw_wait( PLAYER_WORK *w ) ;
static int next_cmd_ck( PLAYER_WORK *w ) ;
static void wait_end( PLAYER_WORK *w ) ;
static int answer_due_ck( PLAYER_WORK *w ) ;
static void answer_go( PLAYER_WORK *w ) ;
static void cpu_count_set( PLAYER_WORK *w ) ;
static int em_atck_out_ck2( PLAYER_WORK *w ) ;
static int em_atck_out_ck( PLAYER_WORK *w ) ;
static int sp_atck_set( PLAYER_WORK *w ) ;
static void skip_args_6( PLAYER_WORK *w ) ;
static void skip_args_4( PLAYER_WORK *w ) ;
static void skip_args_2( PLAYER_WORK *w ) ;
static void skip_args_0( PLAYER_WORK *w ) ;
static void recover_go_on( PLAYER_WORK *w ) ;
static void recover_restart( PLAYER_WORK *w ) ;
static void recover_random( PLAYER_WORK *w ) ;
static int cpu_special_set( PLAYER_WORK *w ) ;

/* the conditions of an if, by their number */
static void ( *cpu_if_tbl[] )( PLAYER_WORK *w ) = {
	if_near, if_far, if_random, if_gauge, if_em_air, if_em_1bb, if_em_down, if_em_shot,
	if_em_shot_far, if_em_shot_near, if_em_atck, if_em_jump_b, if_em_jump_v, if_em_jump_f, if_em_atck_out, if_level_le,
	if_level_ge, if_shot, if_em_life, if_em_life_low, if_em_rise, if_em_fall, if_em_low, if_em_high,
	if_none_24, if_none_25, if_life, if_random_4, if_em_char, if_char, if_hit, cmd_else,
	cmd_else, cmd_else, cmd_else, cmd_else, cmd_else, if_hit, if_15e, if_none_39,
	if_groove, if_chance, if_max, if_tbl,
} ;

/* and the words each reads, passed over */
static void ( *cpu_if_skip_tbl[] )( PLAYER_WORK *w ) = {
	skip_args_2, skip_args_2, skip_args_0, skip_args_2, skip_args_0, skip_args_0, skip_args_0, skip_args_0,
	skip_args_2, skip_args_2, skip_args_0, skip_args_0, skip_args_0, skip_args_0, skip_args_0, skip_args_2,
	skip_args_2, skip_args_0, skip_args_2, skip_args_0, skip_args_0, skip_args_0, skip_args_2, skip_args_2,
	skip_args_0, skip_args_0, skip_args_2, skip_args_0, skip_args_2, skip_args_2, skip_args_0, skip_args_0,
	skip_args_0, skip_args_0, skip_args_0, skip_args_0, skip_args_0, skip_args_0, skip_args_0, skip_args_0,
	skip_args_2, skip_args_2, skip_args_0, skip_args_0,
} ;

/*==============================================================*/
/*	A request the script left, taken once its attack is out		*/
/*==============================================================*/
int cpu_req_ck( PLAYER_WORK *w )
{
	if( Sys->time_over == 0 && Sys->join_flag == 0 && Sys->fight_stop == 0 ){
		if( w->win_flag == 0 && w->em_req_flag != 0 && w->att_hit_ok != 0 && w->cg_adrs->atck_no != 0 ){
			w->em_req_flag = 0 ;
			return 1 ;
		}
	}
	return 0 ;
}

/*==============================================================*/
/*	An attack in the air, once the opponent is in its reach		*/
/*==============================================================*/
int cpu_jump_atck_ck( PLAYER_WORK *w )
{
	PLAYER_WORK *em ;
	Sint16 high ;
	Sint16 dy ;

	if( w->em_atck_kind && w->xyz.y.w.h + w->ground_y < 32 ) return 0 ;
	if( w->em_r_buff2 & 0x1800 ){
		switch( w->em_r_buff4 & 3 ){
		case 0 :
		case 1 :
			if( w->em_dist > w->em_r_buff6 ) return 0 ;
			break ;
		case 2 :
			w->em_timer -- ;
			if( w->em_timer <= 0 ) w->em_timer = 0 ;
			else return 0 ;
			break ;
		case 3 :
			if( w->em_dist > w->em_r_buff6 >> 8 ) return 0 ;
			em = w->em_w ;
			high = w->em_r_buff6 & 0xff ;
			dy = w->xyz.y.w.h - em->xyz.y.w.h ;
			dy += high ;
			high += high ;
			if( abs( high ) < abs( dy ) ) return 0 ;
			break ;
		default :
			return 0 ;
		}
		if( cpu_special_set( w ) == 0 ) goto fail ;
		return 1 ;
	}
	else {
		switch( w->em_r_buff4 & 3 ){
		case 0 :
		case 1 :
			if( w->em_dist > w->em_r_buff6 ) break ;
			pl_jump_atck_set( w ) ;
			return 1 ;
			break ;
		case 2 :
			if( w->em_timer != 0 ){
				w->em_timer -- ;
				break ;
			}
			else {
				pl_jump_atck_set( w ) ;
				return 1 ;
			}
			break ;
		case 3 :
			if( w->em_dist <= w->em_r_buff6 >> 8 ){
				em = w->em_w ;
				high = w->em_r_buff6 & 0xff ;
				dy = w->xyz.y.w.h - em->xyz.y.w.h ;
				dy += high ;
				high += high ;
				if( abs( high ) >= abs( dy ) ){
					pl_jump_atck_set( w ) ;
					return 1 ;
				}
			}
			break ;
		default :
			return 0 ;
		}
	}
fail :
	return 0 ;
}

/*==============================================================*/
/*	The opponent attacking, or a shot of its coming				*/
/*==============================================================*/
int cpu_em_atck_ck( PLAYER_WORK *w )
{
	PLAYER_WORK *em ;
	PLAYER_WORK *sw ;

#ifdef CVS2_REV2
	if( w->guard_break_timer || w->orig_combo_timer || Sys->dummy_guard[w->pl_index] == 13 ) return 0 ;
#else
	if( w->guard_break_timer || w->orig_combo_timer || Sys->dummy_guard[w->pl_index] == 12 ) return 0 ;
#endif
	em = w->em_w ;
	if( w->jump_flag == 0 ){
		sw = shot_top[0] ;
		if( sw ){
			do {
				if( sw->master_w == em && sw->disp_flag && sw->be_flag == 1 && sw->hit_end_flag == 0
				 && em->master_id == sw->master_id && sw->cg_adrs->atck_no ) return 1 ;
				sw = sw->behind_w ;
			} while( sw ) ;
		}
	}
	return em_body_atck_ck( w ) ;
}

/* the opponent's own attack */
static int em_body_atck_ck( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->jump_flag && !em->jump_flag ) return 0 ;
	if( em->yoke_flag ) return 1 ;
	if( em->frame_act->yoke_no >= 0 && em->atck_flag ){
		if( em->atck_flag != 0 && em->frame_act->yoke_no >= 0 ){
			if( em->yoke_ng_flag == 0 ) return 1 ;
		}
	}
	return 0 ;
}

/*==============================================================*/
/*	A guard: crouching while the opponent is low				*/
/*==============================================================*/
void cpu_guard_set( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	Sint16 crouch ;

	crouch = 0 ;
	if( !em->jump_flag ){
		if( em->low_atck_flag ) crouch = 1 ;
		else if( em->stand_flag ) crouch = 1 ;
	}
	if( crouch ){
		w->stand_flag = 1 ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 6 ;
		w->routine_3 = 2 ;
		pl_char_set( w, 0, 24 ) ;
	} else {
		w->stand_flag = 0 ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 6 ;
		w->routine_3 = 0 ;
		pl_char_set( w, 0, 21 ) ;
	}
}

/*==============================================================*/
/*	Off a wall, for the characters that jump off them			*/
/*==============================================================*/
int cpu_wall_jump_ck( PLAYER_WORK *w )
{
	if( w->em_r_buff4 & 0x80 && wall_jump_tbl[w->pl_type] == 1 && w->xyz.y.w.h > w->ground_y + 32
	 && w->dir && w->kabe_flag ){
		if( w->rate_x > 0 ){
			if( w->kabe_flag == 2 ) return 1 ;
		} else if( w->rate_x < 0 && w->kabe_flag == 1 ) return 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			The computer's move, by its script set				*/
/****************************************************************/
void cpu_move( PLAYER_WORK *w )
{
	static void ( *cpu_mode_tbl[] )( PLAYER_WORK *w ) = { cpu_mode_0, cpu_mode_1, cpu_mode_2, cpu_mode_3 } ;

	if( Sys->fight_stop ) return ;
	if( w->em_timer >= 0x100 ) w->em_timer = 0xff ;
	if( w->em_timer < 0 ) w->em_timer = 0 ;
	w->em_mode &= 3 ;
	cpu_mode_tbl[w->em_mode]( w ) ;
}

/*==============================================================*/
static void cpu_mode_0( PLAYER_WORK *w )
{
	switch( w->em_r_no_0 ){
	case 0 :
		w->em_r_no_0 ++ ;
		cpu_script_0_set( w ) ;
	case 1 :
		switch( w->em_r_no_1 ){
		case 0 :
			w->em_r_no_1 ++ ;
			w->em_read = w->em_taiki ;
			cpu_script_start( w ) ;
		case 1 :
			cpu_wait( w ) ;
		}
	}
}

/*==============================================================*/
/*	The first script, by the computer's em_rank					*/
/*==============================================================*/
static void cpu_script_0_set( PLAYER_WORK *w )
{
	Uint8 *top ;

	w->em_sc_no = 0 ;
	w->em_answer_stop = 0 ;
	top = w->pl_adrs->cpu_taiki_adrs ;
	cpu_adrs = ( Uint16 * )( w->pl_adrs->cpu_taiki_adrs + ( ( Sint32 * )top )[w->em_rank] ) ;
	cpu_read_init() ;
	w->em_recover = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	w->em_r_top = w->em_taiki = cpu_adrs_get() ;
	w->em_if_cnt = 0 ;
	w->em_sel_cnt = 0 ;
}

/*==============================================================*/
static void cpu_mode_1( PLAYER_WORK *w )
{
	switch( w->em_r_no_0 ){
	case 0 :
		w->em_r_no_0 ++ ;
		cpu_script_1_set( w ) ;
	case 1 :
		switch( w->em_r_no_1 ){
		case 0 :
			w->em_r_no_1 ++ ;
			w->em_read = w->em_atck ;
			cpu_script_start( w ) ;
		case 1 :
			cpu_wait( w ) ;
		}
	}
}

/*==============================================================*/
/*	The second, picked at random from its table					*/
/*==============================================================*/
static void cpu_script_1_set( PLAYER_WORK *w )
{
	Uint8 *top ;
	Sint32 *ofs ;

	w->em_answer_stop = 0 ;
	top = w->pl_adrs->cpu_atck_adrs ;
	if( w->pl_type == PL_GEESE ) top = w->pl_adrs->cpu_atck2_adrs ;
	top = w->pl_adrs->cpu_atck_adrs + ( ( Sint32 * )top )[w->em_rank] ;
	w->em_sc_no = top[( random() & 31 ) + w->em_pick_top] ;
	ofs = ( ( CPU_PICK * )top )->ofs ;
	cpu_adrs = ( Uint16 * )( w->pl_adrs->cpu_atck_adrs + ofs[w->em_sc_no] ) ;
	cpu_read_init() ;
	w->em_recover = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	w->em_atck = cpu_adrs_get() ;
	w->em_if_cnt = 0 ;
	w->em_sel_cnt = 0 ;
}

/*==============================================================*/
static void cpu_mode_2( PLAYER_WORK *w )
{
	if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 7 ){
		if( !w->pl_sp_kind ) cpu_sp_still = 1 ;
	} else cpu_sp_still = 0 ;
	switch( w->em_r_no_0 ){
	case 0 :
		w->em_r_no_0 ++ ;
		cpu_script_2_set( w ) ;
	case 1 :
		switch( w->em_r_no_1 ){
		case 0 :
			w->em_r_no_1 ++ ;
			w->em_read = w->em_yoke ;
			cpu_script_start( w ) ;
		case 1 :
			cpu_wait( w ) ;
		}
	}
}

/*==============================================================*/
/*	The third, picked at random by the opponent's frame			*/
/*==============================================================*/
static void cpu_script_2_set( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	Uint8 *top ;
	Sint32 *ofs ;

	w->em_answer_stop = 0 ;
	top = w->pl_adrs->cpu_yoke_adrs ;
	top = w->pl_adrs->cpu_yoke_adrs + ( ( Sint32 * )top )[em->frame_act->yoke_no] ;
	w->em_sc_no = top[( random() & 31 ) + w->em_pick_top] ;
	ofs = ( ( CPU_PICK * )top )->ofs ;
	cpu_adrs = ( Uint16 * )( w->pl_adrs->cpu_yoke_adrs + ofs[w->em_sc_no] ) ;
	cpu_read_init() ;
	w->em_recover = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	w->em_yoke = cpu_adrs_get() ;
	w->em_if_cnt = 0 ;
	w->em_sel_cnt = 0 ;
}

/*==============================================================*/
static void cpu_mode_3( PLAYER_WORK *w )
{
	if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 7 ){
		if( !w->pl_sp_kind ) cpu_sp_still = 1 ;
	} else cpu_sp_still = 0 ;
	switch( w->em_r_no_0 ){
	case 0 :
		w->em_r_no_0 ++ ;
		cpu_script_3_set( w ) ;
	case 1 :
		switch( w->em_r_no_1 ){
		case 0 :
			w->em_r_no_1 ++ ;
			w->em_read = w->em_eye ;
			cpu_script_start( w ) ;
		case 1 :
			cpu_wait( w ) ;
		}
	}
}

/*==============================================================*/
/*	The fourth, the answer picked								*/
/*==============================================================*/
static void cpu_script_3_set( PLAYER_WORK *w )
{
	Uint8 *top ;

	w->em_answer_stop = 0 ;
	top = w->pl_adrs->cpu_answer_adrs ;
	w->em_sc_no = w->em_answer_no ;
	cpu_adrs = ( Uint16 * )( w->pl_adrs->cpu_answer_adrs + ( ( Sint32 * )top )[w->em_sc_no] ) ;
	cpu_read_init() ;
	w->em_recover = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	w->em_eye = cpu_adrs_get() ;
	w->em_if_cnt = 0 ;
	w->em_sel_cnt = 0 ;
}

/*==============================================================*/
/*	An answer to the opponent, of those its em_answer_flag allows		*/
/*==============================================================*/
int cpu_answer_ck( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->em_answer_flag == 0 || w->em_mode == 3 ) return 0 ;
	if( w->em_answer_flag & 1 && cpu_answer_0_ck( w ) ){
		w->em_answer_no = 0 ;
		return 1 ;
	}
	if( w->em_answer_flag & 2 && w->reversal_ok == 1 ){
		w->reversal_flag = 1 ;
		if( w->em_dist < 64 ){
			if( em->cg_adrs->hit_no ){
				w->tobi_cnt = 0 ;
				w->combo_dm_cnt = 0 ;
				w->muteki_flag = 0 ;
				w->catch_ng_timer = 6 ;
				w->rl_flag = w->rl_waza ;
				w->em_answer_no = 1 ;
				return 1 ;
			}
		}
	}
	if( w->em_answer_flag & 4 && w->em_dist < 96 && cpu_answer_2_ck( w ) ){
		w->em_answer_no = 2 ;
		return 1 ;
	}
	if( w->em_answer_flag & 8 && cpu_free_ck( w ) && em->routine_0 == 1 && em->routine_1 == 1 && em->dam_r_no == 6 ){
		w->em_answer_no = 3 ;
		return 1 ;
	}
	return 0 ;
}

/*==============================================================*/
/*	Close to the opponent's attack on the floor					*/
/*==============================================================*/
static int cpu_answer_0_ck( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( cpu_free_ck( w ) == 0 ) return 0 ;
	if( w->em_dist >= 48 ) return 0 ;
	if( em->atck_flag == 0 ) return 0 ;
	if( em->routine_0 == 1 && em->routine_1 == 0 && em->cg_adrs->hit_no ) return 1 ;
	return 0 ;
}

/*==============================================================*/
/*	Free to act: standing, walking or crouching					*/
/*==============================================================*/
static int cpu_free_ck( PLAYER_WORK *w )
{
	if( w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 == 3 || w->routine_2 == 9
	 || w->routine_2 == 16 || w->routine_2 == 10 || w->routine_2 == 14 || w->routine_2 == 11
	 || w->routine_2 == 5 || w->routine_2 == 7 || w->routine_2 == 12 || w->routine_2 == 8
	 || w->routine_2 == 19 || w->routine_2 == 13 || w->routine_2 == 15 || w->routine_2 == 17
	 || w->routine_2 == 18 ) return 0 ;
	return 1 ;
}

/*==============================================================*/
/*	The opponent knocked down and rolling						*/
/*==============================================================*/
static int cpu_answer_2_ck( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( cpu_free_ck( w ) == 0 ) return 0 ;
	if( em->routine_0 != 1 ) return 0 ;
	if( em->routine_1 != 1 ) return 0 ;
	if( em->routine_2 != 1 ) return 0 ;
	if( em->routine_3 != 1 ) return 0 ;
	if( em->dam_r_no != 2 ) return 0 ;
	if( em->down_flag == 0 ) return 0 ;
	return 1 ;
}

/*==============================================================*/
/*	The answer's script started									*/
/*==============================================================*/
void cpu_answer_set( PLAYER_WORK *w )
{
	w->em_mode = 3 ;
	w->em_r_no_0 = 0 ;
	w->em_r_no_1 = 0 ;
	w->em_r_no_2 = 0 ;
	w->em_r_no_3 = 0 ;
	cpu_move( w ) ;
}

/*==============================================================*/
/*	A byte or a word of the script, without moving on			*/
/*==============================================================*/
static Sint16 cpu_read( Sint16 size )
{
	Uint16 *p ;
	Sint16 data ;

	p = &cpu_adrs[cpu_idx] ;
	switch( size ){
	case 1 :
		data = *p ;
		if( cpu_odd == 0 ) data = ( Uint16 )data >> 8 ;
		data = ( Uint8 )data ;
		break ;
	case 2 :
		data = *p ;
		if( 0 ) break ;	/* left out of the build */
		break ;
	}
	return data ;
}

/*==============================================================*/
static Uint16 *cpu_adrs_get( void )
{
	return &cpu_adrs[cpu_idx] ;
}

/*==============================================================*/
static void cpu_skip( Sint16 size )
{
	cpu_ofs += size ;
	cpu_idx = cpu_ofs >> 1 ;
	cpu_odd = cpu_ofs % 2 ;
}

/*==============================================================*/
static void cpu_read_init( void )
{
	cpu_ofs = cpu_idx = cpu_odd = 0 ;
}

/*==============================================================*/
/*	The script started: its first command run					*/
/*==============================================================*/
static void cpu_script_start( PLAYER_WORK *w )
{
	cpu_adrs = w->em_read ;
	cpu_read_init() ;
	w->em_r_buff0 = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	if( ( w->em_r_buff0 & 0xff00 ) == 0xff00 ) cpu_jump( w ) ;
	cpu_cmd( w ) ;
	cpu_adrs = cpu_adrs_get() ;
	cpu_read_init() ;
	w->em_read = cpu_adrs ;
	switch( w->em_mode ){
	case 0 :
		w->em_taiki = cpu_adrs ;
		break ;
	case 1 :
		w->em_atck = cpu_adrs ;
		break ;
	case 2 :
		w->em_yoke = cpu_adrs ;
		break ;
	case 3 :
		w->em_eye = cpu_adrs ;
		break ;
	}
}

/*==============================================================*/
/*	The next command run										*/
/*==============================================================*/
static void cpu_cmd_next( PLAYER_WORK *w )
{
	w->em_r_buff0 = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	w->em_read = cpu_adrs_get() ;
	if( ( w->em_r_buff0 & 0xff00 ) == 0xff00 ) cpu_jump( w ) ;
	cpu_cmd( w ) ;
}

/*==============================================================*/
/*	A jump to another script									*/
/*==============================================================*/
static void cpu_jump( PLAYER_WORK *w )
{
	static void ( *cpu_jump_tbl[] )( PLAYER_WORK *w ) = { cpu_jump_0, cpu_jump_1, cpu_jump_2 } ;

	cpu_jump_tbl[( Uint8 )w->em_r_buff0]( w ) ;
}

/*==============================================================*/
/*	To a script of the second set								*/
/*==============================================================*/
static void cpu_jump_0( PLAYER_WORK *w )
{
	if( w->em_mode == 0 ) cpu_script_0_set( w ) ;
	w->em_mode = 1 ;
	cpu_script_1_set( w ) ;
	cpu_adrs = w->em_read = w->em_atck ;
	cpu_read_init() ;
	w->em_r_buff0 = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
}

/*==============================================================*/
/*	Back to the first											*/
/*==============================================================*/
static void cpu_jump_1( PLAYER_WORK *w )
{
	if( w->em_mode == 0 ){
		w->em_mode = 0 ;
		cpu_script_0_set( w ) ;
		cpu_adrs = w->em_read = w->em_taiki ;
		cpu_read_init() ;
		w->em_r_buff0 = cpu_read( 2 ) ;
		cpu_skip( 2 ) ;
		if( ( w->em_r_buff0 & 0xff00 ) == 0xff00 ) cpu_jump( w ) ;
	} else {
		w->em_mode = 0 ;
		w->em_recover = w->em_recover_old ;
		cpu_adrs = w->em_read = w->em_taiki ;
		cpu_read_init() ;
		w->em_r_buff0 = cpu_read( 2 ) ;
		cpu_skip( 2 ) ;
		if( ( w->em_r_buff0 & 0xff00 ) == 0xff00 ){
			cpu_script_0_set( w ) ;
			cpu_jump( w ) ;
		}
	}
}

/*==============================================================*/
/*	To the second set, or back to the first, by chance			*/
/*==============================================================*/
static void cpu_jump_2( PLAYER_WORK *w )
{
	if( cpu_chance_ck( w, cpu_jump_rate ) ) cpu_jump_1( w ) ;
	else cpu_jump_0( w ) ;
}

/****************************************************************/
/*			A command run, by its group							*/
/****************************************************************/
void cpu_cmd( PLAYER_WORK *w )
{
	static void ( *cpu_cmd_tbl[] )( PLAYER_WORK *w ) = {
		cpu_cmd_00, cpu_cmd_01, cpu_cmd_02, cpu_cmd_03, cpu_cmd_04, cpu_cmd_05, cpu_cmd_06, cpu_cmd_07, cpu_cmd_08, cpu_cmd_09, cpu_cmd_10, cpu_cmd_11, cpu_cmd_12,
	} ;
	Uint16 no ;

	no = w->em_r_buff0 >> 8 ;
	if( no >= 13 ){
		cpu_error( w, 1 ) ;
		cpu_err_cmd[w->pl_index] = no ;
	} else {
		cpu_cmd_tbl[no]( w ) ;
	}
}

/*==============================================================*/
/*	Group 0: the waits											*/
/*==============================================================*/
static void cpu_cmd_00( PLAYER_WORK *w )
{
	static void ( *cmd_00_tbl[] )( PLAYER_WORK *w ) = {
		cmd_wait, cmd_stand_wait, cmd_crouch_wait, cmd_em_air_wait, cmd_em_high_wait,
		cmd_em_atck_copy, cmd_em_atck_wait, cmd_em_shot_wait, cmd_answer_wait, cmd_shot_out_wait,
		cmd_guard_wait, cmd_count_wait, cmd_one_wait, cmd_time_wait, cmd_near_wait,
		cmd_far_wait, cmd_em_free_wait, cmd_dist_atck, cmd_free_wait,
	} ;
	Uint16 no ;

	no = ( Uint8 )w->em_r_buff0 ;
	if( no >= 19 ){
		cpu_error( w, 2 ) ;
		cpu_err_cmd[w->pl_index] = no ;
	} else {
		cmd_00_tbl[no]( w ) ;
	}
}

/*==============================================================*/
/*	Back to standing, if it is not already						*/
/*==============================================================*/
static void cpu_stand_set( PLAYER_WORK *w )
{
	if( w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 != 0 ){
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 0 ;
		w->routine_3 = 0 ;
	}
}

/*==============================================================*/
/*	00: a wait of the frames read								*/
/*==============================================================*/
static void cmd_wait( PLAYER_WORK *w )
{
	w->em_r_no_2 = 0 ;
	w->em_r_no_3 = 0 ;
	w->em_timer = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	cpu_stand_set( w ) ;
}

/*==============================================================*/
/*	01: standing up, unless it already stands					*/
/*==============================================================*/
static void cmd_stand_wait( PLAYER_WORK *w )
{
	if( w->stand_flag ){
		cpu_cmd_next( w ) ;
		return ;
	}
	w->em_r_no_2 = 0 ;
	w->em_r_no_3 = 1 ;
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 1 ;
	w->routine_3 = 0 ;
}

/*==============================================================*/
/*	02: crouching down, unless it already crouches				*/
/*==============================================================*/
static void cmd_crouch_wait( PLAYER_WORK *w )
{
	if( w->stand_flag == 0 ){
		cpu_cmd_next( w ) ;
		return ;
	}
	w->em_r_no_2 = 0 ;
	w->em_r_no_3 = 2 ;
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 1 ;
	w->routine_3 = 2 ;
}

/*==============================================================*/
/*	03: while the opponent is in the air						*/
/*==============================================================*/
static void cmd_em_air_wait( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->jump_flag != 1 ) cpu_cmd_next( w ) ;
	else {
		w->em_r_no_2 = 0 ;
		w->em_r_no_3 = 3 ;
		cpu_stand_set( w ) ;
	}
}

/*==============================================================*/
/*	04: while the opponent is higher than the height read		*/
/*==============================================================*/
static void cmd_em_high_wait( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	Float y ;

	w->em_r_buff2 = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	if( em->jump_flag != 1 ){
		cpu_cmd_next( w ) ;
		return ;
	}
	y = ( float )w->em_r_buff2 ;	/* the height asked for, over the opponent's ground */
	y += em->ground_y ;
	if( y >= em->xyz.y.w.h && em->rate_y < 0 ) cpu_cmd_next( w ) ;
	else {
		w->em_r_no_2 = 0 ;
		w->em_r_no_3 = 4 ;
		cpu_stand_set( w ) ;
	}
}

/*==============================================================*/
/*	05: the opponent's coming attack, copied					*/
/*==============================================================*/
static void cmd_em_atck_copy( PLAYER_WORK *w )
{
	if( pl_em_atck_set( w ) == 0 ) cpu_cmd_next( w ) ;
	else {
		w->em_r_no_2 = 3 ;
		w->em_r_no_3 = 0 ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 5 ;
		w->routine_3 = 0 ;
		pl_atck_cancel_set( w ) ;
		w->atck_flag = 1 ;
		w->em_req_flag = 0 ;
		w->rl_flag = w->rl_waza ;
	}
}

/*==============================================================*/
/*	06: frames waited for the opponent's attack, copied when it	*/
/*	comes														*/
/*==============================================================*/
static void cmd_em_atck_wait( PLAYER_WORK *w )
{
	w->em_r_no_2 = 0 ;
	w->em_r_no_3 = 6 ;
	cpu_stand_set( w ) ;
	w->em_timer = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	if( pl_em_atck_set( w ) ){
		w->em_r_no_2 = 3 ;
		w->em_r_no_3 = 0 ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 5 ;
		w->routine_3 = 0 ;
		pl_atck_cancel_set( w ) ;
		w->atck_flag = 1 ;
		w->em_req_flag = 0 ;
		w->rl_flag = w->rl_waza ;
	}
}

/*==============================================================*/
/*	07: while the opponent's shot is farther than the distance	*/
/*	read														*/
/*==============================================================*/
static void cmd_em_shot_wait( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	PLAYER_WORK *sw = em->shot_w ;

	w->em_r_buff2 = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	if( em->shot_out_cnt && sw && sw->routine_0 == 1 && atck_dist_get( w, sw ) > w->em_r_buff2 ){
		w->em_r_no_2 = 0 ;
		w->em_r_no_3 = 7 ;
		cpu_stand_set( w ) ;
		return ;
	}
	cpu_cmd_next( w ) ;
}

/*==============================================================*/
/*	08: the count, in an answer or a script picked			*/
/*==============================================================*/
static void cmd_answer_wait( PLAYER_WORK *w )
{
	if( w->em_mode ){
		cpu_count_set( w ) ;
		if( w->em_timer <= 0 ) cpu_cmd_next( w ) ;
		else {
			w->em_r_no_2 = 0 ;
			w->em_r_no_3 = 8 ;
			cpu_stand_set( w ) ;
		}
	} else cmd_count_wait( w ) ;
}

/*==============================================================*/
/*	09: while its own shot is out								*/
/*==============================================================*/
static void cmd_shot_out_wait( PLAYER_WORK *w )
{
	if( !w->shot_out_cnt || !w->shot_w ) cpu_cmd_next( w ) ;
	else {
		w->em_r_no_2 = 0 ;
		w->em_r_no_3 = 9 ;
		cpu_stand_set( w ) ;
	}
}

/*==============================================================*/
/*	10: while it guards											*/
/*==============================================================*/
static void cmd_guard_wait( PLAYER_WORK *w )
{
	if( em_atck_out_ck( w ) ) cpu_cmd_next( w ) ;
	else {
		w->em_r_no_2 = 0 ;
		w->em_r_no_3 = 10 ;
		cpu_stand_set( w ) ;
	}
}

/*==============================================================*/
/*	11: the count set by the script								*/
/*==============================================================*/
static void cmd_count_wait( PLAYER_WORK *w )
{
	cpu_count_set( w ) ;
	if( w->em_timer <= 0 ){
		cpu_cmd_next( w ) ;
		return ;
	}
	w->em_r_no_2 = 0 ;
	w->em_r_no_3 = 0 ;
	cpu_stand_set( w ) ;
}

/*==============================================================*/
/*	12: a frame													*/
/*==============================================================*/
static void cmd_one_wait( PLAYER_WORK *w )
{
	w->em_timer = 1 ;
	w->em_r_no_2 = 0 ;
	w->em_r_no_3 = 8 ;
	cpu_stand_set( w ) ;
}

/*==============================================================*/
/*	13: the frames read											*/
/*==============================================================*/
static void cmd_time_wait( PLAYER_WORK *w )
{
	w->em_timer = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	w->em_r_no_2 = 0 ;
	w->em_r_no_3 = 8 ;
	cpu_stand_set( w ) ;
}

/*==============================================================*/
/*	14: until the opponent is nearer than the distance read		*/
/*==============================================================*/
static void cmd_near_wait( PLAYER_WORK *w )
{
	w->em_r_buff2 = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	w->em_timer = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	if( w->em_r_buff2 >= w->em_dist ) cpu_cmd_next( w ) ;
	else {
		w->em_r_no_2 = 0 ;
		w->em_r_no_3 = 11 ;
		cpu_stand_set( w ) ;
	}
}

/*==============================================================*/
/*	15: until it is farther										*/
/*==============================================================*/
static void cmd_far_wait( PLAYER_WORK *w )
{
	w->em_r_buff2 = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	w->em_timer = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	if( w->em_r_buff2 < w->em_dist ) cpu_cmd_next( w ) ;
	else {
		w->em_r_no_2 = 0 ;
		w->em_r_no_3 = 12 ;
		cpu_stand_set( w ) ;
	}
}

/*==============================================================*/
/*	16: until the opponent is free								*/
/*==============================================================*/
static void cmd_em_free_wait( PLAYER_WORK *w )
{
	if( em_atck_out_ck2( w ) ){
		cpu_cmd_next( w ) ;
		return ;
	}
	w->em_r_no_2 = 0 ;
	w->em_r_no_3 = 13 ;
	cpu_stand_set( w ) ;
}

/*==============================================================*/
/*	17: an attack by the opponent's distance and height			*/
/*==============================================================*/
static void cmd_dist_atck( PLAYER_WORK *w )
{
	if( pl_dist_atck_set( w ) == 0 ){
		cpu_cmd_next( w ) ;
		return ;
	}
	w->em_r_no_2 = 3 ;
	w->em_r_no_3 = 0 ;
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 5 ;
	w->routine_3 = 0 ;
	pl_atck_cancel_set( w ) ;
	w->atck_flag = 1 ;
	w->em_req_flag = 0 ;
	w->rl_flag = w->rl_waza ;
}

/*==============================================================*/
/*	18: until its attack's step lets it go						*/
/*==============================================================*/
static void cmd_free_wait( PLAYER_WORK *w )
{
	w->att_hit_ok = 0 ;
	w->em_r_no_2 = 0 ;
	w->em_r_no_3 = 5 ;
	cpu_stand_set( w ) ;
}

/*==============================================================*/
/*	Group 1: the walks, dashes, runs and rolls					*/
/*==============================================================*/
static void cpu_cmd_01( PLAYER_WORK *w )
{
	static void ( *cmd_01_tbl[] )( PLAYER_WORK *w ) = {
		cmd_walk_near, cmd_walk_far, cmd_walk_dist, cmd_walk_f_time, cmd_walk_b_time,
		cmd_walk_near_time, cmd_walk_far_time, cmd_walk_dist_time, cmd_roll, cmd_dash_f,
		cmd_dash_b, cmd_run_time, cmd_run_near,
	} ;
	Uint16 no ;

	no = ( Uint8 )w->em_r_buff0 ;
	if( no >= 13 ){
		cpu_error( w, 3 ) ;
		cpu_err_cmd[w->pl_index] = no ;
	} else {
		cmd_01_tbl[no]( w ) ;
	}
}

/*==============================================================*/
/*	00: walking in to the distance read							*/
/*==============================================================*/
static void cmd_walk_near( PLAYER_WORK *w )
{
	w->em_r_buff2 = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	if( w->em_r_buff2 >= w->em_dist ){
		cpu_cmd_next( w ) ;
		return ;
	}
	w->em_r_no_2 = 1 ;
	w->em_r_no_3 = 0 ;
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 2 ;
	w->routine_3 = 0 ;
	w->dir = 0 ;
	w->em_dir = 0 ;
}

/*==============================================================*/
/*	01: walking back out to it									*/
/*==============================================================*/
static void cmd_walk_far( PLAYER_WORK *w )
{
	w->em_r_buff2 = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	if( w->em_r_buff2 < w->em_dist ){
		cpu_cmd_next( w ) ;
		return ;
	}
	w->em_r_no_2 = 1 ;
	w->em_r_no_3 = 1 ;
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 2 ;
	w->routine_3 = 0 ;
	w->dir = 1 ;
	w->em_dir = 1 ;
}

/*==============================================================*/
/*	02: walking in or out to it									*/
/*==============================================================*/
static void cmd_walk_dist( PLAYER_WORK *w )
{
	Sint16 dist ;

	w->em_r_buff2 = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	dist = w->em_r_buff2 ;
	dist -= w->em_dist ;
	if( dist < 0 ) dist = -dist ;
	dist += 3 ;
	if( dist < 6 ) cpu_cmd_next( w ) ;
	else {
		w->em_r_no_2 = 1 ;
		w->em_r_no_3 = 2 ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 2 ;
		w->routine_3 = 0 ;
		if( w->em_dist > w->em_r_buff2 ){
			w->dir = 0 ;
			w->em_dir = 0 ;
		} else {
			w->dir = 1 ;
			w->em_dir = 1 ;
		}
	}
}

/*==============================================================*/
/*	03: walking in for the frames read							*/
/*==============================================================*/
static void cmd_walk_f_time( PLAYER_WORK *w )
{
	w->em_timer = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	w->em_r_no_2 = 1 ;
	w->em_r_no_3 = 3 ;
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 2 ;
	w->routine_3 = 0 ;
	w->dir = 0 ;
	w->em_dir = 0 ;
}

/*==============================================================*/
/*	04: walking back for them									*/
/*==============================================================*/
static void cmd_walk_b_time( PLAYER_WORK *w )
{
	w->em_timer = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	w->em_r_no_2 = 1 ;
	w->em_r_no_3 = 4 ;
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 2 ;
	w->routine_3 = 0 ;
	w->dir = 1 ;
	w->em_dir = 1 ;
}

/*==============================================================*/
/*	05: walking in to the distance, for no more than the frames	*/
/*==============================================================*/
static void cmd_walk_near_time( PLAYER_WORK *w )
{
	w->em_r_buff2 = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	w->em_timer = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	if( w->em_r_buff2 >= w->em_dist ){
		cpu_cmd_next( w ) ;
		return ;
	}
	w->em_r_no_2 = 1 ;
	w->em_r_no_3 = 5 ;
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 2 ;
	w->routine_3 = 0 ;
	w->dir = 0 ;
	w->em_dir = 0 ;
}

/*==============================================================*/
/*	06: walking back out to it, the same						*/
/*==============================================================*/
static void cmd_walk_far_time( PLAYER_WORK *w )
{
	w->em_r_buff2 = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	w->em_timer = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	if( w->em_r_buff2 < w->em_dist ){
		cpu_cmd_next( w ) ;
		return ;
	}
	w->em_r_no_2 = 1 ;
	w->em_r_no_3 = 6 ;
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 2 ;
	w->routine_3 = 0 ;
	w->dir = 1 ;
	w->em_dir = 1 ;
}

/*==============================================================*/
/*	07: walking in or out to it, the same						*/
/*==============================================================*/
static void cmd_walk_dist_time( PLAYER_WORK *w )
{
	Sint16 dist ;

	w->em_r_buff2 = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	w->em_timer = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	dist = w->em_r_buff2 ;
	dist -= w->em_dist ;
	if( dist < 0 ) dist = -dist ;
	dist += 3 ;
	if( dist < 6 ) cpu_cmd_next( w ) ;
	else {
		w->em_r_no_2 = 1 ;
		w->em_r_no_3 = 7 ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 2 ;
		w->routine_3 = 0 ;
		if( w->em_dist > w->em_r_buff2 ){
			w->dir = 0 ;
			w->em_dir = 0 ;
		} else {
			w->dir = 1 ;
			w->em_dir = 1 ;
		}
	}
}

/*==============================================================*/
/*	08: a roll, in the grooves that roll						*/
/*==============================================================*/
static void cmd_roll( PLAYER_WORK *w )
{
	if( w->roll_type != 0 ){
		w->em_r_no_2 = 1 ;
		w->em_r_no_3 = 8 ;
		pl_roll_set( w ) ;
		return ;
	}
	cpu_cmd_next( w ) ;
}

/*==============================================================*/
/*	09: a dash forward, in the grooves that step				*/
/*==============================================================*/
static void cmd_dash_f( PLAYER_WORK *w )
{
	if( w->dash_type == 1 ){
		w->em_r_no_2 = 1 ;
		w->em_r_no_3 = 8 ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 9 ;
		w->routine_3 = 0 ;
		w->stand_flag = 0 ;
		ef_dir_set( w, w->rl_flag ) ;
		w->dir = 1 ;
		pl_char_set( w, 0, 32 ) ;
		w->em_dir = 1 ;
		return ;
	}
	cpu_cmd_next( w ) ;
}

/*==============================================================*/
/*	10: a dash back												*/
/*==============================================================*/
static void cmd_dash_b( PLAYER_WORK *w )
{
	if( w->dash_type ){
		w->em_r_no_2 = 1 ;
		w->em_r_no_3 = 8 ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 9 ;
		w->routine_3 = 0 ;
		w->stand_flag = 0 ;
		ef_dir_set( w, w->rl_flag ) ;
		w->dir = -1 ;
		pl_char_set( w, 0, 33 ) ;
		w->em_dir = -1 ;
	} else cpu_cmd_next( w ) ;
}

/*==============================================================*/
/*	11: a run for the frames read, in the grooves that run		*/
/*==============================================================*/
static void cmd_run_time( PLAYER_WORK *w )
{
	if( w->dash_type == -1 ){
		w->em_timer = cpu_read( 2 ) ;
		cpu_skip( 2 ) ;
		w->em_r_no_2 = 1 ;
		w->em_r_no_3 = 9 ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 16 ;
		w->routine_3 = 0 ;
		w->stand_flag = 0 ;
		ef_dir_set( w, w->rl_flag ) ;
		w->dir = 1 ;
		w->em_dir = 1 ;
		pl_char_set( w, 0, 37 ) ;
		w->atck_sw = KEY_FORWARD ;
		return ;
	}
	cpu_skip( 2 ) ;
	cpu_cmd_next( w ) ;
}

/*==============================================================*/
/*	12: a run in to the distance read							*/
/*==============================================================*/
static void cmd_run_near( PLAYER_WORK *w )
{
	if( w->dash_type == -1 ){
		w->em_r_buff2 = cpu_read( 2 ) ;
		cpu_skip( 2 ) ;
		if( w->em_r_buff2 < w->em_dist ){
			w->em_r_no_2 = 1 ;
			w->em_r_no_3 = 10 ;
			w->routine_0 = 1 ;
			w->routine_1 = 0 ;
			w->routine_2 = 16 ;
			w->routine_3 = 0 ;
			ef_dir_set( w, w->rl_flag ) ;
			w->dir = 1 ;
			w->em_dir = 1 ;
			pl_char_set( w, 0, 37 ) ;
			w->atck_sw = KEY_FORWARD ;
			return ;
		}
	} else cpu_skip( 2 ) ;
	cpu_cmd_next( w ) ;
}

/*==============================================================*/
/*	Group 2: the jumps											*/
/*==============================================================*/
static void cpu_cmd_02( PLAYER_WORK *w )
{
	static void ( *cmd_02_tbl[] )( PLAYER_WORK *w ) = {
		cmd_jump, cmd_jump, cmd_jump_skip, cmd_jump_catch,
	} ;
	Uint16 no ;

	no = ( Uint8 )w->em_r_buff0 ;
	if( no >= 4 ){
		cpu_error( w, 4 ) ;
		cpu_err_cmd[w->pl_index] = no ;
	} else {
		cmd_02_tbl[no]( w ) ;
	}
}

/*==============================================================*/
/*	00, 01: a jump with the attack read, made as the next word	*/
/*	says														*/
/*==============================================================*/
static void cmd_jump( PLAYER_WORK *w )
{
	w->em_r_no_2 = 2 ;
	w->em_r_no_3 = 0 ;
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 3 ;
	if( random() & 3 ) w->routine_3 = 7 ;
	else w->routine_3 = 10 ;
	w->em_r_buff2 = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	w->em_r_buff4 = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	w->em_r_buff6 = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	cpu_atck_set( w, w->em_r_buff2 ) ;
	w->em_dir = w->em_r_buff4 >> 8 ;
	w->em_jump_type = ( Uint8 )w->em_r_buff4 & 0x7f ;
	switch( w->em_r_buff4 & 0x7f ){
	case 0 :
	case 1 :
	case 3 :
		break ;
	case 2 :
		w->em_timer = w->em_r_buff6 ;
		break ;
	default :
		cpu_error( w, 5 ) ;
		break ;
	}
}

/*==============================================================*/
/*	02: none: its words passed over								*/
/*==============================================================*/
static void cmd_jump_skip( PLAYER_WORK *w )
{
	cpu_skip( 2 ) ;
	cpu_skip( 2 ) ;
	cpu_skip( 2 ) ;
	w->em_r_buff4 &= 0xff00 ;
	cpu_cmd_next( w ) ;
}

/*==============================================================*/
/*	03: a jump with a throw in the air							*/
/*==============================================================*/
static void cmd_jump_catch( PLAYER_WORK *w )
{
	w->em_r_no_2 = 2 ;
	w->em_r_no_3 = 0 ;
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 3 ;
	w->routine_3 = 7 ;
	w->em_atck_kind = 1 ;
	w->em_r_buff2 = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	w->em_r_buff4 = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	w->em_r_buff6 = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	w->catch_pk = w->em_r_buff2 >> 8 ;
	w->atck_type = w->em_r_buff2 ;
	w->em_dir = w->em_r_buff4 >> 8 ;
	w->em_jump_type = ( Uint8 )w->em_r_buff4 & 0x7f ;
	switch( w->em_r_buff4 & 0xf ){
	case 0 :
	case 1 :
	case 3 :
		break ;
	case 2 :
		w->em_timer = w->em_r_buff6 ;
		break ;
	default :
		cpu_error( w, 6 ) ;
		break ;
	}
}

/*==============================================================*/
/*	Group 3: the attacks										*/
/*==============================================================*/
static void cpu_cmd_03( PLAYER_WORK *w )
{
	static void ( *cmd_03_tbl[] )( PLAYER_WORK *w ) = {
		cmd_atck, cmd_atck_req, cmd_charge, cmd_max,
	} ;
	Uint16 no ;

	no = ( Uint8 )w->em_r_buff0 ;
	if( no >= 4 ){
		cpu_error( w, 7 ) ;
		cpu_err_cmd[w->pl_index] = no ;
	} else {
		cmd_03_tbl[no]( w ) ;
	}
}

/*==============================================================*/
/*	00: the attack read											*/
/*==============================================================*/
static void cmd_atck( PLAYER_WORK *w )
{
	w->em_r_no_2 = 3 ;
	w->em_r_no_3 = 0 ;
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 5 ;
	w->routine_3 = 0 ;
	pl_atck_cancel_set( w ) ;
	w->atck_flag = 1 ;
	w->rl_flag = w->rl_waza ;
	w->att_hit_ok = 0 ;
	w->em_r_buff2 = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	cpu_atck_set( w, w->em_r_buff2 ) ;
}

/*==============================================================*/
/*	01: the same, with the request left for cpu_req_ck			*/
/*==============================================================*/
static void cmd_atck_req( PLAYER_WORK *w )
{
	w->em_r_no_2 = 3 ;
	w->em_r_no_3 = 1 ;
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 5 ;
	w->routine_3 = 0 ;
	pl_atck_cancel_set( w ) ;
	w->atck_flag = 1 ;
	w->em_req_flag = 1 ;
	w->rl_flag = w->rl_waza ;
	w->att_hit_ok = 0 ;
	w->em_r_buff2 = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	cpu_atck_set( w, w->em_r_buff2 ) ;
}

/*==============================================================*/
/*	02: the gauge charged, in the groove that charges			*/
/*==============================================================*/
static void cmd_charge( PLAYER_WORK *w )
{
	if( w->groove_type == 3 && !w->max_timer ){
		w->em_r_no_2 = 3 ;
		w->em_r_no_3 = 2 ;
		pl_charge_set( w ) ;
		w->att_hit_ok = 0 ;
		w->em_timer = cpu_read( 2 ) ;
		cpu_skip( 2 ) ;
	} else {
		cpu_skip( 2 ) ;
		cpu_cmd_next( w ) ;
	}
}

/*==============================================================*/
/*	03: the max mode, in the groove that has it					*/
/*==============================================================*/
static void cmd_max( PLAYER_WORK *w )
{
	cpu_skip( 2 ) ;
	if( w->groove_type == 4 && !w->max_timer && w->gauge >= 72 && pl_max_ok_ck( w ) == 1 ){
		w->em_r_no_2 = 3 ;
		w->em_r_no_3 = 3 ;
		pl_max_set( w ) ;
		w->att_hit_ok = 0 ;
		return ;
	}
	cpu_cmd_next( w ) ;
}

/*==============================================================*/
/*	Group 4: the special move read, if the character can		*/
/*==============================================================*/
static void cpu_cmd_04( PLAYER_WORK *w )
{
	w->em_r_buff2 = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	cpu_atck_set( w, w->em_r_buff2 ) ;
	if( sp_atck_set( w ) == 0 ){
		cpu_cmd_next( w ) ;
		return ;
	}
	if( w->reversal_ok == 1 ) w->reversal_flag = 1 ;
	w->em_r_no_2 = 4 ;
	w->em_r_no_3 = 0 ;
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 7 ;
	w->routine_3 = 0 ;
	w->atck_flag = 1 ;
	w->rl_flag = w->rl_waza ;
	w->att_hit_ok = 0 ;
	w->stand_flag = 0 ;
}

/*==============================================================*/
/*	Group 5: the super combos									*/
/*==============================================================*/
static void cpu_cmd_05( PLAYER_WORK *w )
{
	static void ( *cmd_05_tbl[] )( PLAYER_WORK *w ) = {
		cmd_super, cmd_cc,
	} ;
	Uint16 no ;

	no = w->em_r_buff0 & 15 ;
	if( no >= 2 ){
		cpu_error( w, 8 ) ;
		cpu_err_cmd[w->pl_index] = no ;
	} else {
		cmd_05_tbl[no]( w ) ;
	}
}

/*==============================================================*/
/*	00: the super combo read, if the character can				*/
/*==============================================================*/
static void cmd_super( PLAYER_WORK *w )
{
	w->em_r_buff2 = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	cpu_atck_set( w, w->em_r_buff2 ) ;
	if( sp_atck_set( w ) == 0 ){
		cpu_cmd_next( w ) ;
		return ;
	}
	if( w->reversal_ok == 1 ) w->reversal_flag = 1 ;
	w->em_r_no_2 = 5 ;
	w->em_r_no_3 = 0 ;
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 8 ;
	w->routine_3 = 0 ;
	w->atck_flag = 1 ;
	w->rl_flag = w->rl_waza ;
	w->att_hit_ok = 0 ;
	w->stand_flag = 0 ;
}

/*==============================================================*/
/*	01: a custom combo, in the groove that has them				*/
/*==============================================================*/
static void cmd_cc( PLAYER_WORK *w )
{
	w->em_r_buff2 = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	if( w->groove_type == 1 && w->gauge >= 72 && pl_cc_ok_ck( w ) == 1 ){
		w->em_r_no_2 = 5 ;
		w->em_r_no_3 = 1 ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 8 ;
		w->routine_3 = 0 ;
		w->atck_flag = 1 ;
		w->reversal_flag = 1 ;
		w->rl_flag = w->rl_waza ;
		w->att_hit_ok = 0 ;
		return ;
	}
	cpu_cmd_next( w ) ;
	return ;
}

/*==============================================================*/
/*	Group 6: if, else and its end								*/
/*==============================================================*/
static void cpu_cmd_06( PLAYER_WORK *w )
{
	static void ( *cmd_06_tbl[] )( PLAYER_WORK *w ) = {
		cmd_if, cmd_else, cmd_endif,
	} ;
	Uint16 no ;

	no = w->em_r_buff0 & 15 ;
	if( no >= 3 ){
		cpu_err_cmd[w->pl_index] = no ;
		cpu_error( w, 9 ) ;
	} else {
		cmd_06_tbl[no]( w ) ;
	}
}

/*==============================================================*/
/*	00: the condition read: the commands after it run if it		*/
/*	holds, else those after its else							*/
/*==============================================================*/
static void cmd_if( PLAYER_WORK *w )
{
	Uint16 no ;

	w->em_if_cnt++ ;
	w->em_r_buff2 = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	no = ( Uint8 )w->em_r_buff2 ;
	if( no >= 44 ){
		cpu_err_cmd[w->pl_index] = no ;
		cpu_error( w, 10 ) ;
	} else {
		cpu_if_tbl[no]( w ) ;
	}
}

/*==============================================================*/
/*	The conditions												*/
/*==============================================================*/
/* 00: the opponent within the distance read */
static void if_near( PLAYER_WORK *w )
{
	w->em_r_buff4 = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	if( w->em_r_buff4 >= w->em_dist ) cpu_cmd_next( w ) ;
	else cmd_else( w ) ;
}

/* 01: no nearer than it */
static void if_far( PLAYER_WORK *w )
{
	w->em_r_buff4 = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	if( w->em_r_buff4 <= w->em_dist ) cpu_cmd_next( w ) ;
	else cmd_else( w ) ;
}

/* 02: one time in two */
static void if_random( PLAYER_WORK *w )
{
	if( random() & 1 ) cpu_cmd_next( w ) ;
	else cmd_else( w ) ;
}

/* 03: the gauge holds the levels read */
static void if_gauge( PLAYER_WORK *w )
{
	Sint16 gauge ;

	gauge = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	switch( gauge ){
	case 48 :
	case 96 :
		if( pl_gauge_ck( w ) ) cpu_cmd_next( w ) ;
		else cmd_else( w ) ;
		break ;
	case 144 :
		if( pl_gauge3_ck( w ) ) cpu_cmd_next( w ) ;
		else cmd_else( w ) ;
		break ;
	default :
		cmd_else( w ) ;
		break ;
	}
}

/* 04: the opponent in the air */
static void if_em_air( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->jump_flag ) cpu_cmd_next( w ) ;
	else cmd_else( w ) ;
}

/* 05 */
static void if_em_1bb( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->stand_flag ) cpu_cmd_next( w ) ;
	else cmd_else( w ) ;
}

/* 06: the opponent down, or thrown */
static void if_em_down( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->down_flag || em->jump_flag == -1
	 || ( em->routine_0 == 1 && em->routine_1 == 1 && em->routine_2 == 1 && em->dam_r_no == 4 && em->routine_3 < 3 ) ){
		cpu_cmd_next( w ) ;
	} else cmd_else( w ) ;
}

/* 07: the opponent's shot out */
static void if_em_shot( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	PLAYER_WORK *sw = em->shot_w ;

	if( em->shot_out_cnt == 0 || sw == 0 || sw->routine_0 != 1 ) cmd_else( w ) ;
	else cpu_cmd_next( w ) ;
}

/* 08: and further than the distance read */
static void if_em_shot_far( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	PLAYER_WORK *sw = em->shot_w ;

	w->em_r_buff4 = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	if( em->shot_out_cnt && sw && sw->routine_0 && atck_dist_get( w, sw ) > w->em_r_buff4 ) cpu_cmd_next( w ) ;
	else cmd_else( w ) ;
}

/* 09: no shot of its further than it */
static void if_em_shot_near( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	PLAYER_WORK *sw = em->shot_w ;

	w->em_r_buff4 = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	if( !( em->shot_out_cnt && sw && sw->routine_0 && atck_dist_get( w, sw ) > w->em_r_buff4 ) ) cpu_cmd_next( w ) ;
	else cmd_else( w ) ;
}

/* 10: the opponent attacking */
static void if_em_atck( PLAYER_WORK *w )
{
	if( cpu_em_atck_ck( w ) ) cpu_cmd_next( w ) ;
	else cmd_else( w ) ;
}

/* 11: the opponent jumping back */
static void if_em_jump_b( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->jump_flag != 1 || em->dir != 1 ) cmd_else( w ) ;
	else cpu_cmd_next( w ) ;
}

/* 12: straight up */
static void if_em_jump_v( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->jump_flag != 1 || em->dir ) cmd_else( w ) ;
	else cpu_cmd_next( w ) ;
}

/* 13: forward */
static void if_em_jump_f( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->jump_flag != 1 || em->dir != -1 ) cmd_else( w ) ;
	else cpu_cmd_next( w ) ;
}

/* 14 */
static void if_em_atck_out( PLAYER_WORK *w )
{
	if( em_atck_out_ck( w ) ) cpu_cmd_next( w ) ;
	else cmd_else( w ) ;
}

/* 15: its level no higher than the one read */
static void if_level_le( PLAYER_WORK *w )
{
	Uint8 level ;

	w->em_r_buff4 = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	level = w->em_r_buff4 & 31 ;
	if( level >= w->cpu_level ) cpu_cmd_next( w ) ;
	else cmd_else( w ) ;
}

/* 16: no lower */
static void if_level_ge( PLAYER_WORK *w )
{
	Uint8 level ;

	w->em_r_buff4 = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	level = w->em_r_buff4 & 31 ;
	if( level <= w->cpu_level ) cpu_cmd_next( w ) ;
	else cmd_else( w ) ;
}

/* 17: its own shot out */
static void if_shot( PLAYER_WORK *w )
{
	if( w->shot_out_cnt || w->shot_w ) cmd_else( w ) ;
	else cpu_cmd_next( w ) ;
}

/* 18: the opponent's vitality below the one read */
static void if_em_life( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	Sint16 life ;

	life = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	if( em->vitality < life ) cpu_cmd_next( w ) ;
	else cmd_else( w ) ;
}

/* 19: below its own */
static void if_em_life_low( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->vitality < w->vitality ) cpu_cmd_next( w ) ;
	else cmd_else( w ) ;
}

/* 20: the opponent rising in a jump */
static void if_em_rise( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->jump_flag != 1 || em->rate_y < 0 ) cmd_else( w ) ;
	else cpu_cmd_next( w ) ;
}

/* 21: falling */
static void if_em_fall( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->jump_flag != 1 || em->rate_y >= 0 ) cmd_else( w ) ;
	else cpu_cmd_next( w ) ;
}

/* 22: no higher than the height read */
static void if_em_low( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	Sint16 y ;

	y = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	y += em->ground_y ;
	if( em->xyz.y.w.h <= y ) cpu_cmd_next( w ) ;
	else cmd_else( w ) ;
}

/* 23: no lower */
static void if_em_high( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	Sint16 y ;

	y = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	y += em->ground_y ;
	if( em->xyz.y.w.h >= y ) cpu_cmd_next( w ) ;
	else cmd_else( w ) ;
}

/* 24, 25: none */
static void if_none_24( PLAYER_WORK *w )
{
	cmd_else( w ) ;
}

static void if_none_25( PLAYER_WORK *w )
{
	cmd_else( w ) ;
}

/* 26: its vitality below the one read */
static void if_life( PLAYER_WORK *w )
{
	Uint16 life ;

	life = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	if( w->vitality < life ) cpu_cmd_next( w ) ;
	else cmd_else( w ) ;
}

/* 27: one time in four */
static void if_random_4( PLAYER_WORK *w )
{
	if( ( random() & 3 ) == 0 ) cpu_cmd_next( w ) ;
	else cmd_else( w ) ;
}

/* 28: the opponent the character read */
static void if_em_char( PLAYER_WORK *w )
{
	Uint8 no ;

	no = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	if( w->em_w->pl_type == no ) cpu_cmd_next( w ) ;
	else cmd_else( w ) ;
}

/* 29: itself */
static void if_char( PLAYER_WORK *w )
{
	Uint8 no ;

	no = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	if( w->pl_type == no ) cpu_cmd_next( w ) ;
	else cmd_else( w ) ;
}

/* 30, 37: its attack has hit */
static void if_hit( PLAYER_WORK *w )
{
	if( w->att_hit_ok ) cpu_cmd_next( w ) ;
	else cmd_else( w ) ;
}

/* 38 */
static void if_15e( PLAYER_WORK *w )
{
	if( w->orig_combo_timer ) cpu_cmd_next( w ) ;
	else cmd_else( w ) ;
}

/* 39: none */
static void if_none_39( PLAYER_WORK *w )
{
	cmd_else( w ) ;
}

/* 40: its groove the one read */
static void if_groove( PLAYER_WORK *w )
{
	Uint8 no ;

	no = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	if( w->groove_no == no ) cpu_cmd_next( w ) ;
	else cmd_else( w ) ;
}

/* 41: by the chance read, in 32 */
static void if_chance( PLAYER_WORK *w )
{
	Uint8 chance ;

	chance = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	if( chance >= ( random() & 31 ) ) cpu_cmd_next( w ) ;
	else cmd_else( w ) ;
}

/* 42: its gauge at its max */
static void if_max( PLAYER_WORK *w )
{
	if( w->max_timer ) cpu_cmd_next( w ) ;
	else cmd_else( w ) ;
}

/* 43: by the chances in a table */
static void if_tbl( PLAYER_WORK *w )
{
	if( cpu_chance_ck( w, cpu_cmd_rate ) ) cpu_cmd_next( w ) ;
	else cmd_else( w ) ;
}

/*==============================================================*/
/*	01: else, and a condition that fails: the commands up to	*/
/*	the else or the end passed over								*/
/*==============================================================*/
static void cmd_else( PLAYER_WORK *w )
{
	cpu_nest = w->em_if_cnt ;
	cpu_cmd_skip( w ) ;
	cpu_cmd_next( w ) ;
}

/*==============================================================*/
/*	02: the end of an if										*/
/*==============================================================*/
static void cmd_endif( PLAYER_WORK *w )
{
	w->em_if_cnt-- ;
	cpu_cmd_next( w ) ;
}

/*==============================================================*/
/*	A command passed over, and those after it to the else or	*/
/*	the end														*/
/*==============================================================*/
static void cpu_cmd_skip( PLAYER_WORK *w )
{
	static void ( *skip_tbl[] )( PLAYER_WORK *w ) = {
		skip_00, skip_01, skip_02, skip_word, skip_word, skip_word, skip_06, skip_byte,
		skip_byte, skip_09, skip_10, skip_word, skip_12,
	} ;
	Uint16 no ;

	no = cpu_read( 1 ) ;
	cpu_skip( 1 ) ;
	if( no >= 13 ){
		cpu_err_cmd[w->pl_index] = no ;
		cpu_error( w, 11 ) ;
	} else {
		skip_tbl[no]( w ) ;
	}
}

/* group 0's, by the words each takes */
static void skip_00( PLAYER_WORK *w )
{
	static void ( *skip_00_tbl[] )( PLAYER_WORK *w ) = {
		skip_args_2, skip_args_0, skip_args_0, skip_args_0, skip_args_2, skip_args_0,
		skip_args_2, skip_args_2, skip_args_0, skip_args_0, skip_args_0, skip_args_0,
		skip_args_0, skip_args_2, skip_args_4, skip_args_4, skip_args_0, skip_args_0,
		skip_args_0,
	} ;
	Uint16 no ;

	no = cpu_read( 1 ) ;
	cpu_skip( 1 ) ;
	if( no >= 19 ){
		cpu_err_cmd[w->pl_index] = no ;
		cpu_error( w, 12 ) ;
	} else {
		skip_00_tbl[no]( w ) ;
		cpu_cmd_skip( w ) ;
	}
}

/* group 1's */
static void skip_01( PLAYER_WORK *w )
{
	static void ( *skip_01_tbl[] )( PLAYER_WORK *w ) = {
		skip_args_2, skip_args_2, skip_args_2, skip_args_2, skip_args_2, skip_args_4,
		skip_args_4, skip_args_4, skip_args_0, skip_args_0, skip_args_0, skip_args_2,
		skip_args_2,
	} ;
	Uint16 no ;

	no = cpu_read( 1 ) ;
	cpu_skip( 1 ) ;
	if( no >= 13 ){
		cpu_err_cmd[w->pl_index] = no ;
		cpu_error( w, 13 ) ;
	} else {
		skip_01_tbl[no]( w ) ;
		cpu_cmd_skip( w ) ;
	}
}

/* group 2's: three words */
static void skip_02( PLAYER_WORK *w )
{
	cpu_skip( 1 ) ;
	skip_args_6( w ) ;
	cpu_cmd_skip( w ) ;
}

/* groups 3, 4, 5 and 11: a word */
static void skip_word( PLAYER_WORK *w )
{
	cpu_skip( 1 ) ;
	skip_args_2( w ) ;
	cpu_cmd_skip( w ) ;
}

/* group 6's: an if inside is passed over whole */
static void skip_06( PLAYER_WORK *w )
{
	static void ( *skip_06_tbl[] )( PLAYER_WORK *w ) = {
		skip_if, skip_else, skip_endif,
	} ;
	Uint16 no ;

	no = cpu_read( 1 ) ;
	cpu_skip( 1 ) ;
	if( no >= 3 ){
		cpu_err_cmd[w->pl_index] = no ;
		cpu_error( w, 14 ) ;
	} else {
		skip_06_tbl[no]( w ) ;
	}
}

static void skip_if( PLAYER_WORK *w )
{
	Uint16 no ;

	w->em_if_cnt++ ;
	no = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	if( no >= 44 ){
		cpu_err_cmd[w->pl_index] = no ;
		cpu_error( w, 15 ) ;
	} else {
		cpu_if_skip_tbl[no]( w ) ;
		cpu_cmd_skip( w ) ;
	}
}

/* the else of the if passed over stops it */
static void skip_else( PLAYER_WORK *w )
{
	if( w->em_if_cnt != cpu_nest ) cpu_cmd_skip( w ) ;
}

/* and its end */
static void skip_endif( PLAYER_WORK *w )
{
	w->em_if_cnt-- ;
	cpu_nest_dif = cpu_nest ;
	cpu_nest_dif -= w->em_if_cnt ;
	if( cpu_nest_dif != 1 ) cpu_cmd_skip( w ) ;
}

/* groups 7 and 8: no words */
static void skip_byte( PLAYER_WORK *w )
{
	cpu_skip( 1 ) ;
	cpu_cmd_skip( w ) ;
}

/* group 9's */
static void skip_09( PLAYER_WORK *w )
{
	static void ( *skip_09_tbl[] )( PLAYER_WORK *w ) = {
		skip_args_4, skip_args_4, skip_args_0, skip_args_0,
	} ;
	Uint16 no ;

	no = cpu_read( 1 ) ;
	cpu_skip( 1 ) ;
	if( no >= 4 ){
		cpu_err_cmd[w->pl_index] = no ;
		cpu_error( w, 16 ) ;
	} else {
		skip_09_tbl[no]( w ) ;
		cpu_cmd_skip( w ) ;
	}
}

/* group 10's */
static void skip_10( PLAYER_WORK *w )
{
	static void ( *skip_10_tbl[] )( PLAYER_WORK *w ) = {
		skip_cond, skip_cond, skip_none, skip_none, skip_none,
	} ;
	Uint16 no ;

	no = cpu_read( 1 ) ;
	cpu_skip( 1 ) ;
	if( no >= 5 ){
		cpu_err_cmd[w->pl_index] = no ;
		cpu_error( w, 17 ) ;
	} else {
		skip_10_tbl[no]( w ) ;
	}
}

static void skip_cond( PLAYER_WORK *w )
{
	Uint16 no ;

	no = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	if( no >= 44 ){
		cpu_err_cmd[w->pl_index] = no ;
		cpu_error( w, 18 ) ;
	} else {
		cpu_if_skip_tbl[no]( w ) ;
		cpu_cmd_skip( w ) ;
	}
}

static void skip_none( PLAYER_WORK *w )
{
	cpu_cmd_skip( w ) ;
}

/* group 12's: a word after a 0 */
static void skip_12( PLAYER_WORK *w )
{
	Sint16 no ;

	no = cpu_read( 1 ) ;
	cpu_skip( 1 ) ;
	if( no == 0 ) skip_args_2( w ) ;
	cpu_cmd_skip( w ) ;
}

/*==============================================================*/
/*	Group 7: the second script set started from the script		*/
/*==============================================================*/
static void cpu_cmd_07( PLAYER_WORK *w )
{
	static void ( *cmd_07_tbl[] )( PLAYER_WORK *w ) = {
		cmd_script_1, cmd_script_1_random,
	} ;
	Uint16 no ;

	no = ( Uint8 )w->em_r_buff0 ;
	if( no >= 2 ){
		cpu_err_cmd[w->pl_index] = no ;
		cpu_error( w, 19 ) ;
	} else {
		cmd_07_tbl[no]( w ) ;
	}
}

/*==============================================================*/
/*	00: the script set started, this script kept as its first	*/
/*==============================================================*/
static void cmd_script_1( PLAYER_WORK *w )
{
	w->em_recover_old = w->em_recover ;
	w->em_mode = 1 ;
	w->em_taiki = cpu_adrs_get() ;
	cpu_script_1_set( w ) ;
	cpu_cmd_next( w ) ;
}

/*==============================================================*/
/*	01: the same, by the chances in a table						*/
/*==============================================================*/
static void cmd_script_1_random( PLAYER_WORK *w )
{
	if( cpu_chance_ck( w, cpu_cmd_rate ) ) cmd_script_1( w ) ;
	else cpu_cmd_next( w ) ;
}

/*==============================================================*/
/*	Group 8: a guard, while the opponent attacks				*/
/*==============================================================*/
static void cpu_cmd_08( PLAYER_WORK *w )
{
	if( cpu_em_atck_ck( w ) ){
		w->em_r_no_2 = 6 ;
		w->em_r_no_3 = 0 ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 6 ;
		w->routine_3 = 4 ;
	} else {
		cpu_cmd_next( w ) ;
	}
}

/*==============================================================*/
/*	Group 9: the answers it may give, and em_answer_stop				*/
/*==============================================================*/
static void cpu_cmd_09( PLAYER_WORK *w )
{
	static void ( *cmd_09_tbl[] )( PLAYER_WORK *w ) = {
		cmd_answer_on, cmd_answer_off, cmd_answer_start, cmd_answer_stop,
	} ;
	Uint16 no ;

	no = ( Uint8 )w->em_r_buff0 ;
	if( no >= 4 ){
		cpu_err_cmd[w->pl_index] = no ;
		cpu_error( w, 20 ) ;
	} else {
		cmd_09_tbl[no]( w ) ;
	}
}

/*==============================================================*/
/*	00: the answers read allowed, below the level read			*/
/*==============================================================*/
static void cmd_answer_on( PLAYER_WORK *w )
{
	Uint16 level ;
	Uint16 bits ;

	level = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	bits = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	if( w->cpu_level > level ) w->em_answer_flag |= bits ;
	cpu_cmd_next( w ) ;
}

/*==============================================================*/
/*	01: or taken away											*/
/*==============================================================*/
static void cmd_answer_off( PLAYER_WORK *w )
{
	Uint16 level ;
	Uint16 bits ;

	level = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	bits = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	bits ^= 0xffff ;
	if( w->cpu_level > level ) w->em_answer_flag &= bits ;
	cpu_cmd_next( w ) ;
}

/*==============================================================*/
/*	02, 03														*/
/*==============================================================*/
static void cmd_answer_start( PLAYER_WORK *w )
{
	w->em_answer_stop = 0 ;
	cpu_cmd_next( w ) ;
}

static void cmd_answer_stop( PLAYER_WORK *w )
{
	w->em_answer_stop = 1 ;
	cpu_cmd_next( w ) ;
}

/*==============================================================*/
/*	Group 10: a select: the commands of the first case whose	*/
/*	condition holds												*/
/*==============================================================*/
static void cpu_cmd_10( PLAYER_WORK *w )
{
	static void ( *cmd_10_tbl[] )( PLAYER_WORK *w ) = {
		cmd_sel, cmd_case, cmd_sel_else, cmd_sel_break, cmd_sel_end,
	} ;
	Uint16 no ;

	no = ( Uint8 )w->em_r_buff0 ;
	if( no >= 5 ){
		cpu_err_cmd[w->pl_index] = no ;
		cpu_error( w, 21 ) ;
	} else {
		cmd_10_tbl[no]( w ) ;
	}
}

/*==============================================================*/
/*	00: the select's start, with its first case					*/
/*==============================================================*/
static void cmd_sel( PLAYER_WORK *w )
{
	w->em_sel_cnt++ ;
	cmd_case( w ) ;
}

/*==============================================================*/
/*	01: a case: its condition read								*/
/*==============================================================*/
static void cmd_case( PLAYER_WORK *w )
{
	static void ( *case_tbl[] )( PLAYER_WORK *w ) = {
		case_near, case_far, case_random, case_gauge, case_em_air, case_em_1bb, case_em_1d6, case_em_shot,
		case_em_shot_far, case_em_shot_near, case_em_atck, case_jump_b, case_jump_v, case_jump_f, case_em_atck_out, case_level_le,
		case_level_ge, case_shot, case_em_life, case_em_life_low, case_rise, case_fall, case_em_low, case_em_high,
		case_none_24, case_none_25, case_life, case_random_4, case_em_char, case_char, case_hit,
	} ;
	Uint16 no ;

	no = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	if( no >= 31 ){
		cpu_err_cmd[w->pl_index] = no ;
		cpu_error( w, 22 ) ;
	} else {
		case_tbl[no]( w ) ;
	}
}

/*==============================================================*/
/*	The cases' conditions, most as the if's						*/
/*==============================================================*/
/* 00 */
static void case_near( PLAYER_WORK *w )
{
	w->em_r_buff4 = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	if( w->em_r_buff4 >= w->em_dist ) cpu_cmd_next( w ) ;
	else case_false( w ) ;
}

/* 01 */
static void case_far( PLAYER_WORK *w )
{
	w->em_r_buff4 = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	if( w->em_r_buff4 <= w->em_dist ) cpu_cmd_next( w ) ;
	else case_false( w ) ;
}

/* 02 */
static void case_random( PLAYER_WORK *w )
{
	if( random() & 1 ) case_false( w ) ;
	else cpu_cmd_next( w ) ;
}

/* 03 */
static void case_gauge( PLAYER_WORK *w )
{
	Sint16 gauge ;

	gauge = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	switch( gauge ){
	case 48 :
	case 96 :
		if( pl_gauge_ck( w ) ) cpu_cmd_next( w ) ;
		else case_false( w ) ;
		return ;
	case 144 :
		if( pl_gauge3_ck( w ) ) cpu_cmd_next( w ) ;
		else case_false( w ) ;
		return ;
	default :
		case_false( w ) ;
		break ;
	}
}

/* 04 */
static void case_em_air( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->jump_flag ) cpu_cmd_next( w ) ;
	else case_false( w ) ;
}

/* 05 */
static void case_em_1bb( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->stand_flag ) cpu_cmd_next( w ) ;
	else case_false( w ) ;
}

/* 06: the opponent thrown */
static void case_em_1d6( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->down_flag ) cpu_cmd_next( w ) ;
	else case_false( w ) ;
}

/* 07 */
static void case_em_shot( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	PLAYER_WORK *sw = em->shot_w ;

	if( em->shot_out_cnt == 0 || sw == 0 || sw->routine_0 != 1 ) case_false( w ) ;
	else cpu_cmd_next( w ) ;
}

/* 08 */
static void case_em_shot_far( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	PLAYER_WORK *sw = em->shot_w ;

	w->em_r_buff4 = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	if( em->shot_out_cnt && sw && sw->routine_0 && atck_dist_get( w, sw ) <= w->em_r_buff4 ) cpu_cmd_next( w ) ;
	else case_false( w ) ;
}

/* 09 */
static void case_em_shot_near( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	PLAYER_WORK *sw = em->shot_w ;

	w->em_r_buff4 = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	if( em->shot_out_cnt && sw && sw->routine_0 && atck_dist_get( w, sw ) >= w->em_r_buff4 ) case_false( w ) ;
	else cpu_cmd_next( w ) ;
}

/* 10 */
static void case_em_atck( PLAYER_WORK *w )
{
	if( cpu_em_atck_ck( w ) ) cpu_cmd_next( w ) ;
	else case_false( w ) ;
}

/* 11 to 13: by its own way, unlike the if's */
static void case_jump_b( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->jump_flag == 1 && w->dir == 1 ) cpu_cmd_next( w ) ;
	else case_false( w ) ;
}

static void case_jump_v( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->jump_flag == 1 && !w->dir ) cpu_cmd_next( w ) ;
	else case_false( w ) ;
}

static void case_jump_f( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->jump_flag == 1 && w->dir == -1 ) cpu_cmd_next( w ) ;
	else case_false( w ) ;
}

/* 14 */
static void case_em_atck_out( PLAYER_WORK *w )
{
	if( em_atck_out_ck( w ) ) cpu_cmd_next( w ) ;
	else case_false( w ) ;
}

/* 15 */
static void case_level_le( PLAYER_WORK *w )
{
	w->em_r_buff4 = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	w->em_r_buff4 &= 31 ;
	if( w->em_r_buff4 >= w->cpu_level ) cpu_cmd_next( w ) ;
	else case_false( w ) ;
}

/* 16 */
static void case_level_ge( PLAYER_WORK *w )
{
	w->em_r_buff4 = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	w->em_r_buff4 &= 31 ;
	if( w->em_r_buff4 <= w->cpu_level ) cpu_cmd_next( w ) ;
	else case_false( w ) ;
}

/* 17 */
static void case_shot( PLAYER_WORK *w )
{
	if( !w->shot_out_cnt && !w->shot_w ) cpu_cmd_next( w ) ;
	else case_false( w ) ;
}

/* 18 */
static void case_em_life( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	Sint16 life ;

	life = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	if( em->vitality < life ) cpu_cmd_next( w ) ;
	else case_false( w ) ;
}

/* 19 */
static void case_em_life_low( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->vitality < w->vitality ) cpu_cmd_next( w ) ;
	else case_false( w ) ;
}

/* 20, 21: by its own rise and fall */
static void case_rise( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->jump_flag && w->rate_y >= 0 ) cpu_cmd_next( w ) ;
	else case_false( w ) ;
}

static void case_fall( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->jump_flag && w->rate_y < 0 ) cpu_cmd_next( w ) ;
	else case_false( w ) ;
}

/* 22, 23: by its own floor */
static void case_em_low( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	Sint16 y ;

	y = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	y += w->ground_y ;
	if( em->xyz.y.w.h <= y ) cpu_cmd_next( w ) ;
	else case_false( w ) ;
}

static void case_em_high( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	Sint16 y ;

	y = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	y += w->ground_y ;
	if( em->xyz.y.w.h >= y ) cpu_cmd_next( w ) ;
	else case_false( w ) ;
}

/* 24, 25 */
static void case_none_24( PLAYER_WORK *w )
{
	case_false( w ) ;
}

static void case_none_25( PLAYER_WORK *w )
{
	case_false( w ) ;
}

/* 26 */
static void case_life( PLAYER_WORK *w )
{
	Sint16 life ;

	life = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	if( w->vitality < life ) cpu_cmd_next( w ) ;
	else case_false( w ) ;
}

/* 27 */
static void case_random_4( PLAYER_WORK *w )
{
	if( random() & 3 ) case_false( w ) ;
	else cpu_cmd_next( w ) ;
}

/* 28 */
static void case_em_char( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	Sint16 no ;

	no = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	if( em->pl_type == no ) cpu_cmd_next( w ) ;
	else case_false( w ) ;
}

/* 29 */
static void case_char( PLAYER_WORK *w )
{
	Sint16 no ;

	no = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	if( w->pl_type == no ) cpu_cmd_next( w ) ;
	else case_false( w ) ;
}

/* 30 */
static void case_hit( PLAYER_WORK *w )
{
	if( w->att_hit_ok ) cpu_cmd_next( w ) ;
	else case_false( w ) ;
}

/*==============================================================*/
/*	02: the select's else: its commands run						*/
/*==============================================================*/
static void cmd_sel_else( PLAYER_WORK *w )
{
	cpu_cmd_next( w ) ;
}

/*==============================================================*/
/*	03: a case's end: the commands to the select's end passed	*/
/*	over														*/
/*==============================================================*/
static void cmd_sel_break( PLAYER_WORK *w )
{
	sel_break( w ) ;
}

/*==============================================================*/
/*	04: the select's end										*/
/*==============================================================*/
static void cmd_sel_end( PLAYER_WORK *w )
{
	w->em_sel_cnt-- ;
	cpu_cmd_next( w ) ;
}

/*==============================================================*/
/*	Group 11: a throw, or the attack read if it does not take	*/
/*==============================================================*/
static void cpu_cmd_11( PLAYER_WORK *w )
{
	if( ( Uint8 )w->em_r_buff0 >= 1 ){
		cpu_err_cmd[w->pl_index] = w->em_r_buff0 ;
		cpu_error( w, 23 ) ;
		return ;
	}
	w->em_r_buff2 = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	w->catch_pk = w->em_r_buff2 >> 8 ;
	w->atck_type = w->em_r_buff2 ;
	if( pl_catch_try( w ) ){
		w->em_r_no_2 = 7 ;
		w->em_r_no_3 = 0 ;
		pl_catch_start( w ) ;
	} else {
		w->em_r_no_2 = 3 ;
		w->em_r_no_3 = 0 ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 5 ;
		w->routine_3 = 0 ;
		pl_atck_cancel_set( w ) ;
		w->atck_flag = 1 ;
		w->rl_flag = w->rl_waza ;
		w->att_hit_ok = 0 ;
		w->atck_sw = KEY_BACK ;
		w->em_dir = 1 ;
		w->atck_level = 1 ;
		w->atck_pk = w->em_r_buff2 >> 8 ;
		w->atck_type = w->em_r_buff2 ;
	}
}

/*==============================================================*/
/*	Group 12: a sub-script of the character's run, and the		*/
/*	return from it												*/
/*==============================================================*/
static void cpu_cmd_12( PLAYER_WORK *w )
{
	static Uint8 sub_max[PL_MAX] = {
		0x1c, 0x0f, 0x14, 0x0c, 0x08, 0x04, 0x04, 0x0c, 0x0f, 0x11, 0x12, 0x05, 0x04, 0x1a, 0x0d, 0x16,
		0x0c, 0x04, 0x04, 0x05, 0x04, 0x15, 0x15, 0x15, 0x14, 0x13, 0x03, 0x12, 0x13, 0x16, 0x13, 0x12,
		0x03, 0x14, 0x13, 0x15, 0x16, 0x15, 0x14, 0x15, 0x0c, 0x15, 0x0e, 0x0e, 0x15, 0x1c, 0x17, 0x11,
	} ;

	switch( w->em_r_buff0 & 15 ){
	case 0 :
		w->em_r_buff2 = cpu_read( 2 ) ;
		cpu_skip( 2 ) ;
		if( w->em_r_buff2 >= sub_max[w->pl_type] ) cpu_cmd_next( w ) ;
		else {
			cpu_ret_adrs[w->pl_index] = cpu_adrs_get() ;
			cpu_adrs = ( Uint16 * )( w->pl_adrs->cpu_sub_adrs + ( ( Sint32 * )w->pl_adrs->cpu_sub_adrs )[w->em_r_buff2] ) ;
			cpu_read_init() ;
			cpu_cmd_next( w ) ;
		}
		break ;
	case 1 :
		cpu_adrs = w->em_read = cpu_ret_adrs[w->pl_index] ;
		cpu_read_init() ;
		cpu_cmd_next( w ) ;
		break ;
	}
}

/*==============================================================*/
/*	A case whose condition fails: the commands to the next case	*/
/*	passed over													*/
/*==============================================================*/
static void case_false( PLAYER_WORK *w )
{
	cpu_nest = w->em_sel_cnt ;
	sel_skip( w ) ;
	cpu_cmd_next( w ) ;
}

/*==============================================================*/
/*	A case's end: those to the select's end						*/
/*==============================================================*/
static void sel_break( PLAYER_WORK *w )
{
	cpu_nest = w->em_sel_cnt ;
	brk_skip( w ) ;
	cpu_cmd_next( w ) ;
}

/*==============================================================*/
/*	The commands passed over to a select's next case			*/
/*==============================================================*/
static void sel_skip( PLAYER_WORK *w )
{
	static void ( *sel_skip_tbl[] )( PLAYER_WORK *w ) = {
		sel_skip_00, sel_skip_01, sel_skip_02, sel_skip_word, sel_skip_word, sel_skip_word, sel_skip_06, sel_skip_byte,
		sel_skip_byte, sel_skip_09, sel_skip_10,
	} ;
	Sint16 no ;

	no = cpu_read( 1 ) ;
	cpu_skip( 1 ) ;
	if( no < 0 || no >= 11 ){
		cpu_err_cmd[w->pl_index] = no ;
		cpu_error( w, 24 ) ;
	} else {
		sel_skip_tbl[no]( w ) ;
	}
}

static void sel_skip_00( PLAYER_WORK *w )
{
	static void ( *sel_skip_00_tbl[] )( PLAYER_WORK *w ) = {
		skip_args_2, skip_args_0, skip_args_0, skip_args_0, skip_args_2, skip_args_0,
		skip_args_2, skip_args_2, skip_args_0, skip_args_0, skip_args_0, skip_args_0,
		skip_args_0, skip_args_2, skip_args_4, skip_args_4, skip_args_0, skip_args_0,
		skip_args_0,
	} ;
	Uint16 no ;

	no = cpu_read( 1 ) ;
	cpu_skip( 1 ) ;
	if( no >= 19 ){
		cpu_err_cmd[w->pl_index] = no ;
		cpu_error( w, 25 ) ;
	} else {
		sel_skip_00_tbl[no]( w ) ;
		sel_skip( w ) ;
	}
}

static void sel_skip_01( PLAYER_WORK *w )
{
	static void ( *sel_skip_01_tbl[] )( PLAYER_WORK *w ) = {
		skip_args_2, skip_args_2, skip_args_2, skip_args_2, skip_args_2, skip_args_4,
		skip_args_4, skip_args_4, skip_args_0, skip_args_0, skip_args_0, skip_args_2,
		skip_args_2,
	} ;
	Uint16 no ;

	no = cpu_read( 1 ) ;
	cpu_skip( 1 ) ;
	if( no >= 13 ){
		cpu_err_cmd[w->pl_index] = no ;
		cpu_error( w, 26 ) ;
	} else {
		sel_skip_01_tbl[no]( w ) ;
		sel_skip( w ) ;
	}
}

static void sel_skip_02( PLAYER_WORK *w )
{
	cpu_skip( 1 ) ;
	skip_args_6( w ) ;
	sel_skip( w ) ;
}

static void sel_skip_word( PLAYER_WORK *w )
{
	cpu_skip( 1 ) ;
	skip_args_2( w ) ;
	sel_skip( w ) ;
}

/* an if inside is passed over whole, with its condition */
static void sel_skip_06( PLAYER_WORK *w )
{
	Uint16 no ;
	Uint16 cond ;

	no = cpu_read( 1 ) ;
	cpu_skip( 1 ) ;
	switch( no ){
	case 0 :
		cond = cpu_read( 2 ) ;
		cpu_skip( 2 ) ;
		if( cond >= 44 ){
			cpu_err_cmd[w->pl_index] = cond ;
			cpu_error( w, 27 ) ;
		} else {
			cpu_if_skip_tbl[cond]( w ) ;
			sel_skip( w ) ;
		}
		break ;
	case 1 :
	case 2 :
		sel_skip( w ) ;
		break ;
	default :
		cpu_err_cmd[w->pl_index] = no ;
		cpu_error( w, 28 ) ;
		break ;
	}
}

static void sel_skip_byte( PLAYER_WORK *w )
{
	cpu_skip( 1 ) ;
	sel_skip( w ) ;
}

static void sel_skip_09( PLAYER_WORK *w )
{
	static void ( *sel_skip_09_tbl[] )( PLAYER_WORK *w ) = {
		skip_args_4, skip_args_4, skip_args_0, skip_args_0,
	} ;
	Uint16 no ;

	no = cpu_read( 1 ) ;
	cpu_skip( 1 ) ;
	if( no >= 4 ){
		cpu_err_cmd[w->pl_index] = no ;
		cpu_error( w, 29 ) ;
	} else {
		sel_skip_09_tbl[no]( w ) ;
		sel_skip( w ) ;
	}
}

/* a select's: one inside passed over whole; its own next case, or its else, stops it */
static void sel_skip_10( PLAYER_WORK *w )
{
	Uint16 no ;
	Sint16 cond ;

	no = cpu_read( 1 ) ;
	cpu_skip( 1 ) ;
	switch( no ){
	case 0 :
		w->em_sel_cnt++ ;
		cond = cpu_read( 2 ) ;
		cpu_skip( 2 ) ;
		if( cond >= 44 ){
			cpu_err_cmd[w->pl_index] = no ;
			cpu_error( w, 30 ) ;
		} else {
			cpu_if_skip_tbl[cond]( w ) ;
			sel_skip( w ) ;
		}
		break ;
	case 1 :
		if( w->em_sel_cnt == cpu_nest ){
			cpu_skip( -2 ) ;
			break ;
		}
		cond = cpu_read( 2 ) ;
		cpu_skip( 2 ) ;
		if( cond >= 44 ){
			cpu_err_cmd[w->pl_index] = no ;
			cpu_error( w, 31 ) ;
		} else {
			cpu_if_skip_tbl[cond]( w ) ;
			sel_skip( w ) ;
		}
		break ;
	case 2 :
		if( w->em_sel_cnt == cpu_nest ) cpu_skip( -2 ) ;
		else sel_skip( w ) ;
		break ;
	case 3 :
		sel_skip( w ) ;
		break ;
	case 4 :
		w->em_sel_cnt-- ;
		cpu_nest_dif = cpu_nest ;
		cpu_nest_dif -= w->em_sel_cnt ;
		if( cpu_nest_dif != 1 ) sel_skip( w ) ;
		break ;
	}
}

/*==============================================================*/
/*	The commands passed over to a select's end					*/
/*==============================================================*/
static void brk_skip( PLAYER_WORK *w )
{
	static void ( *brk_skip_tbl[] )( PLAYER_WORK *w ) = {
		brk_skip_00, brk_skip_01, brk_skip_02, brk_skip_word, brk_skip_word, brk_skip_word, brk_skip_06, brk_skip_byte,
		brk_skip_byte, brk_skip_09, brk_skip_10,
	} ;
	Sint16 no ;

	no = cpu_read( 1 ) ;
	cpu_skip( 1 ) ;
	if( no < 0 || no >= 11 ){
		cpu_err_cmd[w->pl_index] = no ;
		cpu_error( w, 32 ) ;
	} else {
		brk_skip_tbl[no]( w ) ;
	}
}

static void brk_skip_00( PLAYER_WORK *w )
{
	static void ( *brk_skip_00_tbl[] )( PLAYER_WORK *w ) = {
		skip_args_2, skip_args_0, skip_args_0, skip_args_0, skip_args_2, skip_args_0,
		skip_args_2, skip_args_2, skip_args_0, skip_args_0, skip_args_0, skip_args_0,
		skip_args_0, skip_args_2, skip_args_4, skip_args_4, skip_args_0, skip_args_0,
		skip_args_0,
	} ;
	Uint16 no ;

	no = cpu_read( 1 ) ;
	cpu_skip( 1 ) ;
	if( no >= 19 ){
		cpu_err_cmd[w->pl_index] = no ;
		cpu_error( w, 33 ) ;
	} else {
		brk_skip_00_tbl[no]( w ) ;
		brk_skip( w ) ;
	}
}

static void brk_skip_01( PLAYER_WORK *w )
{
	static void ( *brk_skip_01_tbl[] )( PLAYER_WORK *w ) = {
		skip_args_2, skip_args_2, skip_args_2, skip_args_2, skip_args_2, skip_args_4,
		skip_args_4, skip_args_4, skip_args_0, skip_args_0, skip_args_0, skip_args_2,
		skip_args_2,
	} ;
	Uint16 no ;

	no = cpu_read( 1 ) ;
	cpu_skip( 1 ) ;
	if( no >= 13 ){
		cpu_err_cmd[w->pl_index] = no ;
		cpu_error( w, 34 ) ;
	} else {
		brk_skip_01_tbl[no]( w ) ;
		brk_skip( w ) ;
	}
}

static void brk_skip_02( PLAYER_WORK *w )
{
	cpu_skip( 1 ) ;
	skip_args_6( w ) ;
	brk_skip( w ) ;
}

static void brk_skip_word( PLAYER_WORK *w )
{
	cpu_skip( 1 ) ;
	skip_args_2( w ) ;
	brk_skip( w ) ;
}

static void brk_skip_06( PLAYER_WORK *w )
{
	Uint16 no ;
	Sint16 cond ;

	no = cpu_read( 1 ) ;
	cpu_skip( 1 ) ;
	switch( no ){
	case 0 :
		cond = cpu_read( 2 ) ;
		cpu_skip( 2 ) ;
		if( cond >= 44 ){
			cpu_err_cmd[w->pl_index] = no ;
			cpu_error( w, 35 ) ;
		} else {
			cpu_if_skip_tbl[cond]( w ) ;
			brk_skip( w ) ;
		}
		break ;
	case 1 :
	case 2 :
		brk_skip( w ) ;
		break ;
	default :
		cpu_err_cmd[w->pl_index] = no ;
		cpu_error( w, 36 ) ;
		break ;
	}
}

static void brk_skip_byte( PLAYER_WORK *w )
{
	cpu_skip( 1 ) ;
	brk_skip( w ) ;
}

static void brk_skip_09( PLAYER_WORK *w )
{
	static void ( *brk_skip_09_tbl[] )( PLAYER_WORK *w ) = {
		skip_args_4, skip_args_4, skip_args_0, skip_args_0,
	} ;
	Uint16 no ;

	no = cpu_read( 1 ) ;
	cpu_skip( 1 ) ;
	if( no >= 4 ){
		cpu_err_cmd[w->pl_index] = no ;
		cpu_error( w, 37 ) ;
	} else {
		brk_skip_09_tbl[no]( w ) ;
		brk_skip( w ) ;
	}
}

/* a select's: one inside passed over whole; its own end stops it */
static void brk_skip_10( PLAYER_WORK *w )
{
	Uint16 no ;
	Sint16 cond ;

	no = cpu_read( 1 ) ;
	cpu_skip( 1 ) ;
	switch( no ){
	case 0 :
		w->em_sel_cnt++ ;
	case 1 :
		cond = cpu_read( 2 ) ;
		cpu_skip( 2 ) ;
		if( cond >= 44 ){
			cpu_err_cmd[w->pl_index] = no ;
			cpu_error( w, 38 ) ;
		} else {
			cpu_if_skip_tbl[cond]( w ) ;
			brk_skip( w ) ;
		}
		return ;
	case 2 :
	case 3 :
		brk_skip( w ) ;
		return ;
	case 4 :
		w->em_sel_cnt-- ;
		cpu_nest_dif = cpu_nest ;
		cpu_nest_dif -= w->em_sel_cnt ;
		if( cpu_nest_dif != 1 ) brk_skip( w ) ;
		break ;
	default :
		cpu_err_cmd[w->pl_index] = no ;
		cpu_error( w, 39 ) ;
		break ;
	}
}

/*==============================================================*/
/*	The move started by a command, until it is done				*/
/*==============================================================*/
static void cpu_wait( PLAYER_WORK *w )
{
	static void ( *cpu_wait_tbl[] )( PLAYER_WORK *w ) = {
		move_wait, walk_wait, jump_wait, atck_wait, special_wait, super_wait, guard_wait, throw_wait,
	} ;

	cpu_wait_tbl[w->em_r_no_2]( w ) ;
}

/*==============================================================*/
/*	The waits of group 0										*/
/*==============================================================*/
static void move_wait( PLAYER_WORK *w )
{
	static void ( *move_wait_tbl[] )( PLAYER_WORK *w ) = {
		wait_count, wait_stand, wait_crouch, wait_em_air, wait_em_high, wait_free, wait_em_atck, wait_em_shot,
		wait_time, wait_shot_out, wait_guard, wait_near, wait_far, wait_em_free,
	} ;

	move_wait_tbl[w->em_r_no_3]( w ) ;
}

static void wait_count( PLAYER_WORK *w )
{
	if( answer_due_ck( w ) ){
		answer_go( w ) ;
		return ;
	}
	w->em_timer -- ;
	if( w->em_timer > 0 ) return ;
	w->em_timer = 0 ;
	wait_end( w ) ;
}

static void wait_stand( PLAYER_WORK *w )
{
	if( answer_due_ck( w ) ){
		answer_go( w ) ;
		return ;
	}
	if( w->routine_2 && w->stand_flag == 0 ) return ;
	wait_end( w ) ;
}

static void wait_crouch( PLAYER_WORK *w )
{
	if( answer_due_ck( w ) ){
		answer_go( w ) ;
		return ;
	}
	if( w->routine_2 && w->stand_flag ) return ;
	wait_end( w ) ;
}

static void wait_em_air( PLAYER_WORK *w )
{
	PLAYER_WORK *em ;

	if( answer_due_ck( w ) ){
		answer_go( w ) ;
		return ;
	}
	em = w->em_w ;
	if( em->jump_flag != 1 ) wait_end( w ) ;
}

static void wait_em_high( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( answer_due_ck( w ) ){
		answer_go( w ) ;
		return ;
	}
	if( em->jump_flag == 1 && ( em->xyz.y.w.h > w->em_r_buff2 + em->ground_y || em->rate_y >= 0 ) ) return ;
	wait_end( w ) ;
}

static void wait_free( PLAYER_WORK *w )
{
	wait_end( w ) ;
}

static void wait_em_atck( PLAYER_WORK *w )
{
	if( answer_due_ck( w ) ) answer_go( w ) ;
	else {
		w->em_timer -- ;
		if( w->em_timer <= 0 ){
			w->em_timer = 0 ;
			wait_end( w ) ;
		}
		else {
			if( pl_em_atck_set( w ) ){
				w->em_r_no_2 = 3 ;
				w->em_r_no_3 = 0 ;
				w->routine_0 = 1 ;
				w->routine_1 = 0 ;
				w->routine_2 = 5 ;
				w->routine_3 = 0 ;
				pl_atck_cancel_set( w ) ;
				w->atck_flag = 1 ;
				w->em_req_flag = 0 ;
				w->rl_flag = w->rl_waza ;
			}
		}
	}
}static void wait_em_shot( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	PLAYER_WORK *shot = em->shot_w ;

	if( answer_due_ck( w ) ){
		answer_go( w ) ;
		return ;
	} else if( em->shot_out_cnt && shot && shot->routine_0 && atck_dist_get( w, shot ) > w->em_r_buff2 ) return ;
	wait_end( w ) ;
}

static void wait_time( PLAYER_WORK *w )
{
	w->em_timer -- ;
	if( w->em_timer > 0 ) return ;
	w->em_timer = 0 ;
	wait_end( w ) ;
}

static void wait_shot_out( PLAYER_WORK *w )
{
	if( answer_due_ck( w ) ){
		answer_go( w ) ;
		return ;
	}
	if( !w->shot_out_cnt ){
		wait_end( w ) ;
		return ;
	}
	if( w->shot_w ) return ;
	wait_end( w ) ;
}

static void wait_guard( PLAYER_WORK *w )
{
	if( answer_due_ck( w ) ){
		answer_go( w ) ;
		return ;
	}
	if( em_atck_out_ck( w ) ) wait_end( w ) ;
}

static void wait_near( PLAYER_WORK *w )
{
	if( answer_due_ck( w ) ){
		answer_go( w ) ;
		return ;
	}
	w->em_timer -- ;
	if( w->em_timer > 0 && w->em_dist > w->em_r_buff2 ) return ;
	w->em_timer = 0 ;
	wait_end( w ) ;
}

static void wait_far( PLAYER_WORK *w )
{
	if( answer_due_ck( w ) ){
		answer_go( w ) ;
		return ;
	}
	w->em_timer -- ;
	if( w->em_timer > 0 && w->em_dist <= w->em_r_buff2 ) return ;
	w->em_timer = 0 ;
	wait_end( w ) ;
}

static void wait_em_free( PLAYER_WORK *w )
{
	if( answer_due_ck( w ) ){
		answer_go( w ) ;
		return ;
	}
	if( em_atck_out_ck2( w ) ) wait_end( w ) ;
}

/*==============================================================*/
/*	The walks of group 1										*/
/*==============================================================*/
static void walk_wait( PLAYER_WORK *w )
{
	static void ( *walk_wait_tbl[] )( PLAYER_WORK *w ) = {
		walk_near, walk_far, walk_dist, walk_time, walk_time, walk_near_time, walk_far_time, walk_dist_time,
		walk_roll, run_time, run_near,
	} ;

	walk_wait_tbl[w->em_r_no_3]( w ) ;
}

/* walking into the screen's edge */
static int walk_wall_ck( PLAYER_WORK *w )
{
	if( ( !w->rl_flag && w->dir == 0 && w->kabe_flag == 1 )
	 || ( w->rl_flag && w->dir == 0 && w->kabe_flag == 2 )
	 || ( !w->rl_flag && w->dir && w->kabe_flag == 2 )
	 || ( w->rl_flag && w->dir && w->kabe_flag == 1 ) ) return 1 ;
	return 0 ;
}

static void walk_near( PLAYER_WORK *w )
{
	if( answer_due_ck( w ) ){
		answer_go( w ) ;
		return ;
	}
	if( w->routine_2 && w->em_dist > w->em_r_buff2 && walk_wall_ck( w ) == 0 ) return ;
	wait_end( w ) ;
}

static void walk_far( PLAYER_WORK *w )
{
	if( answer_due_ck( w ) ){
		answer_go( w ) ;
		return ;
	}
	if( w->routine_2 && w->em_dist <= w->em_r_buff2 && walk_wall_ck( w ) == 0 ) return ;
	wait_end( w ) ;
}

static void walk_dist( PLAYER_WORK *w )
{
	Sint16 dist ;

	if( answer_due_ck( w ) ){
		answer_go( w ) ;
		return ;
	}
	if( w->routine_2 != 0 && w->kabe_flag == 0 ){
		dist = w->em_r_buff2 - w->em_dist ;
		if( dist < 0 ) dist = -dist ;
		dist += 3 ;
		if( dist >= 6 ){
			if( w->em_dist > w->em_r_buff2 ) w->em_dir = 0 ;
			else w->em_dir = 1 ;
			if( walk_wall_ck( w ) == 0 ) return ;
		}
	}
	wait_end( w ) ;
}

static void walk_time( PLAYER_WORK *w )
{
	if( answer_due_ck( w ) ){
		answer_go( w ) ;
		return ;
	}
	if( w->routine_2 ){
		w->em_timer -- ;
		if( w->em_timer <= 0 ) w->em_timer = 0 ;
		else if( w->dir == 0 || walk_wall_ck( w ) == 0 ) return ;
	}
	wait_end( w ) ;
}

static void walk_near_time( PLAYER_WORK *w )
{
	if( answer_due_ck( w ) ){
		answer_go( w ) ;
		return ;
	}
	if( w->routine_2 != 0 ){
		w->em_timer -- ;
		if( w->em_timer <= 0 ){
			w->em_timer = 0 ;
			wait_end( w ) ;
			return ;
		}
		else if( w->em_dist > w->em_r_buff2 && walk_wall_ck( w ) == 0 ) return ;
	}
	wait_end( w ) ;
}

static void walk_far_time( PLAYER_WORK *w )
{
	if( answer_due_ck( w ) ){
		answer_go( w ) ;
		return ;
	}
	if( w->routine_2 != 0 ){
		w->em_timer -- ;
		if( w->em_timer <= 0 ){
			w->em_timer = 0 ;
			wait_end( w ) ;
			return ;
		}
		else if( w->em_dist <= w->em_r_buff2 && walk_wall_ck( w ) == 0 ) return ;
	}
	wait_end( w ) ;
}

static void walk_dist_time( PLAYER_WORK *w )
{
	Sint16 dist ;

	if( answer_due_ck( w ) ){
		answer_go( w ) ;
		return ;
	}
	if( w->routine_2 ){
		w->em_timer -- ;
		if( w->em_timer <= 0 ) w->em_timer = 0 ;
		else if( w->kabe_flag - w->rl_flag != 1 ){
			dist = w->em_r_buff2 - w->em_dist ;
			if( dist < 0 ) dist = -dist ;
			dist += 3 ;
			if( dist >= 6 ){
				if( w->em_dist > w->em_r_buff2 ) w->em_dir = 0 ;
				else w->em_dir = 1 ;
				if( walk_wall_ck( w ) == 0 ) return ;
			}
		}
	}
	wait_end( w ) ;
}

static void walk_roll( PLAYER_WORK *w )
{
	if( w->routine_2 == 0 ){
		wait_end( w ) ;
		return ;
	}
}

/* each way out ends the wait and lets go of the stick itself */
static void run_time( PLAYER_WORK *w )
{
	if( answer_due_ck( w ) ){
		answer_go( w ) ;
		w->atck_sw = 0 ;
		return ;
	}
	if( !w->routine_2 ){
		wait_end( w ) ;
		w->atck_sw = 0 ;
		return ;
	}
	if( w->em_timer <= 0 ){
		wait_end( w ) ;
		w->atck_sw = 0 ;
		return ;
	}
	w->em_timer -- ;
	if( ( w->dir == 0 && w->kabe_flag == 2 ) || ( w->dir == 1 && w->kabe_flag == 1 ) ){
		wait_end( w ) ;
		w->atck_sw = 0 ;
	}
}

/* each way out ends the wait and lets go of the stick itself */
static void run_near( PLAYER_WORK *w )
{
	if( answer_due_ck( w ) ){
		answer_go( w ) ;
		w->atck_sw = 0 ;
		return ;
	}
	if( !w->routine_2 ){
		wait_end( w ) ;
		w->atck_sw = 0 ;
		return ;
	}
	if( w->em_dist <= w->em_r_buff2 ){
		wait_end( w ) ;
		w->atck_sw = 0 ;
		return ;
	}
	if( ( w->dir == 0 && w->kabe_flag == 2 ) || ( w->dir == 1 && w->kabe_flag == 1 ) ){
		wait_end( w ) ;
		w->atck_sw = 0 ;
	}
}

/*==============================================================*/
/*	The jumps of group 2, the attacks of group 3 and the rest	*/
/*==============================================================*/
static void jump_wait( PLAYER_WORK *w )
{
	if( w->routine_2 == 0 ){
		wait_end( w ) ;
		return ;
	}
}

static void atck_wait( PLAYER_WORK *w )
{
	static void ( *atck_wait_tbl[] )( PLAYER_WORK *w ) = {
		atck_end, atck_req_end, charge_end, max_end,
	} ;

	atck_wait_tbl[w->em_r_no_3]( w ) ;
}

static void atck_end( PLAYER_WORK *w )
{
	if( w->routine_2 == 0 ){
		wait_end( w ) ;
		return ;
	}
}

/* with the request, done once the next command may follow */
static void atck_req_end( PLAYER_WORK *w )
{
	if( w->routine_2 ){
		if( !w->att_hit_ok || !w->cancel_flag ) return ;
		if( w->em_req_flag ) w->em_req_flag = 0 ;
		if( next_cmd_ck( w ) == 0 ) return ;
	}
	wait_end( w ) ;
}

/* the gauge charged for the frames read */
static void charge_end( PLAYER_WORK *w )
{
	if( w->routine_2 == 0 || w->em_timer <= 0 ){
		w->em_timer = 0 ;
		wait_end( w ) ;
		pl_sound52_set( w ) ;
		pl_se67_set( w ) ;
		pl_char_set( w, 0, 40 ) ;
		return ;
	}
	w->pl_sw.now |= KEY_HP | KEY_HK ;
	w->em_timer -- ;
}

static void max_end( PLAYER_WORK *w )
{
	if( w->routine_2 == 0 ) wait_end( w ) ;
}

static void special_wait( PLAYER_WORK *w )
{
	if( w->routine_2 == 0 ) wait_end( w ) ;
}

static void super_wait( PLAYER_WORK *w )
{
	if( w->routine_2 == 0 ) wait_end( w ) ;
}

static void guard_wait( PLAYER_WORK *w )
{
	if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 0 ) wait_end( w ) ;
}

static void throw_wait( PLAYER_WORK *w )
{
	if( w->routine_2 == 0 ) wait_end( w ) ;
}

/* whether the script's next command may follow the attack */
static int next_cmd_ck( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	Uint16 cmd ;

	if( em->vitality < 0 ) return 0 ;
	cpu_adrs = w->em_read ;
	cpu_read_init() ;
	cmd = *cpu_adrs ;
	cmd >>= 8 ;
	switch( cmd ){
	case 3 :
		return 1 ;
		break ;
	case 4 :
		if( w->shot_out_cnt ) break ;
		if( !w->shot_w ) return 1 ;
		break ;
	case 5 :
		return pl_gauge_ck( w ) ;
	}
	return 0 ;
}

/* the move done: the script goes on */
static void wait_end( PLAYER_WORK *w )
{
	w->em_r_no_1 = 0 ;
	w->em_r_no_2 = 0 ;
	w->em_r_no_3 = 0 ;
}

/* whether an answer to the opponent's attack is due */
static int answer_due_ck( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->em_answer_stop ) return 0 ;
	if( !em->shot_out_cnt && !em->atck_flag ) return 0 ;
	if( em->frame_act->yoke_no < 0 ) return 0 ;
	if( cpu_free_ck( w ) == 0 ) return 0 ;
	else return cpu_chance_ck( w, ( Sint32 * )w->pl_adrs->cpu_chance_adrs ) ;
}

/* the answer started */
static void answer_go( PLAYER_WORK *w )
{
	w->em_mode = 2 ;
	w->em_r_no_0 = 0 ;
	w->em_r_no_1 = 0 ;
	w->em_r_no_2 = 0 ;
	w->em_r_no_3 = 0 ;
	cpu_move( w ) ;
}

/*==============================================================*/
/*	Helpers														*/
/*==============================================================*/
/* a chance out of 32 by the level of play, the bits set in its entry of the table */
static int cpu_chance_ck( PLAYER_WORK *w, Sint32 *tbl )
{
	return ( tbl[w->cpu_level] & 1 << ( random() & 31 ) ) ? 1 : 0 ;
}

/* the distance from the fighter to the near edge of sw's attack */
static Sint16 atck_dist_get( PLAYER_WORK *w, PLAYER_WORK *sw )
{
	HIT_DATA *hd ;
	Sint16 x ;
	Sint16 dist ;

	hd = sw->hit_data_tbl ;
	hd += sw->cg_adrs->atck_no ;
	if( sw->rl_flag ) x = hd->box.w - hd->box.x ;
	else x = hd->box.x - hd->box.w ;
	x += sw->xyz.x.w.h ;
	dist = w->xyz.x.w.h - x ;
	return abs( dist ) ;
}

/* the count waited, by the level of play and by chance */
static void cpu_count_set( PLAYER_WORK *w )
{
	static Sint16 rand_tbl[32] = {
		-4, -3, -3, -3, -2, -2, -2, -2, -1, -1, -1, -1, -1, -1, -1, -1,
		0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 3, 3, 4,
	} ;
	static Sint16 lv_tbl[32] = {
		36, 36, 35, 35, 34, 34, 33, 33, 32, 30, 28, 26, 24, 22, 20, 18,
		16, 14, 13, 12, 10, 8, 6, 4, 3, 2, 1, 1, 0, 0, 0, 0,
	} ;

	w->em_timer = lv_tbl[w->cpu_level] ;
	w->em_timer += rand_tbl[random() & 31] ;
	if( w->em_timer < 0 ) w->em_timer = 0 ;
}

/* the opponent's attack is out, or it is held in its guard */
static int em_atck_out_ck2( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->catch_ng_timer ) return 0 ;
	else return em_atck_out_ck( w ) ;
}

static int em_atck_out_ck( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->routine_0 == 1 ){
		if( em->routine_1 == 1 ){
			if( em->dam_r_no != 6 ) return 0 ;
			return 1 ;
		}
		/* standing, not invincible, its frame able to hit, on the ground */
		else if( em->routine_0 == 1 && em->routine_1 == 0 && em->muteki_timer == +0 && em->cg_adrs->hit_no && em->jump_flag == 0 ) return 1 ;
	}
	return 0 ;
}

/* the special move set started by the character's own routine, if it can */
static int sp_atck_set( PLAYER_WORK *w )
{
	return cpu_sp_atck_tbl[w->pl_type]( w ) ;
}

/* an attack's word: its stick and buttons, and its special move or its kind */
static void cpu_atck_set( PLAYER_WORK *w, Uint16 atck )
{
	w->atck_sw = atck & 15 ;
	w->em_dir = ( atck & 8 ) ? 1 : 0 ;
	if( atck & 0x1800 ){
		atck >>= 4 ;
		w->pl_sp_kind = atck & 63 ;
		atck >>= 6 ;
	} else {
		w->em_atck_kind = atck & 0xf0 ;
		atck >>= 8 ;
		w->atck_type = atck & 3 ;
		atck >>= 2 ;
	}
	w->atck_pk = atck & 1 ;
	atck >>= 3 ;
	w->atck_level = atck & 7 ;
}

/* a command's words passed over */
static void skip_args_6( PLAYER_WORK *w )
{
	cpu_skip( 6 ) ;
}

static void skip_args_4( PLAYER_WORK *w )
{
	cpu_skip( 4 ) ;
}

static void skip_args_2( PLAYER_WORK *w )
{
	cpu_skip( 2 ) ;
}

static void skip_args_0( PLAYER_WORK *w )
{
}

/*==============================================================*/
/*	As it gets up: its script goes on, starts again, or either	*/
/*	by chance													*/
/*==============================================================*/
void cpu_recover( PLAYER_WORK *w )
{
	static void ( *cpu_recover_tbl[] )( PLAYER_WORK *w ) = {
		recover_go_on, recover_restart, recover_random,
	} ;

	if( w->em_recover >= 3 ) w->em_recover = 1 ;
	cpu_recover_tbl[w->em_recover]( w ) ;
}

/* the chances out of 32 by the level of play */
Sint32 cpu_jump_rate[32] = {
	0xf, 0xf, 0x1f, 0x3f, 0x7f, 0xff, 0x1ff, 0x3ff, 0x7ff, 0xfff, 0x1fff, 0x3fff, 0x3fff, 0x7fff, 0x7fff, 0xffff,
	0xffff, 0xffff, 0xffff, 0x1ffff, 0x1ffff, 0x1ffff, 0x3ffff, 0xfffff, 0x3fffff, 0xffffff, 0xffffff, 0x1ffffff,
	0x1ffffff, 0x3ffffff, 0x7ffffff, 0xfffffff,
} ;
Sint32 cpu_recover_rate[32] = {
	0xf, 0xf, 0x1f, 0x3f, 0x7f, 0xff, 0x1ff, 0x3ff, 0x7ff, 0xfff, 0x1fff, 0x3fff, 0x3fff, 0x7fff, 0x7fff, 0xffff,
	0xffff, 0xffff, 0xffff, 0x1ffff, 0x1ffff, 0x1ffff, 0x3ffff, 0xfffff, 0x3fffff, 0xffffff, 0xffffff, 0x1ffffff,
	0x1ffffff, 0x3ffffff, 0x7ffffff, 0xfffffff,
} ;
Sint32 cpu_cmd_rate[32] = {
	0x3, 0x7, 0xf, 0x1f, 0x3f, 0x7f, 0xff, 0x3ff, 0xfff, 0x3fff, 0xffff, 0x3ffff, 0xfffff, 0x3fffff, 0x7fffff,
	0xffffff, 0x1ffffff, 0x3ffffff, 0x7ffffff, 0xfffffff, 0x1fffffff, 0x3fffffff, 0x3fffffff, 0x7fffffff,
	0x7fffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff,
} ;

static void recover_go_on( PLAYER_WORK *w )
{
	wait_end( w ) ;
}

static void recover_restart( PLAYER_WORK *w )
{
	w->em_mode = 0 ;
	w->em_if_cnt = 0 ;
	w->em_sel_cnt = 0 ;
	w->em_recover = w->em_recover_old ;
	w->em_mode = 0 ;
	cpu_adrs = w->em_read = w->em_taiki ;
	cpu_read_init() ;
	w->em_r_buff0 = cpu_read( 2 ) ;
	cpu_skip( 2 ) ;
	if( ( w->em_r_buff0 & 0xff00 ) == 0xff00 ){
		cpu_script_0_set( w ) ;
		cpu_jump( w ) ;
	}
}

static void recover_random( PLAYER_WORK *w )
{
	if( cpu_chance_ck( w, cpu_recover_rate ) ) recover_go_on( w ) ;
	else recover_restart( w ) ;
}

/* the special move set, or the super combo if the word asks and the gauge holds one */
static int cpu_special_set( PLAYER_WORK *w )
{
	if( w->em_r_buff2 & 0x1000 ){
		if( pl_gauge_ck( w ) == 0 || sp_atck_set( w ) == 0 ) return 0 ;
		w->em_r_no_2 = 5 ;
		w->routine_2 = 8 ;
	} else {
		if( sp_atck_set( w ) == 0 ) return 0 ;
		w->em_r_no_2 = 4 ;
		w->routine_2 = 7 ;
	}
	w->em_r_no_3 = 0 ;
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_3 = 0 ;
	w->atck_flag = 1 ;
	if( !w->jump_flag ) w->rl_flag = w->rl_waza ;
	w->att_hit_ok = 0 ;
	w->stand_flag = 0 ;
	return 1 ;
}

/*==============================================================*/
/*	The scripts' errors											*/
/*==============================================================*/
void cpu_error_clear( void )
{
	cpu_err_no[0] = 0 ;
	cpu_err_no[1] = 0 ;
}

/* the error kept, and the first script started again */
static void cpu_error( PLAYER_WORK *w, int no )
{
	cpu_err_no[w->pl_index] = no ;
	cpu_script_0_set( w ) ;
	w->em_read = w->em_taiki ;
	cpu_script_start( w ) ;
	cpu_wait( w ) ;
}
