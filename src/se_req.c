/* The requests for sounds: the music, the fighters' shared sounds and their own voices panned to
   where they stand, the stage's, the menus' and the narrator's, and the sounds of a hit, a jump, a
   landing, a fall and an animation's frame. */
#include "player.h"
#include "scr.h"

#define PAN_W	384	/* the width the pan is reckoned over, in 16 steps */

static int pl_se2_ck( PLAYER_WORK *w ) ;
static Uint16 pl_pan_get( PLAYER_WORK *w ) ;

extern HIT_DATA *hit_data_p[2] ;	/* the attack that hit each fighter (hit.c) */

/* a character that lands and falls heavily */
static const Uint8 pl_heavy_tbl[PL_MAX] = {
	1, 1, 1, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 1, 0, 1,
	1, 1, 1, 1, 1, 1, 1, 0, 0, 1, 1, 0, 1, 0, 1, 1,
	0, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1
} ;

/* a hit's sound kind's strength, 0 to 2, from kind -1 */
static Sint8 dm_voice_lv_tbl[36] = {
	1,
	0, 1, 2, 0, 1, 2, 0, 1, 2, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0
} ;


/****************************************************************/
/*			The music stopped									*/
/****************************************************************/
void bgm_stop( void )
{
#ifdef CVS2_REV2
	sound_all_off() ;
	stream_stop() ;
#endif
}

/****************************************************************/
/*			The sounds stopped, and the music's stream paused	*/
/*			while a scene loads									*/
/****************************************************************/
void bgm_prepare( void )
{
#ifdef TARGET_DC
	port_sound_off( 1 ) ;
	port_sound_off( 3 ) ;
	port_sound_off( 4 ) ;
	stg_se_off() ;
	stream_pause( 1 ) ;
	sound_all_off() ;
#endif
}

#ifdef TARGET_DC
/****************************************************************/
/*			The music's stream started							*/
/****************************************************************/
void bgm_start( void )
{
	stream_pause( 0 ) ;
}

void bgm_start_dummy( void )
{
}

/****************************************************************/
/*			Song no, when the music is on						*/
/****************************************************************/
void bgm_load( Uint8 no )
{
	if( option_w.bgm_flag ) song_req( no ) ;
}
#else
/****************************************************************/
/*			Song no												*/
/****************************************************************/
void bgm_req( Uint8 no )
{
	song_req( no ) ;
}
#endif

void bgm_dummy( void )
{
}

/****************************************************************/
/*			Shared sound no, from where the fighter stands		*/
/****************************************************************/
void pl_se_set( PLAYER_WORK *w, Uint8 no )
{
	int pan ;

#ifdef TARGET_DC
	if( !option_w.se_flag ) return ;
#endif
	pan = pl_pan_get( w ) / 24 ;
	pan &= 15 ;
	sound_req( 0x11, no, pan, w->pl_index ) ;
}

/****************************************************************/
/*			The same, for an effect								*/
/****************************************************************/
void ef_se_set( PLAYER_WORK *w, Uint8 no )
{
	int pan ;

#ifdef TARGET_DC
	if( !option_w.se_flag ) return ;
#endif
	pan = pl_pan_get( w ) / 24 ;
	pan &= 15 ;
	sound_req( 0x11, no, pan, w->char_side ) ;
}

/****************************************************************/
/*			The character's own sound no; the second side's		*/
/*			from the first's port when both play the same one	*/
/****************************************************************/
void pl_sound_set( PLAYER_WORK *w, Uint8 no )
{
	int port, pan ;

#ifdef TARGET_DC
	if( !option_w.se_flag ) return ;
#endif
	port = w->pl_index && pl_work[0].pl_type == w->pl_type ? 3 : w->pl_index + 3 ;
	pan = pl_pan_get( w ) / 24 ;
	pan &= 15 ;
	sound_req( ( port << 4 ) + w->pl_index + 3, no, pan, w->pl_index ) ;
}

