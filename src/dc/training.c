/* The training mode: its settings given to the fighters, the dummy's stance, the recording of a
   dummy's moves and their playing back, the damage shown, and each side's buttons listed. */
#include "dc.h"
#include "key.h"

/* a line of the buttons listed: the frames they were held, and them */
typedef struct KEY_LOG {
	Sint16	cnt;
	Uint16	key;
} KEY_LOG;

extern void *memset( void *s, int c, unsigned long n ) ;
extern Sint16 hit_damage[2] ;	/* each side's last hit's damage */
extern Sint16 total_damage[2] ;	/* each side's combo's damage */
extern void win_spr_put( Sint32 no, NLVERTEX01 *vt ) ;
extern void SysTransSet2( void ( *func )( void ) ) ;
extern void speed_init( void ) ;

void training_init( void ) ;
void training_main( void ) ;
void training_set( void ) ;
static void training_damage_set( void ) ;
static void training_disp( void ) ;
static void key_log_clear( void ) ;
static void key_log_main( void ) ;
static void key_log_disp( void ) ;
static void key_log_put( PLAYER_WORK *pl ) ;
static void key_log_set( PLAYER_WORK *pl ) ;
static void key_icon_put( Sint8 *icon, Sint16 x, Sint16 y, Sint8 side ) ;
static void key_icon_uv( NLVERTEX01 *vt, Sint8 no ) ;

Sint8 training_dummy[4] = { 20, 52, 84, 0 } ;	/* never read */

static Uint16 rec_buf[640] ;	/* the dummy's recorded buttons, a frame each, ended by 0x8000 */
static KEY_LOG key_log[10] ;	/* the buttons listed, the newest first */

/* the training's recording and figures cleared, as it starts */
void training_init( void )
{
	key_config_init() ;
	training_work.rec_step = 0 ;
	training_work.rec_open = 0 ;
	training_work.rec_wait = 0 ;
	training_work.rec_ready = 0 ;
	training_work.pad_swap = 0 ;
	training_work.rec_timer = 0 ;
	training_work.rec_pos = 0 ;
	training_work.damage[0] = 0 ;
	training_work.damage[1] = 0 ;
	training_work.combo_damage[0] = 0 ;
	training_work.combo_damage[1] = 0 ;
	training_work.max_damage[0] = 0 ;
	training_work.max_damage[1] = 0 ;
	training_work.max_combo[0] = 0 ;
	training_work.max_combo[1] = 0 ;
	training_work.stun[0] = 0 ;
	training_work.stun[1] = 0 ;
	training_work.stun_max[0] = 0 ;
	training_work.stun_max[1] = 0 ;
	training_set() ;
}

/* each frame of the fight: each side's figures kept, then the dummy's buttons, as it stands,
   records the other side's moves or plays them back */
