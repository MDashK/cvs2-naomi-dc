/* Stage 10's models: it has only the one kind, still. */
#include "system.h"
#include "work.h"
#include "player.h"

static void stg10_ef_0( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A stage 10 model's frame, by its kind				*/
/****************************************************************/
void stg10_ef_main( PLAYER_WORK *ew )
{
	static void ( *stg10_ef_tbl[1] )( PLAYER_WORK *ew ) = {
		stg10_ef_0,
	} ;

	/* a stage effect's bytes: type its routine (stg10_ef_tbl) */
	stg10_ef_tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			Kind 0: still										*/
/*==============================================================*/
static void stg10_ef_0( PLAYER_WORK *ew )
{
	ew->disp_flag = 1 ;
}
