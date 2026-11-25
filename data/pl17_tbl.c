/* Iori Yagami (fighter 17): the animations, PL11_TBL.BIN on the Dreamcast. PL_ADRS's
   char_adrs points here, at its head (PL_CHAR_HEAD).

   pl17_char_head     the head: the groups; a list of animations, mostly its throws' and
                         counters', that the program is not seen to read (unk_04); the shots'
                         animations (ef_char_set) and the effects' (ef_char_set2)
   pl17_grp_tbl       the groups: pl_char_set( w, group, no ) takes the group's table from here
                         and starts its animation no. 0 nml: the shared moves (pl_nml.c), 1 dm: the
                         hit reactions (hit.c), 2 own: the fighter's own moves (pl17.c), 3 atck:
                         the normal attacks (pl_atck_set); the eight after those are the four again.
   pl17_GROUP_tbl     a group's animations
   pl17_GROUP_NN      an animation, named by the first group and number that has it: its frames
                         in order. A frame with FRAME_LOOP is followed by the frame the animation
                         goes on from (CG_NEXT; pl17_GROUP_NN_loop where that is no animation's
                         first frame); one with FRAME_END is its last.
   pl17_shot_NN, pl17_ef_NN  the shots' and effects' animations; an effect's may have the
                         short frames of EF_FRAME
   pl17_unused_NN     frames that nothing reaches

   A frame (FRAME_DATA, 0x14 bytes), as its fields are named in pl_work.h:
     timer     the game frames it is shown for
     flag      FRAME_END, FRAME_LOOP
     prm, type  a number and a code for the program (cg_prm, cg_type)
     no        the picture, -1 for none
     se        a sound, -1 for none
     hit       its body boxes, the row of frame_box_tbl (plNN_hit.c)
     atck      its attack, the row of hit_data_tbl, 0 for none
     act       its row of frame_act_tbl
     jphos     the height of its feet over its place
     own       a number for the fighter's own code
     guard     how it guards, -1 for no body
     unk       the work's unk_b8
     catch_se  the sound of the one it holds
     catch     where a throw holds the one it throws (CATCH_POS)
     ef_pos    its places for the effects round it (ef_pos_tbl)
     back, front  the fighter's parts drawn behind and in front of it */
#include "player.h"
#include "char_tbl.h"

extern const Sint32 pl17_nml_00[], pl17_nml_01[], pl17_nml_02[], pl17_nml_03[], pl17_nml_04[], pl17_nml_05[],
	pl17_nml_06[], pl17_nml_06_loop[], pl17_nml_07[], pl17_nml_08[], pl17_nml_09[], pl17_nml_09_loop[],
	pl17_nml_10[], pl17_nml_11[], pl17_nml_12[], pl17_nml_12_loop[], pl17_nml_13[], pl17_nml_14[],
	pl17_nml_15[], pl17_nml_15_loop[], pl17_nml_16[], pl17_nml_16_loop[], pl17_nml_17[], pl17_nml_17_loop[],
	pl17_nml_18[], pl17_nml_51[], pl17_nml_62[], pl17_nml_62_loop[], pl17_nml_32[], pl17_nml_34[],
	pl17_nml_37[], pl17_nml_38[], pl17_nml_33[], pl17_nml_35[], pl17_nml_21[], pl17_nml_22[], pl17_nml_23[],
	pl17_nml_23_loop[], pl17_nml_24[], pl17_nml_25[], pl17_nml_26[], pl17_nml_26_loop[], pl17_nml_27[],
	pl17_nml_28[], pl17_nml_29[], pl17_nml_29_loop[], pl17_nml_64[], pl17_nml_65[], pl17_nml_66[],
	pl17_nml_69[], pl17_nml_70[], pl17_nml_30[], pl17_nml_30_loop[], pl17_nml_31[], pl17_nml_31_loop[],
	pl17_nml_36[], pl17_nml_80[], pl17_nml_80_loop[], pl17_nml_81[], pl17_nml_84[], pl17_nml_85[],
	pl17_nml_44[], pl17_nml_44_loop[], pl17_nml_45[], pl17_nml_45_loop[], pl17_nml_82[], pl17_nml_82_loop[],
	pl17_nml_83[], pl17_nml_83_loop[], pl17_nml_42[], pl17_nml_42_loop[], pl17_dm_00[], pl17_dm_01[],
	pl17_dm_01_loop[], pl17_dm_02[], pl17_dm_02_loop[], pl17_dm_03[], pl17_dm_03_loop[], pl17_dm_04[],
	pl17_dm_04_loop[], pl17_dm_05[], pl17_dm_05_loop[], pl17_dm_06[], pl17_dm_06_loop[], pl17_dm_07[],
	pl17_dm_07_loop[], pl17_dm_08[], pl17_dm_08_loop[], pl17_dm_09[], pl17_dm_09_loop[], pl17_dm_34[],
	pl17_dm_19[], pl17_dm_19_loop[], pl17_dm_20[], pl17_dm_21[], pl17_dm_22[], pl17_dm_27[], pl17_dm_32[],
	pl17_dm_32_loop[], pl17_dm_33[], pl17_dm_33_loop[], pl17_nml_67[], pl17_nml_68[], pl17_nml_61[],
	pl17_nml_52[], pl17_dm_44[], pl17_dm_35[], pl17_dm_45[], pl17_dm_23[], pl17_dm_23_loop[], pl17_dm_46[],
	pl17_dm_36[], pl17_dm_37[], pl17_dm_39[], pl17_dm_41[], pl17_dm_42[], pl17_dm_24[], pl17_dm_26[],
	pl17_dm_25[], pl17_dm_25_loop[], pl17_dm_47[], pl17_dm_47_loop[], pl17_dm_48[], pl17_dm_48_loop[],
	pl17_atck_00[], pl17_atck_01[], pl17_atck_06[], pl17_atck_07[], pl17_atck_02[], pl17_atck_04[],
	pl17_atck_05[], pl17_atck_08[], pl17_atck_10[], pl17_atck_11[], pl17_atck_12[], pl17_atck_13[],
	pl17_atck_14[], pl17_atck_15[], pl17_atck_16[], pl17_atck_17[], pl17_atck_18[], pl17_atck_21[],
	pl17_atck_22[], pl17_atck_19[], pl17_atck_20[], pl17_atck_23[], pl17_atck_23_loop[], pl17_atck_30[],
	pl17_atck_32[], pl17_atck_33[], pl17_atck_31[], pl17_nml_71[], pl17_nml_72[], pl17_nml_39[],
	pl17_nml_39_loop[], pl17_nml_40[], pl17_nml_50[], pl17_own_00[], pl17_own_00_loop[], pl17_own_01[],
	pl17_own_01_loop[], pl17_own_02[], pl17_own_02_loop[], pl17_own_03[], pl17_own_62[], pl17_own_62_loop[],
	pl17_own_06[], pl17_own_06_loop[], pl17_own_53[], pl17_own_53_loop[], pl17_own_54[], pl17_own_57[],
	pl17_own_57_loop[], pl17_own_10[], pl17_own_47[], pl17_own_11[], pl17_own_39[], pl17_own_39_loop[],
	pl17_own_40[], pl17_own_43[], pl17_own_44[], pl17_own_45[], pl17_own_50[], pl17_own_51[], pl17_own_52[],
	pl17_own_12[], pl17_own_13[], pl17_own_14[], pl17_own_15[], pl17_own_16[], pl17_own_17[], pl17_own_18[],
	pl17_own_19[], pl17_own_20[], pl17_own_21[], pl17_own_24[], pl17_own_24_loop[], pl17_own_27[],
	pl17_own_30[], pl17_own_33[], pl17_own_36[], pl17_own_09[], pl17_own_60[], pl17_own_61[], pl17_nml_54[],
	pl17_nml_55[], pl17_nml_56[], pl17_shot_00[], pl17_shot_01[], pl17_shot_02[], pl17_shot_07[],
	pl17_shot_03[], pl17_shot_03_loop[], pl17_shot_04[], pl17_shot_06[], pl17_shot_05[], pl17_ef_00[],
	pl17_ef_01[], pl17_ef_02[], pl17_ef_03[], pl17_ef_04[], pl17_ef_05[], pl17_ef_06[], pl17_ef_07[],
	pl17_ef_08[];
extern const Sint32 *const pl17_unk_04[], *const pl17_nml_tbl[], *const pl17_own_tbl[], *const pl17_atck_tbl[],
	*const pl17_dm_tbl[], *const pl17_shot_tbl[], *const pl17_ef_tbl[];
extern const Sint32 *const *const pl17_grp_tbl[];
extern const void *const pl17_char_head[];

const void *const pl17_char_head[] = {
	pl17_grp_tbl, pl17_unk_04, pl17_shot_tbl, pl17_ef_tbl,
};

