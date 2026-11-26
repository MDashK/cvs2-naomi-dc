/* The options' memory card page (save, load, the auto save and leave), and the memory card's work
   that it and the other menus run: a card chosen, the file read or written and the messages shown;
   the auto save, and the card's works. */
#include "dc.h"
#include "scr.h"
#include "player.h"
#include "key.h"

extern char *strcpy( char *s1, const char *s2 ) ;
extern unsigned long strlen( const char *s ) ;
extern int sprintf( char *s, const char *format, ... ) ;
extern void *memset( void *s, int c, unsigned long n ) ;
extern int vms_check_unit( void ) ;	/* the cards in the eight places, a bit each */
extern int vms_port_sys_ck( int port ) ;
extern int vms_port_net_ck( int port ) ;
extern int vms_port_free_30( int port ) ;
extern int vms_check_sys_file( void ) ;	/* the cards with each file, a bit each */
extern int vms_check_net_file( void ) ;
extern int vms_check_upl_file( void ) ;
extern int vms_check_rd_file( void ) ;
extern int vms_check_free_12( void ) ;	/* the cards with room for each file, a bit each */
extern int vms_check_free_6( void ) ;
extern int vms_check_free_4( void ) ;
extern int vms_sys_load( int port ) ;
extern int vms_sys_load22( int port, int x ) ;
extern int vms_sys_load23( int port, int x ) ;
extern int vms_sys_load24( int port, int x ) ;
extern int vms_sys_load25( int port, int x ) ;
extern int vms_net_load( int port ) ;
extern int vms_sys_save( int port ) ;
extern int vms_sys_save22( int port, int x ) ;
extern int vms_sys_save24( int port, int x ) ;
extern int vms_net_save( int port ) ;
extern int vms_upl_save( int port ) ;
extern char *strcat( char *s1, const char *s2 ) ;
extern int decide_ck( void ) ;
extern int cancel_ck( void ) ;
extern void win_box_disp( NLVERTEX01 *vt ) ;

static void memory_card00_sub( void ) ;
static void op_bgm_check( void ) ;
static void card_none( void ) ;
static void card_rd_ck( int no, int bits ) ;
static int card_auto_ck( void ) ;
static void card_load( void ) ;
static void card_net_load( int no ) ;
static void card_save( void ) ;
static void card_sys_save( int no ) ;
static void card_free_ck( int no ) ;
static void card_over_ask( int no ) ;
static void card_sys_save_go( int no ) ;
static void card_edit_save( int no ) ;
static void card_edit_load( int no ) ;
static void card_edit_save_go( int no ) ;
static void card_edit2_save( int no ) ;
static void card_edit2_load( int no ) ;
static void card_edit2_save_go( int no ) ;
static void card_rd_save( int no ) ;
static void card_net_save( int no, int flag ) ;
static void card_net_free_ck( int no, Sint8 flag ) ;
static void card_net_save_go( int no, Sint8 flag ) ;
static void card_unit_get( void ) ;
static void card_obj_disp_ck( PLAYER_WORK *w ) ;
static void card_port_move( Sint16 add ) ;
static int card_slot_ck( void ) ;
static int card_unit_ck( int no ) ;
static int card_slot_find( void ) ;
static void card_msg_disp( void ) ;
static int card_auto_save( int no, Sint8 flag ) ;
static void card_net_new( void ) ;
static void card_obj_main( PLAYER_WORK *w ) ;
static void card_obj_0( PLAYER_WORK *w ) ;
static int card_obj_col( PLAYER_WORK *w ) ;
static void card_obj_1( PLAYER_WORK *w ) ;
static void card_obj_2( PLAYER_WORK *w ) ;
static void card_obj_3( PLAYER_WORK *w ) ;
static void card_obj_4_col( PLAYER_WORK *w ) ;
static void card_obj_4( PLAYER_WORK *w ) ;
static void card_obj_5( PLAYER_WORK *w ) ;
static void mc_card_move_0006( PLAYER_WORK *w ) ;
static void card_obj_7( PLAYER_WORK *w ) ;
static void mc_card_set00( void ) ;
static void mc_card_set01( Sint8 load ) ;
static void card_yes_no_set( void ) ;
static int card_sv_secret( void ) ;
static int card_sv_0( void ) ;
static int card_sv_1( void ) ;
static int card_sv_2( void ) ;
static int card_sv_3( void ) ;
static int card_sv_4( void ) ;
static int card_sv_5( void ) ;
static int card_sv_6( void ) ;
static int card_sv_7( void ) ;
static int card_sv_8( void ) ;
static int card_sv_9( void ) ;
static int card_sv_10( void ) ;
static int card_sv_11( void ) ;
static Float card_str_w( char *str ) ;
static void auto_mes_disp( Uint8 no ) ;
static void card_sv_box( void ) ;

/* a work of the card's screens: its routine, its model, its row and which of a row's choices or
   its place */
typedef struct CARD_OBJ_DATA {
	Sint8	model ;
	Sint8	kind ;
	Sint8	row ;
	Uint8	no ;
} CARD_OBJ_DATA ;

/* each socket's and port's card, as vms numbers them */
Sint8 card_unit_tbl[8] = { 0, 2, 4, 6, 1, 3, 5, 7 } ;

/* the port of each card */
static Sint8 card_port_tbl[8] = { 0, 0, 1, 1, 2, 2, 3, 3 } ;

/* the card's messages, two lines each */
char *card_mes[84] = {
	"　", "　",
	"メモリーカードを選択してください", "　",
	"メモリーカードがささっていません", "　",
	"ロードするメモリーカードを選んでください", " 　　年　　月　　日　　     ",
	"ロードしますか？", "　",
	"ロード中です・・・電源を切ったり", "メモリーカードを抜いたりしないでください",
	"ロードしました", "　",
	"セーブしますか？", "　",
	"セーブ中です・・・電源を切ったり", "メモリーカードを抜いたりしないでください",
	"セーブしました", "　",
	"メモリーカードがささっていません", "　",
	"正しくロードできませんでした", "　",
	"正しくロードできませんでした", "オートセーブを解除します",
	"正しくセーブできませんでした", "　",
	"正しくセーブできませんでした", "オートセーブを解除します",
	"システムファイルがありません", "　",
	"セーブするメモリーカードを選んでください", " 　　年　　月　　日　　     ",
	"空きブロックが不足しています", "　",
	"セーブを行うには　　ブロックの", "空きがあるメモリーカードが必要です",
	"すでにファイルが存在します。上書きしますか？", "　",
	"　リプレイファイルがありません", "　",
	"システムファイルがありません", "　",
	"セーブするメモリーカードを選んでください", "　　年  　月  　日",
	"通信ゲームファイルがありません", "　",
	"　作成を行うには　　ブロックの", "空きがあるメモリーカードが必要です",
	"正しく作成できませんでした", "　",
	"作成しました", "　",
	"作成しますか？", "　",
	"　作成中です・・・電源を切ったり", "メモリーカードを抜いたりしないでください",
	"コンバートを行うには", "メモリーカードが必要です",
	"ＣＡＰＣＯＭ　ＶＳ．ＳＮＫの", "ファイルがありません",
	"ロードするＣＡＰＣＯＭ　ＶＳ．ＳＮＫの", "ファイルが必要です",
	"グルーヴエディットファイルがありません　", "　",
	"　", "シークレットファクターをダウンロードします",
	"コピーするメモリーカードを選んでください", " 　　年　　月　　日　　     ",
	"コピーしますか？", "　",
	"コピーを行うには　　ブロックの", "空きがあるメモリーカードが必要です",
	"コピーしました", "　",
	"ダウンロードファイルがありません", "　",
	"システムファイルがありません", "正しくセーブできませんでした",
	"ロードしました。以後、このメモリーカードに", "オートセーブされます。抜き差しをしないでください。",
	"作成しました。以後、このメモリーカードに", "オートセーブされます。抜き差しをしないでください。",
} ;

static char **card_msg_tbl[42] = {
	&card_mes[0], &card_mes[2], &card_mes[4], &card_mes[6], &card_mes[8], &card_mes[10],
	&card_mes[12], &card_mes[14], &card_mes[16], &card_mes[18], &card_mes[20], &card_mes[22],
	&card_mes[24], &card_mes[26], &card_mes[28], &card_mes[30], &card_mes[32], &card_mes[34],
	&card_mes[36], &card_mes[38], &card_mes[40], &card_mes[42], &card_mes[44], &card_mes[46],
	&card_mes[48], &card_mes[50], &card_mes[52], &card_mes[54], &card_mes[56], &card_mes[58],
	&card_mes[60], &card_mes[62], &card_mes[64], &card_mes[66], &card_mes[68], &card_mes[70],
	&card_mes[72], &card_mes[74], &card_mes[76], &card_mes[78], &card_mes[80], &card_mes[82],
} ;

/* the auto save's messages and the secrets', a line or more each */
char *card_info_mes[34] = {
	"ポート　　　のメモリーカードを使用します", "オートセーブ中です…電源を切ったり",
	"メモリーカードを抜いたりしないでください", "すでにファイルが存在します",
	"上書きしますか？", "空きブロックが不足しています",
	"セーブ行うには    ブロックの", "空きがあるメモリーカードが必要です",
	"正しくセーブできませんでした", "オートセーブを解除します",
	"オートセーブできませんでした", "オートセーブを解除します",
	"セーブしました", "ポート　　　のメモリーカードが抜かれています",
	"オートセーブを解除します", "　　　　　　　  が追加されました",
	" ", "ゲームシステムを自由に組替えて",
	"　　　　 を作ろう！", "プレイヤーキャラクターに",
	"　　　　　　　 が追加されました", " ",
	"　　　　　　　　　　  が追加されました", " ",
	"アーケードモードを選択するときに", "　　　　　　　　  を押しながら",
	"決定ボタンを押せば ＯＫ！！", " ",
	"　　　　　　　　　　　  が追加されました", " ",
	"体力ゲージなど特殊な設定が変更できるぞ！", "　　　　　　　　　　　　　　　 での",
	"エディットポイントが無制限 になりました", " ",
} ;

