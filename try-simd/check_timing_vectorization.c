#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stddef.h>

__attribute__((noinline)) // stops GCC from inlining and skkiping repeated calls
void array(float* restrict a,
		float* restrict b,
		float* restrict out,
		size_t n)
{
	
	
	for ( size_t i = 0; i < n; ++i){
		out[i] = a[i] + b[i];
	
	}


}
	

int main () {
	
	size_t n = 1000;
	float* a = malloc(n * sizeof(float));
	float* b = malloc(n * sizeof(float));
	float* out = malloc(n* sizeof(float));
	for (size_t i = 0; i < n; ++i)
	{
		a[i] =(float)i * 2.0f;
		b[i] =(float)i * 3.0f;
	}
	clock_t start = clock();
	
	for (size_t j = 0; j < 1000000; ++j){
		
		array(a,b,out, n);
				
	}
	clock_t end = clock();
	double elapsed = (double)(end - start) / CLOCKS_PER_SEC;
    	printf("Elapsed CPU time: %.6f seconds\n", elapsed);
	printf("%.8f\n", out[(n-1)/2]);

	free(a);
	free(b);
	free(out);
	
	}
