/* EVENT (Header) - Ethan Jones - CaptileDX
 * DESCRIPTION:
 * 
 * DEPENDENCIES: 
*/

/*======== GUARDS ===========================================================*/
//These are generated on file creation.  Don't change them.
#ifndef EVENT_H
#define EVENT_H
/*===========================================================================*/


/*======== HEADERS ==========================================================*/
#include "eventpp/eventqueue.h"
/*===========================================================================*/

enum Events{
    FISH,
};

struct EventArgs{};

struct EventFishTost{
    int fishMode;
};

extern eventpp::EventQueue<Events, void(EventArgs)> eventQueue;

/*======== OTHER FUNCTION PROTOTYPES ========================================*/

/*===========================================================================*/

#endif