void training_main( void )
{
	TRAINING_WORK *tw = &training_work ;
	PLAYER_WORK *pl, *em ;
	int i ;
	Uint16 sw, old ;

	if( tw->pad_swap ){
		pl_work[0].side_sw = &sw_work[1] ;
		pl_work[1].side_sw = &sw_work[0] ;
	}
	if( Sys->home_mode != HOME_TRAINING ) return ;
	if( Sys->task_no != 2 ) return ;
	if( Sys->task_step != 1 ) return ;
	if( Sys->scene_no != 2 ) return ;
	if( Sys->routine_0 != 2 ) return ;
	if( pause_work.pause_flag ) return ;
	for( i = 0 ; i < 2 ; i ++ ){
		pl = &pl_work[i] ;
		em = pl->em_w ;
		pl->cpu_flag = 0 ;
		if( hit_damage[pl->pl_index] ) tw->damage[pl->pl_index] = hit_damage[pl->pl_index] ;
		if( total_damage[pl->pl_index] ) tw->combo_damage[pl->pl_index] = total_damage[pl->pl_index] ;
		if( tw->max_damage[pl->pl_index] < total_damage[pl->pl_index] ) tw->max_damage[pl->pl_index] = total_damage[pl->pl_index] ;
		if( tw->max_combo[pl->pl_index] < pl->combo_dm_cnt ) tw->max_combo[pl->pl_index] = pl->combo_dm_cnt ;
		tw->stun[pl->pl_index] = pl->stun_point ;
		tw->stun_max[pl->pl_index] = pl->stun_max ;
		if( Sys->pause_side & ( 1 << i ) ) continue ;
		switch( tw->dummy[2] ){
		case 0:
			pl->play_sw->now = 0 ;
			break ;
		case 1:
			pl->play_sw->now = KEY_DOWN ;
			break ;
		case 2:
			pl->play_sw->now = KEY_UP ;
			break ;
		case 3:
			pl->cpu_flag = 1 ;
			break ;
		case 4:
			break ;
		case 5:
			switch( tw->rec_step ){
			case 0:
				em->play_sw->now = 0 ;
				em->play_sw->old = 0 ;
				if( Sys->fight_stop ) break ;
				tw->rec_step ++ ;
				tw->rec_timer = 600 ;
				tw->rec_pos = 0 ;
				tw->rec_open = 1 ;
				tw->rec_ready = 1 ;
				break ;
			case 1:
				pl->play_sw->now = em->play_sw->now ;
				pl->play_sw->old = em->play_sw->old ;
				switch( tw->player[2] ){
				case 0:
					em->play_sw->now = 0 ;
					break ;
				case 1:
					em->play_sw->now = KEY_DOWN ;
					break ;
				case 2:
					em->play_sw->now = KEY_UP ;
					break ;
				}
				sw = 0 ;
				if( pl->play_sw->now & KEY_UP ) sw |= 1 ;
				if( pl->play_sw->now & KEY_DOWN ) sw |= 2 ;
				if( pl->play_sw->now & KEY_LEFT ) sw |= 4 ;
				if( pl->play_sw->now & KEY_RIGHT ) sw |= 8 ;
				if( pl->play_sw->now & KEY_LP ) sw |= 0x10 ;
				if( pl->play_sw->now & KEY_MP ) sw |= 0x20 ;
				if( pl->play_sw->now & KEY_HP ) sw |= 0x40 ;
				if( pl->play_sw->now & KEY_LK ) sw |= 0x80 ;
				if( pl->play_sw->now & KEY_MK ) sw |= 0x100 ;
				if( pl->play_sw->now & KEY_HK ) sw |= 0x200 ;
				if( pl->play_sw->now & 0 ) sw |= 0x400 ;
				if( pl->play_sw->now & 0 ) sw |= 0x800 ;
				if( pl->play_sw->now & KEY_START ) sw |= 0x1000 ;
				if( pl->play_sw->now & 0 ) sw |= 0x2000 ;
				if( pl->rl_flag && pl->pl_index || !pl->rl_flag && !pl->pl_index ){
					old = sw ;
					sw = sw & 0xfff3 ;
					if( old & 4 ) sw |= 8 ;
					if( old & 8 ) sw |= 4 ;
				}
				rec_buf[tw->rec_pos ++] = sw ;
				tw->rec_timer -- ;
				if( tw->rec_timer > 0 ) break ;
				rec_buf[tw->rec_pos] = 0x8000 ;
				tw->rec_open = 0 ;
				tw->rec_step ++ ;
				tw->rec_wait = 60 ;
				break ;
			case 2:
				pl->play_sw->now = 0 ;
				em->play_sw->now = 0 ;
				if( -- tw->rec_wait < 0 ){
					tw->rec_step ++ ;
					tw->rec_wait = 0 ;
					tw->rec_ready = 1 ;
				}
				break ;
			case 3:
				pl->play_sw->now = 0 ;
				em->play_sw->now = 0 ;
				break ;
			}
			break ;
		case 6:
			if( !tw->rec_ready ){
				pl->play_sw->now = 0 ;
				break ;
			}
			switch( tw->rec_step ){
			case 0:
				tw->rec_step ++ ;
				if( tw->rec_open ){
					rec_buf[tw->rec_pos] = 0x8000 ;
					tw->rec_open = 0 ;
				}
				tw->rec_timer = tw->rec_pos = 0 ;
				break ;
			case 1:
				pl->play_sw->now = 0 ;
				sw = rec_buf[tw->rec_pos ++] ;
				if( sw & 0x8000 ){
					tw->rec_pos = 0 ;
					tw->rec_timer = 30 ;
					tw->rec_step = 2 ;
					break ;
				}
				if( pl->rl_flag && pl->pl_index || !pl->rl_flag && !pl->pl_index ){
					old = sw ;
					sw = sw & 0xfff3 ;
					if( old & 4 ) sw |= 8 ;
					if( old & 8 ) sw |= 4 ;
				}
				if( sw & 1 ) pl->play_sw->now |= KEY_UP ;
				if( sw & 2 ) pl->play_sw->now |= KEY_DOWN ;
				if( sw & 4 ) pl->play_sw->now |= KEY_LEFT ;
				if( sw & 8 ) pl->play_sw->now |= KEY_RIGHT ;
				if( sw & 0x10 ) pl->play_sw->now |= KEY_LP ;
				if( sw & 0x20 ) pl->play_sw->now |= KEY_MP ;
				if( sw & 0x40 ) pl->play_sw->now |= KEY_HP ;
				if( sw & 0x80 ) pl->play_sw->now |= KEY_LK ;
				if( sw & 0x100 ) pl->play_sw->now |= KEY_MK ;
				if( sw & 0x200 ) pl->play_sw->now |= KEY_HK ;
				if( sw & 0x400 ) pl->play_sw->now |= 0 ;
				if( sw & 0x800 ) pl->play_sw->now |= 0 ;
				if( sw & 0x1000 ) pl->play_sw->now |= KEY_START ;
				if( sw & 0x2000 ) pl->play_sw->now |= 0 ;
				break ;
			case 2:
				if( -- tw->rec_timer < 0 ){
					tw->rec_timer = 0 ;
					tw->rec_step = 1 ;
				}
				pl->play_sw->now = 0 ;
				break ;
			}
			break ;
		}
	}
	training_disp() ;
}

