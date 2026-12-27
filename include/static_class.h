#pragma once

// This is all one line because visual studio code kept giving me a warning about backslashes.
#define STATIC_CLASS(ClassName) public: ClassName() = delete; ClassName(const ClassName&) = delete; ClassName& operator=(const ClassName&) = delete; ClassName(ClassName&&) = delete; ClassName& operator=(ClassName&&) = delete; private: