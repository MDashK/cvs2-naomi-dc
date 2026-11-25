/* The font of Japanese and English text drawn as sprites: each letter met is drawn once into a
   sprite texture of its own, kept in one of two banks, and found there again by its code. */
#ifndef FONT_H
#define FONT_H

#include "types.h"
#include "nl.h"

#define FONT_SPR	0x930	/* the first bank's first sprite texture; the second bank's follow it */
#define FONT_MAX	320	/* the sprite textures of a bank */

/* font_col_set's first colours, by their shades in font_col_tbl */
#define FONT_WHITE	0
#define FONT_GREY	1
#define FONT_RED	2
#define FONT_CYAN	3
#define FONT_YELLOW	4

/* a letter's texture's flags */
#define FONT_USE	1	/* drawn this frame */
#define FONT_DRAW	2	/* to be drawn into its texture */
#define FONT_FREE	4	/* free to give to another letter when not drawn this frame */

typedef struct FONT_WORK {
	Uint16	buff[32 * 32];	/* 000: a letter's dots, unpacked to be sent to its texture */
	Sint16	code[2][FONT_MAX];	/* 800: each texture's letter, in Shift JIS, 0 for none */
	Uint8	flag[2][FONT_MAX];	/* d00: FONT_USE, FONT_DRAW and FONT_FREE */
	Uint8	kind[2][FONT_MAX];	/* f80: 1 for font_puts's letters */
	Uint8	col[2][FONT_MAX];	/* 1200: the colour it was drawn in */
	Uint8	unk_1480[0x1488 - 0x1480];
	Sint32	size[2];	/* 1488: each font's letters' size in dots; a half-width letter is half as wide */
	Sint32	line[2];	/* 1490: the bytes of a line of a letter's dots, four dots a byte */
	Sint32	char_size[2];	/* 1498: the bytes of a letter, with its 16-byte head */
	Uint8	*data[2];	/* 14a0: each font's file */
	Sint32	next[2];	/* 14a8: in each bank, where the search for a free texture starts */
	Sint32	bank;		/* 14b0: the bank in use */
	Float	unk_14b4;	/* 14b4 */
	Float	zoom_x;		/* 14b8: the letters' scale */
	Float	zoom_y;		/* 14bc */
	Float	trnsl;		/* 14c0: their opacity */
	Sint32	col_no;		/* 14c4: the colour they are drawn in */
	Sint32	max;		/* 14c8: the textures in use in each bank */
	Float	zoom;		/* 14cc: the font's own scale */
} FONT_WORK;


/* font.c */
extern void font_mode_set( int mode ) ;	/* 0 and 1 with 320 or 64 textures a bank, 2 larger, 3 without textures */
extern Uint16 font_code_no( Uint16 code ) ;	/* a letter's number in the font file */
extern Uint16 sjis_to_jis( Uint16 code ) ;
extern void font_tex_send( void ) ;	/* the letters wanted drawn into their textures, and the banks swapped */
extern int font_search( Sint16 code, int kind, int col ) ;	/* the texture with the letter, or -1 */
extern int font_free_get( void ) ;	/* a free texture, or -1 */
extern int font_han_ck( Uint8 c ) ;	/* 1 for a one-byte (half-width) letter, 0 for the first byte of two */
extern void font_zoom_set( Float x, Float y ) ;	/* the letters' scale, times the font's own */
extern int font_mode2_ck( void ) ;
extern int font_kana_code( Uint8 c ) ;	/* a half-width katakana's full-width code */
extern void font_unk_14b4_set( Float f ) ;
extern void font_col_set( Uint32 col ) ;
extern void font_scale_set( Float s ) ;
extern void font_trnsl_set( Float a ) ;
extern void font_print( Float x, Float y, Float z, const char *str ) ;	/* font_puts with font_w */
extern void font_str_zen( char *src, char *dst ) ;	/* a string's one-byte letters made full-width */
extern void font_test( int page ) ;

/* font_sub.c */
extern void font_tex_load( int num, void *adrs ) ;
extern void font_tex_ofs_reset( void ) ;
extern void font_tex_reload( int no, void *adrs ) ;
extern void font_puts( FONT_WORK *fw, Float x, Float y, Float z, const char *str ) ;
extern void pal_set( Uint32 no, void *col, Sint32 size ) ;

#endif
