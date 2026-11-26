/* Each side's entry during a game: the messages of an empty side (insert coin, press start), joining
   in, the continue count, the name entry for the rankings and the game over. */
#include "player.h"
#include "naomi.h"
#include "key.h"

#define NAME_SPACE	42	/* the letter numbers of the name entry's special letters */
#define NAME_CURSOR	43
#define NAME_BS		48
#define NAME_END	49
#define NAME_LETTERS	50

extern void rank_data_set( PLAYER_WORK *pl_w ) ;	/* the side's game as a ranking entry */
extern void rank_entry( PLAYER_WORK *pl_w ) ;	/* it goes in the score's ranking */
extern void vs_rank_entry( PLAYER_WORK *pl_w ) ;	/* and in the wins' */
#ifdef TARGET_DC
extern void surv_rank_entry( PLAYER_WORK *pl_w ) ;	/* the side's game in survival's ranking */
#endif

static void entry_move( PLAYER_WORK *pl_w ) ;
static void entry_wait( PLAYER_WORK *pl_w ) ;
static void pl_move( PLAYER_WORK *pl_w ) ;
static void pl_move00( PLAYER_WORK *pl_w ) ;
static void pl_move01( PLAYER_WORK *pl_w ) ;
static void pl_move02( PLAYER_WORK *pl_w ) ;
static void pl_continue( PLAYER_WORK *pl_w ) ;
static void pl_entry( PLAYER_WORK *pl_w ) ;
static void pl_entry_init( PLAYER_WORK *pl_w ) ;
static void pl_entry_mv( PLAYER_WORK *pl_w ) ;
static Sint8 name_time_limit( PLAYER_WORK *pl_w ) ;
static void ne_flash_sub( PLAYER_WORK *pl_w ) ;
static void ne_flash_reset( PLAYER_WORK *pl_w ) ;
static void name_end( PLAYER_WORK *pl_w ) ;
static void rename_sub( PLAYER_WORK *pl_w ) ;
static void rename_sub2( PLAYER_WORK *pl_w, Sint8 no ) ;
static void slang_check( PLAYER_WORK *pl_w ) ;
static void pl_entry_mv00( PLAYER_WORK *pl_w ) ;
static void pl_entry_mv01( PLAYER_WORK *pl_w ) ;
static void pl_entry_mv02( PLAYER_WORK *pl_w ) ;
static void pl_entry_mv03( PLAYER_WORK *pl_w ) ;
static void pl_over( PLAYER_WORK *pl_w ) ;
static void to_continue_init( PLAYER_WORK *pl_w ) ;
static void entry_start( PLAYER_WORK *pl_w ) ;
static void cont_init( PLAYER_WORK *pl_w ) ;
static void name_init( PLAYER_WORK *pl_w ) ;

/* the name entry's letters, by letter number */
char *letter_tbl[] = {
	"A", "B", "C", "D", "E", "F", "G", "H", "I", "J", "K", "L", "M",
	"N", "O", "P", "Q", "R", "S", "T", "U", "V", "W", "X", "Y", "Z",
	".", ",", "0", "1", "2", "3", "4", "5", "6", "7", "8", "9",
	"!", "?", "-", "&", " ", "_", "^Z", "^B", "^C", "@", "^L", "^K",
} ;
/* the ranks' letters: first, second, third, the others */
static char *ord_tbl[] = { "^F", "^G", "^H", "^I", } ;

/* names the entry won't take: the first NAME_NG_DEF become a default name, the rest one of
   name_rep_tbl */
#ifdef CVS2_REV2
#define NAME_NG_DEF	17
#define NAME_NG_NUM	21
#else
#define NAME_NG_DEF	16
#define NAME_NG_NUM	20
#endif
static Sint8 name_ng_tbl[NAME_NG_NUM][3] = {
	{  0,  7, 14 }, { 18,  4, 23 }, {  7,  8, 21 }, {  5, 20,  2 }, {  5, 20, 10 },
	{  0, 18, 18 }, {  0, 20, 12 }, {  3,  8,  4 }, {  4, 19,  0 }, {  8, 17,  0 },
	{ 14, 18,  8 }, { 15,  4,  4 }, { 15,  8, 18 }, { 15, 11, 14 }, { 42, 42, 42 },
	{  0,  0,  0 },
#ifdef CVS2_REV2
	{ 23, 23, 23 },
#endif
	{ 34, 34, 34 }, { 10,  0, 22 }, { 10, 10, 10 }, { 19, 11,  3 },
} ;
static Sint8 name_rep_tbl[4][3] = {
	{ 12, 13, 17 }, { 19, 11,  3 }, {  7, 17, 18 }, { 10,  0, 22 },
} ;


/****************************************************************/
/*			A letter number's first character					*/
/****************************************************************/
char letter_get( Sint8 no )
{
	return *letter_tbl[no] ;
}

