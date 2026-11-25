/* Task 1, the attract: the ranking, the opening and a computer-played fight in turn, and with
   credits in the title, until a player starts. Its coin, credit and copyright messages. */
#include "player.h"
#include "naomi.h"
#include "scr.h"
#include "op.h"
#include "key.h"

extern void win_box_disp( NLVERTEX01 *vt ) ;	/* a box from corner vt[0] to vt[1], in vt[0]'s colour */
extern void *memset( void *s, int c, unsigned long n ) ;
extern unsigned long strlen( const char *s ) ;

#ifdef TARGET_DC
#include "font.h"

extern int soft_reset_ck( int game ) ;
extern void pause_init( void ) ;
extern void vms_boot_load( void ) ;	/* the save data read from the memory card */
extern void ngp_link_start( void ) ;	/* the link to the Neo Geo Pocket's Card Fighters 2 started */
extern int ngp_link_ck( void ) ;	/* 1 once it is linked, 0 while it waits, else an error */
extern void secret_all_open( void ) ;	/* every secret of the options opened */
#endif
#ifdef CVS2_REV2
extern int groove_snk_ck( int side, int groove ) ;	/* 1 for the S, N and K grooves, and for a side's edited one like them */
#endif

static Sint8 coin_blink ;	/* the coin messages blink: 1 shown */
static Sint8 coin_timer ;	/* and the frames to the next blink */

static void attract_init( void ) ;
static void attract_ranking( void ) ;
static void attract_opening( void ) ;
static void attract_demo( void ) ;
static void attract_coin( void ) ;
static void attract_demo_init( void ) ;
static void attract_demo_move( void ) ;
static void attract_coin_init( void ) ;
static void attract_coin_move( void ) ;
static void attract_obj_set( int no ) ;
static void attract_obj_move( PLAYER_WORK *w ) ;
#ifdef TARGET_DC
static void attract_vms_load( void ) ;
static void attract_link( void ) ;
static void attract_link_init( void ) ;
static void attract_link_wait( void ) ;
static void attract_link_disp( void ) ;
static void attract_link_end( void ) ;
static void attract_logo( void ) ;
static void attract_logo_init( void ) ;
static void attract_logo_move( void ) ;
static void attract_logo_next( void ) ;
static void attract_adx( void ) ;
static void attract_adx_init( void ) ;
static void attract_adx_move( void ) ;
static void attract_vms_next( void ) ;
static void attract_coin_end( void ) ;
extern void game_start( int side ) ;	/* the home menu's and the network's too */
extern void ver_disp( void ) ;
#else
static void start_ck( void ) ;
static void game_start( int side ) ;
#endif

/****************************************************************/
/*			Task 1: the attract, until a coin goes in or, in	*/
/*			free play, a player starts							*/
/****************************************************************/
void task_attract( void )
{
	static void ( *attract_jmp[] )( void ) = {
		attract_init,
		attract_ranking,
		attract_opening,
		attract_ranking,
		attract_demo,
		attract_coin,
#ifdef TARGET_DC
		attract_vms_load,
		attract_logo,
		attract_logo_next,
		attract_adx,
		attract_vms_next,
		attract_link,
#endif
	} ;

	attract_jmp[Sys->task_step]() ;
	random() ;
#ifdef TARGET_DC
	if( soft_reset_ck( 0 ) ) return ;
	if( Sys->play_mode == PLAY_DEMO ){
		if( ( sw_work[0].on & KEY_START || sw_work[1].on & KEY_START )
		 && Sys->task_step != 6 && Sys->task_step != 7 && Sys->task_step != 8 && Sys->task_step != 9
		 && Sys->task_step != 10 && Sys->task_step != 5 && Sys->task_step != 11 ){
			Sys->task_step = 5 ;
			Sys->scene_no = 0 ;
		}
	}
#else
	test_sw_ck() ;
	if( Sys->play_mode == PLAY_DEMO && Sys->task_step != 5 ){
		if( credit_conf->CoinFlag != NLA_FREEPLAY ){
			if( ( credit_info.Player[0].Credit != 0 ) | ( credit_info.Player[0].Remain != 0 )
			 | ( credit_info.Player[1].Credit != 0 ) | ( credit_info.Player[1].Remain != 0 ) ){
				Sys->task_step = 5 ;
				Sys->scene_no = 0 ;
			}
		}
		else start_ck() ;
	}
#endif
}

