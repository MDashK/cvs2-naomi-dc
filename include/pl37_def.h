/* Kyosuke's own work (character 37), on the Dreamcast. */
#ifndef PL37_DEF_H
#define PL37_DEF_H

#include "pl_work.h"

/* the character's own work, in tlocal */
typedef struct {
	Uint8	upper_flag ;	/* 3c4: set while his Cross Cutter's upper cutter is out */
} PL37_LOCAL ;
#define	PL37_LW( w )	( ( PL37_LOCAL * )( w )->tlocal )

#endif
