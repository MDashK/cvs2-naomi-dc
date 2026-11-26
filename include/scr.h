/* The screen: its text (lines of messages in the polygon font), the fade, the background colour and
   fog, and the cameras of the 3D scenes. */
#ifndef SCR_H
#define SCR_H

#include "types.h"
#include "nl.h"

/* a line of text; a list of them ends with an x below 0 */
typedef struct MES_WORK {
	Sint16	x;		/* 000: the place, in dots */
	Sint16	y;		/* 002 */
	Sint32	type;		/* 004: the font and colour, 0 the plain one */
	char	str[56];	/* 008 */
} MES_WORK;

/* message.c */
extern void mes_puts( const MES_WORK *mw ) ;
extern void mes_font_start( void ) ;
extern void FontPut( const MES_WORK *mw, Float pz ) ;
extern void mes_font_end( void ) ;

/* light.c: the scenes' light, by number */
extern VEC3 light_dir_tbl[6] ;	/* each light's direction, its colour and the ambient colour */
extern NLCOLOR light_dif_tbl[6] ;
extern NLCOLOR light_amb_tbl[6] ;
extern void light_set( int no ) ;

/* the fade (fade.c): a colour over the screen, over time frames, out to cover it or not */
typedef struct FADE_WORK {
	Sint32	on;		/* 000: the fade is running */
	Sint32	out;	/* 004: its kind: 0 it clears, 1 it covers the screen, 2 and 3 the same undrawn, 5 and 6 the wipe */
	Uint32	col;	/* 008: the colour, its alpha in the top byte */
	Uint32	cnt;	/* 00c: frames left */
	Uint32	time;	/* 010: the fade's length in frames */
	Sint32	step;	/* 014: the wipe's step */
	Uint8	unk_18[0x20 - 0x18];
} FADE_WORK;
extern void screen_init( void ) ;
extern void fade_set( int col, int time, int out ) ;
extern Uint32 fade_cnt( void ) ;	/* the frames the fade has left */

/* a palette line the game keeps (col_work) */
typedef struct COL_WORK {
	Uint32	pal_no;		/* 000: the hardware palette line it is sent to */
	Sint32	cnt;		/* 004: the colours it sends, 16 */
	Uint8	trans_flag;	/* 008: send the line this frame; cleared once sent */
	Uint8	unk_09;		/* 009 */
	Uint8	unk_0a;		/* 00a */
	Uint8	unk_0b[0x10 - 0x0b];
	Uint16	col[16];	/* 010: the line's 16 colours */
} COL_WORK;

extern void cpsprpltset( void *col, int no, int cnt ) ;	/* cnt lines of 16 colours into col_work from no, the first clear */
extern void col_set2( void *col, int no, int cnt ) ;	/* the same, as they are */
extern void lz_unpack16( Sint16 *src, Uint16 *dst ) ;	/* unpacks LZ-style word data */

extern void back_color_set( int no ) ;	/* the background colour, by number */
extern void fog_init( int no ) ;	/* the fog, by number */
extern void stg_light_set( void ) ;	/* the stage's light, fog and effects */
extern void stg_fog_set( void ) ;
extern void stage_set_init( void ) ;

/* the fog table: fog_table_set makes it, fog_disp sends it */
#define FOG_TABLE	129
typedef struct FOG_WORK {
	Uint8	on;		/* 000: the table is sent; the fog is off without it */
	Sint8	no;		/* 001: the fog's number in fog_density_tbl, -1 none */
	Uint8	unk_02[2];
	Sint32	len;	/* 004: the table's entries that fade, the rest are clear */
	Uint32	col;	/* 008: the fog's colour */
	Float	density;	/* 00c */
	Float	table[FOG_TABLE];	/* 010 */
} FOG_WORK;

/* spr_tbl.c: the 2D sprites */
/* a sprite's part: its texture, depth, place in the texture, size on the screen and offset */
typedef struct SPR_PART {
	Uint16	no ;		/* 00: the texture */
	Uint16	attr ;		/* 02: 0x8000 a texture 128 wide (else 256), the low bits its depth */
	Uint16	u, v ;		/* 04 */
	Uint16	w, h ;		/* 08 */
	Uint16	dw, dh ;	/* 0c: drawn this size */
	Sint16	x, y ;		/* 10 */
} SPR_PART ;

