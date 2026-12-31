#pragma once

#include <cstddef>
#include <cstdint>

namespace quick_sort::detail {

// удобный для задачи псевдорандом
inline std::uint64_t splitmix64(std::uint64_t& state) {
    state += 0x9e3779b97f4a7c15ULL;
    std::uint64_t value = state;
    value = (value ^ (value >> 30)) * 0xbf58476d1ce4e5b9ULL;
    value = (value ^ (value >> 27)) * 0x94d049bb133111ebULL;
    return value ^ (value >> 31);
}

inline std::int32_t choose_pivot(const std::int32_t* data, std::size_t size,
                               std::uint64_t& rnd_state) {
    const std::int32_t a = data[splitmix64(rnd_state) % size];
    const std::int32_t b = data[splitmix64(rnd_state) % size];
    const std::int32_t c = data[splitmix64(rnd_state) % size];

    if (a < b) {
        if (b < c) {
            return b;
        }
        return a < c ? c : a;
    }
    if (a < c) {
        return a;
    }
    return b < c ? c : b;
}

}
