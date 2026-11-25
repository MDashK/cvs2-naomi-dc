/* libsnd's declarations: the sound driver calls, what they share and the G2 bus calls they use. */
#ifndef NLSND_H
#define NLSND_H

#include "types.h"

/* the head of a sound pack, as its first words are in memory */
typedef struct SNDPACKHD {
	char	magic[4];	/* "DTPK" */
	Sint32	id;
	Sint32	size;
} SNDPACKHD;

/* the sound CPU's program: its length, its version and the places it names in the memory */
typedef struct SNDDRIVER {
	Uint32	unk_00[21];
	Uint32	size;		/* 054 */
	Uint32	unk_58[10];
	Uint32	free_ofs;	/* 080: where its word for the first free byte is, less 0x10 */
	Uint32	base_ofs;	/* 084: where the packs start */
	Uint32	unk_88[15];
	Uint32	version;	/* 0C4 */
} SNDDRIVER;

/* the head of a stream: its format, its channels and what is played on each of them */
typedef struct SNDSTREAMHD {
	char	magic[4];	/* "SPSD" */
	Uint8	unk_04[3];
	Uint8	blocks;		/* 07: how big its buffers are, in 16 bytes */
	Uint8	format;		/* 08: 0 is 16 bits, 1 is 8 bits and 2 or 3 is 4 bits */
	char	chs;		/* 09: 0 is 1 channel, 1 is 2 and 2 is 4 */
	Uint8	unk_0a[2];
	Sint32	size;		/* 0C */
	Uint8	unk_10[6];
	Uint16	loop;		/* 16 */
	Uint8	unk_18[6];
	Uint8	unk_1e;
	Uint8	unk_1f;
	Uint16	unk_20;
	Uint16	octfns;		/* 22 */
	Uint8	unk_24[6];
	Uint16	freq;		/* 2A */
	Uint8	unk_2c[4];
	struct {
		Uint8	gain;
		Uint8	vol;
		Uint8	pan;
		Uint8	fx;	/* the level above the channel */
	} ch[4];		/* 30 */
} SNDSTREAMHD;

/* a handle of a copy into the sound memory by the G2 bus's DMA */
typedef struct SNDG2HANDLE {
	Sint32	state;		/* SND_G2_OPEN, SND_G2_BUSY and SND_G2_QUEUED */
	Uint32	src;
	Uint32	dst;
	Uint32	size;
} SNDG2HANDLE;

/* the G2 bus calls of the system library */
typedef struct SYS_G2_DMA_HANDLE *SYG2DMA;
typedef void ( *SYG2CALLBACK )( void *arg );

extern Sint32 syG2Read( void *g2_adr, void *buf, Sint32 width, Sint32 num, Sint32 src_mode, Sint32 dst_mode );
extern Sint32 syG2Write( const void *buf, void *g2_adr, Sint32 width, Sint32 num, Sint32 src_mode, Sint32 dst_mode );
extern Sint32 syG2DmaOpen( SYG2DMA *handle, Sint32 type );
extern Sint32 syG2DmaClose( SYG2DMA handle );
extern Sint32 syG2DmaSetPrm( SYG2DMA handle, void *g2_adr, void *bus_adr, Sint32 size, Sint32 dir,
	Sint32 transfer_ctl, Sint32 suspend_mode, SYG2CALLBACK callback, void *arg );
extern Sint32 syG2DmaTrigger( SYG2DMA handle, Sint32 mode );
extern Sint32 syG2DmaStop( SYG2DMA handle );
extern Sint32 syG2DmaIsBusy( SYG2DMA handle, Sint32 *busy );
extern void syG2DmaEndIntrruptHandler( SYG2DMA handle );

extern char *nlsndg_libsnd_build;

