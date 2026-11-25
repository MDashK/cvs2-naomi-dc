/* The computer's level of play: points, 0 to 255, that the human side earns as the fight goes on,
   by the time, the vitality and the moves it makes, and the level they give (Sys->cpu_level). */
#include "player.h"

/* the 32 starts the computer's script picks from, by chance */
typedef struct {
	Sint8	no[32] ;	/* each start: 64, 0 or 32 */
} PICK_TBL ;

static Uint8 start_lv_tbl[8] = { 5, 7, 7, 9, 14, 19, 23, 31 } ;	/* the level to start at, by the difficulty */
static Uint8 start_lv_tbl1[8] = { 3, 4, 4, 4, 4, 4, 4, 5 } ;		/* not used */
static Uint8 start_lv_tbl2[8] = { 3, 4, 4, 4, 4, 4, 4, 5 } ;		/* not used */
static Sint16 cut_tbl[8] = { 12, 8, 7, 6, 4, 3, 2, 0 } ;		/* the points lost each round, by the difficulty */
static Sint16 cut_rand_tbl[32] = {
	8, 4, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, -4, -4, -4, -4, -4, -4, -8, -8, -8, -8,
} ;
/* the level to start each round at, by the difficulty and the rounds won */
static Sint16 round_lv_tbl[8][6] = {
	{ 5, 6, 10, 11, 13, 16 }, { 7, 9, 12, 16, 17, 18 }, { 8, 10, 12, 16, 20, 24 }, { 9, 11, 16, 21, 23, 25 },
	{ 14, 16, 20, 26, 28, 30 }, { 19, 21, 25, 29, 31, 31 }, { 23, 25, 29, 30, 31, 31 }, { 31, 31, 31, 31, 31, 31 },
} ;
static Sint16 unused_tbl[16] = { 24, 32, 24, 16, 48, 32, 32, 16, 48, 64, 48, 48, 48, 48, 48, 48 } ;	/* not used */
static Sint16 cont_rand_tbl[32] = {
	8, 8, 8, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, -8, -8, -8, -8, -8, -8, -16, -16, -24,
} ;
/* the computer's picks of where its scripts start: of 32, how many at 0 and how many at 32 (the rest
   at 64), by the difficulty, the stage's look and the rounds won */
