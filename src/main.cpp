// midiprobe.cpp
 
#include <iostream>
#include <cstdlib>
#include <thread>
#include <chrono>
#include <atomic>

#include "RtMidi.h"
#include "ThreadSafeQueue.hpp"
#include "InputWrapper.hpp"
#include "SimpleReader.hpp"
 
int main()
{
    ThreadSafeQueue<Message> queue;

    InputWrapper wrapper(queue);
    SimpleReader reader(queue);

    std::thread t1([&wrapper]() { wrapper.run(); } );
    std::thread t2([&reader]() { reader.read(); } );

    t1.join();
    t2.join();
    return 0;
}
