/* Ryuji Yamazaki (character 23): his own work. */
#ifndef PL17_DEF_H
#define PL17_DEF_H

#include "pl_work.h"

/* the character's own work, in tlocal */
typedef struct {
	Uint8	unk_3c4 ;
	Uint8	catch_shot_flag ;	/* 3c5: set as the Baigaeshi meets a shot */
	Uint8	hebi_flag ;	/* 3c6: set as Hebi Tsukai is asked for during special move 4 */
	Uint8	hebi_level ;	/* 3c7: its strength */
} PL17_LOCAL ;
#define	PL17_LW( w )	( ( PL17_LOCAL * )( w )->tlocal )

#endif
