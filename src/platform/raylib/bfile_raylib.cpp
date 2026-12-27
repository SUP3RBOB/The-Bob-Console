#include "bfile.h"

#include <string>
#include <sstream>
#include <filesystem>

BFile::BFile(const char* filePath) {
    file = std::fstream(filePath, std::ios::in | std::ios::binary);
}

bool BFile::IsOpen() {
    return file.is_open();
}

int32 BFile::GetSize() {
    std::streampos currentPosition = file.tellg();
    file.seekg(0, std::ios::end);
    std::streamsize size = file.tellg();
    file.seekg(currentPosition);
    
    return (int32)size;
}

bool BFile::Available() {
    std::streampos current_pos = file.tellg();
    file.seekg(0, std::ios::end);
    std::streampos end_pos = file.tellg();
    file.seekg(current_pos);

    return (end_pos - current_pos) > 0;
}

void BFile::Seek(int32 position) {
    file.seekg(position);
}

void BFile::Read(uint8* buffer, int32 count) {
    file.read((char*)buffer, count);
}

BString BFile::ReadLine() {
    BString line;
    std::getline(file, line);
    return line;
}

BString BFile::ReadString() {
    std::ostringstream stream;
    stream << file.rdbuf();
    return stream.str();
}

void BFile::Close() {
    file.close();
}