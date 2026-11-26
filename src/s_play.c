/* The game's fight scene: the versus screen, each round's set-up, its fight, its finish and bonuses,
   the next round or match, the talks before and after, and the frame of the fight. */
#include "system.h"
#include "work.h"
#include "scr.h"
#include "player.h"
#include "vs.h"
#include "select.h"
#include "call.h"
#include "font.h"
#ifdef TARGET_DC
#include "dc.h"
#endif

extern Sint32 Dm20_set( void ) ;
extern Sint32 end_talk_main( void ) ;
extern Sint32 Dm22_set( void ) ;
extern Sint32 talk3_main( void ) ;
extern Sint32 Dm24_set( void ) ;
extern Sint32 talk5_main( void ) ;
extern void pl_col_init( void ) ;
extern void pl_col_move( void ) ;
extern void sound_unlock( void ) ;
extern int round_end_move( void ) ;
extern void akebono_pull( void ) ;
extern void game_disp( void ) ;	/* the fight drawn */
#ifdef TARGET_DC
extern int sprintf( char *s, const char *format, ... ) ;
extern Sint32 net_cont( void ) ;	/* the network game's continue: 1 back to the title, 3 still choosing, 4 its end */
extern Uint8 net_routine_5 ;
extern Uint8 net_no_outside ;	/* the outside line's number is not dialled */
extern Sint8 net_my_side ;	/* in a network game, the side that is this console's */
extern void TrainingWorkSet( void ) ;	/* the training's settings put in place */
extern void pause_init( void ) ;	/* which sides may pause, by the mode */
extern void pause_ck( void ) ;	/* a side's start button, or its pad pulled out, holds the fight */
extern void pause_main( void ) ;	/* the pause's menus, each frame the fight is held */
extern void replay_rec_net( void ) ;	/* the network match's keys recorded for its replay */
extern void replay_play( void ) ;	/* each side's keys played back */
extern void replay_rec_start( void ) ;	/* a fight's replay recorded */
extern void replay_play_start( void ) ;	/* and played */
extern Sint32 ReBattle_Rule_Check( void ) ;	/* 1 while the network match has games to come */
extern void replay_rec_end( void ) ;	/* the replay's recording ended */
extern void replay_play_end( void ) ;	/* and its playing */
extern void patch_version_disp( void ) ;	/* the version, at the top right */
extern void Replay_record( void ) ;	/* the replay's recording started */
extern void replay_play_init( void ) ;	/* and its playing */
extern void SurvivalDemoMain( void ) ;	/* survival's next match */
extern int pause_sw_ck( void ) ;	/* Start or a button on a side that may pause */
extern void suv_stage_set( PLAYER_WORK *pl ) ;	/* survival's next fighter */
extern void SurvivalClearDemo( void ) ;	/* survival's end */
extern void VersusResult( void ) ;	/* play_end.c: the versus mode's results, after a match */
extern void ReplayResult( void ) ;	/* and a replay's end */
extern Uint8 rp_from_end ;	/* the replay mode's list came from a replay's end, and goes back to it */
#endif
#ifdef CVS2_REV2
extern int stream_err_ck( void ) ;	/* 1 when the song's stream has failed */
#endif
extern const Uint8 stage_tbl[] ;	/* the stage of each of the five matches, by route, five to a row */
extern void *memcpy( void *s1, const void *s2, unsigned long n ) ;

/* the versus screen's order of the members, a side's, kept in its computer's work */
typedef struct {
	Sint8	step ;		/* 494 */
	Sint8	timer ;		/* 495: the frames before the next pick */
	Sint8	member[4] ;	/* 496: the members not yet picked, -1 once picked */
	Sint8	order[4] ;	/* 49a: the members in the order picked */
	Sint8	cnt ;		/* 49e: the members picked */
	Sint8	num ;		/* 49f: the team's members */
	Sint16	timer2 ;	/* 4a0: the frames left to pick */
} ORDER_WORK ;

#define ORDER_WK( w )	( ( ORDER_WORK * )&( w )->em_r_no_0 )

static void stage_init( void ) ;
static void start_demo( void ) ;
static void game_body( void ) ;
static void clear_demo( void ) ;
static void boss_demo( void ) ;
static void play_cont( void ) ;
static void net_wait( void ) ;
static void play_talk( void ) ;
static void replay_resave( void ) ;
static void body_load( void ) ;
static void body_init( void ) ;
static void body_sync( void ) ;
static void body_round( void ) ;
static void body_main( void ) ;
static void body_wait( void ) ;
static void body_score( void ) ;
static void body_exit( void ) ;
static int play_sw_ck( void ) ;
static void round_timer_set( void ) ;
static void round_time_set( void ) ;
static void game_move_sub( void ) ;
static void play_disp( void ) ;
static void round_finish_ck( void ) ;
static void game_round_next( void ) ;
static void pl_win_set( void ) ;
static void pl_vital_fill( void ) ;
static Sint16 round_time_bonus( void ) ;
#ifdef TARGET_DC
static Sint16 vital_bonus_get( PLAYER_WORK *pl ) ;
#endif
static void pl_lose_set( PLAYER_WORK *w, PLAYER_WORK *em ) ;
static void pl_win_add( PLAYER_WORK *w ) ;
static void pl_team_win( PLAYER_WORK *w ) ;
void play_exit( void ) ;
void speed_init( void ) ;
static void speed_move( void ) ;
#ifdef CVS2_REV2
int groove_snk_ck( int side, int groove ) ;
#else
int groove_snk_ck( int groove ) ;
#endif
#ifdef CVS2_REV2
static void boss_select_clr( void ) ;
#endif
static void vs_member_set( void ) ;
static void oder_sel_sub( PLAYER_WORK *w ) ;
static Sint8 order_key_get( PLAYER_WORK *w ) ;
Sint8 cpu_color_get( int side, int no ) ;
static Uint8 color_used_ck( int side, int no, int chr, int col ) ;
static void play_ending_set( void ) ;
#ifdef TARGET_DC
static void suv_disp_timer( void ) ;
#endif
static void pl_member_init( PLAYER_WORK *pl_w ) ;
#ifdef TARGET_DC
static void tr_gauge_inc( int side ) ;
static void training_check( void ) ;
#endif
void next_stage_set( PLAYER_WORK *pl ) ;
extern void sel_join_set( void ) ;	/* sel_join.c: a side joining the fight */
extern void CpuHereCheck( PLAYER_WORK *pl ) ;	/* win_mes.c: the bosses */
extern void boss_select_set( Sint8 no ) ;
extern void boss_win_ck( void ) ;
extern void BossBattleSet( PLAYER_WORK *pl ) ;
extern void win_main( void ) ;
#ifdef CVS2_REV2
void play_file_set( void ) ;
#endif

/* the frames of the clock's count, by the time speed setting */
static Sint16 time_speed_tbl[4] = { 79, 59, 49, 39 } ;
#ifdef CVS2_REV2
/* the same counted from 1, unused */
static Sint16 time_speed_tbl2[4] = { 80, 60, 50, 40 } ;
#endif
/* the round's time, by its setting; 3 has none */
#ifdef CVS2_REV2
static Sint16 round_time_tbl[4] = { 30, 60, 99, 99 } ;
#else
static Sint16 round_time_tbl[4] = { 29, 59, 99, 99 } ;
#endif

/****************************************************************/
/*			The fight scene, run each frame						*/
/****************************************************************/
void GameMainMove( void )
{
	static void ( *game_jmp[] )( void ) = {
		stage_init, start_demo, game_body, clear_demo, boss_demo,
		play_cont, net_wait, play_talk, replay_resave,
	} ;

	if( Sys->new_side ) sel_join_set() ;
	game_jmp[Sys->routine_0]() ;
	if( Sys->new_side ){
		Work_move( 8 ) ;
		SysTransSet( scene_disp_f ) ;
	}
}

/* the talk before a fight */
static void play_talk( void )
{
	if( Dm20_set() ) Sys->routine_0 = 1 ;
}

/*==============================================================*/
/*			A match's start: the steps and flags cleared, the	*/
/*			game's speed, and each side's score kept			*/
/*==============================================================*/
static void stage_init( void )
{
	int side ;

	Sys->routine_0 ++ ;
	Sys->routine_1 = 0 ;
	Sys->routine_2 = 0 ;
	Sys->routine_3 = 0 ;
	Sys->exit_flag = 0 ;
#ifdef TARGET_DC
	replay_off() ;
#endif
	Sys->entry_stop = 1 ;
	Sys->fight_side = Sys->play_side ;
	Sys->win_side = 0 ;
	Sys->vs_flag = 0 ;
	Sys->round_no = 0 ;
	Sys->final_round = 0 ;
	if( Sys->code_flag ) Sys->cpu_difficulty = Sys->difficulty ;
	Sys->code_flag = 0 ;
#ifdef CVS2_REV2
	Sys->boss_select_flag = 0 ;
#endif
	Sys->speed_level = 0 ;
	if( Sys->game_speed == 1 ) Sys->speed_level = 3 ;
	if( Sys->game_speed == 2 ) Sys->speed_level = 5 ;
	if( Sys->game_speed == 3 ) Sys->speed_level = 6 ;
	if( Sys->game_speed == 4 ) Sys->speed_level = 7 ;
	Sys->winner = -1 ;
	round_init() ;
	pl_work[0].cpu_flag = 1 ;
	pl_work[1].cpu_flag = 1 ;
	pl_work[0].vital_bonus = 0 ;
	pl_work[1].vital_bonus = 0 ;
	if( Sys->play_side == 3 || Sys->event_flag ){
		Sys->vs_flag = 1 ;
#ifdef TARGET_DC
	} else if( !Sys->home_mode ){
#else
	} else {
#endif
		side = Sys->play_side == 1 ? 0 : 1 ;
		Sys->stage_cnt = pl_work[side].stage_cnt ;
		if( Sys->talk_req & 1 ){
			Sys->routine_0 = 7 ;
			Sys->talk_req &= ~1 ;
		}
		if( pl_work[side].code_flag ) Sys->code_flag = 1 ;
#ifdef TARGET_DC
	} else {
		side = Sys->play_side == 1 ? 0 : 1 ;
		Sys->stage_cnt = pl_work[side].stage_cnt ;
#endif
	}
#ifdef TARGET_DC
	if( Sys->home_mode == HOME_VERSUS ){
		Sys->vs_flag = 1 ;
		Sys->play_side = Sys->entry_side ;
	}
	if( Sys->home_mode == HOME_TRAINING ){
		Sys->vs_flag = 1 ;
		if( training_work.dummy[2] != 3 ){
			pl_work[0].cpu_flag = 0 ;
			pl_work[1].cpu_flag = 0 ;
		} else Sys->play_side = Sys->entry_side ;
	}
#endif
	if( Sys->play_side & 1 ) pl_work[0].cpu_flag = 0 ;
	if( Sys->play_side & 2 ) pl_work[1].cpu_flag = 0 ;
#ifdef TARGET_DC
	if( Sys->home_mode == HOME_VERSUS ){
		if( option_w.vs_cpu_1p ) pl_work[0].cpu_flag = 1 ;
		if( option_w.vs_cpu_2p ) pl_work[1].cpu_flag = 1 ;
	}
	if( !( side = Sys->home_mode ) || side == HOME_VERSUS ){
		if( Sys->battle_type == BATTLE_SINGLE ){
			if( !Sys->vs_flag ) Sys->round_win_max = option_w.arcade_round + 1 ;
			else Sys->round_win_max = option_w.vs_round + 1 ;
		}
	}
#endif
	if( ( pl_work[0].cont_gp_point = pl_work[0].gp_point - 50000 ) < -999999 ) pl_work[0].cont_gp_point = -999999 ;
	if( ( pl_work[1].cont_gp_point = pl_work[1].gp_point - 50000 ) < -999999 ) pl_work[1].cont_gp_point = -999999 ;
	pl_work[0].score = 0 ;
	pl_work[1].score = 0 ;
	stage_nando() ;
	back_color_set( 0 ) ;
	cpu_error_clear() ;
	if( Sys->code_flag ){
		Sys->cpu_difficulty = 7 ;
		nando_init() ;
	}
}

