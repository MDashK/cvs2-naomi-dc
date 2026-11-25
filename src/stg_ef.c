/* The stages' own effects: the models each stage sets moving at the round's start, and the
   stage's frame (its turns, its timed shake, flashes and sounds). */
#include "system.h"
#include "work.h"
#include "player.h"
#include "scr.h"

/* a model a stage sets: its model, its place and turn in the stage's lists (0 for none, and
   unplaced), its routine, its draw priority and its first timer */
typedef struct STG_EF {
	Uint8	no ;
	Sint8	pos ;
	Sint8	rot ;
	Sint8	kind ;
	Sint8	dir ;
	Sint8	prio ;
	Sint16	timer ;
} STG_EF ;

static void stg_move_0( SCR_WORK *sw ) ;
static void stg_move_1( SCR_WORK *sw ) ;
static void stg_move_2( SCR_WORK *sw ) ;
static void stg_move_3( SCR_WORK *sw ) ;
static void stg_move_4( SCR_WORK *sw ) ;
static void stg_move_5( SCR_WORK *sw ) ;
static void stg_move_6( SCR_WORK *sw ) ;
static void stg_move_7( SCR_WORK *sw ) ;
static void stg_move_8( SCR_WORK *sw ) ;
static void stg_move_9( SCR_WORK *sw ) ;
static void stg_move_10( SCR_WORK *sw ) ;

