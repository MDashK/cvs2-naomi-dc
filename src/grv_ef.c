/* The after-images of a move, by the fighter's groove: two copies of the fighter that trail it,
   drawn at its places of some frames before, kept in a ring of places for each side. */
#include "player.h"

extern void *memset( void *s, int c, unsigned long n ) ;

/* each move's after-images: how far apart they trail, and how solid each is */
typedef struct GRV_IMG {
	Sint32	cnt ;		/* 000: the frames between the two */
	Float	a[2] ;		/* 004 */
} GRV_IMG ;

static const GRV_IMG grv_img_tbl[11] = {
	{ 12, { 0.5f, 0.7f } }, { 6, { 0.5f, 0.7f } }, { 6, { 0.5f, 0.7f } }, { 12, { 0.5f, 0.7f } },
	{ 6, { 0.5f, 0.7f } }, { 12, { 0.5f, 0.7f } }, { 6, { 0.5f, 0.7f } }, { 3, { 0.5f, 0.7f } },
	{ 6, { 0.5f, 0.7f } }, { 6, { 0.5f, 0.7f } }, { 6, { 0.5f, 0.7f } },
} ;

/* their colours, 0xaarrggbb, by the attack's strength */
static const Uint32 grv_col_tbl[3] = { 0xff999999, 0xff6060ff, 0xffff2020 } ;

static void ef_zanzo_move00( PLAYER_WORK *ew ) ;
static void ef_zanzo_move01( PLAYER_WORK *ew ) ;
static void ef_zanzo_move02( PLAYER_WORK *ew ) ;
static void ef_zanzo_move03( PLAYER_WORK *ew ) ;
static void ef_zanzo_move04( PLAYER_WORK *ew ) ;
static void ef_zanzo_move05( PLAYER_WORK *ew ) ;
static void ef_zanzo_move06( PLAYER_WORK *ew ) ;
static void ef_zanzo_move07( PLAYER_WORK *ew ) ;
static void ef_zanzo_move08( PLAYER_WORK *ew ) ;
static void ef_zanzo_move09( PLAYER_WORK *ew ) ;
static void ef_zanzo_move0A( PLAYER_WORK *ew ) ;
static void ef_zanzo_int00( PLAYER_WORK *ew ) ;
static void ef_zanzo_int01( PLAYER_WORK *ew ) ;
static void ef_zanzo_int05( PLAYER_WORK *ew ) ;
static void ef_zanzo_int06( PLAYER_WORK *ew ) ;
static void ef_zanzo_int07( PLAYER_WORK *ew ) ;
static void ef_zanzo_int08( PLAYER_WORK *ew ) ;
static void ef_zanzo_int( PLAYER_WORK *ew ) ;
static void ef_zanzo_mov00( PLAYER_WORK *ew ) ;
static void ef_zanzo_mov01( PLAYER_WORK *ew ) ;
static void ef_zanzo_mov02( PLAYER_WORK *ew ) ;
static void ef_zanzo_mov03( PLAYER_WORK *ew ) ;
static void ef_zanzo_mov04( PLAYER_WORK *ew ) ;
static void ef_zanzo_mov05( PLAYER_WORK *ew ) ;
static void ef_zanzo_mov06( PLAYER_WORK *ew ) ;
static void ef_zanzo_mov07( PLAYER_WORK *ew ) ;
static void ef_zanzo_mov08( PLAYER_WORK *ew ) ;
static void ef_zanzo_mov09( PLAYER_WORK *ew ) ;
static void ef_zanzo_mov0A( PLAYER_WORK *ew ) ;
static void ef_zanzo_mov( PLAYER_WORK *ew ) ;
static void ef_zanzo_die( PLAYER_WORK *ew ) ;
static void ef_zanzo_ers( PLAYER_WORK *ew ) ;
static void afterimg_move( PLAYER_WORK *ew ) ;
static void init_pl_bak_data( Uint16 side, int no ) ;


