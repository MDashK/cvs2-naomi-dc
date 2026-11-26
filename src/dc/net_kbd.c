/* The network's software keyboard: a text typed in with the pad's cursor on its keys or on the
   Dreamcast keyboard, in kana by romaji and converted to kanji, and the words it won't take. */
#include "dc.h"
#include "net_wk.h"
#include "font.h"
#include "scr.h"
#include "shinobi.h"
#include "key.h"

extern void tk_eff_release( PLAYER_WORK *w ) ;
extern Sint16 net_trg_ck( int key ) ;
extern void Sound_Heart_SYSTEM( int side, int no ) ;
extern unsigned long strlen( const char *s ) ;
extern void *memset( void *s, int c, unsigned long n ) ;
extern char *strcpy( char *s1, const char *s2 ) ;
extern char *strncpy( char *s1, const char *s2, int n ) ;
extern char *strcat( char *s1, const char *s2 ) ;
extern int strcmp( const char *s1, const char *s2 ) ;
extern int strncmp( const char *s1, const char *s2, unsigned long n ) ;
extern char *strchr( const char *s, int c ) ;
extern Uint8 net_kbd_open ;	/* the keyboard is open */

typedef struct KBD_WORK {	/* the keyboard's work */
	Sint32	unk_00;
	Sint32	result;		/* 004: 0 while typing, 1 decided, -1 shut */
	Sint32	kind;		/* 008: the keys' set; 0x80 drawn by its caller */
	Sint32	x;		/* 00c: where the text is drawn */
	Sint32	y;		/* 010 */
	char	*str;		/* 014: the text, given and returned */
	Sint32	max;		/* 018: its length at most */
	Sint32	scroll;		/* 01c: the text's first letter shown */
	PLAYER_WORK *page_w;	/* 020: the keys' page */
	PLAYER_WORK *cursor_w;	/* 024: the cursor */
	Sint32	unk_28;
	PLAYER_WORK *mode_w;	/* 02c: the marks of the keys' mode */
	PLAYER_WORK *page_mark;	/* 030: the mark of the keys' page */
	PLAYER_WORK *kana_mark;	/* 034: the small kana's mark, or the kana mode's; 0 for none */
	PLAYER_WORK *mark_back;	/* 038: the mode marks' last, model 52, put out with them just behind */
	Uint32	sw[2];		/* 03c: the pad's keys held, and the frame before */
	Uint32	rep_sw;		/* 044: the key repeating */
	Uint8	rep_timer;	/* 048: its time to the next repeat, KB_REP on */
	Uint8	pad_on;		/* 049: the pad's cursor is shown */
	Uint8	kinds;		/* 04a: the sets of keys it may show */
	Uint8	mode;		/* 04b: the keys' mode: 3 its page, 4 full width, 8 kana typed as they are */
	Uint8	conv;		/* 04c: converting to kanji */
	Uint8	kana_pos;	/* 04d: the place typed at in the kana not decided */
	Uint8	blink;		/* 04e: the cursor's blink, 0 after each change */
	Uint8	cursor;		/* 04f: the key the cursor is on */
	Uint8	len;		/* 050: the place typed at in the text */
	Uint8	small_on;	/* 051: the small kana's mark is out */
	Uint8	key_timer;	/* 052: the keyboard's key's repeat, as rep_timer */
	Uint8	key[2];		/* 053: the keyboard's key down, and the frame before */
	Uint8	unk_55[3];
	Sint32	kouho_no;	/* 058: the conversion's candidate chosen (kkc_next, kkc_prev) */
	Sint32	conv_ret;	/* 05c: the converter's last answer (kkc_henkan, kkc_long): above 1, kb_kouho_next starts the choice again */
} KBD_WORK;
/* rep_timer's and key_timer's bit while a key repeats, and the frames to its first repeat and between the next */
#define KB_REP		0x80
#define KB_REP_FIRST	30
#define KB_REP_NEXT	4

typedef struct KBD_OBJ {	/* the keyboard's picture, from its work's unk_14 */
	KBD_WORK	*kw ;
} KBD_OBJ ;
#define KBD_OBJ_WK( w )	( ( KBD_OBJ * )&( w )->ef_w )

typedef struct KBD_POS {	/* a key's place */
	Sint16	x, y ;
} KBD_POS ;

static KBD_WORK kb_wk ;
static KBD_WORK *kb_w ;
static char kb_text[128] ;	/* the text typed */
static char kb_kana[128] ;	/* the kana not yet decided, two bytes a letter */
static char kb_yomi[128] ;	/* and in Shift-JIS */
static char kb_conv_done[128] ;	/* the part converted */
static char kb_conv[128] ;	/* the part being converted */
static char kb_rest[128] ;	/* the part still to convert */
static char kb_kouho_buf[128] ;	/* the conversion's choice */
static char unk_8C26900C[128] ;	/* unused */

void kbd_exit( void ) ;
int net_reset_ck( void ) ;
Sint32 kb_other_key( void ) ;
void kb_open( int x, int y, char *str, int max, int kind ) ;
Sint32 kb_main( void ) ;
void kb_wk_reset( void ) ;
int kb_pad_sw( Uint32 sw ) ;
void skb_main( void ) ;
void kb_soft_key( void ) ;
void kb_hard_rep( void ) ;
void kb_hard_key( void ) ;
int kb_alt_ck( void ) ;
int kb_shift_ck( void ) ;
int kb_ctrl_ck( void ) ;
int kb_page_get( void ) ;
void kb_page_set( int mode ) ;
int kb_zen_ck( void ) ;
void kb_zen_flip( void ) ;
int kb_kana_ck( void ) ;
void kb_kana_flip( void ) ;
void kb_kana_on( void ) ;
void kb_kana_off( void ) ;
int kb_char_w_end( char *s, int max ) ;
int kb_char_w( char *top, int pos ) ;
int kb_str_ins( char *s, char *ins, int pos, int max ) ;
int kb_kana_swap( char *tbl ) ;
void kb_str_cut( char *s, int n ) ;
int kb_str_del( char *s, int n ) ;
int kb_roma_kana( int kana, char *s ) ;
void kb_roma_last( int kana ) ;
void kb_kana_make( char *s, Uint8 *d ) ;
void kb_kouho_find( void ) ;
void cmd_mode_chg( void ) ;
void kb_page_next( void ) ;
void cmd_zenkaku( void ) ;
void cmd_hankaku( void ) ;
void cmd_han_zen( void ) ;
void kb_page_next_all( void ) ;
void kb_shut( void ) ;
void kb_henkan( void ) ;
void kb_kouho_next( void ) ;
void kb_part_fix( void ) ;
void kb_part_back( void ) ;
void kb_fix( void ) ;
void kb_small_key( void ) ;
void kb_dakuten_key( void ) ;
void kb_handakuten_key( void ) ;
void kb_del_char( void ) ;
void kb_bs_char( int a ) ;
void kb_char_key( void ) ;
void kb_hard_char( void ) ;
void kb_soft_char( void ) ;
void kb_enter( void ) ;
void kb_esc( void ) ;
void key_backspace( void ) ;
void kb_space( int a ) ;
void kb_dakuten( void ) ;
void kb_handakuten( void ) ;
void kb_zenhan_key( void ) ;
void kb_caps( void ) ;
void kb_f1( void ) ;
void kb_f2( void ) ;
void kb_f6( void ) ;
void kb_f7( void ) ;
void kb_home( void ) ;
void kb_delete( void ) ;
void kb_end( void ) ;
void kb_right( void ) ;
void kb_left( void ) ;
void kb_kana_key( void ) ;
void kb_henkan_key( void ) ;
void kb_muhenkan_key( void ) ;
void kb_disp( void ) ;
void skb_exec( void ) ;
void kb_keys_off( void ) ;
void kb_small_mark( void ) ;
void kb_small_mark_off( void ) ;
void kb_mode_mark( void ) ;
void kb_mode_mark_off( void ) ;
void kb_mark( PLAYER_WORK *w ) ;
void kb_frame( PLAYER_WORK *w ) ;
void kb_cursor( PLAYER_WORK *w ) ;
int kkc_init( void ) ;
int kkc_henkan( char *s, char *a, char *b ) ;
int kkc_prev( char *a, char *b ) ;
int kkc_next( char *a, char *b ) ;
int kkc_fix( char *s ) ;
int kkc_kouho_get( int no, char *d, char *a, char *b, int *n ) ;
int kkc_long( char *a, char *b ) ;
int kkc_short( char *a, char *b ) ;
int unk_8C059210( char *a, char *b ) ;
int unk_8C059220( char *a, char *b ) ;
int kkc_first( char *a, char *b ) ;
int kkc_cancel( char *a, char *b ) ;

