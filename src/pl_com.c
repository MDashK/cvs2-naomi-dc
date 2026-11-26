/* The commands read from the stick and the buttons: the dashes, the super jump, the buttons pressed
   together, the special moves' motions, charges, turns of the stick and mashing, and a button held. */
#include "player.h"

/* the mashing of a button: the presses counted and the frames allowed between them */
typedef struct RENDA_WORK {
	Uint16	sw ;		/* the buttons pressed this frame */
	Uint16	mask ;		/* the buttons counted */
	Uint16	time ;		/* the frames allowed between presses */
	Uint16	max ;		/* the presses to count */
	Sint8	*timer ;	/* the frames left */
	Sint8	*cnt ;		/* the presses counted */
} RENDA_WORK ;

static int com_dash_ck( PLAYER_WORK *w, COM_WORK *cw, Uint16 sw ) ;
static int button0_check( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int button1_check( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int command_check( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int com_tame_ck( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int com_tame2_ck( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int com_rot_ck( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int com_st_ck( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int rapid_check( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int shotchg_check( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int com_nml_start( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int com_nml_lever( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int com_nml_sw( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int chg_ck_init( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int chg_ck_move( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int chg_ck_wait( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int chg_ck_levr( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int chg_ck_shot( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int com_tame2_lever( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int com_tame2_sw( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int rnd_ck_init( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int rnd_ck_lev0( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int rnd_ck_lev1( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int com_rot_last( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int com_rot_sw( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int cmd_st_ck_move( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int cmd_st_ck_shot( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int dash_ck_init( PLAYER_WORK *w, COM_WORK *cw, Uint16 sw ) ;
static int dash_ck_move( PLAYER_WORK *w, COM_WORK *cw, Uint16 sw ) ;
static int dash_ck_move2( PLAYER_WORK *w, COM_WORK *cw, Uint16 sw ) ;
static int dash_ck_exit( PLAYER_WORK *w, COM_WORK *cw, Uint16 sw ) ;
static int rapid_ck_init( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int rapid_ck_move( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int rapid_ck_sub( RENDA_WORK *rw ) ;
static int button0_ck_init( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int com_sw_next( COM_WORK *cw, Uint16 c ) ;
static int button0_ck_move( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int button1_ck_init( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int button1_ck_move( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int schg_ck_init( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int schg_ck_move( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int schg_ck_exit( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int com_step_next( COM_WORK *cw ) ;
static int com_next( COM_WORK *cw ) ;
static int com_timer_set( COM_WORK *cw ) ;
static int com_next2( COM_WORK *cw ) ;
static int com_reset( COM_WORK *cw ) ;
static int com_end( COM_WORK *cw ) ;
static int com_ok( COM_WORK *cw, Sint16 sw ) ;
static int com_ok2( COM_WORK *cw ) ;
static int com_hold_end( PLAYER_WORK *w, COM_WORK *cw ) ;

/* each command: the stick's ways, then the buttons */
#define COM_ANY		0x1000	/* any way of the stick that holds these */
#define COM_LAST	0x2000	/* the last of the stick's ways */
#define COM_PK		0x4000	/* in the buttons: a punch with a kick; tested in com_nml_sw, no table uses it */
#define COM_ALL		0x8000	/* in the buttons: all three punches or all three kicks */
static Uint16 cmd_28[] = { COM_ANY | KEY_DOWN, COM_ANY | COM_LAST | KEY_UP } ;
static Uint16 cmd_shungoku[] = { KEY_LP, KEY_LP, KEY_FORWARD, KEY_LK, COM_LAST | KEY_HP } ;
static Uint16 cmd_6hplp66[] = { KEY_FORWARD, KEY_HP, KEY_LP, KEY_FORWARD, COM_LAST | KEY_FORWARD } ;
static Uint16 cmd_hold_lp[] = { KEY_LP } ;
static Uint16 cmd_hold_hp[] = { KEY_HP } ;
static Uint16 cmd_hold_p[] = { KEY_PUNCH } ;
static Uint16 cmd_hold_lk[] = { KEY_LK } ;
static Uint16 cmd_hold_hk[] = { KEY_HK } ;
static Uint16 cmd_hold_lmp[] = { KEY_LP | KEY_MP } ;
static Uint16 cmd_hold_lhp[] = { KEY_LP | KEY_HP } ;
static Uint16 cmd_hold_mhp[] = { KEY_MP | KEY_HP } ;
static Uint16 cmd_hold_lmk[] = { KEY_LK | KEY_MK } ;
static Uint16 cmd_hold_lhk[] = { KEY_LK | KEY_HK } ;
static Uint16 cmd_hold_mhk[] = { KEY_MK | KEY_HK } ;
static Uint16 cmd_hold_k[] = { KEY_KICK } ;
static Uint16 cmd_tame46p[] = { 60, COM_ANY | KEY_BACK, COM_LAST | KEY_FORWARD, KEY_PUNCH } ;
static Uint16 cmd_tame46k[] = { 60, COM_ANY | KEY_BACK, COM_LAST | KEY_FORWARD, KEY_KICK } ;
static Uint16 cmd_tame16k[] = { 60, KEY_DOWN | KEY_BACK, COM_LAST | KEY_FORWARD, KEY_KICK } ;
static Uint16 cmd_tame16p[] = { 60, KEY_DOWN | KEY_BACK, COM_LAST | KEY_FORWARD, KEY_PUNCH } ;
static Uint16 cmd_tame43p[] = { 60, COM_ANY | KEY_BACK, COM_LAST | KEY_DOWN | KEY_FORWARD, KEY_PUNCH } ;
static Uint16 cmd_tame43k[] = { 60, COM_ANY | KEY_BACK, COM_LAST | KEY_DOWN | KEY_FORWARD, KEY_KICK } ;
static Uint16 cmd_tame28p[] = { 60, COM_ANY | KEY_DOWN, COM_ANY | COM_LAST | KEY_UP, KEY_PUNCH } ;
static Uint16 cmd_tame28k[] = { 60, COM_ANY | KEY_DOWN, COM_ANY | COM_LAST | KEY_UP, KEY_KICK } ;
static Uint16 cmd_tame4646p[] = { 60, COM_ANY | KEY_BACK, COM_ANY | KEY_FORWARD, COM_ANY | KEY_BACK, COM_LAST | KEY_FORWARD, KEY_PUNCH } ;
static Uint16 cmd_tame4646k[] = { 60, COM_ANY | KEY_BACK, COM_ANY | KEY_FORWARD, COM_ANY | KEY_BACK, COM_LAST | KEY_FORWARD, KEY_KICK } ;
static Uint16 cmd_tame4646pk[] = { 60, COM_ANY | KEY_BACK, COM_ANY | KEY_FORWARD, COM_ANY | KEY_BACK, COM_LAST | KEY_FORWARD, KEY_BUTTON } ;
static Uint16 cmd_tame1318k[] = { 60, KEY_DOWN | KEY_BACK, KEY_DOWN | KEY_FORWARD, KEY_DOWN | KEY_BACK, COM_ANY | COM_LAST | KEY_UP, KEY_KICK } ;
static Uint16 cmd_tame1318p[] = { 60, KEY_DOWN | KEY_BACK, KEY_DOWN | KEY_FORWARD, KEY_DOWN | KEY_BACK, COM_ANY | COM_LAST | KEY_UP, KEY_PUNCH } ;
static Uint16 cmd_16k[] = { KEY_DOWN | KEY_BACK, COM_LAST | KEY_FORWARD, KEY_KICK } ;
static Uint16 cmd_22p[] = { 0, COM_ANY | KEY_DOWN, 0, COM_ANY | COM_LAST | KEY_DOWN, KEY_PUNCH } ;
static Uint16 cmd_22k[] = { 0, COM_ANY | KEY_DOWN, 0, COM_ANY | COM_LAST | KEY_DOWN, KEY_KICK } ;
static Uint16 cmd_2k[] = { COM_ANY | COM_LAST | KEY_DOWN, KEY_KICK } ;
static Uint16 cmd_214pk[] = { KEY_DOWN, KEY_DOWN | KEY_BACK, COM_LAST | KEY_BACK, KEY_BUTTON } ;
static Uint16 cmd_646p[] = { KEY_FORWARD, KEY_BACK, COM_LAST | KEY_FORWARD, KEY_PUNCH } ;
static Uint16 cmd_236p[] = { KEY_DOWN, KEY_DOWN | KEY_FORWARD, COM_LAST | KEY_FORWARD, KEY_PUNCH } ;
static Uint16 cmd_28k[] = { COM_ANY | KEY_DOWN, COM_ANY | COM_LAST | KEY_UP, KEY_KICK } ;
static Uint16 cmd_236k[] = { KEY_DOWN, KEY_DOWN | KEY_FORWARD, COM_LAST | KEY_FORWARD, KEY_KICK } ;
static Uint16 cmd_632k[] = { KEY_FORWARD, KEY_DOWN | KEY_FORWARD, COM_LAST | KEY_DOWN, KEY_KICK } ;
static Uint16 cmd_63214pk[] = { KEY_FORWARD, KEY_DOWN | KEY_FORWARD, KEY_DOWN, KEY_DOWN | KEY_BACK, COM_LAST | KEY_BACK, KEY_BUTTON } ;
static Uint16 cmd_6463214k[] = { KEY_FORWARD, KEY_BACK, KEY_FORWARD, KEY_DOWN | KEY_FORWARD, KEY_DOWN, KEY_DOWN | KEY_BACK, COM_LAST | KEY_BACK, KEY_KICK } ;
static Uint16 cmd_64632k[] = { KEY_FORWARD, KEY_BACK, KEY_FORWARD, KEY_DOWN | KEY_FORWARD, COM_LAST | KEY_DOWN, KEY_KICK } ;
static Uint16 cmd_63214k[] = { KEY_FORWARD, KEY_DOWN | KEY_FORWARD, KEY_DOWN, KEY_DOWN | KEY_BACK, COM_LAST | KEY_BACK, KEY_KICK } ;
static Uint16 cmd_632146p[] = { KEY_FORWARD, KEY_DOWN | KEY_FORWARD, KEY_DOWN, KEY_DOWN | KEY_BACK, KEY_BACK, COM_LAST | KEY_FORWARD, KEY_PUNCH } ;
static Uint16 cmd_632146k[] = { KEY_FORWARD, KEY_DOWN | KEY_FORWARD, KEY_DOWN, KEY_DOWN | KEY_BACK, KEY_BACK, COM_LAST | KEY_FORWARD, KEY_KICK } ;
static Uint16 cmd_1632143p[] = { KEY_DOWN | KEY_BACK, KEY_FORWARD, KEY_DOWN | KEY_FORWARD, KEY_DOWN, KEY_DOWN | KEY_BACK, KEY_BACK, COM_LAST | KEY_DOWN | KEY_FORWARD, KEY_PUNCH } ;
static Uint16 cmd_236321p[] = { KEY_DOWN, KEY_DOWN | KEY_FORWARD, KEY_FORWARD, KEY_DOWN | KEY_FORWARD, KEY_DOWN, COM_LAST | KEY_DOWN | KEY_BACK, KEY_PUNCH } ;
static Uint16 cmd_236321k[] = { KEY_DOWN, KEY_DOWN | KEY_FORWARD, KEY_FORWARD, KEY_DOWN | KEY_FORWARD, KEY_DOWN, COM_LAST | KEY_DOWN | KEY_BACK, KEY_KICK } ;
static Uint16 cmd_214123p[] = { KEY_DOWN, KEY_DOWN | KEY_BACK, KEY_BACK, KEY_DOWN | KEY_BACK, KEY_DOWN, COM_LAST | KEY_DOWN | KEY_FORWARD, KEY_PUNCH } ;
static Uint16 cmd_2141236p[] = { KEY_DOWN, KEY_BACK, KEY_DOWN | KEY_BACK, COM_LAST | KEY_FORWARD, KEY_PUNCH } ;
static Uint16 cmd_214123k[] = { KEY_DOWN, KEY_DOWN | KEY_BACK, KEY_BACK, KEY_DOWN | KEY_BACK, KEY_DOWN, COM_LAST | KEY_DOWN | KEY_FORWARD, KEY_KICK } ;
static Uint16 cmd_2369k[] = { KEY_DOWN, KEY_DOWN | KEY_FORWARD, KEY_FORWARD, COM_LAST | KEY_UP | KEY_FORWARD, KEY_KICK } ;
static Uint16 cmd_2369p[] = { KEY_DOWN, KEY_DOWN | KEY_FORWARD, KEY_FORWARD, COM_LAST | KEY_UP | KEY_FORWARD, KEY_PUNCH } ;
static Uint16 cmd_236236s[] = { KEY_DOWN, KEY_DOWN | KEY_FORWARD, KEY_FORWARD, KEY_DOWN, KEY_DOWN | KEY_FORWARD, COM_LAST | KEY_FORWARD } ;
static Uint16 cmd_236s[] = { KEY_DOWN, KEY_DOWN | KEY_FORWARD, COM_LAST | KEY_FORWARD } ;
static Uint16 cmd_214s[] = { KEY_DOWN, KEY_DOWN | KEY_BACK, COM_LAST | KEY_BACK } ;
static Uint16 cmd_412p[] = { KEY_BACK, KEY_DOWN | KEY_BACK, COM_LAST | KEY_DOWN, KEY_PUNCH } ;
static Uint16 cmd_412k[] = { KEY_BACK, KEY_DOWN | KEY_BACK, COM_LAST | KEY_DOWN, KEY_KICK } ;
static Uint16 cmd_623p[] = { KEY_FORWARD, KEY_DOWN, COM_LAST | KEY_DOWN | KEY_FORWARD, KEY_PUNCH } ;
static Uint16 cmd_623k[] = { KEY_FORWARD, KEY_DOWN, COM_LAST | KEY_DOWN | KEY_FORWARD, KEY_KICK } ;
static Uint16 cmd_421p[] = { KEY_BACK, KEY_DOWN, COM_LAST | KEY_DOWN | KEY_BACK, KEY_PUNCH } ;
static Uint16 cmd_421k[] = { KEY_BACK, KEY_DOWN, COM_LAST | KEY_DOWN | KEY_BACK, KEY_KICK } ;
static Uint16 cmd_1236p[] = { KEY_DOWN | KEY_BACK, KEY_DOWN, KEY_DOWN | KEY_FORWARD, COM_LAST | KEY_FORWARD, KEY_PUNCH } ;
static Uint16 cmd_41236p[] = { KEY_BACK, KEY_DOWN | KEY_BACK, KEY_DOWN, COM_LAST | KEY_DOWN | KEY_FORWARD, KEY_PUNCH } ;
static Uint16 cmd_41236k[] = { KEY_BACK, KEY_DOWN | KEY_BACK, KEY_DOWN, KEY_DOWN | KEY_FORWARD, COM_LAST | KEY_FORWARD, KEY_KICK } ;
static Uint16 cmd_641236p[] = { KEY_FORWARD, KEY_BACK, KEY_DOWN | KEY_BACK, KEY_DOWN, KEY_DOWN | KEY_FORWARD, COM_LAST | KEY_FORWARD, KEY_PUNCH } ;
static Uint16 cmd_641236k[] = { KEY_FORWARD, KEY_BACK, KEY_DOWN | KEY_BACK, KEY_DOWN, KEY_DOWN | KEY_FORWARD, COM_LAST | KEY_FORWARD, KEY_KICK } ;
static Uint16 cmd_1239p[] = { KEY_DOWN | KEY_BACK, KEY_DOWN, KEY_DOWN | KEY_FORWARD, COM_LAST | KEY_UP | KEY_FORWARD, KEY_PUNCH } ;
static Uint16 cmd_63214p[] = { KEY_FORWARD, KEY_DOWN | KEY_FORWARD, KEY_DOWN, KEY_DOWN | KEY_BACK, COM_LAST | KEY_BACK, KEY_PUNCH } ;
static Uint16 cmd_214p[] = { KEY_DOWN, KEY_DOWN | KEY_BACK, COM_LAST | KEY_BACK, KEY_PUNCH } ;
static Uint16 cmd_214k[] = { KEY_DOWN, KEY_DOWN | KEY_BACK, COM_LAST | KEY_BACK, KEY_KICK } ;
static Uint16 cmd_214214p[] = { KEY_DOWN, KEY_DOWN | KEY_BACK, KEY_BACK, KEY_DOWN, COM_LAST | KEY_DOWN | KEY_BACK, KEY_PUNCH } ;
static Uint16 cmd_214214k[] = { KEY_DOWN, KEY_DOWN | KEY_BACK, KEY_BACK, KEY_DOWN, COM_LAST | KEY_DOWN | KEY_BACK, KEY_KICK } ;
static Uint16 cmd_2141236k[] = { KEY_DOWN, KEY_BACK, KEY_DOWN | KEY_BACK, COM_LAST | KEY_FORWARD, KEY_KICK } ;
static Uint16 cmd_236236k[] = { KEY_DOWN, KEY_DOWN | KEY_FORWARD, KEY_FORWARD, KEY_DOWN, COM_LAST | KEY_DOWN | KEY_FORWARD, KEY_KICK } ;
static Uint16 cmd_236236k2[] = { KEY_DOWN, KEY_DOWN | KEY_FORWARD, KEY_FORWARD, KEY_DOWN, COM_LAST | KEY_DOWN | KEY_FORWARD, KEY_KICK } ;
static Uint16 cmd_236236p[] = { KEY_DOWN, KEY_DOWN | KEY_FORWARD, KEY_FORWARD, KEY_DOWN, COM_LAST | KEY_DOWN | KEY_FORWARD, KEY_PUNCH } ;
static Uint16 cmd_236236p2[] = { KEY_DOWN, KEY_DOWN | KEY_FORWARD, KEY_FORWARD, KEY_DOWN, COM_LAST | KEY_DOWN | KEY_FORWARD, KEY_PUNCH } ;
static Uint16 cmd_4123641236p[] = { KEY_BACK, KEY_DOWN | KEY_BACK, KEY_DOWN, KEY_DOWN | KEY_FORWARD, KEY_FORWARD, KEY_DOWN | KEY_BACK, KEY_DOWN, KEY_DOWN | KEY_FORWARD, COM_LAST | KEY_FORWARD, KEY_PUNCH } ;
static Uint16 cmd_6321463214p[] = { KEY_FORWARD, KEY_DOWN | KEY_FORWARD, KEY_DOWN, KEY_DOWN | KEY_BACK, KEY_BACK, KEY_DOWN | KEY_FORWARD, KEY_DOWN, KEY_DOWN | KEY_BACK, COM_LAST | KEY_BACK, KEY_PUNCH } ;
static Uint16 cmd_6321463214k[] = { KEY_FORWARD, KEY_DOWN | KEY_FORWARD, KEY_DOWN, KEY_DOWN | KEY_BACK, KEY_BACK, KEY_DOWN | KEY_FORWARD, KEY_DOWN, KEY_DOWN | KEY_BACK, COM_LAST | KEY_BACK, KEY_KICK } ;
static Uint16 cmd_623pks[] = { KEY_FORWARD, KEY_DOWN, COM_LAST | KEY_DOWN | KEY_FORWARD, COM_ALL | KEY_BUTTON } ;
static Uint16 cmd_421pks[] = { KEY_BACK, KEY_DOWN, COM_LAST | KEY_DOWN | KEY_BACK, COM_ALL | KEY_BUTTON } ;
static Uint16 cmd_renda_p[] = { KEY_PUNCH, 16, 4, 14, 4, 12, 4 } ;
static Uint16 cmd_renda_k[] = { KEY_KICK, 16, 4, 14, 4, 12, 4 } ;
static Uint16 cmd_360p[] = { 2, KEY_PUNCH } ;
static Uint16 cmd_720p[] = { 6, KEY_PUNCH } ;
static Uint16 cmd_720k[] = { 6, KEY_KICK } ;
static Uint16 cmd_360k[] = { 2, KEY_KICK } ;
static Uint16 cmd_360pk[] = { 2, KEY_BUTTON } ;

/* the stick's four ways in turning order: up, forward, down, back */
static Uint16 rot_tbl[4] = { KEY_UP, KEY_FORWARD, KEY_DOWN, KEY_BACK } ;

/* each side's mashing, of the heavy buttons and of the light */
static RENDA_WORK renda_w[2][2] ;

/****************************************************************/
/*			The dashes and the super jump: the stick tapped		*/
/*			twice one way, and down then up						*/
/****************************************************************/
int com_66( PLAYER_WORK *w )
{
	return com_dash_ck( w, &w->sys_com_w[0], KEY_FORWARD ) ;
}

/*==============================================================*/
int com_44( PLAYER_WORK *w )
{
	return com_dash_ck( w, &w->sys_com_w[1], KEY_BACK ) ;
}

/*==============================================================*/
int sjump_check( PLAYER_WORK *w )
{
	return button0_check( w, &w->sys_com_w[2], cmd_28 ) ;
}

/*==============================================================*/
int com_22( PLAYER_WORK *w )
{
	return com_dash_ck( w, &w->sys_com_w[3], KEY_DOWN ) ;
}

/*==============================================================*/
int com_88( PLAYER_WORK *w )
{
	return com_dash_ck( w, &w->sys_com_w[4], KEY_UP ) ;
}

/*==============================================================*/
int com_shungoku( PLAYER_WORK *w, COM_WORK *cw )
{
	return button1_check( w, cw, cmd_shungoku ) ;
}

/*==============================================================*/
int com_6hplp66( PLAYER_WORK *w, COM_WORK *cw )
{
	return button1_check( w, cw, cmd_6hplp66 ) ;
}

/****************************************************************/
/*			Buttons pressed together							*/
/****************************************************************/
int cmd_PP_check( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->sys_com_w[5] ;

	if( ( w->pl_sw.chg & ( KEY_LP | KEY_MP ) ) == ( KEY_LP | KEY_MP ) ) cw->ok_flag = 2 ;
	else if( ( w->pl_sw.chg & ( KEY_LP | KEY_HP ) ) == ( KEY_LP | KEY_HP ) ) cw->ok_flag = 2 ;
	else if( ( w->pl_sw.chg & ( KEY_MP | KEY_HP ) ) == ( KEY_MP | KEY_HP ) ) cw->ok_flag = 2 ;
	if( cw->ok_flag && w->routine_2 != 13 && -- cw->ok_flag ) return 1 ;
	return 0 ;
}

/*==============================================================*/
int cmd_KK_check( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->sys_com_w[6] ;

	if( ( w->pl_sw.chg & ( KEY_LK | KEY_MK ) ) == ( KEY_LK | KEY_MK ) ) cw->ok_flag = 2 ;
	else if( ( w->pl_sw.chg & ( KEY_LK | KEY_HK ) ) == ( KEY_LK | KEY_HK ) ) cw->ok_flag = 2 ;
	else if( ( w->pl_sw.chg & ( KEY_MK | KEY_HK ) ) == ( KEY_MK | KEY_HK ) ) cw->ok_flag = 2 ;
	if( cw->ok_flag && w->routine_2 != 13 && -- cw->ok_flag ) return 1 ;
	return 0 ;
}

/*==============================================================*/
int cmd_PPP_check( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->sys_com_w[7] ;

	if( ( w->pl_sw.chg & ( KEY_LP | KEY_MP ) ) == ( KEY_LP | KEY_MP ) ) cw->ok_flag = 2 ;
	else if( ( w->pl_sw.chg & ( KEY_LP | KEY_HP ) ) == ( KEY_LP | KEY_HP ) ) cw->ok_flag = 2 ;
	else if( ( w->pl_sw.chg & ( KEY_MP | KEY_HP ) ) == ( KEY_MP | KEY_HP ) ) cw->ok_flag = 2 ;
	if( cw->ok_flag && w->routine_2 != 13 && -- cw->ok_flag ) return 1 ;
	return 0 ;
}

/*==============================================================*/
int cmd_KKK_check( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->sys_com_w[8] ;

	if( ( w->pl_sw.chg & ( KEY_LK | KEY_MK ) ) == ( KEY_LK | KEY_MK ) ) cw->ok_flag = 2 ;
	else if( ( w->pl_sw.chg & ( KEY_LK | KEY_HK ) ) == ( KEY_LK | KEY_HK ) ) cw->ok_flag = 2 ;
	else if( ( w->pl_sw.chg & ( KEY_MK | KEY_HK ) ) == ( KEY_MK | KEY_HK ) ) cw->ok_flag = 2 ;
	if( cw->ok_flag && w->routine_2 != 13 && -- cw->ok_flag ) return 1 ;
	return 0 ;
}

/*==============================================================*/
int cmd_LL_check( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->sys_com_w[9] ;

	if( ( ( w->pl_sw.on | w->pl_sw.old_on ) & ( KEY_LP | KEY_LK ) ) == ( KEY_LP | KEY_LK ) ) cw->ok_flag = 2 ;
	if( cw->ok_flag && w->routine_2 != 13 && -- cw->ok_flag ) return 1 ;
	return 0 ;
}

/*==============================================================*/
int com_mpmk( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->sys_com_w[10] ;

	if( ( ( w->pl_sw.on | w->pl_sw.old_on ) & ( KEY_MP | KEY_MK ) ) == ( KEY_MP | KEY_MK ) ) cw->ok_flag = 2 ;
	if( cw->ok_flag && w->routine_2 != 13 && -- cw->ok_flag ) return 1 ;
	return 0 ;
}

/*==============================================================*/
int cmd_HH_check( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->sys_com_w[11] ;

	if( ( ( w->pl_sw.on | w->pl_sw.old_on ) & ( KEY_HP | KEY_HK ) ) == ( KEY_HP | KEY_HK ) ) cw->ok_flag = 2 ;
	if( cw->ok_flag && w->routine_2 != 13 && -- cw->ok_flag ) return 1 ;
	return 0 ;
}

/*==============================================================*/
int cmd_gc_check( PLAYER_WORK *w )
{
#ifdef TARGET_DC
	/* the training's setting for the side: always, or now and then */
	switch( Sys->dummy_guard[w->pl_index] ){
	case 9 :
		w->gc_1st ++ ;
		if( w->gc_1st == 2 && ( Rnd() & 1 ) ) return 1 ;
		break ;
	case 8 :
		return 1 ;
	case 0 :
	case 1 :
	case 2 :
	case 3 :
	case 4 :
	case 5 :
	case 6 :
	case 7 :
	case 10 :
	case 11 :
	case 12 :
	case 13 :
		break ;
	}
#endif
#ifdef CVS2_REV2
	if( w->cpu_flag ) return 0 ;
#endif
	if( ( w->rl_sw.now & KEY_LEVER ) == KEY_FORWARD ){
		if( ( ( w->pl_sw.on | w->pl_sw.old_on ) & ( KEY_MP | KEY_MK ) ) == ( KEY_MP | KEY_MK ) ) return 1 ;
	}
	return 0 ;
}

/*==============================================================*/
int cmd_gc_r_check( PLAYER_WORK *w )
{
#ifdef TARGET_DC
	switch( Sys->dummy_guard[w->pl_index] ){
	case 12 :
		w->gc_1st ++ ;
		if( w->gc_1st == 2 && ( Rnd() & 1 ) ) return 1 ;
		break ;
	case 10 :
	case 11 :
		return 1 ;
	case 0 :
	case 1 :
	case 2 :
	case 3 :
	case 4 :
	case 5 :
	case 6 :
	case 7 :
	case 8 :
	case 9 :
	case 13 :
		break ;
	}
#endif
#ifdef CVS2_REV2
	if( w->cpu_flag == 0 ){
		if( ( ( w->pl_sw.on | w->pl_sw.old_on ) & ( KEY_LP | KEY_LK ) ) == ( KEY_LP | KEY_LK ) && !( w->pl_sw.now & ( KEY_UP | KEY_DOWN ) ) ) return 1 ;
	}
#else
	if( ( ( w->pl_sw.on | w->pl_sw.old_on ) & ( KEY_LP | KEY_LK ) ) == ( KEY_LP | KEY_LK ) && !( w->pl_sw.now & ( KEY_UP | KEY_DOWN ) ) ) return 1 ;
#endif
	return 0 ;
}

/****************************************************************/
/*			The special moves' and super combos' commands		*/
/****************************************************************/
/*==============================================================*/
int cmd_16k_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_16k ) ;
}

/*==============================================================*/
int com_28k( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_28k ) ;
}

/*==============================================================*/
int com_22p( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_22p ) ;
}

/*==============================================================*/
int com_22k( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_22k ) ;
}

/*==============================================================*/
int com_2k( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_2k ) ;
}

/*==============================================================*/
int com_214pk( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_214pk ) ;
}

/*==============================================================*/
int com_646p( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_646p ) ;
}

/*==============================================================*/
int cmd_236p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_236p ) ;
}

/*==============================================================*/
int cmd_236k_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_236k ) ;
}

/*==============================================================*/
int com_632k( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_632k ) ;
}

/*==============================================================*/
int com_63214pk( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_63214pk ) ;
}

/*==============================================================*/
int cmd_63214k_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_63214k ) ;
}

/*==============================================================*/
int cmd_632146p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_632146p ) ;
}

/*==============================================================*/
int com_632146k( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_632146k ) ;
}

/*==============================================================*/
int cmd_1632143p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_1632143p ) ;
}

/*==============================================================*/
int cmd_2363214p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_236321p ) ;
}

/*==============================================================*/
int cmd_2363214k_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_236321k ) ;
}

/*==============================================================*/
int cmd_2141236p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_214123p ) ;
}

/*==============================================================*/
int cmd_21416p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_2141236p ) ;
}

/*==============================================================*/
int cmd_2141236k_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_214123k ) ;
}

/*==============================================================*/
int com_2369k( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_2369k ) ;
}

/*==============================================================*/
int com_2369p( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_2369p ) ;
}

/*==============================================================*/
int com_1236p( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_1236p ) ;
}

/*==============================================================*/
int com_6463214k( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_6463214k ) ;
}

