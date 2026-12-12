#include <nexus.h>

#include <blaze.h>

#include "../blaze_signal.h"
#include "./b_internal.h"

/* The largest prime factor transformed directly; others use Bluestein's convolution. */
#define B_FOURIER_PRIME_LIMIT 13U

#define B_FOURIER_STAGE_LIMIT 48U

#define B_FOURIER_LENGTH_LIMIT ((size_t)1U << 30U)

/*
One mixed radix transform: the radices of its stages and, per stage, the factors
exp(-2 pi i p j / n) for the n elements that stage splits.
*/
typedef struct BFourierCore {
  const BComplexf64 *twiddles;
  const BComplexf64 *roots; /* of the radices without their own butterfly */
  size_t             length;
  uint32             radices[B_FOURIER_STAGE_LIMIT];
  uint32             stages;
} BFourierCore;

struct BFourierPlan {
  BFourierCore       core;     /* of length, of length / 2 for even reals, or of the convolution length */
  const BComplexf64 *half;     /* exp(-2 pi i k / length), for even reals */
  const BComplexf64 *chirp;    /* exp(-pi i k^2 / n), for Bluestein */
  const BComplexf64 *spectrum; /* of the chirp's conjugate, for Bluestein */
  size_t             length;
  size_t             inner; /* the complex length actually transformed */
  BFourierKind       kind;
};

/* The sizes that decide what a plan holds. */
typedef struct BFourierShape {
  size_t  inner;    /* complex length transformed */
  size_t  core;     /* length of the mixed radix core */
  size_t  elements; /* complex values stored after the plan */
  boolean bluestein;
} BFourierShape;

/* exp(-2 pi i numerator / denominator), with the angle reduced first. */
static BComplexf64 b_fourier_root(size_t numerator, size_t denominator) {
  return blaze_complexf64_polar(1, -BLAZE_NUMERICS_TAU_F64 * ((real64)(numerator % denominator) / (real64)denominator));
}

/* Writes the radices of length; FALSE when it has a prime factor beyond the limit. */
static boolean b_fourier_factor(size_t length, BFourierCore *core) {
  static const uint32 radices[8] = {4U, 2U, 3U, 5U, 7U, 11U, 13U, 0};
  uint32              index;

  core->length = length;
  core->stages = 0;

  for (index = 0; radices[index] != 0; index++) {
    while (length % radices[index] == 0 && length > 1U) {
      core->radices[core->stages] = radices[index];
      core->stages++;
      length /= radices[index];
    }
  }

  return (boolean)(length == 1U);
}

/* How many complex values the twiddles and roots of a core take. */
static size_t b_fourier_core_elements_count(const BFourierCore *core) {
  size_t remaining = core->length;
  size_t elements  = 0;
  uint32 stage;

  for (stage = 0; stage < core->stages; stage++) {
    uint32 radix = core->radices[stage];

    remaining /= radix;
    elements += remaining * (radix - 1U);

    if (radix > 5U) {
      elements += radix;
    }
  }

  return elements;
}

static boolean b_fourier_is_smooth(size_t length) {
  while (length % 2U == 0) {
    length /= 2U;
  }

  while (length % 3U == 0) {
    length /= 3U;
  }

  while (length % 5U == 0) {
    length /= 5U;
  }

  return (boolean)(length == 1U);
}

static BFourierShape b_fourier_shape_get(BFourierKind kind, size_t length) {
  BFourierShape shape;
  BFourierCore  core;

  shape.inner     = kind == BFK_REAL && length % 2U == 0 ? length / 2U : length;
  shape.bluestein = (boolean)!b_fourier_factor(shape.inner, &core);
  shape.core      = shape.inner;
  shape.elements  = 0;

  if (shape.bluestein) {
    /* The shortest length of the primes 2, 3 and 5 that holds the convolution without wrapping. */
    for (shape.core = (2U * shape.inner) - 1U; !b_fourier_is_smooth(shape.core); shape.core++) {
    }

    (void)b_fourier_factor(shape.core, &core);
    /* The chirp, its spectrum, and room to transform that spectrum once. */
    shape.elements += shape.inner + (2U * shape.core);
  }

  shape.elements += b_fourier_core_elements_count(&core);

  if (kind == BFK_REAL && length % 2U == 0) {
    shape.elements += (length / 2U) + 1U;
  }

  return shape;
}