/*==============================================================*/
/*			The versus screen: the fade in, the screen shown	*/
/*			until a key, its sounds, and the fade out			*/
/*==============================================================*/
static void start_demo( void )
{
	PLAYER_WORK *pl_w ;

#ifdef TARGET_DC
	if( Sys->home_mode == HOME_SURVIVAL ){
		SurvivalDemoMain() ;
		return ;
	}
#endif
	if( Sys->join_flag && Sys->routine_1 ) return ;
	switch( Sys->routine_1 ){
	case 0 :
		if( LoadBusyCheck() ) return ;
		Palette_Init() ;
		Texture_Init() ;
		if( Sys->play_side == 3 ) fade_set( -1, 16, 5 ) ;
		else if( !Sys->talk_fight_flag ) fade_set( -1, 16, 5 ) ;
		else if( Sys->talk_no < 2 ) fade_set( 0xffff0000, 16, 0 ) ;
		else fade_set( 0xff000000, 16, 0 ) ;
		Work_init_all() ;
		cam_init( 0 ) ;
		back_color_set( 0 ) ;
		light_set( 0 ) ;
		fog_init( 0 ) ;
		stg_sound_load() ;
		if( Sys->low_mem ) scene_load( SCENE_VS ) ;
		else scene_file_set( SCENE_VS ) ;
		scene_load( SCENE_COMMON ) ;
		Sys->routine_1 ++ ;
		Dm03_set() ;
		Sys->routine_2 = 0 ;
		Sys->routine_3 = 0 ;
		Sys->exit_flag = 0 ;
		Sys->timer3 = 0 ;
		Sys->timer4 = 0 ;
		Sys->timer5 = 0 ;
		Sys->timer6 = 0 ;
		Sys->timer7 = 0 ;
		Sys->entry_stop = 0 ;
		CpSnd_na_vo_Req( 123, 8 ) ;
#ifdef TARGET_DC
		if( Sys->play_side == 3 || Sys->home_mode == HOME_VERSUS || Sys->home_mode == HOME_REPLAY || Sys->home_mode == HOME_NETWORK ){
			bgm_load( BGM_VS ) ;
		} else if( !Sys->talk_fight_flag ){
			pl_w = Sys->play_side == 1 ? &pl_work[0] : &pl_work[1] ;
			if( pl_w->stage_cnt < 5 ) bgm_load( BGM_VS ) ;
			else bgm_load( BGM_DM01 ) ;
		} else {
			if( !Sys->talk_bgm_flag ) bgm_load( BGM_DM01 ) ;
			Sys->talk_fight_flag = 0 ;
		}
		if( Sys->home_mode == HOME_NETWORK ) net_flag_set( 0 ) ;
#else
		if( Sys->play_side == 3 ){
			bgm_req( BGM_VS ) ;
		} else if( !Sys->talk_fight_flag ){
			pl_w = Sys->play_side == 1 ? &pl_work[0] : &pl_work[1] ;
			if( pl_w->stage_cnt < 5 ) bgm_req( BGM_VS ) ;
			else bgm_req( BGM_DM01 ) ;
		} else {
			if( !Sys->talk_bgm_flag ) bgm_req( BGM_DM01 ) ;
#ifdef CVS2_REV2
			Sys->talk_fight_flag = 0 ;
#endif
		}
#endif
		break ;
	case 1 :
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
#ifdef TARGET_DC
		if( Sys->home_mode == HOME_REPLAY ){
			if( pause_sw_ck() ){
				Sys->timer3 = 173 ;
				break ;
			}
		} else if( any_sw_ck() ){
			Sys->timer3 = 173 ;
			break ;
		}
#else
		if( any_sw_ck() ){
			Sys->timer3 = 173 ;
			break ;
		}
#endif
		Sys->timer3 ++ ;
		if( Sys->timer3 == 174 ){
			Sys->routine_1 ++ ;
			Sys->timer3 ++ ;
		}
		break ;
	case 2 :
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
		vs_member_set() ;
		break ;
	case 3 :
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
		Sys->timer3 ++ ;
#ifdef TARGET_DC
		if( Sys->home_mode == HOME_REPLAY ){
			if( pause_sw_ck() ){
				Sys->routine_1 ++ ;
				break ;
			}
		} else if( any_sw_ck() ){
			Sys->routine_1 ++ ;
			break ;
		}
#else
		if( any_sw_ck() ){
			Sys->routine_1 ++ ;
			break ;
		}
#endif
		if( Sys->timer3 == 240 ) CpSnd_st_vo_Req( 0 ) ;
		if( Sys->timer3 == 336 ) CpSnd_st_vo_Req( 1 ) ;
		if( Sys->timer3 == 650 ) CpSnd_st_vo_Req( 2 ) ;
		if( Sys->timer3 == 730 ) Sys->routine_1 ++ ;
		break ;
	case 4 :
		fade_set( 0, 32, 6 ) ;
		sdStreamFadeOutN( 60 ) ;
		Sys->routine_1 ++ ;
		break ;
	case 5 :
		if( fade_cnt() ) break ;
		pl_work[0].load_pl_type = pl_work[0].team_pl_type[pl_work[0].team_order[0]] ;
		pl_work[0].load_color = pl_work[0].team_color[pl_work[0].team_order[0]] ;
		pl_work[0].load_dm_rate = pl_work[0].team_ratio[pl_work[0].team_order[0]] ;
		pl_work[1].load_pl_type = pl_work[1].team_pl_type[pl_work[1].team_order[0]] ;
		pl_work[1].load_color = pl_work[1].team_color[pl_work[1].team_order[0]] ;
		pl_work[1].load_dm_rate = pl_work[1].team_ratio[pl_work[1].team_order[0]] ;
		Work_init_all() ;
		Sys->routine_0 ++ ;
		Sys->routine_1 = 0 ;
		Sys->entry_stop = 1 ;
		sdStreamStopN() ;
		break ;
	}
	Work_move( 5 ) ;
	SysTransSet( scene_disp_e ) ;
}

/*==============================================================*/
/*			The fight, by its step								*/
/*==============================================================*/
static void game_body( void )
{
	static void ( *fight_jmp[] )( void ) = {
		body_load, body_init, body_sync, body_round, body_main,
		body_wait, body_score, body_exit,
	} ;

	fight_jmp[Sys->routine_1]() ;
}

/* the stage's and the fighters' files */
static void body_load( void )
{
	PLAYER_WORK *pl_w ;
	int i ;

	if( LoadBusyCheck() ) return ;
	Sys->routine_1 ++ ;
	Sys->entry_stop = 1 ;
	Sys->fight_stop = 1 ;
	pl_member_init( &pl_work[0] ) ;
	pl_member_init( &pl_work[1] ) ;
	Palette_Init() ;
	Texture_Init() ;
	Work_init_all() ;
	cam_init( 0 ) ;
	back_color_set( 0 ) ;
	if( Sys->low_mem ){
		scene_load( SCENE_FIGHT_1 ) ;
		scene_load( SCENE_EFFECT ) ;
		scene_load( SCENE_FIGHT_2 ) ;
	} else {
		scene_file_set( SCENE_FIGHT_1 ) ;
		scene_file_set( SCENE_EFFECT ) ;
		scene_file_set( SCENE_FIGHT_2 ) ;
	}
	stg_fog_set() ;
	stg_light_set() ;
	if( Sys->low_mem ) scene_load( SCENE_STAGE ) ;
	else scene_file_set( SCENE_STAGE ) ;
#ifdef TARGET_DC
	if( Sys->home_mode == HOME_TRAINING ) scene_file_set( SCENE_TRAINING ) ;
	nfInit( 1 ) ;
#endif
	char_tex_top = 16 ;
	for( i = 0 ; i < 2 ; i ++ ){
		Player_work_init( i ) ;
		pl_w = &pl_work[i] ;
		pl_w->team_no = 0 ;
		pl_w->round_win_cnt = 0 ;
#ifdef TARGET_DC
		if( Sys->home_mode != HOME_SURVIVAL ) pl_w->gauge_keep = 0 ;
#else
		pl_w->gauge_keep = 0 ;
#endif
		if( Sys->low_mem ) pl_data_set( pl_w ) ;
		else pl_data_load( pl_w ) ;
		char_init( &char_data[pl_w->pl_index] ) ;
	}
	pl_sound_load() ;
#ifdef TARGET_DC
	if( Sys->home_mode == HOME_VERSUS || Sys->home_mode == HOME_NETWORK ) Replay_record() ;
	else if( Sys->home_mode == HOME_REPLAY ) replay_play_init() ;
#endif
	fade_set( -1, 16, 5 ) ;
	if( !Sys->round_no ){
		if( Sys->battle_type == BATTLE_SINGLE ){
			i = pl_work[0].round_win_cnt + pl_work[1].round_win_cnt ;
			if( i == Sys->round_win_max * 2 - 2 ) Sys->final_round = 1 ;
		} else if( pl_work[0].team_no == pl_work[0].team_cnt - 1 && pl_work[1].team_no == pl_work[1].team_cnt - 1 ){
			Sys->final_round = 1 ;
		}
	}
	stage_set_init() ;
}

/* the round's works */
static void body_init( void )
{
	Sys->routine_1 ++ ;
	Sys->entry_stop = 1 ;
	Sys->fight_stop = 1 ;
	if( 0 ) Sys->fight_stop = 1 ;	/* left out of the build */
	Sys->pose_end = 0 ;
	pl_member_init( &pl_work[0] ) ;
	pl_member_init( &pl_work[1] ) ;
	round_init() ;
	pl_col_init() ;
#ifdef TARGET_DC
	pause_init() ;
#endif
	round_time_set() ;
	round_timer_set() ;
#ifdef TARGET_DC
	if( Sys->round_time_no < 2 ) Sys->time_frame = 0 ;
#endif
	Work_chain_init( 0 ) ;
	Work_chain_init( 1 ) ;
	Work_chain_init( 2 ) ;
	Work_chain_init( 3 ) ;
	Work_chain_init( 4 ) ;
	Work_chain_init( 5 ) ;
	Work_chain_init( 6 ) ;
	Work_chain_init( 8 ) ;
	shot_work_init() ;
	Player_work_init( 0 ) ;
	Player_work_init( 1 ) ;
	disp_prio_init() ;
	net_msg_init() ;
	cam_init( 1 ) ;
	back_color_set( stage_no + 8 ) ;
	stg_fog_set() ;
	stg_light_set() ;
	scr_init() ;
	Pit01_set( &pl_work[0] ) ;
	Pit01_set( &pl_work[1] ) ;
	gauge_frame_set() ;
	Pit02_set() ;
	PullSign() ;
	round_nando() ;
}

