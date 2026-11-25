/* net_wk_set as net_sub.c defines it: a menu's work made from the scene's model no, placed by kind,
   run by func. net_save.c declares it for itself, its kind unsigned. */
#ifndef NET_WK_H
#define NET_WK_H

#include "player.h"

extern PLAYER_WORK *net_wk_set( Sint8 kind, Sint16 no, void ( *func )( PLAYER_WORK *w ) ) ;

#endif