size_t blaze_fourier_plan_bytes_get(BFourierKind kind, size_t length) {
  BFourierShape shape;

  if (length == 0 || length > B_FOURIER_LENGTH_LIMIT || (kind != BFK_COMPLEX && kind != BFK_REAL)) {
    return 0;
  }

  shape = b_fourier_shape_get(kind, length);

  return NEXUS_SIZEOF(BFourierPlan) + (shape.elements * NEXUS_SIZEOF(BComplexf64));
}

static BComplexf64 *b_fourier_twiddles_fill(BFourierCore *core, BComplexf64 *storage) {
  size_t remaining = core->length;
  uint32 stage;

  core->twiddles = storage;

  for (stage = 0; stage < core->stages; stage++) {
    uint32 radix = core->radices[stage];
    size_t block = remaining;
    size_t part;
    uint32 output;

    remaining /= radix;

    for (part = 0; part < remaining; part++) {
      for (output = 1; output < radix; output++) {
        *storage = b_fourier_root(part * output, block);
        storage++;
      }
    }
  }

  core->roots = storage;

  for (stage = 0; stage < core->stages; stage++) {
    uint32 radix = core->radices[stage];
    uint32 power;

    for (power = 0; radix > 5U && power < radix; power++) {
      *storage = b_fourier_root(power, radix);
      storage++;
    }
  }

  return storage;
}

/* Stores a value times a factor, spelled out so that the compiler keeps it in registers. */
static void b_fourier_twiddle_store(BComplexf64 *target, real64 real, real64 imaginary, BComplexf64 factor) {
  target->real      = (real * factor.real) - (imaginary * factor.imaginary);
  target->imaginary = (real * factor.imaginary) + (imaginary * factor.real);
}

/*
The stages of a Stockham transform. Each reads blocks of source and writes
sorted blocks of target: span is the number of already combined transforms
(contiguous in the innermost loop), part counts what remains to split.
*/
static void b_fourier_radix2_run(const BComplexf64 *source, BComplexf64 *target, const BComplexf64 *twiddles, size_t parts, size_t span) {
  size_t part;
  size_t at;

  for (part = 0; part < parts; part++) {
    BComplexf64        factor = twiddles[part];
    const BComplexf64 *first  = source + (span * part);
    const BComplexf64 *second = source + (span * (part + parts));
    BComplexf64       *out    = target + (span * 2U * part);

    for (at = 0; at < span; at++) {
      real64 real      = first[at].real - second[at].real;
      real64 imaginary = first[at].imaginary - second[at].imaginary;

      out[at].real      = first[at].real + second[at].real;
      out[at].imaginary = first[at].imaginary + second[at].imaginary;
      b_fourier_twiddle_store(&out[at + span], real, imaginary, factor);
    }
  }
}

static void b_fourier_radix3_run(const BComplexf64 *source, BComplexf64 *target, const BComplexf64 *twiddles, size_t parts, size_t span) {
  const real64 sine = 0.5 * BLAZE_NUMERICS_SQRT_3_F64;
  size_t       part;
  size_t       at;

  for (part = 0; part < parts; part++) {
    const BComplexf64 *factor = twiddles + (2U * part);
    const BComplexf64 *x0     = source + (span * part);
    const BComplexf64 *x1     = source + (span * (part + parts));
    const BComplexf64 *x2     = source + (span * (part + (2U * parts)));
    BComplexf64       *out    = target + (span * 3U * part);

    for (at = 0; at < span; at++) {
      real64 sum_real  = x1[at].real + x2[at].real;
      real64 sum_imag  = x1[at].imaginary + x2[at].imaginary;
      real64 half_real = x0[at].real - (0.5 * sum_real);
      real64 half_imag = x0[at].imaginary - (0.5 * sum_imag);
      real64 turn_real = sine * (x1[at].imaginary - x2[at].imaginary);
      real64 turn_imag = -sine * (x1[at].real - x2[at].real);

      out[at].real      = x0[at].real + sum_real;
      out[at].imaginary = x0[at].imaginary + sum_imag;
      b_fourier_twiddle_store(&out[at + span], half_real + turn_real, half_imag + turn_imag, factor[0]);
      b_fourier_twiddle_store(&out[at + (2U * span)], half_real - turn_real, half_imag - turn_imag, factor[1]);
    }
  }
}