/****************************************************************/
/*			Both sides' entries, each frame						*/
/****************************************************************/
void entry_main( void )
{
	Sys->cont_flag = 0 ;
	if( Sys->event_flag ) return ;
	entry_move( &pl_work[0] ) ;
	entry_move( &pl_work[1] ) ;
}

/*==============================================================*/
static void entry_move( PLAYER_WORK *pl_w )
{
	static void ( *entry_jmp[] )( PLAYER_WORK *pl_w ) = {
		entry_wait, pl_move, pl_continue, pl_entry, pl_over,
	} ;

	entry_jmp[pl_w->entry_routine_1]( pl_w ) ;
}

/*==============================================================*/
/*			An empty side: what it takes to join in				*/
/*==============================================================*/
static void entry_wait( PLAYER_WORK *pl_w )
{
	int x ;

	if( Sys->ending_flag ) return ;
	if( Sys->entry_stop ) return ;
	if( Sys->join_flag ) return ;
#ifdef TARGET_DC
	if( pause_work.pause_flag ) return ;
#endif
	if( Sys->scene_no == 5 ) return ;
#ifdef TARGET_DC
	if( Sys->home_mode == HOME_VERSUS ) return ;
	if( Sys->home_mode == HOME_TRAINING ) return ;
	if( Sys->no_challenge_flag ){
		int x1 ;

		if( Sys->no_challenge_flag <= 0 ) return ;
		if( pl_w->pl_index == 1 ) x1 = 408 ;
		else x1 = 50 ;
		if( Sys->home_mode == HOME_SURVIVAL ) GTrPrint( x1, Sys->disp_line, 9, "SURVIVAL MODE" ) ;
		else GTrPrint( x1, Sys->disp_line, 9, "NO CHALLENGER" ) ;
		return ;
	}
#else
	if( Sys->no_challenge_flag ){
		int x1 ;

		if( pl_w->pl_index == 1 ) x1 = 408 ;
		else x1 = 50 ;

		GTrPrint( x1, Sys->disp_line, 9, "NO CHALLENGER" ) ;
		return ;
	}
#endif
	if( pl_w->entry_timer == 0 ){
		pl_w->entry_timer = 40 ;
		pl_w->entry_timer2 ++ ;
		pl_w->entry_timer2 &= 3 ;
	}
	pl_w->entry_timer -- ;
#ifdef TARGET_DC
	if( pl_w->pl_index == 1 ) x = 373 ;
	else x = 15 ;
	GTrPrint( x, Sys->disp_line, 9, "PRESS START BUTTON" ) ;
	if( sw_work[pl_w->pl_index & 1].now & KEY_START ){
		to_game_init( pl_w ) ;
		entry_start( pl_w ) ;
	}
#else
	if( credit_conf->CoinFlag == NLA_FREEPLAY ){
		if( pl_w->pl_index == 1 ) x = 436 ;
		else x = 78 ;
		GTrPrint( x, Sys->disp_line, 9, "FREE PLAY" ) ;
	} else if( pl_w->entry_timer2 & 1 ){
		if( pl_w->pl_index == 1 ) x = 373 ;
		else x = 15 ;
		if( credit_info.Player[pl_w->pl_index].Status == NLA_CREDIT_ENOUGH ){
			GTrPrint( x, Sys->disp_line, 9, "PRESS START BUTTON" ) ;
		} else if( credit_info.Player[pl_w->pl_index].Status == NLA_CREDIT_MORE ){
			int i = 0 ;

			if( credit_conf->ChuteType ){
				if( pl_w->pl_index == 1 ) i = 1 ;
			}
			if( credit_info.Player[i].Credit && ( pl_w->entry_timer2 & 2 ) ){
				GTrPrint( x, Sys->disp_line, 9, "%d CREDITS TO START", credit_info.Sequence[NLA_SEQUENCE_START] ) ;
			} else {
				GTrPrint( x, Sys->disp_line, 9, "INSERT MORE COIN(S)" ) ;
			}
		} else {
			if( pl_w->pl_index == 1 ) x = 408 ;
			else x = 50 ;
			GTrPrint( x, Sys->disp_line, 9, "INSERT COIN(S)" ) ;
		}
	} else {
		char *s ;

		if( pl_w->pl_index == 1 ) x = 408 ;
		else x = 50 ;
		s = credit_str1 ;
		if( credit_conf->ChuteType ){
			if( pl_w->pl_index == 1 ) s = credit_str2 ;
		}
		GTrPrint( x, Sys->disp_line, 9, "%s", s ) ;
	}
	if( sw_work[pl_w->pl_index & 1].now & KEY_START ){
		if( credit_enough_ck( pl_w->pl_index, 0 ) ){
			to_game_init( pl_w ) ;
			entry_start( pl_w ) ;
		}
	}
#endif
}