char **card_info_tbl[13] = {
	&card_info_mes[0], &card_info_mes[1], &card_info_mes[3], &card_info_mes[5], &card_info_mes[8], &card_info_mes[10],
	&card_info_mes[12], &card_info_mes[13], &card_info_mes[15], &card_info_mes[19], &card_info_mes[22], &card_info_mes[27],
	&card_info_mes[31],
} ;

Sint8 card_info_lines[13] = { 1, 2, 2, 3, 2, 2, 1, 2, 4, 3, 5, 4, 3 } ;

Sint8 card_auto ;	/* the auto save, as the page edits it */
Sint8 card_msg_no ;	/* the message shown */
Sint8 card_disp_flag ;	/* set while the message is shown */
Sint8 card_yes_no ;	/* the yes and no cursor, -1 while there is no question */
Sint8 card_sel_end ;	/* set once the card is chosen or the choice left */
Sint8 card_bgm_old ;	/* the music setting as the page opened */
Sint32 card_unit ;	/* the cards in the eight places, a bit each; -1 while not known */
CARD_WORK card_w ;
VMS_DATE card_date ;
static Sint8 card_secret_no ;	/* the secret told */
static Sint32 unk_8C265950[3] ;	/* unused */

/* the page: Sys->timer2 the row, 0 save, 1 load, 2 the auto save and 3 leave */
void memorycard_option_move( void )
{
	Uint16 sw ;

	switch( Sys->routine_3 ){
	case 0:
		Sys->routine_3 ++ ;
		cs_option_init_sub() ;
		scene_file_set( SCENE_OPT_CARD ) ;
		scene_file_set( SCENE_COMMON ) ;
		Sys->timer2 &= 3 ;
		break ;
	case 1:
		if( LoadBusyCheck() ) break ;
		else {
			Sys->routine_3 ++ ;
			card_auto = option_w.auto_save ;
			card_bgm_old = option_w.bgm_flag ;
			card_disp_flag = 0 ;
			Sys->timer3 = 0 ;
			option_set_common() ;
			mc_card_set00() ;
			Sys->timer0 = 20 ;
			fade_set( -1, Sys->timer0, 0 ) ;
			break ;
		}
	case 2:
		Sys->timer0 -- ;
		if( Sys->timer0 > 0 ) break ;
		Sys->routine_3 ++ ;
		Sys->timer0 = 0 ;
		break ;
	case 3:
		if( menu_decide() ){
			switch( Sys->timer2 ){
			case 0:
			case 1:
				menu_se_decide( 0 ) ;
				Sys->routine_3 = 4 ;
				memory_card_move_init() ;
				return ;
				break ;
			case 3:
				menu_se_decide( 0 ) ;
				Sys->routine_3 = 7 ;
				return ;
				break ;
			}
		}
		if( !Sys->timer0 ){
			if( menu_cancel() ){
				if( Sys->timer2 != 3 ){
					Sys->timer0 = 8 ;
					menu_se_cancel( 0 ) ;
					Sys->timer2 = 3 ;
					break ;
				}
			}
			sw = menu_sw() ;
			if( sw & ( KEY_UP | KEY_DOWN ) ){
				Sys->timer0 = 8 ;
				menu_se_cursor( 0 ) ;
				if( sw & KEY_UP ) Sys->timer2 -- ;
				if( sw & KEY_DOWN ) Sys->timer2 ++ ;
				Sys->timer2 = ( Sys->timer2 + 4 ) % 4 ;
			}else if( sw & ( KEY_LEFT | KEY_RIGHT ) ){
				if( Sys->timer2 == 2 ){
					menu_se_chg( 0 ) ;
					if( sw & KEY_LEFT ) card_auto -- ;
					if( sw & KEY_RIGHT ) card_auto ++ ;
					card_auto &= 1 ;
					option_w.auto_save = card_auto ;
				}
			}
		}else Sys->timer0 -- ;
		break ;
	case 4:
		Sys->routine_3 ++ ;
		Sys->timer0 = 21 ;
		fade_set( -1, 20, 1 ) ;
		break ;
	case 5:
		Sys->timer0 -- ;
		if( Sys->timer0 == 10 ) Sys->timer3 = 1 ;
		if( Sys->timer0 > 0 ) break ;
		Sys->routine_3 ++ ;
	case 6:
		if( Sys->timer2 == 0 ? !memory_card_move( CARD_SYS | CARD_SAVE ) : !memory_card_move( CARD_SYS | CARD_LOAD ) ) break ;
		Sys->routine_3 = 0 ;
		opt_old_set() ;
		op_bgm_check() ;
		break ;
	case 7:
		Sys->routine_3 ++ ;
		Sys->timer0 = 21 ;
		option_w.auto_save = card_auto ;
		fade_set( -1, 20, 1 ) ;
		break ;
	case 8:
		Sys->timer0 -- ;
		if( Sys->timer0 > 0 ) break ;
		opt_return() ;
		break ;
	}
}

/* the scene emptied for the card's screen */
static void memory_card00_sub( void )
{
	Palette_Init() ;
	Texture_Init() ;
	Work_init_all() ;
	load_init() ;
	cam_init( 3 ) ;
	back_color_set( 0 ) ;
	fog_init( 0 ) ;
	light_set( 0 ) ;
	scene_file_set( SCENE_CARD ) ;
	scene_file_set( SCENE_COMMON ) ;
	nfInit( 0 ) ;
	Sys->timer3 = 0 ;
}

/* the music started or stopped when a load changed its setting */
static void op_bgm_check( void )
{
	if( card_bgm_old != option_w.bgm_flag ){
		if( option_w.bgm_flag ) bgm_load( BGM_MENU ) ;
		else sdStreamStopN() ;
	}
}

/* the card's work, run each frame from memory_card_move_init until it returns 1: mode's high four bits the
   file (CARD_SYS to CARD_UPLOAD; no menu asks for 0x30 or 0x50), its low four the step (CARD_LOAD,
   CARD_SAVE or CARD_SAVE2) */
int memory_card_move( Sint8 mode )
{
	int ret ;
	int unit ;
	Uint16 sw ;

	ret = 0 ;
	card_unit_get() ;
	unit = card_unit ;
	switch( Sys->timer4 ){
	case 0:
		Sys->timer4 ++ ;
		card_auto = option_w.auto_save ;
		memory_card00_sub() ;
		card_disp_flag = 0 ;
		if( option_w.auto_save ){
			if( Sys->vms_drive & 1 ) card_w.slot = 1 ;
			else card_w.slot = 0 ;
			card_w.port = card_port_tbl[Sys->vms_drive] ;
		}else{
			card_w.slot = card_w.port = 0 ;
		}
		card_w.mode = mode ;
		card_w.result = -1 ;
		card_slot_find() ;
		Sys->timer3 = 0 ;
		if( card_w.mode & CARD_STEP ) mc_card_set01( 0 ) ;
		else mc_card_set01( 1 ) ;
		Sys->timer5 = 30 ;
		fade_set( -1, 30, 0 ) ;
		break ;
	case 1:
		if( -- Sys->timer5 ) break ;
		Sys->timer4 ++ ;
		card_sel_end = 0 ;
	case 2:
		card_disp_flag = 1 ;
		Sys->timer4 ++ ;
	case 3:
		if( card_unit == -1 ) break ;
		if( card_unit == 0 ){
			card_none() ;
			break ;
		}
		switch( card_w.mode & CARD_STEP ){
		case 0:
			card_msg_no = 3 ;
			break ;
		case 1:
		case 2:
			card_msg_no = 16 ;
			break ;
		}
		if( menu_cancel_se() ){
			Sys->timer4 = 9 ;
			card_sel_end = 1 ;
			break ;
		}
		if( !Sys->timer6 ){
			sw = menu_sw() ;
			if( ( card_unit & 0xaa ) && ( card_unit & 0x55 ) ){
				if( sw & ( KEY_UP | KEY_DOWN ) ){
					Sys->timer6 = 8 ;
					menu_se_cursor( 0 ) ;
					if( sw & KEY_UP ) card_w.slot -- ;
					if( sw & KEY_DOWN ) card_w.slot ++ ;
					card_w.slot &= 1 ;
				}
			}else if( card_unit & 0x55 ) card_w.slot = 0 ;
			else card_w.slot = 1 ;
			if( sw & ( KEY_LEFT | KEY_RIGHT ) ){
				Sys->timer6 = 8 ;
				if( sw & KEY_LEFT ) card_port_move( -1 ) ;
				if( sw & KEY_RIGHT ) card_port_move( 1 ) ;
			}
			if( menu_decide_se() ){
				switch( card_w.mode & CARD_FILE ){
				case CARD_SYS:
				case CARD_COL:
					Sys->timer4 = 4 ;
					Sys->timer6 = 0 ;
					card_yes_no = 1 ;
					card_yes_no_set() ;
					break ;
				case CARD_GROOVE:
					if( card_w.mode & CARD_STEP ){
						Sys->timer4 = 5 ;
						Sys->timer7 = 0 ;
					}else{
						Sys->timer4 = 4 ;
						Sys->timer6 = 0 ;
						card_yes_no = 1 ;
						card_yes_no_set() ;
					}
					break ;
				default:
					Sys->timer4 = 5 ;
					Sys->timer7 = 0 ;
					break ;
				}
			}
		}else Sys->timer6 -- ;
		if( !card_slot_find() ) Sys->timer6 = 0 ;
		vms_date_get( card_unit_tbl[card_w.slot * 4 + card_w.port], &card_date ) ;
		break ;
	case 4:
		if( unit == -1 ) break ;
		if( card_unit == 0 || !card_slot_ck() ){
			card_none() ;
			card_yes_no = -1 ;
			break ;
		}
		switch( card_w.mode & CARD_STEP ){
		case 0:
			card_msg_no = 4 ;
			break ;
		case 1:
		case 2:
			if( ( card_w.mode & CARD_FILE ) == CARD_NET ) card_msg_no = 27 ;
			else card_msg_no = 7 ;
			break ;
		}
		if( !Sys->timer6 ){
			sw = menu_sw() ;
			if( sw & ( KEY_LEFT | KEY_RIGHT ) ){
				Sys->timer6 = 8 ;
				menu_se_chg( 0 ) ;
				if( sw & KEY_LEFT ) card_yes_no -- ;
				if( sw & KEY_RIGHT ) card_yes_no ++ ;
				card_yes_no &= 1 ;
			}else if( menu_decide_se() ){
				if( card_yes_no ) Sys->timer4 = 3 ;
				else{
					Sys->timer4 = 5 ;
					Sys->timer7 = 0 ;
				}
				card_yes_no = -1 ;
			}else if( menu_cancel_se() ){
				Sys->timer4 = 3 ;
				card_yes_no = -1 ;
				card_sel_end = 0 ;
			}
		}else Sys->timer6 -- ;
		break ;
	case 5:
		card_msg_no = 0 ;
		if( ( card_w.mode & CARD_STEP ) == CARD_LOAD ) card_load() ;
		else card_save() ;
		break ;
	case 6:
		if( unit == -1 ) break ;
		if( card_msg_no == 2 ){
			if( unit ){
				Sys->timer4 = 3 ;
				card_sel_end = 0 ;
				card_w.result = -1 ;
				break ;
			}
			if( menu_decide_se() || menu_cancel_se() ){
				switch( card_w.mode & CARD_STEP ){
				case 0:
					Sys->timer4 = 9 ;
					Sys->timer6 = 0 ;
					card_sel_end = 1 ;
					break ;
				case 1:
				case 2:
					Sys->timer4 = 7 ;
					if( ( card_w.mode & CARD_FILE ) == CARD_NET ) card_msg_no = 24 ;
					else card_msg_no = 18 ;
					break ;
				}
			}
		}else if( menu_decide_se() || menu_cancel_se() ){
			if( card_msg_no == 17 ){
				if( ( card_w.mode & CARD_FILE ) == CARD_NET ) card_msg_no = 24 ;
				else card_msg_no = 18 ;
			}else{
				Sys->timer4 = 3 ;
				Sys->timer6 = 0 ;
				card_sel_end = 0 ;
			}
		}
		break ;
	case 7:
		if( unit == -1 ) break ;
		if( unit ){
			Sys->timer4 = 3 ;
			card_sel_end = 0 ;
			card_w.result = -1 ;
			break ;
		}
		if( menu_decide_se() || menu_cancel_se() ){
			Sys->timer4 = 9 ;
			Sys->timer6 = 0 ;
			card_sel_end = 1 ;
		}
		break ;
	case 8:
		switch( card_w.mode & CARD_STEP ){
		case 0:
			if( ( card_w.mode & CARD_FILE ) == CARD_NET ){
				if( card_msg_no == 28 || card_msg_no == 41 ) card_msg_no = 41 ;
				else card_msg_no = 40 ;
			}else card_msg_no = 6 ;
			break ;
		case 1:
		case 2:
			switch( card_w.mode & CARD_FILE ){
			case CARD_NET:
			case CARD_UPLOAD:
				card_msg_no = 26 ;
				break ;
			default:
				card_msg_no = 9 ;
				break ;
			}
			break ;
		}
		if( menu_decide_se() ) Sys->timer4 = 9 ;
		else if( menu_cancel_se() ) Sys->timer4 = 9 ;
		vms_date_get( card_unit_tbl[card_w.slot * 4 + card_w.port], &card_date ) ;
		break ;
	case 9:
		Sys->timer4 ++ ;
		Sys->timer5 = 60 ;
	case 10:
		card_disp_flag = 0 ;
		if( Sys->timer5 == 31 ) fade_set( -1, 30, 1 ) ;
		if( -- Sys->timer5 ) break ;
		ret = 1 ;
		card_yes_no = -1 ;
		Sys->timer5 = 0 ;
		Sys->timer6 = 0 ;
		Sys->timer4 = 0 ;
		Sys->timer7 = 0 ;
		break ;
	}
	card_msg_disp() ;
	return ret ;
}