/*==============================================================*/
/*			The attract's set-up								*/
/*==============================================================*/
static void attract_init( void )
{
	Sys->task_step ++ ;
	Sys->scene_no = 0 ;
	Sys->routine_0 = 0 ;
	Sys->routine_1 = 0 ;
	Sys->routine_2 = 0 ;
	Sys->routine_3 = 0 ;
	Sys->exit_flag = 0 ;
	Sys->play_mode = PLAY_DEMO ;
	Sys->pl_stop = 0 ;
	Sys->entry_stop = 0 ;
	Sys->home_mode = HOME_ARCADE ;
	if( !Sys->attract_load ){
		Sys->attract_load = 1 ;
		scene_file_load( SCENE_RANKING ) ;
		scene_file_load( SCENE_OPENING_6 ) ;
	}
	if( Sys->attract_step ){
		Sys->task_step = Sys->attract_step ;
		Sys->attract_step = 0 ;
	}
	memset( &sys_work.stage_cnt, 0, SYS_HALF ) ;
	work_init() ;
#ifdef TARGET_DC
	unk_8C29B8E0 = 0 ;
	sys_conf_set() ;
#endif
	coin_blink = 1 ;
	coin_timer = 20 ;
	cam_init( 0 ) ;
	back_color_set( 0 ) ;
	light_set( 0 ) ;
	fog_set( 0 ) ;
#ifndef TARGET_DC
	nlaChangeCreditSequence( 0, NLA_SEQUENCE_START ) ;
	nlaChangeCreditSequence( 1, NLA_SEQUENCE_START ) ;
#endif
	Palette_Init() ;
	Texture_Init() ;
	fade_init() ;
	load_init() ;
}

/*==============================================================*/
static void attract_opening( void )
{
	opening() ;
}

/*==============================================================*/
/*			The computer plays a fight							*/
/*==============================================================*/
static void attract_demo( void )
{
	static void ( *attract_demo_jmp[] )( void ) = {
		attract_demo_init,
		attract_demo_move,
	} ;

	attract_demo_jmp[Sys->scene_no]() ;
}

/*==============================================================*/
static void attract_demo_init( void )
{
	PLAYER_WORK *pl ;
	int i ;

	if( load_ck() ) return ;
	match_conf_set() ;
#ifdef TARGET_DC
	pause_init() ;
#endif
	work_init() ;
	Palette_Init() ;
	Texture_Init() ;
	cam_init( 0 ) ;
	back_color_set( 0 ) ;
	stream_stop() ;
	scene_load( SCENE_EFFECT ) ;
	scene_load( SCENE_STAGE ) ;
	scene_load( SCENE_TITLE_SPR ) ;
	char_tex_top = 16 ;
	for( i = 0 ; i < 2 ; i ++ ){
		pl = &pl_work[i] ;
#ifdef CVS2_REV2
		pl_work_clear( i ) ;
#endif
		pl->team_no = 0 ;
		pl->round_win_cnt = 0 ;
		pl->gauge_keep = 0 ;
		pl->pl_index = i ;
		pl->groove_no = pl->groove = random() % 6 ;
		if( pl->groove_no == 1 ) pl->groove_no = pl->groove = 3 ;
#ifdef CVS2_REV2
		pl->snk_groove = groove_snk_ck( pl->pl_index, pl->groove ) ;
#else
		pl_work_clear( i ) ;
#endif
		pl_data_set( pl ) ;
		char_init( &char_data[pl->pl_index] ) ;
	}
	pl_work[0].side_bit = 1 ;
	pl_work[1].side_bit = 2 ;
	pl_work[0].em_w = &pl_work[1] ;
	pl_work[1].em_w = &pl_work[0] ;
	pl_work[0].cpu_flag = 1 ;
	pl_work[1].cpu_flag = 1 ;
	memset( &sys_work.stage_cnt, 0, SYS_HALF ) ;
	round_init() ;
	Sys->no_disp_flag = 1 ;
	Sys->no_appear = 1 ;
	Sys->cpu_difficulty = 7 ;
	Sys->round_time = 0 ;
	cpu_level_init() ;
	stg_sound_load() ;
	pl_sound_load() ;
	cam_init( 1 ) ;
	back_color_set( stage_no + 8 ) ;
	stg_fog_set() ;
	stg_light_set() ;
	stg_ef_set() ;
	attract_obj_set( 4 ) ;
	Sys->scene_no ++ ;
	Sys->routine_0 = Sys->routine_1 = Sys->routine_2 = Sys->routine_3 = Sys->exit_flag = 0 ;
	Sys->timer0 = 1800 ;
	fight_move() ;
}

