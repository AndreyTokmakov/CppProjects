/**============================================================================
Name        : DoubleBuffering.cpp
Created on  : 08.12.2026
Author      : Andrei Tokmakov
Version     : 1.0
Copyright   : Your copyright notice
Description : DoubleBuffering.cpp
============================================================================**/

#include "DoubleBuffering.hpp"

#include <iostream>
#include <syncstream>
#include <string>
#include <thread>
#include <barrier>
#include <tbb/atomic.h>

#include "DateTimeUtilities.hpp"

#define LOG  std::osyncstream { std::cout } << utilities::datetime::getCurrentTime() << " "

namespace
{
    using Data = std::vector<std::uint64_t>;

    class DoubleBuffering
    {
    public:
        static constexpr std::size_t BUFFER_COUNT = 2;
        static constexpr std::size_t BATCH_SIZE = 5;

        DoubleBuffering() : barrier(2) {
        }

        void generate()
        {
            for (std::size_t iteration = 0; iteration < BATCH_SIZE; ++iteration)
            {
                LOG << "[GENERATE] Preparing buffer: " << writeIndex << '\n';

                Data& buffer = buffers[writeIndex];
                buffer.clear();

                for (std::uint64_t index = 0; index < 5; ++index) {
                    buffer.push_back(iteration * 100 + index);
                    std::this_thread::sleep_for(std::chrono::milliseconds(50));
                }

                LOG << "[GENERATE] Buffer " << writeIndex << " is ready\n";

                // Publish generated data.
                barrier.arrive_and_wait();
                writeIndex = (writeIndex + 1) % BUFFER_COUNT;
            }
        }

        void process()
        {
            for (std::size_t iteration = 0; iteration < BATCH_SIZE; ++iteration)
            {
                // Wait until generate finishes preparing the buffer.
                barrier.arrive_and_wait();

                const Data& buffer = buffers[readIndex];

                LOG << "[PROCESS] Processing buffer: " << readIndex << '\n';
                for (const std::uint64_t value : buffer) {
                    LOG << "[PROCESS] Value: " << value << '\n';
                    std::this_thread::sleep_for(std::chrono::milliseconds(100));
                }

                LOG << "[PROCESS] Buffer " << readIndex << " processed\n";
                readIndex = (readIndex + 1) % BUFFER_COUNT;
            }
        }

    private:
        std::array<Data, BUFFER_COUNT> buffers {};
        std::size_t writeIndex = 0;
        std::size_t readIndex = 0;
        std::barrier<> barrier;
    };
}

void double_buffering::TestAll()
{
    DoubleBuffering doubleBuffering;

    std::jthread generateThread([&] {
        doubleBuffering.generate();
    });
    std::jthread processThread([&] {
        doubleBuffering.process();
    });

    /*
    std::barrier<> barrier(2);
    const auto func = [&barrier] (const uint32_t timeout, const std::string_view msg) {
        LOG<< "starting thread '" << msg << "'\n";
        std::this_thread::sleep_for(std::chrono::seconds(timeout));
        barrier.arrive_and_wait();
        LOG<< "thread '" << msg << "' completed\n";
    };

    while (true) {
        std::jthread t1(func, 2, "One");
        std::jthread t2(func, 4, "Two");
    }
    */
}
