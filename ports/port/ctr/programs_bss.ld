/* programs_bss.ld  The 3DS: the programs' .bss (each renamed .pbss.NAME by CMakeLists.txt) laid over each other at
   @PBSS_BASE@, outside the image, as one program runs at a time and each starts with its .bss cleared
   (port/sys/restart.c); main_3ds.c maps that memory before the heaps. CMakeLists.txt puts this after the end of
   devkitARM's 3dsx.ld */
	OVERLAY @PBSS_BASE@ : {
		.pbss_arc { *(.pbss.arc) }
		.pbss_us { *(.pbss.us) }
		.pbss_test { *(.pbss.test) }
		.pbss_dc { *(.pbss.dc) }
	} :NONE
	__cvs2_pbss_end__ = .;
	ASSERT(__cvs2_pbss_end__ <= @PBSS_TOP@, "the programs' .bss reach the game's RAM: move PBSS_BASE down")
