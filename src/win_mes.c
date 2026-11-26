/* The win scene after a match won: the winner's words, then the next match, the continue or the hidden
   fighter; and the bosses, a hidden fighter after the fourth match and the last boss after the fifth. */
#include "system.h"
#include "work.h"
#include "scr.h"
#include "player.h"
#include "font.h"
#ifdef TARGET_DC
#include "dc.h"
#endif

extern Sint32 Dm20_set( void ) ;
#ifdef TARGET_DC
extern SW_WORK net_game_sw[2] ;	/* each side's keys in the network game */
#endif
extern const Uint8 pl_sex_tbl[] ;	/* by character: 1 a woman; picks the line's colour */
extern void *memcpy( void *s1, const void *s2, unsigned long n ) ;
extern void *memset( void *s, int c, unsigned long n ) ;
extern unsigned long strlen( const char *s ) ;
extern char *strcpy( char *s1, const char *s2 ) ;
extern void Dm06_set( void ) ;
Sint16 win_mes_kind ;	/* the winner's words: 0 to its partner, 1 about a boss, 2 its own */
static Sint16 win_mes_lines ;	/* their lines, 1 or 2 */
static Sint16 win_mes_chr ;	/* the partner or boss they are about */
static Sint32 *win_mes_tbl ;	/* their lines, from the file's start */
static Sint8 win_mes_step ;
static Sint16 win_mes_timer ;	/* the frames to the next letters */
static Sint16 win_mes_len[2] ;	/* each line's letters */
static Sint16 win_mes_cnt[2] ;	/* and those shown */
static char win_mes_str0[80], win_mes_str1[80] ;	/* the lines as far as shown */
static char *win_mes_dst0, *win_mes_src0, *win_mes_dst1, *win_mes_src1 ;
static Sint8 win_mes_end ;	/* the words are all shown */
/* the home game's screens after a match (play_end.c); unused on the arcade */
char end_str0[16], end_str1[16] ;	/* each side's line */
Sint8 end_cursor ;	/* the menu's choice */
Float end_step ;	/* the cursor's step down, a line at a time */

/* the head of the country's file of the winners' words */
typedef struct {
	Sint32	mes ;	/* 000: each character's messages' tables of lines, from the file's start */
	Sint32	lines ;	/* 004: each character's messages' counts of lines */
	Sint32	no ;	/* 008: the message about another character: from 8 a boss, from 56 a partner */
} WIN_HEAD ;
#ifdef CVS2_REV2
#define MES_ADRS	RAM_ADRS( 0x0c800000 )
#else
#define MES_ADRS	RAM_ADRS( 0x0c8b0000 )
#endif
#define win_head	( ( WIN_HEAD * )MES_ADRS )
/* the head as words: [0] the messages' tables, [1] their counts of lines (WIN_HEAD's mes and lines) */
#define MES_TBL	( ( Sint32 * )MES_ADRS )

#ifdef CVS2_REV2
extern int groove_snk_ck( int side, int groove ) ;	/* s_play.c: 1 for an SNK groove */
#else
extern int groove_snk_ck( int groove ) ;	/* s_play.c: 1 for an SNK groove */
#endif
extern Sint8 cpu_color_get( int side, int no ) ;	/* s_play.c: a computer member's colour */
extern void play_exit( void ) ;
extern void CpuHereMain( void ) ;	/* sel_join.c: a side joining in the win scene */
void CpuHereCheck( PLAYER_WORK *pl ) ;
void boss_select_set( Sint8 no ) ;
void boss_win_ck( void ) ;
void BossBattleSet( PLAYER_WORK *pl ) ;
void win_main( void ) ;
static void win_demo00( void ) ;
static void win_demo01( void ) ;
static void win_demo02( void ) ;
static void win_demo03( void ) ;
static void win_demo04( void ) ;
static void win_demo05( void ) ;
static void win_demo06( void ) ;
static void win_mes_set( Sint8 chr, Uint16 no ) ;
static char *win_mes_get( Sint8 no ) ;
static void win_mes_main( int flag ) ;

/* by the winner, its partner's line's colour when the partner is Chang */
static Uint8 win_col_tbl[PL_MAX] = {
	7, 7, 7, 7, 7, 11, 7, 11,
	7, 11, 7, 7, 7, 7, 7, 7,
	11, 7, 11, 7, 7, 11, 7, 7,
	11, 11, 11, 7, 7, 11, 11, 7,
	7, 11, 7, 11, 11, 7, 11, 11,
	11, 11, 11, 7, 7, 7, 7, 7,
} ;