/* the training's settings given to each side and to the fight */
void training_set( void )
{
	Sint8 side ;

	if( Sys->home_mode != HOME_TRAINING ) return ;
	side = ( Sys->pause_side & 1 ) ? 1 : 0 ;
	if( training_work.dummy[0] ){
		if( pl_work[side].groove_type == 3 ) Sys->vital_mode[side] = 1 ;
		else {
			training_work.dummy[0] = 0 ;
			Sys->vital_mode[side] = 2 ;
		}
	} else Sys->vital_mode[side] = 2 ;
	Sys->gauge_mode[side] = training_work.dummy[1] ;
	Sys->pl_kind[side] = training_work.dummy[2] ;
	Sys->dummy_guard[side] = training_work.dummy[3] ;
	Sys->guard_gauge_mode[side] = training_work.dummy[4] ;
	Sys->safe_fall[side] = training_work.dummy[6] ;
	Sys->counter_mode[side] = training_work.dummy[5] ;
	if( training_work.player[0] ){
		if( pl_work[side ^ 1].groove_type == 3 ) Sys->vital_mode[side ^ 1] = 1 ;
		else {
			training_work.player[0] = 0 ;
			Sys->vital_mode[side ^ 1] = 2 ;
		}
	} else Sys->vital_mode[side ^ 1] = 2 ;
	Sys->gauge_mode[side ^ 1] = training_work.player[1] ;
	Sys->pl_kind[side ^ 1] = training_work.player[2] ;
	Sys->dummy_guard[side ^ 1] = training_work.player[3] ;
	Sys->guard_gauge_mode[side ^ 1] = training_work.player[4] ;
	Sys->safe_fall[side ^ 1] = 0 ;
	Sys->counter_mode[side ^ 1] = 0 ;
	training_work.rec_step = 0 ;
	training_damage_set() ;
	Sys->cpu_difficulty = training_work.option[2] ;
	Sys->damage_level = training_work.option[3] ;
	cpu_level_init() ;
	key_log_clear() ;
	if( training_work.option[0] ) return ;
	training_work.damage[0] = 0 ;
	training_work.damage[1] = 0 ;
	training_work.combo_damage[0] = 0 ;
	training_work.combo_damage[1] = 0 ;
	training_work.max_damage[0] = 0 ;
	training_work.max_damage[1] = 0 ;
	training_work.max_combo[0] = 0 ;
	training_work.max_combo[1] = 0 ;
	training_work.stun[0] = 0 ;
	training_work.stun[1] = 0 ;
	training_work.stun_max[0] = 0 ;
	training_work.stun_max[1] = 0 ;
	hit_damage[0] = 0 ;
	total_damage[0] = 0 ;
	hit_damage[1] = 0 ;
	total_damage[1] = 0 ;
}

