/* The fighters' pictures: each part's cells unpacked into the strip textures when they are not
   there already, and drawn as squares of 8, 16 or 32 pixels. */
#include "system.h"
#include "nl.h"
#include "work.h"
#include "pl_work.h"

extern void nlCalcPoint( VEC3 *src, void *dst ) ;
extern void nlDispStripFreeTexture( Sint32 index ) ;
extern void nlDispStripSetPalette( Sint32 no ) ;
extern void syCacheOCWB( void *adrs, Uint32 size ) ;

static void char_unpack( Sint8 *src, Uint8 *dst, Uint8 *end ) ;
static void char_vtx_set( VEC3 *pos, NLVERTEX03 *vt, int attr, Float size, Float z ) ;
static void char_vtx_put( NLVERTEX03 *vt, int tex, int col ) ;
static int char_cache_get( CHAR_CACHE *c, int max, int no ) ;

typedef struct {
	Float u, v ;
} CHAR_CELL ;	/* a cell's place in a texture */

/* where each of 16 cells is in a strip texture of 128, in eighths of it */
static const CHAR_CELL char_cell_tbl[16] = {
	{ 0.0f, 0.0f }, { 0.0f, 0.0078125f }, { 0.0078125f, 0.0f }, { 0.0078125f, 0.0078125f },
	{ 0.0f, 0.015625f }, { 0.0f, 0.0234375f }, { 0.0078125f, 0.015625f }, { 0.0078125f, 0.0234375f },
	{ 0.015625f, 0.0f }, { 0.015625f, 0.0078125f }, { 0.0234375f, 0.0f }, { 0.0234375f, 0.0078125f },
	{ 0.015625f, 0.015625f }, { 0.015625f, 0.0234375f }, { 0.0234375f, 0.015625f }, { 0.0234375f, 0.0234375f },
} ;

static Float char_z_tbl[256] ;	/* the depth each layer's last picture reached */

/****************************************************************/
/*			A CHAR_DATA's 48 strip textures, and its cells		*/
/*			emptied												*/
/****************************************************************/
void char_init( CHAR_DATA *cd )
{
	NLthd thd ;
	CHAR_CACHE *c ;
	int i ;

	thd.width = 128 ;
	thd.height = 128 ;
	thd.type = 0x502 ;
	thd.address = char_buff ;
	thd.globl_index = 0 ;
	for( i = 0 ; i < 48 ; i ++ ) nlDispStripLoadTexture( char_tex_top + i, &thd ) ;
	c = cd->cache ;
	for( i = 0 ; i < 0x300 ; i ++ ){
		c->all = 0 ;
		c ++ ;
	}
	cd->tex_no = char_tex_top ;
	char_tex_top += 48 ;
	for( i = 0 ; i < 256 ; i ++ ) char_z_tbl[i] = 0.0f ;
}

/****************************************************************/
/*			A CHAR_DATA's parts and pictures					*/
/****************************************************************/
void char_data_set( CHAR_DATA *cd, Uint8 **part, Sint16 **spr )
{
	CHAR_CACHE *c ;
	int i ;

	cd->part = part ;
	cd->spr = spr ;
	c = cd->cache ;
	for( i = 0 ; i < 0x300 ; i ++ ){
		c->all = 0 ;
		c ++ ;
	}
	for( i = 0 ; i < 256 ; i ++ ) char_z_tbl[i] = 0.0f ;
}

/****************************************************************/
/*			Every strip texture past the first 16 freed			*/
/****************************************************************/
void char_tex_free( void )
{
	int i ;

	for( i = 16 ; i < char_tex_top ; i ++ ) nlDispStripFreeTexture( i ) ;
	char_tex_top = 16 ;
}

/****************************************************************/
/*			Each frame: a cell unused for long enough is		*/
/*			emptied												*/
/****************************************************************/
void char_cache_move( CHAR_DATA *cd )
{
	CHAR_CACHE *c ;
	int i, t ;

	c = cd->cache ;
	for( i = 0 ; i < 0x300 ; i ++ ){
		t = c->s.timer ;
		if( t ){
			if( -- t == 0 ) c->all = 0 ;
			else c->s.timer = t ;
		}
		c ++ ;
	}
	for( i = 0 ; i < 256 ; i ++ ) char_z_tbl[i] = 0.0f ;
}

