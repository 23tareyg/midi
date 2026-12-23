// midiprobe.cpp
 
#include <iostream>
#include <cstdlib>
#include "RtMidi.h"
#include "Piano.hpp"
 
int main()
{
    Piano p;
    p.run_cli();

    return 0;
}
