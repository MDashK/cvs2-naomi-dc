/* The shared player code the fighters' own modules call: the animations, and the player routines
   they share. */
#ifndef PLAYER_H
#define PLAYER_H

#include "types.h"
#include "system.h"
#include "work.h"
#include "pl_work.h"

/* a player's routine_0 */
#define PL_APPEAR	0	/* the entrance */
#define PL_FIGHT	1	/* the fight */

/* the super combo gauge's level (gauge) */
#ifdef CVS2_REV2
#define PL_GAUGE_LV	56
#else
#define PL_GAUGE_LV	48
#endif

/* the animations */
extern int pl_char_move( PLAYER_WORK *w ) ;	/* the animation moved on a frame; 0x80 once it has ended */
extern void pl_char_set( PLAYER_WORK *w, int group, int no ) ;	/* an animation started */
extern void pl_char_set2( PLAYER_WORK *w, int no ) ;
extern int pl_char_move0( PLAYER_WORK *w ) ;
extern void frame_set( PLAYER_WORK *w, FRAME_DATA *cg ) ;	/* a frame of the animation set */
extern int ef_char_move( PLAYER_WORK *w ) ;	/* an effect's animation moved on a frame */
extern int ef_char_move2( PLAYER_WORK *w ) ;	/* an effect's short animation moved on a frame */
extern void ef_char_set2( PLAYER_WORK *w, Sint32 *tbl, int no ) ;	/* one started from table tbl */

extern Uint32 random( void ) ;	/* a byte at random */
extern int start_sw_ck( void ) ;	/* start pressed on a side that plays */
extern int any_sw_ck( void ) ;	/* start or a button */
extern int entry_sw_ck( void ) ;	/* the same on the sides that entered, before they play */
extern void sub_dummy( PLAYER_WORK *w ) ;	/* does nothing; pl_scr_end_set passes its work */
extern int scr_in_ck( PLAYER_WORK *w ) ;	/* 1 while the work is on the screen */
extern int scr_in_x_ck( PLAYER_WORK *w ) ;	/* across */
extern int scr_in_y_ck( PLAYER_WORK *w ) ;	/* up and down */
extern int caldir_xyz( XYZ *from, XYZ *to ) ;	/* the direction from one place to another, 0 to 255 */
extern void dir_move( PLAYER_WORK *w, Sint16 spd ) ;	/* moved along its dir */

extern void pl_nml_set( PLAYER_WORK *w ) ;	/* back to standing in the fight */
extern void pl_crouch_set( PLAYER_WORK *w ) ;	/* back to crouching */
extern void nml_05( PLAYER_WORK *w ) ;	/* free move 5, a standing frame run at once: its timers, its moves by routine_1 */
extern void pl_act_end( PLAYER_WORK *w ) ;	/* the animation run, then back to standing once it ends */
extern void pl_atck_set( PLAYER_WORK *w, int no ) ;	/* a normal attack started */
extern void pl_atck_wait( PLAYER_WORK *w ) ;	/* an attack's step that waits */
extern void pl_spd_dir_set( PLAYER_WORK *w ) ;	/* the speed and its change in x turned to the way it faces */
extern int pl_land_ck( PLAYER_WORK *w ) ;	/* landed */
extern int pl_land_y_ck( PLAYER_WORK *w, int y ) ;	/* the same, its feet y higher */
extern void pl_move( PLAYER_WORK *w ) ;	/* moved by its speeds, which change by theirs */
extern void pl_move_x( PLAYER_WORK *w ) ;	/* the same in x */
extern void pl_move_y( PLAYER_WORK *w ) ;	/* and in y */
extern void pl_move_dir( PLAYER_WORK *w ) ;	/* pl_move, with x turned to the way it faces */
extern void pl_win_end( PLAYER_WORK *w ) ;	/* the win pose over: the system told */
extern int get_sin( int ang ) ;	/* the sine of a 16-bit angle, from the table */
extern int get_cos( int ang ) ;	/* the cosine of a 16-bit angle, from the table */
extern Sint32 sin_tbl[] ;	/* the sines of a 256-step angle, 0x10000 for one */
extern void pl_jump_fall_set( PLAYER_WORK *w ) ;	/* into the air, falling */
extern void pl_spd_clear( PLAYER_WORK *w ) ;	/* the speeds in x and y cleared */
extern void pl_spd_x_clear( PLAYER_WORK *w ) ;	/* the speeds in x cleared */
extern void pl_spd_y_clear( PLAYER_WORK *w ) ;	/* the same in y */
extern void pl_move_x_dir( PLAYER_WORK *w ) ;	/* the same in x only */
extern void pl_step_move( PLAYER_WORK *w ) ;	/* the animation's step forward (cg_prm) */
extern int pl_jump_move( PLAYER_WORK *w ) ;	/* moved by its speeds; landed */
extern void pl_floor_set( PLAYER_WORK *w ) ;	/* put on the floor */
extern void pl_land_set( PLAYER_WORK *w ) ;	/* a jump's landing: on the floor, to its landing step */
extern void pl_hit_jump_set( PLAYER_WORK *w ) ;	/* a jump from an attack that hit */
extern void pl_land_ef_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* the landing's dust, x and y from its feet */

extern void ef_hop_set( PLAYER_WORK *w ) ;	/* the effect of a hop */
extern void ef_follow_set( PLAYER_WORK *w, Sint16 time ) ;	/* an effect that follows the fighter for a time */
extern void ef_dir_set( PLAYER_WORK *w, Uint8 dir ) ;	/* an effect turned to the way given */

/* the commands, read into a command work: the stick's ways by the numbers of a keypad facing right,
   then the buttons (p a punch, k a kick, s the start button) */
