/* Yuri (fighter 28): the animations, PL1C_TBL.BIN on the Dreamcast. PL_ADRS's
   char_adrs points here, at its head (PL_CHAR_HEAD).

   pl28_char_head     the head: the groups; a list of animations, mostly its throws' and
                         counters', that the program is not seen to read (unk_04); the shots'
                         animations (ef_char_set) and the effects' (ef_char_set2)
   pl28_grp_tbl       the groups: pl_char_set( w, group, no ) takes the group's table from here
                         and starts its animation no. 0 nml: the shared moves (pl_nml.c), 1 dm: the
                         hit reactions (hit.c), 2 own: the fighter's own moves (pl28.c), 3 atck:
                         the normal attacks (pl_atck_set); the eight after those are the four again.
   pl28_GROUP_tbl     a group's animations
   pl28_GROUP_NN      an animation, named by the first group and number that has it: its frames
                         in order. A frame with FRAME_LOOP is followed by the frame the animation
                         goes on from (CG_NEXT; pl28_GROUP_NN_loop where that is no animation's
                         first frame); one with FRAME_END is its last.
   pl28_shot_NN, pl28_ef_NN  the shots' and effects' animations; an effect's may have the
                         short frames of EF_FRAME
   pl28_unused_NN     frames that nothing reaches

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

extern const Sint32 pl28_nml_00[], pl28_nml_01[], pl28_nml_02[], pl28_nml_03[], pl28_nml_04[], pl28_nml_05[],
	pl28_nml_06[], pl28_nml_06_loop[], pl28_nml_07[], pl28_nml_08[], pl28_nml_09[], pl28_nml_09_loop[],
	pl28_nml_10[], pl28_nml_11[], pl28_nml_12[], pl28_nml_12_loop[], pl28_nml_13[], pl28_nml_14[],
	pl28_nml_15[], pl28_nml_15_loop[], pl28_nml_16[], pl28_nml_16_loop[], pl28_nml_17[], pl28_nml_17_loop[],
	pl28_nml_18[], pl28_nml_51[], pl28_nml_19[], pl28_nml_19_loop[], pl28_nml_20[], pl28_nml_20_loop[],
	pl28_nml_32[], pl28_nml_34[], pl28_nml_37[], pl28_nml_38[], pl28_nml_33[], pl28_nml_35[], pl28_nml_21[],
	pl28_nml_22[], pl28_nml_23[], pl28_nml_23_loop[], pl28_nml_24[], pl28_nml_25[], pl28_nml_26[],
	pl28_nml_26_loop[], pl28_nml_27[], pl28_nml_28[], pl28_nml_29[], pl28_nml_29_loop[], pl28_nml_64[],
	pl28_nml_65[], pl28_nml_66[], pl28_nml_69[], pl28_nml_70[], pl28_nml_67[], pl28_nml_68[], pl28_nml_61[],
	pl28_nml_62[], pl28_nml_62_loop[], pl28_nml_30[], pl28_nml_30_loop[], pl28_nml_31[], pl28_nml_31_loop[],
	pl28_nml_44[], pl28_nml_44_loop[], pl28_nml_47[], pl28_nml_47_loop[], pl28_nml_45[], pl28_nml_45_loop[],
	pl28_nml_46[], pl28_nml_46_loop[], pl28_nml_42[], pl28_nml_42_loop[], pl28_nml_36[], pl28_nml_82[],
	pl28_nml_80[], pl28_nml_81[], pl28_nml_83[], pl28_nml_50[], pl28_atck_00[], pl28_atck_01[], pl28_atck_06[],
	pl28_atck_07[], pl28_atck_07_loop[], pl28_atck_02[], pl28_atck_03[], pl28_atck_04[], pl28_nml_71[],
	pl28_atck_05[], pl28_atck_09[], pl28_atck_08[], pl28_atck_10[], pl28_atck_11[], pl28_atck_12[],
	pl28_atck_13[], pl28_atck_14[], pl28_atck_15[], pl28_atck_16[], pl28_atck_17[], pl28_atck_18[],
	pl28_atck_18_loop[], pl28_atck_24[], pl28_atck_19[], pl28_atck_20[], pl28_atck_26[], pl28_atck_21[],
	pl28_atck_27[], pl28_atck_22[], pl28_atck_23[], pl28_atck_29[], pl28_atck_30[], pl28_atck_31[],
	pl28_nml_54[], pl28_nml_55[], pl28_nml_56[], pl28_nml_39[], pl28_nml_39_loop[], pl28_nml_40[],
	pl28_own_85[], pl28_own_86[], pl28_own_95[], pl28_own_95_loop[], pl28_own_88[], pl28_own_87[],
	pl28_own_87_loop[], pl28_own_89[], pl28_own_90[], pl28_own_97[], pl28_own_91[], pl28_own_45[],
	pl28_own_99[], pl28_own_09[], pl28_own_10[], pl28_own_11[], pl28_own_00[], pl28_own_03[], pl28_own_106[],
	pl28_own_107[], pl28_own_06[], pl28_own_33[], pl28_own_34[], pl28_own_35[], pl28_own_92[],
	pl28_own_92_loop[], pl28_own_36[], pl28_own_37[], pl28_own_38[], pl28_own_94[], pl28_own_39[],
	pl28_own_40[], pl28_unused_00[], pl28_own_101[], pl28_own_42[], pl28_own_43[], pl28_own_44[],
	pl28_own_104[], pl28_own_12[], pl28_own_13[], pl28_own_14[], pl28_own_15[], pl28_own_46[],
	pl28_own_46_loop[], pl28_own_47[], pl28_own_47_loop[], pl28_own_49[], pl28_own_18[], pl28_own_18_loop[],
	pl28_own_19[], pl28_own_19_loop[], pl28_own_20[], pl28_own_20_loop[], pl28_own_21[], pl28_own_21_loop[],
	pl28_own_24[], pl28_own_30[], pl28_own_27[], pl28_own_96[], pl28_own_59[], pl28_own_62[],
	pl28_own_62_loop[], pl28_own_68[], pl28_own_68_loop[], pl28_own_75[], pl28_own_76[], pl28_own_78[],
	pl28_own_74[], pl28_own_98[], pl28_own_84[], pl28_own_65[], pl28_own_81[], pl28_own_71[], pl28_own_50[],
	pl28_own_53[], pl28_own_53_loop[], pl28_own_56[], pl28_own_51[], pl28_own_54[], pl28_own_54_loop[],
	pl28_own_57[], pl28_own_52[], pl28_own_55[], pl28_own_55_loop[], pl28_own_58[], pl28_nml_72[],
	pl28_dm_00[], pl28_dm_01[], pl28_dm_01_loop[], pl28_dm_02[], pl28_dm_02_loop[], pl28_dm_03[],
	pl28_dm_03_loop[], pl28_dm_04[], pl28_dm_04_loop[], pl28_dm_05[], pl28_dm_05_loop[], pl28_dm_06[],
	pl28_dm_06_loop[], pl28_dm_07[], pl28_dm_07_loop[], pl28_dm_08[], pl28_dm_08_loop[], pl28_dm_09[],
	pl28_dm_09_loop[], pl28_dm_34[], pl28_dm_19[], pl28_dm_19_loop[], pl28_dm_20[], pl28_dm_21[], pl28_dm_22[],
	pl28_dm_27[], pl28_dm_32[], pl28_dm_32_loop[], pl28_dm_33[], pl28_dm_33_loop[], pl28_nml_52[],
	pl28_dm_44[], pl28_dm_35[], pl28_dm_45[], pl28_dm_23[], pl28_dm_23_loop[], pl28_dm_46[], pl28_dm_36[],
	pl28_dm_37[], pl28_dm_39[], pl28_dm_41[], pl28_dm_42[], pl28_dm_24[], pl28_dm_24_loop[], pl28_dm_26[],
	pl28_dm_25[], pl28_dm_25_loop[], pl28_dm_47[], pl28_dm_47_loop[], pl28_dm_48[], pl28_dm_48_loop[],
	pl28_shot_tbl[], pl28_shot_15[], pl28_shot_00[], pl28_shot_00_loop[], pl28_shot_09[], pl28_shot_10[],
	pl28_shot_11[], pl28_shot_17[], pl28_shot_18[], pl28_shot_03[], pl28_shot_03_loop[], pl28_shot_04[],
	pl28_shot_04_loop[], pl28_shot_05[], pl28_shot_05_loop[], pl28_shot_16[], pl28_shot_12[],
	pl28_shot_12_loop[], pl28_shot_13[], pl28_shot_13_loop[], pl28_shot_14[], pl28_shot_14_loop[],
	pl28_shot_06[], pl28_shot_07[], pl28_shot_08[], pl28_ef_00[], pl28_unused_01[], pl28_ef_03[], pl28_ef_04[],
	pl28_ef_05[], pl28_ef_06[], pl28_ef_07[], pl28_ef_08[], pl28_ef_09[], pl28_ef_10[], pl28_ef_11[],
	pl28_ef_12[], pl28_ef_13[], pl28_ef_14[], pl28_ef_15[], pl28_ef_16[], pl28_ef_17[];
extern const Sint32 *const pl28_unk_04[], *const pl28_nml_tbl[], *const pl28_own_tbl[], *const pl28_atck_tbl[],
	*const pl28_dm_tbl[], *const pl28_ef_tbl[];
extern const Sint32 *const *const pl28_grp_tbl[];
extern const void *const pl28_char_head[];

const void *const pl28_char_head[] = {
	pl28_grp_tbl, pl28_unk_04, pl28_shot_tbl, pl28_ef_tbl,
};

const Sint32 *const pl28_unk_04[] = {
	pl28_nml_00, pl28_own_85, pl28_own_86, pl28_own_21, pl28_own_24, pl28_own_87,
	pl28_own_89, 0,
};

const Sint32 *const *const pl28_grp_tbl[] = {
	pl28_nml_tbl, pl28_dm_tbl, pl28_own_tbl, pl28_atck_tbl, pl28_nml_tbl, pl28_dm_tbl,
	pl28_own_tbl, pl28_atck_tbl, pl28_nml_tbl, pl28_dm_tbl, pl28_own_tbl, pl28_atck_tbl,
};

const Sint32 *const pl28_nml_tbl[] = {
	pl28_nml_00, pl28_nml_01, pl28_nml_02, pl28_nml_03, pl28_nml_04, pl28_nml_05,
	pl28_nml_06, pl28_nml_07, pl28_nml_08, pl28_nml_09, pl28_nml_10, pl28_nml_11,
	pl28_nml_12, pl28_nml_13, pl28_nml_14, pl28_nml_15, pl28_nml_16, pl28_nml_17,
	pl28_nml_18, pl28_nml_19, pl28_nml_20, pl28_nml_21, pl28_nml_22, pl28_nml_23,
	pl28_nml_24, pl28_nml_25, pl28_nml_26, pl28_nml_27, pl28_nml_28, pl28_nml_29,
	pl28_nml_30, pl28_nml_31, pl28_nml_32, pl28_nml_33, pl28_nml_34, pl28_nml_35,
	pl28_nml_36, pl28_nml_37, pl28_nml_38, pl28_nml_39, pl28_nml_40, pl28_nml_02,
	pl28_nml_42, pl28_nml_42, pl28_nml_44, pl28_nml_45, pl28_nml_46, pl28_nml_47,
	pl28_nml_45, pl28_nml_46, pl28_nml_50, pl28_nml_51, pl28_nml_52, pl28_nml_52,
	pl28_nml_54, pl28_nml_55, pl28_nml_56, pl28_nml_56, pl28_nml_50, pl28_nml_50,
	pl28_nml_00, pl28_nml_61, pl28_nml_62, pl28_nml_00, pl28_nml_64, pl28_nml_65,
	pl28_nml_66, pl28_nml_67, pl28_nml_68, pl28_nml_69, pl28_nml_70, pl28_nml_71,
	pl28_nml_72, pl28_nml_00, pl28_nml_00, pl28_nml_00, pl28_nml_00, pl28_nml_00,
	pl28_nml_00, pl28_nml_00, pl28_nml_80, pl28_nml_81, pl28_nml_82, pl28_nml_83,
	0,
};

const Sint32 *const pl28_own_tbl[] = {
	pl28_own_00, pl28_own_00, pl28_own_00, pl28_own_03, pl28_own_03, pl28_own_03,
	pl28_own_06, pl28_own_06, pl28_own_06, pl28_own_09, pl28_own_10, pl28_own_11,
	pl28_own_12, pl28_own_13, pl28_own_14, pl28_own_15, pl28_own_15, pl28_own_15,
	pl28_own_18, pl28_own_19, pl28_own_20, pl28_own_21, pl28_own_21, pl28_own_21,
	pl28_own_24, pl28_own_24, pl28_own_24, pl28_own_27, pl28_own_27, pl28_own_27,
	pl28_own_30, pl28_own_30, pl28_own_30, pl28_own_33, pl28_own_34, pl28_own_35,
	pl28_own_36, pl28_own_37, pl28_own_38, pl28_own_39, pl28_own_40, pl28_own_40,
	pl28_own_42, pl28_own_43, pl28_own_44, pl28_own_45, pl28_own_46, pl28_own_47,
	pl28_own_47, pl28_own_49, pl28_own_50, pl28_own_51, pl28_own_52, pl28_own_53,
	pl28_own_54, pl28_own_55, pl28_own_56, pl28_own_57, pl28_own_58, pl28_own_59,
	pl28_own_59, pl28_own_59, pl28_own_62, pl28_own_62, pl28_own_62, pl28_own_65,
	pl28_own_65, pl28_own_65, pl28_own_68, pl28_own_68, pl28_own_68, pl28_own_71,
	pl28_own_71, pl28_own_71, pl28_own_74, pl28_own_75, pl28_own_76, pl28_own_76,
	pl28_own_78, pl28_own_78, pl28_own_78, pl28_own_81, pl28_own_81, pl28_own_81,
	pl28_own_84, pl28_own_85, pl28_own_86, pl28_own_87, pl28_own_88, pl28_own_89,
	pl28_own_90, pl28_own_91, pl28_own_92, pl28_own_36, pl28_own_94, pl28_own_95,
	pl28_own_96, pl28_own_97, pl28_own_98, pl28_own_99, pl28_own_99, pl28_own_101,
	pl28_own_43, pl28_own_44, pl28_own_104, pl28_own_46, pl28_own_106, pl28_own_107,
	0,
};

const Sint32 *const pl28_atck_tbl[] = {
	pl28_atck_00, pl28_atck_01, pl28_atck_02, pl28_atck_03, pl28_atck_04, pl28_atck_05,
	pl28_atck_06, pl28_atck_07, pl28_atck_08, pl28_atck_09, pl28_atck_10, pl28_atck_11,
	pl28_atck_12, pl28_atck_13, pl28_atck_14, pl28_atck_15, pl28_atck_16, pl28_atck_17,
	pl28_atck_18, pl28_atck_19, pl28_atck_20, pl28_atck_21, pl28_atck_22, pl28_atck_23,
	pl28_atck_24, pl28_atck_19, pl28_atck_26, pl28_atck_27, pl28_atck_22, pl28_atck_29,
	pl28_atck_30, pl28_atck_31, 0,
};

const Sint32 *const pl28_dm_tbl[] = {
	pl28_dm_00, pl28_dm_01, pl28_dm_02, pl28_dm_03, pl28_dm_04, pl28_dm_05,
	pl28_dm_06, pl28_dm_07, pl28_dm_08, pl28_dm_09, pl28_nml_21, pl28_nml_22,
	pl28_nml_23, pl28_nml_24, pl28_nml_25, pl28_nml_26, pl28_nml_27, pl28_nml_28,
	pl28_nml_29, pl28_dm_19, pl28_dm_20, pl28_dm_21, pl28_dm_22, pl28_dm_23,
	pl28_dm_24, pl28_dm_25, pl28_dm_26, pl28_dm_27, pl28_dm_19, pl28_dm_21,
	pl28_nml_30, pl28_nml_31, pl28_dm_32, pl28_dm_33, pl28_dm_34, pl28_dm_35,
	pl28_dm_36, pl28_dm_37, pl28_dm_37, pl28_dm_39, pl28_dm_39, pl28_dm_41,
	pl28_dm_42, pl28_nml_52, pl28_dm_44, pl28_dm_45, pl28_dm_46, pl28_dm_47,
	pl28_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard  unk  catch_se  catch  ef_pos  back  front */

