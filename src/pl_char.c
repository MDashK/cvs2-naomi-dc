/* The palette lines the game keeps and sends, the works' animation, the fighters hidden and shown,
   and the round's end. */
#include "player.h"
#include "ef_char.h"
#include "scr.h"
#include "font.h"
#include "finish.h"


void char_set3( PLAYER_WORK *w, FRAME_DATA *cg ) ;


/****************************************************************/
/*			The lines changed this frame sent to the palette	*/
/****************************************************************/
void col_send( void )
{
	COL_WORK *cw ;
	Uint16 *src, *dst, *top ;
	Uint32 n ;
	int i ;

	cw = col_work ;
	for( i = 0 ; i < 16 ; i ++ ){
		if( cw->trans_flag ){
			cw->trans_flag = 0 ;
			src = cw->col ;
			dst = &col_send_buff[i * 16] ;
			top = dst ;
			n = 0 ;
			do {
				*dst ++ = *src ++ ;
			} while( ++ n < 16 ) ;
			pal_set( cw->pal_no, top, cw->cnt ) ;
		}
		cw ++ ;
	}
}

/****************************************************************/
/*			cnt lines of colours from col into col_work from	*/
/*			line no: each line's first colour clear, the rest	*/
/*			solid												*/
/****************************************************************/
void cpsprpltset( void *col, register int no, int cnt )
{
	COL_WORK *cw = &col_work[no] ;
	Uint16 *adrs = col ;
	Uint16 *dst ;
	int i ;
	Uint32 j ;

	for( i = 0 ; i < cnt ; i ++ ){
		cw->trans_flag = 1 ;
		dst = cw->col ;
		*dst ++ = 0 ;
		adrs ++ ;
		j = 1 ;
		do {
			*dst = *adrs ++ ;
			*dst |= 0x8000 ;
			dst ++ ;
		} while( ++ j < 16 ) ;
		cw ++ ;
	}
}

/****************************************************************/
/*			The same, the colours as they are					*/
/****************************************************************/
void col_set2( void *col, int no, int cnt )
{
	COL_WORK *cw = &col_work[no] ;
	Uint16 *adrs = col ;
	Uint16 *dst ;
	int i ;
	Uint32 j ;

	i = 0 ;
	while( i < cnt ){
		cw->trans_flag = 1 ;
		dst = cw->col ;
		j = 0 ;
		while( j < 16 ){
#ifdef CVS2_REV2
			if( *adrs & 0x8000 ) *dst = *adrs ;
			else *dst = 0 ;
			adrs ++ ;
			dst ++ ;
#else
			*dst ++ = *adrs ++ ;
#endif
			j ++ ;
		}
		cw ++ ;
		i ++ ;
	}
}

/****************************************************************/
/*			The animation moved on a frame, as pl_char_move		*/
/****************************************************************/
int char_move( PLAYER_WORK *w )
{
	if( ( w->cg_adrs->head.b.flag & FRAME_END ) != FRAME_END ){
		if( -- w->cg_ctr == 0 ){
			w->cg_adrs ++ ;
			if( w->cg_end_flag & FRAME_LOOP ){
				w->cg_adrs = ( FRAME_DATA * )( w->pl_adrs->char_adrs + w->cg_adrs->head.loop_ofs ) ;
				char_set3( w, w->cg_adrs ) ;
			} else if( ( w->cg_adrs->head.b.flag & FRAME_END ) == FRAME_END ){
				char_set3( w, w->cg_adrs ) ;
				w->cg_end_flag = -1 ;
			} else char_set3( w, w->cg_adrs ) ;
		}
	} else w->cg_end_flag = -1 ;
	return w->cg_end_flag & 0x80 ;
}