/*==============================================================*/
/*			The bosses: a hidden fighter after the fourth		*/
/*			match, and the last boss after the fifth			*/
/*==============================================================*/
/* a hidden fighter for the fifth match, when a side has played well enough */
void CpuHereCheck( PLAYER_WORK *pl )
{
	PLAYER_WORK *em ;
	int chr, i ;

	Sys->boss_flag = 0 ;
	if( Sys->code_flag ) return ;
	if( pl->code_flag ) goto end ;
	em = pl->em_w ;
	if( pl->game_flag & 1 ){
		if( pl->game_flag & 64 ) return ;
		stage_no = Sys->boss_stage ;
	} else {
		if( Sys->scene_no != 2 ) return ;
#ifdef TARGET_DC
		if( Sys->home_mode ) return ;
#endif
		if( Sys->winner == -1 ) return ;
		if( Sys->play_side == 3 ) return ;
		if( Sys->talk_fight_flag ) return ;
		if( pl->stage_cnt != 4 ) return ;
		if( pl->cpu_flag ) return ;
		if( pl->game_flag & 64 ) return ;
		if( pl->judge_flag ) return ;
		if( pl->first_dm_cnt > 5 ) return ;
		if( Sys->cpu_finish[pl->pl_index] > 2 ) return ;
		if( !pl->chouhatsu_cnt ) Sys->boss_type = Rnd() & 3 ;
		else Sys->boss_type = ( pl->chouhatsu_cnt - 1 ) & 3 ;
		Sys->boss_stage = stage_no ;
	}
	chr = Sys->boss_type & 1 ? PL_GEESE : PL_BISON ;
	Sys->boss_flag = 1 ;
	em->groove = Rnd() % 6 ;
#ifdef CVS2_REV2
	em->snk_groove = groove_snk_ck( em->pl_index, em->groove ) ;
#else
	em->snk_groove = groove_snk_ck( em->groove ) ;
#endif
	em->team_cnt = 1 ;
	em->team_order[0] = 0 ;
	em->team_pl_type[0] = chr ;
	if( Sys->battle_type == BATTLE_SINGLE ) em->team_ratio[0] = 1 ;
	else em->team_ratio[0] = 3 ;
	em->team_color[0] = cpu_color_get( em->pl_index, 0 ) ;
	for( i = 1 ; i < 4 ; i ++ ){
		em->team_order[i] = -1 ;
		em->team_pl_type[i] = -1 ;
		em->team_ratio[i] = 0 ;
		em->team_color[i] = 0 ;
	}
end :
	;
}

/* the last boss no (as boss_tbl) straight after the fourth match, for the side that started
   alone; unused, and empty on the arcade */
void boss_select_set( Sint8 no )
{
#ifdef TARGET_DC
	PLAYER_WORK *w ;

	if( Sys->winner == -1 ) return ;
	if( Sys->vs_flag ) return ;
	if( Sys->boss_flag ) return ;
	if( Sys->play_side == 3 ) return ;
	if( !Sys->play_side ) return ;
	if( !Sys->win_side ) return ;
	if( Sys->code_flag ) return ;
	w = Sys->entry_side == 1 ? &pl_work[0] : &pl_work[1] ;
	if( w->code_flag ) return ;
	if( w->stage_cnt != 4 ) return ;
	if( w->cpu_flag ) return ;
	w->game_flag |= 1 ;
	w->game_flag |= 2 ;
	w->game_flag |= 64 ;
	w->game_flag |= 32 ;
	switch( no ){
	case 0 :
		Sys->talk_fight_flag = 1 ;
		break ;
	case 1 :
		Sys->talk_fight_flag = 1 ;
		break ;
	case 2 :
		Sys->talk_fight_flag = 2 ;
		break ;
	case 3 :
		Sys->talk_fight_flag = 2 ;
		break ;
	}
	Sys->talk_no = no ;
	Sys->ending_flag = 0 ;
	Sys->boss_select_flag = 1 ;
#endif
}

/* the last boss, when the winner has played well enough: 2 the stronger one */
void boss_win_ck( void )
{
	PLAYER_WORK *w ;
	int n, chr ;

	Sys->talk_fight_flag = 0 ;
	if( Sys->scene_no != 2 ) return ;
	if( Sys->code_flag ) return ;
#ifdef TARGET_DC
	if( Sys->home_mode ) return ;
#endif
	if( Sys->winner == -1 ) return ;
	if( Sys->vs_flag ) return ;
	if( Sys->boss_flag ) return ;
	w = &pl_work[Sys->winner] ;
	if( w->code_flag ) return ;
	if( Sys->stage_cnt != 4 ) return ;
	if( w->cpu_flag ) return ;
	if( w->game_flag & 2 ) return ;
	n = 0 ;
	if( w->game_flag & 1 && w->game_flag & 32 ) n ++ ;
	if( w->gp_point + w->score >= 1500000 ) n ++ ;
	if( Sys->big_finish[w->pl_index] >= 1 ) n ++ ;
	if( n >= 2 ){
		Sys->talk_fight_flag = 2 ;
	} else {
		n = 0 ;
		if( w->game_flag & 1 ) n ++ ;
		if( w->gp_point + w->score >= 1000000 ) n ++ ;
		if( Sys->big_finish[w->pl_index] + Sys->sa_finish[w->pl_index] >= 4 || Sys->k_finish[w->pl_index] >= 2 ) n ++ ;
		if( n < 2 ) return ;
		Sys->talk_fight_flag = 1 ;
	}
	if( 0 ) w->game_flag |= 2 ;	/* left out of the build */
	w->game_flag |= 2 ;
	if( Sys->boss_type < 2 ){
		chr = ( Sys->talk_fight_flag == 1 ) ? PL_AKUMA : PL_SHIN_GOUKI ;
	} else {
		chr = ( Sys->talk_fight_flag == 1 ) ? PL_RUGAL : PL_GOD_RUGAL ;
	}
	switch( chr ){
	case 13 :
		Sys->talk_no = 0 ;
		break ;
	case 25 :
		Sys->talk_no = 1 ;
		break ;
	case 45 :
		Sys->talk_no = 2 ;
		break ;
	case 46 :
		Sys->talk_no = 3 ;
		break ;
	}
}

