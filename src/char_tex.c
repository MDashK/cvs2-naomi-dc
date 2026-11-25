/* A part's texels copied into a common texture of the library, when it is in video memory and
   may be written. */
#include "types.h"
#include "pl_work.h"

/* the library's common textures (nlcmntex): each one's place, and each place's surface */
typedef struct NLTEXLOAD {
	Sint32	loaded ;
	Sint32	slot ;
} NLTEXLOAD ;

typedef struct NLTEXPARAM {
	Uint32	type ;		/* 000: the surface's type */
	Uint32	unk_04[5] ;
	Uint32	flags ;		/* 018: the surface's flags */
	Uint32	*surface ;	/* 01c: its texels in video memory */
	Sint32	unk_20[2] ;
	Sint32	status ;	/* 028: 0 when its surface was made */
	Uint32	unk_2c[4] ;
} NLTEXPARAM ;

extern NLTEXLOAD *nl_texture_loadflag ;
extern NLTEXPARAM *nl_texture_param ;
extern Sint32 kmyCopyToTextureRom( Uint32 *dst, void *src, Sint32 size, Sint32 mode ) ;

/****************************************************************/
/*			size bytes of src into common texture no at ofs;	*/
/*			1 when it is done									*/
/****************************************************************/
Sint32 char_tex_load( Sint32 no, void *src, Sint32 ofs, Sint32 size )
{
	NLTEXPARAM *param ;
	Uint32 flags ;

	if( nl_texture_loadflag[no].loaded ){
		param = &nl_texture_param[nl_texture_loadflag[no].slot] ;
		if( param->status == 0 ){
			if( param->type != 3 ){
				flags = param->flags ;
				if( ( flags & 0x4000000 ) || !( flags & 0x80000000 ) || ( flags & 0x40000000 ) || ( flags & 0x8000 ) ){
					kmyCopyToTextureRom( param->surface + ( ofs >> 2 ), src, size, 0 ) ;
					return 1 ;
				}
			}
		}
	}
	return 0 ;
}
