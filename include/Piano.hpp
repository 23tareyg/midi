#include <memory>

#include "RtMidi.h"

class Piano {
private:
    RtMidiIn* midiin_;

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
    Piano() {
        bool construct = _construct_midi();
    }
    ~Piano() {
        delete midiin_;
    }

    void run_cli() {
        /* listen for midi in loop
         * print note each time it gets midi in
         * quit when "q" is pressed
         * optionally log keypress in vector
         */

        midiin_->openPort( 0 );
 
        // Don't ignore sysex, timing, or active sensing messages.
        midiin_->ignoreTypes( false, false, false );

        bool done = false;
        int nBytes = 0;
        std::vector<unsigned char> message;

        // Periodically check input queue.
        std::cout << "Reading MIDI from port ... quit with Ctrl-C.\n";
        while (!done) {
            double stamp = midiin_->getMessage(&message);
            nBytes = message.size();
            for (int i = 0; i < nBytes; i++)
              std::cout << "Byte " << i << " = " << (int)message[i] << ", ";
            if ( nBytes > 0 )
              std::cout << "stamp = " << stamp << std::endl;
        }
    }
};

