/* the last boss's team: itself alone */
void BossBattleSet( PLAYER_WORK *pl )
{
	static Sint8 boss_tbl[4] = { 13, 25, 45, 46 } ;
	PLAYER_WORK *em ;
	int i ;

	em = pl->em_w ;
	stage_no = Sys->talk_no < 2 ? 8 : 9 ;
	em->groove = Rnd() % 6 ;
#ifdef CVS2_REV2
	em->snk_groove = groove_snk_ck( em->pl_index, em->groove ) ;
#else
	em->snk_groove = groove_snk_ck( em->groove ) ;
#endif
	em->team_cnt = 1 ;
	em->team_order[0] = 0 ;
	em->team_pl_type[0] = boss_tbl[Sys->talk_no & 3] ;
	if( Sys->battle_type == BATTLE_SINGLE ) em->team_ratio[0] = 1 ;
	else em->team_ratio[0] = 3 ;
	em->team_color[0] = cpu_color_get( em->pl_index, 0 ) ;
	for( i = 1 ; i < 4 ; i ++ ){
		em->team_order[i] = -1 ;
		em->team_pl_type[i] = -1 ;
		em->team_ratio[i] = -1 ;
		em->team_color[i] = -1 ;
	}
	if( !Sys->entry_flag ){
		Sys->cpu_difficulty = 7 ;
		nando_init() ;
	}
}

/*==============================================================*/
/*			The win scene: the winner's words, then the next	*/
/*			match, the continue, or the hidden fighter			*/
/*==============================================================*/
void win_main( void )
{
	static void ( *win_jmp[7] )( void ) = {
		win_demo00, win_demo01, win_demo02, win_demo03, win_demo04, win_demo05, win_demo06,
	} ;

	win_jmp[Sys->routine_1]() ;
}

