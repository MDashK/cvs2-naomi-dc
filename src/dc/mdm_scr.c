/* The modem's script for the network library: how it is set up, and how it dials. */
#include "dc.h"

static char mdm_scr_init[] = "send\"ATZ\\r\"\nwait\"OK\\r\\n\",5\nsend\"AT&F\\r\"\nwait\"OK\\r\\n\",5\nsend\"AT&F\\r\"\nwait\"OK\\r\\n\",5\nsend\"ATM1\\r\"\nwait\"OK\\r\\n\",5\nsend\"ATX3&C1&D2\\r\"\nwait\"OK\\r\\n\",5\n" ;
static char mdm_scr_dial[] = "dial\"%t\"\n" ;

Sint32 mdm_scr_set( Sint32 hn, MDM_SCR *scr )
{
	scr->init = mdm_scr_init ;
	scr->dial = mdm_scr_dial ;
	return 0 ;
}