extern Sint32 nlsndG2Write( Sint32 data, void *adr );
extern Sint32 nlsndG2Read( void *adr );
extern Sint32 nlsnd_PL_WaitRequest( void );
extern Sint32 nlsnd_PL_WaitAica1( void );
extern Sint32 nlsnd_PL_WaitBlockMove( void );
extern Sint32 nlsnd_PL_WaitAica2andGo( void );
extern Sint32 nlsndBlockMove( Uint32 dst, Uint32 src, Uint32 size );
extern Sint32 nlsndBlockMoveStatus( void );
extern Sint32 nlsndCheckPackLoadError( SNDPACKHD *pack, Sint32 port, Sint32 lock );
extern Sint32 nlsndCheckPackReloadError( SNDPACKHD *pack, Sint32 port );
extern Uint32 nlsndPackLoadInit( Sint32 port, Sint32 id, Sint32 size, Sint32 *after );
extern Sint32 nlsndCheckPackFreeError( Sint32 port );
extern Uint32 nlsndPackFreeInit( Sint32 port, Sint32 size, Sint32 *after );
extern Sint32 nlsndInit( SNDDRIVER *driver, Sint32 mode );
extern Sint32 nlsndFinish( void );
extern Sint32 nlsndPackLoad( SNDPACKHD *pack, Sint32 port );
extern Sint32 nlsndPackLoadLock( SNDPACKHD *pack, Sint32 port, Sint32 lock );
extern Sint32 nlsndPackReload( SNDPACKHD *pack, Sint32 port );
extern Sint32 nlsndPackLoadBG( SNDPACKHD *pack, Sint32 port, Sint32 chunk );
extern Sint32 nlsndPackLoadLockBG( SNDPACKHD *pack, Sint32 port, Sint32 chunk, Sint32 lock );
extern Sint32 nlsndPackReloadBG( SNDPACKHD *pack, Sint32 port, Sint32 chunk );
extern Sint32 nlsndPackLoad_Open( SNDPACKHD *pack, Sint32 port, Sint32 chunk );
extern Sint32 nlsndPackLoadLock_Open( SNDPACKHD *pack, Sint32 port, Sint32 chunk, Sint32 lock );
extern Sint32 nlsndPackReload_Open( SNDPACKHD *pack, Sint32 port, Sint32 chunk );
extern Sint32 nlsndPackLoad_Write( void *data );
extern Uint32 nlsndPackLoad_GetAddr( void );
extern Sint32 nlsndPackLoad_GetRemain( void );
extern Sint32 nlsndPackLoad_Close( void );
extern Sint32 nlsndPackLoad_SetChunk( Sint32 chunk );
extern Sint32 nlsndPackLoadStatus( void );
extern Sint32 nlsndPackLoadCancel( void );
extern Sint32 nlsndPackFree( Sint32 port );
extern Sint32 nlsndPackFreeBG( Sint32 port );
extern void *nlsndGetEmptyPackAddr( void );
extern Sint32 nlsndSystemControl( Uint16 pack, Uint32 command, Sint32 param );
extern Sint32 nlsndControlChange( Uint32 pack, Uint32 midich, Uint32 command, Sint32 param );
extern Sint32 nlsndIcsControl( Uint32 pack, Uint32 command, Sint32 param );
extern Sint32 nlsndFxControl( Uint32 pack, Uint32 command, Sint32 param );
extern Sint32 nlsndGdControl( Uint32 command, Sint32 param );
extern Sint32 nlsndSeqRequest( Uint32 request );
extern Sint32 nlsndGetPackInfo( Uint32 port, Uint32 command );
extern Sint32 nlsndGetMidiChInfo( Uint32 port, Sint32 midich, Uint32 command );
extern Sint32 nlsndDriverSeqStatus( void );
extern Sint32 nlsndDriverSongStatus( Uint32 pack );
extern Sint32 nlsndDriverMidiReqNum( void );
extern Sint32 nlsndDriverStatus( void );
extern Sint32 nlsndRemainMem( void );
extern char *nlsndVersion( void );
extern Sint32 nlsndStreamInit( Sint16 mono, Sint16 stereo, Sint16 mode );
extern SNDSTREAMHD *nlsndStreamGetHdInfo( SNDSTREAMHD *hd, Sint32 *size );
extern void nlsndStreamSetHdInfo( Sint16 stream, SNDSTREAMHD *hd );
extern Uint32 nlsndStreamGetBufInfo( Sint16 stream, Sint16 side, Sint32 *size );
extern Uint32 nlsndStreamGetFreq( Sint16 stream );
extern Sint32 nlsndStreamGetBitSize( Sint16 stream );
extern Sint32 nlsndStreamGetPlayPos( Sint16 stream );
extern Sint16 nlsndStreamOpen( Sint16 type );
extern void nlsndStreamClose( Sint16 stream );
extern void nlsndStreamStart( Sint16 stream );
extern void nlsndStreamStop( Sint16 stream );
extern Sint32 nlsndStreamIsPlaying( Sint16 stream );
extern void nlsndStreamPause( Sint16 stream );
extern void nlsndStreamContinue( Sint16 stream );
extern void nlsndStreamGenerateHdInfo( SNDSTREAMHD *hd );
extern void nlsndStreamSetHdOctFns( SNDSTREAMHD *hd, Sint16 oct, Uint16 fns );
extern void nlsndStreamSetHdChs( SNDSTREAMHD *hd, Sint16 chs );
extern void nlsndStreamSetHdVol( Uint8 *hd, Sint16 ch, Sint32 vol );
extern void nlsndStreamSetHdPan( Uint8 *hd, Sint16 ch, Sint32 pan );
extern void nlsndStreamSetHdBitSize( Uint8 *hd, Sint16 bits );
extern void nlsndStreamSetHdFx( SNDSTREAMHD *hd, Sint16 fxch, Sint16 fxlv );
extern void nlsndStreamSetHdGain( SNDSTREAMHD *hd, Sint32 gain );
extern Sint32 nlsndStreamGetParam( SNDSTREAMHD *hd, Sint32 param, Sint16 ch );
extern void nlsndStreamChgVol( Sint16 stream, Sint16 ch, Sint16 vol );
extern void nlsndStreamChgVolBias( Sint16 stream, Sint16 bias );
extern void nlsndStreamChgPan( Sint16 stream, Sint16 ch, Sint16 pan );
extern void nlsndStreamTranspose( Sint16 stream, Sint16 oct );
extern void nlsndStreamDetune( Sint16 stream, Sint16 fns );
extern void nlsndStreamChgFx( Sint16 stream, Sint16 fxch, Sint16 fxlv );
extern void nlsndStreamChgFilter( Sint16 stream, Sint16 cutoff, Sint16 q );
extern Sint32 nlsndG2DmaInit( void );
extern Sint32 nlsndG2DmaFinish( void );
extern Sint32 nlsndSetG2TransMode( Sint32 mode );
extern Sint32 nlsndGetG2TransMode( void );
extern SNDG2HANDLE *nlsndG2DmaHandleOpen( void );
extern Sint32 nlsndG2DmaHandleClose( SNDG2HANDLE *handle );
extern Sint32 nlsndG2DmaRequest( SNDG2HANDLE *handle, Uint32 src, Uint32 dst, Uint32 size );
extern Sint32 nlsndG2DmaStop( SNDG2HANDLE *handle );
extern Sint32 nlsndG2DmaGetStatus( SNDG2HANDLE *handle );
extern Sint32 nlsndG2DmaTrigger( SNDG2HANDLE *handle );
extern void nlsndG2DmaTrgNext( void );
extern void nlsndG2DmaEndInterrupt( void *arg );

#endif