/****************************************************************/
/*			The same, for an effect								*/
/****************************************************************/
void ef_sound_set( PLAYER_WORK *w, Uint8 no )
{
	int pan, side ;

#ifdef TARGET_DC
	if( !option_w.se_flag ) return ;
#endif
	pan = pl_pan_get( w ) / 24 ;
	pan &= 15 ;
	side = w->char_side ;
	sound_req( ( ( side + 3 ) << 4 ) + side + 3, no, pan, side ) ;
}

/****************************************************************/
/*			The stage's sound no, from the middle				*/
/****************************************************************/
void stg_se_req( Uint8 no )
{
#ifdef TARGET_DC
	if( !option_w.se_flag ) return ;
#endif
	sound_req( 0x22, no, 0, 0 ) ;
}

/****************************************************************/
/*			The stage's sound no, from where its model is		*/
/****************************************************************/
void stg_obj_se_req( PLAYER_WORK *w, Uint8 no )
{
	int pan ;

#ifdef TARGET_DC
	if( !option_w.se_flag ) return ;
#endif
	pan = obj_pan_get( w ) / 24 ;
	pan &= 15 ;
	sound_req( 0x22, no, pan, 0 ) ;
}

/****************************************************************/
/*			The stage's sound no moved to pan					*/
/****************************************************************/
void stg_se_pan_req( PLAYER_WORK *w, Uint8 no, int pan )
{
#ifdef TARGET_DC
	if( !option_w.se_flag ) return ;
#endif
	se_pan_req( 0x22, no, pan, 0 ) ;
}

/****************************************************************/
/*			The stage's sound no's volume						*/
/****************************************************************/
void stg_se_vol_req( PLAYER_WORK *w, Uint8 no, Uint8 vol )
{
#ifdef TARGET_DC
	if( !option_w.se_flag ) return ;
#endif
	se_vol_req( 0x22, no, vol ) ;
}

/****************************************************************/
/*			A sound of the common pack, for the menus			*/
/****************************************************************/
void sys_se_req( Uint8 no, Sint32 pan )
{
#ifdef TARGET_DC
	if( !option_w.se_flag ) return ;
#endif
	sound_req( 0x11, no, pan, 0 ) ;
}

#ifdef CVS2_REV2
/****************************************************************/
/*			The same, with the sounds off						*/
/****************************************************************/
void sys_se_req2( Uint8 no, Sint32 pan )
{
	sound_req( 0x11, no, pan, 0 ) ;
}
#endif

/****************************************************************/
/*			A sound of the common pack							*/
/****************************************************************/
void se_req( Uint8 no, Sint32 pan )
{
#ifdef TARGET_DC
	if( !option_w.se_flag ) return ;
#endif
	sound_req( 0x11, no, pan, 0 ) ;
}

/****************************************************************/
/*			A narrator's line									*/
/****************************************************************/
void na_req( Uint8 no, Sint32 pan, Sint32 unused )
{
#ifdef TARGET_DC
	if( !option_w.se_flag ) return ;
#endif
	sound_req( 0x33, no, pan, 0 ) ;
}

/****************************************************************/
/*			A narrator's line's volume							*/
/****************************************************************/
void na_vol_req( Uint8 no, Uint8 vol )
{
#ifdef TARGET_DC
	if( !option_w.se_flag ) return ;
#endif
	se_vol_req( 0x33, no, vol ) ;
}

/****************************************************************/
/*			The coin's sound: with no credit yet, one of the	*/
/*			narrator's three lines after it						*/
/****************************************************************/
void na_first_req( int no )
{
	int r ;

#ifdef TARGET_DC
	if( !option_w.se_flag ) return ;
#endif
	if( !no ) sys_se_req( 0x9f, 8 ) ;
	else {
		r = random() % 3 ;
		sys_se_req( 0x92, 8 ) ;
		se_req( r + 125, 8 ) ;
	}
}

