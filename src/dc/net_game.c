/* The network game's steps, from the log-in to the tournament: the log-in (the lobby's state cleared,
   the server's reply and news, its files taken and saved); the lobby (the server's menus, the entries
   on the memory card made, changed and erased, the files taken and checked, the match made with a
   rival); the settings' later steps and the network game's menu; mode 1's menu of games; mode 2's list
   of rooms, ten to a page; mode 9, in the room chosen; then mode 3 after its first step, modes 4 to 6
   and 14 to 20, each set up as it is entered, the fight's calls, the lists of names, the entries and
   the tournament (its lobby, the gallery and the draw shown a page at a time), the line to the other
   side lost, the way out of the network game, the timers and the line watched each frame; and the
   server's commands, read from the socket, sent to it, and answered. */
#include "dc.h"
#include "shinobi.h"
#include "font.h"
#include "scr.h"
#include "system.h"
#include "work.h"
#include "key.h"

#define NET_FILE_BUFF	( ( Uint8 * )RAM_ADRS( 0x0C510000 ) )	/* where a file from the server is kept */

extern Sint8 net_my_side ;	/* in a network game, the side that is this console's */
extern void *memset( void *s, int c, unsigned long n ) ;
extern void *memcpy( void *s1, const void *s2, unsigned long n ) ;
extern unsigned long strlen( const char *s ) ;
extern char *strcpy( char *s1, const char *s2 ) ;
extern char *strncpy( char *s1, const char *s2, unsigned long n ) ;
extern int strncmp( const char *s1, const char *s2, unsigned long n ) ;
extern char *strstr( const char *s1, const char *s2 ) ;
extern int sprintf( char *s, const char *fmt, ... ) ;
extern void sdStreamStopN( void ) ;
extern void back_color_set( int no ) ;	/* the background colour, by number */
extern void sdStrVolumeSetN( Uint8 vol ) ;	/* the song's volume */
extern int ppp_close( void ) ;
extern Sint32 modem_finish( void ) ;
extern int sock_close( int s ) ;	/* the socket closed */
extern void net_other_set( void *data ) ;
extern void net_rule_set( void *data ) ;
extern void net_game_max_set( void ) ;

/* the network library's sockets */
typedef struct fd_set {
	Uint32	fds_bits[8];
} fd_set;

struct timeval {
	long	tv_sec;
	long	tv_usec;
};

extern void bzero( void *s, int n ) ;
extern int select( int n, fd_set *rd, fd_set *wr, fd_set *ex, struct timeval *tm ) ;
extern int sock_read( int s, void *buf, int n ) ;
extern int sock_write( int s, void *buf, int n ) ;

/* the network game's other modules */
extern void net_char_load( Uint8 no ) ;
extern void net_gauge_set( Uint8 steps ) ;
extern void net_gauge_step( void ) ;
extern void net_gauge_full( void ) ;
extern void nwSetEff_CapcomInfomation( void ) ;
extern void nwSetEff_RankUpDown( int a ) ;
extern void tk_dcon_junle_sel( void ) ;
extern void tk_dcon_in_junle( void ) ;
extern void net_rooms_end( void ) ;
extern void net_vs_room_obj( void ) ;
extern void net_room_help_set( void ) ;
extern void net_reg_sel_init( void ) ;
extern void search_move( void ) ;
extern Sint32 message_move( void ) ;
extern void net_search_set( int mode, Sint8 *p ) ;
extern void tk_disp_dialog5( Sint8 *p ) ;
extern void vs_char_set( void ) ;
extern void Set_DispPrivateStatus( void ) ;
extern void tk_tournament_entrance( void ) ;
extern void tk_tournament_lobby( void ) ;
extern void tk_tournament_gallery( void ) ;
extern void set_tournament( void ) ;
extern void net_entry_time_set( void ) ;
extern Sint32 nwSetMenu_Invitation( NET_FILE *file ) ;
extern Sint32 net_file_sum_ck( Uint8 *data ) ;
extern void dummy_fade_in( Uint32 col, int a, int time ) ;
extern void dummy_fade_out( Uint32 col, int a, int time ) ;
extern Sint8 net_sel_move( void *p, Uint8 a, int b ) ;
extern Sint8 net_sel_move2( Sint8 *p, int a, int b ) ;
extern void net_sel_move_shut( Sint8 *p, int a, int b, Sint8 *tbl ) ;
extern void tk_bg_set( void ) ;
extern Sint16 tk_sw_OK_ck( void ) ;
extern Sint16 net_cancel_ck( void ) ;
extern Sint16 net_trg_ck( int key ) ;
extern void net_wk_kill( void ) ;
extern void net_bgm_fade_out( int a, int b ) ;
extern void net_bgm_fade_out2( int a, int b ) ;
extern void Sound_Heart_SYSTEM( int a, int b ) ;
extern void kbd_exit( void ) ;
extern Sint32 kb_other_key( void ) ;
extern void kb_open( int a, int b, char *str, int c, int d ) ;
extern Sint32 kb_main( void ) ;
extern Sint32 net_str_ck( char *str ) ;
extern void net_user_clear( void ) ;
extern Sint32 nwSetChar_RulesAndRegulation( NET_FILE *file ) ;
extern void net_chat_say( char *a, char *b, char *c, Uint8 d, Uint8 e, Uint8 f, Uint8 g ) ;
extern void chat_msg_clean( void ) ;
extern void net_chat_disp( void ) ;
extern void net_tex_init( void ) ;
extern void net_page_make( void ) ;
extern void net_page_turn( void ) ;
extern void net_my_set( void *data ) ;
extern void net_rule_init( void *data ) ;
extern void patch_mem_set( void ) ;

extern const char net_version[] ;	/* the game's version */
extern const char *sys_version ;	/* the game's version (system.c) */
static Uint8 unk_8C1C0ABC = 0 ;
static Uint8 unk_8C1C0ABD[3] = { 0, 0, 0 } ;	/* unused */
static Sint8 unk_8C1C0AC0 = 1 ;
static Uint8 unk_8C1C0AC1[3] = { 0, 0, 0 } ;	/* unused */
static const char *net_version_p = net_version ;	/* the game's version, as 0x6820 sends it */
static Sint8 net_menu_shut[10] = { 0, 0, 0, 0, 0, 0, 0, -1, 0, 0 } ;	/* the menu's five choices, open (0) or shut (-1); then again, the third shut */
static NET_PKT net_pkt ;	/* the command to send */
static NET_HDR net_hdr ;	/* the command read: its header */
static Uint8 net_cmd_buf[768] ;	/* and what follows it */
static fd_set net_fds ;
static struct timeval net_tv ;
static Uint8 net_back_routine_0, net_back_routine_1, net_back_routine_2, net_back_routine_3 ;	/* the steps to go back to */
static AvepppStatus net_ppp_stat ;
static Sint8 net_tour_bgm ;
static Uint8 unk_8C2674E1[3] ;	/* unused */
static char net_refuse_list_2[30][32] ;
static char net_refuse_list_1[30][32] ;
static Uint8 unk_8C267C64 ;	/* unused */
static Uint8 net_draw_req_page ;	/* the draw's page asked for */
static Uint8 net_lost_why ;	/* why the line was lost */
static Uint16 net_blk_rest ;
static Uint16 net_blk_size ;
static Uint8 net_menu_return ;
static Sint8 net_list_kind ;
static Sint8 net_list_cnt ;
static Sint8 net_list_got ;
static Sint16 net_list_sec ;
static Uint8 unk_8C267C72 ;	/* unused */
static Uint8 net_list_frames ;
static Uint8 net_exit_menu_step ;
static Sint8 net_exit_menu_sel ;
static Sint16 net_exit_menu_timer ;
static Uint32 net_cmd_left ;	/* the bytes of the command still to read */
static char net_code_buf[128] ;	/* a string coded */
static NET_LINE net_text_line[50] ;	/* the text's lines */
static NET_LINE *net_line_p ;	/* the line read or drawn */
static NET_LINE *net_line_prev ;	/* the line before it */
static Float net_text_x ;	/* where the text is drawn */
static Float net_text_y ;	/* where the text is drawn */
static Float net_text_z ;	/* where the text is drawn */
static Float net_text_x0 ;	/* where it starts */
static Float net_text_y0 ;	/* where it starts */
static int net_text_col ;	/* the colour, from 1 */
static int net_text_size ;	/* the size */
static char *net_text_p ;	/* the text read */
static Uint8 net_text_end ;	/* 1 the text is done, 2 a tag is not closed */
static Uint8 net_tag_no ;	/* the tag read */
static Uint16 net_line_len ;	/* the line's letters */
static Uint8 net_line_align ;	/* the line's place: 5 centre, 6 left, 7 right */
static char net_line_buf[768] ;	/* the line drawn */
static char net_tag_buf[30] ;	/* the tag read */
static Uint32 net_line_tags ;	/* the line's tags */
static Float net_line_indent ;	/* the letters before the line */
static int net_line_no ;
static char unk_8C2682AC[768] ;	/* unused */
extern Uint8 net_kbd_open ;
extern Sint8 net_outside_flag ;	/* an outside line is dialled first */
extern char net_outside_no[] ;	/* its number */
extern Sint8 net_dial_type ;	/* the dial type: 0 tone, 1 pulse */
extern Uint8 net_line_up ;	/* the line is open */
extern Uint8 net_routine_0 ;	/* the connection's step */
extern Uint8 net_routine_1 ;
extern Uint8 net_routine_2 ;
extern Uint8 net_routine_3 ;
extern Uint8 net_routine_4 ;
extern Uint8 net_routine_5 ;
extern Uint8 net_redial_step ;
extern Uint8 net_close_ck_step ;
extern Uint8 net_line_close_step ;	/* the line's closing step */
extern Sint8 net_conn_stat ;	/* how the connection went: below 0 why it failed */
extern Uint8 net_login_kind ;
extern Sint16 net_timer ;
extern Sint16 net_dial_left ;
extern Sint16 net_timer2 ;
extern Uint8 net_exit_flag ;	/* set while the network game closes: no reset */
extern char net_dial_no[] ;	/* the number dialled */
extern Sint8 net_cursor ;	/* the room under the cursor */
extern Sint8 net_panel_sel ;
extern Uint8 net_sel_done ;
extern Uint8 unk_8C26A40D ;
extern Uint16 net_total_games ;
extern Uint16 net_total_win ;
extern Uint16 net_total_lose ;
extern Uint16 net_total_draw ;
extern Uint8 net_my_rank_old ;
extern Sint8 net_call_ok ;
extern Uint8 net_entry_ans ;
extern Uint8 net_entry_state ;	/* the entry's state */
extern Uint8 net_tour_entered ;
extern Uint8 net_draw_made ;
extern Uint8 net_draw_on ;
extern Uint16 net_gallery_no ;
extern Sint16 net_sec_left ;	/* the seconds left */
extern Sint8 net_sec_frames ;
extern char net_lobby_mes[128] ;
extern char net_tour_text[128] ;
extern char net_entry_text[128] ;
extern char net_draw_buf[128] ;
extern Uint8 net_entry_now ;
extern Uint8 net_entry_cnt ;	/* the entries */
extern Uint8 net_draw_block ;
extern Uint8 net_draw_round ;
extern Uint8 net_draw_place_cnt ;
extern Sint8 net_entry_last_page ;
extern Sint8 net_entry_page ;
extern Uint8 net_entry_req_no ;
extern Uint8 net_entry_got ;
extern NET_ENTRY net_my_entry ;	/* our own entry */
extern NET_ENTRY net_entry_list[10] ;
extern NET_ENTRY net_tour_entry[16][8] ;
extern NET_ENTRY net_draw_round_2[2][8] ;
extern NET_ENTRY net_draw_round_3[1][8] ;
extern NET_ENTRY net_tour_top[2] ;
extern NET_ENTRY *net_draw_page_p ;	/* the draw's page shown */
extern int net_sock ;	/* the socket to the game's server */
extern NET_USER net_user_wk ;	/* the player's details */
extern char net_my_id[8] ;
extern char net_my_handle[18] ;
extern char net_fight_time[] ;
extern char net_my_data[] ;
extern Uint16 net_game_cnt ;	/* the games played */
extern Uint16 net_win_cnt ;	/* won, lost and drawn */
extern Uint16 net_lose_cnt ;	/* won, lost and drawn */
extern Uint16 net_draw_cnt ;	/* won, lost and drawn */
extern Uint32 net_my_money ;
extern Uint8 net_my_rank ;
extern Uint32 net_my_place ;
extern Uint32 net_ranked_cnt ;
extern Uint16 net_my_win ;
extern Uint16 net_my_lose ;
extern Uint16 net_my_draw ;
extern Uint16 net_my_void ;
extern Uint16 net_my_games ;
extern Uint32 net_my_pts ;
extern Uint32 unk_8C26C0B4 ;
extern char net_riv_id[] ;	/* the rival's name */
extern char net_riv_handle[] ;
extern char net_riv_mes[128] ;
extern Uint16 net_riv_rank ;
extern Uint16 net_riv_win ;
extern Uint16 net_riv_lose ;
extern Uint16 net_riv_draw ;
extern Uint16 net_riv_void ;
extern char net_riv_data[] ;
extern char net_caller_id[8] ;
extern char net_caller_handle[18] ;
extern char net_caller_mes[128] ;
extern Uint8 net_caller_col1 ;
extern Uint8 net_caller_col2 ;
extern Uint8 net_caller_col3 ;
extern Uint8 net_caller_col0 ;
extern char net_kbd_text[128] ;
extern Sint16 net_help_no ;	/* the help shown */
extern Uint8 net_srv_mes_flag ;
extern char net_srv_title[18] ;
extern char net_srv_mes[128] ;
extern Uint16 net_room_people[10] ;
extern Uint16 net_lobby_people[10] ;	/* [0] the people in the tournament's lobby */
extern Sint8 net_srv_ans ;
extern char net_target_id[8] ;
extern char net_my_mes[128] ;
extern Uint8 net_srv_exit ;
extern Sint8 net_end_code ;
extern NET_ROOM net_room_list[10] ;
extern Sint8 net_room_last_page ;	/* the last page */
extern Sint8 net_room_page ;	/* the page shown */
extern Sint8 net_room_first ;	/* the first room shown */
extern Sint8 net_room_known ;	/* the rooms known on the page */
extern Sint8 net_keep_no ;
extern Sint8 net_room_sel ;	/* the room chosen, on the page */
extern Sint16 net_room_cnt ;	/* the rooms */
extern char net_rules[250] ;
extern Sint32 unk_8C26CA3C ;
extern Sint8 net_menu3_state ;
extern Uint8 net_menu3_ok ;
extern Sint16 net_menu3_ans ;
extern Uint8 net_frames_flag ;
extern Sint32 net_frames_on ;
extern Sint16 net_alive_timer ;
extern Uint16 net_cmd_seen ;
extern Sint32 net_idle_timer ;
extern Sint16 net_srv_end ;
extern Sint32 net_call ;	/* a fight's call: 1 made, 2 answered */
extern Sint8 net_call_step ;	/* its step */
extern Sint8 net_call_step2 ;
extern Uint8 unk_8C26D24E ;
extern Uint8 unk_8C26D24F ;
extern Sint8 net_win_ans ;
extern Sint8 net_call_ans ;
extern Sint16 net_call_wait ;
extern Sint16 net_call_timer ;
extern Uint8 net_win_shut ;
extern Uint8 net_win_keys_on ;
extern Uint8 net_win_decided ;
extern Sint8 net_list_step ;
extern Uint8 unk_8C26D2E3 ;
extern Uint8 unk_8C26D2E4 ;
extern NET_LISTS net_lists ;
extern NET_BUF *net_buf ;	/* the lists' buffer */
extern Sint8 net_stop_sel ;
extern Uint8 net_choice_done ;
extern Sint8 net_page_sel[3] ;
extern Uint16 net_req_cnt ;
extern Uint8 net_news_err ;
extern char net_news_title[64] ;	/* the news's title */
extern char net_news_text[768] ;	/* the server's news */
extern Sint16 net_news_sec ;	/* the seconds the news is shown */
extern Sint8 net_news_frames ;	/* the frames of a second */
extern char net_handle_buf[18] ;
extern char net_entry_id[3][8] ;	/* the entries' names, from the memory card */
extern char net_entry_handle[3][18] ;
extern Uint8 net_entry_id_cnt ;
extern Uint8 net_entry_used ;	/* the entry used */
extern Uint8 net_news_kinds ;	/* the news kept */
extern Uint8 net_news_kind_no ;
extern Uint8 unk_8C26D704 ;
extern char net_news_kind_name[4][64] ;
extern char net_news_kind_mes[4][768] ;
extern Uint8 *net_file_p ;	/* the file's bytes, as they are checked or sent */
extern Uint8 net_file_cnt ;
extern char net_file_line[3][768] ;
extern char net_file_name[3][128] ;
extern Uint16 net_file_blocks ;	/* the file's whole blocks */
extern Uint32 net_file_size ;	/* the file's size */
extern Uint32 net_file_sum ;	/* its sum */
extern Uint16 net_file_sent ;	/* the blocks sent */
extern Uint8 net_echo_b1 ;
extern Uint8 net_echo_b2 ;
extern Uint16 net_echo_w ;
extern char net_echo_str[128] ;
extern Uint8 net_rank_cnt ;
extern Uint8 net_rank_no ;
extern char net_rank_name[10][64] ;
extern Uint16 net_rank_players ;
extern char net_rank_page[5][768] ;
extern Uint16 net_rank_req_page ;	/* the page asked for */
extern Uint16 net_rank_last_page ;	/* the last page */
extern Uint32 net_rank_my_place ;
extern Uint32 net_rank_ranked ;
extern Uint8 net_rec_rank ;
extern Uint16 net_rec_win ;
extern Uint16 net_rec_lose ;
extern Uint16 net_rec_draw ;
extern Uint16 net_rec_void ;
extern Uint16 net_rec_games ;
extern Uint32 net_rec_pts ;
extern Uint32 unk_8C2700D8 ;
extern Uint8 net_news_got ;	/* the news taken */
extern char net_srv_lines[2][64] ;
extern char net_list_title[768] ;
extern Uint8 net_list_pages ;
extern Uint8 net_news_cnt ;	/* the news listed */
extern Uint8 net_news_no[5] ;	/* their numbers */
extern char net_news_titles[5][128] ;
extern char net_news_texts[5][768] ;
extern Uint8 net_topic_cnt ;	/* the server's topics, taken so far */
extern char net_topic_ver[8] ;
extern char net_topic_seen[8] ;
extern char net_topic_title[10][128] ;
extern char net_topic_text[10][768] ;
extern Uint8 net_topic_new ;
extern char net_ans_str[] ;
extern Uint8 net_call_kind ;
extern Uint8 net_disp_set ;
extern Uint8 net_card_busy ;
extern Sint16 unk_8C273BFE ;
extern Sint16 unk_8C273C00 ;
extern Sint16 net_kbd_on ;
extern char net_ver_buf[] ;	/* a version: ours, then the server's */
extern Uint8 net_mes_decided ;

void lobby_act_00_00( void ) ;
void lobby_act_00_01( void ) ;
void lobby_act_00_02( void ) ;
void lobby_act_00_03( void ) ;
void lobby_act_00_04( void ) ;
void lobby_act_00_05( void ) ;
void lobby_act_00_06( void ) ;
void lobby_act_00_07( void ) ;
void lobby_act_00_08( void ) ;
void lobby_act_00_09( void ) ;
void lobby_act_00_10( void ) ;
void net_set_0( void ) ;
void lobby_act_21_01( void ) ;
void lobby_act_21_02( void ) ;
void lobby_act_21_03( void ) ;
void lobby_act_22_00( void ) ;
void lobby_act_22_01( void ) ;
void lobby_act_23_00( void ) ;
void lobby_act_23_01( void ) ;
void lobby_act_23_02( void ) ;
void net_set_9( void ) ;
void lobby_act_24_01( void ) ;
void lobby_act_24_02( void ) ;
void lobby_act_25_00( void ) ;
void lobby_act_25_01( void ) ;
void lobby_act_25_02( void ) ;
void lobby_act_25_03( void ) ;
void lobby_act_26_00( void ) ;
void lobby_act_26_01( void ) ;
void lobby_act_26_02( void ) ;
void lobby_act_26_03( void ) ;
void lobby_act_27_00( void ) ;
void lobby_act_27_01( void ) ;
void lobby_act_27_02( void ) ;
void lobby_act_28_00( void ) ;
void lobby_act_28_01( void ) ;
void lobby_act_28_02( void ) ;
void lobby_act_28_03( void ) ;
void lobby_act_13_00( void ) ;
void lobby_act_13_01( void ) ;
void net_menu_2( void ) ;
void lobby_act_13_03( void ) ;
void lobby_act_13_04( void ) ;
void net_menu_5( void ) ;
void lobby_act_01_00( void ) ;
void lobby_act_01_01( void ) ;
void lobby_act_01_02( void ) ;
void lobby_act_01_03( void ) ;
void lobby_act_01_04( void ) ;
void lobby_act_01_05( void ) ;
void lobby_act_01_06( void ) ;
void net_room_7( void ) ;
void lobby_act_02_01( void ) ;
void lobby_act_02_02( void ) ;
void lobby_act_02_03( void ) ;
void lobby_act_02_04( void ) ;
void lobby_act_02_05( void ) ;
void lobby_act_02_06( void ) ;
void lobby_act_11_00( void ) ;
void net_list_7( void ) ;
void lobby_act_11_02( void ) ;
void lobby_act_11_03( void ) ;
void lobby_act_11_04( void ) ;
void lobby_act_11_05( void ) ;
void lobby_act_11_06( void ) ;
void lobby_act_03_00( void ) ;
void lobby_act_03_01( void ) ;
void lobby_act_03_02( void ) ;
void lobby_act_04_00( void ) ;
void lobby_act_04_01( void ) ;
void lobby_act_04_02( void ) ;
void lobby_act_04_03( void ) ;
void lobby_act_04_04( void ) ;
void lobby_act_04_05( void ) ;
void lobby_act_05_00( void ) ;
void lobby_act_05_01( void ) ;
void lobby_act_05_02( void ) ;
void lobby_act_05_03( void ) ;
void net_mode_16_set( void ) ;
void lobby_act_16( void ) ;
void net_match_20( void ) ;
void lobby_act_16_01( void ) ;
void lobby_act_16_02( void ) ;
void lobby_act_16_03( void ) ;
Sint32 net_call_ck( void ) ;
void net_match_24( void ) ;
void lobby_act_10_01( void ) ;
void net_match_26( void ) ;
void lobby_act_10_03( void ) ;
void net_match_27( void ) ;
void lobby_act_10x_01( void ) ;
void lobby_act_10x_02( void ) ;
void lobby_act_10x_03( void ) ;
void lobby_act_10x_04( void ) ;
void lobby_act_10x_05( void ) ;
void lobby_act_10x_06( void ) ;
void lobby_act_10xx_00( void ) ;
void net_match_35( void ) ;
Sint32 net_name_list_ck( char list[][32], char *name ) ;
Sint32 net_name_list_add( char list[][32], char *name ) ;
void lobby_act_08_00( void ) ;
void lobby_act_08_01( void ) ;
void lobby_act_08_02( void ) ;
void net_line_close_set( void ) ;
Sint32 net_line_close_ck( void ) ;
void net_mode_9_2_set( Uint8 a ) ;
void net_match_40( void ) ;
void net_mode_14_set( void ) ;
void lobby_act_14_00( void ) ;
void lobby_act_14_01( void ) ;
void net_match_43( void ) ;
void lobby_act_14_03( void ) ;
void net_mode_15_set( void ) ;
void lobby_act_15( void ) ;
void lobby_act_17_00( void ) ;
void net_match_47( void ) ;
void lobby_act_17_02( void ) ;
void lobby_act_17_03( void ) ;
void lobby_act_17_04( void ) ;
void To_TournamentExit( void ) ;
void lobby_act_17_05( void ) ;
void lobby_act_17_06( void ) ;
void lobby_act_17_07( void ) ;
void lobby_act_17_08( void ) ;
void To_TournamentFailure( void ) ;
void lobby_act_17_09( void ) ;
void To_TournamentClose( void ) ;
void lobby_act_17_10( void ) ;
void DispTourLobbyString( void ) ;
void lobby_act_18_00( void ) ;
void lobby_act_18_01( void ) ;
void net_match_59( void ) ;
void lobby_act_18_03( void ) ;
void lobby_act_18_04( void ) ;
void To_TournamentStart( void ) ;
void lobby_act_18_05( void ) ;
void net_match_63( void ) ;
void To_tournament_reentry( Uint8 mode ) ;
void net_lobby_people_disp( void ) ;
void DispGalleryString( void ) ;
void net_mode_20_set( void ) ;
void Ck_key_gallery( void ) ;
void Ck_key_tour_schedule( void ) ;
void Ck_key_tour_chat( void ) ;
void Set_DispEntryPtr( void ) ;
void Tournament_page_sub( void ) ;
Uint16 net_draw_block_page( Uint8 kind, Uint8 no ) ;
Uint8 net_draw_kinds( void ) ;
Sint8 net_draw_pages( Uint8 kind ) ;
Sint8 net_draw_places( Uint8 kind ) ;
void net_call_main( void ) ;
void net_line_lost_set( Uint8 mes ) ;
void Set_ErrorDialog( Sint8 mes ) ;
void task_bar_sub_return_game( void ) ;
Sint32 Task_bar_ck( void ) ;
void edit_chat_msg( void ) ;
void send_publicity_data( void ) ;
Sint32 net_ans_get( void ) ;
void net_ans_str_get( void ) ;
Sint32 net_cmd_ck( Uint16 *cmd ) ;
void recv_three_data( Uint16 *cmd ) ;
void net_cmd_other( Uint16 *cmd ) ;
void Scrap_RecvData( void ) ;
void net_send_6001( void ) ;
void net_send_6002( void ) ;
void net_recv_6003( void ) ;
void net_recv_6004( void ) ;
void net_send_6101( void ) ;
void Acc_WarningMessage( void ) ;
void net_send_6103( void ) ;
void net_send_6110( void ) ;
void net_recv_6111( void ) ;
void net_recv_6112( void ) ;
void net_send_6112( void ) ;
void net_send_6113( void ) ;
void net_send_6114( void ) ;
void net_send_6115( void ) ;
void net_send_6116( Uint8 no ) ;
void net_send_6117( void ) ;
void net_send_6120( void ) ;
void net_send_6121( void ) ;
void net_send_6122( Uint16 size ) ;
void net_send_6123( void ) ;
void net_send_6124( void ) ;
void net_send_613a( void ) ;
void net_send_6131( void ) ;
void net_send_6132( void ) ;
void net_send_6133( void ) ;
void net_send_6134( void ) ;
void net_send_6135( void ) ;
void net_send_6136( void ) ;
void net_send_6137( void ) ;
void net_send_6138( void ) ;
void net_send_6139( void ) ;
void net_recv_6142( void ) ;
void net_recv_6144( void ) ;
void net_recv_6145( void ) ;
void net_send_6141( void ) ;
void net_send_6142( void ) ;
void net_send_6143( void ) ;
void net_send_6144( Sint8 no ) ;
void net_send_6145( Sint8 no ) ;
void net_send_6148( void ) ;
Sint32 net_page_place( Uint8 n, Uint16 no ) ;
void net_recv_6205( void ) ;
void net_recv_6307( void ) ;
Sint32 net_recv_6209( void ) ;
void net_send_6205( Sint16 no ) ;
void Send_Req_PlazaEntry( Sint16 no ) ;
void net_send_6208( void ) ;
void net_send_6209( void ) ;
void net_recv_6303( void ) ;
void net_send_6303( Sint16 no ) ;
void net_send_6305( Sint16 no ) ;
void net_send_6306( void ) ;
void net_recv_6401( void ) ;
void Acc_RoomTitle( void ) ;
void net_recv_6403( void ) ;
void Acc_RoomStatus( void ) ;
void net_recv_640c( void ) ;
void net_send_6401( void ) ;
void net_send_6402( Sint16 no ) ;
void net_send_6403( Sint16 no ) ;
void net_send_6404( Sint16 no ) ;
void net_send_6406( Sint16 no ) ;
void net_send_6408( void ) ;
void net_recv_6505( void ) ;
void net_recv_6506( void ) ;
void net_send_6501( void ) ;
void net_send_6504_on( void ) ;
void net_send_6504_off( void ) ;
void net_send_6506( void ) ;
void Acc_ChatMessage( void ) ;
Sint32 Acc_UserSite( void ) ;
void net_recv_6706( void ) ;
void net_recv_6708( void ) ;
Sint32 net_recv_6707( void ) ;
void net_send_6701( void ) ;
void net_send_6703( void ) ;
void net_send_6706( Sint8 no ) ;
void Send_CallRequest( Sint8 no ) ;
void net_send_6708( Sint8 no ) ;
void net_recv_6902( void ) ;
void Acc_VsPlayerInfomation( void ) ;
void net_recv_6904( void ) ;
void net_recv_6905( void ) ;
void net_recv_6906( void ) ;
void net_send_6902( Sint8 no ) ;
void net_send_6903( void ) ;
void net_send_6904( void ) ;
void net_send_6905( void ) ;
void net_send_6906( void ) ;
void net_recv_6801( void ) ;
void net_recv_6802( void ) ;
void net_send_6801( void ) ;
void net_send_6802( Uint8 no ) ;
void net_recv_6841( void ) ;
void net_recv_6842( void ) ;
void net_recv_6843( void ) ;
void net_recv_6845( void ) ;
void net_send_6841( void ) ;
void Send_Req_DownLoadData( Uint8 no ) ;
void Send_DownLoadPing( void ) ;
void Acc_PatchInfomation( void ) ;
void Acc_PatchHeader( void ) ;
void Acc_PatchData( void ) ;
void Acc_PatchPing( void ) ;
void net_send_6861( void ) ;
void Send_PatchPing( void ) ;
void Acc_TopRankingTag( void ) ;
void Acc_TopRankingSuu( void ) ;
void Acc_TopRanking( void ) ;
void Send_Req_TopRankingTag( void ) ;
void Send_Req_TopRankingSuu( Uint8 no ) ;
void Send_Req_TopRanking( Uint8 no, Uint16 page, Uint16 n ) ;
void Acc_InvitationTag( void ) ;
void Acc_InvitationText( void ) ;
void Acc_Ans_InvitationAgree( void ) ;
void net_recv_6813( void ) ;
void Send_Req_InvitationTag( void ) ;
void Send_Req_InvitationText( Uint8 no ) ;
void Send_Req_InvitationAgree( Uint8 no ) ;
void net_send_6813( Uint8 no ) ;
void net_recv_6820( void ) ;
void net_recv_6821( Uint8 no ) ;
void net_recv_6822( void ) ;
void net_recv_6823( void ) ;
void net_send_6820( void ) ;
void net_send_6823( void ) ;
void net_recv_6830( void ) ;
void net_recv_6831( void ) ;
void net_recv_6832( void ) ;
void net_recv_6833( void ) ;
void net_recv_6834( void ) ;
void net_recv_6835( void ) ;
void net_recv_6836( void ) ;
void net_send_6830( void ) ;
void net_send_6831( Sint8 no ) ;
void net_send_6832( Sint8 no ) ;
void net_send_6833( Sint8 no ) ;
void net_send_6835( Sint8 no ) ;
void net_send_7001( void ) ;
void net_send_7002( void ) ;
void Send_Req_FightTournament( void ) ;
void Send_Req_TrEndSignal( void ) ;
void Send_BattleResultTournament( void ) ;
void Send_Req_TournamentStatus( void ) ;
void Send_Req_TrEntryJoin( void ) ;
void Send_Req_TrEntryList( Uint8 no ) ;
void net_send_700a( void ) ;
void net_send_700c( void ) ;
void net_send_700d( void ) ;
void net_send_700e( void ) ;
void net_send_700f( Uint8 no ) ;
void net_send_7010( void ) ;
Sint32 net_recv_7001_ans( void ) ;
Sint32 net_recv_7001( void ) ;
void net_recv_7002( void ) ;
Sint32 net_recv_7003( void ) ;
Sint32 net_recv_7005( void ) ;
void net_recv_7006( void ) ;
void net_recv_7007( void ) ;
void net_recv_7008( Sint32 no ) ;
void net_recv_700a( void ) ;
void net_recv_700c( void ) ;
void net_recv_700d( void ) ;
void net_recv_700e( void ) ;
void net_recv_700f( void ) ;
void net_recv_7010( void ) ;
void net_recv_7011( void ) ;
void net_recv_7013( Sint32 no ) ;
void net_scr_reset( Uint8 flag ) ;

/* the lobby's state cleared before the log-in */
void lobby_act_00_00( void )
{
	net_routine_2 ++ ;
	memset( net_entry_id, 0, 24 ) ;
	memset( net_entry_handle, 0, 54 ) ;
	memset( net_news_text, 0, 768 ) ;
	net_srv_mes_flag = 0 ;
	net_list_pages = 0 ;
	memset( net_srv_lines, 0, 128 ) ;
	memset( net_list_title, 0, 768 ) ;
	memset( net_topic_ver, 0, 8 ) ;
	net_card_busy = 0 ;
	net_frames_on = 0 ;
	net_frames_flag = 1 ;
	net_idle_timer = 54000 ;
	net_menu_return = net_page_sel[0] = net_page_sel[1] = net_page_sel[2] = 0 ;
	net_call = 0 ;
	net_srv_exit = 0 ;
	memset( net_rules, 0, 250 ) ;
	memset( net_riv_handle, 0, 18 ) ;
	memset( net_riv_mes, 0, 128 ) ;
	memset( net_caller_handle, 0, 18 ) ;
	memset( net_kbd_text, 0, 128 ) ;
	memset( net_caller_mes, 0, 128 ) ;
	net_menu3_ans = net_menu3_state = 0 ;
	net_menu3_ok = 1 ;
	net_call_ok = 1 ;
	if( net_login_kind != 3 ){
		net_total_win = net_total_lose = net_total_draw = net_total_games = 0 ;
	}
	net_entry_ans = 128 ;
	net_draw_on = 0 ;
	net_entry_now = 0 ;
	net_entry_cnt = 0 ;
	net_sec_left = 0 ;
	net_sec_frames = 60 ;
	memset( net_lobby_mes, 0, 128 ) ;
	net_req_cnt = 0 ;
	memset( net_room_people, 0, 20 ) ;
	memset( net_lobby_people, 0, 20 ) ;
	net_list_frames = 30 ;
	net_list_step = 0 ;
	unk_8C26D2E3 = 0 ;
	unk_8C26D2E4 = 0 ;
	net_list_got = 0 ;
	net_tex_init() ;
	net_win_shut = 0 ;
	net_win_keys_on = 0 ;
	net_win_decided = 0 ;
	net_call_timer = 0 ;
	net_win_ans = 0 ;
	net_call_ans = 0 ;
	net_call_step = 0 ;
	net_call_step2 = 0 ;
	unk_8C26D24E = 0 ;
	unk_8C26D24F = 0 ;
}