static void b_fourier_radix4_run(const BComplexf64 *source, BComplexf64 *target, const BComplexf64 *twiddles, size_t parts, size_t span) {
  size_t part;
  size_t at;

  for (part = 0; part < parts; part++) {
    const BComplexf64 *factor = twiddles + (3U * part);
    const BComplexf64 *x0     = source + (span * part);
    const BComplexf64 *x1     = source + (span * (part + parts));
    const BComplexf64 *x2     = source + (span * (part + (2U * parts)));
    const BComplexf64 *x3     = source + (span * (part + (3U * parts)));
    BComplexf64       *out    = target + (span * 4U * part);

    for (at = 0; at < span; at++) {
      real64 a_real = x0[at].real + x2[at].real;
      real64 a_imag = x0[at].imaginary + x2[at].imaginary;
      real64 b_real = x0[at].real - x2[at].real;
      real64 b_imag = x0[at].imaginary - x2[at].imaginary;
      real64 c_real = x1[at].real + x3[at].real;
      real64 c_imag = x1[at].imaginary + x3[at].imaginary;
      real64 d_real = x1[at].imaginary - x3[at].imaginary; /* -i (x1 - x3) */
      real64 d_imag = x3[at].real - x1[at].real;

      out[at].real      = a_real + c_real;
      out[at].imaginary = a_imag + c_imag;
      b_fourier_twiddle_store(&out[at + span], b_real + d_real, b_imag + d_imag, factor[0]);
      b_fourier_twiddle_store(&out[at + (2U * span)], a_real - c_real, a_imag - c_imag, factor[1]);
      b_fourier_twiddle_store(&out[at + (3U * span)], b_real - d_real, b_imag - d_imag, factor[2]);
    }
  }
}

static void b_fourier_radix5_run(const BComplexf64 *source, BComplexf64 *target, const BComplexf64 *twiddles, size_t parts, size_t span) {
  const BComplexf64 one = b_fourier_root(1U, 5U);
  const BComplexf64 two = b_fourier_root(2U, 5U);
  size_t            part;
  size_t            at;

  for (part = 0; part < parts; part++) {
    const BComplexf64 *factor = twiddles + (4U * part);
    const BComplexf64 *x0     = source + (span * part);
    const BComplexf64 *x1     = source + (span * (part + parts));
    const BComplexf64 *x2     = source + (span * (part + (2U * parts)));
    const BComplexf64 *x3     = source + (span * (part + (3U * parts)));
    const BComplexf64 *x4     = source + (span * (part + (4U * parts)));
    BComplexf64       *out    = target + (span * 5U * part);

    for (at = 0; at < span; at++) {
      real64 t1_real = x1[at].real + x4[at].real;
      real64 t1_imag = x1[at].imaginary + x4[at].imaginary;
      real64 t2_real = x2[at].real + x3[at].real;
      real64 t2_imag = x2[at].imaginary + x3[at].imaginary;
      real64 t3_real = x1[at].real - x4[at].real;
      real64 t3_imag = x1[at].imaginary - x4[at].imaginary;
      real64 t4_real = x2[at].real - x3[at].real;
      real64 t4_imag = x2[at].imaginary - x3[at].imaginary;
      real64 a_real  = x0[at].real + (one.real * t1_real) + (two.real * t2_real);
      real64 a_imag  = x0[at].imaginary + (one.real * t1_imag) + (two.real * t2_imag);
      real64 b_real  = x0[at].real + (two.real * t1_real) + (one.real * t2_real);
      real64 b_imag  = x0[at].imaginary + (two.real * t1_imag) + (one.real * t2_imag);
      /* The roots' imaginary parts are negative: these are -i (s1 t3 + s2 t4) and -i (s2 t3 - s1 t4). */
      real64 c_real = -((one.imaginary * t3_imag) + (two.imaginary * t4_imag));
      real64 c_imag = (one.imaginary * t3_real) + (two.imaginary * t4_real);
      real64 d_real = -((two.imaginary * t3_imag) - (one.imaginary * t4_imag));
      real64 d_imag = (two.imaginary * t3_real) - (one.imaginary * t4_real);

      out[at].real      = x0[at].real + t1_real + t2_real;
      out[at].imaginary = x0[at].imaginary + t1_imag + t2_imag;
      b_fourier_twiddle_store(&out[at + span], a_real + c_real, a_imag + c_imag, factor[0]);
      b_fourier_twiddle_store(&out[at + (2U * span)], b_real + d_real, b_imag + d_imag, factor[1]);
      b_fourier_twiddle_store(&out[at + (3U * span)], b_real - d_real, b_imag - d_imag, factor[2]);
      b_fourier_twiddle_store(&out[at + (4U * span)], a_real - c_real, a_imag - c_imag, factor[3]);
    }
  }
}