/*==============================================================*/
int com_64632k( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_64632k ) ;
}

/*==============================================================*/
int cmd_41236p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_41236p ) ;
}

/*==============================================================*/
int cmd_41236k_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_41236k ) ;
}

/*==============================================================*/
int cmd_641236p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_641236p ) ;
}

/*==============================================================*/
int com_641236p2( PLAYER_WORK *w, COM_WORK *cw )
{
	return cmd_641236p_check( w, cw ) ;
}

/*==============================================================*/
int com_641236k( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_641236k ) ;
}

/*==============================================================*/
int cmd_1239p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_1239p ) ;
}

/*==============================================================*/
int com_4123641236p( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_4123641236p ) ;
}

/*==============================================================*/
int cmd_63214p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_63214p ) ;
}

/*==============================================================*/
int cmd_623p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_623p ) ;
}

/*==============================================================*/
int com_623k( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_623k ) ;
}

/*==============================================================*/
int com_421p( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_421p ) ;
}

/*==============================================================*/
int com_421k( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_421k ) ;
}

/*==============================================================*/
int cmd_214p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_214p ) ;
}

/*==============================================================*/
int cmd_214k_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_214k ) ;
}

/*==============================================================*/
int com_412p( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_412p ) ;
}

/*==============================================================*/
int com_412k( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_412k ) ;
}