static Sint8 pick_tbl[8][4][12] = {
	{
		{ 32, 0, 32, 0, 32, 0, 32, 0, 32, 0, 32, 0 }, { 32, 0, 32, 0, 32, 0, 32, 0, 32, 0, 32, 0 },
		{ 32, 0, 32, 0, 31, 1, 32, 0, 29, 3, 32, 0 }, { 32, 0, 32, 0, 29, 3, 32, 0, 28, 4, 32, 0 },
	}, {
		{ 32, 0, 31, 1, 30, 2, 28, 4, 25, 6, 18, 11 }, { 31, 1, 30, 2, 29, 3, 27, 5, 25, 6, 16, 12 },
		{ 31, 1, 29, 3, 28, 4, 26, 6, 25, 6, 15, 13 }, { 31, 1, 28, 4, 26, 5, 25, 6, 25, 6, 14, 14 },
	}, {
		{ 32, 0, 31, 1, 28, 4, 20, 10, 25, 6, 18, 11 }, { 31, 1, 30, 2, 27, 5, 18, 11, 25, 6, 16, 12 },
		{ 31, 1, 29, 3, 26, 6, 17, 12, 25, 6, 15, 13 }, { 31, 1, 28, 4, 24, 7, 15, 13, 25, 6, 14, 14 },
	}, {
		{ 32, 0, 31, 1, 28, 4, 20, 10, 25, 6, 18, 11 }, { 31, 1, 30, 2, 27, 5, 18, 11, 25, 6, 16, 12 },
		{ 31, 1, 29, 3, 26, 6, 17, 12, 25, 6, 15, 13 }, { 31, 1, 28, 4, 24, 7, 15, 13, 25, 6, 14, 14 },
	}, {
		{ 30, 2, 29, 3, 27, 5, 20, 9, 25, 7, 18, 10 }, { 28, 3, 27, 4, 25, 6, 18, 10, 23, 8, 16, 11 },
		{ 26, 4, 25, 5, 23, 7, 16, 11, 21, 9, 14, 12 }, { 24, 5, 23, 6, 21, 8, 14, 12, 19, 10, 12, 13 },
	}, {
		{ 24, 5, 23, 6, 12, 13, 10, 14, 8, 15, 6, 16 }, { 22, 6, 21, 7, 10, 14, 8, 15, 6, 16, 4, 17 },
		{ 20, 7, 19, 8, 8, 15, 6, 16, 4, 17, 2, 18 }, { 18, 8, 17, 9, 6, 16, 4, 17, 2, 18, 0, 19 },
	}, {
		{ 0, 24, 0, 22, 0, 16, 0, 14, 0, 12, 0, 10 }, { 0, 23, 0, 21, 0, 15, 0, 13, 0, 11, 0, 9 },
		{ 0, 22, 0, 20, 0, 14, 0, 12, 0, 10, 0, 8 }, { 0, 21, 0, 19, 0, 13, 0, 11, 0, 9, 0, 7 },
	}, {
		{ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
		{ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
	},
} ;

static Sint16 lv_point ;	/* the points, 0 to 255: 8 to a level */
static Sint16 lv_timer ;	/* the frames to the next points for the time */
static Uint8 lv_hold ;		/* the rounds the points are kept for, after a continue */

#ifdef TARGET_DC
static Sint8 level_on_ck( void ) ;
#endif
static void level_update( void ) ;
static void level_fix( void ) ;
static void level_get( void ) ;
static void point_cut( void ) ;
static void point_time( void ) ;
static void point_init( void ) ;
static void level_side_set( void ) ;
static void side_level_set( PLAYER_WORK *w ) ;
static void point_add( Sint16 n ) ;
static void point_clamp( void ) ;
static Sint8 point_off_ck( PLAYER_WORK *w ) ;
static void script_rank_set( void ) ;
static void side_script_rank_set( PLAYER_WORK *w ) ;
static void pick_none( void ) ;

/*==============================================================*/
/*	The game's start: the level by the difficulty				*/
/*==============================================================*/
void cpu_level_init( void )
{
	Sys->cpu_level = start_lv_tbl[Sys->cpu_difficulty] ;
	lv_point = Sys->cpu_level << 3 ;
	lv_timer = 1920 ;
	lv_hold = 0 ;
}

#ifdef TARGET_DC
/* whether the points count, by the mode: in versus and replays both levels are a middle one */
static Sint8 level_on_ck( void )
{
	PLAYER_WORK *w ;

	if( Sys->home_mode == HOME_TRAINING ){
		if( Sys->vs_flag == 0 ) return 0 ;
		else {
			pl_work[0].cpu_level = 16 ;
			pl_work[1].cpu_level = 16 ;
			if( Sys->pause_side == 1 ) w = &pl_work[1] ;
			else w = &pl_work[0] ;
			return w->cpu_flag ;
		}
	} else if( Sys->home_mode == HOME_VERSUS || Sys->home_mode == HOME_REPLAY ){
		pl_work[0].cpu_level = 16 ;
		pl_work[1].cpu_level = 16 ;
		if( pl_work[0].cpu_flag || pl_work[1].cpu_flag ) return 1 ;
	} else {
		if( Sys->vs_flag == 0 ) return 1 ;
	}
	return 0 ;
}
#endif

static void level_update( void )
{
	point_init() ;
	point_clamp() ;
	level_get() ;
	level_side_set() ;
}

/* a round's start */
void cpu_level_set( void )
{
#ifdef TARGET_DC
	if( level_on_ck() ) level_update() ;
	else level_fix() ;
#else
	if( Sys->vs_flag ) level_fix() ;
	else level_update() ;
#endif
}

/* the time's points started again; the human side's level a middle one */
void cpu_level_reset( void )
{
	lv_timer = 1920 ;
#ifdef TARGET_DC
	if( Sys->vs_flag ){
		if( level_on_ck() ) level_update() ;
		else level_fix() ;
	}
#else
	if( Sys->vs_flag ) level_fix() ;
#endif
	else if( pl_work[0].cpu_flag == 0 ) pl_work[0].cpu_level = 16 ;
	else pl_work[1].cpu_level = 16 ;
}

static void level_fix( void )
{
	pl_work[0].cpu_level = 16 ;
	pl_work[1].cpu_level = 16 ;
}

/* each frame of the fight */
void cpu_level_frame( void )
{
#ifdef TARGET_DC
	if( level_on_ck() == 0 ) return ;
#else
	if( Sys->vs_flag ) return ;
#endif
	script_rank_set() ;
	point_time() ;
	point_clamp() ;
	level_get() ;
	level_side_set() ;
}

static void level_get( void )
{
	Sys->cpu_level = lv_point / 8 ;
}

static void point_cut( void )
{
	lv_point -= cut_tbl[Sys->cpu_difficulty] ;
	lv_point -= cut_rand_tbl[random() & 31] ;
}

/* 8 points each 32 seconds */
static void point_time( void )
{
	lv_timer -- ;
	if( lv_timer <= 0 ){
		lv_timer = 1920 ;
		point_add( 8 ) ;
	}
}

static void point_init( void )
{
	Sint8 n ;
	Sint16 lv ;

	if( lv_hold ){
		lv_hold -- ;
	} else {
#ifdef TARGET_DC
		if( Sys->home_mode == HOME_SURVIVAL ){	/* survival: by the wins of ten */
			n = Sys->stage_cnt % 10 ;
			if( n <= 5 ){
				lv = round_lv_tbl[Sys->cpu_difficulty][n] ;
				lv_point = lv << 3 ;
			}
		} else
#endif
		{
			n = Sys->stage_cnt ;
			if( n > 5 ) n = 5 ;
			lv = round_lv_tbl[Sys->cpu_difficulty][n] ;
			lv_point = lv << 3 ;
		}
	}
}

static void level_side_set( void )
{
	side_level_set( &pl_work[0] ) ;
	side_level_set( &pl_work[1] ) ;
}

/* the computer's side plays at the level */
static void side_level_set( PLAYER_WORK *w )
{
	if( w->cpu_flag && w->be_flag ) w->cpu_level = Sys->cpu_level ;
}

static void point_add( Sint16 n )
{
	lv_point += n ;
	point_clamp() ;
}

static void point_clamp( void )
{
	if( lv_point < 0 ) lv_point = 0 ;
	else if( lv_point >= 256 ) lv_point = 255 ;
}

/*==============================================================*/
/*	A continue: points lost by the continues, and by chance		*/
/*==============================================================*/
void cpu_level_cont( PLAYER_WORK *w )
{
	if( !Sys->country ){
		cpu_level_set() ;
		lv_hold = 1 ;
	}
	if( random() & 1 ) lv_point -= w->cont_cnt * 48 ;
	else lv_point -= w->cont_cnt * 64 ;
	point_add( cont_rand_tbl[random() & 31] ) ;
	point_clamp() ;
}

/*==============================================================*/
/*	A round won: points by the time left, by the vitality of	*/
/*	the human side, and by its winning								*/
/*==============================================================*/
void cpu_level_win( void )
{
	PLAYER_WORK *w ;
	Sint16 n ;

#ifdef TARGET_DC
	if( level_on_ck() ){
#else
	if( Sys->vs_flag == 0 ){
#endif
		n = 16 ;
		if( Sys->round_time < 80 ){
			n = 6 ;
			if( Sys->round_time < 60 ){
				n = 4 ;
				if( Sys->round_time < 40 ){
					n = 6 ;
					if( Sys->round_time < 20 ) n = 10 ;
				}
			}
		}
		point_add( n ) ;
		if( !pl_work[Sys->winner].cpu_flag ){
			w = &pl_work[( Sys->winner ^ 1 ) & 1] ;
			n = 16 ;
			if( w->vitality < 11200 ){
				n = 10 ;
				if( w->vitality < 8000 ){
					n = 8 ;
					if( w->vitality < 4800 ){
						n = 0 ;
						if( w->vitality < 1600 ) n = -8 ;
					}
				}
			}
			point_add( n ) ;
		}
		if( Sys->time_over ){
			n = 2 ;
			if( pl_work[Sys->winner].cpu_flag ) n = -8 ;
			point_add( n ) ;
		}
		point_cut() ;
		point_clamp() ;
		level_get() ;
	}
}

/* no points for the computer's side */
static Sint8 point_off_ck( PLAYER_WORK *w )
{
#ifdef TARGET_DC
	if( level_on_ck() == 0 ) return 1 ;
#endif
	if( Sys->vs_flag ) return 1 ;
	if( w->cpu_flag ) return 1 ;
	return 0 ;
}

/*==============================================================*/
/*	The human side's points for its moves						*/
/*==============================================================*/
void cpu_level_catch( PLAYER_WORK *w )
{
	if( point_off_ck( w ) == 0 ) point_add( 1 ) ;
}

void cpu_level_sp( PLAYER_WORK *w )
{
	if( point_off_ck( w ) == 0 ) point_add( 2 ) ;
}

void cpu_level_sa( PLAYER_WORK *w )
{
	w->yoke_flag = 1 ;
	if( point_off_ck( w ) == 0 ) point_add( w->atck_level + 3 ) ;
}

void cpu_level_ex( PLAYER_WORK *w )
{
	if( point_off_ck( w ) == 0 ) point_add( 4 ) ;
}

/* a combo taken (never true: the attacker's routine_2 is tested for 7 and 5 at once) */
void cpu_level_combo( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;

	if( point_off_ck( w ) == 0 && w->combo_dm_cnt >= 2 && em->routine_0 == 1 && em->routine_1 == 0
	 && em->routine_2 == 7 && em->routine_2 == 5 ) point_add( 2 ) ;
}

/* an attack (never true: point_off_ck holds for the computer's side) */
void cpu_level_atck( PLAYER_WORK *w )
{
	if( point_off_ck( w ) == 0 && w->cpu_flag ) point_add( 1 ) ;
}

/*==============================================================*/
/*	The computer's first script, by the time and its vitality	*/
/*==============================================================*/
static void script_rank_set( void )
{
	side_script_rank_set( &pl_work[0] ) ;
	side_script_rank_set( &pl_work[1] ) ;
}

static void side_script_rank_set( PLAYER_WORK *w )
{
	Uint8 t ;
	Uint8 v ;

	if( Sys->play_mode == PLAY_DEMO ){
		w->em_rank = 3 ;
	} else {
		t = 0 ;
		if( Sys->round_time < 80 ){
			t = 1 ;
			if( Sys->round_time < 60 ){
				t = 2 ;
				if( Sys->round_time < 40 ) t = 3 ;
			}
		}
		v = 0 ;
		if( w->vitality < 11200 ){
			v = 1 ;
			if( w->vitality < 7200 ){
				v = 2 ;
				if( w->vitality < 3200 ) v = 3 ;
			}
		}
		if( t <= v ) w->em_rank = v ;
		else w->em_rank = t ;
	}
}

/*==============================================================*/
/*	A round's start: where the computer's scripts start, by		*/
/*	chance														*/
/*==============================================================*/
void cpu_level_pick( void )
{
	PICK_TBL tbl ;
	Sint8 *p ;
	Sint8 n ;
	Sint8 i ;
	Sint8 j ;
	Sint8 k ;

	if( Sys->country || Sys->play_mode == PLAY_DEMO ){
		pick_none() ;
		goto end ;
	}
	n = Sys->stage_cnt ;
	if( n >= 5 ) n = 5 ;
	n *= 2 ;
	p = &pick_tbl[Sys->cpu_difficulty][Sys->round_no & 3][n] ;
	i = 0 ;
	while( i < 32 ){
		tbl.no[i] = 64 ;
		i ++ ;
	}
	j = 0 ;
	k = *p ++ ;
	if( k ){
		for( k -- ; k >= 0 ; k --, j ++ ) tbl.no[j] = 0 ;
	}
	if( k = *p ){
		for( k -- ; k >= 0 ; k -- ) tbl.no[j] = 32 ;
	}
	if( pl_work[0].cpu_flag ) pl_work[0].em_pick_top = tbl.no[random() & 31] ;
	else pl_work[1].em_pick_top = tbl.no[random() & 31] ;
end :
	;
}

static void pick_none( void )
{
	if( pl_work[0].cpu_flag ) pl_work[0].em_pick_top = 64 ;
	else pl_work[1].em_pick_top = 64 ;
}

void cpu_level_none( void )
{
}
