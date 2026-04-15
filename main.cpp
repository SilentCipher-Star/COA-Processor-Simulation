#include <iostream>
#include <vector>

enum State
{
    IDLE,
    COMPARE_TAG,
    WRITE_BACK,
    ALLOCATE
};

struct Request
{
    bool isWrite;
    int address;
    int data;
    bool completed = false; 
};

class CacheController
{
private:
    State currentState = IDLE;
    int memoryCounter = 0;
    const int MEM_LATENCY = 3;

    struct CacheEntry
    {
        bool valid = false;
        bool dirty = false;
        int tag = -1;
        int data = 0;
    } cache;

public:
    
    bool step(Request &req)
    {
        switch (currentState)
        {
        case IDLE:
            std::cout << "[Cycle] State: IDLE. ";
            if (!req.completed)
            {
                std::cout << "Starting request for Addr: " << req.address << "\n";
                currentState = COMPARE_TAG;
            }
            else
            {
                std::cout << "Waiting for new task...\n";
            }
            break;

        case COMPARE_TAG:
            std::cout << "[Cycle] State: COMPARE_TAG. ";
            if (cache.valid && cache.tag == (req.address / 10))
            {
                std::cout << "-> CACHE HIT!\n";
                if (req.isWrite)
                {
                    cache.data = req.data;
                    cache.dirty = true;
                    std::cout << "   (Data written to cache, marked DIRTY)\n";
                }
                req.completed = true;
                currentState = IDLE;
                return true; // Request Done
            }
            else
            {
                std::cout << "-> CACHE MISS!\n";
                if (cache.valid && cache.dirty)
                    currentState = WRITE_BACK;
                else
                    currentState = ALLOCATE;
            }
            break;

        case WRITE_BACK:
            std::cout << "[Cycle] State: WRITE_BACK. (Memory Access: " << ++memoryCounter << "/" << MEM_LATENCY << ")\n";
            if (memoryCounter >= MEM_LATENCY)
            {
                memoryCounter = 0;
                cache.dirty = false;
                currentState = ALLOCATE;
            }
            break;

        case ALLOCATE:
            std::cout << "[Cycle] State: ALLOCATE.  (Memory Access: " << ++memoryCounter << "/" << MEM_LATENCY << ")\n";
            if (memoryCounter >= MEM_LATENCY)
            {
                memoryCounter = 0;
                cache.valid = true;
                cache.tag = req.address / 10;
                cache.data = 99;
                currentState = COMPARE_TAG;
            }
            break;
        }
        return false;
    }
};

int main()
{
    CacheController controller;
    int totalCycles = 0;
    char choice;

    std::cout << "--- Interactive Cache FSM Simulator ---\n";

    while (true)
    {
        Request req;
        int typeChoice;

        std::cout << "\nEnter Request Type (0 for Read, 1 for Write, 2 to Exit): ";
        std::cin >> typeChoice;

        if (typeChoice == 2)
            break;

        req.isWrite = (typeChoice == 1);
        req.completed = false;

        std::cout << "Enter Address (e.g., 10, 20, 30): ";
        std::cin >> req.address;

        if (req.isWrite)
        {
            std::cout << "Enter Data to Write: ";
            std::cin >> req.data;
        }

        std::cout << "\n--- Processing Request: " << (req.isWrite ? "WRITE" : "READ")
                  << " Addr " << req.address << " ---\n";

        
        while (!req.completed)
        {
            totalCycles++;
            controller.step(req);
        }
    }

    std::cout << "\nTotal Simulation Cycles used: " << totalCycles << "\n";
    std::cout << "Exiting...\n";

    return 0;
}