/* no card: the message, and the work's result */
static void card_none( void )
{
	card_msg_no = 2 ;
	Sys->timer4 = 6 ;
	card_w.result = -2 ;
}

/* a card checked for replays: bits the cards with them */
static void card_rd_ck( int no, int bits )
{
	if( bits & ( 1 << no ) ){
		Sys->timer4 = 9 ;
		card_w.result = 1 ;
	}else{
		Sys->timer4 = 6 ;
		switch( card_w.mode & CARD_FILE ){
		case CARD_REPLAY:
			card_msg_no = 20 ;
			break ;
		default:
			card_msg_no = 15 ;
			break ;
		}
	}
}

/* 1, with the auto save turned off, when the card that failed is the auto save's */
static int card_auto_ck( void )
{
	int ret ;
	Sint16 n ;

	if( Sys->home_mode == HOME_NETWORK ) return 0 ;
	ret = 0 ;
	if( option_w.auto_save ){
		if( Sys->vms_drive & 1 ) n = card_w.port + 4 ;
		else n = card_w.port ;
		if( Sys->vms_drive == card_unit_tbl[n] ){
			ret = 1 ;
			card_auto = 0 ;
			option_w.auto_save = 0 ;
		}
	}
	return ret ;
}

/* the file read */
static void card_load( void )
{
	int no ;
	int rc ;

	no = card_unit_tbl[card_w.slot * 4 + card_w.port] ;
	switch( card_w.mode & CARD_FILE ){
	case CARD_SYS:
	case CARD_UPLOAD:
		card_msg_no = 5 ;
		if( ( rc = vms_sys_load( no ) ) == -1 ) break ;
		else if( rc == 0 ){
			Sys->timer4 = 8 ;
			card_w.result = 1 ;
			sys_conf_set() ;
			break ;
		}
		Sys->timer4 = 6 ;
		if( rc == BU_ERR_NOT_FOUND ){
			switch( card_w.mode & CARD_FILE ){
			case CARD_SYS:
				card_msg_no = 15 ;
				break ;
			case CARD_UPLOAD:
				card_msg_no = 38 ;
				break ;
			}
		}else if( card_auto_ck() ) card_msg_no = 12 ;
		else card_msg_no = 11 ;
		break ;
	case CARD_REPLAY:
		card_rd_ck( no, vms_check_rd_file() ) ;
		break ;
	case CARD_COL:
	case 0x30:
		card_msg_no = 5 ;
		if( ( rc = vms_sys_load22( no, edit_no ) ) == -1 ) break ;
		else if( rc == 0 ){
			Sys->timer4 = 8 ;
			card_w.result = 1 ;
			break ;
		}
		Sys->timer4 = 6 ;
		if( rc == BU_ERR_NOT_FOUND ) card_msg_no = 21 ;
		else if( card_auto_ck() ) card_msg_no = 12 ;
		else card_msg_no = 11 ;
		break ;
	case CARD_NET:
		card_net_load( no ) ;
		break ;
	case CARD_GROOVE:
		card_msg_no = 5 ;
		if( ( rc = vms_sys_load24( no, edit_no ) ) == -1 ) break ;
		if( rc == 0 ){
			card_w.result = 1 ;
			Sys->timer4 = 8 ;
			card_w.result = 1 ;
			break ;
		}
		Sys->timer4 = 6 ;
		if( rc == BU_ERR_NOT_FOUND ) card_msg_no = 32 ;
		else if( card_auto_ck() ) card_msg_no = 12 ;
		else card_msg_no = 11 ;
		break ;
	}
}

/* the network file read, in Sys->timer7's steps; missing, it is made after a question */
static void card_net_load( int no )
{
	int free ;
	int rc ;
	Uint16 sw ;

	switch( Sys->timer7 ){
	case 0:
		free = vms_port_net_ck( no ) ;
		if( card_unit_ck( no ) ){
			if( free > 0 ){
				Sys->timer7 ++ ;
			}else{
				Sys->timer7 = 2 ;
				card_msg_no = 23 ;
				Sys->timer6 = 90 ;
			}
		}else{
			Sys->timer4 = 6 ;
			card_msg_no = 2 ;
		}
		break ;
	case 1:
		card_msg_no = 5 ;
		rc = vms_net_load( no ) ;
		if( rc == -1 ) break ;
		if( rc == 0 ){
			card_w.result = 1 ;
			Sys->timer4 = 8 ;
		}else if( rc == BU_ERR_NOT_FOUND ){
			Sys->timer7 ++ ;
			card_msg_no = 23 ;
			Sys->timer6 = 90 ;
		}else{
			Sys->timer4 = 6 ;
			if( card_auto_ck() ) card_msg_no = 12 ;
			else card_msg_no = 11 ;
		}
		break ;
	case 2:
		card_msg_no = 23 ;
		Sys->timer6 -- ;
		if( Sys->timer6 > 0 ) break ;
		if( card_unit == 0 || !card_unit_ck( no ) ){
			card_none() ;
			break ;
		}
		Sys->timer7 ++ ;
		Sys->timer6 = 0 ;
		card_yes_no = 1 ;
		card_yes_no_set() ;
		break ;
	case 3:
		card_msg_no = 27 ;
		if( card_unit == 0 || !card_unit_ck( no ) ){
			card_none() ;
			card_yes_no = -1 ;
			break ;
		}
		sw = menu_sw() ;
		if( sw & ( KEY_LEFT | KEY_RIGHT ) ){
			menu_se_chg( 0 ) ;
			if( sw & KEY_LEFT ) card_yes_no -- ;
			if( sw & KEY_RIGHT ) card_yes_no ++ ;
			card_yes_no &= 1 ;
		}else if( menu_decide_se() ){
			card_msg_no = 0 ;
			if( card_yes_no ){
				Sys->timer4 = 9 ;
				card_w.result = -1 ;
			}else Sys->timer7 ++ ;
			card_yes_no = -1 ;
		}else if( menu_cancel_se() ){
			card_yes_no = -1 ;
			card_msg_no = 0 ;
			Sys->timer4 = 9 ;
			card_w.result = -1 ;
		}
		break ;
	case 4:
		card_net_free_ck( no, 0 ) ;
		break ;
	case 5:
		Sys->timer7 = 6 ;
		card_yes_no = -1 ;
	case 6:
		card_net_save_go( no, 0 ) ;
		break ;
	}
}

