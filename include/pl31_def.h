/* Orochi Iori's own work (character 31). */
#ifndef PL31_DEF_H
#define PL31_DEF_H

#include "pl_work.h"

/* the character's own work, in tlocal */
typedef struct {
	Sint8	aoi_next_flag ;	/* 3c4: the Aoi Hana's next blow, once asked for */
	Uint8	aoi_cnt ;	/* 3c5: the Aoi Hana's blows made */
	Uint8	step_no ;	/* 3c6: the Aoi Hana's step; on the Dreamcast also the medium punch's follow-up asked for */
	Uint8	win_step ;	/* 3c7: the step of the win pose */
} PL31_LOCAL ;
#define	PL31_LW( w )	( ( PL31_LOCAL * )&( w )->tlocal[0] )

#endif
