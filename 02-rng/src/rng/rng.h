#ifndef _RNG_H
#define _RNG_H

#include <stdint.h>
#include <stdlib.h>

void rng_seed(uint64_t seed, uint64_t seq);

uint32_t rng_u(void);

float rng_f(void);

float rng_norm(void);

float rng_norm_n(size_t rounds);

#endif // _RNG_H