static void body_sync( void )
{
	Sys->routine_1 ++ ;
	Sys->routine_2 = 0 ;
	Sys->entry_stop = 0 ;
	Sys->game_timer = 0 ;
#ifdef CVS2_REV2
	Sys->bonus_kind = 0 ;
#endif
#ifdef TARGET_DC
	if( Sys->home_mode == HOME_NETWORK ) net_flag_set( 0 ) ;
	if( Sys->home_mode == HOME_TRAINING ){
		Sys->no_appear = 1 ;
		TrainingWorkSet() ;
	}
#endif
}

/* the round's call, then the fight's, and the stage's song */
static void body_round( void )
{
#ifdef TARGET_DC
	if( Sys->home_mode == HOME_NETWORK ){
		switch( match_IO_read() ){
		case 1 :
			match_IO_get() ;
			replay_rec_net() ;
			break ;
		case 0 :
			patch_version_disp() ;
			SysTransSet( game_disp ) ;
			return ;
		case -1 :
			ret_lobby_init( 0 ) ;
			return ;
		}
	} else if( Sys->home_mode == HOME_REPLAY && replay_file.head.flag & 0x10 ){
		replay_play() ;
	}
	patch_version_disp() ;
#endif
	if( !Sys->join_flag ){
		switch( Sys->routine_2 ){
		case 0 :
			Sys->routine_2 ++ ;
			pl_work[0].disp_flag = 1 ;
			pl_work[1].disp_flag = 1 ;
			sound_unlock() ;
			if( stage_no == 8 ){
#ifdef TARGET_DC
				if( !Sys->round_no ) bgm_load( BGM_ST08 ) ;
#else
				if( !Sys->round_no ) bgm_req( BGM_ST08 ) ;
#endif
			}
			break ;
		case 1 :
			Sys->routine_2 ++ ;
			break ;
		case 2 :
			if( pl_work[0].entrance_flag || pl_work[1].entrance_flag ) break ;
			Sys->routine_2 ++ ;
			Sys->timer3 = 120 ;
			if( !( ( pl_work[0].cpu_flag && ( pl_work[0].pl_type == PL_SHIN_GOUKI || pl_work[0].pl_type == PL_GOD_RUGAL ) )
			 || ( pl_work[1].cpu_flag && ( pl_work[1].pl_type == PL_SHIN_GOUKI || pl_work[1].pl_type == PL_GOD_RUGAL ) ) ) ){
				dm09_round_set() ;
				Sys->timer3 = 120 ;
			} else {
#ifdef TARGET_DC
				if( !Sys->round_no && Sys->home_mode != HOME_SURVIVAL ) Sys->timer3 = 1 ;	/* against a boss the fight starts at once */
#else
				if( !Sys->round_no ) Sys->timer3 = 1 ;	/* against a boss the fight starts at once */
#endif
				else Sys->timer3 = 120 ;
			}
			break ;
		case 3 :
			pl_vital_fill() ;
			if( -- Sys->timer3 ) break ;
			Sys->routine_2 ++ ;
			Sys->timer3 = 30 ;
			dm09_fight_set() ;
		case 4 :
			pl_vital_fill() ;
			if( -- Sys->timer3 ) break ;
			Sys->routine_1 ++ ;
			Sys->routine_2 = 0 ;
			Sys->fight_stop = 0 ;
#ifdef TARGET_DC
			/* the stage's music again only if its stream failed */
			if( Sys->round_no && !stream_err_ck() ) break ;
			else if( stage_no == 8 ) break ;
			else if( stage_no == 9 ){
				if( pl_work[0].pl_type == PL_SHIN_GOUKI || pl_work[1].pl_type == PL_SHIN_GOUKI ) bgm_load( BGM_ST09 ) ;
				else if( pl_work[0].pl_type == PL_GOD_RUGAL || pl_work[1].pl_type == PL_GOD_RUGAL ) bgm_load( BGM_ST0A ) ;
				else bgm_load( ( Rnd() & 1 ) + BGM_ST09 ) ;
			} else if( stage_no == 10 ){
				bgm_load( BGM_ST0B ) ;
			} else {
				bgm_load( stage_no ) ;
			}
#else
#ifdef CVS2_REV2
			if( Sys->round_no && !stream_err_ck() ) break ;
#else
			if( Sys->round_no ) break ;
#endif
			else if( stage_no == 8 ) break ;
			else if( stage_no == 9 ){
				if( pl_work[0].pl_type == PL_SHIN_GOUKI || pl_work[1].pl_type == PL_SHIN_GOUKI ) bgm_req( BGM_ST09 ) ;
				else if( pl_work[0].pl_type == PL_GOD_RUGAL || pl_work[1].pl_type == PL_GOD_RUGAL ) bgm_req( BGM_ST0A ) ;
				else bgm_req( ( Rnd() & 1 ) + BGM_ST09 ) ;
			} else if( stage_no == 10 ){
				bgm_req( BGM_ST0B ) ;
			} else {
				bgm_req( stage_no ) ;
			}
#endif
			break ;
		}
#ifdef TARGET_DC
		training_check() ;
#endif
		game_move_sub() ;
		play_disp() ;
	}
	SysTransSet( game_disp ) ;
}

/* the fight, until a round's end */
static void body_main( void )
{
	PLAYER_WORK *pl, *em ;
	Sint8 side ;

	if( Sys->join_flag ) goto trans ;	/* nothing moves while unk_32 is set */
#ifdef TARGET_DC
	if( !Sys->round_over ) pause_ck() ;
	if( pause_work.pause_flag ){
		pause_main() ;
		if( !pause_work.pause_flag ) return ;
		if( task_wait ) return ;
		if( Sys->home_mode == HOME_SURVIVAL ) suv_disp_timer() ;
		if( pause_work.pause_flag || !Sys->routine_1 ){
			SysTransSet( game_disp ) ;
			return ;
		}
	}
	if( Sys->home_mode == HOME_NETWORK ){
		switch( match_IO_read() ){
		case 1 :
			match_IO_get() ;
			replay_rec_net() ;
			break ;
		case 0 :
			SysTransSet( game_disp ) ;
			return ;
		case -1 :
			ret_lobby_init( 0 ) ;
			return ;
		}
	} else if( Sys->home_mode == HOME_REPLAY && replay_file.head.flag & 0x10 ){
		replay_play() ;
	}
#endif
	Sys->game_timer ++ ;
	if( ++ Sys->play_timer > 0xfffffff0 ) Sys->play_timer = 0xfffffff0 ;
	speed_move() ;
again :	/* once more while unk_118 asks for another frame */
#ifdef TARGET_DC
	training_check() ;
#endif
	round_finish_ck() ;
	if( Sys->round_over ){
		Sys->routine_1 ++ ;
		Sys->routine_2 = 0 ;
		Sys->routine_3 = 0 ;
		Sys->exit_flag = 0 ;
		Sys->timer4 = 300 ;
		Sys->timer5 = 1800 ;
		Sys->entry_stop = 1 ;
		Sys->fight_stop = 1 ;
		Sys->finish_se_flag = 0 ;
		game_round_next() ;
		call_finish_set( Sys->round_result ) ;
		if( Sys->win_side != 3 ){
			side = Sys->win_side & 1 ? 0 : 1 ;
			pl = &pl_work[side] ;
			em = pl->em_w ;
			Sys->lose_pl_type = em->team_pl_type[em->team_order[em->team_no]] ;
		}
	}
	nando_move() ;
	game_move_sub() ;
	if( Sys->speed_extra && !Sys->round_over ){
		Sys->speed_extra = 0 ;
		Sys->frame_disp_flag = 1 ;
		goto again ;
	}
	play_disp() ;
	akebono_pull() ;
trans :
	SysTransSet( game_disp ) ;
}

/* the round's end, until the fighters' poses are done */
static void body_wait( void )
{
#ifdef TARGET_DC
	if( Sys->home_mode == HOME_NETWORK ){
		switch( match_IO_read() ){
		case 1 :
			match_IO_get() ;
			replay_rec_net() ;
			break ;
		case 0 :
			SysTransSet( scene_disp_f ) ;
			SysTransSet( game_disp ) ;
			return ;
		case -1 :
			ret_lobby_init( 0 ) ;
			return ;
		}
	} else if( Sys->home_mode == HOME_REPLAY && replay_file.head.flag & 0x10 ){
		replay_play() ;
	}
#endif
	if( round_end_move() ) ;	/* the round still ending */
	else {
		if( !Sys->pl_stop ){
			if( Sys->timer4 ) Sys->timer4 -- ;
			if( Sys->timer5 ) Sys->timer5 -- ;
			if( !Sys->slow_cnt && !Sys->finish_se_flag ){
				Sys->finish_se_flag = 1 ;
				if( Sys->finish_type ){
					if( Sys->finish_type == 1 ) CpSnd_na_vo_Req( 0x8b, 8 ) ;
					else CpSnd_na_vo_Req( 0x8a, 8 ) ;
				}
			}
		}
		if( next_score_ck() || !Sys->timer5 ){
			Sys->routine_1 ++ ;
			Sys->routine_2 = 0 ;
			Sys->timer7 = 1 ;
			if( !Sys->win_side ) Sys->timer4 = 160 ;
			else Sys->timer4 = 300 ;
			Sys->timer6 = 16 ;
			Sys->timer4 += Sys->timer6 ;
			ClearBonusCalc( Sys->winner ) ;
			pl_win_set() ;
#ifdef CVS2_REV2
			boss_select_clr() ;
#endif
		}
	}
	game_move_sub() ;
	play_disp() ;
	SysTransSet( game_disp ) ;
}

