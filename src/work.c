/* The game's global work: the board's settings or the home system's, the library's buffers, the
   system's, the screen's and the fighters' works, the work pool and its lists, the loader's queue
   and the replays. A file of data alone, laid out in work.h's order. */
#include "work.h"

#ifdef TARGET_DC
Uint8 peri_recv_buff[0xc020] ;
Uint8 peri_send_buff[0xc020] ;
Sint32 unk_8C29B8E0 ;
Sint32 exit_req ;
PDS_PERIPHERAL *port_peri[4] ;
Uint8 unk_8C29B8F8[8] ;
Uint8 adxt_work[0x458c4] ;
ADXT adxt ;
ADXF adxf ;
PORT_STATE port_state[4] ;
OPTION_WORK option_w ;
TRAINING_WORK training_work ;
PAUSE_WORK pause_work ;
Uint8 unk_8C2E12C0[0x3c] ;
Float adjust_x, adjust_y ;
EDIT_GROOVE edit_groove[2] ;
NET_REC card_rival_rec[50] ;
Uint8 unk_8C2E196C[0x3c0] ;
Uint8 unk_8C2E1D2C[0x3c0] ;
Sint8 card_dial_type ;
Sint8 card_outside_flag ;
char card_outside_no[16] ;
NET_RULE *net_rule_adrs ;
NET_RULE net_rule_w ;
NET_DATA *net_data_p ;
Uint16 member_col[6][16] ;
#else
NLA_SYSTEM_FLAG *sys_flag ;
NLA_CREDIT_CONF *credit_conf ;
NLA_CREDIT_INFO credit_info ;
int jamma_cnt ;
int jamma_err ;
int jamma_err_timer ;
Sint32 jamma_err_cnt1[8] ;
Sint32 jamma_err_cnt2[8] ;
int book_save ;
char credit_str1[32], credit_str2[32] ;
Uint32 coin_old ;
Uint32 service_old ;
Uint32 peri_bit ;
SYS_SET sys_set ;
BOOK_WORK book ;

Sint8 conf_country ;
Sint8 conf_stereo ;
Sint8 conf_demo_sound_half, conf_cont_enable, conf_difficulty, conf_damage_level ;
Sint8 conf_time_speed, conf_game_speed ;
Sint8 conf_vms_mode ;
Sint8 conf_event_flag, conf_no_challenge_flag ;
Sint8 conf_pass_lv ;
Sint8 conf_battle_type ;
Sint8 unk_0C1D4351 ;

SW_WORK sys_sw ;
SW_WORK board_sw ;
PDS_PERIPHERAL *pad_peri[2] ;
#endif
MATRIX matrix_stack[64] ;
Uint8 unk_0C1D5384[0x40] ;

Sint32 common_tex_work[54480] ;
Sint32 sprite_work[26720] ;
Sint32 palette_work[128] ;
#ifdef CVS2_REV2
Uint32 unk_8C3328F8 ;
#endif

SCENE_HEAD *stage_head, *effect_head ;
SCENE_HEAD *scene_head ;
SCENE_HEAD *common_head, *join_head, *cont_head, *fade_head ;
void *unk_0C224AA0, *unk_0C224AA4, *unk_0C224AA8 ;

VIB_WORK vib_w[2] ;
Sint32 task_wait ;
Sint32 vsync_count ;
Sint32 sys_trans_flag ;
Sint32 vsync_flag ;
Sint32 rom_dma_flag ;
SW_WORK sw_work[4] ;
SW_WORK sw_copy[4] ;
SYSTEM_WORK *Sys ;
SYSTEM_WORK sys_work ;

FOG_WORK fog_work ;
CAM_WORK cam_work[4] ;
SCR_WORK scr_work ;
Uint8 unk_0C2250F4[0x50] ;
Sint8 unk_0C225144, unk_0C225145 ;
Uint8 unk_0C225146[2] ;
Sint8 stage_no ;
Sint8 dbg_mode ;
Sint8 tex_req_no ;
Sint8 sprite_keep_flag ;
Sint32 back_color_no ;
Sint32 uv_keep_num ;
Float uv_keep[512] ;
COL_WORK col_work[16] ;
Uint16 col_send_buff[16 * 16] ;
#ifdef TARGET_DC
Uint8 unk_0C225E54[0x10] ;
#elif defined( TARGET_US )
Uint8 unk_0C225E54[0x4] ;
#else
Uint8 unk_0C225E54[0xc] ;
#endif

WORK_BUFF work_buff[WORK_MAX] ;
PLAYER_WORK *free_top ;
PLAYER_WORK *free_end ;
PLAYER_WORK *work_top[LIST_MAX] ;
PLAYER_WORK *work_end[LIST_MAX] ;
Sint16 work_cnt[LIST_MAX] ;
Sint16 free_cnt ;
Uint8 unk_0C23DA7E[2] ;
SHOT_BUFF shot_buff[SHOT_MAX] ;
PLAYER_WORK *shot_free_top ;
PLAYER_WORK *shot_free_end ;
PLAYER_WORK *shot_top[SHOT_LIST_MAX] ;
PLAYER_WORK *shot_end[SHOT_LIST_MAX] ;
Sint16 shot_cnt[SHOT_LIST_MAX] ;
Sint16 shot_free_cnt ;
Uint8 unk_0C240B14[0xc] ;

PLAYER_WORK pl_work[2] ;
PL_ADRS pl_adrs_w[2] ;
PLAYER_WORK *disp_prio_w[PRIO_MAX][128] ;
Sint8 disp_prio_cnt[PRIO_MAX] ;
Float prio_z[PRIO_MAX] ;

Uint8 char_buff[0x2000] ;
CHAR_CACHE char_cache[0x4000] ;
CHAR_DATA char_data[2] ;
Sint32 char_tex_top ;
AFTER_IMG afterimg_buf[2][24] ;
AFTER_IMG *afterimg_top[2][2] ;

LOAD_CTRL ld_ctrl ;
LOAD_REQ ld_req[32] ;
Sint8 unk_0C254BEC, unk_0C254BED, unk_0C254BEE ;
SEL_WORK sel_w ;
Sint8 com_team[2][15] ;
Sint8 com_groove[2][5] ;
Sint8 com_code_team[2][15] ;
Sint8 com_code_groove[2][5] ;
FADE_WORK fade_work ;
REPLAY_FILE replay_file ;
REPLAY_HEAD rp_file[10] ;
Uint16 col_edit_pal[PL_MAX][16] ;
Sint8 col_edit_name[PL_MAX][8] ;
RANK_DATA rank_data[8][11] ;
#ifdef TARGET_DC
char quick_msg[6][16] ;
Uint32 chr_open_bit[2] ;
Uint32 col_open_bit[2] ;
#else
Uint8 unk_0C259688[0x70] ;
#endif
#ifdef CVS2_REV2
Uint8 patch_buf[0x800] ;
Uint8 patch_data[0x200] ;
#endif
FONT_WORK *font_w ;
struct NET_CHAT *net_chat_p ;
Uint8 unk_0C259700[2] ;
Sint8 dbg_flag[56] ;
Uint8 unk_0C25973A[0x2a] ;