/****************************************************************/
/*			An effect's animation moved on a frame: its			*/
/*			picture, body boxes and sound						*/
/****************************************************************/
int shell_char_move( PLAYER_WORK *w )
{
	if( ( w->cg_adrs->head.b.flag & FRAME_END ) != FRAME_END ){
		if( -- w->cg_ctr == 0 ){
			w->cg_adrs ++ ;
			if( w->cg_end_flag & FRAME_LOOP ){
				w->cg_adrs = ( FRAME_DATA * )( w->pl_adrs->char_adrs + w->cg_adrs->head.loop_ofs ) ;
				w->cg_prm = w->cg_adrs->head.b.cg_prm ;
				w->cg_type = w->cg_adrs->head.b.cg_type ;
				w->cg_ctr = w->cg_adrs->head.b.timer ;
				w->cg_end_flag = w->cg_adrs->head.b.flag ;
			} else if( ( w->cg_adrs->head.b.flag & FRAME_END ) == FRAME_END ){
				w->cg_prm = w->cg_adrs->head.b.cg_prm ;
				w->cg_type = w->cg_adrs->head.b.cg_type ;
				w->cg_ctr = w->cg_adrs->head.b.timer ;
				w->cg_end_flag = -1 ;
				goto next ;		/* straight to the frame's data, past the last arm */
			} else {
				w->cg_prm = w->cg_adrs->head.b.cg_prm ;
				w->cg_type = w->cg_adrs->head.b.cg_type ;
				w->cg_ctr = w->cg_adrs->head.b.timer ;
				w->cg_end_flag = w->cg_adrs->head.b.flag ;
			}
		next :
			w->spr_no = w->cg_adrs->no ;
			w->frame_box = &w->frame_box_tbl[w->cg_adrs->hit_no] ;
			if( w->cg_adrs->se != -1 ) cg_se_req2( w, w->cg_adrs->se ) ;
		}
	} else w->cg_end_flag = -1 ;
	return w->cg_end_flag & 0x80 ;
}

/****************************************************************/
/*			An effect's short animation moved on a frame		*/
/****************************************************************/
int ef_char_move( PLAYER_WORK *w )
{
	EF_FRAME *f = ( EF_FRAME * )w->cg_adrs ;

	if( ( f->head.b.flag & FRAME_END ) != FRAME_END ){
		if( -- w->cg_ctr == 0 ){
			f ++ ;
			if( w->cg_end_flag & FRAME_LOOP ){
				f = ( EF_FRAME * )( w->pl_adrs->char_adrs + f->head.loop_ofs ) ;
				w->cg_prm = f->head.b.cg_prm ;
				w->cg_type = f->head.b.cg_type ;
				w->cg_ctr = f->head.b.timer ;
				w->cg_end_flag = f->head.b.flag ;
			} else if( ( f->head.b.flag & FRAME_END ) == FRAME_END ){
				w->cg_prm = f->head.b.cg_prm ;
				w->cg_type = f->head.b.cg_type ;
				w->cg_ctr = f->head.b.timer ;
				w->cg_end_flag = -1 ;
			} else {
				w->cg_prm = f->head.b.cg_prm ;
				w->cg_type = f->head.b.cg_type ;
				w->cg_ctr = f->head.b.timer ;
				w->cg_end_flag = f->head.b.flag ;
			}
			w->spr_no = f->no ;
			w->cg_adrs = ( FRAME_DATA * )f ;
			if( w->cg_adrs->se != -1 ) cg_se_req2( w, w->cg_adrs->se ) ;
		}
	} else w->cg_end_flag = -1 ;
	return w->cg_end_flag & 0x80 ;
}

/****************************************************************/
/*			The animation moved on while its frame's flag 1 is	*/
/*			set													*/
/****************************************************************/
int hs_char_move( PLAYER_WORK *w )
{
	if( w->frame_act->hs_cancel & 1 ) pl_char_move( w ) ;
	return w->cg_end_flag & 0x80 ;
}

/****************************************************************/
/*			The same with its flag 2							*/
/****************************************************************/
int hs_char_move2( PLAYER_WORK *w )
{
	if( w->frame_act->hs_cancel & 2 ) pl_char_move( w ) ;
	return w->cg_end_flag & 0x80 ;
}