/* the round's bonuses shown, a key hurrying them, and the fade out */
static void body_score( void )
{
#ifdef TARGET_DC
	PLAYER_WORK *w ;
	int i ;

	if( Sys->home_mode == HOME_NETWORK ){
		switch( match_IO_read() ){
		case 1 :
			match_IO_get() ;
			replay_rec_net() ;
			break ;
		case 0 :
			SysTransSet( game_disp ) ;
			return ;
		case -1 :
			ret_lobby_init( 0 ) ;
			return ;
		}
	} else if( Sys->home_mode == HOME_REPLAY && replay_file.head.flag & 0x10 ){
		replay_play() ;
	}
#endif
	switch( Sys->routine_2 ){
	case 0 :
		Sys->routine_2 ++ ;
		Sys->timer5 = 180 ;
		SignBoardSet( Sys->winner, 0 ) ;
#ifdef TARGET_DC
		/* survival: the winner's vitality bonus, kept to its most */
		if( Sys->home_mode == HOME_SURVIVAL ){
			for( i = 0 ; i < 2 ; i ++ ){
				w = &pl_work[i] ;
				w->gauge_keep = w->gauge ;
				if( Sys->winner == i ){
					w->game_flag |= 16 ;
					w->vital_bonus = vital_bonus_get( w ) ;
					w->vital_next = w->vitality + w->vital_bonus ;
					if( w->vital_next > w->vital_max ){
						w->vital_bonus = w->vital_max - w->vitality ;
						w->vital_next = w->vital_max ;
					}
				} else {
					w->game_flag &= ~16 ;
					w->vital_next = w->vital_max ;
					w->vital_bonus = 0 ;
					w->gauge_keep = 0 ;
				}
			}
		}
#endif
#ifdef CVS2_REV2
		boss_select_clr() ;
#endif
		break ;
	case 1 :
		Sys->timer4 -- ;
		if( -- Sys->timer6 <= 0 ) Sys->routine_2 ++ ;
#ifdef CVS2_REV2
		boss_select_clr() ;
#endif
		break ;
	case 2 :
		if( play_sw_ck() ) Sys->timer4 = 151 ;
		if( -- Sys->timer4 == 150 ){
			Sys->routine_2 ++ ;
			SignBoardSet( Sys->winner, 1 ) ;
		}
#ifdef CVS2_REV2
		boss_select_clr() ;
#endif
		break ;
	case 3 :
		if( Sys->timer4 == 140 ) Sys->routine_2 ++ ;
		Sys->timer4 -- ;
#ifdef CVS2_REV2
		boss_select_clr() ;
#endif
		break ;
	case 4 :
		if( play_sw_ck() ){
			Sys->timer4 = 60 ;
			SignBoardErase( Sys->winner ) ;
		}
		if( Sys->timer4 == 60 ) Sys->routine_2 ++ ;
		Sys->timer4 -- ;
#ifdef CVS2_REV2
		boss_select_clr() ;
#endif
		break ;
	case 5 :
#ifdef TARGET_DC
		if( Sys->home_mode == HOME_SURVIVAL ) pl_vital_fill() ;
		Sys->timer5 -- ;
		if( Sys->pose_end == 3 || Sys->timer5 < 0 ){
			Sys->routine_2 ++ ;
			if( Sys->home_mode == HOME_NETWORK ) net_flag_set( 1 ) ;
		}
		boss_select_clr() ;
#else
		Sys->timer5 -- ;
		if( Sys->pose_end == 3 || Sys->timer5 < 0 ) Sys->routine_2 ++ ;
#ifdef CVS2_REV2
		boss_select_clr() ;
#endif
#endif
		break ;
	case 6 :
#ifdef TARGET_DC
		if( Sys->home_mode == HOME_SURVIVAL ) pl_vital_fill() ;
#endif
		if( -- Sys->timer4 < 0 ){
			Sys->routine_2 ++ ;
			Sys->timer4 = 42 ;
#ifdef TARGET_DC
			if( !( !Sys->play_side && Sys->win_side && Sys->winner == -1 ) || Sys->home_mode == HOME_SURVIVAL ){
#else
			if( !( !Sys->play_side && Sys->win_side && Sys->winner == -1 ) ){
#endif
				if( !Sys->ending_flag && !Sys->talk_fight_flag ) fade_set( 0, 32, 6 ) ;
				else if( Sys->ending_flag ){
					if( Sys->ending_type == 3 ) fade_set( 0xff000000, 16, 1 ) ;
					else if( Sys->ending_type == 4 ) fade_set( 0xffff0000, 16, 1 ) ;
					else fade_set( -1, 16, 1 ) ;
				} else fade_set( -1, 16, 1 ) ;
			}
#ifdef TARGET_DC
			else if( Sys->home_mode ) fade_set( 0, 32, 6 ) ;
#endif
			if( Sys->win_side ) sdStreamFadeOutN( 32 ) ;
			se_all_off() ;
		}
		break ;
	case 7 :
#ifdef TARGET_DC
		if( Sys->home_mode == HOME_SURVIVAL ) pl_vital_fill() ;
#endif
		if( -- Sys->timer4 >= 0 ){
			SysTransSet( game_disp ) ;
			return ;
		}
#ifdef TARGET_DC
		if( Sys->home_mode == HOME_VERSUS || Sys->home_mode == HOME_NETWORK ) replay_rec_end() ;
		else if( Sys->home_mode == HOME_REPLAY ) replay_play_end() ;
#endif
		Sys->routine_1 ++ ;
		return ;
	}
	game_move_sub() ;
	play_disp() ;
	SysTransSet( game_disp ) ;
}

/*==============================================================*/
/*			After a round: the next round, the next match, the	*/
/*			ending, or the continue								*/
/*==============================================================*/
static void body_exit( void )
{
	PLAYER_WORK *p0, *p1, *pl_w ;
	int i ;

#ifdef CVS2_REV2
	if( LoadBusyCheck() ) return ;
#endif
#ifdef TARGET_DC
	if( Sys->home_mode == HOME_VERSUS || Sys->home_mode == HOME_NETWORK ) replay_rec_start() ;
	else if( Sys->home_mode == HOME_REPLAY ) replay_play_start() ;
#endif
	p0 = &pl_work[0] ;
	p1 = &pl_work[1] ;
	Sys->routine_2 = Sys->routine_3 = Sys->exit_flag = 0 ;
	Sys->timer7 = 0 ;
	Sys->pose_end = 0 ;
	if( Sys->win_side ){
#ifdef TARGET_DC
		/* the modes that end without the next fight */
		switch( Sys->home_mode ){
		case HOME_ARCADE :
		case HOME_GROOVE_EDIT :
		case HOME_COLOR_EDIT :
		case HOME_OPTION :
			break ;
		case HOME_TRAINING :
			play_exit() ;
			break ;
		case HOME_SURVIVAL :
			if( Sys->ending_flag || Sys->win_side == 3 ){
				Sys->routine_0 ++ ;
				Sys->routine_1 = 0 ;
				Sys->winner = Sys->win_side & 1 ? 0 : 1 ;
				return ;
			}
			break ;
		case HOME_VERSUS :
			Sys->routine_0 = 5 ;
			Sys->routine_1 = 0 ;
			Sys->vs_cnt ++ ;
			if( Sys->vs_cnt > 99 ) Sys->vs_cnt = 99 ;
			if( Sys->win_side != 3 ) Sys->winner = Sys->win_side & 1 ? 0 : 1 ;
			replay_net_end() ;
			return ;
		case HOME_NETWORK :
			Sys->net_next_game = ReBattle_Rule_Check() ;
			if( Sys->win_side != 3 ) Sys->winner = Sys->win_side & 1 ? 0 : 1 ;
			if( Sys->winner != -1 ){
				Sys->routine_0 ++ ;
				Sys->routine_1 = 0 ;
			} else {
				Sys->routine_0 = 6 ;
				Sys->routine_1 = 0 ;
				if( Sys->net_next_game ) play_exit() ;
			}
			replay_net_end() ;
			return ;
		case HOME_REPLAY :
			Sys->routine_0 = 8 ;
			Sys->routine_1 = 0 ;
			if( Sys->win_side != 3 ) Sys->winner = Sys->win_side & 1 ? 0 : 1 ;
			replay_off() ;
			return ;
		}
#endif
		if( Sys->ending_flag ){
			play_ending_set() ;
			Sys->scene_no = 4 ;
			Sys->routine_0 = Sys->routine_1 = 0 ;
			Sys->winner = Sys->win_side & 1 ? 0 : 1 ;
		} else if( Sys->win_side == 3 || Sys->event_flag ){
			if( Sys->code_flag ){
				Sys->scene_no = 5 ;
				Sys->routine_0 = 0 ;
			} else {
				Sys->scene_no = 3 ;
				Sys->routine_0 = 4 ;
			}
			Sys->routine_1 = 0 ;
			Sys->straight_cnt = 0 ;
		} else {
			Sys->routine_0 ++ ;
			Sys->routine_1 = 0 ;
			Sys->winner = Sys->win_side & 1 ? 0 : 1 ;
			if( Sys->boss_flag ){
				if( !Sys->vs_flag ){
					if( !Sys->winner ) p0->game_flag |= 32 ;
					else p1->game_flag |= 32 ;
					if( Sys->play_side ){
						if( Sys->play_side == 1 ) pl_work[0].game_flag |= 64 ;
						else pl_work[1].game_flag |= 64 ;
					}
				}
			} else if( !Sys->vs_flag ){
				if( !Sys->winner ) p0->stage_cnt ++ ;
				else p1->stage_cnt ++ ;
			}
			if( Sys->vs_flag || pl_work[Sys->winner].cpu_flag || !Sys->straight_flag ) Sys->straight_cnt = 0 ;
			Sys->boss_flag = 0 ;
			next_stage_set( &pl_work[Sys->winner] ) ;
#ifdef CVS2_REV2
			if( Sys->play_side && !Sys->low_mem ) load_player_face( 1 << ( 1 - Sys->winner ) ) ;
#else
			if( Sys->play_side ) load_player_face( 1 << ( 1 - Sys->winner ) ) ;
#endif
			if( Sys->talk_fight_flag ){
				Sys->routine_0 = 4 ;
				Sys->routine_1 = 0 ;
			}
		}
	} else {
		Sys->routine_1 = 1 ;
		Sys->round_no ++ ;
		if( Sys->battle_type == BATTLE_SINGLE ){
			i = p0->round_win_cnt + p1->round_win_cnt ;
			if( i == Sys->round_win_max * 2 - 2 ) Sys->final_round = 1 ;
		} else if( p0->team_no == p0->team_cnt - 1 && p1->team_no == p1->team_cnt - 1 ){
			Sys->final_round = 1 ;
		}
		for( i = 0 ; i < 2 ; i ++ ){
			pl_w = &pl_work[i] ;
#ifdef TARGET_DC
			/* survival's bonus was given as the fight ended */
			if( Sys->home_mode != HOME_SURVIVAL ){
				pl_w->gauge_keep = pl_w->gauge ;
				if( Sys->winner == i ){
					pl_w->vital_next = pl_w->vitality ;
					pl_w->vital_bonus = round_time_bonus() ;
				} else {
					pl_w->vital_next = pl_w->vital_max ;
					pl_w->vital_bonus = 0 ;
				}
			}
#else
			pl_w->gauge_keep = pl_w->gauge ;
			if( Sys->winner == i ){
				pl_w->vital_next = pl_w->vitality ;
				pl_w->vital_bonus = round_time_bonus() ;
			} else {
				pl_w->vital_next = pl_w->vital_max ;
				pl_w->vital_bonus = 0 ;
			}
#endif
			Player_work_init( i ) ;
		}
		if( Sys->winner == -1 ){
			pl_data_copy( &pl_work[0] ) ;
			pl_data_set( &pl_work[0] ) ;
			pl_data_load( &pl_work[1] ) ;
		} else if( !Sys->winner ){
			pl_data_copy( &pl_work[1] ) ;
			pl_data_set( &pl_work[1] ) ;
		} else {
			pl_data_copy( &pl_work[0] ) ;
			pl_data_set( &pl_work[0] ) ;
		}
		pl_sound_load() ;
		round_end_nando() ;
		tex_req_no = 8 ;
		fade_set( 0, 32, 5 ) ;
	}
}

/* the winner's scene after a match won */
static void clear_demo( void )
{
#ifdef TARGET_DC
	if( Sys->home_mode == HOME_SURVIVAL ) SurvivalClearDemo() ;
	else win_main() ;
#else
	win_main() ;
#endif
}

/* the ending's talks, then the next match's start */
static void boss_demo( void )
{
	PLAYER_WORK *pl_w ;

	switch( Sys->routine_1 ){
	case 0 :
		if( !end_talk_main() ) break ;
		Sys->routine_1 ++ ;
		break ;
	case 1 :
		if( !Dm22_set() ) break ;
		Sys->routine_1 ++ ;
		break ;
	case 2 :
		if( Sys->talk_no > 1 ) Sys->routine_1 ++ ;
		else Sys->routine_1 = 99 ;
		break ;
	case 3 :
		if( !talk3_main() ) break ;
		Sys->routine_1 ++ ;
	case 4 :
		if( Sys->talk_no == 2 ){
			if( !Dm24_set() ) break ;
		} else {
			if( !talk5_main() ) break ;
		}
	case 99 :
		pl_w = &pl_work[Sys->winner] ;
		pl_w->team_order[0] = 0 ;
		pl_w->team_order[1] = 1 ;
		pl_w->team_order[2] = 2 ;
		Work_init_all() ;
		Sys->routine_0 = 0 ;
		Sys->routine_1 = 0 ;
		Sys->routine_2 = 0 ;
		Sys->timer3 = 0 ;
		Sys->timer4 = 0 ;
		Sys->timer5 = 0 ;
		Sys->entry_stop = 1 ;
		break ;
	}
}

static void play_cont( void )
{
#ifdef TARGET_DC
	VersusResult() ;
#else
	play_exit() ;
#endif
}

static void replay_resave( void )
{
#ifdef TARGET_DC
	ReplayResult() ;
#else
	play_exit() ;
#endif
}

/* empty; on the Dreamcast, the network game's continue */
static void net_wait( void )
{
#ifdef TARGET_DC
	switch( net_cont() ){
	case 0 :
		break ;
	case 1 :
		net_routine_5 = 0 ;
		play_exit() ;
		break ;
	case 3 :
		return ;
	case 4 :
		if( net_no_outside ){
			net_routine_5 = 0 ;
			Sys->scene_no = 5 ;
			Sys->routine_0 = 0 ;
			Sys->routine_1 = 0 ;
			Sys->routine_2 = 0 ;
			Sys->routine_3 = 0 ;
			Sys->exit_flag = 0 ;
			if( Sys->low_mem ) scene_file_req( SCENE_RESULT_2 ) ;
		} else {
			Sys->play_mode = PLAY_TEST ;
			Sys->task_no = 3 ;
			Sys->task_step = 7 ;
			Sys->routine_0 = 2 ;
			Sys->routine_1 = 2 ;
			Sys->routine_2 = 0 ;
			Sys->routine_3 = 0 ;
			Sys->exit_flag = 0 ;
			Sys->timer0 = 0 ;
			Sys->timer1 = 0 ;
			Sys->timer2 = 0 ;
			Sys->timer3 = 0 ;
		}
		break ;
	}
	Work_move( 5 ) ;
	Work_move( 3 ) ;
	SysTransSet( scene_disp_h ) ;
#endif
}

/****************************************************************/
/*			A round's work cleared								*/
/****************************************************************/
void round_init( void )
{
	Sys->finish_timer = 0 ;
	Sys->finish_type = 0 ;
	Sys->pl_stop = 0 ;
	Sys->slow_cnt = 0 ;
	Sys->slow_timer = 0 ;
	Sys->slow_wait = 0 ;
	Sys->first_attack = 0 ;
	Sys->round_over = 0 ;
	Sys->time_over = 0 ;
	Sys->unk_13c = 0 ;
	Sys->no_appear = 0 ;
	Sys->play_timer = 0 ;
	round_timer_set() ;
	round_time_set() ;
#ifdef TARGET_DC
	if( Sys->round_time_no < 2 ) Sys->time_frame = 0 ;
#endif
	speed_init() ;
	pl_work[0].disp_flag = 0 ;
	pl_work[0].win_flag = 0 ;
	pl_work[1].disp_flag = 0 ;
	pl_work[1].win_flag = 0 ;
}

/* 1 for start or a button */
static int play_sw_ck( void )
{
	int flag = 0 ;

#ifdef TARGET_DC
	if( Sys->home_mode == HOME_SURVIVAL ) pl_vital_fill() ;
	else if( any_sw_ck() ) flag = 1 ;
#else
	if( any_sw_ck() ) flag = 1 ;
#endif
	return flag ;
}

/* the frames of the clock's count, by the time speed setting */
static void round_timer_set( void )
{
	Sys->time_frame = time_speed_tbl[Sys->time_speed] ;
}

/* the round's time */
static void round_time_set( void )
{
	Sys->round_time = round_time_tbl[Sys->round_time_no] ;
}

/* the clock's tenths of a second */
Sint16 round_timer_calc( void )
{
	return ( Sys->time_frame * 10 - 1 ) / time_speed_tbl[Sys->time_speed] % 10 ;
}

/*==============================================================*/
/*			A frame of the fight: the fighters, their hits,		*/
/*			the screen and the works' lists						*/
/*==============================================================*/
static void game_move_sub( void )
{
	Sys->pl_stop = 0 ;
	if( Sys->slow_cnt != 0 ){
		if( -- Sys->slow_timer == 0 ){
			Sys->slow_cnt -- ;
			Sys->slow_timer = Sys->slow_wait ;
		} else {
			Sys->pl_stop = 1 ;
		}
	}
	move_player_work() ;
	if( !Sys->pl_stop ){
		oshi_move() ;
		hit_ck0() ;
		pl_col_move() ;
		scr_move() ;
		cam_move( 1 ) ;
		dbg_disp() ;
		if( !( pl_work[0].sa_stop_flag | pl_work[1].sa_stop_flag ) ){
			stg_ef_move() ;
			shot_list_move( W_SHOT ) ;
			Work_move( 1 ) ;
			Work_move( 4 ) ;
			Work_move( 7 ) ;
		}
		Work_move( 0 ) ;
		Work_move( 3 ) ;
	}
	Work_move( 2 ) ;
	Work_move( 5 ) ;
	Work_move( 6 ) ;
#ifdef TARGET_DC
	suv_disp_timer() ;
#endif
	net_msg_ck() ;
}

/* and its draw */
static void play_disp( void )
{
	disp_prio_init() ;
	pl_disp_prio_set() ;
	shot_list_disp( W_SHOT ) ;
	work_list_disp( 0 ) ;
	work_list_disp( 1 ) ;
	work_list_disp( 2 ) ;
	work_list_disp( 3 ) ;
	work_list_disp( 4 ) ;
	disp_prio_sort() ;
}

/* the clock run down, and the round's end when it runs out or a fighter is beaten */
static void round_finish_ck( void )
{
	if( Sys->round_time_no != 3 && !Sys->finish_timer && !( pl_work[0].sa_stop_flag | pl_work[1].sa_stop_flag ) ){
		if( -- Sys->time_frame < 0 ){
			round_timer_set() ;
			if( -- Sys->round_time < 0 ){
				Sys->round_over = 1 ;
				Sys->time_over = 1 ;
				Sys->round_time = 0 ;
				Sys->time_frame = 0 ;
			}
		}
	}
#ifdef TARGET_DC
	/* the frames played, held at their most (survival's time) */
	Sys->surv_time ++ ;
	if( Sys->surv_time < 0 ) Sys->surv_time = 0x7fffffff ;
#endif
	if( pl_work[0].vitality < 0 || pl_work[1].vitality < 0 ){
		Sys->round_over = 1 ;
		Sys->fight_stop = 1 ;
	}
}

/*==============================================================*/
/*			The round's winner, by the vitality left, its win	*/
/*			counted, the loser's next member, and the files of	*/
/*			the next fight asked for							*/
/*==============================================================*/
static void game_round_next( void )
{
	PLAYER_WORK *pl_w, *em ;
	int rate0, rate1, vital ;

	pl_w = &pl_work[0] ;
	em = &pl_work[1] ;
	rate0 = ( vital = pl_w->vitality ) * 100 / pl_w->vital_max ;
	rate1 = em->vitality * 100 / em->vital_max ;
	if( vital < 0 ) rate0 = -1 ;
	if( em->vitality < 0 ) rate1 = -1 ;
	if( pl_w->vitality < 0 && em->vitality < 0 ){
		pl_w->win_flag = -1 ;
		em->win_flag = -1 ;
		Sys->winner = -1 ;
		Sys->round_result = 1 ;
	} else if( rate0 == rate1 ){
		pl_w->win_flag = -1 ;
		em->win_flag = -1 ;
		Sys->winner = -1 ;
		Sys->round_result = 2 ;
	} else {
		if( rate0 > rate1 ){
			pl_w->win_flag = 1 ;
			em->win_flag = 2 ;
			Sys->winner = 0 ;
		} else {
			pl_w->win_flag = 2 ;
			em->win_flag = 1 ;
			Sys->winner = 1 ;
		}
		if( Sys->time_over ) Sys->round_result = 3 ;
		else Sys->round_result = 0 ;
	}
	Sys->straight_flag = 0 ;
	if( Sys->winner ){
		pl_win_add( em ) ;
		pl_lose_set( pl_w, em ) ;
	}
	if( Sys->winner != 1 ){
		pl_win_add( pl_w ) ;
		pl_lose_set( em, pl_w ) ;
	}
#ifdef TARGET_DC
	/* the wins a person's side counts, by the mode */
	switch( Sys->home_mode ){
	case HOME_ARCADE :
		if( Sys->vs_flag ){
			if( Sys->play_side == 1 ){
				pl_work[0].win_cnt ++ ;
				if( pl_work[0].win_cnt > 99 ) pl_work[0].win_cnt = 99 ;
			} else if( Sys->play_side == 2 ){
				pl_work[1].win_cnt ++ ;
				if( pl_work[1].win_cnt > 99 ) pl_work[1].win_cnt = 99 ;
			}
		}
		break ;
	case HOME_VERSUS :
		if( Sys->vs_cnt >= 99 ) break ;
	case HOME_NETWORK :
		if( Sys->play_side == 1 ){
			pl_work[0].win_cnt ++ ;
			if( pl_work[0].win_cnt > 99 ) pl_work[0].win_cnt = 99 ;
		} else if( Sys->play_side == 2 ){
			pl_work[1].win_cnt ++ ;
			if( pl_work[1].win_cnt > 99 ) pl_work[1].win_cnt = 99 ;
		}
		break ;
	case HOME_SURVIVAL :
		if( Sys->play_side == 1 ){
			pl_work[0].surv_win_cnt ++ ;
			if( pl_work[0].surv_win_cnt > 999 ) pl_work[0].surv_win_cnt = 999 ;
		} else if( Sys->play_side == 2 ){
			pl_work[1].surv_win_cnt ++ ;
			if( pl_work[1].surv_win_cnt > 999 ) pl_work[1].surv_win_cnt = 999 ;
		}
		break ;
	}
#else
	if( Sys->vs_flag ){
		if( Sys->play_side == 1 ){
			pl_work[0].win_cnt ++ ;
			if( pl_work[0].win_cnt > 99 ) pl_work[0].win_cnt = 99 ;
		} else if( Sys->play_side == 2 ){
			pl_work[1].win_cnt ++ ;
			if( pl_work[1].win_cnt > 99 ) pl_work[1].win_cnt = 99 ;
		}
	}
#endif
	if( Sys->winner != -1 ) round_end_nando() ;
	if( !Sys->win_side ){
		if( !Sys->winner ) pl_data_req( em, em->load_pl_type, 1 ) ;
		else pl_data_req( pl_w, pl_w->load_pl_type, 1 ) ;
#ifdef TARGET_DC
	} else if( Sys->low_mem ){
		/* the files of the scene after the match */
		switch( Sys->home_mode ){
		case HOME_ARCADE :
		case HOME_NETWORK :
			scene_file_req( SCENE_RESULT_1 ) ;
			scene_file_req( SCENE_RESULT_2 ) ;
			country_file_req() ;
			break ;
		case HOME_SURVIVAL :
			scene_file_req( SCENE_SURVIVAL ) ;
			break ;
		case HOME_VERSUS :
		case HOME_REPLAY :
		case HOME_TRAINING :
		case HOME_COLOR_EDIT :
		case HOME_GROOVE_EDIT :
		case HOME_OPTION :
			break ;
		}
	}
#elif defined( CVS2_REV2 )
	} else if( Sys->low_mem ){
		scene_file_req( SCENE_RESULT_1 ) ;
		scene_file_req( SCENE_RESULT_2 ) ;
		country_file_req() ;
	}
#else
	} else if( Sys->win_side == 3 || Sys->event_flag ){
		if( Sys->low_mem ){
			scene_file_req( SCENE_RESULT_1 ) ;
			scene_file_req( SCENE_RESULT_2 ) ;
		}
	} else if( Sys->low_mem ){
		scene_file_req( SCENE_RESULT_1 ) ;
	}
