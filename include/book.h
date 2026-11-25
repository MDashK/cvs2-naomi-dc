/* The book-keeping kept in the backup memory (system.c). */
#ifndef BOOK_H
#define BOOK_H

#include "types.h"

#define BOOK_ID	0x42445630	/* "0VDB": the book-keeping's, and the settings' in the EEPROM */
typedef struct BOOK_WORK {
	Sint32	id;		/* 000: BOOK_ID */
	Sint32	coin_all;	/* 004: the coins put in */
	Sint32	service_all;	/* 008: the service credits */
	Sint32	play_all;	/* 00c: the games played */
	Sint32	coin;		/* 010: the coins since the last clear */
	Sint32	service;	/* 014: the service credits since then */
	Sint32	play;		/* 018: the games played since then */
	Sint32	play_time;	/* 01c: the minutes the game has run since then */
} BOOK_WORK;

#endif
