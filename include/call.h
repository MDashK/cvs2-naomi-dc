/* The calls at a round's start and end (call_obj.c), and the moves its models make. */
#ifndef CALL_H
#define CALL_H

#include "types.h"
#include "nl.h"
#include "pl_work.h"

extern void call_obj_move( PLAYER_WORK *w ) ;	/* a call's work, by its kind */
extern void call_round_set( void ) ;	/* the round's number, or its final */
extern void call_fight_set( void ) ;	/* the fight's start */
extern void call_finish_set( Sint8 no ) ;	/* a finish's call, by its kind */
extern void call_end0_set( void ) ;	/* the round's other ends' calls */
extern void call_end1_set( void ) ;
extern void call_end2_set( void ) ;
extern void call_end3_set( void ) ;
extern void call_end4_set( void ) ;

/* a move of a model's place or size to another in a time: its step and the step's change */
extern VEC3 call_vec_to( VEC3 from, VEC3 to ) ;	/* to less from */
extern void call_line_set( VEC3 *step, VEC3 *acc, VEC3 d, Sint16 n ) ;	/* at a steady speed */
extern void call_stop_set( VEC3 *step, VEC3 *acc, VEC3 d, Sint16 n ) ;	/* slowing to a stop */
extern void call_start_set( VEC3 *step, VEC3 *acc, VEC3 d, Sint16 n ) ;	/* speeding up */
extern void call_vec_move( VEC3 *pos, VEC3 *step, VEC3 *acc ) ;	/* a frame of it */

#endif