/* A butterfly of any small radix, as the sum it stands for. */
static void b_fourier_general_run(const BComplexf64 *source, BComplexf64 *target, const BComplexf64 *twiddles, const BComplexf64 *roots, uint32 radix,
                                  size_t parts, size_t span) {
  size_t part;
  size_t at;

  for (part = 0; part < parts; part++) {
    for (at = 0; at < span; at++) {
      BComplexf64 values[B_FOURIER_PRIME_LIMIT];
      uint32      input;
      uint32      output;

      for (input = 0; input < radix; input++) {
        values[input] = source[at + (span * (part + (input * parts)))];
      }

      for (output = 0; output < radix; output++) {
        BComplexf64 sum   = values[0];
        uint32      power = 0;

        for (input = 1; input < radix; input++) {
          power = power + output < radix ? power + output : power + output - radix;
          sum   = blaze_complexf64_add(sum, blaze_complexf64_mul(values[input], roots[power]));
        }

        if (output > 0) {
          sum = blaze_complexf64_mul(sum, twiddles[((size_t)(radix - 1U) * part) + output - 1U]);
        }

        target[at + (span * (((size_t)radix * part) + output))] = sum;
      }
    }
  }
}

/* The forward transform of data in place, using scratch of the same length. */
static void b_fourier_core_run(const BFourierCore *core, BComplexf64 *data, BComplexf64 *scratch) {
  const BComplexf64 *twiddles = core->twiddles;
  const BComplexf64 *roots    = core->roots;
  BComplexf64       *source   = data;
  BComplexf64       *target   = scratch;
  size_t             parts    = core->length;
  size_t             span     = 1;
  uint32             stage;

  for (stage = 0; stage < core->stages; stage++) {
    uint32       radix = core->radices[stage];
    BComplexf64 *swap;

    parts /= radix;

    switch (radix) {
    case 2U:
      b_fourier_radix2_run(source, target, twiddles, parts, span);
      break;
    case 3U:
      b_fourier_radix3_run(source, target, twiddles, parts, span);
      break;
    case 4U:
      b_fourier_radix4_run(source, target, twiddles, parts, span);
      break;
    case 5U:
      b_fourier_radix5_run(source, target, twiddles, parts, span);
      break;
    default:
      b_fourier_general_run(source, target, twiddles, roots, radix, parts, span);
      roots += radix;
      break;
    }

    twiddles += parts * (radix - 1U);
    span *= radix;
    swap   = source;
    source = target;
    target = swap;
  }

  if (source != data) {
    nexus_memory_bytes_copy(source, data, core->length * NEXUS_SIZEOF(BComplexf64));
  }
}

/*
The forward transform of plan->inner values of data in place. Bluestein turns a
length with a large prime into a cyclic convolution of a longer smooth length.
*/
static void b_fourier_forward_run(const BFourierPlan *plan, BComplexf64 *data, BComplexf64 *scratch) {
  BComplexf64 *padded = scratch;
  BComplexf64 *spare;
  size_t       length = plan->inner;
  size_t       size   = plan->core.length;
  real64       scale  = 1 / (real64)size;
  size_t       index;

  if (plan->chirp == NULL) {
    b_fourier_core_run(&plan->core, data, scratch);
    return;
  }

  spare = scratch + size;

  for (index = 0; index < length; index++) {
    padded[index] = blaze_complexf64_mul(data[index], plan->chirp[index]);
  }

  nexus_memory_bytes_clear(padded + length, (size - length) * NEXUS_SIZEOF(BComplexf64));
  b_fourier_core_run(&plan->core, padded, spare);

  /* Multiply the spectra and transform back: an inverse is a forward transform between two conjugations. */
  for (index = 0; index < size; index++) {
    padded[index] = blaze_complexf64_conjugate(blaze_complexf64_mul(padded[index], plan->spectrum[index]));
  }

  b_fourier_core_run(&plan->core, padded, spare);

  for (index = 0; index < length; index++) {
    BComplexf64 value = blaze_complexf64_make(padded[index].real * scale, -padded[index].imaginary * scale);

    data[index] = blaze_complexf64_mul(value, plan->chirp[index]);
  }
}

