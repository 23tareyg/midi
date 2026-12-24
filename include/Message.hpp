#pragma once

#include <vector>

struct Message {
    double delta;
    std::vector<unsigned char> bytes;
    int nBytes;
};

