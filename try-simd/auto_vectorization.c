#include <stddef.h>

void add_arrays (const float* restrict a,
		const float* restrict b,
		float* restrict out,
		size_t n){
	for (size_t i = 0; i < n; ++i) {
		out [i] = a[i] + b[i];
	}
}