/* the damage's level from the training's option */
static void training_damage_set( void )
{
	static Sint8 damage_tbl[5] = { 0, 3, 5, 6, 7 } ;

	if( Sys->home_mode != HOME_TRAINING ) return ;
	Sys->game_speed = training_work.option[4] ;
	Sys->speed_level = damage_tbl[training_work.option[4]] ;
	speed_init() ;
}

/* the player's damage, combo and stun shown, and the recording's time */
static void training_disp( void )
{
	PLAYER_WORK *pl ;
	Sint16 x ;
	int side ;

	if( pause_work.pause_flag ) return ;
	if( !training_work.option[0] ){
		if( Sys->pause_side == 1 ){
			x = 366 ;
			side = 1 ;
		} else {
			x = 22 ;
			side = 0 ;
		}
		STrPrint( x, 96, 8, "DAMAGE       %5d", training_work.damage[side] ) ;
		STrPrint( x, 112, 8, "COMBO DAMAGE %5d", training_work.combo_damage[side] ) ;
		STrPrint( x, 128, 8, "MAX DAMAGE   %5d", training_work.max_damage[side] ) ;
		STrPrint( x, 144, 8, "MAX COMBO     %4d", training_work.max_combo[side] ) ;
		STrPrint( x, 160, 8, "STUN       %3d/%3d", pl_work[side].stun_point, pl_work[side].stun_max ) ;
	}
	if( training_work.dummy[2] == 5 ){
		if( !Sys->fight_stop ){
			switch( training_work.rec_step ){
			case 0:
			case 1:
				STrPrint( 208, 176, 16, "RECORDING...%2d", training_work.rec_timer / 60 ) ;
				break ;
			case 2:
			case 3:
				STrPrint( 208, 176, 16, "RECORDING FINISH" ) ;
				break ;
			}
		}
	} else key_log_main() ;
}

/* the buttons listed, emptied */
static void key_log_clear( void )
{
	memset( key_log, 0, sizeof( key_log ) ) ;
}

/* the players' buttons listed, unless the option hides them */
static void key_log_main( void )
{
	if( training_work.option[1] ) return ;
	if( Sys->pause_side & 1 ) key_log_set( &pl_work[0] ) ;
	if( Sys->pause_side & 2 ) key_log_set( &pl_work[1] ) ;
	SysTransSet2( key_log_disp ) ;
}

/* the list drawn for the players */
static void key_log_disp( void )
{
	if( Sys->pause_side & 1 ) key_log_put( &pl_work[0] ) ;
	if( Sys->pause_side & 2 ) key_log_put( &pl_work[1] ) ;
}