/* the scene's files and music, and the winner's words picked */
static void win_demo00( void )
{
	PLAYER_WORK *w ;
	Sint8 *no_tbl ;
	Sint8 i ;
	int chr, n, key ;

#ifdef CVS2_REV2
	if( LoadBusyCheck() ) return ;
#endif
	Palette_Init() ;
	Texture_Init() ;
	Work_init_all() ;
	cam_init( 0 ) ;
	back_color_set( 0 ) ;
	light_set( 0 ) ;
	fog_init( 0 ) ;
	if( Sys->low_mem ){
#ifdef CVS2_REV2
		memcpy( ( void * )MES_ADRS, ( void * )RAM_ADRS( 0x0c500000 ), 0x190000 ) ;
#endif
		scene_load( SCENE_RESULT_1 ) ;
		scene_load( SCENE_COMMON ) ;
		if( Sys->code_flag || !Sys->cont_enable || !Sys->play_side || Sys->event_flag ){
			scene_load( SCENE_RESULT_2 ) ;
			ex_sound_load2() ;
		}
#ifdef CVS2_REV2
		if( Sys->play_side && !Sys->event_flag ){
			scene_file_req( SCENE_VS ) ;
			scene_file_req( SCENE_STAGE ) ;
			load_req_player_face( 1 << ( 1 - Sys->winner ) ) ;
		}
#ifdef TARGET_DC
		else if( Sys->cont_select ) scene_file_req( SCENE_VS ) ;
#endif
#else
		country_file_req() ;
#endif
#ifdef TARGET_US
		Sys->routine_1 ++ ;	/* the US disc's steps on in each arm */
#endif
	} else {
		scene_file_set( SCENE_RESULT_1 ) ;
		scene_load( SCENE_COMMON ) ;
		if( Sys->code_flag || !Sys->cont_enable || !Sys->play_side || Sys->event_flag ){
			scene_file_set( SCENE_RESULT_2 ) ;
			ex_sound_load2() ;
		}
		country_file_load() ;
#ifdef TARGET_US
		Sys->routine_1 ++ ;
#endif
	}
#ifndef TARGET_US
	Sys->routine_1 ++ ;
#endif
	Sys->timer3 = 0 ;
	Sys->timer4 = 0 ;
	Sys->entry_stop = 1 ;
	if( !Sys->play_side || Sys->event_flag ) Sys->name_stop = 1 ;
	fade_set( 0, 32, 5 ) ;
	Dm06_set() ;
#ifdef TARGET_DC
	if( Sys->play_side && Sys->play_side != 3 && !Sys->home_mode ){
		w = ( Sys->play_side == 1 ) ? &pl_work[0] : &pl_work[1] ;
		if( w->stage_cnt == 4 ) n = BGM_WIN4 ;
		else n = Rnd() % 3 + BGM_WIN1 ;
	} else n = Rnd() % 3 + BGM_WIN1 ;
	bgm_load( n ) ;
#else
	if( Sys->play_side && Sys->play_side != 3 ){
		w = ( Sys->play_side == 1 ) ? &pl_work[0] : &pl_work[1] ;
		if( w->stage_cnt == 4 ) n = BGM_WIN4 ;
		else n = Rnd() % 3 + BGM_WIN1 ;
	} else n = Rnd() % 3 + BGM_WIN1 ;
	bgm_req( n ) ;
#endif
	win_mes_step = win_mes_end = 0 ;
	do {	/* the message picked: a once-through block, left by break */
		n = Rnd() & 7 ;
		w = &pl_work[Sys->winner] ;
		chr = w->team_pl_type[w->team_order[w->team_no]] ;
		key = MES_TBL[2] ;	/* the head's offset of the words about others */
		no_tbl = ( Sint8 * )( key + MES_ADRS ) ;
#ifdef TARGET_DC
		if( Sys->home_mode != HOME_NETWORK ) key = w->side_sw->now & KEY_BUTTON ;
		else key = net_game_sw[Sys->winner].now & KEY_BUTTON ;
#else
		if( !Sys->country ) key = w->side_sw->now & KEY_BUTTON ;
		else goto mes_win ;
#endif
		if( key ){
			if( key == KEY_LP ) n = 0 ;
			if( key == KEY_MP ) n = 1 ;
			if( key == KEY_LK ) n = 2 ;
			if( key == KEY_MK ) n = 3 ;
			if( key == ( KEY_LP | KEY_MP ) ) n = 4 ;
			if( key == ( KEY_LK | KEY_MK ) ) n = 5 ;
			if( key == ( KEY_LP | KEY_LK ) ) n = 6 ;
			if( key == ( KEY_MP | KEY_MK ) ) n = 7 ;
			if( key == KEY_HP ) n = 8 ;
			if( key == KEY_HK ) n = 9 ;
		}
		switch( chr ){
		case 13 :
			if( Rnd() & 1 || n == 8 ) goto mes_boss ;
			goto mes_win ;
		case 15 :
		case 31 :
		case 45 :
		case 46 :
			goto mes_win ;
		}
		if( w->team_cnt == 1 || Sys->battle_type == BATTLE_SINGLE ){
			if( !key ) goto mes_win ;
			if( Rnd() & 1 || n == 8 ) goto mes_boss ;
			goto mes_win ;
		}
		if( n == 8 ) goto mes_boss ;
		if( n == 9 ) goto mes_pair ;
		if( key ) goto mes_win ;
		win_mes_kind = Rnd() % 3 ;
		if( win_mes_kind == 1 ) goto mes_boss ;
		if( win_mes_kind == 2 ) goto mes_win ;
	mes_pair :
		win_mes_kind = 0 ;
		i = ( w->team_no + 1 ) % w->team_cnt ;
		n = w->team_pl_type[w->team_order[i]] ;
		if( n == 15 || n == 31 || n == 45 || n == 46 ) goto mes_win ;
		win_mes_set( chr, *( n + 56 + no_tbl ) ) ;
		win_mes_chr = n ;
		break ;
	mes_win :
		n &= 7 ;
		win_mes_kind = 2 ;
		win_mes_set( chr, n ) ;
		break ;
	mes_boss :
		n = Sys->lose_pl_type ;
		win_mes_kind = 1 ;
		win_mes_chr = n ;
		win_mes_set( chr, *( n + 8 + no_tbl ) ) ;
	} while( 0 ) ;
#ifdef TARGET_DC
	if( Sys->home_mode == HOME_NETWORK ) net_flag_set( 0 ) ;
#endif
	nfInit( 0 ) ;
	Work_move( 5 ) ;
	SysTransSet( scene_disp_e ) ;
}

