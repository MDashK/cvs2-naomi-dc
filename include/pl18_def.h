/* Terry's own work (character 18). */
#ifndef PL18_DEF_H
#define PL18_DEF_H

#include "pl_work.h"

/* the character's own work, in tlocal */
typedef struct {
	Uint8	geyser_cnt ;	/* 3c4: the Power Geyser's blasts made */
	Uint8	wolf_cnt ;	/* 3c5: the Buster Wolf's blasts made */
} PL18_LOCAL ;
#define	PL18_LW( w )	( ( PL18_LOCAL * )&( w )->tlocal[0] )

#endif
