#pragma once

#include <memory>
#include <vector>

#include "RtMidi.h"
#include "ThreadSafeQueue.hpp"
#include "Message.hpp"

/*
 * class that wraps RtMidiIn and turn into event stream
 * different classes can subscribe to this event stream and do what they want
 * event stream should have:
 *   chrono timestamp
 *   enum press/release
 *   velocity
 *   note id
 * perhaps each input wrapper will have a dictionary of noteid to note name if that differs per device
 * 
 * we need to take each re
*/




class InputWrapper {
private:
    RtMidiIn* midiin_;
    ThreadSafeQueue<Message>& queue_;

    bool _construct_midi() {
      // RtMidiIn constructor
      try {
        midiin_ = new RtMidiIn();
      }
      catch ( RtMidiError &error ) {
        error.printMessage();
        return false;
      }
     
      // Check for correct number of inputs
      unsigned int nPorts = midiin_->getPortCount();
      if (nPorts != 1) {
          std::cerr << "Connected devices must equal 1" << std::endl;
          return false;
      }

      return true;
    }

public:
    explicit InputWrapper(ThreadSafeQueue<Message>& queue) 
        : queue_(queue)
    {
        bool construct = _construct_midi();
    }
    ~InputWrapper() {
        delete midiin_;
    }

    void run() {
        /* listen for midi in loop
         * print note each time it gets midi in
         * quit when "q" is pressed
         * optionally log keypress in vector
         */

        midiin_->openPort(0);
 
        // Don't ignore sysex, timing, or active sensing messages.
        // TODO: fix this, might need to ignore some
        midiin_->ignoreTypes( false, false, false );

        bool done = false;
        int nBytes = 0;
        std::vector<unsigned char> message;

        // Periodically check input queue.
        std::cout << "Reading MIDI from port ... quit with Ctrl-C.\n";
        while (!done) {
            Message mesg;
            mesg.delta = midiin_->getMessage(&mesg.bytes);
            mesg.nBytes = mesg.bytes.size();
            mesg.bytes.resize(mesg.nBytes);
            // publish message
            if (mesg.nBytes > 0) {
                queue_.push(mesg);
            }
        }
    }
};

