/* the log-in: the server's reply, then its news shown until the time is up and A is pressed */
void lobby_act_00_01( void )
{
	Uint16 cmd ;

	switch( net_routine_3 ){
	case 0 :
		net_routine_3 ++ ;
		break ;
	case 1 :
		if( net_cmd_ck( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_LOGIN :
			net_send_6101() ;
			break ;
		case NC_LOGIN_NEWS :
			Acc_WarningMessage() ;
			if( net_news_text[0] == 0 ){
				net_routine_3 = 5 ;
			} else {
				net_routine_3 ++ ;
				net_news_frames = 60 ;
				net_w.timer[0] = 12 ;
				net_mes_answer( 24 ) ;
			}
			break ;
		case NC_LOGIN_KIND :
			net_routine_3 = 5 ;
			break ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
		break ;
	case 2 :
		Scrap_RecvData() ;
		net_w.timer[0] -- ;
		if( net_w.timer[0] < 0 ){
			net_routine_3 ++ ;
			if( net_news_err == 0 ){
				net_w.timer[0] = 312 ;
				nwSetEff_FreeDialog( 20, net_news_text ) ;
			} else {
				net_line_lost_set( 3 ) ;
			}
		}
		break ;
	case 3 :
		Scrap_RecvData() ;
		if( net_news_sec ){
			net_news_frames -- ;
			if( net_news_frames <= 0 ){
				net_news_frames = 60 ;
				net_news_sec -- ;
				if( net_news_sec < 0 ) net_news_sec = 0 ;
			}
		} else {
			if( net_trg_ck( 0x1010 ) ){
				net_routine_3 ++ ;
				net_send_6103() ;
			}
			font_col_set( FONT_YELLOW ) ;
			font_zoom_set( 1.0f, 1.0f ) ;
			font_print( 188.0f, 372.0f, 2.0f, "Ａボタンを押して下さい" ) ;
		}
		break ;
	case 4 :
		if( net_cmd_ck( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_LOGIN_KIND :
			net_routine_3 = 5 ;
			break ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
		break ;
	case 5 :
		net_routine_2 ++ ;
		net_routine_3 = 0 ;
		break ;
	}
}

/* the files the server sends: taken block by block, saved when they are new, then the next step
   by the connection's kind */
void lobby_act_00_02( void )
{
	Uint16 cmd ;

	switch( net_routine_3 ){
	case 0 :
		net_routine_3 ++ ;
		net_topic_new = 0 ;
		net_send_6820() ;
		break ;
	case 1 :
		if( net_cmd_ck( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_TOPIC_VER :
			net_topic_cnt = 0 ;
			if( net_ans_get() == 0 ){
				net_recv_6820() ;
				break ;
			}
			net_routine_3 = 7 ;
			break ;
		case NC_TOPIC :
			net_recv_6821( net_topic_cnt ) ;
			net_topic_cnt ++ ;
			break ;
		case NC_TOPIC_END :
			net_recv_6822() ;
			if( net_login_kind == 3 || strncmp( net_topic_ver, net_topic_seen, 4 ) == 0 ){
				net_routine_3 = 7 ;
			} else {
				net_routine_3 ++ ;
				net_topic_new = 1 ;
			}
			break ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
		break ;
	case 2 :
		net_routine_3 ++ ;
		net_wk_kill() ;
		memset( &net_menu_wk, 0, sizeof( net_menu_wk ) ) ;
		net_menu_wk.mode = 1 ;
		help_main( &net_menu_wk ) ;
		break ;
	case 3 :
		Scrap_RecvData() ;
		switch( help_main( &net_menu_wk ) ){
		case 0 :
			net_routine_3 ++ ;
			net_send_6823() ;
			break ;
		case 1 :
			net_line_lost_set( 0 ) ;
			break ;
		case -1 :
			break ;
		}
		break ;
	case 4 :
		if( net_cmd_ck( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_TOPIC_SEEN :
			net_recv_6823() ;
			net_routine_3 ++ ;
			net_w.timer[0] = 20 ;
			fade_set( 0xff000000, 20, 1 ) ;
			break ;
		default :
			net_cmd_other( &cmd ) ;
		}
		break ;
	case 5 :
		Scrap_RecvData() ;
		net_w.timer[0] -- ;
		if( net_w.timer[0] < 0 ){
			net_routine_3 ++ ;
			net_scr_reset( 0 ) ;
			tk_bg_set() ;
			net_w.timer[0] = 212 ;
			nwSetEff_FreeDialog( 20, net_ans_str ) ;
			fade_set( 0xff000000, 20, 0 ) ;
		}
		break ;
	case 6 :
		Scrap_RecvData() ;
		net_w.timer[0] -- ;
		if( net_w.timer[0] < 0 || ( net_w.timer[0] < 120 && net_trg_ck( 0x1010 ) ) ) net_routine_3 ++ ;
		break ;
	case 7 :
		net_routine_3 ++ ;
		break ;
	case 8 :
		Scrap_RecvData() ;
		net_routine_3 ++ ;
		break ;
	case 9 :
		net_send_6110() ;
		switch( net_login_kind ){
		case 0 :
			net_routine_2 = 4 ;
			break ;
		case 1 :
		case 2 :
			net_routine_2 = 3 ;
			break ;
		case 3 :
			net_routine_2 = 7 ;
			break ;
		default :
			return ;
		}
		net_routine_3 = 0 ;
		break ;
	}
}

/* the server's menu of entries, until the lobby is chosen */
void lobby_act_00_03( void )
{
	Uint16 cmd ;

	switch( net_routine_3 ){
	case 0 :
		net_routine_3 ++ ;
		net_w.timer[0] = 20 ;
		fade_set( 0xff000000, 20, 1 ) ;
		break ;
	case 1 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] < 0 ){
			net_routine_3 ++ ;
			net_wk_kill() ;
			tk_bg_set() ;
			net_w.timer[0] = 32 ;
			tk_disp_dialog( 81 ) ;
			fade_set( 0xff000000, 20, 0 ) ;
		}
		break ;
	case 2 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] < 0 ){
			net_routine_3 ++ ;
			net_gauge_set( 9 ) ;
		}
		break ;
	case 3 :
		if( net_cmd_ck( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_USER_TEL :
			net_send_613a() ;
			net_send_6131() ;
			net_gauge_step() ;
			break ;
		case NC_USER_NAME :
			net_send_6132() ;
			net_gauge_step() ;
			break ;
		case NC_USER_ADDRESS :
			net_send_6133() ;
			net_gauge_step() ;
			break ;
		case NC_USER_TEL2 :
			net_send_6134() ;
			net_gauge_step() ;
			break ;
		case NC_USER_AGE :
			net_send_6135() ;
			net_gauge_step() ;
			break ;
		case NC_USER_MAIL :
			net_send_6136() ;
			net_gauge_step() ;
			break ;
		case NC_USER_WANT :
			net_send_6137() ;
			net_gauge_step() ;
			break ;
		case 0x6138 :
			net_send_6138() ;
			net_gauge_step() ;
			break ;
		case NC_USER_END :
			net_send_6139() ;
			net_gauge_full() ;
			net_routine_2 ++ ;
			net_routine_3 = 0 ;
			break ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
		break ;
	}
}

/* the entry: the server's answer, then the entries read from the memory card */
void lobby_act_00_04( void )
{
	Uint16 cmd ;

	switch( net_routine_3 ){
	case 0 :
		net_routine_3 ++ ;
		net_entry_used = 0 ;
		break ;
	case 1 :
		if( net_cmd_ck( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_ID_LIST :
			net_recv_6111() ;
			net_routine_3 ++ ;
			net_w.timer[0] = 20 ;
			fade_set( 0xff000000, 20, 1 ) ;
			break ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
		break ;
	case 2 :
		Scrap_RecvData() ;
		net_w.timer[0] -- ;
		if( net_w.timer[0] < 0 ){
			net_routine_3 ++ ;
			net_wk_kill() ;
			fade_set( 0xff000000, 20, 0 ) ;
		}
		break ;
	case 3 :
		if( net_login_kind == 1 || net_entry_id_cnt == 0 ){
			net_routine_2 = 5 ;
			net_routine_3 = 0 ;
			return ;
		}
		net_routine_3 ++ ;
		net_wk_kill() ;
		memset( &net_menu_wk, 0, sizeof( net_menu_wk ) ) ;
		nwSetMenu_SelectHandleName( &net_menu_wk ) ;
		break ;
	case 4 :
		Scrap_RecvData() ;
		switch( nwSetMenu_SelectHandleName( &net_menu_wk ) ){
		case 0 :
			net_routine_2 = 7 ;
			net_routine_3 = 0 ;
			net_entry_used = net_menu_wk.sel_no ;
			strncpy( net_my_id, net_entry_id[net_entry_used], 6 ) ;
			strcpy( net_my_handle, net_entry_handle[net_entry_used] ) ;
			break ;
		case 1 :
			net_routine_2 ++ ;
			net_routine_3 = 0 ;
			net_entry_used = net_menu_wk.sel_no ;
			strncpy( net_my_id, net_entry_id[net_entry_used], 6 ) ;
			strcpy( net_my_handle, net_entry_handle[net_entry_used] ) ;
			break ;
		case -1 :
			break ;
		case -2 :
			break ;
		}
		break ;
	case 5 :
		break ;
	}
}

/* the entry chosen on the memory card, its name sent */
void lobby_act_00_05( void )
{
	Scrap_RecvData() ;
	switch( net_routine_3 ){
	case 0 :
		net_routine_3 ++ ;
		net_wk_kill() ;
		memset( &net_menu_wk, 0, sizeof( net_menu_wk ) ) ;
		net_name_sel( &net_menu_wk ) ;
		break ;
	case 1 :
		switch( net_name_sel( &net_menu_wk ) ){
		case 1 :
			net_routine_2 = 6 ;
			net_routine_3 = 0 ;
			switch( net_login_kind ){
			case 0 :
			case 2 :
				if( net_entry_id[net_entry_used][0] ) strncpy( net_my_id, net_entry_id[net_entry_used], 6 ) ;
				else strncpy( net_my_id, "******", 6 ) ;
				break ;
			case 1 :
				strncpy( net_my_id, "******", 6 ) ;
				break ;
			default :
				return ;
			}
			strcpy( net_my_handle, net_handle_buf ) ;
			net_send_6112() ;
			break ;
		case -1 :
			return ;
		case 0 :
		case -2 :
			net_routine_2 = 4 ;
			net_routine_3 = 3 ;
			break ;
		}
		break ;
	case 2 :
		break ;
	}
}

/* the server's answer to the name */
void lobby_act_00_06( void )
{
	Uint16 cmd ;

	switch( net_routine_3 ){
	case 0 :
		if( net_cmd_ck( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_MY_ID :
			net_routine_3 ++ ;
			net_recv_6112() ;
			break ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
		break ;
	case 1 :
		net_routine_2 ++ ;
		net_routine_3 = 0 ;
		break ;
	}
}

/* the lobby's menus, and a file sent to the server block by block after its sum */
void lobby_act_00_07( void )
{
	Uint16 cmd ;
	Uint32 i ;

	switch( net_routine_3 ){
	case 0 :
		net_routine_3 ++ ;
		net_w.timer[0] = 20 ;
		fade_set( 0xff000000, 20, 1 ) ;
		break ;
	case 1 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] < 0 ){
			net_routine_3 ++ ;
			net_wk_kill() ;
			tk_bg_set() ;
			net_w.timer[0] = 32 ;
			tk_disp_dialog( 81 ) ;
			fade_set( 0xff000000, 20, 0 ) ;
		}
		break ;
	case 2 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] < 0 ){
			net_routine_3 ++ ;
			net_send_6113() ;
			net_gauge_set( 17 ) ;
		}
		break ;
	case 3 :
		if( net_cmd_ck( &cmd ) == 0 ) break ;
		switch( cmd ){
		case 0x6114 :
			net_send_6114() ;
			net_gauge_step() ;
			break ;
		case 0x6115 :
			net_send_6115() ;
			net_gauge_step() ;
			break ;
		case 0x6116 :
			net_send_6116( unk_8C1C0AC0 ) ;
			net_gauge_step() ;
			break ;
		case NC_VERSION :
			net_send_6117() ;
			net_gauge_step() ;
			break ;
		case NC_RESULT :
			net_send_6120() ;
			net_gauge_step() ;
			break ;
		case NC_UPLOAD_HEAD :
			net_routine_3 ++ ;
			net_file_sum = 0 ;
			net_file_sent = 0 ;
			net_blk_rest = 0 ;
			net_file_p = ( Uint8 * )&replay_file ;
			net_file_size = 0x3980 ;
			for( i = 0 ; i < net_file_size ; i ++ ){
				net_file_sum += *net_file_p ;
				net_file_p ++ ;
			}
			net_file_p = ( Uint8 * )&replay_file ;
			net_blk_size = 0x200 ;
			net_file_blocks = net_file_size / net_blk_size ;
			net_blk_rest = net_file_size % net_blk_size ;
			net_send_6121() ;
			break ;
		case NC_LOBBY_DONE :
			net_routine_2 ++ ;
			net_routine_3 = 0 ;
			net_gauge_step() ;
			break ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
		break ;
	case 4 :
		if( net_cmd_ck( &cmd ) ){
			switch( cmd ){
			case NC_LOBBY_DONE :
				net_routine_2 ++ ;
				net_routine_3 = 0 ;
				return ;
			default :
				net_cmd_other( &cmd ) ;
				break ;
			}
		}
		net_send_6122( net_blk_size ) ;
		net_file_sent ++ ;
		if( net_file_sent >= net_file_blocks ){
			if( !net_blk_rest ){
				net_routine_3 = 3 ;
				net_send_6123() ;
			} else {
				net_blk_size = net_blk_rest ;
				net_blk_rest = 0 ;
			}
		} else if( ( net_file_sent & 3 ) == 0 ){
			net_routine_3 = 5 ;
			net_send_6124() ;
		}
		break ;
	case 5 :
		if( net_cmd_ck( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_LOBBY_DONE :
			net_routine_2 ++ ;
			net_routine_3 = 0 ;
			return ;
		case NC_UPLOAD_ACK :
			net_routine_3 = 4 ;
			break ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
		break ;
	}
}

/* the lobby: the server's commands, the news kept, until a match is made */
void lobby_act_00_08( void )
{
	Uint16 cmd ;

	switch( net_routine_3 ){
	case 0 :
		net_routine_3 ++ ;
		net_send_6801() ;
		net_gauge_step() ;
		break ;
	case 1 :
		if( net_cmd_ck( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_NEWS_KINDS :
			net_recv_6801() ;
			if( net_news_kinds ){
				net_news_kind_no = 0 ;
				net_send_6802( 0 ) ;
				net_gauge_step() ;
				break ;
			}
			net_send_6142() ;
			net_gauge_step() ;
			break ;
		case NC_NEWS_KIND_MES :
			net_recv_6802() ;
			net_news_kind_no ++ ;
			if( net_news_kinds > net_news_kind_no ){
				net_send_6802( net_news_kind_no ) ;
				break ;
			}
			if( net_news_text[0] ){
				strcpy( net_news_kind_name[net_news_kinds], net_news_title ) ;
				strcpy( net_news_kind_mes[net_news_kinds], net_news_text ) ;
				net_news_kinds ++ ;
			}
			net_send_6142() ;
			net_gauge_step() ;
			break ;
		case NC_MONEY :
			net_recv_6142() ;
			net_send_6841() ;
			net_gauge_step() ;
			break ;
		case NC_FILE_LIST :
			net_recv_6841() ;
			net_my_set( net_my_data ) ;
			net_send_6143() ;
			Send_Req_InvitationTag() ;
			net_gauge_step() ;
			break ;
		case NC_SRV_LINES :
			if( net_ans_get() == 0 ) Acc_InvitationTag() ;
			net_send_6861() ;
			net_gauge_step() ;
			break ;
		case NC_PATCH_VER :
			if( net_ans_get() == 0 ){
				net_file_p = patch_buf ;
				Acc_PatchInfomation() ;
				break ;
			}
			net_send_700c() ;
			net_gauge_step() ;
			break ;
		case NC_PATCH_HEAD :
			Acc_PatchHeader() ;
			break ;
		case NC_PATCH_BLOCK :
			if( net_file_size <= 0x800 ) Acc_PatchData() ;
			break ;
		case NC_PATCH_ECHO :
			Acc_PatchPing() ;
			Send_PatchPing() ;
			break ;
		case NC_PATCH_END :
			if( net_file_sum_ck( patch_buf ) == 0 ){
				net_send_6861() ;
				break ;
			}
			patch_mem_set() ;
			net_send_700c() ;
			net_gauge_step() ;
			break ;
		case NC_LOBBY_MES :
			net_recv_700c() ;
			Send_Req_TrEntryJoin() ;
			net_gauge_step() ;
			break ;
		case NC_ENTRY_CNT :
			net_recv_7007() ;
			net_rank_no = 0 ;
			net_send_6144( 0 ) ;
			net_gauge_step() ;
			break ;
		case NC_RANK :
			net_recv_6144() ;
			net_rank_no = 0 ;
			net_send_6145( 0 ) ;
			net_gauge_step() ;
			break ;
		case NC_RECORD :
			net_recv_6145() ;
			net_send_6148() ;
			Send_Req_TopRankingTag() ;
			net_gauge_step() ;
			break ;
		case NC_RANK_NAMES :
			Acc_TopRankingTag() ;
			if( net_cont_sent && net_login_kind == 3 ) Send_BattleResultTournament() ;
			else net_routine_3 ++ ;
			break ;
		case NC_ENTRY :
			net_routine_3 ++ ;
			net_recv_7001() ;
			break ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
		break ;
	case 2 :
		net_gauge_full() ;
		net_routine_2 ++ ;
		net_routine_3 = 0 ;
		break ;
	}
}

/* the match made: the screen faded, the rival shown until the time is up or A is pressed */
void lobby_act_00_09( void )
{
	Scrap_RecvData() ;
	switch( net_routine_3 ){
	case 0 :
		net_routine_3 ++ ;
		net_w.timer[0] = 20 ;
		fade_set( 0xff000000, 20, 1 ) ;
		break ;
	case 1 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] < 0 ) net_routine_3 ++ ;
		break ;
	case 2 :
		net_routine_3 ++ ;
		net_wk_kill() ;
		nwSetEff_CapcomInfomation() ;
		net_w.timer[0] = 20 ;
		fade_set( 0xff000000, 20, 0 ) ;
		break ;
	case 3 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] < 0 ){
			net_routine_3 ++ ;
			net_w.timer[0] = 300 ;
		}
		break ;
	case 4 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] < 0 || ( net_w.timer[0] < 240 && net_trg_ck( 0x1010 ) ) ) net_routine_3 ++ ;
		break ;
	case 5 :
		net_send_6141() ;
		net_routine_2 ++ ;
		net_routine_3 = 0 ;
		break ;
	}
}

/* the rival's line taken: the game set up to play them */
void lobby_act_00_10( void )
{
	Scrap_RecvData() ;
	switch( net_routine_3 ){
	case 0 :
		net_routine_3 ++ ;
		net_w.timer[0] = 20 ;
		fade_set( 0xff000000, 20, 1 ) ;
		break ;
	case 1 :
		if( -- net_w.timer[0] > 0 ) break ;
		if( net_my_rank < 20 && net_my_rank != net_my_rank_old && net_login_kind == 3 ){
			net_wk_kill() ;
			screen_init() ;
			if( net_my_rank > net_my_rank_old ) nwSetEff_RankUpDown( 0 ) ;
			else nwSetEff_RankUpDown( 1 ) ;
			net_routine_3 ++ ;
			net_w.timer[0] = 300 ;
		} else {
			net_routine_3 = 4 ;
		}
		break ;
	case 2 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] < 0 ){
			net_routine_3 ++ ;
			net_w.timer[0] = 20 ;
			fade_set( 0xff000000, 20, 1 ) ;
		}
		break ;
	case 3 :
		if( -- net_w.timer[0] > 0 ) break ;
		net_routine_3 ++ ;
	case 4 :
		net_wk_kill() ;
		net_login_kind = 3 ;
		net_my_rank_old = net_my_rank ;
		net_rule_init( net_rules ) ;
		net_tour_bgm = 0 ;
		bgm_load( BGM_MENU ) ;
		if( ( net_entry_ans & 0x80 ) == 0 ){
			if( net_entry_ans != 4 ) To_tournament_reentry( 0 ) ;
			else To_tournament_reentry( 2 ) ;
		} else {
			Send_Req_TrEntryJoin() ;
			net_send_7010() ;
			net_routine_1 = 21 ;
			net_routine_2 = 0 ;
			net_routine_3 = 0 ;
			fade_set( 0xff000000, 20, 0 ) ;
		}
		break ;
	}
}

/* the network's settings: their first step, the entries read from the memory card */
void net_set_0( void )
{
	net_routine_2 = 1 ;
	net_menu_return = 0 ;
	net_wk_kill() ;
	memset( &net_menu_wk, 0, sizeof( net_menu_wk ) ) ;
	nwSetMenu_LobbyTop( &net_menu_wk ) ;
}

/* the entries read from the memory card, until the reading ends */
void lobby_act_21_01( void )
{
	if( net_call_ck() ) return ;
	Scrap_RecvData() ;
	switch( nwSetMenu_LobbyTop( &net_menu_wk ) ){
	case 0 :
	case 1 :
	case 2 :
	case 3 :
	case 4 :
		net_routine_2 ++ ;
		net_routine_3 = 0 ;
		break ;
	case -1 :
		break ;
	}
}

/* the setting chosen: the network game's mode it leads to */
void lobby_act_21_02( void )
{
	Scrap_RecvData() ;
	net_page_sel[1] = 0 ;
	switch( net_page_sel[0] ){
	case 0 :
		net_routine_1 = 13 ;
		net_routine_2 = 0 ;
		net_routine_3 = 0 ;
		break ;
	case 1 :
		net_routine_1 = 22 ;
		net_routine_2 = 0 ;
		net_routine_3 = 0 ;
		break ;
	case 2 :
		net_routine_1 = 23 ;
		net_routine_2 = 0 ;
		net_routine_3 = 0 ;
		break ;
	case 3 :
		net_routine_1 = 24 ;
		net_routine_2 = 0 ;
		net_routine_3 = 0 ;
		break ;
	case 4 :
		net_routine_1 = 28 ;
		net_routine_2 = 0 ;
		net_routine_3 = 0 ;
		break ;
	}
}

/* the settings' menu again from its top */
void lobby_act_21_03( void )
{
	net_page_sel[0] = net_page_sel[1] = net_page_sel[2] = 0 ;
	net_set_0() ;
}

/* a new entry: the memory card's work cleared, the entry made */
void lobby_act_22_00( void )
{
	net_routine_2 ++ ;
	net_routine_3 = 0 ;
	net_news_kind_no = 0 ;
	unk_8C26D704 = 0 ;
	net_wk_kill() ;
	memset( &net_menu_wk, 0, sizeof( net_menu_wk ) ) ;
	nfInit( 3 ) ;
	net_news_kind_sel( &net_menu_wk ) ;
}

/* the entry made, until it ends */
void lobby_act_22_01( void )
{
	if( net_call_ck() ) return ;
	Scrap_RecvData() ;
	switch( net_news_kind_sel( &net_menu_wk ) ){
	case 0 :
		net_routine_1 = 21 ;
		net_routine_2 = 0 ;
		net_routine_3 = 0 ;
		break ;
	case -1 :
		break ;
	}
}

/* an entry changed: the memory card's work cleared */
void lobby_act_23_00( void )
{
	net_routine_2 ++ ;
	memset( &net_menu_wk, 0, sizeof( net_menu_wk ) ) ;
	nfInit( 3 ) ;
	help_main( &net_menu_wk ) ;
}

/* the entry changed, until it ends; then the screen fades */
void lobby_act_23_01( void )
{
	if( net_call_ck() ) return ;
	Scrap_RecvData() ;
	switch( help_main( &net_menu_wk ) ){
	case 0 :
		net_routine_2 ++ ;
		net_w.timer[0] = 20 ;
		fade_set( 0xff000000, 20, 1 ) ;
		break ;
	case -1 :
		break ;
	}
}

/* the fade, then back to the settings' menu */
void lobby_act_23_02( void )
{
	net_w.timer[0] -- ;
	if( net_w.timer[0] < 0 ){
		net_scr_reset( 1 ) ;
		net_routine_1 = 21 ;
		net_routine_2 = 0 ;
		net_routine_3 = 0 ;
		fade_set( 0xff000000, 20, 0 ) ;
	}
}

/* an entry erased: the one chosen */
void net_set_9( void )
{
	net_routine_2 = 1 ;
	net_wk_kill() ;
	memset( &net_menu_wk, 0, sizeof( net_menu_wk ) ) ;
	net_menu_wk.sel_no = net_page_sel[1] ;
	nwSetMenu_DataBase( &net_menu_wk ) ;
}

/* the entry erased, until it ends */
void lobby_act_24_01( void )
{
	if( net_call_ck() ) return ;
	Scrap_RecvData() ;
	switch( nwSetMenu_DataBase( &net_menu_wk ) ){
	case 0 :
	case 1 :
	case 2 :
		net_page_sel[1] = net_menu_wk.sel_no ;
		net_routine_2 ++ ;
		net_routine_3 = 0 ;
		break ;
	case 3 :
	case -2 :
		net_routine_1 = 21 ;
		net_routine_2 = 0 ;
		net_routine_3 = 0 ;
		break ;
	case -1 :
		break ;
	}
}

/* the entry erased: the mode the setting chosen leads to */
void lobby_act_24_02( void )
{
	switch( net_page_sel[1] ){
	case 0 :
		net_routine_1 = 25 ;
		net_routine_2 = 0 ;
		net_routine_3 = 0 ;
		break ;
	case 1 :
		net_routine_1 = 26 ;
		net_routine_2 = 0 ;
		net_routine_3 = 0 ;
		break ;
	case 2 :
		net_routine_1 = 27 ;
		net_routine_2 = 0 ;
		net_routine_3 = 0 ;
		break ;
	}
}

/* an entry checked: the memory card's work cleared */
void lobby_act_25_00( void )
{
	net_routine_2 ++ ;
	net_routine_3 = 0 ;
	net_wk_kill() ;
	memset( &net_menu_wk, 0, sizeof( net_menu_wk ) ) ;
	nfInit( 3 ) ;
	nwSetMenu_DbRanking( &net_menu_wk ) ;
}

/* the entry checked, until it ends */
void lobby_act_25_01( void )
{
	if( net_call_ck() ) return ;
	Scrap_RecvData() ;
	switch( nwSetMenu_DbRanking( &net_menu_wk ) ){
	case -1 :
		break ;
	case -2 :
		net_routine_1 = 24 ;
		net_routine_2 = 0 ;
		net_routine_3 = 0 ;
		break ;
	}
}

/* the server's list asked for, then its first pages */
void lobby_act_25_02( void )
{
	Uint16 cmd ;

	switch( net_routine_3 ){
	case 0 :
		net_routine_3 ++ ;
		Send_Req_TopRankingTag() ;
		break ;
	case 1 :
		if( net_cmd_ck( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_RANK_NAMES :
			Acc_TopRankingTag() ;
			net_routine_2 = 1 ;
			net_routine_3 = 0 ;
			net_rank_req_page = 1 ;
			net_rank_last_page = 5 ;
			Send_Req_TopRanking( 0, 1, 1 ) ;
			break ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
		break ;
	case 2 :
		break ;
	}
}

/* a list's item asked for */
void nwReq_TopRankingSuu( Uint8 no )
{
	net_routine_2 = 3 ;
	net_routine_3 = 0 ;
	net_rank_no = no ;
	Send_Req_TopRankingSuu( no ) ;
}

/* a list's pages asked for, five from the one given */
void nwReq_TopRankingData( Uint16 page )
{
	net_routine_2 = 3 ;
	net_routine_3 = 0 ;
	net_rank_req_page = page ;
	net_rank_last_page = page + 4 ;
	memset( net_rank_page, 0, sizeof( net_rank_page ) ) ;
	Send_Req_TopRanking( net_rank_no, net_rank_req_page, 1 ) ;
}

/* the server's answers to the list, page by page */
void lobby_act_25_03( void )
{
	Uint16 cmd ;

	switch( net_routine_3 ){
	case 0 :
		if( net_cmd_ck( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_RANK_PLAYERS :
			Acc_TopRankingSuu() ;
			net_send_6144( net_rank_no ) ;
			break ;
		case NC_RANK :
			net_recv_6144() ;
			net_send_6145( net_rank_no ) ;
			break ;
		case NC_RECORD :
			net_recv_6145() ;
			net_routine_2 = 1 ;
			net_routine_3 = 0 ;
			break ;
		case NC_RANK_PAGE :
			if( net_ans_get() == 0 ){
				Acc_TopRanking() ;
				net_rank_req_page ++ ;
				if( net_rank_req_page > net_rank_last_page ){
					net_routine_2 = 1 ;
					net_routine_3 = 0 ;
				} else {
					Send_Req_TopRanking( net_rank_no, net_rank_req_page, 1 ) ;
				}
			} else {
				net_routine_2 = 1 ;
				net_routine_3 = 0 ;
			}
			break ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
		break ;
	case 2 :
		break ;
	}
}

/* an entry sent: the memory card's work cleared */
void lobby_act_26_00( void )
{
	net_routine_2 ++ ;
	net_wk_kill() ;
	memset( &net_menu_wk, 0, sizeof( net_menu_wk ) ) ;
	nwSetMenu_DbDownLoad( &net_menu_wk ) ;
}

/* the entry sent, until it ends */
void lobby_act_26_01( void )
{
	if( net_call_ck() ) return ;
	Scrap_RecvData() ;
	switch( nwSetMenu_DbDownLoad( &net_menu_wk ) ){
	case -1 :
		break ;
	case 1 :
	case -2 :
		net_call_ok = 1 ;
		net_routine_1 = 24 ;
		net_routine_2 = 0 ;
		net_routine_3 = 0 ;
		break ;
	}
}

/* the server's files asked for */
void lobby_act_26_02( void )
{
	Uint16 cmd ;

	switch( net_routine_3 ){
	case 0 :
		net_routine_3 ++ ;
		net_send_6841() ;
		break ;
	case 1 :
		if( net_cmd_ck( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_FILE_LIST :
			net_routine_2 = 1 ;
			net_routine_3 = 0 ;
			net_recv_6841() ;
			break ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
		break ;
	case 2 :
		break ;
	}
}

/* file no asked for: taken into its buffer from the start */
void nwReq_DownLoadData( Uint8 no )
{
	net_routine_2 = 3 ;
	net_routine_3 = 0 ;
	net_file_p = NET_FILE_BUFF ;
	net_file_sent = 0 ;
	Send_Req_DownLoadData( no ) ;
}

/* the file taken, block by block */
void lobby_act_26_03( void )
{
	Uint16 cmd ;

	switch( net_routine_3 ){
	case 0 :
		if( net_cmd_ck( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_FILE_HEAD :
			if( net_ans_get() == 0 ){
				net_recv_6842() ;
				net_gauge_set( net_file_blocks ) ;
				break ;
			}
			net_menu_wk.file_err = 1 ;
			net_routine_2 = 1 ;
			net_routine_3 = 0 ;
			break ;
		case NC_FILE_BLOCK :
			if( net_ans_get() == 0 ){
				net_recv_6843() ;
				net_gauge_step() ;
			} else {
				net_menu_wk.file_err = 1 ;
				net_routine_2 = 1 ;
				net_routine_3 = 0 ;
			}
			break ;
		case NC_FILE_END :
			net_routine_2 = 1 ;
			net_routine_3 = 0 ;
			net_gauge_full() ;
			break ;
		case NC_FILE_ECHO :
			net_recv_6845() ;
			Send_DownLoadPing() ;
			break ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
		break ;
	case 2 :
		break ;
	}
}

/* the file saved: the memory card's work cleared */
void lobby_act_27_00( void )
{
	net_routine_2 ++ ;
	net_wk_kill() ;
	memset( &net_menu_wk, 0, sizeof( net_menu_wk ) ) ;
	nwSetMenu_BalloonMessage( &net_menu_wk ) ;
}

/* the file saved, until it ends */
void lobby_act_27_01( void )
{
	if( net_call_ck() ) return ;
	Scrap_RecvData() ;
	switch( nwSetMenu_BalloonMessage( &net_menu_wk ) ){
	case -1 :
		break ;
	case 0 :
	case 1 :
		net_routine_2 ++ ;
		net_routine_3 = 0 ;
		break ;
	case -2 :
		net_routine_1 = 24 ;
		net_routine_2 = 0 ;
		net_routine_3 = 0 ;
		break ;
	}
}

/* the way back: the screen faded, the memory card asked for, the entry erased */
void lobby_act_27_02( void )
{
	Scrap_RecvData() ;
	switch( net_routine_3 ){
	case 0 :
		net_routine_3 ++ ;
		net_my_set( net_my_data ) ;
		net_send_6143() ;
		memory_card_move_init() ;
		net_w.timer[0] = 20 ;
		fade_set( 0xffffffff, 20, 1 ) ;
		break ;
	case 1 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] < 0 ) net_routine_3 ++ ;
		break ;
	case 2 :
		net_card_busy = 1 ;
		if( memory_card_move( CARD_SYS | CARD_SAVE ) ){
			net_routine_3 ++ ;
			net_wk_kill() ;
			net_scr_reset( 1 ) ;
			memset( &net_menu_wk, 0, sizeof( net_menu_wk ) ) ;
			net_menu_wk.sel_no = net_page_sel[1] ;
			nwSetMenu_DataBase( &net_menu_wk ) ;
			net_w.timer[0] = 20 ;
			fade_set( 0xffffffff, 20, 0 ) ;
		} else {
			net_disp_set = 1 ;
			SysTransSet( scene_disp_c ) ;
		}
		break ;
	case 3 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] < 0 ){
			net_routine_1 = 24 ;
			net_routine_2 = 1 ;
			net_routine_3 = 0 ;
		}
		break ;
	}
}

/* the server's news: the memory card's work and the lists cleared */
void lobby_act_28_00( void )
{
	net_routine_2 = 2 ;
	net_routine_3 = 0 ;
	net_wk_kill() ;
	memset( &net_menu_wk, 0, sizeof( net_menu_wk ) ) ;
	memset( net_list_title, 0, sizeof( net_list_title ) ) ;
	memset( net_news_no, 0, sizeof( net_news_no ) ) ;
	memset( net_news_titles, 0, sizeof( net_news_titles ) ) ;
	net_news_cnt = 0 ;
	nfInit( 3 ) ;
	nwSetMenu_Invitation( &net_menu_wk ) ;
}

/* the memory card, until it ends */
void lobby_act_28_01( void )
{
	if( net_call_ck() ) return ;
	Scrap_RecvData() ;
	switch( nwSetMenu_Invitation( &net_menu_wk ) ){
	case -1 :
		break ;
	case -2 :
		net_routine_1 = 21 ;
		net_routine_2 = 0 ;
		net_routine_3 = 0 ;
		break ;
	}
}

/* list no of the news asked for, the lists cleared */
void nwReq_InvitationText( Uint8 no )
{
	net_routine_2 = 2 ;
	net_routine_3 = 1 ;
	memset( net_list_title, 0, sizeof( net_list_title ) ) ;
	memset( net_news_no, 0, sizeof( net_news_no ) ) ;
	memset( net_news_titles, 0, sizeof( net_news_titles ) ) ;
	net_news_cnt = 0 ;
	Send_Req_InvitationText( no ) ;
}

/* the list of the news, then each of them in turn */
void lobby_act_28_02( void )
{
	Uint16 cmd ;

	switch( net_routine_3 ){
	case 0 :
		net_routine_3 ++ ;
		Send_Req_InvitationText( 0 ) ;
		break ;
	case 1 :
		if( net_cmd_ck( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_NEWS_LIST :
			Acc_InvitationText() ;
			if( net_news_cnt ){
				net_routine_3 ++ ;
				net_news_got = 1 ;
				net_send_6813( net_news_no[0] ) ;
			} else {
				net_routine_2 = 1 ;
				net_routine_3 = 0 ;
			}
			break ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
		break ;
	case 2 :
		if( net_cmd_ck( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_NEWS :
			net_recv_6813() ;
			net_news_got ++ ;
			if( net_news_got <= net_news_cnt ){
				net_send_6813( net_news_no[net_news_got - 1] ) ;
			} else {
				net_routine_2 = 1 ;
				net_routine_3 = 0 ;
			}
			break ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
		break ;
	}
}

/* the news shown asked for (no is not read) */
void nwReq_InvitationRequest( Uint8 no )
{
	net_routine_2 = 3 ;
	net_routine_3 = 0 ;
	Send_Req_InvitationAgree( no ) ;
}

/* the server's answer to the news shown */
void lobby_act_28_03( void )
{
	Uint16 cmd ;

	switch( net_routine_3 ){
	case 0 :
		if( net_cmd_ck( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_NEWS_ANS :
			Acc_Ans_InvitationAgree() ;
			net_routine_2 = 1 ;
			net_routine_3 = 0 ;
			break ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
		break ;
	case 2 :
		break ;
	}
}

/* the network game's menu: its first step, the menus set up */
void lobby_act_13_00( void )
{
	Scrap_RecvData() ;
	net_wk_kill() ;
	net_routine_2 = 1 ;
	net_routine_3 = 0 ;
	net_routine_4 = 0 ;
	net_sel_done = 0 ;
	net_tour_bgm = 0 ;
	net_menu_return = 0 ;
	tk_dcon_junle_sel() ;
	net_entry_time_set() ;
	net_send_6205( 1 ) ;
	Send_Req_TrEntryJoin() ;
	net_send_7010() ;
	Send_Req_TournamentStatus() ;
}

/* the menu up: the server's messages, then a choice made or the way back to the settings */
void lobby_act_13_01( void )
{
	Uint16 cmd ;

	if( net_call_ck() ) return ;
	net_w.timer[0] = 0 ;
	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_ENTRY_STATE :
			net_recv_7006() ;
			if( net_entry_state != 1 ) net_sec_left = 0 ;
			net_send_700c() ;
			Send_Req_TrEntryJoin() ;
			break ;
		case NC_LOBBY_MES :
			net_recv_700c() ;
			break ;
		case NC_ENTRY_CNT :
			net_recv_7007() ;
			break ;
		case NC_GAME_PEOPLE :
			net_recv_6205() ;
			break ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
	}
	if( Task_bar_ck() ) return ;
	if( net_trg_ck( 0x1010 ) ){
		Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
		net_routine_2 ++ ;
		net_sel_done = 1 ;
		net_w.timer[0] = 0 ;
	} else if( net_trg_ck( KEY_MK ) ){
		Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
		net_routine_1 = 21 ;
		net_routine_2 = 0 ;
		net_routine_3 = 0 ;
	} else {
		net_sel_move( &net_page_sel[1], 1, SEL_UD_STOP ) ;
	}
}

/* the choice sent to the server */
void net_menu_2( void )
{
	Scrap_RecvData() ;
	unk_8C26A40D = 0 ;
	net_cont_sent = net_page_sel[1] ;
	net_w.timer[0] = 0 ;
	switch( net_page_sel[1] ){
	case 0 :
	case 1 :
		Send_Req_PlazaEntry( net_page_sel[1] + 1 ) ;
		net_routine_2 ++ ;
		net_routine_3 = 0 ;
		break ;
	}
}

/* the server's answer to the choice */
void lobby_act_13_03( void )
{
	Uint16 cmd ;

	if( net_cmd_ck( &cmd ) == 0 ) return ;
	switch( cmd ){
	case NC_MENU_SEL :
		if( net_ans_get() == 0 ){
			if( !net_cont_sent ){
				net_routine_1 = 1 ;
				net_routine_2 = 0 ;
				net_routine_3 = 0 ;
				net_routine_4 = 0 ;
			} else {
				net_routine_2 ++ ;
				Send_Req_TournamentStatus() ;
			}
		} else {
			net_routine_1 = 13 ;
			net_routine_2 = 0 ;
			net_routine_3 = 0 ;
			net_routine_4 = 0 ;
			net_page_sel[1] = 0 ;
		}
		break ;
	default :
		net_cmd_other( &cmd ) ;
		break ;
	}
}

/* the server's word to go on */
void lobby_act_13_04( void )
{
	Uint16 cmd ;

	if( net_cmd_ck( &cmd ) == 0 ) return ;
	switch( cmd ){
	case NC_ENTRY_STATE :
		net_recv_7006() ;
		net_routine_1 = 17 ;
		net_routine_2 = 0 ;
		net_routine_3 = 0 ;
		net_routine_4 = 0 ;
		break ;
	default :
		net_cmd_other( &cmd ) ;
		break ;
	}
}

/* the menu again, its cursor on the first choice or, after a game, the second */
void net_menu_5( void )
{
	if( net_menu_return == 0 ){
		net_page_sel[0] = net_page_sel[1] = net_page_sel[2] = 0 ;
	} else {
		net_page_sel[0] = 0 ;
		net_page_sel[1] = 1 ;
		net_page_sel[2] = 0 ;
	}
	lobby_act_13_00() ;
}

/* mode 1: its first step */
void lobby_act_01_00( void )
{
	net_routine_2 ++ ;
	net_sel_done = 0 ;
}

/* the menu set up */
void lobby_act_01_01( void )
{
	Scrap_RecvData() ;
	net_routine_2 ++ ;
	net_wk_kill() ;
	tk_dcon_in_junle() ;
	net_send_6205( 1 ) ;
	memset( net_lobby_people, 0, sizeof( net_lobby_people ) ) ;
	net_send_6303( 2 ) ;
	net_send_6303( 3 ) ;
}

/* a frame's wait */
void lobby_act_01_02( void )
{
	Scrap_RecvData() ;
	net_routine_2 ++ ;
}

/* the menu up: the server's messages, then a game chosen or the way back */
void lobby_act_01_03( void )
{
	Uint16 cmd ;
	Sint8 *tbl ;

	if( net_call_ck() ) return ;
	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_CALL_ANS :
			net_recv_6708() ;
			return ;
		case NC_GAME_PEOPLE :
			net_recv_6205() ;
			break ;
		case NC_LOBBY_PEOPLE :
			net_recv_6303() ;
			break ;
		case NC_GAMES_OUT :
			net_recv_6307() ;
			net_routine_2 = 6 ;
			net_routine_3 = 0 ;
			return ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
	}
	if( Task_bar_ck() ) return ;
	if( net_trg_ck( 0x1010 ) ){
		Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
		net_routine_2 ++ ;
		net_sel_done = 1 ;
		net_w.timer[0] = 16 ;
	} else if( net_trg_ck( KEY_MK ) ){
		Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
		net_routine_2 = 6 ;
		net_routine_3 = 2 ;
	} else {
		tbl = net_menu_shut ;
		if( net_my_win + net_my_lose >= 50 ) net_sel_move_shut( &net_page_sel[2], 4, SEL_UD_STOP, tbl + 5 ) ;
		else net_sel_move_shut( &net_page_sel[2], 4, SEL_UD_STOP, tbl ) ;
	}
}

/* the game chosen: after the wait, the mode that plays it */
void lobby_act_01_04( void )
{
	Scrap_RecvData() ;
	if( !net_page_sel[2] ){
		net_routine_2 ++ ;
		net_routine_3 = 0 ;
		net_send_6305( 1 ) ;
		return ;
	}
	net_w.timer[0] -- ;
	if( net_w.timer[0] < 0 ){
		net_w.timer[0] = 0 ;
		net_wk_kill() ;
		switch( net_page_sel[2] ){
		case 1 :
			net_routine_1 = 5 ;
			net_routine_2 = 0 ;
			net_routine_3 = 0 ;
			net_cursor = 0 ;
			net_sel_done = 0 ;
			net_stop_sel = 0 ;
			net_search_set( 1, &net_cursor ) ;
			break ;
		case 2 :
			net_routine_1 = 6 ;
			net_routine_2 = 0 ;
			net_routine_3 = 0 ;
			net_cursor = 0 ;
			net_sel_done = 0 ;
			net_stop_sel = 0 ;
			net_search_set( 2, &net_cursor ) ;
			break ;
		case 3 :
			net_routine_1 = 7 ;
			net_routine_2 = 0 ;
			net_routine_3 = 0 ;
			net_cursor = 0 ;
			net_sel_done = 0 ;
			net_srv_exit = 0 ;
			net_reg_sel_init() ;
			search_move() ;
			break ;
		case 4 :
			net_routine_1 = 8 ;
			net_routine_2 = 0 ;
			net_routine_3 = 0 ;
			net_cursor = 0 ;
			net_sel_done = 0 ;
			lobby_act_08_00() ;
			break ;
		}
	}
}

/* the server's answer to the game chosen */
void lobby_act_01_05( void )
{
	Uint16 cmd ;

	if( net_cmd_ck( &cmd ) == 0 ) return ;
	switch( cmd ){
	case NC_GAME_SEL :
		if( net_ans_get() == 0 ){
			net_routine_1 = 2 ;
			net_routine_2 = 0 ;
			net_routine_3 = 0 ;
			net_routine_4 = 0 ;
			net_room_first = 1 ;
			net_room_known = 0 ;
			net_room_page = 0 ;
			net_keep_no = 0 ;
			net_cursor = 0 ;
			net_sel_done = 0 ;
			net_req_cnt = 0 ;
		} else {
			net_routine_2 = 0 ;
			net_routine_3 = 0 ;
			net_page_sel[2] = 0 ;
			net_w.timer[0] = 0 ;
		}
		break ;
	default :
		net_cmd_other( &cmd ) ;
		break ;
	}
}

/* the way back: a message shown, the server told, its answer */
void lobby_act_01_06( void )
{
	Uint16 cmd ;

	switch( net_routine_3 ){
	case 0 :
		net_routine_3 ++ ;
		net_w.timer[0] = 92 ;
		nwSetEff_FreeDialog( 20, net_ans_str ) ;
	case 1 :
		Scrap_RecvData() ;
		net_w.timer[0] -- ;
		if( net_w.timer[0] > 0 ) break ;
	case 2 :
		net_routine_3 ++ ;
		net_send_6306() ;
		break ;
	case 3 :
		if( net_cmd_ck( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_GAMES_EXIT :
			if( net_ans_get() == 0 ){
				net_routine_1 = 13 ;
				net_routine_2 = 0 ;
				net_routine_3 = 0 ;
				net_page_sel[2] = 0 ;
				net_w.timer[0] = 0 ;
			} else {
				net_routine_2 = 0 ;
				net_routine_3 = 0 ;
				net_page_sel[2] = 0 ;
				net_w.timer[0] = 0 ;
				net_mes_answer( 20 ) ;
			}
			break ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
		break ;
	}
}

/* mode 2: the list of rooms cleared, from the page shown */
void net_room_7( void )
{
	Scrap_RecvData() ;
	net_routine_2 ++ ;
	net_routine_3 = 0 ;
	net_routine_4 = 0 ;
	net_room_first = net_room_page * 10 + 1 ;
	net_room_known = 0 ;
	net_keep_no = 0 ;
	net_cursor = 0 ;
	net_sel_done = 0 ;
	net_req_cnt = 0 ;
	memset( net_room_list, 0, sizeof( net_room_list ) ) ;
	net_send_6401() ;
	net_wk_kill() ;
	net_rooms_end() ;
	net_vs_room_obj() ;
}

/* the server's count of the rooms, the page kept in the list */
void lobby_act_02_01( void )
{
	Uint16 cmd ;

	if( net_cmd_ck( &cmd ) == 0 ) return ;
	switch( cmd ){
	case NC_ROOM_CNT :
		net_routine_2 ++ ;
		net_recv_6401() ;
		net_room_last_page = ( net_room_cnt - 1 ) / 10 ;
		if( net_room_first > net_room_cnt - 9 ) net_room_first = net_room_cnt - net_room_cnt % 10 + 1 ;
		if( net_room_last_page < net_room_page ){
			net_room_page = net_room_last_page ;
			net_room_first = net_room_page * 10 + 1 ;
		}
		break ;
	default :
		net_cmd_other( &cmd ) ;
		break ;
	}
}

/* the page's rooms asked for one by one, then the server's answers */
void lobby_act_02_02( void )
{
	Uint16 cmd ;
	Sint32 i, no, ok ;
	Uint16 n ;

	switch( net_routine_3 ){
	case 0 :
		net_routine_3 ++ ;
		net_room_known = 0 ;
		memset( net_room_list, 0, sizeof( net_room_list ) ) ;
		for( i = 0 ; i < 10 ; i ++ ){
			net_room_list[i].no = net_room_first + i ;
			net_room_list[i].known = 0 ;
		}
		net_w.timer[0] = net_room_known ;
	case 1 :
		no = net_room_first + net_w.timer[0] ;
		net_send_6403( no ) ;
		net_send_6404( no ) ;
		net_send_6402( no ) ;
		no ++ ;
		net_w.timer[0] ++ ;
		i = no - net_room_first ;
		if( no > net_room_cnt || i > 9 ){
			net_routine_3 ++ ;
			net_w.timer[0] = 0 ;
		}
		break ;
	case 2 :
		if( net_cmd_ck( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_ROOM_PEOPLE :
			if( !net_ans_get() ) net_recv_6403() ;
			else {
				net_routine_3 ++ ;
				return ;
			}
			break ;
		case NC_ROOM_STATE :
			if( !net_ans_get() ) Acc_RoomStatus() ;
			else {
				net_routine_3 ++ ;
				return ;
			}
			break ;
		case NC_ROOM_NAME :
			if( !net_ans_get() ) Acc_RoomTitle() ;
			else {
				net_routine_3 ++ ;
				return ;
			}
			break ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
		ok = 1 ;
		net_room_known = 0 ;
		i = 0 ;
		if( ok ) do {	/* ok tested before the first pass too */
			no = net_room_first + i ;
			if( no > net_room_cnt ) break ;
			n = net_page_place( 10, no ) ;
			if( ( net_room_list[n].known & 7 ) != 7 ){
				ok = 0 ;
				break ;
			}
			net_room_known ++ ;
			if( ++ i >= 10 ) break ;
		} while( ok ) ;
		if( ok ){
			net_room_first += 10 ;
			if( net_room_first > net_room_cnt ) net_room_first = net_room_cnt ;
			net_routine_2 ++ ;
			net_routine_3 = 0 ;
		}
		break ;
	case 3 :
		net_room_first += 10 ;
		if( net_room_first > net_room_cnt ) net_room_first = net_room_cnt ;
		net_routine_2 ++ ;
		net_routine_3 = 0 ;
		break ;
	}
}

/* the list up: the server's messages, then a room chosen, another page or the way back */
void lobby_act_02_03( void )
{
	Uint16 cmd ;

	if( net_call_ck() ) return ;
	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_ROOM_STATE :
			Acc_RoomStatus() ;
			break ;
		case NC_ROOM_PEOPLE :
			net_recv_6403() ;
			break ;
		case NC_ROOM_NAME :
			Acc_RoomTitle() ;
			break ;
		case NC_CALL_ANS :
			net_recv_6708() ;
			return ;
		case NC_ROOMS_OUT :
			net_recv_640c() ;
			net_routine_2 = 6 ;
			net_routine_3 = 0 ;
			return ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
	}
	if( Task_bar_ck() ) return ;
	if( net_trg_ck( 0x1010 ) ){
		if( net_room_list[net_cursor].state == 4 ){
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			net_routine_2 = 5 ;
			net_routine_3 = 0 ;
			net_keep_no = 1 ;
			net_sel_done = 1 ;
			net_timer = 0 ;
			tk_disp_dialog( 72 ) ;
		} else if( net_room_list[net_cursor].state == 7 ){
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			net_routine_2 = 5 ;
			net_routine_3 = 0 ;
			net_keep_no = 2 ;
			net_sel_done = 1 ;
			net_timer = 0 ;
			tk_disp_dialog( 71 ) ;
		} else {
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			net_send_6406( net_room_list[net_cursor].no ) ;
			net_routine_2 ++ ;
			net_routine_3 = 0 ;
			net_routine_4 = 0 ;
			net_routine_5 = 0 ;
			net_sel_done = 1 ;
			net_keep_no = 0 ;
			net_room_sel = net_cursor ;
			net_help_no = 0 ;
			net_w.timer[0] = 0 ;
		}
	} else if( net_trg_ck( KEY_MK ) ){
		Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
		net_routine_2 = 6 ;
		net_routine_3 = 2 ;
	} else if( net_sel_move( &net_room_page, net_room_last_page, SEL_LR_STOP ) ){
		net_routine_2 = 2 ;
		net_routine_3 = 0 ;
		net_cursor = 0 ;
		net_room_first = net_room_page * 10 + 1 ;
		net_room_known = 0 ;
	} else {
		if( !net_room_known ) return ;
		net_sel_move( &net_cursor, net_room_known - 1, SEL_UD_STOP ) ;
	}
}

/* the server's answer to the room chosen */
void lobby_act_02_04( void )
{
	Uint16 cmd ;

	if( net_cmd_ck( &cmd ) == 0 ) return ;
	switch( cmd ){
	case NC_ROOM_SEL :
		if( net_ans_get() == 0 ){
			net_routine_1 = 11 ;
			net_routine_2 = 0 ;
			net_routine_3 = 0 ;
			return ;
		} else {
			net_ans_str_get() ;
			net_routine_2 = 5 ;
			net_routine_3 = 0 ;
			net_keep_no = 3 ;
			net_sel_done = 0 ;
			net_timer = 0 ;
			nwSetEff_FreeDialog( 20, net_ans_str ) ;
		}
		break ;
	default :
		net_cmd_other( &cmd ) ;
		break ;
	}
}

/* in the room: the server's messages until the wait ends or a key is pressed, then the way out */
void lobby_act_02_05( void )
{
	Uint16 cmd ;

	if( net_call_ck() ) return ;
	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_CALLED :
			Acc_ChatMessage() ;
			break ;
		case NC_ENTRY_STATE :
			net_recv_7006() ;
			break ;
		case NC_ROOM_PEOPLE :
			net_recv_6403() ;
			break ;
		case NC_CALL_ANS :
			net_recv_6708() ;
			net_timer = 600 ;
			net_keep_no = 0 ;
			return ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
	}
	if( net_timer ++ >= 600 || net_timer >= 60 && net_trg_ck( 0x1030 ) ){
		net_routine_2 = 3 ;
		net_routine_3 = 0 ;
		net_sel_done = 0 ;
		if( net_keep_no == 1 ) net_mes_answer( 72 ) ;
		else if( net_keep_no == 2 ) net_mes_answer( 71 ) ;
		else net_mes_answer( 20 ) ;
		net_keep_no = 0 ;
	}
}

/* the way back: a message shown, the server told, its answer */
void lobby_act_02_06( void )
{
	Uint16 cmd ;

	switch( net_routine_3 ){
	case 0 :
		net_routine_3 ++ ;
		net_w.timer[0] = 92 ;
		nwSetEff_FreeDialog( 20, net_ans_str ) ;
	case 1 :
		Scrap_RecvData() ;
		net_w.timer[0] -- ;
		if( net_w.timer[0] > 0 ) break ;
	case 2 :
		net_routine_3 ++ ;
		net_send_6408() ;
		break ;
	case 3 :
		if( net_cmd_ck( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_ROOMS_EXIT :
			if( net_ans_get() == 0 ){
				net_routine_1 = 1 ;
				net_routine_2 = 0 ;
				net_routine_3 = 0 ;
				net_page_sel[2] = 0 ;
				net_w.timer[0] = 0 ;
			} else {
				net_routine_2 = 0 ;
				net_routine_3 = 0 ;
				net_page_sel[2] = 0 ;
				net_w.timer[0] = 0 ;
				net_mes_answer( 20 ) ;
			}
			break ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
		break ;
	}
}

/* mode 9: its first step */
void lobby_act_11_00( void )
{
	net_routine_2 ++ ;
	chat_msg_clean() ;
}

/* mode 9: the cursor cleared */
void net_list_7( void )
{
	net_routine_2 ++ ;
	net_wk_kill() ;
	net_cursor = 0 ;
	net_req_cnt = 0 ;
	net_room_help_set() ;
}

/* the room set up */
void lobby_act_11_02( void )
{
	net_chat_disp() ;
	net_routine_2 ++ ;
	net_routine_3 = 0 ;
	net_routine_4 = 0 ;
	net_help_no = 0 ;
	net_sel_done = 0 ;
	net_w.timer[0] = 0 ;
	Send_Req_TournamentStatus() ;
	net_send_6403( net_room_list[net_room_sel].no ) ;
	net_send_6506() ;
}

/* in the room: the server's messages, the help, a choice or the way back; the second choice's window */
void lobby_act_11_03( void )
{
	Uint16 cmd ;

	if( net_call_ck() ) return ;
	net_chat_disp() ;
	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_ENTRY_STATE :
			net_recv_7006() ;
			break ;
		case NC_CALLED :
			Acc_ChatMessage() ;
			break ;
		case NC_ROOM_NAME :
			Acc_RoomTitle() ;
			break ;
		case NC_ROOM_PEOPLE :
			net_recv_6403() ;
			break ;
		case NC_REQ_CNT :
			net_recv_6506() ;
			break ;
		case NC_CALL_ANS :
			net_recv_6708() ;
			return ;
		case NC_ROOM_OUT :
			net_recv_6505() ;
			net_routine_2 = 6 ;
			net_routine_3 = 0 ;
			return ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
	}
	if( Task_bar_ck() ) return ;
	if( net_routine_4 == 0 ){
		if( net_trg_ck( 0xc00 ) || net_kbd.shift_new & PDD_KEY_CTRL_LGUI ){
			net_help_no ^= 1 ;
		} else if( net_help_no && net_trg_ck( KEY_MK ) ){
			net_help_no = 0 ;
			return ;
		}
		if( net_help_no ){
			if( net_trg_ck( KEY_MK ) ) net_help_no = 0 ;
			else return ;
		}
		if( net_trg_ck( 0x1010 ) ){
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			switch( net_cursor ){
			case 0 :
				net_routine_2 = 4 ;
				net_routine_3 = 0 ;
				net_sel_done = 1 ;
				net_w.timer[0] = 16 ;
				break ;
			case 2 :
				net_routine_2 = 5 ;
				net_routine_3 = 0 ;
				net_sel_done = 1 ;
				net_w.timer[0] = 16 ;
				break ;
			case 1 :
				net_routine_4 ++ ;
				net_routine_5 = 0 ;
				break ;
			}
		} else if( net_trg_ck( KEY_MK ) ){
			Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			net_routine_2 = 6 ;
			net_routine_3 = 2 ;
		} else if( kb_other_key() ){
			net_routine_4 ++ ;
			net_routine_5 = 0 ;
			edit_chat_msg() ;
		} else {
			if( net_trg_ck( KEY_LEFT ) ){
				if( net_cursor == 2 ){
					net_cursor = 0 ;
					Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
				}
			} else if( net_trg_ck( KEY_RIGHT ) ){
				if( !net_cursor ){
					net_cursor = 2 ;
					Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
				}
			}
		}
	}
	else edit_chat_msg() ;
}

/* the first choice: after the wait, mode 4 */
void lobby_act_11_04( void )
{
	Uint16 cmd ;

	net_chat_disp() ;
	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_ENTRY_STATE :
			net_recv_7006() ;
			break ;
		case NC_CALLED :
			Acc_ChatMessage() ;
			break ;
		case NC_ROOM_NAME :
			Acc_RoomTitle() ;
			break ;
		case NC_ROOM_PEOPLE :
			net_recv_6403() ;
			break ;
		case NC_REQ_CNT :
			net_recv_6506() ;
			break ;
		case NC_ROOM_OUT :
			net_recv_6505() ;
			net_routine_2 = 6 ;
			net_routine_3 = 0 ;
			return ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
	}
	net_w.timer[0] -- ;
	if( net_w.timer[0] < 0 ){
		net_routine_1 = 4 ;
		net_routine_2 = 0 ;
		net_routine_3 = 0 ;
		net_routine_4 = 0 ;
		net_cursor = 0 ;
		net_sel_done = 0 ;
		net_srv_exit = 0 ;
		net_wk_kill() ;
		net_reg_sel_init() ;
		search_move() ;
		net_w.timer[0] = 0 ;
	}
}

/* the third choice: after the wait, mode 3 */
void lobby_act_11_05( void )
{
	Uint16 cmd ;

	net_chat_disp() ;
	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_ENTRY_STATE :
			net_recv_7006() ;
			break ;
		case NC_CALLED :
			Acc_ChatMessage() ;
			break ;
		case NC_ROOM_NAME :
			Acc_RoomTitle() ;
			break ;
		case NC_ROOM_PEOPLE :
			net_recv_6403() ;
			break ;
		case NC_REQ_CNT :
			net_recv_6506() ;
			break ;
		case NC_ROOM_OUT :
			net_recv_6505() ;
			net_routine_2 = 6 ;
			net_routine_3 = 0 ;
			return ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
	}
	net_w.timer[0] -- ;
	if( net_w.timer[0] < 0 ){
		net_routine_1 = 3 ;
		net_routine_2 = 0 ;
		net_sel_done = 0 ;
		net_panel_sel = 0 ;
		net_choice_done = 0 ;
		net_srv_exit = 0 ;
		net_send_6504_on() ;
		net_req_cnt ++ ;
	}
}

/* the way back: a message shown, the server told, its answer */
void lobby_act_11_06( void )
{
	Uint16 cmd ;

	switch( net_routine_3 ){
	case 0 :
		net_routine_3 ++ ;
		net_w.timer[0] = 92 ;
		nwSetEff_FreeDialog( 20, net_ans_str ) ;
	case 1 :
		Scrap_RecvData() ;
		net_w.timer[0] -- ;
		if( net_w.timer[0] > 0 ) break ;
	case 2 :
		net_routine_3 ++ ;
		net_send_6501() ;
		break ;
	case 3 :
		if( net_cmd_ck( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_ENTRY_STATE :
			net_recv_7006() ;
			break ;
		case NC_CALLED :
			Acc_ChatMessage() ;
			break ;
		case NC_ROOM_NAME :
			Acc_RoomTitle() ;
			break ;
		case NC_ROOM_EXIT :
			if( net_ans_get() == 0 ){
				net_routine_1 = 2 ;
				net_routine_2 = 0 ;
				net_routine_3 = 0 ;
			} else {
				net_routine_2 = 0 ;
				net_routine_3 = 0 ;
				net_mes_answer( 20 ) ;
			}
			break ;
		case NC_ROOM_PEOPLE :
			net_recv_6403() ;
			break ;
		case NC_REQ_CNT :
			net_recv_6506() ;
			break ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
		break ;
	}
}

/* mode 3: the server's messages, then the second choice's window, the choice or the cursor */
void lobby_act_03_00( void )
{
	Uint16 cmd ;

	net_chat_disp() ;
	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_CALLED :
			Acc_ChatMessage() ;
			break ;
		case NC_ENTRY_STATE :
			net_recv_7006() ;
			break ;
		case NC_ROOM_PEOPLE :
			net_recv_6403() ;
			break ;
		case NC_REQ_CNT :
			net_recv_6506() ;
			break ;
		case NC_MATCH :
			net_mode_16_set() ;
			return ;
		case NC_WAIT :
			if( net_ans_get() == 0 ){
			} else {
				net_routine_1 = 11 ;
				net_routine_2 = 2 ;
				net_routine_3 = 0 ;
			}
			break ;
		case NC_ROOM_OUT :
			net_recv_6505() ;
			net_routine_2 = 2 ;
			net_routine_3 = 0 ;
			return ;
		default :
			if( net_srv_exit ){
				net_mode_14_set() ;
				return ;
			}
			net_cmd_other( &cmd ) ;
			break ;
		}
	}
	if( net_routine_4 ){
		edit_chat_msg() ;
		return ;
	}
	if( net_trg_ck( 0x1010 ) && net_panel_sel == 2 ){
		net_send_6504_off() ;
		net_routine_2 ++ ;
		net_choice_done = 1 ;
		Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
	} else if( kb_other_key() ){
		net_routine_4 ++ ;
		net_routine_5 = 0 ;
	} else if( net_trg_ck( KEY_LEFT ) ){
		if( net_panel_sel == 2 ){
			net_panel_sel = 0 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		}
	} else if( net_trg_ck( KEY_RIGHT ) || net_trg_ck( KEY_MK ) ){
		if( !net_panel_sel ){
			net_panel_sel = 2 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		}
	}
}

/* waiting: the server's messages, the answer to the fight asked for */
void lobby_act_03_01( void )
{
	Uint16 cmd ;

	net_chat_disp() ;
	if( net_cmd_ck( &cmd ) == 0 ) return ;
	switch( cmd ){
	case NC_CALLED :
		Acc_ChatMessage() ;
		break ;
	case NC_ENTRY_STATE :
		net_recv_7006() ;
		break ;
	case NC_ROOM_PEOPLE :
		net_recv_6403() ;
		break ;
	case NC_MATCH :
		net_mode_16_set() ;
		return ;
	case NC_WAIT :
		if( net_ans_get() == 0 ){
			net_routine_1 = 11 ;
			net_routine_2 = 2 ;
			net_routine_3 = 0 ;
			if( net_req_cnt ) net_req_cnt -- ;
		} else {
			net_routine_2 = 0 ;
			net_routine_3 = 0 ;
		}
		break ;
	case NC_ROOM_OUT :
		net_recv_6505() ;
		net_routine_2 = 2 ;
		net_routine_3 = 0 ;
		return ;
	default :
		if( net_srv_exit ) net_mode_14_set() ;
		else net_cmd_other( &cmd ) ;
		break ;
	}
}

/* the fight called off: the server's messages, a message shown, the server told */
void lobby_act_03_02( void )
{
	Uint16 cmd ;

	net_chat_disp() ;
	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_ENTRY_STATE :
			net_recv_7006() ;
			break ;
		case NC_CALLED :
			Acc_ChatMessage() ;
			break ;
		case NC_REQ_CNT :
			net_recv_6506() ;
			break ;
		case NC_ROOM_NAME :
			Acc_RoomTitle() ;
			break ;
		case NC_ROOM_PEOPLE :
			net_recv_6403() ;
			break ;
		case NC_MATCH :
			net_mode_16_set() ;
			return ;
		case NC_ROOM_EXIT :
			if( net_ans_get() == 0 ){
				net_routine_1 = 2 ;
				net_routine_2 = 0 ;
				net_routine_3 = 0 ;
			} else {
				net_routine_1 = 11 ;
				net_routine_2 = 0 ;
				net_routine_3 = 0 ;
			}
			return ;
		case NC_WAIT :
			if( net_ans_get() == 0 ){
				net_routine_3 = 3 ;
			} else {
				net_routine_2 = 0 ;
				net_routine_3 = 0 ;
			}
			break ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
	}
	switch( net_routine_3 ){
	case 0 :
		net_routine_3 ++ ;
		net_w.timer[0] = 92 ;
		nwSetEff_FreeDialog( 20, net_ans_str ) ;
	case 1 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] > 0 ) break ;
		net_routine_3 ++ ;
		net_mes_answer( 20 ) ;
		net_send_6504_off() ;
		break ;
	case 2 :
		break ;
	case 3 :
		net_routine_3 ++ ;
		net_send_6501() ;
		break ;
	case 4 :
		break ;
	}
}

/* the server's answers: the next step */
void net_match_2( void )
{
	Send_CallRequest( 0 ) ;
	net_routine_2 ++ ;
	net_srv_ans = net_routine_3 = 0 ;
}

void net_match_3( void )
{
	Send_CallRequest( 1 ) ;
	if( net_call == 0 ){
		net_routine_2 ++ ;
		net_routine_3 = 0 ;
	} else {
		net_call_step ++ ;
		net_call_step2 = 0 ;
	}
	net_srv_ans = 0 ;
}

void net_match_4( void )
{
	net_send_6703() ;
	net_routine_2 ++ ;
	net_routine_3 = 0 ;
	net_srv_ans = 0 ;
}

void net_match_5( void )
{
	net_send_6209() ;
	net_routine_2 = 4 ;
	net_routine_3 = 0 ;
	net_srv_ans = 0 ;
}

/* back to the room the fight was asked from */
void Move_PreferenceRoom( void )
{
	Uint16 no ;

	net_routine_1 = 11 ;
	net_routine_2 = 0 ;
	net_routine_3 = 0 ;
	net_cursor = 0 ;
	net_w.timer[0] = 0 ;
	net_req_cnt = 0 ;
	net_keep_no = 0 ;
	net_wk_kill() ;
	net_room_help_set() ;
	net_help_no = 0 ;
	chat_msg_clean() ;
	memset( net_room_list, 0, sizeof( net_room_list ) ) ;
	no = net_page_place( 10, net_req.room ) ;
	net_room_list[no].no = net_req.room ;
	net_room_list[no].known = 0 ;
	net_room_sel = no ;
	net_room_page = ( net_req.room - 1 ) / 10 ;
	Send_Req_TournamentStatus() ;
	net_send_6402( net_req.room ) ;
	net_send_6403( net_req.room ) ;
}

/* the mode's first step again */
void net_match_7( void )
{
	net_routine_2 = 0 ;
	net_routine_3 = 0 ;
	net_srv_ans = 0 ;
	net_reg_sel_init() ;
	search_move() ;
}

/* the fight off: back to the room, or to mode 1 */
void net_match_8( void )
{
	if( net_call == 0 ){
		if( net_routine_1 != 7 ){
			net_routine_2 = 3 ;
			net_routine_3 = 0 ;
			net_req_cnt = 0 ;
			Send_Req_TournamentStatus() ;
			net_send_6506() ;
		} else {
			net_routine_1 = 1 ;
			net_routine_2 = 0 ;
			net_routine_3 = 0 ;
		}
		net_menu3_ans = 0 ;
	} else {
		switch( net_call ){
		case 1 :
			net_call_step = 3 ;
			break ;
		default :
			net_call_step = 7 ;
			break ;
		}
		net_call_step2 = 0 ;
	}
}

/* mode 4: the server's messages until the fight is ready */
void lobby_act_04_00( void )
{
	Uint16 cmd ;
	char buf[8] ;	/* not used */

	if( net_call_ck() ) return ;
	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_CALLED :
			Acc_ChatMessage() ;
			break ;
		case NC_CALL_ANS :
			if( net_call_ok ){
				net_recv_6708() ;
				return ;
			} else net_send_6708( 2 ) ;
			break ;
		default :
			if( net_srv_exit ){
				net_mode_14_set() ;
				return ;
			} else net_cmd_other( &cmd ) ;
			break ;
		}
	}
	search_move() ;
}

/* the fight asked for: the answer, then the wait for a key or the time */
void lobby_act_04_01( void )
{
	Uint16 cmd ;

	switch( net_routine_3 ){
	case 0 :
		if( net_cmd_ck( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_CALLED :
			Acc_ChatMessage() ;
			break ;
		case NC_MATCH :
			net_mode_16_set() ;
			return ;
		case NC_FIND :
			if( Acc_UserSite() ){
				net_w.timer[0] = 600 ;
				net_routine_3 = 1 ;
				net_srv_ans = 1 ;
				return ;
			}
			net_w.timer[0] = 600 ;
			net_routine_2 = 4 ;
			net_routine_3 = 0 ;
			net_srv_ans = 2 ;
			return ;
		case NC_CALL :
			if( net_recv_6707() ){
				net_w.timer[0] = 600 ;
				net_routine_3 = 1 ;
				net_srv_ans = 1 ;
				return ;
			} else {
				net_w.timer[0] = 600 ;
				net_routine_3 = 1 ;
				net_srv_ans = 1 ;
				return ;
			}
		case NC_FIGHT_REQ :
			if( net_recv_6209() ){ }
			net_w.timer[0] = 600 ;
			net_routine_3 = 1 ;
			net_srv_ans = 1 ;
			return ;
		default :
			if( net_srv_exit ){
				net_mode_14_set() ;
				return ;
			} else net_cmd_other( &cmd ) ;
		}
		break ;
	case 1 :
		if( net_cmd_ck( &cmd ) ){
			switch( cmd ){
			case NC_CALLED :
				Acc_ChatMessage() ;
				break ;
			default :
				if( net_srv_exit ){
					net_mode_14_set() ;
					return ;
				} else net_cmd_other( &cmd ) ;
			}
		}
		if( -- net_w.timer[0] < 0 ){
			net_routine_2 = 2 ;
			net_routine_3 = 0 ;
			net_srv_exit = 0 ;
			return ;
		}
		if( net_w.timer[0] < 540 && ( tk_sw_OK_ck() || net_cancel_ck() ) ){
			net_routine_2 = 2 ;
			net_routine_3 = 0 ;
			net_srv_exit = 0 ;
			return ;
		}
		break ;
	}
	search_move() ;
}

/* the screen faded out, then the mode's first step */
void lobby_act_04_02( void )
{
	Uint16 cmd ;

	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_CALLED :
			Acc_ChatMessage() ;
			break ;
		default :
			if( net_srv_exit ){
				net_mode_14_set() ;
				return ;
			} else net_cmd_other( &cmd ) ;
		}
	}
	switch( net_routine_3 ){
	case 0 :
		net_routine_3 ++ ;
		net_w.timer[0] = 0 ;
		dummy_fade_out( 0xff000000, 0, 20 ) ;
		break ;
	case 1 :
		if( ++ net_w.timer[0] >= 20 ){
			net_routine_3 ++ ;
			net_w.timer[0] = 0 ;
			net_wk_kill() ;
			net_reg_sel_init() ;
			search_move() ;
		}
		break ;
	case 2 :
		if( ++ net_w.timer[0] >= 20 ){
			net_routine_2 = 0 ;
			net_routine_3 = 0 ;
		}
		break ;
	}
}

/* back to the room's mode */
void lobby_act_04_03( void )
{
	Uint16 cmd ;

	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_CALLED :
			Acc_ChatMessage() ;
			break ;
		default :
			if( net_srv_exit ){
				net_mode_14_set() ;
				return ;
			} else net_cmd_other( &cmd ) ;
		}
	}
	net_routine_1 = 11 ;
	net_routine_2 = 1 ;
	net_routine_3 = 0 ;
	net_cursor = 0 ;
}

/* the answer to the fight, then the wait for a key or the time */
void lobby_act_04_04( void )
{
	Uint16 cmd ;

	switch( net_routine_3 ){
	case 0 :
		if( net_cmd_ck( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_CALLED :
			Acc_ChatMessage() ;
			break ;
		case NC_FIGHT_REQ :
			if( net_recv_6209() ){
				net_w.timer[0] = 600 ;
				net_routine_3 = 1 ;
				net_srv_ans = 2 ;
			} else {
				net_w.timer[0] = 600 ;
				net_routine_3 = 1 ;
				net_srv_ans = 1 ;
			}
			return ;
		default :
			if( net_srv_exit ){
				net_mode_14_set() ;
				return ;
			} else net_cmd_other( &cmd ) ;
		}
		break ;
	case 1 :
		if( net_cmd_ck( &cmd ) ){
			switch( cmd ){
			case NC_CALLED :
				Acc_ChatMessage() ;
				break ;
			default :
				if( net_srv_exit ){
					net_mode_14_set() ;
					return ;
				} else net_cmd_other( &cmd ) ;
			}
		}
		if( -- net_w.timer[0] >= 0 ){
			if( net_w.timer[0] >= 540 || !( tk_sw_OK_ck() || net_cancel_ck() ) ) break ;
		}
		if( net_srv_ans == 1 ) Move_PreferenceRoom() ;
		else {
			net_routine_2 = 0 ;
			net_routine_3 = 0 ;
			net_wk_kill() ;
			net_reg_sel_init() ;
			search_move() ;
		}
		net_srv_exit = 0 ;
		return ;
	default :
		break ;
	}
	search_move() ;
}

/* the screen faded out, then the mode's first step */
void lobby_act_04_05( void )
{
	Uint16 cmd ;

	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_CALLED :
			Acc_ChatMessage() ;
			break ;
		default :
			if( net_srv_exit ){
				net_mode_14_set() ;
				return ;
			} else net_cmd_other( &cmd ) ;
		}
	}
	switch( net_routine_3 ){
	case 0 :
		net_routine_3 ++ ;
		net_w.timer[0] = 0 ;
		dummy_fade_out( 0xff000000, 0, 20 ) ;
		break ;
	case 1 :
		if( ++ net_w.timer[0] >= 20 ){
			net_routine_3 ++ ;
			net_w.timer[0] = 0 ;
			net_wk_kill() ;
			net_reg_sel_init() ;
			search_move() ;
		}
		break ;
	case 2 :
		if( ++ net_w.timer[0] >= 20 ){
			net_routine_2 = 0 ;
			net_routine_3 = 0 ;
		}
		break ;
	}
}

/* modes 5 and 6: the kind of fight sent, the server's answer */
void lobby_act_05_00( void )
{
	Uint16 cmd ;

	switch( net_routine_3 ){
	case 0 :
		net_routine_3 ++ ;
		net_srv_exit = 0 ;
		if( net_routine_1 == 5 ){
			net_req.game = 1 ;
			net_req.req_kind = 2 ;
		} else {
			net_req.game = 1 ;
			net_req.req_kind = 3 ;
		}
		net_req.room = 1 ;
		net_send_6209() ;
		break ;
	case 1 :
		if( net_cmd_ck( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_LOBBY_PEOPLE :
			net_recv_6303() ;
			break ;
		case NC_FIGHT_REQ :
			if( net_ans_get() == 0 ){
				net_routine_2 ++ ;
				net_routine_3 = 0 ;
				net_send_6504_on() ;
				break ;
			} else {
				net_routine_1 = 1 ;
				net_routine_2 = 0 ;
				net_routine_3 = 0 ;
			}
			break ;
		default :
			if( net_srv_exit ) net_mode_14_set() ;
			else net_cmd_other( &cmd ) ;
			break ;
		}
		break ;
	}
}

/* waiting for a fight: the server's messages, the cursor, the fight asked for */
void lobby_act_05_01( void )
{
	Uint16 cmd ;

	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_LOBBY_PEOPLE :
			net_recv_6303() ;
			break ;
		case NC_MATCH :
			net_mode_16_set() ;
			break ;
		case NC_WAIT :
			if( net_ans_get() == 0 ) net_routine_3 = 1 ;
			else {
				net_routine_2 = 3 ;
				net_routine_3 = 0 ;
				net_w.timer[0] = 0 ;
			}
			break ;
		default :
			if( net_srv_exit ) net_mode_14_set() ;
			else net_cmd_other( &cmd ) ;
			break ;
		}
		return ;
	}
	if( net_trg_ck( KEY_LEFT ) && net_cursor ){
		net_cursor = 0 ;
		Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
	} else if( net_trg_ck( KEY_RIGHT ) && !net_cursor || net_trg_ck( KEY_MK ) && !net_cursor ){
		net_cursor = 1 ;
		Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
	} else if( net_trg_ck( 0x1010 ) && net_cursor && net_routine_3 ){
		net_send_6504_off() ;
		net_routine_2 = 2 ;
		net_routine_3 = 0 ;
		net_w.timer[0] = 0 ;
		Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
		net_stop_sel = 1 ;
	}
}

/* the fight asked for: the server's answer */
void lobby_act_05_02( void )
{
	Uint16 cmd ;

	if( net_cmd_ck( &cmd ) == 0 ) return ;
	switch( cmd ){
	case NC_LOBBY_PEOPLE :
		net_recv_6303() ;
		break ;
	case NC_MATCH :
		net_mode_16_set() ;
		break ;
	case NC_WAIT :
		if( net_ans_get() == 0 ){
			net_routine_2 = 3 ;
			net_routine_3 = 0 ;
			net_w.timer[0] = 0 ;
			net_stop_sel = 2 ;
		} else {
			net_routine_2 -- ;
			net_stop_sel = 0 ;
		}
		break ;
	default :
		if( net_srv_exit ) net_mode_14_set() ;
		else net_cmd_other( &cmd ) ;
		break ;
	}
}

/* the wait called off: the server told, its answer */
void lobby_act_05_03( void )
{
	Uint16 cmd ;

	switch( net_routine_3 ){
	case 0 :
		net_routine_3 ++ ;
		net_req.game = 1 ;
		net_req.req_kind = 0 ;
		net_req.room = 0 ;
		net_send_6209() ;
		break ;
	case 1 :
		if( net_cmd_ck( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_LOBBY_PEOPLE :
			net_recv_6303() ;
			break ;
		case NC_FIGHT_REQ :
			if( net_ans_get() == 0 ){
				net_routine_1 = 1 ;
				net_routine_2 = 0 ;
				net_routine_3 = 0 ;
			}
			return ;
		default :
			if( net_srv_exit ) net_mode_14_set() ;
			else net_cmd_other( &cmd ) ;
			break ;
		}
		break ;
	}
}

/* the line to the other side lost: mode 16 */
void net_mode_16_set( void )
{
	net_routine_1 = 16 ;
	net_routine_2 = 0 ;
	net_routine_3 = 0 ;
	net_game_cnt = net_win_cnt = net_lose_cnt = net_draw_cnt = 0 ;
	unk_8C26CA3C = 0 ;
}

/* mode 16: its steps */
void lobby_act_16( void )
{
	static void ( *net_16_jmp[] )( void ) = {
		net_match_20, lobby_act_16_01, lobby_act_16_02, lobby_act_16_03,
	} ;

	net_16_jmp[net_routine_2]() ;
}

/* the message that the line was lost, and its menu */
void net_match_20( void )
{
	Uint16 cmd ;

	net_routine_2 ++ ;
	net_cursor = 3 ;
	net_w.timer[0] = 600 ;
	net_choice_done = 0 ;
	net_wk_kill() ;
	tk_disp_dialog5( &net_cursor ) ;
	if( net_cmd_ck( &cmd ) ) net_cmd_other( &cmd ) ;
	if( net_srv_exit ) net_mode_14_set() ;
}

/* the menu: a choice, or the time up */
void lobby_act_16_01( void )
{
	Uint16 cmd ;

	net_w.timer[0] -- ;
	if( net_trg_ck( 0x1010 ) || net_w.timer[0] <= 0 ){
		net_routine_2 ++ ;
		net_choice_done = 1 ;
		Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
		net_send_6902( net_cursor ) ;
	} else if( net_trg_ck( KEY_LEFT ) ){
		if( net_cursor == 3 ){
			net_cursor = 1 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		} else if( net_cursor == 2 ){
			net_cursor = 3 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		}
	} else if( net_trg_ck( KEY_RIGHT ) ){
		if( net_cursor == 3 ){
			net_cursor = 2 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		} else if( net_cursor == 1 ){
			net_cursor = 3 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		}
	}
	if( net_cmd_ck( &cmd ) ) net_cmd_other( &cmd ) ;
	if( net_srv_exit ) net_mode_14_set() ;
}

/* the server's answers to the choice, then the screen faded out */
void lobby_act_16_02( void )
{
	Uint16 cmd ;

	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_SIDE :
			net_recv_6902() ;
			net_send_6903() ;
			break ;
		case NC_RIVAL :
			Acc_VsPlayerInfomation() ;
			net_send_6904() ;
			break ;
		case NC_RULES :
			net_recv_6904() ;
			net_send_6905() ;
			break ;
		case NC_FIGHT_TIME :
			net_recv_6905() ;
			net_my_side -- ;
			if( !net_my_side ){
				net_send_6906() ;
				break ;
			}
			net_routine_2 ++ ;
			net_w.timer[0] = 20 ;
			fade_set( 0xff000000, 20, 1 ) ;
			break ;
		case NC_DIAL_NO :
			net_recv_6906() ;
			net_routine_2 ++ ;
			net_w.timer[0] = 20 ;
			fade_set( 0xff000000, 20, 1 ) ;
			break ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
	}
	if( net_srv_exit ) net_mode_14_set() ;
}

/* after the fade, the network game's menu again */
void lobby_act_16_03( void )
{
	Uint16 cmd ;

	net_w.timer[0] -- ;
	if( net_w.timer[0] < 0 ){
		net_mode_15_set() ;
		net_wk_kill() ;
		vs_char_set() ;
		net_w.timer[0] = 20 ;
		fade_set( 0xff000000, 20, 0 ) ;
		return ;
	}
	if( net_cmd_ck( &cmd ) ) net_cmd_other( &cmd ) ;
	if( net_srv_exit ) net_mode_14_set() ;
}

/* the line to the server lost or a fight's call to answer: 1 when the step is taken over */
Sint32 net_call_ck( void )
{
	if( net_call || net_srv_mes_flag && net_call_ok ){
		net_call_main() ;
		return 1 ;
	}
	return 0 ;
}

/* the fight's call: a key, then its count */
void net_match_24( void )
{
	switch( net_call_step2 ){
	case 0 :
		if( net_win_ck( 0 ) == 0 ) return ;
		net_call_step2 ++ ;
		net_call_wait = 10 ;
		break ;
	case 1 :
		net_call_wait -- ;
		if( net_call_wait ) return ;
		net_call_step ++ ;
		net_call_step2 = 0 ;
		net_call_wait = 0 ;
		net_call_timer = 1800 ;
		break ;
	}
}

VEC3 net_sec_pos = { 498.0f, 140.0f, 1.0f } ;	/* where the seconds left are shown */

/* the fight's call: the server's messages, the choice and the seconds left */
void lobby_act_10_01( void )
{
	Uint16 cmd ;
	char buf[32] ;

	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_CALLED :
			Acc_ChatMessage() ;
			break ;
		case NC_ROOM_STATE :
			Acc_RoomStatus() ;
			break ;
		case NC_LOBBY_PEOPLE :
			net_recv_6303() ;
			break ;
		case NC_ROOM_PEOPLE :
			net_recv_6403() ;
			break ;
		default :
			if( net_srv_exit ){
				net_mode_14_set() ;
				return ;
			} else net_cmd_other( &cmd ) ;
		}
	}
	if( net_sel_move2( &net_win_ans, 2, SEL_LR_STOP ) ){
		Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
	} else if( net_trg_ck( KEY_MK ) && ( net_win_ans == 0 || net_win_ans == 1 ) ){
		net_win_ans = 2 ;
		Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
	}
	font_col_set( FONT_WHITE ) ;
	font_zoom_set( 1.0f, 1.0f ) ;
	sprintf( buf, "%2d", net_call_timer / 60 ) ;
	font_print( 498.0f, net_sec_pos.y, 858.0f, buf ) ;
	font_zoom_set( 1.0f, 1.0f ) ;
	net_call_timer -- ;
	if( net_call_timer <= 0 ){
		net_win_shut = 1 ;
		net_win_ans = 2 ;
	}
	if( net_trg_ck( 0x1010 ) || net_win_shut ){
		net_call_step ++ ;
		net_win_decided = 1 ;
		net_w.timer[0] = 16 ;
		Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
	}
}

