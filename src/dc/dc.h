/* The Dreamcast program's own work, as its modules share it. */
#ifndef DC_H
#define DC_H

#include "work.h"
#include "pl_work.h"
#include "select.h"
#include "vms.h"
#include "net.h"

/* a point on the screen */
typedef struct VEC2 {
	Float	x, y;
} VEC2;

/* the groove edit */
extern Sint8 edit_no ;		/* the groove edited, 0 or 1 */
extern Sint8 edit_cursor ;	/* the page's choice the cursor is on */
extern Sint8 edit_back ;	/* set once the background is set */
extern Sint16 edit_point[2] ;	/* each groove's points */
extern Sint8 edit_gauge[2] ;	/* each one's gauge as edited, 6 none */
extern VEC3 edit_pos[16] ;	/* its works' places and sizes */
extern void edit_obj_main( PLAYER_WORK *w ) ;

extern const Sint8 sel_grid[12][12] ;	/* the character at each cell of the select's grid, 52 none */

/* a piece of the select's screen */
typedef struct {
	Sint8	obj_no ;	/* its model; -1 ends the table */
	Sint8	type ;	/* its routine */
	Sint8	sub_no ;	/* its number */
	Sint8	pos ;	/* its place in sel_obj_pos */
} SEL_OBJ ;

/* the select's tables (sel_tbl.c) */
extern VEC3 sel_obj_pos[69] ;	/* the pieces' places */
extern VEC3 sel_order_pos[4] ;	/* the order's members' places */
extern VEC3 sel_mark_pos[10] ;	/* the members' marks' places */
extern VEC3 sel_cell_pos[54] ;	/* each character's cell's place in the grid */
extern VEC3 sel_obj_rot[6] ;	/* the pieces' turns */
extern VEC3 sel_obj_scale[3] ;	/* and scales */
extern SEL_OBJ sel_obj_tbl[187] ;	/* the screen's pieces */
extern Sint8 sel_name_tbl[PL_MAX] ;	/* each character's name's cell in its texture, sixteen down */

/* the select's colours, and a piece's colour flashed or faded through them */
extern NLCOLOR sel_col_tbl[19] ;
extern void sel_flash_set( PLAYER_WORK *w, int no ) ;
extern void sel_flash( PLAYER_WORK *w, int no ) ;
extern void sel_fade_set( PLAYER_WORK *w, int from, int to, int time ) ;
extern void sel_fade( PLAYER_WORK *w ) ;

/* the home game's mode menu: its modes' places on the grid */
extern VEC3 home_pos[9] ;
extern char **home_help[16] ;	/* its help, each mode's two lines, then the choices' and the warnings */

