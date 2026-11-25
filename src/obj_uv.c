/* A cursor over the vertices of a model (obj_uv_begin and its next, get and put), the texture
   scroll of a work's model done with it and undone after the draw, and the count of a model's
   vertices and materials. */
#include "work.h"
#include "pl_work.h"

/* a material of a model: a polygon header, then its vertices */
typedef struct OBJ_MAT {
	Uint32	ctrl;		/* 00: 0 after the last */
	Uint32	isp;		/* 04 */
	Uint32	tsp;		/* 08 */
	Uint32	tcw;		/* 0c */
	Sint32	unk_10[15];
	Sint32	size;		/* 4c: of the vertices after the header */
	Uint8	data[4];	/* 50 */
} OBJ_MAT;

#define OBJ_MAT_NEXT( m )	( ( OBJ_MAT * )( ( m )->data + ( m )->size ) )

static void obj_uv_begin( Sint32 *obj ) ;
static int obj_uv_next( void ) ;
static void obj_uv_get( Float *x, Float *y ) ;
static void obj_uv_put( Float *x, Float *y ) ;
static void obj_uv_clear( void ) ;

/* the cursor, over the model's words: counts and flags, then a vertex's words; its u and v
   (words 6 and 7) are floats */
static Sint32 *uv_src ;		/* the vertex it stands on */
static Sint32 *uv_src_top ;	/* and the next one */
static Sint32 uv_in ;		/* inside a strip */
static Sint32 uv_cnt ;		/* the vertex of it */
static Sint32 uv_num ;		/* how many it has */

/****************************************************************/
/*			The texture of a work's model scrolled by scroll_u	*/
/*			and scroll_v, its coordinates kept in uv_keep		*/
/****************************************************************/
void obj_uv_scroll( PLAYER_WORK *w )
{
	Float u, v ;
	Float *p ;

	uv_keep_num = 0 ;
	p = uv_keep ;
	obj_uv_begin( w->obj ) ;
	obj_uv_clear() ;
	while( obj_uv_next() == 0 ){
		obj_uv_get( &u, &v ) ;
		*p ++ = u ;
		*p ++ = v ;
		u += w->scroll_u ;
		v -= w->scroll_v ;
		obj_uv_put( &u, &v ) ;
		uv_keep_num += 2 ;
	}
}

/****************************************************************/
/*			Its coordinates put back from uv_keep				*/
/****************************************************************/
void obj_uv_back( PLAYER_WORK *w )
{
	Float u, v ;
	Float *p ;

	uv_keep_num = 0 ;
	p = uv_keep ;
	obj_uv_begin( w->obj ) ;
	while( obj_uv_next() == 0 ){
		u = *p ++ ;
		v = *p ++ ;
		obj_uv_put( &u, &v ) ;
		uv_keep_num += 2 ;
	}
}

/****************************************************************/
/*			The cursor at the model's first material			*/
/****************************************************************/
static void obj_uv_begin( Sint32 *obj )
{
	uv_src = obj ;
	uv_src += 6 ;
	uv_src_top = uv_src ;
	uv_in = 0 ;
}

/****************************************************************/
/*			Steps to the next vertex; -1 at the end of the		*/
/*			model												*/
/****************************************************************/
static int obj_uv_next( void )
{
	uv_src = uv_src_top ;
	for(;;){
		if( uv_in == 0 ){
			if( !uv_src[0] ) return -1 ;
			if( uv_src[0] < 0 ) uv_src += 20 ;
			if( *uv_src ++ & 0x10 ){
				uv_num = uv_src[0] ;
				uv_src ++ ;
			} else {
				uv_num = uv_src[0] * 3 ;
				uv_src ++ ;
			}
			uv_in = 1 ;
			uv_cnt = 0 ;
		}
		if( uv_src[0] & 1 ){
			uv_src_top = uv_src ;
			uv_src_top += 8 ;
			uv_cnt ++ ;
			if( uv_cnt >= uv_num ) uv_in = 0 ;
			return 0 ;
		} else {
			uv_src += 2 ;
			uv_src_top = uv_src ;
			uv_cnt ++ ;
			if( uv_cnt >= uv_num ) uv_in = 0 ;
		}
	}
}

/****************************************************************/
/*			The vertex's texture coordinates					*/
/****************************************************************/
static void obj_uv_get( Float *x, Float *y )
{
	*x = *( Float * )( uv_src + 6 ) ;
	*y = *( Float * )( uv_src + 7 ) ;
}

/****************************************************************/
/*			The vertex's texture coordinates set				*/
/****************************************************************/
static void obj_uv_put( Float *x, Float *y )
{
	*( Float * )( uv_src + 6 ) = *x ;
	*( Float * )( uv_src + 7 ) = *y ;
	uv_src[7] |= 1 ;	/* the low bit of v marks it set */
}

/****************************************************************/
/*			Two flags cleared in each material's tsp from the	*/
/*			cursor on											*/
/****************************************************************/
static void obj_uv_clear( void )
{
	OBJ_MAT *mat, *next ;

	next = ( OBJ_MAT * )uv_src ;
	for( ;; ){
		mat = next ;
		mat->tsp &= 0xfffe7fff ;
		next = OBJ_MAT_NEXT( mat ) ;
		if( !next->ctrl ) break ;
	}
}

/****************************************************************/
/*			The number of vertices of a model					*/
/****************************************************************/
void obj_vtx_count( Sint32 *obj, Sint32 *num )
{
	*num = 0 ;
	obj_uv_begin( obj ) ;
	while( obj_uv_next() == 0 ) ( *num ) ++ ;
}

/****************************************************************/
/*			The number of materials of a model					*/
/****************************************************************/
void obj_mat_count( Sint32 *obj, Sint32 *num )
{
	OBJ_MAT *mat, *next ;
	Uint32 ctrl ;

	mat = ( OBJ_MAT * )( obj + 6 ) ;
	if( mat->ctrl ){
		*num = 0 ;
		next = mat ;
		for( ;; ){
			mat = next ;
			next = ( OBJ_MAT * )mat->data ;
			( *num ) ++ ;
			next = ( OBJ_MAT * )( ( Uint32 )next + mat->size ) ;
			ctrl = next->ctrl ;
			if( !ctrl ) break ;
		}
	}
}

/*==============================================================*/
/*	End of File.												*/
/*==============================================================*/
/* "obj_uv.c" End of File	*/
