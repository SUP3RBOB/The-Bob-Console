#pragma once

#if defined(PLATFORM_TEENSY)
    #include <Arduino.h>
    #define DEBUG_LOG(logMessage) Serial.println(logMessage)
#else
    #include <iostream>
    #define DEBUG_LOG(logMessage) std::cout << logMessage << std::endl
#endif