/****************************************************************/
/*			A move's after-images, of kind no, unless the		*/
/*			fighter is held or has them off						*/
/****************************************************************/
void ef_zanzo_set( PLAYER_WORK *w, int no )
{
	static void ( *grv_main_tbl[11] )( PLAYER_WORK *ew ) = {
		ef_zanzo_move00, ef_zanzo_move01, ef_zanzo_move02, ef_zanzo_move03, ef_zanzo_move04, ef_zanzo_move05,
		ef_zanzo_move06, ef_zanzo_move07, ef_zanzo_move08, ef_zanzo_move09, ef_zanzo_move0A,
	} ;
	PLAYER_WORK *ew ;
	int i ;

	if( w->orig_combo_timer != 0 ) return ;
#ifdef CVS2_REV2
	if( w->sa_cancel_flag == 1 ) return ;
#else
	if( w->sa_cancel_flag != 0 ) return ;
#endif
	for( i = 0 ; i < 2 ; i ++ ){
		if( ( ew = Pull_work( 0, 0, 0 ) ) == 0 ) break ;
		ew->work_func = grv_main_tbl[no] ;
		ew->master_w = w ;
		ew->pl_type = w->pl_type ;
		ew->char_side = w->pl_index ;
		ew->spr_x1_flag = w->spr_x1_flag ;
		ew->disp_flag = 0 ;
		ew->obj_flag = 0 ;
		/* an afterimage's bytes: sub_no its number (0 the first), type its kind, sub_type 1 for grooves 3 to 5 */
		ew->sub_no = i ;
		ew->type = no ;
		ew->timer2 = w->atck_level ;
		switch( w->groove_type ){
		case 0 :
		case 1 :
		case 2 :
		case -1 :
			ew->sub_type = 0 ;
			break ;
		case 3 :
		case 4 :
		case 5 :
			ew->sub_type = 1 ;
			break ;
		}
		ew->trnsl_src = 4 ;
		ew->trnsl_dst = 5 ;
		ew->prio = w->prio ;
		ew->sub_prio = 1 ;
	}
}

/*==============================================================*/
/*			Each kind's routines, run while its fighter is the	*/
/*			same													*/
/*==============================================================*/
static void ef_zanzo_move00( PLAYER_WORK *ew )
{
	static void ( *grv0_tbl[4] )( PLAYER_WORK *ew ) = { ef_zanzo_int00, ef_zanzo_mov00, ef_zanzo_die, ef_zanzo_ers } ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	grv0_tbl[ew->routine_0]( ew ) ;
}

static void ef_zanzo_move01( PLAYER_WORK *ew )
{
	static void ( *grv1_tbl[4] )( PLAYER_WORK *ew ) = { ef_zanzo_int01, ef_zanzo_mov01, ef_zanzo_die, ef_zanzo_ers } ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	grv1_tbl[ew->routine_0]( ew ) ;
}

static void ef_zanzo_move02( PLAYER_WORK *ew )
{
	static void ( *grv2_tbl[4] )( PLAYER_WORK *ew ) = { ef_zanzo_int01, ef_zanzo_mov02, ef_zanzo_die, ef_zanzo_ers } ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	grv2_tbl[ew->routine_0]( ew ) ;
}

static void ef_zanzo_move03( PLAYER_WORK *ew )
{
	static void ( *grv3_tbl[4] )( PLAYER_WORK *ew ) = { ef_zanzo_int01, ef_zanzo_mov03, ef_zanzo_die, ef_zanzo_ers } ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	grv3_tbl[ew->routine_0]( ew ) ;
}

static void ef_zanzo_move04( PLAYER_WORK *ew )
{
	static void ( *grv4_tbl[4] )( PLAYER_WORK *ew ) = { ef_zanzo_int01, ef_zanzo_mov04, ef_zanzo_die, ef_zanzo_ers } ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	grv4_tbl[ew->routine_0]( ew ) ;
}

static void ef_zanzo_move05( PLAYER_WORK *ew )
{
	static void ( *grv5_tbl[4] )( PLAYER_WORK *ew ) = { ef_zanzo_int05, ef_zanzo_mov05, ef_zanzo_die, ef_zanzo_ers } ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	grv5_tbl[ew->routine_0]( ew ) ;
}

static void ef_zanzo_move06( PLAYER_WORK *ew )
{
	static void ( *grv6_tbl[4] )( PLAYER_WORK *ew ) = { ef_zanzo_int06, ef_zanzo_mov06, ef_zanzo_die, ef_zanzo_ers } ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	grv6_tbl[ew->routine_0]( ew ) ;
}

static void ef_zanzo_move07( PLAYER_WORK *ew )
{
	static void ( *grv7_tbl[4] )( PLAYER_WORK *ew ) = { ef_zanzo_int07, ef_zanzo_mov07, ef_zanzo_die, ef_zanzo_ers } ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	grv7_tbl[ew->routine_0]( ew ) ;
}

static void ef_zanzo_move08( PLAYER_WORK *ew )
{
	static void ( *grv8_tbl[4] )( PLAYER_WORK *ew ) = { ef_zanzo_int08, ef_zanzo_mov08, ef_zanzo_die, ef_zanzo_ers } ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	grv8_tbl[ew->routine_0]( ew ) ;
}