KBD_POS kb_key_pos[74] = {	/* the keys' places */
	{ -81, -105 }, { -45, -105 }, { -9, -105 }, { 27, -105 }, { -126, -105 }, { 54, -105 },
	{ 72, -105 }, { 90, -105 }, { 108, -105 }, { 126, -105 }, { -126, -123 }, { -108, -123 },
	{ -90, -123 }, { -72, -123 }, { -54, -123 }, { -36, -123 }, { -18, -123 }, { 0, -123 },
	{ 18, -123 }, { 36, -123 }, { 54, -123 }, { 72, -123 }, { 90, -123 }, { 108, -123 },
	{ 126, -123 }, { -126, -141 }, { -108, -141 }, { -90, -141 }, { -72, -141 }, { -54, -141 },
	{ -36, -141 }, { -18, -141 }, { 0, -141 }, { 18, -141 }, { 36, -141 }, { 54, -141 },
	{ 72, -141 }, { 90, -141 }, { 117, -141 }, { -126, -159 }, { -108, -159 }, { -90, -159 },
	{ -72, -159 }, { -54, -159 }, { -36, -159 }, { -18, -159 }, { 0, -159 }, { 18, -159 },
	{ 36, -159 }, { 54, -159 }, { 72, -159 }, { 90, -159 }, { 108, -159 }, { 126, -159 },
	{ -126, -177 }, { -108, -177 }, { -90, -177 }, { -72, -177 }, { -54, -177 }, { -36, -177 },
	{ -18, -177 }, { 0, -177 }, { 18, -177 }, { 36, -177 }, { 54, -177 }, { 72, -177 },
	{ 90, -177 }, { 108, -177 }, { 126, -177 }, { -99, -195 }, { -27, -195 }, { -108, -105 },
	{ 36, -195 }, { 99, -195 },
} ;
Uint8 kb_key_move[74][4] = {	/* the key the cursor goes to from each, left, right, up and down */
	{ 71, 1, 69, 12 }, { 0, 2, 70, 14 }, { 1, 3, 70, 16 }, { 2, 5, 72, 18 }, { 9, 71, 69, 10 }, { 3, 6, 72, 20 },
	{ 5, 7, 73, 21 }, { 6, 8, 73, 22 }, { 7, 9, 73, 23 }, { 8, 4, 73, 24 }, { 24, 11, 4, 25 }, { 10, 12, 71, 26 },
	{ 11, 13, 0, 27 }, { 12, 14, 0, 28 }, { 13, 15, 1, 29 }, { 14, 16, 1, 30 }, { 15, 17, 2, 31 }, { 16, 18, 2, 32 },
	{ 17, 19, 3, 33 }, { 18, 20, 3, 34 }, { 19, 21, 5, 35 }, { 20, 22, 6, 36 }, { 21, 23, 7, 37 }, { 22, 24, 8, 38 },
	{ 23, 10, 9, 38 }, { 38, 26, 10, 39 }, { 25, 27, 11, 40 }, { 26, 28, 12, 41 }, { 27, 29, 13, 42 }, { 28, 30, 14, 43 },
	{ 29, 31, 15, 44 }, { 30, 32, 16, 45 }, { 31, 33, 17, 46 }, { 32, 34, 18, 47 }, { 33, 35, 19, 48 }, { 34, 36, 20, 49 },
	{ 35, 37, 21, 50 }, { 36, 38, 22, 51 }, { 37, 25, 23, 52 }, { 53, 40, 25, 54 }, { 39, 41, 26, 55 }, { 40, 42, 27, 56 },
	{ 41, 43, 28, 57 }, { 42, 44, 29, 58 }, { 43, 45, 30, 59 }, { 44, 46, 31, 60 }, { 45, 47, 32, 61 }, { 46, 48, 33, 62 },
	{ 47, 49, 34, 63 }, { 48, 50, 35, 64 }, { 49, 51, 36, 65 }, { 50, 52, 37, 66 }, { 51, 53, 38, 67 }, { 52, 39, 38, 68 },
	{ 68, 55, 39, 69 }, { 54, 56, 40, 69 }, { 55, 57, 41, 69 }, { 56, 58, 42, 69 }, { 57, 59, 43, 70 }, { 58, 60, 44, 70 },
	{ 59, 61, 45, 70 }, { 60, 62, 46, 70 }, { 61, 63, 47, 72 }, { 62, 64, 48, 72 }, { 63, 65, 49, 72 }, { 64, 66, 50, 73 },
	{ 65, 67, 51, 73 }, { 66, 68, 52, 73 }, { 67, 54, 53, 73 }, { 73, 70, 54, 4 }, { 69, 72, 58, 1 }, { 4, 0, 69, 11 },
	{ 70, 73, 62, 3 }, { 72, 69, 65, 6 },
} ;
char *kb_hard_kana_tbl[10] = {	/* by shift and page */
	"ろー　　ちこそしいはきくにまのりもみらせたすとかなひてさんつぬふあうえおやゆよわ　　　　　ほへ゛゜　むれけ　ねるめ",
	"ロー　　チコソシイハキクニマノリモミラセタストカナヒテサンツヌフアウエオヤユヨワ　　　　　ホヘ゛゜　ムレケ　ネルメ",
	"＼￥　　ＡＢＣＤＥＦＧＨＩＪＫＬＭＮＯＰＱＲＳＴＵＶＷＸＹＺ１２３４５６７８９０　　　　　－＾＠［　］；：　，．／",
	"＼￥　　ａｂｃｄｅｆｇｈｉｊｋｌｍｎｏｐｑｒｓｔｕｖｗｘｙｚ１２３４５６７８９０　　　　　－＾＠［　］；：　，．／",
	"｜￥　　a b c d e f g h i j k l m n o p q r s t u v w x y z １２３４５６７８９０　　　　　ー＾＠「　」；：　、。・",
	"｜￢　　　　　　ぃ　　　　　　　　　　『　　　　　　　　　っ　　ぁぅぇぉゃゅょを　　　　　￡々￠「　」』ヶ　、。・",
	"｜￢　　　　　　ィ　　　　　　　　　　『　　　　　　　　　ッ　　ァゥェォャュョヲ　　　　　￡々￠「　」』ヶ　、。・",
	"＿｜　　ａｂｃｄｅｆｇｈｉｊｋｌｍｎｏｐｑｒｓｔｕｖｗｘｙｚ！”＃＄％＆’（）～　　　　　＝～‘｛　｝＋＊　＜＞？",
	"＿｜　　ＡＢＣＤＥＦＧＨＩＪＫＬＭＮＯＰＱＲＳＴＵＶＷＸＹＺ！”＃＄％＆’（）～　　　　　＝～‘｛　｝＋＊　＜＞？",
	"＿｜　　A B C D E F G H I J K L M N O P Q R S T U V W X Y Z ！”＃＄％＆’（）～　　　　　＝～‘｛　｝＋＊　＜＞？",
} ;
char *kb_hard_alnum_tbl[4] = {	/* by shift and page */
	"\\\\  ABCDEFGHIJKLMNOPQRSTUVWXYZ1234567890     -^@[ ];: ,./",
	"\\\\  abcdefghijklmnopqrstuvwxyz1234567890     -^@[ ];: ,./",
	"_|  abcdefghijklmnopqrstuvwxyz!\"#$%&'()0     =~`{ }+* <>?",
	"_|  ABCDEFGHIJKLMNOPQRSTUVWXYZ!\"#$%&'()0     =~`{ }+* <>?",
} ;
char *kb_soft_kana_tbl[4] = {
	"あいうえおなにぬねのらりるれろかきくけこはひふへほわをん＃さしすせそまみむめもー！？「」たちつてとやゆよ゛゜、。～『』　",
	"アイウエオナニヌネノラリルレロカキクケコハヒフヘホワヲン＃サシスセソマミムメモー！？「」タチツテトヤユヨ゛゜、。～『』　",
	"１２３４５６７８９０＠，．；：ＡＢＣＤＥＦＧＨＩＪ／～＿＃ＫＬＭＮＯＰＱＲＳＴ・！？＜＞ＵＶＷＸＹＺ＋－＊＝％’”（）　",
	"１２３４５６７８９０＠，．；：ａｂｃｄｅｆｇｈｉｊ／～＿＃ｋｌｍｎｏｐｑｒｓｔ・！？＜＞ｕｖｗｘｙｚ＋－＊＝％’”（）　",
} ;
char *kb_soft_alnum_tbl[2] = {
	"1234567890@,.;:ABCDEFGHIJ/~_#KLMNOPQRST･!?<>UVWXYZ+-*=%'\"() ",
	"1234567890@,.;:abcdefghij/~_#klmnopqrst･!?<>uvwxyz+-*=%'\"() ",
} ;
char *kb_small_tbl = "あぁいぃうぅえぇおぉつっやゃゆゅよょアァイィウゥエェオォツッヤャユュヨョ" ;
char *kb_dakuten_tbl = "かがきぎくぐけげこごさざしじすずせぜそぞただちぢつづてでとどはばひびふぶへべほぼぱばぴびぷぶぺべぽぼカガキギクグケゲコゴサザシジスズセゼソゾタダチヂツヅテデトドハバヒビフブヘベホボパバピビプブペベポボウヴ" ;
char *kb_handakuten_tbl = "はぱひぴふぷへぺほぽハパヒピフプヘペホポばぱびぴぶぷべぺぼぽバパビピブプベペボポ" ;
char *kb_roma_tbl[232][3] = {	/* romaji and their kana, in hiragana and katakana */
	{ "a", "あ", "ア" },
	{ "i", "い", "イ" },
	{ "u", "う", "ウ" },
	{ "e", "え", "エ" },
	{ "o", "お", "オ" },
	{ "yi", "い", "イ" },
	{ "wu", "う", "ウ" },
	{ "la", "ぁ", "ァ" },
	{ "li", "ぃ", "ィ" },
	{ "lu", "ぅ", "ゥ" },
	{ "le", "ぇ", "ェ" },
	{ "lo", "ぉ", "ォ" },
	{ "xa", "ぁ", "ァ" },
	{ "xi", "ぃ", "ィ" },
	{ "xu", "ぅ", "ゥ" },
	{ "xe", "ぇ", "ェ" },
	{ "xo", "ぉ", "ォ" },
	{ "lyi", "ぃ", "ィ" },
	{ "lye", "ぇ", "ェ" },
	{ "xyi", "ぃ", "ィ" },
	{ "xye", "ぇ", "ェ" },
	{ "ye", "いぇ", "イェ" },
	{ "ka", "か", "カ" },
	{ "ki", "き", "キ" },
	{ "ku", "く", "ク" },
	{ "ke", "け", "ケ" },
	{ "ko", "こ", "コ" },
	{ "ca", "か", "カ" },
	{ "cu", "く", "ク" },
	{ "co", "こ", "コ" },
	{ "ga", "が", "ガ" },
	{ "gi", "ぎ", "ギ" },
	{ "gu", "ぐ", "グ" },
	{ "ge", "げ", "ゲ" },
	{ "go", "ご", "ゴ" },
	{ "kya", "きゃ", "キャ" },
	{ "kyi", "きぃ", "キィ" },
	{ "kyu", "きゅ", "キュ" },
	{ "kye", "きぇ", "キェ" },
	{ "kyo", "きょ", "キョ" },
	{ "qya", "くゃ", "クャ" },
	{ "qyu", "くゅ", "クュ" },
	{ "qyo", "くょ", "クョ" },
	{ "qa", "くぁ", "クァ" },
	{ "qi", "くぃ", "クィ" },
	{ "qe", "くぇ", "クェ" },
	{ "qo", "くぉ", "クォ" },
	{ "qyi", "くぃ", "クィ" },
	{ "qye", "くぇ", "クェ" },
	{ "gya", "ぎゃ", "ギャ" },
	{ "gyi", "ぎぃ", "ギィ" },
	{ "gyu", "ぎゅ", "ギュ" },
	{ "gye", "ぎぇ", "ギェ" },
	{ "gyo", "ぎょ", "ギョ" },
	{ "gwa", "ぐぁ", "グァ" },
	{ "gwi", "ぐぃ", "グィ" },
	{ "gwe", "ぐぇ", "グェ" },
	{ "gwo", "ぐぉ", "グォ" },
	{ "sa", "さ", "サ" },
	{ "si", "し", "シ" },
	{ "su", "す", "ス" },
	{ "se", "せ", "セ" },
	{ "so", "そ", "ソ" },
	{ "ci", "し", "シ" },
	{ "ce", "せ", "セ" },
	{ "za", "ざ", "ザ" },
	{ "zi", "じ", "ジ" },
	{ "zu", "ず", "ズ" },
	{ "ze", "ぜ", "ゼ" },
	{ "zo", "ぞ", "ゾ" },
	{ "ji", "じ", "ジ" },
	{ "shi", "し", "シ" },
	{ "sya", "しゃ", "シャ" },
	{ "syi", "しぃ", "シィ" },
	{ "syu", "しゅ", "シュ" },
	{ "sye", "しぇ", "シェ" },
	{ "syo", "しょ", "ショ" },
	{ "sha", "しゃ", "シャ" },
	{ "shu", "しゅ", "シュ" },
	{ "she", "しぇ", "シェ" },
	{ "sho", "しょ", "ショ" },
	{ "zya", "じゃ", "ジャ" },
	{ "zyi", "じぃ", "ジィ" },
	{ "zyu", "じゅ", "ジュ" },
	{ "zye", "じぇ", "ジェ" },
	{ "zyo", "じょ", "ジョ" },
	{ "ja", "じゃ", "ジャ" },
	{ "ju", "じゅ", "ジュ" },
	{ "je", "じぇ", "ジェ" },
	{ "jo", "じょ", "ジョ" },
	{ "jya", "じゃ", "ジャ" },
	{ "jyi", "じぃ", "ジィ" },
	{ "jyu", "じゅ", "ジュ" },
	{ "jye", "じぇ", "ジェ" },
	{ "jyo", "じょ", "ジョ" },
	{ "ta", "た", "タ" },
	{ "ti", "ち", "チ" },
	{ "tu", "つ", "ツ" },
	{ "te", "て", "テ" },
	{ "to", "と", "ト" },
	{ "chi", "ち", "チ" },
	{ "tsu", "つ", "ツ" },
	{ "ltu", "っ", "ッ" },
	{ "xtu", "っ", "ッ" },
	{ "da", "だ", "ダ" },
	{ "di", "ぢ", "ヂ" },
	{ "du", "づ", "ヅ" },
	{ "de", "で", "デ" },
	{ "do", "ど", "ド" },
	{ "tya", "ちゃ", "チャ" },
	{ "tyi", "ちぃ", "チィ" },
	{ "tyu", "ちゅ", "チュ" },
	{ "tye", "ちぇ", "チェ" },
	{ "tyo", "ちょ", "チョ" },
	{ "cha", "ちゃ", "チャ" },
	{ "chu", "ちゅ", "チュ" },
	{ "che", "ちぇ", "チェ" },
	{ "cho", "ちょ", "チョ" },
	{ "cya", "ちゃ", "チャ" },
	{ "cyi", "ちぃ", "チィ" },
	{ "cyu", "ちゅ", "チュ" },
	{ "cye", "ちぇ", "チェ" },
	{ "cyo", "ちょ", "チョ" },
	{ "tsa", "つぁ", "ツァ" },
	{ "tsi", "つぃ", "ツィ" },
	{ "tse", "つぇ", "ツェ" },
	{ "tso", "つぉ", "ツォ" },
	{ "tha", "てゃ", "テャ" },
	{ "thi", "てぃ", "ティ" },
	{ "thu", "てゅ", "テュ" },
	{ "the", "てぇ", "テェ" },
	{ "tho", "てょ", "テョ" },
	{ "dya", "ぢゃ", "ヂャ" },
	{ "dyi", "ぢぃ", "ヂィ" },
	{ "dyu", "ぢゅ", "ヂュ" },
	{ "dye", "ぢぇ", "ヂェ" },
	{ "dyo", "ぢょ", "ヂョ" },
	{ "dha", "でゃ", "デャ" },
	{ "dhi", "でぃ", "ディ" },
	{ "dhu", "でゅ", "デュ" },
	{ "dhe", "でぇ", "デェ" },
	{ "dho", "でょ", "デョ" },
	{ "na", "な", "ナ" },
	{ "ni", "に", "ニ" },
	{ "nu", "ぬ", "ヌ" },
	{ "ne", "ね", "ネ" },
	{ "no", "の", "ノ" },
	{ "nya", "にゃ", "ニャ" },
	{ "nyi", "にぃ", "ニィ" },
	{ "nyu", "にゅ", "ニュ" },
	{ "nye", "にぇ", "ニェ" },
	{ "nyo", "にょ", "ニョ" },
	{ "ha", "は", "ハ" },
	{ "hi", "ひ", "ヒ" },
	{ "hu", "ふ", "フ" },
	{ "he", "へ", "ヘ" },
	{ "ho", "ほ", "ホ" },
	{ "fu", "ふ", "フ" },
	{ "ba", "ば", "バ" },
	{ "bi", "び", "ビ" },
	{ "bu", "ぶ", "ブ" },
	{ "be", "べ", "ベ" },
	{ "bo", "ぼ", "ボ" },
	{ "pa", "ぱ", "パ" },
	{ "pi", "ぴ", "ピ" },
	{ "pu", "ぷ", "プ" },
	{ "pe", "ぺ", "ペ" },
	{ "po", "ぽ", "ポ" },
	{ "hya", "ひゃ", "ヒャ" },
	{ "hyi", "ひぃ", "ヒィ" },
	{ "hyu", "ひゅ", "ヒュ" },
	{ "hye", "ひぇ", "ヒェ" },
	{ "hyo", "ひょ", "ヒョ" },
	{ "fya", "ふゃ", "フャ" },
	{ "fyu", "ふゅ", "フュ" },
	{ "fyo", "ふょ", "フョ" },
	{ "fa", "ふぁ", "ファ" },
	{ "fi", "ふぃ", "フィ" },
	{ "fe", "ふぇ", "フェ" },
	{ "fo", "ふぉ", "フォ" },
	{ "fyi", "ふぃ", "フィ" },
	{ "fye", "ふぇ", "フェ" },
	{ "bya", "びゃ", "ビャ" },
	{ "byi", "びぃ", "ビィ" },
	{ "byu", "びゅ", "ビュ" },
	{ "bye", "びぇ", "ビェ" },
	{ "byo", "びょ", "ビョ" },
	{ "va", "ヴぁ", "ヴァ" },
	{ "vi", "ヴぃ", "ヴィ" },
	{ "vu", "ヴ", "ヴ" },
	{ "ve", "ヴぇ", "ヴェ" },
	{ "vo", "ヴぉ", "ヴォ" },
	{ "pya", "ぴゃ", "ピャ" },
	{ "pyi", "ぴぃ", "ピィ" },
	{ "pyu", "ぴゅ", "ピュ" },
	{ "pye", "ぴぇ", "ピェ" },
	{ "pyo", "ぴょ", "ピョ" },
	{ "ma", "ま", "マ" },
	{ "mi", "み", "ミ" },
	{ "mu", "む", "ム" },
	{ "me", "め", "メ" },
	{ "mo", "も", "モ" },
	{ "mya", "みゃ", "ミャ" },
	{ "myi", "みぃ", "ミィ" },
	{ "myu", "みゅ", "ミュ" },
	{ "mye", "みぇ", "ミェ" },
	{ "myo", "みょ", "ミョ" },
	{ "ya", "や", "ヤ" },
	{ "yu", "ゆ", "ユ" },
	{ "yo", "よ", "ヨ" },
	{ "lya", "ゃ", "ャ" },
	{ "lyu", "ゅ", "ュ" },
	{ "lyo", "ょ", "ョ" },
	{ "xya", "ゃ", "ャ" },
	{ "xyu", "ゅ", "ュ" },
	{ "xyo", "ょ", "ョ" },
	{ "ra", "ら", "ラ" },
	{ "ri", "り", "リ" },
	{ "ru", "る", "ル" },
	{ "re", "れ", "レ" },
	{ "ro", "ろ", "ロ" },
	{ "rya", "りゃ", "リャ" },
	{ "ryi", "りぃ", "リィ" },
	{ "ryu", "りゅ", "リュ" },
	{ "rye", "りぇ", "リェ" },
	{ "ryo", "りょ", "リョ" },
	{ "wa", "わ", "ワ" },
	{ "wi", "うぃ", "ウィ" },
	{ "we", "うぇ", "ウェ" },
	{ "wo", "を", "ヲ" },
	{ "nn", "ん", "ン" },
	{ "xn", "ん", "ン" },
} ;
char *kb_ng_words[26] = {	/* the words it won't take */
	"おめこ　　　　　",
	"おめコ　　　　　",
	"おメコ　　　　　",
	"おメこ　　　　　",
	"オメコ　　　　　",
	"オめこ　　　　　",
	"オめコ　　　　　",
	"オメこ　　　　　",
	"おまんこ　　　　",
	"おまんコ　　　　",
	"おまンコ　　　　",
	"おまンこ　　　　",
	"おマんこ　　　　",
	"おマんコ　　　　",
	"おマンコ　　　　",
	"おマンこ　　　　",
	"オまんこ　　　　",
	"オまんコ　　　　",
	"オまンコ　　　　",
	"オまンこ　　　　",
	"オマんこ　　　　",
	"オマんコ　　　　",
	"オマンコ　　　　",
	"オマンこ　　　　",
	"ＳＥＸ　　　　　",
	"",
} ;
char *kb_num_chars = "0123456789-" ;
char *kb_n_kana[2] = { "ん", "ン" } ;