#endif
}

/* a match won: a boss next, the ending, and its kind by the boss beaten */
static void pl_win_set( void )
{
	PLAYER_WORK *em ;

	if( !Sys->win_side ) return ;
#ifdef TARGET_DC
	/* survival ends with its ending once every fighter is beaten */
	if( Sys->home_mode == HOME_SURVIVAL ){
		if( Sys->stage_cnt > 46 && !Sys->battle_type && Sys->play_side ) Sys->ending_flag = 1 ;
		return ;
	}
#endif
	boss_win_ck() ;
	if( Sys->talk_fight_flag || Sys->boss_flag ) return ;
	if( !Sys->vs_flag && Sys->play_side ){
		if( Sys->stage_cnt > 3 ) Sys->ending_flag = 1 ;
	}
	Sys->ending_side = Sys->winner ;
	Sys->ending_type = 0 ;
	em = pl_work[Sys->winner].em_w ;
	if( pl_work[Sys->winner].game_flag & 2 ){
		switch( em->team_pl_type[0] ){
		case PL_AKUMA :
			Sys->ending_type = 1 ;
			break ;
		case PL_RUGAL :
			Sys->ending_type = 2 ;
			break ;
		case PL_SHIN_GOUKI :
			Sys->ending_type = 3 ;
			break ;
		case PL_GOD_RUGAL :
			Sys->ending_type = 4 ;
			break ;
		}
	}
}