/*==============================================================*/
int cmd_214214p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_214214p ) ;
}

/*==============================================================*/
int cmd_214214k_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_214214k ) ;
}

/*==============================================================*/
int com_2141236k( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_2141236k ) ;
}

/*==============================================================*/
int cmd_23623k_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_236236k ) ;
}

/*==============================================================*/
int cmd_236236p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_236236p ) ;
}

/*==============================================================*/
int cmd_236236k_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_236236k2 ) ;
}

/*==============================================================*/
int cmd_23623p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_236236p2 ) ;
}

/*==============================================================*/
int com_6321463214p( PLAYER_WORK *w, COM_WORK *cw )
{
	return cmd_632163214p_check( w, cw ) ;
}

/*==============================================================*/
int com_6321463214k( PLAYER_WORK *w, COM_WORK *cw )
{
	return cmd_632163214k_check( w, cw ) ;
}

/*==============================================================*/
int cmd_632163214p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_6321463214p ) ;
}

/*==============================================================*/
int cmd_632163214k_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_6321463214k ) ;
}

/*==============================================================*/
int com_623pks( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_623pks ) ;
}

/*==============================================================*/
int com_421pks( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_421pks ) ;
}

/*==============================================================*/
int round1_p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return com_rot_ck( w, cw, cmd_360p ) ;
}