BMathStatus blaze_fourier_plan_create(void *memory, size_t bytes, BFourierKind kind, size_t length, BFourierPlan **out) {
  BFourierPlan *plan;
  BComplexf64  *storage;
  BFourierShape shape;
  size_t        needed;
  size_t        index;

  NEXUS_PROGRAM_PRECONDITION(memory != NULL && out != NULL, "%s", "plan arguments must not be NULL");

  needed = blaze_fourier_plan_bytes_get(kind, length);

  if (needed == 0 || (size_t)memory % NEXUS_SIZEOF(real64) != 0) {
    return BMS_INVALID_ARGUMENT;
  }

  if (bytes < needed) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  plan  = (BFourierPlan *)memory;
  shape = b_fourier_shape_get(kind, length);
  nexus_memory_bytes_clear(plan, NEXUS_SIZEOF(*plan));
  plan->length = length;
  plan->inner  = shape.inner;
  plan->kind   = kind;
  storage      = (BComplexf64 *)(void *)((uint8 *)memory + NEXUS_SIZEOF(*plan));
  (void)b_fourier_factor(shape.core, &plan->core);
  storage = b_fourier_twiddles_fill(&plan->core, storage);

  if (kind == BFK_REAL && length % 2U == 0) {
    plan->half = storage;

    for (index = 0; index <= length / 2U; index++) {
      storage[index] = b_fourier_root(index, length);
    }

    storage += (length / 2U) + 1U;
  }

  if (shape.bluestein) {
    BComplexf64 *chirp    = storage;
    BComplexf64 *spectrum = storage + shape.inner;
    size_t       square   = 0; /* index^2 modulo 2 inner, kept exact */

    plan->chirp    = chirp;
    plan->spectrum = spectrum;
    nexus_memory_bytes_clear(spectrum, shape.core * NEXUS_SIZEOF(BComplexf64));

    for (index = 0; index < shape.inner; index++) {
      chirp[index]    = b_fourier_root(square, 2U * shape.inner);
      spectrum[index] = blaze_complexf64_conjugate(chirp[index]);

      if (index > 0) {
        spectrum[shape.core - index] = spectrum[index];
      }

      square = (square + (2U * index) + 1U) % (2U * shape.inner);
    }

    b_fourier_core_run(&plan->core, spectrum, spectrum + shape.core);
  }

  *out = plan;

  return BMS_SUCCESS;
}

size_t blaze_fourier_plan_length_get(const BFourierPlan *plan, BFourierKind *kind) {
  *kind = plan->kind;

  return plan->length;
}

/* Complex values the mixed radix core and Bluestein need beyond the data itself. */
static size_t b_fourier_forward_scratch_count(const BFourierPlan *plan) {
  return plan->chirp != NULL ? 2U * plan->core.length : plan->core.length;
}

size_t blaze_fourier_scratch_count_get(const BFourierPlan *plan) {
  size_t count;

  NEXUS_PROGRAM_PRECONDITION(plan != NULL, "%s", "plan must not be NULL");

  count = b_fourier_forward_scratch_count(plan);

  /* Real transforms also build their complex sequence in the scratch. */
  return plan->kind == BFK_REAL ? count + plan->inner : count;
}