/* the fade in, and two seconds; the hidden fighter's challenge next */
static void win_demo01( void )
{
	PLAYER_WORK *w ;

#ifdef TARGET_DC
	if( Sys->home_mode == HOME_NETWORK ){
		switch( match_IO_read() ){
		case 1 :
			match_IO_get() ;
			break ;
		case 0 :
			SysTransSet( scene_disp_e ) ;
			return ;
		case -1 :
			ret_lobby_init( 0 ) ;
			return ;
		}
	}
#endif
	if( Sys->join_flag ) return ;
	Sys->timer3 ++ ;
	if( Sys->boss_flag ) Sys->entry_stop = 1 ;
	if( !Sys->play_side || Sys->event_flag ){
		Sys->entry_stop = 1 ;
		Sys->name_stop = 1 ;
	} else Sys->entry_stop = 0 ;
	if( !fade_cnt() ){
#ifdef TARGET_DC
		if( Sys->home_mode != HOME_NETWORK && entry_sw_ck() ) Sys->timer3 = 119 ;
#else
		if( entry_sw_ck() ) Sys->timer3 = 119 ;
#endif
		if( Sys->timer3 == 120 ){
			Sys->routine_1 ++ ;
			Sys->timer4 = 900 ;
			if( !Sys->code_flag ){
				if( Sys->play_side && !Sys->event_flag ) Sys->entry_stop = 0 ;
			}
			if( Sys->boss_flag ){
				w = Sys->play_side == 1 ? &pl_work[0] : &pl_work[1] ;
				if( !( w->game_flag & 1 ) && !w->code_flag ){
					w->game_flag |= 1 ;
					Sys->routine_1 = 5 ;
					Sys->entry_stop = 1 ;
					Sys->join_step = 0 ;
					Sys->join_flag = 0 ;
				}
			}
		}
	}
	Work_move( 5 ) ;
	SysTransSet( scene_disp_e ) ;
}

/* the words, then the next match, the continue or the game's end */
static void win_demo02( void )
{
#ifdef TARGET_DC
	if( Sys->home_mode == HOME_NETWORK ){
		switch( match_IO_read() ){
		case 1 :
			match_IO_get() ;
			break ;
		case 0 :
			win_mes_main( 0 ) ;
			SysTransSet( scene_disp_e ) ;
			return ;
		case -1 :
			ret_lobby_init( 0 ) ;
			return ;
		}
	}
#endif
	if( Sys->join_flag ) return ;
	if( !Sys->play_side || Sys->event_flag ){
		Sys->entry_stop = 1 ;
		Sys->name_stop = 1 ;
	} else Sys->entry_stop = 0 ;
	if( win_mes_end && entry_sw_ck() ) Sys->timer4 = 4 ;
	if( -- Sys->timer4 < 0 ){
		if( Sys->play_side ) Sys->routine_1 ++ ;
		else {
			if( Sys->code_flag ){
				Sys->scene_no = 5 ;
				Sys->routine_0 = 1 ;
				Sys->routine_1 = 0 ;
			} else {
				if( Sys->cont_enable ) Sys->scene_no = 3 ;
				else Sys->scene_no = 5 ;
				Sys->routine_0 = Sys->routine_1 = 0 ;
			}
			Sys->straight_cnt = 0 ;
		}
	}
	win_mes_main( 1 ) ;
	Work_move( 5 ) ;
	SysTransSet( scene_disp_e ) ;
}

/* a player won: the words a while longer */
static void win_demo03( void )
{
#ifdef TARGET_DC
	if( Sys->home_mode == HOME_NETWORK ){
		switch( match_IO_read() ){
		case 1 :
			match_IO_get() ;
			break ;
		case 0 :
			win_mes_main( 0 ) ;
			SysTransSet( scene_disp_e ) ;
			return ;
		case -1 :
			ret_lobby_init( 0 ) ;
			return ;
		}
	}
#endif
	if( Sys->join_flag ) return ;
	if( !Sys->play_side || Sys->event_flag ){
		Sys->entry_stop = 1 ;
		Sys->name_stop = 1 ;
	} else Sys->entry_stop = 0 ;
	Sys->timer3 ++ ;
#ifdef TARGET_DC
	if( Sys->timer3 == 300 ) bgm_load( BGM_NOIS ) ;
	if( entry_sw_ck() || Sys->timer3 == 350 ){
		Sys->routine_2 = 0 ;
		Sys->entry_stop = 1 ;
		Sys->routine_1 ++ ;
		Work_move( 5 ) ;
		SysTransSet( scene_disp_e ) ;
		if( Sys->home_mode == HOME_NETWORK ) net_flag_set( 1 ) ;
		return ;
	}
	win_mes_main( 1 ) ;
	Work_move( 5 ) ;
	SysTransSet( scene_disp_e ) ;
#else
	if( Sys->timer3 == 300 ) bgm_req( BGM_NOIS ) ;
	if( entry_sw_ck() || Sys->timer3 == 350 ){
		Sys->routine_2 = 0 ;
		Sys->entry_stop = 1 ;
		Sys->routine_1 ++ ;
	} else win_mes_main( 1 ) ;
	Work_move( 5 ) ;
	SysTransSet( scene_disp_e ) ;
#endif
}