/****************************************************************/
/*			Its cry, once										*/
/****************************************************************/
void dm_cry_req( PLAYER_WORK *w )
{
	if( !w->ko_flag ){
		pl_sound54_set( w ) ;
		w->ko_flag = 1 ;
	}
}

void dm_cry2_req( PLAYER_WORK *w )
{
	if( !w->ko_flag ){
		pl_sound54_set( w ) ;
		w->ko_flag = 1 ;
	}
}

/****************************************************************/
/*			Its cry, and now and then a voice of pain while it	*/
/*			still lives											*/
/****************************************************************/
void dm_voice_req( PLAYER_WORK *w )
{
	pl_sound54_set( w ) ;
	if( w->vitality >= 0 && !( random() & 3 ) ) pl_sound_set( w, ( random() & 1 ) + 1 ) ;
}

/****************************************************************/
/*			The same, by the strength of the hit				*/
/****************************************************************/
void dm_hit_voice_req( PLAYER_WORK *w )
{
	HIT_DATA *hd = hit_data_p[w->pl_index] ;

	pl_sound54_set( w ) ;
	if( hd->hit_se >= 0 && w->vitality >= 0 ){
		switch( dm_voice_lv_tbl[hd->hit_se + 1] ){
		case 0 :
			if( !( random() & 3 ) ) pl_sound_set( w, ( random() & 1 ) + 1 ) ;
			break ;
		case 1 :
			if( !( random() & 3 ) ) pl_sound_set( w, ( random() & 1 ) + 2 ) ;
			break ;
		case 2 :
			if( !( random() & 1 ) ) pl_sound_set( w, ( random() & 1 ) + 2 ) ;
			break ;
		}
	}
}

/****************************************************************/
/*			The same, in the air or not							*/
/****************************************************************/
void dm_air_voice_req( PLAYER_WORK *w )
{
	pl_sound54_set( w ) ;
	if( w->vitality >= 0 ){
		if( w->jump_flag ) pl_sound_set( w, 3 ) ;
		else if( !( random() & 1 ) ) pl_sound_set( w, ( random() & 1 ) + 2 ) ;
	}
}

/****************************************************************/
/*			One of the three									*/
/****************************************************************/
void dm_voice_sel_req( PLAYER_WORK *w, int kind )
{
	if( kind == 0 ) dm_voice_req( w ) ;
	else if( kind == 1 ) dm_hit_voice_req( w ) ;
	else dm_air_voice_req( w ) ;
}

/****************************************************************/
/*			Its cry, and a shared sound							*/
/****************************************************************/
void pl_se0_set( PLAYER_WORK *w )
{
	pl_sound54_set( w ) ;
	pl_se_set( w, 0 ) ;
}

void pl_se1_set( PLAYER_WORK *w )
{
	pl_sound54_set( w ) ;
	pl_se_set( w, 1 ) ;
}

void pl_se2_set( PLAYER_WORK *w )
{
	pl_sound54_set( w ) ;
	pl_se_set( w, 2 ) ;
}

void pl_se4_set( PLAYER_WORK *w )
{
	pl_sound54_set( w ) ;
	pl_se_set( w, 4 ) ;
}

void pl_se5_set( PLAYER_WORK *w )
{
	pl_sound54_set( w ) ;
	pl_se_set( w, 5 ) ;
}

void pl_se6_set( PLAYER_WORK *w )
{
	pl_sound54_set( w ) ;
	pl_se_set( w, 6 ) ;
}

/****************************************************************/
/*			Its cry, and a shared sound, 8 more by its			*/
/*			opponent's blade_flag								*/
/****************************************************************/
void pl_se0_8_set( PLAYER_WORK *w )
{
	pl_sound54_set( w ) ;
	if( w->em_w->blade_flag ) pl_se_set( w, 8 ) ;
	else pl_se_set( w, 0 ) ;
}

