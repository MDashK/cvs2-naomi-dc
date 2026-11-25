/* Athena's own work. */
#ifndef PL38_DEF_H
#define PL38_DEF_H

typedef struct {
	struct PLAYER_WORK *ball1_w ;	/* 3c4: the first of the two balls circling her in her super combo of balls, while it is out */
	struct PLAYER_WORK *ball2_w ;	/* 3c8: the second */
} PL38_LOCAL ;
#define	PL38_LW( w )	( ( PL38_LOCAL * )&( w )->tlocal[0] )

#endif