/* each stage's models, and the places and turns they take */
/* stage 0 */
static const STG_EF stg0_ef[29] = {
	{ 0, 0, 0, 0, 0, 0, 0 },
	{ 1, 1, 0, 1, 0, 0, 0 },
	{ 2, 2, 0, 2, 0, 0, 0 },
	{ 5, 7, 0, 3, 0, 0, 0 },
	{ 6, 8, 0, 4, 0, 0, 0 },
	{ 6, 9, 0, 4, 0, 0, 8 },
	{ 6, 10, 0, 4, 0, 0, 16 },
	{ 6, 11, 0, 4, 0, 0, 24 },
	{ 6, 12, 0, 4, 0, 0, 40 },
	{ 6, 13, 0, 4, 0, 0, 12 },
	{ 11, 14, 0, 5, 0, 0, 0 },
	{ 11, 15, 0, 5, 0, 0, 10 },
	{ 11, 16, 0, 5, 0, 0, 20 },
	{ 12, 17, 0, 5, 0, 0, 30 },
	{ 12, 18, 0, 5, 0, 0, 40 },
	{ 12, 19, 0, 5, 0, 0, 50 },
	{ 13, 0, 0, 6, 0, 0, 0 },
	{ 39, 20, 0, 1, 0, 0, 0 },
	{ 40, 21, 0, 1, 0, 0, 0 },
	{ 30, 22, 0, 7, 0, 0, 0 },
	{ 31, 23, 0, 7, 0, 0, 0 },
	{ 19, 24, 0, 9, 0, 0, 0 },
	{ 25, 25, 0, 9, 1, 0, 0 },
	{ 3, 0, 0, 13, 0, 0, 0 },
	{ 4, 0, 0, 14, 0, 0, 0 },
	{ 41, 3, 0, 2, 1, 0, 0 },
	{ 41, 4, 0, 2, 1, 0, 0 },
	{ 41, 5, 0, 2, 1, 0, 0 },
	{ 41, 6, 0, 2, 1, 0, 0 },
} ;
static const VEC3 stg0_pos[26] = {
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, -45.0f, -788.0f },
	{ -254.0f, -120.0f, -897.0f },
	{ 0.0f, 0.0f, 154.0f },
	{ 0.0f, 0.0f, -546.0f },
	{ 0.0f, 0.0f, -1246.0f },
	{ 0.0f, 0.0f, -1946.0f },
	{ -27.27f, -57.3f, -426.1f },
	{ -45.12f, -71.37f, -462.6f },
	{ 99.771f, -64.6f, -544.5f },
	{ -128.9f, -58.38f, -583.1f },
	{ -10.237f, -59.19f, -639.9f },
	{ -224.1f, -54.91f, -639.7f },
	{ 275.08f, -67.08f, -448.2f },
	{ -2.844f, -59.0f, -290.8f },
	{ -75.0f, -36.0f, -433.0f },
	{ -195.4f, -36.75f, -713.1f },
	{ 185.4f, -36.75f, -833.1f },
	{ -284.4f, -36.75f, -1083.0f },
	{ 224.4f, -36.75f, -1333.0f },
	{ 466.95f, -15.62f, -1494.0f },
	{ -466.9f, -15.62f, -1494.0f },
	{ -74.4f, -1.64f, -31.1f },
	{ -74.92f, 12.311f, -33.49f },
	{ -67.68f, -48.56f, -157.4f },
	{ 80.488f, -48.16f, -156.3f },
} ;
static const VEC3 stg0_rot[1] = {
	{ 0.0f, 0.0f, 0.0f },
} ;
/* stage 1 */
static const STG_EF stg1_ef[20] = {
	{ 0, 0, 0, 0, 0, 0, 0 },
	{ 5, 0, 0, 1, 0, 0, 0 },
	{ 6, 1, 0, 2, 1, 0, 0 },
	{ 7, 1, 0, 2, 2, 0, 0 },
	{ 8, 1, 0, 2, 3, 0, 0 },
	{ 6, 2, 0, 2, 1, 0, 0 },
	{ 7, 2, 0, 2, 2, 0, 0 },
	{ 8, 2, 0, 2, 3, 0, 0 },
	{ 12, 3, 0, 3, 0, 0, 0 },
	{ 18, 4, 0, 3, 0, 0, 0 },
	{ 24, 0, 0, 4, 0, 0, 0 },
	{ 30, 0, 0, 4, 0, 0, 0 },
	{ 36, 0, 0, 4, 0, 0, 0 },
	{ 42, 0, 0, 4, 0, 0, 0 },
	{ 48, 0, 0, 4, 0, 0, 0 },
	{ 54, 0, 0, 4, 0, 0, 0 },
	{ 9, 5, 0, 5, 0, 0, 0 },
	{ 9, 6, 0, 5, 0, 0, 0 },
	{ 10, 7, 0, 5, 1, 0, 0 },
	{ 10, 8, 0, 5, 1, 0, 0 },
} ;
static const VEC3 stg1_pos[9] = {
	{ 0.0f, 0.0f, 0.0f },
	{ -35.2f, 54.4f, -42.0f },
	{ 35.2f, 54.4f, -42.0f },
	{ -63.0f, -2.6f, -30.0f },
	{ 63.0f, -0.8f, -32.0f },
	{ -31.5f, 45.9f, -26.6f },
	{ 31.5f, 45.9f, -26.6f },
	{ -26.5f, 0.46f, -0.2f },
	{ 26.5f, 0.46f, -0.2f },
} ;
static const VEC3 stg1_rot[1] = {
	{ 0.0f, 0.0f, 0.0f },
} ;
/* stage 2 */
static const STG_EF stg2_ef[18] = {
	{ 0, 0, 0, 0, 0, 0, 0 },
	{ 1, 1, 1, 6, 10, 0, 0 },
	{ 2, 2, 2, 0, 0, 0, 0 },
	{ 3, 3, 3, 0, 0, 0, 0 },
	{ 4, 4, 4, 1, 0, 0, 0 },
	{ 4, 5, 4, 1, 0, 0, 0 },
	{ 4, 6, 4, 1, 0, 0, 0 },
	{ 5, 7, 0, 4, 0, 0, 0 },
	{ 6, 8, 0, 4, 1, 0, 128 },
	{ 8, 0, 0, 2, 0, 0, 0 },
	{ 9, 0, 0, 2, 1, 0, 128 },
	{ 10, 9, 0, 9, 10, 0, 0 },
	{ 13, 10, 0, 3, 10, 0, 0 },
	{ 16, 11, 0, 11, 0, 0, 0 },
	{ 17, 12, 0, 0, 0, 0, 0 },
	{ 18, 0, 0, 0, 0, 0, 0 },
	{ 19, 13, 2, 10, 0, 0, 0 },
	{ 20, 14, 3, 10, 1, 0, 0 },
} ;
static const VEC3 stg2_pos[15] = {
	{ 0.0f, 0.0f, 0.0f },
	{ -68.0f, 13.0f, -27.6f },
	{ -90.0f, 27.0f, -112.0f },
	{ -79.0f, 27.0f, -33.0f },
	{ 0.0f, 251.37f, -1739.0f },
	{ 0.0f, 312.0f, 0.0f },
	{ 0.0f, 372.73f, 1738.9f },
	{ 0.0f, 103.0f, -930.0f },
	{ 56.0f, 100.0f, -926.0f },
	{ -56.0f, 24.0f, -22.0f },
	{ -64.0f, 24.0f, -22.0f },
	{ -33.0f, 2.6f, -19.0f },
	{ -51.0f, 3.0f, -46.0f },
	{ -91.3f, 51.78f, -92.5f },
	{ -74.4f, 46.0f, -13.0f },
} ;
static const VEC3 stg2_rot[5] = {
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, -108.0f, 0.0f },
	{ 0.0f, 86.0f, 0.0f },
	{ 0.0f, 103.0f, 0.0f },
	{ -2.0f, 0.0f, 0.0f },
} ;
/* stage 3 */
static const STG_EF stg3_ef[32] = {
	{ 1, 6, 0, 0, 0, 0, 0 },
	{ 9, 5, 0, 3, 0, 0, 0 },
	{ 0, 0, 0, 0, 0, 0, 0 },
	{ 5, 1, 1, 2, 0, 0, 0 },
	{ 4, 1, 1, 2, 1, 0, 0 },
	{ 3, 1, 1, 2, 2, 0, 0 },
	{ 2, 1, 1, 2, 3, 0, 0 },
	{ 56, 1, 1, 1, 0, 0, 0 },
	{ 94, 2, 2, 2, 4, 0, 0 },
	{ 95, 2, 2, 2, 5, 0, 0 },
	{ 96, 2, 2, 2, 6, 0, 0 },
	{ 93, 2, 2, 2, 7, 0, 0 },
	{ 6, 2, 2, 1, 0, 0, 0 },
	{ 53, 3, 3, 2, 8, 0, 0 },
	{ 54, 3, 3, 2, 9, 0, 0 },
	{ 55, 3, 3, 2, 10, 0, 0 },
	{ 52, 3, 3, 2, 11, 0, 0 },
	{ 7, 3, 3, 1, 0, 0, 0 },
	{ 8, 4, 4, 1, 0, 0, 0 },
	{ 69, 0, 0, 4, 6, 0, 5 },
	{ 81, 0, 0, 4, 6, 0, 5 },
	{ 75, 0, 0, 4, 6, 0, 5 },
	{ 87, 0, 0, 4, 6, 0, 5 },
	{ 63, 0, 0, 4, 6, 0, 5 },
	{ 34, 0, 0, 4, 3, 0, 4 },
	{ 37, 0, 0, 4, 4, 0, 7 },
	{ 41, 0, 0, 4, 5, 0, 2 },
	{ 46, 0, 0, 4, 6, 0, 5 },
	{ 57, 0, 0, 4, 6, 0, 5 },
	{ 16, 0, 0, 4, 6, 0, 3 },
	{ 23, 0, 0, 4, 3, 0, 6 },
	{ 10, 0, 0, 4, 6, 0, 0 },
} ;
static const VEC3 stg3_pos[7] = {
	{ 0.0f, 0.0f, 0.0f },
	{ 6.0f, 98.0f, -180.0f },
	{ 110.0f, 62.0f, -240.0f },
	{ -126.0f, 44.0f, -227.0f },
	{ -70.0f, 18.0f, -425.0f },
	{ 2500.0f, -503.0f, -2500.0f },
	{ 0.0f, 0.0f, -8000.0f },
} ;
static const VEC3 stg3_rot[5] = {
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, -136.0f, -25.0f },
	{ 20.0f, -136.0f, -25.0f },
	{ 40.0f, -136.0f, -25.0f },
	{ 60.0f, -136.0f, -25.0f },
} ;
/* stage 4 */
static const STG_EF stg4_ef[15] = {
	{ 0, 0, 0, 0, 0, 0, 0 },
	{ 2, 0, 0, 0, 0, 0, 0 },
	{ 0, 0, 0, 8, 0, 0, 0 },
	{ 4, 0, 0, 7, 0, 0, 0 },
	{ 3, 0, 0, 7, 0, 0, 0 },
	{ 10, 0, 0, 9, 0, 0, 0 },
	{ 28, 0, 0, 7, 0, 0, 1 },
	{ 29, 0, 0, 6, 0, 0, 181 },
	{ 9, 0, 0, 9, 0, 0, 0 },
	{ 11, 0, 0, 3, 0, 0, 0 },
	{ 17, 0, 0, 4, 0, 0, 0 },
	{ 20, 0, 0, 4, 1, 0, 0 },
	{ 23, 0, 0, 4, 1, 0, 0 },
	{ 16, 0, 0, 3, 0, 0, 0 },
	{ 1, 0, 0, 1, 0, 0, 0 },
} ;
static const VEC3 stg4_pos[1] = {
	{ 0.0f, 0.0f, 0.0f },
} ;
static const VEC3 stg4_rot[1] = {
	{ 0.0f, 0.0f, 0.0f },
} ;
/* stage 5 */
static const STG_EF stg5_ef[3] = {
	{ 0, 0, 0, 0, 0, 0, 0 },
	{ 1, 1, 0, 1, 0, 0, 0 },
	{ 106, 0, 0, 0, 0, 0, 0 },
} ;
static const VEC3 stg5_pos[2] = {
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, -701.0f },
} ;
static const VEC3 stg5_rot[1] = {
	{ 0.0f, 0.0f, 0.0f },
} ;
/* stage 6 */
static const STG_EF stg6_ef[6] = {
	{ 11, 0, 0, 0, 0, 0, 0 },
	{ 12, 0, 0, 0, 0, 0, 0 },
	{ 0, 0, 0, 0, 0, 0, 0 },
	{ 1, 1, 1, 1, 0, 0, 0 },
	{ 3, 0, 0, 2, 0, 0, 0 },
	{ 5, 0, 0, 3, 0, 0, 0 },
} ;
static const VEC3 stg6_pos[2] = {
	{ 0.0f, 0.0f, 0.0f },
	{ 24.38f, 16.52f, -28.53f },
} ;
static const VEC3 stg6_rot[2] = {
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, -45.0f, 0.0f },
} ;
/* stage 7 */
static const STG_EF stg7_ef[59] = {
	{ 4, 1, 1, 3, 1, 0, 0 },
	{ 25, 1, 1, 3, 0, 0, 0 },
	{ 26, 0, 0, 1, 2, 0, 0 },
	{ 0, 0, 0, 1, 0, 0, 0 },
	{ 57, 0, 0, 1, 1, 0, 0 },
	{ 55, 0, 0, 1, 0, 0, 0 },
	{ 56, 0, 0, 1, 1, 0, 0 },
	{ 3, 0, 0, 2, 0, 0, 0 },
	{ 32, 29, 0, 4, 0, 0, 0 },
	{ 52, 30, 0, 15, 0, 0, 0 },
	{ 59, 0, 0, 6, 0, 0, 0 },
	{ 60, 0, 0, 6, 0, 0, 0 },
	{ 20, 0, 0, 1, 3, 0, 0 },
	{ 21, 0, 0, 2, 0, 0, 0 },
	{ 61, 2, 2, 1, 4, 0, 0 },
	{ 62, 2, 3, 1, 4, 0, 0 },
	{ 63, 2, 4, 1, 4, 0, 0 },
	{ 1, 0, 0, 7, 1, 0, 0 },
	{ 2, 0, 0, 7, 0, 0, 0 },
	{ 23, 0, 0, 8, 1, 0, 0 },
	{ 24, 0, 0, 8, 0, 0, 0 },
	{ 5, 15, 0, 9, 0, 0, 0 },
	{ 12, 15, 0, 9, 0, 0, 1 },
	{ 5, 16, 0, 9, 0, 0, 2 },
	{ 12, 16, 0, 9, 0, 0, 3 },
	{ 5, 17, 0, 9, 0, 0, 4 },
	{ 12, 17, 0, 9, 0, 0, 5 },
	{ 5, 20, 0, 9, 1, 0, 6 },
	{ 12, 20, 0, 9, 1, 0, 7 },
	{ 5, 19, 0, 9, 1, 0, 8 },
	{ 12, 19, 0, 9, 1, 0, 9 },
	{ 5, 18, 0, 9, 1, 0, 10 },
	{ 12, 18, 0, 9, 1, 0, 11 },
	{ 36, 0, 0, 10, 0, 0, 0 },
	{ 36, 0, 0, 10, 1, 0, 4 },
	{ 36, 0, 0, 10, 2, 0, 8 },
	{ 36, 0, 0, 10, 3, 0, 16 },
	{ 36, 0, 0, 10, 4, 0, 20 },
	{ 36, 0, 0, 10, 5, 0, 24 },
	{ 30, 27, 5, 12, 0, 0, 0 },
	{ 28, 28, 6, 12, 1, 0, 0 },
	{ 53, 21, 0, 11, 2, 0, 0 },
	{ 53, 22, 0, 11, 1, 0, 0 },
	{ 53, 23, 0, 11, 0, 0, 0 },
	{ 53, 24, 0, 11, 3, 0, 0 },
	{ 53, 25, 0, 11, 4, 0, 0 },
	{ 53, 26, 0, 11, 5, 0, 0 },
	{ 31, 3, 0, 5, 0, 0, 20 },
	{ 31, 4, 0, 5, 0, 0, 28 },
	{ 31, 5, 0, 5, 0, 0, 48 },
	{ 31, 6, 0, 5, 0, 0, 12 },
	{ 31, 7, 0, 5, 0, 0, 8 },
	{ 31, 8, 0, 5, 0, 0, 16 },
	{ 31, 9, 0, 5, 0, 0, 36 },
	{ 31, 10, 0, 5, 0, 0, 44 },
	{ 31, 11, 0, 5, 0, 0, 40 },
	{ 31, 12, 0, 5, 0, 0, 4 },
	{ 31, 13, 0, 5, 0, 0, 24 },
	{ 31, 14, 0, 5, 0, 0, 32 },
} ;
static const VEC3 stg7_pos[31] = {
	{ 0.0f, 0.0f, 0.0f },
	{ 1500.0f, 600.0f, -1000.0f },
	{ 64.0f, 8.625f, -46.475f },
	{ -17.5f, 44.3f, -23.6f },
	{ -8.5f, 44.3f, -23.5f },
	{ 8.5f, 44.3f, -23.6f },
	{ 17.5f, 44.3f, -23.5f },
	{ -17.5f, 44.3f, -15.6f },
	{ -8.5f, 44.3f, -15.5f },
	{ 8.5f, 44.3f, -15.6f },
	{ 17.5f, 44.3f, -15.5f },
	{ -17.5f, 44.3f, -7.6f },
	{ -8.5f, 44.3f, -7.5f },
	{ 8.5f, 44.3f, -7.6f },
	{ 17.5f, 44.3f, -7.5f },
	{ -40.125f, 41.5f, -73.0f },
	{ -27.975f, 41.5f, -73.0f },
	{ -15.825f, 41.5f, -73.0f },
	{ 15.825f, 41.5f, -73.0f },
	{ 27.975f, 41.5f, -73.0f },
	{ 40.125f, 41.5f, -73.0f },
	{ -19.5f, 35.003f, -73.0f },
	{ -16.0f, 35.003f, -73.0f },
	{ -12.5f, 35.003f, -73.0f },
	{ 12.5f, 35.003f, -73.0f },
	{ 16.0f, 35.003f, -73.0f },
	{ 19.5f, 35.003f, -73.0f },
	{ -90.0f, 21.0f, -95.0f },
	{ 40.0f, 21.0f, -110.0f },
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f },
} ;
static const VEC3 stg7_rot[7] = {
	{ 0.0f, 0.0f, 0.0f },
	{ 90.0f, 0.0f, -5.0f },
	{ 0.0f, 5.0f, 0.0f },
	{ 0.0f, 3.0f, 0.0f },
	{ 0.0f, 1.0f, 0.0f },
	{ 0.0f, 220.0f, 0.0f },
	{ 10.0f, 150.0f, 0.0f },
} ;
/* stage 8 */
static const STG_EF stg8_ef[37] = {
	{ 12, 0, 0, 4, 0, 0, 0 },
	{ 60, 0, 0, 8, 0, 0, 0 },
	{ 6, 0, 0, 5, 0, 0, 8 },
	{ 9, 0, 0, 5, 1, 0, 0 },
	{ 11, 0, 0, 5, 2, 0, 0 },
	{ 41, 0, 0, 3, 0, 0, 0 },
	{ 39, 0, 0, 4, 0, 0, 0 },
	{ 14, 0, 0, 3, 0, 0, 0 },
	{ 15, 0, 0, 2, 0, 0, 0 },
	{ 21, 0, 0, 2, 0, 0, 0 },
	{ 27, 0, 0, 2, 0, 0, 0 },
	{ 33, 0, 0, 2, 0, 0, 0 },
	{ 54, 0, 0, 7, 3, 0, 0 },
	{ 57, 0, 0, 6, 2, 0, 0 },
	{ 59, 0, 0, 7, 1, 0, 0 },
	{ 42, 16, 0, 6, 6, 0, 0 },
	{ 48, 17, 0, 6, 6, 0, 2 },
	{ 42, 18, 0, 6, 6, 0, 4 },
	{ 48, 19, 0, 6, 6, 0, 6 },
	{ 42, 20, 0, 6, 6, 0, 8 },
	{ 48, 21, 0, 6, 6, 0, 10 },
	{ 42, 22, 0, 6, 6, 0, 12 },
	{ 1, 1, 0, 1, 0, 0, 0 },
	{ 2, 2, 0, 1, 0, 0, 0 },
	{ 3, 3, 0, 1, 0, 0, 0 },
	{ 4, 4, 0, 1, 0, 0, 0 },
	{ 5, 5, 0, 1, 0, 0, 0 },
	{ 1, 6, 0, 1, 0, 0, 0 },
	{ 2, 7, 0, 1, 0, 0, 0 },
	{ 3, 8, 0, 1, 0, 0, 0 },
	{ 4, 9, 0, 1, 0, 0, 0 },
	{ 5, 10, 0, 1, 0, 0, 0 },
	{ 1, 11, 0, 1, 0, 0, 0 },
	{ 2, 12, 0, 1, 0, 0, 0 },
	{ 3, 13, 0, 1, 0, 0, 0 },
	{ 4, 14, 0, 1, 0, 0, 0 },
	{ 5, 15, 0, 1, 0, 0, 0 },
} ;
static const VEC3 stg8_pos[23] = {
	{ 0.0f, 0.0f, 0.0f },
	{ -70.0f, 50.0f, 0.0f },
	{ -60.0f, 30.0f, 0.0f },
	{ -50.0f, 10.0f, 0.0f },
	{ -40.0f, -10.0f, 0.0f },
	{ -30.0f, -30.0f, 0.0f },
	{ -20.0f, 50.0f, 0.0f },
	{ -10.0f, 30.0f, 0.0f },
	{ 0.0f, 10.0f, 0.0f },
	{ 10.0f, -10.0f, 0.0f },
	{ 20.0f, -30.0f, 0.0f },
	{ 30.0f, 50.0f, 0.0f },
	{ 40.0f, 30.0f, 0.0f },
	{ 50.0f, 10.0f, 0.0f },
	{ 60.0f, -10.0f, 0.0f },
	{ 70.0f, -30.0f, 0.0f },
	{ -45.0f, 0.0f, 0.0f },
	{ -30.0f, 0.0f, 0.0f },
	{ -15.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f },
	{ 15.0f, 0.0f, 0.0f },
	{ 30.0f, 0.0f, 0.0f },
	{ 45.0f, 0.0f, 0.0f },
} ;
static const VEC3 stg8_rot[1] = {
	{ 0.0f, 0.0f, 0.0f },
} ;
/* stage 9 */
static const STG_EF stg9_ef[27] = {
	{ 1, 0, 0, 1, 0, 0, 0 },
	{ 37, 0, 0, 5, 0, 0, 0 },
	{ 36, 0, 0, 2, 1, 0, 0 },
	{ 30, 0, 0, 2, 4, 0, 0 },
	{ 31, 0, 0, 2, 4, 0, 0 },
	{ 32, 0, 0, 2, 4, 0, 0 },
	{ 33, 0, 0, 2, 4, 0, 0 },
	{ 34, 0, 0, 2, 4, 0, 0 },
	{ 35, 0, 0, 2, 4, 0, 0 },
	{ 0, 0, 0, 0, 0, 0, 0 },
	{ 2, 1, 0, 3, 4, 0, 0 },
	{ 2, 2, 0, 3, 5, 0, 4 },
	{ 2, 3, 0, 3, 5, 0, 8 },
	{ 2, 4, 0, 3, 6, 0, 12 },
	{ 2, 5, 0, 3, 6, 0, 16 },
	{ 2, 6, 0, 3, 9, 0, 28 },
	{ 2, 7, 0, 3, 9, 0, 4 },
	{ 2, 8, 0, 3, 10, 0, 8 },
	{ 2, 9, 0, 3, 10, 0, 12 },
	{ 2, 10, 0, 3, 10, 0, 16 },
	{ 2, 11, 0, 3, 10, 0, 28 },
	{ 2, 12, 0, 3, 10, 0, 0 },
	{ 18, 13, 0, 4, 6, 0, 0 },
	{ 18, 14, 0, 4, 4, 0, 3 },
	{ 18, 15, 0, 4, 6, 0, 6 },
	{ 18, 16, 0, 4, 4, 0, 9 },
	{ 18, 17, 0, 4, 6, 0, 5 },
} ;
static const VEC3 stg9_pos[18] = {
	{ 0.0f, 0.0f, 0.0f },
	{ -86.0f, 27.0f, -86.0f },
	{ -120.0f, 78.0f, -750.0f },
	{ 64.0f, -48.0f, -730.0f },
	{ -18.0f, 0.0f, -950.0f },
	{ 45.0f, 70.0f, -1310.0f },
	{ 77.0f, 176.0f, -1625.0f },
	{ -63.0f, 180.0f, -1660.0f },
	{ -40.0f, 272.0f, -1710.0f },
	{ 82.0f, 343.0f, -1870.0f },
	{ 228.0f, 308.0f, -2310.0f },
	{ -188.0f, 325.0f, -2450.0f },
	{ 216.0f, 495.0f, -3130.0f },
	{ 10.0f, 16.0f, -150.0f },
	{ -24.0f, 10.0f, -210.0f },
	{ -60.0f, 24.0f, -190.0f },
	{ -78.0f, 33.0f, -127.0f },
	{ 14.0f, 4.0f, -270.0f },
} ;
static const VEC3 stg9_rot[1] = {
	{ 0.0f, 0.0f, 0.0f },
} ;
/* stage 10 */
static const STG_EF stg10_ef[1] = {
	{ 0, 0, 0, 0, 0, 0, 0 },
} ;
static const VEC3 stg10_pos[1] = {
	{ 0.0f, 0.0f, 0.0f },
} ;
static const VEC3 stg10_rot[1] = {
	{ 0.0f, 0.0f, 0.0f },
} ;
static const Sint8 stg_ef_cnt[11] = { 29, 20, 18, 32, 15, 3, 6, 59, 37, 27, 1 } ;

