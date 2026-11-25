/* God Rugal (character 46): his own work. */
#ifndef PL46_DEF_H
#define PL46_DEF_H

#include "pl_work.h"

/* the character's own work, in tlocal */
typedef struct {
	Uint8	move_timer ;	/* 3c4: a count of frames in his moves: the Kaiser Wave's charge, and the God Press's frames left */
	Uint8	wave_level ;	/* 3c5: the Kaiser Wave's level */
	Uint8	unk_3c6 ;	/* 3c6, 3c7: cleared as a Kaiser Wave is thrown */
	Uint8	unk_3c7 ;
	Sint16	bounce_flag ;	/* 3c8: the Gigantic Pressure's bounce along the ground, turned on and off as it lands */
	Uint8	unk_3ca ;
	Sint8	em_team_no ;	/* 3cb: the opponent's member at the start, for the win pose */
} PL46_LOCAL ;
#define	PL46_LW( w )	( ( PL46_LOCAL * )&( w )->tlocal[0] )

#endif