/* the fight's call answered, after the wait */
void net_match_26( void )
{
	net_w.timer[0] -- ;
	if( net_w.timer[0] < 0 ){
		net_win_decided = 0 ;
		if( !net_win_ans && !net_win_shut ){
			net_mode_16_set() ;
			net_cont_sent = 0 ;
			net_send_6708( 1 ) ;
		} else if( net_win_ans == 1 && !net_win_shut ){
			net_call_step = 4 ;
			net_call_step2 = 0 ;
			net_send_6708( 0 ) ;
		} else if( net_win_ans == 2 || net_win_shut ){
			net_call_step = 3 ;
			net_send_6708( 0 ) ;
		}
	}
}

/* a mode set up as it is entered */
void lobby_act_10_03( void )
{
	net_w.timer[0] = 0 ;
	net_call = 0 ;
	net_win_shut = 0 ;
	net_win_keys_on = 0 ;
	net_win_decided = 0 ;
	net_call_timer = 0 ;
	net_win_ans = 0 ;
	net_call_ans = 0 ;
	net_call_step = 0 ;
	net_call_step2 = 0 ;
	unk_8C26D24E = 0 ;
	unk_8C26D24F = 0 ;
	net_wk_kill() ;
	screen_init() ;
	switch( net_routine_1 ){
	case 1 :
		tk_dcon_in_junle() ;
		break ;
	case 2 :
		net_rooms_end() ;
		net_vs_room_obj() ;
		break ;
	case 11 :
		net_req_cnt = 0 ;
		net_send_6506() ;
		net_room_help_set() ;
		net_routine_4 = 0 ;
		net_routine_3 = 0 ;
		memset( net_kbd_text, 0, 128 ) ;
		net_send_6403( net_room_list[net_room_sel].no ) ;
		break ;
	case 3 :
		break ;
	case 4 :
	case 7 :
		net_reg_sel_init() ;
		search_move() ;
		break ;
	case 5 :
		break ;
	case 6 :
		break ;
	case 8 :
		Set_DispPrivateStatus() ;
		break ;
	case 13 :
		tk_dcon_junle_sel() ;
		break ;
	case 17 :
	case 18 :
	case 19 :
	case 20 :
		break ;
	case 21 :
		memset( &net_menu_wk, 0, sizeof( net_menu_wk ) ) ;
		nwSetMenu_LobbyTop( &net_menu_wk ) ;
		break ;
	case 24 :
		memset( &net_menu_wk, 0, sizeof( net_menu_wk ) ) ;
		net_menu_wk.sel_no = net_page_sel[1] ;
		nwSetMenu_DataBase( &net_menu_wk ) ;
		break ;
	case 22 :
		memset( &net_menu_wk, 0, sizeof( net_menu_wk ) ) ;
		net_news_kind_sel( &net_menu_wk ) ;
		break ;
	case 23 :
		memset( &net_menu_wk, 0, sizeof( net_menu_wk ) ) ;
		net_menu_wk.routine_0 = 1 ;
		nwSetChar_RulesAndRegulation( &net_menu_wk ) ;
		break ;
	case 25 :
		memset( &net_menu_wk, 0, sizeof( net_menu_wk ) ) ;
		nwSetMenu_DbRanking( &net_menu_wk ) ;
		break ;
	case 26 :
		memset( &net_menu_wk, 0, sizeof( net_menu_wk ) ) ;
		nwSetMenu_DbDownLoad( &net_menu_wk ) ;
		break ;
	case 27 :
		memset( &net_menu_wk, 0, sizeof( net_menu_wk ) ) ;
		nwSetMenu_BalloonMessage( &net_menu_wk ) ;
		break ;
	case 28 :
		net_routine_2 = 2 ;
		net_routine_3 = 0 ;
		memset( &net_menu_wk, 0, sizeof( net_menu_wk ) ) ;
		memset( net_list_title, 0, 0x300 ) ;
		memset( net_news_no, 0, 5 ) ;
		memset( net_news_titles, 0, 0x280 ) ;
		net_news_cnt = 0 ;
		nwSetMenu_Invitation( &net_menu_wk ) ;
		break ;
	}
}

