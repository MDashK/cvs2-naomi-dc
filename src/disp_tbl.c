/* The display's tables: the pieces of a window's frame, the corners of the flash, the box and the
   screen's boxes, each stage's field of view and each fog. A file of data alone, linked after fog. */
#include "system.h"
#include "nl.h"
#include "scr.h"

/* the pieces of win_frame_disp's frame */
WIN_PARTS win_parts_tbl[8] = {
	{ 0, 0, 0, 0, 22, 12, 23, 13, -8.0f, -8.0f, 0.0f, 0.0f },
	{ 0, 0, 1, 0, 23, 12, 24, 13, 0.0f, -8.0f, 0.0f, 0.0f },
	{ 1, 0, 1, 0, 23, 12, 22, 13, 0.0f, -8.0f, 8.0f, 0.0f },
	{ 0, 0, 0, 1, 24, 12, 25, 13, -8.0f, 0.0f, 0.0f, 0.0f },
	{ 1, 0, 1, 1, 25, 12, 24, 13, 0.0f, 0.0f, 8.0f, 0.0f },
	{ 0, 1, 0, 1, 22, 13, 23, 14, -8.0f, 0.0f, 0.0f, 8.0f },
	{ 0, 1, 1, 1, 23, 13, 24, 14, 0.0f, 0.0f, -8.0f, 8.0f },
	{ 1, 1, 1, 1, 24, 13, 26, 14, -8.0f, 0.0f, 8.0f, 8.0f }
} ;

/* the flash's and the box's corners (obj_disp) */
NLVERTEX00 flash_vtx[4] = {
	{ 0.0f, 0.0f, 110.0f, 0xffffffff },
	{ 0.0f, 480.0f, 110.0f, 0xffffffff },
	{ 640.0f, 0.0f, 110.0f, 0xffffffff },
	{ 640.0f, 480.0f, 110.0f, 0xffffffff }
} ;
NLVERTEX00 box_vtx[4] = {
	{ 0.0f, 0.0f, 0.1f, 0xffffffff },
	{ 0.0f, 480.0f, 0.1f, 0xffffffff },
	{ 640.0f, 0.0f, 0.1f, 0xffffffff },
	{ 640.0f, 480.0f, 0.1f, 0xffffffff }
} ;

/* the boxes scr_box_disp and scr_box_disp_r draw */
NLVERTEX00 scr_vtx[4] = {
	{ 0.0f, 0.0f, 0.0f, 0xffffffff },
	{ 0.0f, 480.0f, 0.0f, 0xffffffff },
	{ 640.0f, 0.0f, 0.0f, 0xffffffff },
	{ 640.0f, 480.0f, 0.0f, 0xffffffff }
} ;
NLVERTEX00 scr_vtx_r[4] = {
	{ 0.0f, 0.0f, 0.0f, 0xffffffff },
	{ 0.0f, 480.0f, 0.0f, 0xffffffff },
	{ 640.0f, 0.0f, 0.0f, 0xffffffff },
	{ 640.0f, 480.0f, 0.0f, 0xffffffff }
} ;

/* each stage's field of view */
Float stg_fov_tbl[11] = {
	43.0f, 60.0f, 70.0f, 43.0f,
	48.0f, 43.0f, 43.0f, 43.0f,
	59.0f, 45.0f, 43.0f
} ;

/* each fog's density, length and colour */
Float fog_density_tbl[12] = {
	25000.0f, 61000.0f, 60000.0f, 1327000.0f,
	30000.0f, 70000.0f, 6000.0f, 1360000.0f,
	30000.0f, 50000.0f, 53700.0f, 2700.0f
} ;
Sint8 fog_len_tbl[12] = {
	3, 98, 100, 22, 70, 75, 23, 127, 70, 20, 55, 42
} ;
Uint8 fog_col_tbl[12][3] = {
	{ 32, 26, 34 }, { 134, 216, 59 }, { 230, 230, 190 }, { 255, 253, 0 },
	{ 192, 204, 230 }, { 112, 168, 255 }, { 153, 64, 38 }, { 255, 30, 0 },
	{ 12, 25, 51 }, { 145, 50, 28 }, { 145, 50, 28 }, { 127, 153, 178 }
} ;
