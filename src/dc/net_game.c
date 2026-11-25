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
extern void stream_stop( void ) ;
extern void back_color_set( int no ) ;	/* the background colour, by number */
extern void s3l_vol_set( Uint8 vol ) ;	/* the song's volume */
extern int ppp_close( void ) ;
extern Sint32 net_mdm_close( void ) ;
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
extern void net_tex_load( Uint8 no ) ;
extern void net_gauge_set( Uint8 steps ) ;
extern void net_gauge_step( void ) ;
extern void net_gauge_full( void ) ;
extern void net_card_page_set( void ) ;
extern void net_logo_set( int a ) ;
extern void net_rank_page_set( void ) ;
extern void net_battle_page_set( void ) ;
extern void net_rooms_end( void ) ;
extern void net_rooms_set( void ) ;
extern void net_room_help_set( void ) ;
extern void net_reg_sel_init( void ) ;
extern void net_reg_main( void ) ;
extern Sint32 net_reg_main_2( void ) ;
extern void net_search_set( int mode, Sint8 *p ) ;
extern void net_result_sel_set( Sint8 *p ) ;
extern void net_result_page_set( void ) ;
extern void net_prof_set( void ) ;
extern void net_tour_lobby_set( void ) ;
extern void net_tour_entry_set( void ) ;
extern void net_tour_draw_set( void ) ;
extern void net_draw_obj_set( void ) ;
extern void net_entry_time_set( void ) ;
extern Sint32 net_news_list( NET_FILE *file ) ;
extern Sint32 net_file_sum_ck( Uint8 *data ) ;
extern void dummy_fade_in( Uint32 col, int a, int time ) ;
extern void dummy_fade_out( Uint32 col, int a, int time ) ;
extern Sint8 net_sel_move( void *p, Uint8 a, int b ) ;
extern Sint8 net_sel_move2( Sint8 *p, int a, int b ) ;
extern void net_sel_move_shut( Sint8 *p, int a, int b, Sint8 *tbl ) ;
extern void net_bg_set( void ) ;
extern Sint16 net_decide_ck( void ) ;
extern Sint16 net_cancel_ck( void ) ;
extern Sint16 net_trg_ck( int key ) ;
extern void net_wk_kill( void ) ;
extern void net_bgm_fade_out( int a, int b ) ;
extern void net_bgm_fade_out2( int a, int b ) ;
extern void net_se_req( int a, int b ) ;
extern void kb_close( void ) ;
extern Sint32 kb_other_key( void ) ;
extern void kb_open( int a, int b, char *str, int c, int d ) ;
extern Sint32 kb_main( void ) ;
extern Sint32 net_str_ck( char *str ) ;
extern void net_user_clear( void ) ;
extern Sint32 help_init( NET_FILE *file ) ;
extern void net_chat_say( char *a, char *b, char *c, Uint8 d, Uint8 e, Uint8 f, Uint8 g ) ;
extern void net_chat_clear( void ) ;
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