const Sint32 *const pl17_unk_04[] = {
	pl17_own_60, pl17_own_61, pl17_own_11, pl17_own_36, pl17_own_36, pl17_own_39,
	pl17_own_43, pl17_own_44, pl17_own_45, pl17_own_44, pl17_own_50, pl17_own_51,
	pl17_own_52, pl17_own_40, pl17_own_40, pl17_own_40, 0,
};

const Sint32 *const *const pl17_grp_tbl[] = {
	pl17_nml_tbl, pl17_dm_tbl, pl17_own_tbl, pl17_atck_tbl, pl17_nml_tbl, pl17_dm_tbl,
	pl17_own_tbl, pl17_atck_tbl, pl17_nml_tbl, pl17_dm_tbl, pl17_own_tbl, pl17_atck_tbl,
};

const Sint32 *const pl17_nml_tbl[] = {
	pl17_nml_00, pl17_nml_01, pl17_nml_02, pl17_nml_03, pl17_nml_04, pl17_nml_05,
	pl17_nml_06, pl17_nml_07, pl17_nml_08, pl17_nml_09, pl17_nml_10, pl17_nml_11,
	pl17_nml_12, pl17_nml_13, pl17_nml_14, pl17_nml_15, pl17_nml_16, pl17_nml_17,
	pl17_nml_18, pl17_nml_18, pl17_nml_18, pl17_nml_21, pl17_nml_22, pl17_nml_23,
	pl17_nml_24, pl17_nml_25, pl17_nml_26, pl17_nml_27, pl17_nml_28, pl17_nml_29,
	pl17_nml_30, pl17_nml_31, pl17_nml_32, pl17_nml_33, pl17_nml_34, pl17_nml_35,
	pl17_nml_36, pl17_nml_37, pl17_nml_38, pl17_nml_39, pl17_nml_40, pl17_nml_02,
	pl17_nml_42, pl17_nml_42, pl17_nml_44, pl17_nml_45, pl17_nml_44, pl17_nml_45,
	pl17_nml_44, pl17_nml_45, pl17_nml_50, pl17_nml_51, pl17_nml_52, pl17_nml_52,
	pl17_nml_54, pl17_nml_55, pl17_nml_56, pl17_nml_56, pl17_nml_50, pl17_nml_50,
	pl17_nml_00, pl17_nml_61, pl17_nml_62, pl17_nml_00, pl17_nml_64, pl17_nml_65,
	pl17_nml_66, pl17_nml_67, pl17_nml_68, pl17_nml_69, pl17_nml_70, pl17_nml_71,
	pl17_nml_72, pl17_nml_00, pl17_nml_00, pl17_nml_00, pl17_nml_00, pl17_nml_00,
	pl17_nml_00, pl17_nml_00, pl17_nml_80, pl17_nml_81, pl17_nml_82, pl17_nml_83,
	pl17_nml_84, pl17_nml_85, 0,
};

const Sint32 *const pl17_own_tbl[] = {
	pl17_own_00, pl17_own_01, pl17_own_02, pl17_own_03, pl17_own_03, pl17_own_03,
	pl17_own_06, pl17_own_06, pl17_own_06, pl17_own_09, pl17_own_10, pl17_own_11,
	pl17_own_12, pl17_own_13, pl17_own_14, pl17_own_15, pl17_own_16, pl17_own_17,
	pl17_own_18, pl17_own_19, pl17_own_20, pl17_own_21, pl17_own_21, pl17_own_21,
	pl17_own_24, pl17_own_24, pl17_own_24, pl17_own_27, pl17_own_27, pl17_own_27,
	pl17_own_30, pl17_own_30, pl17_own_30, pl17_own_33, pl17_own_33, pl17_own_33,
	pl17_own_36, pl17_own_36, pl17_own_36, pl17_own_39, pl17_own_40, pl17_own_40,
	pl17_own_40, pl17_own_43, pl17_own_44, pl17_own_45, pl17_own_44, pl17_own_47,
	pl17_own_33, pl17_own_47, pl17_own_50, pl17_own_51, pl17_own_52, pl17_own_53,
	pl17_own_54, pl17_own_54, pl17_own_54, pl17_own_57, pl17_own_57, pl17_own_57,
	pl17_own_60, pl17_own_61, pl17_own_62, pl17_own_03, 0,
};

const Sint32 *const pl17_atck_tbl[] = {
	pl17_atck_00, pl17_atck_01, pl17_atck_02, pl17_atck_02, pl17_atck_04, pl17_atck_05,
	pl17_atck_06, pl17_atck_07, pl17_atck_08, pl17_atck_08, pl17_atck_10, pl17_atck_11,
	pl17_atck_12, pl17_atck_13, pl17_atck_14, pl17_atck_15, pl17_atck_16, pl17_atck_17,
	pl17_atck_18, pl17_atck_19, pl17_atck_20, pl17_atck_21, pl17_atck_22, pl17_atck_23,
	pl17_atck_18, pl17_atck_19, pl17_atck_20, pl17_atck_21, pl17_atck_22, pl17_atck_23,
	pl17_atck_30, pl17_atck_31, pl17_atck_32, pl17_atck_33, 0,
};

