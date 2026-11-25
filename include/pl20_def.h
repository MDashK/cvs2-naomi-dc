/* Mai's own work (character 20). */
#ifndef PL20_DEF_H
#define PL20_DEF_H

#include "pl_work.h"

/* the character's own work, in tlocal */
typedef struct {
	Uint8	shot_no ;	/* 3c4: the Kagerou no Mai's last shot, by the animation's type */
	Uint8	move_timer ;	/* 3c5: a move's count: the frames left of the Hishou Ryuu En Jin and of the Musasabi no Mai's climb */
	Uint8	unk_3c6[4] ;
	Uint16	musasabi_lever ;	/* 3ca: the stick of the Musasabi no Mai's command, which picks the wall */
	Uint8	hit_cnt ;	/* 3cc: a super combo's hits */
} PL20_LOCAL ;
#define	PL20_LW( w )	( ( PL20_LOCAL * )&( w )->tlocal[0] )

#endif