/****************************************************************/
/*			The animation moved on a frame; 0x80 once it has	*/
/*			and the wait before the next					*/
/****************************************************************/
int pl_char_move( PLAYER_WORK *w )
{
	if( ( w->cg_adrs->head.b.flag & FRAME_END ) != FRAME_END ){
		if( -- w->cg_ctr == 0 ){
			w->cg_adrs ++ ;
			if( w->cg_end_flag & FRAME_LOOP ){
				w->cg_adrs = ( FRAME_DATA * )( w->pl_adrs->char_adrs + w->cg_adrs->head.loop_ofs ) ;
				char_set3( w, w->cg_adrs ) ;
			} else if( ( w->cg_adrs->head.b.flag & FRAME_END ) == FRAME_END ){
				char_set3( w, w->cg_adrs ) ;
				w->cg_end_flag = -1 ;
			} else char_set3( w, w->cg_adrs ) ;
		}
	} else w->cg_end_flag = -1 ;
	return w->cg_end_flag & 0x80 ;
}

/****************************************************************/
/*			Animation no of group started						*/
/****************************************************************/
void pl_char_set( PLAYER_WORK *w, register int group, int no )
{
	Sint32 *tbl ;
	Sint32 ofs ;

	w->now_koc = group ;
	w->char_index = no ;
	tbl = w->char_grp_tbl ;
	if( 1 ) ofs = tbl[group] ;	/* always run */
	tbl = ( Sint32 * )( ofs + w->pl_adrs->char_adrs ) ;
	w->cg_adrs = ( FRAME_DATA * )( tbl[no] + w->pl_adrs->char_adrs ) ;
	char_set3( w, w->cg_adrs ) ;
}

/****************************************************************/
/*			An effect's animation started from table tbl		*/
/****************************************************************/
void shell_char_set( PLAYER_WORK *w, Sint32 *tbl, Uint32 no )
{
	w->cg_adrs = ( FRAME_DATA * )( tbl[no] + w->pl_adrs->char_adrs ) ;
	w->cg_prm = w->cg_adrs->head.b.cg_prm ;
	w->cg_type = w->cg_adrs->head.b.cg_type ;
	w->cg_ctr = w->cg_adrs->head.b.timer ;
	w->cg_end_flag = w->cg_adrs->head.b.flag ;
	w->spr_no = w->cg_adrs->no ;
	w->frame_box = &w->frame_box_tbl[w->cg_adrs->hit_no] ;
	if( w->cg_adrs->se != -1 ) cg_se_req2( w, w->cg_adrs->se ) ;
}

/****************************************************************/
/*			An effect's short animation started from table tbl	*/
/****************************************************************/
void ef_char_set( PLAYER_WORK *w, Sint32 *tbl, int no )
{
	w->cg_adrs = ( FRAME_DATA * )( tbl[no] + w->pl_adrs->char_adrs ) ;
	w->cg_prm = w->cg_adrs->head.b.cg_prm ;
	w->cg_type = w->cg_adrs->head.b.cg_type ;
	w->cg_ctr = w->cg_adrs->head.b.timer ;
	w->cg_end_flag = w->cg_adrs->head.b.flag ;
	w->spr_no = w->cg_adrs->no ;
	if( w->cg_adrs->se != -1 ) cg_se_req2( w, w->cg_adrs->se ) ;
}

/****************************************************************/
/*			Group 1's first animation started from frame no		*/
/****************************************************************/
void catch_char_set( PLAYER_WORK *w, int no )
{
	Sint32 *tbl ;

	w->now_koc = 1 ;
	w->char_index = no ;
	tbl = w->char_grp_tbl ;
	tbl = ( Sint32 * )( tbl[1] + w->pl_adrs->char_adrs ) ;
	w->cg_adrs = ( FRAME_DATA * )( tbl[0] + w->pl_adrs->char_adrs ) ;
	w->cg_adrs = w->cg_adrs + no ;
	char_set3( w, w->cg_adrs ) ;
}

