/* Shin Gouki (character 45): his own work. */
#ifndef PL45_DEF_H
#define PL45_DEF_H

#include "pl_work.h"

/* the character's own work, in tlocal */
typedef struct {
	Uint8	ashura_flag ;	/* 3c4: set as the Ashura Senkuu starts */
	Uint8	ko_mute_flag ;	/* 3c5: while set, its opponent's KO makes no sound */
} PL45_LOCAL ;
#define	PL45_LW( w )	( ( PL45_LOCAL * )&( w )->tlocal[0] )

#endif