void pl_se1_9_set( PLAYER_WORK *w )
{
	pl_sound54_set( w ) ;
	if( w->em_w->blade_flag ) pl_se_set( w, 9 ) ;
	else pl_se_set( w, 1 ) ;
}

void pl_se2_10_set( PLAYER_WORK *w )
{
	pl_sound54_set( w ) ;
	if( w->em_w->blade_flag ) pl_se_set( w, 10 ) ;
	else pl_se_set( w, 2 ) ;
}

/****************************************************************/
/*			Its cry, and a shared sound							*/
/****************************************************************/
void pl_se16_set( PLAYER_WORK *w )
{
	pl_sound54_set( w ) ;
	pl_se_set( w, 16 ) ;
}

void pl_se17_set( PLAYER_WORK *w )
{
	pl_sound54_set( w ) ;
	pl_se_set( w, 17 ) ;
}

void pl_se18_set( PLAYER_WORK *w )
{
	pl_sound54_set( w ) ;
	pl_se_set( w, 18 ) ;
}

void pl_se19_set( PLAYER_WORK *w )
{
	pl_sound54_set( w ) ;
	pl_se_set( w, 19 ) ;
}

void pl_se20_set( PLAYER_WORK *w )
{
	pl_sound54_set( w ) ;
	pl_se_set( w, 20 ) ;
}

void pl_se21_set( PLAYER_WORK *w )
{
	pl_sound54_set( w ) ;
	pl_se_set( w, 21 ) ;
}

void pl_se_dummy_0( PLAYER_WORK *w ) {}
void pl_se_dummy_1( PLAYER_WORK *w ) {}
void pl_se_dummy_2( PLAYER_WORK *w ) {}
void pl_se_dummy_3( PLAYER_WORK *w ) {}
void pl_se_dummy_4( PLAYER_WORK *w ) {}
void pl_se_dummy_5( PLAYER_WORK *w ) {}
void pl_se_dummy_6( PLAYER_WORK *w ) {}
void pl_se_dummy_7( PLAYER_WORK *w ) {}
void pl_se_dummy_8( PLAYER_WORK *w ) {}

/****************************************************************/
/*			A shared sound, and sound 0xff after it when		*/
/*			pl_se2_ck asks										*/
/****************************************************************/
void pl_se50_set( PLAYER_WORK *w )
{
	pl_se_set( w, 50 ) ;
	if( pl_se2_ck( w ) ) pl_se_set( w, 0xff ) ;
}

void pl_se51_set( PLAYER_WORK *w )
{
	pl_se_set( w, 51 ) ;
	if( pl_se2_ck( w ) ) pl_se_set( w, 0xff ) ;
}

void pl_se52_set( PLAYER_WORK *w )
{
	pl_se_set( w, 52 ) ;
	if( pl_se2_ck( w ) ) pl_se_set( w, 0xff ) ;
}

void pl_se53_set( PLAYER_WORK *w )
{
	pl_se_set( w, 53 ) ;
	if( pl_se2_ck( w ) ) pl_se_set( w, 0xff ) ;
}

void pl_se62_set( PLAYER_WORK *w )
{
	pl_se_set( w, 62 ) ;
	if( pl_se2_ck( w ) ) pl_se_set( w, 0xff ) ;
}

void pl_se54_set( PLAYER_WORK *w )
{
	pl_se_set( w, 54 ) ;
	if( pl_se2_ck( w ) ) pl_se_set( w, 0xff ) ;
}

void pl_se75_set( PLAYER_WORK *w )
{
	pl_se_set( w, 75 ) ;
	if( pl_se2_ck( w ) ) pl_se_set( w, 0xff ) ;
}

void pl_se63_set( PLAYER_WORK *w )
{
	pl_se_set( w, 63 ) ;
	if( pl_se2_ck( w ) ) pl_se_set( w, 0xff ) ;
}

void pl_se55_set( PLAYER_WORK *w )
{
	pl_se_set( w, 55 ) ;
	if( pl_se2_ck( w ) ) pl_se_set( w, 0xff ) ;
}

