/* The works: the pool every effect takes its work from and the pool of the fighters' shots, the
   lists that run them each frame, the two fighters' works cleared, and the draw lists that sort
   the works by priority. */
#include "player.h"

extern void *memset( void *s, int c, unsigned long n ) ;

#define WORK_W( i )	( ( PLAYER_WORK * )&work_buff[i] )
#define SHOT_W( i )	( ( PLAYER_WORK * )&shot_buff[i] )
#define PRIO_W_MAX	128	/* works in a priority's draw list */

static void pl_local_work_init( PLAYER_WORK *w ) ;
static void Work_init( void ) ;
static void Pull_work_top( PLAYER_WORK *base, PLAYER_WORK *w, Uint8 list ) ;
static void Pull_work_end( PLAYER_WORK *base, PLAYER_WORK *w, Uint8 list ) ;
static void Pull_work_prev( PLAYER_WORK *base, PLAYER_WORK *w, Uint8 list ) ;
static void Pull_work_next( PLAYER_WORK *base, PLAYER_WORK *w, Uint8 list ) ;
static void shot_set_top( PLAYER_WORK *base, PLAYER_WORK *w, Uint8 list ) ;
static void Pull_hitck_end( PLAYER_WORK *base, PLAYER_WORK *w, Uint8 list ) ;
static void Pull_hitck_prev( PLAYER_WORK *base, PLAYER_WORK *w, Uint8 list ) ;
static void Pull_hitck_next( PLAYER_WORK *base, PLAYER_WORK *w, Uint8 list ) ;


/****************************************************************/
/*			Every list emptied, the shots' too, and both		*/
/*			fighters cleared but for their entries				*/
/****************************************************************/
void Work_init_all( void )
{
	Work_chain_init( 0 ) ;
	Work_chain_init( 1 ) ;
	Work_chain_init( 2 ) ;
	Work_chain_init( 3 ) ;
	Work_chain_init( 4 ) ;
	Work_chain_init( 5 ) ;
	Work_chain_init( 6 ) ;
	Work_chain_init( 7 ) ;
	Work_chain_init( 8 ) ;
	shot_work_init() ;
	Player_work_init( 0 ) ;
	Player_work_init( 1 ) ;
	disp_prio_init() ;
}

/****************************************************************/
/*			The pools made again, and both fighters cleared		*/
/*			but for their entries								*/
/****************************************************************/
void Work_init_all_all( void )
{
	Work_init() ;
	shot_work_init() ;
	Player_work_init( 0 ) ;
	Player_work_init( 1 ) ;
	disp_prio_init() ;
}

/****************************************************************/
/*			Fighter no cleared									*/
/****************************************************************/
void Player_work_init_sys( int no )
{
	PLAYER_WORK *w = &pl_work[no] ;

	memset( w, 0, sizeof( PLAYER_WORK ) ) ;
	w->pl_index = no ;
	pl_local_work_init( w ) ;
}

/****************************************************************/
/*			Fighter no cleared but for its side's entry and		*/
/*			what follows it										*/
/****************************************************************/
void Player_work_init( int no )
{
	PLAYER_WORK *w = &pl_work[no] ;

	memset( w, 0, ( Uint32 )&( ( PLAYER_WORK * )0 )->entry_routine_1 ) ;
	pl_local_work_init( w ) ;
}

/*==============================================================*/
/*			A fighter's character, colour, data, palette and	*/
/*			opponent set from its side							*/
/*==============================================================*/
static void pl_local_work_init( PLAYER_WORK *w )
{
	w->pl_type = w->load_pl_type ;
	w->pl_color = w->load_color ;
	w->work_kind = W_PL ;
	w->pl_adrs = &pl_adrs_w[w->pl_index] ;
	w->col_no = w->pl_index == 0 ? 0 : 8 ;
	w->em_w = &pl_work[1 - w->pl_index] ;
}