/*==============================================================*/
static void attract_demo_move( void )
{
	coin_disp() ;
	credit_disp() ;
	fight_move() ;
	SysTransSet( scene_disp_e ) ;
	SysTransSet( attract_disp ) ;
	if( -- Sys->timer0 == 0 ){
		Sys->task_step = Sys->scene_no = Sys->routine_0 = Sys->routine_1 = Sys->routine_2
			= Sys->routine_3 = Sys->exit_flag = 0 ;
		stream_stop() ;
		se_all_off() ;
	}
}

/*==============================================================*/
/*			The ranking											*/
/*==============================================================*/
static void attract_ranking( void )
{
	coin_disp() ;
	credit_disp() ;
	ranking_main() ;
}

#ifdef TARGET_DC
/*==============================================================*/
/*			The save data read from the memory card				*/
/*==============================================================*/
static void attract_vms_load( void )
{
	vms_boot_load() ;
}

/*==============================================================*/
/*			The link to Card Fighters 2							*/
/*==============================================================*/
static void attract_link( void )
{
	static void ( *attract_link_jmp[] )( void ) = {
		attract_link_init,
		attract_link_wait,
		attract_link_disp,
		attract_link_end,
	} ;

	attract_link_jmp[Sys->scene_no]() ;
}

/*==============================================================*/
static void attract_link_init( void )
{
	Sys->scene_no ++ ;
	Sys->routine_0 = Sys->routine_1 = Sys->routine_2 = Sys->routine_3 = Sys->exit_flag = 0 ;
	Sys->timer0 = 120 ;
	ngp_link_start() ;
}

/*==============================================================*/
/*			Linked, the secrets opened; else no message			*/
/*==============================================================*/
static void attract_link_wait( void )
{
	int ret ;

	if( ( ret = ngp_link_ck() ) == 0 ) return ;
	if( ret == 1 ){
		Sys->scene_no ++ ;
		secret_all_open() ;
	}
	else Sys->scene_no += 2 ;
}

/*==============================================================*/
/*			"Card Fighters 2's link confirmed." and "All the	*/
/*			secret factors opened.", for a while				*/
/*==============================================================*/
static void attract_link_disp( void )
{
	font_print( 100.0f, 214.0f, 0.9f, "\x83\x4a\x81\x5b\x83\x68\x83\x74\x83\x40\x83\x43\x83\x5e\x81\x5b\x83\x59\x82\x51\x82\xcc\x90\xda\x91\xb1\x82\xf0\x8a\x6d\x94\x46\x82\xb5\x82\xdc\x82\xb5\x82\xbd\x81\x42" ) ;
	font_print( 100.0f, 246.0f, 0.9f, "\x83\x56\x81\x5b\x83\x4e\x83\x8c\x83\x62\x83\x67\x83\x74\x83\x40\x83\x4e\x83\x5e\x81\x5b\x82\xf0\x91\x53\x82\xc4\x8a\x4a\x95\xfa\x82\xb5\x82\xdc\x82\xb5\x82\xbd\x81\x42" ) ;
	if( -- Sys->timer0 == 0 ){
		Sys->task_step = 7 ;
		Sys->scene_no = Sys->routine_0 = Sys->routine_1 = Sys->routine_2 = Sys->routine_3 = Sys->exit_flag = 0 ;
	}
}

/*==============================================================*/
static void attract_link_end( void )
{
	Sys->task_step = 7 ;
	Sys->scene_no = Sys->routine_0 = Sys->routine_1 = Sys->routine_2 = Sys->routine_3 = Sys->exit_flag = 0 ;
}