const Sint32 *const pl17_dm_tbl[] = {
	pl17_dm_00, pl17_dm_01, pl17_dm_02, pl17_dm_03, pl17_dm_04, pl17_dm_05,
	pl17_dm_06, pl17_dm_07, pl17_dm_08, pl17_dm_09, pl17_nml_21, pl17_nml_22,
	pl17_nml_23, pl17_nml_24, pl17_nml_25, pl17_nml_26, pl17_nml_27, pl17_nml_28,
	pl17_nml_29, pl17_dm_19, pl17_dm_20, pl17_dm_21, pl17_dm_22, pl17_dm_23,
	pl17_dm_24, pl17_dm_25, pl17_dm_26, pl17_dm_27, pl17_dm_19, pl17_dm_21,
	pl17_nml_30, pl17_nml_31, pl17_dm_32, pl17_dm_33, pl17_dm_34, pl17_dm_35,
	pl17_dm_36, pl17_dm_37, pl17_dm_37, pl17_dm_39, pl17_dm_39, pl17_dm_41,
	pl17_dm_42, pl17_nml_52, pl17_dm_44, pl17_dm_45, pl17_dm_46, pl17_dm_47,
	pl17_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard  unk  catch_se  catch  ef_pos  back  front */

/* nml 0: pl17_t3_0, pl17_appear_3, pl17_appear16_4, pl17_appear10_7, pl_init, nml_00_0, timeover_00,
   pl_finish_set, pl_judge_set, pl_nml_set; nml 60: pl_wall_jump_set; nml 63: parry_set (63 + no) */
const Sint32 pl17_nml_00[] = {
	CG_FRAME(     6,          0,    0,    0,   209,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   210,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   211,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   212,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   213,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   214,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   215,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   216,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   217,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_00 ),
};

/* nml 1: nml_00_0, pl_crouch_set */
const Sint32 pl17_nml_01[] = {
	CG_FRAME(     9,          0,    0,    0,   218,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   219,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   220,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   221,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   222,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9, FRAME_LOOP,    0,    0,   223,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_01 ),
};

/* nml 2: nml_02_walk, pl_walk_set; nml 41: pl_crouch_walk_set */
const Sint32 pl17_nml_02[] = {
	CG_FRAME(     6,          0,    0,    0,   224,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   225,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   227,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   228,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   229,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   231,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   232,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   233,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   234,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   235,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_02 ),
};

/* nml 3: nml_02_walk, pl_walk_set */
const Sint32 pl17_nml_03[] = {
	CG_FRAME(     6,          0,    0,    0,   236,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   238,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   239,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   240,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   241,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   242,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   243,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   244,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   245,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   246,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   247,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_03 ),
};

/* nml 4: nml_01_2, crouch_end_set */
const Sint32 pl17_nml_04[] = {
	CG_FRAME(     2,          0,    0,    2,   218,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_05[] = {
	CG_FRAME(     2,          0,    0,    1,   263,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_06[] = {
	CG_FRAME(     2,          0,    0,    0,   264,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_06_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   264,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_06_loop ),
};

/* nml 7: nml_01_0, crouch_set */
const Sint32 pl17_nml_07[] = {
	CG_FRAME(     2,          0,    0,    2,   261,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_08[] = {
	CG_FRAME(     2,          0,    0,    1,   262,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_09[] = {
	CG_FRAME(     2,          0,    0,    0,   218,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_09_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   218,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_09_loop ),
};

/* nml 10: pl17_appear10_4, turn_set */
const Sint32 pl17_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,   265,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_11[] = {
	CG_FRAME(     2,          0,    0,    1,   266,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_12[] = {
	CG_FRAME(     2,          0,    0,    2,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_12_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   209,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_12_loop ),
};

/* nml 13: turn_set */
const Sint32 pl17_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,   268,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_14[] = {
	CG_FRAME(     2,          0,    0,    1,   269,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_15[] = {
	CG_FRAME(     2,          0,    0,    2,   270,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_15_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   218,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_15_loop ),
};

/* nml 16: nml_03_7, nml_03_10, pl_hit_jump_set, pl_low_jump_set */
const Sint32 pl17_nml_16[] = {
	CG_FRAME(     2,          0,    0,    0,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_16_loop ),
};

/* nml 17: nml_03_1, nml_03_3, nml_03_4, nml_03_6, dm_air_guard_2, pl_land_set */
const Sint32 pl17_nml_17[] = {
	CG_FRAME(     2,          0,    0,    0,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_17_loop ),
};

/* nml 18: nml_03_0, nml_03_9; nml 19: nml_03_0, nml_03_5, nml_03_9; nml 20: nml_03_0, nml_03_9 */
const Sint32 pl17_nml_18[] = {
	CG_FRAME(     7,          0,    0,    0,   248,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   249,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   250,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   251,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   252,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   253,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   254,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   255,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   256,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   257,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 51: pl_jump_fall_set */
const Sint32 pl17_nml_51[] = {
	CG_FRAME(     3,          0,    0,    0,   258,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   259,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_51 ),
};

/* nml 62: nml_12_0 */
const Sint32 pl17_nml_62[] = {
	CG_FRAME(     3,          0,    0,    0,   743,     -1,  77,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   744,     -1,  77,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   745,     -1,  77,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   745,     -1,  77,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   746,     -1,  77,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   747,     -1,  77,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   748,     -1,  77,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_62_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    1,   748,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_62_loop ),
};

/* nml 32: cmd_dash_f, dash_set */
const Sint32 pl17_nml_32[] = {
	CG_FRAME(     2,          0,    0,    1,   301,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   275,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   276,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   277,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   277,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 34: dash_2 */
const Sint32 pl17_nml_34[] = {
	CG_FRAME(     4,          0,    0,    0,   278,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   279,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   279,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_00 ),
};

/* nml 37: cmd_run_time, cmd_run_near, run_0 */
const Sint32 pl17_nml_37[] = {
	CG_FRAME(     7,          0,    0,    0,   280,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   281, 0x1436,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   282,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   283,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   284, 0x1437,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   285,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_37 ),
};

/* nml 38: run_1 */
const Sint32 pl17_nml_38[] = {
	CG_FRAME(     3,          0,    0,    0,   277,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   278,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   279,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_00 ),
};

/* nml 33: pl17_appear10_5, cmd_dash_b, back_dash_set */
const Sint32 pl17_nml_33[] = {
	CG_FRAME(     3,          0,    0,    1,   286,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   287,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   288,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   289,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   290,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   291,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   291,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 35: pl17_appear10_6, dash_2 */
const Sint32 pl17_nml_35[] = {
	CG_FRAME(     5,          0,    0,    0,   292,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   293,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   293,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_00 ),
};

/* nml 21: cpu_guard_set, nml_06_4, pl_guard_set */
const Sint32 pl17_nml_21[] = {
	CG_FRAME(     8,          0,    0,    0,   271,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
};

/* nml 22: nml_06_1, nml_06_2 */
const Sint32 pl17_nml_22[] = {
	CG_FRAME(    22,          0,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_22 ),
};

/* nml 23: nml_06_0; dm 12: guard_ck, dm_guard_set, dm_guard_break, dm_guard_1 */
const Sint32 pl17_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   271,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   271,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_23_loop ),
};

/* nml 24: cpu_guard_set, nml_06_4, pl_guard_set */
const Sint32 pl17_nml_24[] = {
	CG_FRAME(     8,          0,    0,    0,   273,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
};

/* nml 25: nml_06_0, nml_06_3 */
const Sint32 pl17_nml_25[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   274,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_25 ),
};

/* nml 26: nml_06_2; dm 15: guard_ck, dm_guard_set, dm_guard_break, dm_guard_1 */
const Sint32 pl17_nml_26[] = {
	CG_FRAME(     8,          0,    0,    0,   274,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   273,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_26_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   273,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_26_loop ),
};

/* nml 27: pl_guard_set */
const Sint32 pl17_nml_27[] = {
	CG_FRAME(     8,          0,    0,    0,   394,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_28[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   395,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_28 ),
};

/* dm 18: dm_guard_set, dm_guard_break */
const Sint32 pl17_nml_29[] = {
	CG_FRAME(     8,          0,    0,    0,   395,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   394,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_29_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   394,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_29_loop ),
};

const Sint32 pl17_nml_64[] = {
	CG_FRAME(     2,          0,    0,    0,   390,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   391,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   392,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_65[] = {
	CG_FRAME(     2,          0,    0,    0,   273,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   393,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   273,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_66[] = {
	CG_FRAME(     2,          0,    0,    0,   394,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   395,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   394,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 69: pl_max_set */
const Sint32 pl17_nml_69[] = {
	CG_FRAME(     7,          0,    0,    0,   623,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    1,   624,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 70: nml_17_2 */
const Sint32 pl17_nml_70[] = {
	CG_FRAME(     4,          0,    0,    0,   624,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   623,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_00 ),
};

/* nml 30: nml_19_0, pl_roll_set */
const Sint32 pl17_nml_30[] = {
	CG_FRAME(     2,          0,    0,    1,   301,     -1,  76,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   302,     -1,  76,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   303,     -1,  76,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   304,     -1,  76,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   305,     -1,  76,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   306,     -1,  76,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   307,     -1,  76,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   308,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_30_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   308,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_30_loop ),
};

/* dm 31: dm_slide_1 */
const Sint32 pl17_nml_31[] = {
	CG_FRAME(     4,          0,    0,    1,   310,     -1,  13,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   311,     -1,  13,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   312,     -1,  13,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   313,     -1,  13,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   314,     -1,  13,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   315,     -1,  13,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   316,     -1,  13,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   317,     -1,  13,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_31_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   310,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_31_loop ),
};

/* nml 36: pl17_appear_0 */
const Sint32 pl17_nml_36[] = {
	CG_FRAME(     8,          0,    0,    1,   341,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   342,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   343,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   344,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   345,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   346,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   347,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   348,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   349,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   351,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   352,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   353,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,  FRAME_END,    0,    0,   353,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 80: pl17_appear16_0 */
const Sint32 pl17_nml_80[] = {
	CG_FRAME(     7,          0,    0,    0,   373,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   374,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   375,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   376,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    2,    0,   377, 0x302a,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    1,    0,   378,     -1,   1,    0,   3,     0,   5,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    1,   379,     -1,   1,    0,   3,     0,   5,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    2,   380,     -1,   1,    0,   3,     0,   5,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,   -1,    3,   381,     -1,   1,    0,   3,     0,   6,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_80_loop[] = {
	CG_FRAME(     7,          0,    0,    3,   382,     -1,   1,    0,   3,     0,   6,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    3,   383,     -1,   1,    0,   3,     0,   6,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    3,   381,     -1,   1,    0,   3,     0,   6,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    3,   382,     -1,   1,    0,   3,     0,   6,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    3,   383,     -1,   1,    0,   3,     0,   6,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    3,   381,     -1,   1,    0,   3,     0,   6,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7, FRAME_LOOP,    0,    3,   381,     -1,   1,    0,   3,     0,   6,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_80_loop ),
};

/* nml 81: pl17_appear16_3 */
const Sint32 pl17_nml_81[] = {
	CG_FRAME(     7,          0,    0,    4,   384, 0x302c,   1,    0,   3,     0,   7,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    4,   385,     -1,   1,    0,   3,     0,   7,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    4,   386,     -1,   1,    0,   3,     0,   7,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    4,   387,     -1,   1,    0,   3,     0,   7,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    4,   388,     -1,   1,    0,   3,     0,   7,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,   -1,   389,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   348,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   349,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   351,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   352,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7, FRAME_LOOP,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_00 ),
};

/* nml 84: pl17_appear10_0 */
const Sint32 pl17_nml_84[] = {
	CG_FRAME(     6,  FRAME_END,    0,    0,   339,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 85: pl17_appear10_1 */
const Sint32 pl17_nml_85[] = {
	CG_FRAME(     6,          0,    0,    0,   338,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   337,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   336,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   336,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_44[] = {
	CG_FRAME(     4,          0,    0,    0,   354, 0xf004,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   355,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   356,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   357,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   358,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   359,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   360,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   361,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   362,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_44_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   363,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   363,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16, FRAME_LOOP,    0,    0,   363,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_44_loop ),
};

const Sint32 pl17_nml_45[] = {
	CG_FRAME(     4,          0,    0,    0,   364,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   365,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_45_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   366,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   365,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    14, FRAME_LOOP,    0,    0,   365,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_45_loop ),
};

/* nml 82: pl17_t3_2_1 */
const Sint32 pl17_nml_82[] = {
	CG_FRAME(     4,          0,    0,    0,   367,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   368,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_82_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   369,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   368,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   369,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   368,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_82_loop ),
};

/* nml 83: pl17_t3_2_2 */
const Sint32 pl17_nml_83[] = {
	CG_FRAME(     4,          0,    0,    0,   370,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   371,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_83_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   372,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   371,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   372,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   371,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_83_loop ),
};

/* nml 42: timeover_02, pl_stop_ck; nml 43: timeover_02 */
const Sint32 pl17_nml_42[] = {
	CG_FRAME(     6,          0,    0,    0,   334,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   335,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   336,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   337,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   338,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   339,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_42_loop[] = {
	CG_FRAME(     6,          0,    0,    0,   340,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   340,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12, FRAME_LOOP,    0,    0,   340,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_42_loop ),
};

const Sint32 pl17_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,   696,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   697,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   698,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   699,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,   700,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   701,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   702,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,   703,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,   704,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,   734,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,   733,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,   732,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,   731,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   13,   713,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   14,   714,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   15,   715,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,   716,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   17,   717,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   18,   718,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   19,   719,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   20,   720,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   21,   721,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   22,   722,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   23,   723,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   24,   710,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   25,   711,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   26,   712,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,   709,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,   709,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,   709,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_dm_00 ),
};

const Sint32 pl17_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,   696,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   697,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl17_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   696,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_dm_01_loop ),
};

const Sint32 pl17_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,   697,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   698,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   697,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl17_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   696,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_dm_02_loop ),
};

/* dm 3: dm_set_49, dm_set_39 */
const Sint32 pl17_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,   698,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   699,     -1,  19,    0,   3,     0,   0,     0,   0,        0,     0,      3,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   698,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   697,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl17_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   696,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_dm_03_loop ),
};

const Sint32 pl17_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,   700,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   701,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl17_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   700,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl17_dm_04_loop ),
};

const Sint32 pl17_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,   701,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   702,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   701,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl17_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   700,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl17_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_set_39 */
const Sint32 pl17_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,   702,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   703,     -1,  23,    0,   3,     0,   0,     0,   0,        0,     0,      7,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   702,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   701,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl17_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   700,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl17_dm_06_loop ),
};

const Sint32 pl17_dm_07[] = {
	CG_FRAME(     2,          0,    0,    0,   705,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   706,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl17_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   705,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl17_dm_07_loop ),
};

const Sint32 pl17_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,   706,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   707,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   706,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl17_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   705,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl17_dm_08_loop ),
};

const Sint32 pl17_dm_09[] = {
	CG_FRAME(     2,          0,    0,    0,   707,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   708,     -1,  27,    0,   3,     0,   0,     0,   0,        0,     0,     11,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   707,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   706,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl17_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   705,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl17_dm_09_loop ),
};

const Sint32 pl17_dm_34[] = {
	CG_FRAME(     8,          0,    0,    0,   702,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
};

const Sint32 pl17_dm_19[] = {
	CG_FRAME(    16,          0,    0,    0,   714,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
};

const Sint32 pl17_dm_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   715,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
	CG_NEXT( pl17_dm_19_loop ),
};

/* dm 20: dm_down_1 */
const Sint32 pl17_dm_20[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   718,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl17_dm_20 ),
};

/* dm 21: dm_down_2 */
const Sint32 pl17_dm_21[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   719,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,     12,    0,     0 ),
	CG_NEXT( pl17_dm_21 ),
};

/* dm 22: dm_down_3 */
const Sint32 pl17_dm_22[] = {
	CG_FRAME(     2,          0,    0,    0,   720,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   721,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   722,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
};

/* dm 27: pl_catch_last_set, dm_crumple_1, dm_ko_down */
const Sint32 pl17_dm_27[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   723,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
	CG_NEXT( pl17_dm_27 ),
};

const Sint32 pl17_dm_32[] = {
	CG_FRAME(     8,          0,    0,    0,   704,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_dm_32_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   704,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_dm_32_loop ),
};

const Sint32 pl17_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,   702,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   734,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   733,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   732,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   731,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   734,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   733,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   732,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   731,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   715,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
};

const Sint32 pl17_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   716,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
	CG_NEXT( pl17_dm_33_loop ),
};

/* nml 67: nml_15_0 */
const Sint32 pl17_nml_67[] = {
	CG_FRAME(     5,          0,    0,    0,   624,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   624,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   624,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 68: nml_15_0 */
const Sint32 pl17_nml_68[] = {
	CG_FRAME(     5,          0,    0,    0,   398,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   398,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   398,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 61: pl_roll_set */
const Sint32 pl17_nml_61[] = {
	CG_FRAME(     3,          0,    0,    0,   399,     -1,  75,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   400,     -1,  75,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    13,          0,    0,    1,   401,     -1,  75,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   402,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   403,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 52: escape_set; nml 53: escape_set */
const Sint32 pl17_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,   272,     -1,   1,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   322,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   318,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   319,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   320,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   321,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,   274,     -1,   2,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   327,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 35: dm_air_guard_4 */
const Sint32 pl17_dm_35[] = {
	CG_FRAME(    18,          0,    0,    0,   323,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   324,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   325,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   326,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 45: dm_air_guard_0 */
const Sint32 pl17_dm_45[] = {
	CG_FRAME(     2,          0,    0,    0,   395,     -1,   3,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   749,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   750,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_dm_23[] = {
	CG_FRAME(     8,          0,    0,    0,   710,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   711,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_dm_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   712,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_dm_23_loop ),
};

const Sint32 pl17_dm_46[] = {
	CG_FRAME(     8,          0,    0,    0,   709,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   721,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   722,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_dm_27 ),
};

/* dm 36: dm_set_43 */
const Sint32 pl17_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,   713,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     13,    0,     0 ),
};

/* dm 37: dm_set_44 */
const Sint32 pl17_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,   714,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
};

/* dm 39: dm_set_45 */
const Sint32 pl17_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,   715,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
};

/* dm 41: dm_set_46 */
const Sint32 pl17_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,   716,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
};

/* dm 42: dm_set_47 */
const Sint32 pl17_dm_42[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   717,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     17,    0,     0 ),
	CG_NEXT( pl17_dm_42 ),
};

const Sint32 pl17_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,   714,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   715,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   724,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   725,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   726,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   254,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   255,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   256,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   257,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_51 ),
};

/* dm 26: dm_down_5 */
const Sint32 pl17_dm_26[] = {
	CG_FRAME(    16,          0,    0,    0,   727,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   728,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   729,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12, FRAME_LOOP,    0,    0,   730,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_dm_26 ),
};

/* dm 25: dm_down_4, dm_slide_2, dm_crumple_1 */
const Sint32 pl17_dm_25[] = {
	CG_FRAME(     5,          0,    0,    0,   484,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   485,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   486,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   263,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   264,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_dm_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   264,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_dm_25_loop ),
};

/* dm 47: dm_set_33 */
const Sint32 pl17_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,   696,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   735,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   736,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   737,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   738,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   739,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   740,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   719,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   720, 0x1433,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   721,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   722,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   723,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   484,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   485,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   486,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   263,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   264,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_dm_47_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   264,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_dm_47_loop ),
};

/* dm 48: dm_stand_1 */
const Sint32 pl17_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,   696,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   735,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   736,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   737,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   738,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   739,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   740,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   719,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   720, 0x1433,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   721,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   722,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_dm_48_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   723,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_dm_48_loop ),
};

const Sint32 pl17_atck_00[] = {
	CG_FRAME(     2,          0,    0,    0,   404, 0x1120,  66,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   405,     -1,  66,    1,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   406,     -1,  66,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   404,     -1,  66,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_atck_01[] = {
	CG_FRAME(     2,          0,    0,    0,   428, 0x1120,  28,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   429,     -1,  67,    2,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   430,     -1,  67,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   431,     -1,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   432,     -1,  28,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   267,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_atck_06[] = {
	CG_FRAME(     3,          0,    0,    0,   415, 0x1123,  32,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   416,     -1,  33,    3,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   417,     -1,  33,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   418,     -1,  33,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   419,     -1,  32,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   278,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_atck_07[] = {
	CG_FRAME(     3,          0,    0,    0,   442,     -1,  34,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   443, 0x1123,  34,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   444,     -1,  69,    4,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   445,     -1,  69,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   446,     -1,  34,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   447,     -1,  34,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   267,     -1,  34,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_atck_02[] = {
	CG_FRAME(     2,          1,    0,    0,   509,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   510,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   511, 0x1221,  30,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   512,     -1,  30,    7,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   513,     -1,  30,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   514,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   515,     -1,  31,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   516,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    1,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_atck_04[] = {
	CG_FRAME(     3,          0,    0,    0,   408, 0x1322,  29,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   409,     -1,  29,    5,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   410,     -1,  68,    6,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   411,     -1,  68,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   412,     -1,  68,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   413,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   414,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   267,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_atck_05[] = {
	CG_FRAME(     3,          1,    0,    0,   433,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   16,    0,   434, 0x1322,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   435,     -1,  78,   74,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   436,     -1,  79,   75,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   437,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   438,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   439,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   440,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   441,     -1,  80,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_atck_08[] = {
	CG_FRAME(     1,          0,    0,    0,   517,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   518,     -1,  82,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   519, 0x1224,  82,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   520,     -1,  84,   71,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   521,     -1,  82,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   522,     -1,  83,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   523,     -1,  83,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   524,     -1,  83,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   525,     -1,  83,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   526,     -1,  83,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_atck_10[] = {
	CG_FRAME(     3,          0,    0,    0,   420,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   421, 0x1325,  52,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   422,     -1,  51,   31,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   423,     -1,  51,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   424,     -1,  51,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   425,     -1,  51,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   426,     -1,  52,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   427,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_atck_11[] = {
	CG_FRAME(     3,          0,    0,    0,   448,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   449,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   450, 0x1325,  35,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   451,     -1,  36,    8,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   452,     -1,  36,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   453,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   454,     -1,  35,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   455,     -1,  35,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   456,     -1,  35,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   267,     -1,  35,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_atck_12[] = {
	CG_FRAME(     3,          0,    0,    0,   459, 0x1120,  65,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   460,     -1,  70,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   461,     -1,  70,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   462,     -1,  65,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   270,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_atck_13[] = {
	CG_FRAME(     4,          0,    0,    0,   459, 0x1221,  65,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   460,     -1,  70,   67,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   461,     -1,  70,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   462,     -1,  65,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   270,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_atck_14[] = {
	CG_FRAME(     1,          0,    0,    0,   463,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   464,     -1,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   465, 0x1322,  38,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   466,     -1,  38,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   467,     -1,  37,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   468,     -1,  37,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   469,     -1,  37,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   470,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   263,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_atck_15[] = {
	CG_FRAME(     4,          0,    0,    0,   471, 0x1123,  40,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   472,     -1,  40,   12,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   473,     -1,  40,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   474,     -1,  40,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   475,     -1,  40,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   270,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_atck_16[] = {
	CG_FRAME(     5,          0,    0,    0,   527, 0x1224,  81,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   528,     -1,  81,   70,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   529,     -1,  81,   70,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   530,     -1,  81,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   531,     -1,  81,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   532,     -1,  81,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   262,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   262,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_atck_17[] = {
	CG_FRAME(     3,          0,    0,    0,   476,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   477,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   16,    0,   478, 0x1325,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   16,    0,   479,     -1,  41,   13,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   480,     -1,  41,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   481,     -1,  42,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   482, 0x1433,  43,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   483,     -1,  43,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   484,     -1,  43,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   485,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   486,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   270,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_atck_18[] = {
	CG_FRAME(     3,          0,    0,    0,   487, 0x1120,   3,    0,   0,    26,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   488,     -1,  71,   14,   4,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   489,     -1,  71,   14,   0,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   490,     -1,  71,   14,   0,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   489,     -1,  71,   14,   0,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   490,     -1,  71,   14,   0,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   489,     -1,  71,   14,   0,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   487,     -1,  71,    0,   3,    26,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_51 ),
};

const Sint32 pl17_atck_21[] = {
	CG_FRAME(     4,          0,    0,    0,   498, 0x1123,   3,    0,   0,    26,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   499,     -1,  45,   15,   4,    36,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    20,          0,    0,    0,   500,     -1,  45,   15,   0,    33,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   501,     -1,   3,    0,   3,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   255,     -1,   3,    0,   3,    18,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   256,     -1,   3,    0,   3,     3,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   257,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_51 ),
};

const Sint32 pl17_atck_22[] = {
	CG_FRAME(     5,          0,    0,    0,   498, 0x1224,   3,    0,   0,    26,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   499,     -1,  45,   68,   4,    36,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   500,     -1,  45,   68,   0,    33,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   501,     -1,   3,    0,   3,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   255,     -1,   3,    0,   3,    18,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   256,     -1,   3,    0,   3,     3,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   257,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_51 ),
};

const Sint32 pl17_atck_19[] = {
	CG_FRAME(     1,          0,    0,    0,   533,     -1,   3,    0,   0,    13,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   534,     -1,   3,    0,   0,    10,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   535, 0x1221,   3,    0,   0,    22,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   536,     -1,  44,   16,   0,    37,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   537,     -1,  44,   16,   0,    26,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   538,     -1,  44,    0,   3,    34,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   255,     -1,   3,    0,   3,    18,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   256,     -1,   3,    0,   3,     3,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   257,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_51 ),
};

const Sint32 pl17_atck_20[] = {
	CG_FRAME(     3,          0,    0,    0,   491,     -1,   3,    0,   0,     4,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   492,     -1,   3,    0,   0,    13,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   493, 0x1322,  85,    0,   0,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   494,     -1,  85,   73,   0,    30,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   495,     -1,  85,    0,   3,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   496,     -1,  85,    0,   3,     9,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   497,     -1,   3,    0,   3,    12,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   255,     -1,   3,    0,   3,    18,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   256,     -1,   3,    0,   3,     3,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   257,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_51 ),
};

const Sint32 pl17_atck_23[] = {
	CG_FRAME(     2,          0,    0,    0,   502,     -1,   3,    0,   0,    20,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   503,     -1,   3,    0,   0,    18,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   504, 0x1325,   3,    0,   0,    39,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   505,     -1,  45,   17,   0,    40,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   506,     -1,  45,   17,   0,    36,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_atck_23_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   507,     -1,   3,    0,   3,    30,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   508,     -1,   3,    0,   3,    30,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_atck_23_loop ),
};

const Sint32 pl17_atck_30[] = {
	CG_FRAME(     5,          0,    0,    0,   692, 0x1325,   3,    0,   0,    26,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   693,     -1,  46,   30,   4,    18,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   694,     -1,  46,   30,   0,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   695,     -1,  46,    0,   3,    24,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   255,     -1,   3,    0,   3,    18,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   256,     -1,   3,    0,   3,     3,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   257,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_51 ),
};

const Sint32 pl17_atck_32[] = {
	CG_FRAME(     2,          5,    0,    0,   516,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   515,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   16,    0,   539, 0x1221,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   16,    0,   540,     -1,  86,   69,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   541,     -1,  86,   69,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   542,     -1,  86,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   543,     -1,  86,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   544,     -1,  86,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   278,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   278,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_atck_33[] = {
	CG_FRAME(     2,          0,   16,    0,   539, 0x1221,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   16,    0,   540,     -1,  86,   40,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   541,     -1,  86,   40,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   542,     -1,  86,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   543,     -1,  86,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   544,     -1,  86,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   278,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   278,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_atck_31[] = {
	CG_FRAME(     2,          0,    8,    0,   677,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    8,    0,   678,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    8,    0,   679,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    8,    0,   680,     -1,  47,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    8,    0,   681,     -1,  47,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    8,    0,   682,     -1,  48,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   683,     -1,  48,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   684,     -1,  48,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   685, 0x1024,  49,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   686, 0x3009,  50,   29,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   687,     -1,  50,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   688,     -1,  50,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   689,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   690,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    8,    0,   691,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    8,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 71: nml_14_set */
const Sint32 pl17_nml_71[] = {
	CG_FRAME(     3,          0,    0,    0,   408, 0x1322,  29,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   409,     -1,  29,   84,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   410,     -1,  68,   85,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   411,     -1,  68,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   412,     -1,  68,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   413,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   414,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   267,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 72: nml_14_set */
const Sint32 pl17_nml_72[] = {
	CG_FRAME(     3,          0,    0,    0,   448,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   449,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   450, 0x1325,  35,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   451,     -1,  36,   86,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   452,     -1,  36,   87,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   453,     -1,  36,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   454,     -1,  35,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   455,     -1,  35,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   456,     -1,  35,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   267,     -1,  35,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 39: pl_charge_set */
const Sint32 pl17_nml_39[] = {
	CG_FRAME(     4,          0,    0,    0,   328,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   329,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_39_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   299,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   300,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   299,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   300,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_39_loop ),
};

/* nml 40: charge_end, nml_11_1 */
const Sint32 pl17_nml_40[] = {
	CG_FRAME(     4,          0,    0,    0,   329,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   328,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_00 ),
};

/* nml 58: pl_catch_try; nml 59: pl_catch_try */
const Sint32 pl17_nml_50[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   209,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_00 ),
};

const Sint32 pl17_own_00[] = {
	CG_FRAME(     2,          0,    0,    1,   545, 0x3019,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   546, 0x1022,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    1,   547,     -1,  72,   22,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    2,   548, 0x3028,  53,   23,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   549,     -1,  53,   24,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   550,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   551,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   552,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   553,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   554,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_00_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   555,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   556,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_own_00_loop ),
};

const Sint32 pl17_own_01[] = {
	CG_FRAME(     2,          0,    0,    1,   545, 0x3019,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   546, 0x1022,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    1,   547,     -1,   9,   61,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    2,   548, 0x3028,  54,   62,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   549,     -1,  54,   63,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   550,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   551,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   552,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   553,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   554,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_01_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   555,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   556,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_own_01_loop ),
};

const Sint32 pl17_own_02[] = {
	CG_FRAME(     2,          0,    0,    1,   545, 0x3019,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   546, 0x1022,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    1,   547,     -1,   9,   25,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    2,   548, 0x3028,  54,   26,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   549,     -1,  54,   27,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   550,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   551,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   552,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   553,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   554,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_02_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   555,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   556,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_own_02_loop ),
};

/* own 3: pl17_oniyaki3 (3 + atck_level); own 63: pl17_ex3 */
const Sint32 pl17_own_03[] = {
	CG_FRAME(     4,          0,    0,    0,   557,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   263,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   264,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   278,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 62: pl17_ex0 */
const Sint32 pl17_own_62[] = {
	CG_FRAME(     2,          0,    0,    1,   545, 0x3019,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   546, 0x1022,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    1,   547,     -1,  54,   77,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    2,   548, 0x3028,  54,   78,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   549,     -1,  54,   79,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   550,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   551,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   552,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   553,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   554,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_62_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   555,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   556,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_own_62_loop ),
};

/* own 6: pl17_appear10_2, pl17_yamibarai0 (6 + atck_level) */
const Sint32 pl17_own_06[] = {
	CG_FRAME(     3,          0,    0,    0,   558, 0x3018,  57,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   559,     -1,  57,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   560, 0x3029,  57,    0,   1,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     6,          0,    0,    1,   561,     -1,  57,    0,   1,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     7,          0,    0,    0,   562,     -1,  57,    0,   1,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     8,          0,    0,    0,   563,     -1,  57,    0,   1,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     7,          0,    0,    0,   564,     -1,  57,    0,   1,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     6,          0,    0,    0,   565,     -1,  57,    0,   1,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     5,          0,    0,    0,   566,     -1,  57,    0,   1,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     4,          0,    0,    0,   267,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   267,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_own_06_loop ),
};

/* own 53: pl17_saika0 */
const Sint32 pl17_own_53[] = {
	CG_FRAME(     2,          0,    0,    0,   662,     -1,   9,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   663, 0x302a,   9,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   664, 0x3021,   9,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_53_loop[] = {
	CG_FRAME(     4,          0,    1,    0,   665,     -1,   9,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   664,     -1,   9,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   665,     -1,   9,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    1,    0,   664,     -1,   9,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_own_53_loop ),
};

/* own 54: pl17_saika2 (54 + atck_level) */
const Sint32 pl17_own_54[] = {
	CG_FRAME(     4,          0,    1,    0,   665,     -1,  58,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    1,    0,   664,     -1,  58,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_own_54 ),
};

/* own 57: pl17_saika3 (57 + atck_level) */
const Sint32 pl17_own_57[] = {
	CG_FRAME(     6,          0,    0,    0,   558,     -1,  57,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   559,     -1,  57,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   560, 0x3029,  57,    0,   1,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     6,          0,    0,    1,   561,     -1,  57,    0,   1,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     7,          0,    0,    0,   562,     -1,  57,    0,   1,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     8,          0,    0,    0,   563,     -1,  57,    0,   1,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     9,          0,    0,    0,   564,     -1,  57,    0,   1,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     8,          0,    0,    0,   565,     -1,  57,    0,   1,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     7,          0,    0,    0,   566,     -1,  57,    0,   1,     0,   0,     0,   0,        0,     0,      0,    8,     0 ),
	CG_FRAME(     6,          0,    0,    0,   267,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_57_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   267,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_own_57_loop ),
};

/* own 10: pl17_kuzukaze0 */
const Sint32 pl17_own_10[] = {
	CG_FRAME(     4,          0,    0,    0,   603,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   604,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   620,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 47: pl17_yaotome4 (47 + atck_level) */
const Sint32 pl17_own_47[] = {
	CG_FRAME(    10,          0,    0,    0,   621,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   622,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   432,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 11: pl17_kuzukaze1 */
const Sint32 pl17_own_11[] = {
	CG_FRAME(     5,          0,    0,    0,   605, 0x3020,  39,    0,   3,     0,   0,     0,   0,        0,     7,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   606,     -1,  39,    0,   3,     0,   0,     0,   0,        0,     8,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   607,     -1,  39,    0,   3,     0,   0,     0,   0,        0,     9,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   608,     -1,  39,    0,   3,     0,   0,     0,   0,        0,    10,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   609,     -1,  39,    0,   3,     0,   0,     0,   0,        0,    11,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   610,     -1,  39,    0,   3,     0,   0,     0,   0,        0,    12,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   611,     -1,  39,    0,   3,     0,   0,     0,   0,        0,    13,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   612, 0x1430,  39,    0,   3,     0,   0,     0,   0,        0,    14,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   613,     -1,  39,    0,   3,     0,   0,     0,   0,        0,    15,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   614,     -1,  39,    0,   3,     0,   0,     0,   0,        0,    16,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   615,     -1,  39,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   616,     -1,  39,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   617,     -1,  39,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   618,     -1,  39,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   619,     -1,  39,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   619,     -1,  39,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 39: pl17_yaotome0 */
const Sint32 pl17_own_39[] = {
	CG_FRAME(     4,          0,    0,    0,   623, 0x3022,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    60,          0,    1,    0,   624,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   623,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_39_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   623,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_own_39_loop ),
};

/* own 40: pl17_yaotome2 (40 + atck_level) */
const Sint32 pl17_own_40[] = {
	CG_FRAME(     4,          0,    0,    0,   302, 0x1054,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   303,     -1,  56,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   304,     -1,  56,   41,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   305,     -1,  56,   41,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 43: pl17_yaotome3 */
const Sint32 pl17_own_43[] = {
	CG_FRAME(     8,          0,    0,    0,   306,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   307,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   308,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   264,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   264,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 44: pl17_yaotome3 (44 + atck_level) */
const Sint32 pl17_own_44[] = {
	CG_FRAME(     2,          0,    0,    0,   404, 0x3023,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   405, 0x1020,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   406,     -1,   1,   46,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   404,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   428, 0x1020,  28,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   429,     -1,  28,   47,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   430,     -1,  28,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   431,     -1,  28,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   432,     -1,  28,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   408, 0x1022,  29,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   409,     -1,  29,   48,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   410,     -1,  29,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   411,     -1,  29,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   412,     -1,  29,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   413,     -1,  29,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   414,     -1,  29,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   560,     -1,   1,   49,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   561, 0x1022,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   562,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   563,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   564,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   565,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   566,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   509,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   510,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   511, 0x1022,  30,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   512,     -1,  30,   50,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   513,     -1,  30,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   514,     -1,  31,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   515,     -1,  31,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   560,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   561, 0x1022,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   562,     -1,   1,   51,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   563,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   564,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   565,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   566,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   509,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   510,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   511, 0x1022,  30,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   512,     -1,  30,   52,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   513,     -1,  30,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   514,     -1,  31,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   515,     -1,  31,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   515,     -1,  31,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_45[] = {
	CG_FRAME(     2,          0,    0,    0,   404, 0x3023,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   405, 0x1020,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   406,     -1,   1,   46,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   404,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   428, 0x1020,  28,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   429,     -1,  28,   47,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   430,     -1,  28,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   431,     -1,  28,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   432,     -1,  28,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   408, 0x1022,  29,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   409,     -1,  29,   48,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   410,     -1,  29,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   411,     -1,  29,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   412,     -1,  29,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   413,     -1,  29,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   414,     -1,  29,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   560,     -1,   1,   49,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   561, 0x1022,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   562,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   563,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   564,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   565,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   566,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   509,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   510,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   511, 0x1022,  30,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   512,     -1,  30,   50,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   513,     -1,  30,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   514,     -1,  31,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   515,     -1,  31,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   560,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   561, 0x1022,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   562,     -1,   1,   51,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   563,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   564,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   565,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   566,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   509,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   510,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   511, 0x1022,  30,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   512,     -1,  30,   52,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   513,     -1,  30,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   514,     -1,  31,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   515,     -1,  31,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   588,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   589, 0x1022,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    1,    0,   590,     -1,   1,   53,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   590,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 50: pl17_yaotome4 (50 + atck_level) */
const Sint32 pl17_own_50[] = {
	CG_FRAME(     6,          0,    0,    0,   625,     -1,   0,    0,   0,     0,   0,     0,   0,        0,    24,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   626,     -1,   0,    0,   0,     0,   0,     0,   0,        0,    25,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   627, 0x102b,   0,    0,   0,     0,   0,     0,   0,        0,    26,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   627, 0x3024,   0,    0,   0,     0,   0,     0,   0,        0,    26,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   628,     -1,   0,    0,   0,     0,   0,     0,   0,        0,    26,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   629,     -1,   0,    0,   0,     0,   0,     0,   0,        0,    26,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   630,     -1,   0,    0,   0,     0,   0,     0,   0,        0,    26,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   631,     -1,   0,    0,   0,     0,   0,     0,   0,        0,    26,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   632,     -1,   0,    0,   0,     0,   0,     0,   0,        0,    26,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   633,     -1,   0,    0,   0,     0,   0,     0,   0,        0,    27,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   634, 0x1051,   0,    0,   0,     0,   0,     0,   0,        0,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   635, 0x1051,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   636,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   267, 0x1051,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   267,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_51[] = {
	CG_FRAME(     5,          0,    0,    0,   591,     -1,  14,    0,   0,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   592, 0x1022,  14,    0,   0,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    2,   593, 0x102b,  14,    0,   0,     0,   0,     0,   0,        0,    19,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   594,     -1,  14,    0,   0,     0,   0,     0,   0,        0,    20,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   595, 0x1434,  14,    0,   0,     0,   0,     0,   0,        0,    21,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   596,     -1,  14,    0,   0,     0,   0,     0,   0,        0,    22,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,   -1,   597, 0x1051,  14,    0,   0,     0,   0,     0,   0,        0,    23,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   595,     -1,  14,    0,   0,     0,   0,     0,   0,        0,    21,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   596,     -1,  14,    0,   0,     0,   0,     0,   0,        0,    22,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,   -1,   597, 0x1051,  14,    0,   0,     0,   0,     0,   0,        0,    23,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   595,     -1,  14,    0,   0,     0,   0,     0,   0,        0,    21,      0,    0,     0 ),
	CG_FRAME(    48,          0,    0,    0,   596, 0x3024,  14,    0,   0,     0,   0,     0,   0,        0,    22,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   597, 0x1051,  14,    0,   0,     0,   0,     0,   0,        0,    23,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   595,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   596, 0x1051,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   597,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    2,   598, 0x1051,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   599,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   267,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   267,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_52[] = {
	CG_FRAME(     6,          0,    0,    0,   625,     -1,   0,    0,   0,     0,   0,     0,   0,        0,    24,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   626,     -1,   0,    0,   0,     0,   0,     0,   0,        0,    25,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   627, 0x102b,   0,    0,   0,     0,   0,     0,   0,        0,    26,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   628, 0x300b,   0,    0,   0,     0,   0,     0,   0,        0,    26,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   637, 0x1430,   0,    0,   0,     0,   0,     0,   0,        0,    28,      0,    0,     0 ),
	CG_FRAME(     6,          0,  -16,    0,   638,     -1,   0,    0,   0,     0,   0,     0,   0,        0,    29,      0,    0,     0 ),
	CG_FRAME(     6,          0,  -16,    0,   639,     -1,   0,    0,   0,     0,   0,     0,   0,        0,    30,      0,    0,     0 ),
	CG_FRAME(     6,          0,  -16,    0,   640,     -1,   0,    0,   0,     0,   0,     0,   0,        0,    31,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   641,     -1,   0,    0,   0,     0,   0,     0,   0,        0,    32,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   642,     -1,   0,    0,   0,     0,   0,     0,   0,        0,    33,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   643,     -1,   0,    0,   0,     0,   0,     0,   0,        0,    34,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   644,     -1,   0,    0,   0,     0,   0,     0,   0,        0,    34,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   645,     -1,   0,    0,   0,     0,   0,     0,   0,        0,    34,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,   -1,   646, 0x1051,   0,    0,   0,     0,   0,     0,   0,        0,    32,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   647,     -1,   0,    0,   0,     0,   0,     0,   0,        0,    33,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   648,     -1,   0,    0,   0,     0,   0,     0,   0,        0,    34,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,   -1,   646, 0x1051,   0,    0,   0,     0,   0,     0,   0,        0,    32,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   647,     -1,   0,    0,   0,     0,   0,     0,   0,        0,    33,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   648,     -1,   0,    0,   0,     0,   0,     0,   0,        0,    34,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,   -1,   646, 0x1051,   0,    0,   0,     0,   0,     0,   0,        0,    32,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   647,     -1,   0,    0,   0,     0,   0,     0,   0,        0,    33,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   648,     -1,   0,    0,   0,     0,   0,     0,   0,        0,    34,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,   -1,   646, 0x1051,   0,    0,   0,     0,   0,     0,   0,        0,    32,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   647,     -1,   0,    0,   0,     0,   0,     0,   0,        0,    33,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   648, 0x3024,   0,    0,   0,     0,   0,     0,   0,        0,    34,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   649,     -1,   0,    0,   0,     0,   0,     0,   0,        0,    34,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   650,     -1,   0,    0,   0,     0,   0,     0,   0,        0,    34,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   651,     -1,   0,    0,   0,     0,   0,     0,   0,        0,    34,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   652,     -1,   0,    0,   0,     0,   0,     0,   0,        0,    34,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   653, 0x1051,   0,    0,   0,     0,   0,     0,   0,        0,    35,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   654,     -1,   0,    0,   0,     0,   0,     0,   0,        0,    32,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   655, 0x1051,   0,    0,   0,     0,   0,     0,   0,        0,    33,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   655, 0x1051,   0,    0,   0,     0,   0,     0,   0,        0,    33,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   656,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,   16,    0,   657,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,   16,    0,   658,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,   16,    0,   659,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   660,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   661,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   661,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 12: pl17_aoibana0 (12 + atck_level) */
const Sint32 pl17_own_12[] = {
	CG_FRAME(     4,          0,    0,    0,   567, 0x301d,  59,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   568, 0x143e,  59,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   569, 0x1022,  60,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   570,     -1,  61,   33,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   571,     -1,  61,    0,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   572,     -1,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    1,    0,   573,     -1,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   574,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_13[] = {
	CG_FRAME(     4,          0,    0,    0,   567, 0x301d,  59,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   568, 0x143e,  59,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   569, 0x1022,  60,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   570,     -1,  61,   64,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   571,     -1,  61,    0,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   572,     -1,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    1,    0,   573,     -1,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   574,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_14[] = {
	CG_FRAME(     4,          0,    0,    0,   567, 0x301d,  59,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   568, 0x143e,  59,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   569, 0x1022,  60,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   570,     -1,  61,   34,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   571,     -1,  61,    0,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   572,     -1,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    1,    0,   573,     -1,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   574,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 15: pl17_aoibana1_2 (15 + atck_level) */
const Sint32 pl17_own_15[] = {
	CG_FRAME(     4,          0,    0,    0,   567, 0x301e,  59,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   568, 0x143e,  59,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   575, 0x1022,  60,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   576,     -1,  61,   35,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   577,     -1,  61,    0,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   578,     -1,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    1,    0,   579,     -1,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   580,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_16[] = {
	CG_FRAME(     4,          0,    0,    0,   567, 0x301e,  59,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   568, 0x143e,  59,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   575, 0x1022,  60,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   576,     -1,  61,   65,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   577,     -1,  61,    0,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   578,     -1,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    1,    0,   579,     -1,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   580,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_17[] = {
	CG_FRAME(     4,          0,    0,    0,   567, 0x301e,  59,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   568, 0x143e,  59,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   575, 0x1022,  60,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   576,     -1,  61,   36,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   577,     -1,  61,    0,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   578,     -1,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    1,    0,   579,     -1,  61,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   580,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 18: pl17_aoibana2_2 (18 + atck_level) */
const Sint32 pl17_own_18[] = {
	CG_FRAME(     4,          0,    0,    0,   581, 0x301f,  62,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   582, 0x143a,  62,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   583, 0x1022,  63,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   584,     -1,  64,   37,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_19[] = {
	CG_FRAME(     4,          0,    0,    0,   581, 0x301f,  62,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   582, 0x143a,  62,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   583, 0x1022,  63,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   584,     -1,  64,   66,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_20[] = {
	CG_FRAME(     4,          0,    0,    0,   581, 0x301f,  62,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   582, 0x143a,  62,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   583, 0x1022,  63,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   584,     -1,  64,   38,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 21: pl17_aoibana3_2 (21 + atck_level) */
const Sint32 pl17_own_21[] = {
	CG_FRAME(     6,          0,    0,    0,   585, 0x1440,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   586,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   587,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   270,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   263,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   264,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 24: pl17_kototsuki0 (24 + atck_level) */
const Sint32 pl17_own_24[] = {
	CG_FRAME(     3,          0,    0,    1,   567, 0x301a,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_24_loop[] = {
	CG_FRAME(     5,          0,    0,    0,   280,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   281, 0x1436,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   282,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   283,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   284, 0x1437,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   285,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_own_24_loop ),
};

/* own 27: pl17_kototsuki2 (27 + atck_level) */
const Sint32 pl17_own_27[] = {
	CG_FRAME(    10,          0,    0,    0,   264,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   264,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 30: pl17_kototsuki2 (30 + atck_level) */
const Sint32 pl17_own_30[] = {
	CG_FRAME(     2,          0,    0,    0,   588,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   589, 0x1022,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   590,     -1,  14,   39,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   591,     -1,  14,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   590,     -1,  14,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   589,     -1,  14,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   599,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 33: pl17_kototsuki4 (33 + atck_level) */
const Sint32 pl17_own_33[] = {
	CG_FRAME(     5,          0,    0,    0,   591,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   592, 0x1022,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   593,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   594,     -1,  14,   83,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   600,     -1,  14,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   600,     -1,  14,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   601,     -1,  14,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   602,     -1,  14,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   598,     -1,  14,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   599,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 36: pl17_kototsuki4 (36 + atck_level) */
const Sint32 pl17_own_36[] = {
	CG_FRAME(     5,          0,    0,    0,   591,     -1,  14,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   592, 0x1022,  14,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   593, 0x102b,  14,    0,   3,     0,   0,     0,   0,        0,    19,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   594,     -1,  14,    0,   3,     0,   0,     0,   0,        0,    20,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   595, 0x1434,  14,    0,   3,     0,   0,     0,   0,        0,    21,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   596, 0x301c,  14,    0,   3,     0,   0,     0,   0,        0,    22,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   597, 0x1051,  14,    0,   3,     0,   0,     0,   0,        0,    23,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   595, 0x1051,  14,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    2,   596, 0x1051,  14,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   597,     -1,  14,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   598,     -1,  14,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   599,     -1,  14,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   267,     -1,  14,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   267,     -1,  14,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 9: pl17_chouhatsu0 */
const Sint32 pl17_own_09[] = {
	CG_FRAME(     7,          0,    0,    0,   328,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   329,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   330,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   331,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   332,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   333,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   332,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   331,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 60: pl17_catch0 */
const Sint32 pl17_own_60[] = {
	CG_FRAME(     5,          0,    0,    0,   666,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     1,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   667,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   668,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   669,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   670, 0x300c,   1,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   671,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   672,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   673,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   674,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   675,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   278,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_61[] = {
	CG_FRAME(     4,          0,    0,    2,   301,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    2,   275,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    2,   276,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   277,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   277,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   278,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   279,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    3,   279,     -1,   0,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   666,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     1,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   667,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   668,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   669,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   670, 0x300c,   1,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   671,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   672,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   673,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   674,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   675,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   278,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 54: catch_00 */
const Sint32 pl17_nml_54[] = {
	CG_FRAME(     1,          0,    0,    0,   294,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   295,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   295,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 55: catch_00 */
const Sint32 pl17_nml_55[] = {
	CG_FRAME(     2,          0,    0,    0,   294,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   295,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   295,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 56: catch_01; nml 57: catch_01 */
const Sint32 pl17_nml_56[] = {
	CG_FRAME(     3,          0,    0,    0,   296,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   297,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   298,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 *const pl17_shot_tbl[] = {
	pl17_shot_00, pl17_shot_01, pl17_shot_02, pl17_shot_03, pl17_shot_04, pl17_shot_05,
	pl17_shot_06, pl17_shot_07, 0,
};

const Sint32 pl17_shot_00[] = {
	CG_FRAME(     2,          0,    0,    0,   165,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   166,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   167,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   168,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   169,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   170,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   171,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   172,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_shot_00 ),
};

const Sint32 pl17_shot_01[] = {
	CG_FRAME(     2,          0,    0,    0,   165,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   166,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   167,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   168,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   169,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   170,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   171,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   172,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_shot_01 ),
};

const Sint32 pl17_shot_02[] = {
	CG_FRAME(     2,          0,    0,    0,   165,     -1,   1,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   166,     -1,   1,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   167,     -1,   1,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   168,     -1,   1,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   169,     -1,   1,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   170,     -1,   1,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   171,     -1,   1,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   172,     -1,   1,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_shot_02 ),
};

const Sint32 pl17_shot_07[] = {
	CG_FRAME(     1,          0,    0,    0,   186,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   187,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   188,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   189,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   190,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   191,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   192,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   193,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   194,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   195,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   196,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   197,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   198,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   199,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   200,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   201,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_shot_03[] = {
	CG_FRAME(     2,          0,    0,    0,   165,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_shot_03_loop[] = {
	CG_FRAME(     2,          0,    0,    1,   166,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   167,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   168,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   169,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   170,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   171,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   172,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   165,     -1,   1,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_shot_03_loop ),
};

const Sint32 pl17_shot_04[] = {
	CG_FRAME(     2,          0,    0,    0,     0, 0x302b,   3,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     1,     -1,   3,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     2,     -1,   2,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,     3,     -1,   2,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,     4,     -1,   2,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,     5,     -1,   2,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,     6,     -1,   2,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,     7,     -1,   2,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,     8,     -1,   2,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,     9,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    10,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    11,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_shot_06[] = {
	CG_FRAME(     2,          0,    0,    0,     0, 0x302b,   3,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     1,     -1,   3,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     2,     -1,   2,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,     3,     -1,   2,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,     4,     -1,   2,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,     5,     -1,   2,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,     6,     -1,   2,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,     7,     -1,   2,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,     8,     -1,   2,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,     9,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    10,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    11,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl17_shot_05[] = {
	CG_FRAME(     4,          0,    0,    0,    12,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    13,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    14,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    15,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    16,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    17,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    18,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    19,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl17_shot_05 ),
};

const Sint32 *const pl17_ef_tbl[] = {
	pl17_ef_00, pl17_ef_01, pl17_ef_02, pl17_ef_03, pl17_ef_04, pl17_ef_05,
	pl17_ef_06, pl17_ef_07, pl17_ef_08, 0,
};

const Sint32 pl17_ef_00[] = {
	CG_EF_FRAME(     1,          0,    0,    0,   173,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   174,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   165,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   175,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   176,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   177,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   178,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   179,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   180,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   181,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   182,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   183,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   184,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   185,     -1 ),
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl17_ef_01[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    20,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    21,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    22,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    23,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    24,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    25,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    26,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    27,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    28,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    29,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    30,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    31,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    32,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    33,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    34,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    35,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    36,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    37,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    38,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    39,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    40,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    41,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    42,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    43,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl17_ef_02[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    -1,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    -1,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    44,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    45,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    46,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    47,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    48,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    49,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    50,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    51,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    52,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    53,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    54,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    55,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    56,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    -1,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    -1,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    -1,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    -1,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    -1,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    -1,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    -1,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    -1,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    -1,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl17_ef_03[] = {
	CG_EF_FRAME(     1,          0,    0,    0,    57,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    58,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    59,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    60,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    61,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    62,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    63,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    64,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    65,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    66,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    67,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    68,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    69,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    70,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    71,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    72,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    73,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    74,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    75,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    76,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    77,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    78,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    79,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    80,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    81,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    82,     -1 ),
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl17_ef_04[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    99,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   100,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   101,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   102,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   103,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   104,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   105,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   106,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   107,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   108,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   109,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   110,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   111,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   112,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   113,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   114,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   115,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   116,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   117,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl17_ef_05[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   118,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   119,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   120,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   121,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   122,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   123,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   124,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   125,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   126,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   127,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   128,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   129,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   130,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   131,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   132,     -1 ),
	CG_EF_FRAME(     2, FRAME_LOOP,    0,    0,   133,     -1 ),
	CG_NEXT( pl17_ef_05 ),
};

const Sint32 pl17_ef_06[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    83,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    84,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    85,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    86,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    87,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    88,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    89,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    90,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    91,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    92,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    93,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    94,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    95,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    96,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    97,     -1 ),
	CG_EF_FRAME(     2, FRAME_LOOP,    0,    0,    98,     -1 ),
	CG_NEXT( pl17_ef_06 ),
};

const Sint32 pl17_ef_07[] = {
	CG_EF_FRAME(     3,          0,    0,    0,   134,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   135,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   136,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   137,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   138,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   139,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   140,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   141,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   142,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   143,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   144,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   145,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   146,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   147,     -1 ),
	CG_EF_FRAME(     3,  FRAME_END,    0,    0,   148,     -1 ),
};

const Sint32 pl17_ef_08[] = {
	CG_EF_FRAME(     5,          0,    0,    0,   149,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   150,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   151,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   152,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   153,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   154,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   155,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   156,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   157,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   158,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   159,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   160,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   161,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   162,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   163,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   164,     -1 ),
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1 ),
};