/* the options (option.c): the home menus' works' places and colours, keys and sounds */
extern VEC3 menu_vec_tbl[4] ;	/* 0, 0, 0; then 1, 1, 1 */
extern NLCOLOR menu_col_tbl[14] ;	/* white, then the menu's colours */
extern void option_menu( void ) ;
extern void cs_option_init_sub( void ) ;	/* the scene emptied for a page */
extern void opt_return( void ) ;	/* a page left: back to the menu of pages */
extern int menu_decide_se( void ) ;	/* decide pressed, with its sound */
extern int menu_decide( void ) ;	/* decide pressed */
extern int menu_cancel_se( void ) ;	/* cancel pressed, with its sound */
extern int menu_cancel( void ) ;	/* cancel pressed */
extern Uint16 menu_sw( void ) ;	/* the keys pressed or repeated */
extern void menu_se_cursor( int side ) ;	/* the sounds, of side's set */
extern void menu_se_chg( int side ) ;
extern void menu_se_cursor_side( int side ) ;	/* and from side's speaker */
extern void menu_se_chg_side( int side ) ;
extern void menu_se_decide( int side ) ;
extern void menu_se_decide_side( int side ) ;
extern void menu_se_ng( int side ) ;
extern void menu_se_cancel( int side ) ;
extern void opt_obj_main( PLAYER_WORK *w ) ;
extern int opt_obj_end_ck( PLAYER_WORK *w ) ;	/* 1, with the work ended, once a page is left */
extern void option_set_common( void ) ;
extern void option_set_common_sub( void ) ;
extern void option_bg_set( Sint32 model ) ;	/* the pages' works (option.c): a page's panel */
extern void option_set00( void ) ;
extern void op_menu_set00( void ) ;
extern OPTION_WORK opt_old_w ;	/* the options as the menu opened */
extern Sint8 opt_game_w[11] ;	/* the game settings as edited */
extern Sint8 opt_chg_flag ;	/* set when the ranking was cleared */
extern int opt_chg_ck( void ) ;	/* the menus' helpers (opt_sub.c): 1 if the options were changed */
extern void yes_no_disp( Sint8 no, int y ) ;	/* the yes and no choice drawn at y */
extern void yes_no_disp_xy( Sint8 no, int x, int y ) ;
extern void opt_old_set( void ) ;	/* the options kept as the menu opens */
extern void font_col_print( Float x, Float y, Uint32 col, char *str ) ;
extern void obj_col_blink( PLAYER_WORK *w ) ;	/* the choice under the cursor */
extern void obj_slide_y( PLAYER_WORK *w, Sint8 dir ) ;	/* a work sliding as it fades, again and again */
extern void obj_slide_x( PLAYER_WORK *w, Sint8 dir ) ;
extern void extra_option_move( void ) ;	/* the page of each side's settings (opt_side.c) */
extern void sound_option_move( void ) ;	/* the sound page and the music test (opt_snd.c) */
extern void display_adjust_move( void ) ;	/* the screen position page (opt_adj.c) */
extern void history_option_move( void ) ;	/* the ranking page (opt_rank.c) */
extern void opt_rank_disp_set( void ) ;	/* the groove's ranking chosen, shown from its top */
extern void opt_rank_disp( void ) ;	/* and drawn, scrolled with up and down */
extern Sint8 opt_rank_scroll_ck( Sint8 dir ) ;	/* 1 if the ranking can scroll up (0) or down */
extern Sint16 opt_rank_w ;	/* the SNK groove chosen on the ranking page */

/* the memory card's work (opt_card.c), which the card page and the other menus run */
typedef struct CARD_WORK {
	Sint8	slot;		/* 000: the socket chosen, 0 or 1 */
	Sint8	port;		/* 001: the port chosen, 0 to 3 */
	Sint8	mode;		/* 002: the file and the step, as memory_card_move's */
	Sint8	result;		/* 003: 1 done, 2 a file written over, -1 left, -2 no card */
} CARD_WORK;

extern Sint8 card_auto ;
extern Sint8 card_msg_no ;
extern Sint8 card_disp_flag ;
extern Sint8 card_yes_no ;
extern Sint8 card_sel_end ;
extern Sint8 card_bgm_old ;
extern Sint32 card_unit ;
extern CARD_WORK card_w ;
extern VMS_DATE card_date ;	/* the card's system file's date */
extern Sint8 card_unit_tbl[8] ;	/* each socket's and port's card, as vms numbers them */
extern char *card_mes[84] ;	/* the card's messages, two lines each */
extern char *card_info_mes[34] ;	/* the auto save's messages and the secrets' */
extern char **card_info_tbl[13] ;
extern Sint8 card_info_lines[13] ;
extern void memorycard_option_move( void ) ;	/* the memory card page */
/* memory_card_move's mode: the file in its high four bits, the step in its low four */
#define CARD_FILE	0xf0
#define CARD_SYS	0x00	/* the system file */
#define CARD_REPLAY	0x10	/* the replays */
#define CARD_COL	0x20	/* the colour edit's (col_edit.c) */
#define CARD_NET	0x40	/* the network file */
#define CARD_GROOVE	0x60	/* the groove edit's (groove_edit.c) */
#define CARD_UPLOAD	0x70	/* the upload file */
#define CARD_STEP	15
#define CARD_LOAD	0
#define CARD_SAVE	1
#define CARD_SAVE2	2	/* the replay's save as a task of its own (replay_copy_move) */
extern int memory_card_move( Sint8 mode ) ;	/* the card's work, run each frame: 1 once done */
extern void memory_card_move_init( void ) ;	/* the card's work started */
extern void card_init2( void ) ;	/* and the auto save's */
extern int card_net_auto( Sint8 slot, Sint8 port ) ;	/* the auto saves, run each frame */
extern int card_sys_auto( Sint8 slot, Sint8 port ) ;
extern int card_sv_main( void ) ;	/* the save as the options are left, run each frame: 0 once done */
extern void card_sv_init( void ) ;	/* and started */