/*==============================================================*/
int round2_p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return com_rot_ck( w, cw, cmd_720p ) ;
}

/*==============================================================*/
int com_720k( PLAYER_WORK *w, COM_WORK *cw )
{
	return com_rot_ck( w, cw, cmd_720k ) ;
}

/*==============================================================*/
int round1_k_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return com_rot_ck( w, cw, cmd_360k ) ;
}

/*==============================================================*/
int com_360pk( PLAYER_WORK *w, COM_WORK *cw )
{
	return com_rot_ck( w, cw, cmd_360pk ) ;
}

/*==============================================================*/
int chg_46p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return com_tame_ck( w, cw, cmd_tame46p ) ;
}

/*==============================================================*/
int com_tame43p( PLAYER_WORK *w, COM_WORK *cw )
{
	return com_tame_ck( w, cw, cmd_tame43p ) ;
}

/*==============================================================*/
int chg_46k_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return com_tame_ck( w, cw, cmd_tame46k ) ;
}

/*==============================================================*/
int chg_16k_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return com_tame_ck( w, cw, cmd_tame16k ) ;
}

/*==============================================================*/
int com_tame16p( PLAYER_WORK *w, COM_WORK *cw )
{
	return com_tame_ck( w, cw, cmd_tame16p ) ;
}