static void ef_zanzo_move09( PLAYER_WORK *ew )
{
	static void ( *grv9_tbl[4] )( PLAYER_WORK *ew ) = { ef_zanzo_int01, ef_zanzo_mov09, ef_zanzo_die, ef_zanzo_ers } ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	grv9_tbl[ew->routine_0]( ew ) ;
}

static void ef_zanzo_move0A( PLAYER_WORK *ew )
{
	static void ( *grv10_tbl[4] )( PLAYER_WORK *ew ) = { ef_zanzo_int01, ef_zanzo_mov0A, ef_zanzo_die, ef_zanzo_ers } ;
	PLAYER_WORK *w = ew->master_w ;

	if( w->pl_type != ew->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	grv10_tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			Set up, in the colour of the attack's strength		*/
/*==============================================================*/
static void ef_zanzo_int00( PLAYER_WORK *ew )
{
	ef_zanzo_int( ew ) ;
	ew->obj_flag |= OBJ_FADE ;
	ew->col.r = ( ( grv_col_tbl[ew->timer2] >> 16 ) & 0xff ) / 255.0f ;
	ew->col.g = ( ( grv_col_tbl[ew->timer2] >> 8 ) & 0xff ) / 255.0f ;
	ew->col.b = ( grv_col_tbl[ew->timer2] & 0xff ) / 255.0f ;
}

/*==============================================================*/
/*			Set up													*/
/*==============================================================*/
static void ef_zanzo_int01( PLAYER_WORK *ew )
{
	ef_zanzo_int( ew ) ;
}

/*==============================================================*/
/*			Set up, in blue										*/
/*==============================================================*/
static void ef_zanzo_int05( PLAYER_WORK *ew )
{
	ef_zanzo_int( ew ) ;
	ew->obj_flag |= OBJ_FADE ;
	ew->col.r = 0.0f ;
	ew->col.g = 173.0f / 255.0f ;
	ew->col.b = 1.0f ;
}

/*==============================================================*/
/*			Set up, for 30 frames								*/
/*==============================================================*/
static void ef_zanzo_int06( PLAYER_WORK *ew )
{
	ew->timer0 = 30 ;
	ef_zanzo_int( ew ) ;
}

/*==============================================================*/
/*			Set up, for 8 frames									*/
/*==============================================================*/
static void ef_zanzo_int07( PLAYER_WORK *ew )
{
	ew->timer0 = 8 ;
	ef_zanzo_int( ew ) ;
}

/*==============================================================*/
/*			Set up, in the medium attack's colour				*/
/*==============================================================*/
static void ef_zanzo_int08( PLAYER_WORK *ew )
{
	ef_zanzo_int( ew ) ;
	ew->obj_flag |= OBJ_FADE ;
	ew->col.r = ( ( grv_col_tbl[1] >> 16 ) & 0xff ) / 255.0f ;
	ew->col.g = ( ( grv_col_tbl[1] >> 8 ) & 0xff ) / 255.0f ;
	ew->col.b = ( grv_col_tbl[1] & 0xff ) / 255.0f ;
}

/*==============================================================*/
/*			A copy of the fighter as it stands, hidden till it	*/
/*			has its trail; the side's ring set up				*/
/*==============================================================*/
static void ef_zanzo_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	ew->pl_adrs = w->pl_adrs ;
	ew->cg_adrs = w->cg_adrs ;
	ew->spr_no = w->spr_no ;
	ew->xyz = w->xyz ;
	ew->obj_flag = OBJ_TRNSL ;
	ew->col.a = grv_img_tbl[ew->type].a[ew->sub_no] ;
	ew->scale = w->scale ;
	ew->col_flag = 1 ;
	ew->col_no = w->col_no ;
	ew->rl_flag = w->rl_flag ;
	ew->cg_ctr = grv_img_tbl[ew->type].cnt * ( 2 - ew->sub_no ) ;
	ew->disp_flag = 0 ;
	init_pl_bak_data( w->pl_index, ew->type ) ;
}

/*==============================================================*/
/*			Trail the fighter while it is in its move			*/
/*==============================================================*/
static void ef_zanzo_mov00( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( w->routine_0 != 1 || w->routine_1 || w->routine_2 != 8 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		return ;
	}
	ef_zanzo_mov( ew ) ;
}

static void ef_zanzo_mov01( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( w->routine_0 != 1 || w->routine_1 || w->routine_2 != 3 || w->routine_3 != 1 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		return ;
	}
	ef_zanzo_mov( ew ) ;
}

static void ef_zanzo_mov02( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( w->routine_0 != 1 || w->routine_1 || w->routine_2 != 10 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		return ;
	}
	ef_zanzo_mov( ew ) ;
}

static void ef_zanzo_mov03( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( w->routine_0 != 1 || w->routine_1 || w->routine_2 != 7 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		return ;
	}
	ef_zanzo_mov( ew ) ;
}

static void ef_zanzo_mov04( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( w->dam_r_no != 4 || w->routine_3 < 3 || w->routine_3 > 5
	 || ( w->routine_0 == 1 && w->routine_1 == 1 && w->routine_2 == 2 && w->routine_3 == 0 ) ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		return ;
	}
	ef_zanzo_mov( ew ) ;
}

static void ef_zanzo_mov05( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( !w->orig_combo_timer ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		return ;
	}
	ef_zanzo_mov( ew ) ;
}

static void ef_zanzo_mov06( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( w->routine_0 != 1 || w->routine_1 || w->routine_2 != 7 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		return ;
	}
	ef_zanzo_mov( ew ) ;
}

static void ef_zanzo_mov07( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( w->routine_0 != 1 || w->routine_1 || w->routine_2 != 14 || -- ew->timer0 < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		return ;
	}
	ef_zanzo_mov( ew ) ;
}

static void ef_zanzo_mov08( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( w->routine_0 != 1 || w->routine_1 || w->routine_2 != 7 || ew->spr_no == w->timer1 || w->timer1 == 0 || w->orig_combo_timer != 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		return ;
	}
	ef_zanzo_mov( ew ) ;
}

static void ef_zanzo_mov09( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( w->routine_0 != 1 || w->routine_1 || w->routine_2 != 9 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		return ;
	}
	ef_zanzo_mov( ew ) ;
}

static void ef_zanzo_mov0A( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( w->routine_0 != 1 || w->routine_1 || w->routine_2 != 19 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		return ;
	}
	ef_zanzo_mov( ew ) ;
}

/*==============================================================*/
/*			Shown with the fighter once its wait is over, just	*/
/*			behind it, at a place from its ring					*/
/*==============================================================*/
static void ef_zanzo_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;

	if( -- ew->cg_ctr < 0 ){
		ew->disp_flag = w->disp_flag ;
		ew->cg_ctr = -1 ;
	}
	ew->prio = w->prio ;
	ew->sub_prio = w->sub_prio + 1 ;
	ew->scale = w->scale ;
	afterimg_move( ew ) ;
}

