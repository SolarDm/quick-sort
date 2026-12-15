#include "quick_sort.h"
#include "random.h"

#include <utility>

namespace quick_sort::detail {

void sort_seq_impl(std::int32_t* data, std::size_t size, std::uint64_t rng_state) {
    if (size <= 1) {
        return;
    }

    const std::int32_t pivot = data[detail::splitmix64(rng_state) % size];

    std::size_t l = 0, i = 0, r = size;

    while (i < r) {
        if (data[i] < pivot) {
            std::swap(data[i], data[l]);
            l++;
            i++;
        } else if (data[i] > pivot) {
            r--;
            std::swap(data[i], data[r]);
        } else {
            i++;
        }
    }

    sort_seq_impl(data, l, rng_state);
    sort_seq_impl(data + r, size - r, rng_state + 1);
}

}

namespace quick_sort {

void sort_seq(std::int32_t* data, std::size_t size, std::uint64_t seed) {
    detail::sort_seq_impl(data, size, seed);
}

}