/*==============================================================*/
int com_tame43k( PLAYER_WORK *w, COM_WORK *cw )
{
	return com_tame_ck( w, cw, cmd_tame43k ) ;
}

/*==============================================================*/
int chg_28p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return com_tame_ck( w, cw, cmd_tame28p ) ;
}

/*==============================================================*/
int chg_28k_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return com_tame_ck( w, cw, cmd_tame28k ) ;
}

/*==============================================================*/
int chg_4646p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return com_tame_ck( w, cw, cmd_tame4646p ) ;
}

/*==============================================================*/
int chg_4646k_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return com_tame_ck( w, cw, cmd_tame4646k ) ;
}

/*==============================================================*/
int com_tame4646pk( PLAYER_WORK *w, COM_WORK *cw )
{
	return com_tame_ck( w, cw, cmd_tame4646pk ) ;
}

/*==============================================================*/
int chg_1318k_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return com_tame_ck( w, cw, cmd_tame1318k ) ;
}

/*==============================================================*/
int chg_1318p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return com_tame_ck( w, cw, cmd_tame1318p ) ;
}

/*==============================================================*/
int com_tame4646p2( PLAYER_WORK *w, COM_WORK *cw )
{
	return com_tame2_ck( w, cw, cmd_tame4646p ) ;
}

/*==============================================================*/
int com_tame4646k2( PLAYER_WORK *w, COM_WORK *cw )
{
	return com_tame2_ck( w, cw, cmd_tame4646k ) ;
}

/*==============================================================*/
int rapid_p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return rapid_check( w, cw, cmd_renda_p ) ;
}

/*==============================================================*/
int rapid_k_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return rapid_check( w, cw, cmd_renda_k ) ;
}

/*==============================================================*/
int com_hold_lp( PLAYER_WORK *w, COM_WORK *cw )
{
	return shotchg_check( w, cw, cmd_hold_lp ) ;
}

/*==============================================================*/
int com_hold_hp( PLAYER_WORK *w, COM_WORK *cw )
{
	return shotchg_check( w, cw, cmd_hold_hp ) ;
}

/*==============================================================*/
int com_hold_p( PLAYER_WORK *w, COM_WORK *cw )
{
	return shotchg_check( w, cw, cmd_hold_p ) ;
}

/*==============================================================*/
int com_hold_lk( PLAYER_WORK *w, COM_WORK *cw )
{
	return shotchg_check( w, cw, cmd_hold_lk ) ;
}

/*==============================================================*/
int com_hold_hk( PLAYER_WORK *w, COM_WORK *cw )
{
	return shotchg_check( w, cw, cmd_hold_hk ) ;
}

/*==============================================================*/
int com_hold_lmp( PLAYER_WORK *w, COM_WORK *cw )
{
	return shotchg_check( w, cw, cmd_hold_lmp ) ;
}

/*==============================================================*/
int com_hold_lhp( PLAYER_WORK *w, COM_WORK *cw )
{
	return shotchg_check( w, cw, cmd_hold_lhp ) ;
}

/*==============================================================*/
int com_hold_mhp( PLAYER_WORK *w, COM_WORK *cw )
{
	return shotchg_check( w, cw, cmd_hold_mhp ) ;
}

/*==============================================================*/
int com_hold_lmk( PLAYER_WORK *w, COM_WORK *cw )
{
	return shotchg_check( w, cw, cmd_hold_lmk ) ;
}

/*==============================================================*/
int com_hold_lhk( PLAYER_WORK *w, COM_WORK *cw )
{
	return shotchg_check( w, cw, cmd_hold_lhk ) ;
}

/*==============================================================*/
int com_hold_mhk( PLAYER_WORK *w, COM_WORK *cw )
{
	return shotchg_check( w, cw, cmd_hold_mhk ) ;
}

/*==============================================================*/
int com_hold_k( PLAYER_WORK *w, COM_WORK *cw )
{
	return shotchg_check( w, cw, cmd_hold_k ) ;
}

/*==============================================================*/
int cmd_start_check( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->sys_com_w[12] ;

#ifdef TARGET_DC
	if( ( w->rl_sw.on & KEY_START ) && ( w->rl_sw.now & KEY_LK ) ) cw->ok_flag = 2 ;	/* with the light kick held */
#else
	if( w->rl_sw.on & KEY_START ) cw->ok_flag = 2 ;
#endif
	if( cw->ok_flag && w->routine_2 != 13 && -- cw->ok_flag ) return 1 ;
	return 0 ;
}

/*==============================================================*/
int com_236236s( PLAYER_WORK *w, COM_WORK *cw )
{
	return com_st_ck( w, cw, cmd_236236s ) ;
}

/*==============================================================*/
int cmd_236s_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return com_st_ck( w, cw, cmd_236s ) ;
}

/*==============================================================*/
int cmd_214s_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return com_st_ck( w, cw, cmd_214s ) ;
}

/****************************************************************/
/*			Motions: the stick's ways in time, then the			*/
/*			buttons												*/
/****************************************************************/
static int command_check( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	static int ( *com_nml_jmp[] )( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) = {
		com_nml_start, com_nml_lever, com_nml_sw,
	} ;

	if( w->com_clear_flag ) pl_com_clr( cw ) ;
	if( cw->ok_flag && w->routine_2 != 13 && -- cw->ok_flag ) return 1 ;
	return com_nml_jmp[cw->step]( w, cw, com ) ;
}

/*==============================================================*/
static int com_nml_start( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	Uint16 c, lever ;

	cw->cnt = 0 ;
	lever = w->rl_sw.now & KEY_LEVER ;
	c = com[0] ;
	if( cw->face_flag && ( w->routine_0 != 1 || w->routine_2 == 7 || w->routine_2 == 8 ) ) lever = w->pl_sw.now & KEY_LEVER ;
	if( ( c & KEY_LEVER ) != lever ) return com_reset( cw ) ;
	else {
		cw->step ++ ;
		if( !( c & COM_LAST ) ) return com_next( cw ) ;
		else {
			cw->step ++ ;
			com_next( cw ) ;
			return com_nml_sw( w, cw, com ) ;
		}
	}
}

/*==============================================================*/
static int com_nml_lever( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	Uint16 c, lever ;

	if( -- cw->timer == 0 ) return com_reset( cw ) ;
	c = com[cw->cnt] ;
	lever = w->rl_sw.now & KEY_LEVER ;
	if( cw->face_flag && ( w->routine_0 != 1 || w->routine_2 == 7 || w->routine_2 == 8 ) ) lever = w->pl_sw.now & KEY_LEVER ;
	if( ( c & KEY_LEVER ) != ( lever & KEY_LEVER ) ) return com_end( cw ) ;
	else if( !( c & COM_LAST ) ) return com_next( cw ) ;
	else {
		cw->step ++ ;
		com_next( cw ) ;
		return com_nml_sw( w, cw, com ) ;
	}
}