/*==============================================================*/
/*			The pool's works cleared and chained, and every		*/
/*			list emptied										*/
/*==============================================================*/
static void Work_init( void )
{
	Sint32 i ;

	free_top = WORK_W( 0 ) ;
	free_end = WORK_W( WORK_MAX - 1 ) ;
	for( i = 0 ; i < WORK_MAX ; i ++ ){
		memset( WORK_W( i ), 0, WORK_SIZE ) ;
		if( i + 1 != WORK_MAX ) WORK_W( i )->before_w = WORK_W( i + 1 ) ;
	}
	for( i = 0 ; i < LIST_MAX ; i ++ ){
		work_top[i] = 0 ;
		work_end[i] = 0 ;
		work_cnt[i] = 0 ;
	}
	free_cnt = WORK_MAX ;
}

/****************************************************************/
/*			Every work of a list given back						*/
/****************************************************************/
void Work_chain_init( Uint8 list )
{
	PLAYER_WORK *w ;

	for( w = work_top[list] ; w ; w = w->behind_w ) Push_work( w ) ;
	work_top[list] = 0 ;
	work_end[list] = 0 ;
	work_cnt[list] = 0 ;
}

/****************************************************************/
/*			Each work of a list moved							*/
/****************************************************************/
void Work_move( Uint8 list )
{
	PLAYER_WORK *w ;

	w = work_top[list] ;
	if( !w ) return ;
	do {
		w->work_func( w ) ;
		w = w->behind_w ;
	} while( w ) ;
}

/****************************************************************/
/*			A free work put in a list by mode: at its top, at	*/
/*			its end, or before or behind base; 0 if none is		*/
/*			free												*/
/****************************************************************/
PLAYER_WORK *Pull_work( PLAYER_WORK *base, Uint8 list, Uint8 mode )
{
	static void ( *work_set_tbl[] )( PLAYER_WORK *base, PLAYER_WORK *w, Uint8 list ) = {
		Pull_work_top, Pull_work_end, Pull_work_next, Pull_work_prev
	} ;
	PLAYER_WORK *w ;

	if( !free_cnt ) return 0 ;
	w = free_top ;
	free_top = w->before_w ;
	if( !--free_cnt ) free_end = 0 ;
	work_cnt[list] ++ ;
	memset( w, 0, WORK_SIZE ) ;
	w->work_kind = list ;
	work_set_tbl[mode]( base, w, list ) ;
	return w ;
}

/*==============================================================*/
static void Pull_work_top( PLAYER_WORK *base, PLAYER_WORK *w, Uint8 list )
{
	if( !work_top[list] && !work_end[list] ){
		work_top[list] = work_end[list] = w ;
	} else {
		w->before_w = 0 ;
		w->behind_w = work_top[list] ;
		work_top[list]->before_w = w ;
		work_top[list] = w ;
	}
}

/*==============================================================*/
static void Pull_work_end( PLAYER_WORK *base, PLAYER_WORK *w, Uint8 list )
{
	if( !work_top[list] && !work_end[list] ){
		work_top[list] = work_end[list] = w ;
	} else {
		w->behind_w = 0 ;
		w->before_w = work_end[list] ;
		work_end[list]->behind_w = w ;
		work_end[list] = w ;
	}
}

/*==============================================================*/
static void Pull_work_prev( PLAYER_WORK *base, PLAYER_WORK *w, Uint8 list )
{
	if( !base->before_w ){
		w->before_w = 0 ;
		w->behind_w = base ;
		base->before_w = w ;
		work_top[list] = w ;
	} else {
		w->before_w = base->before_w ;
		w->behind_w = base ;
		base->before_w->behind_w = w ;
		base->before_w = w ;
	}
}

/*==============================================================*/
static void Pull_work_next( PLAYER_WORK *base, PLAYER_WORK *w, Uint8 list )
{
	if( !base->behind_w ){
		w->behind_w = 0 ;
		w->before_w = base ;
		base->behind_w = w ;
		work_end[list] = w ;
	} else {
		w->before_w = base ;
		w->behind_w = base->behind_w ;
		base->behind_w->before_w = w ;
		base->behind_w = w ;
	}
}

