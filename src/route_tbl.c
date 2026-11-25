/* The arcade route's tables: each route's stages and the teams the computer's start from. A file of
   data alone, linked after credit. */
#include "types.h"

/* the stage of each of the five matches, by route */
const Uint8 stage_tbl[40] = {
	0, 1, 2, 3, 7,
	0, 3, 6, 4, 7,
	1, 0, 6, 2, 7,
	2, 6, 1, 5, 7,
	3, 2, 4, 0, 7,
	4, 5, 3, 2, 7,
	5, 1, 0, 6, 7,
	6, 4, 5, 1, 7
} ;

/* the teams the computer's start from: fifteen characters for each of 8, -1 between the teams */
const Sint8 com_team_tbl[120] = {
	18, 17, -1, 4, 24, 30, 32, 12, -1, 27, 29, 16, 26, 14, -1,
	12, 7, -1, 6, 21, 0, 28, 27, -1, 1, 17, -1, 29, 11, 9,
	20, 18, -1, 2, 0, -1, 14, 26, 17, 32, 8, -1, 29, 12, 27,
	6, 20, -1, 28, 24, 11, 32, 16, 19, 12, 30, -1, 7, 1, -1,
	21, 3, -1, 26, 2, -1, 6, 16, 24, 32, 27, 9, 11, 28, -1,
	11, 28, 4, 1, 0, -1, 20, 2, 12, 23, 26, -1, 27, 29, -1,
	0, 4, 19, 24, 8, -1, 28, 29, -1, 7, 27, -1, 26, 20, 32,
	7, 23, 3, 2, 24, -1, 26, 11, -1, 32, 12, 29, 16, 17, -1
} ;

/* by route, five to a row; nothing reads it */
const Uint8 route_unused_tbl[40] = {
	0, 0, 0, 0, 0,
	3, 3, 3, 3, 3,
	3, 3, 0, 0, 0,
	0, 0, 3, 3, 0,
	3, 0, 0, 0, 3,
	0, 3, 0, 3, 0,
	3, 0, 3, 0, 3,
	0, 0, 3, 0, 0
} ;