/*==============================================================*/
static int com_nml_sw( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	Uint16 c, sw ;

	if( -- cw->timer == 0 ) return com_reset( cw ) ;
	c = com[cw->cnt] ;
	if( w->orig_combo_timer == 0 ) sw = w->rl_sw.chg & KEY_BUTTON ;
	else sw = w->rl_sw.on & KEY_BUTTON ;
	if( c & COM_PK ){
		if( ( ( sw & KEY_KICK ) >> 3 ) & sw & KEY_PUNCH ) goto ok ;
		return com_end( cw ) ;
	} else if( c & COM_ALL ){
		if( c & sw ){
			if( ( c & KEY_PUNCH ) == KEY_PUNCH && ( sw & KEY_PUNCH ) == KEY_PUNCH ) return com_ok( cw, sw ) ;
			if( ( c & KEY_KICK ) == KEY_KICK && ( sw & KEY_KICK ) == KEY_KICK ) return com_ok( cw, sw ) ;
		}
	} else if( c & sw ){
	ok :
		return com_ok( cw, sw ) ;
	}
	return com_end( cw ) ;
}

/****************************************************************/
/*			Charges: a way held, then the others and the		*/
/*			buttons												*/
/****************************************************************/
static int com_tame_ck( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	static int ( *com_tame_jmp[] )( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) = {
		chg_ck_init, chg_ck_move, chg_ck_wait, chg_ck_levr, chg_ck_shot,
	} ;

	if( cw->ok_flag && w->routine_2 != 13 && -- cw->ok_flag ) return 1 ;
	if( w->routine_1 == 0 ){
		if( w->routine_2 == 13 || w->routine_2 == 18 ) cw->timer ++ ;
	}
	return com_tame_jmp[cw->step]( w, cw, com ) ;
}

/*==============================================================*/
static int chg_ck_init( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	cw->cnt = 0 ;
	cw->step ++ ;
	if( w->orig_combo_timer == 0 ) cw->timer = com[0] ;
	else cw->timer = 1 ;
	return chg_ck_move( w, cw, com ) ;
}

/*==============================================================*/
static int chg_ck_move( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	Uint16 c, lever ;

	c = com[1] ;
	lever = w->rl_sw.now & KEY_LEVER ;
	if( !( c & COM_ANY ) ){
		if( ( c & KEY_LEVER ) != ( lever & KEY_LEVER ) ) return com_reset( cw ) ;
	} else if( !( c & lever ) ) return com_reset( cw ) ;
	if( -- cw->timer == 0 ){
		cw->step ++ ;
		cw->cnt ++ ;
	}
	return com_end( cw ) ;
}

/*==============================================================*/
static int chg_ck_wait( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	Uint16 c, lever ;

	c = com[1] ;
	lever = w->rl_sw.now & KEY_LEVER ;
	if( !( c & COM_ANY ) ){
		if( ( c & KEY_LEVER ) == ( lever & KEY_LEVER ) ) return com_end( cw ) ;
	} else if( c & lever ) return com_end( cw ) ;
	cw->step ++ ;
	com_next( cw ) ;
	return chg_ck_levr( w, cw, com ) ;
}

/*==============================================================*/
static int chg_ck_levr( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	Uint16 c, lever ;

	if( -- cw->timer == 0 ) return com_reset( cw ) ;
	c = com[cw->cnt] ;
	lever = w->rl_sw.now & KEY_LEVER ;
	if( !( c & COM_ANY ) ){
		if( ( c & KEY_LEVER ) != ( lever & KEY_LEVER ) ) return com_end( cw ) ;
	} else if( !( c & lever ) ) return com_end( cw ) ;
	if( !( c & COM_LAST ) ) return com_next( cw ) ;
	else {
		cw->step ++ ;
		cw->cnt ++ ;
		cw->timer = 12 ;
		return chg_ck_shot( w, cw, com ) ;
	}
}

/*==============================================================*/
static int chg_ck_shot( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	Uint16 c, sw ;

	if( -- cw->timer == 0 ) return com_reset( cw ) ;
	c = com[cw->cnt] ;
	if( w->orig_combo_timer == 0 ) sw = w->rl_sw.chg & KEY_BUTTON ;
	else sw = w->rl_sw.on & KEY_BUTTON ;
	if( c & sw ){
		if( sw & KEY_BUTTON ) return com_ok( cw, sw ) ;
	} else return com_end( cw ) ;
	return 0 ;
}

/****************************************************************/
/*			Charges whose last way is held with the buttons		*/
/****************************************************************/
static int com_tame2_ck( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	static int ( *com_tame2_jmp[] )( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) = {
		chg_ck_init, chg_ck_move, chg_ck_wait, com_tame2_lever, com_tame2_sw,
	} ;

	if( cw->ok_flag && w->routine_2 != 13 && -- cw->ok_flag ) return 1 ;
	if( w->routine_1 == 0 ){
		if( w->routine_2 == 13 || w->routine_2 == 18 ) cw->timer ++ ;
	}
	return com_tame2_jmp[cw->step]( w, cw, com ) ;
}

/*==============================================================*/
static int com_tame2_lever( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	Uint16 c, lever ;

	if( -- cw->timer == 0 ) return com_reset( cw ) ;
	c = com[cw->cnt] ;
	lever = w->rl_sw.now & KEY_LEVER ;
	if( !( c & COM_ANY ) ){
		if( ( c & KEY_LEVER ) != ( lever & KEY_LEVER ) ) return com_end( cw ) ;
	} else if( !( c & lever ) ) return com_end( cw ) ;
	if( !( c & COM_LAST ) ) return com_next( cw ) ;
	else {
		cw->step ++ ;
		cw->cnt ++ ;
		cw->timer = 12 ;
		return com_tame2_sw( w, cw, com ) ;
	}
}

/*==============================================================*/
static int com_tame2_sw( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	Uint16 c, lever, sw ;

	c = com[cw->cnt - 1] ;
	lever = w->rl_sw.now & KEY_LEVER ;
	if( !( c & lever ) ) return com_reset( cw ) ;
	c = com[cw->cnt] ;
	if( w->orig_combo_timer == 0 ) sw = w->rl_sw.chg & KEY_BUTTON ;
	else sw = w->rl_sw.on & KEY_BUTTON ;
	if( c & sw ){
		if( sw & KEY_BUTTON ) return com_ok( cw, sw ) ;
	} else return com_end( cw ) ;
	return 0 ;
}

/****************************************************************/
/*			Turns of the stick, com[0] quarter turns either		*/
/*			way, then the buttons								*/
/****************************************************************/
static int com_rot_ck( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	static int ( *com_rot_jmp[] )( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) = {
		rnd_ck_init, rnd_ck_lev0, rnd_ck_lev1, com_rot_last, com_rot_sw,
	} ;

	if( w->com_clear_flag ) pl_com_clr( cw ) ;
	if( cw->ok_flag && w->routine_2 != 13 && -- cw->ok_flag ) return 1 ;
	return com_rot_jmp[cw->step]( w, cw, com ) ;
}

/*==============================================================*/
static int rnd_ck_init( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	Uint16 lever ;

	lever = w->pad_sw.now & KEY_LEVER ;
	if( lever == 0 ) return com_reset( cw ) ;
	else {
		cw->step ++ ;
		cw->sw = com[0] ;
		if( lever == 1 ) cw->cnt = 0 ;
		else if( lever == 4 ) cw->cnt = 1 ;
		else if( lever == 2 ) cw->cnt = 2 ;
		else if( lever == 8 ) cw->cnt = 3 ;
		else return com_reset( cw ) ;
		return com_timer_set( cw ) ;
	}
}

/*==============================================================*/
static int rnd_ck_lev0( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	Uint16 lever ;

	if( -- cw->timer == 0 ) return com_reset( cw ) ;
	else {
		lever = w->pad_sw.now & KEY_LEVER ;
		if( lever ){
			if( lever == rot_tbl[( cw->cnt + 1 ) & 3] ){
				cw->step ++ ;
				cw->sw -- ;
				cw->dir = 1 ;
				cw->cnt = cw->cnt + 1 ;
			} else if( lever == rot_tbl[( cw->cnt - 1 ) & 3] ){
				cw->step ++ ;
				cw->sw -- ;
				cw->dir = -1 ;
				cw->cnt = cw->cnt - 1 ;
			} else return com_end( cw ) ;
			cw->cnt &= 3 ;
			cw->timer = 12 ;
		}
		return com_end( cw ) ;
	}
}