/*--------------------------------------------------------------*/
static void pl_move( PLAYER_WORK *pl_w )
{
	static void ( *entry_play_jmp[] )( PLAYER_WORK *pl_w ) = {
		pl_move00, pl_move01, pl_move02,
	} ;

	entry_play_jmp[pl_w->entry_routine_2]( pl_w ) ;
}

/*==============================================================*/
static void pl_move00( PLAYER_WORK *pl_w )
{
	pl_w->entry_routine_2 ++ ;
}

/*--------------------------------------------------------------*/
static void pl_move01( PLAYER_WORK *pl_w )
{
	if( !( ( Sys->play_side | Sys->new_side ) & pl_w->side_bit ) || Sys->ending_flag ) pl_w->entry_routine_2 ++ ;
}

/*==============================================================*/
/*			The side has lost: its ranking entry made, then a	*/
/*			continue or the name entry							*/
/*==============================================================*/
static void pl_move02( PLAYER_WORK *pl_w )
{
	int i ;

	if( !Sys->event_flag ){
		for( i = 0 ; i < 4 ; i ++ ) pl_w->rank.member[i] = 48 ;
		for( i = 0 ; i < pl_w->team_cnt ; i ++ ) pl_w->rank.member[i] = pl_w->team_pl_type[i] ;
		pl_w->rank.score = pl_w->gp_point ;
		pl_w->rank.win_cnt = pl_w->win_cnt ;
		pl_w->rank.groove = pl_w->groove ;
		pl_w->rank.surv_time = Sys->surv_time ;
#ifdef TARGET_DC
		pl_w->rank.surv_win_cnt = pl_w->surv_win_cnt ;
#endif
		if( !Sys->code_flag && ( Sys->cont_enable || Sys->ending_flag ) && !Sys->vs_flag ){
			cont_init( pl_w ) ;
#ifndef TARGET_DC
			if( !credit_conf->ChuteType ){
				pl_w->cont_credit = credit_info.Player[0].Credit ;
				pl_w->cont_remain = credit_info.Player[0].Remain ;
			} else {
				pl_w->cont_credit = credit_info.Player[pl_w->pl_index].Credit ;
				pl_w->cont_remain = credit_info.Player[pl_w->pl_index].Remain ;
			}
#endif
		} else name_init( pl_w ) ;
	} else name_init( pl_w ) ;
}

/*==============================================================*/
/*			The continue count									*/
/*==============================================================*/
static void pl_continue( PLAYER_WORK *pl_w )
{
	int x ;
#ifndef TARGET_DC
	Uint32 credit, remain ;
#endif

	Sys->cont_flag += pl_w->side_bit ;
	if( !Sys->ending_flag ){
		if( Sys->entry_stop ) return ;
		if( Sys->join_flag ) return ;
#ifdef TARGET_DC
		if( pause_work.pause_flag ) return ;
#endif
		if( pl_w->pl_index == 1 ) x = 429 ;
		else x = 71 ;
		pl_w->entry_timer2 -- ;
		if( pl_w->entry_timer2 == 0 ){
			pl_w->entry_timer2 = 120 ;
			pl_w->entry_timer -- ;
		}
		if( pl_w->entry_timer == 0 ) goto end ;
		GTrPrint( x, Sys->disp_line, 9, "CONTINUE %1d", pl_w->entry_timer - 1 ) ;
		if( sw_work[pl_w->pl_index & 1].now & KEY_START ){
#ifdef TARGET_DC
			to_continue_init( pl_w ) ;
			entry_start( pl_w ) ;
			CpSnd_na_vo_Req( 124, 8 ) ;
			CpSnd_cm_sd_Req( 146, 8 ) ;
			CpSnd_na_vo_Req( ( Uint16 )Rnd() % 3 + 125, 8 ) ;
			CpSnd_sl_vo_Req( 7, 8, 0 ) ;
			sdStreamStopN() ;
#else
			if( credit_enough_ck( pl_w->pl_index, 1 ) ){
				to_continue_init( pl_w ) ;
				entry_start( pl_w ) ;
				CpSnd_na_vo_Req( 124, 8 ) ;
				CpSnd_cm_sd_Req( 146, 8 ) ;
				CpSnd_na_vo_Req( Rnd() % 3 + 125, 8 ) ;
				CpSnd_sl_vo_Req( 7, 8, 0 ) ;
				sdStreamStopN() ;
			}
#endif
		}
#ifndef TARGET_DC
		/* a coin starts the count again */
		if( !credit_conf->ChuteType ){
			credit = credit_info.Player[0].Credit ;
			remain = credit_info.Player[0].Remain ;
		}
		else {
			credit = credit_info.Player[pl_w->pl_index].Credit ;
			remain = credit_info.Player[pl_w->pl_index].Remain ;
		}
		if( pl_w->cont_credit != credit || pl_w->cont_remain != remain ){
			pl_w->cont_credit = credit ;
			pl_w->cont_remain = remain ;
			pl_w->entry_timer = 10 ;
			pl_w->entry_timer2 = 120 ;
		}
#endif
		if( pl_w->entry_timer <= 8 && pl_w->entry_timer != 0 && pl_w->entry_routine_1 == ENTRY_CONT ){
			if( sw_work[pl_w->pl_index & 1].on & KEY_BUTTON ) pl_w->entry_timer -- ;
		}
		if( pl_w->entry_timer != 0 ) return ;
	}
end:
	Sys->cont_flag -= pl_w->side_bit ;
	name_init( pl_w ) ;
}

