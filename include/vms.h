/* The memory cards (vms.c): what is known of the card in each of the eight places one can be, the
   card tasks' work, and the game's files on a card. */
#ifndef VMS_H
#define VMS_H

#include "types.h"

#define VMS_PORT_MAX	8
#define VMS_FILE_MAX	28

/* the game's files: the system file, the network file, ten replays (saved as 2 to 11, their
   headers read as 12 to 21), the system file read or saved four other ways, the upload file and
   the download file */
#define VMS_FILE_SYS	0
#define VMS_FILE_NET	1
#define VMS_FILE_RD	2
#define VMS_FILE_RD_HEAD	12
#define VMS_FILE_UPL	26
#define VMS_FILE_DNL	27

/* a card's place; its files are 1 where a file is not on the card, 2 where it is, 0 not looked at */
typedef struct VMS_SLOT {
	Sint32	port;		/* 000: which place the card is in */
	Sint32	func;		/* 004: the backup library's last call that came back for it; 18 none yet */
	Sint32	result;		/* 008: how it came out; 0xffff0000 for nothing yet */
	Sint32	disk_blocks;	/* 00c: the blocks the card is mounted for, 122 by default */
	Sint32	param;		/* 010: the callback's last parameter */
	Sint32	free_blocks;	/* 014: the card's free blocks */
	Sint8	file[VMS_FILE_MAX];	/* 018: each of the game's files */
	Uint16	year;		/* 034: the system file's date */
	Uint8	month, day, hour, minute, second, week;
} VMS_SLOT;

typedef struct VMS_DATE {
	Uint16	year;
	Uint8	month, day, hour, minute, second, dayofweek;
} VMS_DATE;

extern int vms_date_get( int port, VMS_DATE *date ) ;
extern void vms_init( void ) ;
extern void vms_exit( void ) ;
extern void vms_main( int flag ) ;
extern int vms_card_ck( int port ) ;

#endif