/* the file written */
static void card_save( void )
{
	int no ;

	no = card_unit_tbl[card_w.slot * 4 + card_w.port] ;
	switch( card_w.mode & CARD_FILE ){
	case CARD_SYS:
	case 0x30:
		card_sys_save( no ) ;
		break ;
	case CARD_REPLAY:
		card_rd_save( no ) ;
		break ;
	case CARD_COL:
		card_edit_save( no ) ;
		break ;
	case CARD_NET:
		card_net_save( no, 0 ) ;
		break ;
	case CARD_GROOVE:
		card_edit2_save( no ) ;
		break ;
	case CARD_UPLOAD:
		card_net_save( no, 1 ) ;
		break ;
	}
}

/* the system file written, in Sys->timer7's steps */
static void card_sys_save( int no )
{
	static void ( *card_sys_save_jmp[] )( int no ) = {
		card_free_ck, card_over_ask, card_sys_save_go,
	} ;

	card_sys_save_jmp[Sys->timer7]( no ) ;
}

/* the card checked for room and for the file: the question when the file is there */
static void card_free_ck( int no )
{
	int rc ;

	card_unit_get() ;
	if( card_unit == -1 ) return ;
	rc = vms_check_free_12() ;
	if( card_unit_ck( no ) ){
		if( rc & ( 1 << no ) ){
			option_w.auto_save = card_auto ;
			Sys->timer6 = 0 ;
			rc = vms_check_sys_file() ;
			if( !( rc & ( 1 << no ) ) ){
				Sys->timer7 = 2 ;
				card_w.result = -1 ;
			}else{
				Sys->timer7 ++ ;
				card_yes_no = 1 ;
				card_yes_no_set() ;
			}
		}else{
			rc = vms_check_sys_file() ;
			if( rc & ( 1 << no ) ){
				Sys->timer7 ++ ;
				card_yes_no = 1 ;
				card_yes_no_set() ;
			}else{
				Sys->timer4 = 6 ;
				card_msg_no = 17 ;
			}
		}
	}else{
		Sys->timer4 = 6 ;
		card_msg_no = 2 ;
	}
}

/* the file there written over after a yes */
static void card_over_ask( int no )
{
	Uint16 sw ;

	card_unit_get() ;
	if( card_unit == -1 ) return ;
	if( !card_unit_ck( no ) ){
		card_none() ;
		card_yes_no = -1 ;
		return ;
	}
	card_msg_no = 19 ;
	if( !Sys->timer6 ){
		sw = menu_sw() ;
		if( sw & ( KEY_LEFT | KEY_RIGHT ) ){
			Sys->timer6 = 8 ;
			menu_se_chg( 0 ) ;
			if( sw & KEY_LEFT ) card_yes_no -- ;
			if( sw & KEY_RIGHT ) card_yes_no ++ ;
			card_yes_no &= 1 ;
		}else if( menu_decide_se() ){
			if( card_yes_no ) Sys->timer4 = 3 ;
			else{
				Sys->timer7 ++ ;
				card_w.result = 2 ;
			}
			card_yes_no = -1 ;
		}else if( menu_cancel_se() ){
			Sys->timer4 = 3 ;
			card_yes_no = -1 ;
		}
	}else Sys->timer6 -- ;
}

static void card_sys_save_go( int no )
{
	int rc ;

	card_msg_no = 8 ;
	if( ( rc = vms_sys_save( no ) ) == -1 ) return ;
	if( rc == 0 ){
		Sys->timer4 = 8 ;
		if( card_w.result < 0 ) card_w.result = 1 ;
	} else {
		Sys->timer4 = 6 ;
		if( card_auto_ck() ) card_msg_no = 14 ;
		else card_msg_no = 13 ;
	}
}

/* an edit written into the system file: the file read first */
static void card_edit_save( int no )
{
	static void ( *card_edit_save_jmp[] )( int no ) = {
		card_free_ck, card_over_ask, card_edit_load, card_edit_save_go,
	} ;

	card_edit_save_jmp[Sys->timer7]( no ) ;
}

static void card_edit_load( int no )
{
	int rc ;

	card_msg_no = 8 ;
	if( ( rc = vms_sys_load23( no, edit_no ) ) == -1 ) return ;
	if( rc == 0 ) Sys->timer7 ++ ;
	else {
		Sys->timer4 = 6 ;
		if( rc == BU_ERR_NOT_FOUND ) card_msg_no = 39 ;
		else if( card_auto_ck() ) card_msg_no = 14 ;
		else card_msg_no = 13 ;
	}
}

static void card_edit_save_go( int no )
{
	int rc ;

	card_msg_no = 8 ;
	if( ( rc = vms_sys_save22( no, edit_no ) ) == -1 ) return ;
	if( rc == 0 ){
		Sys->timer4 = 8 ;
		if( card_w.result < 0 ) card_w.result = 1 ;
	} else {
		Sys->timer4 = 6 ;
		if( card_auto_ck() ) card_msg_no = 14 ;
		else card_msg_no = 13 ;
	}
}

/* the other edit written */
static void card_edit2_save( int no )
{
	static void ( *card_edit2_save_jmp[] )( int no ) = {
		card_free_ck, card_over_ask, card_edit2_load, card_edit2_save_go,
	} ;

	card_edit2_save_jmp[Sys->timer7]( no ) ;
}

static void card_edit2_load( int no )
{
	int rc ;

	card_msg_no = 8 ;
	if( ( rc = vms_sys_load25( no, edit_no ) ) == -1 ) return ;
	if( rc == 0 ) Sys->timer7 ++ ;
	else {
		Sys->timer4 = 6 ;
		if( rc == BU_ERR_NOT_FOUND ) card_msg_no = 39 ;
		else if( card_auto_ck() ) card_msg_no = 14 ;
		else card_msg_no = 13 ;
	}
}

static void card_edit2_save_go( int no )
{
	int rc ;

	card_msg_no = 8 ;
	if( ( rc = vms_sys_save24( no, edit_no ) ) == -1 ) return ;
	if( rc == 0 ){
		Sys->timer4 = 8 ;
		if( card_w.result < 0 ) card_w.result = 1 ;
	} else {
		Sys->timer4 = 6 ;
		if( card_auto_ck() ) card_msg_no = 14 ;
		else card_msg_no = 13 ;
	}
}

/* a card checked for a replay's room (the replay mode writes it) */
static void card_rd_save( int no )
{
	int free ;
	int rc ;

	card_unit_get() ;
	if( card_unit == -1 ) return ;
	else {
		free = vms_port_free_30( card_unit_tbl[card_w.slot * 4 + card_w.port] ) ;
		if( !card_unit_ck( no ) ){
			Sys->timer4 = 6 ;
			card_msg_no = 2 ;
			return ;
		}
		if( free > 0 ){
			Sys->timer4 = 9 ;
			card_w.result = 1 ;
		} else {
			rc = vms_check_rd_file() ;
			if( rc & ( 1 << no ) ){
				Sys->timer4 = 9 ;
				card_w.result = 2 ;
			} else {
				Sys->timer4 = 6 ;
				card_msg_no = 17 ;
			}
		}
	}
}

/* the network file written, or with flag the upload file */
static void card_net_save( int no, int flag )
{
	static void ( *card_net_save_jmp[] )() = {
		card_net_free_ck, card_over_ask, card_net_save_go,
	} ;

	card_net_save_jmp[Sys->timer7]( no, flag ) ;
}

static void card_net_free_ck( int no, Sint8 flag )
{
	int rc ;

	card_unit_get() ;
	if( card_unit == -1 ) return ;
	if( flag ) rc = vms_check_free_4() ;
	else rc = vms_check_free_6() ;
	if( !card_unit_ck( no ) ){
		Sys->timer4 = 6 ;
		card_msg_no = 2 ;
	}else if( rc & ( 1 << no ) ){
		Sys->timer6 = 0 ;
		if( flag ) rc = vms_check_upl_file() ;
		else rc = vms_check_net_file() ;
		if( flag ){
			if( !( rc & ( 1 << no ) ) ){
				Sys->timer7 += 2 ;
				card_w.result = -1 ;
			}else{
				Sys->timer7 ++ ;
				card_yes_no = 1 ;
				card_yes_no_set() ;
			}
		}else{
			if( !( rc & ( 1 << no ) ) ) card_net_new() ;
			Sys->timer7 += 2 ;
			card_w.result = -1 ;
		}
	}else{
		if( flag ) rc = vms_check_upl_file() ;
		else rc = vms_check_net_file() ;
		if( rc & ( 1 << no ) ){
			Sys->timer7 ++ ;
			card_yes_no = 1 ;
			card_yes_no_set() ;
		}else{
			Sys->timer4 = 6 ;
			card_msg_no = 17 ;
		}
	}
}

static void card_net_save_go( int no, Sint8 flag )
{
	int rc ;

	card_msg_no = 28 ;
	if( flag ) rc = vms_upl_save( no ) ;
	else rc = vms_net_save( no ) ;
	if( rc == -1 ) return ;
	if( rc == 0 ){
		Sys->timer4 = 8 ;
		if( card_w.result < 0 ) card_w.result = 1 ;
	} else {
		Sys->timer4 = 6 ;
		card_msg_no = 25 ;
	}
}

/* the cards in the ports looked at again */
static void card_unit_get( void )
{
	card_unit = vms_check_unit() ;
}

/* a work shown while its card is in */
static void card_obj_disp_ck( PLAYER_WORK *w )
{
	if( card_unit & ( 1 << card_unit_tbl[MENU_WK( w )->sub] ) ) w->disp_flag = 1 ;
	else w->disp_flag = 0 ;
}

/* the port moved to the next one with a card in the socket chosen */
static void card_port_move( Sint16 add )
{
	Sint8 old ;
	Sint8 i ;

	old = card_w.port ;
	for( i = 0 ; i < 4 ; i ++ ){
		card_w.port += add ;
		card_w.port &= 3 ;
		if( card_slot_ck() ) break ;
	}
	if( card_w.port != old ) menu_se_chg( 0 ) ;
}

/* 1 when the card chosen is in */
static int card_slot_ck( void )
{
	Sint8 n ;

	n = card_w.slot * 4 + card_w.port ;
	if( card_unit & ( 1 << card_unit_tbl[n] ) ) return 1 ;
	return 0 ;
}

