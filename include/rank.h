/* The ranking's models (rank_obj.c): its lines, its newest entries' members, and the digits of a number. */
#ifndef RANK_H
#define RANK_H

#include "types.h"
#include "pl_work.h"

extern void rank_obj_set( void ) ;	/* the ranking's frame and title */
extern Sint8 rank_num_get( Sint8 no ) ;	/* a digit of the number set, -1 none */
extern void rank_num_set( Sint32 num, Sint8 digits ) ;	/* a number set as its digits */
extern void rank_line_set( int no ) ;	/* a line of the ranking: its name and score or wins */
extern void rank_member_set( RANK_DATA *rd, int no ) ;	/* the members of the five lines from no */

#endif
