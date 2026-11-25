/* CRI's ADX calls that the Dreamcast game uses: the music stream's player (ADXT) and the file
   reader (ADXF) that loads the game's files from the disc, as the library's headers declare them. */
#ifndef ADX_H
#define ADX_H

#include "types.h"

typedef struct _adx_talk *ADXT ;	/* a player */
typedef struct _adx_fs *ADXF ;	/* an open file */

extern void ADXT_Init( void ) ;
extern void ADXT_Finish( void ) ;
extern void ADXT_ExecServer( void ) ;	/* each vertical blank */
extern ADXT ADXT_Create( Sint32 maxch, void *work, Sint32 worksize ) ;
extern void ADXT_StartFname( ADXT adxt, char *fname ) ;
extern void ADXT_Stop( ADXT adxt ) ;
extern void ADXT_Pause( ADXT adxt, Sint32 sw ) ;
extern void ADXT_SetOutVol( ADXT adxt, Sint32 vol ) ;	/* in tenths of a decibel, 0 the loudest */
extern Sint32 ADXT_GetErrCode( ADXT adxt ) ;
extern void ADXT_SetAutoRcvr( ADXT adxt, Sint32 rmode ) ;


/* what a file read is doing (ADXF_GetStat) */
#define ADXF_STAT_READEND	3
#define ADXF_STAT_ERROR	4

extern void ADXF_Finish( void ) ;
extern ADXF ADXF_Open( char *fname, void *atr ) ;
extern void ADXF_Close( ADXF adxf ) ;
extern Sint32 ADXF_GetFsizeSct( ADXF adxf ) ;	/* the file's size in sectors */
extern Sint32 ADXF_ReadNw32( ADXF adxf, Sint32 nsct, void *buf ) ;	/* asks for the sectors, to a buffer on a 32-byte boundary */
extern void ADXF_Stop( ADXF adxf ) ;
extern Sint32 ADXF_GetStat( ADXF adxf ) ;

#endif
