/* Evil Ryu's own work (character 15). */
#ifndef PL15_DEF_H
#define PL15_DEF_H

#include "pl_work.h"

/* the character's own work, in tlocal */
typedef struct {
	Uint8	ashura_flag ;	/* 3c4: set as the Ashura Senkuu starts; never read (as Shin Gouki's) */
	Uint8	unk_3c5[0x3c8 - 0x3c5] ;
} PL15_LOCAL ;
#define	PL15_LW( w )	( ( PL15_LOCAL * )( w )->tlocal )

#endif
