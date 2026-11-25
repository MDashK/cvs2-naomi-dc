/* Akuma's own work (character 13). */
#ifndef PL13_DEF_H
#define PL13_DEF_H

#include "pl_work.h"

/* the character's own work, in tlocal */
typedef struct {
	Uint8	ashura_flag ;	/* 3c4: set as the Ashura Senkuu starts; never read (as Shin Gouki's) */
	Uint8	unk_3c5[0x3c8 - 0x3c5] ;
} PL13_LOCAL ;
#define	PL13_LW( w )	( ( PL13_LOCAL * )( w )->tlocal )

#endif
