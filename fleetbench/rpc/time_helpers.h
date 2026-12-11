#ifndef TIME_HELPERS_
#define TIME_HELPERS_

#ifdef __x86_64__
#include <x86intrin.h>
#endif


typedef std::chrono::time_point<std::chrono::steady_clock> ns_timepoint_t;
inline ns_timepoint_t mark_ns() {
  return std::chrono::steady_clock::now();
}
inline uint64_t markdiff_ns(ns_timepoint_t s, ns_timepoint_t e) {
  return std::chrono::duration_cast<std::chrono::nanoseconds>(e - s).count();
}
inline uint64_t markdiffnow_ns(ns_timepoint_t s) {
  return markdiff_ns(s, mark_ns());
}

typedef uint64_t cycles_timepoint_t;
inline cycles_timepoint_t mark_cycles() {
#ifdef __x86_64__
  return __rdtsc();
#else
  #define __read_csr(reg) ({ unsigned long __tmp; \
  __asm__ __volatile__ ("csrr %0, " #reg : "=r"(__tmp)); \
  __tmp; })
  #define rdcycle() __read_csr(cycle)
  return rdcycle();
#endif
}
inline uint64_t markdiff_cycles(cycles_timepoint_t s, cycles_timepoint_t e) {
  return e - s;
}
inline uint64_t markdiffnow_cycles(cycles_timepoint_t s) {
  return markdiff_cycles(s, mark_cycles());
}

inline size_t busywait_sleep_cycles(const cycles_timepoint_t duration_cycles) {
  cycles_timepoint_t s = mark_cycles();
  cycles_timepoint_t c = s;
  cycles_timepoint_t d = s + duration_cycles;
  while (c < d) {
    c = mark_cycles();
  }
  return c - s;
}

#endif