/****************************************************************/
/*			Picture no of a CHAR_DATA, with palette line col	*/
/*			and colour argb, at the matrix's place				*/
/****************************************************************/
void char_disp( CHAR_DATA *cd, int no, int col, Uint32 argb )
{
	VEC3 pos[4] ;
	NLVERTEX03 vt[4] ;
	Sint16 *sp ;
	Uint8 *pt ;
	Float x, y, z ;
	Float px, py, dx, dy, s, ms ;
	int n, zi ;
	int w, h, size ;
	int cnt, i, slot, tex ;

	pos[0].x = pos[0].y = pos[0].z = 0.0f ;
	nlCalcPoint( &pos[0], &pos[0] ) ;
	zi = pos[0].z ;
	if( zi != pos[0].z || zi < 1 || zi >= 257 ){
		zi = -1 ;
		z = 0.0f ;
	}
	else {
		zi -- ;
		z = char_z_tbl[zi] ;
	}
	x = y = 0.0f ;
	vt[0].col = vt[1].col = vt[2].col = vt[3].col = argb ;
	pos[0].z = pos[1].z = pos[2].z = pos[3].z = 0.0f ;
	sp = cd->spr[no] ;
	n = *sp ++ ;
	do {
		x -= sp[0] ;
		y -= sp[1] ;
		z += 0.000244140625f ;
		pt = cd->part[sp[3]] ;
		w = pt[2] * 8 ;
		h = pt[3] * 8 ;
		size = w * h >> 1 ;
		if( size <= 0x80 ){
			/* in cells of 8: 4 textures of 64 */
			slot = char_cache_get( cd->cache, 0x100, sp[3] ) ;
			tex = ( Uint8 )( slot >> 6 ) + cd->tex_no ;
			if( slot >= 0 ){
				char_unpack( ( Sint8 * )pt + 4, char_buff, char_buff + size ) ;
				syCacheOCWB( char_buff, size ) ;
				char_tex_load( tex, char_buff, ( slot & 63 ) << 7, size ) ;
			}
			if( w >= h ){
				cnt = w / h ;
				s = h ;
				dx = 1.0f ;
				dy = 0.0f ;
			}
			else {
				cnt = h / w ;
				s = w ;
				dx = 0.0f ;
				dy = 1.0f ;
			}
			ms = -s ;
			if( sp[2] & 0x8000 ){
				px = pt[0] * 8 + x - s ;
				dx *= ms ;
			}
			else {
				px = x ;
				dx *= s ;
			}
			if( sp[2] & 0x4000 ){
				py = pt[1] * 8 + y - s ;
				dy *= ms ;
			}
			else {
				py = y ;
				dy *= s ;
			}
			for( i = 0 ; i < cnt ; i ++ ){
				pos[0].x = px ;
				px += dx ;
				pos[0].y = py ;
				py += dy ;
				vt[0].u = char_cell_tbl[( slot >> 2 ) & 15].u * 32.0f + char_cell_tbl[slot & 3].u * 16.0f + char_cell_tbl[i].u * s ;
				vt[0].v = char_cell_tbl[( slot >> 2 ) & 15].v * 32.0f + char_cell_tbl[slot & 3].v * 16.0f + char_cell_tbl[i].v * s ;
				char_vtx_set( pos, vt, sp[2], s, z ) ;
				char_vtx_put( vt, tex, ( sp[2] >> 4 ) + col ) ;
			}
		}
		else if( size <= 0x200 ){
			/* in cells of 16: 12 textures of 16 */
			slot = char_cache_get( cd->cache + 0x100, 0xc0, sp[3] ) ;
			tex = ( Uint8 )( slot >> 4 ) + cd->tex_no + 4 ;
			if( slot >= 0 ){
				char_unpack( ( Sint8 * )pt + 4, char_buff, char_buff + size ) ;
				syCacheOCWB( char_buff, size ) ;
				char_tex_load( tex, char_buff, ( slot & 15 ) << 9, size ) ;
			}
			if( w >= h ){
				cnt = w / h ;
				s = h ;
				dx = 1.0f ;
				dy = 0.0f ;
			}
			else {
				cnt = h / w ;
				s = w ;
				dx = 0.0f ;
				dy = 1.0f ;
			}
			ms = -s ;
			if( sp[2] & 0x8000 ){
				px = pt[0] * 8 + x - s ;
				dx *= ms ;
			}
			else {
				px = x ;
				dx *= s ;
			}
			if( sp[2] & 0x4000 ){
				py = pt[1] * 8 + y - s ;
				dy *= ms ;
			}
			else {
				py = y ;
				dy *= s ;
			}
			for( i = 0 ; i < cnt ; i ++ ){
				pos[0].x = px ;
				px += dx ;
				pos[0].y = py ;
				py += dy ;
				vt[0].u = char_cell_tbl[slot & 15].u * 32.0f + char_cell_tbl[i].u * s ;
				vt[0].v = char_cell_tbl[slot & 15].v * 32.0f + char_cell_tbl[i].v * s ;
				char_vtx_set( pos, vt, sp[2], s, z ) ;
				char_vtx_put( vt, tex, ( sp[2] >> 4 ) + col ) ;
			}
		}
		else {
			/* in cells of 32: 32 textures of 4 */
			slot = char_cache_get( cd->cache + 0x1c0, 0x80, sp[3] ) ;
			tex = ( Uint8 )( slot >> 2 ) + cd->tex_no + 16 ;
			if( slot >= 0 ){
				char_unpack( ( Sint8 * )pt + 4, char_buff, char_buff + size ) ;
				syCacheOCWB( char_buff, size ) ;
				char_tex_load( tex, char_buff, ( slot & 3 ) << 11, size ) ;
			}
			if( w >= h ){
				cnt = w / h ;
				s = h ;
				dx = 1.0f ;
				dy = 0.0f ;
			}
			else {
				cnt = h / w ;
				s = w ;
				dx = 0.0f ;
				dy = 1.0f ;
			}
			ms = -s ;
			if( sp[2] & 0x8000 ){
				px = pt[0] * 8 + x - s ;
				dx *= ms ;
			}
			else {
				px = x ;
				dx *= s ;
			}
			if( sp[2] & 0x4000 ){
				py = pt[1] * 8 + y - s ;
				dy *= ms ;
			}
			else {
				py = y ;
				dy *= s ;
			}
			for( i = 0 ; i < cnt ; i ++ ){
				pos[0].x = px ;
				px += dx ;
				pos[0].y = py ;
				py += dy ;
				vt[0].u = char_cell_tbl[slot & 3].u * 64.0f + char_cell_tbl[i].u * s ;
				vt[0].v = char_cell_tbl[slot & 3].v * 64.0f + char_cell_tbl[i].v * s ;
				char_vtx_set( pos, vt, sp[2], s, z ) ;
				char_vtx_put( vt, tex, ( sp[2] >> 4 ) + col ) ;
			}
		}
		sp += 4 ;
	} while( -- n ) ;
	if( zi >= 0 ) char_z_tbl[zi] = z ;
}

