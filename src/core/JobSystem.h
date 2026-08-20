#ifndef CRT_JOB_SYSTEM_H
#define CRT_JOB_SYSTEM_H

#include "math/utils.h"
#include "utility/types.h"

#include <mutex>
#include <thread>

#include <vector>

namespace crt {

template<typename T, typename F>
void assign_job(std::vector<T> &items, F&& callback)
{
    std::mutex mutex;
    std::vector<std::thread> workers;
    u32 thread_cnt = max(1u, std::thread::hardware_concurrency());

    u32 idx = 0;
    auto worker = [&]() {
        while (true) {
            T *item = nullptr;
            {
                std::lock_guard<std::mutex> lock(mutex);

                // if no buckets left - stop
                if (idx >= items.size()) { return; }

                // move (pop) to the next bucket
                item = &items[idx++];
            }
            callback(*item);
        }
    };

    for (u32 i = 0; i < thread_cnt; ++i) {
        workers.emplace_back(worker);
    }

    for (auto &w : workers) { w.join(); }
}



} // crt

#endif // CRT_JOB_SYSTEM_H