/* the call from the other side: a key, then its count and the name checked */
void net_match_27( void )
{
	switch( net_call_step2 ){
	case 0 :
		if( net_win_ck( 0 ) == 0 ) return ;
		net_call_step2 ++ ;
		net_call_wait = 10 ;
		net_send_6708( 1 ) ;
		break ;
	case 1 :
		net_call_wait -- ;
		if( net_call_wait ) break ;
		net_call_step ++ ;
		net_call_step2 = 0 ;
		net_call_wait = 0 ;
		if( strncmp( net_riv_id, "CAPCOM", 6 ) ) net_win_ans = 0 ;
		else net_win_ans = 2 ;
		memcpy( net_target_id, net_riv_id, 6 ) ;
		break ;
	}
}

/* the call: the server's messages and the choice, then after the wait its answer */
void lobby_act_10x_01( void )
{
	Uint16 cmd ;

	switch( net_call_step2 ){
	case 0 :
		if( net_cmd_ck( &cmd ) ){
			switch( cmd ){
			case NC_CALLED :
				Acc_ChatMessage() ;
				break ;
			case NC_ROOM_STATE :
				Acc_RoomStatus() ;
				break ;
			case NC_ROOM_PEOPLE :
				net_recv_6403() ;
				break ;
			case NC_LOBBY_PEOPLE :
				net_recv_6303() ;
				break ;
			default :
				if( net_srv_exit ){
					net_mode_14_set() ;
					return ;
				} else net_cmd_other( &cmd ) ;
			}
		}
		if( strncmp( net_riv_id, "CAPCOM", 6 ) && net_sel_move2( &net_win_ans, 2, SEL_LR_STOP ) ){
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		} else if( net_trg_ck( KEY_MK ) && ( net_win_ans == 0 || net_win_ans == 1 ) ){
			net_win_ans = 2 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		}
		if( net_trg_ck( 0x1010 ) ){
			net_call_step2 ++ ;
			net_win_decided = 1 ;
			net_w.timer[0] = 16 ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
		}
		break ;
	case 1 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] >= 0 ) return ;
		net_win_decided = 0 ;
		switch( net_win_ans ){
		case 0 :
			net_call_step ++ ;
			net_call_step2 = 0 ;
			break ;
		case 1 :
			net_call_step = 6 ;
			net_call_step2 = 0 ;
			break ;
		case 2 :
			net_match_8() ;
			break ;
		}
		break ;
	}
}

/* the server's messages, then a short wait */
void lobby_act_10x_02( void )
{
	Uint16 cmd ;

	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_CALLED :
			Acc_ChatMessage() ;
			break ;
		case NC_ROOM_STATE :
			Acc_RoomStatus() ;
			break ;
		case NC_ROOM_PEOPLE :
			net_recv_6403() ;
			break ;
		case NC_LOBBY_PEOPLE :
			net_recv_6303() ;
			break ;
		default :
			if( net_srv_exit ){
				net_mode_14_set() ;
				return ;
			} else net_cmd_other( &cmd ) ;
		}
	}
	switch( net_call_step2 ){
	case 0 :
		net_call_step2 ++ ;
		net_w.timer[0] = 12 ;
		break ;
	case 1 :
		if( -- net_w.timer[0] > 0 ) break ;
		net_call_step ++ ;
		net_call_step2 = 0 ;
		net_win_ans = 0 ;
		net_reg_sel_init() ;
		message_move() ;
		break ;
	}
}

/* the server's messages */
void lobby_act_10x_03( void )
{
	Uint16 cmd ;

	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_CALLED :
			Acc_ChatMessage() ;
			break ;
		case NC_ROOM_STATE :
			Acc_RoomStatus() ;
			break ;
		case NC_ROOM_PEOPLE :
			net_recv_6403() ;
			break ;
		case NC_LOBBY_PEOPLE :
			net_recv_6303() ;
			break ;
		default :
			if( net_srv_exit ){
				net_mode_14_set() ;
				return ;
			} else net_cmd_other( &cmd ) ;
		}
	}
	message_move() ;
}

/* the answer to the call, then the wait for a key or the time */
void lobby_act_10x_04( void )
{
	Uint16 cmd ;

	switch( net_call_step2 ){
	case 0 :
		if( net_cmd_ck( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_CALL :
			if( net_recv_6707() ){
				net_call_step2 ++ ;
				net_srv_ans = 2 ;
				net_w.timer[0] = 300 ;
			} else {
				net_call_step2 ++ ;
				net_srv_ans = 1 ;
				net_w.timer[0] = 300 ;
			}
			return ;
		case NC_CALLED :
			Acc_ChatMessage() ;
			break ;
		case NC_ROOM_STATE :
			Acc_RoomStatus() ;
			break ;
		case NC_ROOM_PEOPLE :
			net_recv_6403() ;
			break ;
		case NC_LOBBY_PEOPLE :
			net_recv_6303() ;
			break ;
		default :
			if( net_srv_exit ){
				net_mode_14_set() ;
				return ;
			} else net_cmd_other( &cmd ) ;
		}
		break ;
	case 1 :
		if( net_cmd_ck( &cmd ) ){
			switch( cmd ){
			case NC_CALLED :
				Acc_ChatMessage() ;
				break ;
			case NC_ROOM_STATE :
				Acc_RoomStatus() ;
				break ;
			case NC_LOBBY_PEOPLE :
				net_recv_6303() ;
				break ;
			case NC_ROOM_PEOPLE :
				net_recv_6403() ;
				break ;
			default :
				if( net_srv_exit ){
					net_mode_14_set() ;
					return ;
				} else net_cmd_other( &cmd ) ;
			}
		}
		if( -- net_w.timer[0] < 0 ){
			net_call_step ++ ;
			net_call_step2 = 0 ;
			net_srv_exit = 0 ;
			if( net_srv_ans == 1 ) net_match_8() ;
			return ;
		}
		if( net_w.timer[0] < 240 && ( tk_sw_OK_ck() || net_cancel_ck() ) ){
			net_call_step ++ ;
			net_call_step2 = 0 ;
			net_srv_exit = 0 ;
			if( net_srv_ans == 1 ) net_match_8() ;
			return ;
		}
		break ;
	}
	message_move() ;
}

/* the server's messages, then the screen faded out */
void lobby_act_10x_05( void )
{
	Uint16 cmd ;

	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_CALLED :
			Acc_ChatMessage() ;
			break ;
		case NC_ROOM_STATE :
			Acc_RoomStatus() ;
			break ;
		case NC_ROOM_PEOPLE :
			net_recv_6403() ;
			break ;
		case NC_LOBBY_PEOPLE :
			net_recv_6303() ;
			break ;
		default :
			if( net_srv_exit ){
				net_mode_14_set() ;
				return ;
			} else net_cmd_other( &cmd ) ;
		}
	}
	switch( net_call_step2 ){
	case 0 :
		net_call_step2 ++ ;
		net_w.timer[0] = 0 ;
		break ;
	case 1 :
		if( ++ net_w.timer[0] < 20 ) return ;
		net_call_step2 ++ ;
		net_w.timer[0] = 0 ;
		net_wk_kill() ;
		net_reg_sel_init() ;
		message_move() ;
		break ;
	case 2 :
		if( ++ net_w.timer[0] >= 20 ){
			net_call_step = 3 ;
			net_call_step2 = 0 ;
		}
		break ;
	}
}

/* the name asked about: kept off or let on, with its messages */
void lobby_act_10x_06( void )
{
	Uint16 cmd ;

	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_CALLED :
			Acc_ChatMessage() ;
			break ;
		case NC_ROOM_STATE :
			Acc_RoomStatus() ;
			break ;
		case NC_ROOM_PEOPLE :
			net_recv_6403() ;
			break ;
		case NC_LOBBY_PEOPLE :
			net_recv_6303() ;
			break ;
		default :
			net_cmd_other( &cmd ) ;
		}
	}
	switch( net_call_step2 ){
	case 0 :
		net_call_step2 ++ ;
		net_call_ans = 1 ;
		net_w.timer[0] = 32 ;
		if( net_call == 1 ) tk_disp_dialog2( 96, &net_call_ans ) ;
		else tk_disp_dialog2( 93, &net_call_ans ) ;
		break ;
	case 1 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] < 0 ) net_call_step2 ++ ;
		break ;
	case 2 :
		if( net_sel_move2( &net_call_ans, 1, SEL_UD_STOP ) ){
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		} else if( net_trg_ck( KEY_MK ) && !net_call_ans ){
			net_call_ans = 1 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		}
		if( net_trg_ck( 0x1010 ) ){
			net_mes_decided = 1 ;
			net_call_step2 ++ ;
			net_w.timer[0] = 16 ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
		}
		break ;
	case 3 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] < 0 ){
			if( net_call_ans ){
				net_match_8() ;
				break ;
			}
			net_call_step2 = 4 ;
			net_w.timer[0] = 12 ;
			if( net_call == 1 ) net_mes_answer( 96 ) ;
			else net_mes_answer( 93 ) ;
			if( ( net_call == 1 ? net_name_list_add( net_refuse_list_1, net_riv_id ) : net_name_list_add( net_refuse_list_2, net_riv_id ) ) == 0 ) break ;
			net_call_step2 = 5 ;
		}
		break ;
	case 4 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] ) break ;
		net_call_step2 = 6 ;
		net_w.timer[0] = 332 ;
		if( net_call == 1 ) tk_disp_dialog( 97 ) ;
		else tk_disp_dialog( 94 ) ;
		break ;
	case 5 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] ) break ;
		net_call_step2 ++ ;
		net_w.timer[0] = 332 ;
		tk_disp_dialog( 111 ) ;
		break ;
	case 6 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] < 0 || net_w.timer[0] < 298 && net_trg_ck( 0x1030 ) ) net_match_8() ;
		break ;
	}
}

/* the call sent: a key, then the seconds left shown */
void lobby_act_10xx_00( void )
{
	char buf[32] ;

	switch( net_call_step2 ){
	case 0 :
		net_call_step2 ++ ;
		fight_appear() ;
		net_send_6706( 0 ) ;
		break ;
	case 1 :
		if( net_win_ck( 0 ) == 0 ) return ;
		net_call_step2 ++ ;
		net_call_wait = 600 ;
		break ;
	case 2 :
		net_call_wait -- ;
		if( net_call_wait == 0 ){
			net_call_step ++ ;
			net_call_step2 = 0 ;
			net_call_wait = 0 ;
			net_win_ans = 0 ;
		}
		font_col_set( FONT_WHITE ) ;
		font_zoom_set( 1.0f, 1.0f ) ;
		sprintf( buf, "%2d", net_call_wait / 60 ) ;
		font_print( 498.0f, net_sec_pos.y, 858.0f, buf ) ;
		font_zoom_set( 1.0f, 1.0f ) ;
		break ;
	}
}

/* the call sent: the server's messages and the choice, then after the wait the mode set up again */
void net_match_35( void )
{
	Uint16 cmd ;

	switch( net_call_step2 ){
	case 0 :
		if( net_cmd_ck( &cmd ) ){
			switch( cmd ){
			case NC_CALLED :
				Acc_ChatMessage() ;
				break ;
			case NC_ROOM_STATE :
				Acc_RoomStatus() ;
				break ;
			case NC_ROOM_PEOPLE :
				net_recv_6403() ;
				break ;
			case NC_LOBBY_PEOPLE :
				net_recv_6303() ;
				break ;
			default :
				net_cmd_other( &cmd ) ;
			}
		}
		if( net_sel_move2( &net_win_ans, 1, SEL_LR_STOP ) ){
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		} else if( net_trg_ck( KEY_MK ) && !net_win_ans ){
			net_win_ans = 1 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		}
		if( net_trg_ck( 0x1010 ) && net_win_ans == 1 ){
			net_call_step2 ++ ;
			net_win_decided = 1 ;
			net_w.timer[0] = 16 ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
		}
		break ;
	case 1 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] < 0 ){
			net_win_decided = 0 ;
			net_send_6706( 1 ) ;
			net_srv_mes_flag = 0 ;
			lobby_act_10_03() ;
		}
		break ;
	}
}

/* both lists of names cleared */
void net_name_list_clear( void )
{
	memset( net_refuse_list_2, 0, sizeof( net_refuse_list_2 ) ) ;
	memset( net_refuse_list_1, 0, sizeof( net_refuse_list_1 ) ) ;
}

/* 1 when the name is on the list */
Sint32 net_name_list_ck( char list[][32], char *name )
{
	int i ;

	for( i = 0 ; i < 30 ; i ++ ){
		if( list[i][0] ){
			if( strncmp( list[i], name, 6 ) == 0 ) return 1 ;
		}
	}
	return 0 ;
}

/* the name put on the list: 1 when it is full */
Sint32 net_name_list_add( char list[][32], char *name )
{
	int i ;

	for( i = 0 ; i < 30 ; i ++ ){
		if( list[i][0] == 0 ){
			strcpy( list[i], name ) ;
			return 0 ;
		}
	}
	return 1 ;
}

/* mode 8: the step to the help */
void lobby_act_08_00( void )
{
	net_routine_2 ++ ;
	net_wk_kill() ;
	Set_DispPrivateStatus() ;
}

/* mode 8: the help shown until A or B is pressed */
void lobby_act_08_01( void )
{
	Uint16 cmd ;

	if( net_call_ck() ) return ;
	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_CALL_ANS :
			net_recv_6708() ;
			return ;
		default :
			net_cmd_other( &cmd ) ;
		}
	}
	if( Task_bar_ck() ) return ;
	if( net_trg_ck( 0x1010 ) ){
		net_routine_2 ++ ;
		net_sel_done = 1 ;
		net_w.timer[0] = 16 ;
		Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
	} else if( net_trg_ck( KEY_MK ) ){
		net_routine_2 ++ ;
		net_w.timer[0] = 16 ;
		Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
	}
}

/* mode 8: after the wait, mode 1 */
void lobby_act_08_02( void )
{
	Scrap_RecvData() ;
	if( -- net_w.timer[0] == 0 ){
		net_routine_1 = 1 ;
		net_routine_2 = 0 ;
		net_routine_3 = 0 ;
		net_w.timer[0] = 0 ;
	}
}

/* the way out of the network game: asked, the line closed, the music and the screen faded */
void lobby_act_09_00( void )
{
	net_exit_flag = 1 ;
	Scrap_RecvData() ;
	switch( net_routine_4 ){
	case 0 :
		net_routine_4 ++ ;
		net_routine_3 = 0 ;
		net_timer = 1 ;
		screen_init() ;
		tk_disp_dialog2( 33, &net_timer ) ;
		net_w.timer[0] = 0 ;
	case 1 :
		if( net_w.timer[0] ++ < 32 ) break ;
		net_routine_4 ++ ;
	case 2 :
		if( net_trg_ck( 0x1010 ) ){
			net_mes_decided = 1 ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			if( net_timer == 0 ){
				net_routine_4 ++ ;
				break ;
			}
			net_routine_0 = net_back_routine_0 ;
			net_routine_1 = net_back_routine_1 ;
			net_routine_2 = net_back_routine_2 ;
			net_routine_3 = net_back_routine_3 ;
			net_routine_4 = 0 ;
			net_routine_5 = 0 ;
			net_menu3_ans = 0 ;
			net_mes_answer( 33 ) ;
			break ;
		}
		if( net_trg_ck( KEY_MK ) ){
			Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			net_routine_0 = net_back_routine_0 ;
			net_routine_1 = net_back_routine_1 ;
			net_routine_2 = net_back_routine_2 ;
			net_routine_3 = net_back_routine_3 ;
			net_routine_4 = 0 ;
			net_routine_5 = 0 ;
			net_menu3_ans = 0 ;
			net_mes_answer( 33 ) ;
			break ;
		}
		net_sel_move( &net_timer, 1, SEL_UD_STOP ) ;
		break ;
	case 3 :
		net_routine_4 ++ ;
		screen_init() ;
		if( net_lost_why == 0 ){
			net_w.timer[0] = 20 ;
			net_bgm_fade_out( 30, 0 ) ;
			fade_set( 0xffffffff, 20, 1 ) ;
		} else {
			net_w.timer[0] = 1 ;
			sdStrVolumeSetN( 0 ) ;
		}
		net_bgm_on = 0 ;
	case 4 :
		if( -- net_w.timer[0] > 0 ) break ;
		net_routine_4 ++ ;
		net_wk_kill() ;
		back_color_set( 1 ) ;
		net_line_close_set() ;
		break ;
	case 5 :
		net_routine_4 ++ ;
		if( !net_lost_why ){
			net_dial_left = 10 ;
			break ;
		}
		net_dial_left = 600 ;
		dummy_fade_in( 0xff000000, 0, 20 ) ;
		tk_bg_set() ;
		Set_ErrorDialog( net_lost_why ) ;
		break ;
	case 6 :
		if( net_line_close_ck() ) net_routine_4 ++ ;
		break ;
	case 7 :
		if( net_lost_why == 0 ){
			net_routine_0 = 16 ;
			net_routine_1 = 0 ;
			net_routine_2 = 0 ;
			net_routine_3 = 0 ;
			net_routine_4 = 0 ;
			back_color_set( 1 ) ;
			net_conn_stat = -11 ;
			break ;
		}
		if( net_trg_ck( 0x1010 ) ){
			net_routine_4 ++ ;
			net_w.timer[0] = 20 ;
			fade_set( 0xffffffff, 20, 1 ) ;
		}
		break ;
	case 8 :
		if( -- net_w.timer[0] > 0 ) break ;
		net_routine_0 = 16 ;
		net_routine_1 = 0 ;
		net_routine_2 = 0 ;
		net_routine_3 = 0 ;
		net_routine_4 = 0 ;
		net_conn_stat = -9 ;
		net_lost_why = 0 ;
		back_color_set( 1 ) ;
		break ;
	}
}

/* the network game closed, step by step: 1 when it is */
int net_exit_ck( void )
{
	net_exit_flag = 1 ;
	if( !net_line_up ){
		if( modem_finish() == 0 ){
			net_exit_flag = 0 ;
			return 1 ;
		} else return 0 ;
	}
	switch( net_exit_step ){
	case 0 :
		net_exit_step ++ ;
		net_line_close_set() ;
		break ;
	case 1 :
		if( net_line_close_ck() ) net_exit_step ++ ;
		break ;
	case 2 :
		if( modem_finish() == 0 ) net_exit_step ++ ;
		break ;
	case 3 :
		net_exit_flag = 0 ;
		return 1 ;
	}
	return 0 ;
}

/* the line's closing started */
void net_line_close_set( void )
{
	net_close_ck_step = 0 ;
	net_line_close_step = 0 ;
}

/* the line closed, step by step: 1 when it is */
Sint32 net_line_close_ck( void )
{
	Sint32 ret = 0 ;

	net_exit_flag = 1 ;
	switch( net_close_ck_step ){
	case 0 :
		net_close_ck_step ++ ;
		sdStreamStopN() ;
		break ;
	case 1 :
		net_close_ck_step ++ ;
		net_send_6002() ;
		break ;
	case 2 :
		net_close_ck_step ++ ;
		net_timer = 60 ;
		sock_close( net_sock ) ;
		break ;
	case 3 :
		if( -- net_timer < 0 ){
			net_close_ck_step ++ ;
			net_line_close_step = 0 ;
		}
		break ;
	case 4 :
		if( ppp_close() ){
			sdStreamStopN() ;
			ret = 1 ;
		}
		break ;
	}
	return ret ;
}

/* back to mode 9's second step */
void net_mode_9_1_set( void )
{
	net_wk_kill() ;
	net_kbd_open = 0 ;
	net_routine_1 = 9 ;
	net_routine_2 = 1 ;
	net_routine_3 = 0 ;
	net_routine_4 = 0 ;
	net_routine_5 = 0 ;
}

/* the server asked, its answer; or a message, then back to the steps kept */
void lobby_act_09_01( void )
{
	Uint16 cmd ;

	switch( net_routine_3 ){
	case 0 :
		net_routine_3 ++ ;
		net_send_6208() ;
		break ;
	case 1 :
		if( net_cmd_ck( &cmd ) == 0 ) break ;
		switch( cmd ){
		case 0x6208 :
			if( net_ans_get() == 0 ){
				net_routine_1 = 21 ;
				net_routine_2 = 3 ;
				net_routine_3 = 0 ;
				net_menu3_ans = 0 ;
			} else {
				net_line_lost_set( 2 ) ;
			}
			return ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
		break ;
	case 2 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] < 0 ){
			net_routine_3 ++ ;
			net_w.timer[0] = 12 ;
			net_mes_answer( 20 ) ;
		}
		break ;
	case 3 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] < 0 ){
			net_routine_0 = net_back_routine_0 ;
			net_routine_1 = net_back_routine_1 ;
			net_routine_2 = net_back_routine_2 ;
			net_routine_3 = net_back_routine_3 ;
			net_routine_4 = 0 ;
			net_routine_5 = 0 ;
			net_menu3_ans = 0 ;
		}
		break ;
	}
}

/* back to mode 9's third step: 0 the screen cleared */
void net_mode_9_2_set( Uint8 a )
{
	if( a == 0 ){
		net_wk_kill() ;
		net_menu_return = 0 ;
	} else {
		net_menu_return = 1 ;
	}
	net_kbd_open = 0 ;
	net_routine_1 = 9 ;
	net_routine_2 = 2 ;
	net_routine_3 = 0 ;
	net_routine_4 = 0 ;
	net_routine_5 = 0 ;
}

