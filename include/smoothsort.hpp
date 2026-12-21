#pragma once

#include <cstddef>
#include "ADS_metrics.hpp"

void smoothsort(int *, size_t);
void smoothsort(int *, size_t, heritage::SortMetrics &);