/* the list's ten lines, each its stick's arrow and its buttons */
static void key_log_put( PLAYER_WORK *pl )
{
	Sint8 icon[16] ;
	Sint16 x[2] = { 16, 592 } ;
	KEY_LOG *log ;
	Uint16 key ;
	Sint16 y ;
	Sint8 i, n ;

	for( i = 0, y = 96, log = key_log ; i < 10 ; i ++, log ++ ){
		key = log->key ;
		memset( icon, 0, sizeof( icon ) ) ;
		n = 0 ;
		if( key ){
			if( ( key & ( KEY_UP | KEY_LEFT ) ) == ( KEY_UP | KEY_LEFT ) ){
				icon[0] = 13 ;
				n ++ ;
			} else if( ( key & ( KEY_UP | KEY_RIGHT ) ) == ( KEY_UP | KEY_RIGHT ) ){
				icon[0] = 15 ;
				n ++ ;
			} else if( ( key & ( KEY_DOWN | KEY_LEFT ) ) == ( KEY_DOWN | KEY_LEFT ) ){
				icon[0] = 11 ;
				n ++ ;
			} else if( ( key & ( KEY_DOWN | KEY_RIGHT ) ) == ( KEY_DOWN | KEY_RIGHT ) ){
				icon[0] = 9 ;
				n ++ ;
			} else if( ( key & KEY_UP ) == KEY_UP ){
				icon[0] = 14 ;
				n ++ ;
			} else if( ( key & KEY_DOWN ) == KEY_DOWN ){
				icon[0] = 10 ;
				n ++ ;
			} else if( ( key & KEY_LEFT ) == KEY_LEFT ){
				icon[0] = 12 ;
				n ++ ;
			} else if( ( key & KEY_RIGHT ) == KEY_RIGHT ){
				icon[0] = 8 ;
				n ++ ;
			}
			if( ( key & KEY_LP ) == KEY_LP ){
				icon[n] = 0 ;
				n ++ ;
			}
			if( ( key & KEY_MP ) == KEY_MP ){
				icon[n] = 1 ;
				n ++ ;
			}
			if( ( key & KEY_HP ) == KEY_HP ){
				icon[n] = 2 ;
				n ++ ;
			}
			if( ( key & KEY_LK ) == KEY_LK ){
				icon[n] = 4 ;
				n ++ ;
			}
			if( ( key & KEY_MK ) == KEY_MK ){
				icon[n] = 5 ;
				n ++ ;
			}
			if( ( key & KEY_HK ) == KEY_HK ){
				icon[n] = 6 ;
				n ++ ;
			}
			if( ( key & KEY_START ) == KEY_START ){
				icon[n] = 3 ;
				n ++ ;
			}
			icon[n] = -1 ;
			key_icon_put( &icon[0], x[pl->pl_index], y, pl->pl_index ) ;
			y += 32 ;
		}
	}
}

/* a side's buttons this frame put on the list: a line counted on while they stay the same */
static void key_log_set( PLAYER_WORK *pl )
{
	Uint16 key, old ;
	int i ;

	key = pl->play_sw->now & KEY_LEVER ;
	key |= pl->play_sw->on & ( KEY_START | KEY_PUNCH | KEY_KICK ) ;
	old = pl->play_sw->old & KEY_LEVER ;
	if( old && key == key_log[0].key ){
		if( key_log[0].cnt < 999 ) key_log[0].cnt ++ ;
		return ;
	}
	if( key ){
		for( i = 9 ; i > 0 ; i -- ) key_log[i] = key_log[i - 1] ;
		key_log[0].key = key ;
		key_log[0].cnt = 1 ;
	}
}

/* a line's icons drawn from x, y, to the right for the left side and to the left for the right */
static void key_icon_put( Sint8 *icon, Sint16 x, Sint16 y, Sint8 side )
{
	NLVERTEX01 vt[2] ;
	int i ;
	float fx, fy ;

	fx = x ;
	fy = y ;
	i = 0 ;
	vt[0].x = vt[1].x = fx ;
	vt[0].y = vt[1].y = fy ;
	vt[0].z = vt[1].z = 10.0f ;
	vt[0].col = vt[1].col = 0xffffffff ;
	while( icon[i] >= 0 ){
		key_icon_uv( vt, icon[i] ) ;
		win_spr_put( 0x870, vt ) ;
		i ++ ;
		if( !side ) vt[0].x = vt[0].x + 32.0f ;
		else vt[0].x = vt[0].x - 32.0f ;
		vt[1].x = vt[0].x ;
	}
}

/* an icon's corners in the texture, a grid of four by four */
static void key_icon_uv( NLVERTEX01 *vt, Sint8 no )
{
	vt[0].u = no % 4 / 4.0f ;
	vt[0].v = no / 4 / 4.0f ;
	vt[1].u = ( no % 4 + 1 ) / 4.0f ;
	vt[1].v = ( no / 4 + 1 ) / 4.0f ;
}
