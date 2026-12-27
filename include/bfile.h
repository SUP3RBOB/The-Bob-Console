#pragma once

#include <integers.h>
#include "bstring.h"

#if defined(PLATFORM_TEENSY)
    #include <SD.h>
    typedef File FileHandle;
#else
    #include <fstream>
    typedef std::fstream FileHandle;
#endif

// Read only file.
class BFile {
private:
    FileHandle file;

public:
    BFile(const char* filePath);

    bool IsOpen();
    int32 GetSize();
    bool Available();
    void Seek(int32 position);
    void Read(uint8* buffer, int32 count);
    BString ReadLine();
    BString ReadString();
    void Close();
};