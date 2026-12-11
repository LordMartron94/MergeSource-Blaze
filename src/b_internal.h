#pragma once

#include <nexus.h>

extern boolean b_matrixnd_layout_validate(const void *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity, size_t scalar_size,
                                          size_t *out_span);
extern boolean b_matrixnd_ranges_overlap(const void *first, size_t first_bytes, const void *second, size_t second_bytes);

extern boolean b_matrixnd_array_span_validate(const void *elements, size_t count, size_t scalar_size, size_t *out_span);
