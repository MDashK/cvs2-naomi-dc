/* The bonus messages by each side's gauge: a first attack, a reversal, a combo's hits and the rest,
   each with its points, three lines of them at once; the round's bonuses; and the points flying
   to the score. */
#include "player.h"

/* a bonus work's own data, over the fighter's fields from 090 */
typedef struct BONUS_WORK {
	Sint32	pts ;		/* 000: a line's points */
	Sint32	paid ;		/* 004: set once they are added to the score */
	Sint32	next ;		/* 008: the points of the message that takes its place */
	Sint32	unk_0c ;
	struct PLAYER_WORK *line[3] ;	/* 010: the side's work's three lines, their first works */
	Uint8	kind[16] ;	/* 01c: the messages waiting: their kinds */
	Sint32	req_pts[16] ;	/* 02c: and their points */
	Uint8	rd ;		/* 06c: the next to show */
	Uint8	wr ;		/* 06d: the next free */
} BONUS_WORK ;
#define BONUS_WK( w )	( ( BONUS_WORK * )&( w )->rate_x )

/* and its fields from 020 */
typedef struct BONUS_OBJ {
	Sint8	no ;		/* 000: a piece's number in its line, or the routine it runs */
	Uint8	minus ;		/* 001: a flying score is a loss */
	Sint8	first_paid ;	/* 002: the first attack's bonus has been paid */
	Sint8	unk_03 ;	/* 003: a line's number, or a flying score's step */
	Sint8	kind ;		/* 004: the bonus's kind */
	Sint8	combo ;		/* 005: a combo is running */
} BONUS_OBJ ;
#define BONUS_OBJ_WK( w )	( ( BONUS_OBJ * )&( w )->type )

#define ABS( a )	( ( a ) < 0 ? -( a ) : ( a ) )

