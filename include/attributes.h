#pragma once

#if defined(PLATFORM_TEENSY)
    #include "pgmspace.h"
    #define FLASHVAR PROGMEM
    #define FLASHFUNC FLASHMEM
    #define RAM2 DMAMEM
#else
    #define FLASHFUNC
    #define RAM2
    #define FLASHVAR
#endif