/****************************************************************/
/*			The jump's sound, by its weight and sjump_flag			*/
/****************************************************************/
void pl_jump_se_set( PLAYER_WORK *w )
{
	Uint8 no ;

	if( pl_heavy_tbl[w->pl_type] ) no = w->sjump_flag == +1 ? 60 : 58 ;	/* -1 a short hop, 0 a jump, +1 a super jump */
	else no = w->sjump_flag == +1 ? 61 : 59 ;
	pl_se_set( w, no ) ;
	if( pl_se2_ck( w ) ) pl_se_set( w, 0xff ) ;
}

/****************************************************************/
/*			The landing's sound									*/
/****************************************************************/
void pl_land_se_set( PLAYER_WORK *w )
{
	pl_se_set( w, w->sjump_flag == 1 ? 65 : 64 ) ;
	if( pl_se2_ck( w ) ) pl_se_set( w, 0xff ) ;
}

/****************************************************************/
/*			A shared sound										*/
/****************************************************************/
void pl_se49_set( PLAYER_WORK *w )
{
	pl_se_set( w, 49 ) ;
}

/****************************************************************/
/*			The fall's sound, by its weight						*/
/****************************************************************/
void pl_down_se_set( PLAYER_WORK *w )
{
	Uint8 no ;

	no = pl_heavy_tbl[w->pl_type] ? 56 : 57 ;
	pl_se_set( w, no ) ;
}

/****************************************************************/
/*			Shared sound 33, and its sound 69					*/
/****************************************************************/
void pl_se33_set( PLAYER_WORK *w )
{
	pl_se_set( w, 33 ) ;
	pl_sound_set( w, 69 ) ;
}

/****************************************************************/
/*			Shared sound 76, and its opponent's cry				*/
/****************************************************************/
void pl_se76_set( PLAYER_WORK *w )
{
	pl_se_set( w, 76 ) ;
	pl_sound_set( w->em_w, 54 ) ;
}

/****************************************************************/
/*			The sound of a blow, by its strength and the two	*/
/*			fighters, with a voice for some						*/
/****************************************************************/
void pl_hit_se_set( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->em_w ;
	HIT_DATA *hd = hit_data_p[w->pl_index] ;

	pl_sound54_set( w ) ;
	if( w->pl_type == PL_NAKORURU || w->pl_type == PL_EAGLE || w->pl_type == PL_MAKI || w->pl_type == PL_HIBIKI
	 || w->pl_type == PL_HAOHMARU || w->pl_type == PL_ROLENTO ){
		if( em->pl_type == PL_VEGA && em->blade_flag && hd->hit_se >= 6 && hd->hit_se <= 8 ){
			pl_se_set( w, w->guard_point - 16 < 0 ? 45 : 44 ) ;
			if( random() & 1 ) pl_sound_set( w, 50 ) ;
			else pl_sound_set( w, 51 ) ;
		} else if( ( ( hd->hit_se >= 6 && hd->hit_se <= 8 ) || hd->hit_se == 21 ) && em->pl_type != PL_VEGA ){
			if( random() & 1 ) pl_sound_set( w, 50 ) ;
			else pl_sound_set( w, 51 ) ;
		}
	}
	if( w->pl_type == PL_VEGA && w->blade_flag ) pl_se_set( w, w->guard_point - 16 < 0 ? 47 : 46 ) ;
	else if( ( w->pl_type == PL_HAOHMARU || w->pl_type == PL_NAKORURU ) && hd->hit_se == 21 ) pl_se_set( w, w->guard_point - 16 < 0 ? 47 : 46 ) ;
	else pl_se_set( w, w->guard_point - 16 < 0 ? 45 : 44 ) ;
}

/****************************************************************/
/*			Shared sound 68, and its sound 5					*/
/****************************************************************/
void pl_se68_set( PLAYER_WORK *w )
{
	pl_se_set( w, 68 ) ;
	pl_sound_set( w, 5 ) ;
}