/* the keyboard shut from outside */
void kbd_exit( void )
{
	if( net_kbd_open != 0 ){
		net_kbd_open = 0 ;
		kb_wk.result = -1 ;
	}
}

/* the network game's reset: Ctrl, Alt and Delete on the keyboard while the network game's menus run */
int net_reset_ck( void )
{
	if( Sys->home_mode != HOME_NETWORK || net_w.r_no[0] != 1 || !kb_alt_ck() || !kb_ctrl_ck()
	 || net_kbd.key != PDD_KEYUS_DEL ) return 0 ;
	return 1 ;
}

/* any key but the keyboard's own keys, or the pad's Y button */
Sint32 kb_other_key( void )
{
	Uint8 key ;

	if( net_trg_ck( KEY_MP ) ) return 1 ;
	key = net_kbd.key ;
	if( key < PDD_KEYUS_A || key >= PDD_KEYUS_F1 && key <= PDD_KEYUS_PAUSE || key >= PDD_KEYUS_PAD_NUMLOCK && key <= KB_PAD_LAST ) return 0 ;
	if( key >= KB_CODES ) return 0 ;
	switch( key ){
	case PDD_KEYUS_ESC :
	case PDD_KEYUS_BACKSPACE :
	case PDD_KEYUS_TAB :
	case PDD_KEYUS_BSLASH :
	case KB_ZENHAN :
	case PDD_KEYUS_CAPSLOCK :
	case PDD_KEYUS_INSERT :
	case PDD_KEYUS_HOME :
	case PDD_KEYUS_PGUP :
	case PDD_KEYUS_DEL :
	case PDD_KEYUS_END :
	case PDD_KEYUS_PGDN :
	case PDD_KEYUS_RIGHT :
	case PDD_KEYUS_LEFT :
	case PDD_KEYUS_DOWN :
	case PDD_KEYUS_UP :
	case KB_KANA :
	case KB_HENKAN :
	case KB_MUHENKAN :
		return 0 ;
	}
	return 1 ;
}

