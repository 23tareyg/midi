#pragma once

#include <memory>
#include <thread>
#include <unordered_map>
#include <vector>

#include "RtMidi.h"
#include "ThreadSafeQueue.hpp"
#include "Message.hpp"

using namespace std::chrono_literals;

/*
 * RtMidi Bytes:
 * first byte is status (0x80 - 0xEF)
 *   first 4 bits is message type
 *     8 - note off
 *     9 - note on
 *     other are irrelevant for now
 *   second 4 bits is channel (0-15, will always be 0)
 */

std::unordered_map<unsigned char, std::string> NOTE_MAP = {
    {0, "C"},
    {1, "C#"},
    {2, "D"},
    {3, "D#"},
    {4, "E"},
    {5, "F"},
    {6, "F#"},
    {7, "G"},
    {8, "G#"},
    {9, "A"},
    {10, "A#"},
    {11, "B"},
};

class SimpleReader {
private:
    ThreadSafeQueue<Message>& queue_;

    std::string _decode_bytes(std::vector<unsigned char>& bytes) {
        std::string msg;
        
        unsigned char first = bytes[0];

        if (first >> 4 == 8) {
            msg += "Note off; ";
        } else if (first >> 4 == 9) {
            msg += "Note on; ";
        } else {
            msg += "Other press; ";
        }
        
        if (bytes.size() == 1) return msg;

        msg += NOTE_MAP[bytes[1] % 12];

        return msg;
    }

public:
    explicit SimpleReader(ThreadSafeQueue<Message>& queue) 
        : queue_(queue)
    { }

    void read() {
        while (true) {
            auto mesg = queue_.pop();
            std::string test = _decode_bytes(mesg->bytes);
            std::cout << "Number of bytes: " << mesg->nBytes
                << "\t" << test << std::endl;
            std::this_thread::sleep_for(100ms);
        }
    };
};
