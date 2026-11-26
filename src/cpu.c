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

static int kakuritu_sub( PLAYER_WORK *w, Sint32 *tbl ) ;
static int em_body_atck_ck( PLAYER_WORK *w ) ;
static Sint16 atck_dist_calc( PLAYER_WORK *w, PLAYER_WORK *sw ) ;
static void em_atck_read( PLAYER_WORK *w, Uint16 atck ) ;
static void error_to_taiki( PLAYER_WORK *w, int no ) ;
static void cpu_mode_0( PLAYER_WORK *w ) ;
static void em_atack( PLAYER_WORK *w ) ;
static void cpu_mode_2( PLAYER_WORK *w ) ;
static void cpu_mode_3( PLAYER_WORK *w ) ;
static void taiki_reset( PLAYER_WORK *w ) ;
static void atck_reset( PLAYER_WORK *w ) ;
static void yoke_reset( PLAYER_WORK *w ) ;
static void eye_reset( PLAYER_WORK *w ) ;
static int eye_dist_ck( PLAYER_WORK *w ) ;
static int eye_routine_ck( PLAYER_WORK *w ) ;
static int eye_mekuri_ck( PLAYER_WORK *w ) ;
static Sint16 a0_read( Sint16 size ) ;
static Uint16 *a0_adrs_ret( void ) ;
static void a0_work_calc( Sint16 size ) ;
static void cpu_read_init( void ) ;
static void cpu_script_start( PLAYER_WORK *w ) ;
static void next_read( PLAYER_WORK *w ) ;
static void next_read_sub( PLAYER_WORK *w ) ;
static void next_read0( PLAYER_WORK *w ) ;
static void next_read1( PLAYER_WORK *w ) ;
static void next_read2( PLAYER_WORK *w ) ;
static void em_read0( PLAYER_WORK *w ) ;
static void em_read0_sub( PLAYER_WORK *w ) ;
static void read00( PLAYER_WORK *w ) ;
static void read01( PLAYER_WORK *w ) ;
static void read02( PLAYER_WORK *w ) ;
static void read03( PLAYER_WORK *w ) ;
static void read04( PLAYER_WORK *w ) ;
static void read05( PLAYER_WORK *w ) ;
static void read06( PLAYER_WORK *w ) ;
static void read07( PLAYER_WORK *w ) ;
static void read08( PLAYER_WORK *w ) ;
static void read09( PLAYER_WORK *w ) ;
static void read0a( PLAYER_WORK *w ) ;
static void read0b( PLAYER_WORK *w ) ;
static void read0c( PLAYER_WORK *w ) ;
static void read0d( PLAYER_WORK *w ) ;
static void read0e( PLAYER_WORK *w ) ;
static void read0f( PLAYER_WORK *w ) ;
static void read010( PLAYER_WORK *w ) ;
static void read011( PLAYER_WORK *w ) ;
static void read012( PLAYER_WORK *w ) ;
static void em_read1( PLAYER_WORK *w ) ;
static void read10( PLAYER_WORK *w ) ;
static void read11( PLAYER_WORK *w ) ;
static void read12( PLAYER_WORK *w ) ;
static void read13( PLAYER_WORK *w ) ;
static void read14( PLAYER_WORK *w ) ;
static void read15( PLAYER_WORK *w ) ;
static void read16( PLAYER_WORK *w ) ;
static void read17( PLAYER_WORK *w ) ;
static void read18( PLAYER_WORK *w ) ;
static void read19( PLAYER_WORK *w ) ;
static void read1a( PLAYER_WORK *w ) ;
static void read1b( PLAYER_WORK *w ) ;
static void read1c( PLAYER_WORK *w ) ;
static void em_read2( PLAYER_WORK *w ) ;
static void read20( PLAYER_WORK *w ) ;
static void read22( PLAYER_WORK *w ) ;
static void read23( PLAYER_WORK *w ) ;
static void em_read3( PLAYER_WORK *w ) ;
static void read30( PLAYER_WORK *w ) ;
static void read31( PLAYER_WORK *w ) ;
static void read32( PLAYER_WORK *w ) ;
static void read33( PLAYER_WORK *w ) ;
static void em_read4( PLAYER_WORK *w ) ;
static void em_read5( PLAYER_WORK *w ) ;
static void em_read50( PLAYER_WORK *w ) ;
static void em_read51( PLAYER_WORK *w ) ;
static void em_read6( PLAYER_WORK *w ) ;
static void em_read60( PLAYER_WORK *w ) ;
static void em_read600( PLAYER_WORK *w ) ;
static void em_read601( PLAYER_WORK *w ) ;
static void em_read602( PLAYER_WORK *w ) ;
static void em_read603( PLAYER_WORK *w ) ;
static void em_read604( PLAYER_WORK *w ) ;
static void em_read605( PLAYER_WORK *w ) ;
static void em_read606( PLAYER_WORK *w ) ;
static void em_read607( PLAYER_WORK *w ) ;
static void em_read608( PLAYER_WORK *w ) ;
static void em_read609( PLAYER_WORK *w ) ;
static void em_read60a( PLAYER_WORK *w ) ;
static void em_read60b( PLAYER_WORK *w ) ;
static void em_read60c( PLAYER_WORK *w ) ;
static void em_read60d( PLAYER_WORK *w ) ;
static void em_read60e( PLAYER_WORK *w ) ;
static void em_read60f( PLAYER_WORK *w ) ;
static void em_read610( PLAYER_WORK *w ) ;
static void em_read611( PLAYER_WORK *w ) ;
static void em_read612( PLAYER_WORK *w ) ;
static void em_read613( PLAYER_WORK *w ) ;
static void em_read614( PLAYER_WORK *w ) ;
static void em_read615( PLAYER_WORK *w ) ;
static void em_read616( PLAYER_WORK *w ) ;
static void em_read617( PLAYER_WORK *w ) ;
static void em_read618( PLAYER_WORK *w ) ;
static void em_read619( PLAYER_WORK *w ) ;
static void em_read61a( PLAYER_WORK *w ) ;
static void em_read61b( PLAYER_WORK *w ) ;
static void em_read61c( PLAYER_WORK *w ) ;
static void em_read61d( PLAYER_WORK *w ) ;
static void em_read61e( PLAYER_WORK *w ) ;
static void em_read626( PLAYER_WORK *w ) ;
static void em_read627( PLAYER_WORK *w ) ;
static void em_read628( PLAYER_WORK *w ) ;
static void em_read629( PLAYER_WORK *w ) ;
static void em_read62a( PLAYER_WORK *w ) ;
static void em_read62b( PLAYER_WORK *w ) ;
static void cmd_else( PLAYER_WORK *w ) ;
static void em_read62( PLAYER_WORK *w ) ;
static void if_read_sub( PLAYER_WORK *w ) ;
static void if_read0( PLAYER_WORK *w ) ;
static void if_read1( PLAYER_WORK *w ) ;
static void if_read2( PLAYER_WORK *w ) ;
static void if_read3( PLAYER_WORK *w ) ;
static void if_read6( PLAYER_WORK *w ) ;
static void if_read60( PLAYER_WORK *w ) ;
static void if_read61( PLAYER_WORK *w ) ;
static void if_read62( PLAYER_WORK *w ) ;
static void if_read7( PLAYER_WORK *w ) ;
static void if_read9( PLAYER_WORK *w ) ;
static void if_reada( PLAYER_WORK *w ) ;
static void if_reada0( PLAYER_WORK *w ) ;
static void if_reada2( PLAYER_WORK *w ) ;
static void if_readc( PLAYER_WORK *w ) ;
static void em_read7( PLAYER_WORK *w ) ;
static void em_read70( PLAYER_WORK *w ) ;
static void em_read71( PLAYER_WORK *w ) ;
static void em_read8( PLAYER_WORK *w ) ;
static void em_read9( PLAYER_WORK *w ) ;
static void em_read90( PLAYER_WORK *w ) ;
static void em_read91( PLAYER_WORK *w ) ;
static void em_read92( PLAYER_WORK *w ) ;
static void em_read93( PLAYER_WORK *w ) ;
static void em_reada( PLAYER_WORK *w ) ;
static void em_reada1( PLAYER_WORK *w ) ;
static void cmd_case( PLAYER_WORK *w ) ;
static void em_reada00( PLAYER_WORK *w ) ;
static void em_reada01( PLAYER_WORK *w ) ;
static void em_reada02( PLAYER_WORK *w ) ;
static void em_reada03( PLAYER_WORK *w ) ;
static void em_reada04( PLAYER_WORK *w ) ;
static void em_reada05( PLAYER_WORK *w ) ;
static void em_reada06( PLAYER_WORK *w ) ;
static void em_reada07( PLAYER_WORK *w ) ;
static void em_reada08( PLAYER_WORK *w ) ;
static void em_reada09( PLAYER_WORK *w ) ;
static void em_reada0a( PLAYER_WORK *w ) ;
static void em_reada0b( PLAYER_WORK *w ) ;
static void em_reada0c( PLAYER_WORK *w ) ;
static void em_reada0d( PLAYER_WORK *w ) ;
static void em_reada0e( PLAYER_WORK *w ) ;
static void em_reada0f( PLAYER_WORK *w ) ;
static void em_reada10( PLAYER_WORK *w ) ;
static void em_reada11( PLAYER_WORK *w ) ;
static void em_reada12( PLAYER_WORK *w ) ;
static void em_reada13( PLAYER_WORK *w ) ;
static void em_reada14( PLAYER_WORK *w ) ;
static void em_reada15( PLAYER_WORK *w ) ;
static void em_reada16( PLAYER_WORK *w ) ;
static void em_reada17( PLAYER_WORK *w ) ;
static void em_reada18( PLAYER_WORK *w ) ;
static void em_reada19( PLAYER_WORK *w ) ;
static void em_reada1a( PLAYER_WORK *w ) ;
static void em_reada1b( PLAYER_WORK *w ) ;
static void em_reada1c( PLAYER_WORK *w ) ;
static void em_reada1d( PLAYER_WORK *w ) ;
static void em_reada1e( PLAYER_WORK *w ) ;
static void em_reada2( PLAYER_WORK *w ) ;
static void cmd_sel_break( PLAYER_WORK *w ) ;
static void em_reada4( PLAYER_WORK *w ) ;
static void em_readb( PLAYER_WORK *w ) ;
static void em_readc( PLAYER_WORK *w ) ;
static void sw_case_seek( PLAYER_WORK *w ) ;
static void sw_end_seek( PLAYER_WORK *w ) ;
static void sw_read_sub( PLAYER_WORK *w ) ;
static void sw_read0( PLAYER_WORK *w ) ;
static void sw_read1( PLAYER_WORK *w ) ;
static void sw_read2( PLAYER_WORK *w ) ;
static void sw_read3( PLAYER_WORK *w ) ;
static void sw_read6( PLAYER_WORK *w ) ;
static void sw_read7( PLAYER_WORK *w ) ;
static void sw_read9( PLAYER_WORK *w ) ;
static void sw_reada( PLAYER_WORK *w ) ;
static void es_read_sub( PLAYER_WORK *w ) ;
static void es_read0( PLAYER_WORK *w ) ;
static void es_read1( PLAYER_WORK *w ) ;
static void es_read2( PLAYER_WORK *w ) ;
static void es_read3( PLAYER_WORK *w ) ;
static void es_read6( PLAYER_WORK *w ) ;
static void es_read7( PLAYER_WORK *w ) ;
static void es_read9( PLAYER_WORK *w ) ;
static void es_reada( PLAYER_WORK *w ) ;
static void cpu_wait( PLAYER_WORK *w ) ;
static void move_wait( PLAYER_WORK *w ) ;
static void em_move00( PLAYER_WORK *w ) ;
static void em_move01( PLAYER_WORK *w ) ;
static void em_move02( PLAYER_WORK *w ) ;
static void em_move03( PLAYER_WORK *w ) ;
static void em_move04( PLAYER_WORK *w ) ;
static void em_move05( PLAYER_WORK *w ) ;
static void em_move06( PLAYER_WORK *w ) ;
static void em_move07( PLAYER_WORK *w ) ;
static void em_move08( PLAYER_WORK *w ) ;
static void em_move09( PLAYER_WORK *w ) ;
static void em_move0a( PLAYER_WORK *w ) ;
static void em_move0b( PLAYER_WORK *w ) ;
static void em_move0c( PLAYER_WORK *w ) ;
static void em_move0d( PLAYER_WORK *w ) ;
static void em_move1( PLAYER_WORK *w ) ;
static int walk_stop_check( PLAYER_WORK *w ) ;
static void em_move10( PLAYER_WORK *w ) ;
static void em_move11( PLAYER_WORK *w ) ;
static void em_move12( PLAYER_WORK *w ) ;
static void em_move13( PLAYER_WORK *w ) ;
static void em_move15( PLAYER_WORK *w ) ;
static void em_move16( PLAYER_WORK *w ) ;
static void em_move17( PLAYER_WORK *w ) ;
static void em_move18( PLAYER_WORK *w ) ;
static void em_move19( PLAYER_WORK *w ) ;
static void em_move1a( PLAYER_WORK *w ) ;
static void em_move2( PLAYER_WORK *w ) ;
static void em_move3( PLAYER_WORK *w ) ;
static void em_move30( PLAYER_WORK *w ) ;
static void em_move31( PLAYER_WORK *w ) ;
static void em_move32( PLAYER_WORK *w ) ;
static void max_end( PLAYER_WORK *w ) ;
static void special_wait( PLAYER_WORK *w ) ;
static void super_wait( PLAYER_WORK *w ) ;
static void em_move6( PLAYER_WORK *w ) ;
static void em_move7( PLAYER_WORK *w ) ;
static int em_supercom_ck( PLAYER_WORK *w ) ;
static void em_move_exit( PLAYER_WORK *w ) ;
static int em_yoke_ck( PLAYER_WORK *w ) ;
static void em_yoke_set( PLAYER_WORK *w ) ;
static void hansya_set( PLAYER_WORK *w ) ;
static int em_catch_ck2( PLAYER_WORK *w ) ;
static int em_catch_ck( PLAYER_WORK *w ) ;
static int em_special_ck( PLAYER_WORK *w ) ;
static void param3_read( PLAYER_WORK *w ) ;
static void param2_read( PLAYER_WORK *w ) ;
static void param1_read( PLAYER_WORK *w ) ;
static void no_read( PLAYER_WORK *w ) ;
static void recover_go_on( PLAYER_WORK *w ) ;
static void em_reset1( PLAYER_WORK *w ) ;
static void em_reset2( PLAYER_WORK *w ) ;
static int em_special_set( PLAYER_WORK *w ) ;