/* the keyboard opened on str, at x, y, for a text of max at most, its keys' set kind */
void kb_open( int x, int y, char *str, int max, int kind )
{
	PLAYER_WORK *w ;

	kb_w = &kb_wk ;
	memset( &kb_wk, 0, sizeof( kb_wk ) ) ;
	kb_w->sw[0] = net_pad[0].on ;
	kb_w->key[0] = net_kbd.now ;
	kb_w->kind = kind ;
	if( max > 127 ) max = 127 ;
	kb_w->x = x ;
	kb_w->y = y ;
	kb_w->str = str ;
	kb_w->max = max ;
	memset( kb_conv, 0, sizeof( kb_conv ) ) ;
	memset( kb_rest, 0, sizeof( kb_rest ) ) ;
	if( !( kind & 0x80 ) ){
		w = tk_eff_set( 1, 7, kb_frame ) ;
		KBD_OBJ_WK( w )->kw = kb_w ;
		w->pos.x = ( Float )x ;
		w->pos.y = ( Float )y ;
		w->pos.z = 4.8f ;
		kb_w->x = x + 140 ;
		kb_w->y = y + 228 ;
	}
	kb_w->cursor = 4 ;
	switch( kb_w->kind & ~0x80 ){
	default :
	case 3 :
		kb_w->kinds = 1 ;
	case 0 :
		kb_w->mode = 4 ;
		break ;
	case 5 :
		kb_w->kinds = 10 ;
		kb_w->mode = 2 ;
		break ;
	case 6 :
		kb_w->kinds = 50 ;
		kb_w->mode = 2 ;
		break ;
	case 4 :
		kb_w->kinds = 6 ;
		kb_w->mode = 2 ;
		break ;
	case 1 :
	case 2 :
		kb_w->kinds = 2 ;
		kb_w->mode = 3 ;
		break ;
	case 7 :
		kb_w->kinds = 98 ;
		kb_w->mode = 3 ;
		break ;
	}
	skb_exec() ;
	memset( kb_text, 0, sizeof( kb_text ) ) ;
	memset( kb_kana, 0, sizeof( kb_kana ) ) ;
	strcpy( kb_text, kb_w->str ) ;
	kb_w->len = strlen( kb_text ) ;
	kkc_init() ;
	net_kbd_open = 1 ;
}

/* the keyboard's frame: 0 while it is typed in, then 1 with the text decided or -1 shut */
Sint32 kb_main( void )
{
	kb_hard_rep() ;
	skb_main() ;
	if( kb_w->result == 0 ) kb_disp() ;
	if( kb_w->result == 1 ) strcpy( kb_w->str, kb_text ) ;
	if( kb_w->result != 0 ) net_kbd_open = 0 ;
	return kb_w->result ;
}

/* the keyboard's works set again, if it is open */
void kb_wk_reset( void )
{
	PLAYER_WORK *w ;

	if( net_kbd_open == 0 ) return ;
	if( !( kb_w->kind & 0x80 ) ){
		w = tk_eff_set( 1, 7, kb_frame ) ;
		KBD_OBJ_WK( w )->kw = kb_w ;
		w->pos.x = ( Float )( kb_w->x - 144 ) ;
		w->pos.y = ( Float )( kb_w->y - 228 ) ;
	}
	skb_exec() ;
	if( kb_w->small_on != 0 ) kb_small_mark() ;
}

/* the pad's key sw pressed, or repeating */
int kb_pad_sw( Uint32 sw )
{
	KBD_WORK *kw ;
	Uint32 on, trg ;

	trg = ~kb_w->sw[1] & kb_w->sw[0] ;
	kw = kb_w ;
	on = kb_w->sw[0] ;
	if( trg != 0 ) kw->rep_timer = 0 ;
	if( on & sw ){
		if( !( kb_w->rep_timer & KB_REP ) ){
			if( trg & sw ){
				kb_w->rep_timer = KB_REP + KB_REP_FIRST ;
				kb_w->rep_sw = sw ;
				return 1 ;
			}
			return 0 ;
		}
		if( sw != kb_w->rep_sw ) return 0 ;
		if( -- kb_w->rep_timer == KB_REP ){
			kb_w->rep_timer = KB_REP + KB_REP_NEXT ;
			return 1 ;
		}
		return 0 ;
	}
	if( sw == kb_w->rep_sw ){
		kb_w->rep_sw = 0 ;
		kb_w->rep_timer = 0 ;
	}
	return 0 ;
}

/* the pad's keys on the keyboard */
void skb_main( void )
{
	int dir ;

	kb_w->sw[1] = kb_w->sw[0] ;
	kb_w->sw[0] = net_pad[0].on ;
	if( kb_w->pad_on == 0 && kb_pad_sw( 0x877f ) ){
		kb_mode_mark_off() ;
		skb_exec() ;
		return ;
	}
	else if( kb_pad_sw( 16 ) ){
		kb_soft_key() ;
		return ;
	}
	if( kb_pad_sw( 32 ) ){
		kb_bs_char( 0 ) ;
		Sound_Heart_SYSTEM( 0, 0x9c ) ;
	}
	else {
		if( kb_pad_sw( 0x100 ) ){
			kb_space( 1 ) ;
			Sound_Heart_SYSTEM( 0, 0x9b ) ;
			return ;
		}
		if( kb_pad_sw( 0x200 ) ){
			if( kb_kana[0] != 0 ){
				kb_fix() ;
				if( 0 ) kb_fix() ;	/* left out of the build */
				Sound_Heart_SYSTEM( 0, 0x9b ) ;
				return ;
			}
			else {
				kb_w->result = 1 ;
				Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			}
		}
		else if( kb_pad_sw( 0x400 ) ){
			if( !( port_peri[0]->support & ( PDD_DGT_TC | PDD_DGT_TZ ) ) ) cmd_han_zen() ;
			else kb_page_next_all() ;
			Sound_Heart_SYSTEM( 0, 0x9b ) ;
			return ;
		}
		else if( kb_pad_sw( 64 ) ){
			kb_page_next() ;
			Sound_Heart_SYSTEM( 0, 0x9b ) ;
			return ;
		}
		else {
			if( kb_pad_sw( 4 ) ) dir = 0 ;
			else if( kb_pad_sw( 8 ) ) dir = 1 ;
			else if( kb_pad_sw( 1 ) ) dir = 2 ;
			else if( kb_pad_sw( 2 ) ) dir = 3 ;
			else return ;
			kb_w->cursor = kb_key_move[kb_w->cursor][dir] ;
			kb_keys_off() ;
			skb_exec() ;
			Sound_Heart_SYSTEM( 0, 0x9a ) ;
			return ;
		}
	}
}

/* the key under the cursor pressed */
void kb_soft_key( void )
{
	switch( kb_w->cursor ){
	case 0 :
	case 1 :
	case 2 :
	case 3 :
		cmd_mode_chg() ;
		break ;
	case 4 :
		cmd_zenkaku() ;
		break ;
	case 71 :
		cmd_hankaku() ;
		break ;
	case 5 :
		kb_left() ;
		break ;
	case 6 :
		kb_right() ;
		break ;
	case 7 :
		kb_part_back() ;
		break ;
	case 8 :
		kb_part_fix() ;
		break ;
	case 9 :
		kb_shut() ;
		break ;
	case 38 :
		kb_small_key() ;
		break ;
	case 62 :
		kb_dakuten_key() ;
		break ;
	case 63 :
		kb_handakuten_key() ;
		break ;
	case 69 :
		kb_space( 0 ) ;
		break ;
	case 70 :
		kb_enter() ;
		break ;
	case 72 :
		kb_del_char() ;
		break ;
	case 73 :
		kb_bs_char( 1 ) ;
		break ;
	default :
		kb_char_key() ;
		break ;
	}
	if( kb_w->cursor == 9 || kb_w->cursor == 70 && kb_w->result != 0 ) Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
	else Sound_Heart_SYSTEM( 0, 0x9b ) ;
}

/* the Dreamcast keyboard's key, repeated as the pad's are */
void kb_hard_rep( void )
{
	kb_w->key[1] = kb_w->key[0] ;
	kb_w->key[0] = net_kbd.now ;
	if( !( kb_w->key_timer & KB_REP ) ){
	new :
		if( kb_w->key[0] == 0 || kb_w->key[0] == kb_w->key[1] ) return ;
		kb_w->key_timer = KB_REP + KB_REP_FIRST ;
		kb_hard_key() ;
	}
	else if( kb_w->key[0] == kb_w->key[1] ){
		if( -- kb_w->key_timer != KB_REP ) return ;
		kb_w->key_timer = KB_REP + KB_REP_NEXT ;
		kb_hard_key() ;
	}
	else {
		kb_w->key_timer = 0 ;
		goto new ;
	}
}

/* the Dreamcast keyboard's key on the keyboard */
void kb_hard_key( void )
{
	Uint8 key ;

	if( kb_w->pad_on != 0 ){
		kb_small_mark_off() ;
		kb_keys_off() ;
		kb_mode_mark() ;
	}
	key = kb_w->key[0] ;
	if( key < PDD_KEYUS_A || key >= PDD_KEYUS_F8 && key <= PDD_KEYUS_PAUSE || key >= PDD_KEYUS_PAD_NUMLOCK && key <= KB_PAD_LAST ) return ;
	if( key >= KB_CODES ) return ;
	switch( key ){
	case PDD_KEYUS_BSLASH :
	case PDD_KEYUS_F3 :
	case PDD_KEYUS_F4 :
	case PDD_KEYUS_F5 :
	case PDD_KEYUS_INSERT :
	case PDD_KEYUS_PGUP :
	case PDD_KEYUS_PGDN :
		return ;
	case PDD_KEYUS_RETURN :
		kb_enter() ;
		break ;
	case PDD_KEYUS_ESC :
		kb_esc() ;
		break ;
	case PDD_KEYUS_BACKSPACE :
		key_backspace() ;
		break ;
	case PDD_KEYUS_SPACE :
		kb_space( 0 ) ;
		break ;
	case KB_DAKUTEN :
		kb_dakuten() ;
		break ;
	case KB_HANDAKUTEN :
		kb_handakuten() ;
		break ;
	case KB_ZENHAN :
		kb_zenhan_key() ;
		break ;
	case PDD_KEYUS_CAPSLOCK :
		kb_caps() ;
		break ;
	case PDD_KEYUS_F1 :
		kb_f1() ;
		break ;
	case PDD_KEYUS_F2 :
		kb_f2() ;
		break ;
	case PDD_KEYUS_F6 :
		kb_f6() ;
		break ;
	case PDD_KEYUS_F7 :
		kb_f7() ;
		break ;
	case PDD_KEYUS_HOME :
		kb_home() ;
		break ;
	case PDD_KEYUS_DEL :
		kb_delete() ;
		break ;
	case PDD_KEYUS_END :
		kb_end() ;
		break ;
	case PDD_KEYUS_RIGHT :
		kb_right() ;
		break ;
	case PDD_KEYUS_LEFT :
		kb_left() ;
		break ;
	case PDD_KEYUS_DOWN :
		kb_part_fix() ;
		break ;
	case PDD_KEYUS_UP :
		kb_part_back() ;
		break ;
	case KB_KANA :
		kb_kana_key() ;
		break ;
	case KB_HENKAN :
		kb_henkan_key() ;
		break ;
	case KB_MUHENKAN :
		kb_muhenkan_key() ;
		break ;
	default :
		kb_char_key() ;
		break ;
	}
	if( key == PDD_KEYUS_ESC || key == PDD_KEYUS_RETURN && kb_w->result != 0 ) Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
	else Sound_Heart_SYSTEM( 0, 0x9b ) ;
}