/*==============================================================*/
static int rnd_ck_lev1( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	Uint16 lever ;
	Sint16 i ;

	if( -- cw->timer == 0 ) return com_reset( cw ) ;
	else {
		lever = w->pad_sw.now & KEY_LEVER ;
		if( lever ){
			i = ( cw->cnt + cw->dir ) & 3 ;
			if( lever == rot_tbl[i] ){
				if( -- cw->sw == 0 ) cw->step ++ ;
				cw->cnt = i ;
				return com_timer_set( cw ) ;
			}
		}
		return com_end( cw ) ;
	}
}

/*==============================================================*/
static int com_rot_last( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	Uint16 lever ;
	Sint16 i ;

	if( -- cw->timer == 0 ) return com_reset( cw ) ;
	lever = w->pad_sw.now & KEY_LEVER ;
	if( lever ){
		i = ( cw->cnt + cw->dir ) & 3 ;
		if( lever == rot_tbl[i] ){
			cw->step ++ ;
			com_timer_set( cw ) ;
			return com_rot_sw( w, cw, com ) ;
		}
	}
	return com_end( cw ) ;
}

/*==============================================================*/
static int com_rot_sw( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	Uint16 sw, c ;

	if( -- cw->timer == 0 ) return com_reset( cw ) ;
	else {
		if( w->orig_combo_timer == 0 ) sw = w->rl_sw.chg & KEY_BUTTON ;
		else sw = w->rl_sw.on & KEY_BUTTON ;
		c = com[1] & KEY_BUTTON ;
		if( !( sw & c ) ) return com_end( cw ) ;
		return com_ok( cw, sw ) ;
	}
}

/****************************************************************/
/*			Motions with the start button						*/
/****************************************************************/
static int com_st_ck( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	static int ( *com_st_jmp[] )( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) = {
		com_nml_start, cmd_st_ck_move, cmd_st_ck_shot,
	} ;

	if( w->com_clear_flag ) pl_com_clr( cw ) ;
	if( cw->ok_flag && w->routine_2 != 13 && -- cw->ok_flag ) return 1 ;
	return com_st_jmp[cw->step]( w, cw, com ) ;
}

/*==============================================================*/
static int cmd_st_ck_move( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	Uint16 c, lever ;

	if( -- cw->timer == 0 ) return com_reset( cw ) ;
	c = com[cw->cnt] ;
	lever = w->rl_sw.now & KEY_LEVER ;
	if( cw->face_flag && ( w->routine_0 != 1 || w->routine_2 == 7 || w->routine_2 == 8 ) ) lever = w->pl_sw.now & KEY_LEVER ;
	if( ( c & KEY_LEVER ) != ( lever & KEY_LEVER ) ) return com_end( cw ) ;
	else if( !( c & COM_LAST ) ) return com_next( cw ) ;
	else {
		cw->step ++ ;
		com_next( cw ) ;
		return cmd_st_ck_shot( w, cw, com ) ;
	}
}

/*==============================================================*/
static int cmd_st_ck_shot( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	Uint16 sw ;

	if( -- cw->timer == 0 ) return com_reset( cw ) ;
	else {
		if( w->orig_combo_timer == 0 ) sw = w->pl_sw.chg ;
		else sw = w->pl_sw.on ;
#ifdef TARGET_DC
		if( ( sw & KEY_START ) && ( w->pl_sw.now & KEY_LK ) ) return com_ok( cw, sw ) ;
#else
		if( sw & KEY_START ) return com_ok( cw, sw ) ;
#endif
		return com_end( cw ) ;
	}
}

/****************************************************************/
/*			Dashes: the way, the stick back to the middle,		*/
/*			and the way again									*/
/****************************************************************/
static int com_dash_ck( PLAYER_WORK *w, COM_WORK *cw, Uint16 sw )
{
	static int ( *com_dash_jmp[] )() = {
		dash_ck_init, dash_ck_move, dash_ck_move2, dash_ck_exit,
	} ;

	if( cw->ok_flag && w->routine_2 != 13 && -- cw->ok_flag ) return 1 ;
	return com_dash_jmp[cw->step]( w, cw, sw ) ;
}

/*==============================================================*/
static int dash_ck_init( PLAYER_WORK *w, COM_WORK *cw, Uint16 sw )
{
	if( !( w->rl_sw.now & KEY_LEVER ) ) return com_step_next( cw ) ;
	return com_reset( cw ) ;
}

/*==============================================================*/
static int dash_ck_move( PLAYER_WORK *w, COM_WORK *cw, Uint16 sw )
{
	if( w->rl_sw.now & KEY_LEVER ){
		if( ( w->rl_sw.now & KEY_LEVER ) == sw ) return com_step_next( cw ) ;
		return com_reset( cw ) ;
	}
	return com_end( cw ) ;
}

/*==============================================================*/
static int dash_ck_move2( PLAYER_WORK *w, COM_WORK *cw, Uint16 sw )
{
	if( -- cw->timer == 0 ) return com_reset( cw ) ;
	if( !( w->rl_sw.now & KEY_LEVER ) ) return com_step_next( cw ) ;
	return com_end( cw ) ;
}

/*==============================================================*/
static int dash_ck_exit( PLAYER_WORK *w, COM_WORK *cw, Uint16 sw )
{
	if( -- cw->timer == 0 ) return com_reset( cw ) ;
	else if( w->rl_sw.now & KEY_LEVER ){
		if( ( w->rl_sw.now & KEY_LEVER ) == sw ) return com_ok( cw, sw ) ;
		return com_reset( cw ) ;
	}
	return com_end( cw ) ;
}

/****************************************************************/
/*			Mashing: a heavy or a light button pressed fast		*/
/****************************************************************/
static int rapid_check( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	static int ( *com_renda_jmp[] )( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) = {
		rapid_ck_init, rapid_ck_move,
	} ;

	if( w->com_clear_flag ) pl_com_clr( cw ) ;
	if( cw->ok_flag && w->routine_2 != 13 && -- cw->ok_flag ) return 1 ;
	return com_renda_jmp[cw->step]( w, cw, com ) ;
}

/*==============================================================*/
static int rapid_ck_init( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	cw->step ++ ;
	cw->cnt = 1 ;
	cw->dir = 0 ;
	cw->timer = 1 ;
	cw->face_flag = 0 ;
	return rapid_ck_move( w, cw, com ) ;
}

/*==============================================================*/
static int rapid_ck_move( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	Sint16 sw ;

	sw = w->pl_sw.chg ;
	renda_w[w->pl_index][0].sw = w->pl_sw.on ;
	renda_w[w->pl_index][0].mask = com[0] ;
	renda_w[w->pl_index][0].time = com[3] ;
	renda_w[w->pl_index][0].max = com[4] ;
	renda_w[w->pl_index][0].timer = &cw->timer ;
	renda_w[w->pl_index][0].cnt = &cw->face_flag ;
	if( ( com[0] & ( KEY_HP | KEY_HK ) ) && rapid_ck_sub( &renda_w[w->pl_index][0] ) == 1 ) return com_ok( cw, sw ) ;
	renda_w[w->pl_index][1].sw = w->pl_sw.on ;
	renda_w[w->pl_index][1].mask = com[0] ;
	renda_w[w->pl_index][1].time = com[1] ;
	renda_w[w->pl_index][1].max = com[2] ;
	renda_w[w->pl_index][1].timer = &cw->cnt ;
	renda_w[w->pl_index][1].cnt = &cw->dir ;
	if( ( com[0] & ( KEY_LP | KEY_LK ) ) && rapid_ck_sub( &renda_w[w->pl_index][1] ) == 1 ) return com_ok( cw, sw ) ;
	return 0 ;
}

/*==============================================================*/
static int rapid_ck_sub( RENDA_WORK *rw )
{
	if( rw->sw & rw->mask ){
		*rw->timer = rw->time ;
		( *rw->cnt ) ++ ;
		if( *rw->cnt > rw->max ){
			*rw->cnt = rw->max ;
			return 1 ;
		}
		return 0 ;
	} else {
		( *rw->timer ) -- ;
		if( *rw->timer == 0 ){
			*rw->timer = rw->time ;
			*rw->cnt = 0 ;
		}
	}
	return 0 ;
}