static PLAYER_WORK *bonus_line_get( PLAYER_WORK *mw, Sint8 side, Sint8 line ) ;
static void bonus_pay( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void bonus_chr_set( PLAYER_WORK *ew, Sint16 kind ) ;
static void bonus_line_move( PLAYER_WORK *ew ) ;
static void bonus_chr_pos( PLAYER_WORK *ew, PLAYER_WORK *hw ) ;
static void bonus_combo_set( PLAYER_WORK *ew, Sint32 n ) ;
static void bonus_line_end( PLAYER_WORK *lw ) ;
static void bonus_req( PLAYER_WORK *mw, Uint8 kind, Sint32 pts ) ;
static void bonus_req_get( PLAYER_WORK *mw, PLAYER_WORK *ew ) ;
static void bonus_main( PLAYER_WORK *mw ) ;
static void bonus_pts_add( PLAYER_WORK *ew ) ;
static void bonus_line_start( PLAYER_WORK *ew ) ;
static void bonus_line_clear( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void bonus_line_main( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void bonus_chr_main( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void bonus_combo_main( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void bonus_num_main( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void bonus_work_main( PLAYER_WORK *ew ) ;
static void bonus_ef_main( PLAYER_WORK *ew ) ;
static void bonus_ef_0( PLAYER_WORK *ew ) ;
static void bonus_ef_1( PLAYER_WORK *ew ) ;
static void bonus_ef_2( PLAYER_WORK *ew ) ;
static void bonus_ef_3( PLAYER_WORK *ew ) ;
static void bonus_ef_4( PLAYER_WORK *ew ) ;
static void bonus_ef_5( PLAYER_WORK *ew ) ;

static PLAYER_WORK *bonus_w[2] ;	/* each side's work */
static Sint32 finish_pts[6] ;		/* only element 5 is set and read: the finishing hit's points */
static Sint32 round_pts[5] ;		/* the round's bonuses: vitality, a perfect, the combos, the stage, the last */
static Sint32 bonus_unused2[3] ;	/* not used */

/* each kind's message, its two pictures */
static Uint16 bonus_chr[43 * 2] = {
	177, 180, 177, 181, 178, 187, 177, 186, 178, 204, 178, 205, 178, 206, 178, 207,
	177, 208, 177, 209, 177, 210, 177, 211, 177, 212, 177, 213, 177, 214, 177, 215,
	177, 216, 177, 217, 177, 188, 177, 189, 178, 190, 178, 191, 177, 192, 177, 197,
	177, 198, 177, 199, 177, 202, 177, 203, 176, 200, 176, 201, 176, 239, 178, 185,
	176, 182, 176, 183, 176, 184, 176, 193, 176, 195, 178, 185, 176, 182, 176, 183,
	176, 184, 176, 194, 176, 259
} ;

/* each line's place as it comes in, each side, and where it stops */
static VEC3 bonus_line_pos[3 * 4] = {
	{ -14.0f, 4.0f, -10.0f }, { 14.0f, 4.0f, -10.0f }, { -7.0f, 4.0f, -10.0f }, { 7.0f, 4.0f, -10.0f },
	{ -14.0f, 2.8f, -10.0f }, { 14.0f, 2.8f, -10.0f }, { -7.0f, 2.8f, -10.0f }, { 7.0f, 2.8f, -10.0f },
	{ -14.0f, 1.6f, -10.0f }, { 14.0f, 1.6f, -10.0f }, { -7.0f, 1.6f, -10.0f }, { 7.0f, 1.6f, -10.0f }
} ;

/* the frames each kind's message stays */
static Uint16 bonus_time[43] = {
	60, 60, 60, 60, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 36, 60, 60, 20, 20,
	30, 60, 60, 60, 60, 60, 60, 60, 60, 90, 90, 90, 90, 90, 90, 90, 90, 90, 90, 90, 90
} ;

/* each picture's place from the line's first, each side */
static VEC3 bonus_ofs0[12] = {
	{ -14.0f, 4.0f, -10.0f }, { 0.0f, 0.0f, 10.0f }, { -1.9f, 0.15f, 0.05f }, { -1.2f, 0.15f, 0.05f },
	{ -0.5f, 0.15f, 0.05f }, { -2.0f, -0.5f, 0.0f }, { -2.391f, -0.5f, 0.045f }, { -2.061f, -0.5f, 0.045f },
	{ -1.7311f, -0.5f, 0.045f }, { -1.2331f, -0.5f, 0.045f }, { -1.4781f, -0.5f, 0.0425f }, { -2.7411f, -0.5f, 0.0425f }
} ;
static VEC3 bonus_ofs1[12] = {
	{ 14.0f, 4.0f, -10.0f }, { 0.0f, 0.0f, 10.0f }, { -1.9f, 0.15f, 0.05f }, { -1.2f, 0.15f, 0.05f },
	{ -0.5f, 0.15f, 0.05f }, { 2.0f, -0.5f, 0.0f }, { 1.609f, -0.5f, 0.045f }, { 1.939f, -0.5f, 0.045f },
	{ 2.2689f, -0.5f, 0.045f }, { 2.7669f, -0.5f, 0.045f }, { 2.5219f, -0.5f, 0.0425f }, { 1.2589f, -0.5f, 0.0425f }
} ;

/* each kind's points */
static Sint32 bonus_pts[43] = {
	5000, 1000, 2000, 0, 2000, 2000, 2000, 2000, 500, 500, 500, 500, 500, 500, 500, 500, 500, 500,
	500, 1000, 2000, 2000, 2000, 20000, -20000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
} ;

/* the stage's bonus, two to a damage rate: to the seventh stage, and at it */
static Sint32 stage_pts[8] = {
	20000, 100000, 10000, 60000, 5000, 40000, 0, 10000
} ;

/* the combo's digits' places, by the digits shown */
static Float combo_x[9] = {
	-1.9f, -1.2f, -0.5f, -1.9f, -1.55f, -0.85f, -1.9f, -1.55f, -1.05f
} ;

/****************************************************************/
/*			The finishing hit's points, for its message			*/
/****************************************************************/
void bonus_finish_set( PLAYER_WORK *w, Sint32 pts )
{
	if( w->cpu_flag == 0 ) finish_pts[5] = pts ;
}

/****************************************************************/
/*			Each side's work and its three lines				*/
/****************************************************************/
void bonus_init( void )
{
	PLAYER_WORK *ew, *lw ;

	if( ( ew = work_get( 0, 6, 0 ) ) == 0 ) return ;
	bonus_w[0] = ew ;
	ew->work_func = bonus_main ;
	ew->master_w = &pl_work[1] ;
	ew->char_side = 0 ;
	if( ( lw = bonus_line_get( ew, 0, 2 ) ) == 0 ) return ;
	BONUS_WK( ew )->line[2] = lw ;
	if( ( lw = bonus_line_get( ew, 0, 1 ) ) == 0 ) return ;
	BONUS_WK( ew )->line[1] = lw ;
	if( ( lw = bonus_line_get( ew, 0, 0 ) ) == 0 ) return ;
	BONUS_WK( ew )->line[0] = lw ;
	if( ( ew = work_get( 0, 6, 0 ) ) == 0 ) return ;
	bonus_w[1] = ew ;
	ew->work_func = bonus_main ;
	ew->master_w = &pl_work[0] ;
	ew->char_side = 1 ;
	if( ( lw = bonus_line_get( ew, 1, 2 ) ) == 0 ) return ;
	BONUS_WK( ew )->line[2] = lw ;
	if( ( lw = bonus_line_get( ew, 1, 1 ) ) == 0 ) return ;
	BONUS_WK( ew )->line[1] = lw ;
	if( ( lw = bonus_line_get( ew, 1, 0 ) ) == 0 ) return ;
	BONUS_WK( ew )->line[0] = lw ;
	pl_work[0].finish_kind = -1 ;
	pl_work[1].finish_kind = -1 ;
}

/*==============================================================*/
/*			A line: twelve works, the message's two pictures,	*/
/*			the combo's digits, the sign and the points			*/
/*==============================================================*/
static PLAYER_WORK *bonus_line_get( PLAYER_WORK *mw, Sint8 side, Sint8 line )
{
	PLAYER_WORK *ew ;
	PLAYER_WORK *bw ;
	int i ;

	if( ( ew = work_get( mw, 6, 2 ) ) == 0 ) return 0 ;
	ew->work_func = bonus_work_main ;
	ew->master_w = &pl_work[1 - side] ;
	ew->disp_flag = 0 ;
	ew->obj_flag |= OBJ_POS ;
	BONUS_OBJ_WK( ew )->no = 0 ;
	ew->char_side = side ;
	BONUS_OBJ_WK( ew )->unk_03 = line ;
	ew->ef_w = mw ;
	if( side ){
		ew->obj_flag |= OBJ_ROT_Y ;
		ew->rot.y = 180.0f ;
	}
	mw = ew ;
	for( i = 1 ; i <= 11 ; i ++ ){
		bw = ew ;
		if( ( ew = work_get( bw, 6, 2 ) ) == 0 ) return 0 ;
		ew->work_func = bonus_work_main ;
		ew->master_w = &pl_work[1 - side] ;
		ew->disp_flag = 0 ;
		ew->obj_flag |= OBJ_POS ;
		BONUS_OBJ_WK( ew )->no = i ;
		ew->char_side = side ;
		BONUS_OBJ_WK( ew )->unk_03 = line ;
		ew->ef_w = mw ;
		if( ew->char_side && ( i == 0 || i == 5 ) ){
			ew->obj_flag |= OBJ_ROT_Y ;
			ew->rot.y = 180.0f ;
		}
	}
	return mw ;
}

/*==============================================================*/
/*			A line's points added to the score, once, and the	*/
/*			points sent flying to it							*/
/*==============================================================*/
static void bonus_pay( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	PLAYER_WORK *fw ;

	if( !Sys->vs_flag && !w->em_w->cpu_flag && ( BONUS_OBJ_WK( ew )->kind < 4 || BONUS_OBJ_WK( ew )->kind > 17 )
	 && !BONUS_WK( ew )->paid ){
		BONUS_WK( ew )->paid = 1 ;
		if( ( fw = work_get( 0, 6, 0 ) ) == 0 ) return ;
		fw->work_func = bonus_ef_main ;
		fw->disp_flag = 1 ;
		BONUS_OBJ_WK( fw )->unk_03 = 5 ;
		BONUS_OBJ_WK( fw )->no = BONUS_OBJ_WK( ew )->unk_03 ;
		BONUS_OBJ_WK( fw )->minus = BONUS_WK( ew )->pts < 0 ? 1 : 0 ;
		fw->obj_flag |= OBJ_POS | OBJ_ROT_Y ;
		if( ( fw->char_side = w->em_w->pl_index ) != 0 ) fw->rot.y = 180.0f ;
		score_add( w->em_w, BONUS_WK( ew )->pts, -1 ) ;
	}
}

/*==============================================================*/
/*			A work's picture by its place in the line: the		*/
/*			message, the sign or a digit of the points			*/
/*==============================================================*/
static void bonus_chr_set( PLAYER_WORK *ew, Sint16 kind )
{
	int n ;
	int no ;
	int no1000, no100 ;	/* the thousands' and the hundreds' pictures */
	int m, d ;	/* what is under the thousands, and the tens' digit */
	PLAYER_WORK *w, *em ;

	ew->obj_flag = ew->obj_flag & ~OBJ_SCALE ;
	ew->disp_flag = 1 ;
	ew->timer0 = 0 ;
	n = ABS( BONUS_WK( ew )->pts ) / 100 ;
	switch( BONUS_OBJ_WK( ew )->no ){
	case 0 :
		ew->pos = bonus_line_pos[ew->char_side + BONUS_OBJ_WK( ew )->unk_03 * 4] ;
#ifdef TARGET_DC
		if( Sys->cable_type ) ew->pos.y -= 1.0f ;	/* lower on a television */
#endif
	case 1 :
		ew->obj_no = bonus_chr[kind * 2 + BONUS_OBJ_WK( ew )->no] ;
		ew->obj = scene_head->obj[bonus_chr[kind * 2 + BONUS_OBJ_WK( ew )->no]] ;
		break ;
	case 2 :
	case 3 :
	case 4 :
		ew->disp_flag = 0 ;
		break ;
	case 5 :
		if( BONUS_WK( ew )->pts < 0 ){
			ew->obj_no = 253 ;
			ew->obj = scene_head->obj[253] ;
		} else {
			ew->obj_no = 179 ;
			ew->obj = scene_head->obj[179] ;
		}
		break ;
	case 6 :
		if( n < 100 ){
			ew->disp_flag = 0 ;
			break ;
		}
		if( n < 1000 ) goto sign ;
		else {
			no1000 = n / 1000 ;
			no1000 = no1000 + 221 ;
			ew->obj_no = no1000 ;
			ew->obj = scene_head->obj[no1000] ;
		}
		break ;
	case 7 :
		if( n < 100 ) goto sign ;
		else {
			m = n % 1000 ;
			no100 = m / 100 ;
			no100 = no100 + 221 ;
			ew->obj_no = no100 ;
			ew->obj = scene_head->obj[no100] ;
		}
		break ;
	case 8 :
		d = n % 100 / 10 ;
		no = d + 221 ;
		ew->obj_no = no ;
		ew->obj = scene_head->obj[no] ;
		break ;
	case 9 :
		ew->obj_no = no = n % 10 + 221 ;
		ew->obj = scene_head->obj[no] ;
		break ;
	case 10 :
		ew->obj_no = 233 ;
		ew->obj = scene_head->obj[233] ;
		break ;
	case 11 :
		if( n < 1000 ){
			ew->disp_flag = 0 ;
			break ;
		}
	sign :
		if( BONUS_WK( ew )->pts < 0 ){
			ew->obj_no = 232 ;
			ew->obj = scene_head->obj[232] ;
		} else {
			ew->obj_no = 231 ;
			ew->obj = scene_head->obj[231] ;
		}
		break ;
	}
	w = ew->master_w ;
	em = w->em_w ;
	if( BONUS_OBJ_WK( ew )->no >= 5 && BONUS_OBJ_WK( ew )->no <= 11 && em->cpu_flag ) ew->disp_flag = 0 ;
}

/*==============================================================*/
/*			A line's first work coming in						*/
/*==============================================================*/
static void bonus_line_move( PLAYER_WORK *ew )
{
	VEC3 *s ;

	s = &bonus_line_pos[ew->char_side + BONUS_OBJ_WK( ew )->unk_03 * 4] ;
	ew->pos.x += ( s[2].x - s[0].x ) / 6.0f ;
	ew->pos.y += ( s[2].y - s[0].y ) / 6.0f ;
	ew->pos.z += ( s[2].z - s[0].z ) / 6.0f ;
}

/*==============================================================*/
/*			A picture at its place from the line's first, at	*/
/*			its size											*/
/*==============================================================*/
static void bonus_chr_pos( PLAYER_WORK *ew, PLAYER_WORK *hw )
{
	ew->obj_flag &= ~OBJ_SCALE ;
	ew->obj_flag |= hw->obj_flag & OBJ_SCALE ;
	ew->scale = hw->scale ;
	if( !ew->char_side ){
		ew->pos.x = hw->pos.x + bonus_ofs0[BONUS_OBJ_WK( ew )->no].x ;
		ew->pos.y = hw->pos.y + bonus_ofs0[BONUS_OBJ_WK( ew )->no].y ;
		ew->pos.z = hw->pos.z + bonus_ofs0[BONUS_OBJ_WK( ew )->no].z ;
	} else {
		ew->pos.x = hw->pos.x + bonus_ofs1[BONUS_OBJ_WK( ew )->no].x ;
		ew->pos.y = hw->pos.y + bonus_ofs1[BONUS_OBJ_WK( ew )->no].y ;
		ew->pos.z = hw->pos.z + bonus_ofs1[BONUS_OBJ_WK( ew )->no].z ;
	}
}

/*==============================================================*/
/*			A digit of the combo's hits, n						*/
/*==============================================================*/
static void bonus_combo_set( PLAYER_WORK *ew, Sint32 n )
{
	if( BONUS_OBJ_WK( ew )->kind != 3 ){
		ew->disp_flag = 0 ;
		return ;
	}
	if( BONUS_OBJ_WK( ew )->no == 2 ){
		ew->disp_flag = n >= 100 ? 1 : 0 ;
		ew->obj_flag |= OBJ_SCALE ;
		ew->scale.x = 0.25f ;
		ew->scale.y = 0.18f ;
		ew->scale.z = 1.0f ;
		ew->obj_no = n / 100 + 240 ;
		ew->obj = scene_head->obj[n / 100 + 240] ;
	} else if( BONUS_OBJ_WK( ew )->no == 3 ){
		ew->disp_flag = n >= 10 ? 1 : 0 ;
		ew->obj_flag |= OBJ_SCALE ;
		ew->scale.x = 0.25f ;
		ew->scale.y = 0.18f ;
		ew->scale.z = 1.0f ;
		ew->obj_no = n / 10 % 10 + 240 ;
		ew->obj = scene_head->obj[n / 10 % 10 + 240] ;
	} else if( BONUS_OBJ_WK( ew )->no == 4 ){
		ew->disp_flag = n == 0 ? 0 : 1 ;
		ew->obj_flag |= OBJ_SCALE ;
		ew->scale.x = 0.25f ;
		ew->scale.y = 0.18f ;
		ew->scale.z = 1.0f ;
		ew->obj_no = n % 10 + 240 ;
		ew->obj = scene_head->obj[n % 10 + 240] ;
	}
}

/*==============================================================*/
/*			A line's message ends								*/
/*==============================================================*/
static void bonus_line_end( PLAYER_WORK *lw )
{
	if( lw->be_flag ) lw->routine_0 = 2 ;
}

/****************************************************************/
/*			The round over, by a beaten fighter or the time,	*/
/*			and the win pose taken								*/
/****************************************************************/
int bonus_finish_ck( void )
{
	PLAYER_WORK *p0 = &pl_work[0] ;
	PLAYER_WORK *p1 = &pl_work[1] ;

	if( pl_finish_ck( p0 ) == 0 && pl_finish_ck( p1 ) == 0 ) return 0 ;
	if( p0->routine_0 == 1 && p0->routine_1 == 4 ) return 1 ;
	if( p0->routine_0 == 1 && p0->routine_1 == 5 ) return 1 ;
	if( p1->routine_0 == 1 && p1->routine_1 == 4 ) return 1 ;
	if( p1->routine_0 == 1 && p1->routine_1 == 5 ) return 1 ;
	if( p0->routine_1 == 6 && p1->routine_1 == 6 ) return 1 ;
	return 0 ;
}

/****************************************************************/
/*			A side's bonuses for the round won					*/
/****************************************************************/
void bonus_round_calc( Sint8 side )
{
	PLAYER_WORK *w ;
	Sint32 pts ;
	int i ;
	int stage ;
	Sint16 vital, max ;

	if( Sys->vs_flag ) return ;
	if( side < 0 ) return ;
	w = &pl_work[side] ;
	w->score = 0 ;
	if( w->cpu_flag ) return ;
	round_pts[1] = 0 ;
	if( !w->vitality ) round_pts[0] = 30000 ;
	else if( w->vitality <= w->pinch_vital ) round_pts[0] = 5000 ;
	else{
		vital = w->vitality ;
		max = w->vital_max ;
		if( vital <= max / 4 * 3 ) round_pts[0] = 10000 ;
		else if( w->vitality == w->vital_max ){
			round_pts[0] = 20000 ;
			round_pts[1] = 50000 ;
		}
	}
	for( i = 0, pts = 0 ; i < w->combo_cnt_max ; i ++ ){
		if( i < 9 ) pts += 5000 ;
		else if( i < 17 ) pts += 3000 ;
		else pts += 1000 ;
	}
	if( pts > 999999 ) pts = 999999 ;
	round_pts[2] = pts ;
	round_pts[3] = 0 ;
	if( Sys->straight_flag ){
		stage = Sys->straight_cnt ;
		pts = stage * 10000 ;
		if( stage == 7 ) pts += stage_pts[w->dm_rate * 2 + 1] ;
		else pts += stage_pts[w->dm_rate * 2] ;
		round_pts[3] = pts ;
	}
	round_pts[4] = 0 ;
	w->score = round_pts[0] + round_pts[1] + round_pts[2] + round_pts[3] ;
}

/****************************************************************/
/*			A side's bonuses shown: the round's, or the last	*/
/****************************************************************/
void bonus_round_disp( Sint8 side, Uint8 last )
{
	PLAYER_WORK *mw ;
	PLAYER_WORK *w ;

	if( Sys->vs_flag ) return ;
	if( side < 0 ) return ;
	mw = bonus_w[side] ;
	w = &pl_work[side] ;
	if( w->cpu_flag ) return ;
	if( last == 0 ){
		bonus_req( mw, 27, round_pts[0] ) ;
		if( round_pts[1] ) bonus_req( mw, 25, round_pts[1] ) ;
		if( round_pts[2] ) bonus_req( mw, 29, round_pts[2] ) ;
		bonus_line_end( BONUS_WK( mw )->line[0] ) ;
		bonus_line_end( BONUS_WK( mw )->line[1] ) ;
		bonus_line_end( BONUS_WK( mw )->line[2] ) ;
	} else {
		if( round_pts[3] ) bonus_req( mw, 28, round_pts[3] ) ;
		if( round_pts[4] ) bonus_req( mw, 30, round_pts[4] ) ;
		if( Sys->ending_flag && Sys->ending_type >= 3 ) bonus_req( mw, 30, 300000 ) ;
#ifdef CVS2_REV2
		/* the US disc and the Dreamcast end the lines after the last ones too */
		bonus_line_end( BONUS_WK( mw )->line[0] ) ;
		bonus_line_end( BONUS_WK( mw )->line[1] ) ;
		bonus_line_end( BONUS_WK( mw )->line[2] ) ;
#endif
	}
}

/****************************************************************/
/*			A side's lines ended								*/
/****************************************************************/
void bonus_end( Sint8 side )
{
	PLAYER_WORK *mw ;

	if( side < 0 ) return ;
	mw = bonus_w[side] ;
	bonus_line_end( BONUS_WK( mw )->line[0] ) ;
	bonus_line_end( BONUS_WK( mw )->line[1] ) ;
	bonus_line_end( BONUS_WK( mw )->line[2] ) ;
}

/*==============================================================*/
/*			A message asked for: it takes the place of the same	*/
/*			one shown, or waits									*/
/*==============================================================*/
static void bonus_req( PLAYER_WORK *mw, Uint8 kind, Sint32 pts )
{
	PLAYER_WORK *lw ;
	int i ;
	int k, n ;

	i = 0 ;
	n = 2 ;	/* the first two lines; the third is never looked at */
	do {
		lw = BONUS_WK( mw )->line[i] ;
		if( lw->be_flag && BONUS_OBJ_WK( lw )->kind == kind ){
			k = BONUS_OBJ_WK( lw )->kind ;
			if( k == 20 || k == 22 || k == 21 || k == 3 ){
				lw->routine_0 = 3 ;
				BONUS_WK( lw )->next = pts ;
				return ;
			}
		}
		i ++ ;
	} while( -- n ) ;
	BONUS_WK( mw )->kind[BONUS_WK( mw )->wr] = kind ;
	BONUS_WK( mw )->req_pts[BONUS_WK( mw )->wr ++] = pts ;
	BONUS_WK( mw )->wr &= 15 ;
}

/*==============================================================*/
/*			The next message waiting, to a line					*/
/*==============================================================*/
static void bonus_req_get( PLAYER_WORK *mw, PLAYER_WORK *ew )
{
	BONUS_OBJ_WK( ew )->kind = BONUS_WK( mw )->kind[BONUS_WK( mw )->rd] ;
	BONUS_WK( ew )->pts = BONUS_WK( mw )->req_pts[BONUS_WK( mw )->rd ++] ;
	BONUS_WK( mw )->rd &= 15 ;
}

/*==============================================================*/
/*			A side's work: the messages its fighter has earned	*/
/*==============================================================*/
static void bonus_main( PLAYER_WORK *mw )
{
	PLAYER_WORK *w = mw->master_w ;
	PLAYER_WORK *em = w->em_w ;
	int i ;
	int kind ;

	if( mw->routine_0 == 0 ){
		mw->routine_0 ++ ;
		for( i = 0 ; i < 16 ; i ++ ){
			BONUS_WK( mw )->kind[i] = 0 ;
			BONUS_WK( mw )->req_pts[i] = 0 ;
		}
		BONUS_WK( mw )->rd = BONUS_WK( mw )->wr = 0 ;
	}
	if( !BONUS_OBJ_WK( mw )->first_paid && Sys->first_attack == w->pl_index + 1 ){
		BONUS_OBJ_WK( mw )->first_paid = 1 ;
		bonus_req( mw, 0, bonus_pts[0] ) ;
	}
	if( w->counter_bonus ){
		w->counter_bonus = 0 ;
		bonus_req( mw, 1, bonus_pts[1] ) ;
	}
	if( em->gc_bonus ){
		em->gc_bonus = 0 ;
		if( em->routine_2 == 19 ){
			if( em->dir >= 0 ) bonus_req( mw, 19, 500 ) ;
			else bonus_req( mw, 19, -1000 ) ;
		}
		else bonus_req( mw, 19, bonus_pts[19] ) ;
	} else if( !em->cpu_flag && em->reversal_flag ){
		bonus_req( mw, 2, bonus_pts[2] ) ;
	}
	if( em->block_flag > 0 ){
		em->block_flag = 0 ;
		if( !Sys->country ) bonus_req( mw, 20, bonus_pts[20] ) ;
		else bonus_req( mw, 21, bonus_pts[20] ) ;
		if( em->cpu_flag ) score_add( em->em_w, -50, 2 ) ;
	}
	if( em->block_flag < 0 ){
		em->block_flag = 0 ;
		bonus_req( mw, 22, bonus_pts[22] ) ;
		if( em->cpu_flag ) score_add( em->em_w, -50, 2 ) ;
	}
	if( em->escape_flag > 0 ){
		em->escape_flag = 0 ;
		bonus_req( mw, 18, bonus_pts[18] ) ;
	}
	if( em->atemi_bonus > 0 ){
		em->atemi_bonus = 0 ;
		bonus_req( mw, 18, 5000 ) ;
	}
	if( em->atemi_bonus < 0 ){
		em->atemi_bonus = 0 ;
		bonus_req( mw, 18, 3000 ) ;
	}
	if( w->guard_break_flag ) bonus_req( mw, 23, bonus_pts[23] ) ;
	if( em->guard_break_flag ) bonus_req( mw, 24, bonus_pts[24] ) ;
	if( w->combo_dm_cnt > mw->timer2 ){
		mw->timer2 = w->combo_dm_cnt ;
		if( w->combo_dm_cnt >= 2 && !BONUS_OBJ_WK( mw )->combo ){
			bonus_req( mw, 3, 0 ) ;
			BONUS_OBJ_WK( mw )->combo = 1 ;
			mw->spr_x1_flag = mw->timer2 = w->combo_dm_cnt ;
		}
	} else if( w->combo_dm_cnt < mw->timer2 ){
		BONUS_OBJ_WK( mw )->combo = 0 ;
		mw->timer2 = 0 ;
	}
	if( BONUS_OBJ_WK( mw )->combo && mw->timer2 > mw->spr_x1_flag ) mw->spr_x1_flag = mw->timer2 ;
	if( em->finish_kind == -1 ) return ;
	kind = em->finish_kind ;
	if( kind == 2 ){
		switch( em->groove_type ){
		case 0 :
		case 1 :
		case 2 :
		case -1 :
			break ;
		case 3 :
		case 4 :
		case 5 :
			kind ++ ;
			break ;
		}
	}
	if( kind == 5 ){
		if( !Sys->vs_flag ){
			if( !em->cpu_flag ){
				Sys->big_finish[em->pl_index] ++ ;
				if( Sys->big_finish[em->pl_index] > 99 ) Sys->big_finish[em->pl_index] = 99 ;
				if( em->groove_type == 5 ){
					Sys->k_finish[em->pl_index] ++ ;
					if( Sys->k_finish[em->pl_index] > 99 ) Sys->k_finish[em->pl_index] = 99 ;
				}
			} else {
				Sys->cpu_finish[w->pl_index] ++ ;
				if( Sys->cpu_finish[w->pl_index] > 99 ) Sys->cpu_finish[w->pl_index] = 99 ;
			}
		}
#ifdef TARGET_DC
		if( Sys->home_mode == HOME_SURVIVAL ) Sys->bonus_kind = 3 ;
#endif
	} else if( kind >= 2 ){
		if( !Sys->vs_flag ){
			if( !em->cpu_flag ){
				Sys->sa_finish[em->pl_index] ++ ;
				if( Sys->sa_finish[em->pl_index] > 99 ) Sys->sa_finish[em->pl_index] = 99 ;
				if( em->groove_type == 5 ){
					Sys->k_finish[em->pl_index] ++ ;
					if( Sys->k_finish[em->pl_index] > 99 ) Sys->k_finish[em->pl_index] = 99 ;
				}
			} else {
				Sys->cpu_finish[w->pl_index] ++ ;
				if( Sys->cpu_finish[w->pl_index] > 99 ) Sys->cpu_finish[w->pl_index] = 99 ;
			}
		}
#ifdef TARGET_DC
		if( Sys->home_mode == HOME_SURVIVAL ) Sys->bonus_kind = 2 ;
#endif
	}
#ifdef TARGET_DC
	else if( kind == 1 ) Sys->bonus_kind = 1 ;
#endif
#ifdef TARGET_DC
	bonus_req( mw, kind + 31, finish_pts[5] ) ;
#else
	if( !Sys->country ) bonus_req( mw, kind + 31, finish_pts[5] ) ;
	else bonus_req( mw, kind + 37, finish_pts[5] ) ;
#endif
	em->finish_kind = -1 ;
}

/*==============================================================*/
/*			A combo's points added to its line's				*/
/*==============================================================*/
static void bonus_pts_add( PLAYER_WORK *ew )
{
	Uint8 kind = BONUS_OBJ_WK( ew )->kind ;
	int n ;
	Uint8 no ;

	if( kind == 3 ){
		n = ew->spr_x1_flag ;
		if( n > 15 ) n = 15 ;
		if( n > 1 ) no = n + 2 ;
		else no = 3 ;
		BONUS_WK( ew )->pts += bonus_pts[no] ;
		if( BONUS_WK( ew )->pts > 999999 ) BONUS_WK( ew )->pts = 999999 ;
		if( BONUS_WK( ew )->pts < -999999 ) BONUS_WK( ew )->pts = -999999 ;
	} else if( kind >= 4 && kind <= 17 ){
		BONUS_WK( ew )->pts += bonus_pts[3] ;
		if( BONUS_WK( ew )->pts > 999999 ) BONUS_WK( ew )->pts = 999999 ;
		if( BONUS_WK( ew )->pts < -999999 ) BONUS_WK( ew )->pts = -999999 ;
	}
}

/*==============================================================*/
/*			A line's message starts: its works all shown		*/
/*==============================================================*/
static void bonus_line_start( PLAYER_WORK *ew )
{
	PLAYER_WORK *lw ;
	PLAYER_WORK *em ;
	PLAYER_WORK *w ;
	int i ;

	ew->be_flag = 1 ;
	ew->disp_flag = 1 ;
	ew->timer0 = ew->timer1 = 0 ;
	ew->scroll_u = ew->scroll_v = 0.0f ;
	ew->obj_flag &= ~OBJ_SCALE ;
	ew->timer0 = 0 ;
	BONUS_OBJ_WK( ew )->combo = 0 ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->timer2 = 0 ;
	bonus_pts_add( ew ) ;
	bonus_chr_set( ew, BONUS_OBJ_WK( ew )->kind ) ;
	w = ew->master_w ;
	em = w->em_w ;
	lw = ew ;
	for( i = 1 ; i <= 11 ; i ++ ){
		lw = lw->behind_w ;
		lw->be_flag = ew->be_flag ;
		lw->routine_0 = 0 ;
		lw->routine_1 = 0 ;
		BONUS_OBJ_WK( lw )->kind = BONUS_OBJ_WK( ew )->kind ;
		BONUS_OBJ_WK( lw )->combo = BONUS_OBJ_WK( ew )->combo ;
		BONUS_WK( lw )->pts = BONUS_WK( ew )->pts ;
		lw->timer2 = 0 ;
		bonus_chr_set( lw, BONUS_OBJ_WK( lw )->kind ) ;
		if( BONUS_OBJ_WK( lw )->no >= 2 ){
			if( ( BONUS_OBJ_WK( lw )->kind >= 4 && BONUS_OBJ_WK( lw )->kind <= 17 ) || Sys->vs_flag || em->cpu_flag ) lw->disp_flag = 0 ;
			else lw->disp_flag = 1 ;
		}
	}
}

/*==============================================================*/
/*			A line's message gone: its works all hidden			*/
/*==============================================================*/
static void bonus_line_clear( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	PLAYER_WORK *lw ;
	int i ;

	ew->be_flag = 0 ;
	ew->routine_0 = 0 ;
	ew->routine_1 = 0 ;
	ew->disp_flag = 0 ;
	ew->scale.y = 1.0f ;
	ew->obj_flag &= ~OBJ_SCALE ;
	BONUS_OBJ_WK( ew )->combo = 0 ;
	ew->timer2 = 0 ;
	lw = ew ;
	for( i = 1 ; i <= 11 ; i ++ ){
		lw = lw->behind_w ;
		lw->be_flag = ew->be_flag ;
		lw->disp_flag = ew->disp_flag ;
		lw->routine_0 = 0 ;
		lw->routine_1 = 0 ;
		BONUS_OBJ_WK( lw )->kind = BONUS_OBJ_WK( ew )->kind ;
		BONUS_OBJ_WK( lw )->combo = BONUS_OBJ_WK( ew )->combo ;
		lw->timer2 = 0 ;
		BONUS_WK( lw )->pts = BONUS_WK( ew )->pts ;
	}
}

/*==============================================================*/
/*			A line's first work: its message comes in, stays,	*/
/*			folds away and gives way to the next				*/
/*==============================================================*/
static void bonus_line_main( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	PLAYER_WORK *mw, *fw ;
	int n ;

again :
	if( !ew->routine_0 ){
		mw = ew->ef_w ;
		if( BONUS_WK( mw )->rd == BONUS_WK( mw )->wr ) return ;
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		BONUS_WK( ew )->paid = 0 ;
		bonus_req_get( mw, ew ) ;
		ew->spr_x1_flag = 0 ;
		bonus_line_start( ew ) ;
	} else if( ew->routine_0 == 2 ){
		if( ew->be_flag ){
			bonus_line_clear( ew, w ) ;
			bonus_pay( ew, w ) ;
			goto again ;	/* and the next message's line at once */
		}
	} else if( ew->routine_0 == 3 ){
		bonus_pay( ew, w ) ;
		ew->routine_0 = 1 ;
		ew->routine_1 = 0 ;
		BONUS_WK( ew )->paid = 0 ;
		ew->spr_x1_flag = 0 ;
		BONUS_WK( ew )->pts = BONUS_WK( ew )->next ;
		bonus_line_start( ew ) ;
	}
	mw = ew->ef_w ;
	if( BONUS_OBJ_WK( ew )->kind == 3 ){
		if( ew->spr_x1_flag < 10 ){
			ew->obj_no = 177 ;
			ew->obj = scene_head->obj[177] ;
		} else {
			ew->obj_no = 176 ;
			ew->obj = scene_head->obj[176] ;
		}
	}
	switch( ew->routine_1 ){
	case 0 :
		ew->timer0 ++ ;
		bonus_line_move( ew ) ;
		if( ( !BONUS_OBJ_WK( mw )->combo && !BONUS_OBJ_WK( ew )->combo ) || ( Sys->pose_end == 3 && Sys->round_over ) ) BONUS_OBJ_WK( ew )->combo = 1 ;
		if( !BONUS_OBJ_WK( ew )->combo ) ew->spr_x1_flag = mw->spr_x1_flag ;
		if( ew->timer0 > 6 ){
			ew->timer0 = 0 ;
			ew->routine_1 ++ ;
		}
		break ;
	case 1 :
		if( ( !BONUS_OBJ_WK( mw )->combo && !BONUS_OBJ_WK( ew )->combo ) || ( Sys->pose_end == 3 && Sys->round_over ) ) BONUS_OBJ_WK( ew )->combo = 1 ;
		if( !BONUS_OBJ_WK( ew )->combo ) ew->spr_x1_flag = mw->spr_x1_flag ;
		ew->timer0 ++ ;
		if( ew->timer0 <= bonus_time[BONUS_OBJ_WK( ew )->kind] ) break ;
		if( BONUS_OBJ_WK( ew )->kind == 3 && BONUS_OBJ_WK( mw )->combo && BONUS_OBJ_WK( ew )->combo == 0 ) break ;
		ew->routine_1 ++ ;
		ew->timer0 = 0 ;
		ew->obj_flag |= OBJ_SCALE ;
		ew->scale.x = 1.0f ;
		ew->scale.y = 1.0f ;
		ew->scale.z = 1.0f ;
		ew->spd.x = -1.0f / 6.0f ;
		bonus_pay( ew, w ) ;
		break ;
	case 2 :
		ew->timer0 ++ ;
		ew->scale.y += ew->spd.x ;
		if( ew->scale.y < 0.0f ) ew->scale.y = 0.0f ;
		if( ew->timer0 == 5 ){
			if( ( fw = work_get( 0, 6, 0 ) ) == 0 ) return ;
			fw->work_func = bonus_ef_main ;
			fw->disp_flag = 1 ;
			BONUS_OBJ_WK( fw )->unk_03 = 4 ;
			fw->obj_flag |= OBJ_POS | OBJ_ROT_Z | OBJ_SCALE ;
			fw->pos = ew->pos ;
			fw->scale.x = fw->scale.y = 0.0f ;
			fw->scale.z = 1.0f ;
		}
		if( ew->timer0 > 6 ){
			ew->routine_1 ++ ;
			ew->scale.y = 0.0f ;
			ew->timer0 = 0 ;
		}
		break ;
	case 3 :
		if( BONUS_OBJ_WK( ew )->kind == 3 ){
			n = ew->spr_x1_flag + 2 ;
			if( n >= 13 ) n = 13 ;
			BONUS_OBJ_WK( ew )->kind = n ;
			ew->routine_1 = 0 ;
			bonus_line_start( ew ) ;
		} else bonus_line_clear( ew, w ) ;
		break ;
	}
}

/*==============================================================*/
/*			The message's second picture, the sign, and the		*/
/*			points' end											*/
/*==============================================================*/
static void bonus_chr_main( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	PLAYER_WORK *hw ;
	PLAYER_WORK *bw ;

	if( ew->be_flag == 0 ) return ;
	bw = ew->before_w ;
	ew->be_flag = bw->be_flag ;
	hw = ew->ef_w ;
	if( BONUS_OBJ_WK( ew )->no == 11 ){
		BONUS_WK( ew )->pts = BONUS_WK( hw )->pts ;
		bonus_chr_set( ew, BONUS_OBJ_WK( ew )->kind ) ;
	}
	bonus_chr_pos( ew, hw ) ;
	if( BONUS_OBJ_WK( ew )->no == 1 && BONUS_OBJ_WK( ew )->kind == 3 ){
		if( hw->spr_x1_flag < 10 ) ew->pos.x += -0.7f ;
		else if( hw->spr_x1_flag < 100 ) ew->pos.x += -0.35f ;
	}
}

/*==============================================================*/
/*			A digit of the combo's hits, in orange				*/
/*==============================================================*/
static void bonus_combo_main( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	PLAYER_WORK *hw ;
	PLAYER_WORK *bw ;
	int n ;

	if( ew->be_flag == 0 ) return ;
	bw = ew->before_w ;
	ew->be_flag = bw->be_flag ;
	hw = ew->ef_w ;
	ew->obj_flag &= ~OBJ_SCALE ;
	ew->obj_flag |= hw->obj_flag & OBJ_SCALE ;
	ew->obj_flag |= OBJ_FADE ;
	ew->scale = hw->scale ;
	ew->col.r = 1.0f ;
	ew->col.g = 0.1875f ;
	ew->col.b = 0.0f ;
	if( hw->spr_x1_flag < 10 ) n = 6 ;
	else if( hw->spr_x1_flag < 100 ) n = 3 ;
	else n = 0 ;
	ew->pos.x = hw->pos.x + combo_x[BONUS_OBJ_WK( ew )->no + n - 2] ;
	ew->pos.y = hw->pos.y + bonus_ofs0[BONUS_OBJ_WK( ew )->no].y ;
	ew->pos.z = hw->pos.z + bonus_ofs0[BONUS_OBJ_WK( ew )->no].z ;
	bonus_combo_set( ew, hw->spr_x1_flag ) ;
	ew->scale.x = ew->scale.x * hw->scale.x ;
	ew->scale.y = ew->scale.y * hw->scale.y ;
	ew->scale.z = ew->scale.z * hw->scale.z ;
	if( BONUS_OBJ_WK( ew )->no == 4 && ew->disp_flag && hw->timer2 < hw->spr_x1_flag ){
		hw->timer2 = hw->spr_x1_flag ;
		bonus_pts_add( hw ) ;
	}
}

/*==============================================================*/
/*			A digit of the points								*/
/*==============================================================*/
static void bonus_num_main( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	PLAYER_WORK *hw ;
	PLAYER_WORK *bw ;

	if( ew->be_flag == 0 ) return ;
	bw = ew->before_w ;
	ew->be_flag = bw->be_flag ;
	hw = ew->ef_w ;
	if( ( BONUS_OBJ_WK( ew )->kind < 4 || BONUS_OBJ_WK( ew )->kind > 17 ) && !Sys->vs_flag && w->em_w->cpu_flag == 0 ){
		BONUS_WK( ew )->pts = BONUS_WK( hw )->pts ;
		bonus_chr_set( ew, BONUS_OBJ_WK( ew )->kind ) ;
	}
	bonus_chr_pos( ew, hw ) ;
}

/*==============================================================*/
/*			A line's work, by its place in the line				*/
/*==============================================================*/
static void bonus_work_main( PLAYER_WORK *ew )
{
	static void ( *main_tbl[12] )( PLAYER_WORK *ew, PLAYER_WORK *w ) = {
		bonus_line_main, bonus_chr_main, bonus_combo_main, bonus_combo_main, bonus_combo_main, bonus_chr_main,
		bonus_num_main, bonus_num_main, bonus_num_main, bonus_num_main, bonus_chr_main, bonus_chr_main
	} ;

	main_tbl[BONUS_OBJ_WK( ew )->no]( ew, ew->master_w ) ;
}

/*==============================================================*/
/*			An effect of the messages, by its kind				*/
/*==============================================================*/
static void bonus_ef_main( PLAYER_WORK *ew )
{
	switch( BONUS_OBJ_WK( ew )->unk_03 ){
	case 0 :
		bonus_ef_0( ew ) ;
		break ;
	case 1 :
		bonus_ef_1( ew ) ;
		break ;
	case 2 :
		bonus_ef_2( ew ) ;
		break ;
	case 3 :
		bonus_ef_3( ew ) ;
		break ;
	case 4 :
		bonus_ef_4( ew ) ;
		break ;
	case 5 :
		bonus_ef_5( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 0: a mark flying in two steps (not used)		*/
/*==============================================================*/
static void bonus_ef_0( PLAYER_WORK *ew )
{
	/* the places it flies through, x and y by line */
	static Float fly_pos0[3 * 2] = { -13.7f, 3.575f, -14.5f, 2.375f, -15.3f, 1.175f } ;
	static Float fly_pos1[3 * 2] = { -3.71f, 3.575f, -4.51f, 2.375f, -5.31f, 1.175f } ;
	static Float fly_pos2[3 * 2] = { -0.4466f, 6.8384f, -0.0466f, 6.8384f, 0.3534f, 6.8384f } ;

	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->disp_flag = 1 ;
		ew->rot.y = 0.0f ;
		ew->pos.x = fly_pos0[BONUS_OBJ_WK( ew )->no * 2] ;
		ew->pos.y = fly_pos0[BONUS_OBJ_WK( ew )->no * 2 + 1] ;
		if( ew->char_side ){
			ew->pos.x = -ew->pos.x ;
			ew->rot.y = 180.0f ;
		}
		ew->timer0 = 4 ;
		ew->obj_flag |= OBJ_POS | OBJ_ROT_Y | OBJ_ROT_Z ;
		ew->spd.x = ( fly_pos1[BONUS_OBJ_WK( ew )->no * 2] - fly_pos0[BONUS_OBJ_WK( ew )->no * 2] ) / 4.0f ;
		ew->spd.y = ( fly_pos1[BONUS_OBJ_WK( ew )->no * 2 + 1] - fly_pos0[BONUS_OBJ_WK( ew )->no * 2 + 1] ) / 4.0f ;
		ew->obj_no = 236 ;
		ew->obj = scene_head->obj[236] ;
		break ;
	case 1 :
		ew->pos.x += ew->spd.x ;
		ew->pos.y += ew->spd.y ;
		if( -- ew->timer0 <= 0 ){
			ew->routine_0 ++ ;
			ew->rot.z = 45.0f ;
			ew->pos.x = fly_pos1[BONUS_OBJ_WK( ew )->no * 2] ;
			ew->pos.y = fly_pos1[BONUS_OBJ_WK( ew )->no * 2 + 1] ;
			ew->spd.x = ( fly_pos2[BONUS_OBJ_WK( ew )->no * 2] - fly_pos1[BONUS_OBJ_WK( ew )->no * 2] ) / 4.0f ;
			ew->spd.y = ( fly_pos2[BONUS_OBJ_WK( ew )->no * 2 + 1] - fly_pos1[BONUS_OBJ_WK( ew )->no * 2 + 1] ) / 4.0f ;
			ew->timer0 = 4 ;
		}
		break ;
	case 2 :
		ew->pos.x += ew->spd.x ;
		ew->pos.y += ew->spd.y ;
		if( -- ew->timer0 < 0 ) work_free( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kinds 1 to 3: nothing								*/
/*==============================================================*/
static void bonus_ef_1( PLAYER_WORK *ew )
{
}

static void bonus_ef_2( PLAYER_WORK *ew )
{
}

static void bonus_ef_3( PLAYER_WORK *ew )
{
}

/*==============================================================*/
/*			Kind 4: a flash that grows, turns and fades, as a	*/
/*			line folds away										*/
/*==============================================================*/
static void bonus_ef_4( PLAYER_WORK *ew )
{
	if( ew->routine_0 == 0 ){
		ew->routine_0 ++ ;
		ew->timer0 = 12 ;
		ew->spd.x = 2.0f / ew->timer0 ;
		ew->spd.y = 90.0f / ew->timer0 ;
		ew->spd.z = 1.0f / ( ew->timer0 / 2 ) ;
		ew->obj_no = 202 ;
		ew->obj = scene_head->obj[202] ;
		ew->obj_flag |= OBJ_TRNSL ;
		ew->col.a = 0.0f ;
	}
	if( -- ew->timer0 < 0 ){
		work_free( ew ) ;
		return ;
	}
	ew->scale.x += ew->spd.x ;
	ew->scale.y += ew->spd.x ;
	ew->rot.z += ew->spd.y ;
	ew->col.a += ew->spd.z ;
	if( ew->timer0 == 6 ) ew->spd.z = -ew->spd.z ;
}

/*==============================================================*/
/*			Kind 5: the points rising to the score and fading	*/
/*==============================================================*/
static void bonus_ef_5( PLAYER_WORK *ew )
{
	Uint16 no ;

	if( ew->routine_0 == 0 ){
		ew->routine_0 ++ ;
		ew->timer0 = 24 ;
		ew->spd.x = 1.0f / ew->timer0 ;
		if( BONUS_OBJ_WK( ew )->minus == 0 ) no = 218 ;
		else no = 250 ;
		ew->obj_no = BONUS_OBJ_WK( ew )->no + no ;
		ew->obj = scene_head->obj[( Uint16 )( no + BONUS_OBJ_WK( ew )->no )] ;
		ew->scroll_u = 0.0f ;
		ew->pos.z = -10.05f ;
		ew->spd.y = -0.125f ;
		ew->col.a = 1.0f ;
		ew->obj_flag |= OBJ_TRNSL | OBJ_UV_SCROLL ;
	}
	if( -- ew->timer0 < 0 ){
		work_free( ew ) ;
		return ;
	}
	if( ew->timer0 <= 8 ) ew->col.a += ew->spd.y ;
	ew->scroll_u -= ew->spd.x ;
}