/*==============================================================*/
/*			A logo (scene 66), faded in from black and out to	*/
/*			white												*/
/*==============================================================*/
static void attract_logo( void )
{
	static void ( *attract_logo_jmp[] )( void ) = {
		attract_logo_init,
		attract_logo_move,
	} ;

	attract_logo_jmp[Sys->scene_no]() ;
}

/*==============================================================*/
static void attract_logo_init( void )
{
	Sys->scene_no ++ ;
	Sys->routine_0 = Sys->routine_1 = Sys->routine_2 = Sys->routine_3 = Sys->exit_flag = 0 ;
	Sys->timer0 = 300 ;
	Palette_Init() ;
	Texture_Init() ;
	work_init() ;
	back_color_set( 0 ) ;
	fade_init() ;
	fade_set( 0xff000000, 30, 0 ) ;
	scene_file_set( SCENE_LOGO ) ;
	attract_obj_set( 2 ) ;
}

/*==============================================================*/
static void attract_logo_move( void )
{
	work_list_move( 5 ) ;
	SysTransSet( scene_disp_e ) ;
	if( Sys->timer0 == 40 ) fade_set( -1, 30, 1 ) ;
	if( -- Sys->timer0 == 0 ){
		Sys->task_step = 8 ;
		Sys->scene_no = Sys->routine_0 = Sys->routine_1 = Sys->routine_2 = Sys->routine_3 = Sys->exit_flag = 0 ;
		back_color_set( 1 ) ;
	}
}

/*==============================================================*/
static void attract_logo_next( void )
{
	Sys->task_step = 9 ;
	Sys->scene_no = 0 ;
}

/*==============================================================*/
/*			ADX's logo (scene 64), faded in from white and out	*/
/*			to black; then the attract's start					*/
/*==============================================================*/
static void attract_adx( void )
{
	static void ( *attract_adx_jmp[] )( void ) = {
		attract_adx_init,
		attract_adx_move,
	} ;

	attract_adx_jmp[Sys->scene_no]() ;
}

/*==============================================================*/
static void attract_adx_init( void )
{
	Sys->scene_no ++ ;
	Sys->routine_0 = Sys->routine_1 = Sys->routine_2 = Sys->routine_3 = Sys->exit_flag = 0 ;
	Sys->timer0 = 300 ;
	Palette_Init() ;
	Texture_Init() ;
	work_init() ;
	back_color_set( 0 ) ;
	fade_init() ;
	fade_set( -1, 30, 0 ) ;
	scene_file_set( SCENE_ADX_LOGO ) ;
	attract_obj_set( 3 ) ;
}

/*==============================================================*/
static void attract_adx_move( void )
{
	work_list_move( 5 ) ;
	SysTransSet( scene_disp_e ) ;
	if( Sys->timer0 == 40 ) fade_set( 0xff000000, 30, 1 ) ;
	if( -- Sys->timer0 == 0 ){
		Sys->task_step = 0 ;
		Sys->scene_no = Sys->routine_0 = Sys->routine_1 = Sys->routine_2 = Sys->routine_3 = Sys->exit_flag = 0 ;
		back_color_set( 0 ) ;
	}
}

/*==============================================================*/
static void attract_vms_next( void )
{
	Sys->task_step = 6 ;
	Sys->scene_no = 0 ;
}

#endif

/*==============================================================*/
/*			The title, with credits in							*/
/*==============================================================*/
static void attract_coin( void )
{
	static void ( *attract_coin_jmp[] )( void ) = {
		attract_coin_init,
		attract_coin_move,
#ifdef TARGET_DC
		attract_coin_end,
#endif
	} ;

	attract_coin_jmp[Sys->scene_no]() ;
	coin_disp() ;
	credit_disp() ;
#ifdef TARGET_DC
	ver_disp() ;
#endif
}

/*==============================================================*/
static void attract_coin_init( void )
{
	Sys->scene_no ++ ;
#ifdef TARGET_DC
	Sys->timer0 = 1800 ;
	Sys->home_mode = HOME_ARCADE ;
	unk_8C29B8E0 = 0 ;
#endif
	load_init() ;
	stream_stop() ;
	se_all_off() ;
	op_sound_load() ;
	title_init() ;
	fade_set( -1, 40, 0 ) ;
}