/* 1 when card no is in */
static int card_unit_ck( int no )
{
	if( card_unit & ( 1 << no ) ) return 1 ;
	return 0 ;
}

/* the first port with a card in the socket chosen, unless the card chosen is in; 0 with none */
static int card_slot_find( void )
{
	Sint8 i, n ;

	if( card_slot_ck() ) return 1 ;
	if( card_w.slot ){
		if( !( card_unit & 0xaa ) ) return 0 ;
	}else if( !( card_unit & 0x55 ) ) return 0 ;
	n = card_w.slot * 4 ;
	for( i = n ; i < n + 4 ; i ++ ){
		if( card_unit & ( 1 << card_unit_tbl[i] ) ){
			card_w.port = i - card_w.slot * 4 ;
			return 1 ;
		}
	}
	return 0 ;
}

/* the message's two lines, centred; with the card chosen's date, or the blocks a file needs */
static void card_msg_disp( void )
{
	char **mes ;
	char str[80] ;
	Float x ;
	int n ;

	if( !card_disp_flag ) return ;
	mes = card_msg_tbl[card_msg_no] ;
	strcpy( str, mes[0] ) ;
	switch( card_msg_no ){
	case 3:
	case 16:
	case 22:
	case 34:
		x = 320.0f - ( int )strlen( str ) / 2 * 10.0f ;
		font_col_print( x, 350.0f, FONT_WHITE, str ) ;
		if( Sys->home_mode == HOME_NETWORK ) break ;
		if( vms_port_sys_ck( card_unit_tbl[card_w.slot * 4 + card_w.port] ) <= 0 ) break ;
		strcpy( str, mes[1] ) ;
		x = 320.0f - ( int )strlen( str ) / 2 * 10.0f ;
		font_col_print( x, 378.0f, FONT_WHITE, str ) ;
		n = card_date.year ;
		sprintf( str, "%4d", n ) ;
		font_col_print( x, 378.0f, FONT_WHITE, str ) ;
		n = card_date.month ;
		sprintf( str, "%2d", n ) ;
		font_col_print( x + 80.0f, 378.0f, FONT_WHITE, str ) ;
		n = card_date.day ;
		sprintf( str, "%2d", n ) ;
		font_col_print( x + 146.66667f, 378.0f, FONT_WHITE, str ) ;
		n = card_date.hour ;
		sprintf( str, "%2d", n ) ;
		font_col_print( x + 213.33333f, 378.0f, FONT_WHITE, str ) ;
		font_col_print( x + 240.0f, 378.0f, FONT_WHITE, ":" ) ;
		n = card_date.minute ;
		if( n < 10 ){
			sprintf( str, "%1d", 0 ) ;
			font_col_print( x + 253.33333f, 378.0f, FONT_WHITE, str ) ;
			sprintf( str, "%1d", n ) ;
			font_col_print( x + 266.66666f, 378.0f, FONT_WHITE, str ) ;
		}else{
			sprintf( str, "%2d", n ) ;
			font_col_print( x + 253.33333f, 378.0f, FONT_WHITE, str ) ;
		}
		break ;
	case 18:
	case 24:
	case 36:
		x = 320 - ( int )strlen( str ) / 2 * 10 ;
		font_col_print( x, 350.0f, FONT_WHITE, str ) ;
		switch( card_w.mode & CARD_FILE ){
		case CARD_SYS:
		case CARD_COL:
		case 0x30:
		case 0x50:
		case CARD_GROOVE:
			sprintf( str, "%2d", 12 ) ;
			break ;
		case CARD_REPLAY:
			sprintf( str, "%2d", 30 ) ;
			break ;
		case CARD_NET:
			sprintf( str, "%2d", 9 ) ;
			break ;
		case CARD_UPLOAD:
			sprintf( str, "%2d", 4 ) ;
			break ;
		}
		font_col_print( x + 180.0f, 350.0f, FONT_YELLOW, str ) ;
		strcpy( str, mes[1] ) ;
		font_col_print( 320 - ( int )strlen( str ) / 2 * 10, 378.0f, FONT_WHITE, str ) ;
		break ;
	default:
		x = 320 - ( int )strlen( str ) / 2 * 10 ;
		font_col_print( x, 350.0f, FONT_WHITE, str ) ;
		strcpy( str, mes[1] ) ;
		x = 320 - ( int )strlen( str ) / 2 * 10 ;
		font_col_print( x, 378.0f, FONT_WHITE, str ) ;
		break ;
	}
}

/* the card's work started */
void memory_card_move_init( void )
{
	Sys->timer4 = 0 ;
	Sys->timer5 = 0 ;
	Sys->timer6 = 0 ;
	Sys->timer7 = 0 ;
}

/* and the auto save's, with no message */
void card_init2( void )
{
	Sys->timer4 = 0 ;
	Sys->timer5 = 0 ;
	Sys->timer6 = 0 ;
	Sys->timer7 = 0 ;
	card_msg_no = 0 ;
}

/* the auto save of the network file, to the card of a socket and port; run each frame, 1 once
   saved, -1 with no card and -2 when it failed */
int card_net_auto( Sint8 slot, Sint8 port )
{
	int no ;

	card_w.mode = CARD_NET | CARD_SAVE ;
	no = card_unit_tbl[slot * 4 + port] ;
	return card_auto_save( no, 0 ) ;
}

/* and of the system file */
int card_sys_auto( Sint8 slot, Sint8 port )
{
	int no ;

	card_w.mode = CARD_SYS | CARD_SAVE ;
	no = card_unit_tbl[slot * 4 + port] ;
	return card_auto_save( no, 1 ) ;
}

static int card_auto_save( int no, Sint8 flag )
{
	int ret ;
	int rc ;

	ret = 0 ;
	card_unit_get() ;
	switch( Sys->timer4 ){
	case 0:
		if( card_unit == -1 ) break ;
		if( flag ) rc = vms_port_sys_ck( no ) ;
		else rc = vms_port_net_ck( no ) ;
		if( !card_unit_ck( no ) ){
			if( flag ) card_msg_no = 121 ;
			else card_msg_no = 44 ;
			Sys->timer4 = 5 ;
			tk_disp_dialog( card_msg_no ) ;
		}else if( rc > 0 ){
			Sys->timer4 = 3 ;
			Sys->timer6 = 32 ;
			if( flag ) card_msg_no = 34 ;
			else card_msg_no = 49 ;
			tk_disp_dialog( card_msg_no ) ;
		}else{
			if( flag ) rc = vms_check_free_12() ;
			else rc = vms_check_free_6() ;
			if( rc & ( 1 << no ) ){
				Sys->timer4 = 3 ;
				Sys->timer6 = 32 ;
				if( flag ) card_msg_no = 34 ;
				else{
					card_msg_no = 49 ;
					card_net_new() ;
				}
				tk_disp_dialog( card_msg_no ) ;
			}else{
				if( flag ) card_msg_no = 120 ;
				else card_msg_no = 45 ;
				Sys->timer4 = 5 ;
				tk_disp_dialog( card_msg_no ) ;
			}
		}
		break ;
	case 1:
	case 2:
	case 3:
		if( Sys->timer6 > 0 ){
			Sys->timer6 -- ;
			break ;
		}
		Sys->timer6 = 0 ;
		if( flag ) rc = vms_sys_save( no ) ;
		else rc = vms_net_save( no ) ;
		if( rc == -1 ) break ;
		else {
			Sys->timer6 = 12 ;
			net_mes_answer( card_msg_no ) ;
			Sys->timer4 = 4 ;
			if( rc == 0 ) card_msg_no = 50 ;
			else card_msg_no = 35 ;
			break ;
		}
	case 4:
		if( Sys->timer6 <= 0 ){
			Sys->timer4 = 6 ;
			tk_disp_dialog( card_msg_no ) ;
			break ;
		}
		Sys->timer6 -- ;
		break ;
	case 5:
	case 6:
		Sys->timer5 ++ ;
		if( Sys->timer5 > 180 ) Sys->timer4 = 7 ;
		break ;
	case 7:
		Sys->timer4 = 8 ;
		net_mes_answer( card_msg_no ) ;
		Sys->timer6 = 12 ;
		break ;
	case 8:
		Sys->timer6 -- ;
		if( Sys->timer6 > 0 ) break ;
		switch( card_msg_no ){
		case 44:
		case 121:
			ret = -1 ;
			break ;
		case 50:
			ret = 1 ;
			break ;
		default:
			ret = -2 ;
			break ;
		}
		card_init2() ;
		break ;
	}
	return ret ;
}

/* a new network file: the rivals and its records cleared */
static void card_net_new( void )
{
	Sint8 i ;

	memset( card_rival_rec, 0, sizeof( card_rival_rec ) ) ;
	memset( unk_8C2E196C, 0, sizeof( unk_8C2E196C ) ) ;
	memset( unk_8C2E1D2C, 0, sizeof( unk_8C2E1D2C ) ) ;
	card_dial_type = 0 ;
	card_outside_flag = 0 ;
	for( i = 0 ; i < 16 ; i ++ ) card_outside_no[i] = 0 ;
}

static void card_obj_main( PLAYER_WORK *w )
{
	static void ( *card_obj_jmp[] )( PLAYER_WORK *w ) = {
		card_obj_0, card_obj_1, card_obj_2, card_obj_3, card_obj_4, card_obj_5, mc_card_move_0006, card_obj_7,
	} ;

	card_obj_jmp[MENU_WK( w )->type]( w ) ;
}

