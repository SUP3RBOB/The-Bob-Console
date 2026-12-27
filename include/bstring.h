#pragma once

// This is a probably a really bad thing to do BUT I NEED STRINGS!!!!!11
#if defined(PLATFORM_TEENSY)
    #include <WString.h>
    typedef String BString;
#else
    #include <string>
    typedef std::string BString;
#endif