/* The 2D sprites' table (win_disp's spr_tbl_disp) and the program's date. A file of data alone,
   linked after sincos. */
#include "system.h"
#include "nl.h"
#include "scr.h"

static SPR_PART spr_part_0[2] = {
	{ 0x0010, 0x0000, 0, 80, 256, 160, 256, 256, 168, 20 },
	{ 0x0012, 0x0001, 0, 80, 256, 160, 256, 256, 376, 20 }
} ;
static SPR_PART spr_part_1[4] = {
	{ 0x0010, 0x0003, 0, 80, 256, 160, 256, 256, 168, 20 },
	{ 0x0011, 0x0002, 0, 80, 256, 160, 256, 256, 168, 20 },
	{ 0x0012, 0x0001, 0, 80, 256, 160, 256, 256, 376, 20 },
	{ 0x0013, 0x0000, 0, 80, 256, 160, 256, 256, 376, 20 }
} ;
static SPR_PART spr_part_2[4] = {
	{ 0x0870, 0x0000, 0, 0, 256, 256, 256, 256, 64, -16 },
	{ 0x0871, 0x0001, 0, 0, 256, 256, 256, 256, 320, -16 },
	{ 0x0872, 0x0002, 0, 0, 256, 256, 256, 256, 64, 240 },
	{ 0x0873, 0x0003, 0, 0, 256, 256, 256, 256, 320, 240 }
} ;
static SPR_PART spr_part_3[4] = {
	{ 0x0870, 0x0000, 0, 0, 256, 220, 256, 220, 192, 80 },
	{ 0x0871, 0x0000, 0, 80, 96, 52, 96, 52, 272, 300 },
	{ 0x0871, 0x0000, 0, 0, 136, 40, 136, 40, 128, 368 },
	{ 0x0871, 0x0000, 0, 40, 248, 40, 248, 40, 264, 368 }
} ;
static SPR_PART spr_part_4[1] = {
	{ 0x0870, 0x8000, 0, 0, 128, 128, 128, 128, 0, 0 }
} ;

/* each sprite, by its obj_no: its parts and its place */
SPR_TBL spr_tbl[6] = {
	{ 2, 0, 0, spr_part_0 },
	{ 4, 0, 0, spr_part_1 },
	{ 4, 0, 0, spr_part_2 },
	{ 4, 0, 0, spr_part_3 },
	{ 1, 480, 328, spr_part_4 },
	{ 0 }
} ;

/* the date the program was made */
#ifdef TARGET_DC
char *build_date = "Wed Aug  1 02:41:29  2001" ;
#elif defined( TARGET_US )
char *build_date = "Fri Aug  3 10:27:50  2001" ;
#else
char *build_date = "Thu Jul  5 15:58:14  2001" ;
#endif