extern NET_WORK net_w ;
extern Sint8 net_exit_step ;	/* the step of the network game's closing */
extern Sint8 net_cont_sent ;	/* the choice sent */
extern Sint8 net_bgm_on ;	/* the network game's music is playing */

extern NET_FILE net_menu_wk ;

/* the work of a menu with a question of its own (net_win_wk, as net_go.c and net_mode.c use it) */
typedef struct NET_ASK {
	Uint8	step ;		/* 000 */
	Uint8	step2 ;	/* 001: the step within it */
	Uint8	step3 ;	/* 002: the step within that, only cleared as step goes on */
	Uint8	unk_03 ;
	Sint8	fade_timer ;	/* 004: the fade's frames left */
	Uint8	unk_05[3] ;
	Sint16	timer ;		/* 008 */
	Uint8	sel ;	/* 00a: the menu's choice; network_rules_and_regulation's question's answer, 0 yes */
	Uint8	decided ;	/* 00b: set once a choice is made, for the cursor */
	Uint8	yes_no ;	/* 00c: the question's answer, 0 yes */
	Uint8	sel2 ;	/* 00d: network_rules_and_regulation's choice */
	Uint8	unk_0e[0x20 - 0x0e] ;
} NET_ASK ;

/* a piece of the network game's logo, as it starts */
typedef struct NET_PIECE {
	Sint16	timer0;		/* 000: its wait */
	Sint16	timer1;		/* 002: its frames of flight */
	VEC3	pos;		/* 004 */
	VEC3	scale;		/* 010 */
} NET_PIECE;

extern NET_REC net_rival_rec[50] ;	/* the rivals met */

/* a cursor moved on a grid, over the places shut (net_sub.c) */
extern Sint32 net_grid_move( Uint8 *x, Uint8 *y, Uint8 cols, Uint8 rows, Sint8 *shut ) ;

/* the game's winner: a side, or -1 none (net_sub.c) */
extern Sint32 net_winner_get( void ) ;

/* the network's windows (net_win.c) */
extern void fight_appear( void ) ;	/* the windows set going for a screen */
extern Sint16 net_win_ck( int no ) ;	/* the window's answers are up */
extern void disp_1line_set( Uint8 flag ) ;	/* the server's message's page set going */
extern void tk_taskbar_disp( void ) ;	/* the menu of three */
extern void tk_disp_dialog( Sint8 no ) ;	/* a message window, message no */
extern void tk_disp_dialog2( Sint8 no, void *p ) ;	/* and its picture, the number in the byte at p */
extern void net_mes16_set( void ) ;	/* the window of message 16 */
extern void net_mes_set_num( Sint8 no, Uint8 a, Uint8 b, Uint8 c ) ;	/* with three numbers */
extern void net_mes_set_rec( Sint8 no, void *p, NET_REC *rec ) ;	/* for a rival, with its picture */
extern void nwSetEff_FreeDialog( Sint8 no, char *str ) ;	/* the second kind, with a text */
extern void nwSetEff_FreeDialog2( Sint8 no, char *str, void *p ) ;	/* and its picture */
extern void net_mes_anim_set( Uint8 no ) ;	/* the message's own picture */
extern void net_mes_answer( int answer ) ;	/* the answer to the windows */

