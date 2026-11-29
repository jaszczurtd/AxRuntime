/*
    Copyright (C) 1995-2025, The AROS Development Team. All rights reserved.

    Desc:
*/

#ifndef  GAMEPORT_INTERN_H
#define  GAMEPORT_INTERN_H

#include <exec/types.h>
#include <exec/devices.h>
#include <exec/semaphores.h>
#include <exec/interrupts.h>
#include <exec/devices.h>

#include <oop/oop.h>
#include <devices/gameport.h>

/* Must always be a multiple of 4 since one event consists of code, x, y and flags */

#define  GP_NUMELEMENTS 	(100 * 4)
#define  GP_BUFFERSIZE  	(sizeof (WORD) * GP_NUMELEMENTS) 

#define  GP_NUNITS        	2 /* Number of units supported by gameport.device */

#define  GP_MAXUNIT 		1 /* Highest possible gameport unit */

struct GameportBase
{
    struct Device      		gp_device;
    struct Library    		*gp_MouseHiddBase;

    struct MinList          	gp_PendingQueue; 	/* IOrequests (GPD_READEVENT)
						    	   not done quick */
    struct SignalSemaphore  	gp_QueueLock;
    struct SignalSemaphore  	gp_Lock;

    struct Interrupt  		gp_Interrupt;     	/* Interrupt to invoke in case of
					   		   keypress (or releases) and there
					   		   are pending requests */
    struct Interrupt  		gp_VBlank;        	/* Gameport VBlank server */

    WORD  			*gp_eventBuffer;
    UWORD   			gp_writePos;

    ULONG   			gp_nTicks;          	/* Bookkeeping of frames */
    
    OOP_Object	   		*gp_Hidd;		/* Hidd object to use */
    
    UBYTE   			gp_cTypes[GP_NUNITS];

    OOP_AttrBase                HiddInputAB_;
    OOP_AttrBase                HiddMouseAB_;
#if defined(__AROSEXEC_SMP__)
    APTR                        gp_ExecLockBase;
    APTR                        gp_EventLock;           /* see gpEventLock() */
#endif
};

/*
 * AxRT and SMP: the HIDD callback (an X11 thread on AxRT) fills the event
 * buffer and replies queued requests while tasks queue and abort requests.
 * Disable() keeps them apart only on one CPU, so the event lock is taken
 * inside every Disable() section that touches the buffer or the queue.
 */
#if defined(__AROSEXEC_SMP__)
#include <proto/execlock.h>

static inline void gpEventLock(struct GameportBase *GPBase)
{
    struct ExecLockBase *ExecLockBase = GPBase->gp_ExecLockBase;

    if (ExecLockBase)
        ObtainLock(GPBase->gp_EventLock, SPINLOCK_MODE_WRITE, 0);
}

static inline void gpEventUnlock(struct GameportBase *GPBase)
{
    struct ExecLockBase *ExecLockBase = GPBase->gp_ExecLockBase;

    if (ExecLockBase)
        ReleaseLock(GPBase->gp_EventLock, 0);
}
#else
#define gpEventLock(b)   ((void)0)
#define gpEventUnlock(b) ((void)0)
#endif

#ifdef HiddInputAB
#undef HiddInputAB
#endif
#ifdef HiddMouseAB
#undef HiddMouseAB
#endif
#define HiddInputAB (GPBase->HiddInputAB_)
#define HiddMouseAB (GPBase->HiddMouseAB_)

typedef struct GPUnit
{
    UWORD  			gpu_readPos;		/* Position in the key buffer */
    UWORD  			gpu_Qualifiers;      	/* Known qualifiers at this moment */

    UWORD  			gpu_unitNum;
    UBYTE  			gpu_flags;           	/* For unit flags definitions, see below */

    WORD  			gpu_lastX;
    WORD  			gpu_lastY;

    struct GamePortTrigger 	gpu_trigger;
} GPUnit;

#define GBUB_PENDING 		0			/* Unit has pending request for gameport
				   			   events */
#define GBUF_PENDING 		0x01

#endif /* GAMEPORT_INTERN_H */
