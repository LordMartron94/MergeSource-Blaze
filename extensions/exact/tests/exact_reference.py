#!/usr/bin/env python3
"""Check Blaze exact arithmetic against Python's integers and fractions."""
import argparse
import ctypes as C
import math
import random
import sys
from fractions import Fraction
from pathlib import Path

LIMB = C.c_uint64
LIMBS = C.POINTER(LIMB)
SUCCESS, INVALID, NONFINITE, LIMIT, SINGULAR = 0, 1, 2, 3, 9


class Integer(C.Structure):
    _fields_ = [('limbs', LIMBS), ('capacity', C.c_size_t), ('count', C.c_size_t), ('negative', C.c_ubyte)]


class Rational(C.Structure):
    _fields_ = [('numerator', Integer), ('denominator', Integer)]


def integer(value=0, capacity=None):
    size = max((abs(value).bit_length() + 63) // 64, 0)
    capacity = size + 1 if capacity is None else capacity
    buffer = (LIMB * max(capacity, 1))()
    for index in range(size):
        buffer[index] = (abs(value) >> (64 * index)) & 0xFFFFFFFFFFFFFFFF
    out = Integer(C.cast(buffer, LIMBS), capacity, size, value < 0)
    out.buffer = buffer
    return out


def read(number):
    magnitude = sum(number.limbs[i] << (64 * i) for i in range(number.count))
    assert number.count == 0 or number.limbs[number.count - 1] != 0, 'leading zero limb'
    assert not (number.negative and number.count == 0), 'negative zero'
    return -magnitude if number.negative else magnitude


def rational(value=Fraction(0), capacity=64):
    capacity = max(capacity, (max(abs(value.numerator), value.denominator).bit_length() + 63) // 64 + 1)
    out = Rational()
    parts = [integer(value.numerator, capacity), integer(value.denominator, capacity)]
    out.numerator, out.denominator = parts
    out.parts = parts
    return out


def fraction(value):
    top, bottom = read(value.numerator), read(value.denominator)
    assert bottom > 0 and math.gcd(top, bottom) == 1, 'not in lowest terms'
    return Fraction(top, bottom)


def draw(rng, limbs):
    bits = rng.randrange(0, 64 * limbs + 1)
    if bits == 0:
        return 0
    value = rng.getrandbits(bits) | (1 << (bits - 1))
    shape = rng.randrange(6)
    if shape == 0:  # long runs of ones and zeros stress carries and quotient estimates
        value = (1 << bits) - 1 - rng.getrandbits(8)
    elif shape == 1:
        value = (1 << (bits - 1)) + rng.getrandbits(8)
    return -value if rng.random() < 0.4 else value


def truncated(a, b):
    q = abs(a) // abs(b)
    return -q if (a < 0) != (b < 0) else q


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('library', type=Path)
    library = C.CDLL(str(parser.parse_args().library.resolve()))
    rng = random.Random(20261212)
    sys.set_int_max_str_digits(0)
    checks = 0

    def api(name, *arguments, result=C.c_int):
        function = getattr(library, 'blaze_' + name)
        function.restype = result
        function.argtypes = arguments
        return function

    I, R, W, Z = C.POINTER(Integer), C.POINTER(Rational), LIMBS, C.c_size_t
    count_get = api('exact_workspace_count_get', Z, C.POINTER(Z))
    total = api('integer_sum_compute', I, I, I)
    difference = api('integer_difference_compute', I, I, I)
    product = api('integer_product_compute', I, I, I, W, Z)
    quotient = api('integer_quotient_compute', I, I, I, I, W, Z)
    left_shift = api('integer_bits_shift_left', I, Z, I)
    right_shift = api('integer_bits_shift_right', I, Z, I)
    compare = api('integer_value_compare', I, I, result=C.c_int32)
    real_get = api('integer_real64_get', I, C.POINTER(C.c_double))
    real_set = api('integer_real64_set', C.c_double, I)
    parse = api('integer_text_parse', C.c_char_p, Z, C.c_uint32, I)
    format_ = api('integer_text_format', I, C.c_uint32, C.c_char_p, Z, C.POINTER(Z), W, Z)
    divisor = api('number_divisor_compute', I, I, I, W, Z)
    bezout = api('number_bezout_compute', I, I, I, I, I, W, Z)
    power = api('number_power_compute', I, C.c_uint64, I, W, Z)
    modpow = api('number_modular_power_compute', I, I, I, I, W, Z)
    inverse = api('number_modular_inverse_compute', I, I, I, W, Z)
    root = api('number_root_compute', I, I, W, Z)
    primality = api('number_primality_test', I, C.c_uint32, C.POINTER(C.c_uint64), C.POINTER(C.c_ubyte), W, Z)
    ratio = api('rational_ratio_set', I, I, R, W, Z)
    from_real = api('rational_real64_set', C.c_double, R)
    to_real = api('rational_real64_get', R, C.POINTER(C.c_double), W, Z)
    ordering = api('rational_value_compare', R, R, C.POINTER(C.c_int32), W, Z)
    operations = [api('rational_' + name + '_compute', R, R, R, W, Z) for name in ('sum', 'difference', 'product', 'quotient')]
    text_parse = api('rational_text_parse', C.c_char_p, Z, R, W, Z)
    text_format = api('rational_text_format', R, C.c_char_p, Z, C.POINTER(Z), W, Z)

    def space(limbs):
        """Exactly as many words as the library asks for, with a guard after them."""
        count = Z()
        assert count_get(limbs, C.byref(count)) == 0
        buffer = (LIMB * (count.value + 4))()
        for i in range(4):
            buffer[count.value + i] = 0xDEADBEEFDEADBEEF
        return buffer, count.value

    def guarded(work):
        buffer, count = work
        assert all(buffer[count + i] == 0xDEADBEEFDEADBEEF for i in range(4)), 'workspace overrun'

    def size(*values):
        return max([(abs(v).bit_length() + 63) // 64 for v in values] + [0])

    def same(actual, expected, what):
        nonlocal checks
        assert actual == expected, (what, actual, expected)
        checks += 1

    r = C.byref
    for trial in range(4000):
        limbs = rng.choice([1, 2, 3, 5, 12, 40, 70, 130]) if trial % 40 else rng.choice([300, 700])
        a, b = draw(rng, limbs), draw(rng, rng.choice([limbs, limbs, max(1, limbs // 3), 1]))
        cap = size(a) + size(b) + 2
        for function, value in ((total, a + b), (difference, a - b)):
            out = integer(0, size(value) if rng.random() < 0.5 else cap)
            same(function(r(integer(a)), r(integer(b)), r(out)), SUCCESS, 'status')
            same(read(out), value, function.__name__)
            if size(value) > 0:
                tight = integer(0, size(value) - 1)
                same(function(r(integer(a)), r(integer(b)), r(tight)), LIMIT, 'tight')
                same(read(tight), 0, 'untouched')
            target = integer(a, cap)  # in place
            same(function(r(target), r(integer(b)), r(target)), SUCCESS, 'in place')
            same(read(target), value, 'in place value')
            target = integer(b, cap)
            same(function(r(integer(a)), r(target), r(target)), SUCCESS, 'in place right')
            same(read(target), value, 'in place right value')

        work = space(size(a, b))
        out = integer(0, cap)
        same(product(r(integer(a)), r(integer(b)), r(out), work[0], work[1]), SUCCESS, 'status')
        same(read(out), a * b, 'product')
        guarded(work)
        square = integer(a, 2 * size(a) + 1)
        work = space(size(a))
        same(product(r(square), r(square), r(square), work[0], work[1]), SUCCESS, 'status')
        same(read(square), a * a, 'square')
        guarded(work)

        for dividend, by in ((a, b), (a * b + draw(rng, 1), b), (b, a)):
            if by == 0:
                same(quotient(r(integer(dividend)), r(integer(0)), r(integer(0, cap)), None, space(size(dividend))[0], 10 ** 9), INVALID, 'zero')
                continue
            work = space(size(dividend, by))
            q, rest = integer(0, size(dividend) + 1), integer(0, size(by) + 1)
            same(quotient(r(integer(dividend)), r(integer(by)), r(q), r(rest), work[0], work[1]), SUCCESS, 'status')
            same(read(q), truncated(dividend, by), 'quotient')
            same(read(rest), dividend - truncated(dividend, by) * by, 'remainder')
            guarded(work)

        bits = rng.randrange(0, 200)
        out = integer(0, size(a) + 4)
        same(left_shift(r(integer(a)), bits, r(out)), SUCCESS, 'status')
        same(read(out), a << bits if a >= 0 else -((-a) << bits), 'left')
        same(right_shift(r(out), bits // 2 + 3, r(out)), SUCCESS, 'status')
        magnitude = (abs(a) << bits) >> (bits // 2 + 3)
        same(read(out), magnitude if a >= 0 else -magnitude, 'right')
        same(compare(r(integer(a)), r(integer(b))), (a > b) - (a < b), 'compare')

        if abs(a).bit_length() < 1100:
            real = C.c_double()
            status = real_get(r(integer(a)), r(real))
            try:
                same((status, real.value), (SUCCESS, float(a)), 'real64 get')
            except OverflowError:
                same(status, NONFINITE, 'real64 overflow')
        whole = float(math.trunc(rng.uniform(-1, 1) * 10.0 ** rng.randrange(0, 300)))
        out = integer(0, 20)
        same(real_set(whole, r(out)), SUCCESS, 'status')
        same(read(out), int(whole), 'real64 set')

        for base, shape in ((10, str), (16, lambda v: format(v, 'x'))):
            text = shape(a).encode()
            out = integer(0, size(a))
            same(parse(text, len(text), base, r(out)), SUCCESS, 'parse status')
            same(read(out), a, 'parse')
            buffer, written = C.create_string_buffer(len(text) + 1), Z()
            work = space(size(a))
            same(format_(r(integer(a)), base, buffer, len(buffer), r(written), work[0], work[1]), SUCCESS, 'format status')
            same(buffer.value, text, 'format')
            same(format_(r(integer(a)), base, buffer, len(text), r(written), work[0], work[1]), LIMIT, 'format tight')
            guarded(work)

        # greatest common divisor, with a planted common factor
        factor = abs(draw(rng, rng.choice([1, 2, limbs // 2 + 1])))
        x, y = a * factor, b * factor
        if rng.random() < 0.05:
            x, y = rng.choice([(0, y), (x, 0), (0, 0), (x, x), (x, -x), (x, 1)])
        work = space(size(x, y))
        g = integer(0, size(x, y) + 1)
        same(divisor(r(integer(x)), r(integer(y)), r(g), work[0], work[1]), SUCCESS, 'status')
        same(read(g), math.gcd(x, y), 'divisor')
        guarded(work)
        work = space(size(x, y))
        g, s, t = (integer(0, size(x, y) + 2) for _ in range(3))
        same(bezout(r(integer(x)), r(integer(y)), r(g), r(s), r(t), work[0], work[1]), SUCCESS, 'status')
        same(read(g), math.gcd(x, y), 'bezout divisor')
        same(x * read(s) + y * read(t), math.gcd(x, y), 'bezout identity')
        same(abs(read(s)) <= max(1, abs(y)) and abs(read(t)) <= max(1, abs(x)), True, 'bezout bounds')
        guarded(work)

        if trial % 4 == 0:
            base, exponent = draw(rng, rng.choice([1, 2, 3])), rng.randrange(0, 40)
            value = base ** exponent
            out = integer(0, size(value) + 1)
            work = space(size(value) + size(base) * 2 + 4)
            same(power(r(integer(base)), exponent, r(out), work[0], work[1]), SUCCESS, 'status')
            same(read(out), value, 'power')
            guarded(work)

            modulus = abs(draw(rng, rng.choice([1, 2, 5, 17]))) + 1
            if rng.random() < 0.6:
                modulus |= 1
            value = draw(rng, rng.choice([1, 4, 30]))
            exponent = abs(draw(rng, rng.choice([1, 2, 6])))
            work = space(size(value, modulus))
            out = integer(0, size(modulus))
            same(modpow(r(integer(value)), r(integer(exponent)), r(integer(modulus)), r(out), work[0], work[1]), SUCCESS, 'status')
            same(read(out), pow(value, exponent, modulus), 'modular power')
            guarded(work)

            out = integer(0, size(modulus) + 1)
            status = inverse(r(integer(value)), r(integer(modulus)), r(out), work[0], work[1])
            if math.gcd(value, modulus) == 1:
                same((status, read(out)), (SUCCESS, pow(value, -1, modulus)), 'inverse')
            else:
                same(status, SINGULAR, 'no inverse')
            guarded(work)

        value = abs(a) if rng.random() < 0.8 else max(0, int(math.isqrt(abs(a))) ** 2 - rng.randrange(2))
        work = space(size(value))
        out = integer(0, size(value) + 1)
        same(root(r(integer(value)), r(out), work[0], work[1]), SUCCESS, 'status')
        same(read(out), math.isqrt(value), 'root')
        guarded(work)

    # primes: every small one, pseudoprimes, and large ones
    def is_prime(n, seed=C.c_uint64(5)):
        verdict = C.c_ubyte()
        work = space(size(n))
        assert primality(r(integer(n)), 20, r(seed), r(verdict), work[0], work[1]) == 0
        guarded(work)
        return bool(verdict.value)

    sieve = [False, False] + [True] * 100000
    for p in range(2, 320):
        sieve[p * p::p] = [False] * len(sieve[p * p::p])
    for n in range(0, 100000, 1):
        if n < 3000 or n % 7 == 1:
            same(is_prime(n), sieve[n], ('small', n))
    mersenne = {61, 89, 107, 127, 521, 607}
    for exponent in (61, 67, 89, 101, 103, 107, 127, 257, 521, 607):
        same(is_prime(2 ** exponent - 1), exponent in mersenne, ('mersenne', exponent))
    for n in (561, 41041, 825265, 3215031751, 3825123056546413051, 318665857834031151167461, (2 ** 61 - 1) * (2 ** 89 - 1)):
        same(is_prime(n), False, ('pseudoprime', n))

    for trial in range(3000):
        limbs = rng.choice([1, 1, 2, 4, 10, 25]) if trial % 100 else 90

        def pick():
            if rng.random() < 0.1:
                return Fraction(rng.randrange(-3, 4))
            common = abs(draw(rng, 1)) + 1
            return Fraction(draw(rng, limbs) * common, (abs(draw(rng, limbs)) + 1) * common)

        x, y = pick(), pick()
        capacity = 4 * limbs + 8
        total_limbs = sum(size(v.numerator) + size(v.denominator) for v in (x, y))
        for operation, expected in zip(operations, (lambda: x + y, lambda: x - y, lambda: x * y, lambda: x / y)):
            work = space(total_limbs)
            out = rational(capacity=capacity)
            status = operation(r(rational(x)), r(rational(y)), r(out), work[0], work[1])
            if operation is operations[3] and y == 0:
                same(status, INVALID, 'divide by zero')
            else:
                same((status, fraction(out)), (SUCCESS, expected()), operation.__name__)
            guarded(work)
        work = space(2 * (size(x.numerator) + size(x.denominator)))
        target = rational(x, capacity)
        same(operations[0](r(target), r(target), r(target), work[0], work[1]), SUCCESS, 'status')
        same(fraction(target), x + x, 'in place')
        order = C.c_int32()
        work = space(total_limbs)
        same(ordering(r(rational(x)), r(rational(y)), r(order), work[0], work[1]), SUCCESS, 'status')
        same(order.value, (x > y) - (x < y), 'order')

        top, bottom = draw(rng, limbs), draw(rng, limbs) or 1
        work = space(size(top) + size(bottom))
        out = rational(capacity=capacity)
        same(ratio(r(integer(top)), r(integer(bottom)), r(out), work[0], work[1]), SUCCESS, 'status')
        same(fraction(out), Fraction(top, bottom), 'ratio')
        guarded(work)

        # nearest real64, over every magnitude including the subnormals and ties
        shift = rng.choice([0, 0, rng.randrange(-1100, 1100), rng.randrange(-1085, -1015), rng.randrange(1015, 1030)])
        if rng.random() < 0.3:
            mantissa = (rng.getrandbits(53) | (1 << 52)) * 2 + 1  # exactly between two real64
            value = Fraction(mantissa) * Fraction(2) ** (shift - 53) + rng.choice([0, 0, 1, -1]) * Fraction(2) ** (shift - 200)
        else:
            value = x * Fraction(2) ** shift
        work = space((value.numerator.bit_length() + value.denominator.bit_length()) // 64 + 2)
        real = C.c_double()
        status = to_real(r(rational(value, 64)), r(real), work[0], work[1])
        try:
            nearest = value.numerator / value.denominator
            same((status, real.value), (SUCCESS, nearest), ('real64 get', value))
        except OverflowError:
            same(status, NONFINITE, ('real64 overflow', value))
        guarded(work)
        exact = rng.uniform(-1, 1) * 2.0 ** rng.randrange(-1080, 1023)
        out = rational(capacity=20)
        same(from_real(exact, r(out)), SUCCESS, 'status')
        same(fraction(out), Fraction(exact), 'real64 set')

        for text in (str(x), str(x.numerator), f'{rng.choice(["", "-"])}{rng.randrange(10 ** rng.randrange(1, 40))}.{rng.randrange(10 ** 25):025d}'):
            raw = text.encode()
            work = space(len(raw) // 16 + 4)
            out = rational(capacity=capacity)
            same(text_parse(raw, len(raw), r(out), work[0], work[1]), SUCCESS, ('parse', text))
            same(fraction(out), Fraction(text), ('parse value', text))
            guarded(work)
        shown = str(x).encode()
        buffer, written = C.create_string_buffer(len(shown) + 1), Z()
        work = space(total_limbs)
        same(text_format(r(rational(x)), buffer, len(buffer), r(written), work[0], work[1]), SUCCESS, 'status')
        same(buffer.value, shown, 'format')

    for bad in (b'', b'-', b'1/', b'/2', b'1.', b'.5', b'1/-2', b'--1', b'1e3', b' 1', b'1/2/3'):
        work = space(8)
        same(text_parse(bad, len(bad), r(rational()), work[0], work[1]), INVALID, bad)

    print(f'Exact arithmetic checks passed: {checks}')


if __name__ == '__main__':
    main()