/* the conditions of an if, by their number */
static void ( *cpu_if_tbl[] )( PLAYER_WORK *w ) = {
	em_read600, em_read601, em_read602, em_read603, em_read604, em_read605, em_read606, em_read607,
	em_read608, em_read609, em_read60a, em_read60b, em_read60c, em_read60d, em_read60e, em_read60f,
	em_read610, em_read611, em_read612, em_read613, em_read614, em_read615, em_read616, em_read617,
	em_read618, em_read619, em_read61a, em_read61b, em_read61c, em_read61d, em_read61e, cmd_else,
	cmd_else, cmd_else, cmd_else, cmd_else, cmd_else, em_read61e, em_read626, em_read627,
	em_read628, em_read629, em_read62a, em_read62b,
} ;

/* and the words each reads, passed over */
static void ( *cpu_if_skip_tbl[] )( PLAYER_WORK *w ) = {
	param1_read, param1_read, no_read, param1_read, no_read, no_read, no_read, no_read,
	param1_read, param1_read, no_read, no_read, no_read, no_read, no_read, param1_read,
	param1_read, no_read, param1_read, no_read, no_read, no_read, param1_read, param1_read,
	no_read, no_read, param1_read, no_read, param1_read, param1_read, no_read, no_read,
	no_read, no_read, no_read, no_read, no_read, no_read, no_read, no_read,
	param1_read, param1_read, no_read, no_read,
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
		if( em_special_set( w ) == 0 ) goto fail ;
		return 1 ;
	}
	else {
		switch( w->em_r_buff4 & 3 ){
		case 0 :
		case 1 :
			if( w->em_dist > w->em_r_buff6 ) break ;
			pl_jatck_set( w ) ;
			return 1 ;
			break ;
		case 2 :
			if( w->em_timer != 0 ){
				w->em_timer -- ;
				break ;
			}
			else {
				pl_jatck_set( w ) ;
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
					pl_jatck_set( w ) ;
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
void enemy_read( PLAYER_WORK *w )
{
	static void ( *cpu_mode_tbl[] )( PLAYER_WORK *w ) = { cpu_mode_0, em_atack, cpu_mode_2, cpu_mode_3 } ;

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
		taiki_reset( w ) ;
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
static void taiki_reset( PLAYER_WORK *w )
{
	Uint8 *top ;

	w->em_sc_no = 0 ;
	w->em_answer_stop = 0 ;
	top = w->pl_adrs->cpu_taiki_adrs ;
	cpu_adrs = ( Uint16 * )( w->pl_adrs->cpu_taiki_adrs + ( ( Sint32 * )top )[w->em_rank] ) ;
	cpu_read_init() ;
	w->em_recover = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	w->em_r_top = w->em_taiki = a0_adrs_ret() ;
	w->em_if_cnt = 0 ;
	w->em_sel_cnt = 0 ;
}

/*==============================================================*/
static void em_atack( PLAYER_WORK *w )
{
	switch( w->em_r_no_0 ){
	case 0 :
		w->em_r_no_0 ++ ;
		atck_reset( w ) ;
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
static void atck_reset( PLAYER_WORK *w )
{
	Uint8 *top ;
	Sint32 *ofs ;

	w->em_answer_stop = 0 ;
	top = w->pl_adrs->cpu_atck_adrs ;
	if( w->pl_type == PL_GEESE ) top = w->pl_adrs->cpu_atck2_adrs ;
	top = w->pl_adrs->cpu_atck_adrs + ( ( Sint32 * )top )[w->em_rank] ;
	w->em_sc_no = top[( Rnd() & 31 ) + w->em_pick_top] ;
	ofs = ( ( CPU_PICK * )top )->ofs ;
	cpu_adrs = ( Uint16 * )( w->pl_adrs->cpu_atck_adrs + ofs[w->em_sc_no] ) ;
	cpu_read_init() ;
	w->em_recover = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	w->em_atck = a0_adrs_ret() ;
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
		yoke_reset( w ) ;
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
static void yoke_reset( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	Uint8 *top ;
	Sint32 *ofs ;

	w->em_answer_stop = 0 ;
	top = w->pl_adrs->cpu_yoke_adrs ;
	top = w->pl_adrs->cpu_yoke_adrs + ( ( Sint32 * )top )[em->frame_act->yoke_no] ;
	w->em_sc_no = top[( Rnd() & 31 ) + w->em_pick_top] ;
	ofs = ( ( CPU_PICK * )top )->ofs ;
	cpu_adrs = ( Uint16 * )( w->pl_adrs->cpu_yoke_adrs + ofs[w->em_sc_no] ) ;
	cpu_read_init() ;
	w->em_recover = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	w->em_yoke = a0_adrs_ret() ;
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
		eye_reset( w ) ;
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
static void eye_reset( PLAYER_WORK *w )
{
	Uint8 *top ;

	w->em_answer_stop = 0 ;
	top = w->pl_adrs->cpu_answer_adrs ;
	w->em_sc_no = w->em_answer_no ;
	cpu_adrs = ( Uint16 * )( w->pl_adrs->cpu_answer_adrs + ( ( Sint32 * )top )[w->em_sc_no] ) ;
	cpu_read_init() ;
	w->em_recover = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	w->em_eye = a0_adrs_ret() ;
	w->em_if_cnt = 0 ;
	w->em_sel_cnt = 0 ;
}

/*==============================================================*/
/*	An answer to the opponent, of those its em_answer_flag allows		*/
/*==============================================================*/
int em_eye_ck( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->em_answer_flag == 0 || w->em_mode == 3 ) return 0 ;
	if( w->em_answer_flag & 1 && eye_dist_ck( w ) ){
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
	if( w->em_answer_flag & 4 && w->em_dist < 96 && eye_mekuri_ck( w ) ){
		w->em_answer_no = 2 ;
		return 1 ;
	}
	if( w->em_answer_flag & 8 && eye_routine_ck( w ) && em->routine_0 == 1 && em->routine_1 == 1 && em->dam_r_no == 6 ){
		w->em_answer_no = 3 ;
		return 1 ;
	}
	return 0 ;
}

/*==============================================================*/
/*	Close to the opponent's attack on the floor					*/
/*==============================================================*/
static int eye_dist_ck( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( eye_routine_ck( w ) == 0 ) return 0 ;
	if( w->em_dist >= 48 ) return 0 ;
	if( em->atck_flag == 0 ) return 0 ;
	if( em->routine_0 == 1 && em->routine_1 == 0 && em->cg_adrs->hit_no ) return 1 ;
	return 0 ;
}

/*==============================================================*/
/*	Free to act: standing, walking or crouching					*/
/*==============================================================*/
static int eye_routine_ck( PLAYER_WORK *w )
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
static int eye_mekuri_ck( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( eye_routine_ck( w ) == 0 ) return 0 ;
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
void em_eye_set( PLAYER_WORK *w )
{
	w->em_mode = 3 ;
	w->em_r_no_0 = 0 ;
	w->em_r_no_1 = 0 ;
	w->em_r_no_2 = 0 ;
	w->em_r_no_3 = 0 ;
	enemy_read( w ) ;
}

/*==============================================================*/
/*	A byte or a word of the script, without moving on			*/
/*==============================================================*/
static Sint16 a0_read( Sint16 size )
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
static Uint16 *a0_adrs_ret( void )
{
	return &cpu_adrs[cpu_idx] ;
}

/*==============================================================*/
static void a0_work_calc( Sint16 size )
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
	w->em_r_buff0 = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	if( ( w->em_r_buff0 & 0xff00 ) == 0xff00 ) next_read_sub( w ) ;
	em_read_sub( w ) ;
	cpu_adrs = a0_adrs_ret() ;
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
static void next_read( PLAYER_WORK *w )
{
	w->em_r_buff0 = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	w->em_read = a0_adrs_ret() ;
	if( ( w->em_r_buff0 & 0xff00 ) == 0xff00 ) next_read_sub( w ) ;
	em_read_sub( w ) ;
}

/*==============================================================*/
/*	A jump to another script									*/
/*==============================================================*/
static void next_read_sub( PLAYER_WORK *w )
{
	static void ( *cpu_jump_tbl[] )( PLAYER_WORK *w ) = { next_read0, next_read1, next_read2 } ;

	cpu_jump_tbl[( Uint8 )w->em_r_buff0]( w ) ;
}

/*==============================================================*/
/*	To a script of the second set								*/
/*==============================================================*/
static void next_read0( PLAYER_WORK *w )
{
	if( w->em_mode == 0 ) taiki_reset( w ) ;
	w->em_mode = 1 ;
	atck_reset( w ) ;
	cpu_adrs = w->em_read = w->em_atck ;
	cpu_read_init() ;
	w->em_r_buff0 = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
}

/*==============================================================*/
/*	Back to the first											*/
/*==============================================================*/
static void next_read1( PLAYER_WORK *w )
{
	if( w->em_mode == 0 ){
		w->em_mode = 0 ;
		taiki_reset( w ) ;
		cpu_adrs = w->em_read = w->em_taiki ;
		cpu_read_init() ;
		w->em_r_buff0 = a0_read( 2 ) ;
		a0_work_calc( 2 ) ;
		if( ( w->em_r_buff0 & 0xff00 ) == 0xff00 ) next_read_sub( w ) ;
	} else {
		w->em_mode = 0 ;
		w->em_recover = w->em_recover_old ;
		cpu_adrs = w->em_read = w->em_taiki ;
		cpu_read_init() ;
		w->em_r_buff0 = a0_read( 2 ) ;
		a0_work_calc( 2 ) ;
		if( ( w->em_r_buff0 & 0xff00 ) == 0xff00 ){
			taiki_reset( w ) ;
			next_read_sub( w ) ;
		}
	}
}

/*==============================================================*/
/*	To the second set, or back to the first, by chance			*/
/*==============================================================*/
static void next_read2( PLAYER_WORK *w )
{
	if( kakuritu_sub( w, cpu_jump_rate ) ) next_read1( w ) ;
	else next_read0( w ) ;
}

/****************************************************************/
/*			A command run, by its group							*/
/****************************************************************/
void em_read_sub( PLAYER_WORK *w )
{
	static void ( *cpu_cmd_tbl[] )( PLAYER_WORK *w ) = {
		em_read0, em_read1, em_read2, em_read3, em_read4, em_read5, em_read6, em_read7, em_read8, em_read9, em_reada, em_readb, em_readc,
	} ;
	Uint16 no ;

	no = w->em_r_buff0 >> 8 ;
	if( no >= 13 ){
		error_to_taiki( w, 1 ) ;
		cpu_err_cmd[w->pl_index] = no ;
	} else {
		cpu_cmd_tbl[no]( w ) ;
	}
}

/*==============================================================*/
/*	Group 0: the waits											*/
/*==============================================================*/
static void em_read0( PLAYER_WORK *w )
{
	static void ( *cmd_00_tbl[] )( PLAYER_WORK *w ) = {
		read00, read01, read02, read03, read04,
		read05, read06, read07, read08, read09,
		read0a, read0b, read0c, read0d, read0e,
		read0f, read010, read011, read012,
	} ;
	Uint16 no ;

	no = ( Uint8 )w->em_r_buff0 ;
	if( no >= 19 ){
		error_to_taiki( w, 2 ) ;
		cpu_err_cmd[w->pl_index] = no ;
	} else {
		cmd_00_tbl[no]( w ) ;
	}
}

/*==============================================================*/
/*	Back to standing, if it is not already						*/
/*==============================================================*/
static void em_read0_sub( PLAYER_WORK *w )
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
static void read00( PLAYER_WORK *w )
{
	w->em_r_no_2 = 0 ;
	w->em_r_no_3 = 0 ;
	w->em_timer = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	em_read0_sub( w ) ;
}

/*==============================================================*/
/*	01: standing up, unless it already stands					*/
/*==============================================================*/
static void read01( PLAYER_WORK *w )
{
	if( w->stand_flag ){
		next_read( w ) ;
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
static void read02( PLAYER_WORK *w )
{
	if( w->stand_flag == 0 ){
		next_read( w ) ;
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
static void read03( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->jump_flag != 1 ) next_read( w ) ;
	else {
		w->em_r_no_2 = 0 ;
		w->em_r_no_3 = 3 ;
		em_read0_sub( w ) ;
	}
}

/*==============================================================*/
/*	04: while the opponent is higher than the height read		*/
/*==============================================================*/
static void read04( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	Float y ;

	w->em_r_buff2 = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	if( em->jump_flag != 1 ){
		next_read( w ) ;
		return ;
	}
	y = ( float )w->em_r_buff2 ;	/* the height asked for, over the opponent's ground */
	y += em->ground_y ;
	if( y >= em->xyz.y.w.h && em->rate_y < 0 ) next_read( w ) ;
	else {
		w->em_r_no_2 = 0 ;
		w->em_r_no_3 = 4 ;
		em_read0_sub( w ) ;
	}
}

/*==============================================================*/
/*	05: the opponent's coming attack, copied					*/
/*==============================================================*/
static void read05( PLAYER_WORK *w )
{
	if( auto_atck_set( w ) == 0 ) next_read( w ) ;
	else {
		w->em_r_no_2 = 3 ;
		w->em_r_no_3 = 0 ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 5 ;
		w->routine_3 = 0 ;
		cancel_time_set( w ) ;
		w->atck_flag = 1 ;
		w->em_req_flag = 0 ;
		w->rl_flag = w->rl_waza ;
	}
}

/*==============================================================*/
/*	06: frames waited for the opponent's attack, copied when it	*/
/*	comes														*/
/*==============================================================*/
static void read06( PLAYER_WORK *w )
{
	w->em_r_no_2 = 0 ;
	w->em_r_no_3 = 6 ;
	em_read0_sub( w ) ;
	w->em_timer = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	if( auto_atck_set( w ) ){
		w->em_r_no_2 = 3 ;
		w->em_r_no_3 = 0 ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 5 ;
		w->routine_3 = 0 ;
		cancel_time_set( w ) ;
		w->atck_flag = 1 ;
		w->em_req_flag = 0 ;
		w->rl_flag = w->rl_waza ;
	}
}

/*==============================================================*/
/*	07: while the opponent's shot is farther than the distance	*/
/*	read														*/
/*==============================================================*/
static void read07( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	PLAYER_WORK *sw = em->shot_w ;

	w->em_r_buff2 = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	if( em->shot_out_cnt && sw && sw->routine_0 == 1 && atck_dist_calc( w, sw ) > w->em_r_buff2 ){
		w->em_r_no_2 = 0 ;
		w->em_r_no_3 = 7 ;
		em_read0_sub( w ) ;
		return ;
	}
	next_read( w ) ;
}

/*==============================================================*/
/*	08: the count, in an answer or a script picked			*/
/*==============================================================*/
static void read08( PLAYER_WORK *w )
{
	if( w->em_mode ){
		hansya_set( w ) ;
		if( w->em_timer <= 0 ) next_read( w ) ;
		else {
			w->em_r_no_2 = 0 ;
			w->em_r_no_3 = 8 ;
			em_read0_sub( w ) ;
		}
	} else read0b( w ) ;
}

/*==============================================================*/
/*	09: while its own shot is out								*/
/*==============================================================*/
static void read09( PLAYER_WORK *w )
{
	if( !w->shot_out_cnt || !w->shot_w ) next_read( w ) ;
	else {
		w->em_r_no_2 = 0 ;
		w->em_r_no_3 = 9 ;
		em_read0_sub( w ) ;
	}
}

/*==============================================================*/
/*	10: while it guards											*/
/*==============================================================*/
static void read0a( PLAYER_WORK *w )
{
	if( em_catch_ck( w ) ) next_read( w ) ;
	else {
		w->em_r_no_2 = 0 ;
		w->em_r_no_3 = 10 ;
		em_read0_sub( w ) ;
	}
}

/*==============================================================*/
/*	11: the count set by the script								*/
/*==============================================================*/
static void read0b( PLAYER_WORK *w )
{
	hansya_set( w ) ;
	if( w->em_timer <= 0 ){
		next_read( w ) ;
		return ;
	}
	w->em_r_no_2 = 0 ;
	w->em_r_no_3 = 0 ;
	em_read0_sub( w ) ;
}

/*==============================================================*/
/*	12: a frame													*/
/*==============================================================*/
static void read0c( PLAYER_WORK *w )
{
	w->em_timer = 1 ;
	w->em_r_no_2 = 0 ;
	w->em_r_no_3 = 8 ;
	em_read0_sub( w ) ;
}

/*==============================================================*/
/*	13: the frames read											*/
/*==============================================================*/
static void read0d( PLAYER_WORK *w )
{
	w->em_timer = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	w->em_r_no_2 = 0 ;
	w->em_r_no_3 = 8 ;
	em_read0_sub( w ) ;
}

/*==============================================================*/
/*	14: until the opponent is nearer than the distance read		*/
/*==============================================================*/
static void read0e( PLAYER_WORK *w )
{
	w->em_r_buff2 = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	w->em_timer = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	if( w->em_r_buff2 >= w->em_dist ) next_read( w ) ;
	else {
		w->em_r_no_2 = 0 ;
		w->em_r_no_3 = 11 ;
		em_read0_sub( w ) ;
	}
}

/*==============================================================*/
/*	15: until it is farther										*/
/*==============================================================*/
static void read0f( PLAYER_WORK *w )
{
	w->em_r_buff2 = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	w->em_timer = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	if( w->em_r_buff2 < w->em_dist ) next_read( w ) ;
	else {
		w->em_r_no_2 = 0 ;
		w->em_r_no_3 = 12 ;
		em_read0_sub( w ) ;
	}
}

/*==============================================================*/
/*	16: until the opponent is free								*/
/*==============================================================*/
static void read010( PLAYER_WORK *w )
{
	if( em_catch_ck2( w ) ){
		next_read( w ) ;
		return ;
	}
	w->em_r_no_2 = 0 ;
	w->em_r_no_3 = 13 ;
	em_read0_sub( w ) ;
}

/*==============================================================*/
/*	17: an attack by the opponent's distance and height			*/
/*==============================================================*/
static void read011( PLAYER_WORK *w )
{
	if( pl0f_auto_atck( w ) == 0 ){
		next_read( w ) ;
		return ;
	}
	w->em_r_no_2 = 3 ;
	w->em_r_no_3 = 0 ;
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 5 ;
	w->routine_3 = 0 ;
	cancel_time_set( w ) ;
	w->atck_flag = 1 ;
	w->em_req_flag = 0 ;
	w->rl_flag = w->rl_waza ;
}

/*==============================================================*/
/*	18: until its attack's step lets it go						*/
/*==============================================================*/
static void read012( PLAYER_WORK *w )
{
	w->att_hit_ok = 0 ;
	w->em_r_no_2 = 0 ;
	w->em_r_no_3 = 5 ;
	em_read0_sub( w ) ;
}

/*==============================================================*/
/*	Group 1: the walks, dashes, runs and rolls					*/
/*==============================================================*/
static void em_read1( PLAYER_WORK *w )
{
	static void ( *cmd_01_tbl[] )( PLAYER_WORK *w ) = {
		read10, read11, read12, read13, read14,
		read15, read16, read17, read18, read19,
		read1a, read1b, read1c,
	} ;
	Uint16 no ;

	no = ( Uint8 )w->em_r_buff0 ;
	if( no >= 13 ){
		error_to_taiki( w, 3 ) ;
		cpu_err_cmd[w->pl_index] = no ;
	} else {
		cmd_01_tbl[no]( w ) ;
	}
}

/*==============================================================*/
/*	00: walking in to the distance read							*/
/*==============================================================*/
static void read10( PLAYER_WORK *w )
{
	w->em_r_buff2 = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	if( w->em_r_buff2 >= w->em_dist ){
		next_read( w ) ;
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
static void read11( PLAYER_WORK *w )
{
	w->em_r_buff2 = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	if( w->em_r_buff2 < w->em_dist ){
		next_read( w ) ;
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
static void read12( PLAYER_WORK *w )
{
	Sint16 dist ;

	w->em_r_buff2 = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	dist = w->em_r_buff2 ;
	dist -= w->em_dist ;
	if( dist < 0 ) dist = -dist ;
	dist += 3 ;
	if( dist < 6 ) next_read( w ) ;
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
static void read13( PLAYER_WORK *w )
{
	w->em_timer = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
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
static void read14( PLAYER_WORK *w )
{
	w->em_timer = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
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
static void read15( PLAYER_WORK *w )
{
	w->em_r_buff2 = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	w->em_timer = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	if( w->em_r_buff2 >= w->em_dist ){
		next_read( w ) ;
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
static void read16( PLAYER_WORK *w )
{
	w->em_r_buff2 = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	w->em_timer = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	if( w->em_r_buff2 < w->em_dist ){
		next_read( w ) ;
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
static void read17( PLAYER_WORK *w )
{
	Sint16 dist ;

	w->em_r_buff2 = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	w->em_timer = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	dist = w->em_r_buff2 ;
	dist -= w->em_dist ;
	if( dist < 0 ) dist = -dist ;
	dist += 3 ;
	if( dist < 6 ) next_read( w ) ;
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
static void read18( PLAYER_WORK *w )
{
	if( w->roll_type != 0 ){
		w->em_r_no_2 = 1 ;
		w->em_r_no_3 = 8 ;
		pl_escape_set( w ) ;
		return ;
	}
	next_read( w ) ;
}

/*==============================================================*/
/*	09: a dash forward, in the grooves that step				*/
/*==============================================================*/
static void read19( PLAYER_WORK *w )
{
	if( w->dash_type == 1 ){
		w->em_r_no_2 = 1 ;
		w->em_r_no_3 = 8 ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 9 ;
		w->routine_3 = 0 ;
		w->stand_flag = 0 ;
		ef_smoke_dash_set( w, w->rl_flag ) ;
		w->dir = 1 ;
		pl_char_set( w, 0, 32 ) ;
		w->em_dir = 1 ;
		return ;
	}
	next_read( w ) ;
}

/*==============================================================*/
/*	10: a dash back												*/
/*==============================================================*/
static void read1a( PLAYER_WORK *w )
{
	if( w->dash_type ){
		w->em_r_no_2 = 1 ;
		w->em_r_no_3 = 8 ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 9 ;
		w->routine_3 = 0 ;
		w->stand_flag = 0 ;
		ef_smoke_dash_set( w, w->rl_flag ) ;
		w->dir = -1 ;
		pl_char_set( w, 0, 33 ) ;
		w->em_dir = -1 ;
	} else next_read( w ) ;
}

/*==============================================================*/
/*	11: a run for the frames read, in the grooves that run		*/
/*==============================================================*/
static void read1b( PLAYER_WORK *w )
{
	if( w->dash_type == -1 ){
		w->em_timer = a0_read( 2 ) ;
		a0_work_calc( 2 ) ;
		w->em_r_no_2 = 1 ;
		w->em_r_no_3 = 9 ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 16 ;
		w->routine_3 = 0 ;
		w->stand_flag = 0 ;
		ef_smoke_dash_set( w, w->rl_flag ) ;
		w->dir = 1 ;
		w->em_dir = 1 ;
		pl_char_set( w, 0, 37 ) ;
		w->atck_sw = KEY_FORWARD ;
		return ;
	}
	a0_work_calc( 2 ) ;
	next_read( w ) ;
}

/*==============================================================*/
/*	12: a run in to the distance read							*/
/*==============================================================*/
static void read1c( PLAYER_WORK *w )
{
	if( w->dash_type == -1 ){
		w->em_r_buff2 = a0_read( 2 ) ;
		a0_work_calc( 2 ) ;
		if( w->em_r_buff2 < w->em_dist ){
			w->em_r_no_2 = 1 ;
			w->em_r_no_3 = 10 ;
			w->routine_0 = 1 ;
			w->routine_1 = 0 ;
			w->routine_2 = 16 ;
			w->routine_3 = 0 ;
			ef_smoke_dash_set( w, w->rl_flag ) ;
			w->dir = 1 ;
			w->em_dir = 1 ;
			pl_char_set( w, 0, 37 ) ;
			w->atck_sw = KEY_FORWARD ;
			return ;
		}
	} else a0_work_calc( 2 ) ;
	next_read( w ) ;
}

/*==============================================================*/
/*	Group 2: the jumps											*/
/*==============================================================*/
static void em_read2( PLAYER_WORK *w )
{
	static void ( *cmd_02_tbl[] )( PLAYER_WORK *w ) = {
		read20, read20, read22, read23,
	} ;
	Uint16 no ;

	no = ( Uint8 )w->em_r_buff0 ;
	if( no >= 4 ){
		error_to_taiki( w, 4 ) ;
		cpu_err_cmd[w->pl_index] = no ;
	} else {
		cmd_02_tbl[no]( w ) ;
	}
}

/*==============================================================*/
/*	00, 01: a jump with the attack read, made as the next word	*/
/*	says														*/
/*==============================================================*/
static void read20( PLAYER_WORK *w )
{
	w->em_r_no_2 = 2 ;
	w->em_r_no_3 = 0 ;
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 3 ;
	if( Rnd() & 3 ) w->routine_3 = 7 ;
	else w->routine_3 = 10 ;
	w->em_r_buff2 = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	w->em_r_buff4 = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	w->em_r_buff6 = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	em_atck_read( w, w->em_r_buff2 ) ;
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
		error_to_taiki( w, 5 ) ;
		break ;
	}
}

/*==============================================================*/
/*	02: none: its words passed over								*/
/*==============================================================*/
static void read22( PLAYER_WORK *w )
{
	a0_work_calc( 2 ) ;
	a0_work_calc( 2 ) ;
	a0_work_calc( 2 ) ;
	w->em_r_buff4 &= 0xff00 ;
	next_read( w ) ;
}

/*==============================================================*/
/*	03: a jump with a throw in the air							*/
/*==============================================================*/
static void read23( PLAYER_WORK *w )
{
	w->em_r_no_2 = 2 ;
	w->em_r_no_3 = 0 ;
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 3 ;
	w->routine_3 = 7 ;
	w->em_atck_kind = 1 ;
	w->em_r_buff2 = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	w->em_r_buff4 = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	w->em_r_buff6 = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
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
		error_to_taiki( w, 6 ) ;
		break ;
	}
}

/*==============================================================*/
/*	Group 3: the attacks										*/
/*==============================================================*/
static void em_read3( PLAYER_WORK *w )
{
	static void ( *cmd_03_tbl[] )( PLAYER_WORK *w ) = {
		read30, read31, read32, read33,
	} ;
	Uint16 no ;

	no = ( Uint8 )w->em_r_buff0 ;
	if( no >= 4 ){
		error_to_taiki( w, 7 ) ;
		cpu_err_cmd[w->pl_index] = no ;
	} else {
		cmd_03_tbl[no]( w ) ;
	}
}

/*==============================================================*/
/*	00: the attack read											*/
/*==============================================================*/
static void read30( PLAYER_WORK *w )
{
	w->em_r_no_2 = 3 ;
	w->em_r_no_3 = 0 ;
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 5 ;
	w->routine_3 = 0 ;
	cancel_time_set( w ) ;
	w->atck_flag = 1 ;
	w->rl_flag = w->rl_waza ;
	w->att_hit_ok = 0 ;
	w->em_r_buff2 = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	em_atck_read( w, w->em_r_buff2 ) ;
}

/*==============================================================*/
/*	01: the same, with the request left for cpu_req_ck			*/
/*==============================================================*/
static void read31( PLAYER_WORK *w )
{
	w->em_r_no_2 = 3 ;
	w->em_r_no_3 = 1 ;
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 5 ;
	w->routine_3 = 0 ;
	cancel_time_set( w ) ;
	w->atck_flag = 1 ;
	w->em_req_flag = 1 ;
	w->rl_flag = w->rl_waza ;
	w->att_hit_ok = 0 ;
	w->em_r_buff2 = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	em_atck_read( w, w->em_r_buff2 ) ;
}

/*==============================================================*/
/*	02: the gauge charged, in the groove that charges			*/
/*==============================================================*/
static void read32( PLAYER_WORK *w )
{
	if( w->groove_type == 3 && !w->max_timer ){
		w->em_r_no_2 = 3 ;
		w->em_r_no_3 = 2 ;
		sp_gauge_up_set( w ) ;
		w->att_hit_ok = 0 ;
		w->em_timer = a0_read( 2 ) ;
		a0_work_calc( 2 ) ;
	} else {
		a0_work_calc( 2 ) ;
		next_read( w ) ;
	}
}

/*==============================================================*/
/*	03: the max mode, in the groove that has it					*/
/*==============================================================*/
static void read33( PLAYER_WORK *w )
{
	a0_work_calc( 2 ) ;
	if( w->groove_type == 4 && !w->max_timer && w->gauge >= 72 && max_start_ok_ck( w ) == 1 ){
		w->em_r_no_2 = 3 ;
		w->em_r_no_3 = 3 ;
		max_start_set( w ) ;
		w->att_hit_ok = 0 ;
		return ;
	}
	next_read( w ) ;
}

/*==============================================================*/
/*	Group 4: the special move read, if the character can		*/
/*==============================================================*/
static void em_read4( PLAYER_WORK *w )
{
	w->em_r_buff2 = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	em_atck_read( w, w->em_r_buff2 ) ;
	if( em_special_ck( w ) == 0 ){
		next_read( w ) ;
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
static void em_read5( PLAYER_WORK *w )
{
	static void ( *cmd_05_tbl[] )( PLAYER_WORK *w ) = {
		em_read50, em_read51,
	} ;
	Uint16 no ;

	no = w->em_r_buff0 & 15 ;
	if( no >= 2 ){
		error_to_taiki( w, 8 ) ;
		cpu_err_cmd[w->pl_index] = no ;
	} else {
		cmd_05_tbl[no]( w ) ;
	}
}

/*==============================================================*/
/*	00: the super combo read, if the character can				*/
/*==============================================================*/
static void em_read50( PLAYER_WORK *w )
{
	w->em_r_buff2 = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	em_atck_read( w, w->em_r_buff2 ) ;
	if( em_special_ck( w ) == 0 ){
		next_read( w ) ;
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
static void em_read51( PLAYER_WORK *w )
{
	w->em_r_buff2 = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	if( w->groove_type == 1 && w->gauge >= 72 && oricom_ok_ck( w ) == 1 ){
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
	next_read( w ) ;
	return ;
}

/*==============================================================*/
/*	Group 6: if, else and its end								*/
/*==============================================================*/
static void em_read6( PLAYER_WORK *w )
{
	static void ( *cmd_06_tbl[] )( PLAYER_WORK *w ) = {
		em_read60, cmd_else, em_read62,
	} ;
	Uint16 no ;

	no = w->em_r_buff0 & 15 ;
	if( no >= 3 ){
		cpu_err_cmd[w->pl_index] = no ;
		error_to_taiki( w, 9 ) ;
	} else {
		cmd_06_tbl[no]( w ) ;
	}
}

/*==============================================================*/
/*	00: the condition read: the commands after it run if it		*/
/*	holds, else those after its else							*/
/*==============================================================*/
static void em_read60( PLAYER_WORK *w )
{
	Uint16 no ;

	w->em_if_cnt++ ;
	w->em_r_buff2 = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	no = ( Uint8 )w->em_r_buff2 ;
	if( no >= 44 ){
		cpu_err_cmd[w->pl_index] = no ;
		error_to_taiki( w, 10 ) ;
	} else {
		cpu_if_tbl[no]( w ) ;
	}
}

/*==============================================================*/
/*	The conditions												*/
/*==============================================================*/
/* 00: the opponent within the distance read */
static void em_read600( PLAYER_WORK *w )
{
	w->em_r_buff4 = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	if( w->em_r_buff4 >= w->em_dist ) next_read( w ) ;
	else cmd_else( w ) ;
}

/* 01: no nearer than it */
static void em_read601( PLAYER_WORK *w )
{
	w->em_r_buff4 = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	if( w->em_r_buff4 <= w->em_dist ) next_read( w ) ;
	else cmd_else( w ) ;
}

/* 02: one time in two */
static void em_read602( PLAYER_WORK *w )
{
	if( Rnd() & 1 ) next_read( w ) ;
	else cmd_else( w ) ;
}

/* 03: the gauge holds the levels read */
static void em_read603( PLAYER_WORK *w )
{
	Sint16 gauge ;

	gauge = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	switch( gauge ){
	case 48 :
	case 96 :
		if( super_ck( w ) ) next_read( w ) ;
		else cmd_else( w ) ;
		break ;
	case 144 :
		if( super3_ck( w ) ) next_read( w ) ;
		else cmd_else( w ) ;
		break ;
	default :
		cmd_else( w ) ;
		break ;
	}
}

/* 04: the opponent in the air */
static void em_read604( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->jump_flag ) next_read( w ) ;
	else cmd_else( w ) ;
}

/* 05 */
static void em_read605( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->stand_flag ) next_read( w ) ;
	else cmd_else( w ) ;
}

/* 06: the opponent down, or thrown */
static void em_read606( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->down_flag || em->jump_flag == -1
	 || ( em->routine_0 == 1 && em->routine_1 == 1 && em->routine_2 == 1 && em->dam_r_no == 4 && em->routine_3 < 3 ) ){
		next_read( w ) ;
	} else cmd_else( w ) ;
}

/* 07: the opponent's shot out */
static void em_read607( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	PLAYER_WORK *sw = em->shot_w ;

	if( em->shot_out_cnt == 0 || sw == 0 || sw->routine_0 != 1 ) cmd_else( w ) ;
	else next_read( w ) ;
}

/* 08: and further than the distance read */
static void em_read608( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	PLAYER_WORK *sw = em->shot_w ;

	w->em_r_buff4 = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	if( em->shot_out_cnt && sw && sw->routine_0 && atck_dist_calc( w, sw ) > w->em_r_buff4 ) next_read( w ) ;
	else cmd_else( w ) ;
}

/* 09: no shot of its further than it */
static void em_read609( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	PLAYER_WORK *sw = em->shot_w ;

	w->em_r_buff4 = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	if( !( em->shot_out_cnt && sw && sw->routine_0 && atck_dist_calc( w, sw ) > w->em_r_buff4 ) ) next_read( w ) ;
	else cmd_else( w ) ;
}

/* 10: the opponent attacking */
static void em_read60a( PLAYER_WORK *w )
{
	if( cpu_em_atck_ck( w ) ) next_read( w ) ;
	else cmd_else( w ) ;
}

/* 11: the opponent jumping back */
static void em_read60b( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->jump_flag != 1 || em->dir != 1 ) cmd_else( w ) ;
	else next_read( w ) ;
}

/* 12: straight up */
static void em_read60c( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->jump_flag != 1 || em->dir ) cmd_else( w ) ;
	else next_read( w ) ;
}

/* 13: forward */
static void em_read60d( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->jump_flag != 1 || em->dir != -1 ) cmd_else( w ) ;
	else next_read( w ) ;
}

/* 14 */
static void em_read60e( PLAYER_WORK *w )
{
	if( em_catch_ck( w ) ) next_read( w ) ;
	else cmd_else( w ) ;
}

/* 15: its level no higher than the one read */
static void em_read60f( PLAYER_WORK *w )
{
	Uint8 level ;

	w->em_r_buff4 = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	level = w->em_r_buff4 & 31 ;
	if( level >= w->cpu_level ) next_read( w ) ;
	else cmd_else( w ) ;
}

/* 16: no lower */
static void em_read610( PLAYER_WORK *w )
{
	Uint8 level ;

	w->em_r_buff4 = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	level = w->em_r_buff4 & 31 ;
	if( level <= w->cpu_level ) next_read( w ) ;
	else cmd_else( w ) ;
}

/* 17: its own shot out */
static void em_read611( PLAYER_WORK *w )
{
	if( w->shot_out_cnt || w->shot_w ) cmd_else( w ) ;
	else next_read( w ) ;
}

/* 18: the opponent's vitality below the one read */
static void em_read612( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	Sint16 life ;

	life = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	if( em->vitality < life ) next_read( w ) ;
	else cmd_else( w ) ;
}

/* 19: below its own */
static void em_read613( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->vitality < w->vitality ) next_read( w ) ;
	else cmd_else( w ) ;
}

/* 20: the opponent rising in a jump */
static void em_read614( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->jump_flag != 1 || em->rate_y < 0 ) cmd_else( w ) ;
	else next_read( w ) ;
}

/* 21: falling */
static void em_read615( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->jump_flag != 1 || em->rate_y >= 0 ) cmd_else( w ) ;
	else next_read( w ) ;
}

/* 22: no higher than the height read */
static void em_read616( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	Sint16 y ;

	y = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	y += em->ground_y ;
	if( em->xyz.y.w.h <= y ) next_read( w ) ;
	else cmd_else( w ) ;
}

/* 23: no lower */
static void em_read617( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	Sint16 y ;

	y = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	y += em->ground_y ;
	if( em->xyz.y.w.h >= y ) next_read( w ) ;
	else cmd_else( w ) ;
}

/* 24, 25: none */
static void em_read618( PLAYER_WORK *w )
{
	cmd_else( w ) ;
}

static void em_read619( PLAYER_WORK *w )
{
	cmd_else( w ) ;
}

/* 26: its vitality below the one read */
static void em_read61a( PLAYER_WORK *w )
{
	Uint16 life ;

	life = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	if( w->vitality < life ) next_read( w ) ;
	else cmd_else( w ) ;
}

/* 27: one time in four */
static void em_read61b( PLAYER_WORK *w )
{
	if( ( Rnd() & 3 ) == 0 ) next_read( w ) ;
	else cmd_else( w ) ;
}

/* 28: the opponent the character read */
static void em_read61c( PLAYER_WORK *w )
{
	Uint8 no ;

	no = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	if( w->em_w->pl_type == no ) next_read( w ) ;
	else cmd_else( w ) ;
}

/* 29: itself */
static void em_read61d( PLAYER_WORK *w )
{
	Uint8 no ;

	no = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	if( w->pl_type == no ) next_read( w ) ;
	else cmd_else( w ) ;
}

/* 30, 37: its attack has hit */
static void em_read61e( PLAYER_WORK *w )
{
	if( w->att_hit_ok ) next_read( w ) ;
	else cmd_else( w ) ;
}

/* 38 */
static void em_read626( PLAYER_WORK *w )
{
	if( w->orig_combo_timer ) next_read( w ) ;
	else cmd_else( w ) ;
}

/* 39: none */
static void em_read627( PLAYER_WORK *w )
{
	cmd_else( w ) ;
}

/* 40: its groove the one read */
static void em_read628( PLAYER_WORK *w )
{
	Uint8 no ;

	no = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	if( w->groove_no == no ) next_read( w ) ;
	else cmd_else( w ) ;
}

/* 41: by the chance read, in 32 */
static void em_read629( PLAYER_WORK *w )
{
	Uint8 chance ;

	chance = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	if( chance >= ( Rnd() & 31 ) ) next_read( w ) ;
	else cmd_else( w ) ;
}

/* 42: its gauge at its max */
static void em_read62a( PLAYER_WORK *w )
{
	if( w->max_timer ) next_read( w ) ;
	else cmd_else( w ) ;
}

/* 43: by the chances in a table */
static void em_read62b( PLAYER_WORK *w )
{
	if( kakuritu_sub( w, cpu_cmd_rate ) ) next_read( w ) ;
	else cmd_else( w ) ;
}

/*==============================================================*/
/*	01: else, and a condition that fails: the commands up to	*/
/*	the else or the end passed over								*/
/*==============================================================*/
static void cmd_else( PLAYER_WORK *w )
{
	cpu_nest = w->em_if_cnt ;
	if_read_sub( w ) ;
	next_read( w ) ;
}

/*==============================================================*/
/*	02: the end of an if										*/
/*==============================================================*/
static void em_read62( PLAYER_WORK *w )
{
	w->em_if_cnt-- ;
	next_read( w ) ;
}

/*==============================================================*/
/*	A command passed over, and those after it to the else or	*/
/*	the end														*/
/*==============================================================*/
static void if_read_sub( PLAYER_WORK *w )
{
	static void ( *skip_tbl[] )( PLAYER_WORK *w ) = {
		if_read0, if_read1, if_read2, if_read3, if_read3, if_read3, if_read6, if_read7,
		if_read7, if_read9, if_reada, if_read3, if_readc,
	} ;
	Uint16 no ;

	no = a0_read( 1 ) ;
	a0_work_calc( 1 ) ;
	if( no >= 13 ){
		cpu_err_cmd[w->pl_index] = no ;
		error_to_taiki( w, 11 ) ;
	} else {
		skip_tbl[no]( w ) ;
	}
}

/* group 0's, by the words each takes */
static void if_read0( PLAYER_WORK *w )
{
	static void ( *skip_00_tbl[] )( PLAYER_WORK *w ) = {
		param1_read, no_read, no_read, no_read, param1_read, no_read,
		param1_read, param1_read, no_read, no_read, no_read, no_read,
		no_read, param1_read, param2_read, param2_read, no_read, no_read,
		no_read,
	} ;
	Uint16 no ;

	no = a0_read( 1 ) ;
	a0_work_calc( 1 ) ;
	if( no >= 19 ){
		cpu_err_cmd[w->pl_index] = no ;
		error_to_taiki( w, 12 ) ;
	} else {
		skip_00_tbl[no]( w ) ;
		if_read_sub( w ) ;
	}
}

/* group 1's */
static void if_read1( PLAYER_WORK *w )
{
	static void ( *skip_01_tbl[] )( PLAYER_WORK *w ) = {
		param1_read, param1_read, param1_read, param1_read, param1_read, param2_read,
		param2_read, param2_read, no_read, no_read, no_read, param1_read,
		param1_read,
	} ;
	Uint16 no ;

	no = a0_read( 1 ) ;
	a0_work_calc( 1 ) ;
	if( no >= 13 ){
		cpu_err_cmd[w->pl_index] = no ;
		error_to_taiki( w, 13 ) ;
	} else {
		skip_01_tbl[no]( w ) ;
		if_read_sub( w ) ;
	}
}

/* group 2's: three words */
static void if_read2( PLAYER_WORK *w )
{
	a0_work_calc( 1 ) ;
	param3_read( w ) ;
	if_read_sub( w ) ;
}

/* groups 3, 4, 5 and 11: a word */
static void if_read3( PLAYER_WORK *w )
{
	a0_work_calc( 1 ) ;
	param1_read( w ) ;
	if_read_sub( w ) ;
}

/* group 6's: an if inside is passed over whole */
static void if_read6( PLAYER_WORK *w )
{
	static void ( *skip_06_tbl[] )( PLAYER_WORK *w ) = {
		if_read60, if_read61, if_read62,
	} ;
	Uint16 no ;

	no = a0_read( 1 ) ;
	a0_work_calc( 1 ) ;
	if( no >= 3 ){
		cpu_err_cmd[w->pl_index] = no ;
		error_to_taiki( w, 14 ) ;
	} else {
		skip_06_tbl[no]( w ) ;
	}
}

static void if_read60( PLAYER_WORK *w )
{
	Uint16 no ;

	w->em_if_cnt++ ;
	no = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	if( no >= 44 ){
		cpu_err_cmd[w->pl_index] = no ;
		error_to_taiki( w, 15 ) ;
	} else {
		cpu_if_skip_tbl[no]( w ) ;
		if_read_sub( w ) ;
	}
}

/* the else of the if passed over stops it */
static void if_read61( PLAYER_WORK *w )
{
	if( w->em_if_cnt != cpu_nest ) if_read_sub( w ) ;
}

/* and its end */
static void if_read62( PLAYER_WORK *w )
{
	w->em_if_cnt-- ;
	cpu_nest_dif = cpu_nest ;
	cpu_nest_dif -= w->em_if_cnt ;
	if( cpu_nest_dif != 1 ) if_read_sub( w ) ;
}

/* groups 7 and 8: no words */
static void if_read7( PLAYER_WORK *w )
{
	a0_work_calc( 1 ) ;
	if_read_sub( w ) ;
}

/* group 9's */
static void if_read9( PLAYER_WORK *w )
{
	static void ( *skip_09_tbl[] )( PLAYER_WORK *w ) = {
		param2_read, param2_read, no_read, no_read,
	} ;
	Uint16 no ;

	no = a0_read( 1 ) ;
	a0_work_calc( 1 ) ;
	if( no >= 4 ){
		cpu_err_cmd[w->pl_index] = no ;
		error_to_taiki( w, 16 ) ;
	} else {
		skip_09_tbl[no]( w ) ;
		if_read_sub( w ) ;
	}
}

/* group 10's */
static void if_reada( PLAYER_WORK *w )
{
	static void ( *skip_10_tbl[] )( PLAYER_WORK *w ) = {
		if_reada0, if_reada0, if_reada2, if_reada2, if_reada2,
	} ;
	Uint16 no ;

	no = a0_read( 1 ) ;
	a0_work_calc( 1 ) ;
	if( no >= 5 ){
		cpu_err_cmd[w->pl_index] = no ;
		error_to_taiki( w, 17 ) ;
	} else {
		skip_10_tbl[no]( w ) ;
	}
}

static void if_reada0( PLAYER_WORK *w )
{
	Uint16 no ;

	no = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	if( no >= 44 ){
		cpu_err_cmd[w->pl_index] = no ;
		error_to_taiki( w, 18 ) ;
	} else {
		cpu_if_skip_tbl[no]( w ) ;
		if_read_sub( w ) ;
	}
}

static void if_reada2( PLAYER_WORK *w )
{
	if_read_sub( w ) ;
}

/* group 12's: a word after a 0 */
static void if_readc( PLAYER_WORK *w )
{
	Sint16 no ;

	no = a0_read( 1 ) ;
	a0_work_calc( 1 ) ;
	if( no == 0 ) param1_read( w ) ;
	if_read_sub( w ) ;
}

/*==============================================================*/
/*	Group 7: the second script set started from the script		*/
/*==============================================================*/
static void em_read7( PLAYER_WORK *w )
{
	static void ( *cmd_07_tbl[] )( PLAYER_WORK *w ) = {
		em_read70, em_read71,
	} ;
	Uint16 no ;

	no = ( Uint8 )w->em_r_buff0 ;
	if( no >= 2 ){
		cpu_err_cmd[w->pl_index] = no ;
		error_to_taiki( w, 19 ) ;
	} else {
		cmd_07_tbl[no]( w ) ;
	}
}

/*==============================================================*/
/*	00: the script set started, this script kept as its first	*/
/*==============================================================*/
static void em_read70( PLAYER_WORK *w )
{
	w->em_recover_old = w->em_recover ;
	w->em_mode = 1 ;
	w->em_taiki = a0_adrs_ret() ;
	atck_reset( w ) ;
	next_read( w ) ;
}

/*==============================================================*/
/*	01: the same, by the chances in a table						*/
/*==============================================================*/
static void em_read71( PLAYER_WORK *w )
{
	if( kakuritu_sub( w, cpu_cmd_rate ) ) em_read70( w ) ;
	else next_read( w ) ;
}

/*==============================================================*/
/*	Group 8: a guard, while the opponent attacks				*/
/*==============================================================*/
static void em_read8( PLAYER_WORK *w )
{
	if( cpu_em_atck_ck( w ) ){
		w->em_r_no_2 = 6 ;
		w->em_r_no_3 = 0 ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 6 ;
		w->routine_3 = 4 ;
	} else {
		next_read( w ) ;
	}
}

/*==============================================================*/
/*	Group 9: the answers it may give, and em_answer_stop				*/
/*==============================================================*/
static void em_read9( PLAYER_WORK *w )
{
	static void ( *cmd_09_tbl[] )( PLAYER_WORK *w ) = {
		em_read90, em_read91, em_read92, em_read93,
	} ;
	Uint16 no ;

	no = ( Uint8 )w->em_r_buff0 ;
	if( no >= 4 ){
		cpu_err_cmd[w->pl_index] = no ;
		error_to_taiki( w, 20 ) ;
	} else {
		cmd_09_tbl[no]( w ) ;
	}
}

/*==============================================================*/
/*	00: the answers read allowed, below the level read			*/
/*==============================================================*/
static void em_read90( PLAYER_WORK *w )
{
	Uint16 level ;
	Uint16 bits ;

	level = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	bits = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	if( w->cpu_level > level ) w->em_answer_flag |= bits ;
	next_read( w ) ;
}

/*==============================================================*/
/*	01: or taken away											*/
/*==============================================================*/
static void em_read91( PLAYER_WORK *w )
{
	Uint16 level ;
	Uint16 bits ;

	level = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	bits = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	bits ^= 0xffff ;
	if( w->cpu_level > level ) w->em_answer_flag &= bits ;
	next_read( w ) ;
}

/*==============================================================*/
/*	02, 03														*/
/*==============================================================*/
static void em_read92( PLAYER_WORK *w )
{
	w->em_answer_stop = 0 ;
	next_read( w ) ;
}

static void em_read93( PLAYER_WORK *w )
{
	w->em_answer_stop = 1 ;
	next_read( w ) ;
}

/*==============================================================*/
/*	Group 10: a select: the commands of the first case whose	*/
/*	condition holds												*/
/*==============================================================*/
static void em_reada( PLAYER_WORK *w )
{
	static void ( *cmd_10_tbl[] )( PLAYER_WORK *w ) = {
		em_reada1, cmd_case, em_reada2, cmd_sel_break, em_reada4,
	} ;
	Uint16 no ;

	no = ( Uint8 )w->em_r_buff0 ;
	if( no >= 5 ){
		cpu_err_cmd[w->pl_index] = no ;
		error_to_taiki( w, 21 ) ;
	} else {
		cmd_10_tbl[no]( w ) ;
	}
}

/*==============================================================*/
/*	00: the select's start, with its first case					*/
/*==============================================================*/
static void em_reada1( PLAYER_WORK *w )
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
		em_reada00, em_reada01, em_reada02, em_reada03, em_reada04, em_reada05, em_reada06, em_reada07,
		em_reada08, em_reada09, em_reada0a, em_reada0b, em_reada0c, em_reada0d, em_reada0e, em_reada0f,
		em_reada10, em_reada11, em_reada12, em_reada13, em_reada14, em_reada15, em_reada16, em_reada17,
		em_reada18, em_reada19, em_reada1a, em_reada1b, em_reada1c, em_reada1d, em_reada1e,
	} ;
	Uint16 no ;

	no = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	if( no >= 31 ){
		cpu_err_cmd[w->pl_index] = no ;
		error_to_taiki( w, 22 ) ;
	} else {
		case_tbl[no]( w ) ;
	}
}

/*==============================================================*/
/*	The cases' conditions, most as the if's						*/
/*==============================================================*/
/* 00 */
static void em_reada00( PLAYER_WORK *w )
{
	w->em_r_buff4 = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	if( w->em_r_buff4 >= w->em_dist ) next_read( w ) ;
	else sw_case_seek( w ) ;
}

/* 01 */
static void em_reada01( PLAYER_WORK *w )
{
	w->em_r_buff4 = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	if( w->em_r_buff4 <= w->em_dist ) next_read( w ) ;
	else sw_case_seek( w ) ;
}

/* 02 */
static void em_reada02( PLAYER_WORK *w )
{
	if( Rnd() & 1 ) sw_case_seek( w ) ;
	else next_read( w ) ;
}

/* 03 */
static void em_reada03( PLAYER_WORK *w )
{
	Sint16 gauge ;

	gauge = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	switch( gauge ){
	case 48 :
	case 96 :
		if( super_ck( w ) ) next_read( w ) ;
		else sw_case_seek( w ) ;
		return ;
	case 144 :
		if( super3_ck( w ) ) next_read( w ) ;
		else sw_case_seek( w ) ;
		return ;
	default :
		sw_case_seek( w ) ;
		break ;
	}
}

/* 04 */
static void em_reada04( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->jump_flag ) next_read( w ) ;
	else sw_case_seek( w ) ;
}

/* 05 */
static void em_reada05( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->stand_flag ) next_read( w ) ;
	else sw_case_seek( w ) ;
}

/* 06: the opponent thrown */
static void em_reada06( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->down_flag ) next_read( w ) ;
	else sw_case_seek( w ) ;
}

/* 07 */
static void em_reada07( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	PLAYER_WORK *sw = em->shot_w ;

	if( em->shot_out_cnt == 0 || sw == 0 || sw->routine_0 != 1 ) sw_case_seek( w ) ;
	else next_read( w ) ;
}

/* 08 */
static void em_reada08( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	PLAYER_WORK *sw = em->shot_w ;

	w->em_r_buff4 = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	if( em->shot_out_cnt && sw && sw->routine_0 && atck_dist_calc( w, sw ) <= w->em_r_buff4 ) next_read( w ) ;
	else sw_case_seek( w ) ;
}

/* 09 */
static void em_reada09( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	PLAYER_WORK *sw = em->shot_w ;

	w->em_r_buff4 = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	if( em->shot_out_cnt && sw && sw->routine_0 && atck_dist_calc( w, sw ) >= w->em_r_buff4 ) sw_case_seek( w ) ;
	else next_read( w ) ;
}

/* 10 */
static void em_reada0a( PLAYER_WORK *w )
{
	if( cpu_em_atck_ck( w ) ) next_read( w ) ;
	else sw_case_seek( w ) ;
}

/* 11 to 13: by its own way, unlike the if's */
static void em_reada0b( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->jump_flag == 1 && w->dir == 1 ) next_read( w ) ;
	else sw_case_seek( w ) ;
}

static void em_reada0c( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->jump_flag == 1 && !w->dir ) next_read( w ) ;
	else sw_case_seek( w ) ;
}

static void em_reada0d( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->jump_flag == 1 && w->dir == -1 ) next_read( w ) ;
	else sw_case_seek( w ) ;
}

/* 14 */
static void em_reada0e( PLAYER_WORK *w )
{
	if( em_catch_ck( w ) ) next_read( w ) ;
	else sw_case_seek( w ) ;
}

/* 15 */
static void em_reada0f( PLAYER_WORK *w )
{
	w->em_r_buff4 = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	w->em_r_buff4 &= 31 ;
	if( w->em_r_buff4 >= w->cpu_level ) next_read( w ) ;
	else sw_case_seek( w ) ;
}

/* 16 */
static void em_reada10( PLAYER_WORK *w )
{
	w->em_r_buff4 = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	w->em_r_buff4 &= 31 ;
	if( w->em_r_buff4 <= w->cpu_level ) next_read( w ) ;
	else sw_case_seek( w ) ;
}

/* 17 */
static void em_reada11( PLAYER_WORK *w )
{
	if( !w->shot_out_cnt && !w->shot_w ) next_read( w ) ;
	else sw_case_seek( w ) ;
}

/* 18 */
static void em_reada12( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	Sint16 life ;

	life = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	if( em->vitality < life ) next_read( w ) ;
	else sw_case_seek( w ) ;
}

/* 19 */
static void em_reada13( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->vitality < w->vitality ) next_read( w ) ;
	else sw_case_seek( w ) ;
}

/* 20, 21: by its own rise and fall */
static void em_reada14( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->jump_flag && w->rate_y >= 0 ) next_read( w ) ;
	else sw_case_seek( w ) ;
}

static void em_reada15( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->jump_flag && w->rate_y < 0 ) next_read( w ) ;
	else sw_case_seek( w ) ;
}

/* 22, 23: by its own floor */
static void em_reada16( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	Sint16 y ;

	y = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	y += w->ground_y ;
	if( em->xyz.y.w.h <= y ) next_read( w ) ;
	else sw_case_seek( w ) ;
}

static void em_reada17( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	Sint16 y ;

	y = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	y += w->ground_y ;
	if( em->xyz.y.w.h >= y ) next_read( w ) ;
	else sw_case_seek( w ) ;
}

/* 24, 25 */
static void em_reada18( PLAYER_WORK *w )
{
	sw_case_seek( w ) ;
}

static void em_reada19( PLAYER_WORK *w )
{
	sw_case_seek( w ) ;
}

/* 26 */
static void em_reada1a( PLAYER_WORK *w )
{
	Sint16 life ;

	life = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	if( w->vitality < life ) next_read( w ) ;
	else sw_case_seek( w ) ;
}

/* 27 */
static void em_reada1b( PLAYER_WORK *w )
{
	if( Rnd() & 3 ) sw_case_seek( w ) ;
	else next_read( w ) ;
}

/* 28 */
static void em_reada1c( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	Sint16 no ;

	no = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	if( em->pl_type == no ) next_read( w ) ;
	else sw_case_seek( w ) ;
}

/* 29 */
static void em_reada1d( PLAYER_WORK *w )
{
	Sint16 no ;

	no = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	if( w->pl_type == no ) next_read( w ) ;
	else sw_case_seek( w ) ;
}

/* 30 */
static void em_reada1e( PLAYER_WORK *w )
{
	if( w->att_hit_ok ) next_read( w ) ;
	else sw_case_seek( w ) ;
}

/*==============================================================*/
/*	02: the select's else: its commands run						*/
/*==============================================================*/
static void em_reada2( PLAYER_WORK *w )
{
	next_read( w ) ;
}

/*==============================================================*/
/*	03: a case's end: the commands to the select's end passed	*/
/*	over														*/
/*==============================================================*/
static void cmd_sel_break( PLAYER_WORK *w )
{
	sw_end_seek( w ) ;
}

/*==============================================================*/
/*	04: the select's end										*/
/*==============================================================*/
static void em_reada4( PLAYER_WORK *w )
{
	w->em_sel_cnt-- ;
	next_read( w ) ;
}

/*==============================================================*/
/*	Group 11: a throw, or the attack read if it does not take	*/
/*==============================================================*/
static void em_readb( PLAYER_WORK *w )
{
	if( ( Uint8 )w->em_r_buff0 >= 1 ){
		cpu_err_cmd[w->pl_index] = w->em_r_buff0 ;
		error_to_taiki( w, 23 ) ;
		return ;
	}
	w->em_r_buff2 = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	w->catch_pk = w->em_r_buff2 >> 8 ;
	w->atck_type = w->em_r_buff2 ;
	if( pl_nage_on( w ) ){
		w->em_r_no_2 = 7 ;
		w->em_r_no_3 = 0 ;
		pl_nage_set( w ) ;
	} else {
		w->em_r_no_2 = 3 ;
		w->em_r_no_3 = 0 ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		w->routine_2 = 5 ;
		w->routine_3 = 0 ;
		cancel_time_set( w ) ;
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
static void em_readc( PLAYER_WORK *w )
{
	static Uint8 sub_max[PL_MAX] = {
		0x1c, 0x0f, 0x14, 0x0c, 0x08, 0x04, 0x04, 0x0c, 0x0f, 0x11, 0x12, 0x05, 0x04, 0x1a, 0x0d, 0x16,
		0x0c, 0x04, 0x04, 0x05, 0x04, 0x15, 0x15, 0x15, 0x14, 0x13, 0x03, 0x12, 0x13, 0x16, 0x13, 0x12,
		0x03, 0x14, 0x13, 0x15, 0x16, 0x15, 0x14, 0x15, 0x0c, 0x15, 0x0e, 0x0e, 0x15, 0x1c, 0x17, 0x11,
	} ;

	switch( w->em_r_buff0 & 15 ){
	case 0 :
		w->em_r_buff2 = a0_read( 2 ) ;
		a0_work_calc( 2 ) ;
		if( w->em_r_buff2 >= sub_max[w->pl_type] ) next_read( w ) ;
		else {
			cpu_ret_adrs[w->pl_index] = a0_adrs_ret() ;
			cpu_adrs = ( Uint16 * )( w->pl_adrs->cpu_sub_adrs + ( ( Sint32 * )w->pl_adrs->cpu_sub_adrs )[w->em_r_buff2] ) ;
			cpu_read_init() ;
			next_read( w ) ;
		}
		break ;
	case 1 :
		cpu_adrs = w->em_read = cpu_ret_adrs[w->pl_index] ;
		cpu_read_init() ;
		next_read( w ) ;
		break ;
	}
}

/*==============================================================*/
/*	A case whose condition fails: the commands to the next case	*/
/*	passed over													*/
/*==============================================================*/
static void sw_case_seek( PLAYER_WORK *w )
{
	cpu_nest = w->em_sel_cnt ;
	sw_read_sub( w ) ;
	next_read( w ) ;
}

/*==============================================================*/
/*	A case's end: those to the select's end						*/
/*==============================================================*/
static void sw_end_seek( PLAYER_WORK *w )
{
	cpu_nest = w->em_sel_cnt ;
	es_read_sub( w ) ;
	next_read( w ) ;
}

/*==============================================================*/
/*	The commands passed over to a select's next case			*/
/*==============================================================*/
static void sw_read_sub( PLAYER_WORK *w )
{
	static void ( *sel_skip_tbl[] )( PLAYER_WORK *w ) = {
		sw_read0, sw_read1, sw_read2, sw_read3, sw_read3, sw_read3, sw_read6, sw_read7,
		sw_read7, sw_read9, sw_reada,
	} ;
	Sint16 no ;

	no = a0_read( 1 ) ;
	a0_work_calc( 1 ) ;
	if( no < 0 || no >= 11 ){
		cpu_err_cmd[w->pl_index] = no ;
		error_to_taiki( w, 24 ) ;
	} else {
		sel_skip_tbl[no]( w ) ;
	}
}

static void sw_read0( PLAYER_WORK *w )
{
	static void ( *sel_skip_00_tbl[] )( PLAYER_WORK *w ) = {
		param1_read, no_read, no_read, no_read, param1_read, no_read,
		param1_read, param1_read, no_read, no_read, no_read, no_read,
		no_read, param1_read, param2_read, param2_read, no_read, no_read,
		no_read,
	} ;
	Uint16 no ;

	no = a0_read( 1 ) ;
	a0_work_calc( 1 ) ;
	if( no >= 19 ){
		cpu_err_cmd[w->pl_index] = no ;
		error_to_taiki( w, 25 ) ;
	} else {
		sel_skip_00_tbl[no]( w ) ;
		sw_read_sub( w ) ;
	}
}

static void sw_read1( PLAYER_WORK *w )
{
	static void ( *sel_skip_01_tbl[] )( PLAYER_WORK *w ) = {
		param1_read, param1_read, param1_read, param1_read, param1_read, param2_read,
		param2_read, param2_read, no_read, no_read, no_read, param1_read,
		param1_read,
	} ;
	Uint16 no ;

	no = a0_read( 1 ) ;
	a0_work_calc( 1 ) ;
	if( no >= 13 ){
		cpu_err_cmd[w->pl_index] = no ;
		error_to_taiki( w, 26 ) ;
	} else {
		sel_skip_01_tbl[no]( w ) ;
		sw_read_sub( w ) ;
	}
}

static void sw_read2( PLAYER_WORK *w )
{
	a0_work_calc( 1 ) ;
	param3_read( w ) ;
	sw_read_sub( w ) ;
}

static void sw_read3( PLAYER_WORK *w )
{
	a0_work_calc( 1 ) ;
	param1_read( w ) ;
	sw_read_sub( w ) ;
}

/* an if inside is passed over whole, with its condition */
static void sw_read6( PLAYER_WORK *w )
{
	Uint16 no ;
	Uint16 cond ;

	no = a0_read( 1 ) ;
	a0_work_calc( 1 ) ;
	switch( no ){
	case 0 :
		cond = a0_read( 2 ) ;
		a0_work_calc( 2 ) ;
		if( cond >= 44 ){
			cpu_err_cmd[w->pl_index] = cond ;
			error_to_taiki( w, 27 ) ;
		} else {
			cpu_if_skip_tbl[cond]( w ) ;
			sw_read_sub( w ) ;
		}
		break ;
	case 1 :
	case 2 :
		sw_read_sub( w ) ;
		break ;
	default :
		cpu_err_cmd[w->pl_index] = no ;
		error_to_taiki( w, 28 ) ;
		break ;
	}
}

static void sw_read7( PLAYER_WORK *w )
{
	a0_work_calc( 1 ) ;
	sw_read_sub( w ) ;
}

static void sw_read9( PLAYER_WORK *w )
{
	static void ( *sel_skip_09_tbl[] )( PLAYER_WORK *w ) = {
		param2_read, param2_read, no_read, no_read,
	} ;
	Uint16 no ;

	no = a0_read( 1 ) ;
	a0_work_calc( 1 ) ;
	if( no >= 4 ){
		cpu_err_cmd[w->pl_index] = no ;
		error_to_taiki( w, 29 ) ;
	} else {
		sel_skip_09_tbl[no]( w ) ;
		sw_read_sub( w ) ;
	}
}

/* a select's: one inside passed over whole; its own next case, or its else, stops it */
static void sw_reada( PLAYER_WORK *w )
{
	Uint16 no ;
	Sint16 cond ;

	no = a0_read( 1 ) ;
	a0_work_calc( 1 ) ;
	switch( no ){
	case 0 :
		w->em_sel_cnt++ ;
		cond = a0_read( 2 ) ;
		a0_work_calc( 2 ) ;
		if( cond >= 44 ){
			cpu_err_cmd[w->pl_index] = no ;
			error_to_taiki( w, 30 ) ;
		} else {
			cpu_if_skip_tbl[cond]( w ) ;
			sw_read_sub( w ) ;
		}
		break ;
	case 1 :
		if( w->em_sel_cnt == cpu_nest ){
			a0_work_calc( -2 ) ;
			break ;
		}
		cond = a0_read( 2 ) ;
		a0_work_calc( 2 ) ;
		if( cond >= 44 ){
			cpu_err_cmd[w->pl_index] = no ;
			error_to_taiki( w, 31 ) ;
		} else {
			cpu_if_skip_tbl[cond]( w ) ;
			sw_read_sub( w ) ;
		}
		break ;
	case 2 :
		if( w->em_sel_cnt == cpu_nest ) a0_work_calc( -2 ) ;
		else sw_read_sub( w ) ;
		break ;
	case 3 :
		sw_read_sub( w ) ;
		break ;
	case 4 :
		w->em_sel_cnt-- ;
		cpu_nest_dif = cpu_nest ;
		cpu_nest_dif -= w->em_sel_cnt ;
		if( cpu_nest_dif != 1 ) sw_read_sub( w ) ;
		break ;
	}
}

/*==============================================================*/
/*	The commands passed over to a select's end					*/
/*==============================================================*/
static void es_read_sub( PLAYER_WORK *w )
{
	static void ( *brk_skip_tbl[] )( PLAYER_WORK *w ) = {
		es_read0, es_read1, es_read2, es_read3, es_read3, es_read3, es_read6, es_read7,
		es_read7, es_read9, es_reada,
	} ;
	Sint16 no ;

	no = a0_read( 1 ) ;
	a0_work_calc( 1 ) ;
	if( no < 0 || no >= 11 ){
		cpu_err_cmd[w->pl_index] = no ;
		error_to_taiki( w, 32 ) ;
	} else {
		brk_skip_tbl[no]( w ) ;
	}
}

static void es_read0( PLAYER_WORK *w )
{
	static void ( *brk_skip_00_tbl[] )( PLAYER_WORK *w ) = {
		param1_read, no_read, no_read, no_read, param1_read, no_read,
		param1_read, param1_read, no_read, no_read, no_read, no_read,
		no_read, param1_read, param2_read, param2_read, no_read, no_read,
		no_read,
	} ;
	Uint16 no ;

	no = a0_read( 1 ) ;
	a0_work_calc( 1 ) ;
	if( no >= 19 ){
		cpu_err_cmd[w->pl_index] = no ;
		error_to_taiki( w, 33 ) ;
	} else {
		brk_skip_00_tbl[no]( w ) ;
		es_read_sub( w ) ;
	}
}

static void es_read1( PLAYER_WORK *w )
{
	static void ( *brk_skip_01_tbl[] )( PLAYER_WORK *w ) = {
		param1_read, param1_read, param1_read, param1_read, param1_read, param2_read,
		param2_read, param2_read, no_read, no_read, no_read, param1_read,
		param1_read,
	} ;
	Uint16 no ;

	no = a0_read( 1 ) ;
	a0_work_calc( 1 ) ;
	if( no >= 13 ){
		cpu_err_cmd[w->pl_index] = no ;
		error_to_taiki( w, 34 ) ;
	} else {
		brk_skip_01_tbl[no]( w ) ;
		es_read_sub( w ) ;
	}
}

static void es_read2( PLAYER_WORK *w )
{
	a0_work_calc( 1 ) ;
	param3_read( w ) ;
	es_read_sub( w ) ;
}

static void es_read3( PLAYER_WORK *w )
{
	a0_work_calc( 1 ) ;
	param1_read( w ) ;
	es_read_sub( w ) ;
}

static void es_read6( PLAYER_WORK *w )
{
	Uint16 no ;
	Sint16 cond ;

	no = a0_read( 1 ) ;
	a0_work_calc( 1 ) ;
	switch( no ){
	case 0 :
		cond = a0_read( 2 ) ;
		a0_work_calc( 2 ) ;
		if( cond >= 44 ){
			cpu_err_cmd[w->pl_index] = no ;
			error_to_taiki( w, 35 ) ;
		} else {
			cpu_if_skip_tbl[cond]( w ) ;
			es_read_sub( w ) ;
		}
		break ;
	case 1 :
	case 2 :
		es_read_sub( w ) ;
		break ;
	default :
		cpu_err_cmd[w->pl_index] = no ;
		error_to_taiki( w, 36 ) ;
		break ;
	}
}

static void es_read7( PLAYER_WORK *w )
{
	a0_work_calc( 1 ) ;
	es_read_sub( w ) ;
}

static void es_read9( PLAYER_WORK *w )
{
	static void ( *brk_skip_09_tbl[] )( PLAYER_WORK *w ) = {
		param2_read, param2_read, no_read, no_read,
	} ;
	Uint16 no ;

	no = a0_read( 1 ) ;
	a0_work_calc( 1 ) ;
	if( no >= 4 ){
		cpu_err_cmd[w->pl_index] = no ;
		error_to_taiki( w, 37 ) ;
	} else {
		brk_skip_09_tbl[no]( w ) ;
		es_read_sub( w ) ;
	}
}

/* a select's: one inside passed over whole; its own end stops it */
static void es_reada( PLAYER_WORK *w )
{
	Uint16 no ;
	Sint16 cond ;

	no = a0_read( 1 ) ;
	a0_work_calc( 1 ) ;
	switch( no ){
	case 0 :
		w->em_sel_cnt++ ;
	case 1 :
		cond = a0_read( 2 ) ;
		a0_work_calc( 2 ) ;
		if( cond >= 44 ){
			cpu_err_cmd[w->pl_index] = no ;
			error_to_taiki( w, 38 ) ;
		} else {
			cpu_if_skip_tbl[cond]( w ) ;
			es_read_sub( w ) ;
		}
		return ;
	case 2 :
	case 3 :
		es_read_sub( w ) ;
		return ;
	case 4 :
		w->em_sel_cnt-- ;
		cpu_nest_dif = cpu_nest ;
		cpu_nest_dif -= w->em_sel_cnt ;
		if( cpu_nest_dif != 1 ) es_read_sub( w ) ;
		break ;
	default :
		cpu_err_cmd[w->pl_index] = no ;
		error_to_taiki( w, 39 ) ;
		break ;
	}
}

/*==============================================================*/
/*	The move started by a command, until it is done				*/
/*==============================================================*/
static void cpu_wait( PLAYER_WORK *w )
{
	static void ( *cpu_wait_tbl[] )( PLAYER_WORK *w ) = {
		move_wait, em_move1, em_move2, em_move3, special_wait, super_wait, em_move6, em_move7,
	} ;

	cpu_wait_tbl[w->em_r_no_2]( w ) ;
}

/*==============================================================*/
/*	The waits of group 0										*/
/*==============================================================*/
static void move_wait( PLAYER_WORK *w )
{
	static void ( *move_wait_tbl[] )( PLAYER_WORK *w ) = {
		em_move00, em_move01, em_move02, em_move03, em_move04, em_move05, em_move06, em_move07,
		em_move08, em_move09, em_move0a, em_move0b, em_move0c, em_move0d,
	} ;

	move_wait_tbl[w->em_r_no_3]( w ) ;
}

static void em_move00( PLAYER_WORK *w )
{
	if( em_yoke_ck( w ) ){
		em_yoke_set( w ) ;
		return ;
	}
	w->em_timer -- ;
	if( w->em_timer > 0 ) return ;
	w->em_timer = 0 ;
	em_move_exit( w ) ;
}

static void em_move01( PLAYER_WORK *w )
{
	if( em_yoke_ck( w ) ){
		em_yoke_set( w ) ;
		return ;
	}
	if( w->routine_2 && w->stand_flag == 0 ) return ;
	em_move_exit( w ) ;
}

static void em_move02( PLAYER_WORK *w )
{
	if( em_yoke_ck( w ) ){
		em_yoke_set( w ) ;
		return ;
	}
	if( w->routine_2 && w->stand_flag ) return ;
	em_move_exit( w ) ;
}

static void em_move03( PLAYER_WORK *w )
{
	PLAYER_WORK *em ;

	if( em_yoke_ck( w ) ){
		em_yoke_set( w ) ;
		return ;
	}
	em = w->em_w ;
	if( em->jump_flag != 1 ) em_move_exit( w ) ;
}

static void em_move04( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( em_yoke_ck( w ) ){
		em_yoke_set( w ) ;
		return ;
	}
	if( em->jump_flag == 1 && ( em->xyz.y.w.h > w->em_r_buff2 + em->ground_y || em->rate_y >= 0 ) ) return ;
	em_move_exit( w ) ;
}

static void em_move05( PLAYER_WORK *w )
{
	em_move_exit( w ) ;
}

static void em_move06( PLAYER_WORK *w )
{
	if( em_yoke_ck( w ) ) em_yoke_set( w ) ;
	else {
		w->em_timer -- ;
		if( w->em_timer <= 0 ){
			w->em_timer = 0 ;
			em_move_exit( w ) ;
		}
		else {
			if( auto_atck_set( w ) ){
				w->em_r_no_2 = 3 ;
				w->em_r_no_3 = 0 ;
				w->routine_0 = 1 ;
				w->routine_1 = 0 ;
				w->routine_2 = 5 ;
				w->routine_3 = 0 ;
				cancel_time_set( w ) ;
				w->atck_flag = 1 ;
				w->em_req_flag = 0 ;
				w->rl_flag = w->rl_waza ;
			}
		}
	}
}static void em_move07( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	PLAYER_WORK *shot = em->shot_w ;

	if( em_yoke_ck( w ) ){
		em_yoke_set( w ) ;
		return ;
	} else if( em->shot_out_cnt && shot && shot->routine_0 && atck_dist_calc( w, shot ) > w->em_r_buff2 ) return ;
	em_move_exit( w ) ;
}

static void em_move08( PLAYER_WORK *w )
{
	w->em_timer -- ;
	if( w->em_timer > 0 ) return ;
	w->em_timer = 0 ;
	em_move_exit( w ) ;
}

static void em_move09( PLAYER_WORK *w )
{
	if( em_yoke_ck( w ) ){
		em_yoke_set( w ) ;
		return ;
	}
	if( !w->shot_out_cnt ){
		em_move_exit( w ) ;
		return ;
	}
	if( w->shot_w ) return ;
	em_move_exit( w ) ;
}

static void em_move0a( PLAYER_WORK *w )
{
	if( em_yoke_ck( w ) ){
		em_yoke_set( w ) ;
		return ;
	}
	if( em_catch_ck( w ) ) em_move_exit( w ) ;
}

static void em_move0b( PLAYER_WORK *w )
{
	if( em_yoke_ck( w ) ){
		em_yoke_set( w ) ;
		return ;
	}
	w->em_timer -- ;
	if( w->em_timer > 0 && w->em_dist > w->em_r_buff2 ) return ;
	w->em_timer = 0 ;
	em_move_exit( w ) ;
}

static void em_move0c( PLAYER_WORK *w )
{
	if( em_yoke_ck( w ) ){
		em_yoke_set( w ) ;
		return ;
	}
	w->em_timer -- ;
	if( w->em_timer > 0 && w->em_dist <= w->em_r_buff2 ) return ;
	w->em_timer = 0 ;
	em_move_exit( w ) ;
}

static void em_move0d( PLAYER_WORK *w )
{
	if( em_yoke_ck( w ) ){
		em_yoke_set( w ) ;
		return ;
	}
	if( em_catch_ck2( w ) ) em_move_exit( w ) ;
}

/*==============================================================*/
/*	The walks of group 1										*/
/*==============================================================*/
static void em_move1( PLAYER_WORK *w )
{
	static void ( *walk_wait_tbl[] )( PLAYER_WORK *w ) = {
		em_move10, em_move11, em_move12, em_move13, em_move13, em_move15, em_move16, em_move17,
		em_move18, em_move19, em_move1a,
	} ;

	walk_wait_tbl[w->em_r_no_3]( w ) ;
}

/* walking into the screen's edge */
static int walk_stop_check( PLAYER_WORK *w )
{
	if( ( !w->rl_flag && w->dir == 0 && w->kabe_flag == 1 )
	 || ( w->rl_flag && w->dir == 0 && w->kabe_flag == 2 )
	 || ( !w->rl_flag && w->dir && w->kabe_flag == 2 )
	 || ( w->rl_flag && w->dir && w->kabe_flag == 1 ) ) return 1 ;
	return 0 ;
}

static void em_move10( PLAYER_WORK *w )
{
	if( em_yoke_ck( w ) ){
		em_yoke_set( w ) ;
		return ;
	}
	if( w->routine_2 && w->em_dist > w->em_r_buff2 && walk_stop_check( w ) == 0 ) return ;
	em_move_exit( w ) ;
}

static void em_move11( PLAYER_WORK *w )
{
	if( em_yoke_ck( w ) ){
		em_yoke_set( w ) ;
		return ;
	}
	if( w->routine_2 && w->em_dist <= w->em_r_buff2 && walk_stop_check( w ) == 0 ) return ;
	em_move_exit( w ) ;
}

static void em_move12( PLAYER_WORK *w )
{
	Sint16 dist ;

	if( em_yoke_ck( w ) ){
		em_yoke_set( w ) ;
		return ;
	}
	if( w->routine_2 != 0 && w->kabe_flag == 0 ){
		dist = w->em_r_buff2 - w->em_dist ;
		if( dist < 0 ) dist = -dist ;
		dist += 3 ;
		if( dist >= 6 ){
			if( w->em_dist > w->em_r_buff2 ) w->em_dir = 0 ;
			else w->em_dir = 1 ;
			if( walk_stop_check( w ) == 0 ) return ;
		}
	}
	em_move_exit( w ) ;
}

static void em_move13( PLAYER_WORK *w )
{
	if( em_yoke_ck( w ) ){
		em_yoke_set( w ) ;
		return ;
	}
	if( w->routine_2 ){
		w->em_timer -- ;
		if( w->em_timer <= 0 ) w->em_timer = 0 ;
		else if( w->dir == 0 || walk_stop_check( w ) == 0 ) return ;
	}
	em_move_exit( w ) ;
}

static void em_move15( PLAYER_WORK *w )
{
	if( em_yoke_ck( w ) ){
		em_yoke_set( w ) ;
		return ;
	}
	if( w->routine_2 != 0 ){
		w->em_timer -- ;
		if( w->em_timer <= 0 ){
			w->em_timer = 0 ;
			em_move_exit( w ) ;
			return ;
		}
		else if( w->em_dist > w->em_r_buff2 && walk_stop_check( w ) == 0 ) return ;
	}
	em_move_exit( w ) ;
}

static void em_move16( PLAYER_WORK *w )
{
	if( em_yoke_ck( w ) ){
		em_yoke_set( w ) ;
		return ;
	}
	if( w->routine_2 != 0 ){
		w->em_timer -- ;
		if( w->em_timer <= 0 ){
			w->em_timer = 0 ;
			em_move_exit( w ) ;
			return ;
		}
		else if( w->em_dist <= w->em_r_buff2 && walk_stop_check( w ) == 0 ) return ;
	}
	em_move_exit( w ) ;
}

static void em_move17( PLAYER_WORK *w )
{
	Sint16 dist ;

	if( em_yoke_ck( w ) ){
		em_yoke_set( w ) ;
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
				if( walk_stop_check( w ) == 0 ) return ;
			}
		}
	}
	em_move_exit( w ) ;
}

static void em_move18( PLAYER_WORK *w )
{
	if( w->routine_2 == 0 ){
		em_move_exit( w ) ;
		return ;
	}
}

/* each way out ends the wait and lets go of the stick itself */
static void em_move19( PLAYER_WORK *w )
{
	if( em_yoke_ck( w ) ){
		em_yoke_set( w ) ;
		w->atck_sw = 0 ;
		return ;
	}
	if( !w->routine_2 ){
		em_move_exit( w ) ;
		w->atck_sw = 0 ;
		return ;
	}
	if( w->em_timer <= 0 ){
		em_move_exit( w ) ;
		w->atck_sw = 0 ;
		return ;
	}
	w->em_timer -- ;
	if( ( w->dir == 0 && w->kabe_flag == 2 ) || ( w->dir == 1 && w->kabe_flag == 1 ) ){
		em_move_exit( w ) ;
		w->atck_sw = 0 ;
	}
}

/* each way out ends the wait and lets go of the stick itself */
static void em_move1a( PLAYER_WORK *w )
{
	if( em_yoke_ck( w ) ){
		em_yoke_set( w ) ;
		w->atck_sw = 0 ;
		return ;
	}
	if( !w->routine_2 ){
		em_move_exit( w ) ;
		w->atck_sw = 0 ;
		return ;
	}
	if( w->em_dist <= w->em_r_buff2 ){
		em_move_exit( w ) ;
		w->atck_sw = 0 ;
		return ;
	}
	if( ( w->dir == 0 && w->kabe_flag == 2 ) || ( w->dir == 1 && w->kabe_flag == 1 ) ){
		em_move_exit( w ) ;
		w->atck_sw = 0 ;
	}
}

/*==============================================================*/
/*	The jumps of group 2, the attacks of group 3 and the rest	*/
/*==============================================================*/
static void em_move2( PLAYER_WORK *w )
{
	if( w->routine_2 == 0 ){
		em_move_exit( w ) ;
		return ;
	}
}

static void em_move3( PLAYER_WORK *w )
{
	static void ( *atck_wait_tbl[] )( PLAYER_WORK *w ) = {
		em_move30, em_move31, em_move32, max_end,
	} ;

	atck_wait_tbl[w->em_r_no_3]( w ) ;
}

static void em_move30( PLAYER_WORK *w )
{
	if( w->routine_2 == 0 ){
		em_move_exit( w ) ;
		return ;
	}
}

/* with the request, done once the next command may follow */
static void em_move31( PLAYER_WORK *w )
{
	if( w->routine_2 ){
		if( !w->att_hit_ok || !w->cancel_flag ) return ;
		if( w->em_req_flag ) w->em_req_flag = 0 ;
		if( em_supercom_ck( w ) == 0 ) return ;
	}
	em_move_exit( w ) ;
}

/* the gauge charged for the frames read */
static void em_move32( PLAYER_WORK *w )
{
	if( w->routine_2 == 0 || w->em_timer <= 0 ){
		w->em_timer = 0 ;
		em_move_exit( w ) ;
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
	if( w->routine_2 == 0 ) em_move_exit( w ) ;
}

static void special_wait( PLAYER_WORK *w )
{
	if( w->routine_2 == 0 ) em_move_exit( w ) ;
}

static void super_wait( PLAYER_WORK *w )
{
	if( w->routine_2 == 0 ) em_move_exit( w ) ;
}

static void em_move6( PLAYER_WORK *w )
{
	if( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 0 ) em_move_exit( w ) ;
}

static void em_move7( PLAYER_WORK *w )
{
	if( w->routine_2 == 0 ) em_move_exit( w ) ;
}

/* whether the script's next command may follow the attack */
static int em_supercom_ck( PLAYER_WORK *w )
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
		return super_ck( w ) ;
	}
	return 0 ;
}

/* the move done: the script goes on */
static void em_move_exit( PLAYER_WORK *w )
{
	w->em_r_no_1 = 0 ;
	w->em_r_no_2 = 0 ;
	w->em_r_no_3 = 0 ;
}

/* whether an answer to the opponent's attack is due */
static int em_yoke_ck( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( w->em_answer_stop ) return 0 ;
	if( !em->shot_out_cnt && !em->atck_flag ) return 0 ;
	if( em->frame_act->yoke_no < 0 ) return 0 ;
	if( eye_routine_ck( w ) == 0 ) return 0 ;
	else return kakuritu_sub( w, ( Sint32 * )w->pl_adrs->cpu_chance_adrs ) ;
}

/* the answer started */
static void em_yoke_set( PLAYER_WORK *w )
{
	w->em_mode = 2 ;
	w->em_r_no_0 = 0 ;
	w->em_r_no_1 = 0 ;
	w->em_r_no_2 = 0 ;
	w->em_r_no_3 = 0 ;
	enemy_read( w ) ;
}

/*==============================================================*/
/*	Helpers														*/
/*==============================================================*/
/* a chance out of 32 by the level of play, the bits set in its entry of the table */
static int kakuritu_sub( PLAYER_WORK *w, Sint32 *tbl )
{
	return ( tbl[w->cpu_level] & 1 << ( Rnd() & 31 ) ) ? 1 : 0 ;
}

/* the distance from the fighter to the near edge of sw's attack */
static Sint16 atck_dist_calc( PLAYER_WORK *w, PLAYER_WORK *sw )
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
static void hansya_set( PLAYER_WORK *w )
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
	w->em_timer += rand_tbl[Rnd() & 31] ;
	if( w->em_timer < 0 ) w->em_timer = 0 ;
}

/* the opponent's attack is out, or it is held in its guard */
static int em_catch_ck2( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( em->catch_ng_timer ) return 0 ;
	else return em_catch_ck( w ) ;
}

static int em_catch_ck( PLAYER_WORK *w )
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
static int em_special_ck( PLAYER_WORK *w )
{
	return cpu_sp_atck_tbl[w->pl_type]( w ) ;
}

/* an attack's word: its stick and buttons, and its special move or its kind */
static void em_atck_read( PLAYER_WORK *w, Uint16 atck )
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
static void param3_read( PLAYER_WORK *w )
{
	a0_work_calc( 6 ) ;
}

static void param2_read( PLAYER_WORK *w )
{
	a0_work_calc( 4 ) ;
}

static void param1_read( PLAYER_WORK *w )
{
	a0_work_calc( 2 ) ;
}

static void no_read( PLAYER_WORK *w )
{
}

/*==============================================================*/
/*	As it gets up: its script goes on, starts again, or either	*/
/*	by chance													*/
/*==============================================================*/
void enemy_reset( PLAYER_WORK *w )
{
	static void ( *cpu_recover_tbl[] )( PLAYER_WORK *w ) = {
		recover_go_on, em_reset1, em_reset2,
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
	em_move_exit( w ) ;
}

static void em_reset1( PLAYER_WORK *w )
{
	w->em_mode = 0 ;
	w->em_if_cnt = 0 ;
	w->em_sel_cnt = 0 ;
	w->em_recover = w->em_recover_old ;
	w->em_mode = 0 ;
	cpu_adrs = w->em_read = w->em_taiki ;
	cpu_read_init() ;
	w->em_r_buff0 = a0_read( 2 ) ;
	a0_work_calc( 2 ) ;
	if( ( w->em_r_buff0 & 0xff00 ) == 0xff00 ){
		taiki_reset( w ) ;
		next_read_sub( w ) ;
	}
}

static void em_reset2( PLAYER_WORK *w )
{
	if( kakuritu_sub( w, cpu_recover_rate ) ) recover_go_on( w ) ;
	else em_reset1( w ) ;
}

/* the special move set, or the super combo if the word asks and the gauge holds one */
static int em_special_set( PLAYER_WORK *w )
{
	if( w->em_r_buff2 & 0x1000 ){
		if( super_ck( w ) == 0 || em_special_ck( w ) == 0 ) return 0 ;
		w->em_r_no_2 = 5 ;
		w->routine_2 = 8 ;
	} else {
		if( em_special_ck( w ) == 0 ) return 0 ;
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
static void error_to_taiki( PLAYER_WORK *w, int no )
{
	cpu_err_no[w->pl_index] = no ;
	taiki_reset( w ) ;
	w->em_read = w->em_taiki ;
	cpu_script_start( w ) ;
	cpu_wait( w ) ;
}
