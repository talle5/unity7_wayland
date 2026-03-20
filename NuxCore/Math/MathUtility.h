

#ifndef MATHUTILITY_H
#define MATHUTILITY_H

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#if __cplusplus >= 202002L
#include <numbers>
#endif
#include <numeric>
namespace nux

{

#if __cplusplus >= 202002L
const float pi     = std::numbers::pi_v<float>;
const float e      = std::numbers::e_v<float>;
const float sqrt2  = std::numbers::sqrt2_v<float>;
const float sqrt3  = std::numbers::sqrt3_v<float>;
const float golden = std::numbers::phi_v<float>;
#else
const float pi     = 3.14159265358979323846f;
const float e      = 2.71828182845904523536f;
const float sqrt2  = 1.41421356237309504880f;
const float sqrt3  = 1.73205080756887729352f;
const float golden = 1.61803398874989484820f;
#endif

const double epsilon_milli = 0.001;
const double epsilon_micro = 0.000001;
const double epsilon_nano  = 0.000000001;
const double epsilon_pico  = 0.000000000001;
const double epsilon_femto = 0.000000000000001;

const float flt_epsilon  = __FLT_EPSILON__;
const double dbl_epsilon = __DBL_EPSILON__;

template <typename T> inline T DEGTORAD(T d) { return d * nux::pi / 180.0f; }
template <typename T> inline T RADTODEG(T d) { return d * 180.0f / nux::pi; }

template <typename T> inline T Square(const T A) { return A * A; }
template <typename T> inline T Clamp(const T X, const T min_value, const T max_value)
{ return X < min_value ? min_value : X < max_value ? X : max_value; }

template <typename T> inline T ClampUp(const T X, const T min_value)
{ return X < min_value ? min_value : X; }

template <typename T> inline T ClampDown(const T X, const T max_value)
{ return X > max_value ? max_value : X; }

template <typename T> inline T Align(const T Ptr, int Alignment)
{ return (T)(((unsigned int)Ptr + Alignment - 1) & ~(Alignment - 1)); }

template <typename T> inline const T Rol(const T &a, const unsigned int n = 1)
{ return (a << n) | (a >> ((sizeof(T) << 3) - n)); }

template <typename T> inline const T Ror(const T &a, const unsigned int n = 1)
{ return (a >> n) | (a << ((sizeof(T) << 3) - n)); }

template <typename T> inline const T Abs(const T &a) { return a >= 0 ? a : -a; }

template <typename T> inline const T &Min(const T &a, const T &b) { return a <= b ? a : b; }

template <typename T> inline const T &Min(const T &a, const T &b, const T &c)
{ return Min<T>(Min<T>(a, b), c); }

template <typename T> inline const T &Min(const T &a, const T &b, const T &c, const T &d)
{ return Min<T>(Min<T>(Min<T>(a, b), c), d); }

template <typename T> inline const T &Max(const T &a, const T &b) { return a >= b ? a : b; }

template <typename T> inline const T &Max(const T &a, const T &b, const T &c)
{ return Max<T>(Max<T>(a, b), c); }

template <typename T> inline const T &Max(const T &a, const T &b, const T &c, const T &d)
{ return Max<T>(Max<T>(a, b, c), d); }

template <typename T> inline T Max3(const T A, const T B, const T C)
{ return Max<T>(Max<T>(A, B), C); }

template <typename T> inline T Min3(const T A, const T B, const T C)
{ return Min<T>(Min<T>(A, B), C); }

template <typename T> inline T Sign(const T &x) { return (x < 0) ? -1 : (x == 0 ? 0 : 1); }

template <typename T> inline T Modulo(const T &x, const T &m)
{ return x - m * (T)std::floor((double)x / m); }

inline int ModuloInt(const int x, const int m) { return x >= 0 ? x % m : (x % m ? m + x % m : 0); }

template <typename T> inline T MinMod(const T &a, const T &b)
{ return a * b <= 0 ? 0 : (a > 0 ? (a < b ? a : b) : (a < b ? b : a)); }

inline double Random() { return static_cast<double>(std::rand()) / RAND_MAX; }

inline double CRandom() { return 1 - 2 * (std::rand() / RAND_MAX); }

inline double RandomGaussian()
{
    return std::sqrt(-2 * std::log((1e-10 + (1 - 2e-10) * std::rand())))
           * std::cos(static_cast<double>(2 * pi * std::rand()));
}

inline unsigned int RandomUInt() { return std::rand(); }

inline unsigned int RandomUInt(unsigned int max_random) { return std::rand() % max_random; }

inline size_t DiffPointer(void *Ptr0, void *Ptr1)
{
    if ((size_t)Ptr0 >= (size_t)Ptr1)
        return ((size_t)Ptr0 - (size_t)Ptr1);

    return ((size_t)Ptr1 - (size_t)Ptr0);
}

template <typename T> inline T SubstractPointer(void *Ptr, size_t Value)
{ return (T)(((size_t)Ptr) - Value); }
template <typename T> inline T AddPointer(void *Ptr, size_t Value)
{ return (T)(((size_t)Ptr) + Value); }

template <typename T> inline T RoundUp(T Value, int Alignment)
{ return (Value + (Alignment - 1)) & ~(Alignment - 1); }

template <typename T> inline T RoundDown(T Value, int Alignment)
{ return ((Value) & ~(Alignment - 1)); }

template <typename T> inline bool IsAligned(T Value, int Alignment)
{ return (((Value) & ~(Alignment - 1)) == 0); }

inline unsigned short ReverseByteOrdering(unsigned short value)
{
    unsigned short temp;
    auto *src  = reinterpret_cast<unsigned char *>(&value);
    auto *dest = reinterpret_cast<unsigned char *>(&temp);

    dest[0] = src[1];
    dest[1] = src[0];

    return temp;
}

inline unsigned int ReverseByteOrdering(unsigned int value)
{
    unsigned int temp;
    auto *src  = reinterpret_cast<unsigned char *>(&value);
    auto *dest = reinterpret_cast<unsigned char *>(&temp);

    dest[0] = src[3];
    dest[1] = src[2];
    dest[2] = src[1];
    dest[3] = src[0];

    return temp;
}

inline unsigned long long ReverseByteOrdering(unsigned long long value)
{
    unsigned long long temp;
    auto *src  = reinterpret_cast<unsigned char *>(&value);
    auto *dest = reinterpret_cast<unsigned char *>(&temp);

    dest[0] = src[7];
    dest[1] = src[6];
    dest[2] = src[5];
    dest[3] = src[4];
    dest[4] = src[3];
    dest[5] = src[2];
    dest[6] = src[1];
    dest[7] = src[0];

    return temp;
}

inline bool IsPowerOf2(unsigned int n) { return !(n & (n - 1)) && n; }

inline unsigned int NextPowerOfTwo(unsigned int x)
{
    x = x - 1;
    x = x | (x >> 1);
    x = x | (x >> 2);
    x = x | (x >> 4);
    x = x | (x >> 8);
    x = x | (x >> 16);
    return x + 1;
}

inline unsigned int GetLowerPowerOfTwoExponent(unsigned int x)
{
    int count = 0;

    while (x > 1) {
        x >>= 1;
        count++;
    }

    return count;
}

inline unsigned int PowerOfTwo(int i)
{
    int e              = 0;
    unsigned int power = 1;

    while (e < i) {
        power = power << 1;
        e++;
    }

    return power;
}

inline unsigned int Hak32_ClearLSBBit(unsigned int N) { return N & (N - 1); }

inline unsigned int Hak32_CountNumBits(unsigned int N)
{
    unsigned int v = N;
    unsigned int c;

    for (c = 0; v; c++) {
        v &= v - 1;
    }

    return c;
}

inline unsigned int Hak32_BitParity(unsigned int N)
{
    unsigned int v  = N;
    v              ^= v >> 16;
    v              ^= v >> 8;
    v              ^= v >> 4;
    v              &= 0xf;
    return (0x6996 >> v) & 1;
}

#define HAK32_SWAP(a, b) (((a) ^= (b)), ((b) ^= (a)), ((a) ^= (b)))

inline bool Hak32_CPULittleEndian()
{
    constexpr int x = 1;
    return ((unsigned char *)&x)[0];
}

inline unsigned int Hak32_Log2(unsigned int N)
{
    unsigned int v = N;
    int r;

    static const int MultiplyDeBruijnBitPosition[32]
        = {0,  1,  28, 2,  29, 14, 24, 3, 30, 22, 20, 15, 25, 17, 4,  8,
           31, 27, 13, 23, 21, 19, 16, 7, 26, 12, 18, 6,  11, 5,  10, 9};

    v |= v >> 1;
    v |= v >> 2;
    v |= v >> 4;
    v |= v >> 8;
    v |= v >> 16;
    v  = (v >> 1) + 1;

    r = MultiplyDeBruijnBitPosition[static_cast<unsigned int>(v * 0x077CB531UL) >> 27];
    return r;
}

inline unsigned int Hak32_Log10(unsigned int N)
{
    unsigned int v = N;
    int r;
    int t;

    static unsigned int const PowersOf10[]
        = {1, 10, 100, 1000, 10000, 100000, 1000000, 10000000, 100000000, 1000000000};

    t = (Hak32_Log2(v) + 1) * 1233 >> 12;
    r = t - (v < PowersOf10[t]);

    return r;
}

inline unsigned int Hack32_TrailingZeroRight(unsigned int N)
{
    unsigned int v = N;
    unsigned int c;

    if (v & 0x1) {

        c = 0;
    } else {
        c = 1;

        if ((v & 0xffff) == 0) {
            v >>= 16;
            c  += 16;
        }

        if ((v & 0xff) == 0) {
            v >>= 8;
            c  += 8;
        }

        if ((v & 0xf) == 0) {
            v >>= 4;
            c  += 4;
        }

        if ((v & 0x3) == 0) {
            v >>= 2;
            c  += 2;
        }

        c -= v & 0x1;
    }

    return c;
}
}

#endif