/* the fade out, then the next match */
static void win_demo04( void )
{
	PLAYER_WORK *w ;

	if( !Sys->routine_2 ){
		fade_set( 0, 0, 6 ) ;
		Sys->routine_2 ++ ;
		Sys->timer5 = 39 ;
	} else if( Sys->routine_2 == 1 ){
		if( -- Sys->timer5 < 0 ) Sys->routine_2 ++ ;
	} else {
		w = &pl_work[Sys->winner] ;
		w->team_order[0] = 0 ;
		w->team_order[1] = 1 ;
		w->team_order[2] = 2 ;
		Work_init_all() ;
#ifdef TARGET_DC
		if( Sys->home_mode == HOME_NETWORK ){
			Sys->routine_0 = 6 ;
			Sys->routine_1 = 0 ;
			if( Sys->net_next_game ) play_exit() ;
		} else {
			Sys->routine_0 = 0 ;
			Sys->routine_1 = 0 ;
		}
#else
		Sys->routine_0 = 0 ;
		Sys->routine_1 = 0 ;
#endif
		Sys->routine_2 = 0 ;
		Sys->timer3 = 0 ;
		Sys->timer4 = 0 ;
		Sys->timer5 = 0 ;
		Sys->entry_stop = 1 ;
		sdStreamStopN() ;
	}
	Work_move( 5 ) ;
	SysTransSet( scene_disp_e ) ;
}

/* the hidden fighter's challenge */
static void win_demo05( void )
{
	Work_move( 5 ) ;
	SysTransSet( scene_disp_e ) ;
	CpuHereMain() ;
}

/* its talk */
static void win_demo06( void )
{
	if( Dm20_set() ) Sys->routine_1 = 4 ;
}

/* a character's message no: its lines and their count */
static void win_mes_set( Sint8 chr, Uint16 no )
{
	Sint32 * volatile top, *tbl ;	/* top: kept in the frame */
	Sint32 ofs ;
	Sint8 *cnt ;

	tbl = ( Sint32 * )( MES_TBL[0] + MES_ADRS ) ;
	top = tbl ;
	ofs = top[chr] ;
	tbl = ( Sint32 * )( ofs + MES_ADRS ) ;
	ofs = tbl[no] ;
	win_mes_tbl = tbl = ( Sint32 * )( ofs + MES_ADRS ) ;
	tbl = ( Sint32 * )( MES_TBL[1] + MES_ADRS ) ;
	ofs = tbl[chr] ;
	cnt = ( Sint8 * )( ofs + MES_ADRS ) ;
	win_mes_lines = cnt[no] ;
}

/* its line no */
static char *win_mes_get( Sint8 no )
{
	char *str ;

	str = ( char * )win_mes_tbl[no] ;
	str += MES_ADRS ;
	return str ;
}