/*==============================================================*/
static void attract_coin_move( void )
{
#ifdef TARGET_DC
	if( -- Sys->timer0 < 0 ){
		Sys->task_step = Sys->scene_no = Sys->routine_0 = Sys->routine_1 = Sys->routine_2 = Sys->routine_3
			= Sys->exit_flag = 0 ;
		Sys->demo_no = 0 ;
		Sys->rank_kind = 0 ;
		Sys->rank_turn = 0 ;
		work_init() ;
		return ;
	}
	if( ( sw_work[0].on | sw_work[1].on ) & KEY_START ){
		Sys->scene_no ++ ;
		Sys->timer0 = 10 ;
		stream_stop() ;
		se_all_off() ;
		na_first_req( 1 ) ;
		fade_set( -1, 10, 1 ) ;
	}
#else
	start_ck() ;
#endif
	title_cam_move() ;
	work_list_move( 0 ) ;
	work_list_move( 1 ) ;
	SysTransSet( scene_disp ) ;
#ifndef TARGET_DC
	SysTransSet( attract_disp ) ;
#endif
	attract_mes_disp() ;
}

#ifdef TARGET_DC
/*==============================================================*/
/*			Start pressed: the title fades, then the home menu	*/
/*==============================================================*/
static void attract_coin_end( void )
{
	if( -- Sys->timer0 < 0 ){
		Sys->play_mode = PLAY_TEST ;
		Sys->task_no = 3 ;
		Sys->task_step = Sys->scene_no = Sys->routine_0 = Sys->routine_1 = Sys->routine_2 = Sys->routine_3
			= Sys->exit_flag = Sys->timer0 = Sys->timer1 = Sys->timer2 = Sys->timer3 = 0 ;
	}
	work_list_move( 0 ) ;
	work_list_move( 1 ) ;
	SysTransSet( scene_disp ) ;
	attract_mes_disp() ;
}
#endif

/*==============================================================*/
/*			A work of list 5 that does nothing					*/
/*==============================================================*/
static void attract_obj_set( int no )
{
	PLAYER_WORK *w ;

	if( ( w = work_get( 0, 5, 1 ) ) == 0 ) return ;
	w->work_func = attract_obj_move ;
	w->disp_flag = 1 ;
	w->obj_flag = OBJ_SPR_TBL ;
	w->obj_no = no ;
	w->pos.x = w->pos.y = 0.0f ;
	w->pos.z = 9.0f ;
}

/*==============================================================*/
static void attract_obj_move( PLAYER_WORK *w )
{
}

/****************************************************************/
/*			The copyright										*/
/****************************************************************/
void attract_mes_disp( void )
{
	if( Sys->country == NLA_COUNTRY_USA ){
		STrPrint( 8, 0x180, 9, "^JCAPCOM CO., LTD. 2001," ) ;
		STrPrint( 8, 0x190, 9, "^JCAPCOM U.S.A.,INC. 2001 ALL RIGHTS RESERVED." ) ;
		STrPrint( 8, 0x1a0, 9, "^JSNK 2001" ) ;
	}
	else {
		STrPrint( 24, 0x190, 9, "^JCAPCOM CO., LTD. 2001 ALL RIGHTS RESERVED." ) ;
		STrPrint( 24, 0x1a0, 9, "^JSNK 2001" ) ;
	}
}

/****************************************************************/
/*			The match's kind, in a box							*/
/****************************************************************/
void attract_disp( void )
{
#ifndef TARGET_DC
	static char *match_str[] = {
		"RATIO  MATCH",
		"SINGLE MATCH",
		"3 on 3 MATCH",
	} ;

	NLVERTEX01 vt[2] ;

	if( Sys->pass_open ){
		STrPrint( 0x1b8, 50, 16, match_str[Sys->battle_type] ) ;
		vt[0].x = 426.0f ;
		vt[1].x = 622.0f ;
		vt[0].y = 36.0f ;
		vt[1].y = 78.0f ;
		vt[0].z = vt[1].z = 10.1f ;
		vt[0].col = vt[1].col = 0xffffffff ;
		win_box_disp( vt ) ;
		vt[0].x = 430.0f ;
		vt[1].x = 618.0f ;
		vt[0].y = 40.0f ;
		vt[1].y = 74.0f ;
		vt[0].z = vt[1].z = 10.0f ;
		vt[0].col = vt[1].col = 0xff000000 ;
		win_box_disp( vt ) ;
	}
#endif
}

