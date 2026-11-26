/* The home game's character select: the faces of each side's members. */
#include "dc.h"
#include "scr.h"
#include "player.h"

void esel_work_mov11( PLAYER_WORK *w ) ;

/* the face of a member of a side's team (sub_no: the side by three, and the member), from the
   faces' textures, sixteen to a model; model 19 for none */
void esel_work_mov11( PLAYER_WORK *w )
{
	Sint8 side, k, flag, ofs, c ;
	Sint16 no ;
	PLAYER_WORK *pl ;

	side = w->sub_no / 3 ;
	k = w->sub_no % 3 ;
	if( !( ( sel_w.side_flag | Sys->play_side ) & ( 1 << side ) ) ){
		w->obj_no = 19 ;
		w->obj = scene_head->obj[19] ;
		w->disp_flag = 1 ;
	} else {
		if( 0 ) k = Sys->play_side ;	/* left out of the build */
		pl = &pl_work[side] ;
		flag = 0 ;
		if( pl_work[side].rate_y == 1 ){
			if( k <= pl->team_cnt ){
				flag = 1 ;
				if( k == pl->team_cnt ){
					no = pl->pl_type ;
					if( sel_w.cur_state[side] ) flag = 0 ;
					if( sel_w.char_no[side] == SEL_DC_END && !Sys->member_num && pl->team_cnt ) flag = 0 ;
					if( pl->rate_gx ) no = sel_w.random_char[side] ;
				} else {
					no = pl->team_pl_type[k] ;
				}
			}
			if( no < 0 || no >= PL_MAX ) flag = 0 ;	/* no is unset past the team, where flag is 0 */
		} else if( k < pl->team_cnt ){
			flag = 1 ;
			no = pl->team_pl_type[k] ;
		}
		if( flag ){
			ofs = 0 ;
			if( side == 1 && ( no == PL_SAGAT || no == PL_RUGAL || no == PL_VEGA || no == PL_TERRY || no == PL_EAGLE || no == PL_ROLENTO ) ) ofs = -3 ;
			ofs += no / 16 ;	/* the model of sixteen faces */
			c = no % 16 ;
			if( 0 ) c ++ ;	/* left out of the build */
			w->obj_flag |= OBJ_UV_SCROLL ;
			w->scroll_u = ( c % 4 ) * 64.0f / 256.0f ;
			w->scroll_v = ( c / 4 ) * 64.0f / 256.0f ;
			w->obj_no = w->rate_x + ofs ;
			w->obj = scene_head->obj[w->rate_x + ofs] ;
		} else {
			w->obj_flag &= ~OBJ_UV_SCROLL ;
			w->obj_no = 19 ;
			w->obj = scene_head->obj[19] ;
		}
		w->disp_flag = 1 ;
	}
}