/* nml 0: pl28_t3_0, pl28_appear_1, pl_init, nml_00_0, timeover_00, pl_finish_set, pl_judge_set,
   pl_nml_set; nml 60: pl_wall_jump_set; nml 63: parry_set (63 + no) */
const Sint32 pl28_nml_00[] = {
	CG_FRAME(     5,          0,    0,    0,    98,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    99,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   100,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    97,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    98,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    99,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   100,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   101,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   102,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   103,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_nml_00 ),
};

/* nml 1: nml_00_0, pl_crouch_set */
const Sint32 pl28_nml_01[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   104,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_nml_01 ),
};

/* nml 2: nml_02_walk, pl_walk_set; nml 41: pl_crouch_walk_set */
const Sint32 pl28_nml_02[] = {
	CG_FRAME(     6,          0,    0,    0,   105,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   106,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   107,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   108,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   109,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   110,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   111,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   112,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_nml_02 ),
};

/* nml 3: nml_02_walk, pl_walk_set */
const Sint32 pl28_nml_03[] = {
	CG_FRAME(     6,          0,    0,    0,   113,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   114,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   115,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   116,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   117,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   118,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   119,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   120,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_nml_03 ),
};

/* nml 4: nml_01_2, crouch_end_set */
const Sint32 pl28_nml_04[] = {
	CG_FRAME(     2,          0,    0,    2,   104,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_nml_05[] = {
	CG_FRAME(     2,          0,    0,    1,   152,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_nml_06[] = {
	CG_FRAME(     2,          0,    0,    0,   153,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_nml_06_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   153,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_nml_06_loop ),
};

/* nml 7: nml_01_0, crouch_set */
const Sint32 pl28_nml_07[] = {
	CG_FRAME(     2,          0,    0,    2,   150,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_nml_08[] = {
	CG_FRAME(     2,          0,    0,    1,   151,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_nml_09[] = {
	CG_FRAME(     2,          0,    0,    0,   104,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_nml_09_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   104,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_nml_09_loop ),
};

/* nml 10: turn_set */
const Sint32 pl28_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,   154,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_nml_11[] = {
	CG_FRAME(     2,          0,    0,    1,   155,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_nml_12[] = {
	CG_FRAME(     2,          0,    0,    2,   156,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_nml_12_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,    97,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_nml_12_loop ),
};

/* nml 13: turn_set */
const Sint32 pl28_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,   157,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_nml_14[] = {
	CG_FRAME(     2,          0,    0,    1,   158,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_nml_15[] = {
	CG_FRAME(     2,          0,    0,    2,   151,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_nml_15_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   104,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_nml_15_loop ),
};

/* nml 16: nml_03_7, nml_03_10, pl_hit_jump_set, pl_low_jump_set */
const Sint32 pl28_nml_16[] = {
	CG_FRAME(     2,          0,    0,    0,   150,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_nml_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   150,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_nml_16_loop ),
};

/* nml 17: nml_03_1, nml_03_3, nml_03_4, nml_03_6, dm_air_guard_2, pl_land_set */
const Sint32 pl28_nml_17[] = {
	CG_FRAME(     2,          0,    0,    0,   150,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_nml_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   150,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_nml_17_loop ),
};

/* nml 18: nml_03_0, nml_03_9 */
const Sint32 pl28_nml_18[] = {
	CG_FRAME(     6,          0,    0,    0,   121,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   122,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   123,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   124,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   125,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   126,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   127,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   128,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 51: pl_jump_fall_set */
const Sint32 pl28_nml_51[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   129,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_nml_51 ),
};

/* nml 19: nml_03_0, nml_03_5, nml_03_9 */
const Sint32 pl28_nml_19[] = {
	CG_FRAME(     4,          0,    0,    0,   130,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   131,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   132,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   133,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   134,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   135,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   136,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   137,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   138,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_nml_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   139,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_nml_19_loop ),
};

/* nml 20: nml_03_0, nml_03_9 */
const Sint32 pl28_nml_20[] = {
	CG_FRAME(     5,          0,    0,    0,   121,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   140,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   141,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   142,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   143,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   144,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   145,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   146,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   147,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   148,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_nml_20_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   149,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_nml_20_loop ),
};

/* nml 32: cmd_dash_f, dash_set */
const Sint32 pl28_nml_32[] = {
	CG_FRAME(     2,          0,    0,    1,   153,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   167,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   168,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   170,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 34: dash_2 */
const Sint32 pl28_nml_34[] = {
	CG_FRAME(     4,          0,    0,    0,   150,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   150,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_nml_00 ),
};

/* nml 37: cmd_run_time, cmd_run_near, run_0 */
const Sint32 pl28_nml_37[] = {
	CG_FRAME(     7,          0,    0,    0,   171,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   172, 0x1436,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   173,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   174,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   175, 0x1437,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   176,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_nml_37 ),
};

/* nml 38: run_1 */
const Sint32 pl28_nml_38[] = {
	CG_FRAME(     5,          0,    0,    0,   153,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   153,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_nml_00 ),
};

/* nml 33: cmd_dash_b, back_dash_set */
const Sint32 pl28_nml_33[] = {
	CG_FRAME(     3,          0,    0,    1,   153,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   177,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   178,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   179,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   180,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 35: dash_2 */
const Sint32 pl28_nml_35[] = {
	CG_FRAME(     4,          0,    0,    0,   150,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   150,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_nml_00 ),
};

/* nml 21: cpu_guard_set, nml_06_4, pl_guard_set */
const Sint32 pl28_nml_21[] = {
	CG_FRAME(     8,          0,    0,    0,   163,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
};

/* nml 22: nml_06_1, nml_06_2 */
const Sint32 pl28_nml_22[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   164,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_nml_22 ),
};

/* nml 23: nml_06_0; dm 12: guard_ck, dm_guard_set, dm_guard_break, dm_guard_1 */
const Sint32 pl28_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,   164,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   163,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_nml_23_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   163,     -1,   1,    0,   3,     0,   0,     1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_nml_23_loop ),
};

/* nml 24: cpu_guard_set, nml_06_4, pl_guard_set */
const Sint32 pl28_nml_24[] = {
	CG_FRAME(     8,          0,    0,    0,   165,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
};

/* nml 25: nml_06_0, nml_06_3 */
const Sint32 pl28_nml_25[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   166,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_nml_25 ),
};

/* nml 26: nml_06_2; dm 15: guard_ck, dm_guard_set, dm_guard_break, dm_guard_1 */
const Sint32 pl28_nml_26[] = {
	CG_FRAME(     8,          0,    0,    0,   166,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   165,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_nml_26_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   165,     -1,   2,    0,   3,     0,   0,     2,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_nml_26_loop ),
};

/* nml 27: pl_guard_set */
const Sint32 pl28_nml_27[] = {
	CG_FRAME(     8,          0,    0,    0,   300,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_nml_28[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   301,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_nml_28 ),
};

/* dm 18: dm_guard_set, dm_guard_break */
const Sint32 pl28_nml_29[] = {
	CG_FRAME(     8,          0,    0,    0,   301,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   300,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_nml_29_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   300,     -1,   3,    0,   3,     0,   0,     3,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_nml_29_loop ),
};

const Sint32 pl28_nml_64[] = {
	CG_FRAME(     2,          0,    0,    0,   296,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   297,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   296,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_nml_65[] = {
	CG_FRAME(     2,          0,    0,    0,   298,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   299,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   298,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_nml_66[] = {
	CG_FRAME(     2,          0,    0,    0,   300,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   301,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   300,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 69: pl_max_set */
const Sint32 pl28_nml_69[] = {
	CG_FRAME(     3,          0,    0,    0,   499,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   500,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   501,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    1,   502,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 70: nml_17_2 */
const Sint32 pl28_nml_70[] = {
	CG_FRAME(     4,          0,    0,    0,   502,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   500,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_nml_00 ),
};

/* nml 67: nml_15_0 */
const Sint32 pl28_nml_67[] = {
	CG_FRAME(     5,          0,    0,    0,   248,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   249,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   250,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    42,          0,    0,    1,   251,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   251,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 68: nml_15_0 */
const Sint32 pl28_nml_68[] = {
	CG_FRAME(     5,          0,    0,    0,   302,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   302,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   302,     -1,  11,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 61: pl_roll_set */
const Sint32 pl28_nml_61[] = {
	CG_FRAME(     3,          0,    0,    0,   303,     -1,  63,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   304,     -1,  63,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    13,          0,    0,    1,   305,     -1,  63,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   304,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   303,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 62: nml_12_0 */
const Sint32 pl28_nml_62[] = {
	CG_FRAME(     4,          0,    0,    0,   197,     -1,  65,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   196,     -1,  65,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   195,     -1,  65,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   194,     -1,  65,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   152,     -1,  65,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_nml_62_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    1,   153,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_nml_62_loop ),
};

/* nml 30: nml_19_0, pl_roll_set */
const Sint32 pl28_nml_30[] = {
	CG_FRAME(     2,          0,    0,    1,   194,     -1,  64,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   195,     -1,  64,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   196,     -1,  64,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   197,     -1,  64,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   198,     -1,  64,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   199,     -1,  64,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   152,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   153,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_nml_30_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   153,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_nml_30_loop ),
};

/* dm 31: dm_slide_1 */
const Sint32 pl28_nml_31[] = {
	CG_FRAME(     4,          0,    0,    1,   200,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   201,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   202,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   203,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   204,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   205,     -1,   5,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_nml_31_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   153,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_nml_31_loop ),
};

const Sint32 pl28_nml_44[] = {
	CG_FRAME(     6,          0,    0,    0,   239,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   240,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   241,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   242,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   241,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   242,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   241,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   242,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   241,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   242,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   241,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   241,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   243,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    7,   244,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   245,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   246,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   247,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    26,          0,    0,    0,   245,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   248,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   249,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   250,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_nml_44_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   251,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_nml_44_loop ),
};

/* nml 47: pl28_appear_0 */
const Sint32 pl28_nml_47[] = {
	CG_FRAME(     6,          0,    0,    0,   239,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   240,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   248, 0xf008,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   249,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   250,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_nml_47_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   251,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_nml_47_loop ),
};

const Sint32 pl28_nml_45[] = {
	CG_FRAME(     6,          0,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   262,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   263,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   264,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   263,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   264,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   263,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   264,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   263,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   277,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   264,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   265,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   252,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   253,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   254,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   255,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   256,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   260,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    6,   257,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   258,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_nml_45_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   259,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_nml_45_loop ),
};

/* nml 46: pl28_t3_2 */
const Sint32 pl28_nml_46[] = {
	CG_FRAME(     6,          0,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   262,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   263,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   264,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   263,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   264,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   263,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   264,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   263,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   277,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   264,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   265,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   266,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   268,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   269,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   270,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   271,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    5,   272,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   273,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   274,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   275,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   274,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   275,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   274,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   275,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   274,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   275,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   274,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   275,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_nml_46_loop[] = {
	CG_FRAME(     6,          0,    0,    0,   274,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   276,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   274,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   276,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_nml_46_loop ),
};

/* nml 42: timeover_02, pl_stop_ck; nml 43: timeover_02 */
const Sint32 pl28_nml_42[] = {
	CG_FRAME(     4,          0,    0,    0,   575,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   576,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   577,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   578,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   579,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   570,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   569,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_nml_42_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   568,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_nml_42_loop ),
};

/* nml 36: pl28_appear_0 */
const Sint32 pl28_nml_36[] = {
	CG_FRAME(     6,          0,    0,    0,   224,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   225,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   227,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    0,   228,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   229,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    40,          0,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   231,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   232, 0xf001,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   233,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   234,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   235,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   236,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   238,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   238,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 82: pl28_appear_0 */
const Sint32 pl28_nml_82[] = {
	CG_FRAME(     6,          0,    0,    0,   224,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   225,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   227,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    0,   228,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   229,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   231, 0xf000,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   232,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   233,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   233,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   234,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   235,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   236,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   238,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   238,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 80: pl28_appear_0 */
const Sint32 pl28_nml_80[] = {
	CG_FRAME(    18,          0,    0,    0,   278,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   278,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   279,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   280, 0xf003,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   281,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   282,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   283,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   284,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   443,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 81: pl28_appear_0 */
const Sint32 pl28_nml_81[] = {
	CG_FRAME(     1,          0,    0,    0,   285,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   285, 0xf004,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   286,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   285,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   286,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   285,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   285,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    11,          0,    0,    0,   285,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   150,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   287,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   288,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    2,    0,   289,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    2,    0,   290,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    2,    0,   291,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    2,    0,   292,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    3,    0,   292,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   293,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   294,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   295,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   294,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   295,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   294,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   295,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   294,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   295,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   294,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   294,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   294,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   193,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   443,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 83: pl28_appear_5 */
const Sint32 pl28_nml_83[] = {
	CG_FRAME(     6,          0,    0,    0,   231,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    97,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_nml_00 ),
};

/* nml 58: pl_catch_try; nml 59: pl_catch_try */
const Sint32 pl28_nml_50[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    98,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_nml_00 ),
};

const Sint32 pl28_atck_00[] = {
	CG_FRAME(     2,          0,    0,    0,   306, 0x1120,  66,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   307,     -1,  66,    1,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   308,     -1,  66,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   306,     -1,  66,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   306,     -1,  66,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_atck_01[] = {
	CG_FRAME(     3,          0,    0,    0,   324, 0x1120,  29,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   325,     -1,  29,    2,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   326,     -1,  29,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   324,     -1,  29,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   324,     -1,  29,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_atck_06[] = {
	CG_FRAME(     2,          0,    0,    0,   316, 0x1123,  36,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   317,     -1,  36,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   318,     -1,  36,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   319,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   319,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_atck_07[] = {
	CG_FRAME(     3,          0,    0,    0,   320,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   321, 0x1123,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   333,     -1,  38,    4,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   334,     -1,  38,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   335,     -1,  37,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   320,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_atck_07_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   320,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_atck_07_loop ),
};

const Sint32 pl28_atck_02[] = {
	CG_FRAME(     2,          0,    0,    0,   453,     -1,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   454, 0x1221,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   455,     -1,  67,   95,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   456,     -1,  67,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   457,     -1,  67,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   458,     -1,  67,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   459,     -1,  67,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   460,     -1,  67,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   460,     -1,  67,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_atck_03[] = {
	CG_FRAME(     1,          0,    0,    0,   393,     -1,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   394, 0x1221,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   395,     -1,  68,   96,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   396,     -1,  68,   96,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   397,     -1,  67,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   398,     -1,  67,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   398,     -1,  67,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_atck_04[] = {
	CG_FRAME(     2,          0,    0,    0,   309,     -1,  30,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   310, 0x1322,  30,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   311,     -1,  31,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   312,     -1,  32,   23,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   313,     -1,  32,   23,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   314,     -1,  32,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   315,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   315,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 71: nml_14_set */
const Sint32 pl28_nml_71[] = {
	CG_FRAME(     2,          0,    0,    0,   309,     -1,  30,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   310, 0x1322,  30,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   311,     -1,  31,   99,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   312,     -1,  32,  101,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   313,     -1,  32,  101,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   314,     -1,  32,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   315,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   315,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_atck_05[] = {
	CG_FRAME(     4,          0,    0,    0,   327,     -1,  33,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   328,     -1,  33,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   329, 0x1322,  34,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   330,     -1,  58,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   331,     -1,  58,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   332,     -1,  35,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   473,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   473,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_atck_09[] = {
	CG_FRAME(     2,          0,    0,    0,   399,     -1,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   16,    0,   400,     -1,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    8,    0,   401, 0x1224,  67,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   402,     -1,  67,   94,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   403,     -1,  67,   94,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,   -8,    0,   404,     -1,  67,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,  -16,    0,   405,     -1,  67,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   406,     -1,  67,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   406,     -1,  67,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_atck_08[] = {
	CG_FRAME(     2,          0,    0,    0,   320,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   321, 0x1325,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   322,     -1,  37,   98,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   323,     -1,  37,   98,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   321,     -1,  37,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   320,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   320,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_atck_10[] = {
	CG_FRAME(     2,          0,    0,    0,   320,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   321, 0x1325,  37,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   322,     -1,  37,    7,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   323,     -1,  37,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   321,     -1,  37,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   320,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   320,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_atck_11[] = {
	CG_FRAME(     3,          0,    0,    0,   336,     -1,  40,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   337, 0x1325,  41,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   338,     -1,  42,    8,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   339,     -1,  42,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   340,     -1,  42,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   341,     -1,  41,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   341,     -1,  41,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_atck_12[] = {
	CG_FRAME(     3,          0,    0,    0,   342, 0x1120,  43,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   343,     -1,  43,    9,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   344,     -1,  43,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   342,     -1,  43,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   342,     -1,  43,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_atck_13[] = {
	CG_FRAME(     2,          0,    0,    0,   407,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   408, 0x1221,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   409,     -1,   2,   93,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   410,     -1,   2,   93,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   411,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   412,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   412,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_atck_14[] = {
	CG_FRAME(     3,          0,    0,    0,   345, 0x1322,  43,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   346,     -1,  44,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   347,     -1,  45,   24,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   348,     -1,  45,   24,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   349,     -1,  45,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   350,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   351,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   151,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   151,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_atck_15[] = {
	CG_FRAME(     3,          0,    0,    0,   352, 0x1123,  46,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   353,     -1,  46,   10,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   354,     -1,  46,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   355,     -1,  46,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   355,     -1,  46,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_atck_16[] = {
	CG_FRAME(     2,          0,    0,    0,   413,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   414, 0x1224,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   415,     -1,  71,   80,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   416,     -1,  71,   80,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   417,     -1,  71,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   418,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   419,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   419,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_atck_17[] = {
	CG_FRAME(     3,          3,    0,    0,   356,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   357, 0x1325,  47,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   358,     -1,  48,   12,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   359,     -1,  48,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   360,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   361,     -1,  48,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   362,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   363,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   364,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   364,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_atck_18[] = {
	CG_FRAME(     2,          0,    0,    0,   365, 0x1120,   3,    0,   0,    18,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   366,     -1,  49,   13,   4,    38,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   367,     -1,  49,   13,   0,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   368,     -1,  49,   13,   0,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   367,     -1,  49,   13,   0,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   368,     -1,  49,   13,   0,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   367,     -1,  49,   13,   0,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   375,     -1,  49,    0,   3,    37,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   128,     -1,   3,    0,   3,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_atck_18_loop[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   129,     -1,   3,    0,   3,     6,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_atck_24[] = {
	CG_FRAME(     2,          0,    0,    0,   365, 0x1120,   3,    0,   0,    18,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   366,     -1,  49,   17,   4,    38,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   367,     -1,  49,   17,   0,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   368,     -1,  49,   17,   0,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   367,     -1,  49,   17,   0,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   368,     -1,  49,   17,   0,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   367,     -1,  49,   17,   0,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   375,     -1,  49,    0,   3,    37,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   128,     -1,   3,    0,   3,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_atck_18_loop ),
};

const Sint32 pl28_atck_19[] = {
	CG_FRAME(     4,          0,    0,    0,   365, 0x1221,   3,    0,   0,    18,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   366,     -1,  49,   97,   4,    38,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   367,     -1,  49,   97,   0,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   368,     -1,  49,   97,   0,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   367,     -1,  49,   97,   0,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   375,     -1,  49,    0,   3,    37,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   128,     -1,   3,    0,   3,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_atck_18_loop ),
};

const Sint32 pl28_atck_20[] = {
	CG_FRAME(     2,          0,    0,    0,   370,     -1,   3,    0,   0,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   371,     -1,   3,    0,   0,    28,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   372, 0x1322,  49,    0,   0,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   373,     -1,  49,   15,   4,    40,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   374,     -1,  49,   15,   0,    39,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   375,     -1,  49,    0,   3,    37,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   128,     -1,   3,    0,   3,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_atck_18_loop ),
};

const Sint32 pl28_atck_26[] = {
	CG_FRAME(     2,          0,    0,    0,   370,     -1,   3,    0,   0,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   371,     -1,   3,    0,   0,    28,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   372, 0x1322,  49,    0,   0,    31,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   373,     -1,  49,   19,   4,    40,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   374,     -1,  49,   83,   0,    39,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   375,     -1,  49,    0,   3,    37,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   128,     -1,   3,    0,   3,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_atck_18_loop ),
};

const Sint32 pl28_atck_21[] = {
	CG_FRAME(     4,          0,    0,    0,   376, 0x1123,  50,    0,   0,    14,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   377,     -1,  50,   14,   4,    35,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   378,     -1,  50,   14,   0,    30,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   379,     -1,  50,   14,   0,    30,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   378,     -1,  50,   14,   0,    30,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   379,     -1,  50,   14,   0,    30,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   378,     -1,  50,   14,   0,    30,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   380,     -1,  50,    0,   3,    14,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   128,     -1,  50,    0,   3,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_atck_18_loop ),
};

const Sint32 pl28_atck_27[] = {
	CG_FRAME(     4,          0,    0,    0,   376, 0x1123,  50,    0,   0,    14,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   377,     -1,  50,   18,   4,    35,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   378,     -1,  50,   18,   0,    30,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   379,     -1,  50,   18,   0,    30,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   378,     -1,  50,   18,   0,    30,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   379,     -1,  50,   18,   0,    30,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   378,     -1,  50,   18,   0,    30,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   380,     -1,  50,    0,   3,    14,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   128,     -1,  50,    0,   3,    16,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_atck_18_loop ),
};

const Sint32 pl28_atck_22[] = {
	CG_FRAME(     3,          0,    0,    0,   420,     -1,   3,    0,   0,    42,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   421, 0x1224,   3,    0,   0,    42,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   422,     -1,  69,   79,   4,    21,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   423,     -1,  69,   79,   0,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   424,     -1,   3,    0,   3,    38,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   127,     -1,   3,    0,   3,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_atck_18_loop ),
};

const Sint32 pl28_atck_23[] = {
	CG_FRAME(     4,          0,    0,    0,   381,     -1,   3,    0,   0,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   382,     -1,   3,    0,   0,    36,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   383, 0x1325,   3,    0,   0,    36,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   384,     -1,  51,   16,   4,    22,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   385,     -1,  51,   16,   0,    26,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   386,     -1,  51,    0,   3,    33,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   127,     -1,   3,    0,   3,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_atck_18_loop ),
};

const Sint32 pl28_atck_29[] = {
	CG_FRAME(     4,          0,    0,    0,   381,     -1,   3,    0,   0,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   382,     -1,   3,    0,   0,    36,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   383, 0x1325,   3,    0,   0,    36,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   384,     -1,  51,   20,   4,    22,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   385,     -1,  51,   20,   0,    26,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   386,     -1,  51,    0,   3,    33,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   127,     -1,   3,    0,   3,    23,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_atck_18_loop ),
};

const Sint32 pl28_atck_30[] = {
	CG_FRAME(     3,          0,    0,    0,   387,     -1,  59,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   388, 0x1024,  59,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    1,   389, 0x300c,  59,   27,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   390,     -1,  59,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* atck 31: pl28_atck_k3 */
const Sint32 pl28_atck_31[] = {
	CG_FRAME(     4,          0,    0,    0,   391,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   392,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   443,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   443,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 54: catch_00 */
const Sint32 pl28_nml_54[] = {
	CG_FRAME(     1,          0,    0,    0,   181,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   182,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   182,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 55: catch_00 */
const Sint32 pl28_nml_55[] = {
	CG_FRAME(     2,          0,    0,    0,   181,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   182,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   182,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 56: catch_01; nml 57: catch_01 */
const Sint32 pl28_nml_56[] = {
	CG_FRAME(     3,          0,    0,    0,   183,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   184,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   392,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   443,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   443,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 39: pl_charge_set */
const Sint32 pl28_nml_39[] = {
	CG_FRAME(     4,          0,    0,    0,   464,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   465,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   186,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_nml_39_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   187,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   188,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   189,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   190,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   191,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   192,     -1,  28,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_nml_39_loop ),
};

/* nml 40: charge_end, nml_11_1 */
const Sint32 pl28_nml_40[] = {
	CG_FRAME(     4,          0,    0,    0,   193,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   443,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_nml_00 ),
};

/* own 85: pl28_catch0 */
const Sint32 pl28_own_85[] = {
	CG_FRAME(     4,          0,    0,    0,   185,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     1,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   453,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    1,    0,   454, 0x300c,   1,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     4,          0,    2,    0,   455, 0x302b,   1,    0,   3,     0,   0,     0,   0,        0,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   456,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     4,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    1,   457,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     5,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   458,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   459,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   460,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 86: pl28_catch0 */
const Sint32 pl28_own_86[] = {
	CG_FRAME(     4,          0,    0,    0,   503,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     7,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   504,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     7,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   505,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     7,      0,    0,     0 ),
	CG_FRAME(     8,          0,    8,    0,   506, 0x300d,   1,    0,   3,     0,   0,     0,   0,        0,    10,      0,    0,     0 ),
	CG_FRAME(     3,          0,    8,    0,   507,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    11,      0,    0,     0 ),
	CG_FRAME(     5,          0,    8,    0,   508, 0x1433,   1,    0,   3,     0,   0,     0,   0,        0,    12,      0,    0,     0 ),
	CG_FRAME(    15,          0,   16,    1,   509,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    13,      0,    0,     0 ),
	CG_FRAME(     4,          0,   24,    0,   196,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   196,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 95: pl28_catch4 */
const Sint32 pl28_own_95[] = {
	CG_FRAME(     6,          0,    0,    0,   510,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   511, 0x143a,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   146,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   147,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   148,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   512,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   513,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   514,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_own_95_loop[] = {
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   515,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_own_95_loop ),
};

/* own 88: pl28_catch5 */
const Sint32 pl28_own_88[] = {
	CG_FRAME(     2,          0,    0,    0,   516, 0x300a,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   517,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   518,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   519,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   519,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 87: pl28_jcatch0 */
const Sint32 pl28_own_87[] = {
	CG_FRAME(     4,          0,    0,    0,   520, 0x3008,   1,    0,   3,     0,   0,     0,   0,        0,    19,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   521,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    20,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   522,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    21,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   523,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     8,      0,    0,     0 ),
};

const Sint32 pl28_own_87_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   524,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     9,      0,    0,     0 ),
	CG_NEXT( pl28_own_87_loop ),
};

/* own 89: pl28_jcatch1 */
const Sint32 pl28_own_89[] = {
	CG_FRAME(     8,          0,    0,    1,   525,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   525,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     6,      0,    0,     0 ),
};

/* own 90: pl28_jcatch2 */
const Sint32 pl28_own_90[] = {
	CG_FRAME(     4,          0,    0,    0,   526,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   527,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   528,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_own_97[] = {
	CG_FRAME(     4,          0,    0,    0,   529,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   530,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   531,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   532,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   533,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   534,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   535,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   536,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   537,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   538,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 91: pl28_jcatch3 */
const Sint32 pl28_own_91[] = {
	CG_FRAME(     2,          0,    0,    0,   519,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   519,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 45: pl28_chouhatsu0 */
const Sint32 pl28_own_45[] = {
	CG_FRAME(     4,          0,    0,    0,   214, 0x3011,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   215,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   216,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   217,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   215,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   216,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   217,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   215,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   216,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   218,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   220,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   221,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   222,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   219,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   220,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   221,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   222,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   219,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   220,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   221,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   222,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   219,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   220,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   223,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_own_99[] = {
	CG_FRAME(     3,          0,    0,    0,   425, 0x3019,  52,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   426,     -1,  52,    0,   1,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,   426,     -1,  52,    0,   1,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     2,          0,    0,    0,   426,     -1,  52,    0,   1,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     3,          0,    0,    0,   427,     -1,  52,    0,   1,     0,   0,     0,   0,        0,     0,      0,    6,     0 ),
	CG_FRAME(     2,          0,    0,    0,   428,     -1,  53,    0,   1,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
	CG_FRAME(    28,          0,    0,    1,   429, 0x3028,  53,    0,   1,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
	CG_FRAME(     6,          0,    0,    0,   430,     -1,  53,    0,   1,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
	CG_FRAME(     6,          0,    0,    0,   431,     -1,  53,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   432,     -1,  53,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   432,     -1,  53,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 9: pl28_sp1_0 (9 + atck_level) */
const Sint32 pl28_own_09[] = {
	CG_FRAME(     2,          0,    0,    0,   425, 0x3019,  52,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   426,     -1,  52,    0,   1,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,   426,     -1,  52,    0,   1,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     2,          0,    0,    0,   426,     -1,  52,    0,   1,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,   427,     -1,  52,    0,   1,     0,   0,     0,   0,        0,     0,      0,    6,     0 ),
	CG_FRAME(     2,          0,    0,    0,   428,     -1,  53,    0,   1,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
	CG_FRAME(    13,          0,    0,    1,   429, 0x3028,  53,    0,   1,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
	CG_FRAME(     9,          0,    0,    0,   430,     -1,  53,    0,   1,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
	CG_FRAME(     8,          0,    0,    0,   431,     -1,  53,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   432,     -1,  53,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   432,     -1,  53,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_own_10[] = {
	CG_FRAME(     2,          0,    0,    0,   425, 0x3019,  52,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   426,     -1,  52,    0,   1,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,   426,     -1,  52,    0,   1,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     2,          0,    0,    0,   426,     -1,  52,    0,   1,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,   427,     -1,  52,    0,   1,     0,   0,     0,   0,        0,     0,      0,    6,     0 ),
	CG_FRAME(     2,          0,    0,    0,   428,     -1,  53,    0,   1,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
	CG_FRAME(    15,          0,    0,    1,   429, 0x3028,  53,    0,   1,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
	CG_FRAME(     9,          0,    0,    0,   430,     -1,  53,    0,   1,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
	CG_FRAME(     8,          0,    0,    0,   431,     -1,  53,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   432,     -1,  53,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   432,     -1,  53,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_own_11[] = {
	CG_FRAME(     2,          0,    0,    0,   425, 0x3019,  52,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   426,     -1,  52,    0,   1,     0,   0,     0,   0,        0,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,   426,     -1,  52,    0,   1,     0,   0,     0,   0,        0,     0,      0,    4,     0 ),
	CG_FRAME(     2,          0,    0,    0,   426,     -1,  52,    0,   1,     0,   0,     0,   0,        0,     0,      0,    5,     0 ),
	CG_FRAME(     3,          0,    0,    0,   427,     -1,  52,    0,   1,     0,   0,     0,   0,        0,     0,      0,    6,     0 ),
	CG_FRAME(     2,          0,    0,    0,   428,     -1,  53,    0,   1,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
	CG_FRAME(    17,          0,    0,    1,   429, 0x3028,  53,    0,   1,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
	CG_FRAME(     9,          0,    0,    0,   430,     -1,  53,    0,   1,     0,   0,     0,   0,        0,     0,      0,    7,     0 ),
	CG_FRAME(     8,          0,    0,    0,   431,     -1,  53,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   432,     -1,  53,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   432,     -1,  53,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_own_00[] = {
	CG_FRAME(    10,  FRAME_END,    0,    0,   121,     -1,   3,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 3: pl28_sp0_1 (3 + atck_level) */
const Sint32 pl28_own_03[] = {
	CG_FRAME(     1,          0,    0,    0,   370, 0x3018,  60,    0,   1,     0,   0,     0,   0,        0,     0,      0,   10,     0 ),
	CG_FRAME(     1,          0,    0,    0,   370,     -1,  60,    0,   1,     0,   0,     0,   0,        0,     0,      0,   11,     0 ),
	CG_FRAME(     1,          0,    0,    0,   370,     -1,  60,    0,   1,     0,   0,     0,   0,        0,     0,      0,   12,     0 ),
	CG_FRAME(     3,          0,    0,    0,   371,     -1,  60,    0,   1,     0,   0,     0,   0,        0,     0,      0,   13,     0 ),
	CG_FRAME(     3,          0,    0,    0,   444,     -1,  60,    0,   1,     0,   0,     0,   0,        0,     0,      0,   14,     0 ),
	CG_FRAME(     2,          0,    0,    1,   445, 0x3028,  60,    0,   1,     0,   0,     0,   0,        0,     0,      0,   15,     0 ),
	CG_FRAME(     2,          0,    0,    0,   446,     -1,  60,    0,   1,     0,   0,     0,   0,        0,     0,      0,   16,     0 ),
	CG_FRAME(     2,          0,    0,    0,   446,     -1,  60,    0,   1,     0,   0,     0,   0,        0,     0,      0,   17,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   446,     -1,  60,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_own_106[] = {
	CG_FRAME(     1,          0,    0,    0,   370, 0x3018,  60,    0,   0,     0,   0,     0,   0,        0,     0,      0,   10,     0 ),
	CG_FRAME(     1,          0,    0,    0,   370,     -1,  60,    0,   0,     0,   0,     0,   0,        0,     0,      0,   11,     0 ),
	CG_FRAME(     1,          0,    0,    0,   370,     -1,  60,    0,   0,     0,   0,     0,   0,        0,     0,      0,   12,     0 ),
	CG_FRAME(     3,          0,    0,    0,   371,     -1,  60,    0,   0,     0,   0,     0,   0,        0,     0,      0,   13,     0 ),
	CG_FRAME(     3,          0,    0,    0,   444, 0x3028,  60,    0,   0,     0,   0,     0,   0,        0,     0,      0,   14,     0 ),
	CG_FRAME(     2,          0,    0,    0,   445,     -1,  60,   47,   4,     0,   0,     0,   0,        0,     0,      0,   15,     0 ),
	CG_FRAME(     2,          0,    0,    0,   446,     -1,  60,    0,   3,     0,   0,     0,   0,        0,     0,      0,   16,     0 ),
	CG_FRAME(     2,          0,    0,    0,   446,     -1,  60,    0,   3,     0,   0,     0,   0,        0,     0,      0,   17,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   446,     -1,  60,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_own_107[] = {
	CG_FRAME(     1,          0,    0,    0,   370, 0x3018,  60,    0,   0,     0,   0,     0,   0,        0,     0,      0,   10,     0 ),
	CG_FRAME(     1,          0,    0,    0,   370,     -1,  60,    0,   0,     0,   0,     0,   0,        0,     0,      0,   11,     0 ),
	CG_FRAME(     1,          0,    0,    0,   370,     -1,  60,    0,   0,     0,   0,     0,   0,        0,     0,      0,   12,     0 ),
	CG_FRAME(     3,          0,    0,    0,   371,     -1,  60,    0,   0,     0,   0,     0,   0,        0,     0,      0,   13,     0 ),
	CG_FRAME(     3,          0,    0,    0,   444, 0x3028,  60,    0,   0,     0,   0,     0,   0,        0,     0,      0,   14,     0 ),
	CG_FRAME(     2,          0,    0,    0,   445,     -1,  60,   48,   4,     0,   0,     0,   0,        0,     0,      0,   15,     0 ),
	CG_FRAME(     2,          0,    0,    0,   446,     -1,  60,   48,   4,     0,   0,     0,   0,        0,     0,      0,   16,     0 ),
	CG_FRAME(     2,          0,    0,    0,   446,     -1,  60,   48,   4,     0,   0,     0,   0,        0,     0,      0,   17,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   446,     -1,  60,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 6: pl28_sp0_2 (6 + atck_level) */
const Sint32 pl28_own_06[] = {
	CG_FRAME(     4,          0,    0,    0,   126,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   128,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   129,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   443,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   443,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 33: pl28_sp4_0 (33 + atck_level) */
const Sint32 pl28_own_33[] = {
	CG_FRAME(     2,          0,    0,    0,   491, 0x301c,  55,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   486,     -1,  55,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   487,     -1,  55,   28,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    1,    1,   488, 0x143c,  55,   29,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   488,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_own_34[] = {
	CG_FRAME(     2,          0,    0,    0,   491, 0x301c,  70,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    2,   486,     -1,  70,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   487,     -1,  70,   64,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    1,    1,   488, 0x143c,  55,   65,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   488,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_own_35[] = {
	CG_FRAME(     2,          0,    0,    0,   491, 0x301c,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   486,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    3,   487,     -1,   1,   30,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    1,    1,   488, 0x143c,  55,   31,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   488,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 92: pl28_ex0 */
const Sint32 pl28_own_92[] = {
	CG_FRAME(     2,          0,    0,    0,   491, 0x301c,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   486, 0x143a,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   487,     -1,  62,   91,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    1,    1,   488, 0x143c,  55,   92,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	0x01004004,
	0xffff01e8,
	0x00030037,
};

const Sint32 pl28_own_92_loop[] = {
	0x00000000,
	0x00000000,
};

/* own 36: pl28_sp4_1 (36 + atck_level); own 93: pl28_ex1 */
const Sint32 pl28_own_36[] = {
	CG_FRAME(     4,          0,    0,    1,   489,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   490,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_own_37[] = {
	CG_FRAME(     6,          0,    0,    1,   489,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   490,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_own_38[] = {
	CG_FRAME(     8,          0,    0,    1,   489,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   490,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 94: pl28_ex2 */
const Sint32 pl28_own_94[] = {
	CG_FRAME(     4,          0,    0,    1,   491, 0x1440,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   491,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 39: pl28_sp4_2 (39 + atck_level) */
const Sint32 pl28_own_39[] = {
	CG_FRAME(     8,          0,    0,    1,   491, 0x1440,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   491,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_own_40[] = {
	CG_FRAME(     7,          0,    0,    2,   491, 0x1440,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    2,   491,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_unused_00[] = {	/* nothing reaches it */
	CG_FRAME(     6,          0,    0,    2,   491, 0x1440,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    2,   491,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_own_101[] = {
	CG_FRAME(     2,          0,    0,    0,   492, 0x301d,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   493,     -1,   1,   32,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    1,   494, 0x143c,  55,   33,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   494,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 42: pl28_sp5_0 */
const Sint32 pl28_own_42[] = {
	CG_FRAME(     2,          0,    0,    0,   492, 0x301d,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   493,     -1,   1,   34,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    1,   494, 0x143c,  55,   35,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   494,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 43: pl28_sp5_1 */
const Sint32 pl28_own_43[] = {
	CG_FRAME(     4,          0,    0,    1,   495,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   496,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   497,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 44: pl28_sp5_2 */
const Sint32 pl28_own_44[] = {
	CG_FRAME(     4,          0,    0,    0,   498, 0x1440,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   491,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   491,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_own_104[] = {
	CG_FRAME(     4,          0,    0,    0,   499,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   500,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   501, 0x3021,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    1,   502,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    1,   502,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    1,   502,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 12: pl28_sp2_0 (12 + atck_level) */
const Sint32 pl28_own_12[] = {
	CG_FRAME(     4,          0,    0,    0,   433,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   434,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   435,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   436, 0x301b,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   437, 0x302a,  61,    0,   1,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   438,     -1,  61,    0,   1,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   439,     -1,  61,    0,   1,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   440,     -1,  61,    0,   1,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,  FRAME_END,    0,    0,   441,     -1,  61,    0,   1,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_own_13[] = {
	CG_FRAME(     5,          0,    0,    0,   433,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   434,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   435,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   436, 0x301b,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   437, 0x302a,  61,    0,   1,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   438,     -1,  61,    0,   1,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   439,     -1,  61,    0,   1,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   440,     -1,  61,    0,   1,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,  FRAME_END,    0,    0,   441,     -1,  61,    0,   1,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_own_14[] = {
	CG_FRAME(     6,          0,    0,    0,   433,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   434,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   435,     -1,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   436, 0x301b,   1,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   437, 0x302a,  61,    0,   1,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   438,     -1,  61,    0,   1,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   439,     -1,  61,    0,   1,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   440,     -1,  61,    0,   1,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,  FRAME_END,    0,    0,   441,     -1,  61,    0,   1,     0,   1,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 15: pl28_sp2_2 (15 + atck_level) */
const Sint32 pl28_own_15[] = {
	CG_FRAME(     6,          0,    0,    0,   441,     -1,  61,    0,   1,     0, 255,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   442,     -1,   1,    0,   1,     0, 255,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   443,     -1,   1,    0,   1,     0, 255,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   443,     -1,   1,    0,   1,     0, 255,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 46: pl28_sp7_0 (46 + atck_level) */
const Sint32 pl28_own_46[] = {
	CG_FRAME(     4,          0,    0,    0,   464, 0x3020,   9,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    40,          0,    1,    0,   464,     -1,   9,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   465,     -1,   9,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   433,     -1,   9,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   434,     -1,   9,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   434,     -1,   9,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   466,     -1,  56,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   467, 0x302d,  57,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_own_46_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   468,     -1,  57,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   469,     -1,  57,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   470,     -1,  57,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_own_46_loop ),
};

const Sint32 pl28_own_47[] = {
	CG_FRAME(     4,          0,    0,    0,   464, 0x3020,   9,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    40,          0,    1,    0,   464,     -1,   9,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   465,     -1,   9,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   433,     -1,   9,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   434,     -1,   9,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   434,     -1,   9,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   466,     -1,  56,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   467, 0x302d,  57,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_own_47_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   468,     -1,  57,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   469,     -1,  57,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   470,     -1,  57,    0,   1,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_own_47_loop ),
};

/* own 49: pl28_sp7_4 */
const Sint32 pl28_own_49[] = {
	CG_FRAME(     5,          0,    0,    0,   471,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   472,     -1,  57,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   473,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 18: pl28_sp3_0 (18 + atck_level) */
const Sint32 pl28_own_18[] = {
	CG_FRAME(     3,          0,    0,    1,   443, 0x3029,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   173, 0x301a,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_own_18_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   447,     -1,  54,   21,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   448,     -1,  54,   21,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_own_18_loop ),
};

const Sint32 pl28_own_19[] = {
	CG_FRAME(     4,          0,    0,    1,   443, 0x3029,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   173, 0x301a,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_own_19_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   447,     -1,  54,   84,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   448,     -1,  54,   84,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_own_19_loop ),
};

const Sint32 pl28_own_20[] = {
	CG_FRAME(     5,          0,    0,    1,   443, 0x3029,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    1,   173, 0x301a,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_own_20_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   447,     -1,  54,   22,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   448,     -1,  54,   22,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_own_20_loop ),
};

/* own 21: pl28_sp3_1 (21 + atck_level) */
const Sint32 pl28_own_21[] = {
	CG_FRAME(     6,          0,    0,    0,   449,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    22,      0,    0,     0 ),
};

const Sint32 pl28_own_21_loop[] = {
	CG_FRAME(     3,          0,    0,    1,   450,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    23,      0,    0,     0 ),
	CG_FRAME(     5,          0,    1,    0,   451, 0x302b,   1,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   452,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    24,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    1,    0,   451, 0x302b,   1,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_NEXT( pl28_own_21_loop ),
};

/* own 24: pl28_sp3_3 (24 + atck_level) */
const Sint32 pl28_own_24[] = {
	CG_FRAME(     3,          0,    0,    0,   450,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    23,      0,    0,     0 ),
	CG_FRAME(     5,          0,    1,    0,   451, 0x302b,   1,    0,   3,     0,   0,     0,   0,        0,     2,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   453,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    14,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   454, 0x300c,   1,    0,   3,     0,   0,     0,   0,        0,    15,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   455, 0x302c,   1,    0,   3,     0,   0,     0,   0,        0,    16,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   456,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    17,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   457,     -1,   1,    0,   3,     0,   0,     0,   0,        0,    18,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   458,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   459,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   460,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 30: pl28_sp3_1 (30 + atck_level) */
const Sint32 pl28_own_30[] = {
	CG_FRAME(    13,          0,    0,    0,   461, 0x1440,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   462,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   463,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   443,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   443,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 27: pl28_sp3_1 (27 + atck_level) */
const Sint32 pl28_own_27[] = {
	CG_FRAME(    14,          0,    0,    0,   461, 0x1440,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   462,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   463,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   443,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   443,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 96: pl28_sp3_2 */
const Sint32 pl28_own_96[] = {
	CG_FRAME(     4,          0,    0,    0,   150,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   150,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 59: pl28_sp9_0 (59 + atck_level) */
const Sint32 pl28_own_59[] = {
	CG_FRAME(     4,          0,    0,    0,   464, 0x300f,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   465,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   186,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   187,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   188,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   189,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   190,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   191,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   192,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   193,     -1,   9,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   173,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 62: pl28_sp9_2 (62 + atck_level) */
const Sint32 pl28_own_62[] = {
	CG_FRAME(     5,          0,    0,    1,   173,     -1,  14,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_own_62_loop[] = {
	CG_FRAME(     7,          0,    0,    0,   171,     -1,  14,   38,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   172,     -1,  14,   38,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   173, 0x1436,  14,   38,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   174,     -1,  14,   38,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   175,     -1,  14,   38,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   176, 0x1437,  14,   38,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_own_62_loop ),
};

/* own 68: pl28_sp9_3 (68 + atck_level) */
const Sint32 pl28_own_68[] = {
	CG_FRAME(     4,          0,    0,    0,   474, 0x301f,   1,   40,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   475,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   476,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_own_68_loop[] = {
	CG_FRAME(     4,          0,    1,    0,   477,     -1,   1,   41,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   478,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    2,    0,   479,     -1,   1,   42,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   480,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_own_68_loop ),
};

/* own 75: pl28_sp9_4 (75 + atck_level) */
const Sint32 pl28_own_75[] = {
	CG_FRAME(     4,          0,    0,    1,   481,     -1,   1,   43,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   482,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   483,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   484,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   485,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   147,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   148,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_own_76[] = {
	CG_FRAME(     4,          0,    0,    1,   481,     -1,   1,   78,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   482,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   483,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   484,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   485,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   147,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   148,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 78: pl28_sp9_5 (78 + atck_level) */
const Sint32 pl28_own_78[] = {
	CG_FRAME(     4,          0,    0,    0,   149, 0x1440,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   443,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 74: pl28_sp9_4 */
const Sint32 pl28_own_74[] = {
	CG_FRAME(     4,          0,    0,    0,   477,     -1,   1,   82,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   478,     -1,   1,    0,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   479,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   481,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   482,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   483,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   484,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   485,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   147,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_own_98[] = {
	CG_FRAME(     2,          0,    0,    0,   370,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   371, 0x3009,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   444,     -1,   1,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   445,     -1,   1,   44,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   446,     -1,   1,   44,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   446,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 84: pl28_sp9_9 */
const Sint32 pl28_own_84[] = {
	CG_FRAME(     4,          0,    0,    0,   126,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   128,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   129,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 65: pl28_sp9_3 (65 + atck_level) */
const Sint32 pl28_own_65[] = {
	CG_FRAME(     4,          0,    0,    0,   474,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   475,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   32,    0,   481,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   482,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   483,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   484,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   485,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   147,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   148,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 81: pl28_sp9_6 (81 + atck_level) */
const Sint32 pl28_own_81[] = {
	CG_FRAME(     4,          0,    0,    0,   149, 0x1440,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   443,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 71: pl28_sp9_3 (71 + atck_level) */
const Sint32 pl28_own_71[] = {
	CG_FRAME(     6,          0,    0,    0,   317, 0x1440,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   318,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   319,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   319,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 50: pl28_sp8_0 (50 + atck_level) */
const Sint32 pl28_own_50[] = {
	CG_FRAME(     4,          0,    0,    0,   499, 0x3021,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   500,     -1,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   501,     -1,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    42,          0,    0,    1,   502,     -1,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   491, 0x3022,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   486, 0x143a,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   487,     -1,   1,   49,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   488, 0x1022,  55,   50,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   489,     -1,  55,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   490,     -1,  55,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   491,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   492, 0x143a,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   493,     -1,   1,   51,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   494, 0x1022,  55,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   495,     -1,  55,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   496,     -1,  55,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   497,     -1,  55,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   498,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   491,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   492, 0x143a,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   493,     -1,   1,   52,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   494,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   495,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* own 53: pl28_sp8_4 (53 + atck_level) */
const Sint32 pl28_own_53[] = {
	CG_FRAME(     4,          0,    0,    0,   496,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_own_53_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   497,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_own_53_loop ),
};

/* own 56: pl28_sp8_5 (56 + atck_level) */
const Sint32 pl28_own_56[] = {
	CG_FRAME(     4,          0,    0,    0,   498, 0x1440,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   491,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_own_51[] = {
	CG_FRAME(     4,          0,    0,    0,   499, 0x3021,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   500,     -1,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   501,     -1,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    42,          0,    0,    1,   502,     -1,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   491, 0x3022,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   486, 0x143a,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   487,     -1,   1,   53,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   488, 0x1022,  55,   54,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   489,     -1,  55,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   490,     -1,  55,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   491,     -1,   1,    0,   2,     0,   0,     0,   1,      136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   492, 0x143a,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   493,     -1,   1,   55,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   494, 0x1022,  55,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   495,     -1,  55,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   496,     -1,  55,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   497,     -1,  55,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   498,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   491,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   492, 0x143a,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   493,     -1,   1,   56,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   494, 0x1022,  55,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   495,     -1,  55,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   496,     -1,  55,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   497,     -1,  55,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   498,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   491,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   492, 0x143a,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   493,     -1,   1,   57,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   494,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   495,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_own_54[] = {
	CG_FRAME(     4,          0,    0,    0,   496,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_own_54_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   497,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_own_54_loop ),
};

const Sint32 pl28_own_57[] = {
	CG_FRAME(     4,          0,    0,    0,   498, 0x1440,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   491,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_own_52[] = {
	CG_FRAME(     4,          0,    0,    0,   499, 0x3021,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   500,     -1,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   501,     -1,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    42,          0,    0,    1,   502,     -1,   9,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   491, 0x3022,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   486, 0x143a,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   487,     -1,   1,   58,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   488, 0x1022,  55,   59,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   489,     -1,  55,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   490,     -1,  55,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   491,     -1,   1,    0,   2,     0,   0,     0,   1,      136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   492, 0x143a,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   493,     -1,   1,   60,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   494, 0x1022,  55,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   495,     -1,  55,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   496,     -1,  55,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   497,     -1,  55,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   498,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   491,     -1,   1,    0,   2,     0,   0,     0,   1,      136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   492, 0x143a,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   493,     -1,   1,   61,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   494, 0x1022,  55,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   495,     -1,  55,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   496,     -1,  55,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   497,     -1,  55,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   498,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   491,     -1,   1,    0,   2,     0,   0,     0,   1,      136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   492, 0x3022,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   492, 0x143a,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   493,     -1,   1,   62,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   494, 0x1022,  55,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   495,     -1,  55,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   496,     -1,  55,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   497,     -1,  55,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   498,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   491,     -1,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   492, 0x143a,   1,    0,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   493,     -1,   1,   63,   2,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   494,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   495,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_own_55[] = {
	CG_FRAME(     4,          0,    0,    0,   496,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_own_55_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   497,     -1,  55,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_own_55_loop ),
};

const Sint32 pl28_own_58[] = {
	CG_FRAME(     4,          0,    0,    0,   498, 0x1440,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   491,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* nml 72: nml_14_set */
const Sint32 pl28_nml_72[] = {
	CG_FRAME(     3,          0,    0,    0,   336,     -1,  40,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   337, 0x1325,  41,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   338,     -1,  42,  100,   4,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   339,     -1,  42,  100,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   340,     -1,  42,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   341,     -1,  41,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   341,     -1,  41,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,   539,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   540,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   541,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   542,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,   543,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   544,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   545,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,   546,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,   547,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,   571,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,   574,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,   573,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,   572,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   13,   556,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   14,   557,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   15,   558,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,   559,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   17,   560,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   18,   561,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   19,   562,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   20,   563,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   21,   564,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   22,   565,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   23,   566,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   24,   553,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   25,   554,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   26,   555,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,   552,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,   552,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,   552,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_dm_00 ),
};

const Sint32 pl28_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,   539,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   540,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl28_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   539,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_dm_01_loop ),
};

const Sint32 pl28_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,   540,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   541,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   540,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl28_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   539,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_dm_02_loop ),
};

/* dm 3: dm_set_49, dm_set_39 */
const Sint32 pl28_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,   541,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   542,     -1,  19,    0,   3,     0,   0,     0,   0,        0,     0,      3,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   541,     -1,  18,    0,   3,     0,   0,     0,   0,        0,     0,      2,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   540,     -1,  17,    0,   3,     0,   0,     0,   0,        0,     0,      1,    0,     0 ),
};

const Sint32 pl28_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   539,     -1,  16,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_dm_03_loop ),
};

const Sint32 pl28_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,   543,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   544,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl28_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   543,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl28_dm_04_loop ),
};

const Sint32 pl28_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,   544,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   545,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   544,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl28_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   543,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl28_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_set_39 */
const Sint32 pl28_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,   545,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   546,     -1,  23,    0,   3,     0,   0,     0,   0,        0,     0,      7,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   545,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   544,     -1,  21,    0,   3,     0,   0,     0,   0,        0,     0,      5,    0,     0 ),
};

const Sint32 pl28_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   543,     -1,  20,    0,   3,     0,   0,     0,   0,        0,     0,      4,    0,     0 ),
	CG_NEXT( pl28_dm_06_loop ),
};

const Sint32 pl28_dm_07[] = {
	CG_FRAME(     2,          0,    0,    0,   548,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   549,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl28_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   548,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl28_dm_07_loop ),
};

const Sint32 pl28_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,   549,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   550,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   549,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl28_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   548,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl28_dm_08_loop ),
};

const Sint32 pl28_dm_09[] = {
	CG_FRAME(     2,          0,    0,    0,   550,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   551,     -1,  27,    0,   3,     0,   0,     0,   0,        0,     0,     11,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   550,     -1,  26,    0,   3,     0,   0,     0,   0,        0,     0,     10,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   549,     -1,  25,    0,   3,     0,   0,     0,   0,        0,     0,      9,    0,     0 ),
};

const Sint32 pl28_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   548,     -1,  24,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl28_dm_09_loop ),
};

const Sint32 pl28_dm_34[] = {
	CG_FRAME(     8,          0,    0,    0,   545,     -1,  22,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
};

const Sint32 pl28_dm_19[] = {
	CG_FRAME(    16,          0,    0,    0,   557,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
};

const Sint32 pl28_dm_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   558,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
	CG_NEXT( pl28_dm_19_loop ),
};

/* dm 20: dm_down_1 */
const Sint32 pl28_dm_20[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   561,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      8,    0,     0 ),
	CG_NEXT( pl28_dm_20 ),
};

/* dm 21: dm_down_2 */
const Sint32 pl28_dm_21[] = {
	CG_FRAME(     4,          0,    0,    0,   562,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,     12,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   563,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,     12,    0,     0 ),
};

/* dm 22: dm_down_3 */
const Sint32 pl28_dm_22[] = {
	CG_FRAME(     3,          0,    0,    0,   564,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   565,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
};

/* dm 27: pl_catch_last_set, dm_crumple_1, dm_ko_down */
const Sint32 pl28_dm_27[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   566,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,     12,    0,     0 ),
	CG_NEXT( pl28_dm_27 ),
};

const Sint32 pl28_dm_32[] = {
	CG_FRAME(     8,          0,    0,    0,   547,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_dm_32_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   547,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_dm_32_loop ),
};

const Sint32 pl28_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,   545,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   571,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   574,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   573,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   572,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   571,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   574,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   573,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   572,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   558,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
};

const Sint32 pl28_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   559,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
	CG_NEXT( pl28_dm_33_loop ),
};

/* nml 52: escape_set; nml 53: escape_set */
const Sint32 pl28_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,   164,     -1,   1,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   208,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   209,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   208,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   207,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   206,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,   166,     -1,   2,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   212,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 35: dm_air_guard_4 */
const Sint32 pl28_dm_35[] = {
	CG_FRAME(    18,          0,    0,    0,   213,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   212,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   211,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   210,     -1,   2,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

/* dm 45: dm_air_guard_0 */
const Sint32 pl28_dm_45[] = {
	CG_FRAME(     2,          0,    0,    0,   301,     -1,   3,    0,   5,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   584,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   585,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_dm_23[] = {
	CG_FRAME(     8,          0,    0,    0,   553,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   554,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_dm_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   555,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_dm_23_loop ),
};

const Sint32 pl28_dm_46[] = {
	CG_FRAME(     6,          0,    0,    0,   552,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   563,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   564,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   565,     -1,   8,    0,   3,     0,   0,    -1,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_dm_27 ),
};

/* dm 36: dm_set_43 */
const Sint32 pl28_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,   556,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     13,    0,     0 ),
};

/* dm 37: dm_set_44 */
const Sint32 pl28_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,   557,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     14,    0,     0 ),
};

/* dm 39: dm_set_45 */
const Sint32 pl28_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,   558,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     15,    0,     0 ),
};

/* dm 41: dm_set_46 */
const Sint32 pl28_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,   559,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     16,    0,     0 ),
};

/* dm 42: dm_set_47 */
const Sint32 pl28_dm_42[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   560,     -1,   4,    0,   3,     0,   0,     0,   0,        0,     0,     17,    0,     0 ),
	CG_NEXT( pl28_dm_42 ),
};

const Sint32 pl28_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,   557,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   558,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   567,     -1,   7,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   143,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   144,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   145,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   146,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   147,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   148,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_dm_24_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   149,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_dm_24_loop ),
};

/* dm 26: dm_down_5 */
const Sint32 pl28_dm_26[] = {
	CG_FRAME(    16,          0,    0,    0,   568,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   569,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   570,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    14, FRAME_LOOP,    0,    0,   569,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_dm_26 ),
};

/* dm 25: dm_down_4, dm_slide_2, dm_crumple_1 */
const Sint32 pl28_dm_25[] = {
	CG_FRAME(     5,          0,    0,    0,   160,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   161,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   162,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   104,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   153,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_dm_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   153,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_dm_25_loop ),
};

/* dm 47: dm_set_33 */
const Sint32 pl28_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,   539,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   575,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   576,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   577,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   578,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   579,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   580, 0x1440,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   581,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   582,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   583,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   564, 0x1433,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   565,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   566,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   160,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   161,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   162,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   104,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   153,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_dm_47_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   153,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_dm_47_loop ),
};

/* dm 48: dm_stand_1 */
const Sint32 pl28_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,   539,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   575,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   576,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   577,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   578,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   579,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   580, 0x1440,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   581,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   582,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   583,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   564, 0x1433,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   565,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_dm_48_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   566,     -1,   6,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_dm_48_loop ),
};

const Sint32 pl28_shot_tbl[] = {
	( Sint32 )pl28_shot_00,
	( Sint32 )pl28_shot_00,
	( Sint32 )pl28_shot_00,
	( Sint32 )pl28_shot_03,
	( Sint32 )pl28_shot_04,
	( Sint32 )pl28_shot_05,
	( Sint32 )pl28_shot_06,
	( Sint32 )pl28_shot_07,
	( Sint32 )pl28_shot_08,
	( Sint32 )pl28_shot_09,
	( Sint32 )pl28_shot_10,
	( Sint32 )pl28_shot_11,
	( Sint32 )pl28_shot_12,
	( Sint32 )pl28_shot_13,
	( Sint32 )pl28_shot_14,
	( Sint32 )pl28_shot_15,
	( Sint32 )pl28_shot_16,
	( Sint32 )pl28_shot_17,
	( Sint32 )pl28_shot_18,
	( Sint32 )0,
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   1,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_shot_15[] = {
	CG_FRAME(     1,          0,    0,    0,    10,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    11,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    12,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    13,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    14,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    15,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    16,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    17,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    18,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    19,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    20,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    21,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    22,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    23,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    24,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    25,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_shot_00[] = {
	CG_FRAME(     1,          0,    0,    0,     0,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     1,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     2,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     3,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     4,     -1,   1,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_shot_00_loop[] = {
	CG_FRAME(     1,          0,    0,    0,     5,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     6,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     7,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     8,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     9,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     0,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     1,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     2,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     3,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,     4,     -1,   1,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_shot_00_loop ),
};

const Sint32 pl28_shot_09[] = {
	CG_FRAME(     2,          0,    0,    0,    85,     -1,   2,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    86,     -1,   2,   10,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    87,     -1,   2,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    88,     -1,   2,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    89,     -1,   2,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    90,     -1,   2,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    91,     -1,   2,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    92,     -1,   2,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    93,     -1,   2,   11,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    94,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    95,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    96,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_shot_10[] = {
	CG_FRAME(     2,          0,    0,    0,    85,     -1,   2,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    86,     -1,   2,   12,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    87,     -1,   2,   13,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    88,     -1,   2,   13,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    89,     -1,   2,   13,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    90,     -1,   2,   13,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    91,     -1,   2,   13,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    92,     -1,   2,   13,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    93,     -1,   2,   13,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    94,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    95,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    96,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_shot_11[] = {
	CG_FRAME(     2,          0,    0,    0,    85,     -1,   2,   14,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    86,     -1,   2,   14,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    87,     -1,   2,   15,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    88,     -1,   2,   15,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    89,     -1,   2,   15,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    90,     -1,   2,   15,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    91,     -1,   2,   15,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    92,     -1,   2,   15,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    93,     -1,   2,   15,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    94,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    95,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    96,     -1,   2,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_shot_17[] = {
	CG_FRAME(     8,          0,    0,    0,    -1,     -1,   2,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   2,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_shot_18[] = {
	CG_FRAME(     8,          0,    0,    0,    -1,     -1,   2,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   2,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_shot_03[] = {
	CG_FRAME(     2,          0,    0,    0,    56,     -1,   3,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    57,     -1,   3,    1,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_shot_03_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    58,     -1,   3,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    59,     -1,   3,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    60,     -1,   3,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    61,     -1,   3,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    62,     -1,   3,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    56,     -1,   3,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    57,     -1,   3,    2,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_shot_03_loop ),
};

const Sint32 pl28_shot_04[] = {
	CG_FRAME(     2,          0,    0,    0,    56,     -1,   3,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    57,     -1,   3,    3,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_shot_04_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    58,     -1,   3,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    59,     -1,   3,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    60,     -1,   3,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    61,     -1,   3,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    62,     -1,   3,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    56,     -1,   3,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    57,     -1,   3,    4,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_shot_04_loop ),
};

const Sint32 pl28_shot_05[] = {
	CG_FRAME(     2,          0,    0,    0,    56,     -1,   3,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    57,     -1,   3,    5,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_shot_05_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    58,     -1,   3,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    59,     -1,   3,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    60,     -1,   3,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    61,     -1,   3,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    62,     -1,   3,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    56,     -1,   3,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    57,     -1,   3,    6,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_shot_05_loop ),
};

const Sint32 pl28_shot_16[] = {
	CG_FRAME(     1,          0,    0,    0,    63,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    64,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    65,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    66,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    67,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    68,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    69,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    70,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    71,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    72,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    73,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    74,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    75,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_shot_12[] = {
	CG_FRAME(     1,          0,    0,    0,    76,     -1,   2,   16,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    77,     -1,   2,   16,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_shot_12_loop[] = {
	CG_FRAME(     1,          0,    0,    0,    78,     -1,   2,   17,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    79,     -1,   2,   17,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    80,     -1,   2,   17,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    81,     -1,   2,   17,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    82,     -1,   2,   17,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    83,     -1,   2,   17,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    84,     -1,   2,   17,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    76,     -1,   2,   17,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    77,     -1,   2,   17,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_shot_12_loop ),
};

const Sint32 pl28_shot_13[] = {
	CG_FRAME(     1,          0,    0,    0,    76,     -1,   2,   18,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    77,     -1,   2,   18,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_shot_13_loop[] = {
	CG_FRAME(     1,          0,    0,    0,    78,     -1,   2,   19,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    79,     -1,   2,   19,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    80,     -1,   2,   19,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    81,     -1,   2,   19,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    82,     -1,   2,   19,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    83,     -1,   2,   19,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    84,     -1,   2,   19,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    76,     -1,   2,   19,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    77,     -1,   2,   19,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_shot_13_loop ),
};

const Sint32 pl28_shot_14[] = {
	CG_FRAME(     1,          0,    0,    0,    76,     -1,   2,   20,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    77,     -1,   2,   20,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_shot_14_loop[] = {
	CG_FRAME(     1,          0,    0,    0,    78,     -1,   2,   21,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    79,     -1,   2,   21,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    80,     -1,   2,   21,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    81,     -1,   2,   21,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    82,     -1,   2,   21,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    83,     -1,   2,   21,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    84,     -1,   2,   21,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    76,     -1,   2,   21,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    77,     -1,   2,   21,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_NEXT( pl28_shot_14_loop ),
};

const Sint32 pl28_shot_06[] = {
	CG_FRAME(     1,          0,    0,    0,    26,     -1,   3,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    27,     -1,   3,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    28,     -1,   3,    7,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    29,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    30,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    31,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    32,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    33,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    34,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    35,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    36,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    37,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    38,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    39,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    40,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_shot_07[] = {
	CG_FRAME(     1,          0,    0,    0,    26,     -1,   3,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    27,     -1,   3,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    28,     -1,   3,    8,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    29,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    30,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    31,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    32,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    33,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    34,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    35,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    36,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    37,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    38,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    39,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    40,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 pl28_shot_08[] = {
	CG_FRAME(     1,          0,    0,    0,    26,     -1,   3,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    27,     -1,   3,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    28,     -1,   3,    9,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    29,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    30,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    31,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    32,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    33,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    34,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    35,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    36,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    37,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    38,     -1,   3,    0,   0,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    39,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    40,     -1,   3,    0,   3,     0,   0,     0,   0,        0,     0,      0,    0,     0 ),
};

const Sint32 *const pl28_ef_tbl[] = {
	pl28_ef_00, pl28_ef_00, pl28_ef_00, pl28_ef_03, pl28_ef_04, pl28_ef_05,
	pl28_ef_06, pl28_ef_07, pl28_ef_08, pl28_ef_09, pl28_ef_10, pl28_ef_11,
	pl28_ef_12, pl28_ef_13, pl28_ef_14, pl28_ef_15, pl28_ef_16, pl28_ef_17,
	0,
};

const Sint32 pl28_ef_00[] = {
	CG_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1,   3,    0,   0,     0,  41,     0,  -1,      255,     3,      0,    0,     0 ),
};

const Sint32 pl28_unused_01[] = {	/* nothing reaches it */
	0xffff002a,
	0x00000003,
	0xffff002b,
	0x00000003,
	0xffff002c,
	0x00000003,
	0xffff002d,
	0x00000003,
	0xffff002e,
	0x00004003,
	0xffff002f,
	0x00000003,
	0xffff0030,
	0x00000003,
	0xffff0031,
	0x00000003,
	0xffff0032,
	0x00000003,
	0xffff0033,
	0x00000003,
	0xffff0034,
	0x00000003,
	0xffff0035,
	0x00000003,
	0xffff0036,
	0x00004003,
	0xffff0037,
};

const Sint32 pl28_ef_03[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    41,     -1 ),
};

const Sint32 pl28_ef_04[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    42,     -1 ),
};

const Sint32 pl28_ef_05[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    43,     -1 ),
};

const Sint32 pl28_ef_06[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    44,     -1 ),
};

const Sint32 pl28_ef_07[] = {
	CG_EF_FRAME(     3,          0,    0,    0,    46,     -1 ),
};

const Sint32 pl28_ef_08[] = {
	0x00000003,
	0xffff002e,
};

const Sint32 pl28_ef_09[] = {
	CG_EF_FRAME(     4,          0,    0,    0,    47,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl28_ef_10[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    48,     -1 ),
};

const Sint32 pl28_ef_11[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    49,     -1 ),
};

const Sint32 pl28_ef_12[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    50,     -1 ),
};

const Sint32 pl28_ef_13[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    51,     -1 ),
};

const Sint32 pl28_ef_14[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    52,     -1 ),
};

const Sint32 pl28_ef_15[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    53,     -1 ),
};

const Sint32 pl28_ef_16[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    54,     -1 ),
};

const Sint32 pl28_ef_17[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    55,     -1 ),
};
