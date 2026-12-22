#include <nexus.h>

#include "../blaze.h"

BMathStatus blaze_matrixndu16_view_make(uint16 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity, BMatrixNdu16 *out) {
  size_t span;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix view output must not be NULL");

  if (!blaze_matrixnd_layout_validate(elements, rows, columns, row_stride, capacity, sizeof(uint16), &span)) {
    return BMS_INVALID_ARGUMENT;
  }

  out->elements   = elements;
  out->rows       = rows;
  out->columns    = columns;
  out->row_stride = row_stride;
  out->capacity   = capacity;

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndu16_const_view_make(const uint16 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity,
                                              BMatrixNdConstu16 *out) {
  size_t span;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix view output must not be NULL");

  if (!blaze_matrixnd_layout_validate(elements, rows, columns, row_stride, capacity, sizeof(uint16), &span)) {
    return BMS_INVALID_ARGUMENT;
  }

  out->elements   = elements;
  out->rows       = rows;
  out->columns    = columns;
  out->row_stride = row_stride;
  out->capacity   = capacity;

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndu16_fill(BMatrixNdu16 *out, uint16 value) {
  size_t  out_span;
  uint32  row_count;
  uint32  column_count;
  uint32  i;
  uint32  j;
  uint16 *out_row;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(uint16), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = value;
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndu16_identity_set(BMatrixNdu16 *out) {
  size_t  out_span;
  uint32  row_count;
  uint32  column_count;
  uint32  i;
  uint32  j;
  uint16 *out_row;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(uint16), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (out->rows != out->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = i == j ? 1 : 0;
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndu16_add(const BMatrixNdConstu16 *a, const BMatrixNdConstu16 *b, BMatrixNdu16 *out) {
  size_t        a_span;
  size_t        b_span;
  size_t        out_span;
  uint32        row_count;
  uint32        column_count;
  uint32        i;
  uint32        j;
  uint16       *out_row;
  const uint16 *a_row;
  const uint16 *b_row;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && b != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(uint16), &a_span) ||
      !blaze_matrixnd_layout_validate(b->elements, b->rows, b->columns, b->row_stride, b->capacity, sizeof(uint16), &b_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(uint16), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (a->rows != b->rows || a->columns != b->columns || out->rows != a->rows || out->columns != a->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if ((nexus_memory_ranges_overlap(out->elements, out_span, a->elements, a_span) &&
       !(out->elements == a->elements && out->row_stride == a->row_stride && out->rows == a->rows && out->columns == a->columns)) ||
      (nexus_memory_ranges_overlap(out->elements, out_span, b->elements, b_span) &&
       !(out->elements == b->elements && out->row_stride == b->row_stride && out->rows == b->rows && out->columns == b->columns))) {
    return BMS_OVERLAP;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];
    a_row   = &a->elements[(size_t)i * a->row_stride];
    b_row   = &b->elements[(size_t)i * b->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = (uint16)((uint64)a_row[j] + (uint64)b_row[j]);
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndu16_subtract(const BMatrixNdConstu16 *a, const BMatrixNdConstu16 *b, BMatrixNdu16 *out) {
  size_t        a_span;
  size_t        b_span;
  size_t        out_span;
  uint32        row_count;
  uint32        column_count;
  uint32        i;
  uint32        j;
  uint16       *out_row;
  const uint16 *a_row;
  const uint16 *b_row;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && b != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(uint16), &a_span) ||
      !blaze_matrixnd_layout_validate(b->elements, b->rows, b->columns, b->row_stride, b->capacity, sizeof(uint16), &b_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(uint16), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (a->rows != b->rows || a->columns != b->columns || out->rows != a->rows || out->columns != a->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if ((nexus_memory_ranges_overlap(out->elements, out_span, a->elements, a_span) &&
       !(out->elements == a->elements && out->row_stride == a->row_stride && out->rows == a->rows && out->columns == a->columns)) ||
      (nexus_memory_ranges_overlap(out->elements, out_span, b->elements, b_span) &&
       !(out->elements == b->elements && out->row_stride == b->row_stride && out->rows == b->rows && out->columns == b->columns))) {
    return BMS_OVERLAP;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];
    a_row   = &a->elements[(size_t)i * a->row_stride];
    b_row   = &b->elements[(size_t)i * b->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = (uint16)((uint64)a_row[j] - (uint64)b_row[j]);
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndu16_multiply_scalar(const BMatrixNdConstu16 *a, uint16 scalar, BMatrixNdu16 *out) {
  size_t        a_span;
  size_t        out_span;
  uint32        row_count;
  uint32        column_count;
  uint32        i;
  uint32        j;
  uint16       *out_row;
  const uint16 *a_row;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(uint16), &a_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(uint16), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (out->rows != a->rows || out->columns != a->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if ((nexus_memory_ranges_overlap(out->elements, out_span, a->elements, a_span) &&
       !(out->elements == a->elements && out->row_stride == a->row_stride && out->rows == a->rows && out->columns == a->columns))) {
    return BMS_OVERLAP;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];
    a_row   = &a->elements[(size_t)i * a->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = (uint16)((uint64)a_row[j] * (uint64)scalar);
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndu16_multiply(const BMatrixNdConstu16 *a, const BMatrixNdConstu16 *b, BMatrixNdu16 *out) {
  size_t        a_span;
  size_t        b_span;
  size_t        out_span;
  uint32        row_count;
  uint32        column_count;
  uint32        inner_count;
  size_t        a_stride;
  size_t        b_stride;
  size_t        out_stride;
  const uint16 *a_elements;
  const uint16 *b_elements;
  uint16       *out_elements;
  uint32        i;
  uint32        j;
  uint32        k;
  const uint16 *a_row;
  const uint16 *b_row;
  uint16       *out_row;
  uint16        left_value;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && b != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(uint16), &a_span) ||
      !blaze_matrixnd_layout_validate(b->elements, b->rows, b->columns, b->row_stride, b->capacity, sizeof(uint16), &b_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(uint16), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (a->columns != b->rows || out->rows != a->rows || out->columns != b->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if (nexus_memory_ranges_overlap(out->elements, out_span, a->elements, a_span) ||
      nexus_memory_ranges_overlap(out->elements, out_span, b->elements, b_span)) {
    return BMS_OVERLAP;
  }

  row_count    = out->rows;
  column_count = out->columns;
  inner_count  = a->columns;
  a_stride     = a->row_stride;
  b_stride     = b->row_stride;
  out_stride   = out->row_stride;
  a_elements   = a->elements;
  b_elements   = b->elements;
  out_elements = out->elements;

  for (i = 0; i < row_count; i++) {
    out_row = &out_elements[(size_t)i * out_stride];
    a_row   = &a_elements[(size_t)i * a_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = 0;
    }

    for (k = 0; k < inner_count; k++) {
      left_value = a_row[k];
      b_row      = &b_elements[(size_t)k * b_stride];

      for (j = 0; j < column_count; j++) {
        out_row[j] = (uint16)((uint64)out_row[j] + ((uint64)left_value * (uint64)b_row[j]));
      }
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndu16_transpose(const BMatrixNdConstu16 *a, BMatrixNdu16 *out) {
  size_t        a_span;
  size_t        out_span;
  uint32        row_count;
  uint32        column_count;
  size_t        a_stride;
  size_t        out_stride;
  const uint16 *a_elements;
  uint16       *out_elements;
  uint32        i;
  uint32        j;
  uint16        temporary;
  uint32        row_block;
  uint32        column_block;
  uint32        row_end;
  uint32        column_end;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(uint16), &a_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(uint16), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (out->rows != a->columns || out->columns != a->rows) {
    return BMS_SHAPE_MISMATCH;
  }

  row_count    = a->rows;
  column_count = a->columns;
  a_stride     = a->row_stride;
  out_stride   = out->row_stride;
  a_elements   = a->elements;
  out_elements = out->elements;

  if (nexus_memory_ranges_overlap(out_elements, out_span, a_elements, a_span)) {
    if (!(out_elements == a_elements && out_stride == a_stride && column_count == row_count && row_count == column_count) ||
        row_count != column_count) {
      return BMS_OVERLAP;
    }

    for (i = 0; i < column_count; i++) {
      for (j = i + 1U; j < row_count; j++) {
        temporary                                  = out_elements[((size_t)i * out_stride) + j];
        out_elements[((size_t)i * out_stride) + j] = out_elements[((size_t)j * out_stride) + i];
        out_elements[((size_t)j * out_stride) + i] = temporary;
      }
    }

    return BMS_SUCCESS;
  }

  row_block = 0;

  while (row_block < row_count) {
    row_end      = row_block + (row_count - row_block < 32U ? row_count - row_block : 32U);
    column_block = 0;

    while (column_block < column_count) {
      column_end = column_block + (column_count - column_block < 32U ? column_count - column_block : 32U);

      for (i = row_block; i < row_end; i++) {
        for (j = column_block; j < column_end; j++) {
          out_elements[((size_t)j * out_stride) + i] = a_elements[((size_t)i * a_stride) + j];
        }
      }

      column_block = column_end;
    }

    row_block = row_end;
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndu16_trace_get(const BMatrixNdConstu16 *a, uint16 *out) {
  size_t a_span;
  uint32 i;
  uint64 value;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(uint16), &a_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  value = 0;

  for (i = 0; i < a->rows && i < a->columns; i++) {
    value += (uint64)a->elements[((size_t)i * a->row_stride) + i];
  }

  *out = (uint16)(value);

  return BMS_SUCCESS;
}