BMathStatus blaze_fourier_complex_transform(const BFourierPlan *plan, const BComplexf64 *in, BComplexf64 *out, BComplexf64 *scratch,
                                            boolean inverse) {
  size_t index;

  NEXUS_PROGRAM_PRECONDITION(plan != NULL && in != NULL && out != NULL && scratch != NULL, "%s", "transform arguments must not be NULL");

  if (plan->kind != BFK_COMPLEX) {
    return BMS_INVALID_ARGUMENT;
  }

  if (!inverse) {
    if (in != out) {
      nexus_memory_bytes_copy(in, out, plan->length * NEXUS_SIZEOF(BComplexf64));
    }

    b_fourier_forward_run(plan, out, scratch);
  } else {
    real64 scale = 1 / (real64)plan->length;

    for (index = 0; index < plan->length; index++) {
      out[index] = blaze_complexf64_conjugate(in[index]);
    }

    b_fourier_forward_run(plan, out, scratch);

    for (index = 0; index < plan->length; index++) {
      out[index] = blaze_complexf64_make(out[index].real * scale, -out[index].imaginary * scale);
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_fourier_real_transform(const BFourierPlan *plan, const real64 *in, BComplexf64 *out, BComplexf64 *scratch) {
  BComplexf64 *packed;
  BComplexf64 *spare;
  size_t       half;
  size_t       index;

  NEXUS_PROGRAM_PRECONDITION(plan != NULL && in != NULL && out != NULL && scratch != NULL, "%s", "transform arguments must not be NULL");

  if (plan->kind != BFK_REAL) {
    return BMS_INVALID_ARGUMENT;
  }

  packed = scratch;
  spare  = scratch + plan->inner;

  if (plan->length % 2U != 0) {
    for (index = 0; index < plan->length; index++) {
      packed[index] = blaze_complexf64_make(in[index], 0);
    }

    b_fourier_forward_run(plan, packed, spare);
    nexus_memory_bytes_copy(packed, out, ((plan->length / 2U) + 1U) * NEXUS_SIZEOF(BComplexf64));

    return BMS_SUCCESS;
  }

  /* Even reals are a complex sequence of half the length: evens real, odds imaginary. */
  half = plan->length / 2U;

  for (index = 0; index < half; index++) {
    packed[index] = blaze_complexf64_make(in[2U * index], in[(2U * index) + 1U]);
  }

  b_fourier_forward_run(plan, packed, spare);

  for (index = 0; index <= half; index++) {
    BComplexf64 first  = packed[index == half ? 0 : index];
    BComplexf64 second = blaze_complexf64_conjugate(packed[index == 0 ? 0 : half - index]);
    BComplexf64 evens  = blaze_complexf64_make(0.5 * (first.real + second.real), 0.5 * (first.imaginary + second.imaginary));
    BComplexf64 odds   = blaze_complexf64_make(0.5 * (first.imaginary - second.imaginary), 0.5 * (second.real - first.real));

    out[index] = blaze_complexf64_add(evens, blaze_complexf64_mul(plan->half[index], odds));
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_fourier_real_invert(const BFourierPlan *plan, const BComplexf64 *in, real64 *out, BComplexf64 *scratch) {
  BComplexf64 *packed;
  BComplexf64 *spare;
  size_t       half;
  size_t       index;
  real64       scale;

  NEXUS_PROGRAM_PRECONDITION(plan != NULL && in != NULL && out != NULL && scratch != NULL, "%s", "transform arguments must not be NULL");

  if (plan->kind != BFK_REAL) {
    return BMS_INVALID_ARGUMENT;
  }

  packed = scratch;
  spare  = scratch + plan->inner;
  half   = plan->length / 2U;

  if (plan->length % 2U != 0) {
    /* The conjugate of the full spectrum, so that a forward transform inverts it. */
    packed[0] = blaze_complexf64_make(in[0].real, 0);

    for (index = 1; index <= half; index++) {
      packed[index]                = blaze_complexf64_conjugate(in[index]);
      packed[plan->length - index] = in[index];
    }

    b_fourier_forward_run(plan, packed, spare);

    for (index = 0; index < plan->length; index++) {
      out[index] = packed[index].real / (real64)plan->length;
    }

    return BMS_SUCCESS;
  }

  for (index = 0; index < half; index++) {
    BComplexf64 first  = in[index];
    BComplexf64 second = blaze_complexf64_conjugate(in[half - index]);
    BComplexf64 evens;
    BComplexf64 odds;

    if (index == 0) {
      first.imaginary  = 0;
      second.imaginary = 0;
    }

    evens = blaze_complexf64_make(0.5 * (first.real + second.real), 0.5 * (first.imaginary + second.imaginary));
    odds  = blaze_complexf64_make(0.5 * (first.real - second.real), 0.5 * (first.imaginary - second.imaginary));
    odds  = blaze_complexf64_mul(odds, blaze_complexf64_conjugate(plan->half[index]));

    /* z = evens + i odds, conjugated for the inverse. */
    packed[index] = blaze_complexf64_make(evens.real - odds.imaginary, -(evens.imaginary + odds.real));
  }

  b_fourier_forward_run(plan, packed, spare);
  scale = 1 / (real64)half;

  for (index = 0; index < half; index++) {
    out[2U * index]        = packed[index].real * scale;
    out[(2U * index) + 1U] = -packed[index].imaginary * scale;
  }

  return BMS_SUCCESS;
}