/****************************************************************/
/*			The grabbed opponent's cry							*/
/****************************************************************/
void pl_catch_voice_set( PLAYER_WORK *w )
{
	pl_se79_set( w->em_w ) ;
	pl_sound54_set( w->em_w ) ;
	pl_se_set( w, 43 ) ;
}

/****************************************************************/
/*			A shared sound										*/
/****************************************************************/
void pl_se48_set( PLAYER_WORK *w )
{
	pl_se_set( w, 48 ) ;
}

/****************************************************************/
/*			The menus' sound of its groove						*/
/****************************************************************/
void pl_groove_se_set( PLAYER_WORK *w )
{
	int pan ;
	int no ;

	pan = pl_pan_get( w ) / 24 ;
	pan &= 15 ;
	switch( w->groove_type ){
	case 0 :
	case 1 :
	case 2 :
		no = 96 ;
		break ;
	case 3 :
	case 4 :
	case 5 :
		no = 97 ;
		break ;
	default :
		return ;
	}
	sys_se_req( no, pan ) ;
}

/****************************************************************/
/*			The menus' sound 98, from where it stands			*/
/****************************************************************/
void pl_sys_se98_set( PLAYER_WORK *w )
{
	int pan ;

	pan = pl_pan_get( w ) / 24 ;
	pan &= 15 ;
	sys_se_req( 98, pan ) ;
}

/****************************************************************/
/*			A shared sound of its groove						*/
/****************************************************************/
void pl_groove_se2_set( PLAYER_WORK *w )
{
	switch( w->groove_type ){
	case 0 :
	case 1 :
	case 2 :
	case -1 :
		pl_se_set( w, 69 ) ;
		break ;
	case 3 :
	case 4 :
	case 5 :
		pl_se_set( w, 70 ) ;
		break ;
	}
}

/****************************************************************/
/*			Shared sound 79, for some grooves					*/
/****************************************************************/
void pl_se79_set( PLAYER_WORK *w )
{
	switch( w->groove_type ){
	case 0 :
	case 1 :
	case 2 :
	case -1 :
		pl_se_set( w, 79 ) ;
		break ;
	}
}

/****************************************************************/
/*			Shared sounds and the character's own				*/
/****************************************************************/
void pl_se66_set( PLAYER_WORK *w )
{
	pl_se_set( w, 66 ) ;
}

void pl_se67_set( PLAYER_WORK *w )
{
	pl_se_set( w, 67 ) ;
}

void pl_sound15_set( PLAYER_WORK *w )
{
	pl_sound_set( w, 15 ) ;
}

void pl_sound6_set( PLAYER_WORK *w )
{
	pl_sound_set( w, ( random() & 1 ) + 6 ) ;
	pl_se_set( w, 63 ) ;
	if( pl_se2_ck( w ) ) pl_se_set( w, 0xff ) ;
}

void pl_se55b_set( PLAYER_WORK *w )
{
	pl_se_set( w, 55 ) ;
}

void pl_sound14_set( PLAYER_WORK *w )
{
	pl_sound_set( w, 14 ) ;
}

void pl_sound16_set( PLAYER_WORK *w )
{
	pl_sound_set( w, 16 ) ;
}

void pl_sound17_set( PLAYER_WORK *w )
{
	pl_sound_set( w, 17 ) ;
}

void pl_sound18_set( PLAYER_WORK *w )
{
	pl_sound_set( w, 18 ) ;
}

/****************************************************************/
/*			The gauge's level's sound, by its groove			*/
/****************************************************************/
void pl_gauge_se_set( PLAYER_WORK *w )
{
	int pan ;

	if( Sys->play_mode == PLAY_DEMO ) return ;
	pan = pl_pan_get( w ) / 24 ;
	pan &= 15 ;
	switch( w->groove_type ){
	case 0 :
	case 1 :
	case 2 :
	case -1 :
		sys_se_req( w->pl_index + 112, 0 ) ;
		break ;
	case 3 :
	case 4 :
	case 5 :
		sys_se_req( w->pl_index + 114, pan ) ;
		break ;
	}
}