/****************************************************************/
/*			The work's frame set from cg: its picture, boxes,	*/
/*			timer and flags, and its sound						*/
/****************************************************************/
void char_set3( PLAYER_WORK *w, FRAME_DATA *cg )
{
	w->cg_adrs = cg ;
	w->frame_box = &w->frame_box_tbl[w->cg_adrs->hit_no] ;
	w->frame_act = &w->frame_act_tbl[w->cg_adrs->act_no] ;
	w->cg_prm = w->cg_adrs->head.b.cg_prm ;
	w->cg_type = w->cg_adrs->head.b.cg_type ;
	w->cg_ctr = w->cg_adrs->head.b.timer ;
	w->cg_end_flag = w->cg_adrs->head.b.flag ;
	w->spr_no = w->cg_adrs->no ;
	w->unk_b8 = w->cg_adrs->unk_0e ;
	if( w->cg_adrs->se != -1 ) pl_chr_tbl_sd( w, w->cg_adrs->se ) ;
}

/****************************************************************/
/*			Both fighters hidden								*/
/****************************************************************/
void gouki_mp_on( void )
{
	Sys->finish_timer = -1 ;
	pl_work[0].disp_flag = 0 ;
	pl_work[1].disp_flag = 0 ;
}

/****************************************************************/
/*			Both fighters shown again							*/
/****************************************************************/
void gouki_mp_off( PLAYER_WORK *w )
{
	if( Sys->finish_timer <= -1 && w->vitality >= 0 ) Sys->finish_timer = 0 ;
	pl_work[0].disp_flag = 1 ;
	pl_work[1].disp_flag = 1 ;
}

/****************************************************************/
/*			The same as gouki_mp_on								*/
/****************************************************************/
void pl_disp_off2( void )
{
	gouki_mp_on() ;
}

/****************************************************************/
/*			The screen's back cleared to white, and both		*/
/*			fighters shown										*/
/****************************************************************/
void pl_disp_flash( void )
{
	nlSetBackColorZ( 0xffffffff, 0xffffffff, 0xffffffff, 10000000.0f ) ;
	pl_work[0].disp_flag = 1 ;
	pl_work[1].disp_flag = 1 ;
}

/****************************************************************/
/*			Both fighters shown, and the back's colour again	*/
/****************************************************************/
void hibiki_mp_off( PLAYER_WORK *w )
{
	gouki_mp_off( w ) ;
	back_color_set( back_color_no ) ;
}

/****************************************************************/
/*			The round's end: its sounds, by how it ended,		*/
/*			and the wait before the next					*/
/****************************************************************/
void akebono_pull( void )
{
	if( Sys->round_over && Sys->finish_type && Sys->winner != -1 && Sys->finish_timer <= 0 ){
		Sys->finish_timer = 110 ;
		switch( Sys->finish_type ){
		case 0 :
		default :
			Sys->finish_timer = 0 ;
			break ;
		case 1 :
			dm09_spko_set() ;
			CpSnd_cm_sd_Req( 106, 8 ) ;
			sdStrVolumeSetN( 0 ) ;
			break ;
		case 2 :
			dm09_akebono_set() ;
			CpSnd_cm_sd_Req( 105, 8 ) ;
			CpSnd_cm_sd_Req( 104, 8 ) ;
			break ;
		case 3 :
			sdStrVolumeSetN( 0 ) ;
			CpSnd_cm_sd_Req( 104, 8 ) ;
			dm09_akebono_set2() ;
			break ;
		case 4 :
		case 5 :
			CpSnd_cm_sd_Req( 108, 8 ) ;
			CpSnd_cm_sd_Req( 157, 8 ) ;
			sdStrVolumeSetN( 0 ) ;
			break ;
		}
	}
}

/****************************************************************/
/*			The round's end's frame: the music back at its	*/
/*			end; the frames left							*/
/****************************************************************/
int round_end_move( void )
{
	if( Sys->finish_timer > 0 ){
		Sys->finish_timer -- ;
		if( !Sys->finish_timer ) s3l_fade_in_set( 120 ) ;
	}
	Work_move( 8 ) ;
	SysTransSet( scene_disp_f ) ;
	return Sys->finish_timer ;
}
