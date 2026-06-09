#include <iostream>

#include "workers/event_driven_worker.h"

void mockSdWrite(int data) {
}
int main(int argc, char const *argv[])
{
    EventDrivenWorker<int> worker;
    std::cout << "start" << std::endl;
    worker.start_worker(mockSdWrite);

    for (int i = 1; i <= 25; ++i) {
        worker.push_event(i);
    }
    std::this_thread::sleep_for(std::chrono::seconds(1));
    std::cout << "end" << std::endl;


    return 0;
}