/* a card's mark, shown while it is in: lit while it is chosen */
static void card_obj_0( PLAYER_WORK *w )
{
	int sel ;

	card_obj_disp_ck( w ) ;
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
	case 1:
		if( opt_obj_end_ck( w ) ) break ;
		sel = card_obj_col( w ) ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* 1, lit, when the work's card (unk_01, 0xff none) is the one chosen */
static int card_obj_col( PLAYER_WORK *w )
{
	Sint16 n ;

	if( MENU_WK( w )->sub == 0xff ) return 0 ;
	if( card_sel_end ) n = 99 ;
	else if( card_w.slot ) n = card_w.port + 4 ;
	else n = card_w.port ;
	if( MENU_WK( w )->sub == n ){
		w->col = menu_col_tbl[0] ;
		return 1 ;
	}
	w->col = menu_col_tbl[5] ;
	return 0 ;
}

/* a part that stays */
static void card_obj_1( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
	case 1:
		opt_obj_end_ck( w ) ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a socket's name, lit while it is chosen */
static void card_obj_2( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->obj_flag |= OBJ_FADE ;
	case 1:
		if( opt_obj_end_ck( w ) ) break ;
		if( MENU_WK( w )->sub == card_w.slot ) w->col = menu_col_tbl[0] ;
		else w->col = menu_col_tbl[5] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a row of the page, lit under the cursor once it has rested six frames */
static void card_obj_3( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		MENU_WK( w )->no = Sys->timer2 ;
		if( MENU_WK( w )->sub == Sys->timer2 ) w->col = menu_col_tbl[7] ;
		else w->col = menu_col_tbl[5] ;
	case 1:
		if( opt_obj_end_ck( w ) ) break ;
		if( MENU_WK( w )->no == Sys->timer2 ) break ;
		w->routine_0 ++ ;
		w->timer0 = 6 ;
		MENU_WK( w )->no = Sys->timer2 ;
		break ;
	case 2:
		if( opt_obj_end_ck( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 > 0 ) break ;
		w->routine_0 = 1 ;
		if( MENU_WK( w )->sub == Sys->timer2 ) w->col = menu_col_tbl[7] ;
		else w->col = menu_col_tbl[5] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* an auto save choice's colour: flashing when it is set and under the cursor */
static void card_obj_4_col( PLAYER_WORK *w )
{
	if( MENU_WK( w )->sub == Sys->timer2 ){
		if( MENU_WK( w )->item == card_auto ) obj_col_blink( w ) ;
		else w->col = menu_col_tbl[10] ;
	}else if( MENU_WK( w )->item == card_auto ) w->col = menu_col_tbl[8] ;
	else w->col = menu_col_tbl[5] ;
}

/* the auto save's on and off */
static void card_obj_4( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		MENU_WK( w )->no = Sys->timer2 ;
		w->routine_1 = 0 ;
	case 1:
		if( opt_obj_end_ck( w ) ) break ;
		if( MENU_WK( w )->no != Sys->timer2 ){
			w->routine_0 ++ ;
			w->timer0 = 6 ;
			MENU_WK( w )->no = Sys->timer2 ;
			break ;
		}
		card_obj_4_col( w ) ;
		break ;
	case 2:
		if( opt_obj_end_ck( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 > 0 ) break ;
		w->routine_0 = 1 ;
		card_obj_4_col( w ) ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* the page's cursor */
static void card_obj_5( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->obj_flag |= OBJ_FADE ;
		w->col = menu_col_tbl[1] ;
		MENU_WK( w )->no = Sys->timer2 ;
		w->pos.y = -( Sys->timer2 * 250 ) ;
	case 1:
		if( opt_obj_end_ck( w ) ) break ;
		if( MENU_WK( w )->no == Sys->timer2 ) break ;
		w->routine_0 ++ ;
		w->timer0 = 6 ;
		MENU_WK( w )->no = Sys->timer2 ;
		break ;
	case 2:
		if( opt_obj_end_ck( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 > 0 ) break ;
		w->routine_0 = 1 ;
		w->pos.y = -( Sys->timer2 * 250 ) ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* the page's mark: it flies in turning to its row, then turns there */
static void mc_card_move_0006( PLAYER_WORK *w )
{
	static Float pos_tbl[4][2] = { { -300.0f, 346.0f }, { -300.0f, 110.0f }, { -700.0f, -126.0f }, { -180.0f, -362.0f } } ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->obj_flag |= OBJ_ROT_X | OBJ_ROT_Y | OBJ_FADE ;
		w->col = menu_col_tbl[2] ;
		w->rot.x = 360.0f ;
		w->rot.y = 360.0f ;
		w->timer0 = 10 ;
		w->acc.x = w->rot.x / w->timer0 ;
		w->acc.y = w->rot.y / w->timer0 ;
		w->pos.x = 50.0f ;
		w->pos.y = 30.0f ;
		w->pos.z = 150.0f ;
		w->spd.x = pos_tbl[Sys->timer2][0] ;
		w->spd.y = pos_tbl[Sys->timer2][1] ;
		w->spd.z = -880.0f ;
		w->spd.x = ( w->spd.x - w->pos.x ) / w->timer0 ;
		w->spd.y = ( w->spd.y - w->pos.y ) / w->timer0 ;
		w->spd.z = ( w->spd.z - w->pos.z ) / w->timer0 ;
	case 1:
		if( opt_obj_end_ck( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 <= 0 ){
			w->routine_0 ++ ;
			w->rot.x = w->rot.y = 0.0f ;
			w->timer1 = 0 ;
			w->pos.z = -880.0f ;
			break ;
		}
		w->rot.x = w->rot.x - w->acc.x ;
		w->rot.y = w->rot.y - w->acc.y ;
		w->pos.x = w->pos.x + w->spd.x ;
		w->pos.y = w->pos.y + w->spd.y ;
		w->pos.z = w->pos.z + w->spd.z ;
		break ;
	case 2:
		if( opt_obj_end_ck( w ) ) break ;
		w->timer1 += 4 ;
		if( w->timer1 > 360 ) w->timer1 = 0 ;
		w->rot.x = w->timer1 * 2 ;
		w->rot.y = w->timer1 ;
		w->pos.x = pos_tbl[Sys->timer2][0] ;
		w->pos.y = pos_tbl[Sys->timer2][1] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* the yes and no, while there is a question */
static void card_obj_7( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		if( opt_obj_end_ck( w ) ) break ;
		if( card_yes_no < 0 ){
			w->disp_flag = 0 ;
			Push_work( w ) ;
			break ;
		}
		yes_no_disp( card_yes_no, 378 ) ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* the page's works */
static void mc_card_set00( void )
{
	static CARD_OBJ_DATA card_obj_tbl[8] = {
		{ 5, 3, 0, 0 }, { 6, 3, 1, 0 }, { 7, 3, 2, 0 }, { 11, 3, 3, 0 }, { 8, 4, 2, 0 }, { 10, 4, 2, 1 },
		{ 0, 5, 0, 0 }, { 1, 6, 0, 1 },
	} ;
	PLAYER_WORK *w ;
	CARD_OBJ_DATA *p ;
	Sint8 i ;

	i = 0 ;
	p = card_obj_tbl ;
	while( i < sizeof( card_obj_tbl ) / sizeof( card_obj_tbl[0] ) ){
		if( ( w = Pull_work( 0, 3, 0 ) ) == 0 ) return ;
		w->work_func = card_obj_main ;
		w->obj_flag = OBJ_POS | OBJ_FADE ;
		w->disp_flag = 0 ;
		w->rate_x = p->model ;
		MENU_WK( w )->type = p->kind ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->sub = p->row ;
		MENU_WK( w )->item = p->no ;
		w->col = menu_col_tbl[0] ;
		w->pos = menu_vec_tbl[0] ;
		w->rot = menu_vec_tbl[1] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		i ++, p ++ ;
	}
	option_bg_set( 12 ) ;
}

/* the card's screen's works: the eight cards' marks, the sockets, the title of a load or a save */
static void mc_card_set01( Sint8 load )
{
	static CARD_OBJ_DATA card_slot_tbl[21] = {
		{ 4, 1, 0, 0 }, { 9, 0, 0, 0 }, { 9, 0, 1, 1 }, { 9, 0, 2, 2 }, { 9, 0, 3, 3 }, { 9, 0, 4, 4 },
		{ 9, 0, 5, 5 }, { 9, 0, 6, 6 }, { 9, 0, 7, 7 }, { 5, 2, 0, 0 }, { 6, 2, 1, 0 }, { 7, 2, 0, 0 },
		{ 8, 2, 1, 0 }, { 10, 0, 0, 0 }, { 11, 0, 1, 0 }, { 12, 0, 2, 0 }, { 13, 0, 3, 0 }, { 10, 0, 4, 8 },
		{ 11, 0, 5, 8 }, { 12, 0, 6, 8 }, { 13, 0, 7, 8 },
	} ;
	static CARD_OBJ_DATA card_title_tbl[2] = { { 2, 1, 0, 0 }, { 16, 1, 0, 0 } } ;
	static VEC3 card_pos_tbl[9] = {
		{ 0.0f, 0.0f, 0.0f }, { 200.0f, 0.0f, 0.0f }, { 400.0f, 0.0f, 0.0f }, { 600.0f, 0.0f, 0.0f },
		{ 0.0f, -307.0f, 0.0f }, { 200.0f, -307.0f, 0.0f }, { 400.0f, -307.0f, 0.0f }, { 600.0f, -307.0f, 0.0f },
		{ 0.0f, -304.0f, 0.0f },
	} ;
	PLAYER_WORK *w ;
	CARD_OBJ_DATA *p ;
	Sint8 i ;

	for( i = 0 ; i < sizeof( card_slot_tbl ) / sizeof( card_slot_tbl[0] ) ; i ++ ){
		if( ( w = Pull_work( 0, 3, 0 ) ) == 0 ) return ;
		w->work_func = card_obj_main ;
		w->obj_flag = OBJ_POS | OBJ_FADE ;
		w->disp_flag = 0 ;
		w->rate_x = ( p = &card_slot_tbl[i] )->model ;
		MENU_WK( w )->type = p->kind ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->sub = p->row ;
		w->col = menu_col_tbl[0] ;
		w->pos = card_pos_tbl[p->no] ;
		w->rot = menu_vec_tbl[1] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
	}
	/* the cursor: i is the loop's end here, so it is always lit */
	if( ( w = Pull_work( 0, 3, 0 ) ) == 0 ) return ;
	w->work_func = card_obj_main ;
	w->obj_flag = OBJ_POS | OBJ_FADE ;
	w->disp_flag = 0 ;
	w->rate_x = 0 ;
	MENU_WK( w )->type = 1 ;
	w->obj_no = w->rate_x ;
	w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
	MENU_WK( w )->sub = 0 ;
	if( i ) w->col = menu_col_tbl[7] ;
	else{
		w->col = menu_col_tbl[9] ;
		w->obj_flag |= OBJ_TRNSL ;
	}
	w->pos = card_pos_tbl[0] ;
	w->rot = menu_vec_tbl[1] ;
	w->timer0 = 0 ;
	w->timer1 = 0 ;
	if( ( w = Pull_work( 0, 3, 0 ) ) == 0 ) return ;
	w->work_func = card_obj_main ;
	w->obj_flag = OBJ_POS | OBJ_FADE ;
	w->disp_flag = 0 ;
	MENU_WK( w )->type = 1 ;
	w->rate_x = 3 ;
	w->obj_no = w->rate_x ;
	w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
	w->col = menu_col_tbl[4] ;
	w->pos = menu_vec_tbl[0] ;
	if( ( w = Pull_work( 0, 3, 0 ) ) == 0 ) return ;
	w->work_func = card_obj_main ;
	w->obj_flag = OBJ_POS | OBJ_FADE ;
	w->disp_flag = 0 ;
	w->rate_x = ( p = &card_title_tbl[load] )->model ;
	MENU_WK( w )->type = p->kind ;
	w->obj_no = w->rate_x ;
	w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
	MENU_WK( w )->sub = p->row ;
	w->col = menu_col_tbl[0] ;
	w->pos = menu_vec_tbl[p->no] ;
	w->rot = menu_vec_tbl[1] ;
	w->timer0 = 0 ;
	w->timer1 = 0 ;
	sel_item00_set() ;
	option_bg_set( 17 ) ;
}

/* the yes and no's work */
static void card_yes_no_set( void )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( 0, 3, 0 ) ) == 0 ) return ;
	w->work_func = card_obj_main ;
	w->obj_flag = 0 ;
	w->disp_flag = 0 ;
	MENU_WK( w )->type = 7 ;
	w->timer0 = 0 ;
	w->timer1 = 0 ;
}

/* the save as the options are left, with the secrets newly opened told first: Sys->routine_3 the
   step; 0 once done */
int card_sv_main( void )
{
	static int ( *card_sv_jmp[] )( void ) = {
		card_sv_0, card_sv_1, card_sv_2, card_sv_3, card_sv_4, card_sv_5, card_sv_6,
		card_sv_7, card_sv_8, card_sv_9, card_sv_10, card_sv_11, card_sv_secret,
	} ;

	int ret ;

	ret = card_sv_jmp[Sys->routine_3]() ;
	return ret ;
}

/* a secret told until a button is pressed, then the next one; then the save if the auto save is on */
static int card_sv_secret( void )
{
	int i ;
	Uint16 sw ;

	auto_mes_disp( card_secret_no + 8 ) ;
	if( !Sys->timer0 ){
		if( Sys->new_open ){
			Sys->timer0 = 600 ;
			for( i = 0 ; i < 5 ; i ++ ){
				if( Sys->new_open & 1 << i ){
					card_secret_no = i ;
					Sys->new_open &= ~( 1 << i ) ;
					break ;
				}
			}
		}else if( option_w.auto_save == 0 ){
			Sys->vms_busy = 0 ;
			return 0 ;
		}else Sys->routine_3 = 1 ;
	}else{
		sw = 0 ;
		if( Sys->pause_side & 1 ) sw = sw_work[0].on & KEY_BUTTON ;
		if( Sys->pause_side & 2 ) sw = sw_work[1].on & KEY_BUTTON ;
		if( sw ) Sys->timer0 = 0 ;
		else Sys->timer0 -- ;
	}
	card_sv_box() ;
	return 1 ;
}

/* the secrets newly opened set in the options, and the first one told; or the save started */
static int card_sv_0( void )
{
	int i ;

	Sys->vms_busy = 1 ;
	if( Sys->new_open ){
		Sys->routine_3 = 12 ;
		Sys->timer0 = 600 ;
		card_secret_no = 0 ;
		if( Sys->new_open & 1 ){
			option_w.edit_open = 1 ;
			option_w.stage_open |= 1 ;
			option_w.edit_groove_flag = 1 ;
		}
		if( Sys->new_open & 2 ){
			chr_open_bit[1] |= 1 << ( Sys->lose_pl_type - 32 ) ;
			option_w.stage_open |= 2 ;
		}
		if( Sys->new_open & 4 ) option_w.code_open = 1 ;
		if( Sys->new_open & 8 ) option_w.side_open = 1 ;
		if( Sys->new_open & 16 ) option_w.point_free = 1 ;
		for( i = 0 ; i < 5 ; i ++ ){
			if( Sys->new_open & 1 << i ){
				card_secret_no = i ;
				Sys->new_open &= ~( 1 << i ) ;
				break ;
			}
		}
	}else{
		if( option_w.auto_save == 0 ){
			Sys->vms_busy = 0 ;
			return 0 ;
		}
		Sys->routine_3 = 1 ;
	}
	nfInit( 0 ) ;
	return 1 ;
}

/* the card used looked at for the system file */
static int card_sv_1( void )
{
	int rc ;

	rc = vms_port_sys_ck( Sys->vms_drive ) ;
	if( rc != -1 ){
		if( rc ){
			if( Sys->vms_file_flag && !Sys->vms_out ){
				Sys->routine_3 = 6 ;
			}else{
				Sys->routine_3 = 2 ;
				Sys->timer1 = 1 ;
			}
		}else{
			Sys->vms_file_flag = 0 ;
			Sys->vms_out = 0 ;
			Sys->routine_3 = 3 ;
			Sys->timer1 = 1 ;
		}
	}
	card_sv_box() ;
	return 1 ;
}

/* the question: the file written over or not (Sys->timer1 0 yes, 1 no) */
static int card_sv_2( void )
{
	int yes, no ;
	Uint16 sw ;

	Sys->vms_busy = 0 ;
	sw = sw_work[0].rep | sw_work[1].rep | sw_work[0].on | sw_work[1].on ;
	if( decide_ck() ){
		if( Sys->timer1 == 0 ){
			Sys->routine_3 = 6 ;
			Sys->vms_busy = 1 ;
		}else{
			Sys->routine_3 = 10 ;
			Sys->timer0 = 60 ;
			Sys->vms_busy = 0 ;
		}
	}else if( cancel_ck() ){
		Sys->timer1 = 1 ;
	}else if( sw & ( KEY_LEFT | KEY_RIGHT ) ){
		Sys->timer1 ^= 1 ;
	}
	auto_mes_disp( 0x80 ) ;
	auto_mes_disp( 2 ) ;
	if( !Sys->timer1 ){
		yes = 17 ;
		no = 20 ;
	}else{
		yes = 20 ;
		no = 17 ;
	}
	GTrPrint( 0x13b, 0xf8, 16, "/" ) ;
	GTrPrint( 0x10e, 0xf8, yes, "YES" ) ;
	GTrPrint( 0x14a, 0xf8, no, "NO" ) ;
	card_sv_box() ;
	return 1 ;
}

/* no system file there: the first card with one used */
static int card_sv_3( void )
{
	int rc ;
	int i ;

	if( ( rc = vms_check_sys_file() ) != -1 ){
		if( rc ){
			for( i = 0 ; i < 8 ; i ++ ){
				if( rc >> i & 1 ) break ;
			}
			Sys->vms_drive = i ;
			Sys->routine_3 = 2 ;
			Sys->timer1 = 1 ;
		}else Sys->routine_3 = 4 ;
	}
	card_sv_box() ;
	return 1 ;
}

/* none with one: the first card in */
static int card_sv_4( void )
{
	int rc ;
	int i ;

	rc = vms_check_unit() ;
	if( rc != -1 ){
		if( rc ){
			for( i = 0 ; i < 8 ; i ++ ){
				if( rc >> i & 1 ) break ;
			}
			Sys->vms_drive = i ;
			Sys->routine_3 = 5 ;
			Sys->timer1 = 1 ;
		}else{
			Sys->vms_drive = 0 ;
			Sys->timer0 = 60 ;
			Sys->routine_3 = 9 ;
			Sys->vms_busy = 0 ;
		}
	}
	card_sv_box() ;
	return 1 ;
}

/* the card checked for room */
static int card_sv_5( void )
{
	int rc ;
	int i ;

	rc = vms_check_free_12() ;
	if( rc != -1 ){
		if( rc ){
			for( i = 0 ; i < 8 ; i ++ ){
				if( rc >> i & 1 ) break ;
			}
			if( Sys->vms_drive == i ) Sys->routine_3 = 6 ;
			else Sys->routine_3 = 7 ;
		}else Sys->routine_3 = 7 ;
	}
	card_sv_box() ;
	return 1 ;
}

/* the system file written */
static int card_sv_6( void )
{
	int rc ;

	auto_mes_disp( 1 ) ;
	if( ( rc = vms_sys_save( Sys->vms_drive ) ) != -1 ){
		if( rc == 0 ){
			Sys->routine_3 = 11 ;
			Sys->timer0 = 60 ;
		}else{
			Sys->timer0 = 60 ;
			Sys->routine_3 = 8 ;
			Sys->vms_busy = 0 ;
		}
	}
	card_sv_box() ;
	return 1 ;
}

/* no room: the auto save turned off */
static int card_sv_7( void )
{
	auto_mes_disp( 3 ) ;
	if( !Sys->timer0 || decide_ck() || cancel_ck() ){
		option_w.auto_save = 0 ;
		Sys->routine_3 = 8 ;
		Sys->vms_busy = 0 ;
	}else Sys->timer0 -- ;
	card_sv_box() ;
	return 1 ;
}

/* the save failed */
static int card_sv_8( void )
{
	auto_mes_disp( 4 ) ;
	if( decide_ck() || cancel_ck() ){
		option_w.auto_save = 0 ;
		Sys->vms_busy = 0 ;
		return 0 ;
	}
	card_sv_box() ;
	return 1 ;
}

/* the card was pulled out */
static int card_sv_9( void )
{
	auto_mes_disp( 7 ) ;
	if( !Sys->timer0 || decide_ck() || cancel_ck() ){
		option_w.auto_save = 0 ;
		Sys->vms_busy = 0 ;
		return 0 ;
	} else Sys->timer0 -- ;
	card_sv_box() ;
	return 1 ;
}

/* not written over: the auto save turned off */
static int card_sv_10( void )
{
	auto_mes_disp( 5 ) ;
	if( decide_ck() || cancel_ck() ){
		option_w.auto_save = 0 ;
		Sys->vms_busy = 0 ;
		return 0 ;
	}
	card_sv_box() ;
	return 1 ;
}

/* saved */
static int card_sv_11( void )
{
	auto_mes_disp( 6 ) ;
	if( !Sys->timer0 || decide_ck() || cancel_ck() ){
		Sys->vms_file_flag = 1 ;
		Sys->vms_out = 0 ;
		Sys->vms_busy = 0 ;
		return 0 ;
	}else{
		Sys->timer0 -- ;
		card_sv_box() ;
		return 1 ;
	}
}

/* half a line's width on the screen */
static Float card_str_w( char *str )
{
	int n ;
	int i ;
	Float w ;

	n = strlen( str ) ;
	w = 0.0f ;
	for( i = 0 ; i < n ; i ++ ){
		if( font_han_ck( str[i] ) ) w += 13.333333f ;
		else{
			w += 20.0f ;
			i ++ ;
		}
	}
	return w / 2.0f ;
}

/* message no of card_info_tbl, its lines centred in the box; 0x80 the card's line alone, lower.
   The secrets' (8 on) have their names coloured over the blanks left for them. */
static void auto_mes_disp( Uint8 no )
{
	char **mes ;
	char str[80] ;
	Float x ;
	Float y ;
	int i ;
	char *s ;	/* the buffer again, for a second line's width */

	mes = card_info_tbl[no & 127] ;
	y = 178.0f - card_info_lines[no & 127] / 4.0f * 28.0f ;
	switch( no ){
	case 0x80:
		y += 56.0f ;
		goto port ;	/* the card's line alone, lower */
	case 1:
		font_col_set( FONT_WHITE ) ;
		mes = card_info_tbl[1] ;
		i = 0 ;
		while( i < card_info_lines[1] ){
			strcpy( str, mes[i] ) ;
			x = 320.0f - card_str_w( str ) ;
			font_print( x, y, 11.91f, str ) ;
			y += 28.0f ;
			i ++ ;
		}
	case 0:
	port:
		mes = card_info_tbl[0] ;
		y += 56.0f ;
		strcpy( str, mes[0] ) ;
		font_col_set( FONT_WHITE ) ;
		x = 320.0f - card_str_w( str ) ;
		font_print( x, y, 11.91f, str ) ;
		switch( Sys->vms_drive >> 1 ){
		case 0:
			strcpy( str, "Ａ－" ) ;
			break ;
		case 1:
			strcpy( str, "Ｂ－" ) ;
			break ;
		case 2:
			strcpy( str, "Ｃ－" ) ;
			break ;
		case 3:
			strcpy( str, "Ｄ－" ) ;
			break ;
		}
		if( Sys->vms_drive & 1 ) strcat( str, "２" ) ;
		else strcat( str, "１" ) ;
		font_col_set( FONT_YELLOW ) ;
		font_print( x + 60.0f, y, 11.91f, str ) ;
		break ;
	case 3:
		font_col_set( FONT_YELLOW ) ;
		strcpy( str, "１２" ) ;
		font_print( 160.0f, y + 28.0f, 11.91f, str ) ;
		font_col_set( FONT_WHITE ) ;
		for( i = 0 ; i < card_info_lines[no] ; i ++ ){
			strcpy( str, mes[i] ) ;
			x = 320.0f - card_str_w( str ) ;
			font_print( x, y, 11.91f, str ) ;
			y += 28.0f ;
		}
		break ;
	case 7:
		font_col_set( FONT_WHITE ) ;
		strcpy( str, mes[0] ) ;
		x = 320.0f - card_str_w( str ) ;
		font_print( x, y, 11.91f, str ) ;
		switch( Sys->vms_drive >> 1 ){
		case 0:
			strcpy( str, "Ａ－" ) ;
			break ;
		case 1:
			strcpy( str, "Ｂ－" ) ;
			break ;
		case 2:
			strcpy( str, "Ｃ－" ) ;
			break ;
		case 3:
			strcpy( str, "Ｄ－" ) ;
			break ;
		}
		if( Sys->vms_drive & 1 ) strcat( str, "２" ) ;
		else strcat( str, "１" ) ;
		font_col_set( FONT_YELLOW ) ;
		font_print( x + 60.0f, y, 11.91f, str ) ;
		y += 28.0f ;
		font_col_set( FONT_WHITE ) ;
		strcpy( str, mes[1] ) ;
		x = 320.0f - card_str_w( str ) ;
		font_print( x, y, 11.91f, str ) ;
		break ;
	case 8:
		font_col_set( FONT_RED ) ;
		y += 28.0f ;
		mes = card_info_tbl[8] ;
		strcpy( str, mes[0] ) ;
		x = 320.0f - card_str_w( s = str ) ;
		font_print( x, y, 11.91f, "GROOVE EDIT MODE" ) ;
		strcpy( str, mes[3] ) ;
		x = 320.0f - card_str_w( s ) ;
		font_print( x, y + 84.0f, 11.91f, "EX.GROOVE" ) ;
		font_col_set( FONT_WHITE ) ;
		mes = card_info_tbl[8] ;
		for( i = 0 ; i < card_info_lines[no] ; i ++ ){
			strcpy( str, mes[i] ) ;
			x = 320.0f - card_str_w( str ) ;
			font_print( x, y, 11.91f, str ) ;
			y += 28.0f ;
		}
		break ;
	case 9:
		y += 48.0f ;
		font_col_set( FONT_RED ) ;
		mes = card_info_tbl[9] ;
		strcpy( str, mes[1] ) ;
		x = 320.0f - card_str_w( str ) ;
		if( Sys->lose_pl_type == PL_SHIN_GOUKI ) font_print( x, y + 28.0f, 11.91f, "Ｓ．ＧＯＵＫＩ" ) ;
		else font_print( x, y + 28.0f, 11.91f, "Ｇ．ＲＵＧＡＬ" ) ;
		font_col_set( FONT_WHITE ) ;
		mes = card_info_tbl[9] ;
		for( i = 0 ; i < card_info_lines[no] ; i ++ ){
			strcpy( str, mes[i] ) ;
			x = 320.0f - card_str_w( str ) ;
			font_print( x, y, 11.91f, str ) ;
			y += 28.0f ;
		}
		break ;
	case 10:
		font_col_set( FONT_RED ) ;
		y += 28.0f ;
		mes = card_info_tbl[10] ;
		strcpy( str, mes[0] ) ;
		x = 320.0f - card_str_w( s = str ) ;
		font_print( x, y, 11.91f, "ＢＯＳＳ ＢＡＴＴＬＥ" ) ;
		strcpy( str, mes[3] ) ;
		x = 320.0f - card_str_w( s ) ;
		font_print( x, y + 84.0f, 11.91f, "ＸボタンとＹボタン" ) ;
		font_col_set( FONT_WHITE ) ;
		mes = card_info_tbl[10] ;
		for( i = 0 ; i < card_info_lines[no] ; i ++ ){
			strcpy( str, mes[i] ) ;
			x = 320.0f - card_str_w( str ) ;
			font_print( x, y, 11.91f, str ) ;
			y += 28.0f ;
		}
		break ;
	case 11:
		y += 24.0f ;
		font_col_set( FONT_RED ) ;
		mes = card_info_tbl[11] ;
		strcpy( str, mes[1] ) ;
		x = 320.0f - card_str_w( str ) ;
		font_print( x, y + 28.0f, 11.91f, "ＥＸＴＲＡ ＯＰＴＩＯＮ" ) ;
		font_col_set( FONT_WHITE ) ;
		mes = card_info_tbl[11] ;
		for( i = 0 ; i < card_info_lines[no] ; i ++ ){
			strcpy( str, mes[i] ) ;
			x = 320.0f - card_str_w( str ) ;
			font_print( x, y, 11.91f, str ) ;
			y += 28.0f ;
		}
		break ;
	case 12:
		y += 56.0f ;
		font_col_set( FONT_RED ) ;
		mes = card_info_tbl[12] ;
		strcpy( str, mes[1] ) ;
		x = 320.0f - card_str_w( str ) ;
		font_print( x, y, 11.91f, "ＧＲＯＯＶＥ ＥＤＩＴ ＭＯＤＥ" ) ;
		font_col_set( FONT_WHITE ) ;
		mes = card_info_tbl[12] ;
		for( i = 0 ; i < card_info_lines[no] ; i ++ ){
			strcpy( str, mes[i] ) ;
			x = 320.0f - card_str_w( str ) ;
			font_print( x, y, 11.91f, str ) ;
			y += 28.0f ;
		}
		break ;
	default:
		font_col_set( FONT_WHITE ) ;
		for( i = 0 ; i < card_info_lines[no] ; i ++ ){
			strcpy( str, mes[i] ) ;
			x = 320.0f - card_str_w( str ) ;
			font_print( x, y, 11.91f, str ) ;
			y += 28.0f ;
		}
		break ;
	}
}

/* the save started */
void card_sv_init( void )
{
	Sys->routine_3 = 0 ;
	Sys->timer0 = 0 ;
	Sys->timer0 = 0 ;	/* cleared twice */
}

/* the messages' box */
static void card_sv_box( void )
{
	NLVERTEX01 vt[2] ;

	vt[0].x = 98.0f ;
	vt[0].y = 98.0f ;
	vt[1].x = 542.0f ;
	vt[1].y = 382.0f ;
	vt[0].z = vt[1].z = 11.92f ;
	vt[0].col = vt[1].col = 0xff000000 ;
	win_box_disp( vt ) ;
	vt[0].x = 96.0f ;
	vt[0].y = 96.0f ;
	vt[1].x = 544.0f ;
	vt[1].y = 384.0f ;
	vt[0].z = vt[1].z = 11.93f ;
	vt[0].col = vt[1].col = 0xffffffff ;
	win_box_disp( vt ) ;
}