static const STG_EF *stg_ef_tbl[11] = {
	stg0_ef, stg1_ef, stg2_ef, stg3_ef, stg4_ef, stg5_ef, stg6_ef, stg7_ef, stg8_ef, stg9_ef, stg10_ef,
} ;
static const VEC3 *stg_pos_tbl[11] = {
	stg0_pos, stg1_pos, stg2_pos, stg3_pos, stg4_pos, stg5_pos, stg6_pos, stg7_pos, stg8_pos, stg9_pos, stg10_pos,
} ;
static const VEC3 *stg_rot_tbl[11] = {
	stg0_rot, stg1_rot, stg2_rot, stg3_rot, stg4_rot, stg5_rot, stg6_rot, stg7_rot, stg8_rot, stg9_rot, stg10_rot,
} ;

/****************************************************************/
/*			The stage's models set, and its frame's work		*/
/*			cleared												*/
/****************************************************************/
void stg_ef_set( void )
{
	const STG_EF *ef ;
	PLAYER_WORK *ew ;
	int i, cnt ;
	int stage = stage_no ;
	SCR_WORK *sw ;
	const VEC3 *pos, *rot ;

	cnt = stg_ef_cnt[stage] ;
	ef = stg_ef_tbl[stage] ;
	i = 0 ;
	while( i < cnt ){
		if( ( ew = work_get( 0, 7, 1 ) ) == 0 ) return ;
		ew->work_func = stg_ef_main ;
		/* an effect's bytes, from its row: sub_no its first model, type its routine in the stage's table, sub_type its number, dir its routine's own */
		ew->sub_no = ef->no ;
		ew->obj_no = ef->no ;
		ew->obj = stage_head->obj[ef->no] ;
		ew->type = ef->kind ;
		ew->sub_type = i ;
		ew->dir = ef->dir ;
		ew->prio = ef->prio ;
		ew->timer0 = ef->timer ;
		pos = stg_pos_tbl[stage] ;
		ew->pos = ew->spd = pos[ef->pos] ;
		if( ef->pos ) ew->obj_flag |= OBJ_POS ;
		rot = stg_rot_tbl[stage] ;
		ew->rot = ew->acc = rot[ef->rot] ;
		if( ef->rot ) ew->obj_flag |= OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z ;
		ef ++ ;
		i ++ ;
	}
	sw = &scr_work ;
	sw->stg_step = 0 ;
	sw->stg_step1 = 0 ;
	sw->stg_step2 = 0 ;
	sw->stg_step3 = 0 ;
	sw->stg_timer = 0 ;
	sw->stg_cnt = 0 ;
	sw->stg_timer2 = 0 ;
	sw->stg_rot = 0.0f ;
}