/*==============================================================*/
/*			The name entry										*/
/*==============================================================*/
static void pl_entry( PLAYER_WORK *pl_w )
{
	static void ( *entry_name_jmp[] )( PLAYER_WORK *pl_w ) = {
		pl_entry_init, pl_entry_mv,
	} ;

	if( Sys->scene_no != 5 ){
#ifdef TARGET_DC
		if( Sys->entry_stop || Sys->join_flag || pause_work.pause_flag ) return ;
#else
		if( Sys->entry_stop || Sys->join_flag ) return ;
#endif
	}
	entry_name_jmp[pl_w->entry_routine_2]( pl_w ) ;
}

/*--------------------------------------------------------------*/
/*			The side's game goes in the rankings; a place in	*/
/*			one starts the name entry, else the game is over	*/
/*--------------------------------------------------------------*/
static void pl_entry_init( PLAYER_WORK *pl_w )
{
	Uint8 flag ;
	int i ;

#ifdef CVS2_REV2
	static Sint8 kind_tbl[] = { 0, 2, 1, } ;	/* Sys->rank_turn, by the match's kind */

#endif
	rank_data_set( pl_w ) ;
#ifdef TARGET_DC
	if( Sys->home_mode == HOME_SURVIVAL ){
		pl_w->best_rank = 10 ;
		surv_rank_entry( pl_w ) ;
	} else {
		rank_entry( pl_w ) ;
		vs_rank_entry( pl_w ) ;
		pl_w->best_rank = pl_w->score_rank ;
		if( pl_w->win_rank < pl_w->score_rank ) pl_w->best_rank = pl_w->win_rank ;
	}
#else
	rank_entry( pl_w ) ;
	vs_rank_entry( pl_w ) ;
	pl_w->best_rank = pl_w->score_rank ;
	if( pl_w->win_rank < pl_w->score_rank ) pl_w->best_rank = pl_w->win_rank ;
#endif
	if( pl_w->best_rank < 10 ){
		for( i = 0 ; i < 3 ; i ++ ) pl_w->rank.name[i] = NAME_CURSOR ;
		pl_w->rank.name[3] = NAME_SPACE ;
		pl_w->entry_timer = 3600 ;
		pl_w->entry_timer2 = 2400 ;
		pl_w->name_letter = 0 ;
		pl_w->blink_timer = 40 ;
		pl_w->name_cursor = 0 ;
		pl_w->blink_flag = 1 ;
		pl_w->name_flag = 0 ;
	}
	pl_w->entry_routine_2 ++ ;
	flag = 0 ;
#ifdef TARGET_DC
	if( Sys->home_mode != HOME_SURVIVAL ){
		flag = 0 ;
		pl_w->best_rank = pl_w->score_rank ;
		if( pl_w->win_rank < pl_w->score_rank ){
			flag = 1 ;
			pl_w->best_rank = pl_w->win_rank ;
		}
	}
#else
	pl_w->best_rank = pl_w->score_rank ;
	if( pl_w->win_rank < pl_w->score_rank ){
		flag = 1 ;
		pl_w->best_rank = pl_w->win_rank ;
	}
#endif
	if( pl_w->best_rank < 10 ){
		Sys->demo_no = flag ;
		Sys->name_side |= pl_w->side_bit ;
#ifdef TARGET_DC
		if( Sys->home_mode == HOME_ARCADE ) Sys->rank_kind = Sys->battle_type ;
		else Sys->rank_kind = 0 ;
		Sys->rank_turn = kind_tbl[Sys->rank_kind] ;
#endif
	} else {
		pl_w->entry_routine_1 = ENTRY_OVER ;
		pl_w->entry_routine_2 = 0 ;
		pl_w->name_cursor = 0 ;
		pl_w->blink_flag = 0 ;
		pl_w->entry_timer = 200 ;
		pl_w->entry_timer2 = 0 ;
		pl_w->name_letter = 0 ;
	}
}