void net_login_init( void ) ;
void net_login( void ) ;
void net_login_file( void ) ;
void net_lobby_3( void ) ;
void net_lobby_4( void ) ;
void net_lobby_5( void ) ;
void net_lobby_6( void ) ;
void net_lobby_7( void ) ;
void net_lobby_8( void ) ;
void net_lobby_9( void ) ;
void net_lobby_10( void ) ;
void net_set_0( void ) ;
void net_set_1( void ) ;
void net_set_2( void ) ;
void net_set_3( void ) ;
void net_set_4( void ) ;
void net_set_5( void ) ;
void net_set_6( void ) ;
void net_set_7( void ) ;
void net_set_8( void ) ;
void net_set_9( void ) ;
void net_set_10( void ) ;
void net_set_11( void ) ;
void net_set_12( void ) ;
void net_set_13( void ) ;
void net_set_14( void ) ;
void net_set_15( void ) ;
void net_set_16( void ) ;
void net_set_17( void ) ;
void net_set_18( void ) ;
void net_set_19( void ) ;
void net_set_20( void ) ;
void net_set_21( void ) ;
void net_set_22( void ) ;
void net_set_23( void ) ;
void net_set_24( void ) ;
void net_set_25( void ) ;
void net_set_26( void ) ;
void net_menu_0( void ) ;
void net_menu_1( void ) ;
void net_menu_2( void ) ;
void net_menu_3( void ) ;
void net_menu_4( void ) ;
void net_menu_5( void ) ;
void net_room_0( void ) ;
void net_room_1( void ) ;
void net_room_2( void ) ;
void net_room_3( void ) ;
void net_room_4( void ) ;
void net_room_5( void ) ;
void net_room_6( void ) ;
void net_room_7( void ) ;
void net_list_0( void ) ;
void net_list_1( void ) ;
void net_list_2( void ) ;
void net_list_3( void ) ;
void net_list_4( void ) ;
void net_list_5( void ) ;
void net_list_6( void ) ;
void net_list_7( void ) ;
void net_hall_0( void ) ;
void net_hall_1( void ) ;
void net_hall_2( void ) ;
void net_hall_3( void ) ;
void net_hall_4( void ) ;
void net_hall_5( void ) ;
void net_match_0( void ) ;
void net_match_1( void ) ;
void net_match_9( void ) ;
void net_match_10( void ) ;
void net_match_11( void ) ;
void net_match_12( void ) ;
void net_match_13( void ) ;
void net_match_14( void ) ;
void net_match_15( void ) ;
void net_match_16( void ) ;
void net_match_17( void ) ;
void net_match_18( void ) ;
void net_mode_16_set( void ) ;
void net_mode_16( void ) ;
void net_match_20( void ) ;
void net_match_21( void ) ;
void net_match_22( void ) ;
void net_match_23( void ) ;
Sint32 net_call_ck( void ) ;
void net_match_24( void ) ;
void net_match_25( void ) ;
void net_match_26( void ) ;
void net_mode_init( void ) ;
void net_match_27( void ) ;
void net_match_28( void ) ;
void net_match_29( void ) ;
void net_match_30( void ) ;
void net_match_31( void ) ;
void net_match_32( void ) ;
void net_match_33( void ) ;
void net_match_34( void ) ;
void net_match_35( void ) ;
Sint32 net_name_list_ck( char list[][32], char *name ) ;
Sint32 net_name_list_add( char list[][32], char *name ) ;
void net_help_go( void ) ;
void net_match_36( void ) ;
void net_match_37( void ) ;
void net_line_close_set( void ) ;
Sint32 net_line_close_ck( void ) ;
void net_mode_9_2_set( Uint8 a ) ;
void net_match_40( void ) ;
void net_mode_14_set( void ) ;
void net_match_41( void ) ;
void net_match_42( void ) ;
void net_match_43( void ) ;
void net_match_44( void ) ;
void net_mode_15_set( void ) ;
void net_match_45( void ) ;
void net_match_46( void ) ;
void net_match_47( void ) ;
void net_match_48( void ) ;
void net_match_49( void ) ;
void net_match_50( void ) ;
void net_mode_17_set( void ) ;
void net_match_51( void ) ;
void net_match_52( void ) ;
void net_match_53( void ) ;
void net_match_54( void ) ;
void net_entry_close_set( void ) ;
void net_match_55( void ) ;
void net_tour_close_set( void ) ;
void net_match_56( void ) ;
void net_tour_state_disp( void ) ;
void net_match_57( void ) ;
void net_match_58( void ) ;
void net_match_59( void ) ;
void net_match_60( void ) ;
void net_match_61( void ) ;
void net_tour_start_set( void ) ;
void net_match_62( void ) ;
void net_match_63( void ) ;
void net_mode_19_set( Uint8 mode ) ;
void net_lobby_people_disp( void ) ;
void net_gallery_title( void ) ;
void net_mode_20_set( void ) ;
void net_tour_17( void ) ;
void net_draw_cursor( void ) ;
void net_draw_chat( void ) ;
void net_draw_page_set( void ) ;
void net_tour_19( void ) ;
Uint16 net_draw_block_page( Uint8 kind, Uint8 no ) ;
Uint8 net_draw_kinds( void ) ;
Sint8 net_draw_pages( Uint8 kind ) ;
Sint8 net_draw_places( Uint8 kind ) ;
void net_call_main( void ) ;
void net_line_lost_set( Uint8 mes ) ;
void net_line_lost_mes( Sint8 mes ) ;
void net_exit_menu( void ) ;
Sint32 net_start_exit_ck( void ) ;
void net_srv_text_send( void ) ;
void net_list_req( void ) ;
Sint32 net_ans_get( void ) ;
void net_ans_str_get( void ) ;
Sint32 net_cmd_ck( Uint16 *cmd ) ;
void net_cmd_read( Uint16 *cmd ) ;
void net_cmd_other( Uint16 *cmd ) ;
void net_cmd_main( void ) ;
void net_send_6001( void ) ;
void net_send_6002( void ) ;
void net_recv_6003( void ) ;
void net_recv_6004( void ) ;
void net_send_6101( void ) ;
void net_recv_6103( void ) ;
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
void net_send_6207( Sint16 no ) ;
void net_send_6208( void ) ;
void net_send_6209( void ) ;
void net_recv_6303( void ) ;
void net_send_6303( Sint16 no ) ;
void net_send_6305( Sint16 no ) ;
void net_send_6306( void ) ;
void net_recv_6401( void ) ;
void net_recv_6402( void ) ;
void net_recv_6403( void ) ;
void net_recv_6404( void ) ;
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
void net_recv_6702( void ) ;
Sint32 net_recv_6703( void ) ;
void net_recv_6706( void ) ;
void net_recv_6708( void ) ;
Sint32 net_recv_6707( void ) ;
void net_send_6701( void ) ;
void net_send_6703( void ) ;
void net_send_6706( Sint8 no ) ;
void net_send_6707( Sint8 no ) ;
void net_send_6708( Sint8 no ) ;
void net_recv_6902( void ) ;
void net_recv_6903( void ) ;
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
void net_send_6842( Uint8 no ) ;
void net_send_6845( void ) ;
void net_recv_6861( void ) ;
void net_recv_6862( void ) ;
void net_recv_6863( void ) ;
void net_recv_6865( void ) ;
void net_send_6861( void ) ;
void net_send_6865( void ) ;
void net_recv_6851( void ) ;
void net_recv_6852( void ) ;
void net_recv_6853( void ) ;
void net_send_6851( void ) ;
void net_send_6852( Uint8 no ) ;
void net_send_6853( Uint8 no, Uint16 page, Uint16 n ) ;
void net_recv_6810( void ) ;
void net_recv_6811( void ) ;
void net_recv_6812( void ) ;
void net_recv_6813( void ) ;
void net_send_6810( void ) ;
void net_send_6811( Uint8 no ) ;
void net_send_6812( Uint8 no ) ;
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
void net_send_7003( void ) ;
void net_send_7005( void ) ;
void net_send_7014( void ) ;
void net_send_7006( void ) ;
void net_send_7007( void ) ;
void net_send_7008( Uint8 no ) ;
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
void net_login_init( void )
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
void net_login( void )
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
			net_recv_6103() ;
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
		net_cmd_main() ;
		net_w.timer[0] -- ;
		if( net_w.timer[0] < 0 ){
			net_routine_3 ++ ;
			if( net_news_err == 0 ){
				net_w.timer[0] = 312 ;
				net_mes2_set( 20, net_news_text ) ;
			} else {
				net_line_lost_set( 3 ) ;
			}
		}
		break ;
	case 3 :
		net_cmd_main() ;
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
void net_login_file( void )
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
		net_cmd_main() ;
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
		net_cmd_main() ;
		net_w.timer[0] -- ;
		if( net_w.timer[0] < 0 ){
			net_routine_3 ++ ;
			net_scr_reset( 0 ) ;
			net_bg_set() ;
			net_w.timer[0] = 212 ;
			net_mes2_set( 20, net_ans_str ) ;
			fade_set( 0xff000000, 20, 0 ) ;
		}
		break ;
	case 6 :
		net_cmd_main() ;
		net_w.timer[0] -- ;
		if( net_w.timer[0] < 0 || ( net_w.timer[0] < 120 && net_trg_ck( 0x1010 ) ) ) net_routine_3 ++ ;
		break ;
	case 7 :
		net_routine_3 ++ ;
		break ;
	case 8 :
		net_cmd_main() ;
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
void net_lobby_3( void )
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
			net_bg_set() ;
			net_w.timer[0] = 32 ;
			net_mes_set( 81 ) ;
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
void net_lobby_4( void )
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
		net_cmd_main() ;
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
		net_card_entry_sel( &net_menu_wk ) ;
		break ;
	case 4 :
		net_cmd_main() ;
		switch( net_card_entry_sel( &net_menu_wk ) ){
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
void net_lobby_5( void )
{
	net_cmd_main() ;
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
void net_lobby_6( void )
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
void net_lobby_7( void )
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
			net_bg_set() ;
			net_w.timer[0] = 32 ;
			net_mes_set( 81 ) ;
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
void net_lobby_8( void )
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
			net_send_6810() ;
			net_gauge_step() ;
			break ;
		case NC_SRV_LINES :
			if( net_ans_get() == 0 ) net_recv_6810() ;
			net_send_6861() ;
			net_gauge_step() ;
			break ;
		case NC_PATCH_VER :
			if( net_ans_get() == 0 ){
				net_file_p = patch_buf ;
				net_recv_6861() ;
				break ;
			}
			net_send_700c() ;
			net_gauge_step() ;
			break ;
		case NC_PATCH_HEAD :
			net_recv_6862() ;
			break ;
		case NC_PATCH_BLOCK :
			if( net_file_size <= 0x800 ) net_recv_6863() ;
			break ;
		case NC_PATCH_ECHO :
			net_recv_6865() ;
			net_send_6865() ;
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
			net_send_7007() ;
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
			net_send_6851() ;
			net_gauge_step() ;
			break ;
		case NC_RANK_NAMES :
			net_recv_6851() ;
			if( net_cont_sent && net_login_kind == 3 ) net_send_7014() ;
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
void net_lobby_9( void )
{
	net_cmd_main() ;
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
		net_card_page_set() ;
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
void net_lobby_10( void )
{
	net_cmd_main() ;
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
			fade_init() ;
			if( net_my_rank > net_my_rank_old ) net_logo_set( 0 ) ;
			else net_logo_set( 1 ) ;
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
			if( net_entry_ans != 4 ) net_mode_19_set( 0 ) ;
			else net_mode_19_set( 2 ) ;
		} else {
			net_send_7007() ;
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
	net_page_sel_main( &net_menu_wk ) ;
}

/* the entries read from the memory card, until the reading ends */
void net_set_1( void )
{
	if( net_call_ck() ) return ;
	net_cmd_main() ;
	switch( net_page_sel_main( &net_menu_wk ) ){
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
void net_set_2( void )
{
	net_cmd_main() ;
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
void net_set_3( void )
{
	net_page_sel[0] = net_page_sel[1] = net_page_sel[2] = 0 ;
	net_set_0() ;
}

/* a new entry: the memory card's work cleared, the entry made */
void net_set_4( void )
{
	net_routine_2 ++ ;
	net_routine_3 = 0 ;
	net_news_kind_no = 0 ;
	unk_8C26D704 = 0 ;
	net_wk_kill() ;
	memset( &net_menu_wk, 0, sizeof( net_menu_wk ) ) ;
	font_mode_set( 3 ) ;
	net_news_kind_sel( &net_menu_wk ) ;
}

/* the entry made, until it ends */
void net_set_5( void )
{
	if( net_call_ck() ) return ;
	net_cmd_main() ;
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
void net_set_6( void )
{
	net_routine_2 ++ ;
	memset( &net_menu_wk, 0, sizeof( net_menu_wk ) ) ;
	font_mode_set( 3 ) ;
	help_main( &net_menu_wk ) ;
}

/* the entry changed, until it ends; then the screen fades */
void net_set_7( void )
{
	if( net_call_ck() ) return ;
	net_cmd_main() ;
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
void net_set_8( void )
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
	net_choice_menu( &net_menu_wk ) ;
}

/* the entry erased, until it ends */
void net_set_10( void )
{
	if( net_call_ck() ) return ;
	net_cmd_main() ;
	switch( net_choice_menu( &net_menu_wk ) ){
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
void net_set_11( void )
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
void net_set_12( void )
{
	net_routine_2 ++ ;
	net_routine_3 = 0 ;
	net_wk_kill() ;
	memset( &net_menu_wk, 0, sizeof( net_menu_wk ) ) ;
	font_mode_set( 3 ) ;
	net_rank_main( &net_menu_wk ) ;
}

/* the entry checked, until it ends */
void net_set_13( void )
{
	if( net_call_ck() ) return ;
	net_cmd_main() ;
	switch( net_rank_main( &net_menu_wk ) ){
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
void net_set_14( void )
{
	Uint16 cmd ;

	switch( net_routine_3 ){
	case 0 :
		net_routine_3 ++ ;
		net_send_6851() ;
		break ;
	case 1 :
		if( net_cmd_ck( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_RANK_NAMES :
			net_recv_6851() ;
			net_routine_2 = 1 ;
			net_routine_3 = 0 ;
			net_rank_req_page = 1 ;
			net_rank_last_page = 5 ;
			net_send_6853( 0, 1, 1 ) ;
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
void net_set_item_req( Uint8 no )
{
	net_routine_2 = 3 ;
	net_routine_3 = 0 ;
	net_rank_no = no ;
	net_send_6852( no ) ;
}

/* a list's pages asked for, five from the one given */
void net_set_page_req( Uint16 page )
{
	net_routine_2 = 3 ;
	net_routine_3 = 0 ;
	net_rank_req_page = page ;
	net_rank_last_page = page + 4 ;
	memset( net_rank_page, 0, sizeof( net_rank_page ) ) ;
	net_send_6853( net_rank_no, net_rank_req_page, 1 ) ;
}

/* the server's answers to the list, page by page */
void net_set_15( void )
{
	Uint16 cmd ;

	switch( net_routine_3 ){
	case 0 :
		if( net_cmd_ck( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_RANK_PLAYERS :
			net_recv_6852() ;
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
				net_recv_6853() ;
				net_rank_req_page ++ ;
				if( net_rank_req_page > net_rank_last_page ){
					net_routine_2 = 1 ;
					net_routine_3 = 0 ;
				} else {
					net_send_6853( net_rank_no, net_rank_req_page, 1 ) ;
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
void net_set_16( void )
{
	net_routine_2 ++ ;
	net_wk_kill() ;
	memset( &net_menu_wk, 0, sizeof( net_menu_wk ) ) ;
	net_file_save( &net_menu_wk ) ;
}

/* the entry sent, until it ends */
void net_set_17( void )
{
	if( net_call_ck() ) return ;
	net_cmd_main() ;
	switch( net_file_save( &net_menu_wk ) ){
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
void net_set_18( void )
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
void net_set_file_req( Uint8 no )
{
	net_routine_2 = 3 ;
	net_routine_3 = 0 ;
	net_file_p = NET_FILE_BUFF ;
	net_file_sent = 0 ;
	net_send_6842( no ) ;
}

/* the file taken, block by block */
void net_set_19( void )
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
			net_send_6845() ;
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
void net_set_20( void )
{
	net_routine_2 ++ ;
	net_wk_kill() ;
	memset( &net_menu_wk, 0, sizeof( net_menu_wk ) ) ;
	net_six_edit( &net_menu_wk ) ;
}

/* the file saved, until it ends */
void net_set_21( void )
{
	if( net_call_ck() ) return ;
	net_cmd_main() ;
	switch( net_six_edit( &net_menu_wk ) ){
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
void net_set_22( void )
{
	net_cmd_main() ;
	switch( net_routine_3 ){
	case 0 :
		net_routine_3 ++ ;
		net_my_set( net_my_data ) ;
		net_send_6143() ;
		card_init() ;
		net_w.timer[0] = 20 ;
		fade_set( 0xffffffff, 20, 1 ) ;
		break ;
	case 1 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] < 0 ) net_routine_3 ++ ;
		break ;
	case 2 :
		net_card_busy = 1 ;
		if( card_main( CARD_SYS | CARD_SAVE ) ){
			net_routine_3 ++ ;
			net_wk_kill() ;
			net_scr_reset( 1 ) ;
			memset( &net_menu_wk, 0, sizeof( net_menu_wk ) ) ;
			net_menu_wk.sel_no = net_page_sel[1] ;
			net_choice_menu( &net_menu_wk ) ;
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
void net_set_23( void )
{
	net_routine_2 = 2 ;
	net_routine_3 = 0 ;
	net_wk_kill() ;
	memset( &net_menu_wk, 0, sizeof( net_menu_wk ) ) ;
	memset( net_list_title, 0, sizeof( net_list_title ) ) ;
	memset( net_news_no, 0, sizeof( net_news_no ) ) ;
	memset( net_news_titles, 0, sizeof( net_news_titles ) ) ;
	net_news_cnt = 0 ;
	font_mode_set( 3 ) ;
	net_news_list( &net_menu_wk ) ;
}

/* the memory card, until it ends */
void net_set_24( void )
{
	if( net_call_ck() ) return ;
	net_cmd_main() ;
	switch( net_news_list( &net_menu_wk ) ){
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
void net_set_news_req( Uint8 no )
{
	net_routine_2 = 2 ;
	net_routine_3 = 1 ;
	memset( net_list_title, 0, sizeof( net_list_title ) ) ;
	memset( net_news_no, 0, sizeof( net_news_no ) ) ;
	memset( net_news_titles, 0, sizeof( net_news_titles ) ) ;
	net_news_cnt = 0 ;
	net_send_6811( no ) ;
}

/* the list of the news, then each of them in turn */
void net_set_25( void )
{
	Uint16 cmd ;

	switch( net_routine_3 ){
	case 0 :
		net_routine_3 ++ ;
		net_send_6811( 0 ) ;
		break ;
	case 1 :
		if( net_cmd_ck( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_NEWS_LIST :
			net_recv_6811() ;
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
void net_set_news_show( Uint8 no )
{
	net_routine_2 = 3 ;
	net_routine_3 = 0 ;
	net_send_6812( no ) ;
}

/* the server's answer to the news shown */
void net_set_26( void )
{
	Uint16 cmd ;

	switch( net_routine_3 ){
	case 0 :
		if( net_cmd_ck( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_NEWS_ANS :
			net_recv_6812() ;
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
void net_menu_0( void )
{
	net_cmd_main() ;
	net_wk_kill() ;
	net_routine_2 = 1 ;
	net_routine_3 = 0 ;
	net_routine_4 = 0 ;
	net_sel_done = 0 ;
	net_tour_bgm = 0 ;
	net_menu_return = 0 ;
	net_rank_page_set() ;
	net_entry_time_set() ;
	net_send_6205( 1 ) ;
	net_send_7007() ;
	net_send_7010() ;
	net_send_7006() ;
}

/* the menu up: the server's messages, then a choice made or the way back to the settings */
void net_menu_1( void )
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
			net_send_7007() ;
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
	if( net_start_exit_ck() ) return ;
	if( net_trg_ck( 0x1010 ) ){
		net_se_req( 0, NET_SE_DECIDE ) ;
		net_routine_2 ++ ;
		net_sel_done = 1 ;
		net_w.timer[0] = 0 ;
	} else if( net_trg_ck( KEY_MK ) ){
		net_se_req( 0, NET_SE_CANCEL ) ;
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
	net_cmd_main() ;
	unk_8C26A40D = 0 ;
	net_cont_sent = net_page_sel[1] ;
	net_w.timer[0] = 0 ;
	switch( net_page_sel[1] ){
	case 0 :
	case 1 :
		net_send_6207( net_page_sel[1] + 1 ) ;
		net_routine_2 ++ ;
		net_routine_3 = 0 ;
		break ;
	}
}

/* the server's answer to the choice */
void net_menu_3( void )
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
				net_send_7006() ;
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
void net_menu_4( void )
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
	net_menu_0() ;
}

/* mode 1: its first step */
void net_room_0( void )
{
	net_routine_2 ++ ;
	net_sel_done = 0 ;
}

/* the menu set up */
void net_room_1( void )
{
	net_cmd_main() ;
	net_routine_2 ++ ;
	net_wk_kill() ;
	net_battle_page_set() ;
	net_send_6205( 1 ) ;
	memset( net_lobby_people, 0, sizeof( net_lobby_people ) ) ;
	net_send_6303( 2 ) ;
	net_send_6303( 3 ) ;
}

/* a frame's wait */
void net_room_2( void )
{
	net_cmd_main() ;
	net_routine_2 ++ ;
}

/* the menu up: the server's messages, then a game chosen or the way back */
void net_room_3( void )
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
	if( net_start_exit_ck() ) return ;
	if( net_trg_ck( 0x1010 ) ){
		net_se_req( 0, NET_SE_DECIDE ) ;
		net_routine_2 ++ ;
		net_sel_done = 1 ;
		net_w.timer[0] = 16 ;
	} else if( net_trg_ck( KEY_MK ) ){
		net_se_req( 0, NET_SE_CANCEL ) ;
		net_routine_2 = 6 ;
		net_routine_3 = 2 ;
	} else {
		tbl = net_menu_shut ;
		if( net_my_win + net_my_lose >= 50 ) net_sel_move_shut( &net_page_sel[2], 4, SEL_UD_STOP, tbl + 5 ) ;
		else net_sel_move_shut( &net_page_sel[2], 4, SEL_UD_STOP, tbl ) ;
	}
}

/* the game chosen: after the wait, the mode that plays it */
void net_room_4( void )
{
	net_cmd_main() ;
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
			net_reg_main() ;
			break ;
		case 4 :
			net_routine_1 = 8 ;
			net_routine_2 = 0 ;
			net_routine_3 = 0 ;
			net_cursor = 0 ;
			net_sel_done = 0 ;
			net_help_go() ;
			break ;
		}
	}
}

/* the server's answer to the game chosen */
void net_room_5( void )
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
void net_room_6( void )
{
	Uint16 cmd ;

	switch( net_routine_3 ){
	case 0 :
		net_routine_3 ++ ;
		net_w.timer[0] = 92 ;
		net_mes2_set( 20, net_ans_str ) ;
	case 1 :
		net_cmd_main() ;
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
	net_cmd_main() ;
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
	net_rooms_set() ;
}

/* the server's count of the rooms, the page kept in the list */
void net_list_0( void )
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
void net_list_1( void )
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
			if( !net_ans_get() ) net_recv_6404() ;
			else {
				net_routine_3 ++ ;
				return ;
			}
			break ;
		case NC_ROOM_NAME :
			if( !net_ans_get() ) net_recv_6402() ;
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
void net_list_2( void )
{
	Uint16 cmd ;

	if( net_call_ck() ) return ;
	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_ROOM_STATE :
			net_recv_6404() ;
			break ;
		case NC_ROOM_PEOPLE :
			net_recv_6403() ;
			break ;
		case NC_ROOM_NAME :
			net_recv_6402() ;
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
	if( net_start_exit_ck() ) return ;
	if( net_trg_ck( 0x1010 ) ){
		if( net_room_list[net_cursor].state == 4 ){
			net_se_req( 0, NET_SE_DECIDE ) ;
			net_routine_2 = 5 ;
			net_routine_3 = 0 ;
			net_keep_no = 1 ;
			net_sel_done = 1 ;
			net_timer = 0 ;
			net_mes_set( 72 ) ;
		} else if( net_room_list[net_cursor].state == 7 ){
			net_se_req( 0, NET_SE_DECIDE ) ;
			net_routine_2 = 5 ;
			net_routine_3 = 0 ;
			net_keep_no = 2 ;
			net_sel_done = 1 ;
			net_timer = 0 ;
			net_mes_set( 71 ) ;
		} else {
			net_se_req( 0, NET_SE_DECIDE ) ;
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
		net_se_req( 0, NET_SE_CANCEL ) ;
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
void net_list_3( void )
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
			net_mes2_set( 20, net_ans_str ) ;
		}
		break ;
	default :
		net_cmd_other( &cmd ) ;
		break ;
	}
}

/* in the room: the server's messages until the wait ends or a key is pressed, then the way out */
void net_list_4( void )
{
	Uint16 cmd ;

	if( net_call_ck() ) return ;
	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_CALLED :
			net_recv_6702() ;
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
void net_list_5( void )
{
	Uint16 cmd ;

	switch( net_routine_3 ){
	case 0 :
		net_routine_3 ++ ;
		net_w.timer[0] = 92 ;
		net_mes2_set( 20, net_ans_str ) ;
	case 1 :
		net_cmd_main() ;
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
void net_list_6( void )
{
	net_routine_2 ++ ;
	net_chat_clear() ;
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
void net_hall_0( void )
{
	net_chat_disp() ;
	net_routine_2 ++ ;
	net_routine_3 = 0 ;
	net_routine_4 = 0 ;
	net_help_no = 0 ;
	net_sel_done = 0 ;
	net_w.timer[0] = 0 ;
	net_send_7006() ;
	net_send_6403( net_room_list[net_room_sel].no ) ;
	net_send_6506() ;
}

/* in the room: the server's messages, the help, a choice or the way back; the second choice's window */
void net_hall_1( void )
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
			net_recv_6702() ;
			break ;
		case NC_ROOM_NAME :
			net_recv_6402() ;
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
	if( net_start_exit_ck() ) return ;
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
			net_se_req( 0, NET_SE_DECIDE ) ;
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
			net_se_req( 0, NET_SE_CANCEL ) ;
			net_routine_2 = 6 ;
			net_routine_3 = 2 ;
		} else if( kb_other_key() ){
			net_routine_4 ++ ;
			net_routine_5 = 0 ;
			net_srv_text_send() ;
		} else {
			if( net_trg_ck( KEY_LEFT ) ){
				if( net_cursor == 2 ){
					net_cursor = 0 ;
					net_se_req( 0, NET_SE_CURSOR ) ;
				}
			} else if( net_trg_ck( KEY_RIGHT ) ){
				if( !net_cursor ){
					net_cursor = 2 ;
					net_se_req( 0, NET_SE_CURSOR ) ;
				}
			}
		}
	}
	else net_srv_text_send() ;
}

/* the first choice: after the wait, mode 4 */
void net_hall_2( void )
{
	Uint16 cmd ;

	net_chat_disp() ;
	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_ENTRY_STATE :
			net_recv_7006() ;
			break ;
		case NC_CALLED :
			net_recv_6702() ;
			break ;
		case NC_ROOM_NAME :
			net_recv_6402() ;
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
		net_reg_main() ;
		net_w.timer[0] = 0 ;
	}
}

/* the third choice: after the wait, mode 3 */
void net_hall_3( void )
{
	Uint16 cmd ;

	net_chat_disp() ;
	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_ENTRY_STATE :
			net_recv_7006() ;
			break ;
		case NC_CALLED :
			net_recv_6702() ;
			break ;
		case NC_ROOM_NAME :
			net_recv_6402() ;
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
void net_hall_4( void )
{
	Uint16 cmd ;

	switch( net_routine_3 ){
	case 0 :
		net_routine_3 ++ ;
		net_w.timer[0] = 92 ;
		net_mes2_set( 20, net_ans_str ) ;
	case 1 :
		net_cmd_main() ;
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
			net_recv_6702() ;
			break ;
		case NC_ROOM_NAME :
			net_recv_6402() ;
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
void net_hall_5( void )
{
	Uint16 cmd ;

	net_chat_disp() ;
	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_CALLED :
			net_recv_6702() ;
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
		net_srv_text_send() ;
		return ;
	}
	if( net_trg_ck( 0x1010 ) && net_panel_sel == 2 ){
		net_send_6504_off() ;
		net_routine_2 ++ ;
		net_choice_done = 1 ;
		net_se_req( 0, NET_SE_DECIDE ) ;
	} else if( kb_other_key() ){
		net_routine_4 ++ ;
		net_routine_5 = 0 ;
	} else if( net_trg_ck( KEY_LEFT ) ){
		if( net_panel_sel == 2 ){
			net_panel_sel = 0 ;
			net_se_req( 0, NET_SE_CURSOR ) ;
		}
	} else if( net_trg_ck( KEY_RIGHT ) || net_trg_ck( KEY_MK ) ){
		if( !net_panel_sel ){
			net_panel_sel = 2 ;
			net_se_req( 0, NET_SE_CURSOR ) ;
		}
	}
}

/* waiting: the server's messages, the answer to the fight asked for */
void net_match_0( void )
{
	Uint16 cmd ;

	net_chat_disp() ;
	if( net_cmd_ck( &cmd ) == 0 ) return ;
	switch( cmd ){
	case NC_CALLED :
		net_recv_6702() ;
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
void net_match_1( void )
{
	Uint16 cmd ;

	net_chat_disp() ;
	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_ENTRY_STATE :
			net_recv_7006() ;
			break ;
		case NC_CALLED :
			net_recv_6702() ;
			break ;
		case NC_REQ_CNT :
			net_recv_6506() ;
			break ;
		case NC_ROOM_NAME :
			net_recv_6402() ;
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
		net_mes2_set( 20, net_ans_str ) ;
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
	net_send_6707( 0 ) ;
	net_routine_2 ++ ;
	net_srv_ans = net_routine_3 = 0 ;
}

void net_match_3( void )
{
	net_send_6707( 1 ) ;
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
void net_match_6( void )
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
	net_chat_clear() ;
	memset( net_room_list, 0, sizeof( net_room_list ) ) ;
	no = net_page_place( 10, net_req.room ) ;
	net_room_list[no].no = net_req.room ;
	net_room_list[no].known = 0 ;
	net_room_sel = no ;
	net_room_page = ( net_req.room - 1 ) / 10 ;
	net_send_7006() ;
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
	net_reg_main() ;
}

/* the fight off: back to the room, or to mode 1 */
void net_match_8( void )
{
	if( net_call == 0 ){
		if( net_routine_1 != 7 ){
			net_routine_2 = 3 ;
			net_routine_3 = 0 ;
			net_req_cnt = 0 ;
			net_send_7006() ;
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
void net_match_9( void )
{
	Uint16 cmd ;
	char buf[8] ;	/* not used */

	if( net_call_ck() ) return ;
	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_CALLED :
			net_recv_6702() ;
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
	net_reg_main() ;
}

/* the fight asked for: the answer, then the wait for a key or the time */
void net_match_10( void )
{
	Uint16 cmd ;

	switch( net_routine_3 ){
	case 0 :
		if( net_cmd_ck( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_CALLED :
			net_recv_6702() ;
			break ;
		case NC_MATCH :
			net_mode_16_set() ;
			return ;
		case NC_FIND :
			if( net_recv_6703() ){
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
				net_recv_6702() ;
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
		if( net_w.timer[0] < 540 && ( net_decide_ck() || net_cancel_ck() ) ){
			net_routine_2 = 2 ;
			net_routine_3 = 0 ;
			net_srv_exit = 0 ;
			return ;
		}
		break ;
	}
	net_reg_main() ;
}

/* the screen faded out, then the mode's first step */
void net_match_11( void )
{
	Uint16 cmd ;

	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_CALLED :
			net_recv_6702() ;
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
			net_reg_main() ;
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
void net_match_12( void )
{
	Uint16 cmd ;

	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_CALLED :
			net_recv_6702() ;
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
void net_match_13( void )
{
	Uint16 cmd ;

	switch( net_routine_3 ){
	case 0 :
		if( net_cmd_ck( &cmd ) == 0 ) break ;
		switch( cmd ){
		case NC_CALLED :
			net_recv_6702() ;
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
				net_recv_6702() ;
				break ;
			default :
				if( net_srv_exit ){
					net_mode_14_set() ;
					return ;
				} else net_cmd_other( &cmd ) ;
			}
		}
		if( -- net_w.timer[0] >= 0 ){
			if( net_w.timer[0] >= 540 || !( net_decide_ck() || net_cancel_ck() ) ) break ;
		}
		if( net_srv_ans == 1 ) net_match_6() ;
		else {
			net_routine_2 = 0 ;
			net_routine_3 = 0 ;
			net_wk_kill() ;
			net_reg_sel_init() ;
			net_reg_main() ;
		}
		net_srv_exit = 0 ;
		return ;
	default :
		break ;
	}
	net_reg_main() ;
}

/* the screen faded out, then the mode's first step */
void net_match_14( void )
{
	Uint16 cmd ;

	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_CALLED :
			net_recv_6702() ;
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
			net_reg_main() ;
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
void net_match_15( void )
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
void net_match_16( void )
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
		net_se_req( 0, NET_SE_CURSOR ) ;
	} else if( net_trg_ck( KEY_RIGHT ) && !net_cursor || net_trg_ck( KEY_MK ) && !net_cursor ){
		net_cursor = 1 ;
		net_se_req( 0, NET_SE_CURSOR ) ;
	} else if( net_trg_ck( 0x1010 ) && net_cursor && net_routine_3 ){
		net_send_6504_off() ;
		net_routine_2 = 2 ;
		net_routine_3 = 0 ;
		net_w.timer[0] = 0 ;
		net_se_req( 0, NET_SE_DECIDE ) ;
		net_stop_sel = 1 ;
	}
}

/* the fight asked for: the server's answer */
void net_match_17( void )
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
void net_match_18( void )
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
void net_mode_16( void )
{
	static void ( *net_16_jmp[] )( void ) = {
		net_match_20, net_match_21, net_match_22, net_match_23,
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
	net_result_sel_set( &net_cursor ) ;
	if( net_cmd_ck( &cmd ) ) net_cmd_other( &cmd ) ;
	if( net_srv_exit ) net_mode_14_set() ;
}

/* the menu: a choice, or the time up */
void net_match_21( void )
{
	Uint16 cmd ;

	net_w.timer[0] -- ;
	if( net_trg_ck( 0x1010 ) || net_w.timer[0] <= 0 ){
		net_routine_2 ++ ;
		net_choice_done = 1 ;
		net_se_req( 0, NET_SE_DECIDE ) ;
		net_send_6902( net_cursor ) ;
	} else if( net_trg_ck( KEY_LEFT ) ){
		if( net_cursor == 3 ){
			net_cursor = 1 ;
			net_se_req( 0, NET_SE_CURSOR ) ;
		} else if( net_cursor == 2 ){
			net_cursor = 3 ;
			net_se_req( 0, NET_SE_CURSOR ) ;
		}
	} else if( net_trg_ck( KEY_RIGHT ) ){
		if( net_cursor == 3 ){
			net_cursor = 2 ;
			net_se_req( 0, NET_SE_CURSOR ) ;
		} else if( net_cursor == 1 ){
			net_cursor = 3 ;
			net_se_req( 0, NET_SE_CURSOR ) ;
		}
	}
	if( net_cmd_ck( &cmd ) ) net_cmd_other( &cmd ) ;
	if( net_srv_exit ) net_mode_14_set() ;
}

/* the server's answers to the choice, then the screen faded out */
void net_match_22( void )
{
	Uint16 cmd ;

	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_SIDE :
			net_recv_6902() ;
			net_send_6903() ;
			break ;
		case NC_RIVAL :
			net_recv_6903() ;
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
void net_match_23( void )
{
	Uint16 cmd ;

	net_w.timer[0] -- ;
	if( net_w.timer[0] < 0 ){
		net_mode_15_set() ;
		net_wk_kill() ;
		net_result_page_set() ;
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
void net_match_25( void )
{
	Uint16 cmd ;
	char buf[32] ;

	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_CALLED :
			net_recv_6702() ;
			break ;
		case NC_ROOM_STATE :
			net_recv_6404() ;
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
		net_se_req( 0, NET_SE_CURSOR ) ;
	} else if( net_trg_ck( KEY_MK ) && ( net_win_ans == 0 || net_win_ans == 1 ) ){
		net_win_ans = 2 ;
		net_se_req( 0, NET_SE_CURSOR ) ;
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
		net_se_req( 0, NET_SE_DECIDE ) ;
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
void net_mode_init( void )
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
	fade_init() ;
	switch( net_routine_1 ){
	case 1 :
		net_battle_page_set() ;
		break ;
	case 2 :
		net_rooms_end() ;
		net_rooms_set() ;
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
		net_reg_main() ;
		break ;
	case 5 :
		break ;
	case 6 :
		break ;
	case 8 :
		net_prof_set() ;
		break ;
	case 13 :
		net_rank_page_set() ;
		break ;
	case 17 :
	case 18 :
	case 19 :
	case 20 :
		break ;
	case 21 :
		memset( &net_menu_wk, 0, sizeof( net_menu_wk ) ) ;
		net_page_sel_main( &net_menu_wk ) ;
		break ;
	case 24 :
		memset( &net_menu_wk, 0, sizeof( net_menu_wk ) ) ;
		net_menu_wk.sel_no = net_page_sel[1] ;
		net_choice_menu( &net_menu_wk ) ;
		break ;
	case 22 :
		memset( &net_menu_wk, 0, sizeof( net_menu_wk ) ) ;
		net_news_kind_sel( &net_menu_wk ) ;
		break ;
	case 23 :
		memset( &net_menu_wk, 0, sizeof( net_menu_wk ) ) ;
		net_menu_wk.routine_0 = 1 ;
		help_init( &net_menu_wk ) ;
		break ;
	case 25 :
		memset( &net_menu_wk, 0, sizeof( net_menu_wk ) ) ;
		net_rank_main( &net_menu_wk ) ;
		break ;
	case 26 :
		memset( &net_menu_wk, 0, sizeof( net_menu_wk ) ) ;
		net_file_save( &net_menu_wk ) ;
		break ;
	case 27 :
		memset( &net_menu_wk, 0, sizeof( net_menu_wk ) ) ;
		net_six_edit( &net_menu_wk ) ;
		break ;
	case 28 :
		net_routine_2 = 2 ;
		net_routine_3 = 0 ;
		memset( &net_menu_wk, 0, sizeof( net_menu_wk ) ) ;
		memset( net_list_title, 0, 0x300 ) ;
		memset( net_news_no, 0, 5 ) ;
		memset( net_news_titles, 0, 0x280 ) ;
		net_news_cnt = 0 ;
		net_news_list( &net_menu_wk ) ;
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
void net_match_28( void )
{
	Uint16 cmd ;

	switch( net_call_step2 ){
	case 0 :
		if( net_cmd_ck( &cmd ) ){
			switch( cmd ){
			case NC_CALLED :
				net_recv_6702() ;
				break ;
			case NC_ROOM_STATE :
				net_recv_6404() ;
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
			net_se_req( 0, NET_SE_CURSOR ) ;
		} else if( net_trg_ck( KEY_MK ) && ( net_win_ans == 0 || net_win_ans == 1 ) ){
			net_win_ans = 2 ;
			net_se_req( 0, NET_SE_CURSOR ) ;
		}
		if( net_trg_ck( 0x1010 ) ){
			net_call_step2 ++ ;
			net_win_decided = 1 ;
			net_w.timer[0] = 16 ;
			net_se_req( 0, NET_SE_DECIDE ) ;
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
void net_match_29( void )
{
	Uint16 cmd ;

	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_CALLED :
			net_recv_6702() ;
			break ;
		case NC_ROOM_STATE :
			net_recv_6404() ;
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
		net_reg_main_2() ;
		break ;
	}
}

/* the server's messages */
void net_match_30( void )
{
	Uint16 cmd ;

	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_CALLED :
			net_recv_6702() ;
			break ;
		case NC_ROOM_STATE :
			net_recv_6404() ;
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
	net_reg_main_2() ;
}

/* the answer to the call, then the wait for a key or the time */
void net_match_31( void )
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
			net_recv_6702() ;
			break ;
		case NC_ROOM_STATE :
			net_recv_6404() ;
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
				net_recv_6702() ;
				break ;
			case NC_ROOM_STATE :
				net_recv_6404() ;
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
		if( net_w.timer[0] < 240 && ( net_decide_ck() || net_cancel_ck() ) ){
			net_call_step ++ ;
			net_call_step2 = 0 ;
			net_srv_exit = 0 ;
			if( net_srv_ans == 1 ) net_match_8() ;
			return ;
		}
		break ;
	}
	net_reg_main_2() ;
}

/* the server's messages, then the screen faded out */
void net_match_32( void )
{
	Uint16 cmd ;

	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_CALLED :
			net_recv_6702() ;
			break ;
		case NC_ROOM_STATE :
			net_recv_6404() ;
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
		net_reg_main_2() ;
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
void net_match_33( void )
{
	Uint16 cmd ;

	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_CALLED :
			net_recv_6702() ;
			break ;
		case NC_ROOM_STATE :
			net_recv_6404() ;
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
		if( net_call == 1 ) net_mes_set_pict( 96, &net_call_ans ) ;
		else net_mes_set_pict( 93, &net_call_ans ) ;
		break ;
	case 1 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] < 0 ) net_call_step2 ++ ;
		break ;
	case 2 :
		if( net_sel_move2( &net_call_ans, 1, SEL_UD_STOP ) ){
			net_se_req( 0, NET_SE_CURSOR ) ;
		} else if( net_trg_ck( KEY_MK ) && !net_call_ans ){
			net_call_ans = 1 ;
			net_se_req( 0, NET_SE_CURSOR ) ;
		}
		if( net_trg_ck( 0x1010 ) ){
			net_mes_decided = 1 ;
			net_call_step2 ++ ;
			net_w.timer[0] = 16 ;
			net_se_req( 0, NET_SE_DECIDE ) ;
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
		if( net_call == 1 ) net_mes_set( 97 ) ;
		else net_mes_set( 94 ) ;
		break ;
	case 5 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] ) break ;
		net_call_step2 ++ ;
		net_w.timer[0] = 332 ;
		net_mes_set( 111 ) ;
		break ;
	case 6 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] < 0 || net_w.timer[0] < 298 && net_trg_ck( 0x1030 ) ) net_match_8() ;
		break ;
	}
}

/* the call sent: a key, then the seconds left shown */
void net_match_34( void )
{
	char buf[32] ;

	switch( net_call_step2 ){
	case 0 :
		net_call_step2 ++ ;
		net_win_init() ;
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
				net_recv_6702() ;
				break ;
			case NC_ROOM_STATE :
				net_recv_6404() ;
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
			net_se_req( 0, NET_SE_CURSOR ) ;
		} else if( net_trg_ck( KEY_MK ) && !net_win_ans ){
			net_win_ans = 1 ;
			net_se_req( 0, NET_SE_CURSOR ) ;
		}
		if( net_trg_ck( 0x1010 ) && net_win_ans == 1 ){
			net_call_step2 ++ ;
			net_win_decided = 1 ;
			net_w.timer[0] = 16 ;
			net_se_req( 0, NET_SE_DECIDE ) ;
		}
		break ;
	case 1 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] < 0 ){
			net_win_decided = 0 ;
			net_send_6706( 1 ) ;
			net_srv_mes_flag = 0 ;
			net_mode_init() ;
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
void net_help_go( void )
{
	net_routine_2 ++ ;
	net_wk_kill() ;
	net_prof_set() ;
}

/* mode 8: the help shown until A or B is pressed */
void net_match_36( void )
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
	if( net_start_exit_ck() ) return ;
	if( net_trg_ck( 0x1010 ) ){
		net_routine_2 ++ ;
		net_sel_done = 1 ;
		net_w.timer[0] = 16 ;
		net_se_req( 0, NET_SE_DECIDE ) ;
	} else if( net_trg_ck( KEY_MK ) ){
		net_routine_2 ++ ;
		net_w.timer[0] = 16 ;
		net_se_req( 0, NET_SE_CANCEL ) ;
	}
}

/* mode 8: after the wait, mode 1 */
void net_match_37( void )
{
	net_cmd_main() ;
	if( -- net_w.timer[0] == 0 ){
		net_routine_1 = 1 ;
		net_routine_2 = 0 ;
		net_routine_3 = 0 ;
		net_w.timer[0] = 0 ;
	}
}

/* the way out of the network game: asked, the line closed, the music and the screen faded */
void net_exit( void )
{
	net_exit_flag = 1 ;
	net_cmd_main() ;
	switch( net_routine_4 ){
	case 0 :
		net_routine_4 ++ ;
		net_routine_3 = 0 ;
		net_timer = 1 ;
		fade_init() ;
		net_mes_set_pict( 33, &net_timer ) ;
		net_w.timer[0] = 0 ;
	case 1 :
		if( net_w.timer[0] ++ < 32 ) break ;
		net_routine_4 ++ ;
	case 2 :
		if( net_trg_ck( 0x1010 ) ){
			net_mes_decided = 1 ;
			net_se_req( 0, NET_SE_DECIDE ) ;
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
			net_se_req( 0, NET_SE_CANCEL ) ;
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
		fade_init() ;
		if( net_lost_why == 0 ){
			net_w.timer[0] = 20 ;
			net_bgm_fade_out( 30, 0 ) ;
			fade_set( 0xffffffff, 20, 1 ) ;
		} else {
			net_w.timer[0] = 1 ;
			s3l_vol_set( 0 ) ;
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
		net_bg_set() ;
		net_line_lost_mes( net_lost_why ) ;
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
		if( net_mdm_close() == 0 ){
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
		if( net_mdm_close() == 0 ) net_exit_step ++ ;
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
		stream_stop() ;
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
			stream_stop() ;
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
void net_match_38( void )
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
void net_match_39( void )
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
	if( !net_routine_2 ) net_exit() ;
	else if( net_routine_2 == 1 ) net_match_38() ;
	else net_match_39() ;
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
void net_match_41( void )
{
	net_routine_2 ++ ;
	s3l_vol_set( 0 ) ;
	net_bgm_on = 0 ;
	fade_set( 0xff000000, 1, 1 ) ;
}

/* the message that the line was lost, faded in */
void net_match_42( void )
{
	net_routine_2 ++ ;
	net_timer = 0 ;
	net_wk_kill() ;
	net_bg_set() ;
	net_mes_set( 74 ) ;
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
void net_match_44( void )
{
	if( -- net_w.timer[0] ) return ;
	if( net_cont_sent ) net_mode_19_set( 3 ) ;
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
void net_match_45( void )
{
	net_cmd_main() ;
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
			s3l_vol_set( 0 ) ;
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
void net_match_46( void )
{
	net_cmd_main() ;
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
		net_tour_lobby_set() ;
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
void net_match_48( void )
{
	net_entry_open_disp() ;
	if( net_entry_state == 1 ){
		net_routine_2 ++ ;
		net_send_7008( net_entry_req_no ) ;
	} else {
		net_routine_2 += 2 ;
		net_send_7006() ;
	}
}

/* the entry: the list's pages taken from the server */
void net_match_49( void )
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
			if( net_entry_state == 0 ) net_entry_close_set() ;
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
void net_match_50( void )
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
				net_entry_close_set() ;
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
		if( net_decide_ck() ){
			net_sel_done = 1 ;
			net_w.timer[0] = 20 ;
			net_se_req( 0, NET_SE_DECIDE ) ;
			if( net_entry_state == 0 ){
				net_routine_2 = 8 ;
				net_routine_3 = 0 ;
				net_keep_no = 104 ;
				net_timer = 0 ;
				net_mes_set( 104 ) ;
			} else {
				net_send_7001() ;
				net_routine_2 += 2 ;
				net_routine_3 = 0 ;
			}
		} else if( net_cancel_ck() ){
			net_cursor = 1 ;
			net_se_req( 0, NET_SE_CANCEL ) ;
		} else if( net_trg_ck( KEY_RIGHT ) || net_kbd.key == PDD_KEYUS_RIGHT || net_kbd.key == PDD_KEYUS_TAB && !( net_kbd.shift & KB_SHIFT ) ){
			net_cursor = 1 ;
			net_se_req( 0, NET_SE_CURSOR ) ;
		} else if( net_trg_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP || net_kbd.key == PDD_KEYUS_TAB && net_kbd.shift & KB_SHIFT ){
			net_cursor = 2 ;
			net_se_req( 0, NET_SE_CURSOR ) ;
		}
		break ;
	case 1 :
		if( net_decide_ck() ){
			net_sel_done = 1 ;
			net_w.timer[0] = 20 ;
			net_mode_17_set() ;
			net_se_req( 0, NET_SE_DECIDE ) ;
		} else if( net_trg_ck( KEY_LEFT ) || net_kbd.key == PDD_KEYUS_LEFT || net_kbd.key == PDD_KEYUS_TAB && net_kbd.shift & KB_SHIFT ){
			net_cursor = 0 ;
			net_se_req( 0, NET_SE_CURSOR ) ;
		} else if( net_trg_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP || net_kbd.key == PDD_KEYUS_TAB && !( net_kbd.shift & KB_SHIFT ) ){
			net_cursor = 2 ;
			net_se_req( 0, NET_SE_CURSOR ) ;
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
				net_se_req( 0, NET_SE_CURSOR ) ;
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
				net_se_req( 0, NET_SE_CURSOR ) ;
			}
		} else if( net_cancel_ck() ){
			net_cursor = 1 ;
			net_se_req( 0, NET_SE_CANCEL ) ;
		} else if( net_trg_ck( KEY_DOWN ) || net_kbd.key == PDD_KEYUS_DOWN || net_kbd.key == PDD_KEYUS_TAB && !( net_kbd.shift & KB_SHIFT ) ){
			net_cursor = 0 ;
			net_se_req( 0, NET_SE_CURSOR ) ;
			return ;
		} else if( net_kbd.key == PDD_KEYUS_TAB && net_kbd.shift & KB_SHIFT ){
			net_cursor = 1 ;
			net_se_req( 0, NET_SE_CURSOR ) ;
		}
		break ;
	}
}

/* mode 17: the entry's message, kept from the mode it was called in */
void net_mode_17_set( void )
{
	net_keep_no = net_routine_1 ;
	net_routine_1 = 17 ;
	net_routine_2 = 5 ;
	net_routine_3 = 0 ;
	net_send_7006() ;
}

/* mode 17: the mode called from shown, the server's messages */
void net_match_51( void )
{
	Uint16 cmd ;

	if( net_keep_no == 17 ) net_entry_open_disp() ;
	else if( net_keep_no == 18 ) net_tour_state_disp() ;
	else if( net_keep_no == 19 ) net_lobby_people_disp() ;
	else if( net_keep_no == 20 ) net_gallery_title() ;
	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_ENTRY_STATE :
			net_recv_7006() ;
			net_send_700c() ;
			net_send_7007() ;
			break ;
		case NC_LOBBY_MES :
			net_recv_700c() ;
			if( net_tour_bgm ){
				s3l_vol_set( 0 ) ;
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
void net_match_52( void )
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
				net_mes_set( 103 ) ;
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
				net_mes_set( 105 ) ;
				break ;
			case 3 :
				net_entry_state = 0 ;
				net_routine_2 = 8 ;
				net_routine_3 = 0 ;
				net_keep_no = 104 ;
				net_timer = 0 ;
				net_mes_set( 104 ) ;
				break ;
			case 4 :
				break ;
			}
			net_send_7006() ;
			break ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
	}
}

/* mode 18 */
void net_match_53( void )
{
	net_cmd_main() ;
	net_routine_1 = 18 ;
	net_routine_2 = 0 ;
	net_routine_3 = 0 ;
}

/* the entry's message: the server's messages, then after a key or the time the step it leads to */
void net_match_54( void )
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
		if( net_timer ++ >= 300 || net_timer >= 60 && ( net_decide_ck() || net_cancel_ck() ) ){
			net_routine_2 = 4 ;
			net_routine_3 = 0 ;
			net_mes_answer( net_keep_no ) ;
			net_send_7006() ;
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
			net_entry_close_set() ;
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
void net_entry_close_set( void )
{
	net_routine_1 = 17 ;
	net_routine_2 = 9 ;
	net_routine_3 = 0 ;
	net_tour_entered = 0 ;
	kb_close() ;
	net_help_no = 0 ;
	net_sec_left = 0 ;
	net_timer = 0 ;
	net_mes_set( 109 ) ;
}

/* the entries closed: the server's messages, the message, then back to the room */
void net_match_55( void )
{
	Uint16 cmd ;

	switch( net_routine_3 ){
	case 0 :
		net_cmd_main() ;
		net_routine_3 ++ ;
		net_w.timer[0] = 332 ;
		net_send_7006() ;
		net_send_7007() ;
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
		net_cmd_main() ;
		net_w.timer[0] -- ;
		if( net_w.timer[0] < 0 || net_w.timer[0] < 240 && ( net_decide_ck() || net_cancel_ck() ) ){
			net_routine_3 ++ ;
			net_w.timer[0] = 32 ;
			net_mes_answer( 109 ) ;
		}
		break ;
	case 3 :
		net_cmd_main() ;
		net_w.timer[0] -- ;
		if( net_w.timer[0] <= 0 ) net_mode_9_2_set( 1 ) ;
		break ;
	}
}

/* mode 17's tenth step: the tournament closed */
void net_tour_close_set( void )
{
	net_routine_1 = 17 ;
	net_routine_2 = 10 ;
	net_routine_3 = 0 ;
	net_routine_4 = 0 ;
	net_routine_5 = 0 ;
	net_entry_state = 0 ;
	net_draw_made = 1 ;
	kb_close() ;
	net_help_no = 0 ;
	net_timer = 0 ;
	net_mes_set( 107 ) ;
}

/* the tournament closed: the server's messages, the message, then back to the room with its music */
void net_match_56( void )
{
	Uint16 cmd ;

	switch( net_routine_3 ){
	case 0 :
		net_cmd_main() ;
		net_routine_3 ++ ;
		net_w.timer[0] = 332 ;
		net_send_7006() ;
		net_send_7007() ;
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
		net_cmd_main() ;
		net_w.timer[0] -- ;
		if( net_w.timer[0] < 0 || net_w.timer[0] < 240 && ( net_decide_ck() || net_cancel_ck() ) ){
			net_routine_3 ++ ;
			net_w.timer[0] = 32 ;
			net_mes_answer( 107 ) ;
		}
		break ;
	case 3 :
		net_cmd_main() ;
		net_w.timer[0] -- ;
		if( net_w.timer[0] <= 0 ){
			if( net_tour_bgm ){
				s3l_vol_set( 0 ) ;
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
void net_tour_state_disp( void )
{
	font_zoom_set( 1.0f, 1.0f ) ;
	font_col_set( 16 ) ;
	if( net_tour_entered ) font_print( 392.0f, 37.0f, 858.0f, "登録状況" ) ;
	else if( net_draw_on == 0 ) font_print( 392.0f, 37.0f, 858.0f, "エントリーリスト" ) ;
	font_zoom_set( 1.0f, 1.0f ) ;
}

/* the tournament: its work cleared, then its first page asked for */
void net_match_57( void )
{
	net_cmd_main() ;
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
	net_chat_clear() ;
	net_tour_entry_set() ;
}

/* the tournament: back to its second step */
void net_match_58( void )
{
	net_routine_2 = 2 ;
}

/* the tournament: its list asked for */
void net_match_59( void )
{
	net_routine_2 ++ ;
	net_tour_state_disp() ;
	net_send_7008( net_entry_req_no ) ;
}

/* the tournament: the list's pages taken from the server */
void net_match_60( void )
{
	Uint16 cmd ;

	net_tour_state_disp() ;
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
			if( net_entry_state == 0 ) net_entry_close_set() ;
			return ;
		case NC_GALLERY :
			net_recv_7011() ;
			net_tour_start_set() ;
			return ;
		case NC_CALLED :
			net_recv_6702() ;
			break ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
	}
}

/* the tournament: the server's messages, then its table or its fights */
void net_match_61( void )
{
	Uint16 cmd ;

	net_tour_state_disp() ;
	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_ENTRY_PAGE :
			net_recv_7013( 0 ) ;
			break ;
		case NC_ENTRY_STATE :
			net_recv_7006() ;
			if( net_entry_state == 0 ) net_entry_close_set() ;
			return ;
		case NC_GALLERY :
			net_recv_7011() ;
			net_tour_start_set() ;
			return ;
		case NC_CALLED :
			net_recv_6702() ;
			break ;
		default :
			net_cmd_other( &cmd ) ;
		}
	}
	if( !net_tour_entered ){
		net_draw_cursor() ;
	} else {
		net_chat_disp() ;
		net_draw_chat() ;
	}
}

/* the tournament started: its music and its message */
void net_tour_start_set( void )
{
	net_routine_2 = 5 ;
	net_routine_3 = 0 ;
	net_routine_4 = 0 ;
	net_routine_5 = 0 ;
	kb_close() ;
	net_help_no = 0 ;
	net_sec_left = 0 ;
	net_tour_entered = 0 ;
	net_cursor = 0 ;
	s3l_vol_set( 0 ) ;
	net_bgm_on = 1 ;
	net_tour_bgm = 1 ;
	bgm_load( BGM_SEL2 ) ;
	net_w.timer[0] = 152 ;
	net_mes_set( 98 ) ;
}

/* the tournament started: its draw taken from the server, a page at a time */
void net_match_62( void )
{
	Uint16 cmd ;

	net_tour_state_disp() ;
	switch( net_routine_3 ){
	case 0 :
		net_cmd_main() ;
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
		net_cmd_main() ;
		net_w.timer[0] -- ;
		if( net_w.timer[0] > 0 ) break ;
		else {
			net_routine_3 ++ ;
			net_draw_req_page = 1 ;
			net_send_700f( 1 ) ;
			net_w.timer[0] = 152 ;
			net_mes_set( 99 ) ;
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
				net_draw_page_set() ;
				net_draw_obj_set() ;
			} else {
				net_send_700f( net_draw_req_page ) ;
			}
			break ;
		default :
			net_cmd_other( &cmd ) ;
		}
		break ;
	case 4 :
		net_cmd_main() ;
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
	net_cmd_main() ;
	net_timer -- ;
	if( net_timer == 0 ){
		net_routine_2 ++ ;
		net_send_7003() ;
	}
}

/* mode 18: the server's answer to the entry */
void net_tour_0( void )
{
	Uint16 cmd ;

	if( net_cmd_ck( &cmd ) == 0 ) return ;
	switch( cmd ){
	case NC_MATCH :
		net_routine_2 ++ ;
		net_routine_3 = 0 ;
		kb_close() ;
		net_help_no = 0 ;
		net_timer = 0 ;
		net_mes_set( 101 ) ;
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
			kb_close() ;
			net_help_no = 0 ;
			net_timer = 0 ;
			net_mes_set( 101 ) ;
			return ;
		case 3 :
			net_routine_2 += 2 ;
			net_routine_3 = 0 ;
			kb_close() ;
			net_help_no = 0 ;
			net_timer = 0 ;
			net_mes_set( 100 ) ;
			return ;
		}
		break ;
	default :
		net_cmd_other( &cmd ) ;
		break ;
	}
}

/* mode 18: the entry refused, then back to the network game's menu */
void net_tour_1( void )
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
void net_tour_2( void )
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
	if( net_timer ++ >= 180 || net_timer >= 60 && ( net_decide_ck() || net_cancel_ck() ) ){
		net_send_7003() ;
		net_mode_19_set( 1 ) ;
		net_mes_answer( 100 ) ;
	}
}

/* mode 19, the tournament's lobby, set up: 0 from the entry, 1 back from the draw, 2 to wait, 3 back
   from a fight */
void net_mode_19_set( Uint8 mode )
{
	net_cmd_main() ;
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
	net_chat_clear() ;
	switch( mode ){
	case 0 :
		net_routine_2 = 0 ;
		net_send_6207( 2 ) ;
		net_send_6305( 1 ) ;
		net_send_6303( 1 ) ;
		net_wk_kill() ;
		net_draw_round = net_tour_entry[net_my_entry.block - 1][net_my_entry.place - 1].round ;
		net_draw_block = net_draw_block_page( net_draw_round, net_my_entry.block ) ;
		net_draw_page_set() ;
		net_draw_obj_set() ;
		net_tour_entry_set() ;
		net_w.timer[0] = 20 ;
		fade_set( 0xff000000, 20, 0 ) ;
		break ;
	case 1 :
		net_routine_2 = 1 ;
		net_send_700a() ;
		net_send_6303( 1 ) ;
		net_draw_round = 1 ;
		net_draw_block = net_my_entry.block ;
		net_draw_page_set() ;
		break ;
	case 2 :
		net_routine_2 = 6 ;
		break ;
	case 3 :
		net_routine_2 = 0 ;
		net_timer2 = 10 ;
		net_win_cnt = 1 ;
		net_send_7014() ;
		net_send_6303( 1 ) ;
		net_wk_kill() ;
		net_draw_round = net_tour_entry[net_my_entry.block - 1][net_my_entry.place - 1].round ;
		net_draw_block = net_draw_block_page( net_draw_round, net_my_entry.block ) ;
		net_draw_page_set() ;
		net_draw_obj_set() ;
		net_bgm_on = 1 ;
		net_tour_bgm = 1 ;
		bgm_load( BGM_SEL2 ) ;
		net_tour_entry_set() ;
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
void net_tour_3( void )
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
		net_send_7003() ;
		net_send_700a() ;
	}
}

/* mode 19: the lobby, the server's messages and the draw looked at */
void net_tour_4( void )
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
			net_send_7005() ;
			break ;
		case NC_MATCH :
			net_routine_2 = 4 ;
			net_routine_3 = 0 ;
			kb_close() ;
			net_help_no = 0 ;
			net_draw_round = net_tour_entry[net_my_entry.block - 1][net_my_entry.place - 1].round ;
			net_draw_block = net_draw_block_page( net_draw_round, net_my_entry.block ) ;
			net_draw_page_set() ;
			net_timer = 0 ;
			net_mes_set( 102 ) ;
			return ;
		case NC_TOUR_STATE :
			switch( net_recv_7003() ){
			case 0 :
				net_routine_2 = 4 ;
				net_routine_3 = 0 ;
				kb_close() ;
				net_help_no = 0 ;
				net_draw_round = net_tour_entry[net_my_entry.block - 1][net_my_entry.place - 1].round ;
				net_draw_block = net_draw_block_page( net_draw_round, net_my_entry.block ) ;
				net_draw_page_set() ;
				net_timer = 0 ;
				net_mes_set( 102 ) ;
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
				kb_close() ;
				net_help_no = 0 ;
				net_draw_round = net_tour_entry[net_my_entry.block - 1][net_my_entry.place - 1].round ;
				net_draw_block = net_draw_block_page( net_draw_round, net_my_entry.block ) ;
				net_draw_page_set() ;
				net_timer = 0 ;
				net_mes_set( 100 ) ;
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
				kb_close() ;
				net_help_no = 0 ;
				net_routine_2 ++ ;
				net_routine_3 = 0 ;
				net_routine_4 = 0 ;
				net_routine_5 = 0 ;
				net_cursor = 0 ;
				net_timer = 0 ;
				net_mes_set( 106 ) ;
				return ;
			}
			break ;
		case NC_CALLED :
			net_recv_6702() ;
			break ;
		default :
			net_cmd_other( &cmd ) ;
		}
	}
	if( !net_tour_entered ) net_draw_cursor() ;
	else {
		net_chat_disp() ;
		net_draw_chat() ;
	}
}

/* mode 19: the fight's result told, then the next */
void net_tour_5( void )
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
		net_mes_set( net_keep_no ) ;
		net_draw_round = net_draw_kinds() ;
		net_draw_block = 1 ;
		net_draw_page_set() ;
		break ;
	case 3 :
		net_w.timer[0] -- ;
		if( !net_w.timer[0] || net_w.timer[0] < 240 && ( net_decide_ck() || net_cancel_ck() ) ){
			net_send_7006() ;
			net_routine_2 ++ ;
			net_routine_3 = 0 ;
			net_mes_answer( net_keep_no ) ;
			net_keep_no = 0 ;
		}
		break ;
	}
}

/* mode 19: the draw looked at while waiting */
void net_tour_6( void )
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
				net_tour_close_set() ;
				return ;
			}
			break ;
		case NC_TOUR_CLOSE :
			net_tour_close_set() ;
			return ;
		case NC_CALLED :
			net_recv_6702() ;
			break ;
		default :
			net_cmd_other( &cmd ) ;
		}
	}
	if( !net_tour_entered ) net_draw_cursor() ;
	else {
		net_chat_disp() ;
		net_draw_chat() ;
	}
}

/* mode 19: out of the tournament, then back to the network game's menu */
void net_tour_7( void )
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
void net_tour_8( void )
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
	if( net_timer ++ >= 300 || net_timer >= 60 && ( net_decide_ck() || net_cancel_ck() ) ){
		net_send_7003() ;
		net_routine_2 = 1 ;
		net_routine_3 = 0 ;
		net_mes_answer( 100 ) ;
	}
}

/* mode 19: the tournament won, its result sent, then the network game's menu */
void net_tour_9( void )
{
	Uint16 cmd ;

	switch( net_routine_3 ){
	case 0 :
		net_cmd_main() ;
		net_routine_3 ++ ;
		net_wk_kill() ;
		net_bg_set() ;
		net_mes_set( 108 ) ;
		s3l_vol_set( 0 ) ;
		net_bgm_on = 0 ;
		net_w.timer[0] = 320 ;
		fade_set( 0xff000000, 20, 0 ) ;
		net_send_7006() ;
		net_send_7007() ;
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
		net_cmd_main() ;
		net_w.timer[0] -- ;
		if( net_w.timer[0] < 0 || net_w.timer[0] < 240 && net_trg_ck( 0x1030 ) ){
			net_routine_3 ++ ;
			net_w.timer[0] = 32 ;
			net_mes_answer( 108 ) ;
		}
		break ;
	case 3 :
		net_cmd_main() ;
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
void net_tour_10( void )
{
	net_keep_no = net_routine_2 ;
	net_routine_1 = 19 ;
	net_routine_2 = 7 ;
	net_routine_3 = 0 ;
	net_send_7006() ;
}

/* mode 19: leaving the tournament asked, yes or no */
void net_tour_11( void )
{
	Uint16 cmd ;
	Uint8 ret ;

	net_lobby_people_disp() ;
	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_CALLED :
			net_recv_6702() ;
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
		net_mes_set_pict( 113, &net_panel_sel ) ;
		break ;
	case 1 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] > 0 ) break ;
		net_routine_3 ++ ;
		break ;
	case 2 :
		if( net_decide_ck() ){
			net_mes_decided = 1 ;
			if( !net_panel_sel ) net_routine_3 ++ ;
			else net_routine_3 += 2 ;
			net_w.timer[0] = 32 ;
			net_mes_answer( 113 ) ;
			net_se_req( 0, NET_SE_DECIDE ) ;
		} else if( net_cancel_ck() ){
			if( net_panel_sel == 0 ) net_se_req( 0, NET_SE_CANCEL ) ;
			net_panel_sel = 1 ;
		} else if( net_trg_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP ){
			if( net_panel_sel ) net_se_req( 0, NET_SE_CURSOR ) ;
			net_panel_sel = 0 ;
		} else if( net_trg_ck( KEY_DOWN ) || net_kbd.key == PDD_KEYUS_DOWN ){
			if( net_panel_sel == 0 ) net_se_req( 0, NET_SE_CURSOR ) ;
			net_panel_sel = 1 ;
		} else if( net_kbd.key == PDD_KEYUS_TAB ){
			net_panel_sel ++ ;
			net_panel_sel &= 1 ;
			net_se_req( 0, NET_SE_CURSOR ) ;
		}
		break ;
	case 3 :
		net_keep_no = 0 ;
		net_mode_17_set() ;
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
		net_mes_set( 106 ) ;
		break ;
	case 6 :
		net_w.timer[0] -- ;
		if( net_w.timer[0] > 0 ) break ;
		net_sel_done = 0 ;
		net_keep_no = 0 ;
		net_tour_close_set() ;
		break ;
	}
}

/* the gallery's title */
void net_gallery_title( void )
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
	kb_close() ;
	net_help_no = 0 ;
	net_sec_left = 0 ;
}

/* mode 20: the gallery's screen set up */
void net_tour_12( void )
{
	net_cmd_main() ;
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
	net_chat_clear() ;
	net_draw_made = 1 ;
	net_send_700d() ;
	net_tour_draw_set() ;
}

/* mode 20: waiting for the server's word that the gallery is open */
void net_tour_13( void )
{
	Uint16 cmd ;

	net_gallery_title() ;
	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_TOUR_TEXT :
			net_recv_700d() ;
			net_routine_2 ++ ;
			net_routine_3 = 0 ;
			net_w.timer[0] = 332 ;
			net_mes_set( 112 ) ;
			break ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
	}
}

/* mode 20: the message, then the draw's pages from the server */
void net_tour_14( void )
{
	Uint16 cmd ;

	net_gallery_title() ;
	switch( net_routine_3 ){
	case 0 :
		net_cmd_main() ;
		net_w.timer[0] -- ;
		if( !net_w.timer[0] || net_w.timer[0] < 240 && ( net_decide_ck() || net_cancel_ck() ) ){
			net_routine_3 ++ ;
			net_w.timer[0] = 12 ;
			net_mes_answer( 112 ) ;
		}
		break ;
	case 1 :
		net_cmd_main() ;
		net_w.timer[0] -- ;
		if( net_w.timer[0] <= 0 ){
			net_routine_3 ++ ;
			net_draw_req_page = 1 ;
			net_send_700f( 1 ) ;
			net_w.timer[0] = 152 ;
			net_mes_set( 99 ) ;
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
					net_draw_page_set() ;
					net_draw_obj_set() ;
				} else net_send_700f( net_draw_req_page ) ;
				break ;
			default :
				net_cmd_other( &cmd ) ;
			}
		}
		break ;
	case 3 :
		net_cmd_main() ;
		net_w.timer[0] -- ;
		if( net_w.timer[0] <= 0 ){
			net_send_700a() ;
			net_send_7006() ;
			net_routine_2 ++ ;
			net_routine_3 = 0 ;
			net_w.timer[0] = 120 ;
			net_mes_answer( 99 ) ;
		}
		break ;
	}
}

/* mode 20: the draw looked at */
void net_tour_15( void )
{
	Uint16 cmd ;
	Uint8 ret ;

	net_gallery_title() ;
	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_ENTRY_STATE :
			net_recv_7006() ;
			if( net_entry_state == 0 ){
				net_tour_close_set() ;
				return ;
			}
			break ;
		case NC_DRAW :
			net_recv_700a() ;
			net_send_7005() ;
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
				kb_close() ;
				net_help_no = 0 ;
				net_routine_2 ++ ;
				net_routine_3 = 0 ;
				net_routine_4 = 0 ;
				net_routine_5 = 0 ;
				net_timer = 0 ;
				net_mes_set( 106 ) ;
				return ;
			}
			break ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
	}
	net_tour_17() ;
}

/* mode 20: the fight's result told, then the next */
void net_tour_16( void )
{
	Uint16 cmd ;

	net_gallery_title() ;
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
		net_mes_set( net_keep_no ) ;
		net_draw_round = net_draw_kinds() ;
		net_draw_block = 1 ;
		net_draw_page_set() ;
		break ;
	case 3 :
		net_w.timer[0] -- ;
		if( !net_w.timer[0] || net_w.timer[0] < 240 && ( net_decide_ck() || net_cancel_ck() ) ){
			net_send_7006() ;
			net_routine_2 ++ ;
			net_routine_3 = 0 ;
			net_mes_answer( net_keep_no ) ;
			net_keep_no = 0 ;
		}
		break ;
	}
}

/* mode 20: the draw looked at after a fight */
void net_tour_18( void )
{
	Uint16 cmd ;

	net_gallery_title() ;
	if( net_cmd_ck( &cmd ) ){
		switch( cmd ){
		case NC_DRAW :
			net_recv_700a() ;
			break ;
		case NC_ENTRY_STATE :
			net_recv_7006() ;
			if( net_entry_state == 0 ){
				net_tour_close_set() ;
				return ;
			}
			break ;
		case NC_TOUR_CLOSE :
			net_tour_close_set() ;
			return ;
		default :
			net_cmd_other( &cmd ) ;
			break ;
		}
	}
	net_tour_17() ;
}

/* the gallery's draw: the cursor between the buttons and the draw */
void net_tour_17( void )
{
	switch( net_cursor ){
	case 0 :
	case 1 :
	case 2 :
		if( net_decide_ck() ){
			net_sel_done = 1 ;
			net_mode_17_set() ;
			net_se_req( 0, NET_SE_DECIDE ) ;
		} else if( net_trg_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP || net_kbd.key == PDD_KEYUS_TAB ){
			net_cursor = 3 ;
			net_se_req( 0, NET_SE_CURSOR ) ;
		}
		break ;
	case 3 :
		if( net_cancel_ck() ){
			net_cursor = 2 ;
			net_se_req( 0, NET_SE_CANCEL ) ;
		} else if( net_trg_ck( KEY_DOWN ) || net_kbd.key == PDD_KEYUS_DOWN || net_kbd.key == PDD_KEYUS_TAB ){
			net_cursor = 2 ;
			net_se_req( 0, NET_SE_CURSOR ) ;
		} else net_tour_19() ;
		break ;
	}
}

/* the lobby's draw: the cursor between the buttons and the draw, and the draw's pages */
void net_draw_cursor( void )
{
	switch( net_cursor ){
	case 0 :
		if( net_draw_made && net_cancel_ck() ){
			net_cursor = 2 ;
			net_se_req( 0, NET_SE_CANCEL ) ;
		} else if( net_trg_ck( KEY_RIGHT ) || net_kbd.key == PDD_KEYUS_RIGHT || net_kbd.key == PDD_KEYUS_TAB && !( net_kbd.shift & KB_SHIFT ) ){
			net_cursor = 1 ;
			net_se_req( 0, NET_SE_CURSOR ) ;
		} else if( net_trg_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP || net_kbd.key == PDD_KEYUS_TAB && net_kbd.shift & KB_SHIFT ){
			net_cursor = 3 ;
			net_se_req( 0, NET_SE_CURSOR ) ;
		}
		break ;
	case 1 :
		if( net_decide_ck() ){
			net_routine_3 = 0 ;
			net_tour_entered = 1 ;
			net_se_req( 0, NET_SE_DECIDE ) ;
		} else if( net_draw_made && net_cancel_ck() ){
			net_cursor = 2 ;
			net_se_req( 0, NET_SE_CANCEL ) ;
		} else if( net_trg_ck( KEY_LEFT ) || net_kbd.key == PDD_KEYUS_LEFT ){
			net_cursor = 0 ;
			net_se_req( 0, NET_SE_CURSOR ) ;
		} else if( net_draw_made && ( net_trg_ck( KEY_RIGHT ) || net_kbd.key == PDD_KEYUS_RIGHT ) ){
			net_cursor = 2 ;
			net_se_req( 0, NET_SE_CURSOR ) ;
		} else if( net_trg_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP ){
			net_cursor = 3 ;
			net_se_req( 0, NET_SE_CURSOR ) ;
		} else if( net_kbd.key == PDD_KEYUS_TAB ){
			if( !( net_kbd.shift & KB_SHIFT ) ){
				if( !net_draw_made ){
					net_cursor = 3 ;
					net_se_req( 0, NET_SE_CURSOR ) ;
				} else {
					net_cursor = 2 ;
					net_se_req( 0, NET_SE_CURSOR ) ;
				}
			} else {
				net_cursor = 0 ;
				net_se_req( 0, NET_SE_CURSOR ) ;
			}
		}
		break ;
	case 2 :
		if( net_decide_ck() ){
			net_sel_done = 1 ;
			net_se_req( 0, NET_SE_DECIDE ) ;
			if( net_routine_1 == 18 ) net_mode_17_set() ;
			else net_tour_10() ;
		} else if( net_trg_ck( KEY_LEFT ) || net_kbd.key == PDD_KEYUS_LEFT || net_kbd.key == PDD_KEYUS_TAB && net_kbd.shift & KB_SHIFT ){
			net_cursor = 1 ;
			net_se_req( 0, NET_SE_CURSOR ) ;
		} else if( net_trg_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP || net_kbd.key == PDD_KEYUS_TAB && !( net_kbd.shift & KB_SHIFT ) ){
			net_cursor = 3 ;
			net_se_req( 0, NET_SE_CURSOR ) ;
		}
		break ;
	case 3 :
		if( net_routine_1 == 18 ){
			if( net_draw_made && net_cancel_ck() ){
				net_cursor = 2 ;
				net_se_req( 0, NET_SE_CANCEL ) ;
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
				net_se_req( 0, NET_SE_CURSOR ) ;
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
				net_se_req( 0, NET_SE_CURSOR ) ;
			} else if( net_trg_ck( KEY_DOWN ) || net_kbd.key == PDD_KEYUS_DOWN ){
				net_cursor = 0 ;
				net_se_req( 0, NET_SE_CURSOR ) ;
			} else if( net_kbd.key == PDD_KEYUS_TAB ){
				if( net_kbd.shift & KB_SHIFT ){
					if( !net_draw_made ) net_cursor = 1 ;
					else net_cursor = 2 ;
					net_se_req( 0, NET_SE_CURSOR ) ;
				} else {
					net_cursor = 0 ;
					net_se_req( 0, NET_SE_CURSOR ) ;
				}
			}
		} else {
			if( net_draw_made && net_cancel_ck() ){
				net_cursor = 2 ;
				net_se_req( 0, NET_SE_CANCEL ) ;
			} else if( net_trg_ck( KEY_DOWN ) || net_kbd.key == PDD_KEYUS_DOWN ){
				net_cursor = 0 ;
				net_se_req( 0, NET_SE_CURSOR ) ;
			} else if( net_kbd.key == PDD_KEYUS_TAB ){
				if( net_kbd.shift & KB_SHIFT ){
					if( !net_draw_made ) net_cursor = 1 ;
					else net_cursor = 2 ;
					net_se_req( 0, NET_SE_CURSOR ) ;
				} else {
					net_cursor = 0 ;
					net_se_req( 0, NET_SE_CURSOR ) ;
				}
			} else net_tour_19() ;
		}
		break ;
	}
}

/* the lobby's draw while the chat is open: its keyboard, the menu, the cursor */
void net_draw_chat( void )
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
				if( net_decide_ck() ){
					net_routine_3 = 0 ;
					net_tour_entered = 0 ;
					net_se_req( 0, NET_SE_DECIDE ) ;
				} else if( net_draw_made && net_cancel_ck() ){
					net_cursor = 2 ;
					net_se_req( 0, NET_SE_CANCEL ) ;
				} else if( net_trg_ck( KEY_RIGHT ) || net_kbd.key == PDD_KEYUS_RIGHT ){
					net_cursor = 1 ;
					net_se_req( 0, NET_SE_CURSOR ) ;
				} else if( net_kbd.key == PDD_KEYUS_TAB ){
					if( net_kbd.shift & KB_SHIFT ){
						if( !net_draw_made ) net_cursor = 1 ;
						else net_cursor = 2 ;
						net_se_req( 0, NET_SE_CURSOR ) ;
					} else {
						net_cursor = 1 ;
						net_se_req( 0, NET_SE_CURSOR ) ;
					}
				}
				break ;
			case 1 :
				if( net_draw_made && net_cancel_ck() ){
					net_cursor = 2 ;
					net_se_req( 0, NET_SE_CANCEL ) ;
				} else if( net_draw_made && ( net_trg_ck( KEY_RIGHT ) || net_kbd.key == PDD_KEYUS_RIGHT ) ){
					net_cursor = 2 ;
					net_se_req( 0, NET_SE_CURSOR ) ;
				} else if( net_trg_ck( KEY_LEFT ) || net_kbd.key == PDD_KEYUS_LEFT ){
					net_cursor = 0 ;
					net_se_req( 0, NET_SE_CURSOR ) ;
				} else if( net_kbd.key == PDD_KEYUS_TAB ){
					if( !( net_kbd.shift & KB_SHIFT ) ){
						if( !net_draw_made ) net_cursor = 0 ;
						else net_cursor = 2 ;
					} else net_cursor = 0 ;
					net_se_req( 0, NET_SE_CURSOR ) ;
				}
				break ;
			case 2 :
				if( net_decide_ck() ){
					net_sel_done = 1 ;
					net_se_req( 0, NET_SE_DECIDE ) ;
					if( net_routine_1 == 18 ) net_mode_17_set() ;
					else net_tour_10() ;
				} else if( net_trg_ck( KEY_LEFT ) || net_kbd.key == PDD_KEYUS_LEFT || net_kbd.key == PDD_KEYUS_TAB && net_kbd.shift & KB_SHIFT ){
					net_cursor = 1 ;
					net_se_req( 0, NET_SE_CURSOR ) ;
				} else if( net_kbd.key == PDD_KEYUS_TAB && !( net_kbd.shift & KB_SHIFT ) ){
					net_cursor = 0 ;
					net_se_req( 0, NET_SE_CURSOR ) ;
				}
				break ;
			}
			return ;
		}
	}
	net_srv_text_send() ;
}

/* the draw's page shown, from its kind and number */
void net_draw_page_set( void )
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
void net_tour_19( void )
{
	Uint8 max ;

	max = net_draw_pages( net_draw_round ) ;
	if( net_trg_ck( KEY_RIGHT ) || net_kbd.key == PDD_KEYUS_RIGHT ){
		if( ++ net_draw_block > max ){
			net_draw_round ++ ;
			if( net_draw_round > net_draw_kinds() ){
				net_draw_round = net_draw_kinds() ;
				net_draw_block = max ;
				net_draw_page_set() ;
				return ;
			}
			net_draw_block = 1 ;
		}
		net_se_req( 0, NET_SE_CURSOR ) ;
	} else if( net_trg_ck( KEY_LEFT ) || net_kbd.key == PDD_KEYUS_LEFT ){
		if( -- net_draw_block < 1 ){
			if( net_draw_round >= 2 ){
				net_draw_round -- ;
				net_draw_block = net_draw_pages( net_draw_round ) ;
				net_se_req( 0, NET_SE_CURSOR ) ;
			}
			else net_draw_block = 1 ;
		}
		else net_se_req( 0, NET_SE_CURSOR ) ;
	}
	net_draw_page_set() ;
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
void net_mode_0( void )
{
	static void ( *net_0_jmp[] )( void ) = {
		net_login_init, net_login, net_login_file, net_lobby_3, net_lobby_4, net_lobby_5,
		net_lobby_6, net_lobby_7, net_lobby_8, net_lobby_9, net_lobby_10,
	} ;

	net_0_jmp[net_routine_2]() ;
}

/* mode 1, the rooms: its steps */
void net_mode_1( void )
{
	static void ( *net_1_jmp[] )( void ) = {
		net_room_0, net_room_1, net_room_2, net_room_3, net_room_4, net_room_5, net_room_6,
	} ;

	net_1_jmp[net_routine_2]() ;
}

/* mode 2, a room's list: its steps */
void net_mode_2( void )
{
	static void ( *net_2_jmp[] )( void ) = {
		net_room_7, net_list_0, net_list_1, net_list_2, net_list_3, net_list_4, net_list_5,
	} ;

	net_2_jmp[net_routine_2]() ;
}

/* mode 3: its steps */
void net_mode_3( void )
{
	static void ( *net_3_jmp[] )( void ) = {
		net_hall_5, net_match_0, net_match_1,
	} ;

	net_3_jmp[net_routine_2]() ;
}

/* mode 4: its steps */
void net_mode_4( void )
{
	static void ( *net_4_jmp[] )( void ) = {
		net_match_9, net_match_10, net_match_11, net_match_12, net_match_13, net_match_14,
	} ;

	net_4_jmp[net_routine_2]() ;
}

/* mode 5: its steps */
void net_mode_5( void )
{
	static void ( *net_5_jmp[] )( void ) = {
		net_match_15, net_match_16, net_match_17, net_match_18,
	} ;

	net_5_jmp[net_routine_2]() ;
}

/* mode 6: its steps */
void net_mode_6( void )
{
	static void ( *net_6_jmp[] )( void ) = {
		net_match_15, net_match_16, net_match_17, net_match_18,
	} ;

	net_6_jmp[net_routine_2]() ;
}

/* mode 7: its steps */
void net_mode_7( void )
{
	static void ( *net_7_jmp[] )( void ) = {
		net_match_9, net_match_10, net_match_11, net_match_12, net_match_13, net_match_14,
	} ;

	net_7_jmp[net_routine_2]() ;
}

/* mode 8: its steps */
void net_mode_8( void )
{
	static void ( *net_8_jmp[] )( void ) = {
		net_help_go, net_match_36, net_match_37,
	} ;

	net_8_jmp[net_routine_2]() ;
}

/* mode 11: its steps */
void net_mode_11( void )
{
	static void ( *net_11_jmp[] )( void ) = {
		net_list_6, net_list_7, net_hall_0, net_hall_1, net_hall_2, net_hall_3, net_hall_4,
	} ;

	net_11_jmp[net_routine_2]() ;
}

/* mode 13, the network game's menu: its steps */
void net_mode_13( void )
{
	static void ( *net_13_jmp[] )( void ) = {
		net_menu_0, net_menu_1, net_menu_2, net_menu_3, net_menu_4, net_menu_5,
	} ;

	net_13_jmp[net_routine_2]() ;
}

/* mode 14: its steps, and the server's commands */
void net_mode_14( void )
{
	static void ( *net_14_jmp[] )( void ) = {
		net_match_41, net_match_42, net_match_43, net_match_44,
	} ;

	net_14_jmp[net_routine_2]() ;
	net_cmd_main() ;
}

/* mode 17: its steps */
void net_mode_17( void )
{
	static void ( *net_17_jmp[] )( void ) = {
		net_match_46, net_match_47, net_match_48, net_match_49, net_match_50, net_match_51,
		net_match_52, net_match_53, net_match_54, net_match_55, net_match_56,
	} ;

	net_17_jmp[net_routine_2]() ;
}

/* mode 18: its steps */
void net_mode_18( void )
{
	static void ( *net_18_jmp[] )( void ) = {
		net_match_57, net_match_58, net_match_59, net_match_60, net_match_61, net_match_62,
		net_match_63, net_tour_0, net_tour_1, net_tour_2,
	} ;

	net_18_jmp[net_routine_2]() ;
}

/* mode 19: its steps */
void net_mode_19( void )
{
	static void ( *net_19_jmp[] )( void ) = {
		net_tour_3, net_tour_4, net_tour_5, net_tour_6, net_tour_7, net_tour_8,
		net_tour_9, net_tour_11,
	} ;

	net_19_jmp[net_routine_2]() ;
}

/* mode 20: its steps */
void net_mode_20( void )
{
	static void ( *net_20_jmp[] )( void ) = {
		net_tour_12, net_tour_13, net_tour_14, net_tour_15, net_tour_16, net_tour_18,
	} ;

	net_20_jmp[net_routine_2]() ;
}

/* mode 21: its steps */
void net_mode_21( void )
{
	static void ( *net_21_jmp[] )( void ) = {
		net_set_0, net_set_1, net_set_2, net_set_3,
	} ;

	net_21_jmp[net_routine_2]() ;
}

/* mode 22: its steps */
void net_mode_22( void )
{
	static void ( *net_22_jmp[] )( void ) = {
		net_set_4, net_set_5,
	} ;

	net_22_jmp[net_routine_2]() ;
}

/* mode 23: its steps */
void net_mode_23( void )
{
	static void ( *net_23_jmp[] )( void ) = {
		net_set_6, net_set_7, net_set_8,
	} ;

	net_23_jmp[net_routine_2]() ;
}

/* mode 24: its steps */
void net_mode_24( void )
{
	static void ( *net_24_jmp[] )( void ) = {
		net_set_9, net_set_10, net_set_11,
	} ;

	net_24_jmp[net_routine_2]() ;
}

/* mode 25: its steps */
void net_mode_25( void )
{
	static void ( *net_25_jmp[] )( void ) = {
		net_set_12, net_set_13, net_set_14, net_set_15,
	} ;

	net_25_jmp[net_routine_2]() ;
}

/* mode 26: its steps */
void net_mode_26( void )
{
	static void ( *net_26_jmp[] )( void ) = {
		net_set_16, net_set_17, net_set_18, net_set_19,
	} ;

	net_26_jmp[net_routine_2]() ;
}

/* mode 27: its steps */
void net_mode_27( void )
{
	static void ( *net_27_jmp[] )( void ) = {
		net_set_20, net_set_21, net_set_22,
	} ;

	net_27_jmp[net_routine_2]() ;
}

/* mode 28: its steps */
void net_mode_28( void )
{
	static void ( *net_28_jmp[] )( void ) = {
		net_set_23, net_set_24, net_set_25, net_set_26,
	} ;

	net_28_jmp[net_routine_2]() ;
}

/* a fight's call: its steps, made, answered, or the tournament's */
void net_call_main( void )
{
	static void ( *call_0_jmp[] )( void ) = {
		net_match_24, net_match_25, net_match_26, net_mode_init, net_match_33,
	} ;
	static void ( *call_1_jmp[] )( void ) = {
		net_match_27, net_match_28, net_match_29, net_match_30, net_match_31, net_match_32,
		net_match_33, net_mode_init,
	} ;
	static void ( *call_2_jmp[] )( void ) = {
		net_match_34, net_match_35, net_mode_init,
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
void net_game_frame( void )
{
	static void ( *net_mode_jmp[] )( void ) = {
		net_mode_0, net_mode_1, net_mode_2, net_mode_3, net_mode_4, net_mode_5,
		net_mode_6, net_mode_7, net_mode_8, net_match_40, net_match_40, net_mode_11,
		net_match_40, net_mode_13, net_mode_14, net_match_45, net_mode_16, net_mode_17,
		net_mode_18, net_mode_19, net_mode_20, net_mode_21, net_mode_22, net_mode_23,
		net_mode_24, net_mode_25, net_mode_26, net_mode_27, net_mode_28,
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
					net_list_req() ;
				}
			}
		}
	} else {
		net_list_frames -- ;
		if( !net_list_frames ){
			net_list_frames = 30 ;
			net_list_req() ;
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
void net_line_lost_mes( Sint8 mes )
{
	switch( mes ){
	case 0 :
		break ;
	case 1 :
		net_mes_set( 42 ) ;
		break ;
	case 2 :
		net_mes_set( 17 ) ;
		break ;
	case 3 :
		net_mes2_set( 0, net_news_text ) ;
		break ;
	}
}

/* the menu of the way out of the network game */
void net_exit_menu( void )
{
	switch( net_exit_menu_step ){
	case 0 :
		net_exit_menu_step ++ ;
		net_exit_menu_sel = 1 ;
		net_exit_menu_timer = 32 ;
		net_mes_set_pict( 33, &net_exit_menu_sel ) ;
	case 1 :
		net_exit_menu_timer -- ;
		if( net_exit_menu_timer < 0 ) net_exit_menu_step ++ ;
		break ;
	case 2 :
		if( net_trg_ck( 0x1010 ) ){
			net_mes_decided = 1 ;
			net_se_req( 0, NET_SE_DECIDE ) ;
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
			net_se_req( 0, NET_SE_CANCEL ) ;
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
Sint32 net_start_exit_ck( void )
{
	register Sint32 ret ;	/* the answer kept in a register of its own */

	if( net_routine_0 != 3 ) return 0 ;
	if( net_call == 0 && net_menu3_ok && !net_kbd_open && net_call_ok ){
		if( !net_menu3_state && net_menu3_ans == 0 && net_trg_ck( 0x100 ) ) net_menu3_set() ;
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
			net_exit_menu() ;
			ret = 1 ;
			break ;
		}
		break ;
	}
	return ret ;
}

/* the text keyed in for the server, and sent */
void net_srv_text_send( void )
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
void net_list_recv( Uint16 *cmd )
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
void net_list_req( void )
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
Uint8 *net_get_w( void *dst, void *src )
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
Uint8 *net_get_str( char *dst, Uint8 *src )
{
	Uint16 n ;

	n = src[0] << 8 ;
	n |= src[1] ;
	memcpy( dst, src + 2, n ) ;
	dst[n] = '\0' ;
	return src + n + 2 ;
}

/* bytes read, as many as asked */
Uint8 *net_get_mem( void *dst, Uint8 *src, Uint16 n )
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
	net_get_str( net_ans_str, net_cmd_buf ) ;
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
			net_cmd_read( cmd ) ;
			return 1 ;
		}
	}
	return 0 ;
}

/* a command read, and those the network game always answers */
void net_cmd_read( Uint16 *cmd )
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
		net_list_recv( cmd ) ;
		break ;
	case NC_CALL_ANS :
		memset( &name, 0, sizeof( name ) ) ;
		net_get_b( &side, net_cmd_buf ) ;
		net_get_mem( name, net_cmd_buf + 3, 6 ) ;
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
	p = net_get_str( net_riv_id, p ) ;
	p = net_get_str( net_riv_handle, p ) ;
	p = net_get_str( net_riv_mes, p ) ;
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
void net_cmd_main( void )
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
	net_get_str( net_news_text, net_cmd_buf ) ;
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
void net_recv_6103( void )
{
	Uint8 *p ;

	p = net_get_b( &net_news_err, net_cmd_buf ) ;
	p = net_get_str( net_news_title, p ) ;
	p = net_get_str( net_news_text, p ) ;
	p = net_get_w( &net_news_sec, p ) ;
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

	p = net_get_w( &net_rec_games, net_cmd_buf ) ;
	p = net_get_w( &net_rec_win, p ) ;
	p = net_get_w( &net_rec_lose, p ) ;
	p = net_get_w( &net_rec_draw, p ) ;
	p = net_get_w( &net_rec_void, p ) ;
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

	p = net_get_w( &no, net_cmd_buf ) ;
	p = net_get_w( &net_room_people[no - 1], p ) ;
}

void net_recv_6307( void )
{
	net_get_str( net_ans_str, net_cmd_buf ) ;
}

Sint32 net_recv_6209( void )
{
	net_get_str( net_ans_str, net_cmd_buf ) ;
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

void net_send_6207( Sint16 no )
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

	p = net_get_w( &no, net_cmd_buf ) ;
	p = net_get_w( &net_lobby_people[no - 1], p ) ;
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
	net_get_w( &net_room_cnt, net_cmd_buf ) ;
}

/* a room's name */
void net_recv_6402( void )
{
	Uint16 no, i ;
	NET_ROOM *room ;

	net_get_w( &no, net_cmd_buf ) ;
	i = net_page_place( 10, no ) ;
	room = &net_room_list[i] ;
	if( room->no == no ){
		room->known |= 4 ;
		net_get_str( room->name, &net_cmd_buf[2] ) ;
	}
}

void net_recv_6403( void )
{
	Uint16 no, i ;
	NET_ROOM *room ;

	net_get_w( &no, net_cmd_buf ) ;
	i = net_page_place( 10, no ) ;
	room = &net_room_list[i] ;
	if( room->no == no ){
		room->known |= 1 ;
		net_get_w( &room->people, &net_cmd_buf[2] ) ;
	}
}

void net_recv_6404( void )
{
	Uint16 no, i ;
	NET_ROOM *room ;

	net_get_w( &no, net_cmd_buf ) ;
	i = net_page_place( 10, no ) ;
	room = &net_room_list[i] ;
	if( room->no == no ){
		room->known |= 2 ;
		net_get_b( &room->state, &net_cmd_buf[2] ) ;
	}
}

void net_recv_640c( void )
{
	net_get_str( net_ans_str, net_cmd_buf ) ;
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
	net_get_str( net_ans_str, net_cmd_buf ) ;
}

void net_recv_6506( void )
{
	net_get_w( &net_req_cnt, net_cmd_buf ) ;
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
void net_recv_6702( void )
{
	Uint8 *p ;

	p = net_get_str( net_caller_id, net_cmd_buf ) ;
	p = net_get_str( net_caller_handle, p ) ;
	p = net_get_str( net_caller_mes, p ) ;
	p = net_get_b( &net_caller_col0, p ) ;
	p = net_get_b( &net_caller_col1, p ) ;
	p = net_get_b( &net_caller_col2, p ) ;
	net_get_b( &net_caller_col3, p ) ;
	net_chat_say( net_caller_id, net_caller_handle, net_caller_mes, net_caller_col0, net_caller_col1, net_caller_col2, net_caller_col3 ) ;
}

/* the fight asked for, as the server answers: its room's place */
Sint32 net_recv_6703( void )
{
	NET_REQ *req = &net_req ;
	Uint8 *p ;
	Uint8 c ;

	if( net_hdr.result ){
		net_get_str( net_ans_str, net_cmd_buf ) ;
	} else {
		p = net_get_w( &net_req.game, net_cmd_buf ) ;
		p = net_get_w( &net_req.req_kind, p ) ;
		p = net_get_w( &net_req.room, p ) ;
		p = net_get_b( &net_req.find_ans, p ) ;
		p = net_get_b( &c, p ) ;
		p = net_get_str( net_req.place, p ) ;
		return req->find_ans ;
	}
	return net_hdr.result ;
}

/* a message to all, from the server */
void net_recv_6706( void )
{
	Uint8 *p ;

	net_srv_mes_flag = 1 ;
	p = net_get_str( net_srv_title, net_cmd_buf ) ;
	p = net_get_str( net_srv_mes, p ) ;
}

/* a fight's call made */
void net_recv_6708( void )
{
	net_riv_names_get() ;
	net_call = net_call_kind + 1 ;
	net_win_init() ;
}

Sint32 net_recv_6707( void )
{
	net_get_str( net_ans_str, net_cmd_buf ) ;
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

void net_send_6707( Sint8 no )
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
void net_recv_6903( void )
{
	Uint8 *p ;

	p = net_get_str( net_riv_id, net_cmd_buf ) ;
	p = net_get_str( net_riv_handle, p ) ;
	p = net_get_bin( net_riv_data, p ) ;
	p = net_get_w( &net_riv_rank, p ) ;
	p = net_get_w( &net_riv_win, p ) ;
	p = net_get_w( &net_riv_lose, p ) ;
	p = net_get_w( &net_riv_draw, p ) ;
	p = net_get_w( &net_riv_void, p ) ;
}

void net_recv_6904( void )
{
	net_get_bin( net_rules, net_cmd_buf ) ;
}

void net_recv_6905( void )
{
	net_get_str( net_fight_time, net_cmd_buf ) ;
}

void net_recv_6906( void )
{
	net_get_str( net_dial_no, net_cmd_buf ) ;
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
	for( i = 0 ; i < net_news_kinds ; i ++ ) p = net_get_str( net_news_kind_name[i], p ) ;
}

void net_recv_6802( void )
{
	net_get_str( net_news_kind_mes[net_news_kind_no], net_cmd_buf ) ;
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
		p = net_get_str( net_file_name[i], p ) ;
		p = net_get_str( net_file_line[i], p ) ;
	}
}

/* a file to come: its size and sum */
void net_recv_6842( void )
{
	Uint8 *p ;

	p = net_get_w( &net_file_blocks, net_cmd_buf ) ;
	p = net_get_l( &net_file_size, p ) ;
	p = net_get_l( &net_file_sum, p ) ;
}

/* a block of the file */
void net_recv_6843( void )
{
	Uint16 size ;
	Uint16 no ;
	Uint8 *p ;

	p = net_get_w( &no, net_cmd_buf ) ;
	p = net_get_w( &size, p ) ;
	net_get_mem( net_file_p, p, size ) ;
	net_file_p += size ;
}

void net_recv_6845( void )
{
	Uint8 *p ;

	p = net_get_str( net_echo_str, net_cmd_buf ) ;
	p = net_get_w( &net_echo_w, p ) ;
}

void net_send_6841( void )
{
	net_pkt_init( &net_pkt, NC_FILE_LIST ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_6842( Uint8 no )
{
	net_pkt_init( &net_pkt, NC_FILE_HEAD ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_put_bin( &net_pkt, net_file_name[no], strlen( net_file_name[no] ) ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_6845( void )
{
	net_pkt_init( &net_pkt, NC_FILE_ECHO ) ;
	net_pkt_kind( &net_pkt, 2 ) ;
	net_put_bin( &net_pkt, net_echo_str, strlen( net_echo_str ) ) ;
	net_put_w( &net_pkt, net_echo_w ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_recv_6861( void )
{
	Uint8 *p ;

	p = net_get_str( net_ver_buf, net_cmd_buf ) ;
}

void net_recv_6862( void )
{
	Uint8 *p ;

	p = net_get_w( &net_file_blocks, net_cmd_buf ) ;
	p = net_get_l( &net_file_size, p ) ;
	p = net_get_l( &net_file_sum, p ) ;
}

void net_recv_6863( void )
{
	Uint16 size ;
	Uint16 no ;
	Uint8 *p ;

	p = net_get_w( &no, net_cmd_buf ) ;
	p = net_get_w( &size, p ) ;
	net_get_mem( net_file_p, p, size ) ;
	net_file_p += size ;
}

void net_recv_6865( void )
{
	Uint8 *p ;

	p = net_get_b( &net_echo_b1, net_cmd_buf ) ;
	p = net_get_b( &net_echo_b2, p ) ;
	p = net_get_w( &net_echo_w, p ) ;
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

void net_send_6865( void )
{
	net_pkt_init( &net_pkt, NC_PATCH_ECHO ) ;
	net_pkt_kind( &net_pkt, 2 ) ;
	net_put_b( &net_pkt, net_echo_b1 ) ;
	net_put_b( &net_pkt, net_echo_b2 ) ;
	net_put_w( &net_pkt, net_echo_w ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_recv_6851( void )
{
	Uint8 *p ;
	Sint32 i ;

	p = net_get_b( &net_rank_cnt, net_cmd_buf ) ;
	for( i = 0 ; i < net_rank_cnt ; i ++ ) p = net_get_str( net_rank_name[i], p ) ;
}

void net_recv_6852( void )
{
	net_get_w( &net_rank_players, net_cmd_buf ) ;
}

void net_recv_6853( void )
{
	Uint16 no ;
	Sint32 n ;
	Uint8 *p ;

	p = net_get_w( &no, net_cmd_buf ) ;
	n = net_page_place( 5, net_rank_req_page ) ;
	p = net_get_str( net_rank_page[n], p ) ;
}

void net_send_6851( void )
{
	net_pkt_init( &net_pkt, NC_RANK_NAMES ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_6852( Uint8 no )
{
	net_pkt_init( &net_pkt, NC_RANK_PLAYERS ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_put_b( &net_pkt, no ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_6853( Uint8 no, Uint16 page, Uint16 n )
{
	net_pkt_init( &net_pkt, NC_RANK_PAGE ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_put_b( &net_pkt, no ) ;
	net_put_w( &net_pkt, page ) ;
	net_put_w( &net_pkt, n ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_recv_6810( void )
{
	Uint8 *p ;

	p = net_get_str( net_srv_lines[0], net_cmd_buf ) ;
	p = net_get_str( net_srv_lines[1], p ) ;
	p = net_get_b( &net_list_pages, p ) ;
}

void net_recv_6811( void )
{
	Uint8 *p ;
	Sint32 i ;

	p = net_get_str( net_list_title, net_cmd_buf ) ;
	p = net_get_b( &net_news_cnt, p ) ;
	if( net_news_cnt ){
		if( net_news_cnt >= 5 ) net_news_cnt = 5 ;
		for( i = 0 ; i < net_news_cnt ; i ++ ) p = net_get_b( &net_news_no[i], p ) ;
	}
}

void net_recv_6812( void )
{
	net_get_str( net_ans_str, net_cmd_buf ) ;
}

void net_recv_6813( void )
{
	Uint8 *p ;

	p = net_get_str( net_news_titles[net_news_got - 1], net_cmd_buf ) ;
	p = net_get_str( net_news_texts[net_news_got - 1], p ) ;
}

void net_send_6810( void )
{
	net_pkt_init( &net_pkt, NC_SRV_LINES ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_6811( Uint8 no )
{
	net_pkt_init( &net_pkt, NC_NEWS_LIST ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_put_b( &net_pkt, no ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_6812( Uint8 no )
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

	p = net_get_str( net_topic_ver, net_cmd_buf ) ;
	p = net_get_str( net_topic_seen, p ) ;
}

void net_recv_6821( Uint8 no )
{
	Uint8 *p ;

	p = net_get_str( net_topic_title[no], net_cmd_buf ) ;
	p = net_get_str( net_topic_text[no], p ) ;
}

void net_recv_6822( void )
{
}

void net_recv_6823( void )
{
	net_get_str( net_ans_str, net_cmd_buf ) ;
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
	net_get_str( net_buf->text, net_cmd_buf ) ;
}

void net_recv_6832( void )
{
	net_get_w( &net_list_sec, net_cmd_buf ) ;
}

/* the first list's pages and size */
void net_recv_6833( void )
{
	Uint8 *p ;

	p = net_get_w( &net_lists.pages1, net_cmd_buf ) ;
	p = net_get_l( &net_lists.total1, p ) ;
}

/* a page of the first list, added to what has come */
void net_recv_6834( void )
{
	Uint8 *p ;
	Uint16 n ;
	Uint16 page ;

	p = net_get_w( &page, net_cmd_buf ) ;
	p = net_get_w( &n, p ) ;
	net_lists.size1 += n ;
	if( net_lists.size1 <= 0x900 ){
		net_get_mem( net_lists.list1, p, n ) ;
		net_lists.list1 += n ;
	}
}

/* the second list's pages and size */
void net_recv_6835( void )
{
	Uint8 *p ;

	p = net_get_w( &net_lists.pages2, net_cmd_buf ) ;
	p = net_get_l( &net_lists.total2, p ) ;
}

/* a page of the second list */
void net_recv_6836( void )
{
	Uint8 *p ;
	Uint16 n ;
	Uint16 page ;

	p = net_get_w( &page, net_cmd_buf ) ;
	p = net_get_w( &n, p ) ;
	net_lists.size2 += n ;
	if( net_lists.size2 <= 0x300 ){
		net_get_mem( net_lists.list2, p, n ) ;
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

void net_send_7003( void )
{
	net_pkt_init( &net_pkt, NC_TOUR_STATE ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_7005( void )
{
	net_pkt_init( &net_pkt, NC_TOUR_TOP ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_7014( void )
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

void net_send_7006( void )
{
	net_pkt_init( &net_pkt, NC_ENTRY_STATE ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_7007( void )
{
	net_pkt_init( &net_pkt, NC_ENTRY_CNT ) ;
	net_pkt_kind( &net_pkt, 1 ) ;
	net_pkt_len( &net_pkt ) ;
	net_pkt_send( &net_pkt ) ;
}

void net_send_7008( Uint8 no )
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
		p = net_get_str( net_entry_list[net_entry_got].id, p ) ;
		p = net_get_str( net_entry_list[net_entry_got].handle, p ) ;
	}
}

/* the draw: each block's players, and those who went on to the second and third rounds */
void net_recv_700a( void )
{
	int i, j, k ;
	Uint8 cnt, lo, hi, round, no ;

	memset( net_draw_round_2, 0, sizeof( net_draw_round_2 ) ) ;
	memset( net_draw_round_3, 0, sizeof( net_draw_round_3 ) ) ;
	net_get_mem( &net_draw_buf, &net_cmd_buf[2], sizeof( net_draw_buf ) ) ;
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
	p = net_get_str( net_lobby_mes, p ) ;
}

void net_recv_700d( void )
{
	net_get_str( net_tour_text, net_cmd_buf ) ;
}

void net_recv_700e( void )
{
	net_get_str( net_entry_text, net_cmd_buf ) ;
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
		p = net_get_str( e->id, p ) ;
		p = net_get_str( e->handle, p ) ;
	}
}

void net_recv_7010( void )
{
	Uint16 w ;

	net_get_w( &w, net_cmd_buf ) ;
	if( w ){
		net_sec_left = w ;
		net_sec_frames = 60 ;
	}
}

void net_recv_7011( void )
{
	net_get_w( &net_gallery_no, net_cmd_buf ) ;
}

void net_recv_7013( Sint32 no )
{
	Uint8 *p ;
	Uint8 c ;

	p = net_get_b( &c, net_cmd_buf ) ;
	if( net_entry_page * 8 < c && c < net_entry_page * 8 + 9 ){
		net_entry_list[( c - 1 ) & 7].place = c ;
		p = net_get_str( net_entry_list[( c - 1 ) & 7].id, p ) ;
		p = net_get_str( net_entry_list[( c - 1 ) & 7].handle, p ) ;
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
void net_text_lines( void )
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
void net_text_lines_disp( void )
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
void net_text_put( Float x, Float y, Float z, char *str )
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
		net_text_lines() ;
		net_text_lines_disp() ;
		if( net_text_end ) break ;
	}
	font_zoom_set( 1.0f, 1.0f ) ;
}

/* the server's text made into page no: each letter after its colour */
void net_text_page_make( int no )
{
	NET_LINE *line ;
	char *dst ;
	int i, j ;

	net_text_col = 8 ;
	net_text_size = 5 ;
	net_text_p = &net_buf->text[0] ;
	net_text_end = 0 ;
	net_text_lines() ;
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
void save_data_set( void )
{
	net_other_set( net_riv_data ) ;
	net_rule_set( net_rules ) ;
}

/* the home game's work cleared */
void home_work_init( void )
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
	net_tex_load( 1 ) ;
	net_tex_init() ;
	if( flag ){
		net_list_step = 10 ;
		net_list_sec = 60 ;
		net_list_frames = 60 ;
	}
}