/* the keyboard's Alt keys held */
int kb_alt_ck( void )
{
	return net_kbd.shift & KB_ALT ;
}

/* its Shift keys, and its Ctrl keys */
int kb_shift_ck( void )
{
	return net_kbd.shift & KB_SHIFT ;
}

int kb_ctrl_ck( void )
{
	return net_kbd.shift & KB_CTRL ;
}

/* the keys' page */
int kb_page_get( void )
{
	return kb_w->mode & 3 ;
}

void kb_page_set( int mode )
{
	kb_w->mode &= 12 ;
	kb_w->mode |= mode ;
}

/* full width */
int kb_zen_ck( void )
{
	return kb_w->mode & 4 ;
}

void kb_zen_flip( void )
{
	kb_w->mode ^= 4 ;
}

/* kana typed as they are, not by romaji */
int kb_kana_ck( void )
{
	return kb_w->mode & 8 ;
}

void kb_kana_flip( void )
{
	kb_w->mode ^= 8 ;
}

void kb_kana_on( void )
{
	kb_w->mode |= 8 ;
}

void kb_kana_off( void )
{
	kb_w->mode &= 0xf7 ;
}

/* the width of the letter that ends at max in s */
int kb_char_w_end( char *s, int max )
{
	int i, n, w ;

	w = 0 ;
	n = 0 ;
	while( *s && n < max ){
		w = SJIS_1ST( ( Uint8 )*s ) ? 2 : 1 ;
		n += w ;
		for( i = 0 ; i < w ; i++ ) s++ ;
	}
	return w ;
}

/* the width of the letter at pos in s, 0 if s is empty, -1 if pos is inside a letter */
int kb_char_w( char *top, int pos )
{
	char *s ;
	int n, w ;

	s = top ;
	if( !strlen( s ) ) return 0 ;
	n = 0 ;
	while( *s && n < pos ){
		w = SJIS_1ST( ( Uint8 )*s ) ? 2 : 1 ;
		n += w ;
		s += w ;
	}
	if( n > pos ) return -1 ;
	return SJIS_1ST( ( Uint8 )top[pos] ) ? 2 : 1 ;
}

/* ins put into s at pos, as much of it as max takes; its length */
int kb_str_ins( char *s, char *ins, int pos, int max )
{
	char tmp[128] ;
	int len, n ;

	len = strlen( s ) ;
	n = strlen( ins ) + len ;
	if( n > max ){
		n = ( max - len ) / 2 * 2 ;
		ins[n] = 0 ;
	}
	strcpy( tmp, s + pos ) ;
	s[pos] = 0 ;
	strcat( s, ins ) ;
	strcat( s, tmp ) ;
	return strlen( ins ) ;
}

/* the kana before the place typed at swapped for its pair in tbl */
int kb_kana_swap( char *tbl )
{
	char *p ;
	Uint16 c, code ;
	Uint8 i, n ;

	if( kb_w->kana_pos < 2 ) return 0 ;
	p = &kb_kana[kb_w->kana_pos - 2] ;
	c = ( Uint8 )p[0] << 8 | ( Uint8 )p[1] ;
	n = ( int )strlen( tbl ) / 4 ;
	for( i = 0 ; i < n ; i++, tbl += 2 ){
		code = ( Uint8 )*tbl++ << 8 ;
		code |= ( Uint8 )*tbl++ ;
		if( code == c ){
			*p++ = *tbl++ ;
			*p = *tbl ;
			kb_w->blink = 0 ;
			return 1 ;
		}
	}
	return 0 ;
}

/* s cut at n */
void kb_str_cut( char *s, int n )
{
	if( ( int )strlen( s ) > n ){
		s[n] = 0 ;
		kb_w->blink = 0 ;
	}
}

/* the n bytes at s's start taken out */
int kb_str_del( char *s, int n )
{
	if( n == 0 ) return 0 ;
	s[0] = 0 ;
	strcat( s, s + n ) ;
	kb_w->blink = 0 ;
	return n ;
}

/* the romaji in s, the last typed, made kana */
int kb_roma_kana( int kana, char *s )
{
	char buf[8] ;
	char *p, *d, *k, *roma ;
	int i, n, len ;

	n = strlen( s ) ;
	if( n == 0 ) return 0 ;
	for( d = buf, p = s ; *p != 0 ; d++, p++ ){
		if( SJIS_1ST( ( Uint8 )*p ) ) return 0 ;
		*d = *p++ ;
		if( ( Uint8 )*d >= 'A' && ( Uint8 )*d <= 'Z' ) *d += 32 ;
	}
	*d = 0 ;
	len = strlen( buf ) ;
	i = 0 ;
	for( ; i < 232 ; i++ ){
		roma = kb_roma_tbl[i][0] ;
		if( strlen( roma ) != len ) continue ;
		if( strncmp( buf, roma, len ) ) continue ;
		kb_kana[kb_w->kana_pos - n] = 0 ;
		k = kb_roma_tbl[i][kana + 1] ;
		strcat( kb_kana, k ) ;
		strcat( kb_kana, kb_kana + kb_w->kana_pos ) ;
		if( !strncmp( s, s - 2, 2 ) ) strncpy( &kb_kana[kb_w->kana_pos - n - 2], !kana ? "っ" : "ッ", 2 ) ;
		kb_w->kana_pos -= n - strlen( k ) ;
		return 1 ;
	}
	return 0 ;
}

/* the kana typed last made from their romaji */
void kb_roma_last( int kana )
{
	char buf[10] ;
	int i ;

	memset( buf, 0, sizeof( buf ) ) ;
	i = 8 - kb_w->kana_pos ;
	if( i < 0 ) i = 0 ;
	strncpy( buf + i, &kb_kana[kb_w->kana_pos + i - 8], 8 - i ) ;
	if( kb_roma_kana( kana, buf + 2 ) ) return ;
	if( kb_roma_kana( kana, buf + 4 ) ) return ;
	if( kb_roma_kana( kana, buf + 6 ) ) return ;
	if( ( Uint8 )buf[4] == 'N' || ( Uint8 )buf[4] == 'n' ){
		if( ( Uint8 )buf[6] != 'Y' && ( Uint8 )buf[6] != 'y' ) strncpy( &kb_kana[kb_w->kana_pos - 4], kb_n_kana[kana], 2 ) ;
	}
}

/* the kana not decided, two bytes a letter, made Shift-JIS */
void kb_kana_make( char *s, Uint8 *d )
{
	Uint8 c ;

	while( ( c = *s++ ) != 0 ){
		if( c >= 'A' && c <= 'Z' ){
			*d++ = 0x82 ;
			*d++ = c + 31 ;
			s++ ;
		}
		else if( c >= 'a' && c <= 'z' ){
			*d++ = 0x82 ;
			*d++ = c + 32 ;
			s++ ;
		}
		else {
			*d++ = c ;
			*d++ = *s++ ;
		}
	}
	*d = 0 ;
}

/* the conversion's choice found again */
void kb_kouho_find( void )
{
	char buf[128] ;

	strcpy( buf, kb_conv ) ;
	kkc_first( kb_conv, kb_rest ) ;
	for( ;; ){
		kb_w->kouho_no = kkc_next( kb_conv, kb_rest ) ;
		if( strcmp( kb_conv, buf ) == 0 ) break ;
		if( kb_w->kouho_no == 0 ) break ;
	}
}

/* the keys' page chosen with the cursor */
void cmd_mode_chg( void )
{
	int mode ;

	mode = kb_page_get() ;
	if( mode == kb_w->cursor ) return ;
	switch( kb_w->cursor ){
	case 0 :
	case 1 :
		if( kb_w->kinds & 2 ) return ;
		kb_w->mode = kb_w->cursor | 4 ;
		break ;
	case 3 :
		if( kb_w->kinds & 92 ) return ;
	case 2 :
		if( kb_w->kinds & 32 ) return ;
		kb_w->mode &= 4 ;
		kb_w->mode |= kb_w->cursor ;
		break ;
	}
	kb_small_mark_off() ;
	kb_keys_off() ;
	skb_exec() ;
}

/* the next page */
void kb_page_next( void )
{
	int mode ;

	mode = kb_page_get() ;
	switch( mode ){
	case 0 :
		kb_page_set( 1 ) ;
		break ;
	case 1 :
		kb_page_set( 2 ) ;
		break ;
	case 2 :
		if( kb_w->kinds & 92 ) return ;
		kb_page_set( 3 ) ;
		break ;
	case 3 :
		if( !kb_zen_ck() ) kb_page_set( 2 ) ;
		else kb_page_set( 0 ) ;
		break ;
	}
	kb_small_mark_off() ;
	kb_keys_off() ;
	skb_exec() ;
}

/* full width */
void cmd_zenkaku( void )
{
	if( kb_w->kinds & 2 ) return ;
	if( kb_zen_ck() ) return ;
	kb_zen_flip() ;
	kb_page_set( 0 ) ;
	kb_keys_off() ;
	skb_exec() ;
}

/* half width */
void cmd_hankaku( void )
{
	if( kb_w->kinds & 1 ) return ;
	if( !kb_zen_ck() ) return ;
	if( kb_kana[0] != 0 ) kb_fix() ;
	kb_zen_flip() ;
	if( kb_page_get() < 2 ) kb_page_set( 3 ) ;
	kb_keys_off() ;
	skb_exec() ;
}

/* full and half width swapped */
void cmd_han_zen( void )
{
	if( kb_w->kinds & 3 ) return ;
	if( !kb_zen_ck() ){
		kb_zen_flip() ;
		kb_page_set( 0 ) ;
	}
	else {
		if( kb_kana[0] ) kb_fix() ;
		kb_zen_flip() ;
		kb_page_set( 3 ) ;
	}
	if( kb_w->small_on ) kb_small_mark_off() ;
	kb_keys_off() ;
	skb_exec() ;
}