extern int com_66( PLAYER_WORK *w ) ;	/* forward twice: the dash */
extern int com_44( PLAYER_WORK *w ) ;	/* back twice: the back dash */
extern int com_28( PLAYER_WORK *w ) ;	/* down then up: the super jump */
extern int com_22( PLAYER_WORK *w ) ;	/* down twice */
extern int com_88( PLAYER_WORK *w ) ;	/* up twice */
extern int com_shungoku( PLAYER_WORK *w, COM_WORK *cw ) ;	/* the light punch twice, forward, the light kick, the heavy punch, in turn */
extern int com_6hplp66( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_pp2( PLAYER_WORK *w ) ;	/* two punches at once, with its own copy */
extern int com_kk2( PLAYER_WORK *w ) ;	/* two kicks at once, with its own copy */
extern int com_pp( PLAYER_WORK *w ) ;	/* two punches together */
extern int com_kk( PLAYER_WORK *w ) ;	/* two kicks together */
extern int com_lplk( PLAYER_WORK *w ) ;	/* the light punch and kick together */
extern int com_mpmk( PLAYER_WORK *w ) ;	/* the medium punch and kick together */
extern int com_hphk( PLAYER_WORK *w ) ;	/* the heavy punch and kick together */
extern int com_6mpmk( PLAYER_WORK *w ) ;	/* forward with the medium punch and kick */
extern int com_lplk2( PLAYER_WORK *w ) ;	/* the light punch and kick together, the stick not up or down */
extern int com_16k( PLAYER_WORK *w, COM_WORK *cw ) ;	/* down-back, then forward with a kick */
extern int com_28k( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_22p( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_22k( PLAYER_WORK *w, COM_WORK *cw ) ;	/* down twice with a kick */
extern int com_2k( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_214pk( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_646p( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_236p( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_236k( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_632k( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_63214pk( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_63214k( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_632146p( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_632146k( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_1632143p( PLAYER_WORK *w, COM_WORK *cw ) ;	/* down-back, forward, down-forward, down, down-back, back, down-forward, with a punch */
extern int com_236321p( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_236321k( PLAYER_WORK *w, COM_WORK *cw ) ;	/* a half circle forward then back to down-back, with a kick */
extern int com_214123p( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_2141236p( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_214123k( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_2369k( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_2369p( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_1236p( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_6463214k( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_64632k( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_41236p( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_41236k( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_641236p( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_641236p2( PLAYER_WORK *w, COM_WORK *cw ) ;	/* com_641236p's command */
extern int com_641236k( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_1239p( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_4123641236p( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_63214p( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_623p( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_623k( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_421p( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_421k( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_214p( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_214k( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_412p( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_412k( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_214214p( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_214214k( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_2141236k( PLAYER_WORK *w, COM_WORK *cw ) ;	/* read as down, back, down-back, forward */
extern int com_236236k( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_236236p( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_236236k2( PLAYER_WORK *w, COM_WORK *cw ) ;	/* the same command, its own copy */
extern int com_236236p2( PLAYER_WORK *w, COM_WORK *cw ) ;	/* the same as com_236236p's, its own copy */
extern int com_6321463214p( PLAYER_WORK *w, COM_WORK *cw ) ;	/* com_6321463214p2's command, which it goes on to */
extern int com_6321463214k( PLAYER_WORK *w, COM_WORK *cw ) ;	/* com_6321463214k2's command */
extern int com_6321463214p2( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_6321463214k2( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_623pks( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_421pks( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_360p( PLAYER_WORK *w, COM_WORK *cw ) ;	/* the stick turned round with a punch */
extern int com_720p( PLAYER_WORK *w, COM_WORK *cw ) ;	/* the stick turned round twice with a punch */
extern int com_720k( PLAYER_WORK *w, COM_WORK *cw ) ;	/* two turns of the stick with a kick */
extern int com_360k( PLAYER_WORK *w, COM_WORK *cw ) ;	/* the stick turned round with a kick */
extern int com_360pk( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_tame46p( PLAYER_WORK *w, COM_WORK *cw ) ;	/* back held, then forward with a punch */
extern int com_tame43p( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_tame46k( PLAYER_WORK *w, COM_WORK *cw ) ;	/* back held, then forward with a kick */
extern int com_tame16k( PLAYER_WORK *w, COM_WORK *cw ) ;	/* down-back held, then forward with a kick */
extern int com_tame16p( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_tame43k( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_tame28p( PLAYER_WORK *w, COM_WORK *cw ) ;	/* down held, then up with a punch */
extern int com_tame28k( PLAYER_WORK *w, COM_WORK *cw ) ;	/* down held, then up with a kick */
extern int com_tame4646p( PLAYER_WORK *w, COM_WORK *cw ) ;	/* back held, forward, back, forward with a punch */
extern int com_tame4646k( PLAYER_WORK *w, COM_WORK *cw ) ;	/* the same with a kick */
extern int com_tame4646pk( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_tame1318k( PLAYER_WORK *w, COM_WORK *cw ) ;	/* down-back held, down-forward, down-back, up with a kick */
extern int com_tame1318p( PLAYER_WORK *w, COM_WORK *cw ) ;	/* the same with a punch */
extern int com_tame4646p2( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_tame4646k2( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_renda_p( PLAYER_WORK *w, COM_WORK *cw ) ;	/* the punches pressed fast */
extern int com_renda_k( PLAYER_WORK *w, COM_WORK *cw ) ;	/* the kicks pressed fast */
extern int com_hold_lp( PLAYER_WORK *w, COM_WORK *cw ) ;	/* the light punch held: the level by how long */
extern int com_hold_hp( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_hold_p( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_hold_lk( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_hold_hk( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_hold_lmp( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_hold_lhp( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_hold_mhp( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_hold_lmk( PLAYER_WORK *w, COM_WORK *cw ) ;	/* the light and medium kicks held and let go */
extern int com_hold_lhk( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_hold_mhk( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_hold_k( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_start( PLAYER_WORK *w ) ;	/* the start button: the taunt */
extern int com_236236s( PLAYER_WORK *w, COM_WORK *cw ) ;	/* with the start button */
extern int com_236s( PLAYER_WORK *w, COM_WORK *cw ) ;
extern int com_214s( PLAYER_WORK *w, COM_WORK *cw ) ;
extern void com_clear( COM_WORK *cw ) ;	/* a command's work cleared */

/* what the gauge and the player's state allow, and the moves started */
extern int pl_gauge_ck( PLAYER_WORK *w ) ;	/* the gauge holds a super combo */
extern int pl_gauge3_ck( PLAYER_WORK *w ) ;	/* the gauge holds a level 3 super combo */
extern int pl_gauge3_cancel_ck( PLAYER_WORK *w ) ;
extern int pl_gauge_cancel_ck( PLAYER_WORK *w ) ;
extern int pl_sa_ok_ck( PLAYER_WORK *w ) ;	/* a super combo can start now */
extern int pl_sp_ok_ck( PLAYER_WORK *w ) ;	/* a special move can start now */
extern int pl_jsp_ok_ck( PLAYER_WORK *w ) ;	/* a special move in the air can */
extern int pl_jsa_ok_ck( PLAYER_WORK *w ) ;	/* a super combo in the air can */
extern int pl_ex_ok_ck( PLAYER_WORK *w ) ;
extern int pl_shungoku_ok_ck( PLAYER_WORK *w ) ;	/* a Shun Goku Satsu can start */
extern int pl_jshungoku_ok_ck( PLAYER_WORK *w ) ;	/* the same in the air */
extern void pl_sa_set( PLAYER_WORK *w ) ;
extern void pl_sp_set( PLAYER_WORK *w ) ;
extern void pl_ex_set( PLAYER_WORK *w ) ;
extern void pl_sp_start_p( PLAYER_WORK *w, COM_WORK *cw ) ;	/* a special move, its strength from the punches */
extern void pl_sp_start_k( PLAYER_WORK *w, COM_WORK *cw ) ;	/* from the kicks */
extern void pl_sa_start_p( PLAYER_WORK *w, COM_WORK *cw ) ;	/* a super combo, its level from the punches */
extern void pl_sa_start_k( PLAYER_WORK *w, COM_WORK *cw ) ;	/* from the kicks */
extern void pl_sa3_start( PLAYER_WORK *w ) ;	/* a level 3 super combo */
extern void pl_sp_end( PLAYER_WORK *w ) ;	/* a special move's last step */
extern void pl_sa_freeze_set( PLAYER_WORK *w ) ;	/* a super combo's start: the screen stops */
extern void pl_sa_ef_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* a super combo's effect */
extern void pl_sa_flash_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* its flash alone, the first half of pl_sa_ef_set */
extern void pl_max_flash_set( PLAYER_WORK *w, int x, int y ) ;	/* the max mode's flash at x and y from the fighter, with its sounds */
extern void pl_rage_ef_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* the burst as the K groove's rage starts, at x and y from the fighter */
extern void ef_escape_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* a throw's escape's flash at x and y from the fighter */
extern void ef_parry_set( PLAYER_WORK *w ) ;	/* the parry's flash */
extern void ef_gauge_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* the flash as a fighter spends its gauge on a mode, at x and y from it */
extern void ef_ring_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* two blinking rings at x and y from the fighter (not used) */
extern void ef_charge_set( PLAYER_WORK *w ) ;	/* the gauge's charge, a glow and a bar as high as the gauge */
extern void ef_follow_dir_set( PLAYER_WORK *w, Sint16 time ) ;	/* ef_follow_set's effect turned by the fighter's facing (not used) */
extern void ef_back_dust_set( PLAYER_WORK *w ) ;	/* a puff of dust at the feet of a fighter pushed back by a hit */
extern void ef_blow_spark_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* a blow's spark at x and y from the fighter */
extern void ef_attr_set( PLAYER_WORK *w, int no ) ;	/* the glow of a hit's element (dm_elem) round the fighter */
extern void ef_piyo_set( PLAYER_WORK *w ) ;	/* the stars over a dizzy fighter */
extern void pl_groove_ef_set( PLAYER_WORK *w, int no ) ;	/* an effect of a move, drawn by the fighter's groove */
extern void pl_sa_atck_set( PLAYER_WORK *w ) ;
extern void pl_sa_shot_set( PLAYER_WORK *w ) ;
extern void pl_chouhatsu_set( PLAYER_WORK *w ) ;	/* the taunt */
extern void pl_catch_set( PLAYER_WORK *w, int no ) ;	/* the opponent thrown */
extern void pl_catch_move( PLAYER_WORK *w ) ;	/* the thrown opponent held at the throw's place */
extern void pl_catch_pos_set( PLAYER_WORK *w ) ;	/* the thrown opponent placed by the thrower's frame */
extern int pl_cc_ok_ck( PLAYER_WORK *w ) ;	/* a custom combo can start now */
extern int pl_max_ok_ck( PLAYER_WORK *w ) ;	/* the max mode can start now */
extern void pl_ex_gauge_sub( PLAYER_WORK *w ) ;	/* the gauge an EX move takes, taken */
extern int pl_chain_ck( PLAYER_WORK *w ) ;	/* an attack chained into the next */
extern void pl_atck_cancel_set( PLAYER_WORK *w ) ;
extern void pl_guard_break_clear( void ) ;	/* both broken guards mended in time */
extern void pl_box_change( PLAYER_WORK *w, Uint8 no ) ;	/* another set of boxes and attacks */
extern void pl_box_change2( PLAYER_WORK *w, Uint8 no ) ;
extern int pl_hitstop_ck( PLAYER_WORK *w ) ;	/* the frames a hit stops it counted down: 1 while they last */
extern void pl_dash( PLAYER_WORK *w ) ;	/* the dash's hop, forward or back */
extern void pl_run( PLAYER_WORK *w ) ;	/* the run, in the grooves that run */
extern void pl_roll( PLAYER_WORK *w ) ;	/* the roll, in the grooves that roll */
extern void pl_roll_start( PLAYER_WORK *w ) ;
extern void pl_roll_move( PLAYER_WORK *w ) ;
extern int pl_sa_freeze_ck( void ) ;	/* either side's super combo stops the screen */
extern int pl_dist_atck_set( PLAYER_WORK *w ) ;	/* an attack picked by the opponent's distance and height */
extern int pl_em_atck_set( PLAYER_WORK *w ) ;	/* the opponent's coming attack copied */


/* the fighters' shots and effects */
extern PLAYER_WORK *shl00_hadou_set( PLAYER_WORK *w, Uint8 type ) ;	/* Ryu's Hadouken: 0, 1 Shakunetsu, 2 to 4 Shinkuu */
extern void shl00_ef_set( PLAYER_WORK *w, Uint8 type ) ;	/* an effect of Ryu's: 0 the whirl under his air Shinkuu Tatsumaki */
extern void shl00_ef_init( PLAYER_WORK *w ) ;	/* Ryu's effects set up (nothing calls it) */
extern void shl01_ef_init( PLAYER_WORK *w ) ;	/* Ken's effects set up */
extern void shl01_ef_set( PLAYER_WORK *w, Uint8 type ) ;	/* his Shoryuken's flame */
extern PLAYER_WORK *shl01_hadou_set( PLAYER_WORK *w, Uint8 type ) ;	/* his Hadouken */
extern PLAYER_WORK *shl02_ef_init( PLAYER_WORK *w ) ;	/* Chun-Li's effects set up, the work */
extern PLAYER_WORK *shl02_ef_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* an effect of Chun-Li's: 0 the thing of one of her entrances; its work */
extern PLAYER_WORK *shl02_kikou_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* her Kikouken: 0, 1 Kikoushou */
extern PLAYER_WORK *shl03_ef_init( PLAYER_WORK *w ) ;	/* Guile's effects set up, the work */
extern PLAYER_WORK *shl03_sonic_set( PLAYER_WORK *w, Uint8 type ) ;	/* his Sonic Boom: 0, 1 the Sonic Hurricane, 2 the entrance's */
extern int pl_jcatch_ck( PLAYER_WORK *w, int no ) ;	/* the same in the air: not 0 if it takes */
extern int pl_jcatch2_ck( PLAYER_WORK *w, int no ) ;	/* the opponent grabbed from the air, as pl_jcatch_ck, by more of its states */
extern int pl_jcatch3_ck( PLAYER_WORK *w, int no ) ;	/* an opponent on the ground grabbed from the air: 1 */
extern int pl_jcatch4_ck( PLAYER_WORK *w, int no ) ;	/* the opponent grabbed from the air, as pl_jcatch_ck, by fewer of its states */
extern int pl_catch_ck( PLAYER_WORK *w, int no ) ;	/* the opponent grabbed with throw no, if it can be: 1 */
extern int pl_catch2_ck( PLAYER_WORK *w, int no ) ;	/* as pl_catch_ck, by more of the opponent's states */
extern int pl_catch_stand_ck( PLAYER_WORK *w, int no ) ;	/* the same, for an opponent standing */
extern void pl_catch_em_set( PLAYER_WORK *w ) ;	/* the grabbed opponent held */
extern int pl_catch_hit_set( PLAYER_WORK *w, int no ) ;	/* a throw's hit on the one held; 1 once it is beaten */
extern int pl_catch_hit2_set( PLAYER_WORK *w, int no ) ;	/* the same, with no combo, gauge or score */
extern void pl_catch_last_set( PLAYER_WORK *w, int no ) ;	/* a throw's last hit: the opponent knocked into its damage */
extern int pl_catch_hold_hit_set( PLAYER_WORK *w, int no ) ;	/* a hit on the one held that keeps the hold; 1 once it is out */
extern void pl_catch_renda_move( PLAYER_WORK *w ) ;	/* a hold sped up by the buttons pressed */
extern int pl_catch_escape_ck( PLAYER_WORK *w, PLAYER_WORK *em ) ;	/* the one held breaks out by its buttons: 1 */
extern void ef_at2_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* another effect at a place by the fighter */
extern void ef_at3_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* and another */
extern void ef_at_em_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* a burst and its pieces at a place by the fighter's opponent */
extern void ef_at4_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* and a fourth */
extern void ef_hit_mark_set( PLAYER_WORK *w ) ;	/* a hit's mark where it met (hit_mark_x, hit_mark_y) */
extern int pl_atck_ck( PLAYER_WORK *w ) ;	/* a normal attack started by the light buttons: 1 */
extern PLAYER_WORK *shl04_ef_init( PLAYER_WORK *w ) ;	/* Zangief's effects set up, the work */
extern void shl04_ef_set( PLAYER_WORK *w, Uint8 type ) ;	/* an effect of Zangief's: 0 the whirl under his Double Lariat */
extern PLAYER_WORK *shl05_fire_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* his shots: 0 the Yoga Fire, 1 the Flame, 2 the Blast */
extern PLAYER_WORK *shl05_ef_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* an effect of Dhalsim's: 0 the picture of his entrance; its work */
extern PLAYER_WORK *shl06_ef_init( PLAYER_WORK *w ) ;	/* E. Honda's effects set up, the work */
extern PLAYER_WORK *shl06_ef_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* an effect of E. Honda's: 0 the picture of his stamp; its work */
extern PLAYER_WORK *shl06_musou_set( PLAYER_WORK *w ) ;	/* the Oni-Musou's effect */
extern PLAYER_WORK *shl07_ef_init( PLAYER_WORK *w ) ;	/* Blanka's effects set up, the work */
extern void shl07_ef_set( PLAYER_WORK *w, Uint8 type ) ;	/* the Ground Shave's sparks, by its step */
extern PLAYER_WORK *shl08_piece_set( PLAYER_WORK *w, Sint8 kind ) ;	/* a piece of Vega's (nothing sets one) */
extern PLAYER_WORK *shl08_ef_init( PLAYER_WORK *w ) ;	/* Vega's claw set up, the work */
extern PLAYER_WORK *shl09_ef_init( PLAYER_WORK *w ) ;	/* Sagat's */
extern PLAYER_WORK *shl09_shot_set( PLAYER_WORK *w, Uint8 type ) ;	/* his Tiger Shot: 0, 1 the Ground Tiger Shot, 2 to 7 the Tiger Cannon's */
extern PLAYER_WORK *shl08_mask_init( PLAYER_WORK *w ) ;	/* his mask, which a hit can knock off, the work */
extern PLAYER_WORK *shl08_win_ef_set( PLAYER_WORK *w ) ;	/* the effect of his second win pose, the work */
extern PLAYER_WORK *shl08_ef_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* an effect of Vega's: 0 the thing he tosses, 1 the thing that drops as he comes in; its work */
extern PLAYER_WORK *shl10_ef_init( PLAYER_WORK *w ) ;	/* M. Bison's effects set up */
extern PLAYER_WORK *shl10_ef_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* an effect of M. Bison's: 0 his glow, 1 the cape of his entrance, 2 his warp's shadows (no 1 the other way); its work */
extern PLAYER_WORK *shl10_shot_set( PLAYER_WORK *w ) ;	/* his Psycho Shot, by the button's strength */
extern void shl15_ef_init( PLAYER_WORK *w ) ;	/* Evil Ryu's effects set up */
extern void shl34_ef_init( PLAYER_WORK *w ) ;	/* Joe Higashi's effects set up */
extern PLAYER_WORK *shl34_ef_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* an effect of Joe's */
extern PLAYER_WORK *shl34_ef2_set( PLAYER_WORK *w, Uint8 no ) ;	/* another effect of his level 3 super combo */
extern PLAYER_WORK *shl34_shot_ef_set( PLAYER_WORK *sw, Uint8 type ) ;	/* an effect on one of his tornados, which it follows */
extern PLAYER_WORK *shl34_shot_set( PLAYER_WORK *w, Uint8 type ) ;	/* his tornados: 0 the Hurricane Upper's, 1 to 6 the Screw Upper's, by its level */
extern PLAYER_WORK *shl21_haki_set( PLAYER_WORK *w ) ;	/* Kim's Haki Kyaku: the floor's crack */
extern PLAYER_WORK *shl11_ef_init( PLAYER_WORK *w ) ;	/* Sakura's effects set up */
extern PLAYER_WORK *shl11_win_ef_set( PLAYER_WORK *w ) ;	/* the effect of her third win pose */
extern PLAYER_WORK *shl11_hadou_set( PLAYER_WORK *w, Uint8 type ) ;	/* her Hadouken: 0 held, 1 to 3 the Shinkuu's, 4 the plain one */
extern PLAYER_WORK *shl12_appear_set( PLAYER_WORK *w, Uint8 type ) ;	/* Cammy's entrance effect */
extern PLAYER_WORK *shl13_ef_init( PLAYER_WORK *w ) ;	/* Akuma's effects set up */
extern void shl13_ef_set( PLAYER_WORK *w, Uint8 type ) ;	/* an effect of Akuma's: 0 the mark on his frames, 1 and 2 the pictures that fade out and in beside him, 3 one that follows his frames, 4 the mark at the screen's middle; 5 on the Dreamcast, a solid one beside him */
extern PLAYER_WORK *shl13_hadou_set( PLAYER_WORK *w, Uint8 type ) ;	/* his shots: 0 the Gou Hadouken, 1 the Zankuu, 2 to 4 the Shakunetsu, 5 to 7 the Messatsu Gou Hadou, 8 to 10 the Tenma Gou Zankuu */
extern void shl15_ef_set( PLAYER_WORK *w, Uint8 type ) ;	/* an effect of Evil Ryu's: 0 the mark at the screen's middle */
extern PLAYER_WORK *shl15_hadou_set( PLAYER_WORK *w, Uint8 type ) ;	/* his shots: 0 the Hadouken, 1 the Shakunetsu, 2 to 4 the Shinkuu Hadouken, 5 the level 3 one */
extern PLAYER_WORK *shl16_ef_init( PLAYER_WORK *w ) ;	/* Kyo's effects set up */
extern void shl16_ef_set( PLAYER_WORK *w, Uint8 type ) ;	/* an effect of Kyo's, his flames */
extern void shl16_fire_set( PLAYER_WORK *w, Uint8 type, Sint16 x, Sint16 y ) ;	/* his flames, at a place by him */
extern PLAYER_WORK *shl16_shot_set( PLAYER_WORK *w, Uint8 type ) ;	/* his shots: 0 the Orochinagi's flame */
extern void shl17_ef_init( PLAYER_WORK *w ) ;	/* Iori's effects set up */
extern void shl17_ef_set( PLAYER_WORK *w, Uint8 type ) ;	/* an effect of Iori's */
extern PLAYER_WORK *shl17_shot_set( PLAYER_WORK *w, Uint8 type ) ;	/* his shots: 0 the Yami Barai, 1 the Saika's flame */
extern void shl17_fire_set( PLAYER_WORK *w, Uint8 type, Sint16 x, Sint16 y ) ;	/* a fire of Iori's at a place by him */
extern void shl17_shot_ef_set( PLAYER_WORK *sw ) ;	/* a flame where his shot sw is */
extern PLAYER_WORK *shl18_ef_init( PLAYER_WORK *w ) ;	/* Terry's effects set up */
extern void shl18_ef_set( PLAYER_WORK *w, Uint8 type ) ;	/* an effect of Terry's */
extern PLAYER_WORK *shl18_shot_set( PLAYER_WORK *w, Uint8 type ) ;	/* his shots: 0 to 2 the Power Geyser's blasts, 6 to 8 the Power Wave */
extern PLAYER_WORK *shl19_ef_init( PLAYER_WORK *w ) ;	/* Ryo's effects set up */
extern PLAYER_WORK *shl19_shot_set( PLAYER_WORK *w, Uint8 type ) ;	/* his shots: 0 the Ko-Ou Ken, 1 it in the air, 2 the Haoh Shoukou Ken */
extern PLAYER_WORK *shl20_ef_init( PLAYER_WORK *w ) ;	/* Mai's effects set up */
extern void shl20_ef_set( PLAYER_WORK *w, Uint8 type ) ;	/* her flames through the Hishou Ryuu En Jin, set by nothing */
extern PLAYER_WORK *shl20_part_set( PLAYER_WORK *mw ) ;	/* her loose part behind one of her works; the work */
extern PLAYER_WORK *shl20_shot_set( PLAYER_WORK *w, Uint8 type ) ;	/* her shots: 0 the Ka Chou Sen, 1 and 5 the Ryuu En Bu's flame, 2, 3 and 6 the Kagerou no Mai's */
extern PLAYER_WORK *shl14_ef_set( PLAYER_WORK *w, Uint8 no ) ;	/* Morrigan's bats: 0 to 3 in the fight, 4 to 7 in her entrance and win poses; the work */
extern PLAYER_WORK *shl14_ef2_set( PLAYER_WORK *w, PLAYER_WORK *pw, Uint8 type ) ;	/* the bats as she leaves the Darkness Illusion */
extern PLAYER_WORK *shl14_back_set( PLAYER_WORK *mw ) ;	/* her loose part behind one of her works; the work */
extern PLAYER_WORK *shl14_ef3_set( PLAYER_WORK *w, Uint8 no, Uint8 type ) ;	/* her other effects: 0 to 3 following her dash, 4 the bits off her, 5 a picture stepped by her buttons, 6 the Vector Drain's, 7 one at a place by its type, 8 one held to her opponent; the work */
extern PLAYER_WORK *shl14_soul_set( PLAYER_WORK *w ) ;	/* her Soul Fist */
extern PLAYER_WORK *shl14_shower_set( PLAYER_WORK *w ) ;	/* the Finishing Shower's shots */
extern PLAYER_WORK *shl14_jsoul_set( PLAYER_WORK *w ) ;	/* the Soul Fist in the air */
extern PLAYER_WORK *shl14_jshower_set( PLAYER_WORK *w ) ;	/* the Finishing Shower in the air */
extern void shl14_illusion_set( PLAYER_WORK *w ) ;	/* the Darkness Illusion's screen, once it catches */
extern PLAYER_WORK *shl35_ef_init( PLAYER_WORK *w ) ;	/* Eagle's effects set up */
extern PLAYER_WORK *shl35_ef_set( PLAYER_WORK *w ) ;	/* the flash of his counter super combo's swings */
extern PLAYER_WORK *shl35_repel_set( PLAYER_WORK *w, PLAYER_WORK *sw ) ;	/* a shot he knocks back */
extern void shl36_ef_init( PLAYER_WORK *w ) ;	/* Maki's effects set up */
/* shl36_ef.c defines it with type a Uint8; pl36.c was built against a prototype with type an int
   (pl36_rakuyo9's zero stores show it) */
#ifdef SHL36_EF_SET_NEW
extern PLAYER_WORK *shl36_ef_set( PLAYER_WORK *w, Uint8 type ) ;	/* an effect of hers */
#else
extern void shl36_ef_set( PLAYER_WORK *w, int type ) ;
#endif
extern void shl37_ef_init( PLAYER_WORK *w ) ;	/* Kyosuke's effects set up */
extern PLAYER_WORK *shl37_ef_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* an effect of Kyosuke's */
extern PLAYER_WORK *shl37_shot_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* his cutters and the level 3's blows */
extern void shl38_ef_init( PLAYER_WORK *w ) ;	/* Athena's effects set up */
extern PLAYER_WORK *shl38_ef_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* an effect of Athena's */
extern PLAYER_WORK *shl38_shot_set( PLAYER_WORK *w, Uint8 type ) ;	/* her shots: 0 the Psycho Ball, 1 the reflector, 2 and 3 the super combo's balls, 4 their shot */
extern PLAYER_WORK *shl39_ef_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* an effect of Chang's */
extern PLAYER_WORK *shl39_shot_set( PLAYER_WORK *w, Uint8 type ) ;	/* his shots: 0 his iron ball, kept at shot_w from the start, 1 the punches pressed fast's */
extern void shl40_ef_init( PLAYER_WORK *w ) ;	/* Todoh's effects set up */
extern PLAYER_WORK *shl40_ef_set( PLAYER_WORK *w, Uint8 type ) ;	/* an effect of Todoh's */
extern PLAYER_WORK *shl40_shot_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* his waves: 0 the Kuuga, 1 upward, 2 in the air, 3 the super combo's; each in pieces by no */
extern void shl41_ef_init( PLAYER_WORK *w ) ;	/* Rock's effects set up */
extern void shl41_ef_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* an effect of Rock's */
extern void shl41_shot_ef_set( PLAYER_WORK *sw ) ;	/* his effect at his shot sw's place */
extern PLAYER_WORK *shl41_shot_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* his shots: 0 and 1 the Reppuken, 3 the Shine Knuckle's; the last set is his shot_w */
extern void pl41_counter_hit( PLAYER_WORK *w ) ;	/* Rock's Crack Counter: an attack caught, the kick up starts */
extern void shl42_ef_init( PLAYER_WORK *w ) ;	/* Hibiki's effects set up */
extern PLAYER_WORK *shl42_ef_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* an effect of Hibiki's */
extern void shl43_ef_init( PLAYER_WORK *w ) ;	/* Haohmaru's effects set up */
extern void shl43_ef_set( PLAYER_WORK *w, Uint8 no ) ;	/* an effect of Haohmaru's */
extern PLAYER_WORK *shl43_shot_set( PLAYER_WORK *w, Uint8 type ) ;	/* his shots: 0 the tornado; the last set is his shot_w */
extern void shl44_ef_init( PLAYER_WORK *w ) ;	/* Yun's effects set up */
extern void shl44_ef_set( PLAYER_WORK *w, Sint8 type, Sint8 no ) ;	/* an effect of Yun's */
extern PLAYER_WORK *shl44_shot_set( PLAYER_WORK *w, Uint8 type ) ;	/* his shots: 0 the kick super's, 1 the level 3 dive's throw, 2 the stamping palm's */
extern PLAYER_WORK *shl45_ef_init( PLAYER_WORK *w ) ;	/* Shin Gouki's effects set up */
extern void shl45_ef_set( PLAYER_WORK *w, Uint8 type ) ;	/* an effect of Shin Gouki's */
extern PLAYER_WORK *shl45_hadou_set( PLAYER_WORK *w, Uint8 type ) ;	/* his shots: 1 the Zankuu Hadouken, 2 to 4 the Shakunetsu, 5 to 7 the Messatsu Gou Hadou, 8 to 10 the Tenma Gou Zankuu */
extern PLAYER_WORK *shl46_ef_init( PLAYER_WORK *w ) ;	/* God Rugal's effects set up */
extern void shl46_ef_set( PLAYER_WORK *w, Uint8 no ) ;	/* an effect of God Rugal's */
extern PLAYER_WORK *shl46_shot_set( PLAYER_WORK *w, Uint8 no ) ;	/* his shots, by the move */
extern PLAYER_WORK *shl47_ef_init( PLAYER_WORK *w ) ;	/* Rolento's effects set up */
extern PLAYER_WORK *shl47_dash_ef_set( PLAYER_WORK *w, Uint8 end ) ;	/* the dust of his dash, every eighth frame or at its end */
extern PLAYER_WORK *shl47_ef_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* an effect of Rolento's */
extern void shl47_puff_set( PLAYER_WORK *w ) ;	/* four puffs about a fighter */
extern PLAYER_WORK *shl47_shot_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* his grenades and shots */
extern void shl47_spark_set( PLAYER_WORK *w ) ;	/* a blow's spark 16 up from a work of his, and its sound */
extern void shl47_spark_set2( PLAYER_WORK *w ) ;	/* the same at a place picked at random */
extern void pl35_repel_hit( PLAYER_WORK *w, PLAYER_WORK *sw ) ;	/* a shot met by his swing */
extern void pl35_counter_hit( PLAYER_WORK *w ) ;	/* an attack caught by his counter super combo */
extern void pl22_atemi_set( PLAYER_WORK *w ) ;	/* Geese's counter: an attack caught, the throw starts */
extern void shl22_ef_init( PLAYER_WORK *w ) ;	/* Geese Howard's effects set up */
extern void shl22_ef_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* an effect of Geese's */
extern PLAYER_WORK *shl22_reppu_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* his shots: 0 the Shippuken, 1 and 2 the Reppuken, 3 the Raging Storm's and the three shots */
extern void pl23_sadomazo_hit( PLAYER_WORK *w ) ;	/* Yamazaki's counter: an attack caught, the blow back starts */
extern void pl23_baigaeshi_hit( PLAYER_WORK *w, PLAYER_WORK *sw ) ;	/* a shot met by his Baigaeshi, and lost */
extern void shl23_ef_init( PLAYER_WORK *w ) ;	/* Ryuji Yamazaki's effects set up */
extern void shl23_ef_set( PLAYER_WORK *w, Uint8 no ) ;	/* an effect of Yamazaki's */
extern PLAYER_WORK *shl23_shot_set( PLAYER_WORK *w, Uint8 no ) ;	/* the shot the Baigaeshi sends back, by its strength */
extern PLAYER_WORK *shl24_ef_init( PLAYER_WORK *w ) ;	/* Raiden's effects set up */
extern void shl24_ef_set( PLAYER_WORK *w, Uint8 type ) ;	/* a flash of his, set by nothing */
extern PLAYER_WORK *shl24_shot_set( PLAYER_WORK *w, Uint8 no ) ;	/* his mist: 0 the Dokugiri's, 1 the super combo's */
extern PLAYER_WORK *shl25_ef_init( PLAYER_WORK *w ) ;	/* Rugal's effects set up */
extern void shl25_ef_set( PLAYER_WORK *w, Uint8 no ) ;	/* an effect of Rugal's: 0 to 3 his entrances', 4 to 6 his special move 8's */
extern PLAYER_WORK *shl25_shot_set( PLAYER_WORK *w, Uint8 no ) ;	/* his shots, by the move */
extern PLAYER_WORK *shl26_ef_init( PLAYER_WORK *w ) ;	/* Vice's effects set up */
extern void shl26_ef_set( PLAYER_WORK *w, Uint8 no ) ;	/* an effect of Vice's: 0 to 3 and 5 to 8 her grabs' and slams', 43 on a picture of her frames' */
extern void shl27_ef_init( PLAYER_WORK *w ) ;	/* Benimaru's effects set up */
extern void shl27_third_ef_init( PLAYER_WORK *w ) ;	/* the third loose part of shl27_init alone, set up */
extern void shl27_ef_set( PLAYER_WORK *w, Uint8 no ) ;	/* an effect of Benimaru's */
extern PLAYER_WORK *shl27_shot_set( PLAYER_WORK *w, Uint8 no ) ;	/* his shots, by the move */
extern void shl28_ef_init( PLAYER_WORK *w ) ;	/* Yuri's effects set up */
extern PLAYER_WORK *shl28_shot_set( PLAYER_WORK *w, Uint8 no ) ;	/* her shots, by the move */
extern void shl29_ef_init( PLAYER_WORK *w ) ;	/* King's effects set up */
extern void shl29_ef_set( PLAYER_WORK *w, Uint8 no ) ;	/* an effect of hers */
extern PLAYER_WORK *shl29_shot_set( PLAYER_WORK *w, Uint8 no ) ;	/* her kicked shots, by the move */
extern void shl30_ef_init( PLAYER_WORK *w ) ;	/* Nakoruru's effects set up */
extern PLAYER_WORK *shl30_ef_set( PLAYER_WORK *w, Uint8 no ) ;	/* an effect of hers, its work */
extern void shl30_hawk_set( PLAYER_WORK *w ) ;	/* Mamahaha, her hawk, set up to follow her */
extern PLAYER_WORK *shl30_hawk_shot_set( PLAYER_WORK *ew, Uint8 kind, Uint8 no ) ;	/* a shot of Mamahaha's, its work */
extern PLAYER_WORK *shl30_shot_set( PLAYER_WORK *w, Uint8 no, Uint8 kind ) ;	/* her shots, by the move */
extern void pl30_dir_move( PLAYER_WORK *w, int spd ) ;	/* a move along its dir */
extern int pl30_dir_get( XYZ *from, XYZ *to ) ;	/* the direction, 0 to 31, from one place to another */
extern void shl31_ef_init( PLAYER_WORK *w ) ;	/* Orochi Iori's effects set up */
extern void shl31_ef_set( PLAYER_WORK *w, Uint8 no ) ;	/* an effect of his */
extern PLAYER_WORK *shl32_ef_set( PLAYER_WORK *w, Sint8 type, Sint8 no ) ;	/* an effect of Balrog's */
extern PLAYER_WORK *shl32_shot_set( PLAYER_WORK *w, Uint8 no ) ;	/* his shots: 0 the Gigaton Blow's */
extern PLAYER_WORK *shl33_shot_set( PLAYER_WORK *w, Uint8 type ) ;	/* his Gadouken: 0, 1 to 3 the Shinkuu Gadouken's by its level */
extern PLAYER_WORK *shl04_banish_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* the Banishing Flat's effect */
extern void quake_set( Uint8 no ) ;	/* the screen shaken */
extern void pl_disp_off( void ) ;	/* both fighters hidden, the screen dark */
extern void pl_disp_on( PLAYER_WORK *em ) ;	/* both shown again */
extern void pl_disp_off2( void ) ;	/* the same as pl_disp_off */
extern void pl_disp_flash( void ) ;	/* the screen white behind both fighters, for a throw's flash */
extern void pl_disp_flash_end( PLAYER_WORK *em ) ;	/* both shown again and the back's colour back */
extern void s3l_vol_set( Uint8 vol ) ;	/* the song's volume */
extern void s3l_fade_in_set( Uint16 time ) ;	/* the song faded back in */
extern void ef_land_shake_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* a heavy landing's dust, with a shake */
extern void ef_slam_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* the dust as someone is slammed down */
extern void ef_wall_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* the dust as someone hits the screen's side, with a shake */
extern void ef_blow_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* a blow's spark at x and y from the fighter, with the pad's shake */
extern void ef_at_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* a small hit's sparks at x and y from the fighter */
extern void hit_spark_set( PLAYER_WORK *w ) ;	/* the sparks where the attack hit, by its kind, and the pieces */
extern void ef_atemi_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* the flash as a counter catches an attack */
extern void ef_guard_set( PLAYER_WORK *w ) ;	/* a guarded hit's sparks at its place (hit_mark_x, hit_mark_y) */
extern void ef_spark1_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* a spark, of kind 3, at x and y from the fighter */
extern void ef_spark2_set( PLAYER_WORK *w, Sint16 x, Sint16 y ) ;	/* two sparks, of kinds 3 and 5, at x and y from the fighter */
extern void ef_guard2_set( PLAYER_WORK *w ) ;	/* the other guard's burst at the hit's place, with sound 68 */

/* bonus.c: the bonus messages, each side's three lines of them, and the round's bonuses */
extern void bonus_finish_set( PLAYER_WORK *w, Sint32 pts ) ;	/* the finishing hit's points, for a player's side */
extern void bonus_init( void ) ;	/* each side's work and its three lines */
extern int bonus_finish_ck( void ) ;	/* 1 when the round is over, by a beaten fighter or the time, and the win pose taken */
extern void bonus_round_calc( Sint8 side ) ;	/* a side's bonuses for the round won, in its score */
extern void bonus_round_disp( Sint8 side, Uint8 last ) ;	/* their messages: the first ones, or the last (last != 0) */
extern void bonus_end( Sint8 side ) ;	/* a side's lines ended */

/* se_req.c: the fighters' sounds: shared ones and their own, panned to where they stand */
extern void pl_se_set( PLAYER_WORK *w, Uint8 no ) ;	/* a sound of the shared ones, by the fighter */
extern void ef_se_set( PLAYER_WORK *w, Uint8 no ) ;	/* the same, for an effect (by its char_side) */
extern void pl_sound_set( PLAYER_WORK *w, Uint8 no ) ;	/* one of the character's sounds */
extern void ef_sound_set( PLAYER_WORK *w, Uint8 no ) ;	/* the same, for an effect */
extern void stg_obj_se_req( PLAYER_WORK *w, Uint8 no ) ;	/* the stage's sound no, from where its model is */
extern void stg_se_pan_req( PLAYER_WORK *w, Uint8 no, int pan ) ;	/* moved to pan */
extern void stg_se_vol_req( PLAYER_WORK *w, Uint8 no, Uint8 vol ) ;	/* its volume */
extern void dm_cry_req( PLAYER_WORK *w ) ;	/* its cry, once (ko_flag) */
extern void dm_cry2_req( PLAYER_WORK *w ) ;
extern void dm_voice_req( PLAYER_WORK *w ) ;	/* its cry, and now and then a voice of pain */
extern void dm_hit_voice_req( PLAYER_WORK *w ) ;	/* the same, by the strength of the hit */
extern void dm_air_voice_req( PLAYER_WORK *w ) ;	/* the same, in the air or not */
extern void dm_voice_sel_req( PLAYER_WORK *w, int kind ) ;	/* one of the three */
extern void pl_se0_set( PLAYER_WORK *w ) ;	/* its cry 54, and shared sound 0 */
extern void pl_se1_set( PLAYER_WORK *w ) ;	/* the same, sound 1 */
extern void pl_se2_set( PLAYER_WORK *w ) ;
extern void pl_se4_set( PLAYER_WORK *w ) ;
extern void pl_se5_set( PLAYER_WORK *w ) ;
extern void pl_se6_set( PLAYER_WORK *w ) ;
extern void pl_se0_8_set( PLAYER_WORK *w ) ;	/* its cry, and sound 0, or 8 by its opponent's blade_flag */
extern void pl_se1_9_set( PLAYER_WORK *w ) ;
extern void pl_se2_10_set( PLAYER_WORK *w ) ;
extern void pl_se16_set( PLAYER_WORK *w ) ;	/* its cry, and shared sound 16 */
extern void pl_se17_set( PLAYER_WORK *w ) ;
extern void pl_se18_set( PLAYER_WORK *w ) ;
extern void pl_se19_set( PLAYER_WORK *w ) ;
extern void pl_se20_set( PLAYER_WORK *w ) ;
extern void pl_se21_set( PLAYER_WORK *w ) ;
extern void pl_se50_set( PLAYER_WORK *w ) ;	/* shared sound 50 */
extern void pl_se51_set( PLAYER_WORK *w ) ;
extern void pl_se52_set( PLAYER_WORK *w ) ;
extern void pl_se53_set( PLAYER_WORK *w ) ;
extern void pl_se62_set( PLAYER_WORK *w ) ;
extern void pl_se54_set( PLAYER_WORK *w ) ;
extern void pl_se75_set( PLAYER_WORK *w ) ;
extern void pl_se63_set( PLAYER_WORK *w ) ;
extern void pl_se55_set( PLAYER_WORK *w ) ;
extern void pl_jump_se_set( PLAYER_WORK *w ) ;	/* the jump's sound */
extern void pl_land_se_set( PLAYER_WORK *w ) ;	/* the landing's sound */
extern void pl_se49_set( PLAYER_WORK *w ) ;
extern void pl_down_se_set( PLAYER_WORK *w ) ;	/* the fall's sound, by its weight */
extern void pl_se33_set( PLAYER_WORK *w ) ;	/* shared sound 33, and its sound 69 */
extern void pl_se76_set( PLAYER_WORK *w ) ;	/* shared sound 76, and its opponent's cry 54 */
extern void pl_hit_se_set( PLAYER_WORK *w ) ;	/* the sound of a blow, by its strength and the two fighters */
extern void pl_se68_set( PLAYER_WORK *w ) ;	/* shared sound 68, and its sound 5 */
extern void pl_catch_voice_set( PLAYER_WORK *w ) ;	/* the grabbed opponent's cry */
extern void pl_se48_set( PLAYER_WORK *w ) ;
extern void pl_groove_se_set( PLAYER_WORK *w ) ;	/* the menus' sound of its groove */
extern void pl_sys_se98_set( PLAYER_WORK *w ) ;	/* the menus' sound 98, from where it stands */
extern void pl_groove_se2_set( PLAYER_WORK *w ) ;	/* a shared sound of its groove */
extern void pl_se79_set( PLAYER_WORK *w ) ;	/* shared sound 79, for some grooves */
extern void pl_se66_set( PLAYER_WORK *w ) ;
extern void pl_se67_set( PLAYER_WORK *w ) ;
extern void pl_sound15_set( PLAYER_WORK *w ) ;	/* its sound 15 */
extern void pl_sound6_set( PLAYER_WORK *w ) ;	/* its sound 6 or 7, and shared sound 63 */
extern void pl_se55b_set( PLAYER_WORK *w ) ;	/* shared sound 55 alone */
extern void pl_sound14_set( PLAYER_WORK *w ) ;
extern void pl_sound16_set( PLAYER_WORK *w ) ;
extern void pl_sound17_set( PLAYER_WORK *w ) ;
extern void pl_sound18_set( PLAYER_WORK *w ) ;
extern void pl_gauge_se_set( PLAYER_WORK *w ) ;	/* the gauge's level's sound, by its groove */
extern void pl_sound64_set( PLAYER_WORK *w ) ;
extern void pl_sound65_set( PLAYER_WORK *w ) ;
extern void pl_sound66_set( PLAYER_WORK *w ) ;
extern void pl_sound67_set( PLAYER_WORK *w ) ;
extern void pl_sound68_set( PLAYER_WORK *w ) ;
extern Sint16 *voice_tbl[PL_MAX] ;	/* each character's voices: a sound and the frames it lasts */
extern int pl_voice_set( PLAYER_WORK *w, int no ) ;	/* one of the character's voices: the frames it lasts */
extern void ef_se42_set( PLAYER_WORK *w ) ;	/* shared sound 42, by char_side */
extern void pl_se41_set( PLAYER_WORK *w ) ;	/* shared sound 41, and both fighters' sound 5 */
extern void pl_se12_set( PLAYER_WORK *w ) ;
extern void pl_se22_set( PLAYER_WORK *w ) ;
extern void pl_se23_set( PLAYER_WORK *w ) ;
extern void pl_se24_set( PLAYER_WORK *w ) ;
extern void pl_se25_set( PLAYER_WORK *w ) ;	/* its sound 54, and shared sound 25 */
extern void pl_se71_set( PLAYER_WORK *w ) ;
extern void pl_se72_set( PLAYER_WORK *w ) ;	/* nothing */
extern void pl_se73_set( PLAYER_WORK *w ) ;
extern void pl_se77_set( PLAYER_WORK *w ) ;
extern void pl_se74_set( PLAYER_WORK *w ) ;
extern void pl_gauge_se2_set( PLAYER_WORK *w ) ;	/* the menus' sound 116 for its side */
extern void pl_gauge_se3_set( PLAYER_WORK *w ) ;	/* and 118 */
extern void gauge_set( PLAYER_WORK *pl_w ) ;	/* a side's gauges in the fight */
extern void pl_sound52_set( PLAYER_WORK *w ) ;
extern void pl_sound53_set( PLAYER_WORK *w ) ;
extern void pl_sound71_set( PLAYER_WORK *w ) ;
extern void pl_sound54_set( PLAYER_WORK *w ) ;	/* its sound 54, its cry */
extern void dm_se_req( PLAYER_WORK *w, Sint8 no ) ;	/* the sound of the hit that struck it, by the hit's kind */
extern void cg_se_req( PLAYER_WORK *w, Uint16 se ) ;	/* a fighter's frame's sound */
extern void cg_se_req2( PLAYER_WORK *w, Uint16 se ) ;	/* an effect's */
extern Uint16 obj_pan_get( PLAYER_WORK *w ) ;	/* a model's pan, 0 to 15 */

/* hit.c: the hits between the two fighters, their points, and the reactions to them */
extern void hit_ck0( void ) ;
extern HIT_ST hit_st0, hit_st1 ;	/* each side's state when it was last hit */
extern Sint8 auto_guard[2] ;	/* each side's */
extern Uint8 hit_stop_tbl[32][2][2] ;
extern Sint8 pl_both_ck( void ) ;	/* 0 when a computer's fighter is character 13, 25, 45 or 46 */
extern void dm_set( PLAYER_WORK *at_w, PLAYER_WORK *dm_w ) ;
extern void dm_set_air( PLAYER_WORK *dm_w ) ;
extern void dm_sub_set( PLAYER_WORK *w ) ;
extern void hit_ck_work( PLAYER_WORK *at_w, PLAYER_WORK *dm_w ) ;	/* at_w's attack against dm_w's body */
extern int hit_ok_ck( PLAYER_WORK *w ) ;	/* 1 when w can be hit */
extern void score_ck( PLAYER_WORK *at_w, PLAYER_WORK *dm_w, HIT_ST *st ) ;
extern void hit_dummy( PLAYER_WORK *w ) ;
extern void combo_add( PLAYER_WORK *w, PLAYER_WORK *dm_w ) ;	/* the combo's count and its hits */
extern void hit_set( PLAYER_WORK *at_w, PLAYER_WORK *dm_w ) ;
extern void dm_slow_set( PLAYER_WORK *w, Sint8 no ) ;	/* the slow motion at a heavy hit */
extern void guard_mark_set( PLAYER_WORK *w ) ;	/* the guard mark shown, while the option is on */
extern Sint8 parry_ck( PLAYER_WORK *w, HIT_DATA *hd ) ;	/* the parry w makes of a hit, 0 none */
extern void parry_set( PLAYER_WORK *w, PLAYER_WORK *at_w, Uint8 no ) ;	/* w parries at_w's attack */

/* hit.c, next: Just Defend, a hit's damage and the super combo gauge */
extern Sint8 jd_ck( PLAYER_WORK *w, HIT_DATA *hd ) ;	/* the Just Defend w makes of a hit, 0 none */
extern void jd_set( PLAYER_WORK *w, PLAYER_WORK *at_w, Uint8 no, HIT_DATA *hd ) ;
extern void dm_dir_set( PLAYER_WORK *at_w, PLAYER_WORK *dm_w ) ;	/* the way dm_w is knocked */
extern void dm_calc( PLAYER_WORK *at_w, PLAYER_WORK *dm_w ) ;	/* the damage of at_w's hit on dm_w */
extern void dm_gauge_add( PLAYER_WORK *dm_w ) ;
extern void guard_rate_calc( PLAYER_WORK *at_w, HIT_DATA *hd ) ;
extern void dm_rate_calc( PLAYER_WORK *dm_w ) ;
extern void at_rate_calc( PLAYER_WORK *w ) ;
extern void hit_gauge_add( PLAYER_WORK *dm_w ) ;	/* the gauge a hit on dm_w gives each side */
extern void pl_gauge_add( PLAYER_WORK *w, Sint16 no ) ;	/* the super combo gauge added to, by the groove */
extern void pl_atck_gauge_add( PLAYER_WORK *w, Sint16 no ) ;	/* the gauge an attack gives, but none in the S and K grooves */

/* hit.c, last: the fighters pushed apart, the shots' hits, the boxes met, and a hit that would KO */
extern void push_ck_all( void ) ;
extern void shot_ck_all( void ) ;
extern void shot_hit_ck_all( void ) ;
extern int box_ck( PLAYER_WORK *at_w, PLAYER_WORK *dm_w, HIT_BOX *at, HIT_BOX *dm ) ;
extern int effect_ck( PLAYER_WORK *w ) ;	/* 1 for an effect's work, 0 for a fighter's */
extern int dm_ko_ck( PLAYER_WORK *w, int no ) ;	/* 1 when w's attack no would beat the opponent */
extern void combo_add( PLAYER_WORK *w, PLAYER_WORK *dm_w ) ;	/* a hit counted in the attacker's combo */

extern void scr_move( void ) ;	/* the scroll's frame */
extern void scr_init( void ) ;	/* the scroll set up, the screen in the middle */

/* stg_ef.c: the stages' own effects; stg_ef_set is in scr.h */
extern void stg_ef_move( void ) ;	/* the stage's frame */
extern void stg_ef_main( PLAYER_WORK *ew ) ;	/* a stage model's frame, by the stage */
extern void stg0_ef_main( PLAYER_WORK *ew ) ;	/* each stage's models' frame */
extern void stg1_ef_main( PLAYER_WORK *ew ) ;
extern void stg2_ef_main( PLAYER_WORK *ew ) ;
extern void stg3_ef_main( PLAYER_WORK *ew ) ;
extern void stg4_ef_main( PLAYER_WORK *ew ) ;
extern void stg5_ef_main( PLAYER_WORK *ew ) ;
extern void stg6_ef_main( PLAYER_WORK *ew ) ;
extern void stg7_ef_main( PLAYER_WORK *ew ) ;
extern void stg8_ef_main( PLAYER_WORK *ew ) ;
extern void stg9_ef_main( PLAYER_WORK *ew ) ;
extern void stg10_ef_main( PLAYER_WORK *ew ) ;
extern Float key_curve( Float *key, Sint32 time, Sint32 now, Sint32 keys ) ;	/* a value along keys spread over time */
extern Float key_curve_r( Float *key, Sint32 time, Sint32 now, Sint32 keys ) ;	/* the same, from the last key */
extern Sint16 key_get( Sint16 *key, Sint32 time, Sint32 now, Sint32 keys ) ;	/* the key at now */
extern Float stg_line_get( TBL_POINT *tbl, int x, int n ) ;	/* tbl_line_get's twin */
extern Sint32 stg_pos_no( int no ) ;	/* the place in its list of the stage's model no */

/* pl_main.c: the fighters' frame */
extern void move_player_work( void ) ;
extern void pl_guard_init( PLAYER_WORK *w ) ;	/* the guard at its start */
extern void pl_guard_lv_set( PLAYER_WORK *w ) ;	/* the guard's level shown */
extern void com_clear_all( PLAYER_WORK *w ) ;	/* the special moves' command works cleared */
extern void pl_act_move( PLAYER_WORK *w ) ;	/* a fighter's move by its routine_1 */
extern void pl_dummy( PLAYER_WORK *w ) ;

/* pl_nml.c: a fighter's moves by its routine_1: free, hit, throwing, thrown, its win, time over, KO and entrance */
extern void pl_nml( PLAYER_WORK *w ) ;
extern void pl_act_after( PLAYER_WORK *w ) ;
extern int nml_05_ck( PLAYER_WORK *w ) ;	/* nothing calls it */
extern void pl_dm( PLAYER_WORK *w ) ;	/* a fighter hit (routine_1 1) */
extern void dm_air_6_set( PLAYER_WORK *w ) ;
extern int dm_up_ck( PLAYER_WORK *w ) ;	/* nothing calls it */
extern void dm_spd_set( PLAYER_WORK *w, int no ) ;	/* its speeds as it is knocked away */
extern void dm_work_clear( PLAYER_WORK *w ) ;	/* a hit's start: what the last one left cleared */
extern void pl_catch( PLAYER_WORK *w ) ;	/* a fighter throwing (routine_1 2) */
extern void pl_caught( PLAYER_WORK *w ) ;	/* a fighter thrown (routine_1 3) */
extern void pl_win( PLAYER_WORK *w ) ;	/* (routine_1 4) */
extern void pl_timeover( PLAYER_WORK *w ) ;	/* out of time (routine_1 5) */
extern void timeover_com( PLAYER_WORK *w ) ;	/* every character's time over */
extern void pl_ko( PLAYER_WORK *w ) ;	/* beaten (routine_1 6) */
extern void pl_start( PLAYER_WORK *w ) ;	/* the entrance (routine_1 7) */
extern int pl_crouch_ck( PLAYER_WORK *w ) ;	/* the stick held down */
extern int pl_jump_ck( PLAYER_WORK *w ) ;	/* the stick held up */
extern void pl_jump_spd_set( PLAYER_WORK *w ) ;	/* a jump's speeds, by its way */
extern void pl_low_jump_set( PLAYER_WORK *w ) ;	/* nothing calls it */
extern int pl_catch_req_ck( PLAYER_WORK *w ) ;	/* a throw asked for and tried: 1 if it takes */
extern int pl_catch_try( PLAYER_WORK *w ) ;	/* the throw tried: 1 if it takes */
extern void pl_catch_start( PLAYER_WORK *w ) ;	/* on to the throw (routine_1 2) */
extern int pl_nml_atck_ck( PLAYER_WORK *w ) ;	/* an attack's button pressed */
extern void pl_nml_atck_set( PLAYER_WORK *w ) ;	/* on to an attack on the floor */
extern void pl_jump_atck_set( PLAYER_WORK *w ) ;	/* on to an attack in the air */
extern void pl_atck_type_set( PLAYER_WORK *w ) ;	/* an attack's strength and button, by the button pressed */
extern int pl_roll_ck( PLAYER_WORK *w ) ;	/* the roll's buttons, in a groove that rolls or dodges */

/* pl_sub.c: the moves the grooves allow, the wall jump, the guard, the walk, the round's end, a fighter set up,
   and the commands read each frame */
extern void pl_roll_set( PLAYER_WORK *w ) ;	/* a roll, or a dodge (roll_type -1) */
extern int pl_ukemi_ck( PLAYER_WORK *w ) ;	/* a safe fall asked for */
extern void pl_ukemi_set( PLAYER_WORK *w ) ;
extern int pl_charge_ck( PLAYER_WORK *w ) ;	/* the gauge's charge asked for */
extern void pl_charge_set( PLAYER_WORK *w ) ;
extern int pl_charge_add( PLAYER_WORK *w ) ;	/* the charge's frame: 1 once the gauge is at its max */
extern void pl_gauge_max_ck( PLAYER_WORK *w ) ;	/* the gauge's max reached, in the grooves that hold it */
extern void score_add( PLAYER_WORK *w, Sint32 pts, int no ) ;	/* points to its side's score, and its message (no >= 0) */
extern void score_flag_set( PLAYER_WORK *w, Sint8 no ) ;	/* the score's message alone */
extern void pl_gauge_max_move( PLAYER_WORK *w ) ;	/* the max's frame: the gauge or its time runs down */
extern int pl_wall_jump_ck( PLAYER_WORK *w ) ;
extern void pl_wall_jump_set( PLAYER_WORK *w ) ;
extern int pl_guard_ck( PLAYER_WORK *w ) ;	/* held back while an attack is out */
extern int pl_guard_ck2( PLAYER_WORK *w ) ;	/* the same */
extern void pl_guard_set( PLAYER_WORK *w ) ;
extern int pl_walk_ck( PLAYER_WORK *w ) ;
extern void pl_walk_set( PLAYER_WORK *w ) ;
extern void pl_walk_spd_set( PLAYER_WORK *w ) ;
extern int pl_crouch_walk_ck( PLAYER_WORK *w ) ;	/* never */
extern void pl_crouch_walk_set( PLAYER_WORK *w ) ;
extern int pl_finish_ck( PLAYER_WORK *w ) ;	/* the opponent beaten, or the round over */
extern void pl_finish_set( PLAYER_WORK *w ) ;	/* on to the win, or time over */
extern int pl_stop_ck( PLAYER_WORK *w ) ;	/* standing still while the system's join_flag is set */
extern void pl_judge_set( PLAYER_WORK *w ) ;	/* the round over by the system: the side it names wins */
extern void pl_flag_clear( PLAYER_WORK *w ) ;	/* a move's flags cleared */
extern void pl_round_init( PLAYER_WORK *w ) ;	/* a fighter set up for a round */
extern void pl_walk_move( PLAYER_WORK *w ) ;	/* the walk's frame */
extern void pl_com_ck( PLAYER_WORK *w ) ;	/* the commands read */
extern void pl_com_dummy( PLAYER_WORK *w ) ;	/* nothing */
extern int pl_cc_ck( PLAYER_WORK *w ) ;	/* a custom combo asked for */
extern void pl_max_set( PLAYER_WORK *w ) ;	/* the max mode started */
extern void pl_scr_end_set( PLAYER_WORK *w ) ;	/* kept within the screen, the opponent pushed back with it */
extern void pl_scr_end_set2( PLAYER_WORK *w ) ;	/* both fighters kept within it together */
extern void pl_dummy2( PLAYER_WORK *w ) ;
extern void pl_dummy3( PLAYER_WORK *w ) ;
extern void pl_prio_set( PLAYER_WORK *w ) ;	/* the drawing priority (prio_point) */
extern void pl_atck_cancel_ck( PLAYER_WORK *w ) ;	/* an attack started while the last one's hit holds */
extern void pl_jump_atck_cancel_ck( PLAYER_WORK *w ) ;	/* the same in the air */

/* pl_nml.c: a fighter's debug screens, and its counts made each frame */
extern void pl_debug_disp( PLAYER_WORK *w ) ;
extern void pl_timer_dec( PLAYER_WORK *w ) ;
extern void pl_em_len_set( PLAYER_WORK *w ) ;	/* how far it is from the opponent's push box (em_dist) */
extern void pl_em_dm_atck_clear( PLAYER_WORK *w ) ;

/* cpu.c: the computer's play, by the scripts in its fighter's data */
extern int cpu_req_ck( PLAYER_WORK *w ) ;	/* a request the script left, taken once its attack is out */
extern int cpu_jump_atck_ck( PLAYER_WORK *w ) ;	/* an attack in the air, once the opponent is in its reach */
extern int cpu_em_atck_ck( PLAYER_WORK *w ) ;	/* the opponent attacking */
extern void cpu_guard_set( PLAYER_WORK *w ) ;
extern int cpu_wall_jump_ck( PLAYER_WORK *w ) ;
extern void cpu_move( PLAYER_WORK *w ) ;	/* the computer's frame */
extern int cpu_answer_ck( PLAYER_WORK *w ) ;
extern void cpu_answer_set( PLAYER_WORK *w ) ;
extern void cpu_cmd( PLAYER_WORK *w ) ;	/* the command read run */
extern void cpu_recover( PLAYER_WORK *w ) ;	/* as it gets up, by its script's first word */
extern void cpu_error_clear( void ) ;	/* the scripts' errors cleared */

/* cpu_level.c: the computer's level of play, by the human side's points */
extern void cpu_level_set( void ) ;	/* a round's start */
extern void cpu_level_reset( void ) ;
extern void cpu_level_frame( void ) ;
extern void cpu_level_cont( PLAYER_WORK *w ) ;	/* a continue */
extern void cpu_level_win( void ) ;	/* a round won */
extern void cpu_level_catch( PLAYER_WORK *w ) ;
extern void cpu_level_sp( PLAYER_WORK *w ) ;
extern void cpu_level_sa( PLAYER_WORK *w ) ;
extern void cpu_level_ex( PLAYER_WORK *w ) ;
extern void cpu_level_combo( PLAYER_WORK *w ) ;
extern void cpu_level_atck( PLAYER_WORK *w ) ;
extern void cpu_level_pick( void ) ;	/* where the computer's scripts start, by chance */
extern void cpu_level_none( void ) ;

/* pl14.c: Morrigan's own dash, which pl_nml runs for her */
extern void pl14_dash( PLAYER_WORK *w ) ;

/* each side's place at the start of a round */
extern const XYZ pl_start_pos[2] ;

#endif
