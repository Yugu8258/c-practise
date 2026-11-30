#include "rng.h"
#include <math.h>

// *Really* minimal PCG32 code / (c) 2014 M.E. O'Neill / pcg-random.org
// Licensed under Apache License 2.0 (NO WARRANTY, etc. see website)

#define SAMPLE_COUNT (1 << 20)

#define PCG32_INITIALIZER {0x853c49e6748fea9bULL, 0xda3e39cb94b95bdbULL}

typedef struct
{
    uint64_t state;
    uint64_t inc;
} pcg32_random_t;

static pcg32_random_t pcg32_global = PCG32_INITIALIZER;

uint32_t pcg32_random_r(pcg32_random_t* rng)
{
    uint64_t oldstate = rng->state;
    // Advance internal state
    rng->state = oldstate * 6364136223846793005ULL + (rng->inc | 1);
    // Calculate output function (XSH RR), uses old state for max ILP
    uint32_t xorshifted = ((oldstate >> 18u) ^ oldstate) >> 27u;
    uint32_t rot = oldstate >> 59u;
    return (xorshifted >> rot) | (xorshifted << ((-rot) & 31));
}

void pcg32_srandom_r(pcg32_random_t* rng, uint64_t initstate, uint64_t initseq)
{
    rng->state = 0U;
    rng->inc = (initseq << 1u) | 1u;
    pcg32_random_r(rng);
    rng->state += initstate;
    pcg32_random_r(rng);
}

void rng_seed(uint64_t seed, uint64_t seq)
{
    pcg32_srandom_r(&pcg32_global, seed, seq);
}

uint32_t rng_u(void)
{
    return pcg32_random_r(&pcg32_global);
}

static const float uint32_max_inv = 0x1p-32f; /* exact 2^-32 */

float rng_f(void)
{
    return pcg32_random_r(&pcg32_global) * uint32_max_inv;
}

float rng_norm(void)
{
    float result = -6.0;

    for (size_t i = 0; i < 12; ++i)
    {
        result += rng_f();
    }

    return result;
}

float rng_norm_n(size_t rounds)
{
    float result = -0.5f * rounds;

    for (size_t i = 0; i < rounds; ++i)
    {
        result += rng_f();
    }

    return result * sqrt(12.0f / rounds);
}