/* the next page, through both widths */
void kb_page_next_all( void )
{
	int mode ;

	mode = kb_page_get() ;
	if( kb_zen_ck() ){
		switch( mode ){
		case 0 :
			kb_page_set( 1 ) ;
			break ;
		case 1 :
			kb_page_set( 2 ) ;
			break ;
		case 2 :
			if( kb_w->kinds & 92 ) return ;
			kb_page_set( 3 ) ;
			break ;
		case 3 :
			if( kb_w->kinds & 3 ) kb_page_set( 0 ) ;
			else {
				if( kb_kana[0] ) kb_fix() ;
				kb_page_set( 2 ) ;
				kb_zen_flip() ;
			}
			break ;
		}
	}
	else {
		switch( mode ){
		case 2 :
			if( kb_w->kinds & 92 ) return ;
			kb_page_set( 3 ) ;
			break ;
		case 3 :
			if( kb_w->kinds & 3 ) kb_page_set( 2 ) ;
			else {
				kb_page_set( 0 ) ;
				kb_zen_flip() ;
			}
			break ;
		}
	}
	kb_small_mark_off() ;
	kb_keys_off() ;
	skb_exec() ;
}

/* shut */
void kb_shut( void )
{
	kb_w->result = -1 ;
}

/* the conversion to kanji started */
void kb_henkan( void )
{
	char *p ;
	char c, n ;

	p = kb_kana ;
	while( *p ){
		n = p[0] ;
		c = p[2] ;
		if( ( ( Uint8 )n == 'N' || ( Uint8 )n == 'n' ) && ( Uint8 )c != 'Y' && ( Uint8 )c != 'y' ) strncpy( p, kb_n_kana[( Uint8 )p[1] - 1], 2 ) ;
		p += 2 ;
	}
	kb_kana_make( kb_kana, ( Uint8 * )kb_yomi ) ;
	kb_w->conv_ret = kkc_henkan( kb_yomi, kb_conv, kb_rest ) ;
	kb_kouho_find() ;
	kb_conv_done[0] = 0 ;
	kb_w->conv = 1 ;
}

/* the conversion's next choice */
void kb_kouho_next( void )
{
	KBD_WORK *kw ;

	kw = kb_w ;
	if( kw->conv_ret > 1 ){
		kkc_cancel( kb_conv, kb_rest ) ;
		kb_kouho_find() ;
	}
	else if( kw->kouho_no == 1 ) kw->kouho_no = kkc_next( kb_conv, kb_rest ) ;
}

/* the part being converted decided */
void kb_part_fix( void )
{
	int n, m ;

	if( kb_w->conv == 0 ) return ;
	if( kb_rest[0] == 0 ) return ;
	kkc_kouho_get( kb_w->kouho_no, kb_kouho_buf, kb_conv, kb_rest, &n ) ;
	unk_8C059210( kb_conv, kb_rest ) ;
	m = unk_8C059220( kb_conv, kb_rest ) ;
	kb_w->conv_ret = m ;
	kb_kouho_find() ;
	strcat( kb_conv_done, kb_kouho_buf ) ;
}

/* the part converted taken back */
void kb_part_back( void )
{
	int n, len, m ;

	if( kb_w->conv == 0 ) return ;
	if( kb_conv_done[0] == 0 ) return ;
	kkc_kouho_get( kb_w->kouho_no, kb_kouho_buf, kb_conv, kb_rest, &n ) ;
	unk_8C059210( kb_conv, kb_rest ) ;
	m = unk_8C059210( kb_conv, kb_rest ) ;
	kb_w->conv_ret = m ;
	kb_kouho_find() ;
	if( m != 0 ){
		len = strlen( kb_conv_done ) ;
		kb_conv_done[len - ( int )strlen( kb_conv )] = 0 ;
	}
}

/* the kana, or their conversion, decided into the text */
void kb_fix( void )
{
	int n ;
	char *p ;

	p = kb_kana ;
	if( *p == 0 ) return ;
	kb_kana_make( p, ( Uint8 * )kb_yomi ) ;
	if( kb_w->conv != 0 ){
		kkc_fix( kb_yomi ) ;
		kb_w->conv = 0 ;
	}
	n = kb_str_ins( kb_text, kb_yomi, kb_w->len, kb_w->max ) ;
	memset( kb_kana, 0, sizeof( kb_kana ) ) ;
	kb_w->len += n ;
	kb_w->kana_pos = 0 ;
	kb_w->blink = 0 ;
	kb_small_mark_off() ;
}

/* the small kana's key */
void kb_small_key( void )
{
	if( kb_w->conv != 0 ) return ;
	if( kb_page_get() <= 1 ){
		if( kb_w->small_on == 0 ) kb_small_mark() ;
		else kb_small_mark_off() ;
	}
	else kb_char_key() ;
}

/* the dakuten's key */
void kb_dakuten_key( void )
{
	if( kb_w->conv != 0 ) return ;
	if( kb_page_get() > 1 || !kb_kana_swap( kb_dakuten_tbl ) ) kb_char_key() ;
	else kb_small_mark_off() ;
}

/* the handakuten's key */
void kb_handakuten_key( void )
{
	if( kb_w->conv != 0 ) return ;
	if( kb_page_get() > 1 || !kb_kana_swap( kb_handakuten_tbl ) ) kb_char_key() ;
	else kb_small_mark_off() ;
}

/* the letter at the place typed at taken out */
void kb_del_char( void )
{
	char *s ;
	int pos, n ;

	if( kb_w->conv != 0 ) return ;
	if( kb_kana[0] != 0 ){
		s = kb_kana ;
		pos = kb_w->kana_pos ;
		n = 2 ;
	}
	else {
		s = kb_text ;
		pos = kb_w->len ;
		n = kb_char_w( s, pos ) ;
	}
	if( ( int )strlen( s ) <= pos || n == 0 ) return ;
	s[pos] = 0 ;
	strcat( &s[pos], &s[pos + n] ) ;
	kb_w->blink = 0 ;
	kb_small_mark_off() ;
}

/* the letter before the place typed at taken out */
void kb_bs_char( int a )
{
	char *s ;
	int pos, n ;

	if( kb_w->conv == 0 ){
		if( kb_kana[0] != 0 ){
			s = kb_kana ;
			pos = kb_w->kana_pos ;
			if( pos == 0 ) return ;
			*( s + pos - 2 ) = 0 ;
			strcat( s, s + pos ) ;
			kb_w->kana_pos -= 2 ;
		}
		else {
			s = kb_text ;
			pos = kb_w->len ;
			if( pos == 0 ) return ;
			n = kb_char_w_end( s, pos ) ;
			s[pos - n] = 0 ;
			strcat( s, s + pos ) ;
			kb_w->len -= n ;
		}
		kb_w->blink = 0 ;
		kb_small_mark_off() ;
	}
	else if( a == 0 ) kb_w->kouho_no = kkc_prev( kb_conv, kb_rest ) ;
	else {
		kb_w->conv = 0 ;
		kb_w->blink = 0 ;
	}
}

/* a letter's key */
void kb_char_key( void )
{
	if( kb_w->pad_on != 0 ) kb_soft_char() ;
	else kb_hard_char() ;
}

/* a letter's key on the Dreamcast keyboard */
void kb_hard_char( void )
{
	char buf[4] ;
	Uint8 shift, key, c ;
	int mode, page, n, ch ;
	char *p ;

	if( kb_w->conv != 0 ) kb_fix() ;
	shift = kb_shift_ck() ? 1 : 0 ;
	key = kb_w->key[0] ;
	if( key == KB_RO ) key = 0 ;	/* past the tables' codes: their first two places */
	if( key == KB_YEN ) key = 1 ;
	page = mode = kb_page_get() ;
	if( kb_zen_ck() ){
		if( !kb_kana_ck() && page <= 1 ) page = 4 ;
		p = kb_hard_kana_tbl[shift * 5 + page] + key * 2 ;
		strncpy( buf, p, 2 ) ;
		if( page == 4 ){
			ch = ( Uint8 )buf[0] ;
			if( ch >= 'A' && ch <= 'Z' || ch >= 'a' && ch <= 'z' ) buf[1] = mode + 1 ;
		}
		buf[2] = 0 ;
		if( !strncmp( buf, "　", 2 ) ) return ;
		n = kb_str_ins( kb_kana, buf, kb_w->kana_pos, 38 ) ;
		kb_w->kana_pos += n ;
		if( page == 4 ) kb_roma_last( mode ) ;
	}
	else {
		if( page < 2 ) return ;
		c = kb_hard_alnum_tbl[shift * 2 + page - 2][key] ;
		strchr( kb_num_chars, c ) ;
		if( kb_w->kinds & 4 ){
			if( !( c >= '0' && c <= '9' ) ) return ;
		}
		if( kb_w->kinds & 8 ){
			if( !( c >= '0' && c <= '9' || c == '-' ) ) return ;
		}
		if( kb_w->kinds & 16 ){
			if( !( c >= '0' && c <= '9' || c >= 'A' && c <= 'Z' ) ) return ;
		}
		if( kb_w->kinds & 64 ){
			if( !( c >= '0' && c <= '9' || c == '-' || c == '*' || c == '#' ) ) return ;
		}
		buf[0] = c ;
		buf[1] = 0 ;
		n = kb_str_ins( kb_text, buf, kb_w->len, kb_w->max ) ;
		kb_w->len += n ;
	}
	if( n != 0 ) kb_w->blink = 0 ;
	kb_small_mark_off() ;
}

/* the letter's key under the pad's cursor */
void kb_soft_char( void )
{
	char buf[4] ;
	Uint8 c ;
	int mode, n ;
	char *p ;

	if( kb_w->conv != 0 ) kb_fix() ;
	mode = kb_page_get() ;
	if( kb_zen_ck() ){
		p = kb_soft_kana_tbl[mode] + ( kb_w->cursor - 10 ) * 2 ;
		strncpy( buf, p, 2 ) ;
		buf[2] = 0 ;
		if( !strncmp( buf, "　", 2 ) ) goto text_ins ;	/* a full-width space goes straight into the text */
		n = kb_str_ins( kb_kana, buf, kb_w->kana_pos, 38 ) ;
		kb_w->kana_pos += n ;
		if( kb_w->small_on != 0 ) kb_kana_swap( kb_small_tbl ) ;
	}
	else {
		if( mode < 2 ) return ;
		c = kb_soft_alnum_tbl[mode - 2][kb_w->cursor - 10] ;
		strchr( kb_num_chars, c ) ;
		if( kb_w->kinds & 4 ){
			if( !( c >= '0' && c <= '9' ) ) return ;
		}
		if( kb_w->kinds & 8 ){
			if( !( c >= '0' && c <= '9' || c == '-' ) ) return ;
		}
		if( kb_w->kinds & 16 ){
			if( !( c >= '0' && c <= '9' || c >= 'A' && c <= 'Z' ) ) return ;
		}
		if( kb_w->kinds & 64 ){
			if( !( c >= '0' && c <= '9' || c == '-' || c == '*' || c == '#' ) ) return ;
		}
		buf[0] = c ;
		buf[1] = 0 ;
text_ins:
		n = kb_str_ins( kb_text, buf, kb_w->len, kb_w->max ) ;
		kb_w->len += n ;
	}
	if( n != 0 ) kb_w->blink = 0 ;
	kb_small_mark_off() ;
}