/****************************************************************/
/*			The stage's frame: its work cleared, a frame's		*/
/*			wait, then the stage's own							*/
/****************************************************************/
void stg_ef_move( void )
{
	static void ( *stg_move_tbl[11] )( SCR_WORK *sw ) = {
		stg_move_0, stg_move_1, stg_move_2, stg_move_3, stg_move_4, stg_move_5,
		stg_move_6, stg_move_7, stg_move_8, stg_move_9, stg_move_10,
	} ;
	SCR_WORK *sw = &scr_work ;

	switch( sw->stg_step ){
	case 0 :
		sw->stg_step ++ ;
		sw->stg_step1 = 0 ;
		sw->stg_step2 = 0 ;
		sw->stg_step3 = 0 ;
		sw->stg_timer = 0 ;
		sw->stg_cnt = 0 ;
		sw->stg_timer2 = 0 ;
		sw->stg_rot = 0.0f ;
		break ;
	case 1 :
		sw->stg_step ++ ;
		break ;
	case 2 :
		stg_move_tbl[stage_no]( sw ) ;
		break ;
	}
}

/*==============================================================*/
/*			Stage 0: nothing									*/
/*==============================================================*/
static void stg_move_0( SCR_WORK *sw )
{
}

/*==============================================================*/
/*			Stage 1: a turn, a little a frame					*/
/*==============================================================*/
static void stg_move_1( SCR_WORK *sw )
{
	sw->stg_rot = sw->stg_rot + 0.1318359375f ;
	if( sw->stg_rot >= 360.0f ) sw->stg_rot = sw->stg_rot + -360.0f ;
}