#ifndef TARGET_DC
/*==============================================================*/
/*			A side with credit enough starts the game			*/
/*==============================================================*/
static void start_ck( void )
{
	Sint8 side = 0 ;

	if( sw_work[0].on & KEY_START ) side += credit_enough_ck( 0, 0 ) ;
	if( side && Sys->no_challenge_flag ) goto skip ;
	if( sw_work[1].on & KEY_START ) side += credit_enough_ck( 1, 0 ) ;
skip:
	if( side != 0 ){
		game_start( side ) ;
		SysTransReset() ;
	}
}

#endif
/*==============================================================*/
void game_start( int side )
{
	int i ;

	if( Sys->event_flag ) side = 3 ;
	Sys->entry_side = side ;
	Sys->new_side = side ;
	Sys->play_mode = PLAY_GAME ;
	for( i = 0 ; i < 2 ; i ++ ) pl_work_init( i ) ;
	if( Sys->entry_side & 1 ) pl_work[0].entry_routine_1 = ENTRY_PLAY ;
	if( Sys->entry_side & 2 ) pl_work[1].entry_routine_1 = ENTRY_PLAY ;
	pl_work[0].side_bit = 1 ;
	pl_work[1].side_bit = 2 ;
	Sys->task_no = 2 ;
	Sys->task_step = Sys->scene_no = Sys->routine_0 = Sys->routine_1 = Sys->routine_2 = Sys->routine_3
		= Sys->exit_flag = Sys->timer0 = Sys->timer1 = Sys->timer2 = Sys->timer3 = 0 ;
}

#ifdef CVS2_REV2
/*==============================================================*/
/*			The version, at the top right (none on the US disc)	*/
/*==============================================================*/
void ver_disp( void )
{
#ifdef TARGET_DC
	if( Sys->play_mode == PLAY_DEMO ){
		if( Sys->patch_ver[0] ) STrPrint( 0x1ea, 60, 9, "VER.%d.%02d", Sys->patch_ver[0], Sys->patch_ver[1] ) ;
	}
	else if( Sys->patch_ver_use[0] ) STrPrint( 0x1ea, 110, 9, "VER.%d.%02d", Sys->patch_ver_use[0], Sys->patch_ver_use[1] ) ;
#endif
}

#endif
/****************************************************************/
/*			Each side's credits									*/
/****************************************************************/
void credit_disp( void )
{
#ifndef TARGET_DC
	if( credit_conf->CoinFlag != NLA_FREEPLAY ){
		STrPrint( 16, 0x1b4, 9, "%s", credit_str1 ) ;
		if( credit_conf->ChuteType ){
			STrPrint( ( 44 - strlen( credit_str2 ) ) * 14, 0x1b4, 9, "%s", credit_str2 ) ;
		}
	}
#endif
}