/* the keyboard's Enter */
void kb_enter( void )
{
	if( kb_kana[0] != 0 ) kb_fix() ;
	else kb_w->result = 1 ;
}

/* Esc */
void kb_esc( void )
{
	if( kb_w->conv != 0 ){
		kb_w->conv = 0 ;
		kb_w->blink = 0 ;
	}
	else if( kb_kana[0] != 0 ){
		kb_w->blink = 0 ;
		kb_w->kana_pos = 0 ;
		memset( kb_kana, 0, sizeof( kb_kana ) ) ;
	}
	else kb_w->result = -1 ;
}

/* Backspace, and with Ctrl all before the place typed at */
void key_backspace( void )
{
	if( kb_w->conv != 0 || !kb_ctrl_ck() ){
		kb_bs_char( 1 ) ;
		Sound_Heart_SYSTEM( 0, 0x9c ) ;
	}
	else if( kb_kana[0] != 0 ) kb_w->kana_pos -= kb_str_del( kb_kana, kb_w->kana_pos ) ;
	else kb_w->len -= kb_str_del( kb_text, kb_w->len ) ;
}

/* the space bar: the conversion, or a space */
void kb_space( int a )
{
	if( kb_w->conv == 0 ){
		if( kb_kana[0] == 0 ){
			if( a == 0 ) kb_char_key() ;
		}
		else kb_henkan() ;
	}
	else kb_w->kouho_no = kkc_next( kb_conv, kb_rest ) ;
}

/* the dakuten's key, as kana are typed */
void kb_dakuten( void )
{
	if( kb_w->conv != 0 ) return ;
	if( kb_kana_ck() ) kb_dakuten_key() ;
	else kb_char_key() ;
}

/* the handakuten's key */
void kb_handakuten( void )
{
	if( kb_w->conv != 0 ) return ;
	if( kb_kana_ck() ) kb_handakuten_key() ;
	else kb_char_key() ;
}

/* full and half width swapped */
void kb_zenhan_key( void )
{
	int mode ;

	if( kb_w->kinds & 3 ) return ;
	if( !kb_zen_ck() ){
		kb_zen_flip() ;
		mode = 0 ;
	}
	else {
		if( kb_kana[0] != 0 ) kb_fix() ;
		kb_zen_flip() ;
		mode = 3 ;
	}
	kb_page_set( mode ) ;
	kb_mode_mark_off() ;
	kb_mode_mark() ;
}

/* Caps Lock */
void kb_caps( void )
{
	int mode ;

	mode = kb_page_get() ;
	if( !kb_zen_ck() ){
		if( !kb_shift_ck() ) return ;
		if( kb_w->kinds & 32 ) return ;
		if( mode == 3 ) kb_page_set( 2 ) ;
		else kb_page_set( 3 ) ;
	}
	else if( !kb_shift_ck() ){
		if( mode > 1 ) return ;
		kb_page_set( 3 ) ;
	}
	else if( mode == 3 ) kb_page_set( 2 ) ;
	else kb_page_set( 3 ) ;
	kb_mode_mark_off() ;
	kb_mode_mark() ;
}

/* F1: hiragana, katakana and the letters in turn */
void kb_f1( void )
{
	switch( kb_page_get() ){
	case 0 :
		kb_page_set( 1 ) ;
		break ;
	case 1 :
		if( !kb_kana_ck() ){
			kb_page_set( 0 ) ;
			kb_kana_flip() ;
		}
		else kb_page_set( 2 ) ;
		break ;
	case 2 :
		if( kb_w->kinds & 92 ) return ;
		kb_page_set( 3 ) ;
		break ;
	case 3 :
		if( !kb_zen_ck() ) kb_page_set( 2 ) ;
		else {
			kb_page_set( 0 ) ;
			kb_kana_off() ;
		}
		break ;
	}
	kb_mode_mark_off() ;
	kb_mode_mark() ;
}

/* F2: the other way */
void kb_f2( void )
{
	switch( kb_page_get() ){
	case 0 :
		if( !kb_kana_ck() ) kb_page_set( 3 ) ;
		else {
			kb_page_set( 1 ) ;
			kb_kana_flip() ;
		}
		break ;
	case 1 :
		kb_page_set( 0 ) ;
		break ;
	case 2 :
		if( kb_w->kinds & 92 ) return ;
		if( !kb_zen_ck() ) kb_page_set( 3 ) ;
		else {
			kb_page_set( 1 ) ;
			kb_kana_on() ;
		}
		break ;
	case 3 :
		kb_page_set( 2 ) ;
		break ;
	}
	kb_mode_mark_off() ;
	kb_mode_mark() ;
}

/* F6: all the kana converted as one part */
void kb_f6( void )
{
	int n ;

	if( !kb_zen_ck() || kb_kana[0] == 0 ) return ;
	if( kb_w->conv == 0 ){
		kb_henkan() ;
		while( ( n = kkc_long( kb_conv, kb_rest ) ) ) kb_w->conv_ret = n ;
	}
	kb_kouho_next() ;
}

/* F7: the same, to its first choice */
void kb_f7( void )
{
	int n ;

	if( !kb_zen_ck() || kb_kana[0] == 0 ) return ;
	if( kb_w->conv == 0 ){
		kb_henkan() ;
		while( ( n = kkc_long( kb_conv, kb_rest ) ) ) kb_w->conv_ret = n ;
	}
	kkc_first( kb_conv, kb_rest ) ;
	kb_kouho_find() ;
}

/* Home */
void kb_home( void )
{
	if( kb_w->conv != 0 ) return ;
	if( kb_kana[0] != 0 ) return ;
	if( kb_w->len == 0 ) return ;
	kb_w->len = 0 ;
	kb_w->blink = 0 ;
}

/* Delete, and with Ctrl all after the place typed at */
void kb_delete( void )
{
	if( kb_w->conv != 0 ) return ;
	if( !kb_ctrl_ck() ) kb_del_char() ;
	else if( kb_kana[0] != 0 ) kb_str_cut( kb_kana, kb_w->kana_pos ) ;
	else kb_str_cut( kb_text, kb_w->len ) ;
}

/* End */
void kb_end( void )
{
	int n ;

	if( kb_w->conv == 0 && kb_kana[0] == 0 ){
		n = strlen( kb_text ) ;
		if( kb_w->len != n ){
			kb_w->len = n ;
			kb_w->blink = 0 ;
		}
	}
}

/* the right arrow */
void kb_right( void )
{
	int n ;

	if( kb_w->conv == 0 ){
		if( kb_kana[0] != 0 ){
			if( kb_w->kana_pos < ( int )strlen( kb_kana ) ){
				if( !kb_ctrl_ck() ) kb_w->kana_pos += 2 ;
				else kb_w->kana_pos = strlen( kb_kana ) ;
				kb_w->blink = 0 ;
			}
		}
		else if( kb_w->len < ( int )strlen( kb_text ) ){
			if( !kb_ctrl_ck() ) kb_w->len += kb_char_w( kb_text, kb_w->len ) ;
			else kb_w->len = strlen( kb_text ) ;
			kb_w->blink = 0 ;
		}
		kb_small_mark_off() ;
	}
	else {
		n = kkc_long( kb_conv, kb_rest ) ;
		if( n > 0 ){
			kb_w->conv_ret = n ;
			kb_kouho_find() ;
		}
	}
}

/* the left arrow */
void kb_left( void )
{
	int n ;

	if( kb_w->conv == 0 ){
		if( kb_kana[0] != 0 ){
			if( kb_w->kana_pos != 0 ){
				if( !kb_ctrl_ck() ) kb_w->kana_pos -= 2 ;
				else kb_w->kana_pos = 0 ;
				kb_w->blink = 0 ;
			}
		}
		else if( kb_w->len != 0 ){
			if( !kb_ctrl_ck() ) kb_w->len -= kb_char_w_end( kb_text, kb_w->len ) ;
			else kb_w->len = 0 ;
			kb_w->blink = 0 ;
		}
		kb_small_mark_off() ;
	}
	else {
		n = kkc_short( kb_conv, kb_rest ) ;
		if( n > 0 ){
			kb_w->conv_ret = n ;
			kb_kouho_find() ;
		}
	}
}

/* the kana key */
void kb_kana_key( void )
{
	if( !kb_zen_ck() ) return ;
	if( kb_alt_ck() ) kb_kana_flip() ;
	else if( kb_shift_ck() && kb_page_get() != 1 ) kb_page_set( 1 ) ;
	else if( kb_page_get() ) kb_page_set( 0 ) ;
	kb_mode_mark_off() ;
	kb_mode_mark() ;
}

/* the conversion's key */
void kb_henkan_key( void )
{
	if( kb_w->conv == 0 ){
		if( kb_kana[0] != 0 ) kb_henkan() ;
	}
	else kb_w->kouho_no = kkc_prev( kb_conv, kb_rest ) ;
}

/* the key that leaves the kana unconverted */
void kb_muhenkan_key( void )
{
	if( !kb_zen_ck() || kb_kana[0] == 0 ) return ;
	if( kb_w->conv == 0 ) kb_fix() ;
	else kb_kouho_next() ;
}