/****************************************************************/
/*			The character's own sounds							*/
/****************************************************************/
void pl_sound64_set( PLAYER_WORK *w )
{
	pl_sound_set( w, 64 ) ;
}

void pl_sound65_set( PLAYER_WORK *w )
{
	pl_sound_set( w, 65 ) ;
}

void pl_sound66_set( PLAYER_WORK *w )
{
	pl_sound_set( w, 66 ) ;
}

void pl_sound67_set( PLAYER_WORK *w )
{
	pl_sound_set( w, 67 ) ;
}

void pl_sound68_set( PLAYER_WORK *w )
{
	pl_sound_set( w, 68 ) ;
}

/****************************************************************/
/*			One of the character's voices: its sound, and the	*/
/*			frames it lasts; 0 for none							*/
/****************************************************************/
int pl_voice_set( PLAYER_WORK *w, int no )
{
	Sint16 *tbl ;
	Sint8 se ;
	Sint32 n ;

	tbl = voice_tbl[w->pl_type] ;
	if( tbl[n = no * 2] == -1 ) return 0 ;	/* n, the voice's pair in the row */
	se = tbl[n] ;
	if( se == -1 ) return 0 ;
	pl_sound_set( w, se ) ;
	return ( Uint16 )tbl[n + 1] ;
}

/****************************************************************/
/*			Shared sounds										*/
/****************************************************************/
void ef_se42_set( PLAYER_WORK *w )
{
	ef_se_set( w, 42 ) ;
}

void pl_se41_set( PLAYER_WORK *w )
{
	pl_se_set( w, 41 ) ;
	pl_sound_set( w, 5 ) ;
	pl_sound_set( w->em_w, 5 ) ;
}

void pl_se12_set( PLAYER_WORK *w )
{
	pl_se_set( w, 12 ) ;
}

void pl_se22_set( PLAYER_WORK *w )
{
	pl_se_set( w, 22 ) ;
}

void pl_se23_set( PLAYER_WORK *w )
{
	pl_se_set( w, 23 ) ;
}

void pl_se24_set( PLAYER_WORK *w )
{
	pl_se_set( w, 24 ) ;
}

void pl_se25_set( PLAYER_WORK *w )
{
	pl_sound_set( w, 54 ) ;
	pl_se_set( w, 25 ) ;
}

void pl_se71_set( PLAYER_WORK *w )
{
	pl_se_set( w, 71 ) ;
}

void pl_se72_set( PLAYER_WORK *w )
{
}

void pl_se73_set( PLAYER_WORK *w )
{
	pl_se_set( w, 73 ) ;
}

void pl_se77_set( PLAYER_WORK *w )
{
	pl_se_set( w, 77 ) ;
}

void pl_se74_set( PLAYER_WORK *w )
{
	pl_se_set( w, 74 ) ;
}

/****************************************************************/
/*			The menus' sounds for the gauge, by side			*/
/****************************************************************/
void pl_gauge_se2_set( PLAYER_WORK *w )
{
	int pan ;

	pan = pl_pan_get( w ) / 24 ;
	pan &= 15 ;
	sys_se_req( w->pl_index + 116, pan ) ;
}

void pl_gauge_se3_set( PLAYER_WORK *w )
{
	int pan ;

	pan = pl_pan_get( w ) / 24 ;
	pan &= 15 ;
	sys_se_req( w->pl_index + 118, pan ) ;
}

/****************************************************************/
/*			The character's own sounds							*/
/****************************************************************/
void pl_sound52_set( PLAYER_WORK *w )
{
	pl_sound_set( w, 52 ) ;
}

void pl_sound53_set( PLAYER_WORK *w )
{
	pl_sound_set( w, 53 ) ;
}