/****************************************************************/
/*			Insert a coin, or press start, blinking				*/
/****************************************************************/
void coin_disp( void )
{
	coin_timer -- ;
	if( coin_timer == 0 ){
		coin_blink = 1 - coin_blink ;
		if( coin_blink == 0 ) coin_timer = 15 ;
		else coin_timer = 20 ;
	}
#ifdef TARGET_DC
	if( coin_blink == 1 ) STrPrint( 0xc2, 0x160, 9, "PRESS START BUTTON" ) ;
#else
	if( credit_conf->CoinFlag == NLA_FREEPLAY ){
		if( coin_blink == 1 ) STrPrint( 0x101, 0x160, 9, "FREE PLAY" ) ;
		return ;
	} else if( !credit_conf->ChuteType ){
		if( credit_info.Player[0].Status == NLA_CREDIT_ENOUGH ){
			if( coin_blink == 1 ) STrPrint( 0xc2, 0x160, 9, "PRESS START BUTTON" ) ;
		} else if( credit_info.Player[0].Status == NLA_CREDIT_MORE ){
			if( coin_blink == 1 ) STrPrint( 0xbb, 0x160, 9, "INSERT MORE COIN(S)" ) ;
			if( credit_info.Player[0].Credit ){
				if( coin_blink == 1 ) STrPrint( 0xc2, 0x170, 9, "%d CREDITS TO START", credit_info.Sequence[0] ) ;
			}
		} else {
			if( coin_blink == 1 ) STrPrint( 0xde, 0x160, 9, "INSERT COIN(S)" ) ;
		}
	} else {
		if( credit_info.Player[0].Status == NLA_CREDIT_ENOUGH ){
			if( coin_blink == 1 ) STrPrint( 16, 0x160, 9, "PRESS START BUTTON" ) ;
		} else if( credit_info.Player[0].Status == NLA_CREDIT_MORE ){
			if( coin_blink == 1 ) STrPrint( 16, 0x160, 9, "INSERT MORE COIN(S)" ) ;
			if( credit_info.Player[0].Credit ){
				if( coin_blink == 1 ) STrPrint( 16, 0x170, 9, "%d CREDITS TO START", credit_info.Sequence[0] ) ;
			}
		} else {
			if( coin_blink == 1 ) STrPrint( 16, 0x160, 9, "INSERT COIN(S)" ) ;
		}
		if( credit_info.Player[1].Status == NLA_CREDIT_ENOUGH ){
			if( coin_blink == 1 ) STrPrint( 0x17a, 0x160, 9, "PRESS START BUTTON" ) ;
		} else if( credit_info.Player[1].Status == NLA_CREDIT_MORE ){
			if( coin_blink == 1 ) STrPrint( 0x16c, 0x160, 9, "INSERT MORE COIN(S)" ) ;
			if( credit_info.Player[1].Credit ){
				if( coin_blink == 1 ) STrPrint( 0x17a, 0x170, 9, "%d CREDITS TO START", credit_info.Sequence[0] ) ;
			}
		} else {
			if( coin_blink == 1 ) STrPrint( 0x1b2, 0x160, 9, "INSERT COIN(S)" ) ;
		}
	}
#endif
}

/****************************************************************/
/*			The stage and the two fighters of the ranking's		*/
/*			fight, at random									*/
/****************************************************************/
void demo_pl_set( void )
{
	static Uint8 demo_pl_tbl0[32] = {
		0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x20,
		0x21, 0x23, 0x24, 0x25, 0x2c, 0x2f, 0x21, 0x23, 0x24, 0x25, 0x2c, 0x2f, 0x0a, 0x0d, 0x0e, 0x00,
	} ;
	static Uint8 demo_pl_tbl1[32] = {
		0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x22,
		0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x1e, 0x22, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x16, 0x19,
	} ;

	Uint8 no ;
#ifdef CVS2_REV2
	PLAYER_WORK *w ;
	int i, j ;
#endif

	stage_no = random() % 6 ;
#ifdef TARGET_US
	if( stage_no == 1 ) stage_no = 6 ;	/* the US disc's never picks stage 1 */
#endif
	pl_work_init( 0 ) ;
	no = demo_pl_tbl0[random() & 31] ;
	if( no == 15 || no == 31 || no == 45 || no == 46 ) no = 0 ;
	pl_work[0].load_pl_type = no ;
	pl_work_init( 1 ) ;
	no = demo_pl_tbl1[random() & 31] ;
	if( no == 15 || no == 31 || no == 45 || no == 46 ) no = 16 ;
	pl_work[1].load_pl_type = no ;
#ifdef CVS2_REV2
	/* each side a team of one, its character first and -1 after it */
	for( i = 0 ; i < 2 ; i ++ ){
		w = &pl_work[i] ;
		w->team_cnt = 1 ;
		for( j = 0 ; j < 4 ; j ++ ){
			w->team_pl_type[j] = -1 ;
			w->team_order[j] = -1 ;
			w->team_color[j] = -1 ;
			w->team_ratio[j] = 0 ;
		}
		w->team_pl_type[0] = w->load_pl_type ;
		w->team_order[0] = 0 ;
		w->team_color[0] = 0 ;
		w->team_ratio[0] = 3 ;
	}
#endif
}