/* the text drawn, scrolled to show the place typed at */
void kb_disp( void )
{
	char str[32] ;
	char buf[128] ;
	int d, i, n, len, x, skip ;

	font_zoom_set( 1.0f, 1.0f ) ;
	if( kb_w->conv == 0 ) d = kb_w->len + kb_w->kana_pos - kb_w->scroll ;
	else d = kb_w->len + strlen( kb_conv_done ) - kb_w->scroll ;
	if( d < 2 ){
		kb_w->scroll += d - 6 ;
		if( kb_w->scroll < 0 ) kb_w->scroll = 0 ;
	}
	if( kb_w->conv == 0 ) d = kb_w->len + kb_w->kana_pos - kb_w->scroll ;
	else d = kb_w->len + strlen( kb_conv_done ) + strlen( kb_conv ) - kb_w->scroll ;
	if( d > 28 ) kb_w->scroll += d - 24 ;
	if( ( int )strlen( kb_text ) > kb_w->scroll ){
		if( ( n = kb_w->scroll ) > 0 && kb_char_w( kb_text, n ) < 0 ) kb_w->scroll-- ;
		strncpy( str, kb_text + kb_w->scroll, 30 ) ;
		str[30] = 0 ;
		if( ( kb_w->kind & ~0x80 ) == 2 ){
			len = strlen( str ) ;
			for( i = 0 ; i < len ; i++ ) str[i] = '*' ;
		}
		if( kb_w->kind & 0x80 ) font_col_set( FONT_WHITE ) ;
		else font_col_set( 18 ) ;
		if( strlen( str ) == 30 && kb_char_w( str, 29 ) == 2 ) str[29] = 0 ;
		font_print( ( Float )kb_w->x, ( Float )kb_w->y, 850.2f, str ) ;
	}
	kb_w->blink++ ;
	if( kb_kana[0] ){
		if( kb_w->len - kb_w->scroll < 0 ){
			x = 0 ;
			skip = kb_w->scroll - kb_w->len ;
		}
		else {
			x = kb_w->len - kb_w->scroll ;
			skip = 0 ;
		}
		if( kb_w->conv == 0 ){
			kb_kana_make( kb_kana, ( Uint8 * )buf ) ;
			if( ( int )strlen( buf ) > skip ){
				strncpy( str, buf + skip, 30 - x ) ;
				str[30 - x] = 0 ;
				font_col_set( 19 ) ;
				if( kb_char_w( str, 29 - x ) == 2 ) str[29 - x] = 0 ;
				font_print( ( Float )( kb_w->x + x * 12 ), ( Float )kb_w->y, 850.1f, str ) ;
			}
		}
		else {
			if( ( int )strlen( kb_conv_done ) > skip ){
				strcpy( str, kb_conv_done + skip ) ;
				font_col_set( 19 ) ;
				font_print( ( Float )( kb_w->x + x * 12 ), ( Float )kb_w->y, 850.1f, str ) ;
				x += strlen( str ) ;
				skip = 0 ;
			}
			n = 29 - x ;
			if( ( int )strlen( kb_conv ) > skip ){
				strncpy( str, kb_conv + skip, 30 - x ) ;
				str[30 - x] = 0 ;
				font_col_set( 20 ) ;
				if( kb_char_w( str, n ) == 2 ) str[n] = 0 ;
				font_print( ( Float )( kb_w->x + x * 12 ), ( Float )kb_w->y, 850.1f, str ) ;
				x += strlen( str ) ;
			}
			if( x < 30 ){
				strncpy( str, kb_rest, 30 - x ) ;
				str[30 - x] = 0 ;
				font_col_set( 19 ) ;
				if( kb_char_w( str, 29 - x ) == 2 ) str[29 - x] = 0 ;
				font_print( ( Float )( kb_w->x + x * 12 ), ( Float )kb_w->y, 850.1f, str ) ;
			}
		}
	}
	if( kb_w->conv == 0 && !( kb_w->blink & 32 ) ){
		if( kb_w->kind & 0x80 ) font_col_set( FONT_WHITE ) ;
		else font_col_set( FONT_RED ) ;
		font_zoom_set( 0.2f, 1.0f ) ;
		font_print( ( Float )( kb_w->x + ( kb_w->len + kb_w->kana_pos - kb_w->scroll ) * 12 ),
			( Float )kb_w->y, 850.0f, "■" ) ;
		font_zoom_set( 1.0f, 1.0f ) ;
	}
}

/* the pad's keys' page, its marks and its cursor put out */
void skb_exec( void )
{
	PLAYER_WORK *w ;
	int no ;

	w = tk_eff_set( 1, kb_page_get(), kb_mark ) ;
	KBD_OBJ_WK( w )->kw = kb_w ;
	w->pos.z = 105.0f ;
	kb_w->page_w = w ;
	w = tk_eff_set( 1, 53, kb_mark ) ;
	KBD_OBJ_WK( w )->kw = kb_w ;
	no = !kb_zen_ck() ? 71 : 4 ;
	w->pos.x = kb_key_pos[no].x ;
	w->pos.y = kb_key_pos[no].y + 30.0f ;
	w->pos.z = 105.2f ;
	kb_w->mode_w = w ;
	w = tk_eff_set( 1, 53, kb_mark ) ;
	KBD_OBJ_WK( w )->kw = kb_w ;
	no = kb_page_get() ;
	w->pos.x = kb_key_pos[no].x ;
	w->pos.y = kb_key_pos[no].y + 30.0f ;
	w->pos.z = 105.2f ;
	w->obj_flag |= OBJ_SCALE ;
	w->scale.x = 2.0f ;
	w->scale.y = w->scale.z = 1.0f ;
	kb_w->page_mark = w ;
	switch( kb_w->cursor ){
	case 0 :
	case 1 :
	case 2 :
	case 3 :
	case 38 :
		no = 5 ;
		break ;
	case 72 :
		no = 6 ;
		break ;
	case 69 :
	case 70 :
	case 73 :
		no = 25 ;
		break ;
	default :
		no = 4 ;
		break ;
	}
	w = tk_eff_set( 1, no, kb_cursor ) ;
	KBD_OBJ_WK( w )->kw = kb_w ;
	w->pos.x = kb_key_pos[kb_w->cursor].x ;
	w->pos.y = kb_key_pos[kb_w->cursor].y + 30.0f ;
	w->pos.z = 105.2f ;
	kb_w->cursor_w = w ;
	kb_w->pad_on = 1 ;
}

/* and taken away */
void kb_keys_off( void )
{
	tk_eff_release( kb_w->page_w ) ;
	tk_eff_release( kb_w->cursor_w ) ;
	tk_eff_release( kb_w->mode_w ) ;
	tk_eff_release( kb_w->page_mark ) ;
	kb_w->pad_on = 0 ;
}

/* the small kana's key's mark */
void kb_small_mark( void )
{
	PLAYER_WORK *w ;

	w = tk_eff_set( 1, 53, kb_mark ) ;
	KBD_OBJ_WK( w )->kw = kb_w ;
	w->pos.x = kb_key_pos[38].x ;
	w->pos.y = kb_key_pos[38].y + 30.0f ;
	w->obj_flag |= OBJ_SCALE ;
	w->scale.x = 2.0f ;
	w->scale.y = w->scale.z = 1.0f ;
	kb_w->kana_mark = w ;
	kb_w->small_on = 1 ;
}

/* and taken away */
void kb_small_mark_off( void )
{
	if( kb_w->small_on != 0 ) tk_eff_release( kb_w->kana_mark ) ;
	kb_w->small_on = 0 ;
}

/* the Dreamcast keyboard's marks of its mode put out */
void kb_mode_mark( void )
{
	PLAYER_WORK *w ;
	int no, mode ;

	no = !kb_zen_ck() ? 44 : 45 ;
	w = tk_eff_set( 1, no, kb_mark ) ;
	KBD_OBJ_WK( w )->kw = kb_w ;
	w->pos.z = 5.0f ;
	kb_w->mode_w = w ;
	mode = kb_page_get() ;
	w = tk_eff_set( 1, mode + 46, kb_mark ) ;
	KBD_OBJ_WK( w )->kw = kb_w ;
	w->pos.z = 5.0f ;
	kb_w->page_mark = w ;
	if( mode <= 1 ){
		no = !kb_kana_ck() ? 50 : 51 ;
		w = tk_eff_set( 1, no, kb_mark ) ;
		KBD_OBJ_WK( w )->kw = kb_w ;
		w->pos.z = 5.0f ;
		kb_w->kana_mark = w ;
	}
	else kb_w->kana_mark = 0 ;
	w = tk_eff_set( 1, 52, kb_mark ) ;
	KBD_OBJ_WK( w )->kw = kb_w ;
	w->pos.z = 4.8f ;
	kb_w->mark_back = w ;
}

/* and taken away */
void kb_mode_mark_off( void )
{
	tk_eff_release( kb_w->mode_w ) ;
	tk_eff_release( kb_w->page_mark ) ;
	if( kb_w->kana_mark != 0 ) tk_eff_release( kb_w->kana_mark ) ;
	tk_eff_release( kb_w->mark_back ) ;
}

/* a mark's work: gone once the keyboard is shut */
void kb_mark( PLAYER_WORK *w )
{
	if( kb_w->result != 0 ) tk_eff_release( w ) ;
}

/* the keyboard's frame's work */
void kb_frame( PLAYER_WORK *w )
{
	w->pos.x = ( Float )( kb_w->x - 144 ) ;
	w->pos.y = ( Float )( 228 - kb_w->y ) ;
	if( kb_w->result != 0 ) tk_eff_release( w ) ;
}

/* the cursor's work, blinking */
void kb_cursor( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->routine_0++ ;
		w->timer0 = 0 ;
		break ;
	case 1 :
		w->timer0++ ;
		break ;
	}
	w->obj_flag |= OBJ_TRNSL ;
	w->col.a = 0.5f * nlSin( DEG_ANG( ANG_DEG( w->timer0 << 11 ) ) ) + 0.5f ;
	if( kb_w->result != 0 ) tk_eff_release( w ) ;
}

/* the kana-kanji converter's routines, from its table at 8C8E0000 */
#define KKC_FUNC( n )	( ( ( int ( ** )() )0x8C8E0000 )[n] )

int kkc_init( void )
{
	int ( *func )() ;

	func = KKC_FUNC( 0 ) ;
	return func() ;
}

int kkc_henkan( char *s, char *a, char *b )
{
	int ( *func )() ;

	func = KKC_FUNC( 6 ) ;
	return func( s, a, b ) ;
}

int kkc_prev( char *a, char *b )
{
	int ( *func )() ;

	func = KKC_FUNC( 7 ) ;
	return func( a, b ) ;
}

int kkc_next( char *a, char *b )
{
	int ( *func )() ;

	func = KKC_FUNC( 8 ) ;
	return func( a, b ) ;
}

int kkc_fix( char *s )
{
	int ( *func )() ;

	func = KKC_FUNC( 11 ) ;
	return func( s ) ;
}

int kkc_kouho_get( int no, char *d, char *a, char *b, int *n )
{
	int ( *func )() ;

	func = KKC_FUNC( 12 ) ;
	return func( no, d, a, b, n ) ;
}

int kkc_long( char *a, char *b )
{
	int ( *func )() ;

	func = KKC_FUNC( 18 ) ;
	return func( a, b ) ;
}

int kkc_short( char *a, char *b )
{
	int ( *func )() ;

	func = KKC_FUNC( 19 ) ;
	return func( a, b ) ;
}

int unk_8C059210( char *a, char *b )
{
	int ( *func )() ;

	func = KKC_FUNC( 20 ) ;
	return func( a, b ) ;
}

int unk_8C059220( char *a, char *b )
{
	int ( *func )() ;

	func = KKC_FUNC( 21 ) ;
	return func( a, b ) ;
}

int kkc_first( char *a, char *b )
{
	int ( *func )() ;

	func = KKC_FUNC( 22 ) ;
	return func( a, b ) ;
}

int kkc_cancel( char *a, char *b )
{
	int ( *func )() ;

	func = KKC_FUNC( 23 ) ;
	return func( a, b ) ;
}
