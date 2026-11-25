/* The home game's character select's order tables: by the members and the order chosen, each
   picture's model, place and turn, and each member's mark. A file of data alone, linked after
   sel_hcap. */
#include "dc.h"

/* by the members and the order: the model, */
Sint8 sel_order_obj[3][4] = {
	{ 46, 46, 46, 0 },
	{ 47, 48, 48, 0 },
	{ 49, 50, 49, 0 }
} ;

/* the place */
Sint8 sel_order_pos_no[3][4] = {
	{ 0, 0, 0, 0 },
	{ 0, 2, 2, 0 },
	{ 2, 0, 2, 0 }
} ;

/* and the turn */
Sint8 sel_order_rot_no[3][4] = {
	{ 0, 0, 0, 0 },
	{ 0, 0, 1, 0 },
	{ 0, 0, 1, 0 }
} ;

/* by the members, the order and the member: its mark, -1 none */
Sint8 sel_order_mark[3][3][3] = {
	{ { 0, -1, -1 }, { 0, -1, -1 }, { 0, -1, -1 } },
	{ { 1, 5, -1 }, { 2, 7, -1 }, { 4, 3, -1 } },
	{ { 1, 8, 7 }, { 4, 0, 7 }, { 4, 9, 5 } }
} ;
