/* Yuri (character 28): her own work. */
#ifndef PL28_DEF_H
#define PL28_DEF_H

#include "pl_work.h"

/* the character's own work, in tlocal */
typedef struct {
	Uint8	rush_timer ;	/* 3c4: the frames left of move 3's rush */
	Uint8	follow_flag ;	/* 3c5: set when move 4's follow-up is asked for */
} PL28_LOCAL ;
#define	PL28_LW( w )	( ( PL28_LOCAL * )( w )->tlocal )

#endif