/* a sprite: its parts and its place */
typedef struct SPR_TBL {
	Sint32	cnt ;		/* 00 */
	Sint16	x, y ;		/* 04 */
	SPR_PART *part ;	/* 08 */
} SPR_TBL ;

extern SPR_TBL spr_tbl[] ;	/* each sprite, by its obj_no */

/* disp_tbl.c: the display's tables */
/* a frame's piece: the corners its edges are taken from, its texture's corners (in 32nds), and the
   offsets of its edges */
typedef struct WIN_PARTS {
	Sint8	x0, y0, x1, y1 ;
	Sint8	u0, v0, u1, v1 ;
	Float	dx0, dy0, dx1, dy1 ;
} WIN_PARTS ;

extern WIN_PARTS win_parts_tbl[8] ;	/* the pieces of win_frame_disp's frame */
extern NLVERTEX00 flash_vtx[4], box_vtx[4] ;	/* the flash's and the box's corners */
extern NLVERTEX00 scr_vtx[4], scr_vtx_r[4] ;	/* the boxes scr_box_disp and scr_box_disp_r draw */
extern Float stg_fov_tbl[] ;	/* each stage's field of view */
extern Float fog_density_tbl[12] ;	/* each fog's density, length and colour */
extern Sint8 fog_len_tbl[12] ;
extern Uint8 fog_col_tbl[12][3] ;
extern void fog_table_set( void ) ;
extern void fog_disp( void ) ;

/* an angle in degrees as the library's: 0x10000 a turn */
#define DEG_ANG( n )	( ( Sint32 )( ( n ) * 65536.0f / 360.0f + 0.5f ) & 0xffff )
#define ANG_DEG( n )	( ( n ) * 360.0f / 65536.0f )

/* a camera of the 3D scenes (cam_work) */
typedef struct CAM_WORK {
	VEC3	eye;		/* 000: where it is */
	VEC3	target;		/* 00c: the point it looks at */
	VEC3	bob;		/* 018: its bob in the title and the opening's last part: x an angle in degrees, y a height added */
	Float	fov_tan;		/* 024: nlTan of half the field of view */
	Float	roll_deg;	/* 028: its roll, in degrees */
	Float	unk_2c;		/* 02c */
	Float	fov;		/* 030: the field of view, in degrees */
	Float	shift_y;		/* 034: the projection's shift in y (nlShiftPerspective's) */
	Sint32	roll;		/* 038: its roll, an angle */
	Uint8	unk_3c;		/* 03c */
	Uint8	unk_3d;		/* 03d */
	Sint16	timer;		/* 03e: a count of frames: the opening's last part's */
	Sint16	unk_40;		/* 040 */
} CAM_WORK;

extern void cam_init( int mode ) ;
extern void cam_move( int mode ) ;	/* the camera's frame: in the fight (1), it follows the screen */
extern void cam_matrix_set( int no ) ;	/* the projection and camera no's view */
extern void cam_matrix_set2( int no ) ;
extern void cam_matrix_set3( int no ) ;
extern void scr_fix_matrix_set( int mode ) ;	/* a fixed camera's */
extern void scr_2d_matrix_set( void ) ;	/* the 2D screen's */
extern void scr_2d_matrix_set2( void ) ;

/* the 3D scenes drawn: with every camera, with the first two, with the fourth and fifth */
extern void scene_disp( void ) ;
extern void scene_disp_a( void ) ;
extern void scene_disp_b( void ) ;
extern void scene_disp_e( void ) ;	/* the fight's fifth list, over its 2D */
extern void scene_disp_f( void ) ;	/* the eighth list, over the 2D */
extern void scene_disp_d( void ) ;	/* list 5 in 2D, 7 with camera 0, 6 in 2D */
extern void scene_disp_c( void ) ;	/* the sixth list in 2D, the fourth and fifth in 3D, the seventh in 2D */
extern void scene_disp_h( void ) ;	/* the sixth and fourth lists, with the fixed cameras */
extern void scene_disp_g( void ) ;	/* lists 4 and 5 with camera 0, and 3 with camera 1 */
extern void scene_disp_box( void ) ;	/* the fade's colour over the screen */
extern void scene_disp_i( void ) ;	/* list 9 in 2D: the wipe's bars */
#ifdef TARGET_DC
extern void scene_disp_j( void ) ;	/* scene_disp_a with the second list drawn by list_disp2 */
extern void scene_disp_k( void ) ;	/* the same, with the fourth list too */
#endif

#endif