/****************************************************************/
/*			A work taken out of its list and given back			*/
/****************************************************************/
void Push_work( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( !w->before_w ){
		ew = w->behind_w ;
		work_top[w->work_kind] = ew ;
		if( !ew ) work_end[w->work_kind] = 0 ;
		else ew->before_w = 0 ;
	} else if( !w->behind_w ){
		ew = w->before_w ;
		work_end[w->work_kind] = ew ;
		ew->behind_w = 0 ;
	} else {
		w->before_w->behind_w = w->behind_w ;
		w->behind_w->before_w = w->before_w ;
	}
	work_cnt[w->work_kind] -- ;
	if( ( ew = free_end ) ) ew->before_w = w ;
	else free_top = w ;
	w->before_w = 0 ;
	free_end = w ;
	free_cnt ++ ;
}

/****************************************************************/
/*			The shots' pool made again and its list emptied		*/
/****************************************************************/
void shot_work_init( void )
{
	Sint32 i ;

	shot_free_top = SHOT_W( 0 ) ;
	shot_free_end = SHOT_W( SHOT_MAX - 1 ) ;
	for( i = 0 ; i < SHOT_MAX ; i ++ ){
		memset( SHOT_W( i ), 0, SHOT_SIZE ) ;
		if( i + 1 != SHOT_MAX ) SHOT_W( i )->before_w = SHOT_W( i + 1 ) ;
	}
	for( i = 0 ; i < SHOT_LIST_MAX ; i ++ ){
		shot_top[i] = 0 ;
		shot_end[i] = 0 ;
		shot_cnt[i] = 0 ;
	}
	shot_free_cnt = SHOT_MAX ;
}

/****************************************************************/
/*			Every shot of a list given back						*/
/****************************************************************/
void shot_list_kill( Uint8 list )
{
	PLAYER_WORK *w ;

	list &= 0x7f ;
	for( w = shot_top[list] ; w ; w = w->behind_w ) Push_hitck( w ) ;
	shot_top[list] = 0 ;
	shot_end[list] = 0 ;
	shot_cnt[list] = 0 ;
}

/****************************************************************/
/*			Each shot of a list moved							*/
/****************************************************************/
void shot_list_move( Uint8 list )
{
	PLAYER_WORK *w ;

	list &= 0x7f ;
	w = shot_top[list] ;
	if( !w ) return ;
	do {
		w->work_func( w ) ;
		w = w->behind_w ;
	} while( w ) ;
}

/****************************************************************/
/*			A free shot's work put in a list, as Pull_work		*/
/****************************************************************/
PLAYER_WORK *Pull_hitck( PLAYER_WORK *base, Uint8 list, Uint8 mode )
{
	static void ( *shot_set_tbl[] )( PLAYER_WORK *base, PLAYER_WORK *w, Uint8 list ) = {
		shot_set_top, Pull_hitck_end, Pull_hitck_next, Pull_hitck_prev
	} ;
	PLAYER_WORK *w ;

	if( !shot_free_cnt ) return 0 ;
	w = shot_free_top ;
	shot_free_top = w->before_w ;
	if( !--shot_free_cnt ) shot_free_end = 0 ;
	shot_cnt[list & 0x7f] ++ ;
	memset( w, 0, SHOT_SIZE ) ;
	w->work_kind = list ;
	shot_set_tbl[mode]( base, w, list & 0x7f ) ;
	return w ;
}

/*==============================================================*/
static void shot_set_top( PLAYER_WORK *base, PLAYER_WORK *w, Uint8 list )
{
	if( !shot_top[list] && !shot_end[list] ){
		shot_top[list] = shot_end[list] = w ;
	} else {
		w->before_w = 0 ;
		w->behind_w = shot_top[list] ;
		shot_top[list]->before_w = w ;
		shot_top[list] = w ;
	}
}

/*==============================================================*/
static void Pull_hitck_end( PLAYER_WORK *base, PLAYER_WORK *w, Uint8 list )
{
	if( !shot_top[list] && !shot_end[list] ){
		shot_top[list] = shot_end[list] = w ;
	} else {
		w->behind_w = 0 ;
		w->before_w = shot_end[list] ;
		shot_end[list]->behind_w = w ;
		shot_end[list] = w ;
	}
}

