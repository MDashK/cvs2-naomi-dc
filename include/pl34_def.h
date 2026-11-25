/* Joe Higashi's own work. */
#ifndef PL34_DEF_H
#define PL34_DEF_H

typedef struct {
	Uint16	bakuretsu_btn ;	/* 3c4: the Bakuretsu Ken's strength, by its punch's button bit */
	Uint16	punch_on ;	/* 3c6: the punches held */
	Uint8	keep_flag ;	/* 3c8: set when a punch keeps the Bakuretsu Ken going */
	Uint8	keep_cnt ;	/* 3c9: the times it can still be kept going */
} PL34_LOCAL ;
#define	PL34_LW( w )	( ( PL34_LOCAL * )&( w )->tlocal[0] )

#endif