/****************************************************************/
/*			A part's texels unpacked: a flag byte for each		*/
/*			eight, a set flag a run copied from before			*/
/****************************************************************/
static void char_unpack( Sint8 *src, Uint8 *dst, Uint8 *end )
{
	Uint8 *p ;
	int flag, bit ;
	Uint32 n ;
	int i ;

	bit = 0 ;
	do {
		if( !bit ){
			flag = *src ++ ;
			bit = 0x80 ;
		}
		if( flag & bit ){
			n = ( Uint8 )*src ++ ;
			i = n & 15 ;
			p = dst - ( n >> 4 ) - 1 ;
			*dst ++ = *p ++ ;
			do {
				*dst ++ = *p ++ ;
			} while( i -- ) ;
		}
		else *dst ++ = *src ++ ;
		bit >>= 1 ;
	} while( dst < end ) ;
}

/****************************************************************/
/*			A square's corners from its first, on the screen,	*/
/*			with its texture flipped by attr					*/
/****************************************************************/
static void char_vtx_set( VEC3 *pos, NLVERTEX03 *vt, int attr, Float size, Float z )
{
	pos[2].x = pos[0].x ;
	pos[1].x = pos[0].x + size ;
	pos[3].x = pos[0].x + size ;
	pos[1].y = pos[0].y ;
	pos[2].y = pos[0].y + size ;
	pos[3].y = pos[0].y + size ;
	nlCalcPoint( &pos[0], &vt[0] ) ;
	nlCalcPoint( &pos[1], &vt[1] ) ;
	nlCalcPoint( &pos[2], &vt[2] ) ;
	nlCalcPoint( &pos[3], &vt[3] ) ;
	vt[0].x = ( int )vt[0].x + 0.48f ;
	vt[0].y = ( int )vt[0].y + 0.48f ;
	vt[1].x = ( int )vt[1].x + 0.48f ;
	vt[1].y = ( int )vt[1].y + 0.48f ;
	vt[2].x = ( int )vt[2].x + 0.48f ;
	vt[2].y = ( int )vt[2].y + 0.48f ;
	vt[3].x = ( int )vt[3].x + 0.48f ;
	vt[3].y = ( int )vt[3].y + 0.48f ;
	vt[0].z += z ;
	vt[1].z += z ;
	vt[2].z += z ;
	vt[3].z += z ;
	size *= 0.0078125f ;
	switch( attr & 0xc000 ){
	case 0:
		vt[2].u = vt[0].u ;
		vt[1].u = vt[0].u + size ;
		vt[3].u = vt[0].u + size ;
		vt[1].v = vt[0].v ;
		vt[2].v = vt[0].v + size ;
		vt[3].v = vt[0].v + size ;
		break ;
	case 0x8000:
		vt[1].u = vt[0].u ;
		vt[3].u = vt[0].u ;
		vt[2].u = vt[0].u + size ;
		vt[0].u = vt[0].u + size ;
		vt[1].v = vt[0].v ;
		vt[2].v = vt[0].v + size ;
		vt[3].v = vt[0].v + size ;
		break ;
	case 0x4000:
		vt[2].u = vt[0].u ;
		vt[1].u = vt[0].u + size ;
		vt[3].u = vt[0].u + size ;
		vt[2].v = vt[0].v ;
		vt[3].v = vt[0].v ;
		vt[1].v = vt[0].v + size ;
		vt[0].v = vt[0].v + size ;
		break ;
	case 0xc000:
		vt[1].u = vt[0].u ;
		vt[3].u = vt[0].u ;
		vt[2].u = vt[0].u + size ;
		vt[0].u = vt[0].u + size ;
		vt[2].v = vt[0].v ;
		vt[3].v = vt[0].v ;
		vt[1].v = vt[0].v + size ;
		vt[0].v = vt[0].v + size ;
		break ;
	}
}

/****************************************************************/
/*			A square drawn, from strip texture tex				*/
/****************************************************************/
static void char_vtx_put( NLVERTEX03 *vt, int tex, int col )
{
	nlDispStripSetPalette( col & 63 ) ;
	nlDispStripTexTrnsl( 4, vt, tex ) ;
}

/****************************************************************/
/*			The cell of max that holds part no: its number		*/
/*			with the top bit set, or a free one's, to be filled	*/
/****************************************************************/
static int char_cache_get( CHAR_CACHE *c, int max, int no )
{
	CHAR_CACHE *p ;
	int i, free, n ;

	free = -1 ;
	p = c + 1 ;
	no ++ ;
	i = max - 1 ;
	do {
		n = p->s.no ;
		if( n == no ){
			p->s.timer = 24 ;
			return ( max - i ) | 0x80000000 ;
		}
		if( !n && free < 0 ) free = i ;
		p ++ ;
	} while( -- i ) ;
	if( free >= 0 ){
		free = max - free ;
		c[free].s.no = no ;
		c[free].s.timer = 24 ;
		return free ;
	}
	return 0x80000000 ;
}

/* does nothing */
void char_dummy( void )
{
}