/*==============================================================*/
/*			Stage 2: nothing									*/
/*==============================================================*/
static void stg_move_2( SCR_WORK *sw )
{
}

/*==============================================================*/
/*			Stage 3: a turn at a speed that rises and falls,	*/
/*			a step each 90 frames								*/
/*==============================================================*/
static void stg_move_3( SCR_WORK *sw )
{
	static Sint8 stg3_spd[32] = {
		2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 3, 4, 5, 6, 7, 8, 7, 6, 5, 4, 3, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
	} ;

	if( ++ sw->stg_timer2 >= 90 ){
		sw->stg_timer2 = 0 ;
		if( ++ sw->stg_timer >= 32 ) sw->stg_timer = 0 ;
	}
	sw->stg_cnt = stg3_spd[sw->stg_timer] ;
	sw->stg_rot = sw->stg_rot + sw->stg_cnt ;
	if( sw->stg_rot >= 21600.0f ) sw->stg_rot = sw->stg_rot + -21600.0f ;
}

/*==============================================================*/
/*			Stage 4: nothing									*/
/*==============================================================*/
static void stg_move_4( SCR_WORK *sw )
{
}

/*==============================================================*/
/*			Stage 5: the screen shaken once, 1200 frames in		*/
/*==============================================================*/
static void stg_move_5( SCR_WORK *sw )
{
	switch( sw->stg_step1 ){
	case 0 :
		sw->stg_step1 ++ ;
		sw->stg_timer = 1200 ;
		break ;
	case 1 :
		sw->stg_timer -- ;
		if( sw->stg_timer < 0 ){
			sw->stg_step1 ++ ;
			quake_set( 4 ) ;
		}
		break ;
	case 2 :
		break ;
	}
}

