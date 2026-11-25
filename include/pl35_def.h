/* Eagle's own work. */
#ifndef PL35_DEF_H
#define PL35_DEF_H

typedef union {
	struct FRAME_DATA *cg ;	/* 3c4: in his moves with voices, the frame whose voice was played last */
	struct {
		Uint8	cry_flag ;	/* 3c4: set when a move's hit or catch has played its cry */
		Uint8	counter_flag ;	/* 3c5: set when his counter super combo has caught an attack */
	} f ;
} PL35_LOCAL ;
#define	PL35_LW( w )	( ( PL35_LOCAL * )&( w )->tlocal[0] )

#endif