/****************************************************************/
/*			The super jump: the stick's ways with the buttons	*/
/*			pressed												*/
/****************************************************************/
static int button0_check( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	static int ( *com_sjump_jmp[] )( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) = {
		button0_ck_init, button0_ck_move,
	} ;

	if( cw->ok_flag && w->routine_2 != 13 && -- cw->ok_flag ) return 1 ;
	return com_sjump_jmp[cw->step]( w, cw, com ) ;
}

/*==============================================================*/
static int button0_ck_init( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	Uint16 c ;

	cw->cnt = 0 ;
	c = com[0] ;
	if( !( w->rl_sw.on & c & ( KEY_LEVER | KEY_BUTTON ) ) ) return com_reset( cw ) ;
	else if( c & COM_ANY ){
		cw->step ++ ;
		return com_sw_next( cw, c ) ;
	} else if( ( w->rl_sw.now & ( KEY_LEVER | KEY_BUTTON ) ) != ( c & ( KEY_LEVER | KEY_BUTTON ) ) ) return com_reset( cw ) ;
	else {
		cw->step ++ ;
		return com_sw_next( cw, c ) ;
	}
}

/*==============================================================*/
static int com_sw_next( COM_WORK *cw, Uint16 c )
{
	if( c & COM_LAST ) return com_ok2( cw ) ;
	return com_next2( cw ) ;
}

/*==============================================================*/
static int button0_ck_move( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	Uint16 c ;

	if( -- cw->timer == 0 ) return com_reset( cw ) ;
	c = com[cw->cnt] ;
	if( !( w->rl_sw.chg & ( KEY_LEVER | KEY_BUTTON ) ) ) return com_end( cw ) ;
	else if( c & COM_ANY ){
		if( !( w->rl_sw.chg & c & ( KEY_LEVER | KEY_BUTTON ) ) ) return com_end( cw ) ;
	} else {
		if( !( w->rl_sw.chg & c & ( KEY_LEVER | KEY_BUTTON ) ) ) return com_reset( cw ) ;
		else if( ( w->rl_sw.now & ( KEY_LEVER | KEY_BUTTON ) ) != ( c & ( KEY_LEVER | KEY_BUTTON ) ) ) return com_reset( cw ) ;
	}
	return com_sw_next( cw, c ) ;
}

/****************************************************************/
/*			Sequences: the stick and buttons pressed in turn	*/
/****************************************************************/
static int button1_check( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	static int ( *com_seq_jmp[] )( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) = {
		button1_ck_init, button1_ck_move,
	} ;

	if( w->com_clear_flag ) pl_com_clr( cw ) ;
	if( cw->ok_flag && w->routine_2 != 13 && -- cw->ok_flag ) return 1 ;
	return com_seq_jmp[cw->step]( w, cw, com ) ;
}

/*==============================================================*/
static int button1_ck_init( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	Uint16 c ;

	cw->cnt = 0 ;
	c = com[cw->cnt] ;
	if( !( w->rl_sw.on & c & ( KEY_LEVER | KEY_BUTTON ) ) ) return com_reset( cw ) ;
	else {
		cw->step ++ ;
		return com_sw_next( cw, c ) ;
	}
}

/*==============================================================*/
static int button1_ck_move( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	Uint16 c ;
	Uint16 sw ;

	if( -- cw->timer == 0 ) return com_reset( cw ) ;
	c = com[cw->cnt] ;
	sw = w->rl_sw.on ;
	if( ( sw & ( KEY_LEVER | KEY_BUTTON ) ) == ( c & ( KEY_LEVER | KEY_BUTTON ) ) ) return com_sw_next( cw, c ) ;
	return com_end( cw ) ;
}

/****************************************************************/
/*			Buttons held: the level by the frames held			*/
/****************************************************************/
static int shotchg_check( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	static int ( *com_hold_jmp[] )( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) = {
		schg_ck_init, schg_ck_move, schg_ck_exit,
	} ;

	if( cw->ok_flag && w->routine_2 != 13 && -- cw->ok_flag ) return 1 ;
	return com_hold_jmp[cw->step]( w, cw, com ) ;
}

/*==============================================================*/
static int schg_ck_init( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	if( ( w->rl_sw.now & com[0] & KEY_BUTTON ) != com[0] ){
		com_reset( cw ) ;
		return 0 ;
	} else {
		cw->step ++ ;
		cw->timer = 60 ;
		if( w->orig_combo_timer ) cw->timer /= 2 ;
		cw->sw = 0 ;
		com_end( cw ) ;
	}
	return 0 ;
}

/*==============================================================*/
static int schg_ck_move( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	if( ( w->rl_sw.now & com[0] & KEY_BUTTON ) != com[0] ) com_reset( cw ) ;
	else {
		cw->sw ++ ;
		if( -- cw->timer == 0 ) cw->step ++ ;
		com_end( cw ) ;
	}
	return 0 ;
}

/*==============================================================*/
static int schg_ck_exit( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	if( ( w->rl_sw.now & com[0] & KEY_BUTTON ) != com[0] ) return com_hold_end( w, cw ) ;
	if( cw->sw != 0x8000 ) cw->sw ++ ;
	com_end( cw ) ;
	return 0 ;
}

/****************************************************************/
/*			A command's steps								*/
/****************************************************************/
static int com_step_next( COM_WORK *cw )
{
	cw->step ++ ;
	cw->timer = 10 ;
	return com_end( cw ) ;
}

/*==============================================================*/
static int com_next( COM_WORK *cw )
{
	cw->cnt ++ ;
	cw->timer = 12 ;
	return com_end( cw ) ;
}

/*==============================================================*/
static int com_timer_set( COM_WORK *cw )
{
	cw->timer = 12 ;
	return com_end( cw ) ;
}

/*==============================================================*/
static int com_next2( COM_WORK *cw )
{
	cw->cnt ++ ;
	cw->timer = 12 ;
	return com_end( cw ) ;
}

/*==============================================================*/
static int com_reset( COM_WORK *cw )
{
	cw->step = 0 ;
	return com_end( cw ) ;
}

/*==============================================================*/
static int com_end( COM_WORK *cw )
{
	cw->face_flag = 0 ;
	return 0 ;
}

/*==============================================================*/
static int com_ok( COM_WORK *cw, Sint16 sw )
{
	cw->ok_flag = 2 ;
	cw->sw = sw ;
	return 1 ;
}

/*==============================================================*/
static int com_ok2( COM_WORK *cw )
{
	cw->ok_flag = 2 ;
	return 1 ;
}

/*==============================================================*/
static int com_hold_end( PLAYER_WORK *w, COM_WORK *cw )
{
	cw->ok_flag = 2 ;
	cw->step = 0 ;
	if( w->orig_combo_timer ){
		if( cw->sw < 61 ){
			cw->sw = 0 ;
			return 1 ;
		} else if( cw->sw < 121 ){
			cw->sw = 0 ;
			return 2 ;
		} else if( cw->sw < 241 ){
			cw->sw = 0 ;
			return 3 ;
		} else if( cw->sw < 481 ){
			cw->sw = 0 ;
			return 4 ;
		} else if( cw->sw < 721 ){
			cw->sw = 0 ;
			return 5 ;
		} else if( cw->sw < 961 ){
			cw->sw = 0 ;
			return 6 ;
		} else if( cw->sw < 1201 ){
			cw->sw = 0 ;
			return 7 ;
		} else if( cw->sw < 1441 ){
			cw->sw = 0 ;
			return 8 ;
		} else if( cw->sw < 1681 ){
			cw->sw = 0 ;
			return 9 ;
		}
	} else {
		if( cw->sw < 121 ){
			cw->sw = 0 ;
			return 1 ;
		} else if( cw->sw < 241 ){
			cw->sw = 0 ;
			return 2 ;
		} else if( cw->sw < 481 ){
			cw->sw = 0 ;
			return 3 ;
		} else if( cw->sw < 961 ){
			cw->sw = 0 ;
			return 4 ;
		} else if( cw->sw < 1441 ){
			cw->sw = 0 ;
			return 5 ;
		} else if( cw->sw < 1921 ){
			cw->sw = 0 ;
			return 6 ;
		} else if( cw->sw < 2401 ){
			cw->sw = 0 ;
			return 7 ;
		} else if( cw->sw < 2881 ){
			cw->sw = 0 ;
			return 8 ;
		} else if( cw->sw < 3361 ){
			cw->sw = 0 ;
			return 9 ;
		}
	}
	cw->sw = 0 ;
	return 10 ;
}
