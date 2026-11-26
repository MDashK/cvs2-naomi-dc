/* Each stage's fog. */
#include "system.h"
#include "work.h"
#include "scr.h"

/* each fog number's fog in fog_density_tbl, -1 none */
static Sint8 fog_no_tbl[20] = { -1, 9, 10, 11, -1, -1, -1, -1, 0, 1, 2, 3, 4, 5, 6, -1, -1, 7, -1, 8 } ;

/****************************************************************/
/*			Fog no, or none										*/
/****************************************************************/
void fog_init( int no )
{
	int n ;

	n = fog_no_tbl[no] ;
	fog_work.no = n ;
	if( n != -1 ){
		fog_work.on = 1 ;
		fog_work.density = fog_density_tbl[n] ;
		fog_work.len = fog_len_tbl[n] ;
		fog_work.col = ( fog_col_tbl[n][0] << 16 ) | ( fog_col_tbl[n][1] << 8 ) | fog_col_tbl[n][2] ;
	}
	else fog_work.on = 0 ;
	fog_table_set() ;
	fog_disp() ;
}

/****************************************************************/
/*			Does nothing										*/
/****************************************************************/
void dbg_disp( void )
{
}

/****************************************************************/
/*			The stage's fog										*/
/****************************************************************/
void stg_fog_set( void )
{
	int no ;

	no = stage_no ;
	if( stage_no == 4 && Sys->round_no >= 1 ) no = 11 ;
	fog_init( no + 8 ) ;
}