/*==============================================================*/
/*			Stage 6: nothing									*/
/*==============================================================*/
static void stg_move_6( SCR_WORK *sw )
{
}

/*==============================================================*/
/*			Stage 7: its steps counted down; in its other		*/
/*			look, a wait, then a sound each fourth of 12 steps	*/
/*==============================================================*/
static void stg_move_7( SCR_WORK *sw )
{
	switch( Sys->round_no ){
	case 0 :
	case 1 :
		switch( sw->stg_step1 ){
		case 0 :
			if( -- sw->stg_timer != -600 ) break ;
			sw->stg_step1 ++ ;
		case 1 :
			if( -- sw->stg_timer != -800 ) break ;
			sw->stg_step1 ++ ;
			break ;
		case 2 :
			if( -- sw->stg_timer != -1800 ) break ;
			sw->stg_step1 ++ ;
			break ;
		case 3 :
			break ;
		}
		break ;
	case 2 :
	default :
		switch( sw->stg_step2 ){
		case 0 :
			sw->stg_step2 ++ ;
			sw->stg_step1 = 3 ;
			sw->stg_timer = 0 ;
		case 1 :
			if( ++ sw->stg_timer < 50 ) break ;
			sw->stg_step2 ++ ;
		case 2 :
			if( ++ sw->stg_timer < 90 ) break ;
			sw->stg_step2 ++ ;
			sw->stg_timer = 0 ;
			sw->stg_cnt = 0 ;
			break ;
		case 3 :
			if( ++ sw->stg_timer >= 4 ){
				sw->stg_timer = 0 ;
				if( ++ sw->stg_cnt >= 12 ) sw->stg_step2 ++ ;
				if( ( sw->stg_cnt & 3 ) == 0 ) stg_se_req( 10 ) ;
			}
			break ;
		case 4 :
			break ;
		}
		break ;
	}
}

