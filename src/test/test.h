/* The test program's own work and routines. */
#ifndef TEST_H
#define TEST_H

#define PDD_DEVTYPE_VMS	14	/* a memory card: storage, a screen and a clock */

/* test_sys.c */
extern const SYS_SET sys_set_tbl[8] ;	/* each country's settings */

/* test_mode.c */
extern void test_main( void ) ;	/* the test menus, once a frame */

#endif