extern Sint16 net_user_edit( NET_FILE *file ) ;
extern Sint16 help_main( NET_FILE *file ) ;
extern Sint16 nwSetMenu_BalloonMessage( NET_FILE *file ) ;
extern Sint32 nwSetMenu_SelectHandleName( NET_FILE *file ) ;
extern Sint32 net_name_sel( NET_FILE *file ) ;
extern Sint32 nwSetMenu_LobbyTop( NET_FILE *file ) ;
extern Sint32 net_news_kind_sel( NET_FILE *file ) ;
extern Sint32 nwSetMenu_DataBase( NET_FILE *file ) ;
extern Sint32 nwSetMenu_DbRanking( NET_FILE *file ) ;
extern Sint32 nwSetMenu_DbDownLoad( NET_FILE *file ) ;

extern NET_ROOM net_room_list[10] ;

extern NET_REQ net_req ;

extern KEYBOARD net_kbd ;

extern NET_PAD net_pad[2] ;	/* each side's pad's keys */

/* a network menu's work's blink or flash (net_blink, net_flash), kept from rate_x */
typedef struct NET_OBJ {
	Sint16	timer;		/* 000: frames counted */
	Sint8	step;		/* 002 */
} NET_OBJ;

#define NET_OBJ_WK( w )	( ( NET_OBJ * )&( w )->rate_x )

/* a menu's model's own data, kept from type: the choice it shows and the routine it runs */
typedef struct MENU_OBJ {
	Sint8	no;		/* 000: its number, as its routine reads it: mostly the cursor it last saw, else its side, entry, arrow or value */
	Uint8	sub;		/* 001: a second: its row or slot, or the cursor last saw where no is taken */
	Sint8	item;		/* 002: the choice it shows */
	Sint8	type;		/* 003: its routine, in the menu's table of them */
} MENU_OBJ;

#define MENU_WK( w )	( ( MENU_OBJ * )&( w )->type )

/* the lobby's chat: its last fifty lines, in a ring */
typedef struct NET_CHAT {
	char	name[50][8];	/* 000: who said it */
	char	handle[50][17];	/* 190: the handle, shown after the name */
	char	text[50][41];	/* 4e2: what was said */
	Sint32	new_no;	/* ce4: the newest line */
	Sint32	disp_no;	/* ce8: the first line shown */
	Sint32	old_no;	/* cec: the oldest line */
	Uint8	unk_cf0[50];
	Uint8	name_col[50];	/* d22: the name's colour, '0' to '7', or 0 */
	Uint8	handle_col[50];	/* d54: the handle's */
	Uint8	text_col[50];	/* d86: the text's */
} NET_CHAT;

/* a command to or from the game's server: its header */
typedef struct NET_HDR {
	Uint8	unk_00 : 4;	/* 000: 8 */
	Uint8	unk_01 : 4;	/* 1 */
	Uint8	kind;		/* 001 */
	Uint8	cmd[2];		/* 002: the command, high byte first */
	Uint8	len[2];		/* 004: the length of what follows, high byte first */
	Uint8	unk_06[2];
	Sint8	result;		/* 008: the answer's result */
	Uint8	unk_09[3];	/* 009: 0xff */
} NET_HDR;

/* a command, its header and what follows */
typedef struct NET_PKT {
	Uint16	size;		/* 000: what follows, its length */
	Uint16	len;		/* 002: the same, put in the header */
	NET_HDR	hdr;		/* 004 */
	Uint8	body[768];	/* 010 */
} NET_PKT;

/* a line of a text with tags, as it is drawn */
typedef struct NET_LINE {
	char	*str;		/* 000: its letters */
	Uint32	tags;		/* 004: the tags before it, a bit each */
	Uint8	col;		/* 008: COLOR= */
	Uint8	size;		/* 009: SIZE= */
	Uint8	lf;		/* 00a: LF=, the lines skipped */
	Uint8	len;		/* 00b: the bytes of its letters */
} NET_LINE;