/* the message, a letter at a time (two in Japan), then all of it at Start */
static void win_mes_main( int flag )
{
	PLAYER_WORK *w ;
	char *src ;
	int col, i, n, chr ;
	char str[80] ;

	w = &pl_work[Sys->winner] ;
	col = pl_sex_tbl[w->team_pl_type[w->team_order[w->team_no]]] ;
	if( Sys->timer3 < 120 ) return ;
	switch( win_mes_step ){
	case 0 :
#ifdef CVS2_REV2
		memset( win_mes_str0, 0, sizeof( win_mes_str0 ) ) ;
		memset( win_mes_str1, 0, sizeof( win_mes_str1 ) ) ;
		if( !flag ) break ;
		win_mes_step ++ ;
#else
		if( !flag ) break ;
		win_mes_step ++ ;
		memset( win_mes_str0, 0, sizeof( win_mes_str0 ) ) ;
		memset( win_mes_str1, 0, sizeof( win_mes_str1 ) ) ;
#endif
		win_mes_timer = 0 ;
		win_mes_cnt[0] = win_mes_cnt[1] = 0 ;
		win_mes_dst0 = win_mes_str0 ;
		win_mes_dst1 = win_mes_str1 ;
		switch( win_mes_kind ){
		case 0 :
			src = win_mes_get( 0 ) ;
			win_mes_len[0] = strlen( src ) ;
			win_mes_src0 = src ;
			src = win_mes_get( 1 ) ;
			win_mes_len[1] = strlen( src ) ;
			win_mes_src1 = src ;
			break ;
		case 1 :
		case 2 :
			src = win_mes_get( 0 ) ;
			win_mes_len[0] = strlen( src ) ;
			win_mes_src0 = src ;
			if( win_mes_lines == 2 ){
				src = win_mes_get( 1 ) ;
				win_mes_len[1] = strlen( src ) ;
				win_mes_src1 = src ;
			} else win_mes_len[1] = 0 ;
			break ;
		}
	case 1 :
		if( flag ){
			if( entry_sw_ck() ){
				win_mes_step = 4 ;
				break ;
			}
			win_mes_timer -- ;
		}
		if( win_mes_timer <= 0 ){
#ifdef TARGET_DC
			win_mes_timer = 4 ;
			for( i = 0 ; i < 2 ; i ++ ){
				if( win_mes_len[0] == win_mes_cnt[0] ){
					win_mes_step ++ ;
					break ;
				} else {
					*win_mes_dst0 ++ = *win_mes_src0 ++ ;
					win_mes_cnt[0] ++ ;
					if( win_mes_dst0[-1] == ' ' ) break ;
				}
			}
#else
			if( !Sys->country ){
				win_mes_timer = 4 ;
				for( i = 0 ; i < 2 ; i ++ ){
					if( win_mes_len[0] == win_mes_cnt[0] ){
						win_mes_step ++ ;
						break ;
					} else {
						*win_mes_dst0 ++ = *win_mes_src0 ++ ;
						win_mes_cnt[0] ++ ;
						if( win_mes_dst0[-1] == ' ' ) break ;
					}
				}
			} else {
				win_mes_timer = 2 ;
				if( win_mes_len[0] == win_mes_cnt[0] ) win_mes_step ++ ;
				else {
					*win_mes_dst0 ++ = *win_mes_src0 ++ ;
					win_mes_cnt[0] ++ ;
				}
			}
#endif
		}
		break ;
	case 2 :
		if( flag ){
			if( entry_sw_ck() ){
				win_mes_step = 4 ;
				break ;
			}
			win_mes_timer -- ;
		}
		if( win_mes_timer <= 0 ){
#ifdef TARGET_DC
			win_mes_timer = 4 ;
			for( i = 0 ; i < 2 ; i ++ ){
				if( win_mes_len[1] == win_mes_cnt[1] ){
					win_mes_step ++ ;
					break ;
				} else {
					*win_mes_dst1 ++ = *win_mes_src1 ++ ;
					win_mes_cnt[1] ++ ;
					if( win_mes_dst1[-1] == ' ' ) break ;
				}
			}
#else
			if( !Sys->country ){
				win_mes_timer = 4 ;
				for( i = 0 ; i < 2 ; i ++ ){
					if( win_mes_len[1] == win_mes_cnt[1] ){
						win_mes_step ++ ;
						break ;
					} else {
						*win_mes_dst1 ++ = *win_mes_src1 ++ ;
						win_mes_cnt[1] ++ ;
						if( win_mes_dst1[-1] == ' ' ) break ;
					}
				}
			} else {
				win_mes_timer = 2 ;
				if( win_mes_len[1] == win_mes_cnt[1] ) win_mes_step ++ ;
				else {
					*win_mes_dst1 ++ = *win_mes_src1 ++ ;
					win_mes_cnt[1] ++ ;
				}
			}
#endif
		}
		break ;
	case 3 :
		win_mes_end = 1 ;
		break ;
	case 4 :
		for( i = win_mes_cnt[0] ; i < win_mes_len[0] ; i ++ ){
			*win_mes_dst0 ++ = *win_mes_src0 ++ ;
			win_mes_cnt[0] ++ ;
		}
		for( i = win_mes_cnt[1] ; i < win_mes_len[1] ; i ++ ){
			*win_mes_dst1 ++ = *win_mes_src1 ++ ;
			win_mes_cnt[1] ++ ;
		}
		win_mes_end = 1 ;
		break ;
	}
#ifdef TARGET_DC
	switch( win_mes_kind ){
	case 0 :
		strcpy( str, win_mes_str0 ) ;
		if( w->team_pl_type[w->team_order[w->team_no]] == PL_CHANG ){
			n = ( w->team_no + 1 ) % w->team_cnt ;
			chr = w->team_pl_type[w->team_order[n]] ;
			if( chr == PL_VEGA || chr == PL_CHANG ) font_col_set( 11 ) ;
			else font_col_set( col * 2 + 6 ) ;
		} else font_col_set( col * 2 + 6 ) ;
		font_print( ( 40 - win_mes_len[0] ) * 5 + 108, 300.0f, 13.0f, str ) ;
		col = pl_sex_tbl[w->team_pl_type[w->team_order[( w->team_no + 1 ) % w->team_cnt]]] ;
		strcpy( str, win_mes_str1 ) ;
		n = ( w->team_no + 1 ) % w->team_cnt ;
		chr = w->team_pl_type[w->team_order[n]] ;
		if( chr == PL_CHANG ) font_col_set( win_col_tbl[w->team_pl_type[w->team_order[w->team_no]]] ) ;
		else font_col_set( col * 2 + 7 ) ;
		font_print( ( 40 - win_mes_len[1] ) * 5 + 154, 380.0f, 13.0f, str ) ;
		break ;
	case 1 :
		strcpy( str, win_mes_str0 ) ;
		font_col_set( col * 2 + 7 ) ;
		if( win_mes_lines == 2 ){
			font_print( ( 40 - win_mes_len[0] ) * 5 + 122, 352.0f, 13.0f, str ) ;
			strcpy( str, win_mes_str1 ) ;
			if( w->team_pl_type[w->team_order[w->team_no]] == PL_CHANG ) font_col_set( 10 ) ;
			font_print( ( 40 - win_mes_len[1] ) * 5 + 122, 386.0f, 13.0f, str ) ;
		} else {
			font_print( ( 40 - win_mes_len[0] ) * 5 + 122, 372.0f, 13.0f, str ) ;
		}
		break ;
	case 2 :
		strcpy( str, win_mes_str0 ) ;
		font_col_set( ( col << 1 ) + 6 ) ;	/* the sex's first colour, as a shift */
		if( win_mes_lines == 2 ){
			font_print( ( 40 - win_mes_len[0] ) * 5 + 122, 354.0f, 13.0f, str ) ;
			strcpy( str, win_mes_str1 ) ;
			if( w->team_pl_type[w->team_order[w->team_no]] == PL_CHANG ) font_col_set( 10 ) ;
			font_print( ( 40 - win_mes_len[1] ) * 5 + 122, 388.0f, 13.0f, str ) ;
		} else {
			font_print( ( 40 - win_mes_len[0] ) * 5 + 122, 372.0f, 13.0f, str ) ;
		}
		break ;
	}
#else
	switch( win_mes_kind ){
	case 0 :
		strcpy( str, win_mes_str0 ) ;
		if( w->team_pl_type[w->team_order[w->team_no]] == PL_CHANG ){
			n = ( w->team_no + 1 ) % w->team_cnt ;
			chr = w->team_pl_type[w->team_order[n]] ;
			if( chr == PL_VEGA || chr == PL_CHANG ) font_col_set( 11 ) ;
			else font_col_set( col * 2 + 6 ) ;
		} else font_col_set( col * 2 + 6 ) ;
		if( !Sys->country ) font_print( ( 40 - win_mes_len[0] ) * 5 + 108, 300.0f, 13.0f, str ) ;
		else font_print( 108.0f, 300.0f, 13.0f, str ) ;
		col = pl_sex_tbl[w->team_pl_type[w->team_order[( w->team_no + 1 ) % w->team_cnt]]] ;
		strcpy( str, win_mes_str1 ) ;
		n = ( w->team_no + 1 ) % w->team_cnt ;
		chr = w->team_pl_type[w->team_order[n]] ;
		if( chr == PL_CHANG ) font_col_set( win_col_tbl[w->team_pl_type[w->team_order[w->team_no]]] ) ;
		else font_col_set( col * 2 + 7 ) ;
		if( !Sys->country ) font_print( ( 40 - win_mes_len[1] ) * 5 + 154, 380.0f, 13.0f, str ) ;
		else font_print( 154.0f, 380.0f, 13.0f, str ) ;
		break ;
	case 1 :
		strcpy( str, win_mes_str0 ) ;
		font_col_set( col * 2 + 7 ) ;
		if( win_mes_lines == 2 ){
			if( !Sys->country ) font_print( ( 40 - win_mes_len[0] ) * 5 + 122, 352.0f, 13.0f, str ) ;
			else font_print( 122.0f, 352.0f, 13.0f, str ) ;
			strcpy( str, win_mes_str1 ) ;
			if( w->team_pl_type[w->team_order[w->team_no]] == PL_CHANG ) font_col_set( 10 ) ;
			if( !Sys->country ) font_print( ( 40 - win_mes_len[1] ) * 5 + 122, 386.0f, 13.0f, str ) ;
			else font_print( 122.0f, 386.0f, 13.0f, str ) ;
		} else {
			if( !Sys->country ) font_print( ( 40 - win_mes_len[0] ) * 5 + 122, 372.0f, 13.0f, str ) ;
			else font_print( 122.0f, 372.0f, 13.0f, str ) ;
		}
		break ;
	case 2 :
		strcpy( str, win_mes_str0 ) ;
		font_col_set( ( col << 1 ) + 6 ) ;	/* the sex's first colour, as a shift */
		if( win_mes_lines == 2 ){
			if( !Sys->country ) font_print( ( 40 - win_mes_len[0] ) * 5 + 122, 354.0f, 13.0f, str ) ;
			else font_print( 122.0f, 354.0f, 13.0f, str ) ;
			strcpy( str, win_mes_str1 ) ;
			if( w->team_pl_type[w->team_order[w->team_no]] == PL_CHANG ) font_col_set( 10 ) ;
			if( !Sys->country ) font_print( ( 40 - win_mes_len[1] ) * 5 + 122, 388.0f, 13.0f, str ) ;
			else font_print( 122.0f, 388.0f, 13.0f, str ) ;
		} else {
			if( !Sys->country ) font_print( ( 40 - win_mes_len[0] ) * 5 + 122, 372.0f, 13.0f, str ) ;
			else font_print( 122.0f, 372.0f, 13.0f, str ) ;
		}
		break ;
	}
#endif
}
