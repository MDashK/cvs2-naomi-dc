/* The opening: the attract's 3D scenes, timed to the music (opening.c), and the modules of their
   effects. */
#ifndef OP_H
#define OP_H

#include "types.h"

extern void opening( void ) ;
extern Uint32 op_time ;	/* the microseconds since the music started */

/* a key of the effects' tables: a time, and the value reached then (two in OP_KEY2, three in
   OP_KEY3, four in OP_KEY4, a turn and a place in OP_KEYTP, a size and a place in OP_KEYSP); a
   table ends with the time 999999999 */
typedef struct OP_KEY {
	Uint32	time ;
	Float	val ;
} OP_KEY ;
typedef struct OP_KEY2 {
	Uint32	time ;
	Float	x, y ;
} OP_KEY2 ;
typedef struct OP_KEY3 {
	Uint32	time ;
	VEC3	val ;
} OP_KEY3 ;
typedef struct OP_KEY4 {
	Uint32	time ;
	Float	x, y, z, w ;
} OP_KEY4 ;
typedef struct OP_KEYTP {
	Uint32	time ;
	Float	rot ;
	VEC3	pos ;
} OP_KEYTP ;
typedef struct OP_KEYSP {
	Uint32	time ;
	VEC3	scale ;
	VEC3	pos ;
} OP_KEYSP ;
/* a model set at a time, with its count and place; a table ends with the time 9999 */
typedef struct OP_SPAWN {
	Uint32	time ;
	Sint32	timer ;
	VEC3	pos ;
} OP_SPAWN ;
/* the same keys timed to a count that may run back, so their time is signed; a table ends with
   the time -1 (9999 in the title's) */
typedef struct OP_TKEY {
	Sint32	time ;
	Float	val ;
} OP_TKEY ;
typedef struct OP_TKEY3 {
	Sint32	time ;
	VEC3	val ;
} OP_TKEY3 ;
typedef struct OP_TKEYAP {
	Sint32	time ;
	Float	alpha ;
	VEC3	pos ;
} OP_TKEYAP ;
typedef struct OP_TKEYAFP {
	Sint32	time ;
	Float	alpha ;
	Float	fade ;
	VEC3	pos ;
} OP_TKEYAFP ;
typedef struct OP_TKEYASP {
	Sint32	time ;
	Float	alpha ;
	VEC3	scale ;
	VEC3	pos ;
} OP_TKEYASP ;
#define OP_KEY_END	999999999

/* each part's effects set up */
extern void op0_set0( void ) ;
extern void op0_set1( void ) ;
extern void op0_set2( void ) ;
#ifdef TARGET_DC
extern void op0_set3( void ) ;
#endif
extern void op1_set0( void ) ;
extern void op1_set1( void ) ;
extern void op2_set0( void ) ;
extern void op2_set1( void ) ;
extern void op3_set0( void ) ;
extern void op3_set1( void ) ;
extern void op3_set2( void ) ;
extern void op4_set0( void ) ;
#ifdef TARGET_DC
extern void op4_set1( void ) ;
#endif
extern void op5_set0( void ) ;
extern void op5_set1( void ) ;

/* the title (title.c): the opening's last scene again, under the attract's title */
extern void title_init( void ) ;
extern void title_cam_move( void ) ;

#endif
