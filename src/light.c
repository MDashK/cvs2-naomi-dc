/* The light of the 3D scenes: by number, its colour, the ambient colour and its direction, the
   direction in the world or in the camera's view. */
#include "scr.h"

/****************************************************************/
/*			Light no: 0, 2 and 5 with the light off, 3 and 4	*/
/*			with its direction in the camera's view				*/
/****************************************************************/
void light_set( int no )
{
	switch( no ){
	case 0 :
	case 2 :
	case 5 :
		nlLightSwitch( 0, 0 ) ;
		nlLightGlobalAmbient( &light_amb_tbl[no] ) ;
		nlLightDiffuse( 0, &light_dif_tbl[no] ) ;
		nlLightType( 0, 2 ) ;
		nlObjPutSetLightDirectionV( &light_dir_tbl[no] ) ;
		return ;
	case 3 :
	case 4 :
		nlLightSwitch( 0, 1 ) ;
		nlLightGlobalAmbient( &light_amb_tbl[no] ) ;
		nlLightDiffuse( 0, &light_dif_tbl[no] ) ;
		nlLightType( 0, 2 ) ;
		nlLightDir( 0, light_dir_tbl[no].x, light_dir_tbl[no].y, light_dir_tbl[no].z ) ;
		nlMatrixMode( 2 ) ;
		nlLightViewTrans() ;
		nlMatrixMode( 1 ) ;
		break ;
	case 1 :
		nlLightSwitch( 0, 1 ) ;
		nlLightGlobalAmbient( &light_amb_tbl[no] ) ;
		nlLightDiffuse( 0, &light_dif_tbl[no] ) ;
		nlLightType( 0, 2 ) ;
		nlObjPutSetLightDirectionV( &light_dir_tbl[no] ) ;
		break ;
	}
}

/*==============================================================*/
/*	End of File.												*/
/*==============================================================*/
/* "light.c" End of File	*/
