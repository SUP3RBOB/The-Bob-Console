#include "bfile.h"

BFile::BFile(const char* filePath) {
    file = SD.open(filePath, FILE_READ);
}

bool BFile::IsOpen() {
    return file;
}

int32 BFile::GetSize() {
    return (int32)file.size();
}

bool BFile::Available() {
    return file.available();
}

void BFile::Seek(int32 position) {
    file.seek(position);
}

void BFile::Read(uint8* buffer, int32 count) {
    file.read(buffer, count);
}

BString BFile::ReadLine() {
    BString line = file.readStringUntil('\n');
    line = line.replace("\r", "");
    return line;
}

BString BFile::ReadString() {
    return file.readString();
}

void BFile::Close() {
    file.close();
}