/*--------------------------------------------------------------*/
/*			The name entry's frame: the place and the name		*/
/*--------------------------------------------------------------*/
static void pl_entry_mv( PLAYER_WORK *pl_w )
{
	static void ( *name_jmp[] )( PLAYER_WORK *pl_w ) = {
		pl_entry_mv00, pl_entry_mv00, pl_entry_mv00, pl_entry_mv01, pl_entry_mv02, pl_entry_mv03,
	} ;
	int x ;
	Uint8 ten, one ;
	int i ;

	if( Sys->name_stop ) return ;
	name_jmp[pl_w->name_cursor]( pl_w ) ;
	if( pl_w->pl_index == 1 ) x = 429 ;
	else x = 71 ;
	ten = ( pl_w->best_rank + 1 ) / 10 ;
	one = ( pl_w->best_rank + 1 ) - ten * 10 ;
	if( ten ) GTrPrint( x, Sys->disp_line, 9, "%s", letter_tbl[ten + 28] ) ;
	else GTrPrint( x, Sys->disp_line, 9, "%s", letter_tbl[NAME_SPACE] ) ;
	x += 16 ;
	GTrPrint( x, Sys->disp_line, 9, "%s", letter_tbl[one + 28] ) ;
	x += 16 ;
	if( pl_w->best_rank < 3 ) GTrPrint( x, Sys->disp_line, 9, "%s", ord_tbl[pl_w->best_rank] ) ;
	else GTrPrint( x, Sys->disp_line, 9, "%s", ord_tbl[3] ) ;
	x += 32 ;
	for( i = 0 ; i < 4 ; i ++ ){
		if( pl_w->name_cursor == 5 ){
			if( pl_w->blink_flag ) GTrPrint( x + i * 16, Sys->disp_line, 9, "%s", letter_tbl[pl_w->rank.name[i]] ) ;
			else GTrPrint( x + i * 16, Sys->disp_line, 10, "%s", letter_tbl[pl_w->rank.name[i]] ) ;
		} else if( i != pl_w->name_cursor || pl_w->blink_flag ){
			GTrPrint( x + i * 16, Sys->disp_line, 9, "%s", letter_tbl[pl_w->rank.name[i]] ) ;
#ifdef CVS2_REV2
		} else if( pl_w->rank.name[i] == NAME_CURSOR ){
			GTrPrint( x + i * 16, Sys->disp_line, 9, "%s", letter_tbl[NAME_SPACE] ) ;
#endif
		} else {
			GTrPrint( x + i * 16, Sys->disp_line, 9, "%s", letter_tbl[NAME_CURSOR] ) ;
		}
	}
}

/*==============================================================*/
/*			Start ends the name entry, and so does time; the	*/
/*			places left are blank								*/
/*==============================================================*/
static Sint8 name_time_limit( PLAYER_WORK *pl_w )
{
	int i ;

	if( sw_work[pl_w->pl_index & 1].on & KEY_START ){
		pl_w->entry_timer2 = 1 ;
		pl_w->entry_timer = 1 ;
		CpSnd_cm_sd_Req( 146, 8 ) ;
	}
	pl_w->entry_timer -- ;
	pl_w->entry_timer2 -- ;
	if( pl_w->entry_timer <= 0 || pl_w->entry_timer2 <= 0 ){
		for( i = pl_w->name_cursor ; i < 3 ; i ++ ) pl_w->rank.name[i] = NAME_SPACE ;
		pl_entry_mv02( pl_w ) ;
		return 1 ;
	}
	return 0 ;
}

/*==============================================================*/
static void ne_flash_sub( PLAYER_WORK *pl_w )
{
	pl_w->blink_timer -- ;
	if( pl_w->blink_timer <= 0 ){
		pl_w->blink_flag ^= 1 ;
		if( pl_w->name_cursor == 5 ) pl_w->blink_timer = 1 ;
		else if( pl_w->blink_flag ) pl_w->blink_timer = 40 ;
		else pl_w->blink_timer = 20 ;
	}
}

/*==============================================================*/
static void ne_flash_reset( PLAYER_WORK *pl_w )
{
	pl_w->blink_timer = 40 ;
	pl_w->blink_flag = 1 ;
}

