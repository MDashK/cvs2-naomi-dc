/* Ryo's own work (character 19). */
#ifndef PL19_DEF_H
#define PL19_DEF_H

#include "pl_work.h"

/* the character's own work, in tlocal */
typedef struct {
	Sint16	unk_3c4 ;	/* 3c4: cleared by the Haoh Shoukou Ken */
	Sint16	unk_3c6 ;	/* 3c6: the same */
} PL19_LOCAL ;
#define	PL19_LW( w )	( ( PL19_LOCAL * )&( w )->tlocal[0] )

#endif