/*==============================================================*/
/*			Hidden, then freed									*/
/*==============================================================*/
static void ef_zanzo_die( PLAYER_WORK *ew )
{
	ew->disp_flag = 0 ;
	ew->routine_0 ++ ;
}

static void ef_zanzo_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/*==============================================================*/
/*			The first image writes the fighter's place into the	*/
/*			ring; each moves on a place in it and takes that		*/
/*==============================================================*/
static void afterimg_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_w ;
	Uint16 side = w->pl_index ;

	if( !ew->sub_no ){
		afterimg_top[side][ew->sub_no]->x = w->xyz.x.w.h ;
		afterimg_top[side][ew->sub_no]->y = w->xyz.y.w.h ;
		afterimg_top[side][ew->sub_no]->no = w->spr_no ;
		afterimg_top[side][ew->sub_no]->rl_flag = w->rl_flag ;
	}
	afterimg_top[side][ew->sub_no] = afterimg_top[side][ew->sub_no]->next ;
	ew->xyz.x.w.h = afterimg_top[side][ew->sub_no]->x ;
	ew->xyz.y.w.h = afterimg_top[side][ew->sub_no]->y ;
	ew->spr_no = afterimg_top[side][ew->sub_no]->no ;
	ew->rl_flag = afterimg_top[side][ew->sub_no]->rl_flag ;
}

/*==============================================================*/
/*			A side's ring cleared and linked, twice the kind's	*/
/*			gap long, with its images a gap apart				*/
/*==============================================================*/
static void init_pl_bak_data( Uint16 side, int no )
{
	Sint32 i ;
	int n ;

	memset( afterimg_buf[side], 0, sizeof( afterimg_buf[side] ) ) ;
	n = grv_img_tbl[no].cnt ;
	for( i = 0 ; i < n * 2 - 1 ; i ++ ) afterimg_buf[side][i].next = &afterimg_buf[side][i + 1] ;
	afterimg_buf[side][n * 2 - 1].next = &afterimg_buf[side][0] ;
	for( i = 0 ; i < 2 ; i ++ ) afterimg_top[side][i] = &afterimg_buf[side][n * i] ;
}