/* the server asked, its answer; or a message, then back to the steps kept */
void lobby_act_09_02( void )
{
	Uint16 cmd ;

	switch( net_routine_3 ){
	case 0 :
		net_routine_3 ++ ;
		net_send_6208() ;
		break ;
	case 1 :
		if( net_cmd_ck( &cmd ) == 0 ) break ;
		switch( cmd ){
		case 0x6208 :
			if( net_ans_get() == 0 ){
				net_routine_1 = 13 ;
				net_routine_2 = 5 ;
				net_routine_3 = 0 ;
				net_menu3_ans = 0 ;
			} else {
				net_line_lost_set( 2 ) ;
			}
			return ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
		break ;
	case 2 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] < 0 ){
			net_routine_3 ++ ;
			net_w.timer[0] = 12 ;
			net_mes_answer( 20 ) ;
		}
		break ;
	case 3 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] < 0 ){
			net_routine_0 = net_back_routine_0 ;
			net_routine_1 = net_back_routine_1 ;
			net_routine_2 = net_back_routine_2 ;
			net_routine_3 = net_back_routine_3 ;
			net_routine_4 = 0 ;
			net_routine_5 = 0 ;
			net_menu3_ans = 0 ;
		}
		break ;
	}
}

/* the way out of the network game, or the server asked */
void net_match_40( void )
{
	if( !net_routine_2 ) lobby_act_09_00() ;
	else if( net_routine_2 == 1 ) lobby_act_09_01() ;
	else lobby_act_09_02() ;
}

/* mode 14: the call or the line given up, its work cleared */
void net_mode_14_set( void )
{
	net_routine_1 = 14 ;
	net_routine_2 = 0 ;
	net_routine_3 = 0 ;
	net_call = 0 ;
	net_srv_exit = 0 ;
	net_win_shut = 0 ;
	net_win_keys_on = 0 ;
	net_win_decided = 0 ;
	net_call_timer = 0 ;
	net_win_ans = 0 ;
	net_call_ans = 0 ;
	net_call_step = 0 ;
	net_call_step2 = 0 ;
	unk_8C26D24E = 0 ;
	unk_8C26D24F = 0 ;
}

/* mode 14: the music stopped and the screen faded out */
void lobby_act_14_00( void )
{
	net_routine_2 ++ ;
	sdStrVolumeSetN( 0 ) ;
	net_bgm_on = 0 ;
	fade_set( 0xff000000, 1, 1 ) ;
}

/* the message that the line was lost, faded in */
void lobby_act_14_01( void )
{
	net_routine_2 ++ ;
	net_timer = 0 ;
	net_wk_kill() ;
	tk_bg_set() ;
	tk_disp_dialog( 74 ) ;
	net_w.timer[0] = 20 ;
	fade_set( 0xff000000, 20, 0 ) ;
}

/* the message shown until the time or a key */
void net_match_43( void )
{
	if( net_timer ++ >= 600 || net_timer >= 152 && net_trg_ck( 0x1030 ) ){
		net_routine_2 ++ ;
		net_w.timer[0] = 20 ;
		dummy_fade_out( 0xff000000, 0, 20 ) ;
	}
}

/* after the fade, back to the room's menu with its music */
void lobby_act_14_03( void )
{
	if( -- net_w.timer[0] ) return ;
	if( net_cont_sent ) To_tournament_reentry( 3 ) ;
	else {
		net_mode_9_1_set() ;
		net_bgm_on = 1 ;
		net_tour_bgm = 0 ;
		bgm_load( BGM_MENU ) ;
	}
}

/* mode 15: the network game left */
void net_mode_15_set( void )
{
	net_routine_1 = 15 ;
	net_routine_2 = 0 ;
	net_routine_3 = 0 ;
	net_routine_4 = 0 ;
	net_routine_5 = 0 ;
	net_redial_step = 0 ;
	net_timer = 300 ;
}

/* mode 15: the music faded, then the network game's work reset */
void lobby_act_15( void )
{
	Scrap_RecvData() ;
	switch( net_routine_3 ){
	case 0 :
		if( -- net_timer >= 0 ) break ;
		net_routine_3 ++ ;
		net_timer = 15 ;
		net_bgm_fade_out2( 15, 0 ) ;
		net_bgm_on = 0 ;
	case 1 :
		if( -- net_timer >= 0 ) break ;
		if( !net_cont_sent ){
			net_tour_bgm = 0 ;
			bgm_load( BGM_MENU ) ;
			sdStrVolumeSetN( 0 ) ;
		}
		/* the network game cleared, block by block: its steps, the call, the scores, the rival */
		net_routine_0 = 4 ;
		net_redial_step = 0 ;
		net_routine_5 = 0 ;
		net_routine_4 = 0 ;
steps :
		net_routine_3 = 0 ;
		net_routine_2 = 0 ;
		net_routine_1 = 0 ;
call :
		net_call = 0 ;
		net_send_6002() ;
		net_end_code = 1 ;
		net_draw_cnt = 0 ;
		net_lose_cnt = 0 ;
		net_win_cnt = 0 ;
		net_game_cnt = 0 ;
rival :
		unk_8C26CA3C = 0 ;
		net_other_set( net_riv_data ) ;
		net_rule_set( net_rules ) ;
		net_game_max_set() ;
		break ;
	}
}

/* "entries open" shown while the entries are taken */
void net_entry_open_disp( void )
{
	font_zoom_set( 1.0f, 1.0f ) ;
	font_col_set( 16 ) ;
	if( net_entry_state ) font_print( 394.0f, 48.0f, 858.0f, "エントリー受付中" ) ;
	font_zoom_set( 1.0f, 1.0f ) ;
}

/* the entry's work cleared, then the entry's first step */
void lobby_act_17_00( void )
{
	Scrap_RecvData() ;
	net_routine_2 ++ ;
	net_wk_kill() ;
	memset( net_tour_entry, 0, sizeof( net_tour_entry ) ) ;
	memset( net_draw_round_2, 0, sizeof( net_draw_round_2 ) ) ;
	memset( net_draw_round_3, 0, sizeof( net_draw_round_3 ) ) ;
	memset( net_draw_buf, 0, sizeof( net_draw_buf ) ) ;
	memset( net_entry_list, 0, sizeof( net_entry_list ) ) ;
	memset( net_tour_text, 0, sizeof( net_tour_text ) ) ;
	memset( net_entry_text, 0, sizeof( net_entry_text ) ) ;
	net_cursor = 0 ;
	net_sel_done = 0 ;
	net_draw_made = 0 ;
	net_tour_entered = 0 ;
	net_draw_on = 0 ;
	net_tour_bgm = 0 ;
	net_entry_req_no = 1 ;
	net_entry_got = 0 ;
	net_entry_page = 0 ;
	switch( net_entry_state ){
	case 0 :
	case 1 :
		net_send_700d() ;
		tk_tournament_entrance() ;
		break ;
	case 2 :
	case 3 :
		net_mode_20_set() ;
		break ;
	}
}

/* the entry: the server's messages */
void net_match_47( void )
{
	Uint16 cmd ;

	net_entry_open_disp() ;
	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_TOUR_TEXT :
			net_recv_700d() ;
			net_send_700e() ;
			break ;
		case NC_ENTRY_TEXT :
			net_recv_700e() ;
			net_routine_2 ++ ;
			break ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
	}
}

/* the entry: its list asked for, or its menu */
void lobby_act_17_02( void )
{
	net_entry_open_disp() ;
	if( net_entry_state == 1 ){
		net_routine_2 ++ ;
		Send_Req_TrEntryList( net_entry_req_no ) ;
	} else {
		net_routine_2 += 2 ;
		Send_Req_TournamentStatus() ;
	}
}

/* the entry: the list's pages taken from the server */
void lobby_act_17_03( void )
{
	Uint16 cmd ;

	net_entry_open_disp() ;
	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_ENTRY_NO :
			net_recv_7008( 0 ) ;
			net_entry_req_no ++ ;
			net_entry_got ++ ;
			if( net_entry_req_no > net_entry_cnt || net_entry_got > 7 ) net_routine_2 ++ ;
			else net_routine_2 -- ;
			break ;
		case NC_ENTRY_PAGE :
			net_recv_7013( 0 ) ;
			break ;
		case NC_ENTRY_STATE :
			net_recv_7006() ;
			if( net_entry_state == 0 ) To_TournamentFailure() ;
			return ;
		case NC_GALLERY :
			net_recv_7011() ;
			net_mode_20_set() ;
			return ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
	}
}

/* the entry's menu: the server's messages, the choice, the keys and the keyboard */
void lobby_act_17_04( void )
{
	Uint16 cmd ;
	Uint8 kind ;

	net_entry_open_disp() ;
	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_ENTRY_PAGE :
			net_recv_7013( 0 ) ;
			break ;
		case NC_ENTRY_STATE :
			kind = net_entry_state ;
			net_recv_7006() ;
			if( kind == 1 && net_entry_state == 0 ){
				To_TournamentFailure() ;
			} else if( kind == 0 && net_entry_state == 1 ){
				net_entry_req_no = 1 ;
				net_entry_got = 0 ;
				net_entry_page = 0 ;
				net_routine_2 = 2 ;
				net_routine_3 = 0 ;
				memset( net_entry_list, 0, sizeof( net_entry_list ) ) ;
			} else if( net_entry_state == 2 ){
				net_mode_20_set() ;
			}
			return ;
		case NC_GALLERY :
			net_recv_7011() ;
			net_mode_20_set() ;
			return ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
	}
	switch( net_cursor ){
	case 0 :
		if( tk_sw_OK_ck() ){
			net_sel_done = 1 ;
			net_w.timer[0] = 20 ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			if( net_entry_state == 0 ){
				net_routine_2 = 8 ;
				net_routine_3 = 0 ;
				net_keep_no = 104 ;
				net_timer = 0 ;
				tk_disp_dialog( 104 ) ;
			} else {
				net_send_7001() ;
				net_routine_2 += 2 ;
				net_routine_3 = 0 ;
			}
		} else if( net_cancel_ck() ){
			net_cursor = 1 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
		} else if( net_trg_ck( KEY_RIGHT ) || net_kbd.key == PDD_KEYUS_RIGHT || net_kbd.key == PDD_KEYUS_TAB && !( net_kbd.shift & KB_SHIFT ) ){
			net_cursor = 1 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		} else if( net_trg_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP || net_kbd.key == PDD_KEYUS_TAB && net_kbd.shift & KB_SHIFT ){
			net_cursor = 2 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		}
		break ;
	case 1 :
		if( tk_sw_OK_ck() ){
			net_sel_done = 1 ;
			net_w.timer[0] = 20 ;
			To_TournamentExit() ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
		} else if( net_trg_ck( KEY_LEFT ) || net_kbd.key == PDD_KEYUS_LEFT || net_kbd.key == PDD_KEYUS_TAB && net_kbd.shift & KB_SHIFT ){
			net_cursor = 0 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		} else if( net_trg_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP || net_kbd.key == PDD_KEYUS_TAB && !( net_kbd.shift & KB_SHIFT ) ){
			net_cursor = 2 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		}
		break ;
	case 2 :
		if( net_trg_ck( KEY_RIGHT ) || net_kbd.key == PDD_KEYUS_RIGHT ){
			if( net_entry_state == 1 ){
				if( ++ net_entry_page > net_entry_last_page ){
					net_entry_page = net_entry_last_page ;
					break ;
				}
				net_entry_req_no = net_entry_page * 8 + 1 ;
				net_entry_got = 0 ;
				net_routine_2 = 2 ;
				net_routine_3 = 0 ;
				memset( net_entry_list, 0, sizeof( net_entry_list ) ) ;
				Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
			}
		} else if( net_trg_ck( KEY_LEFT ) || net_kbd.key == PDD_KEYUS_LEFT ){
			if( net_entry_state == 1 ){
				if( -- net_entry_page < 0 ){
					net_entry_page = 0 ;
					break ;
				}
				net_entry_req_no = net_entry_page * 8 + 1 ;
				net_entry_got = 0 ;
				net_routine_2 = 2 ;
				net_routine_3 = 0 ;
				memset( net_entry_list, 0, sizeof( net_entry_list ) ) ;
				Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
			}
		} else if( net_cancel_ck() ){
			net_cursor = 1 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
		} else if( net_trg_ck( KEY_DOWN ) || net_kbd.key == PDD_KEYUS_DOWN || net_kbd.key == PDD_KEYUS_TAB && !( net_kbd.shift & KB_SHIFT ) ){
			net_cursor = 0 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
			return ;
		} else if( net_kbd.key == PDD_KEYUS_TAB && net_kbd.shift & KB_SHIFT ){
			net_cursor = 1 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		}
		break ;
	}
}

/* mode 17: the entry's message, kept from the mode it was called in */
void To_TournamentExit( void )
{
	net_keep_no = net_routine_1 ;
	net_routine_1 = 17 ;
	net_routine_2 = 5 ;
	net_routine_3 = 0 ;
	Send_Req_TournamentStatus() ;
}

/* mode 17: the mode called from shown, the server's messages */
void lobby_act_17_05( void )
{
	Uint16 cmd ;

	if( net_keep_no == 17 ) net_entry_open_disp() ;
	else if( net_keep_no == 18 ) DispTourLobbyString() ;
	else if( net_keep_no == 19 ) net_lobby_people_disp() ;
	else if( net_keep_no == 20 ) DispGalleryString() ;
	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_ENTRY_STATE :
			net_recv_7006() ;
			net_send_700c() ;
			Send_Req_TrEntryJoin() ;
			break ;
		case NC_LOBBY_MES :
			net_recv_700c() ;
			if( net_tour_bgm ){
				sdStrVolumeSetN( 0 ) ;
				net_bgm_on = 1 ;
				net_tour_bgm = 0 ;
				bgm_load( BGM_MENU ) ;
			}
			net_mode_9_2_set( 1 ) ;
			net_keep_no = 0 ;
			break ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
	}
}

/* the entry sent: the server's answer */
void lobby_act_17_06( void )
{
	Uint16 cmd ;

	net_entry_open_disp() ;
	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_ENTRY :
			switch( net_recv_7001_ans() ){
			case 1 :
				net_routine_2 = 8 ;
				net_routine_3 = 0 ;
				net_keep_no = 103 ;
				net_timer = 0 ;
				tk_disp_dialog( 103 ) ;
				break ;
			case 0 :
				net_entry_state = 1 ;
				net_routine_1 = 18 ;
				net_routine_2 = 0 ;
				net_routine_3 = 0 ;
				net_w.timer[0] = 0 ;
				return ;
			case 2 :
				net_routine_2 = 8 ;
				net_routine_3 = 0 ;
				net_keep_no = 105 ;
				net_timer = 0 ;
				tk_disp_dialog( 105 ) ;
				break ;
			case 3 :
				net_entry_state = 0 ;
				net_routine_2 = 8 ;
				net_routine_3 = 0 ;
				net_keep_no = 104 ;
				net_timer = 0 ;
				tk_disp_dialog( 104 ) ;
				break ;
			case 4 :
				break ;
			}
			Send_Req_TournamentStatus() ;
			break ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
	}
}

/* mode 18 */
void lobby_act_17_07( void )
{
	Scrap_RecvData() ;
	net_routine_1 = 18 ;
	net_routine_2 = 0 ;
	net_routine_3 = 0 ;
}

/* the entry's message: the server's messages, then after a key or the time the step it leads to */
void lobby_act_17_08( void )
{
	Uint16 cmd ;
	Uint8 kind ;

	net_entry_open_disp() ;
	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_ENTRY_PAGE :
			net_recv_7013( 0 ) ;
			break ;
		case NC_ENTRY_STATE :
			kind = net_entry_state ;
			net_recv_7006() ;
			if( kind == 1 && net_entry_state == 0 ){
				net_routine_3 = 2 ;
				net_w.timer[0] = 32 ;
				net_mes_answer( net_keep_no ) ;
			} else if( kind == 0 && net_entry_state == 1 ){
				net_routine_3 = 3 ;
				net_w.timer[0] = 32 ;
				net_mes_answer( net_keep_no ) ;
			} else if( net_entry_state == 2 ){
				net_routine_3 = 1 ;
				net_w.timer[0] = 32 ;
				net_mes_answer( net_keep_no ) ;
			}
			break ;
		case NC_GALLERY :
			net_recv_7011() ;
			net_routine_3 = 1 ;
			net_w.timer[0] = 32 ;
			net_mes_answer( net_keep_no ) ;
			break ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
	}
	switch( net_routine_3 ){
	case 0 :
		if( net_timer ++ >= 300 || net_timer >= 60 && ( tk_sw_OK_ck() || net_cancel_ck() ) ){
			net_routine_2 = 4 ;
			net_routine_3 = 0 ;
			net_mes_answer( net_keep_no ) ;
			Send_Req_TournamentStatus() ;
			net_sel_done = 0 ;
			net_keep_no = 0 ;
		}
		break ;
	case 1 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] == 0 ){
			net_mode_20_set() ;
			net_sel_done = 0 ;
			net_keep_no = 0 ;
		}
		break ;
	case 2 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] == 0 ){
			To_TournamentFailure() ;
			net_keep_no = 0 ;
			net_sel_done = 0 ;
		}
		break ;
	case 3 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] == 0 ){
			net_entry_req_no = 1 ;
			net_entry_got = 0 ;
			net_entry_page = 0 ;
			net_routine_2 = 2 ;
			net_routine_3 = 0 ;
			memset( net_entry_list, 0, sizeof( net_entry_list ) ) ;
			net_keep_no = 0 ;
			net_sel_done = 0 ;
		}
		break ;
	}
}

/* mode 17's ninth step: the entries closed */
void To_TournamentFailure( void )
{
	net_routine_1 = 17 ;
	net_routine_2 = 9 ;
	net_routine_3 = 0 ;
	net_tour_entered = 0 ;
	kbd_exit() ;
	net_help_no = 0 ;
	net_sec_left = 0 ;
	net_timer = 0 ;
	tk_disp_dialog( 109 ) ;
}

/* the entries closed: the server's messages, the message, then back to the room */
void lobby_act_17_09( void )
{
	Uint16 cmd ;

	switch( net_routine_3 ){
	case 0 :
		Scrap_RecvData() ;
		net_routine_3 ++ ;
		net_w.timer[0] = 332 ;
		Send_Req_TournamentStatus() ;
		Send_Req_TrEntryJoin() ;
		break ;
	case 1 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] < 0 ) net_w.timer[0] = 0 ;
		if( net_cmd_ck( &cmd ) ){
			switch( cmd ){
			case NC_ENTRY_STATE :
				net_recv_7006() ;
				net_send_700c() ;
				break ;
			case NC_LOBBY_MES :
				net_recv_700c() ;
				net_routine_3 ++ ;
				break ;
			default :
				net_cmd_other( &cmd ) ;
				break ;
			}
		}
		break ;
	case 2 :
		Scrap_RecvData() ;
		net_w.timer[0] -- ;
		if( net_w.timer[0] < 0 || net_w.timer[0] < 240 && ( tk_sw_OK_ck() || net_cancel_ck() ) ){
			net_routine_3 ++ ;
			net_w.timer[0] = 32 ;
			net_mes_answer( 109 ) ;
		}
		break ;
	case 3 :
		Scrap_RecvData() ;
		net_w.timer[0] -- ;
		if( net_w.timer[0] <= 0 ) net_mode_9_2_set( 1 ) ;
		break ;
	}
}

/* mode 17's tenth step: the tournament closed */
void To_TournamentClose( void )
{
	net_routine_1 = 17 ;
	net_routine_2 = 10 ;
	net_routine_3 = 0 ;
	net_routine_4 = 0 ;
	net_routine_5 = 0 ;
	net_entry_state = 0 ;
	net_draw_made = 1 ;
	kbd_exit() ;
	net_help_no = 0 ;
	net_timer = 0 ;
	tk_disp_dialog( 107 ) ;
}

/* the tournament closed: the server's messages, the message, then back to the room with its music */
void lobby_act_17_10( void )
{
	Uint16 cmd ;

	switch( net_routine_3 ){
	case 0 :
		Scrap_RecvData() ;
		net_routine_3 ++ ;
		net_w.timer[0] = 332 ;
		Send_Req_TournamentStatus() ;
		Send_Req_TrEntryJoin() ;
		break ;
	case 1 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] < 0 ) net_w.timer[0] = 0 ;
		if( net_cmd_ck( &cmd ) ){
			switch( cmd ){
			case NC_ENTRY_STATE :
				net_recv_7006() ;
				net_send_700c() ;
				break ;
			case NC_LOBBY_MES :
				net_recv_700c() ;
				net_routine_3 ++ ;
				break ;
			default :
				net_cmd_other( &cmd ) ;
				break ;
			}
		}
		break ;
	case 2 :
		Scrap_RecvData() ;
		net_w.timer[0] -- ;
		if( net_w.timer[0] < 0 || net_w.timer[0] < 240 && ( tk_sw_OK_ck() || net_cancel_ck() ) ){
			net_routine_3 ++ ;
			net_w.timer[0] = 32 ;
			net_mes_answer( 107 ) ;
		}
		break ;
	case 3 :
		Scrap_RecvData() ;
		net_w.timer[0] -- ;
		if( net_w.timer[0] <= 0 ){
			if( net_tour_bgm ){
				sdStrVolumeSetN( 0 ) ;
				net_bgm_on = 1 ;
				net_tour_bgm = 0 ;
				bgm_load( BGM_MENU ) ;
			}
			net_mode_9_2_set( 1 ) ;
		}
		break ;
	}
}

/* the tournament's state shown */
void DispTourLobbyString( void )
{
	font_zoom_set( 1.0f, 1.0f ) ;
	font_col_set( 16 ) ;
	if( net_tour_entered ) font_print( 392.0f, 37.0f, 858.0f, "登録状況" ) ;
	else if( net_draw_on == 0 ) font_print( 392.0f, 37.0f, 858.0f, "エントリーリスト" ) ;
	font_zoom_set( 1.0f, 1.0f ) ;
}

/* the tournament: its work cleared, then its first page asked for */
void lobby_act_18_00( void )
{
	Scrap_RecvData() ;
	net_routine_2 = 2 ;
	net_routine_3 = 0 ;
	net_routine_4 = 0 ;
	net_routine_5 = 0 ;
	net_wk_kill() ;
	net_send_6305( 1 ) ;
	net_entry_req_no = 1 ;
	net_entry_got = 0 ;
	net_entry_page = 0 ;
	memset( net_entry_list, 0, sizeof( net_entry_list ) ) ;
	net_cursor = 0 ;
	net_sel_done = 0 ;
	net_tour_entered = 0 ;
	net_keep_no = 0 ;
	net_help_no = 0 ;
	chat_msg_clean() ;
	tk_tournament_lobby() ;
}

/* the tournament: back to its second step */
void lobby_act_18_01( void )
{
	net_routine_2 = 2 ;
}

/* the tournament: its list asked for */
void net_match_59( void )
{
	net_routine_2 ++ ;
	DispTourLobbyString() ;
	Send_Req_TrEntryList( net_entry_req_no ) ;
}

/* the tournament: the list's pages taken from the server */
void lobby_act_18_03( void )
{
	Uint16 cmd ;

	DispTourLobbyString() ;
	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_ENTRY_NO :
			net_recv_7008( 0 ) ;
			net_entry_req_no ++ ;
			net_entry_got ++ ;
			if( net_entry_req_no > net_entry_cnt || net_entry_got > 7 ) net_routine_2 ++ ;
			else net_routine_2 -- ;
			break ;
		case NC_ENTRY_PAGE :
			net_recv_7013( 0 ) ;
			break ;
		case NC_ENTRY_STATE :
			net_recv_7006() ;
			if( net_entry_state == 0 ) To_TournamentFailure() ;
			return ;
		case NC_GALLERY :
			net_recv_7011() ;
			To_TournamentStart() ;
			return ;
		case NC_CALLED :
			Acc_ChatMessage() ;
			break ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
	}
}

/* the tournament: the server's messages, then its table or its fights */
void lobby_act_18_04( void )
{
	Uint16 cmd ;

	DispTourLobbyString() ;
	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_ENTRY_PAGE :
			net_recv_7013( 0 ) ;
			break ;
		case NC_ENTRY_STATE :
			net_recv_7006() ;
			if( net_entry_state == 0 ) To_TournamentFailure() ;
			return ;
		case NC_GALLERY :
			net_recv_7011() ;
			To_TournamentStart() ;
			return ;
		case NC_CALLED :
			Acc_ChatMessage() ;
			break ;
		default :
			net_cmd_other( &cmd ) ;
		}
	}
	if( !net_tour_entered ){
		Ck_key_tour_schedule() ;
	} else {
		net_chat_disp() ;
		Ck_key_tour_chat() ;
	}
}

/* the tournament started: its music and its message */
void To_TournamentStart( void )
{
	net_routine_2 = 5 ;
	net_routine_3 = 0 ;
	net_routine_4 = 0 ;
	net_routine_5 = 0 ;
	kbd_exit() ;
	net_help_no = 0 ;
	net_sec_left = 0 ;
	net_tour_entered = 0 ;
	net_cursor = 0 ;
	sdStrVolumeSetN( 0 ) ;
	net_bgm_on = 1 ;
	net_tour_bgm = 1 ;
	bgm_load( BGM_SEL2 ) ;
	net_w.timer[0] = 152 ;
	tk_disp_dialog( 98 ) ;
}

/* the tournament started: its draw taken from the server, a page at a time */
void lobby_act_18_05( void )
{
	Uint16 cmd ;

	DispTourLobbyString() ;
	switch( net_routine_3 ){
	case 0 :
		Scrap_RecvData() ;
		net_w.timer[0] -- ;
		if( net_w.timer[0] > 0 ) break ;
		else {
			net_routine_3 ++ ;
			net_send_7002() ;
			break ;
		}
	case 1 :
		if( net_cmd_ck( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_MY_ENTRY :
			net_recv_7002() ;
			net_routine_3 ++ ;
			net_w.timer[0] = 12 ;
			net_mes_answer( 98 ) ;
			break ;
		default :
			net_cmd_other( &cmd ) ;
		}
		break ;
	case 2 :
		Scrap_RecvData() ;
		net_w.timer[0] -- ;
		if( net_w.timer[0] > 0 ) break ;
		else {
			net_routine_3 ++ ;
			net_draw_req_page = 1 ;
			net_send_700f( 1 ) ;
			net_w.timer[0] = 152 ;
			tk_disp_dialog( 99 ) ;
			break ;
		}
	case 3 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] < 0 ) net_w.timer[0] = 0 ;
		if( net_cmd_ck( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_DRAW_BLOCK :
			net_recv_700f() ;
			net_draw_req_page ++ ;
			if( net_draw_req_page > net_entry_cnt / 8 ){
				net_routine_3 ++ ;
				net_draw_on = 1 ;
				net_draw_block = net_my_entry.block ;
				net_draw_round = 1 ;
				Set_DispEntryPtr() ;
				set_tournament() ;
			} else {
				net_send_700f( net_draw_req_page ) ;
			}
			break ;
		default :
			net_cmd_other( &cmd ) ;
		}
		break ;
	case 4 :
		Scrap_RecvData() ;
		net_w.timer[0] -- ;
		if( net_w.timer[0] > 0 ) break ;
		else {
			net_routine_2 ++ ;
			net_routine_3 = 0 ;
			net_timer = 90 ;
			net_mes_answer( 99 ) ;
			break ;
		}
	}
}

/* the tournament started: after the message, its table */
void net_match_63( void )
{
	Scrap_RecvData() ;
	net_timer -- ;
	if( net_timer == 0 ){
		net_routine_2 ++ ;
		Send_Req_FightTournament() ;
	}
}

/* mode 18: the server's answer to the entry */
void lobby_act_18_07( void )
{
	Uint16 cmd ;

	if( net_cmd_ck( &cmd ) == 0 ) return ;
	switch( cmd ){
	case NC_MATCH :
		net_routine_2 ++ ;
		net_routine_3 = 0 ;
		kbd_exit() ;
		net_help_no = 0 ;
		net_timer = 0 ;
		tk_disp_dialog( 101 ) ;
		return ;
	case NC_TOUR_STATE :
		switch( net_recv_7003() ){
		case 1 :
		case 2 :
		case 4 :
			break ;
		case 0 :
			net_routine_2 ++ ;
			net_routine_3 = 0 ;
			kbd_exit() ;
			net_help_no = 0 ;
			net_timer = 0 ;
			tk_disp_dialog( 101 ) ;
			return ;
		case 3 :
			net_routine_2 += 2 ;
			net_routine_3 = 0 ;
			kbd_exit() ;
			net_help_no = 0 ;
			net_timer = 0 ;
			tk_disp_dialog( 100 ) ;
			return ;
		}
		break ;
	default :
		net_cmd_other( &cmd ) ;
		break ;
	}
}

/* mode 18: the entry refused, then back to the network game's menu */
void lobby_act_18_08( void )
{
	Uint16 cmd ;

	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_DRAW :
			net_recv_700a() ;
			break ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
	}
	switch( net_routine_3 ){
	case 0 :
		net_routine_3 ++ ;
		net_w.timer[0] = 152 ;
		break ;
	case 1 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] < 0 || net_w.timer[0] < 60 && net_trg_ck( 0x1030 ) ){
			net_routine_3 ++ ;
			net_w.timer[0] = 12 ;
			net_mes_answer( 101 ) ;
		}
		break ;
	case 2 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] <= 0 ) net_mode_16_set() ;
		break ;
	}
}

/* mode 18: the entry taken, then into the tournament's lobby */
void lobby_act_18_09( void )
{
	Uint16 cmd ;

	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_DRAW :
			net_recv_700a() ;
			break ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
	}
	if( net_timer ++ >= 180 || net_timer >= 60 && ( tk_sw_OK_ck() || net_cancel_ck() ) ){
		Send_Req_FightTournament() ;
		To_tournament_reentry( 1 ) ;
		net_mes_answer( 100 ) ;
	}
}

/* mode 19, the tournament's lobby, set up: 0 from the entry, 1 back from the draw, 2 to wait, 3 back
   from a fight */
void To_tournament_reentry( Uint8 mode )
{
	Scrap_RecvData() ;
	net_routine_1 = 19 ;
	net_routine_3 = 0 ;
	net_routine_4 = 0 ;
	net_routine_5 = 0 ;
	net_entry_req_no = 1 ;
	net_entry_got = 0 ;
	net_entry_page = 0 ;
	net_draw_round = 1 ;
	net_draw_block = 1 ;
	net_draw_place_cnt = 8 ;
	net_timer2 = 60 ;
	net_keep_no = 0 ;
	net_cursor = 0 ;
	net_sel_done = 0 ;
	net_draw_on = 1 ;
	net_tour_entered = 0 ;
	net_draw_made = 0 ;
	net_help_no = 0 ;
	chat_msg_clean() ;
	switch( mode ){
	case 0 :
		net_routine_2 = 0 ;
		Send_Req_PlazaEntry( 2 ) ;
		net_send_6305( 1 ) ;
		net_send_6303( 1 ) ;
		net_wk_kill() ;
		net_draw_round = net_tour_entry[net_my_entry.block - 1][net_my_entry.place - 1].round ;
		net_draw_block = net_draw_block_page( net_draw_round, net_my_entry.block ) ;
		Set_DispEntryPtr() ;
		set_tournament() ;
		tk_tournament_lobby() ;
		net_w.timer[0] = 20 ;
		fade_set( 0xff000000, 20, 0 ) ;
		break ;
	case 1 :
		net_routine_2 = 1 ;
		net_send_700a() ;
		net_send_6303( 1 ) ;
		net_draw_round = 1 ;
		net_draw_block = net_my_entry.block ;
		Set_DispEntryPtr() ;
		break ;
	case 2 :
		net_routine_2 = 6 ;
		break ;
	case 3 :
		net_routine_2 = 0 ;
		net_timer2 = 10 ;
		net_win_cnt = 1 ;
		Send_BattleResultTournament() ;
		net_send_6303( 1 ) ;
		net_wk_kill() ;
		net_draw_round = net_tour_entry[net_my_entry.block - 1][net_my_entry.place - 1].round ;
		net_draw_block = net_draw_block_page( net_draw_round, net_my_entry.block ) ;
		Set_DispEntryPtr() ;
		set_tournament() ;
		net_bgm_on = 1 ;
		net_tour_bgm = 1 ;
		bgm_load( BGM_SEL2 ) ;
		tk_tournament_lobby() ;
		break ;
	}
}

/* the people in the tournament's lobby */
void net_lobby_people_disp( void )
{
	char buf[48] ;

	font_zoom_set( 0.8f, 0.8f ) ;
	font_col_set( FONT_GREY ) ;
	sprintf( buf, "%s%3d%s", "トーナメントロビー ", net_lobby_people[0], "人" ) ;
	font_print( 372.0f, 38.0f, 858.0f, buf ) ;
	font_zoom_set( 1.0f, 1.0f ) ;
}

/* mode 19: the lobby's first seconds */
void lobby_act_19_00( void )
{
	Uint16 cmd ;

	net_lobby_people_disp() ;
	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_LOBBY_PEOPLE :
			net_recv_6303() ;
			break ;
		case NC_DRAW :
			net_recv_700a() ;
			break ;
		default :
			net_cmd_other( &cmd ) ;
		}
	}
	net_timer2 -- ;
	if( !net_timer2 ){
		net_routine_2 ++ ;
		Send_Req_FightTournament() ;
		net_send_700a() ;
	}
}

/* mode 19: the lobby, the server's messages and the draw looked at */
void lobby_act_19_01( void )
{
	Uint16 cmd ;
	Uint8 ret ;

	net_lobby_people_disp() ;
	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_LOBBY_PEOPLE :
			net_recv_6303() ;
			break ;
		case NC_DRAW :
			net_recv_700a() ;
			Send_Req_TrEndSignal() ;
			break ;
		case NC_MATCH :
			net_routine_2 = 4 ;
			net_routine_3 = 0 ;
			kbd_exit() ;
			net_help_no = 0 ;
			net_draw_round = net_tour_entry[net_my_entry.block - 1][net_my_entry.place - 1].round ;
			net_draw_block = net_draw_block_page( net_draw_round, net_my_entry.block ) ;
			Set_DispEntryPtr() ;
			net_timer = 0 ;
			tk_disp_dialog( 102 ) ;
			return ;
		case NC_TOUR_STATE :
			switch( net_recv_7003() ){
			case 0 :
				net_routine_2 = 4 ;
				net_routine_3 = 0 ;
				kbd_exit() ;
				net_help_no = 0 ;
				net_draw_round = net_tour_entry[net_my_entry.block - 1][net_my_entry.place - 1].round ;
				net_draw_block = net_draw_block_page( net_draw_round, net_my_entry.block ) ;
				Set_DispEntryPtr() ;
				net_timer = 0 ;
				tk_disp_dialog( 102 ) ;
				return ;
			case 1 :
				net_draw_made = 1 ;
				break ;
			case 2 :
				break ;
			case 3 :
				net_send_700a() ;
				net_routine_2 = 5 ;
				net_routine_3 = 0 ;
				net_tour_entered = 0 ;
				kbd_exit() ;
				net_help_no = 0 ;
				net_draw_round = net_tour_entry[net_my_entry.block - 1][net_my_entry.place - 1].round ;
				net_draw_block = net_draw_block_page( net_draw_round, net_my_entry.block ) ;
				Set_DispEntryPtr() ;
				net_timer = 0 ;
				tk_disp_dialog( 100 ) ;
				return ;
			case 4 :
				break ;
			}
			break ;
		case NC_TOUR_TOP :
			switch( ret = net_recv_7005() ){
			case 0 :
				break ;
			case 1 :
			case 2 :
				net_send_700a() ;
				if( ret == 1 ) net_keep_no = 28 ;
				else net_keep_no = 110 ;
				net_entry_state = 3 ;
				net_draw_made = 1 ;
				net_tour_entered = 0 ;
				kbd_exit() ;
				net_help_no = 0 ;
				net_routine_2 ++ ;
				net_routine_3 = 0 ;
				net_routine_4 = 0 ;
				net_routine_5 = 0 ;
				net_cursor = 0 ;
				net_timer = 0 ;
				tk_disp_dialog( 106 ) ;
				return ;
			}
			break ;
		case NC_CALLED :
			Acc_ChatMessage() ;
			break ;
		default :
			net_cmd_other( &cmd ) ;
		}
	}
	if( !net_tour_entered ) Ck_key_tour_schedule() ;
	else {
		net_chat_disp() ;
		Ck_key_tour_chat() ;
	}
}

