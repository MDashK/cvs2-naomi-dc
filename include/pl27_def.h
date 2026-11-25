/* Benimaru (character 27): his own work. */
#ifndef PL27_DEF_H
#define PL27_DEF_H

#include "pl_work.h"

/* the character's own work, in tlocal */
typedef struct {
	Uint8	follow_flag ;	/* 3c4: set when move 2's follow-up is asked for */
	Uint8	follow_level ;	/* 3c5: the follow-up's strength */
	Uint8	grab_hit_flag ;	/* 3c6: on the Dreamcast, set once a grab's first hit is in */
} PL27_LOCAL ;
#define	PL27_LW( w )	( ( PL27_LOCAL * )( w )->tlocal )

#endif