/*==============================================================*/
static void Pull_hitck_prev( PLAYER_WORK *base, PLAYER_WORK *w, Uint8 list )
{
	if( !base->before_w ){
		w->before_w = 0 ;
		w->behind_w = base ;
		base->before_w = w ;
		shot_top[list] = w ;
	} else {
		w->before_w = base->before_w ;
		w->behind_w = base ;
		base->before_w->behind_w = w ;
		base->before_w = w ;
	}
}

/*==============================================================*/
static void Pull_hitck_next( PLAYER_WORK *base, PLAYER_WORK *w, Uint8 list )
{
	if( !base->behind_w ){
		w->behind_w = 0 ;
		w->before_w = base ;
		base->behind_w = w ;
		shot_end[list] = w ;
	} else {
		w->before_w = base ;
		w->behind_w = base->behind_w ;
		base->behind_w->before_w = w ;
		base->behind_w = w ;
	}
}

/****************************************************************/
/*			A shot taken out of its list and given back			*/
/****************************************************************/
void Push_hitck( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( !w->before_w ){
		ew = w->behind_w ;
		shot_top[w->work_kind & 0x7f] = ew ;
		if( !ew ) shot_end[w->work_kind & 0x7f] = 0 ;
		else ew->before_w = 0 ;
	} else if( !w->behind_w ){
		ew = w->before_w ;
		shot_end[w->work_kind & 0x7f] = ew ;
		ew->behind_w = 0 ;
	} else {
		w->before_w->behind_w = w->behind_w ;
		w->behind_w->before_w = w->before_w ;
	}
	shot_cnt[w->work_kind & 0x7f] -- ;
	if( ( ew = shot_free_end ) ) ew->before_w = w ;
	else shot_free_top = w ;
	w->before_w = 0 ;
	shot_free_end = w ;
	shot_free_cnt ++ ;
}

/****************************************************************/
/*			A work put in its priority's draw list				*/
/****************************************************************/
void disp_prio_set( PLAYER_WORK *w )
{
	Sint8 prio = w->prio ;

	if( disp_prio_cnt[prio] < PRIO_W_MAX ) disp_prio_w[prio][disp_prio_cnt[prio] ++] = w ;
}

/****************************************************************/
/*			Every draw list emptied								*/
/****************************************************************/
void disp_prio_init( void )
{
	int i ;

	for( i = 0 ; i < PRIO_MAX ; i ++ ) disp_prio_cnt[i] = 0 ;
}

/****************************************************************/
/*			Each draw list sorted, its highest sub_prio first	*/
/****************************************************************/
void disp_prio_sort( void )
{
	PLAYER_WORK *w0, *w1 ;
	int i, j, k ;

	for( i = 0 ; i < PRIO_MAX ; i ++ ){
		if( disp_prio_cnt[i] >= 2 ){
			for( j = 0 ; j < disp_prio_cnt[i] - 1 ; j ++ ){
				for( k = j + 1 ; k < disp_prio_cnt[i] ; k ++ ){
					w0 = disp_prio_w[i][j] ;
					w1 = disp_prio_w[i][k] ;
					if( w0->sub_prio < w1->sub_prio ){
						disp_prio_w[i][j] = w1 ;
						disp_prio_w[i][k] = w0 ;
					}
				}
			}
		}
	}
}

/****************************************************************/
/*			The fighters shown put in their draw lists			*/
/****************************************************************/
void pl_disp_prio_set( void )
{
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		w = &pl_work[i] ;
		if( w->disp_flag ) disp_prio_set( w ) ;
	}
}

/****************************************************************/
/*			A list's works shown put in their draw lists		*/
/****************************************************************/
void work_list_disp( Uint8 list )
{
	PLAYER_WORK *w ;

	w = work_top[list] ;
	if( !w ) return ;
	do {
		if( w->disp_flag ) disp_prio_set( w ) ;
		w = w->behind_w ;
	} while( w ) ;
}

/****************************************************************/
/*			The shots shown put in their draw lists				*/
/****************************************************************/
void shot_list_disp( Uint8 list )
{
	PLAYER_WORK *w ;

	list &= 0x7f ;
	w = shot_top[list] ;
	if( !w ) return ;
	do {
		if( w->disp_flag ) disp_prio_set( w ) ;
		w = w->behind_w ;
	} while( w ) ;
}