/* the buffer the server's lists are read into */
/* a Shift JIS letter's first byte */
#define SJIS_1ST( c )	( ( (c) >= 0x80 && (c) <= 0x9f ) || ( (c) >= 0xe0 && (c) <= 0xff ) )

/* the line's status from the network library (AvePPP) */
typedef struct AvepppStatus {
	Uint32	his_ip;
	Uint32	my_ip;
	short	phase;		/* 008: AvepppConnect... */
	long	baud_rate;
	short	port_inuse;
	short	last_error;	/* 012: AvepppError... */
} AvepppStatus;

extern short AvepppGetStatus( AvepppStatus *st ) ;

/* AvepppStatus' phase (aveppp.h's names) */
#define AvepppConnectUnused		0
#define AvepppConnectOpenStandby	1
#define AvepppConnectDialing		2
#define AvepppConnectAuthen		3
#define AvepppConnectEstablished	4	/* open */
#define AvepppConnectDisconnected	5	/* cut by the other end */
#define AvepppConnectCloseStandby	6
#define AvepppConnectOnhooking		7
#define AvepppConnectFail		8

/* its last_error */
#define AvepppErrorNon		0
#define AvepppErrorModem	1
#define AvepppErrorBusy		2
#define AvepppErrorNoDialTone	3
#define AvepppErrorScript	4
#define AvepppErrorLcp		5
#define AvepppErrorAuth		6
#define AvepppErrorIpcp		7
#define AvepppErrorTcp		8

/* the network library's chat scripts */
typedef struct MDM_SCR {
	char	*init;		/* 000: the modem set up */
	char	*dial;		/* 004: a number dialled */
} MDM_SCR;

extern Sint32 mdm_scr_set( Sint32 hn, MDM_SCR *scr ) ;

/* the game's settings of the modem's port */
typedef struct MDM_PRM {
	Sint32	unk_00;
	Sint8	len;		/* 004: the length, 0 seven bits, 1 eight */
	Sint8	parity;		/* 005: 0 none, 1 odd, 2 even */
	Sint8	stop;		/* 006: 1 two stop bits */
	Sint8	speed;		/* 007: the line's speed, 0 2400 to 6 115200 */
} MDM_PRM;

/* the modem (mdm.c) */
extern Sint32 mdm_init( void ) ;
extern Sint32 mdm_open( MDM_PRM *prm ) ;
extern Sint32 mdm_exec( Sint32 hn ) ;
extern Sint32 mdm_read( Sint32 hn, char *buf, Sint32 size ) ;
extern Sint32 mdm_write( Sint32 hn, char *buf, Sint32 size ) ;
extern Sint32 mdm_rx_size( Sint32 hn ) ;
extern Sint32 mdm_dcd( Sint32 hn ) ;
extern Sint32 mdm_str_set( Sint32 hn ) ;
extern Sint32 net_close( Sint32 hn ) ;	/* the line closed: -2 while it is still busy */
extern Sint32 net_finish( void ) ;
extern Sint32 pad_kind( void ) ;

/* the network game's keys and its end (net_mdm.c) */
extern Sint32 match_IO_read( void ) ;	/* the keys sent and read: 1 both sides' frame is here, 0 waited for, -1 the line lost */
extern void match_IO_get( void ) ;	/* both sides' keys of the frame given to the players */
extern void net_flag_set( Sint32 flag ) ;
extern void ret_lobby_init( Sint32 a ) ;

/* the play scene's ends (s_play.c) */
extern void play_exit( void ) ;	/* back to the title */
extern void play_test_set( void ) ;	/* the test menu */
extern void play_file_set( void ) ;	/* the replay mode's list, coming back to the replay's end after */
extern void play_over_set( void ) ;	/* the game over; a replay's end */

#endif
