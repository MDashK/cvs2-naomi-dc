/* Kyo's own work (character 16). */
#ifndef PL16_DEF_H
#define PL16_DEF_H

#include "pl_work.h"

/* the character's own work, in tlocal */
typedef struct {
	Sint8	next_no ;	/* 3c4: the Aragami's next move once asked for, 1 by a punch or -1 by a kick */
	Uint8	next_cnt ;	/* 3c5: the Aragami's next moves made */
	Uint8	unk_3c6 ;
	Uint8	renda_cnt ;	/* 3c7: the buttons mashed in the super combo by 236236 */
	Uint8	kick2_flag ;	/* 3c8: the 75 Shiki Kai's second kick, once asked for */
} PL16_LOCAL ;
#define	PL16_LW( w )	( ( PL16_LOCAL * )( w )->tlocal )

#endif