/*==============================================================*/
static void name_end( PLAYER_WORK *pl_w )
{
	Sint8 i ;

	pl_w->name_cursor = 5 ;
	pl_w->entry_timer = 120 ;
	pl_w->entry_timer2 = 40 ;
	pl_w->blink_timer = 1 ;
	Sys->name_side &= ~pl_w->side_bit ;
	for( i = 0 ; i < 3 ; i ++ ){
#ifdef CVS2_REV2
		if( pl_w->rank.name[i] == NAME_END || !( pl_w->name_flag & 1 << i ) ){
#else
		if( pl_w->rank.name[i] == NAME_CURSOR || pl_w->rank.name[i] == NAME_END || !( pl_w->name_flag & 1 << i ) ){
#endif
			pl_w->rank.name[i] = NAME_SPACE ;
		}
	}
	pl_w->rank.name[3] = NAME_SPACE ;
}

/*==============================================================*/
static void rename_sub( PLAYER_WORK *pl_w )
{
	if( Rnd() & 1 ){
		pl_w->rank.name[0] = 2 ;
		pl_w->rank.name[1] = 0 ;
		pl_w->rank.name[2] = 15 ;
	} else {
		pl_w->rank.name[0] = 2 ;
		pl_w->rank.name[1] = 14 ;
		pl_w->rank.name[2] = 12 ;
	}
	pl_w->rank.name[3] = NAME_SPACE ;
	pl_w->name_flag = 7 ;
}

/*==============================================================*/
static void rename_sub2( PLAYER_WORK *pl_w, Sint8 no )
{
	Sint8 i ;

	for( i = 0 ; i < 3 ; i ++ ) pl_w->rank.name[i] = name_rep_tbl[no - NAME_NG_DEF][i] ;
	pl_w->rank.name[3] = NAME_SPACE ;
	pl_w->name_flag = 7 ;
}

/*==============================================================*/
static void slang_check( PLAYER_WORK *pl_w )
{
	Sint8 i, j, n ;

	for( i = 0 ; i < NAME_NG_NUM ; i ++ ){
		n = 0 ;
		if( i >= NAME_NG_DEF ){
			for( j = 0 ; j < 3 ; j ++ ){
				if( name_ng_tbl[i][j] == pl_w->rank.name[j] ) n ++ ;
				else break ;
			}
			if( n == 3 ){
				rename_sub2( pl_w, i ) ;
				return ;
			}
		} else {
			for( j = 0 ; j < 3 ; j ++ ){
				if( name_ng_tbl[i][j] == pl_w->rank.name[j] ) n ++ ;
				else break ;
			}
			if( n == 3 ){
				rename_sub( pl_w ) ;
				return ;
			}
		}
	}
}

/*==============================================================*/
/*			Picking the three letters							*/
/*==============================================================*/
static void pl_entry_mv00( PLAYER_WORK *pl_w )
{
	if( name_time_limit( pl_w ) ) return ;
	if( sw_work[pl_w->pl_index & 1].on & KEY_BUTTON ){
		pl_w->entry_timer2 += 300 ;
		ne_flash_reset( pl_w ) ;
		if( pl_w->name_letter == NAME_BS ){
			pl_w->rank.name[pl_w->name_cursor] = NAME_CURSOR ;
			pl_w->name_cursor -- ;
			if( pl_w->name_cursor < 0 ){
				pl_w->name_cursor = 0 ;
				pl_w->rank.name[pl_w->name_cursor] = 0 ;
			}
			pl_w->name_flag ^= 1 << pl_w->name_cursor ;
			pl_w->name_letter = pl_w->rank.name[pl_w->name_cursor] ;
			CpSnd_cm_sd_Req( 156, 8 ) ;
		} else if( pl_w->name_letter == NAME_END ){
			CpSnd_cm_sd_Req( 146, 8 ) ;
			pl_entry_mv02( pl_w ) ;
		} else {
			CpSnd_cm_sd_Req( 155, 8 ) ;
#ifndef CVS2_REV2
			if( pl_w->rank.name[pl_w->name_cursor] == NAME_CURSOR ) pl_w->rank.name[pl_w->name_cursor] = 0 ;
#endif
			pl_w->name_flag |= 1 << pl_w->name_cursor ;
			pl_w->name_cursor ++ ;
			if( pl_w->name_cursor == 3 ){
				pl_w->rank.name[3] = NAME_END ;
				pl_w->name_letter = 0 ;
			}
		}
	} else {
		if( ( sw_work[pl_w->pl_index & 1].on & ( KEY_UP | KEY_DOWN ) ) || ( sw_work[pl_w->pl_index & 1].rep & ( KEY_UP | KEY_DOWN ) ) ){
			ne_flash_reset( pl_w ) ;
		} else {
			ne_flash_sub( pl_w ) ;
		}
		if( sw_work[pl_w->pl_index & 1].on == KEY_DOWN || sw_work[pl_w->pl_index & 1].rep == KEY_DOWN ){
			CpSnd_cm_sd_Req( 154, 8 ) ;
			pl_w->name_letter ++ ;
#ifndef CVS2_REV2
			if( pl_w->name_letter == NAME_CURSOR ) pl_w->name_letter ++ ;
#endif
			pl_w->name_letter = ( pl_w->name_letter + NAME_LETTERS ) % NAME_LETTERS ;
		}
		if( sw_work[pl_w->pl_index & 1].on == KEY_UP || sw_work[pl_w->pl_index & 1].rep == KEY_UP ){
			CpSnd_cm_sd_Req( 154, 8 ) ;
			pl_w->name_letter -- ;
#ifndef CVS2_REV2
			if( pl_w->name_letter == NAME_CURSOR ) pl_w->name_letter -- ;
#endif
			pl_w->name_letter = ( pl_w->name_letter + NAME_LETTERS ) % NAME_LETTERS ;
		}
		pl_w->rank.name[pl_w->name_cursor] = pl_w->name_letter ;
	}
}

/*==============================================================*/
/*			The last place: back space or end					*/
/*==============================================================*/
static void pl_entry_mv01( PLAYER_WORK *pl_w )
{
	if( name_time_limit( pl_w ) ) return ;
	if( sw_work[pl_w->pl_index & 1].on & KEY_BUTTON ){
		ne_flash_reset( pl_w ) ;
		if( pl_w->name_letter ){
			pl_w->entry_timer2 += 300 ;
			pl_w->rank.name[pl_w->name_cursor] = NAME_SPACE ;
			pl_w->name_cursor -- ;
			pl_w->name_letter = pl_w->rank.name[pl_w->name_cursor] ;
			pl_w->name_flag ^= 1 << pl_w->name_cursor ;
			CpSnd_cm_sd_Req( 156, 8 ) ;
		} else {
			slang_check( pl_w ) ;
			name_end( pl_w ) ;
			CpSnd_cm_sd_Req( 146, 8 ) ;
		}
	} else {
		if( ( sw_work[pl_w->pl_index & 1].on & ( KEY_UP | KEY_DOWN ) ) || ( sw_work[pl_w->pl_index & 1].rep & ( KEY_UP | KEY_DOWN ) ) ){
			ne_flash_reset( pl_w ) ;
		} else {
			ne_flash_sub( pl_w ) ;
		}
		if( sw_work[pl_w->pl_index & 1].on == KEY_DOWN || sw_work[pl_w->pl_index & 1].rep == KEY_DOWN ){
			CpSnd_cm_sd_Req( 154, 8 ) ;
			pl_w->name_letter ++ ;
		}
		if( sw_work[pl_w->pl_index & 1].on == KEY_UP || sw_work[pl_w->pl_index & 1].rep == KEY_UP ){
			CpSnd_cm_sd_Req( 154, 8 ) ;
			pl_w->name_letter -- ;
		}
		pl_w->name_letter &= 1 ;
		pl_w->rank.name[3] = NAME_END - pl_w->name_letter ;
	}
}

/*==============================================================*/
static void pl_entry_mv02( PLAYER_WORK *pl_w )
{
	if( pl_w->name_flag ) slang_check( pl_w ) ;
	else rename_sub( pl_w ) ;
	name_end( pl_w ) ;
}

/*==============================================================*/
/*			The name shown done; then it goes in the			*/
/*			rankings											*/
/*==============================================================*/
static void pl_entry_mv03( PLAYER_WORK *pl_w )
{
	Sint8 i ;
	Sint32 kind ;

	pl_w->entry_timer -- ;
	if( pl_w->entry_timer == 0 ){
		pl_w->entry_routine_1 = ENTRY_OVER ;
		pl_w->entry_routine_2 = 0 ;
		pl_w->name_cursor = 0 ;
		pl_w->blink_flag = 0 ;
		pl_w->entry_timer = 60 ;
		pl_w->entry_timer2 = 0 ;
		pl_w->name_letter = 0 ;
		for( i = 0 ; i < 4 ; i ++ ){
			if( pl_w->rank.name[i] == NAME_END || pl_w->rank.name[i] == NAME_BS ) pl_w->rank.name[i] = NAME_SPACE ;
			kind = Sys->battle_type ;
#ifdef TARGET_DC
			if( Sys->home_mode != HOME_SURVIVAL ){
				if( pl_w->score_rank < 10 ){
					rank_data[kind][pl_w->score_rank].name[0] = pl_w->rank.name[0] ;
					rank_data[kind][pl_w->score_rank].name[1] = pl_w->rank.name[1] ;
					rank_data[kind][pl_w->score_rank].name[2] = pl_w->rank.name[2] ;
					rank_data[kind][pl_w->score_rank].new_flag = 1 ;
				}
				if( pl_w->win_rank < 10 ){
					rank_data[kind + 3][pl_w->win_rank].name[0] = pl_w->rank.name[0] ;
					rank_data[kind + 3][pl_w->win_rank].name[1] = pl_w->rank.name[1] ;
					rank_data[kind + 3][pl_w->win_rank].name[2] = pl_w->rank.name[2] ;
					rank_data[kind + 3][pl_w->win_rank].new_flag = 1 ;
				}
			} else {
				/* survival's ranking */
				rank_data[kind + 6][pl_w->best_rank].name[0] = pl_w->rank.name[0] ;
				rank_data[kind + 6][pl_w->best_rank].name[1] = pl_w->rank.name[1] ;
				rank_data[kind + 6][pl_w->best_rank].name[2] = pl_w->rank.name[2] ;
				rank_data[kind + 6][pl_w->best_rank].new_flag = 1 ;
			}
#else
			if( pl_w->score_rank < 10 ){
				rank_data[kind][pl_w->score_rank].name[0] = pl_w->rank.name[0] ;
				rank_data[kind][pl_w->score_rank].name[1] = pl_w->rank.name[1] ;
				rank_data[kind][pl_w->score_rank].name[2] = pl_w->rank.name[2] ;
				rank_data[kind][pl_w->score_rank].new_flag = 1 ;
			}
			if( pl_w->win_rank < 10 ){
				rank_data[kind + 3][pl_w->win_rank].name[0] = pl_w->rank.name[0] ;
				rank_data[kind + 3][pl_w->win_rank].name[1] = pl_w->rank.name[1] ;
				rank_data[kind + 3][pl_w->win_rank].name[2] = pl_w->rank.name[2] ;
				rank_data[kind + 3][pl_w->win_rank].new_flag = 1 ;
			}
#endif
		}
	} else {
		if( pl_w->entry_timer2 ) pl_w->entry_timer2 -- ;
		if( pl_w->entry_timer2 > 0 ) ne_flash_sub( pl_w ) ;
		else ne_flash_reset( pl_w ) ;
	}
}

/*--------------------------------------------------------------*/
static void pl_over( PLAYER_WORK *pl_w )
{
	int x ;

	if( pl_w->pl_index == 1 ) x = 436 ;
	else x = 78 ;
	GTrPrint( x, Sys->disp_line, 9, "GAME OVER" ) ;
	pl_w->entry_timer -- ;
	if( !pl_w->entry_timer || ( sw_work[pl_w->pl_index & 1].now & KEY_START ) ){
		pl_w->entry_routine_1 = ENTRY_WAIT ;
		pl_w->entry_routine_2 = 0 ;
		pl_w->entry_timer = 0 ;
		pl_w->entry_timer2 = 0 ;
		to_game_init( pl_w ) ;
		Sys->entry_side -= pl_w->side_bit ;
	}
}

/****************************************************************/
/*			A side's entry, as it starts the game				*/
/****************************************************************/
void to_game_init( PLAYER_WORK *pl_w )
{
	pl_w->code_flag = 0 ;
	pl_w->cont_cnt = 0 ;
	pl_w->unk_4de = 1 ;
	pl_w->score_rank = 10 ;
	pl_w->win_rank = 10 ;
	pl_w->vs_record[0] = 0 ;
	pl_w->vs_record[1] = 0 ;
	pl_w->vs_record[2] = 0 ;
	pl_w->score = 0 ;
	pl_w->gp_point = 100000 ;
	pl_w->win_cnt = 0 ;
	pl_w->game_flag = 0 ;
	pl_w->stage_cnt = 0 ;
	pl_w->first_dm_cnt = 0 ;
	pl_w->chouhatsu_cnt = 0 ;
	pl_w->judge_flag = 0 ;
#ifdef TARGET_DC
	pl_w->surv_win_cnt = 0 ;
#endif
	Sys->sa_finish[pl_w->pl_index] = 0 ;
	Sys->big_finish[pl_w->pl_index] = 0 ;
	Sys->k_finish[pl_w->pl_index] = 0 ;
	Sys->cpu_finish[pl_w->pl_index] = 0 ;
	BossModeCk( pl_w ) ;
}

/*==============================================================*/
static void to_continue_init( PLAYER_WORK *pl_w )
{
	if( ++ pl_w->cont_cnt > 9 ) pl_w->cont_cnt = 9 ;
	pl_w->rank.win_cnt = 0 ;
	pl_w->gp_point = pl_w->cont_gp_point ;
	pl_w->win_cnt = 0 ;
#ifdef TARGET_DC
	pl_w->surv_win_cnt = 0 ;
#endif
	cont_nando( pl_w ) ;
}

/*==============================================================*/
/*			The side joins the game								*/
/*==============================================================*/
static void entry_start( PLAYER_WORK *pl_w )
{
	Sys->entry_side |= pl_w->side_bit ;
	Sys->new_side |= pl_w->side_bit ;
	Sys->entry_flag = 1 ;
	Sys->join_step = 0 ;
	Sys->join_flag = 1 ;
	pl_w->entry_routine_1 = ENTRY_PLAY ;
	pl_w->entry_routine_2 = 0 ;
}

/*==============================================================*/
static void cont_init( PLAYER_WORK *pl_w )
{
	pl_w->entry_routine_1 = ENTRY_CONT ;
	pl_w->entry_routine_2 = 0 ;
	pl_w->entry_timer = 10 ;
	pl_w->entry_timer2 = 80 ;
}

/*==============================================================*/
static void name_init( PLAYER_WORK *pl_w )
{
	pl_w->entry_routine_1 = ENTRY_NAME ;
	pl_w->entry_routine_2 = 0 ;
	pl_w->cont_cnt = 0 ;
	pl_w->score_rank = 10 ;
	pl_w->win_rank = 10 ;
}
