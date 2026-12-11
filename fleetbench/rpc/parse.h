#ifndef _PARSE_H
#define _PARSE_H

#include <map>
#include <string>
#include <vector>
#include <tuple>
#include <chrono>
#include <atomic>
#include <thread>

// Define a struct to hold the runtime values
struct RuntimeValues {
  double SerRuntime;
  double CompRuntime;
  double EncRuntime;
  double DecRuntime;
  double DecompRuntime;
  double DeserRuntime;
};

std::map<std::tuple<std::string, std::string, size_t, size_t>, RuntimeValues> prior_runtimes(std::string filename);

void print_vector_stats(const std::vector<size_t>& data);

std::tuple<double, double, double, double> get_vector_stats(const std::vector<size_t>& data);

void write_file(std::string outfile, const std::vector<std::tuple<size_t, size_t, size_t, size_t>>& to_file_data);

class hybrid_mutex{
    std::atomic_flag flag = ATOMIC_FLAG_INIT;
    std::atomic<long long> p{1};
public:
    void lock(){
        using clock_t = std::chrono::high_resolution_clock;

        auto begin = clock_t::now();
        long long measured = 0;

        while(flag.test_and_set(std::memory_order_acquire)){
            measured = (clock_t::now() - begin).count();

            if(measured >= p * 2){
                std::this_thread::yield();
            }
        }

        p += (measured - p) / 8;
    }
    bool try_lock(){
        return !flag.test_and_set(std::memory_order_acquire);
    }
    void unlock(){
        flag.clear(std::memory_order_release);
    }
};

#endif