/* mode 19: the fight's result told, then the next */
void lobby_act_19_02( void )
{
	Uint16 cmd ;

	net_lobby_people_disp() ;
	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_LOBBY_PEOPLE :
			net_recv_6303() ;
			break ;
		case NC_DRAW :
			net_recv_700a() ;
			break ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
	}
	switch( net_routine_3 ){
	case 0 :
		net_routine_3 ++ ;
		net_w.timer[0] = 180 ;
		break ;
	case 1 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] ) break ;
		net_routine_3 ++ ;
		net_w.timer[0] = 12 ;
		net_mes_answer( 106 ) ;
		break ;
	case 2 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] ) break ;
		net_routine_3 ++ ;
		net_w.timer[0] = 332 ;
		tk_disp_dialog( net_keep_no ) ;
		net_draw_round = net_draw_kinds() ;
		net_draw_block = 1 ;
		Set_DispEntryPtr() ;
		break ;
	case 3 :
		net_w.timer[0] -- ;
		if( !net_w.timer[0] || net_w.timer[0] < 240 && ( tk_sw_OK_ck() || net_cancel_ck() ) ){
			Send_Req_TournamentStatus() ;
			net_routine_2 ++ ;
			net_routine_3 = 0 ;
			net_mes_answer( net_keep_no ) ;
			net_keep_no = 0 ;
		}
		break ;
	}
}

/* mode 19: the draw looked at while waiting */
void lobby_act_19_03( void )
{
	Uint16 cmd ;

	net_lobby_people_disp() ;
	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_LOBBY_PEOPLE :
			net_recv_6303() ;
			break ;
		case NC_DRAW :
			net_recv_700a() ;
			break ;
		case NC_ENTRY_STATE :
			net_recv_7006() ;
			if( net_entry_state == 0 ){
				To_TournamentClose() ;
				return ;
			}
			break ;
		case NC_TOUR_CLOSE :
			To_TournamentClose() ;
			return ;
		case NC_CALLED :
			Acc_ChatMessage() ;
			break ;
		default :
			net_cmd_other( &cmd ) ;
		}
	}
	if( !net_tour_entered ) Ck_key_tour_schedule() ;
	else {
		net_chat_disp() ;
		Ck_key_tour_chat() ;
	}
}

/* mode 19: out of the tournament, then back to the network game's menu */
void lobby_act_19_04( void )
{
	Uint16 cmd ;

	net_lobby_people_disp() ;
	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_DRAW :
			net_recv_700a() ;
			break ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
	}
	switch( net_routine_3 ){
	case 0 :
		net_routine_3 ++ ;
		net_w.timer[0] = 152 ;
		break ;
	case 1 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] < 0 || net_w.timer[0] < 60 && net_trg_ck( 0x1030 ) ){
			net_routine_3 ++ ;
			net_w.timer[0] = 12 ;
			net_mes_answer( 102 ) ;
		}
		break ;
	case 2 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] > 0 ) return ;
		net_routine_3 ++ ;
		net_tour_entered = 0 ;
		net_w.timer[0] = 30 ;
		break ;
	case 3 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] <= 0 ) net_mode_16_set() ;
		break ;
	}
}

/* mode 19: the fight's call, then back to the lobby */
void lobby_act_19_05( void )
{
	Uint16 cmd ;

	net_lobby_people_disp() ;
	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_LOBBY_PEOPLE :
			net_recv_6303() ;
			break ;
		case NC_DRAW :
			net_recv_700a() ;
			break ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
	}
	if( net_timer ++ >= 300 || net_timer >= 60 && ( tk_sw_OK_ck() || net_cancel_ck() ) ){
		Send_Req_FightTournament() ;
		net_routine_2 = 1 ;
		net_routine_3 = 0 ;
		net_mes_answer( 100 ) ;
	}
}

/* mode 19: the tournament won, its result sent, then the network game's menu */
void lobby_act_19_06( void )
{
	Uint16 cmd ;

	switch( net_routine_3 ){
	case 0 :
		Scrap_RecvData() ;
		net_routine_3 ++ ;
		net_wk_kill() ;
		tk_bg_set() ;
		tk_disp_dialog( 108 ) ;
		sdStrVolumeSetN( 0 ) ;
		net_bgm_on = 0 ;
		net_w.timer[0] = 320 ;
		fade_set( 0xff000000, 20, 0 ) ;
		Send_Req_TournamentStatus() ;
		Send_Req_TrEntryJoin() ;
		break ;
	case 1 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] < 0 ) net_w.timer[0] = 0 ;
		if( net_cmd_ck( &cmd ) ){
			switch( cmd ){
			case NC_ENTRY_STATE :
				net_recv_7006() ;
				net_send_700c() ;
				break ;
			case NC_LOBBY_MES :
				net_recv_700c() ;
				net_routine_3 ++ ;
				break ;
			default :
				net_cmd_other( &cmd ) ;
				break ;
			}
		}
		break ;
	case 2 :
		Scrap_RecvData() ;
		net_w.timer[0] -- ;
		if( net_w.timer[0] < 0 || net_w.timer[0] < 240 && net_trg_ck( 0x1030 ) ){
			net_routine_3 ++ ;
			net_w.timer[0] = 32 ;
			net_mes_answer( 108 ) ;
		}
		break ;
	case 3 :
		Scrap_RecvData() ;
		net_w.timer[0] -- ;
		if( net_w.timer[0] <= 0 ){
			net_mode_9_2_set( 1 ) ;
			net_bgm_on = 1 ;
			net_tour_bgm = 0 ;
			bgm_load( BGM_MENU ) ;
		}
		break ;
	}
}

/* to mode 19's last step, the tournament over */
void To_TournamentExit2( void )
{
	net_keep_no = net_routine_2 ;
	net_routine_1 = 19 ;
	net_routine_2 = 7 ;
	net_routine_3 = 0 ;
	Send_Req_TournamentStatus() ;
}

/* mode 19: leaving the tournament asked, yes or no */
void lobby_act_19_07( void )
{
	Uint16 cmd ;
	Uint8 ret ;

	net_lobby_people_disp() ;
	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_CALLED :
			Acc_ChatMessage() ;
			break ;
		case NC_LOBBY_PEOPLE :
			net_recv_6303() ;
			break ;
		case NC_DRAW :
			net_recv_700a() ;
			break ;
		case NC_TOUR_TOP :
			switch( ret = net_recv_7005() ){
			case 1 :
			case 2 :
				if( net_keep_no == 3 ) break ;
				else {
					net_send_700a() ;
					if( ret == 1 ) net_keep_no = 28 ;
					else net_keep_no = 110 ;
					net_routine_3 = 5 ;
					net_w.timer[0] = 32 ;
					net_mes_answer( 113 ) ;
					return ;
				}
			}
			break ;
		case NC_ENTRY_STATE :
			net_recv_7006() ;
			if( net_entry_state == 0 ){
				net_routine_3 = 6 ;
				net_w.timer[0] = 32 ;
				net_mes_answer( 113 ) ;
				return ;
			}
			break ;
		case NC_TOUR_CLOSE :
			net_routine_3 = 6 ;
			net_w.timer[0] = 32 ;
			net_mes_answer( 113 ) ;
			return ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
	}
	switch( net_routine_3 ){
	case 0 :
		net_routine_3 ++ ;
		net_panel_sel = 1 ;
		net_w.timer[0] = 32 ;
		tk_disp_dialog2( 113, &net_panel_sel ) ;
		break ;
	case 1 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] > 0 ) break ;
		net_routine_3 ++ ;
		break ;
	case 2 :
		if( tk_sw_OK_ck() ){
			net_mes_decided = 1 ;
			if( !net_panel_sel ) net_routine_3 ++ ;
			else net_routine_3 += 2 ;
			net_w.timer[0] = 32 ;
			net_mes_answer( 113 ) ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
		} else if( net_cancel_ck() ){
			if( net_panel_sel == 0 ) Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			net_panel_sel = 1 ;
		} else if( net_trg_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP ){
			if( net_panel_sel ) Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
			net_panel_sel = 0 ;
		} else if( net_trg_ck( KEY_DOWN ) || net_kbd.key == PDD_KEYUS_DOWN ){
			if( net_panel_sel == 0 ) Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
			net_panel_sel = 1 ;
		} else if( net_kbd.key == PDD_KEYUS_TAB ){
			net_panel_sel ++ ;
			net_panel_sel &= 1 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		}
		break ;
	case 3 :
		net_keep_no = 0 ;
		To_TournamentExit() ;
		break ;
	case 4 :
		net_routine_1 = 19 ;
		net_routine_2 = net_keep_no ;
		net_routine_3 = 0 ;
		net_sel_done = 0 ;
		net_keep_no = 0 ;
		break ;
	case 5 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] > 0 ) break ;
		net_entry_state = 3 ;
		net_tour_entered = 0 ;
		net_routine_2 = 2 ;
		net_routine_3 = 0 ;
		net_routine_4 = 0 ;
		net_routine_5 = 0 ;
		net_cursor = 0 ;
		net_sel_done = 0 ;
		net_timer = 0 ;
		tk_disp_dialog( 106 ) ;
		break ;
	case 6 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] > 0 ) break ;
		net_sel_done = 0 ;
		net_keep_no = 0 ;
		To_TournamentClose() ;
		break ;
	}
}

/* the gallery's title */
void DispGalleryString( void )
{
	font_zoom_set( 1.0f, 1.0f ) ;
	font_col_set( FONT_GREY ) ;
	font_print( 392.0f, 37.0f, 858.0f, "ギャラリーモード" ) ;
	font_zoom_set( 1.0f, 1.0f ) ;
}

/* mode 20, the gallery, set up */
void net_mode_20_set( void )
{
	net_routine_1 = 20 ;
	net_routine_2 = 0 ;
	net_routine_3 = 0 ;
	net_routine_4 = 0 ;
	net_routine_5 = 0 ;
	net_cursor = 0 ;
	net_tour_entered = 0 ;
	kbd_exit() ;
	net_help_no = 0 ;
	net_sec_left = 0 ;
}

/* mode 20: the gallery's screen set up */
void lobby_act_20_00( void )
{
	Scrap_RecvData() ;
	net_routine_2 ++ ;
	net_routine_3 = 0 ;
	net_routine_4 = 0 ;
	net_routine_5 = 0 ;
	net_wk_kill() ;
	net_entry_req_no = 1 ;
	net_entry_got = 0 ;
	net_entry_page = 0 ;
	memset( net_entry_list, 0, sizeof( net_entry_list ) ) ;
	net_cursor = 3 ;
	net_sel_done = 0 ;
	net_tour_entered = 0 ;
	net_keep_no = 0 ;
	net_help_no = 0 ;
	chat_msg_clean() ;
	net_draw_made = 1 ;
	net_send_700d() ;
	tk_tournament_gallery() ;
}

/* mode 20: waiting for the server's word that the gallery is open */
void lobby_act_20_01( void )
{
	Uint16 cmd ;

	DispGalleryString() ;
	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_TOUR_TEXT :
			net_recv_700d() ;
			net_routine_2 ++ ;
			net_routine_3 = 0 ;
			net_w.timer[0] = 332 ;
			tk_disp_dialog( 112 ) ;
			break ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
	}
}

/* mode 20: the message, then the draw's pages from the server */
void lobby_act_20_02( void )
{
	Uint16 cmd ;

	DispGalleryString() ;
	switch( net_routine_3 ){
	case 0 :
		Scrap_RecvData() ;
		net_w.timer[0] -- ;
		if( !net_w.timer[0] || net_w.timer[0] < 240 && ( tk_sw_OK_ck() || net_cancel_ck() ) ){
			net_routine_3 ++ ;
			net_w.timer[0] = 12 ;
			net_mes_answer( 112 ) ;
		}
		break ;
	case 1 :
		Scrap_RecvData() ;
		net_w.timer[0] -- ;
		if( net_w.timer[0] <= 0 ){
			net_routine_3 ++ ;
			net_draw_req_page = 1 ;
			net_send_700f( 1 ) ;
			net_w.timer[0] = 152 ;
			tk_disp_dialog( 99 ) ;
		}
		break ;
	case 2 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] < 0 ) net_w.timer[0] = 0 ;
		if( net_cmd_ck( &cmd ) ){
			switch( cmd ){
			case NC_ENTRY_STATE :
				net_recv_7006() ;
				if( net_entry_state == 0 ) net_routine_3 ++ ;
				break ;
			case NC_DRAW_BLOCK :
				net_recv_700f() ;
				net_draw_req_page ++ ;
				if( net_draw_req_page > net_entry_cnt / 8 ){
					net_routine_3 ++ ;
					net_draw_on = 1 ;
					net_my_entry.block = 0 ;
					net_my_entry.place = 0 ;
					net_draw_block = 1 ;
					net_draw_round = 1 ;
					Set_DispEntryPtr() ;
					set_tournament() ;
				} else net_send_700f( net_draw_req_page ) ;
				break ;
			default :
				net_cmd_other( &cmd ) ;
			}
		}
		break ;
	case 3 :
		Scrap_RecvData() ;
		net_w.timer[0] -- ;
		if( net_w.timer[0] <= 0 ){
			net_send_700a() ;
			Send_Req_TournamentStatus() ;
			net_routine_2 ++ ;
			net_routine_3 = 0 ;
			net_w.timer[0] = 120 ;
			net_mes_answer( 99 ) ;
		}
		break ;
	}
}

/* mode 20: the draw looked at */
void lobby_act_20_03( void )
{
	Uint16 cmd ;
	Uint8 ret ;

	DispGalleryString() ;
	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_ENTRY_STATE :
			net_recv_7006() ;
			if( net_entry_state == 0 ){
				To_TournamentClose() ;
				return ;
			}
			break ;
		case NC_DRAW :
			net_recv_700a() ;
			Send_Req_TrEndSignal() ;
			break ;
		case NC_TOUR_TOP :
			switch( ret = net_recv_7005() ){
			case 0 :
				break ;
			case 1 :
			case 2 :
				net_send_700a() ;
				if( ret == 1 ) net_keep_no = 28 ;
				else net_keep_no = 110 ;
				net_entry_state = 3 ;
				net_draw_made = 1 ;
				net_tour_entered = 0 ;
				kbd_exit() ;
				net_help_no = 0 ;
				net_routine_2 ++ ;
				net_routine_3 = 0 ;
				net_routine_4 = 0 ;
				net_routine_5 = 0 ;
				net_timer = 0 ;
				tk_disp_dialog( 106 ) ;
				return ;
			}
			break ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
	}
	Ck_key_gallery() ;
}

/* mode 20: the fight's result told, then the next */
void lobby_act_20_04( void )
{
	Uint16 cmd ;

	DispGalleryString() ;
	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_DRAW :
			net_recv_700a() ;
			break ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
	}
	switch( net_routine_3 ){
	case 0 :
		net_routine_3 ++ ;
		net_timer = 180 ;
		break ;
	case 1 :
		net_timer -- ;
		if( net_timer != 0 ) break ;
		net_routine_3 ++ ;
		net_w.timer[0] = 12 ;
		net_mes_answer( 106 ) ;
		break ;
	case 2 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] ) break ;
		net_routine_3 ++ ;
		net_w.timer[0] = 332 ;
		tk_disp_dialog( net_keep_no ) ;
		net_draw_round = net_draw_kinds() ;
		net_draw_block = 1 ;
		Set_DispEntryPtr() ;
		break ;
	case 3 :
		net_w.timer[0] -- ;
		if( !net_w.timer[0] || net_w.timer[0] < 240 && ( tk_sw_OK_ck() || net_cancel_ck() ) ){
			Send_Req_TournamentStatus() ;
			net_routine_2 ++ ;
			net_routine_3 = 0 ;
			net_mes_answer( net_keep_no ) ;
			net_keep_no = 0 ;
		}
		break ;
	}
}

/* mode 20: the draw looked at after a fight */
void lobby_act_20_05( void )
{
	Uint16 cmd ;

	DispGalleryString() ;
	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_DRAW :
			net_recv_700a() ;
			break ;
		case NC_ENTRY_STATE :
			net_recv_7006() ;
			if( net_entry_state == 0 ){
				To_TournamentClose() ;
				return ;
			}
			break ;
		case NC_TOUR_CLOSE :
			To_TournamentClose() ;
			return ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
	}
	Ck_key_gallery() ;
}

/* the gallery's draw: the cursor between the buttons and the draw */
void Ck_key_gallery( void )
{
	switch( net_cursor ){
	case 0 :
	case 1 :
	case 2 :
		if( tk_sw_OK_ck() ){
			net_sel_done = 1 ;
			To_TournamentExit() ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
		} else if( net_trg_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP || net_kbd.key == PDD_KEYUS_TAB ){
			net_cursor = 3 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		}
		break ;
	case 3 :
		if( net_cancel_ck() ){
			net_cursor = 2 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
		} else if( net_trg_ck( KEY_DOWN ) || net_kbd.key == PDD_KEYUS_DOWN || net_kbd.key == PDD_KEYUS_TAB ){
			net_cursor = 2 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		} else Tournament_page_sub() ;
		break ;
	}
}

/* the lobby's draw: the cursor between the buttons and the draw, and the draw's pages */
void Ck_key_tour_schedule( void )
{
	switch( net_cursor ){
	case 0 :
		if( net_draw_made && net_cancel_ck() ){
			net_cursor = 2 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
		} else if( net_trg_ck( KEY_RIGHT ) || net_kbd.key == PDD_KEYUS_RIGHT || net_kbd.key == PDD_KEYUS_TAB && !( net_kbd.shift & KB_SHIFT ) ){
			net_cursor = 1 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		} else if( net_trg_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP || net_kbd.key == PDD_KEYUS_TAB && net_kbd.shift & KB_SHIFT ){
			net_cursor = 3 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		}
		break ;
	case 1 :
		if( tk_sw_OK_ck() ){
			net_routine_3 = 0 ;
			net_tour_entered = 1 ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
		} else if( net_draw_made && net_cancel_ck() ){
			net_cursor = 2 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
		} else if( net_trg_ck( KEY_LEFT ) || net_kbd.key == PDD_KEYUS_LEFT ){
			net_cursor = 0 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		} else if( net_draw_made && ( net_trg_ck( KEY_RIGHT ) || net_kbd.key == PDD_KEYUS_RIGHT ) ){
			net_cursor = 2 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		} else if( net_trg_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP ){
			net_cursor = 3 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		} else if( net_kbd.key == PDD_KEYUS_TAB ){
			if( !( net_kbd.shift & KB_SHIFT ) ){
				if( !net_draw_made ){
					net_cursor = 3 ;
					Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
				} else {
					net_cursor = 2 ;
					Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
				}
			} else {
				net_cursor = 0 ;
				Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
			}
		}
		break ;
	case 2 :
		if( tk_sw_OK_ck() ){
			net_sel_done = 1 ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			if( net_routine_1 == 18 ) To_TournamentExit() ;
			else To_TournamentExit2() ;
		} else if( net_trg_ck( KEY_LEFT ) || net_kbd.key == PDD_KEYUS_LEFT || net_kbd.key == PDD_KEYUS_TAB && net_kbd.shift & KB_SHIFT ){
			net_cursor = 1 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		} else if( net_trg_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP || net_kbd.key == PDD_KEYUS_TAB && !( net_kbd.shift & KB_SHIFT ) ){
			net_cursor = 3 ;
			Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
		}
		break ;
	case 3 :
		if( net_routine_1 == 18 ){
			if( net_draw_made && net_cancel_ck() ){
				net_cursor = 2 ;
				Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			} else if( net_trg_ck( KEY_RIGHT ) || net_kbd.key == PDD_KEYUS_RIGHT ){
				if( ++ net_entry_page > net_entry_last_page ){
					net_entry_page = net_entry_last_page ;
					return ;
				}
				net_entry_req_no = net_entry_page * 8 + 1 ;
				net_entry_got = 0 ;
				net_routine_2 = 2 ;
				net_routine_3 = 0 ;
				memset( net_entry_list, 0, sizeof( net_entry_list ) ) ;
				Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
			} else if( net_trg_ck( KEY_LEFT ) || net_kbd.key == PDD_KEYUS_LEFT ){
				if( -- net_entry_page < 0 ){
					net_entry_page = 0 ;
					break ;
				}
				net_entry_req_no = net_entry_page * 8 + 1 ;
				net_entry_got = 0 ;
				net_routine_2 = 2 ;
				net_routine_3 = 0 ;
				memset( net_entry_list, 0, sizeof( net_entry_list ) ) ;
				Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
			} else if( net_trg_ck( KEY_DOWN ) || net_kbd.key == PDD_KEYUS_DOWN ){
				net_cursor = 0 ;
				Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
			} else if( net_kbd.key == PDD_KEYUS_TAB ){
				if( net_kbd.shift & KB_SHIFT ){
					if( !net_draw_made ) net_cursor = 1 ;
					else net_cursor = 2 ;
					Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
				} else {
					net_cursor = 0 ;
					Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
				}
			}
		} else {
			if( net_draw_made && net_cancel_ck() ){
				net_cursor = 2 ;
				Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			} else if( net_trg_ck( KEY_DOWN ) || net_kbd.key == PDD_KEYUS_DOWN ){
				net_cursor = 0 ;
				Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
			} else if( net_kbd.key == PDD_KEYUS_TAB ){
				if( net_kbd.shift & KB_SHIFT ){
					if( !net_draw_made ) net_cursor = 1 ;
					else net_cursor = 2 ;
					Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
				} else {
					net_cursor = 0 ;
					Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
				}
			} else Tournament_page_sub() ;
		}
		break ;
	}
}

/* the lobby's draw while the chat is open: its keyboard, the menu, the cursor */
void Ck_key_tour_chat( void )
{
	if( !net_routine_4 ){
		if( net_trg_ck( 0xc00 ) || net_kbd.shift_new & PDD_KEY_CTRL_LGUI ) net_help_no ^= 1 ;
		else if( net_help_no && net_trg_ck( KEY_MK ) ){
			net_help_no = 0 ;
			return ;
		}
		if( net_help_no ){
			if( net_trg_ck( KEY_MK ) ) net_help_no = 0 ;
			else return ;
		}
		if( ( net_tour_entered && net_cursor == 1 || net_trg_ck( 0x200 ) ) && kb_other_key() ){
			net_routine_4 ++ ;
			net_routine_5 = 0 ;
		}
		else {
			switch( net_cursor ){
			case 0 :
				if( tk_sw_OK_ck() ){
					net_routine_3 = 0 ;
					net_tour_entered = 0 ;
					Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
				} else if( net_draw_made && net_cancel_ck() ){
					net_cursor = 2 ;
					Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
				} else if( net_trg_ck( KEY_RIGHT ) || net_kbd.key == PDD_KEYUS_RIGHT ){
					net_cursor = 1 ;
					Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
				} else if( net_kbd.key == PDD_KEYUS_TAB ){
					if( net_kbd.shift & KB_SHIFT ){
						if( !net_draw_made ) net_cursor = 1 ;
						else net_cursor = 2 ;
						Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
					} else {
						net_cursor = 1 ;
						Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
					}
				}
				break ;
			case 1 :
				if( net_draw_made && net_cancel_ck() ){
					net_cursor = 2 ;
					Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
				} else if( net_draw_made && ( net_trg_ck( KEY_RIGHT ) || net_kbd.key == PDD_KEYUS_RIGHT ) ){
					net_cursor = 2 ;
					Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
				} else if( net_trg_ck( KEY_LEFT ) || net_kbd.key == PDD_KEYUS_LEFT ){
					net_cursor = 0 ;
					Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
				} else if( net_kbd.key == PDD_KEYUS_TAB ){
					if( !( net_kbd.shift & KB_SHIFT ) ){
						if( !net_draw_made ) net_cursor = 0 ;
						else net_cursor = 2 ;
					} else net_cursor = 0 ;
					Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
				}
				break ;
			case 2 :
				if( tk_sw_OK_ck() ){
					net_sel_done = 1 ;
					Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
					if( net_routine_1 == 18 ) To_TournamentExit() ;
					else To_TournamentExit2() ;
				} else if( net_trg_ck( KEY_LEFT ) || net_kbd.key == PDD_KEYUS_LEFT || net_kbd.key == PDD_KEYUS_TAB && net_kbd.shift & KB_SHIFT ){
					net_cursor = 1 ;
					Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
				} else if( net_kbd.key == PDD_KEYUS_TAB && !( net_kbd.shift & KB_SHIFT ) ){
					net_cursor = 0 ;
					Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
				}
				break ;
			}
			return ;
		}
	}
	edit_chat_msg() ;
}

/* the draw's page shown, from its kind and number */
void Set_DispEntryPtr( void )
{
	if( net_draw_round == 0 ) net_draw_round = 1 ;
	if( net_draw_block == 0 ) net_draw_block = 1 ;
	net_draw_round &= 3 ;
	if( net_draw_round == 1 ) net_draw_page_p = net_tour_entry[net_draw_block - 1] ;
	else if( net_draw_round == 2 ) net_draw_page_p = net_draw_round_2[net_draw_block - 1] ;
	else net_draw_page_p = net_draw_round_3[net_draw_block - 1] ;
	net_draw_place_cnt = net_draw_places( net_draw_round ) ;
}

/* the draw's pages turned */
void Tournament_page_sub( void )
{
	Uint8 max ;

	max = net_draw_pages( net_draw_round ) ;
	if( net_trg_ck( KEY_RIGHT ) || net_kbd.key == PDD_KEYUS_RIGHT ){
		if( ++ net_draw_block > max ){
			net_draw_round ++ ;
			if( net_draw_round > net_draw_kinds() ){
				net_draw_round = net_draw_kinds() ;
				net_draw_block = max ;
				Set_DispEntryPtr() ;
				return ;
			}
			net_draw_block = 1 ;
		}
		Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
	} else if( net_trg_ck( KEY_LEFT ) || net_kbd.key == PDD_KEYUS_LEFT ){
		if( -- net_draw_block < 1 ){
			if( net_draw_round >= 2 ){
				net_draw_round -- ;
				net_draw_block = net_draw_pages( net_draw_round ) ;
				Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
			}
			else net_draw_block = 1 ;
		}
		else Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
	}
	Set_DispEntryPtr() ;
}

/* the page of a block's draw: kinds 0 and 1 its own number, 2 one page for eight, 3 the first */
Uint16 net_draw_block_page( Uint8 kind, Uint8 no )
{
	if( !kind || kind == 1 ) kind = no ;
	else if( kind == 2 ) kind = ( no - 1 ) / 8 + 1 ;
	else if( kind == 3 ) kind = 1 ;
	return kind ;
}

/* the kinds of the draw's pages, by the entries */
Uint8 net_draw_kinds( void )
{
	Uint8 n ;

	switch( net_entry_cnt ){
	case 8 :
		n = 1 ;
		break ;
	case 16 :
		n = 2 ;
		break ;
	case 32 :
		n = 2 ;
		break ;
	case 64 :
		n = 2 ;
		break ;
	case 128 :
		n = 3 ;
		break ;
	default :
		n = 1 ;
		break ;
	}
	return n ;
}

/* the pages of a kind, by the entries */
Sint8 net_draw_pages( Uint8 kind )
{
	static Sint8 page_tbl[4][5] = {
		{ 1, 1, 1, 1, 1, },
		{ 1, 2, 4, 8, 16, },
		{ 1, 1, 1, 1, 2, },
		{ 1, 1, 1, 1, 1, },
	} ;
	Uint8 i ;

	switch( net_entry_cnt ){
	case 8 :
		i = 0 ;
		break ;
	case 16 :
		i = 1 ;
		break ;
	case 32 :
		i = 2 ;
		break ;
	case 64 :
		i = 3 ;
		break ;
	case 128 :
		i = 4 ;
		break ;
	default :
		i = 0 ;
		break ;
	}
	return page_tbl[kind][i] ;
}

/* the places on a page of a kind, by the entries */
Sint8 net_draw_places( Uint8 kind )
{
	static Sint8 place_tbl[4][5] = {
		{ 8, 8, 8, 8, 8, },
		{ 8, 8, 8, 8, 8, },
		{ 8, 2, 4, 8, 8, },
		{ 8, 2, 4, 8, 2, },
	} ;
	Uint8 i ;

	switch( net_entry_cnt ){
	case 8 :
		i = 0 ;
		break ;
	case 16 :
		i = 1 ;
		break ;
	case 32 :
		i = 2 ;
		break ;
	case 64 :
		i = 3 ;
		break ;
	case 128 :
		i = 4 ;
		break ;
	default :
		i = 0 ;
		break ;
	}
	return place_tbl[kind][i] ;
}

/* mode 0, the log in and the lobby: its steps */
void lobby_act_00( void )
{
	static void ( *net_0_jmp[] )( void ) = {
		lobby_act_00_00, lobby_act_00_01, lobby_act_00_02, lobby_act_00_03, lobby_act_00_04, lobby_act_00_05,
		lobby_act_00_06, lobby_act_00_07, lobby_act_00_08, lobby_act_00_09, lobby_act_00_10,
	} ;

	net_0_jmp[net_routine_2]() ;
}

/* mode 1, the rooms: its steps */
void lobby_act_01( void )
{
	static void ( *net_1_jmp[] )( void ) = {
		lobby_act_01_00, lobby_act_01_01, lobby_act_01_02, lobby_act_01_03, lobby_act_01_04, lobby_act_01_05, lobby_act_01_06,
	} ;

	net_1_jmp[net_routine_2]() ;
}

/* mode 2, a room's list: its steps */
void lobby_act_02( void )
{
	static void ( *net_2_jmp[] )( void ) = {
		net_room_7, lobby_act_02_01, lobby_act_02_02, lobby_act_02_03, lobby_act_02_04, lobby_act_02_05, lobby_act_02_06,
	} ;

	net_2_jmp[net_routine_2]() ;
}

/* mode 3: its steps */
void lobby_act_03( void )
{
	static void ( *net_3_jmp[] )( void ) = {
		lobby_act_03_00, lobby_act_03_01, lobby_act_03_02,
	} ;

	net_3_jmp[net_routine_2]() ;
}

/* mode 4: its steps */
void lobby_act_04( void )
{
	static void ( *net_4_jmp[] )( void ) = {
		lobby_act_04_00, lobby_act_04_01, lobby_act_04_02, lobby_act_04_03, lobby_act_04_04, lobby_act_04_05,
	} ;

	net_4_jmp[net_routine_2]() ;
}

/* mode 5: its steps */
void lobby_act_05( void )
{
	static void ( *net_5_jmp[] )( void ) = {
		lobby_act_05_00, lobby_act_05_01, lobby_act_05_02, lobby_act_05_03,
	} ;

	net_5_jmp[net_routine_2]() ;
}

/* mode 6: its steps */
void lobby_act_06( void )
{
	static void ( *net_6_jmp[] )( void ) = {
		lobby_act_05_00, lobby_act_05_01, lobby_act_05_02, lobby_act_05_03,
	} ;

	net_6_jmp[net_routine_2]() ;
}

/* mode 7: its steps */
void lobby_act_07( void )
{
	static void ( *net_7_jmp[] )( void ) = {
		lobby_act_04_00, lobby_act_04_01, lobby_act_04_02, lobby_act_04_03, lobby_act_04_04, lobby_act_04_05,
	} ;

	net_7_jmp[net_routine_2]() ;
}

/* mode 8: its steps */
void lobby_act_08( void )
{
	static void ( *net_8_jmp[] )( void ) = {
		lobby_act_08_00, lobby_act_08_01, lobby_act_08_02,
	} ;

	net_8_jmp[net_routine_2]() ;
}

/* mode 11: its steps */
void lobby_act_11( void )
{
	static void ( *net_11_jmp[] )( void ) = {
		lobby_act_11_00, net_list_7, lobby_act_11_02, lobby_act_11_03, lobby_act_11_04, lobby_act_11_05, lobby_act_11_06,
	} ;

	net_11_jmp[net_routine_2]() ;
}

/* mode 13, the network game's menu: its steps */
void net_mode_13( void )
{
	static void ( *net_13_jmp[] )( void ) = {
		lobby_act_13_00, lobby_act_13_01, net_menu_2, lobby_act_13_03, lobby_act_13_04, net_menu_5,
	} ;

	net_13_jmp[net_routine_2]() ;
}

/* mode 14: its steps, and the server's commands */
void lobby_act_14( void )
{
	static void ( *net_14_jmp[] )( void ) = {
		lobby_act_14_00, lobby_act_14_01, net_match_43, lobby_act_14_03,
	} ;

	net_14_jmp[net_routine_2]() ;
	Scrap_RecvData() ;
}

/* mode 17: its steps */
void lobby_act_17( void )
{
	static void ( *net_17_jmp[] )( void ) = {
		lobby_act_17_00, net_match_47, lobby_act_17_02, lobby_act_17_03, lobby_act_17_04, lobby_act_17_05,
		lobby_act_17_06, lobby_act_17_07, lobby_act_17_08, lobby_act_17_09, lobby_act_17_10,
	} ;

	net_17_jmp[net_routine_2]() ;
}

/* mode 18: its steps */
void lobby_act_18( void )
{
	static void ( *net_18_jmp[] )( void ) = {
		lobby_act_18_00, lobby_act_18_01, net_match_59, lobby_act_18_03, lobby_act_18_04, lobby_act_18_05,
		net_match_63, lobby_act_18_07, lobby_act_18_08, lobby_act_18_09,
	} ;

	net_18_jmp[net_routine_2]() ;
}

/* mode 19: its steps */
void lobby_act_19( void )
{
	static void ( *net_19_jmp[] )( void ) = {
		lobby_act_19_00, lobby_act_19_01, lobby_act_19_02, lobby_act_19_03, lobby_act_19_04, lobby_act_19_05,
		lobby_act_19_06, lobby_act_19_07,
	} ;

	net_19_jmp[net_routine_2]() ;
}

/* mode 20: its steps */
void lobby_act_20( void )
{
	static void ( *net_20_jmp[] )( void ) = {
		lobby_act_20_00, lobby_act_20_01, lobby_act_20_02, lobby_act_20_03, lobby_act_20_04, lobby_act_20_05,
	} ;

	net_20_jmp[net_routine_2]() ;
}

/* mode 21: its steps */
void lobby_act_21( void )
{
	static void ( *net_21_jmp[] )( void ) = {
		net_set_0, lobby_act_21_01, lobby_act_21_02, lobby_act_21_03,
	} ;

	net_21_jmp[net_routine_2]() ;
}

/* mode 22: its steps */
void lobby_act_22( void )
{
	static void ( *net_22_jmp[] )( void ) = {
		lobby_act_22_00, lobby_act_22_01,
	} ;

	net_22_jmp[net_routine_2]() ;
}

/* mode 23: its steps */
void lobby_act_23( void )
{
	static void ( *net_23_jmp[] )( void ) = {
		lobby_act_23_00, lobby_act_23_01, lobby_act_23_02,
	} ;

	net_23_jmp[net_routine_2]() ;
}

/* mode 24: its steps */
void lobby_act_24( void )
{
	static void ( *net_24_jmp[] )( void ) = {
		net_set_9, lobby_act_24_01, lobby_act_24_02,
	} ;

	net_24_jmp[net_routine_2]() ;
}

/* mode 25: its steps */
void lobby_act_25( void )
{
	static void ( *net_25_jmp[] )( void ) = {
		lobby_act_25_00, lobby_act_25_01, lobby_act_25_02, lobby_act_25_03,
	} ;

	net_25_jmp[net_routine_2]() ;
}

/* mode 26: its steps */
void lobby_act_26( void )
{
	static void ( *net_26_jmp[] )( void ) = {
		lobby_act_26_00, lobby_act_26_01, lobby_act_26_02, lobby_act_26_03,
	} ;

	net_26_jmp[net_routine_2]() ;
}

/* mode 27: its steps */
void lobby_act_27( void )
{
	static void ( *net_27_jmp[] )( void ) = {
		lobby_act_27_00, lobby_act_27_01, lobby_act_27_02,
	} ;

	net_27_jmp[net_routine_2]() ;
}

/* mode 28: its steps */
void lobby_act_28( void )
{
	static void ( *net_28_jmp[] )( void ) = {
		lobby_act_28_00, lobby_act_28_01, lobby_act_28_02, lobby_act_28_03,
	} ;

	net_28_jmp[net_routine_2]() ;
}

/* a fight's call: its steps, made, answered, or the tournament's */
void net_call_main( void )
{
	static void ( *call_0_jmp[] )( void ) = {
		net_match_24, lobby_act_10_01, net_match_26, lobby_act_10_03, lobby_act_10x_06,
	} ;
	static void ( *call_1_jmp[] )( void ) = {
		net_match_27, lobby_act_10x_01, lobby_act_10x_02, lobby_act_10x_03, lobby_act_10x_04, lobby_act_10x_05,
		lobby_act_10x_06, lobby_act_10_03,
	} ;
	static void ( *call_2_jmp[] )( void ) = {
		lobby_act_10xx_00, net_match_35, lobby_act_10_03,
	} ;

	switch( net_call ){
	case 1 :
		call_0_jmp[net_call_step]() ;
		return ;
	case 2 :
		call_1_jmp[net_call_step]() ;
		return ;
	default :
		if( net_srv_mes_flag == 0 ) break ;
		call_2_jmp[net_call_step]() ;
		return ;
	}
}