/*==============================================================*/
/*			Stage 8: a flash each 360 frames, 16 frames long	*/
/*==============================================================*/
static void stg_move_8( SCR_WORK *sw )
{
	if( ++ sw->stg_timer >= 360 ){
		sw->stg_timer = 0 ;
		sw->stg_step1 = 16 ;
	}
	if( sw->stg_step1 ) sw->stg_step1 -- ;
}

/*==============================================================*/
/*			Stage 9: the same, with a sound from where the		*/
/*			screen is											*/
/*==============================================================*/
static void stg_move_9( SCR_WORK *sw )
{
	Uint8 vol ;

	if( ++ sw->stg_timer >= 360 ){
		sw->stg_timer = 0 ;
		sw->stg_step1 = 16 ;
		stg_se_req( ( random() & 1 ) + 10 ) ;
		vol = ( sw->center_x.w.h + 192 ) / 48 * 8 + 64 ;
		if( vol & 0x80 ) vol = 127 ;
		stg_se_vol_req( 0, 10, vol ) ;
	}
	if( sw->stg_step1 ) sw->stg_step1 -- ;
}

/*==============================================================*/
/*			Stage 10: nothing									*/
/*==============================================================*/
static void stg_move_10( SCR_WORK *sw )
{
}

/****************************************************************/
/*			A stage model's frame, by the stage					*/
/****************************************************************/
void stg_ef_main( PLAYER_WORK *ew )
{
	static void ( *stg_ef_main_tbl[11] )( PLAYER_WORK *ew ) = {
		stg0_ef_main, stg1_ef_main, stg2_ef_main, stg3_ef_main, stg4_ef_main, stg5_ef_main,
		stg6_ef_main, stg7_ef_main, stg8_ef_main, stg9_ef_main, stg10_ef_main,
	} ;

	stg_ef_main_tbl[stage_no]( ew ) ;
}