void pl_sound71_set( PLAYER_WORK *w )
{
	pl_sound_set( w, 71 ) ;
}

void pl_sound54_set( PLAYER_WORK *w )
{
	pl_sound_set( w, 54 ) ;
}

/****************************************************************/
/*			The sound of the hit that struck the fighter, by	*/
/*			its kind; -1 none									*/
/****************************************************************/
void dm_se_req( PLAYER_WORK *w, Sint8 no )
{
	static void ( *dm_se_tbl[] )( PLAYER_WORK *w ) = {
		pl_se0_set, pl_se1_set, pl_se2_set, pl_se4_set, pl_se5_set,
		pl_se6_set, pl_se0_8_set, pl_se1_9_set, pl_se2_10_set, pl_catch_voice_set,
		pl_hit_se_set, pl_se0_set, pl_se21_set, pl_se19_set, pl_se18_set,
		pl_se52_set, pl_se68_set, pl_se16_set, pl_se17_set, pl_se20_set,
		pl_se53_set, pl_se12_set, pl_se22_set, pl_se23_set, pl_se24_set,
		pl_se25_set
	} ;

	if( no != -1 ) dm_se_tbl[no]( w ) ;
}

/****************************************************************/
/*			An animation frame's sound: shared, the				*/
/*			character's own, or one of its voices				*/
/****************************************************************/
void cg_se_req( PLAYER_WORK *w, Uint16 se )
{
	int kind ;

	kind = se & 0xf000 ;
	if( kind == 0x1000 ){
		if( w->pl_type == PL_VEGA && ( ( Uint8 )se == 38 || ( Uint8 )se == 39 || ( Uint8 )se == 40 ) && !w->blade_flag ) pl_se_set( w, se + 0xfa ) ;
		else pl_se_set( w, se ) ;
		if( ( kind = se & 0x0f00U ) == 0x100 ){
			if( !( random() & 3 ) ) pl_sound_set( w, ( random() & 1 ) + 8 ) ;
		} else if( kind == 0x200 ){
			if( !( random() & 3 ) ) pl_sound_set( w, ( random() & 1 ) + 9 ) ;
		} else if( kind == 0x300 ){
			if( !( random() & 1 ) ) pl_sound_set( w, ( random() & 1 ) + 9 ) ;
		}
	} else if( kind == 0x3000 ) pl_sound_set( w, se ) ;
	else if( kind == 0xf000 ) pl_voice_set( w, ( Uint8 )se ) ;
}

/****************************************************************/
/*			An effect's animation frame's sound					*/
/****************************************************************/
void cg_se_req2( PLAYER_WORK *w, Uint16 se )
{
	if( ( se & 0xf000 ) == 0x1000 ) ef_se_set( w, se ) ;
	else if( ( se & 0xf000 ) == 0x3000 ) ef_sound_set( w, se ) ;
}

/*==============================================================*/
/*			A second sound after some: never					*/
/*==============================================================*/
static int pl_se2_ck( PLAYER_WORK *w )
{
	return 0 ;
}

/*==============================================================*/
/*			The fighter's place on the screen, 0 to 383			*/
/*==============================================================*/
static Uint16 pl_pan_get( PLAYER_WORK *w )
{
	Sint16 pan ;

	pan = w->xyz.x.w.h - cam_work[0].eye.x * 384.0f / 640.0f + 192.0f ;
	if( pan < 0 ) pan = 0 ;
	if( pan > PAN_W - 1 ) pan = PAN_W - 1 ;
	return pan ;
}

/****************************************************************/
/*			A model's pan, 0 to 15								*/
/****************************************************************/
Uint16 obj_pan_get( PLAYER_WORK *w )
{
	Sint16 pan ;

	pan = w->pos.x - cam_work[0].eye.x * 384.0f / 640.0f + 192.0f ;
	if( pan < 0 ) pan = 0 ;
	if( pan > PAN_W - 1 ) pan = PAN_W - 1 ;
	return pan / 24 & 15 ;
}