/* each fighter's vitality filled by its bonus, 100 a frame */
static void pl_vital_fill( void )
{
	PLAYER_WORK *w ;
	int max ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		w = &pl_work[i] ;
#ifdef TARGET_DC
		if( Sys->home_mode == HOME_SURVIVAL && w->cpu_flag ) continue ;
		if( Sys->home_mode == HOME_VERSUS || Sys->home_mode == HOME_REPLAY ) max = w->hdcp_vital_max ;
		else max = w->vital_max ;
#else
		max = w->vital_max ;
#endif
		if( w->vital_bonus ){
			if( w->vitality != max ){
				w->vitality += 100 ;
				w->vital_bonus -= 100 ;
				if( w->vitality > max ){
					w->vitality = max ;
					w->vital_bonus = 0 ;
				}
			} else {
				w->vital_bonus = 0 ;
			}
		}
	}
}

/* the vitality the winner gets back, by the time left */
static Sint16 round_time_bonus( void )
{
	Sint16 n ;

	if( Sys->round_time_no == 3 ){
		n = 1600 ;
	} else {
		if( Sys->round_time >= 0 ) n = ( Sys->round_time + 1 ) * 300 / ( round_time_tbl[Sys->round_time_no] + 1 ) / 10 ;
		else n = 0 ;
		n *= 100 ;
	}
	return n ;
}

#ifdef TARGET_DC
/* the same on the Dreamcast, by the time left, the wins, the setting, and every tenth win of single matches */
static Sint16 vital_bonus_get( register PLAYER_WORK *pl )
{
	static Sint16 bonus_tbl[4] = { 0, 1000, 2000, 3000 } ;
	register Sint16 n ;
	Sint16 m ;

	if( Sys->round_time_no == 3 ) n = 0 ;	/* no clock: no bonus */
	else {
		if( Sys->round_time >= 0 ) n = Sys->round_time * 2.0f / round_time_tbl[Sys->round_time_no] * 10.0f ;
		else n = 0 ;
		n *= 100 ;
		m = 100 - pl->stage_cnt * 5 ;
		if( m < 10 ) m = 10 ;
		n = n + m * 100 + bonus_tbl[Sys->bonus_kind & 3] ;
		if( Sys->battle_type == BATTLE_SINGLE ){
			if( !( ( pl->stage_cnt + 1 ) % 50 ) ) n += n / 2 ;
			else if( !( ( pl->stage_cnt + 1 ) % 10 ) ) n += n / 5 ;
		}
	}
	return n ;
}
#endif

/* w lost to em: its next member, or its team beaten */
static void pl_lose_set( PLAYER_WORK *w, PLAYER_WORK *em )
{
#ifdef TARGET_DC
	if( Sys->home_mode == HOME_SURVIVAL ){
		Sys->win_side |= em->side_bit ;
		Sys->play_side &= ~w->side_bit ;
		return ;
	}
#endif
	if( Sys->battle_type == BATTLE_SINGLE ){
		if( em->round_win_cnt == Sys->round_win_max ){
			Sys->win_side |= em->side_bit ;
			Sys->play_side &= ~w->side_bit ;
			pl_team_win( em ) ;
		}
	} else if( w->team_no == w->team_cnt - 1 ){
		Sys->win_side |= em->side_bit ;
		Sys->play_side &= ~w->side_bit ;
		pl_team_win( em ) ;
	} else {
		w->team_no ++ ;
		w->load_pl_type = w->team_pl_type[w->team_order[w->team_no]] ;
		w->load_color = w->team_color[w->team_order[w->team_no]] ;
		w->load_dm_rate = w->team_ratio[w->team_order[w->team_no]] ;
	}
}