/****************************************************************/
/*			A value along keys spread evenly over time: at now,	*/
/*			between the key it is in and the next				*/
/****************************************************************/
Float key_curve( Float *key, Sint32 time, Sint32 now, Sint32 keys )
{
	Sint32 len = time / keys ;
	Sint32 no = now / len ;

	return key[no] + ( key[( no + 1 ) % keys] - key[no] ) / len * ( now % len ) ;
}

/****************************************************************/
/*			The same, the keys taken from the last				*/
/****************************************************************/
Float key_curve_r( Float *key, Sint32 time, Sint32 now, Sint32 keys )
{
	Sint32 len = time / keys ;
	Sint32 no = keys - now / len - 1 ;

	keys = ( no - 1 ) % keys ;	/* keys now the next key */
	if( no == 0 ) keys = 0 ;
	return key[no] + ( key[keys] - key[no] ) / len * ( now % len ) ;
}

/****************************************************************/
/*			The key at now, of keys spread evenly over time		*/
/****************************************************************/
Sint16 key_get( Sint16 *key, Sint32 time, Sint32 now, Sint32 keys )
{
	return key[now / ( time / keys ) % keys] ;
}

/****************************************************************/
/*			The value at key x, along the line between two		*/
/*			points (tbl_line_get's twin)						*/
/****************************************************************/
Float stg_line_get( TBL_POINT *tbl, int x, int n )
{
	Float ret, a ;
	int i, j ;

	for( i = 0 ; i < n ; i ++ ) if( tbl[i].key > x ) break ;
	if( i == n ) ret = ( tbl + i - 1 )->val ;
	else if( i == 0 ) ret = tbl[i].val ;
	else {
		j = i - 1 ;
		a = ( Float )( x - tbl[j].key ) / ( Float )( tbl[i].key - tbl[j].key ) ;
		ret = tbl[j].val + ( ( Float )tbl[i].val - ( Float )tbl[j].val ) * a ;
	}
	return ret ;
}

/****************************************************************/
/*			The place in its stage's list of the stage's model	*/
/*			no													*/
/****************************************************************/
Sint32 stg_pos_no( int no )
{
	const STG_EF *ef ;
	const STG_EF *tbl ;

	tbl = stg_ef_tbl[stage_no] ;
	ef = &tbl[no] ;
	return ef->pos ;
}