/* the network game's frame: the timers, the line and the server watched, then the mode run */
void internet_lobby_act( void )
{
	static void ( *net_mode_jmp[] )( void ) = {
		lobby_act_00, lobby_act_01, lobby_act_02, lobby_act_03, lobby_act_04, lobby_act_05,
		lobby_act_06, lobby_act_07, lobby_act_08, net_match_40, net_match_40, lobby_act_11,
		net_match_40, net_mode_13, lobby_act_14, lobby_act_15, lobby_act_16, lobby_act_17,
		lobby_act_18, lobby_act_19, lobby_act_20, lobby_act_21, lobby_act_22, lobby_act_23,
		lobby_act_24, lobby_act_25, lobby_act_26, lobby_act_27, lobby_act_28,
	} ;

	if( net_frames_flag ) net_frames_on ++ ;
	net_sec_frames -- ;
	if( net_sec_frames <= 0 ){
		net_sec_frames = 60 ;
		net_sec_left -- ;
		if( net_sec_left < 0 ) net_sec_left = 0 ;
	}
	net_page_turn() ;
	if( !net_srv_end && Sys->vms_busy == 0 ){
		if( net_routine_1 != 9 && !net_lost_why ){
			if( net_pad[0].on || net_kbd.now ) net_idle_timer = 54000 ;
			if( -- net_idle_timer < 0 ) net_line_lost_set( 1 ) ;
		}
		if( net_lost_why == 0 ){
			if( -- net_alive_timer < 0 ){
				if( net_cmd_seen == 0 ){
					net_alive_timer = 0 ;
					net_line_lost_set( 2 ) ;
				} else {
					net_alive_timer = 7200 ;
					net_cmd_seen = 0 ;
				}
			} else {
				AvepppGetStatus( &net_ppp_stat ) ;
				if( net_ppp_stat.phase == AvepppConnectDisconnected ) net_line_lost_set( 2 ) ;
			}
		}
	} else if( net_srv_end >= 0 && !Sys->vms_busy ){
		net_srv_end = -1 ;
		net_line_lost_set( 3 ) ;
	}
	if( net_list_step == 10 ){
		if( net_routine_1 == 11 || net_routine_1 == 3 || net_routine_1 == 4 ){
			net_list_frames -- ;
			if( !net_list_frames ){
				net_list_frames = 60 ;
				net_list_sec -- ;
				if( net_list_sec < 0 ){
					net_list_step = 0 ;
					net_list_frames = 30 ;
					send_publicity_data() ;
				}
			}
		}
	} else {
		net_list_frames -- ;
		if( !net_list_frames ){
			net_list_frames = 30 ;
			send_publicity_data() ;
		}
	}
	net_mode_jmp[net_routine_1]() ;
}

/* the line lost: why, and the network game's way out */
void net_line_lost_set( Uint8 mes )
{
	if( net_card_busy ) net_scr_reset( 0 ) ;
	net_routine_1 = 9 ;
	net_routine_2 = 0 ;
	net_routine_3 = 0 ;
	net_routine_4 = 3 ;
	net_lost_why = mes ;
	net_srv_end = -1 ;
}

/* the message of why the line was lost */
void Set_ErrorDialog( Sint8 mes )
{
	switch( mes ){
	case 0 :
		break ;
	case 1 :
		tk_disp_dialog( 42 ) ;
		break ;
	case 2 :
		tk_disp_dialog( 17 ) ;
		break ;
	case 3 :
		nwSetEff_FreeDialog( 0, net_news_text ) ;
		break ;
	}
}

/* the menu of the way out of the network game */
void task_bar_sub_return_game( void )
{
	switch( net_exit_menu_step ){
	case 0 :
		net_exit_menu_step ++ ;
		net_exit_menu_sel = 1 ;
		net_exit_menu_timer = 32 ;
		tk_disp_dialog2( 33, &net_exit_menu_sel ) ;
	case 1 :
		net_exit_menu_timer -- ;
		if( net_exit_menu_timer < 0 ) net_exit_menu_step ++ ;
		break ;
	case 2 :
		if( net_trg_ck( 0x1010 ) ){
			net_mes_decided = 1 ;
			Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			if( !net_exit_menu_sel ){
				net_routine_1 = 9 ;
				net_routine_2 = 0 ;
				net_routine_3 = 0 ;
				net_routine_4 = 3 ;
				net_menu3_state = 0 ;
				net_menu3_ans = 0 ;
			} else {
				net_exit_menu_step ++ ;
				net_exit_menu_timer = 16 ;
			}
		} else if( net_trg_ck( KEY_MK ) ){
			Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			net_exit_menu_step ++ ;
			net_exit_menu_timer = 0 ;
		} else {
			net_sel_move( &net_exit_menu_sel, 1, SEL_UD_STOP ) ;
		}
		break ;
	case 3 :
		net_exit_menu_timer -- ;
		if( net_exit_menu_timer >= 0 ) break ;
		else {
			net_menu3_state = 0 ;
			net_menu3_ans = 0 ;
			net_mes_answer( 33 ) ;
			break ;
		}
	}
}

/* the way out asked for with the start button: 1 when a step is taken over */
Sint32 Task_bar_ck( void )
{
	register Sint32 ret ;	/* the answer kept in a register of its own */

	if( net_routine_0 != 3 ) return 0 ;
	if( net_call == 0 && net_menu3_ok && !net_kbd_open && net_call_ok ){
		if( !net_menu3_state && net_menu3_ans == 0 && net_trg_ck( 0x100 ) ) tk_taskbar_disp() ;
	}
	ret = net_menu3_state ;
	switch( net_menu3_state ){
	case 0 :
	case 1 :
		net_exit_menu_step = 0 ;
		net_menu_return = 0 ;
		break ;
	case 2 :
		net_back_routine_0 = net_routine_0 ;
		net_back_routine_1 = net_routine_1 ;
		net_back_routine_2 = net_routine_2 ;
		net_back_routine_3 = net_routine_3 ;
		switch( net_menu3_ans ){
		case 1 :
			net_menu3_state = 0 ;
			net_routine_1 = 9 ;
			net_routine_2 = 1 ;
			net_routine_3 = 0 ;
			net_routine_4 = 0 ;
			ret = 1 ;
			break ;
		case 2 :
			net_menu3_state = 0 ;
			net_routine_1 = 9 ;
			net_routine_2 = 2 ;
			net_routine_3 = 0 ;
			net_routine_4 = 0 ;
			ret = 1 ;
			break ;
		case 3 :
			task_bar_sub_return_game() ;
			ret = 1 ;
			break ;
		}
		break ;
	}
	return ret ;
}

/* the text keyed in for the server, and sent */
void edit_chat_msg( void )
{
	static float kb_y_tbl[] = { 0.0f } ;	/* the keyboard's y, a table of one */
	Sint32 ret ;

	if( !net_routine_5 ){
		net_routine_5 ++ ;
		kb_open( 0, kb_y_tbl[0], net_kbd_text, 34, 3 ) ;
	} else if( net_routine_5 == 1 ){
		ret = kb_main() ;
		if( ret == 0 ) return ;
		if( net_str_ck( net_kbd_text ) ){
			if( ret >= 0 && (Sint32)strlen( net_kbd_text ) >= 1 ) net_send_6701() ;
		}
		net_routine_5 ++ ;
		memset( net_kbd_text, 0, sizeof( net_kbd_text ) ) ;
	} else {
		net_routine_4 = 0 ;
		net_routine_5 = 0 ;
	}
}

/* the server's lists, as its answers come: each sent on, and the rest asked for */
void read_publicity_data( Uint16 *cmd )
{
	switch( net_list_step ){
	case 0 :
		break ;
	case 1 :
		if( *cmd == NC_LIST_KIND ){
			net_list_step ++ ;
			net_recv_6830() ;
		}
		break ;
	case 2 :
		break ;
	case 3 :
		if( *cmd == NC_LIST_SEC ){
			net_list_step ++ ;
			net_recv_6832() ;
		}
		break ;
	case 4 :
		break ;
	case 5 :
		if( *cmd == NC_LIST1_SIZE ){
			net_recv_6833() ;
			if( net_lists.pages1 ){
				net_list_got = 0 ;
				net_list_cnt = net_lists.pages1 ;
				net_lists.size1 = 0 ;
			} else {
				net_list_step = 6 ;
				net_list_frames = 30 ;
			}
		} else if( *cmd == NC_LIST1_PAGE ){
			net_recv_6834() ;
			net_list_got ++ ;
			if( net_list_cnt - 1 < net_list_got ){
				if( 0 ) ;	/* left out of the build */
				net_list_step ++ ;
			}
		}
	case 6 :
		break ;
	case 7 :
		if( *cmd == NC_LIST2_SIZE ){
			net_recv_6835() ;
			if( net_lists.pages2 ){
				net_list_got = 0 ;
				net_list_cnt = net_lists.pages2 ;
				net_lists.size2 = 0 ;
			} else {
				net_list_step = 8 ;
				net_list_frames = 30 ;
			}
		} else if( *cmd == NC_LIST2_PAGE ){
			net_recv_6836() ;
			net_list_got ++ ;
			if( net_list_cnt - 1 < net_list_got ){
				if( 0 ) ;	/* left out of the build */
				net_list_step ++ ;
			}
		}
	case 8 :
		break ;
	case 9 :
		if( 0 ) ;	/* left out of the build */
		if( *cmd == NC_LIST_TEXT ){
			net_list_step ++ ;
			net_recv_6831() ;
			net_page_make() ;
		}
		break ;
	case 10 :
		break ;
	}
}

/* the server's lists asked for, one at a time */
void send_publicity_data( void )
{
	if( net_routine_1 == 0 || net_routine_1 == 9 ) return ;
	switch( net_list_step ){
	case 0 :
		net_send_6830() ;
		net_list_step ++ ;
		net_list_cnt = 0 ;
		net_list_got = 0 ;
		memset( net_buf->list1, 0, sizeof( net_buf->list1 ) ) ;
		memset( net_buf->list2, 0, sizeof( net_buf->list2 ) ) ;
		memset( net_buf->text, 0, sizeof( net_buf->text ) ) ;
		memset( net_buf->text_head, 0, sizeof( net_buf->text_head ) ) ;
		net_lists.list1 = net_buf->list1 ;
		net_lists.list2 = net_buf->list2 ;
		break ;
	case 1 :
		break ;
	case 2 :
		net_list_step ++ ;
		net_send_6832( net_list_kind ) ;
		break ;
	case 3 :
		break ;
	case 4 :
		net_list_step ++ ;
		net_send_6833( net_list_kind ) ;
		break ;
	case 5 :
		break ;
	case 6 :
		net_list_step ++ ;
		net_send_6835( net_list_kind ) ;
		break ;
	case 7 :
		break ;
	case 8 :
		net_list_step ++ ;
		net_send_6831( net_list_kind ) ;
		break ;
	case 9 :
		break ;
	case 10 :
		break ;
	}
}

/* a byte read from a command: the place after it */
Uint8 *net_get_b( void *dst, void *src )
{
	Uint8 *d = dst ;
	Uint8 *s = src ;

	*d = *s ;
	return s + 1 ;
}

/* a word read, high byte first */
Uint8 *GetRecvData16( void *dst, void *src )
{
	Uint8 *d = dst ;
	Uint8 *s = src ;

	d[1] = s[0] ;
	d[0] = s[1] ;
	return s + 2 ;
}

/* a long word read, high byte first */
Uint8 *net_get_l( void *dst, void *src )
{
	Uint8 *d = dst ;
	Uint8 *s = src ;

	d[3] = s[0] ;
	d[2] = s[1] ;
	d[1] = s[2] ;
	d[0] = s[3] ;
	return s + 4 ;
}

/* a string read, after its length */
Uint8 *GetRecvDataString( char *dst, Uint8 *src )
{
	Uint16 n ;

	n = src[0] << 8 ;
	n |= src[1] ;
	memcpy( dst, src + 2, n ) ;
	dst[n] = '\0' ;
	return src + n + 2 ;
}

/* bytes read, as many as asked */
Uint8 *GetRecvDataOption( void *dst, Uint8 *src, Uint16 n )
{
	memcpy( dst, src, n ) ;
	return src + n ;
}

/* bytes read, after their length */
Uint8 *net_get_bin( void *dst, Uint8 *src )
{
	Uint16 n ;

	n = src[0] << 8 ;
	n |= src[1] ;
	memcpy( dst, src + 2, n ) ;
	return src + n + 2 ;
}

/* the answer of the command read: its result */
Sint32 net_ans_get( void )
{
	return net_hdr.result ;
}

void net_ans_str_get( void )
{
	GetRecvDataString( net_ans_str, net_cmd_buf ) ;
}

/* a command from the server, when one has come: 1 one came */
Sint32 net_cmd_ck( Uint16 *cmd )
{
	bzero( &net_fds, sizeof( net_fds ) ) ;
	net_fds.fds_bits[net_sock / 32U] |= 1 << net_sock % 32U ;
	net_tv.tv_sec = 0 ;
	net_tv.tv_usec = 0 ;
	if( select( net_sock + 1, &net_fds, 0, 0, &net_tv ) > 0 ){
		if( net_fds.fds_bits[net_sock / 32U] & 1 << net_sock % 32U ){
			recv_three_data( cmd ) ;
			return 1 ;
		}
	}
	return 0 ;
}

/* a command read, and those the network game always answers */
void recv_three_data( Uint16 *cmd )
{
	Uint8 side ;
	char name[8] ;
	Sint32 i ;

	memset( net_cmd_buf, 0, sizeof( net_cmd_buf ) ) ;
	sock_read( net_sock, &net_hdr, 12 ) ;
	*cmd = net_hdr.cmd[0] << 8 ;
	*cmd |= net_hdr.cmd[1] ;
	net_cmd_left = ( Uint16 )( net_hdr.len[0] << 8 ) ;
	net_cmd_left += net_hdr.len[1] ;
	net_cmd_left &= 0xffff ;
	for( i = 0 ; net_cmd_left > 0 ; net_cmd_left --, i ++ ){
		sock_read( net_sock, &net_cmd_buf[i], 1 ) ;
	}
	*cmd = net_hdr.cmd[0] << 8 ;
	*cmd |= net_hdr.cmd[1] ;
	switch( *cmd ){
	case NC_ALIVE :
		net_cmd_seen = 1 ;
		net_send_6001() ;
		break ;
	case NC_SRV_EXIT :
		net_recv_6004() ;
		break ;
	case NC_SRV_END :
		if( net_srv_end >= 0 ){
			net_srv_end = 1 ;
			net_recv_6003() ;
		}
		break ;
	case NC_SRV_MES :
		net_recv_6706() ;
		break ;
	case NC_LIST_KIND :
	case NC_LIST_SEC :
	case NC_LIST1_SIZE :
	case NC_LIST1_PAGE :
	case NC_LIST2_SIZE :
	case NC_LIST2_PAGE :
	case NC_LIST_TEXT :
		read_publicity_data( cmd ) ;
		break ;
	case NC_CALL_ANS :
		memset( &name, 0, sizeof( name ) ) ;
		net_get_b( &side, net_cmd_buf ) ;
		GetRecvDataOption( name, net_cmd_buf + 3, 6 ) ;
		if( !side ){
			if( net_name_list_ck( net_refuse_list_1, name ) ){
				*cmd = 0 ;
				net_send_6708( 3 ) ;
			}
		} else {
			if( net_name_list_ck( net_refuse_list_2, name ) ){
				*cmd = 0 ;
				net_send_6708( 3 ) ;
			}
		}
		break ;
	}
}

/* the rival's names */
void net_riv_names_get( void )
{
	Uint8 *p ;

	p = net_get_b( &net_call_kind, net_cmd_buf ) ;
	p = GetRecvDataString( net_riv_id, p ) ;
	p = GetRecvDataString( net_riv_handle, p ) ;
	p = GetRecvDataString( net_riv_mes, p ) ;
}

/* a command not looked for */
void net_cmd_other( Uint16 *cmd )
{
	switch( *cmd ){
	case NC_CALL_ANS :
		net_send_6708( 2 ) ;
		break ;
	case NC_ENTRY_STATE :
		if( net_routine_1 != 17 && net_routine_1 != 18 && net_routine_1 != 19 && net_routine_1 != 20 ) net_recv_7006() ;
		break ;
	case NC_ENTRY_CNT :
		net_recv_7007() ;
		break ;
	case NC_SEC_LEFT :
		net_recv_7010() ;
		break ;
	case NC_LOBBY_PEOPLE :
		net_recv_6303() ;
		break ;
	}
}

/* the server's commands read */
void Scrap_RecvData( void )
{
	Uint16 cmd ;

	if( net_cmd_ck( &cmd ) ) net_cmd_other( &cmd ) ;
}

/* a command to send begun */
void net_pkt_init( NET_PKT *p, Uint16 cmd )
{
	memset( p->body, 0, sizeof( p->body ) ) ;
	p->hdr.cmd[0] = cmd >> 8 ;
	p->hdr.cmd[1] = cmd >> 0 ;
	p->size = 0 ;
	p->len = 0 ;
	p->hdr.unk_00 = 8 ;
	p->hdr.unk_01 = 1 ;
	p->hdr.unk_09[0] = 0xff ;
	p->hdr.unk_09[1] = 0xff ;
	p->hdr.unk_09[2] = 0xff ;
	p->hdr.kind = 0 ;
	p->hdr.result = 0 ;
}

void net_pkt_kind( NET_PKT *p, Uint8 kind )
{
	p->hdr.kind = kind ;
}

/* its length put in its header */
void net_pkt_len( NET_PKT *p )
{
	p->hdr.len[0] = p->len >> 8 ;
	p->hdr.len[1] = p->len ;
}

/* a byte added */
void net_put_b( NET_PKT *p, Uint8 c )
{
	Uint8 *d = &p->body[p->len] ;

	d[0] = c ;
	p->size ++ ;
	p->len ++ ;
}

/* a word added, high byte first */
void net_put_w( NET_PKT *p, Uint16 w )
{
	Uint8 *d = &p->body[p->len] ;

	d[0] = w >> 8 ;
	d[1] = w >> 0 ;
	p->size += 2 ;
	p->len += 2 ;
}

/* a long word added, high byte first */
void net_put_l( NET_PKT *p, Uint32 l )
{
	Uint8 *d = &p->body[p->len] ;

	d[0] = l >> 24 ;
	d[1] = l >> 16 ;
	d[2] = l >> 8 ;
	d[3] = l ;
	p->size += 4 ;
	p->len += 4 ;
}

/* bytes added */
void net_put_mem( NET_PKT *p, void *src, Uint16 n )
{
	Uint8 *d = &p->body[p->len] ;

	memcpy( d, src, n ) ;
	p->size += n ;
	p->len += n ;
}

/* bytes added after their length */
void net_put_bin( register NET_PKT *p, void *src, Uint16 n )
{
	net_put_w( p, n ) ;
	net_put_mem( p, src, n ) ;
}

/* the command sent: its header, then what follows */
void net_pkt_send( NET_PKT *p )
{
	sock_write( net_sock, &p->hdr, 12 ) ;
	sock_write( net_sock, p->body, p->size ) ;
}

/* a string coded with the key, into net_code_buf */
void net_code( char *dst, char *src, Sint8 n )
{
	static const char key[] = "\x46\xcf\x2d\x55" ;
	Sint32 i, k ;

	memset( net_code_buf, 0, sizeof( net_code_buf ) ) ;
	k = 0 ;
	i = 0 ;
	while( i < n ){
		dst[i] = key[k] ^ src[i] ;
		k ++ ;
		k &= 3 ;
		i ++ ;
	}
}

