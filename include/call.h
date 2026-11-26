/* The calls at a round's start and end (call_obj.c), and the moves its models make. */
#ifndef CALL_H
#define CALL_H

#include "types.h"
#include "nl.h"
#include "pl_work.h"

extern void dm09_00_move( PLAYER_WORK *w ) ;	/* a call's work, by its kind */
extern void dm09_round_set( void ) ;	/* the round's number, or its final */
extern void dm09_fight_set( void ) ;	/* the fight's start */
extern void call_finish_set( Sint8 no ) ;	/* a finish's call, by its kind */
extern void call_end0_set( void ) ;	/* the round's other ends' calls */
extern void call_end1_set( void ) ;
extern void call_end2_set( void ) ;
extern void call_end3_set( void ) ;
extern void dm09_result_set( void ) ;

/* a move of a model's place or size to another in a time: its step and the step's change */
extern VEC3 dm09_dist_calc( VEC3 from, VEC3 to ) ;	/* to less from */
extern void dm09_sp_calc_us( VEC3 *step, VEC3 *acc, VEC3 d, Sint16 n ) ;	/* at a steady speed */
extern void dm09_sp_calc_ss( VEC3 *step, VEC3 *acc, VEC3 d, Sint16 n ) ;	/* slowing to a stop */
extern void dm09_sp_calc_as( VEC3 *step, VEC3 *acc, VEC3 d, Sint16 n ) ;	/* speeding up */
extern void dm09_pos_add( VEC3 *pos, VEC3 *step, VEC3 *acc ) ;	/* a frame of it */

#endif