/* a round won in a single match */
static void pl_win_add( PLAYER_WORK *w )
{
#ifdef CVS2_REV2
	if( Sys->battle_type == BATTLE_SINGLE ){
#else
	if( Sys->round_win_max ){
#endif
		w->round_win_cnt ++ ;
		if( w->round_win_cnt > Sys->round_win_max ) w->round_win_cnt = Sys->round_win_max + 1 ;
	}
}

/* a match won without a member lost, or in a single match's last round */
static void pl_team_win( PLAYER_WORK *w )
{
#ifdef CVS2_REV2
	if( Sys->battle_type != BATTLE_SINGLE ){
#else
	if( !Sys->round_win_max ){
#endif
		if( !w->team_no ){
			Sys->straight_flag = 1 ;
			Sys->straight_cnt ++ ;
		}
	} else if( Sys->round_no == Sys->round_win_max - 1 ){
		Sys->straight_flag = 1 ;
		Sys->straight_cnt ++ ;
	}
}

/* back to the title */
void play_exit( void )
{
	Sys->scene_no = 0 ;
	Sys->routine_0 = 0 ;
	Sys->routine_1 = 0 ;
	Sys->routine_0 = 0 ;
	Sys->routine_2 = 0 ;
	Sys->routine_3 = 0 ;
	Sys->exit_flag = 0 ;
	Sys->play_side = 0 ;
	Sys->entry_side = 3 ;
	Sys->new_side = 3 ;
}

/* the test menu */
void play_test_set( void )
{
#ifdef TARGET_DC
	rp_from_end = 0 ;
#endif
	Sys->play_mode = PLAY_TEST ;
	Sys->task_no = 3 ;
#ifdef CVS2_REV2
	Sys->task_step = 7 ;
#else
	Sys->task_step = 6 ;
#endif
	Sys->scene_no = 0 ;
	Sys->routine_0 = 0 ;
	Sys->routine_1 = 0 ;
	Sys->routine_0 = 0 ;
	Sys->routine_2 = 0 ;
	Sys->routine_3 = 0 ;
	Sys->exit_flag = 0 ;
}

#ifdef CVS2_REV2
/* the replay mode's list, coming back to the replay's end after (on the US disc, the test menu again) */
void play_file_set( void )
{
#ifdef TARGET_DC
	rp_from_end = 1 ;
#endif
	Sys->play_mode = PLAY_TEST ;
	Sys->task_no = 3 ;
	Sys->task_step = 7 ;
	Sys->scene_no = 0 ;
	Sys->routine_0 = 0 ;
	Sys->routine_1 = 0 ;
	Sys->routine_0 = 0 ;
	Sys->routine_2 = 0 ;
	Sys->routine_3 = 0 ;
	Sys->exit_flag = 0 ;
}
#endif

/* the game over; on the Dreamcast, a replay's end */
void play_over_set( void )
{
	Sys->routine_2 = Sys->routine_3 = Sys->exit_flag = 0 ;
	Sys->timer7 = 0 ;
	Sys->pose_end = 0 ;
#ifdef TARGET_DC
	replay_off() ;
#endif
	Sys->routine_0 = 8 ;
	Sys->routine_1 = 0 ;
}

/* the game speed: an extra frame every speed_wait */
void speed_init( void )
{
	Sys->speed_extra = 0 ;
	Sys->frame_disp_flag = 1 ;
	Sys->speed_wait = 0 ;
	if( Sys->speed_level ) Sys->speed_wait = 9 - Sys->speed_level ;
	Sys->speed_timer = Sys->speed_wait ;
}

static void speed_move( void )
{
	Sys->speed_extra = 0 ;
	Sys->frame_disp_flag = 1 ;
	if( Sys->speed_level && -- Sys->speed_timer == 0 ){
		Sys->speed_timer = Sys->speed_wait ;
		Sys->speed_extra = 1 ;
		Sys->frame_disp_flag = 0 ;
	}
}

/*==============================================================*/
/*			The computer's team against a side, by the side's	*/
/*			wins: the stage, the groove, the members, their		*/
/*			ratios and colours									*/
/*==============================================================*/
void next_stage_set( PLAYER_WORK *pl )
{
	static Sint8 ratio_tbl[18] = {	/* the ratios less one, three to a team: of three members, then of two */
		1, 0, 0,	0, 1, 0,	0, 0, 1,
		1, 1, -1,	2, 0, -1,	0, 2, -1,
	} ;
	PLAYER_WORK *em ;
	int i, n, no, rnd ;

#ifdef TARGET_DC
	/* survival's next fighter, and training's stage */
	if( Sys->home_mode == HOME_SURVIVAL ){
		suv_stage_set( pl ) ;
		return ;
	}
	if( Sys->home_mode == HOME_TRAINING ){
		stage_no = 10 ;
		return ;
	}
#endif
	if( ( Sys->task_step != 1 || Sys->scene_no != 1 ) && pl->cpu_flag ) return ;
	em = pl->em_w ;
	if( 0 ) em = pl->em_w ;	/* left out of the build */
	i = 0 ;
	n = 0 ;
	rnd = Rnd() % 3 ;
	no = pl->stage_cnt ;
	CpuHereCheck( pl ) ;
	if( Sys->boss_flag ) return ;
	if( no < 5 ){
		stage_no = stage_tbl[pl->route_no * 5 + no] ;
		if( !pl->code_flag ) em->groove = com_groove[pl->pl_index][no] ;
		else em->groove = com_code_groove[pl->pl_index][no] ;
#ifdef CVS2_REV2
		em->snk_groove = groove_snk_ck( em->pl_index, em->groove ) ;
#else
		em->snk_groove = groove_snk_ck( em->groove ) ;
#endif
		for( i = 0 ; i < 3 ; i ++ ){
			if( !pl->code_flag ) em->team_pl_type[i] = com_team[pl->pl_index][no * 3 + i] ;
			else em->team_pl_type[i] = com_code_team[pl->pl_index][no * 3 + i] ;
			em->team_order[i] = i ;
			em->team_color[i] = 0 ;
			if( em->team_pl_type[i] != -1 ) n ++ ;
		}
		em->team_cnt = n ;
		for( i = 0 ; i < 3 ; i ++ ){
			switch( n ){
			case 3 :
				em->team_ratio[i] = ratio_tbl[rnd * 3 + i] ;
				break ;
			case 2 :
				em->team_ratio[i] = ratio_tbl[( rnd + 3 ) * 3 + i] ;
				break ;
			case 1 :
			default :
				if( !i ) em->team_ratio[i] = 3 ;
				else em->team_ratio[i] = -1 ;
				break ;
			}
			if( Sys->battle_type ) em->team_ratio[i] = 1 ;
			em->team_color[i] = cpu_color_get( em->pl_index, i ) ;
		}
		if( !pl->code_flag ){
			if( no == 4 && !( pl->game_flag & 4 ) && ( !( pl->game_flag & 1 ) || pl->game_flag & 64 ) ){
				pl->game_flag |= 4 ;
				Sys->talk_req = 1 ;
			}
		} else if( Sys->battle_type == BATTLE_3ON3 ){
			if( no == 4 ) stage_no = 9 ;
			else stage_no = 8 ;
		} else if( em->team_pl_type[0] == PL_SHIN_GOUKI || em->team_pl_type[0] == PL_GOD_RUGAL ){
			stage_no = 9 ;
		} else {
			stage_no = 8 ;
		}
	} else {
		BossBattleSet( pl ) ;
	}
}

#ifdef CVS2_REV2
/* the last boss no longer chosen straight away */
static void boss_select_clr( void )
{
	Sys->boss_select_flag = 0 ;
}
#endif

/* 1 for the S, N and K grooves, and in the second version for a side's edited one like them */
#ifdef CVS2_REV2
int groove_snk_ck( int side, int groove )
#else
int groove_snk_ck( int groove )
#endif
{
	switch( groove ){
	case 0 :
	case 1 :
	case 2 :
		return 0 ;
	case 3 :
	case 4 :
	case 5 :
		return 1 ;
	case 6 :
	case 7 :
#ifdef CVS2_REV2
		if( Sys->ed_gauge[side][groove - 6] >= 3 && Sys->ed_gauge[side][groove - 6] <= 5 ) return 1 ;
#endif
		return 0 ;
	}
	return 0 ;
}

/*==============================================================*/
/*			The versus screen's order of the members, picked	*/
/*			by each side										*/
/*==============================================================*/
static void vs_member_set( void )
{
	Sys->timer7 = 0 ;
	switch( Sys->routine_2 ){
	case 0 :
		oder_sel_sub( &pl_work[0] ) ;
		oder_sel_sub( &pl_work[1] ) ;
		if( Sys->routine_3 == 3 ){
			Sys->timer5 = 60 ;
			Sys->routine_2 ++ ;
		}
		break ;
	case 1 :
		if( -- Sys->timer5 < 0 ) Sys->routine_1 ++ ;
		break ;
	}
}

/* a side's order: a member a key, start or the time for the rest in turn */
#ifdef TARGET_US
static void oder_sel_sub( register PLAYER_WORK *w )	/* w held in a register, as the US build has it */
#else
static void oder_sel_sub( PLAYER_WORK *w )
#endif
{
	Sint8 no, i, j ;

	switch( ORDER_WK( w )->step ){
	case 0 :
#ifdef TARGET_DC
		if( Sys->home_mode == HOME_REPLAY ){	/* the team keeps its last order */
			if( Sys->low_mem ) pl_data_req( w, w->team_pl_type[w->team_order[0]], 0 ) ;
			Sys->routine_3 |= 1 << w->pl_index ;
			ORDER_WK( w )->step = 3 ;
			goto order_end ;
		} else
#endif
		{
			ORDER_WK( w )->step ++ ;
			ORDER_WK( w )->timer2 = 180 ;
			w->team_order[0] = 0 ;
			ORDER_WK( w )->member[0] = 0 ;
			w->team_order[1] = 1 ;
			ORDER_WK( w )->member[1] = 1 ;
			ORDER_WK( w )->member[2] = w->team_order[2] = 2 ;
			ORDER_WK( w )->cnt = 0 ;
			ORDER_WK( w )->num = w->team_cnt ;
#ifdef TARGET_DC
			{
				int mode = Sys->home_mode ;

				if( ( !mode && Sys->battle_type == BATTLE_SINGLE ) || ( mode == HOME_VERSUS && Sys->battle_type == BATTLE_SINGLE ) || mode == HOME_TRAINING ){
					if( Sys->low_mem ) pl_data_req( w, w->team_pl_type[0], 0 ) ;
					goto order_end ;
				}
			}
			if( !( Sys->play_side & ( 1 << w->pl_index ) ) || w->team_cnt == 1 || ( Sys->home_mode == HOME_VERSUS && w->cpu_flag ) ){
#elif defined( CVS2_REV2 )
			if( Sys->battle_type == BATTLE_SINGLE ){
				if( Sys->low_mem ) pl_data_req( w, w->team_pl_type[0], 0 ) ;
				goto order_end ;
			}
			if( !( Sys->play_side & ( 1 << w->pl_index ) ) || w->team_cnt == 1 ){
#else
			if( Sys->battle_type == BATTLE_SINGLE ) goto order_end ;
			if( !( Sys->play_side & ( 1 << w->pl_index ) ) || w->team_cnt == 1 ){
#endif
				Sys->timer7 |= 1 << w->pl_index ;
				vs_mark_set( w ) ;
				CpSnd_cm_sd_Req( w->pl_index + 120, 8 ) ;
#ifdef CVS2_REV2
				if( Sys->low_mem ) pl_data_req( w, w->team_pl_type[0], 0 ) ;
#endif
				goto order_end ;
			}
		}
		break ;
	case 1 :
		if( w->side_sw->on & KEY_START ){	/* start: the rest in the order they are */
			Sys->timer7 |= 1 << w->pl_index ;
			vs_mark_set( w ) ;
			CpSnd_cm_sd_Req( w->pl_index + 120, 8 ) ;
#ifdef CVS2_REV2
			if( Sys->low_mem ){
				if( !ORDER_WK( w )->cnt ) pl_data_req( w, w->team_pl_type[0], 0 ) ;
			}
#endif
			goto order_end ;
		}
		if( -- ORDER_WK( w )->timer2 < 0 || ORDER_WK( w )->cnt == ORDER_WK( w )->num ) goto order_load ;
#ifdef TARGET_DC
		no = order_key_get( w ) ;	/* the two programs' sources spell this test apart */
		if( no < 0 ) break ;
#else
		if( ( no = order_key_get( w ) ) < 0 ) break ;
#endif
		else if( ORDER_WK( w )->member[no] < 0 ) break ;
		CpSnd_cm_sd_Req( w->pl_index + 120, 8 ) ;
		vs_mark_set( w ) ;
		ORDER_WK( w )->step ++ ;
		ORDER_WK( w )->timer = 16 ;
		Sys->timer7 |= 1 << w->pl_index ;
#ifdef CVS2_REV2
		if( Sys->low_mem && !ORDER_WK( w )->cnt ) pl_data_req( w, w->team_pl_type[no], 0 ) ;	/* the first one's data */
#endif
		ORDER_WK( w )->order[ORDER_WK( w )->cnt] = no ;
		ORDER_WK( w )->member[no] = -1 ;
		ORDER_WK( w )->cnt ++ ;
		if( ORDER_WK( w )->cnt + 1 == ORDER_WK( w )->num ){
			j = 0 ;
			for( i = 0 ; i < ORDER_WK( w )->num ; i ++ ){
				if( ORDER_WK( w )->member[i] < 0 ) continue ;
				ORDER_WK( w )->order[ORDER_WK( w )->cnt + j ++] = ORDER_WK( w )->member[i] ;
			}
			for( i = 0 ; i < ORDER_WK( w )->num ; i ++ ) w->team_order[i] = ORDER_WK( w )->order[i] ;
			Sys->routine_3 |= 1 << w->pl_index ;
			ORDER_WK( w )->step = 3 ;
		}
		break ;
	order_load :
#ifdef CVS2_REV2
		if( Sys->low_mem && ORDER_WK( w )->timer2 < 0 && !ORDER_WK( w )->cnt ) pl_data_req( w, w->team_pl_type[0], 0 ) ;
#endif
	order_end :
		j = 0 ;
		for( i = 0 ; i < ORDER_WK( w )->num ; i ++ ){
			if( ORDER_WK( w )->member[i] < 0 ) continue ;
			ORDER_WK( w )->order[ORDER_WK( w )->cnt + j ++] = ORDER_WK( w )->member[i] ;
		}
		for( i = 0 ; i < ORDER_WK( w )->num ; i ++ ) w->team_order[i] = ORDER_WK( w )->order[i] ;
		Sys->routine_3 |= 1 << w->pl_index ;
		ORDER_WK( w )->step = 3 ;
#ifdef TARGET_DC
		if( Sys->home_mode == HOME_NETWORK ) net_flag_set( 1 ) ;
#endif
		break ;
	case 2 :
		if( -- ORDER_WK( w )->timer < 0 ){
			ORDER_WK( w )->step = 1 ;
			ORDER_WK( w )->timer = 0 ;
		}
		break ;
	case 3 :
		break ;
	}
}

/* the member a side's buttons pick, -1 none */
static Sint8 order_key_get( PLAYER_WORK *w )
{
	Sint8 no = -1 ;

	if( w->cpu_flag ) return -1 ;
	if( ( w->side_sw->now & ( KEY_LP | KEY_LK ) ) == ( KEY_LP | KEY_LK ) ) no = 0 ;
	else if( ( w->side_sw->now & ( KEY_MP | KEY_MK ) ) == ( KEY_MP | KEY_MK ) ) no = 1 ;
	else if( ( w->side_sw->now & ( KEY_HP | KEY_HK ) ) == ( KEY_HP | KEY_HK ) && w->team_cnt == 3 ) no = 2 ;
	return no ;
}

/* a member's colour: the first not worn by the same character already */
Sint8 cpu_color_get( int side, int no )
{
	int chr, col ;

	if( ( chr = pl_work[side].team_pl_type[no] ) == -1 ) return 0 ;
	col = 0 ;
	while( color_used_ck( side, no, chr, col ) ){
		col ++ ;
		if( Sys->play_side & ( 1 << side ) ) col %= 9 ;
		else col &= 7 ;
	}
	return col ;
}

/* 0xff when a member before, or the other side's, is chr in col */
static Uint8 color_used_ck( int side, int no, int chr, int col )
{
	Sint8 *type, *color ;
	int i, other ;

	i = 0 ;
	other = side ^ 1 ;
	color = &pl_work[side].team_color[0] ;
	type = &pl_work[side].team_pl_type[0] ;
	for( ; i < no ; i ++ ){
		if( *type == chr && *color == col ) return 0xff ;
		color ++ ;
		type = type + 1 ;	/* type stepped as a sum */
	}
	color = &pl_work[other].team_color[0] ;
	type = &pl_work[other].team_pl_type[0] ;
	for( i = 0 ; i < 3 ; i ++ ){
		if( *type == chr && *color == col ) return 0xff ;
		color ++ ;
		type = type + 1 ;
	}
	return 0 ;
}

/****************************************************************/
/*			A frame of the fight, for other scenes				*/
/****************************************************************/
void fight_move( void )
{
	nando_move() ;
	game_move_sub() ;
	play_disp() ;
	SysTransSet( game_disp ) ;
}

/* the ending next, and its kind by the boss beaten */
static void play_ending_set( void )
{
	PLAYER_WORK *em ;

#ifdef TARGET_DC
	if( Sys->home_mode == HOME_SURVIVAL ){
		Sys->scene_no = 2 ;
		Sys->routine_0 = 3 ;
		Sys->routine_1 = 0 ;
		Sys->winner = Sys->win_side & 1 ? 0 : 1 ;
		return ;
	}
#endif
	Sys->scene_no = 4 ;
	Sys->routine_0 = Sys->routine_1 = 0 ;
	Sys->winner = Sys->win_side & 1 ? 0 : 1 ;
	Sys->ending_type = 0 ;
	Sys->ending_side = Sys->winner ;
	em = pl_work[Sys->winner].em_w ;
	if( pl_work[Sys->winner].game_flag & 2 ){
		switch( em->team_pl_type[0] ){
#ifdef TARGET_DC
		/* the secrets the ending opens */
		case PL_AKUMA :
			Sys->ending_type = 1 ;
			if( !option_w.edit_open ){
				Sys->new_open |= 1 ;
				if( option_w.point_free ) Sys->new_open |= 16 ;
			}
			break ;
		case PL_RUGAL :
			Sys->ending_type = 2 ;
			if( !option_w.edit_open ){
				Sys->new_open |= 1 ;
				if( option_w.point_free ) Sys->new_open |= 16 ;
			}
			break ;
		case PL_SHIN_GOUKI :
			Sys->ending_type = 3 ;
			if( !SEL_BIT( Sys->char_enable, PL_SHIN_GOUKI ) ) Sys->new_open |= 2 ;
			if( !option_w.code_open ){
				if( SEL_BIT( Sys->char_enable, PL_GOD_RUGAL ) ) Sys->new_open |= 4 ;
			}
			Sys->lose_pl_type = PL_SHIN_GOUKI ;
			break ;
		case PL_GOD_RUGAL :
			Sys->ending_type = 4 ;
			if( !SEL_BIT( Sys->char_enable, PL_GOD_RUGAL ) ) Sys->new_open |= 2 ;
			if( !option_w.code_open ){
				if( SEL_BIT( Sys->char_enable, PL_SHIN_GOUKI ) ) Sys->new_open |= 4 ;
			}
			Sys->lose_pl_type = PL_GOD_RUGAL ;
			break ;
#else
		case PL_AKUMA :
			Sys->ending_type = 1 ;
			break ;
		case PL_RUGAL :
			Sys->ending_type = 2 ;
			break ;
		case PL_SHIN_GOUKI :
			Sys->ending_type = 3 ;
			break ;
		case PL_GOD_RUGAL :
			Sys->ending_type = 4 ;
			break ;
#endif
		}
	}
}

/* the member fighting now's palette line and colour's name */
#ifdef TARGET_DC
/* survival's time so far, in minutes, seconds and hundredths, on the side that plays */
static void suv_disp_timer( void )
{
	char str[16] ;
	int min, sec, frame, time ;

	if( Sys->home_mode != HOME_SURVIVAL ) return ;
	if( fade_cnt() ) return ;
	if( Sys->routine_1 == 7 || ( Sys->routine_1 == 6 && Sys->routine_2 == 7 ) ) return ;
	time = Sys->surv_time ;
	min = time / 3600 ;
	sec = ( time - min * 3600 ) / 60 ;
	frame = ( time - min * 3600 - sec * 60 ) / 60.0f * 100.0f ;
	if( min > 99 ){
		min = 99 ;
		sec = 59 ;
		frame = min ;
	}
	sprintf( str, "%02d'%02d\"%02d", min, sec, frame ) ;
	if( Sys->entry_side == 1 ) GTrPrint( 440, 404, 9, "%s", str ) ;
	else GTrPrint( 64, 404, 9, "%s", str ) ;
}
#endif

#ifdef TARGET_DC
static void pl_member_init( PLAYER_WORK *pl_w )
{
	void *pal ;
	Sint8 *name ;
	int chr, no ;

	chr = pl_w->team_pl_type[pl_w->team_order[pl_w->team_no]] ;
	if( pl_w->pl_color <= 7 ) return ;
	switch( Sys->home_mode ){
	case HOME_GROOVE_EDIT :
	case HOME_COLOR_EDIT :
	case HOME_OPTION :
		return ;
	case HOME_ARCADE :
	case HOME_SURVIVAL :
	case HOME_VERSUS :
	case HOME_TRAINING :
		pal = col_edit_pal[chr] ;
		name = col_edit_name[chr] ;
		break ;
	case HOME_NETWORK :
		/* the other side's colours come over the line */
		if( net_my_side == pl_w->pl_index ){
			pal = col_edit_pal[chr] ;
			name = col_edit_name[chr] ;
		} else {
			pal = member_col[pl_w->team_order[pl_w->team_no] + pl_w->pl_index * 3] ;
			if( net_no_outside ) name = col_edit_name[chr] ;
			else name = net_data_p->name[chr] ;
		}
		break ;
	case HOME_REPLAY :
		/* the replay keeps each member's; no is its place in the file */
		pal = &replay_file.pal[( no = pl_w->pl_index * 3 + pl_w->team_order[pl_w->team_no] ) * 32] ;
		name = replay_file.name[no] ;
		break ;
	}
	memcpy( Sys->edit_pal[pl_w->pl_index], pal, sizeof( Sys->edit_pal[pl_w->pl_index] ) ) ;
	memcpy( Sys->col_name[pl_w->pl_index], name, 8 ) ;
}
#else
static void pl_member_init( PLAYER_WORK *pl_w )
{
	int chr ;

	chr = pl_w->team_pl_type[pl_w->team_order[pl_w->team_no]] ;
	memcpy( Sys->edit_pal[pl_w->pl_index], col_edit_pal[chr], sizeof( Sys->edit_pal[pl_w->pl_index] ) ) ;
	memcpy( Sys->col_name[pl_w->pl_index], col_edit_name[chr], 8 ) ;
}
#endif

#ifdef TARGET_DC
/* the training's gauge filled a little, after a pause once used */
static void tr_gauge_inc( int side )
{
	PLAYER_WORK *w ;

	w = &pl_work[side] ;
	if( w->gauge_fill_cnt ){
		w->gauge_fill_cnt -- ;
	} else {
		super_calc( w, 1 ) ;
		if( !w->max_timer ) sp_gauge_up( w ) ;
	}
}

/* the training's gauge setting, each frame: 2 refilled, 3 kept full by the groove */
static void training_check( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( Sys->gauge_mode[i] == 2 && !Sys->finish_timer && !( pl_work[0].sa_stop_flag | pl_work[1].sa_stop_flag ) ){
			tr_gauge_inc( i ) ;
		} else {
			if( Sys->gauge_mode[i] == 3 ){
				w = &pl_work[i] ;
				switch( w->groove_type ){
				case 0 :
					super_calc( w, 168 ) ;
					break ;
				case 1 :
					if( w->routine_1 || w->routine_2 != 8 ){
						super_calc( w, 144 ) ;
						if( w->orig_combo_timer > 1 ){
							w->orig_combo_timer = w->gauge ;
							w->orig_combo_wait = 3 ;
						}
					}
					break ;
				case 2 :
					super_calc( w, 192 ) ;
					break ;
				case 3 :
					if( w->vitality >= 0 && w->gauge != 100 ){
						super_calc( w, 100 ) ;
						sp_gauge_up( w ) ;
					}
					break ;
				case 4 :
					if( w->max_timer == 0 ){
						super_calc( w, 216 ) ;
					} else if( w->gauge < 216 ){
						w->gauge = 216 ;
						pl_gauge_se_set( w ) ;
						pl_gauge_se2_set( w ) ;
					}
					break ;
				case 5 :
					if( w->vitality >= 0 && w->gauge != 72 ){
						super_calc( w, 72 ) ;
						sp_gauge_up( w ) ;
					}
					break ;
				case -1 :
					break ;
				}
			}
			pl_work[i].gauge_fill_cnt = 0 ;
		}
	}
}
#endif