/* the line kept: answered */
void net_send_6001( void )
{
	net_pkt_init( &net_pkt, NC_ALIVE ) ;
	net_pkt_kind( &net_pkt, 2 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_6002( void )
{
	net_pkt_init( &net_pkt, NC_LINE_CLOSE ) ;
	net_pkt_kind( &net_pkt, 16 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

/* the server's message that the game ends */
void net_recv_6003( void )
{
	GetRecvDataString( net_news_text, net_cmd_buf ) ;
}

/* the server's way out */
void net_recv_6004( void )
{
	net_srv_exit = 1 ;
}

void net_send_6101( void )
{
	net_pkt_init( &net_pkt, NC_LOGIN ) ;
	net_pkt_kind( &net_pkt, 2 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

/* the server's news */
void Acc_WarningMessage( void )
{
	Uint8 *p ;

	p = net_get_b( &net_news_err, net_cmd_buf ) ;
	p = GetRecvDataString( net_news_title, p ) ;
	p = GetRecvDataString( net_news_text, p ) ;
	p = GetRecvData16( &net_news_sec, p ) ;
}

void net_send_6103( void )
{
	net_pkt_init( &net_pkt, NC_LOGIN_NEWS ) ;
	net_pkt_kind( &net_pkt, 2 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_6110( void )
{
	net_pkt_init( &net_pkt, NC_LOGIN_KIND ) ;
	net_pkt_kind( &net_pkt, 2 ) ;
	net_put_b( &net_pkt, net_login_kind ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

/* the entries' names */
void net_recv_6111( void )
{
	Uint8 *p ;
	Sint32 i ;

	p = net_get_b( &net_entry_id_cnt, net_cmd_buf ) ;
	for( i = 0 ; i < net_entry_id_cnt ; i ++ ){
		p = net_get_bin( net_entry_id[i], p ) ;
		p = net_get_bin( net_entry_handle[i], p ) ;
	}
}

void net_recv_6112( void )
{
	Uint8 *p ;

	p = net_get_bin( net_my_id, net_cmd_buf ) ;
}

void net_send_6112( void )
{
	net_pkt_init( &net_pkt, NC_MY_ID ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_put_bin( &net_pkt, net_my_id, 6 ) ;
	net_put_bin( &net_pkt, net_my_handle, strlen( net_my_handle ) ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_6113( void )
{
	net_pkt_init( &net_pkt, NC_LOBBY_ID ) ;
	net_pkt_kind( &net_pkt, 16 ) ;
	net_put_bin( &net_pkt, net_my_id, strlen( net_my_id ) ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_6114( void )
{
	net_pkt_init( &net_pkt, 0x6114 ) ;
	net_pkt_kind( &net_pkt, 2 ) ;
	net_put_b( &net_pkt, unk_8C1C0ABC ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_6115( void )
{
	net_pkt_init( &net_pkt, 0x6115 ) ;
	net_pkt_kind( &net_pkt, 2 ) ;
	net_put_b( &net_pkt, 0 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_6116( Uint8 no )
{
	net_pkt_init( &net_pkt, 0x6116 ) ;
	net_pkt_kind( &net_pkt, 2 ) ;
	net_put_b( &net_pkt, no ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

/* the game's version */
void net_send_6117( void )
{
	net_pkt_init( &net_pkt, NC_VERSION ) ;
	net_pkt_kind( &net_pkt, 2 ) ;
	net_put_bin( &net_pkt, net_version, 4 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

/* a fight's result */
void net_send_6120( void )
{
	Uint8 a, b ;

	switch( net_rule_adrs->net_no_record ){
	case 0 :
		a = 0 ;
		b = 0 ;
		break ;
	case 1 :
		a = 1 ;
		b = 0 ;
		break ;
	}
	net_pkt_init( &net_pkt, NC_RESULT ) ;
	net_pkt_kind( &net_pkt, 2 ) ;
	net_put_bin( &net_pkt, net_fight_time, 14 ) ;
	net_put_b( &net_pkt, net_cont_sent ) ;
	net_put_b( &net_pkt, net_game_cnt ) ;
	net_put_b( &net_pkt, net_win_cnt ) ;
	net_put_b( &net_pkt, net_lose_cnt ) ;
	net_put_b( &net_pkt, net_draw_cnt ) ;
	net_put_b( &net_pkt, net_end_code ) ;
	net_put_l( &net_pkt, unk_8C26CA3C ) ;
	net_put_b( &net_pkt, a ) ;
	net_put_b( &net_pkt, b ) ;
	net_put_b( &net_pkt, 0 ) ;
	net_put_b( &net_pkt, 0 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
	net_end_code = 0 ;
}

/* a file sent: its size and sum */
void net_send_6121( void )
{
	net_pkt_init( &net_pkt, NC_UPLOAD_HEAD ) ;
	net_pkt_kind( &net_pkt, 2 ) ;
	net_put_w( &net_pkt, net_file_blocks ) ;
	net_put_l( &net_pkt, net_file_size ) ;
	net_put_l( &net_pkt, net_file_sum ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

/* a block of the file sent */
void net_send_6122( Uint16 size )
{
	net_pkt_init( &net_pkt, NC_UPLOAD_BLOCK ) ;
	net_pkt_kind( &net_pkt, 16 ) ;
	net_put_w( &net_pkt, net_file_sent ) ;
	net_put_bin( &net_pkt, net_file_p, size ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
	net_file_p += size ;
}

void net_send_6123( void )
{
	net_pkt_init( &net_pkt, NC_UPLOAD_END ) ;
	net_pkt_kind( &net_pkt, 16 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_6124( void )
{
	net_pkt_init( &net_pkt, NC_UPLOAD_ACK ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_put_w( &net_pkt, net_file_sent ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_613a( void )
{
	net_pkt_init( &net_pkt, NC_USER_BEGIN ) ;
	net_pkt_kind( &net_pkt, 16 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

/* the player's details, each coded */
void net_send_6131( void )
{
	net_code( net_code_buf, net_user_wk.tel, strlen( net_user_wk.tel ) ) ;
	net_pkt_init( &net_pkt, NC_USER_TEL ) ;
	net_pkt_kind( &net_pkt, 2 ) ;
	net_put_bin( &net_pkt, net_code_buf, strlen( net_code_buf ) ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_6132( void )
{
	net_code( net_code_buf, net_user_wk.name, strlen( net_user_wk.name ) ) ;
	net_pkt_init( &net_pkt, NC_USER_NAME ) ;
	net_pkt_kind( &net_pkt, 2 ) ;
	net_put_bin( &net_pkt, net_code_buf, strlen( net_code_buf ) ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_6133( void )
{
	char buf[128] ;

	memset( buf, 0, sizeof( buf ) ) ;
	memset( buf, ' ', 7 ) ;
	strncpy( buf, net_user_wk.zip_code, strlen( net_user_wk.zip_code ) ) ;
	strncpy( &buf[7], net_user_wk.address, strlen( net_user_wk.address ) ) ;
	net_code( net_code_buf, buf, strlen( buf ) ) ;
	net_pkt_init( &net_pkt, NC_USER_ADDRESS ) ;
	net_pkt_kind( &net_pkt, 2 ) ;
	net_put_bin( &net_pkt, net_code_buf, strlen( net_code_buf ) ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_6134( void )
{
	net_code( net_code_buf, net_user_wk.tel2, strlen( net_user_wk.tel2 ) ) ;
	net_pkt_init( &net_pkt, NC_USER_TEL2 ) ;
	net_pkt_kind( &net_pkt, 2 ) ;
	net_put_bin( &net_pkt, net_code_buf, strlen( net_code_buf ) ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_6135( void )
{
	net_pkt_init( &net_pkt, NC_USER_AGE ) ;
	net_pkt_kind( &net_pkt, 2 ) ;
	net_put_b( &net_pkt, net_user_wk.age ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_6136( void )
{
	net_code( net_code_buf, net_user_wk.mail, strlen( net_user_wk.mail ) ) ;
	net_pkt_init( &net_pkt, NC_USER_MAIL ) ;
	net_pkt_kind( &net_pkt, 2 ) ;
	net_put_bin( &net_pkt, net_code_buf, strlen( net_code_buf ) ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_6137( void )
{
	net_pkt_init( &net_pkt, NC_USER_WANT ) ;
	net_pkt_kind( &net_pkt, 2 ) ;
	net_put_b( &net_pkt, net_user_wk.no_want ? 0 : 1 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_6138( void )
{
	net_code( net_code_buf, net_user_wk.note, strlen( net_user_wk.note ) ) ;
	net_pkt_init( &net_pkt, 0x6138 ) ;
	net_pkt_kind( &net_pkt, 2 ) ;
	net_put_bin( &net_pkt, net_code_buf, strlen( net_code_buf ) ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_6139( void )
{
	net_pkt_init( &net_pkt, NC_USER_END ) ;
	net_pkt_kind( &net_pkt, 2 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_recv_6142( void )
{
	net_get_l( &net_my_money, net_cmd_buf ) ;
}

/* the player's record */
void net_recv_6144( void )
{
	Uint8 *p ;

	p = net_get_b( &net_rec_rank, net_cmd_buf ) ;
	p = net_get_l( &net_rank_my_place, p ) ;
	net_get_l( &net_rank_ranked, p ) ;
	if( !net_rank_no ){
		net_my_rank = net_rec_rank ;
		net_my_place = net_rank_my_place ;
		net_ranked_cnt = net_rank_ranked ;
	}
}

void net_recv_6145( void )
{
	Uint8 *p ;

	p = GetRecvData16( &net_rec_games, net_cmd_buf ) ;
	p = GetRecvData16( &net_rec_win, p ) ;
	p = GetRecvData16( &net_rec_lose, p ) ;
	p = GetRecvData16( &net_rec_draw, p ) ;
	p = GetRecvData16( &net_rec_void, p ) ;
	p = net_get_l( &net_rec_pts, p ) ;
	net_get_l( &unk_8C2700D8, p ) ;
	if( !net_rank_no ){
		net_my_games = net_rec_games ;
		net_my_win = net_rec_win ;
		net_my_lose = net_rec_lose ;
		net_my_draw = net_rec_draw ;
		net_my_void = net_rec_void ;
		net_my_pts = net_rec_pts ;
		unk_8C26C0B4 = unk_8C2700D8 ;
	}
}

void net_send_6141( void )
{
	net_pkt_init( &net_pkt, NC_RIVAL_SHOWN ) ;
	net_pkt_kind( &net_pkt, 16 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_6142( void )
{
	net_pkt_init( &net_pkt, NC_MONEY ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_6143( void )
{
	net_pkt_init( &net_pkt, NC_MY_DATA ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_put_bin( &net_pkt, net_my_data, 640 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_6144( Sint8 no )
{
	net_pkt_init( &net_pkt, NC_RANK ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_put_b( &net_pkt, no ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_6145( Sint8 no )
{
	net_pkt_init( &net_pkt, NC_RECORD ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_put_b( &net_pkt, no ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

/* the controls: a keyboard in the fourth port */
void net_send_6148( void )
{
	unk_8C273BFE = 0 ;
	unk_8C273C00 = 0 ;
	if( port_peri[3]->info->type & PDD_DEVTYPE_KEYBOARD ) net_kbd_on = 1 ;
	else net_kbd_on = 0 ;
	net_pkt_init( &net_pkt, NC_CONTROLS ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_put_w( &net_pkt, unk_8C273BFE ) ;
	net_put_w( &net_pkt, unk_8C273C00 ) ;
	net_put_w( &net_pkt, net_kbd_on ) ;
	net_put_w( &net_pkt, 0 ) ;
	net_put_w( &net_pkt, 0 ) ;
	net_put_w( &net_pkt, 0 ) ;
	net_put_w( &net_pkt, 0 ) ;
	net_put_w( &net_pkt, 0 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

/* a number's place among n on a page */
Sint32 net_page_place( Uint8 n, Uint16 no )
{
	Uint16 i ;

	if( no > n ) i = ( no - 1 ) % n ;
	else i = no - 1 ;
	return i ;
}

/* a room's people */
void net_recv_6205( void )
{
	Uint16 no ;
	Uint8 *p ;

	p = GetRecvData16( &no, net_cmd_buf ) ;
	p = GetRecvData16( &net_room_people[no - 1], p ) ;
}

void net_recv_6307( void )
{
	GetRecvDataString( net_ans_str, net_cmd_buf ) ;
}

Sint32 net_recv_6209( void )
{
	GetRecvDataString( net_ans_str, net_cmd_buf ) ;
	return net_hdr.result ;
}

void net_send_6205( Sint16 no )
{
	net_pkt_init( &net_pkt, NC_GAME_PEOPLE ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_put_w( &net_pkt, no ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void Send_Req_PlazaEntry( Sint16 no )
{
	net_pkt_init( &net_pkt, NC_MENU_SEL ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_put_w( &net_pkt, no ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_6208( void )
{
	net_pkt_init( &net_pkt, 0x6208 ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

/* the fight asked for */
void net_send_6209( void )
{
	NET_REQ *req = &net_req ;

	net_pkt_init( &net_pkt, NC_FIGHT_REQ ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_put_w( &net_pkt, req->game ) ;
	net_put_w( &net_pkt, req->req_kind ) ;
	net_put_w( &net_pkt, req->room ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

/* the people of the tournament's lobby */
void net_recv_6303( void )
{
	Uint16 no ;
	Uint8 *p ;

	p = GetRecvData16( &no, net_cmd_buf ) ;
	p = GetRecvData16( &net_lobby_people[no - 1], p ) ;
}

void net_send_6303( Sint16 no )
{
	net_pkt_init( &net_pkt, NC_LOBBY_PEOPLE ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_put_w( &net_pkt, no ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_6305( Sint16 no )
{
	net_pkt_init( &net_pkt, NC_GAME_SEL ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_put_w( &net_pkt, no ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_6306( void )
{
	net_pkt_init( &net_pkt, NC_GAMES_EXIT ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_recv_6401( void )
{
	GetRecvData16( &net_room_cnt, net_cmd_buf ) ;
}

/* a room's name */
void Acc_RoomTitle( void )
{
	Uint16 no, i ;
	NET_ROOM *room ;

	GetRecvData16( &no, net_cmd_buf ) ;
	i = net_page_place( 10, no ) ;
	room = &net_room_list[i] ;
	if( room->no == no ){
		room->known |= 4 ;
		GetRecvDataString( room->name, &net_cmd_buf[2] ) ;
	}
}

void net_recv_6403( void )
{
	Uint16 no, i ;
	NET_ROOM *room ;

	GetRecvData16( &no, net_cmd_buf ) ;
	i = net_page_place( 10, no ) ;
	room = &net_room_list[i] ;
	if( room->no == no ){
		room->known |= 1 ;
		GetRecvData16( &room->people, &net_cmd_buf[2] ) ;
	}
}

void Acc_RoomStatus( void )
{
	Uint16 no, i ;
	NET_ROOM *room ;

	GetRecvData16( &no, net_cmd_buf ) ;
	i = net_page_place( 10, no ) ;
	room = &net_room_list[i] ;
	if( room->no == no ){
		room->known |= 2 ;
		net_get_b( &room->state, &net_cmd_buf[2] ) ;
	}
}

void net_recv_640c( void )
{
	GetRecvDataString( net_ans_str, net_cmd_buf ) ;
}

void net_send_6401( void )
{
	net_pkt_init( &net_pkt, NC_ROOM_CNT ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_6402( Sint16 no )
{
	net_pkt_init( &net_pkt, NC_ROOM_NAME ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_put_w( &net_pkt, no ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_6403( Sint16 no )
{
	net_pkt_init( &net_pkt, NC_ROOM_PEOPLE ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_put_w( &net_pkt, no ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_6404( Sint16 no )
{
	net_pkt_init( &net_pkt, NC_ROOM_STATE ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_put_w( &net_pkt, no ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_6406( Sint16 no )
{
	net_pkt_init( &net_pkt, NC_ROOM_SEL ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_put_w( &net_pkt, no ) ;
	net_put_w( &net_pkt, 0 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_6408( void )
{
	net_pkt_init( &net_pkt, NC_ROOMS_EXIT ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_recv_6505( void )
{
	GetRecvDataString( net_ans_str, net_cmd_buf ) ;
}

void net_recv_6506( void )
{
	GetRecvData16( &net_req_cnt, net_cmd_buf ) ;
}

void net_send_6501( void )
{
	net_pkt_init( &net_pkt, NC_ROOM_EXIT ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_6504_on( void )
{
	net_pkt_init( &net_pkt, NC_WAIT ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_put_b( &net_pkt, 1 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_6504_off( void )
{
	net_pkt_init( &net_pkt, NC_WAIT ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_put_b( &net_pkt, 0 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_6506( void )
{
	net_pkt_init( &net_pkt, NC_REQ_CNT ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

/* a fight's call: who calls */
void Acc_ChatMessage( void )
{
	Uint8 *p ;

	p = GetRecvDataString( net_caller_id, net_cmd_buf ) ;
	p = GetRecvDataString( net_caller_handle, p ) ;
	p = GetRecvDataString( net_caller_mes, p ) ;
	p = net_get_b( &net_caller_col0, p ) ;
	p = net_get_b( &net_caller_col1, p ) ;
	p = net_get_b( &net_caller_col2, p ) ;
	net_get_b( &net_caller_col3, p ) ;
	net_chat_say( net_caller_id, net_caller_handle, net_caller_mes, net_caller_col0, net_caller_col1, net_caller_col2, net_caller_col3 ) ;
}

/* the fight asked for, as the server answers: its room's place */
Sint32 Acc_UserSite( void )
{
	NET_REQ *req = &net_req ;
	Uint8 *p ;
	Uint8 c ;

	if( net_hdr.result ){
		GetRecvDataString( net_ans_str, net_cmd_buf ) ;
	} else {
		p = GetRecvData16( &net_req.game, net_cmd_buf ) ;
		p = GetRecvData16( &net_req.req_kind, p ) ;
		p = GetRecvData16( &net_req.room, p ) ;
		p = net_get_b( &net_req.find_ans, p ) ;
		p = net_get_b( &c, p ) ;
		p = GetRecvDataString( net_req.place, p ) ;
		return req->find_ans ;
	}
	return net_hdr.result ;
}

/* a message to all, from the server */
void net_recv_6706( void )
{
	Uint8 *p ;

	net_srv_mes_flag = 1 ;
	p = GetRecvDataString( net_srv_title, net_cmd_buf ) ;
	p = GetRecvDataString( net_srv_mes, p ) ;
}

/* a fight's call made */
void net_recv_6708( void )
{
	net_riv_names_get() ;
	net_call = net_call_kind + 1 ;
	fight_appear() ;
}

Sint32 net_recv_6707( void )
{
	GetRecvDataString( net_ans_str, net_cmd_buf ) ;
	return net_hdr.result ;
}

/* the text keyed in, sent */
void net_send_6701( void )
{
	net_pkt_init( &net_pkt, NC_TEXT ) ;
	net_pkt_kind( &net_pkt, 16 ) ;
	net_put_bin( &net_pkt, net_kbd_text, strlen( net_kbd_text ) ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_6703( void )
{
	net_pkt_init( &net_pkt, NC_FIND ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_put_bin( &net_pkt, net_target_id, strlen( net_target_id ) ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_6706( Sint8 no )
{
	net_pkt_init( &net_pkt, NC_SRV_MES ) ;
	net_pkt_kind( &net_pkt, 2 ) ;
	net_put_b( &net_pkt, no ) ;
	net_put_bin( &net_pkt, net_my_id, strlen( net_my_id ) ) ;
	net_put_bin( &net_pkt, net_srv_mes, strlen( net_srv_mes ) ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void Send_CallRequest( Sint8 no )
{
	memcpy( net_riv_id, net_target_id, 6 ) ;
	net_pkt_init( &net_pkt, NC_CALL ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_put_b( &net_pkt, no ) ;
	net_put_bin( &net_pkt, net_riv_id, strlen( net_riv_id ) ) ;
	net_put_bin( &net_pkt, net_my_mes, strlen( net_my_mes ) ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

/* a fight's call answered */
void net_send_6708( Sint8 no )
{
	net_pkt_init( &net_pkt, NC_CALL_ANS ) ;
	net_pkt_kind( &net_pkt, 2 ) ;
	net_put_b( &net_pkt, no ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_recv_6902( void )
{
	net_get_b( &net_my_side, net_cmd_buf ) ;
}

/* the rival and the fight's rules */
void Acc_VsPlayerInfomation( void )
{
	Uint8 *p ;

	p = GetRecvDataString( net_riv_id, net_cmd_buf ) ;
	p = GetRecvDataString( net_riv_handle, p ) ;
	p = net_get_bin( net_riv_data, p ) ;
	p = GetRecvData16( &net_riv_rank, p ) ;
	p = GetRecvData16( &net_riv_win, p ) ;
	p = GetRecvData16( &net_riv_lose, p ) ;
	p = GetRecvData16( &net_riv_draw, p ) ;
	p = GetRecvData16( &net_riv_void, p ) ;
}

void net_recv_6904( void )
{
	net_get_bin( net_rules, net_cmd_buf ) ;
}

void net_recv_6905( void )
{
	GetRecvDataString( net_fight_time, net_cmd_buf ) ;
}

void net_recv_6906( void )
{
	GetRecvDataString( net_dial_no, net_cmd_buf ) ;
}

void net_send_6902( Sint8 no )
{
	net_pkt_init( &net_pkt, NC_SIDE ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_put_b( &net_pkt, no ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_6903( void )
{
	net_pkt_init( &net_pkt, NC_RIVAL ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_6904( void )
{
	net_pkt_init( &net_pkt, NC_RULES ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_6905( void )
{
	net_pkt_init( &net_pkt, NC_FIGHT_TIME ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_6906( void )
{
	net_pkt_init( &net_pkt, NC_DIAL_NO ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

/* a list of names */
void net_recv_6801( void )
{
	Uint8 *p ;
	Sint32 i ;

	p = net_get_b( &net_news_kinds, net_cmd_buf ) ;
	for( i = 0 ; i < net_news_kinds ; i ++ ) p = GetRecvDataString( net_news_kind_name[i], p ) ;
}

void net_recv_6802( void )
{
	GetRecvDataString( net_news_kind_mes[net_news_kind_no], net_cmd_buf ) ;
}

void net_send_6801( void )
{
	net_pkt_init( &net_pkt, NC_NEWS_KINDS ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_6802( Uint8 no )
{
	net_pkt_init( &net_pkt, NC_NEWS_KIND_MES ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_put_b( &net_pkt, no ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

/* the files' names and notes */
void net_recv_6841( void )
{
	Uint8 *p ;
	Sint32 i ;

	p = net_get_b( &net_file_cnt, net_cmd_buf ) ;
	for( i = 0 ; i < net_file_cnt ; i ++ ){
		p = GetRecvDataString( net_file_name[i], p ) ;
		p = GetRecvDataString( net_file_line[i], p ) ;
	}
}

/* a file to come: its size and sum */
void net_recv_6842( void )
{
	Uint8 *p ;

	p = GetRecvData16( &net_file_blocks, net_cmd_buf ) ;
	p = net_get_l( &net_file_size, p ) ;
	p = net_get_l( &net_file_sum, p ) ;
}

/* a block of the file */
void net_recv_6843( void )
{
	Uint16 size ;
	Uint16 no ;
	Uint8 *p ;

	p = GetRecvData16( &no, net_cmd_buf ) ;
	p = GetRecvData16( &size, p ) ;
	GetRecvDataOption( net_file_p, p, size ) ;
	net_file_p += size ;
}

void net_recv_6845( void )
{
	Uint8 *p ;

	p = GetRecvDataString( net_echo_str, net_cmd_buf ) ;
	p = GetRecvData16( &net_echo_w, p ) ;
}

void net_send_6841( void )
{
	net_pkt_init( &net_pkt, NC_FILE_LIST ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void Send_Req_DownLoadData( Uint8 no )
{
	net_pkt_init( &net_pkt, NC_FILE_HEAD ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_put_bin( &net_pkt, net_file_name[no], strlen( net_file_name[no] ) ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void Send_DownLoadPing( void )
{
	net_pkt_init( &net_pkt, NC_FILE_ECHO ) ;
	net_pkt_kind( &net_pkt, 2 ) ;
	net_put_bin( &net_pkt, net_echo_str, strlen( net_echo_str ) ) ;
	net_put_w( &net_pkt, net_echo_w ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void Acc_PatchInfomation( void )
{
	Uint8 *p ;

	p = GetRecvDataString( net_ver_buf, net_cmd_buf ) ;
}

void Acc_PatchHeader( void )
{
	Uint8 *p ;

	p = GetRecvData16( &net_file_blocks, net_cmd_buf ) ;
	p = net_get_l( &net_file_size, p ) ;
	p = net_get_l( &net_file_sum, p ) ;
}

void Acc_PatchData( void )
{
	Uint16 size ;
	Uint16 no ;
	Uint8 *p ;

	p = GetRecvData16( &no, net_cmd_buf ) ;
	p = GetRecvData16( &size, p ) ;
	GetRecvDataOption( net_file_p, p, size ) ;
	net_file_p += size ;
}

void Acc_PatchPing( void )
{
	Uint8 *p ;

	p = net_get_b( &net_echo_b1, net_cmd_buf ) ;
	p = net_get_b( &net_echo_b2, p ) ;
	p = GetRecvData16( &net_echo_w, p ) ;
}

void net_send_6861( void )
{
	net_pkt_init( &net_pkt, NC_PATCH_VER ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_put_b( &net_pkt, unk_8C1C0ABC ) ;
	net_put_b( &net_pkt, unk_8C1C0AC0 ) ;
	net_put_bin( &net_pkt, net_ver_buf, 4 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void Send_PatchPing( void )
{
	net_pkt_init( &net_pkt, NC_PATCH_ECHO ) ;
	net_pkt_kind( &net_pkt, 2 ) ;
	net_put_b( &net_pkt, net_echo_b1 ) ;
	net_put_b( &net_pkt, net_echo_b2 ) ;
	net_put_w( &net_pkt, net_echo_w ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void Acc_TopRankingTag( void )
{
	Uint8 *p ;
	Sint32 i ;

	p = net_get_b( &net_rank_cnt, net_cmd_buf ) ;
	for( i = 0 ; i < net_rank_cnt ; i ++ ) p = GetRecvDataString( net_rank_name[i], p ) ;
}

void Acc_TopRankingSuu( void )
{
	GetRecvData16( &net_rank_players, net_cmd_buf ) ;
}

void Acc_TopRanking( void )
{
	Uint16 no ;
	Sint32 n ;
	Uint8 *p ;

	p = GetRecvData16( &no, net_cmd_buf ) ;
	n = net_page_place( 5, net_rank_req_page ) ;
	p = GetRecvDataString( net_rank_page[n], p ) ;
}

void Send_Req_TopRankingTag( void )
{
	net_pkt_init( &net_pkt, NC_RANK_NAMES ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void Send_Req_TopRankingSuu( Uint8 no )
{
	net_pkt_init( &net_pkt, NC_RANK_PLAYERS ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_put_b( &net_pkt, no ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void Send_Req_TopRanking( Uint8 no, Uint16 page, Uint16 n )
{
	net_pkt_init( &net_pkt, NC_RANK_PAGE ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_put_b( &net_pkt, no ) ;
	net_put_w( &net_pkt, page ) ;
	net_put_w( &net_pkt, n ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void Acc_InvitationTag( void )
{
	Uint8 *p ;

	p = GetRecvDataString( net_srv_lines[0], net_cmd_buf ) ;
	p = GetRecvDataString( net_srv_lines[1], p ) ;
	p = net_get_b( &net_list_pages, p ) ;
}

void Acc_InvitationText( void )
{
	Uint8 *p ;
	Sint32 i ;

	p = GetRecvDataString( net_list_title, net_cmd_buf ) ;
	p = net_get_b( &net_news_cnt, p ) ;
	if( net_news_cnt ){
		if( net_news_cnt >= 5 ) net_news_cnt = 5 ;
		for( i = 0 ; i < net_news_cnt ; i ++ ) p = net_get_b( &net_news_no[i], p ) ;
	}
}

void Acc_Ans_InvitationAgree( void )
{
	GetRecvDataString( net_ans_str, net_cmd_buf ) ;
}

void net_recv_6813( void )
{
	Uint8 *p ;

	p = GetRecvDataString( net_news_titles[net_news_got - 1], net_cmd_buf ) ;
	p = GetRecvDataString( net_news_texts[net_news_got - 1], p ) ;
}

void Send_Req_InvitationTag( void )
{
	net_pkt_init( &net_pkt, NC_SRV_LINES ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void Send_Req_InvitationText( Uint8 no )
{
	net_pkt_init( &net_pkt, NC_NEWS_LIST ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_put_b( &net_pkt, no ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void Send_Req_InvitationAgree( Uint8 no )
{
	net_pkt_init( &net_pkt, NC_NEWS_ANS ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_put_b( &net_pkt, no ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_6813( Uint8 no )
{
	net_pkt_init( &net_pkt, NC_NEWS ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_put_b( &net_pkt, no ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_recv_6820( void )
{
	Uint8 *p ;

	p = GetRecvDataString( net_topic_ver, net_cmd_buf ) ;
	p = GetRecvDataString( net_topic_seen, p ) ;
}

void net_recv_6821( Uint8 no )
{
	Uint8 *p ;

	p = GetRecvDataString( net_topic_title[no], net_cmd_buf ) ;
	p = GetRecvDataString( net_topic_text[no], p ) ;
}

void net_recv_6822( void )
{
}

void net_recv_6823( void )
{
	GetRecvDataString( net_ans_str, net_cmd_buf ) ;
}

void net_send_6820( void )
{
	net_pkt_init( &net_pkt, NC_TOPIC_VER ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_put_bin( &net_pkt, net_version_p, 4 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_6823( void )
{
	net_pkt_init( &net_pkt, NC_TOPIC_SEEN ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_put_bin( &net_pkt, net_topic_ver, 4 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_recv_6830( void )
{
	net_get_b( &net_list_kind, net_cmd_buf ) ;
}

void net_recv_6831( void )
{
	GetRecvDataString( net_buf->text, net_cmd_buf ) ;
}

void net_recv_6832( void )
{
	GetRecvData16( &net_list_sec, net_cmd_buf ) ;
}

/* the first list's pages and size */
void net_recv_6833( void )
{
	Uint8 *p ;

	p = GetRecvData16( &net_lists.pages1, net_cmd_buf ) ;
	p = net_get_l( &net_lists.total1, p ) ;
}

/* a page of the first list, added to what has come */
void net_recv_6834( void )
{
	Uint8 *p ;
	Uint16 n ;
	Uint16 page ;

	p = GetRecvData16( &page, net_cmd_buf ) ;
	p = GetRecvData16( &n, p ) ;
	net_lists.size1 += n ;
	if( net_lists.size1 <= 0x900 ){
		GetRecvDataOption( net_lists.list1, p, n ) ;
		net_lists.list1 += n ;
	}
}

/* the second list's pages and size */
void net_recv_6835( void )
{
	Uint8 *p ;

	p = GetRecvData16( &net_lists.pages2, net_cmd_buf ) ;
	p = net_get_l( &net_lists.total2, p ) ;
}

/* a page of the second list */
void net_recv_6836( void )
{
	Uint8 *p ;
	Uint16 n ;
	Uint16 page ;

	p = GetRecvData16( &page, net_cmd_buf ) ;
	p = GetRecvData16( &n, p ) ;
	net_lists.size2 += n ;
	if( net_lists.size2 <= 0x300 ){
		GetRecvDataOption( net_lists.list2, p, n ) ;
		net_lists.list2 += n ;
	}
}

void net_send_6830( void )
{
	net_pkt_init( &net_pkt, NC_LIST_KIND ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_6831( Sint8 no )
{
	net_pkt_init( &net_pkt, NC_LIST_TEXT ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_put_b( &net_pkt, no ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_6832( Sint8 no )
{
	net_pkt_init( &net_pkt, NC_LIST_SEC ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_put_b( &net_pkt, no ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_6833( Sint8 no )
{
	net_pkt_init( &net_pkt, NC_LIST1_SIZE ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_put_b( &net_pkt, no ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_6835( Sint8 no )
{
	net_pkt_init( &net_pkt, NC_LIST2_SIZE ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_put_b( &net_pkt, no ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_7001( void )
{
	net_pkt_init( &net_pkt, NC_ENTRY ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_7002( void )
{
	net_pkt_init( &net_pkt, NC_MY_ENTRY ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void Send_Req_FightTournament( void )
{
	net_pkt_init( &net_pkt, NC_TOUR_STATE ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void Send_Req_TrEndSignal( void )
{
	net_pkt_init( &net_pkt, NC_TOUR_TOP ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void Send_BattleResultTournament( void )
{
	Uint8 c ;

	if( net_win_cnt == 0 ) c = 0 ;
	else c = 1 ;
	net_pkt_init( &net_pkt, NC_TOUR_BACK ) ;
	net_pkt_kind( &net_pkt, 16 ) ;
	net_put_b( &net_pkt, c ) ;
	net_put_w( &net_pkt, net_gallery_no ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void Send_Req_TournamentStatus( void )
{
	net_pkt_init( &net_pkt, NC_ENTRY_STATE ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void Send_Req_TrEntryJoin( void )
{
	net_pkt_init( &net_pkt, NC_ENTRY_CNT ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void Send_Req_TrEntryList( Uint8 no )
{
	net_pkt_init( &net_pkt, NC_ENTRY_NO ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_put_b( &net_pkt, no ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_700a( void )
{
	net_pkt_init( &net_pkt, NC_DRAW ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_700c( void )
{
	net_pkt_init( &net_pkt, NC_LOBBY_MES ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_put_b( &net_pkt, 1 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_700d( void )
{
	net_pkt_init( &net_pkt, NC_TOUR_TEXT ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_700e( void )
{
	net_pkt_init( &net_pkt, NC_ENTRY_TEXT ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_700f( Uint8 no )
{
	net_pkt_init( &net_pkt, NC_DRAW_BLOCK ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_put_b( &net_pkt, no ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_7010( void )
{
	net_pkt_init( &net_pkt, NC_SEC_LEFT ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

Sint32 net_recv_7001_ans( void )
{
	Uint8 c ;

	net_get_b( &c, net_cmd_buf ) ;
	return c ;
}

Sint32 net_recv_7001( void )
{
	memcpy( &net_entry_ans, net_cmd_buf, 1 ) ;
	return net_entry_ans ;
}

/* our own entry's place and marks */
void net_recv_7002( void )
{
	Uint8 *p ;

	p = net_get_b( &net_my_entry.block, net_cmd_buf ) ;
	p = net_get_b( &net_my_entry.place, p ) ;
	p = net_get_b( &net_my_entry.round, p ) ;
	p = net_get_b( &net_my_entry.win, p ) ;
	p = net_get_b( &net_my_entry.out, p ) ;
}

Sint32 net_recv_7003( void )
{
	Uint8 c ;

	memcpy( &c, net_cmd_buf, 1 ) ;
	return c ;
}

Sint32 net_recv_7005( void )
{
	Uint8 *p ;
	Uint8 c ;

	p = net_get_b( &c, net_cmd_buf ) ;
	p = net_get_b( &net_tour_top[0].block, p ) ;
	p = net_get_b( &net_tour_top[0].place, p ) ;
	p = net_get_b( &net_tour_top[1].block, p ) ;
	p = net_get_b( &net_tour_top[1].place, p ) ;
	return c ;
}

void net_recv_7006( void )
{
	net_entry_state = net_cmd_buf[0] ;
}

void net_recv_7007( void )
{
	Uint8 n ;

	net_entry_cnt = net_cmd_buf[0] ;
	n = net_cmd_buf[1] ;
	if( !n || net_entry_now < n ) net_entry_now = n ;
	net_entry_last_page = ( net_entry_cnt - 1 ) / 8 ;
}

void net_recv_7008( Sint32 no )
{
	Uint8 *p ;
	Uint8 c ;

	p = net_get_b( &c, net_cmd_buf ) ;
	if( net_entry_req_no == c ){
		net_entry_list[net_entry_got].place = c ;
		p = GetRecvDataString( net_entry_list[net_entry_got].id, p ) ;
		p = GetRecvDataString( net_entry_list[net_entry_got].handle, p ) ;
	}
}

/* the draw: each block's players, and those who went on to the second and third rounds */
void net_recv_700a( void )
{
	int i, j, k ;
	Uint8 cnt, lo, hi, round, no ;

	memset( net_draw_round_2, 0, sizeof( net_draw_round_2 ) ) ;
	memset( net_draw_round_3, 0, sizeof( net_draw_round_3 ) ) ;
	GetRecvDataOption( &net_draw_buf, &net_cmd_buf[2], sizeof( net_draw_buf ) ) ;
	cnt = net_entry_cnt ;
	if( net_entry_cnt <= 8 ) cnt = 8 ;
	k = 0 ;
	for( i = 0 ; i < cnt / 8 ; i ++ ){
		for( j = 0 ; j < 8 ; j ++ ){
			lo = net_draw_buf[k] & 15 ;
			hi = net_draw_buf[k] >> 7 & 1 ;
			k ++ ;
			if( 0 ) hi = 15 ;	/* left out of the build */
			if( lo <= 2 ) round = 1 ;
			else if( lo <= 5 ) round = 2 ;
			else round = 3 ;
			net_tour_entry[i][j].win = lo ;
			net_tour_entry[i][j].out = hi ;
			net_tour_entry[i][j].round = round ;
			if( round == 2 ){
				no = net_tour_entry[i][j].block ;
				net_draw_round_2[( no - 1 ) / 8][( no - 1 ) & 7] = net_tour_entry[i][j] ;
				net_draw_round_2[( no - 1 ) / 8][( no - 1 ) & 7].win = lo - 3 ;
			}
			else if( round == 3 ){
				no = net_tour_entry[i][j].block ;
				net_draw_round_2[( no - 1 ) / 8][( no - 1 ) & 7] = net_tour_entry[i][j] ;
				net_draw_round_2[( no - 1 ) / 8][( no - 1 ) & 7].win = lo - 3 ;
				net_draw_round_3[0][( no - 1 ) / 8] = net_tour_entry[i][j] ;
				net_draw_round_3[0][( no - 1 ) / 8].win = lo - 6 ;
			}
		}
	}
}

void net_recv_700c( void )
{
	Uint8 *p ;
	Uint8 c ;

	p = net_get_b( &c, net_cmd_buf ) ;
	p = GetRecvDataString( net_lobby_mes, p ) ;
}

void net_recv_700d( void )
{
	GetRecvDataString( net_tour_text, net_cmd_buf ) ;
}

void net_recv_700e( void )
{
	GetRecvDataString( net_entry_text, net_cmd_buf ) ;
}

/* a block of the draw: its eight players' names */
void net_recv_700f( void )
{
	Uint8 *p ;
	Uint8 c ;
	int j ;
	NET_ENTRY *e ;

	p = net_get_b( &c, net_cmd_buf ) ;
	for( j = 0 ; j < 8 ; j ++ ){
		e = &net_tour_entry[c - 1][j] ;
		e->block = c ;
		e->place = j + 1 ;
		p = GetRecvDataString( e->id, p ) ;
		p = GetRecvDataString( e->handle, p ) ;
	}
}

void net_recv_7010( void )
{
	Uint16 w ;

	GetRecvData16( &w, net_cmd_buf ) ;
	if( w ){
		net_sec_left = w ;
		net_sec_frames = 60 ;
	}
}

void net_recv_7011( void )
{
	GetRecvData16( &net_gallery_no, net_cmd_buf ) ;
}

void net_recv_7013( Sint32 no )
{
	Uint8 *p ;
	Uint8 c ;

	p = net_get_b( &c, net_cmd_buf ) ;
	if( net_entry_page * 8 < c && c < net_entry_page * 8 + 9 ){
		net_entry_list[( c - 1 ) & 7].place = c ;
		p = GetRecvDataString( net_entry_list[( c - 1 ) & 7].id, p ) ;
		p = GetRecvDataString( net_entry_list[( c - 1 ) & 7].handle, p ) ;
	}
}

/* the server's texts with tags: <BODY>, <SIZE=n>, <COLOR=n>, <BR>, <CENTER>, <LEFT>, <RIGHT>, <LF=n>
   and <END>, cut into lines and drawn */

/* a tag's name, after its '<': up to its '>', or END if there is none */
void net_tag_name( void )
{
	char *p ;
	Uint16 n ;

	p = net_tag_buf ;
	memset( net_tag_buf, 0, sizeof( net_tag_buf ) ) ;
	n = 0 ;
	while( 1 ){
		if( ( *p = *net_text_p ) == '>' ) break ;
		else {
			n ++ ;
			net_text_p ++ ;
			p ++ ;
			if( n >= 25 || SJIS_1ST( (Uint8)*net_text_p ) ){
				memset( net_tag_buf, 0, sizeof( net_tag_buf ) ) ;
				strcpy( net_tag_buf, "END" ) ;
				net_text_end = 2 ;
				return ;
			}
		}
	}
	net_text_p ++ ;
}

const char net_version[] = "1000" ;	/* the game's version */

char *net_tag_test[10] = {	/* texts to try the tags with */
	"<BODY><CENTER>てすと<COLOR=1>てすとてすと<BR>",
	"<BODY><COLOR=0>黒<COLOR=1>赤<COLOR=2>緑<COLOR=3>黄<BR>",
	"<BODY><COLOR=4>青<COLOR=5>桃<COLOR=6>空<COLOR=7>白<BR>",
	"<BODY><COLOR=4>ABC<COLOR=5>DEF<COLOR=6>GHI<COLOR=7>JKL<BR>",
	"<BODY><COLOR=4>\\<<COLOR=5>DEF<COLOR=6>GHI<COLOR=7>JKL<BR>",
	"<BODY><COLOR=4>あ\\<<COLOR=5>DEF<COLOR=6>GHI<COLOR=7>JKL<BR>",
	"<BODY><RIGHT>黒<COLOR=1>赤<COLOR=2>緑<COLOR=3>黄<BR>",
	"<BODY><RIGHT>DEF<COLOR=6>GHI<COLOR=7>JKL<BR>",
	"<BODY><CENTER>黒<COLOR=1>赤<COLOR=2>緑<COLOR=3>黄<BR>",
	"<BODY><CENTER>DEF<COLOR=6>GHI<COLOR=7>JKL<BR>",
} ;
char net_game_dummy[] = "<C" ;	/* not read */

/* the tag read: its bit in the line, and its number */
void net_tag_read( void )
{
	static char *tag_tbl[10] = {
		"DUMMY", "BODY", "SIZE", "COLOR", "BR", "CENTER", "LEFT", "RIGHT", "END", "LF",
	} ;
	char buf[8] ;
	int no ;

	for( no = 0 ; no < 10 ; no ++ ){
		if( strstr( net_tag_buf, tag_tbl[no] ) ) break ;
	}
	switch( no ){
	case 1 :
		net_line_p->tags |= 0x01 ;
		break ;
	case 4 :
		net_line_p->tags |= 0x08 ;
		break ;
	case 5 :
		net_line_p->tags |= 0x10 ;
		break ;
	case 6 :
		net_line_p->tags |= 0x20 ;
		break ;
	case 7 :
		net_line_p->tags |= 0x40 ;
		break ;
	case 8 :
		net_line_p->tags |= 0x80 ;
		break ;
	case 2 :
		net_line_p->tags |= 0x02 ;
		net_line_p->size = net_tag_buf[5] - '0' ;
		if( net_line_p->size > 10 ) net_line_p->size = 5 ;
		break ;
	case 3 :
		memset( buf, 0, sizeof( buf ) ) ;
		net_line_p->tags |= 0x04 ;
		if( net_tag_buf[6] >= '0' && net_tag_buf[6] <= '9' ) net_line_p->col = net_tag_buf[6] - '0' ;
		else if( net_tag_buf[6] >= 'a' && net_tag_buf[6] <= 'f' ) net_line_p->col = net_tag_buf[6] - 'a' + 10 ;
		else net_line_p->col = net_tag_buf[6] - 'A' + 10 ;
		if( net_line_p->col > 15 ) net_line_p->col = 7 ;
		break ;
	case 9 :
		net_line_p->tags |= 0x100 ;
		net_line_p->lf = net_tag_buf[3] - '0' ;
		if( net_line_p->lf > 9 ) net_line_p->lf = 9 ;
		break ;
	default :
		break ;
	}
	net_tag_no = no ;
}

/* the tags at the cursor, up to a <BR>, <END> or <LF> */
void net_tag_scan( void )
{
	int c ;

	if( *net_text_p == '\\' ) return ;
	if( *net_text_p != '<' ) return ;
	do {
		c = (Uint8)*net_text_p ;
		if( SJIS_1ST( c ) ) return ;
		if( c != '<' ) return ;
		net_text_p ++ ;
		net_tag_name() ;
		net_tag_read() ;
	} while( !( net_line_p->tags & 0x188 ) ) ;
}

/* the text cut into lines, up to a <BR>, <END> or <LF> */
void Analysis_StringData( void )
{
	Uint8 n ;
	int c ;

	memset( net_text_line, 0, sizeof( net_text_line ) ) ;
	net_line_prev = net_line_p = net_text_line ;
	net_line_len = 0 ;
	net_tag_no = 0 ;
	n = 0 ;
	while( net_tag_no != 4 && net_tag_no != 8 && net_tag_no != 9 ){
		for( ; ; ){
			if( n > 30 ){
				net_text_end = 1 ;
				return ;
			}
			c = (Uint8)*net_text_p ;
			if( !SJIS_1ST( c ) ){
				if( *net_text_p == '\0' ){
					net_text_end = 1 ;
					return ;
				}
				net_tag_no = 0 ;
				net_tag_scan() ;
				if( net_tag_no == 0 ){
					net_line_len ++ ;
					if( *net_text_p == '\\' ){
						net_text_p += 1 ;
						net_line_p->tags = 1 ;
						net_line_p->str = net_text_p ;
						net_line_p->len = 1 ;
						net_line_prev = net_line_p ;
						net_line_p ++ ;
						n ++ ;
					} else {
						net_text_p ++ ;
						net_line_prev->len ++ ;
					}
				}
				else {
					if( net_tag_no == 8 || net_tag_no == 4 || net_tag_no == 9 ){
						if( net_text_end != 2 && net_tag_no == 8 ) net_text_end = 1 ;
						return ;
					}
					if( *net_text_p == '\\' ){
						net_text_p ++ ;
						net_line_p->len = 1 ;
						net_line_len ++ ;
					}
					else net_line_p->len = 0 ;
					net_line_p->str = net_text_p ;
					net_line_prev = net_line_p ;
					net_line_p ++ ;
					n ++ ;
				}
			}
			else {
				net_text_p += 2 ;
				net_line_prev->len += 2 ;
				net_line_len += 2 ;
			}
		}
	}
}

/* the lines drawn, with their tags' sizes, colours and places */
void Display_StringData( void )
{
	static Uint8 col_tbl[16] = {
		0x1f, 0x02, 0x18, 0x04, 0x15, 0x19, 0x03, 0x00,
		0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
	} ;
	static Float size_tbl[11] = {
		0.5f, 0.6f, 0.7f, 0.8f, 0.9f, 1.0f, 1.1f, 1.2f, 1.3f, 1.4f, 1.5f,
	} ;
	int no ;
	int i ;

	if( net_text_end == 2 ) return ;
	net_line_p = net_text_line ;
	for( i = 0 ; i < 30 ; i ++ ){
		if( !net_line_p->len && !net_line_p->tags ) return ;
		net_line_tags = net_line_p->tags ;
		for( no = 1 ; no < 17 ; no ++ ){
			if( net_line_tags & 1 ){
				net_line_tags = net_line_tags >> 1 ;
				switch( no ){
				case 1 :
					switch( net_line_align ){
					case 5 :
						net_line_indent = 18 - ( net_line_len >> 1 ) ;
						net_text_x = net_text_x0 + size_tbl[net_text_size] / 2.0f * net_line_indent * 24.0f ;
						break ;
					case 6 :
						net_text_x = net_text_x0 ;
						break ;
					case 7 :
						net_line_indent = 36 - net_line_len ;
						net_text_x = net_text_x0 + size_tbl[net_text_size] / 2.0f * net_line_indent * 24.0f ;
						break ;
					}
					break ;
				case 4 :
					net_text_x = net_text_x0 ;
					net_text_y += size_tbl[net_text_size] * 24.0f ;
					break ;
				case 5 :
					net_line_align = 5 ;
					net_line_indent = 18 - ( net_line_len >> 1 ) ;
					net_text_x = net_text_x0 + size_tbl[net_text_size] / 2.0f * net_line_indent * 24.0f ;
					break ;
				case 6 :
					net_line_align = 6 ;
					net_text_x = net_text_x0 ;
					break ;
				case 7 :
					net_line_align = 7 ;
					net_line_indent = 36 - net_line_len ;
					net_text_x = net_text_x0 + size_tbl[net_text_size] / 2.0f * net_line_indent * 24.0f ;
					break ;
				case 8 :
					return ;
				case 2 :
					net_text_size = net_line_p->size ;
					break ;
				case 3 :
					if( 1 ) font_col_set( col_tbl[net_line_p->col] ) ;
					else font_col_set( col_tbl[net_line_p->col] ) ;	/* never run */
					if( 0 ) font_col_set( col_tbl[net_line_p->col] ) ;	/* left out of the build */
					break ;
				case 9 :
					net_text_x = net_text_x0 ;
					net_text_y += size_tbl[net_text_size] * net_line_p->lf * 24.0f ;
					break ;
				}
			}
			else {
				net_line_tags = net_line_tags >> 1 ;
				if( net_line_tags == 0 ) break ;
			}
		}
		if( net_line_p->len && net_line_p->str ){
			memset( net_line_buf, 0, sizeof( net_line_buf ) ) ;
			memcpy( net_line_buf, net_line_p->str, net_line_p->len ) ;
			net_line_buf[net_line_p->len] = '\0' ;
			font_zoom_set( size_tbl[net_text_size], size_tbl[net_text_size] ) ;
			font_print( net_text_x, net_text_y, net_text_z, net_line_buf ) ;
			net_text_x += size_tbl[net_text_size] / 2.0f * net_line_p->len * 24.0f ;
		}
		net_line_p ++ ;
	}
}

/* a text with tags drawn at x, y */
void nwDispStr_Html( Float x, Float y, Float z, char *str )
{
	if( SJIS_1ST( (Uint8)*str ) ) return ;
	net_text_x = x ;
	net_text_y = y ;
	net_text_z = z ;
	net_text_x0 = x ;
	net_text_y0 = y ;
	net_text_col = 0 ;
	net_text_size = 5 ;
	net_line_align = 6 ;
	net_text_p = str ;
	net_text_end = 0 ;
	font_col_set( FONT_WHITE ) ;
	font_zoom_set( 1.0f, 1.0f ) ;
	for( net_line_no = 0 ; net_line_no < 13 ; net_line_no ++ ){
		Analysis_StringData() ;
		Display_StringData() ;
		if( net_text_end ) break ;
	}
	font_zoom_set( 1.0f, 1.0f ) ;
}

/* the server's text made into page no: each letter after its colour */
void nwChange_Html2CmString( int no )
{
	NET_LINE *line ;
	char *dst ;
	int i, j ;

	net_text_col = 8 ;
	net_text_size = 5 ;
	net_text_p = &net_buf->text[0] ;
	net_text_end = 0 ;
	Analysis_StringData() ;
	if( net_text_end == 2 ) return ;
	line = net_text_line ;
	dst = net_buf->page_text[no] ;
	for( i = 0 ; i < 50 ; i ++ ){
		for( j = 0 ; j < 16 ; j ++ ){
			if( line->tags >> j & 1 ){
				switch( j + 1 ){
				case 1 :
					break ;
				case 8 :
					return ;
				case 3 :
					net_text_col = line->col + 1 ;
					break ;
				}
			}
		}
		if( line->len && line->str ){
			while( line->len ){
				*dst ++ = net_text_col ;
				if( !SJIS_1ST( (Uint8)*line->str ) ){
					*dst ++ = *line->str ++ ;
					line->len -- ;
				}
				else {
					*dst ++ = *line->str ++ ;
					*dst ++ = *line->str ++ ;
					line->len -= 2 ;
				}
			}
		}
		line ++ ;
	}
}

/* a text of news for Capcom's Gundam game, which no routine reads */
char net_gundam_ad[] = "<BODY><COLOR=2>起動戦士<COLOR=6>ガンダム　<COLOR=1>連邦<COLOR=2>ｖｓ<COLOR=4>ジオン　　<COLOR=7>今秋発売予定！　　最大４人同時プレイ！連邦軍とジオン軍にわかれて２対２のチームバトル！　１ｓｔガンダムに登場したモビルスーツがすべて使用可能！<END>" ;

/* the font's colour for each of the banner's text colours */
Uint8 net_banner_col[8] = { 0x1f, 0x02, 0x18, 0x04, 0x15, 0x19, 0x03, 0x00 } ;

/* the save data's buffers set, and the settings from them */
void CS_Network_init( void )
{
	net_other_set( net_riv_data ) ;
	net_rule_set( net_rules ) ;
}

/* the home game's work cleared */
void nwInit_WorkReset( void )
{
	net_user_clear() ;
	net_topic_cnt = 0 ;
	memset( net_topic_title, 0, sizeof( net_topic_title ) ) ;
	memset( net_topic_text, 0, sizeof( net_topic_text ) ) ;
	memset( net_outside_no, 0, 5 ) ;
	net_dial_type = 0 ;
	net_outside_flag = 0 ;
	memset( net_rival_rec, 0, sizeof( net_rival_rec ) ) ;
	memset( net_ver_buf, 0, 8 ) ;
	strcpy( net_ver_buf, sys_version ) ;
}

void net_reset( void )
{
	net_exit_step = 0 ;
	net_kbd.key = 0 ;
}

void net_scr_reset( Uint8 flag )
{
	net_card_busy = 0 ;
	net_wk_kill() ;
	net_char_load( 1 ) ;
	net_tex_init() ;
	if( flag ){
		net_list_step = 10 ;
		net_list_sec = 60 ;
		net_list_frames = 60 ;
	}
}
